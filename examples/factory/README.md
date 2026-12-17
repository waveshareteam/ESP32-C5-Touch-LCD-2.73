# Factory Desktop

[English](README.md) | [简体中文](README_ZH.md)

The factory application provides a 320 × 320 touch desktop for ESP32-C5-Touch-LCD-2.73. It includes display, touch, button, GPIO and sensor tests, plus photos, weather, 2048, an electronic clock and a photo badge: 12 applications in total.

## Prepare the Board

Use a USB data cable. A FAT32 microSD card is needed only for the photo browser and SD information. Connect a compatible battery to test its voltage. Onboard sensors need no additional wiring.

## Build and Upload

Follow the [ESP-IDF setup guide](../esp-idf/README.md), then open this `factory` directory in an ESP-IDF v5.5.4 terminal:

```sh
idf.py build
idf.py -p PORT flash monitor
```

Replace `PORT` with the connected board's port. Close any other serial monitor before uploading. The project selects ESP32-C5, 32 MB Flash and PSRAM automatically. Its serial console uses USB Serial/JTAG at 115200 baud. Press RESET after uploading; use **Ctrl+]** to leave the monitor.

If uploading remains at Connecting, hold BOOT, press and release RESET, then release BOOT and retry. Flashing this project replaces the currently running application.

## Desktop Controls

The desktop shows four icons per page. Swipe horizontally to switch pages and tap an icon to open it. In most applications, swipe up from the bottom center to return. Double-tap to leave Display Test. In Touch Test, tap UI at the top, then tap Exit to return to the desktop.

| Application | How to use it |
| --- | --- |
| Display Test | Red, green, blue, yellow and white fill the screen in sequence, one second per color. Check for missing pixels, lines and abnormal colors. Double-tap to return. |
| Settings | Adjust and save brightness; view Wi-Fi, SD card and device information. |
| Touch Test | Draw with one finger using five colors and three brush widths. Tap UI to hide the toolbar, then tap Exit to return to the desktop. Reopen the app to clear the canvas. |
| GravityBall | Keep the board level for calibration, then tilt it to move the ball. BOOT recalibrates. |
| Photos | Browse JPG/JPEG files in `/photo` on the SD card. Swipe left/right to change pictures. Images retain their aspect ratio; 320 × 320 square images fill the display. |
| Weather | Connect Wi-Fi with Internet access, then view current weather and use refresh when needed. |
| Sensor | View the PCF85063A RTC calendar, QMI8658 acceleration/angular velocity and SHTC3 temperature/humidity. |
| 2048 | Swipe to move and merge tiles. New Game restarts the game. |
| Button Test | Press BOOT, LEFT and RIGHT. Each debounced press increments its count immediately; holding a key does not repeat. |
| PinsTest | Toggle GPIO23/24/25/28 and EXIO4–14 HIGH/LOW. Exposed MCU test pins return to inputs when leaving. |
| Badge | Display one of six stored 320 × 320 pictures. Tap the picture to show controls; use Add images / Manage images to open the phone upload hotspot. No SD card is required. |
| Watch | View large digital hours/minutes, seconds, date and weekday on the square display. Starts from RTC time; Internet synchronization corrects Beijing time and writes it back to RTC. |

### SD Card and Photos

Format the card as FAT32 on a computer and create a `/photo` directory at its root. Copy ordinary JPG/JPEG images into it, insert the card and restart or refresh SD information in Settings. For an initial display check, use a 320 × 320 image.

The application does not automatically format the SD card or erase saved settings. A missing card prevents photo browsing but does not prevent the desktop from starting.

### Check the Peripherals

In Button Test, each debounced press should update the corresponding state and count. In PinsTest, measure commanded output levels against GND with a multimeter; the screen does not perform electrical loopback verification. Disconnect external loads before testing outputs.

The battery reading is calculated from ADC voltage; USB power alone can also produce a voltage reading. It does not independently verify battery presence or provide fuel-gauge accuracy.

## Connect Wi-Fi

1. The demonstration defaults are SSID **weather-wifi**, password **12345678**. Saved user credentials take priority.
2. To use another network, open **Settings → Wi-Fi setup**. Scan the displayed QR code or join **C5-Touch-LCD-2.73-XXXXXX**, using the six-character suffix shown on the screen.
3. Join the device's setup hotspot with password **12345678**, then open **http://192.168.4.1** in a browser. Keep the phone on this hotspot even if it reports no Internet.
4. Enter your router SSID and password. Saved credentials are reused after restart. The C5 configuration supports 2.4 GHz and 5 GHz Wi-Fi.

The desktop status bar and Watch use the same clock, initialized from the PCF85063A RTC at startup. Once Internet access is available, SNTP synchronizes Beijing time (UTC+8) and writes it back to the RTC. Disconnecting Wi-Fi keeps the corrected time running; it does not restore the old calendar. The Sensor page reads the same hardware RTC. First-use or invalid RTC contents use the board fallback date until corrected.

For badge pictures, open **Badge → Add images / Manage images** (or **Settings → Wi-Fi setup**), join the displayed device hotspot and open **http://192.168.4.1**. Choose **Transfer Images**, select a slot, choose a picture, crop/zoom it and press **Save To Selected Slot**. Use **Done** when finished. The browser converts the crop to a 320 × 320 indexed image with its own palette, matching the device display data. Six pictures and the selected slot persist in internal Flash after restart; the browser preview includes the palette conversion. Initial storage preparation runs in the background and may take several seconds.

## Troubleshooting

| Symptom | Check |
| --- | --- |
| No desktop after upload | Verify the C5 project and memory settings, press RESET and inspect the complete startup log. |
| Touch unavailable | Reset the board and check the GT911 and IO-expander initialization messages. |
| No photos or SD capacity | Check FAT32 formatting, the `/photo` directory and SD detection logs. |
| Badge has no pictures | Open its upload page, wait for storage preparation, select a slot and save a picture. No SD card is needed. |
| Clock shows an old date | Check RTC power and Internet access. Look for the SNTP synchronization and RTC writeback messages. |
| Wi-Fi does not connect | Check the router credentials, hotspot instructions and whether the network has Internet access. |
| Sensor value is unavailable | Check the corresponding I²C initialization/read log; other applications remain usable. |
| No serial messages | Select the USB Serial/JTAG port, use 115200 baud and press RESET with the monitor open. |

See the [BSP configuration](components/esp32_c5_touch_lcd_2_73/include/bsp/esp32_c5_touch_lcd_2_73.h) for pin assignments. The display renders RGB565 and the ILI9488 driver converts it to RGB666 for transfer.
