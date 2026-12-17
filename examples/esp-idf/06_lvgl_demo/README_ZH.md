# LVGL 显示与触摸

[English](README.md) | [简体中文](README_ZH.md)

## 功能说明

在液晶上运行 LVGL 9.5.0 控件演示，并使用 GT911 触摸操作。

## 硬件准备

ESP32-C5-Touch-LCD-2.73。开发板和 USB 数据线。

## 运行方法

1. 按照 [ESP-IDF 入门指南](../README_ZH.md)配置环境，在 ESP-IDF v5.5.4 终端打开本项目。
2. 执行 `idf.py build`，再执行 `idf.py flash monitor`。
3. 点击控件，并拖动或滑动操作界面。

## 预期现象

屏幕点亮，控件页、按钮和滑条响应触摸。C5 BSP 使用 PSRAM 中的局部绘制缓冲区。

## 常见问题

LVGL 绘制 RGB565，ILI9488 驱动转换为 RGB666 传输；不要单独修改像素字节序。

请使用随示例提供的 LVGL 版本和配置。触摸使用板载 GT911 驱动及 320 × 320 原始坐标。

引脚定义请参阅[板级配置](components/esp32_c5_touch_lcd_2_73/include/bsp/esp32_c5_touch_lcd_2_73.h)。
