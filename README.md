# Acquirer Marauder — ESP32-S3 N16R8 + ST7789

Custom PlatformIO target (branch: acquirer-st7789-n16r8) for the ESP32-S3 N16R8 with a 2.8-inch 240x320 ST7789 TFT, XPT2046 resistive touch controller and the display's onboard microSD slot.

Use this firmware only on networks and devices you own or are explicitly authorized to assess.

## Hardware wiring

| Function | ESP32-S3 GPIO |
| --- | ---: |
| Shared SPI SCK | 12 |
| Shared SPI MOSI | 11 |
| Shared SPI MISO | 13 |
| ST7789 TFT CS | 14 |
| ST7789 TFT DC | 8 |
| ST7789 TFT RESET | 6 |
| TFT backlight | 15 |
| XPT2046 Touch CS | 10 |
| XPT2046 Touch IRQ | 5 |
| microSD CS | 9 |
| Physical LEFT / previous | 1 |
| Physical RIGHT / next | 2 |
| Physical SELECT | 21 |
| Physical BACK | 47 |

The display, touch controller and microSD share SPI signal pins 11/12/13. Each device has its own chip-select pin. Physical buttons are normally-open momentary switches connected between the assigned GPIO and GND; firmware enables the internal pull-ups.

## Build locally

Install PlatformIO Core 6.1.19:

```bash
pio run -e esp32s3_n16r8
```

The application image is written to `.pio/build/esp32s3_n16r8/firmware.bin`.

## Build with GitHub Actions

1. Open the repository's **Actions** tab.
2. Select **Build ESP32-S3 N16R8 ST7789**.
3. Press **Run workflow** and select the `acquirer-st7789-n16r8` branch, or push a commit to that branch.
4. When the job completes, open its **Artifacts** section and download the artifact.
5. The artifact contains one merged, flashable file: `Acquirer-Marauder-ST7789-ESP32S3-N16R8-merged.bin`.

The merged image contains the ESP32-S3 bootloader, partition table, boot_app0 and application at the standard offsets for this target. Flash the merged image at address `0x0`. Erasing flash first is recommended when moving from another partition layout.

## Notes

- The legacy `HAS_ILI9341` macro is retained because Marauder currently uses it to gate the full-screen menu and XPT2046 input implementation. The actual TFT_eSPI controller selection is `ST7789_DRIVER` in `platformio.ini`.
- The existing portrait XPT2046 raw-coordinate calibration remains in `Display.cpp`. If touch positions are offset or reversed on the physical panel, recalibrate after first boot.
- The dedicated BACK button returns to the parent menu while the firmware is idle. LEFT and RIGHT operate previous/next menu navigation.
- GitHub Actions is the compile verification step before flashing.
