# Board IO

[English](board-io.md) | [简体中文](board-io_ZH.md)

These examples target ESP32-C5-Touch-LCD-2.73 with **32 MB Flash and 8 MB PSRAM**. IDF uses the factory C5 BSP; Arduino uses the same pin assignments.

| Function | Connection |
| --- | --- |
| I²C | SDA GPIO27, SCL GPIO26, 400 kHz |
| Shared LCD/SD SPI | SCLK GPIO6, MOSI GPIO7, MISO GPIO5 |
| ILI9488 LCD | CS GPIO8, DC GPIO4; 320 × 320 |
| microSD | CS GPIO9 |
| CH32V006 IO expander | I²C address 0x24 |
| LCD / touch reset | BSP uses EXIO0 / EXIO1 |
| Backlight PWM | Register 0x05 |
| GT911 touch | Probe 0x5D, then 0x14; polled input |
| Charging signal | EXIO3, input |
| BOOT / LEFT / RIGHT | GPIO28 / GPIO2 / GPIO3 |
| Factory PinsTest GPIO | GPIO23, 24, 25, 28 |
| EXIO test outputs | EXIO4–EXIO14, eleven outputs |

## IO Expander and Battery Sampling

Mode register 0x02 and output register 0x03 use **16-bit little-endian values**. Direction mask 0xFFF7 keeps EXIO3 as an input. The EXIO demo drives EXIO4–14 LOW at startup and provides eleven independent touchscreen controls and ALL LOW. Reset, backlight and charging functions are preserved.

Backlight PWM retains the factory BSP's 97% upper limit. Battery ADC register 0x06 returns a 12-bit reading; eight samples are averaged using `voltage = ADC × 3.3 / 4095 × 3`. This reading does not independently establish battery presence, charging state or remaining capacity.

## Display Format and Shared Libraries

LVGL renders RGB565 pixels; the ILI9488 driver converts them to RGB666 for transfer. Do not change image/UI byte order merely to match the LCD transfer depth.

IDF uses LVGL 9.5.0 and includes the C5 BSP in each project. Arduino uses LVGL 8.4.0 with `LV_COLOR_DEPTH=16` and `LV_COLOR_16_SWAP=0`; shared pins are defined in [pin_config.h](../examples/arduino/libraries/board_config/src/pin_config.h). Match the graphics buffer format before reusing code between these integrations.
