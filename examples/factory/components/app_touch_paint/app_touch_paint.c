#include "app_touch_paint.h"

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "bsp/esp-bsp.h"
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "esp_lv_adapter_input.h"
#include "lvgl.h"

#define CANVAS_WIDTH         320
#define CANVAS_HEIGHT        320
#define CONTROL_COUNT         11
#define PAINT_HISTORY_DEPTH    5
#define PAINT_HISTORY_STORAGE (PAINT_HISTORY_DEPTH + 1)
#define PAINT_MAX_POINTS    2048
#define STROKE_RELEASE_GRACE_MS 40
#define STROKE_REJOIN_DISTANCE  30
#define KEY_SCAN_PERIOD_MS     10
#define KEY_DEBOUNCE_SAMPLES    3
#define KEY_L_GPIO      BSP_BUTTON_ID_LEFT
#define KEY_R_GPIO      BSP_BUTTON_ID_RIGHT

typedef struct {
    int16_t x;
    int16_t y;
} paint_point_t;

typedef struct {
    paint_point_t points[PAINT_MAX_POINTS];
    uint16_t point_count;
    lv_color_t color;
    uint8_t width;
} paint_stroke_t;

typedef struct {
    bool stable_pressed;
    bool sampled_pressed;
    uint8_t same_sample_count;
} paint_key_state_t;

static const char *TAG = "Drawing";
static lv_obj_t *s_parent, *s_root;
static void (*s_back)(void *);
static void *s_context;

static lv_obj_t *s_canvas;
static void *s_canvas_buffer;
static void *s_base_canvas_buffer;
static uint32_t s_canvas_stride;
static size_t s_canvas_buffer_size;
static paint_stroke_t *s_history;
static uint8_t s_history_count;
static uint8_t s_history_position;
static paint_stroke_t *s_current_stroke;
static bool s_current_stroke_overflow;
static lv_obj_t *s_controls[CONTROL_COUNT];
static size_t s_control_count;
static bool s_fullscreen;
static lv_color_t s_pen_color;
static uint8_t s_pen_width;
static lv_point_t s_last_point;
static lv_point_t s_previous_sample;
static bool s_drawing;
static bool s_multitouch_blocked;
static lv_timer_t *s_stroke_release_timer;
static lv_timer_t *s_touch_read_timer;
static lv_timer_t *s_key_timer;
static paint_key_state_t s_left_key;
static paint_key_state_t s_right_key;

static void cancel_pending_stroke_finish(void);

LV_IMAGE_DECLARE(image_draw);

static lv_color16_t color_to_rgb565(lv_color_t color)
{
    return (lv_color16_t) {
        .red = color.red >> 3,
        .green = color.green >> 2,
        .blue = color.blue >> 3,
    };
}

static void fill_pixel_buffer(void *buffer, lv_color_t color)
{
    if (buffer == NULL) return;

    lv_color16_t fill = color_to_rgb565(color);
    for (int32_t y = 0; y < CANVAS_HEIGHT; ++y) {
        lv_color16_t *row = (lv_color16_t *)((uint8_t *)buffer +
                                             (size_t)y * s_canvas_stride);
        for (int32_t x = 0; x < CANVAS_WIDTH; ++x) {
            row[x] = fill;
        }
    }
}

static void refresh_whole_canvas(void)
{
    if (s_canvas == NULL) return;

    lv_area_t full = {
        .x1 = 0,
        .y1 = 0,
        .x2 = CANVAS_WIDTH - 1,
        .y2 = CANVAS_HEIGHT - 1,
    };
    lv_draw_buf_flush_cache(lv_canvas_get_draw_buf(s_canvas), &full);
    lv_obj_invalidate(s_canvas);
}

static void clear_canvas(void)
{
    cancel_pending_stroke_finish();
    s_drawing = false;
    s_multitouch_blocked = false;
    lv_color_t background = lv_color_hex(0xFAFBFC);
    fill_pixel_buffer(s_canvas_buffer, background);
    fill_pixel_buffer(s_base_canvas_buffer, background);
    s_history_count = 0;
    s_history_position = 0;
    s_current_stroke = NULL;
    s_current_stroke_overflow = false;
    refresh_whole_canvas();
}

