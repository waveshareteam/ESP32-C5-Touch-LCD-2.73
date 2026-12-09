<div align="center">
  <h1>ESP32-C5-Touch-LCD-2.73</h1>
  <p><strong>ESP32-C5 开发板，配备 2.73 英寸 320 × 320 触摸液晶屏</strong></p>
  <p><a href="README.md">English</a> | <strong>简体中文</strong></p>
  <p><a href="examples/esp-idf/">🧩 ESP-IDF</a> &middot; <a href="examples/arduino/examples/">🔧 Arduino</a> &middot; <a href="examples/factory/README_ZH.md">出厂程序</a></p>
</div>

---

## ✨ 概述

本仓库提供 ESP32-C5-Touch-LCD-2.73 的 ESP-IDF、Arduino 示例和出厂桌面源码。7 个独立示例均在液晶屏上显示测试数据或结果，两个框架的编号和外设功能一致。

| 项目 | 配置 |
| --- | --- |
| 主控 | ESP32-C5 |
| 存储 | 32 MB Flash、8 MB PSRAM |
| 显示 | 2.73 英寸 320 × 320 LCD，ILI9488 |
| 触摸 | GT911，I²C |
| 传感器 | QMI8658 IMU、SHTC3 温湿度 |
| 时钟 | PCF85063A RTC |
| IO 扩展 | CH32V006，I²C 地址 0x24 |
| 无线 | 2.4 GHz / 5 GHz Wi-Fi |

## 📦 快速开始

1. 下载并解压完整仓库。
2. 按 [ESP-IDF 入门指南](docs/getting-started-idf_ZH.md) 或 [Arduino 入门指南](docs/getting-started-arduino_ZH.md) 配置环境。
3. 打开下表中的单个示例，按该示例说明编译并烧录。
4. 复位后查看屏幕结果；出厂桌面请编译 [factory 工程](examples/factory/README_ZH.md)。

## 🧪 示例

### ESP-IDF

| 示例 | 功能 |
| --- | --- |
| [01_exio](examples/esp-idf/01_exio/README_ZH.md) | 11 路 EXIO 输出 |
| [02_I2C_qmi8658](examples/esp-idf/02_I2C_qmi8658/README_ZH.md) | 六轴 IMU 数据 |
| [03_SD_Card](examples/esp-idf/03_SD_Card/README_ZH.md) | microSD 读写校验 |
| [04_I2C_pcf85063](examples/esp-idf/04_I2C_pcf85063/README_ZH.md) | RTC 时钟与北京时间同步 |
| [05_shtc3](examples/esp-idf/05_shtc3/README_ZH.md) | 温湿度数据 |
| [06_lvgl_demo](examples/esp-idf/06_lvgl_demo/README_ZH.md) | LVGL 显示与触摸 |
| [07_battery_voltage](examples/esp-idf/07_battery_voltage/README_ZH.md) | 电池电压与 8 次采样平均 |

### Arduino

| 示例 | 功能 |
| --- | --- |
| [01_exio](examples/arduino/examples/01_exio/README_ZH.md) | 11 路 EXIO 输出 |
| [02_I2C_qmi8658](examples/arduino/examples/02_I2C_qmi8658/README_ZH.md) | 六轴 IMU 数据 |
| [03_SD_Card](examples/arduino/examples/03_SD_Card/README_ZH.md) | microSD 读写校验 |
| [04_I2C_pcf85063](examples/arduino/examples/04_I2C_pcf85063/README_ZH.md) | RTC 时钟与北京时间同步 |
| [05_shtc3](examples/arduino/examples/05_shtc3/README_ZH.md) | 温湿度数据 |
| [06_lvgl_demo](examples/arduino/examples/06_lvgl_demo/README_ZH.md) | LVGL 显示与触摸 |
| [07_battery_voltage](examples/arduino/examples/07_battery_voltage/README_ZH.md) | 电池电压与 8 次采样平均 |

## 🛠️ 开发环境

| 框架 / 库 | 版本 | 用途 |
| --- | --- | --- |
| ESP-IDF | v5.5.4 | 7 个独立示例及出厂程序 |
| Arduino-ESP32 | 3.3.12 | 7 个独立示例 |
| LVGL（IDF / Arduino） | 9.5.0 / 8.4.0 | 显示与触摸界面 |
| SensorLib（Arduino） | 0.3.1 | QMI8658 |

Arduino 选择 **ESP32C5 Dev Module、16 MB Flash、QIO、PSRAM Enabled、16M Flash (3MB APP/9.9MB FATFS)、USB CDC On Boot Enabled**。当前 Arduino 核心的 C5 菜单最高提供 16 MB，因此示例使用前 16 MB；IDF 按实物的 32 MB Flash 和 8 MB PSRAM 配置。

## 📚 资料

- [ESP-IDF 入门](docs/getting-started-idf_ZH.md)
- [Arduino 入门](docs/getting-started-arduino_ZH.md)
- [出厂桌面使用说明](examples/factory/README_ZH.md)
- [板级 IO 与显示格式](docs/board-io_ZH.md)
- [BSP 引脚定义](examples/factory/components/esp32_c5_touch_lcd_2_73/include/bsp/esp32_c5_touch_lcd_2_73.h)

## 🤝 支持

- 示例或仓库问题：请[提交 Issue](https://github.com/waveshareteam/ESP32-C5-Touch-LCD-2.73/issues)。
- 产品使用、硬件和订单问题：请联系 [Waveshare 技术支持](https://service.waveshare.com/)。

## 📄 许可证

Apache License 2.0，见 [LICENSE](LICENSE)；第三方组件保留各自的许可证。
