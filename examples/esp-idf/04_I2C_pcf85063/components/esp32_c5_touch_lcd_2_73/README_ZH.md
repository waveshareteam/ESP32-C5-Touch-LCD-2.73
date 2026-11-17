# C5 2.73 板级支持

[English](README.md) | [简体中文](README_ZH.md)

## 功能说明

为 ESP32-C5-Touch-LCD-2.73 提供共用 I²C/SPI、ILI9488 显示、GT911 触摸、按键、传感器、RTC、电池 ADC、SD 存储和 Wi-Fi 硬件接口。此 BSP 与出厂程序使用的板级支持一致。

## 硬件准备

ESP32-C5-Touch-LCD-2.73，32 MB Flash、8 MB PSRAM。引脚及应用层接口定义位于 `include/bsp/`。

## 运行方法

编译所属示例或出厂工程；本目录是组件，不是独立工程。显示示例调用 `bsp_display_start()`，完整出厂启动调用 `bsp_init()`；在 `bsp_display_lock()` 保护下创建界面，首屏准备完成后调用 `bsp_display_show()`。

## 预期现象

应用通过 `bsp/esp-bsp.h` 访问板载硬件。IO 扩展器读写串行化，SD 租约阻止文件使用期间卸载卡。电池采样返回电压，不代表已验证的剩余电量百分比。

## 常见问题

从串口日志检查各外设的初始化及读取结果。RTC 日历与网络同步的系统时间独立，只有应用主动写入才会同步 RTC。请勿替换成其他开发板的引脚配置。
