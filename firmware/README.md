# ESP32-C5-Touch-LCD-2.73 Factory Firmware

[English](README.md) | [简体中文](README_ZH.md)

For ESP32-C5-Touch-LCD-2.73 (ESP32-C5, 32 MB Flash). The BIN is a complete merged factory image to flash at `0x0`. The date in the filename identifies the version. Use it to restore the factory touch desktop after running Arduino or ESP-IDF examples.

| File | Purpose | Flash address |
| --- | --- | --- |
| [ESP32-C5-Touch-LCD-2.73_FactoryOnly_20261123.bin](ESP32-C5-Touch-LCD-2.73_FactoryOnly_20261123.bin) | **Recommended.** Restore the 320 × 320 touch desktop with 12 apps. | `0x0` |

## Version 20261123 features

- **Desktop and hardware tests:** four icons per page, display color test, touch drawing, button and GPIO tests, RTC, six-axis IMU and temperature/humidity readings, plus a gravity ball app.
- **Photos and Badge:** Photos displays JPG/JPEG files from `/photo` on a FAT32 microSD card. Badge accepts images uploaded from a phone through the board's web page and stores six image slots in internal Flash; no SD card is needed for Badge.
- **Wi-Fi, weather and clock:** connect to 2.4 GHz or 5 GHz Wi-Fi for weather and time synchronization. Watch starts from the onboard RTC, synchronizes Beijing time (UTC+8) when online, and writes it back to the RTC.
- **Settings and games:** adjust brightness, check Wi-Fi and SD information, or play 2048.

For app controls, Wi-Fi setup and SD card preparation, see the [factory desktop user guide](../examples/factory/README.md#desktop-controls).

## Flash from Windows

1. Connect the board using a USB data cable. Open [Espressif Flash Download Tool](https://www.espressif.com/en/support/download/other-tools) and select **ESP32-C5**.
2. Select the downloaded BIN, enable its row, and enter `0x0` as the address. Select the board's serial port.
3. Click **START**. When the tool shows **FINISH**, press **RESET** on the board.

If the tool remains at **Connecting**, hold **BOOT**, press and release **RESET**, and then release **BOOT**. Select the board's serial port again if it changes.

## Flash with esptool

Install esptool with `python -m pip install esptool`. Open a terminal in the folder containing the BIN and replace `COMx` with the board's serial port.

```sh
python -m esptool --chip esp32c5 --port COMx write-flash 0x0 "ESP32-C5-Touch-LCD-2.73_FactoryOnly_20261123.bin"
```

## After reset

The board displays the 320 × 320 factory desktop. Swipe left or right to change pages. Draw a line in **Touch Test** to check touch input or open **Sensor** to view onboard readings.
