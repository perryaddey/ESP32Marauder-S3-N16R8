# Parauder S3 slim board

A 56 x 118 mm, two-layer KiCad board for the ESP32 Marauder firmware's `ESP32_S3_N16R8` target. The dev board is soldered onto the back, the 3.2" touchscreen onto the front, and one USB-C port on the bottom edge charges the LiPo and flashes the firmware. In the printed case the whole stack is planned at 21.2 mm.

**Status: rev 2.6, not yet built or tested.** ERC and DRC report no errors. The dev board and screen positions come from photos of the real parts, matched to the screen maker's size drawing.

| Front | Back |
| --- | --- |
| ![Front](front.png) | ![Back](back.png) |

Open `parauder-s3-slim.kicad_pro` in KiCad 7 or later. `schematic.pdf`, `bom.csv` and `fabrication/` hold the exports.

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
| USB D- / D+ | 19 / 20 | USB-C port J3 |

SD, GPS and battery level are off in the firmware for this target, so the board doesn't wire them.

## Measure before ordering

1. **Dev board.** Two rows of 22 pins, 25.4 mm apart, in the DevKitC-1 order. Its own USB-C ports aren't needed once it is on this board.
2. **Display.** The layout is for the 55.04 x 89.30 mm MSP3218: 14 pins with VCC on the left, seen from the front, and holes 49.04 x 83.30 mm apart. The maker's drawing allows parts up to 3.0 mm tall on its back, the same as the gap to this board.

## Power

- **USB in (J3):** U2 charges the cell at about 196 mA, so a full charge takes roughly three to four hours. The board runs from USB through D2, and Q1 disconnects the cell from the load.
- **USB out:** Q1 connects the cell, and U3 makes 3.3 V from it.
- **Power switch:** it turns the 3.3 V supply off. The cell still charges with the switch off.
- **Flashing:** the firmware already uses the ESP32-S3's native USB, which J3 carries. Turn the power switch on first, or the computer won't see the board.
- **Dev board USB ports:** don't plug the native one in at the same time as J3, because they share the same data lines. Neither port charges the cell.
- **Dev board 5V pin:** unused, so its `IN-OUT` jumper can stay as it is.
- **Charge current** is 1000 / R1 (mA, with R1 in kilohms). The fitted 5.1k gives 196 mA, because the planned cell allows 250 mA at most. Keep it below your cell's rated charge current. A 2.0k resistor gives 500 mA, the chip's limit.
- **Use a protected cell.** There is no undervoltage cutoff on the board.

> **Check battery polarity before you plug it in.** The planned battery is an AKZYTUE 500 mAh pack (size 503035, 5 x 30 x 37 mm), and its plug's polarity is unknown. Small LiPo plugs aren't wired consistently, and a reversed cell will damage the board.
>
> With a multimeter on DC volts, touch the red probe to the plug contact that will meet the side of J1 marked `+` and the black probe to the other. About +3.7 V is correct. A minus sign means the plug is reversed: don't connect it. Lift the plug's plastic tabs one at a time, slide the contacts out and swap them, keeping the bare ends apart, then measure again.
>
> The board has no cell protection of its own, so use only a pack with a built-in protection circuit.
>
> Wire colours alone don't prove it. J1 pin 1 is `+`, which matches the wiring reported for Adafruit 1578, the other battery that fits.

## Ordering

All the surface-mount parts are on the front, so one-sided assembly is enough. For JLCPCB:

1. Upload `fabrication/parauder-s3-slim-rev2.6-gerbers.zip`. Keep two layers and 1.6 mm thickness.
2. Turn on PCB assembly, choose **Economic** and the **top** side.
3. Upload `fabrication/jlcpcb-bom.csv` and `fabrication/jlcpcb-cpl.csv`.
4. Check that every part is in stock. The part numbers were looked up online, but stock changes.
5. In the placement preview, compare the parts with `front.png`. Check pin 1 on U2, U3, U4 and Q1, the stripe on D1, D2 and C4, that J3's opening faces the board edge, and that SW4's lever points off the board edge. JLCPCB's zero angles differ from KiCad's for some parts, so a part may need turning there.

Buy J1 (a right-angle, through-hole, 2-pin JST PH 2.0 mm socket such as S2B-PH-K-S, or Adafruit 1769), the battery, the spacers and the antenna cable separately.

## Assembly

1. Have the PCB maker fit the surface-mount parts (see [Ordering](#ordering)). The dev board, the screen and the battery socket J1 are left to solder yourself.
2. Check for shorts from 3V3, VBAT and 5V to GND.
3. Solder J1 to the back, with its opening towards the antenna end. Adafruit 1769 sits on the flat pads: solder its two side tabs first, then its two pins, and check that the pins aren't bridged. S2B-PH-K-S goes in the two holes instead. [Check the battery's polarity](#power) with a multimeter, then connect it and find which switch position gives 3.3 V on U1 pin A1. That position is ON. Disconnect the battery again.
4. Solder the dev board to the back, with its parts facing away from the PCB and its USB end at the top. Trim all pin tails on the front (and J1's, if it is the through-hole type) to 1.5 mm or less, because the display sits 3 mm above them.
5. Snip off the display's separate 4-pin SD header if it has one. Put polyimide tape over the metal SD slot on its back. Fit the display on the four printed 3 mm spacers with M2.5 x 12 nylon screws, heads on the screen side, and nylon nuts. Don't use metal here: the hole nearest the dev board's `IO21` pin is only 3.7 mm from the pin row. Keep spacers to 5 mm wide and nuts under 2.5 mm tall, because that nut sits under the dev board. Turn a flat side of it towards the dev board's pins. Then solder the display's 14-pin header and trim its tails on the back to 1 mm or less.
6. Cover those tails with insulating tape before fitting the battery, because they sit right over it. A bare tail can puncture the cell. Hold the battery down with foam tape about 0.5 mm thick, and leave it unsqueezed, because it needs room to swell slightly. Fit it upright with its wires at the J1 end. The planned cell's 50 mm lead only just reaches, so test the fit before you stick it down.
7. Plug USB into J3. The CHG LED should light, and 3V3 should stay at 3.3 V with the switch on.
8. Unplug USB with the switch on. If the ESP32 resets, the handover dip is too deep: add capacitance across C4.

U3 can supply 500 mA. Wi-Fi peaks plus the backlight come close to that, so check 3V3 under a scan with the battery near 3.5 V.

## Antenna

The top-edge notch holds one SMA jack. Its cable runs to the IPEX connector on the dev board's ESP32 module. A small resistor beside that connector picks between it and the module's printed antenna. If the range is poor, check which position it is in.
