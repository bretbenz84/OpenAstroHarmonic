# Bill of materials for one 9:1 adjustment base

[Download the CSV](https://raw.githubusercontent.com/bretbenz84/OpenAstroHarmonic/main/docs/bom.csv) · [Base assembly](base.md) · [Altitude assembly](altitude.md)

These quantities cover the OpenAstroHarmonic base, yoke, cradle and both adjustment axes. The six screws joining the cradle to the head are included. The ZXS17 head itself, its internal hardware, tripod and tripod drawbolt are excluded. Count parts you already own before ordering.

**Drive summary** — Two geared steppers, no servos, four pulleys and two closed belts. The bearing count is **12 complete units** including the linear bearing and four thrust sets for the adjustment screws. All shaft and fastener dimensions are in millimeters. Screw lengths are measured under the head.

## Before ordering

1. Choose one [screen layout](base.md#screen-orientation). Print the common parts and the matching housing and lid. Choose [one display option](#optional-electronics-and-fasteners) before printing carrier 200.
2. In the CSV, include **Required** and **Verify** rows. Confirm the five **Verify** dimensions against your hardware before buying or cutting. Choose one side for the rows marked **Choose one side**.
3. Select accessories separately. The GPS quantities below assume the original receiver and patch antenna. For the [ATGM336H option](../stl/optional/ATGM336H/README.md), replace both 011 and 150. Omit the four M3 × 8 PCB screws and their four nuts. Keep all four M3 × 10 screws and two M3 cover nuts. Use electronics-safe neutral-cure silicone to secure the receiver and antenna.
4. Check the [azimuth bearing catch](base.md#azimuth-bearing-stack) before loading. The build guide calls for a positive lock, but the parts list does not specify one.

## Fastener shopping summary

Quantities below combine repeated sizes from the installation tables. The last column lists extra hardware for the display, MPU6050 and original GPS assembly.

| Hardware | Base | Add for all accessories |
| --- | --- | --- |
| M2 screws | None | 2 × 4 mm |
| M3 socket screws | 9 × 8 mm, 1 × 12 mm, 4 × 16 mm | 4 × 8 mm, 4 × 10 mm, 2 × 25 mm |
| M4 socket screws | 7 × 8 mm, 4 × 16 mm, 4 × 30 mm, 2 × 35 mm | None |
| M5 socket screws | 6 × 16 mm, 2 × 35 mm | None |
| M12 socket bolt | 1 × 100 mm | None |
| Hex nuts | 5 M3, 12 M4, 2 M5, 2 M8, 2 M12 | 6 M3 |
| Thin hex nuts | 2 M5 | None |

Keep one M3 × 16 screw and one M3 nut for the underside lid post even if you omit GPS. Facing the ALT cover, use the 12 mm screw on the left and the 16 mm screw on the right. The longer screw can hit the left pulley.

## OAE board and electronics

- [OpenAstroTech shop — OpenAstroExplorer PCB and electronics](https://shop.openastrotech.com/products/openastroexplorer-electronics). Check the selected option and contents. The PCB and electronics are available separately.
- [OAE board fabrication files](https://github.com/OpenAstroTech/OpenAstroExplorer/tree/master/PCB) and [OpenAstroTech wiring and motor guide](https://wiki.openastrotech.com/en/Knowledge/Electronics). Check the board revision, motor wiring and driver configuration before connecting power.

The controller list assumes an assembled OAE board. All four OAE driver positions are counted, including the two modules on the controller for right ascension (RA) and declination (DEC). The optional display, level sensor and GPS are separate additions.


## Motors and transmission

| Qty | Part | Use and fit |
| ---: | --- | --- |
| 2 | 28BYJ-48 geared stepper, 5 V | One per axis. Ø5 shaft, 9.5 projection, 35 mounting centers. Check bipolar conversion for the selected drivers. |
| 2 | 16T 2GT pulley, Ø5 bore | Motor and middle shaft. Ø12.88 × 14, with set screws. |
| 2 | 48T 2GT pulley, Ø5 bore | Middle and screw shafts. Ø32.56 rim, 9.95 toothed section, Ø20 × 7 hub. Include set screws. |
| 1 | 142-2GT-6 closed belt | Motor to middle shaft. 142 mm pitch length, 71 teeth. |
| 1 | 122-2GT-6 closed belt | Middle shaft to screw. 122 mm pitch length, 61 teeth. |
| 1 | Ø5 to Ø8 shaft coupler | ALT. Ø14 × 22, set screws 5 from ends. |
| 1 | Ø5 to Ø5 shaft coupler | AZ. Ø14 × 22, set screws 5 from ends. |

## Bearings

| Qty | Part | Use and fit |
| ---: | --- | --- |
| 3 | 625ZZ, 5 × 16 × 5 | Two middle shaft bearings and one ALT screw-side support. |
| 2 | F8-16M thrust set, 8 × 16 × 5 | One each side of the ALT rear block. Measured stack 4.89. |
| 2 | F5-10M thrust set, 5 × 10 × 4 | One each side of the AZ bridge. |
| 2 | Flanged radial bearing, 12 × 28 × 8 | ALT pivot. Ø30 flange, 2 thick within overall 8. Buy by dimensions. |
| 1 | Linear bearing, 5 × 10 × 14 | AZ slider on the smooth guide. |
| 1 | 51111 thrust set, 16 overall | AZ turntable. Ø78 washers, 4.74 thick. Lower bore Ø57. Verify tapered cage clearance. |
| 1 | F6006 flanged bearing, 30 × 55 × 13 | AZ hub. Ø58.25 flange, 3.25 thick. |

## Rods and traveling nuts

| Qty | Part | Use and fit |
| ---: | --- | --- |
| 1 | Ø5 × 48.3 smooth shaft | **Verify.** ALT intermediate shaft. Estimated length. Measure pulley stack before cutting. |
| 1 | Ø5 × 38 smooth shaft | ALT stub from coupler to front bearing. |
| 1 | M8 × 1.25 threaded rod, 80 overall | **Verify.** ALT. Confirm usable length, pitch and coupler engagement before cutting. |
| 1 | M8 × 1.25 barrel nut, Ø11.5 × 20 mm | ALT. Centered transverse thread, 11.7 cradle pocket. |
| 1 | Ø5 × 59.69 smooth guide | AZ. Measured Ø4.99. |
| 1 | Ø5 × 22 output pin | AZ. Seat 9 in slider, leave 13 exposed. |
| 1 | M5 × 0.8 threaded rod | AZ. Leave 54.5 exposed beyond coupler. Add engagement length for the cut. |
| 1 | M5 × 0.8 brass heat-set insert | AZ. Length 10, Ø5.90 root, Ø6.99 knurls. Trial pilot Ø6.3. |
| 2 | Ø5 × 7 alignment pins | **Optional.** Saddle to housing. Use shaft offcuts. |

## Screws and bolts

The base uses **40 screws and bolts plus 25 nuts** in the fastener tables, including the six head attachment screws. The full accessory set adds 12 screws and six nuts. These counts exclude the barrel nut, heat-set insert, jack nut and set screws supplied with pulleys and couplers. Rows marked **Verify** are included at their modeled sizes. Check them before ordering.

| Qty | Part | Use and fit |
| ---: | --- | --- |
| 3 | M3 × 8 socket screw | OAE PCB. Check post depth. |
| 2 | M3 × 8 socket screw | ALT motor ears. |
| 4 | M3 × 8 socket screw | Two per intermediate bearing cap, into tapped plastic. |
| 1 | M3 × 12 socket screw | Left ALT cover hole when facing the cover. Tap both cover holes M3 in the drive block. |
| 4 | M3 × 16 socket screw | Two AZ motor, right ALT cover and underside GPS post. |
| 7 | M4 × 8 socket screw | Six saddle joint and one underside AZ lid screw. Ø7 × 4 heads. |
| 4 | M4 × 16 socket screw | Housing lid from above. |
| 4 | M4 × 30 socket screw | **Verify.** ALT rear block. Check seating and thread reach. |
| 2 | M4 × 35 socket screw | **Verify.** ALT drive block. Confirm clearance at both feet. |
| 6 | M5 × 16 socket screw | **Verify.** Cradle to head only. Nominal 9 grip leaves 7 engagement. Verify actual tapped depth before use. |
| 2 | M5 × 35 socket screw | Two-bolt azimuth hub. |
| 1 | M12 × 100 socket bolt | ALT pivot. Ø18 × 12 head and 60 smooth shank. |

## Nuts

| Qty | Part | Use and fit |
| ---: | --- | --- |
| 5 | M3 hex nut | Two ALT motor, two AZ motor and one GPS lid post. |
| 12 | M4 hex nut | Six saddle, four rear block and two drive block. Saddle requires 7 across flats × 3.2. |
| 2 | M5 hex nut | AZ hub. 8 across flats × 4. |
| 2 | M5 × 0.8 thin hex nut | AZ screw thrust stack. 8 across flats × 2.7. |
| 2 | M8 × 1.25 hex nut | ALT screw thrust stack. 13 across flats, measured 6.62 thick. |
| 2 | M12 hex nut | One tripod captive nut and one ALT pivot nut. 18.75 across flats × 9.85. Match each thread. |

## Controller and power

| Qty | Part | Use and fit |
| ---: | --- | --- |
| 1 | OpenAstroExplorer V1.0 controller PCB | Populated board with headers and terminals. Check the approximately 75 × 80 footprint. |
| 1 | ESP32 development board | 30-pin layout. Check USB alignment. |
| 2 | TMC2209 stepper driver modules | One each for RA and DEC on the OAE controller. Check whether your electronics kit includes them. |
| 2 | A4988 stepper driver modules | OAE reference configuration for ALT and AZ. Match driver pinout, motor conversion and current settings. |
| 1 | 5.5 × 2.1 DC panel jack with nut | 12 V input. Ø7.25 hole, 8 barrel length, internal nut 11 across flats × 1.9. |
| 1 | Compatible 12 V DC supply | Match jack polarity and size for the installed controller and loads. |
| 2 | Motor leads with matching connectors | One per axis. Verify pinout and connector size for the actual motor wiring. |
| 1 | Power wiring kit | Jack leads, terminal connections, insulation and strain relief. |

## Optional electronics and fasteners

**Choose one display setup.** For new builds, use the [ESP32-C3 touchscreen](../firmware/touch/README.md). It replaces both the XIAO and the round LCD. Keep the OAE V1 and add an MPU6050 for leveling and a GPS receiver for satellite time and location. Verify the P1 pinout and carrier 200 clearance on your board before assembly. The packing and bracket hardware below describe the original XIAO assembly.


| Qty | Part | Use and fit |
| ---: | --- | --- |
| 1 | [DIYmalls / Guition ESP32-2424S012C-I](../firmware/touch/README.md) | Preferred. Integrated ESP32-C3, 240 × 240 GC9A01 display and CST816 touch controller. |
| 1 | [Matching four-pin P1 lead](../firmware/touch/README.md#wiring) | Touchscreen only. Check whether supplied. Use GND, SDA and SCL. Leave the supply lead insulated during USB testing. |
| 1 | Round LCD module | XIAO option only. Ø35.3 glass, Ø38.01 PCB, 4.68 glass to highest chip, 8.2 header projection. |
| 1 | Seeed Studio XIAO SAMD21 | Alternative level-only display controller, 21.06 × 17.79 PCB. |
| 1 | MPU6050 breakout | 20.2 × 15.7, mounting holes 16.2 apart. |
| 1 | GPS receiver PCB | NEO-6M only. 36.56 × 25.95, hole pattern 31.56 × 20.95. |
| 1 | GPS patch antenna with coax | NEO-6M only. 28.46 × 28.3 backing, 25.5 square ceramic. |
| 1 | DORHEA ATGM336H kit | Alternative to NEO-6M. Check 13 × 16 PCB and 20.2 × 6.1 × 6.18 antenna. |
| 1 | Electronics-safe neutral-cure silicone | Retains the optional screen blank or the ATGM336H receiver and antenna. |
| 1 | Accessory wiring kit | Headers, Dupont sockets and leads for installed modules. |
| 1 | Display packing set | XIAO option. Two PCB pads, edge gasket and insulating film. Adjust to fit. |
| 2 | M2 × 4 screw | MPU6050. Verify post depth. |
| 2 | M3 × 25 socket screw | XIAO display bracket. |
| 4 | M3 × 8 socket screw | NEO-6M only. GPS board to carrier. |
| 4 | M3 × 10 socket screw | Two GPS carrier feet and two antenna cover screws. |
| 6 | M3 hex nut | Two antenna cover nuts for either kit. Add four PCB nuts for NEO-6M only. |

## Workshop supplies

| Qty | Part | Use and fit |
| ---: | --- | --- |
| 1 | Filament supply | ASA-CF recommended for structural parts. Use unfilled material for the GPS cap and carrier. Estimate quantities in your slicer. |
| 1 | Compatible grease | ALT rod and barrel nut. |
| 1 | Thread retention supplies | For the screw retaining nuts. Keep compound away from bearings and plastic. Check compatibility. |
| 1 | Mounting tape | **Optional.** USB frame. Check fit against the connector. |

## Printed parts

Select [common](../stl/common) and **one** matching set, [left](../stl/left) or [right](../stl/right). See [screen orientation](base.md#screen-orientation). Print each selected STL once in the supplied orientation. Install two spacer rings and keep the third as a spare.

| Set | File | Use |
| --- | --- | --- |
| Common | [011-GPS-cover-unfilled](../stl/common/011-GPS-cover-unfilled.stl) | Optional |
| Optional | [011-ATGM336H](../stl/optional/ATGM336H/011-ATGM336H.stl) | Replaces the original 011 for the ATGM336H antenna |
| Common | [046-az-guided-slider](../stl/common/046-az-guided-slider.stl) | Print one |
| Common | [051-inner-race-pedestal](../stl/common/051-inner-race-pedestal.stl) | Print one |
| Common | [056-two-bolt-hub](../stl/common/056-two-bolt-hub.stl) | Print one |
| Common | [079-east-pivot-washer](../stl/common/079-east-pivot-washer.stl) | Print one |
| Common | [081-west-pivot-washer](../stl/common/081-west-pivot-washer.stl) | Print one |
| Common | [150-GPS-receiver-carrier-unfilled](../stl/common/150-GPS-receiver-carrier-unfilled.stl) | Optional |
| Optional | [150-ATGM336H](../stl/optional/ATGM336H/150-ATGM336H.stl) | Replaces the original 150 for the ATGM336H receiver |
| Common | [164-locating-ring](../stl/common/164-locating-ring.stl) | Print one |
| Common | [175-USB-frame](../stl/common/175-USB-frame.stl) | Print one |
| Common | [177-USB-blank](../stl/common/177-USB-blank.stl) | Optional |
| Common | [183-inner-locating-ring](../stl/common/183-inner-locating-ring.stl) | Print one |
| Common | [214-upper-washer-catch](../stl/common/214-upper-washer-catch.stl) | Print one |
| Common | [215-tripod-saddle](../stl/common/215-tripod-saddle.stl) | Print one |
| Common | [cover](../stl/common/cover.stl) | Print one |
| Common | [cradle](../stl/common/cradle.stl) | Print one |
| Optional | [screen-blank](../stl/optional/screen-blank.stl) | One for either housing without a display. [Fit instead of carrier 200](base.md#screen-blank). |
| Optional | [cam-test](../stl/optional/cam-test.stl) | Check cam pin fit before printing the drive block |
| Common | [drive-block](../stl/common/drive-block.stl) | Print one |
| Common | [motor-service](../stl/common/motor-service.stl) | Two caps, two nut keepers and the removable cam |
| Common | [rear-block](../stl/common/rear-block.stl) | Print one |
| Common | [spacers](../stl/common/spacers.stl) | Use two axial spacers and keep one spare |
| Common | [yoke](../stl/common/yoke.stl) | Print one |
| Left | [028-left-electronics-housing](../stl/left/028-left-electronics-housing.stl) | Left screen only |
| Left | [037-left-lid](../stl/left/037-left-lid.stl) | Left screen only |
| Left | [200-left-display-carrier](../stl/left/200-left-display-carrier.stl) | Left screen only · optional |
| Right | [028-electronics-housing](../stl/right/028-electronics-housing.stl) | Right screen only |
| Right | [037-bridge-face-down](../stl/right/037-bridge-face-down.stl) | Right screen only |
| Right | [200-reinforced-display-carrier](../stl/right/200-reinforced-display-carrier.stl) | Right screen only · optional |
