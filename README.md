# ESP32 Marauder for ESP32-S3 N16R8

This repository contains a customized ESP32 Marauder build for an ESP32-S3 N16R8 with a 240x320 ILI9341 SPI display and XPT2046 resistive touchscreen.

Use this firmware only on networks and devices you own or are explicitly authorized to assess.

## Current Status

- ESP32-S3 N16R8 target builds with PlatformIO.
- ILI9341 display is configured and working in portrait orientation.
- XPT2046 touchscreen is configured on the shared SPI bus.
- Marauder menus use direct taps on visible menu rows.
- Physical Up, Down, and Select buttons are planned but not configured yet.

## Wiring

| Function | ESP32-S3 GPIO |
| --- | ---: |
| LCD backlight (`LED` / `BL`) | 4 |
| Touch chip select (`T_CS`) | 9 |
| LCD chip select (`CS`) | 10 |
| LCD / touch MOSI (`SDI`) | 11 |
| LCD / touch clock (`SCK` / `CLK`) | 12 |
| LCD / touch MISO (`SDO`) | 13 |
| LCD data/command (`DC` / `RS`) | 14 |
| LCD reset (`RST`) | 21 |
| LCD power (`VCC`) | 3V3 |
| Ground (`GND`) | GND |

The display and touchscreen share GPIO11, GPIO12, and GPIO13. The touchscreen does not require an IRQ connection in the current configuration.

## Build

The default PlatformIO environment is `esp32s3_n16r8`.

```powershell
& "C:\Users\name\.platformio\penv\Scripts\platformio.exe" run -e esp32s3_n16r8
```

The generated firmware is:

```text
.pio/build/esp32s3_n16r8/firmware.bin
```

## Upload

Close the serial monitor before uploading so it does not hold the board COM port.

```powershell
& "C:\Users\name\.platformio\penv\Scripts\platformio.exe" run -e esp32s3_n16r8 -t upload --upload-port COM4
```

Find the active COM port if it changes:

```powershell
& "C:\Users\name\.platformio\penv\Scripts\platformio.exe" device list
```

If normal upload cannot connect, hold `BOOT`, tap `EN` / `RESET`, and release `BOOT` after PlatformIO starts connecting.

## Serial Monitor

```powershell
& "C:\Users\name\.platformio\penv\Scripts\platformio.exe" device monitor --port COM4 --baud 115200
```

## Touchscreen

The XPT2046 is calibrated for the portrait display. Menu items use direct tap: touch a visible row to open it. The legacy three-zone menu control overlay is disabled for this ESP32-S3 target.

A standalone diagnostic project is available in `display_test/`. It can verify the ILI9341 and show raw XPT2046 touch coordinates:

```powershell
& "C:\Users\name\.platformio\penv\Scripts\platformio.exe" run --project-dir display_test -e esp32s3_display_test -t upload --upload-port COM4
```