static void canvas_delete_cb(lv_event_t *event)
{
    (void)event;
    cancel_pending_stroke_finish();
    s_drawing = false;
    s_multitouch_blocked = false;
    if (s_canvas_buffer != NULL) {
        heap_caps_free(s_canvas_buffer);
        s_canvas_buffer = NULL;
    }
    if (s_base_canvas_buffer != NULL) {
        heap_caps_free(s_base_canvas_buffer);
        s_base_canvas_buffer = NULL;
    }
    if (s_history != NULL) {
        heap_caps_free(s_history);
        s_history = NULL;
    }
    s_canvas = NULL;
}

static bool get_canvas_point(lv_event_t *event, lv_point_t *point)
{
    lv_indev_t *indev = lv_event_get_indev(event);
    if (indev == NULL) {
        return false;
    }

    lv_point_t absolute;
    lv_area_t area;
    lv_indev_get_point(indev, &absolute);
    lv_obj_get_coords(s_canvas, &area);

    point->x = absolute.x - area.x1;
    point->y = absolute.y - area.y1;
    return point->x >= 0 && point->x < CANVAS_WIDTH &&
           point->y >= 0 && point->y < CANVAS_HEIGHT;
}

static void include_point(lv_area_t *area, int32_t x, int32_t y)
{
    if (x < area->x1) area->x1 = x;
    if (y < area->y1) area->y1 = y;
    if (x > area->x2) area->x2 = x;
    if (y > area->y2) area->y2 = y;
}

static void stamp_brush_to_buffer(void *buffer, lv_color_t color, uint8_t width,
                                  const lv_point_t *point, lv_area_t *dirty)
{
    if (buffer == NULL) return;

    int32_t radius = (width + 1) / 2;
    lv_color16_t rgb565 = color_to_rgb565(color);

    for (int32_t y = -radius; y <= radius; ++y) {
        for (int32_t x = -radius; x <= radius; ++x) {
            if (x * x + y * y > radius * radius) continue;
            int32_t px = point->x + x;
            int32_t py = point->y + y;
            if (px < 0 || px >= CANVAS_WIDTH || py < 0 || py >= CANVAS_HEIGHT) continue;
            lv_color16_t *destination = (lv_color16_t *)((uint8_t *)buffer +
                                                         (size_t)py * s_canvas_stride) + px;
            *destination = rgb565;
            if (dirty != NULL) include_point(dirty, px, py);
        }
    }
}

static void stamp_brush(const lv_point_t *point, lv_area_t *dirty)
{
    stamp_brush_to_buffer(s_canvas_buffer, s_pen_color, s_pen_width, point, dirty);
}

static void flush_dirty_area(lv_area_t *dirty)
{
    if (dirty->x2 < dirty->x1 || dirty->y2 < dirty->y1) return;

    lv_draw_buf_flush_cache(lv_canvas_get_draw_buf(s_canvas), dirty);
    lv_area_t canvas_coords;
    lv_obj_get_coords(s_canvas, &canvas_coords);
    lv_area_t screen_dirty = {
        .x1 = canvas_coords.x1 + dirty->x1,
        .y1 = canvas_coords.y1 + dirty->y1,
        .x2 = canvas_coords.x1 + dirty->x2,
        .y2 = canvas_coords.y1 + dirty->y2,
    };
    lv_obj_invalidate_area(s_canvas, &screen_dirty);
}

static void draw_segment(const lv_point_t *from, const lv_point_t *to)
{
    int32_t dx = to->x - from->x;
    int32_t dy = to->y - from->y;
    uint32_t steps = (uint32_t)LV_MAX(LV_ABS(dx), LV_ABS(dy));
    if (steps == 0) steps = 1;
    lv_area_t dirty = {CANVAS_WIDTH, CANVAS_HEIGHT, -1, -1};

    for (uint32_t i = 0; i <= steps; ++i) {
        lv_point_t point = {
            .x = (lv_coord_t)(from->x + (int64_t)dx * i / steps),
            .y = (lv_coord_t)(from->y + (int64_t)dy * i / steps),
        };
        stamp_brush(&point, &dirty);
    }

    flush_dirty_area(&dirty);
}

