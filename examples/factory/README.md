# Factory Desktop

[English](README.md) | [简体中文](README_ZH.md)

The factory application provides a 320 × 320 touch desktop for ESP32-C5-Touch-LCD-2.73. It includes display, touch, button, GPIO and sensor tests, plus photos, weather and 2048.

## Prepare the Board

Use a USB data cable. A FAT32 microSD card is needed only for the photo browser and SD information. Connect a compatible battery to test its voltage. Onboard sensors need no additional wiring.

## Build and Upload

Follow the [ESP-IDF setup guide](../../docs/getting-started-idf.md), then open this `factory` directory in an ESP-IDF v5.5.4 terminal:

```sh
idf.py build
idf.py -p PORT flash monitor
```

Replace `PORT` with the connected board's port. Close any other serial monitor before uploading. The project selects ESP32-C5, 32 MB Flash and PSRAM automatically. Its serial console uses USB Serial/JTAG at 115200 baud. Press RESET after uploading; use **Ctrl+]** to leave the monitor.

If uploading remains at Connecting, hold BOOT, press and release RESET, then release BOOT and retry. Flashing this project replaces the currently running application.

## Desktop Controls

The desktop shows four icons per page. Swipe horizontally to switch pages and tap an icon to open it. In most applications, swipe up from the bottom center to return. Display Test exits on a double tap; Touch Test has its own top-left back arrow.

| Application | How to use it |
| --- | --- |
| Display Test | Red, green, blue, yellow and white fill the screen in sequence, one second per color. Check for missing pixels, lines and abnormal colors. Double-tap to return. |
| Settings | Adjust and save brightness; view Wi-Fi, SD card and device information. |
| Touch Test | Draw on the original canvas. Select five colors and three brush widths; clear the canvas or hide/show the controls. LEFT undoes and RIGHT redoes. Multiple fingers do not draw. Use the back arrow to leave. |
| GravityBall | Keep the board level for calibration, then tilt it to move the ball. BOOT recalibrates. |
| Photos | Browse JPG/JPEG files in `/photo` on the SD card. Swipe left/right to change pictures. Images retain their aspect ratio; 320 × 320 square images fill the display. |
| Weather | Connect Wi-Fi with Internet access, then view current weather and use refresh when needed. |
| Sensor | View the PCF85063A RTC calendar, QMI8658 acceleration/angular velocity and SHTC3 temperature/humidity. |
| 2048 | Swipe to move and merge tiles. New Game restarts the game. |
| Button Test | Press and release BOOT, LEFT and RIGHT. Check live states, sequences and counts. |
| PinsTest | Toggle GPIO23/24/25/28 and EXIO4–14 HIGH/LOW. Exposed MCU test pins return to inputs when leaving. |

## Connect Wi-Fi

1. The demonstration defaults are SSID **weather-wifi**, password **12345678**. Saved user credentials take priority.
2. To use another network, open **Settings → Wi-Fi setup** and follow the displayed hotspot name and QR code.
3. Join the device's setup hotspot with password **12345678**, then open **http://192.168.4.1** in a browser. Keep the phone on this hotspot even if it reports no Internet.
4. Enter your router SSID and password. Saved credentials are reused after restart. The C5 configuration supports 2.4 GHz and 5 GHz Wi-Fi.

The desktop system clock synchronizes over the network. The Sensor application's hardware RTC calendar is independent of that system clock. See the standalone [RTC example](../esp-idf/04_I2C_pcf85063/README.md) to synchronize Beijing time into the hardware RTC.

## SD Card and Photos

Format the card as FAT32 on a computer and create a `/photo` directory at its root. Copy ordinary JPG/JPEG images into it, insert the card and restart or refresh SD information in Settings. For an initial display check, use a 320 × 320 image.

The application does not automatically format the SD card or erase saved settings. A missing card prevents photo browsing but does not prevent the desktop from starting.

## Check the Peripherals

In Button Test, each complete press/release should update the corresponding state and count. In PinsTest, measure commanded output levels against GND with a multimeter; the screen does not perform electrical loopback verification. Disconnect external loads before testing outputs.

The battery reading is calculated from ADC voltage; USB power alone can also produce a voltage reading. It does not independently verify battery presence or provide fuel-gauge accuracy.

## Troubleshooting

| Symptom | Check |
| --- | --- |
| No desktop after upload | Verify the C5 project and memory settings, press RESET and inspect the complete startup log. |
| Touch unavailable | Reset the board and check the GT911 and IO-expander initialization messages. |
| No photos or SD capacity | Check FAT32 formatting, the `/photo` directory and SD detection logs. |
| Wi-Fi does not connect | Check the router credentials, hotspot instructions and whether the network has Internet access. |
| Sensor value is unavailable | Check the corresponding I²C initialization/read log; other applications remain usable. |
| No serial messages | Select the USB Serial/JTAG port, use 115200 baud and press RESET with the monitor open. |

For board connections and display pixel format, see the [board IO guide](../../docs/board-io.md).
