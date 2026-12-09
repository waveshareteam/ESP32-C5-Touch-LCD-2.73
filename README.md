<div align="center">
  <h1>ESP32-C5-Touch-LCD-2.73</h1>
  <p><strong>ESP32-C5 development board with a 2.73-inch 320 × 320 touch LCD</strong></p>
  <p><strong>English</strong> | <a href="README_ZH.md">简体中文</a></p>
  <p><a href="examples/esp-idf/">🧩 ESP-IDF</a> &middot; <a href="examples/arduino/examples/">🔧 Arduino</a> &middot; <a href="examples/factory/README.md">Factory Application</a></p>
</div>

---

## ✨ Overview

This repository provides ESP-IDF and Arduino examples and the factory desktop source for ESP32-C5-Touch-LCD-2.73. All seven standalone examples display their data or results on the LCD; both frameworks use the same numbering and peripheral functions.

| Feature | Configuration |
| --- | --- |
| MCU | ESP32-C5 |
| Memory | 32 MB Flash; 8 MB PSRAM |
| Display | 2.73-inch 320 × 320 LCD, ILI9488 |
| Touch | GT911, I²C |
| Sensors | QMI8658 IMU, SHTC3 temperature/humidity |
| Clock | PCF85063A RTC |
| IO expander | CH32V006, I²C address 0x24 |
| Wireless | 2.4 GHz / 5 GHz Wi-Fi |

## 📦 Quick Start

1. Download and extract the complete repository.
2. Prepare the environment using the [ESP-IDF guide](docs/getting-started-idf.md) or [Arduino guide](docs/getting-started-arduino.md).
3. Open one example from the table below, then follow its build and upload instructions.
4. Reset the board and observe the LCD. For the touch desktop, build the [factory application](examples/factory/README.md).

## 🧪 Examples

### ESP-IDF

| Example | Feature |
| --- | --- |
| [01_exio](examples/esp-idf/01_exio/README.md) | 11 EXIO outputs |
| [02_I2C_qmi8658](examples/esp-idf/02_I2C_qmi8658/README.md) | Six-axis IMU readings |
| [03_SD_Card](examples/esp-idf/03_SD_Card/README.md) | microSD read/write verification |
| [04_I2C_pcf85063](examples/esp-idf/04_I2C_pcf85063/README.md) | RTC clock and Beijing network time |
| [05_shtc3](examples/esp-idf/05_shtc3/README.md) | Temperature and humidity |
| [06_lvgl_demo](examples/esp-idf/06_lvgl_demo/README.md) | LVGL display and touch |
| [07_battery_voltage](examples/esp-idf/07_battery_voltage/README.md) | Battery voltage and eight-sample averaging |

### Arduino

| Example | Feature |
| --- | --- |
| [01_exio](examples/arduino/examples/01_exio/README.md) | 11 EXIO outputs |
| [02_I2C_qmi8658](examples/arduino/examples/02_I2C_qmi8658/README.md) | Six-axis IMU readings |
| [03_SD_Card](examples/arduino/examples/03_SD_Card/README.md) | microSD read/write verification |
| [04_I2C_pcf85063](examples/arduino/examples/04_I2C_pcf85063/README.md) | RTC clock and Beijing network time |
| [05_shtc3](examples/arduino/examples/05_shtc3/README.md) | Temperature and humidity |
| [06_lvgl_demo](examples/arduino/examples/06_lvgl_demo/README.md) | LVGL display and touch |
| [07_battery_voltage](examples/arduino/examples/07_battery_voltage/README.md) | Battery voltage and eight-sample averaging |

## 🛠️ Development Environment

| Framework / library | Version | Use |
| --- | --- | --- |
| ESP-IDF | v5.5.4 | 7 standalone examples and factory application |
| Arduino-ESP32 | 3.3.12 | 7 standalone examples |
| LVGL (IDF / Arduino) | 9.5.0 / 8.4.0 | Display and touch interfaces |
| SensorLib (Arduino) | 0.3.1 | QMI8658 |

Arduino uses **ESP32C5 Dev Module, 16 MB Flash, QIO, PSRAM Enabled, 16M Flash (3MB APP/9.9MB FATFS), USB CDC On Boot Enabled**. The current Arduino core exposes a maximum 16 MB Flash option for C5, so these examples use the first 16 MB. IDF uses the board's 32 MB Flash and 8 MB PSRAM configuration.

## 📚 Resources

- [ESP-IDF first use](docs/getting-started-idf.md)
- [Arduino first use](docs/getting-started-arduino.md)
- [Factory desktop guide](examples/factory/README.md)
- [Board IO and display format](docs/board-io.md)
- [BSP pin definitions](examples/factory/components/esp32_c5_touch_lcd_2_73/include/bsp/esp32_c5_touch_lcd_2_73.h)

## 🤝 Support

- Example or repository problems: [open an issue](https://github.com/waveshareteam/ESP32-C5-Touch-LCD-2.73/issues).
- Product usage, hardware or order questions: [Waveshare support](https://service.waveshare.com/).

## 📄 License

Apache License 2.0. See [LICENSE](LICENSE); bundled third-party components retain their own license notices.
