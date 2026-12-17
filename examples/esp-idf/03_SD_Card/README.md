# SD Card

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Show SD capacity, free space and a file write/read verification result on the LCD.

## Hardware Required

ESP32-C5-Touch-LCD-2.73. The board, a USB data cable and a FAT32 microSD card. Preserve any existing /test.txt before testing.

## How to Run

1. Complete the [ESP-IDF guide](../README.md) and open this project in an ESP-IDF v5.5.4 terminal.
2. Run `idf.py build`, then `idf.py flash monitor`.
3. Insert the card before startup. Observe the LCD result; press RESET to repeat.

## Expected Result

The example overwrites /test.txt, reads it back, then shows capacity/free space and Write / read: PASS with verified text. Missing-card and read/write errors are shown on screen. The file remains on the card.

## Troubleshooting

The example never formats a card. SD operations finish before LCD transfers begin on their shared SPI pins; the result screen appears after the test. Insert a FAT32 card and RESET after a mount failure.

See the [board configuration](components/esp32_c5_touch_lcd_2_73/include/bsp/esp32_c5_touch_lcd_2_73.h) for pin assignments.
