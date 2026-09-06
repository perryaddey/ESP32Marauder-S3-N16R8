# ESP32 Marauder for ESP32-S3 N16R8

This repository contains a customized ESP32 Marauder build for an ESP32-S3 N16R8 with a 240x320 ILI9341 SPI display and XPT2046 resistive touchscreen.

Use this firmware only on networks and devices you own or are explicitly authorized to assess.

## Current Status

- ESP32-S3 N16R8 target builds with PlatformIO.
- ILI9341 display is configured and working in portrait orientation.
- XPT2046 touchscreen is configured on the shared SPI bus.
- Marauder menus use direct taps on visible menu rows.
- Physical Up, Down, and Select buttons are supported alongside touchscreen menu input.
- Bluetooth Low Energy (BLE) support and the Bluetooth menu are enabled using NimBLE-Arduino 1.3.8.

## Wiring

| Function | ESP32-S3 GPIO |
| --- | ---: |
| LCD backlight (`LED` / `BL`) | 4 |
| UP button | 5 |
| DOWN button | 6 |
| SELECT button | 7 |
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

## Physical Buttons

Connect each normally open momentary button between its assigned GPIO and GND. The firmware uses `INPUT_PULLUP`, so an unpressed button reads HIGH and a pressed button reads LOW. No external pullup resistor is required.

- **UP (GPIO5):** move to the previous menu item.
- **DOWN (GPIO6):** move to the next menu item.
- **SELECT (GPIO7):** activate the selected menu item.

The assignments are defined as `U_BTN=5`, `D_BTN=6`, and `C_BTN=7` in the `ESP32_S3_N16R8` button section of `esp32_marauder/configs.h`. Touchscreen direct taps remain available.

Temporary Serial diagnostics at **115200 baud** report physical presses detected in the menu:

```text
[BUTTON] UP triggered by GPIO5 (LOW)
[BUTTON] DOWN triggered by GPIO6 (LOW)
[BUTTON] SELECT triggered by GPIO7 (LOW)
```

The messages use the configured switch pins. Test on the normal menu; blocking screens can delay button polling.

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

