/* SPDX-License-Identifier: Apache-2.0 */
#pragma once

// Fill in your Wi-Fi network before building. An empty SSID leaves RTC-only mode.
#define RTC_WIFI_SSID "weather-wifi"
#define RTC_WIFI_PASSWORD "12345678"
#define RTC_NTP_SERVER "ntp.aliyun.com"
// POSIX timezone syntax: CST-8 means UTC+8 (Beijing), without daylight saving.
#define RTC_TIMEZONE "CST-8"
