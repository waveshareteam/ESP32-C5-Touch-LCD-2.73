<div align="center">
  <h1>ESP32-C5-Touch-LCD-2.73</h1>
  <p><strong>ESP32-C5 开发板，配备 2.73 英寸 320 × 320 触摸液晶屏</strong></p>
  <p><a href="README.md">English</a> | <strong>简体中文</strong></p>
  <p>
    <a href="https://github.com/waveshareteam/ESP32-C5-Touch-LCD-2.73/actions/workflows/build.yml"><img alt="Build" src="https://github.com/waveshareteam/ESP32-C5-Touch-LCD-2.73/actions/workflows/build.yml/badge.svg"></a>
    <a href="https://github.com/waveshareteam/ESP32-C5-Touch-LCD-2.73/releases/latest"><img alt="Latest Release" src="https://img.shields.io/github/v/release/waveshareteam/ESP32-C5-Touch-LCD-2.73"></a>
    <a href="LICENSE"><img alt="License" src="https://img.shields.io/github/license/waveshareteam/ESP32-C5-Touch-LCD-2.73"></a>
  </p>
  <p>
    <a href="https://www.waveshare.net/shop/ESP32-C5-Touch-LCD-2.73.htm">🛒 产品</a> &middot;
    <a href="firmware/README_ZH.md">📦 固件</a> &middot;
    <a href="examples/esp-idf/">🧩 ESP-IDF</a> &middot;
    <a href="examples/arduino/">🔧 Arduino</a> &middot;
    <a href="https://docs.waveshare.net/ESP32-C5-Touch-LCD-2.73/">📖 文档</a>
  </p>
  <p><img src="docs/images/esp32-c5-touch-lcd-2.73.jpg" alt="ESP32-C5-Touch-LCD-2.73 开发板" width="500"></p>
</div>

---

## ✨ 概述

本仓库提供 ESP32-C5-Touch-LCD-2.73 的 ESP-IDF、Arduino 示例、出厂固件和硬件资料。两套框架各提供 7 个对应的外设示例；出厂固件提供触摸桌面，包含相册、天气、电子徽章、电子时钟和外设测试等 12 个应用。

| 项目 | 器件 / 接口 |
| --- | --- |
| 主控 | ESP32-C5 |
| 存储 | 32 MB Flash、8 MB PSRAM |
| 显示 | 2.73 英寸，320 × 320，ILI9488，SPI |
| 触摸 | GT911，I²C |
| 传感器 | QMI8658 六轴 IMU、SHTC3 温湿度传感器 |
| RTC | PCF85063A |
| IO 扩展 | CH32V006 |
| 存储卡 | microSD，SPI |
| 无线 | 2.4 GHz / 5 GHz 双频 Wi-Fi 6、蓝牙 5（LE） |

## 📦 快速开始

1. 在 [firmware](firmware/) 目录下载完整出厂固件 BIN。
2. 使用 USB 数据线连接开发板，按[烧录说明](firmware/README_ZH.md)从 `0x0` 烧录。
3. 重新上电后查看桌面，左右滑动切换页面，点击图标打开应用。
4. 按照[出厂固件使用说明](examples/factory/README_ZH.md)完成配网、准备 SD 卡并体验各应用。

出厂应用源码位于 [examples/factory](examples/factory/README_ZH.md)。自行开发时，选择下方示例并按对应 README 编译烧录。

## 🧪 示例

### ESP-IDF

| 示例 | 功能 |
| --- | --- |
| [01_exio](examples/esp-idf/01_exio/README_ZH.md) | 11 路 EXIO 输出控制 |
| [02_I2C_qmi8658](examples/esp-idf/02_I2C_qmi8658/README_ZH.md) | 六轴 IMU 数据显示 |
| [03_SD_Card](examples/esp-idf/03_SD_Card/README_ZH.md) | microSD 读写校验 |
| [04_I2C_pcf85063](examples/esp-idf/04_I2C_pcf85063/README_ZH.md) | RTC 时钟与北京时间同步 |
| [05_shtc3](examples/esp-idf/05_shtc3/README_ZH.md) | 温湿度数据显示 |
| [06_lvgl_demo](examples/esp-idf/06_lvgl_demo/README_ZH.md) | LVGL 显示与触摸 |
| [07_battery_voltage](examples/esp-idf/07_battery_voltage/README_ZH.md) | 电池电压与 8 次采样平均 |

### Arduino

| 示例 | 功能 |
| --- | --- |
| [01_exio](examples/arduino/examples/01_exio/README_ZH.md) | 11 路 EXIO 输出控制 |
| [02_I2C_qmi8658](examples/arduino/examples/02_I2C_qmi8658/README_ZH.md) | 六轴 IMU 数据显示 |
| [03_SD_Card](examples/arduino/examples/03_SD_Card/README_ZH.md) | microSD 读写校验 |
| [04_I2C_pcf85063](examples/arduino/examples/04_I2C_pcf85063/README_ZH.md) | RTC 时钟与北京时间同步 |
| [05_shtc3](examples/arduino/examples/05_shtc3/README_ZH.md) | 温湿度数据显示 |
| [06_lvgl_demo](examples/arduino/examples/06_lvgl_demo/README_ZH.md) | LVGL 显示与触摸 |
| [07_battery_voltage](examples/arduino/examples/07_battery_voltage/README_ZH.md) | 电池电压与 8 次采样平均 |

Arduino 公共库位于 [examples/arduino/libraries](examples/arduino/libraries/)，所有草图共用板级配置和 LVGL 8.4.0。

## 🛠️ 开发环境

| 框架 | 版本 | 示例数 |
| --- | --- | ---: |
| ESP-IDF | v5.5.4 | 7 |
| Arduino-ESP32 | 3.3.12 | 7 |

版本与开发板参数见 [.github/product.json](.github/product.json)。环境配置分别见 [ESP-IDF](examples/esp-idf/README_ZH.md) 和 [Arduino](examples/arduino/README_ZH.md) 说明。出厂程序使用 ESP-IDF v5.5.4；IDF 使用 LVGL 9.5.0，Arduino 使用 LVGL 8.4.0。

## 📚 资料

- [原理图（PDF）](hardware/schematic/ESP32-C5-Touch-LCD-2.73-Schematic.pdf)
- [尺寸图（PDF）](hardware/mechanical/ESP32-C5-Touch-LCD-2.73.pdf)
- [尺寸图（DXF）](hardware/mechanical/ESP32-C5-Touch-LCD-2.73.dxf)
- [3D 模型（STEP）](hardware/mechanical/ESP32-C5-Touch-LCD-2.73.stp)
- [官方商品页](https://www.waveshare.net/shop/ESP32-C5-Touch-LCD-2.73.htm)
- [Gitee 仓库](https://gitee.com/waveshare/esp32-c5-touch-lcd-2.73)
- [Wiki 文档](https://docs.waveshare.net/ESP32-C5-Touch-LCD-2.73/)
- [ESP-IDF 示例](examples/esp-idf/README_ZH.md)
- [Arduino 示例](examples/arduino/README_ZH.md)

## 🤝 支持

- 示例或仓库问题：请[提交 Issue](https://gitee.com/waveshare/esp32-c5-touch-lcd-2.73/issues)。
- 产品使用及硬件问题：请联系[微雪技术支持](https://docs.waveshare.net/ESP32-C5-Touch-LCD-2.73/Technical-Support/)。

## 📄 许可证

第一方示例采用 Apache License 2.0，详见 [LICENSE](LICENSE)；第三方组件保留各自的许可证。
