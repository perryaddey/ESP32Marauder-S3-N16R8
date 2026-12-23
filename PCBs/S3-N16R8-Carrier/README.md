# ESP32-S3 N16R8 carrier board

A 56 x 118 mm, two-layer KiCad board for the `ESP32_S3_N16R8` firmware target. The dev board plugs into the back, the 2.8" touchscreen plugs into the front, and a LiPo is charged through the dev board's own USB-C port.

**Status: rev 1.0, not yet built or tested.** ERC and DRC report no errors, but nobody has measured a real board.

| Front | Back |
| --- | --- |
| ![Front](front.png) | ![Back](back.png) |

Open `marauder-s3-carrier.kicad_pro` in KiCad 7 or later. `schematic.pdf`, `bom.csv` and `fabrication/` hold the exports.

## Connections

These match `esp32_marauder/configs.h`.

| Signal | GPIO | Goes to |
| --- | ---: | --- |
| Backlight | 4 | display LED |
| UP / DOWN / SELECT | 5 / 6 / 7 | buttons to GND |
| Touch CS | 9 | display T_CS |
| LCD CS | 10 | display CS |
| MOSI / SCK / MISO | 11 / 12 / 13 | display and touch, shared |
| LCD DC | 14 | display DC |
| LCD reset | 21 | display RESET |

SD, GPS and battery level are off in the firmware for this target, so the board doesn't wire them.

## Measure before ordering

1. **Dev board pin rows.** The board takes 22.86 mm or 25.4 mm between rows. Fit row B's socket in the inner or outer column to match. Both rows need 22 pins in the DevKitC-1 order.
2. **5 V on the dev board's 5V pin.** With only USB plugged in, it should read above 4.4 V. Some third-party boards read low until a solder jumper marked `IN-OUT` is bridged. Without that, the battery won't charge. This carrier never drives the 5V pin.
3. **Display.** The layout is for the 50 x 86 mm MSP2807, with 14 pins and VCC on the left, seen from the front.

## Power

- **USB in:** the dev board runs from USB and U2 charges the cell at about 300 mA. The power switch doesn't turn the board off while USB is in.
- **USB out:** U3 makes 3.3 V from the cell. Q1 turns U3 off when USB is present, so the two regulators don't share the load.
- **Charge current** is 1000 / R1 (mA, with R1 in kilohms). Keep it at or below the cell's rated charge current. A 2.0k resistor gives 500 mA, the chip's limit.
- **Use a protected cell**, up to 8 x 30 x 35 mm for the printed case. A thicker one presses on J1. There is no undervoltage cutoff on the board.

> **Check battery polarity.** JST plugs on LiPo cells aren't wired consistently, and a reversed cell will damage the board. `+` is marked beside J1.

## First power-up

1. Solder the surface-mount parts first, then the sockets, switches and J1. Trim the solder tails on the back below the display header and buttons, because the battery sits there.
2. Before plugging anything in, check for shorts from 3V3, VBAT and 5V to GND.
3. With no dev board or display fitted, connect the battery and find which switch position gives 3.3 V on U1 pin A1. That position is ON.
4. Fit the dev board and plug in USB. U3 pin 3 (EN) should drop below 0.4 V, and the CHG LED should light.
5. Unplug USB with the battery on. If the ESP32 resets, the handover dip is too deep: add capacitance across C4.

U3 can supply 500 mA. Wi-Fi peaks plus the backlight come close to that, so check 3V3 under a scan with the battery near 3.5 V.
