# Station hardware

One circuit board and one printed base fit every station and the bridge. What changes from station to
station is the printed top and which connectors you solder on.

![All seven enclosures and the five foods](enclosures/docs/all_stations.png)

**None of this has been built yet.** The board passes KiCad's electrical and design-rule checks, and the
printed parts fit together in CAD, but no board has been ordered and no part has been printed. Print the
[fit test](enclosures/stl/fit_test.stl) and order the smallest batch of boards first, and have someone who
knows electronics and 3D printing look the design over before players use it.

| Folder | What |
|---|---|
| `pcb/station_board/` | KiCad 10 project. `fab/` has the gerbers to upload to a board house and the parts list, `docs/` the schematic and pictures |
| `enclosures/stl/` | Print files, already turned the right way up |
| `enclosures/step/` | The same parts as solids, to edit in any CAD program. The tomato, patty, bun and potato have sculpted surfaces, so they are STL only |
| `enclosures/source/` | The source of the 3D design, one text file per part or station |

## Check these before you order or print

1. **ESP32 board.** The sockets fit a 38-pin ESP32-DevKitC V4, with its two pin rows 25.4 mm apart, or a
   narrower copy with rows 22.86 mm apart. A 30-pin board does not fit.
2. **OLED pin order.** The board expects GND, VCC, SCL, SDA. Some modules swap GND and VCC, and plugging one
   of those straight in would damage it.
3. **Module sizes.** The mounts for the RC522, OLEDs, HC-SR04 and limit switch use the usual sizes of these
   modules, which vary by seller. The fit test has every mount on one small plate: try your modules on it
   before you print a whole shell.

## Circuit board

80 x 64 mm, two layers, all through-hole, four M3 mounting holes. It uses the pins that the firmware already
uses, so no code changes. The ESP32 plugs into sockets and is powered over its own USB port.

![Station board](pcb/station_board/docs/board_3d.png)

| Connector | Goes to | Pins, in order |
|---|---|---|
| J1 | RC522 | SDA 32, SCK 33, MOSI 25, MISO 26, IRQ (unused), GND, RST 27, 3V3 |
| J2 | LED strip | 5V, DIN 13, GND |
| J3 | Limit switch (COM and NO) | 14, GND |
| J4 | Joystick (KY-023) | GND, 3V3, VRX 34, VRY 35, SW 14 |
| J5 | HC-SR04 | 5V, TRIG 4, ECHO 35, GND |
| J6 | OLED (SSD1306) | GND, 3V3, SCL 22, SDA 21 |

The joystick's Y output and the HC-SR04's echo share GPIO35, so **JP1 picks one**. Echo goes through R2 and R3,
which bring its 5 V down to 3.3 V. D1 drops the strip's supply to about 4.2 V, so that it reads the ESP32's
3.3 V data reliably.

Solder only what the station needs:

| Station | Parts | JP1 |
|---|---|---|
| Every station | U1 sockets, J1, C2, J2, D1, C1, R1 | |
| Cutting board | + J3 | open |
| Frying pan | + J4, J6 | 1-2 (joystick) |
| Sink | + J4 | 1-2 (joystick) |
| Deep fryer | + J5, J6, R2, R3 | 2-3 (echo) |
| Dinner plate, delivery | nothing more | open |
| Bridge | U1 sockets, J1, C2 only | open |

D1 and C1 have a direction. Match the band on D1 and the minus stripe on C1 to the marks on the board.

## Printed parts

Every station is 160 x 120 mm, so it should fit a 180 mm bed. PLA, 0.2 mm layers, 3 walls, 15% infill, no
supports. Give `chop_pad`, `tap` and `arch` 4 walls and 30% infill, as they take the most force. Seven
stations and the bridge's phone stand need about 1.35 kg of filament.

| Station | Print |
|---|---|
| All seven | `base` and `diffuser` (white or clear filament) |
| Cutting board | `cutting_shell`, `chop_pad` |
| Frying pan | `stove_shell`, `pan` |
| Deep fryer | `fryer_shell`, `basket` |
| Sink | `sink_shell`, `basin`, `tap` |
| Dinner plate | `plate_shell`, `plate`, and `plate_token` and `token_stand` with that plate's number |
| Delivery | `delivery_shell`, `arch`, `bell` |
| Bridge | `bridge_shell`, `phone_stand` (holds a phone showing the scoreboard) |

### Foods

![Tomato, lettuce, patty, bun and potato](enclosures/docs/foods.png)

One piece for each food tag in `overcooked_game/level.toml`. All twelve need about 210 g of filament.

| Food | Print | Copies |
|---|---|---|
| Tomato | `tomato` (red), `tomato_top` (green) | 3 |
| Lettuce | `lettuce` (green) | 3 |
| Patty | `patty` (brown) | 2 |
| Bun | `bun` (tan) | 2 |
| Potato, half cut into fries | `potato` (light brown) | 2 |

- Stick the NFC sticker inside the ring marked on the underside. It has room for one up to 30 mm across.
- Glue the tomato's green top in. It is small enough to swallow, so keep the tomatoes away from small children.
- Every food has the same 37 mm foot, which drops into the middle of the plate, so its tag sits as close to the
  reader as it can. Keep that if you design more foods.
- A reader reads one tag at a time. To build a burger, touch each food to the plate in turn: the game remembers what
  is already on it.

### Serving tokens

The plate stays on its station. To serve, carry its token, a small silver cloche, to the delivery station, and to the
sink when the plate needs washing. The game sees the token's NFC sticker as the plate's tag, so no code changes.

- Stick the plate's NFC sticker inside the ring under the token.
- The token waits on a stand on the plate station, 87 mm from the reader's middle, so the reader shouldn't pick it up.
- The files are numbered 1 and 2, as the level has two plates. During calibration, touch plate station 1 and token 1
  first, because the game pairs them in that order.

### Which way up

If you turn a part in the slicer: shells, `chop_pad` and `fit_test` print top face down, `arch` and `diffuser` on
their backs, `tap` on its side, `tomato_top` with its star down, and the rest on their undersides.

### Screws and springs

Screws go straight into the plastic.

| For | Use |
|---|---|
| Base to shell | 4 x M3x10 |
| Circuit board to base | 4 x M3x6 |
| RC522 and each other module | up to 4 x M3x6 with washers each |
| Pan, basket, basin, tap, plate, token stand, arch, bell, phone stand | M3x8, from inside the shell |
| Chop pad | 4 x M3x12 and 4 ballpoint-pen springs |

### Putting a station together

1. Glue the diffuser into the front window. Stick five pixels of a 60-per-metre LED strip behind it. The
   bridge needs the diffuser but no LEDs.
2. Screw the top piece on from inside the shell.
3. Screw the RC522 under the lid, antenna side up, below the ring marked on top. It sits 1 mm under the lid so
   that it can read sticker tags. Stick tags to the **underside** of food and serving tokens, and keep them off metal, which
   blocks them.
4. Screw in the station's own module. On the cutting board, slide the limit switch up until it clicks just before
   the pad reaches the bottom of its 3 mm travel, then tighten it.
5. Screw the circuit board to the base, with its USB port at the opening in the back, and plug everything in.
6. Test the station with the game before you screw the base on.

In a simulation, the cutting board took a 200 N chop (about 20 kg) on its weakest corner with an estimated
safety factor of 3.3. That is a calculation, not a test of a real print. Chop with a hand or a toy knife.
