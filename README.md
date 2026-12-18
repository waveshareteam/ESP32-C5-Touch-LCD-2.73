<div align="center">
  <h1>ESP32-C5-Touch-LCD-2.73</h1>
  <p><strong>ESP32-C5 development board with a 2.73-inch 320 × 320 touch LCD</strong></p>
  <p><strong>English</strong> | <a href="README_ZH.md">简体中文</a></p>
  <p>
    <a href="https://github.com/waveshareteam/ESP32-C5-Touch-LCD-2.73/actions/workflows/build.yml"><img alt="Build" src="https://github.com/waveshareteam/ESP32-C5-Touch-LCD-2.73/actions/workflows/build.yml/badge.svg"></a>
    <a href="https://github.com/waveshareteam/ESP32-C5-Touch-LCD-2.73/releases/latest"><img alt="Latest Release" src="https://img.shields.io/github/v/release/waveshareteam/ESP32-C5-Touch-LCD-2.73"></a>
    <a href="LICENSE"><img alt="License" src="https://img.shields.io/github/license/waveshareteam/ESP32-C5-Touch-LCD-2.73"></a>
  </p>
  <p>
    <a href="https://www.waveshare.net/shop/ESP32-C5-Touch-LCD-2.73.htm">🛒 Product</a> &middot;
    <a href="firmware/README.md">📦 Firmware</a> &middot;
    <a href="examples/esp-idf/">🧩 ESP-IDF</a> &middot;
    <a href="examples/arduino/">🔧 Arduino</a> &middot;
    <a href="https://docs.waveshare.com/ESP32-C5-Touch-LCD-2.73/">📖 Documentation</a>
  </p>
  <p><img src="docs/images/esp32-c5-touch-lcd-2.73.jpg" alt="ESP32-C5-Touch-LCD-2.73 development board" width="500"></p>
</div>

---

## ✨ Overview

This repository provides ESP-IDF and Arduino examples, factory firmware and hardware resources for the ESP32-C5-Touch-LCD-2.73. Each framework includes seven matching peripheral examples. The factory firmware offers a touch desktop with 12 applications, including photos, weather, an electronic badge, a digital clock and peripheral tests.

| Item | Device / Interface |
| --- | --- |
| MCU | ESP32-C5 |
| Memory | 32 MB Flash, 8 MB PSRAM |
| Display | 2.73-inch, 320 × 320, ILI9488, SPI |
| Touch | GT911, I²C |
| Sensors | QMI8658 6-axis IMU, SHTC3 temperature and humidity sensor |
| RTC | PCF85063A |
| IO expander | CH32V006 |
| Memory card | microSD, SPI |
| Wireless | 2.4 GHz / 5 GHz dual-band Wi-Fi 6, Bluetooth 5 (LE) |

## 📦 Quick Start

1. Download the complete factory firmware BIN from [firmware](firmware/).
2. Connect the board with a USB data cable and follow the [flashing instructions](firmware/README.md) to flash it at `0x0`.
3. Restart the board to view the desktop. Swipe left or right to change pages and tap an icon to open an application.
4. Follow the [factory firmware guide](examples/factory/README.md) to set up Wi-Fi, prepare a microSD card and try the applications.

Factory application source is available in [examples/factory](examples/factory/). To develop your own application, select an example below and follow its README.

## 🧪 Examples

### ESP-IDF

| Example | Function |
| --- | --- |
| [01_exio](examples/esp-idf/01_exio/README.md) | Control eleven EXIO outputs |
| [02_I2C_qmi8658](examples/esp-idf/02_I2C_qmi8658/README.md) | Display 6-axis IMU data |
| [03_SD_Card](examples/esp-idf/03_SD_Card/README.md) | microSD read/write verification |
| [04_I2C_pcf85063](examples/esp-idf/04_I2C_pcf85063/README.md) | RTC clock and Beijing time synchronization |
| [05_shtc3](examples/esp-idf/05_shtc3/README.md) | Display temperature and humidity |
| [06_lvgl_demo](examples/esp-idf/06_lvgl_demo/README.md) | LVGL display and touch |
| [07_battery_voltage](examples/esp-idf/07_battery_voltage/README.md) | Battery voltage with eight-sample averaging |

### Arduino

| Example | Function |
| --- | --- |
| [01_exio](examples/arduino/examples/01_exio/README.md) | Control eleven EXIO outputs |
| [02_I2C_qmi8658](examples/arduino/examples/02_I2C_qmi8658/README.md) | Display 6-axis IMU data |
| [03_SD_Card](examples/arduino/examples/03_SD_Card/README.md) | microSD read/write verification |
| [04_I2C_pcf85063](examples/arduino/examples/04_I2C_pcf85063/README.md) | RTC clock and Beijing time synchronization |
| [05_shtc3](examples/arduino/examples/05_shtc3/README.md) | Display temperature and humidity |
| [06_lvgl_demo](examples/arduino/examples/06_lvgl_demo/README.md) | LVGL display and touch |
| [07_battery_voltage](examples/arduino/examples/07_battery_voltage/README.md) | Battery voltage with eight-sample averaging |

Shared Arduino libraries are in [examples/arduino/libraries](examples/arduino/libraries/). All sketches use the same board configuration and LVGL 8.4.0.

## 🛠️ Development Environment

| Framework | Version | Examples |
| --- | --- | ---: |
| ESP-IDF | v5.5.4 | 7 |
| Arduino-ESP32 | 3.3.12 | 7 |

Versions and board options are defined in [.github/product.json](.github/product.json). Follow the [ESP-IDF](examples/esp-idf/README.md) or [Arduino](examples/arduino/README.md) guide to set up the environment. The factory application uses ESP-IDF v5.5.4; IDF uses LVGL 9.5.0, while Arduino uses LVGL 8.4.0.

## 📚 Resources

- [Schematic (PDF)](hardware/schematic/ESP32-C5-Touch-LCD-2.73-Schematic.pdf)
- [Dimensions (PDF)](hardware/mechanical/ESP32-C5-Touch-LCD-2.73.pdf)
- [Dimensions (DXF)](hardware/mechanical/ESP32-C5-Touch-LCD-2.73.dxf)
- [3D model (STEP)](hardware/mechanical/ESP32-C5-Touch-LCD-2.73.stp)
- [Official product page](https://www.waveshare.net/shop/ESP32-C5-Touch-LCD-2.73.htm)
- [Gitee repository](https://gitee.com/waveshare/esp32-c5-touch-lcd-2.73)
- [Wiki documentation](https://docs.waveshare.com/ESP32-C5-Touch-LCD-2.73/)
- [ESP-IDF examples](examples/esp-idf/)
- [Arduino examples](examples/arduino/)

## 🤝 Support

- For examples or repository issues, [open an Issue](https://github.com/waveshareteam/ESP32-C5-Touch-LCD-2.73/issues).
- For product usage and hardware questions, contact [Waveshare technical support](https://service.waveshare.com/).

## 📄 License

First-party examples are licensed under Apache License 2.0; see [LICENSE](LICENSE). Third-party components retain their own licenses.
