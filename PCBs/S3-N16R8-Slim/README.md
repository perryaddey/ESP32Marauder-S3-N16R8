# ESP32-S3 N16R8 slim board

A 56 x 118 mm, two-layer KiCad board for the `ESP32_S3_N16R8` firmware target. The dev board is soldered onto the back, the 3.2" touchscreen onto the front, and a LiPo is charged through the dev board's own USB-C port. In the printed case the whole stack is planned at 21.2 mm.

**Status: rev 2.1, not yet built or tested.** ERC and DRC report no errors. The dev board and screen positions come from photos of the real parts, matched to the screen maker's size drawing.

| Front | Back |
| --- | --- |
| ![Front](front.png) | ![Back](back.png) |

Open `marauder-s3-slim.kicad_pro` in KiCad 7 or later. `schematic.pdf`, `bom.csv` and `fabrication/` hold the exports.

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

1. **Dev board.** Two rows of 22 pins, 25.4 mm apart, in the DevKitC-1 order. Both USB-C ports sit flush with the top edge of this board.
2. **`IN-OUT` jumper on the dev board.** It looks open in the photos. Bridge its two pads with solder, then check that the pin marked `5Vin` reads above 4.4 V with only USB plugged in. Without that, the battery won't charge. This board never drives the 5V pin.
3. **Display.** The layout is for the 55.04 x 89.30 mm MSP3218: 14 pins with VCC on the left, seen from the front, and holes 49.04 x 83.30 mm apart. The maker's drawing allows parts up to 3.0 mm tall on its back, the same as the gap to this board.

## Power

- **USB in:** the dev board runs from USB and U2 charges the cell at about 300 mA. The power switch doesn't turn the board off while USB is in.
- **USB out:** U3 makes 3.3 V from the cell. Q1 turns U3 off when USB is present, so the two regulators don't share the load.
- **Charge current** is 1000 / R1 (mA, with R1 in kilohms). Keep it at or below the cell's rated charge current. A 2.0k resistor gives 500 mA, the chip's limit.
- **Use a protected cell.** There is no undervoltage cutoff on the board.

> **Check battery polarity.** Small LiPo plugs aren't wired consistently, and a reversed cell will damage the board. `+` is marked beside J1.

## Assembly

1. Solder the surface-mount parts first, on both sides.
2. Check for shorts from 3V3, VBAT and 5V to GND.
3. Connect the battery and find which switch position gives 3.3 V on U1 pin A1. That position is ON. Disconnect the battery again.
4. Solder the dev board to the back, with its parts facing away from the PCB and its USB end at the top. Trim the pin tails on the front to 1.5 mm or less, because the display sits 3 mm above them.
5. Snip off the display's separate 4-pin SD header if it has one. Put polyimide tape over the metal SD slot on its back. Fit the display on 3 mm nylon spacers with M2.5 nylon screws and nuts. Don't use metal here: the hole nearest the dev board's `IO21` pin is only 3.7 mm from the pin row. Keep spacers to 5 mm wide and nuts under 2.5 mm tall, because that nut sits under the dev board. Then solder the display's 14-pin header and trim the tails on the back.
6. Cover those tails with the insulating sheet before fitting the battery. A bare tail can puncture the cell.
7. Plug in USB. U3 pin 3 (EN) should drop below 0.4 V, and the CHG LED should light.
8. Unplug USB with the battery on. If the ESP32 resets, the handover dip is too deep: add capacitance across C4.

U3 can supply 500 mA. Wi-Fi peaks plus the backlight come close to that, so check 3V3 under a scan with the battery near 3.5 V.

## Antenna

The top-edge notch holds one SMA jack. Its cable runs to the IPEX connector on the dev board's ESP32 module. A small resistor beside that connector picks between it and the module's printed antenna. If the range is poor, check which position it is in.
