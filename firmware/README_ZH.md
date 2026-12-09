# ESP32-C5-Touch-LCD-2.73 出厂固件

[English](README.md) | [简体中文](README_ZH.md)

适用于 ESP32-C5-Touch-LCD-2.73（ESP32-C5，32 MB Flash）。BIN 为从 `0x0` 烧录的完整合并出厂固件，文件名中的日期即版本。可在运行 Arduino 或 ESP-IDF 示例后，用它恢复出厂触摸桌面。

| 文件 | 用途 | 烧录地址 |
| --- | --- | --- |
| [ESP32-C5-Touch-LCD-2.73_FactoryOnly_20261123.bin](ESP32-C5-Touch-LCD-2.73_FactoryOnly_20261123.bin) | **推荐下载。** 恢复包含 12 个应用的 320 × 320 触摸桌面。 | `0x0` |

## 20261123 版本功能

- **桌面与硬件测试：**每页 4 个图标，提供显示颜色测试、触摸绘画、按键和 GPIO 测试，可查看 RTC、六轴和温湿度数据，并体验重力球应用。
- **相册与电子徽章：**相册读取 FAT32 microSD 卡 `/photo` 目录中的 JPG/JPEG 图片；电子徽章支持手机网页上传，6 个图片槽位保存在内部 Flash，无需 SD 卡。
- **联网、天气与时钟：**支持连接 2.4 GHz 或 5 GHz Wi-Fi，获取天气并校准时间。电子时钟开机读取板载 RTC，联网后同步北京时间（UTC+8）并写回 RTC。
- **设置与游戏：**可调节亮度、查看 Wi-Fi 和 SD 卡信息，并体验 2048 游戏。

各应用操作、Wi-Fi 配网及 SD 卡准备方法见[出厂桌面使用说明](../examples/factory/README_ZH.md#桌面操作)。

## Windows 烧录

1. 用 USB 数据线连接开发板。打开 [Espressif Flash Download Tool](https://www.espressif.com/zh-hans/support/download/other-tools)，芯片选择 **ESP32-C5**。
2. 选择下载的 BIN，勾选对应行，烧录地址填 `0x0`，然后选择开发板串口。
3. 点击 **START**。显示 **FINISH** 后，按一下板上的 **RESET**。

如果一直显示 **Connecting**，按住 **BOOT**，按下并松开 **RESET**，再松开 **BOOT**。如果串口号变化，重新选择开发板串口后重试。

## 使用 esptool 烧录

用 `python -m pip install esptool` 安装 esptool。在 BIN 所在目录打开终端，将 `COMx` 换成开发板串口。

```sh
python -m esptool --chip esp32c5 --port COMx write-flash 0x0 "ESP32-C5-Touch-LCD-2.73_FactoryOnly_20261123.bin"
```

## 开机效果

复位后会显示 320 × 320 出厂桌面。左右滑动可换页，打开 **Touch Test** 画线可检查触摸，打开 **Sensor** 可查看板载传感器读数。