static void draw_smooth_curve(const lv_point_t *start, const lv_point_t *control,
                              const lv_point_t *end)
{
    int32_t dx = end->x - start->x;
    int32_t dy = end->y - start->y;
    uint32_t distance = (uint32_t)(LV_ABS(dx) + LV_ABS(dy));
    uint32_t steps = LV_CLAMP(3, distance / 3, 18);
    lv_area_t dirty = {CANVAS_WIDTH, CANVAS_HEIGHT, -1, -1};

    for (uint32_t i = 1; i <= steps; ++i) {
        int64_t a = (int64_t)(steps - i);
        int64_t b = i;
        int64_t denominator = (int64_t)steps * steps;
        lv_point_t point = {
            .x = (lv_coord_t)((a * a * start->x + 2 * a * b * control->x +
                               b * b * end->x) / denominator),
            .y = (lv_coord_t)((a * a * start->y + 2 * a * b * control->y +
                               b * b * end->y) / denominator),
        };

        stamp_brush(&point, &dirty);
    }

    flush_dirty_area(&dirty);
}

static void draw_segment_to_buffer(void *buffer, lv_color_t color, uint8_t width,
                                   const lv_point_t *from, const lv_point_t *to)
{
    int32_t dx = to->x - from->x;
    int32_t dy = to->y - from->y;
    uint32_t steps = (uint32_t)LV_MAX(LV_ABS(dx), LV_ABS(dy));
    if (steps == 0) steps = 1;

    for (uint32_t i = 0; i <= steps; ++i) {
        lv_point_t point = {
            .x = (lv_coord_t)(from->x + (int64_t)dx * i / steps),
            .y = (lv_coord_t)(from->y + (int64_t)dy * i / steps),
        };
        stamp_brush_to_buffer(buffer, color, width, &point, NULL);
    }
}

static void draw_smooth_curve_to_buffer(void *buffer, lv_color_t color, uint8_t width,
                                        const lv_point_t *start,
                                        const lv_point_t *control,
                                        const lv_point_t *end)
{
    int32_t dx = end->x - start->x;
    int32_t dy = end->y - start->y;
    uint32_t distance = (uint32_t)(LV_ABS(dx) + LV_ABS(dy));
    uint32_t steps = LV_CLAMP(3, distance / 3, 18);

    for (uint32_t i = 1; i <= steps; ++i) {
        int64_t a = (int64_t)(steps - i);
        int64_t b = i;
        int64_t denominator = (int64_t)steps * steps;
        lv_point_t point = {
            .x = (lv_coord_t)((a * a * start->x + 2 * a * b * control->x +
                               b * b * end->x) / denominator),
            .y = (lv_coord_t)((a * a * start->y + 2 * a * b * control->y +
                               b * b * end->y) / denominator),
        };
        stamp_brush_to_buffer(buffer, color, width, &point, NULL);
    }
}

static void replay_stroke_to_buffer(void *buffer, const paint_stroke_t *stroke)
{
    if (buffer == NULL || stroke == NULL || stroke->point_count == 0) return;

    lv_point_t last = {
        .x = stroke->points[0].x,
        .y = stroke->points[0].y,
    };
    lv_point_t previous = last;
    draw_segment_to_buffer(buffer, stroke->color, stroke->width, &last, &last);

    for (uint16_t i = 1; i < stroke->point_count; ++i) {
        lv_point_t point = {
            .x = stroke->points[i].x,
            .y = stroke->points[i].y,
        };
        lv_point_t midpoint = {
            .x = (lv_coord_t)((previous.x + point.x) / 2),
            .y = (lv_coord_t)((previous.y + point.y) / 2),
        };
        draw_smooth_curve_to_buffer(buffer, stroke->color, stroke->width,
                                    &last, &previous, &midpoint);
        last = midpoint;
        previous = point;
    }

    draw_segment_to_buffer(buffer, stroke->color, stroke->width, &last, &previous);
}

static void rebuild_canvas_from_history(void)
{
    if (s_canvas_buffer == NULL || s_base_canvas_buffer == NULL) return;

    memcpy(s_canvas_buffer, s_base_canvas_buffer, s_canvas_buffer_size);
    for (uint8_t i = 0; i < s_history_position; ++i) {
        replay_stroke_to_buffer(s_canvas_buffer, &s_history[i]);
    }
    refresh_whole_canvas();
}

static void freeze_oldest_stroke(void)
{
    if (s_history_count <= PAINT_HISTORY_DEPTH) return;

    replay_stroke_to_buffer(s_base_canvas_buffer, &s_history[0]);
    memmove(&s_history[0], &s_history[1],
            sizeof(s_history[0]) * (s_history_count - 1));
    memset(&s_history[s_history_count - 1], 0,
           sizeof(s_history[s_history_count - 1]));
    s_history_count--;
    s_history_position = s_history_count;
}

