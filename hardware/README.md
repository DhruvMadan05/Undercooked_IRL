# Station hardware

One circuit board and one printed base fit every station and the bridge. What changes from station to
station is the printed top and which parts you solder on. Every station runs on its own battery and charges
through its ESP32's USB port. The bridge stays plugged into the laptop, so it has no battery.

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

4. **Battery plug.** Hold the battery's plug against the + and - marks at J7 before you push it in. Packs from
   other sellers are often wired the other way round, and a reversed one destroys the charger.

## Circuit board

80 x 64 mm, two layers, four M3 mounting holes. The ESP32 plugs into sockets. The battery parts are small
surface-mount ones under it, on pads made long for hand soldering, or a board house can fit them. Solder those
first, before the sockets.

![Station board](pcb/station_board/docs/board_3d.png)

| Connector | Goes to | Pins, in order |
|---|---|---|
| J1 | RC522 | SDA 32, SCK 33, MOSI 25, MISO 26, IRQ (unused), GND, RST 27, 3V3 |
| J2 | LED strip | V+ (battery or USB), DIN 13, GND |
| J3 | Limit switch (COM and NO) | 14, GND |
| J4 | Joystick (KY-023) | GND, 3V3, VRX 34, VRY 35, SW 14 |
| J5 | HC-SR04 | 5V, TRIG 4, ECHO 35, GND |
| J6 | OLED (SSD1306) | GND, 3V3, SCL 22, SDA 21 |
| J7 | Battery | -, + |
| J8 | Power switch | either way round |
| J9 | Charge button | 23, GND, either way round |
| J10 | Spare pins | GND, 3V3, V+ (battery or USB), 39, 4, 5, 15 |
| J11 | Spare I2C, on the same two pins as the OLED | GND, 3V3, SCL 22, SDA 21 |

The joystick's Y output and the HC-SR04's echo share GPIO35, so **JP1 picks one**. Echo goes through R2 and R3,
which bring its 5 V down to 3.3 V. The sensor gets its 5 V from U5, as the battery alone gives less. The board
also reads the battery on GPIO36 and the charger on GPIO19, and drives the buzzer from GPIO18.

**Spare connectors.** Leave J10 and J11 empty until you add something to a station:

- J11 takes most small I2C sensors and screens. Two parts share it only if their I2C addresses differ, and the pan
  and fryer's OLED already uses 0x3C.
- On J10, pin 39 can only read. Pin 4 is free everywhere but on the fryer. Pins 5 and 15 are free, but nothing may
  hold them low while the ESP32 starts.
- Every signal pin is 3.3 V only. V+ is about 3 to 4.7 V, so don't wire a signal to it. Keep what you add under
  about 100 mA, as the regulator and battery also feed the rest.

Solder only what the station needs:

| Station | Parts | JP1 |
|---|---|---|
| Every station | U1 sockets, J1, J2, C1, C2, R1, the buzzer parts: BZ1, Q1, R7, D3, and the battery parts: U3, U4, D1, D2, J7, J8, J9, C3 to C6, C10, R4 to R6 | |
| Cutting board | + J3 | open |
| Frying pan | + J4, J6 | 1-2 (joystick) |
| Sink | + J4 | 1-2 (joystick) |
| Deep fryer | + J5, J6, R2, R3, U5, C7, C8, C9 | 2-3 (echo) |
| Dinner plate, delivery | nothing more | open |
| Bridge | U1 sockets, J1, C2 only | open |

D1, D2, D3, C1 and BZ1 have a direction. Match the bands on the diodes, the minus stripe on C1 and the + on BZ1 to
the marks on the board. The code tells this board from a breadboard by Q1 and R7, so without them the battery
features stay off too. `fab/bom.csv` has the part numbers.

## Buzzer

