# 板级 IO

[English](board-io.md) | [简体中文](board-io_ZH.md)

本套示例适用于 ESP32-C5-Touch-LCD-2.73，实物为 **32 MB Flash、8 MB PSRAM**。IDF 使用出厂工程的 C5 BSP；Arduino 引脚与该 BSP 保持一致。

| 功能 | 连接 |
| --- | --- |
| I²C | SDA GPIO27、SCL GPIO26，400 kHz |
| LCD / SD 共用 SPI | SCLK GPIO6、MOSI GPIO7、MISO GPIO5 |
| ILI9488 LCD | CS GPIO8、DC GPIO4；320 × 320 |
| microSD | CS GPIO9 |
| CH32V006 IO 扩展 | I²C 地址 0x24 |
| LCD / 触摸复位 | BSP 使用 EXIO0 / EXIO1 |
| 背光 PWM | 寄存器 0x05 |
| GT911 触摸 | 依次探测 0x5D、0x14，轮询读点 |
| 充电信号 | EXIO3 输入 |
| BOOT / LEFT / RIGHT | GPIO28 / GPIO2 / GPIO3 |
| 出厂 PinsTest GPIO | GPIO23、24、25、28 |
| EXIO 测试输出 | EXIO4–EXIO14，共 11 路 |

## IO 扩展与电池采样

方向寄存器 0x02 和输出寄存器 0x03 使用 **16 位小端**。方向掩码为 0xFFF7，EXIO3 保持输入。EXIO 示例启动时将 EXIO4–14 置低，屏幕分别控制 11 路输出，ALL LOW 将它们全部置低；保留复位、背光和充电检测功能。

背光 PWM 沿用出厂 BSP 的 97% 上限。电池 ADC 寄存器 0x06 返回 12 位数据，平均 8 次采样，计算式为 `电压 = ADC × 3.3 / 4095 × 3`。电压读数不单独代表电池是否接入、充电状态或剩余百分比。

## 显示格式与共用库

LVGL 绘制 RGB565，ILI9488 驱动将像素转换为 RGB666 传输。不要因为 LCD 的传输位深而单独修改图片或界面的像素字节序。

IDF 使用 LVGL 9.5.0，各工程包含 C5 BSP。Arduino 使用 LVGL 8.4.0，`LV_COLOR_DEPTH=16`、`LV_COLOR_16_SWAP=0`；共用引脚定义位于 [pin_config.h](../examples/arduino/libraries/board_config/src/pin_config.h)。两套图形接口的缓冲区格式不同，不能直接互换。