static void begin_stroke(const lv_point_t *point)
{
    if (s_history == NULL) return;

    if (s_history_position < s_history_count) {
        memset(&s_history[s_history_position], 0,
               sizeof(s_history[0]) * (s_history_count - s_history_position));
        s_history_count = s_history_position;
    }
    s_current_stroke = &s_history[s_history_count];
    memset(s_current_stroke, 0, sizeof(*s_current_stroke));
    s_current_stroke->color = s_pen_color;
    s_current_stroke->width = s_pen_width;
    s_current_stroke->points[0] = (paint_point_t) {.x = point->x, .y = point->y};
    s_current_stroke->point_count = 1;
    s_current_stroke_overflow = false;
}

static void append_stroke_point(const lv_point_t *point)
{
    if (s_current_stroke == NULL || s_current_stroke_overflow) return;
    if (s_current_stroke->point_count >= PAINT_MAX_POINTS) {
        s_current_stroke_overflow = true;
        return;
    }

    paint_point_t *last = &s_current_stroke->points[s_current_stroke->point_count - 1];
    if (last->x == point->x && last->y == point->y) return;

    s_current_stroke->points[s_current_stroke->point_count++] =
        (paint_point_t) {.x = point->x, .y = point->y};
}

static void finish_stroke(void)
{
    if (s_current_stroke == NULL) return;

    if (s_current_stroke_overflow) {
        memcpy(s_base_canvas_buffer, s_canvas_buffer, s_canvas_buffer_size);
        memset(s_history, 0, sizeof(s_history[0]) * PAINT_HISTORY_STORAGE);
        s_history_count = 0;
        s_history_position = 0;
        ESP_LOGW(TAG, "Stroke history reset because one stroke exceeded %d points",
                 PAINT_MAX_POINTS);
    } else {
        s_history_count++;
        s_history_position = s_history_count;
        freeze_oldest_stroke();
    }
    s_current_stroke = NULL;
    s_current_stroke_overflow = false;
}

static void cancel_pending_stroke_finish(void)
{
    if (s_stroke_release_timer != NULL) {
        lv_timer_delete(s_stroke_release_timer);
        s_stroke_release_timer = NULL;
    }
}

static void stroke_release_timer_cb(lv_timer_t *timer)
{
    s_stroke_release_timer = NULL;
    lv_timer_delete(timer);

    if (s_drawing) {
        draw_segment(&s_last_point, &s_previous_sample);
        finish_stroke();
        s_drawing = false;
    }
}

static void schedule_stroke_finish(void)
{
    if (!s_drawing) return;

    cancel_pending_stroke_finish();
    s_stroke_release_timer = lv_timer_create(stroke_release_timer_cb,
                                              STROKE_RELEASE_GRACE_MS, NULL);
}

static bool point_is_near_previous(const lv_point_t *point)
{
    int32_t dx = point->x - s_previous_sample.x;
    int32_t dy = point->y - s_previous_sample.y;
    return dx * dx + dy * dy <=
           STROKE_REJOIN_DISTANCE * STROKE_REJOIN_DISTANCE;
}

static bool continue_stroke_with_point(const lv_point_t *point)
{
    cancel_pending_stroke_finish();
    append_stroke_point(point);
    lv_point_t midpoint = {
        .x = (lv_coord_t)((s_previous_sample.x + point->x) / 2),
        .y = (lv_coord_t)((s_previous_sample.y + point->y) / 2),
    };
    draw_smooth_curve(&s_last_point, &s_previous_sample, &midpoint);
    s_last_point = midpoint;
    s_previous_sample = *point;
    return true;
}

static void paint_undo(void)
{
    if (s_canvas == NULL || s_drawing || s_history_position == 0) return;
    s_history_position--;
    rebuild_canvas_from_history();
}

static void paint_redo(void)
{
    if (s_canvas == NULL || s_drawing || s_history_position >= s_history_count) return;
    s_history_position++;
    rebuild_canvas_from_history();
}

static void process_key(bsp_button_id_t button, paint_key_state_t *state,
                        void (*pressed_cb)(void))
{
    bool pressed=false;
    if (bsp_button_get_pressed(button,&pressed)!=ESP_OK) return;
    if (pressed != state->sampled_pressed) {
        state->sampled_pressed = pressed;
        state->same_sample_count = 1;
        return;
    }
    if (state->same_sample_count < KEY_DEBOUNCE_SAMPLES) {
        state->same_sample_count++;
        return;
    }
    if (state->stable_pressed != pressed) {
        state->stable_pressed = pressed;
        if (pressed && pressed_cb != NULL) pressed_cb();
    }
}