BZ1 is a Same Sky CEM-1203(42), 12 mm across and rated at least 85 dB at 10 cm
([DigiKey 102-1153-ND](https://www.digikey.com/en/products/detail/same-sky-formerly-cui-devices/CEM-1203-42/412412)).
Its sound leaves through the slots in the box's left side. Every station but the bridge has one.

| Sound | Meaning |
|---|---|
| Rising tune | Task done, or an order delivered |
| Two low buzzes | That tag doesn't belong here |
| Short blip | Pan: that gesture counted, here is the next one |
| Quick beeps that don't stop | Pan: the food is about to burn |
| Falling tune | Pan: burnt |
| Two blips | Station calibrated |
| One long tone | Round over |

## Battery and charging

For each station except the bridge:

| Part | Which | Where |
|---|---|---|
| Battery | Adafruit 2011: 3.7 V, 2,000 mAh LiPo with a protection circuit, 60 x 36 x 7 mm | [DigiKey 1528-1857-ND](https://www.digikey.com/en/products/detail/adafruit-industries-llc/2011/6612469) |
| Power switch | E-Switch RA1113112R rocker | DigiKey EG5619-ND |
| Charge button | E-Switch PS1024ABLK push button | DigiKey EG2011-ND |

**One USB cable does it all.** Plug it into the ESP32 through the opening in the back of the box. It charges the
battery, runs the station and flashes its firmware, so the box stays shut. Charging works with the power switch
off. At 300 mA, a full charge should take 7 to 8 hours.

**Press the BATTERY button** to see the charge on the front lights for three seconds:

| Lights | Meaning |
|---|---|
| 1 to 5 lit | About 20% each. Green above 50%, amber above 20%, red below that |
| The top lit one blinks | Charging |
| One white | No battery found |
| Last light winks red every 5 seconds, unasked | 15% or less: charge it soon |

The scoreboard also shows every station's charge on its tile, and its log warns once when one falls to 15%.

The station must be on, or plugged in, for its lights to work. The level is worked out from the battery's voltage,
so expect it to be off by 10 points or more. A charge should last around 10 hours of play, but that is an estimate
from typical current draws. Nobody has measured it.

**LiPo safety.** A damaged or badly charged LiPo can catch fire. The charger has no temperature sensor or timer, so
use only a pack with its own protection circuit, stay nearby while it charges, and never use one that is swollen,
dented or punctured. Have someone who knows LiPo charging check the first board before you connect a battery.

## Printed parts

![Back and left side of a station: power switch, battery button, USB opening and sound slots](enclosures/docs/back_and_side.png)

Every station is 160 x 120 mm, so it should fit a 180 mm bed. PLA, 0.2 mm layers, 3 walls, 15% infill, no
supports. Give `chop_pad`, `tap`, `arch`, `serving_arm` and `carry_handle` 4 walls and 30% infill, as they
take the most force. All seven boxes and one of each food need about 1.5 kg of filament.

| Station | Print |
|---|---|
| All seven | `base` and `diffuser` (white or clear filament) |
| Cutting board | `cutting_shell`, `chop_pad` |
| Frying pan | `stove_shell`, `pan` |
| Deep fryer | `fryer_shell`, `basket` |
| Sink | `sink_shell`, `basin`, `tap` |
| Dinner plate | `plate_shell`, `plate`, `serving_arm`, `carry_handle` |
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

### Carrying the plate

The whole plate box goes from station to station, with the food on it.

- Stick the plate's NFC sticker inside the ring under the serving arm, near its tip. The arm sticks out of the box's
  left side.
- Lift the box by the arm and the handle on the right, using both hands.
- To deliver or wash up, set the plate box against the **right side** of the delivery station or the sink, fronts
  lined up. The arm then lies over that station's reader, 1 mm above its lid. Keep about 25 cm of table free there.
- It fits the bridge the same way, for calibration.
- With two plate boxes, touch plate station 1 and then its own sticker first, as the game pairs them in that order.

### Which way up

If you turn a part in the slicer: shells, `chop_pad`, `serving_arm` and `fit_test` print top face down, `arch` and `diffuser` on
their backs, `tap` on its side, `tomato_top` with its star down, and the rest on their undersides.

### Screws and springs

Screws go straight into the plastic.

| For | Use |
|---|---|
| Base to shell | 4 x M3x10 |
| Circuit board to base | 4 x M3x6 |
| RC522 and each other module | up to 4 x M3x6 with washers each |
| Serving arm, carry handle | 4 x M3x10 each, from inside the shell |
| Pan, basket, basin, tap, plate, arch, bell, phone stand | M3x8, from inside the shell |
| Chop pad | 4 x M3x12 and 4 ballpoint-pen springs |

### Putting a station together

1. Glue the diffuser into the front window. Stick five pixels of a 60-per-metre LED strip behind it. The
   bridge needs the diffuser but no LEDs.
2. Screw the top piece on from inside the shell.
3. Screw the RC522 under the lid, antenna side up, below the ring marked on top. It sits 1 mm under the lid so
   that it can read sticker tags. Stick tags to the **underside** of the food and the serving arm, and keep them
   off metal, which blocks them.
4. Screw in the station's own module. On the cutting board, slide the limit switch up until it clicks just before
   the pad reaches the bottom of its 3 mm travel, then tighten it.
5. Snap the rocker switch into the POWER opening and fix the push button in the BATTERY one with its nut. Solder a
   two-pin lead to each. The bridge has neither.
6. Screw the circuit board to the base, with its USB port at the opening in the back. Stick the battery flat between
   the four corners on the base with double-sided foam tape. Keep screws and sharp wire ends away from it.
7. With the switch off, check the battery plug against the + and - marks, then plug everything in.
8. Test the station with the game before you screw the base on.

In a simulation, the cutting board took a 200 N chop (about 20 kg) on its weakest corner with an estimated
safety factor of 3.3. The plate's serving arm came out at 3.3 and its carry handle at 5.2, each pulled with 30 N
(about 3 kg). These are calculations, not tests of a real print. Chop with a hand or a toy knife.
