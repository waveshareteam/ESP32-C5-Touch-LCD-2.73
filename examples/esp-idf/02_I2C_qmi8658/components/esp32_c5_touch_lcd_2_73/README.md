# C5 2.73 Board Support

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Provides shared I²C/SPI, ILI9488 display, GT911 touch, buttons, sensors, RTC, battery ADC, SD storage and Wi-Fi hardware interfaces for ESP32-C5-Touch-LCD-2.73. This is the board support used by the factory application.

## Hardware Required

ESP32-C5-Touch-LCD-2.73 with 32 MB Flash and 8 MB PSRAM. Pins and application-facing interfaces are defined in `include/bsp/`.

## How to Run

Build the parent example or factory application; this directory is a component, not a standalone project. Use `bsp_display_start()` for a display example, or `bsp_init()` for factory startup; create the UI under `bsp_display_lock()` and call `bsp_display_show()` after the first screen is ready.

## Expected Result

The parent application can access the onboard hardware through `bsp/esp-bsp.h`. IO-expander reads/writes are serialized, and SD leases prevent unmount while files are in use. Battery sampling reports voltage rather than a verified remaining-capacity percentage.

## Troubleshooting

Check each peripheral's startup/read result in the serial log. RTC calendar and network-synchronized system time remain independent unless the application explicitly writes network time into the RTC. Do not substitute another board's pin configuration.