static void key_timer_cb(lv_timer_t *timer)
{
    (void)timer;
    process_key(KEY_L_GPIO, &s_left_key, paint_undo);
    process_key(KEY_R_GPIO, &s_right_key, paint_redo);
}

static void canvas_event_cb(lv_event_t *event)
{
    lv_event_code_t code = lv_event_get_code(event);
    lv_point_t point;
    lv_indev_t *indev = lv_event_get_indev(event);
    if (indev == NULL) return;
    uint8_t touch_count = esp_lv_adapter_touch_get_count(indev);

    if (touch_count > 1) {
        if (!s_multitouch_blocked) {
            cancel_pending_stroke_finish();
            if (s_drawing) {
                draw_segment(&s_last_point, &s_previous_sample);
                finish_stroke();
                s_drawing = false;
            }
            s_multitouch_blocked = true;
        }
        return;
    }

    if (s_multitouch_blocked) {
        if (touch_count == 0) s_multitouch_blocked = false;
        return;
    }

    if (code == LV_EVENT_PRESSED) {
        bool has_point = get_canvas_point(event, &point);
        if (s_drawing && s_stroke_release_timer != NULL && has_point &&
            point_is_near_previous(&point)) {
            continue_stroke_with_point(&point);
        } else {
            if (s_drawing) {
                cancel_pending_stroke_finish();
                draw_segment(&s_last_point, &s_previous_sample);
                finish_stroke();
                s_drawing = false;
            }

            s_drawing = has_point;
            if (has_point) s_last_point = point;
        }
        if (s_drawing && s_current_stroke == NULL) {
            s_previous_sample = s_last_point;
            begin_stroke(&s_last_point);
            draw_segment(&s_last_point, &s_last_point);
        }
    } else if (code == LV_EVENT_PRESSING && s_drawing) {
        if (get_canvas_point(event, &point)) {
            continue_stroke_with_point(&point);
        }
    } else if (code == LV_EVENT_RELEASED) {
        schedule_stroke_finish();
    } else if (code == LV_EVENT_PRESS_LOST) {
        schedule_stroke_finish();
    }
}

static void back_cb(lv_event_t *event)
{
    if (lv_event_get_code(event) == LV_EVENT_CLICKED) {
        if (s_back) s_back(s_context);
    }
}

static void clear_cb(lv_event_t *event)
{
    if (lv_event_get_code(event) == LV_EVENT_CLICKED) {
        clear_canvas();
    }
}

static void color_cb(lv_event_t *event)
{
    if (lv_event_get_code(event) == LV_EVENT_CLICKED) {
        s_pen_color = lv_color_hex((uint32_t)(uintptr_t)lv_event_get_user_data(event));
    }
}

static void width_cb(lv_event_t *event)
{
    if (lv_event_get_code(event) == LV_EVENT_CLICKED) {
        s_pen_width = (uint8_t)(uintptr_t)lv_event_get_user_data(event);
    }
}

static void remember_control(lv_obj_t *obj)
{
    if (s_control_count < CONTROL_COUNT) {
        s_controls[s_control_count++] = obj;
    }
}

static void fullscreen_cb(lv_event_t *event)
{
    if (lv_event_get_code(event) != LV_EVENT_CLICKED || s_canvas == NULL) return;

    s_fullscreen = !s_fullscreen;
    for (size_t i = 0; i < s_control_count; ++i) {
        if (s_fullscreen) lv_obj_add_flag(s_controls[i], LV_OBJ_FLAG_HIDDEN);
        else lv_obj_remove_flag(s_controls[i], LV_OBJ_FLAG_HIDDEN);
    }

    /* The canvas always stays 320x320. Only the controls are overlaid/hidden. */
    lv_obj_invalidate(s_canvas);
}

static lv_obj_t *make_text_button(lv_obj_t *parent, const char *text, int32_t x,
                                  int32_t y, int32_t width, lv_event_cb_t cb,
                                  void *user_data)
{
    lv_obj_t *button = lv_button_create(parent);
    lv_obj_set_pos(button, x, y);
    lv_obj_set_size(button, width, 30);
    lv_obj_set_style_radius(button, 7, LV_PART_MAIN);
    lv_obj_set_style_bg_color(button, lv_color_hex(0x202C35), LV_PART_MAIN);
    lv_obj_set_style_shadow_width(button, 0, LV_PART_MAIN);
    lv_obj_add_event_cb(button, cb, LV_EVENT_CLICKED, user_data);

    lv_obj_t *label = lv_label_create(button);
    lv_label_set_text(label, text);
    lv_obj_set_style_text_color(label, lv_color_white(), LV_PART_MAIN);
    lv_obj_center(label);
    return button;
}

static void make_color_button(lv_obj_t *parent, uint32_t color, int32_t x)
{
    lv_obj_t *button = lv_button_create(parent);
    lv_obj_set_pos(button, x, 284);
    lv_obj_set_size(button, 24, 24);
    lv_obj_set_style_radius(button, LV_RADIUS_CIRCLE, LV_PART_MAIN);
    lv_obj_set_style_bg_color(button, lv_color_hex(color), LV_PART_MAIN);
    lv_obj_set_style_border_width(button, 2, LV_PART_MAIN);
    lv_obj_set_style_border_color(button, lv_color_hex(0xD7E0E7), LV_PART_MAIN);
    lv_obj_set_style_shadow_width(button, 0, LV_PART_MAIN);
    lv_obj_add_event_cb(button, color_cb, LV_EVENT_CLICKED, (void *)(uintptr_t)color);
}

static lv_obj_t *create_ui(void)
{
    lv_obj_t *screen = lv_obj_create(s_parent);
    lv_obj_remove_style_all(screen);
    lv_obj_set_size(screen, CANVAS_WIDTH, CANVAS_HEIGHT);
    lv_obj_remove_flag(screen, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(screen, lv_color_hex(0x10171D), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_pad_all(screen, 0, LV_PART_MAIN);

    remember_control(make_text_button(screen, LV_SYMBOL_LEFT, 8, 7, 34, back_cb, NULL));

    remember_control(make_text_button(screen, "Clear", 251, 7, 61, clear_cb, NULL));

    s_canvas_stride = lv_draw_buf_width_to_stride(CANVAS_WIDTH, LV_COLOR_FORMAT_RGB565);
    s_canvas_buffer_size = (size_t)s_canvas_stride * CANVAS_HEIGHT;
    s_canvas_buffer = heap_caps_aligned_alloc(LV_DRAW_BUF_ALIGN, s_canvas_buffer_size,
                                               MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    if (s_canvas_buffer == NULL) {
        s_canvas_buffer = heap_caps_aligned_alloc(LV_DRAW_BUF_ALIGN, s_canvas_buffer_size,
                                                   MALLOC_CAP_8BIT);
    }

    s_base_canvas_buffer = heap_caps_aligned_alloc(LV_DRAW_BUF_ALIGN, s_canvas_buffer_size,
                                                    MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    s_history = heap_caps_calloc(PAINT_HISTORY_STORAGE, sizeof(paint_stroke_t),
                                 MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);

    if (s_canvas_buffer == NULL || s_base_canvas_buffer == NULL || s_history == NULL) {
        ESP_LOGE(TAG, "Unable to allocate paint buffers (canvas=%u, history=%u)",
                 (unsigned)s_canvas_buffer_size,
                 (unsigned)(PAINT_HISTORY_STORAGE * sizeof(paint_stroke_t)));
        if (s_canvas_buffer != NULL) {
            heap_caps_free(s_canvas_buffer);
            s_canvas_buffer = NULL;
        }
        if (s_base_canvas_buffer != NULL) {
            heap_caps_free(s_base_canvas_buffer);
            s_base_canvas_buffer = NULL;
        }
        if (s_history != NULL) {
            heap_caps_free(s_history);
            s_history = NULL;
        }
        lv_obj_t *error = lv_label_create(screen);
        lv_label_set_text(error, "Canvas memory unavailable");
        lv_obj_set_style_text_color(error, lv_color_hex(0xFF6B6B), LV_PART_MAIN);
        lv_obj_center(error);
        return screen;
    }

    s_canvas = lv_canvas_create(screen);
    lv_canvas_set_buffer(s_canvas, s_canvas_buffer, CANVAS_WIDTH, CANVAS_HEIGHT,
                         LV_COLOR_FORMAT_RGB565);
    lv_obj_set_pos(s_canvas, 0, 0);
    lv_obj_set_size(s_canvas, CANVAS_WIDTH, CANVAS_HEIGHT);
    lv_obj_move_to_index(s_canvas, 0);
    lv_obj_add_flag(s_canvas, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_remove_flag(s_canvas, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(s_canvas, canvas_event_cb, LV_EVENT_ALL, NULL);
    lv_obj_add_event_cb(s_canvas, canvas_delete_cb, LV_EVENT_DELETE, NULL);
    clear_canvas();

    make_color_button(screen, 0x111820, 12);
    remember_control(lv_obj_get_child(screen, -1));
    make_color_button(screen, 0xEF4444, 43);
    remember_control(lv_obj_get_child(screen, -1));
    make_color_button(screen, 0x3B82F6, 74);
    remember_control(lv_obj_get_child(screen, -1));
    make_color_button(screen, 0x22C55E, 105);
    remember_control(lv_obj_get_child(screen, -1));
    make_color_button(screen, 0xF59E0B, 136);
    remember_control(lv_obj_get_child(screen, -1));

    remember_control(make_text_button(screen, "2", 190, 281, 34, width_cb, (void *)(uintptr_t)2));
    remember_control(make_text_button(screen, "5", 230, 281, 34, width_cb, (void *)(uintptr_t)5));
    remember_control(make_text_button(screen, "9", 270, 281, 34, width_cb, (void *)(uintptr_t)9));

    lv_obj_t *toggle = make_text_button(screen, "UI", 145, 7, 30, fullscreen_cb, NULL);
    lv_obj_set_size(toggle, 30, 24);
    lv_obj_set_style_bg_opa(toggle, 170, LV_PART_MAIN);
    return screen;
}


static void app_run(void)
{

    s_pen_color = lv_color_hex(0x111820);
    s_pen_width = 5;
    s_drawing = false;
    s_multitouch_blocked = false;
    s_stroke_release_timer = NULL;
    s_canvas = NULL;
    s_canvas_buffer = NULL;
    s_base_canvas_buffer = NULL;
    s_canvas_stride = 0;
    s_canvas_buffer_size = 0;
    s_history = NULL;
    s_history_count = 0;
    s_history_position = 0;
    s_current_stroke = NULL;
    s_current_stroke_overflow = false;
    s_control_count = 0;
    s_fullscreen = false;
    memset(&s_left_key, 0, sizeof(s_left_key));
    memset(&s_right_key, 0, sizeof(s_right_key));


    lv_indev_t *indev = lv_indev_get_next(NULL);
    while (indev != NULL && lv_indev_get_type(indev) != LV_INDEV_TYPE_POINTER) {
        indev = lv_indev_get_next(indev);
    }
    s_touch_read_timer = indev != NULL ? lv_indev_get_read_timer(indev) : NULL;
    if (s_touch_read_timer != NULL) {
        lv_timer_set_period(s_touch_read_timer, 10);
    }

    s_root = create_ui();
    if (s_canvas != NULL) {
        s_key_timer = lv_timer_create(key_timer_cb, KEY_SCAN_PERIOD_MS, NULL);
    }

}

static void app_close(void)
{
    cancel_pending_stroke_finish();
    if (s_drawing) {
        finish_stroke();
    }
    s_drawing = false;
    s_multitouch_blocked = false;
    if (s_key_timer != NULL) {
        lv_timer_delete(s_key_timer);
        s_key_timer = NULL;
    }
    if (s_touch_read_timer != NULL) {
        lv_timer_set_period(s_touch_read_timer, LV_DEF_REFR_PERIOD);
        s_touch_read_timer = NULL;
    }
}

static void app_resume(void)
{
    if (s_key_timer != NULL) {
        lv_timer_resume(s_key_timer);
    }
}

static void app_pause(void)
{
    cancel_pending_stroke_finish();
    if (s_drawing) {
        finish_stroke();
    }
    s_drawing = false;
    s_multitouch_blocked = false;
    if (s_key_timer != NULL) {
        lv_timer_pause(s_key_timer);
    }
}


bool app_touch_paint_open(lv_obj_t *parent,void (*back)(void *),void *context)
{
    s_parent=parent; s_back=back; s_context=context;
    app_run();
    if (!s_canvas) { app_touch_paint_close(); return false; }
    return true;
}
void app_touch_paint_close(void)
{
    app_close();
    if(s_root) { lv_obj_delete(s_root); s_root=NULL; }
    s_back=NULL; s_context=NULL;
}
void app_touch_paint_pause(void) { app_pause(); }
void app_touch_paint_resume(void) { app_resume(); }
