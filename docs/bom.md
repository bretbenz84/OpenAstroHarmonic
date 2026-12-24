# Bill of materials for one 9:1 adjustment base

[Download the CSV](https://raw.githubusercontent.com/bretbenz84/OpenAstroHarmonic/main/docs/bom.csv) · [Base assembly](base.md) · [Altitude assembly](altitude.md)

These quantities cover the OpenAstroHarmonic base, yoke, cradle and both adjustment axes. The six screws joining the cradle to the head are included. The ZXS17 head itself, its internal hardware, RA and DEC electronics, tripod and tripod drawbolt are excluded. Count parts you already own before ordering.

**Drive summary** — Two geared steppers, no servos, four pulleys and two closed belts. The bearing count is **12 complete units** including the linear bearing and four thrust sets for the adjustment screws. All shaft and fastener dimensions are in millimeters. Screw lengths are measured under the head.

## OAE board and electronics

- [OpenAstroTech shop — OpenAstroExplorer PCB and electronics](https://shop.openastrotech.com/products/openastroexplorer-electronics). Check the selected option and contents. The PCB and electronics are available separately.
- [OAE board fabrication files](https://github.com/OpenAstroTech/OpenAstroExplorer/tree/master/PCB) and [OpenAstroTech wiring and motor guide](https://wiki.openastrotech.com/en/Knowledge/Electronics). Check the board revision, motor wiring and driver configuration before connecting power.

The controller list assumes an assembled OAE board. Only the drivers for altitude (ALT) and azimuth (AZ) are counted. The optional display, level sensor and GPS are separate additions. This prototype still needs a physical fit check, particularly the [bearing catch and its lock](base.md#azimuth-bearing-stack). A locking method has yet to be selected.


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
| 1 | M8 × 1.25 cross dowel, Ø11.5 × 20 | ALT. Centered transverse thread, 11.7 cradle pocket. |
| 1 | Ø5 × 59.69 smooth guide | AZ. Measured Ø4.99. |
| 1 | Ø5 × 22 output pin | AZ. Seat 9 in slider, leave 13 exposed. |
| 1 | M5 × 0.8 threaded rod | AZ. Leave 54.5 exposed beyond coupler. Add engagement length for the cut. |
| 1 | M5 × 0.8 brass heat-set insert | AZ. Length 10, Ø5.90 root, Ø6.99 knurls. Trial pilot Ø6.3. |
| 2 | Ø5 × 7 alignment pins | **Optional.** Saddle to housing. Use shaft offcuts. |

## Screws and bolts

The base uses **37 screws and bolts plus 26 nuts** in the fastener tables, including the six head attachment screws. The full accessory set adds 12 screws and six nuts. These counts exclude the cross dowel, heat-set insert, jack nut and set screws supplied with pulleys and couplers. Rows marked **Verify** are included at their modeled sizes. Check them before ordering.

| Qty | Part | Use and fit |
| ---: | --- | --- |
| 3 | M3 × 8 socket screw | OAE PCB. Check post depth. |
| 2 | M3 × 8 socket screw | ALT motor ears. |
| 4 | M3 × 16 socket screw | Two AZ motor and two ALT cover. Tap one cover hole M3. |
| 1 | M3 × 25 socket screw | AZ guide stop. |
| 6 | M4 × 8 socket screw | Saddle joint. Ø7 × 4 heads. |
| 6 | M4 × 16 socket screw | Housing lid. |
| 4 | M4 × 30 socket screw | **Verify.** ALT rear block. Check seating and thread reach. |
| 2 | M4 × 35 socket screw | **Verify.** ALT drive block. Confirm clearance at both feet. |
| 6 | M5 × 16 socket screw | **Verify.** Cradle to head only. Nominal 9 grip leaves 7 engagement. Verify actual tapped depth before use. |
| 2 | M5 × 35 socket screw | Two-bolt azimuth hub. |
| 1 | M12 × 100 socket bolt | ALT pivot. Ø18 × 12 head and 60 smooth shank. |

## Nuts

| Qty | Part | Use and fit |
| ---: | --- | --- |
| 6 | M3 hex nut | Two ALT motor, one cover, two AZ motor and one guide stop. |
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
| 2 | A4988 stepper driver modules | OAE reference configuration for ALT and AZ. Match driver pinout, motor conversion and current settings. |
| 1 | 5.5 × 2.1 DC panel jack with nut | 12 V input. Ø7.25 hole, 8 barrel length, internal nut 11 across flats × 1.9. |
| 1 | Compatible 12 V DC supply | Match jack polarity and size for the installed controller and loads. |
| 2 | Motor leads with matching connectors | One per axis. Verify pinout and connector size for the actual motor wiring. |
| 1 | Power wiring kit | Jack leads, terminal connections, insulation and strain relief. |

## Optional electronics and fasteners

| Qty | Part | Use and fit |
| ---: | --- | --- |
| 1 | Round LCD module | Ø35.3 glass, Ø38.01 PCB, 4.68 glass to highest chip, 8.2 header projection. |
| 1 | Seeed Studio XIAO SAMD21 | Display controller, 21.06 × 17.79 PCB. |
| 1 | MPU6050 breakout | 20.2 × 15.7, mounting holes 16.2 apart. |
| 1 | GPS receiver PCB | 36.56 × 25.95, hole pattern 31.56 × 20.95. |
| 1 | GPS patch antenna with coax | 28.46 × 28.3 backing, 25.5 square ceramic. |
| 1 | Accessory wiring kit | Headers, Dupont sockets and leads for installed modules. |
| 1 | Display packing set | Two PCB pads, edge gasket and insulating film. Adjust to fit. |
| 2 | M2 × 4 screw | MPU6050. Verify post depth. |
| 2 | M3 × 25 socket screw | Display bracket. |
| 4 | M3 × 8 socket screw | GPS board to carrier. |
| 4 | M3 × 10 socket screw | Two GPS carrier feet and two antenna cover screws. |
| 6 | M3 hex nut | Four GPS board and two antenna cover. |

## Workshop supplies

| Qty | Part | Use and fit |
| ---: | --- | --- |
| 1 | Filament supply | Use slicer estimates for your settings. Use unfilled material for the GPS cap and carrier. |
| 1 | Compatible grease | ALT rod and barrel nut. |
| 1 | Thread retention supplies | For the screw retaining nuts. Keep compound away from bearings and plastic. Check compatibility. |
| 1 | Mounting tape | **Optional.** USB frame. Check fit against the connector. |

## Printed parts

Print each selected STL once in the supplied orientation. The shim file includes five matching pairs from 0.6 to 1.4 mm and three spacer rings. Install one pair and two rings. Start with 1.0 mm shims.

| Set | File | Use |
| --- | --- | --- |
| Altitude | [cover](../stl/altitude/cover.stl) | Print one |
| Altitude | [cradle](../stl/altitude/cradle.stl) | Print one |
| Altitude | [drive-block](../stl/altitude/drive-block.stl) | Print one |
| Altitude | [rear-block](../stl/altitude/rear-block.stl) | Print one |
| Altitude | [shims-and-spacers](../stl/altitude/shims-and-spacers.stl) | Select one shim pair and two spacers |
| Altitude | [yoke](../stl/altitude/yoke.stl) | Print one |
| Base | [011-GPS-cover-unfilled](../stl/base/011-GPS-cover-unfilled.stl) | Optional |
| Base | [028-electronics-housing](../stl/base/028-electronics-housing.stl) | Print one |
| Base | [037-bridge-face-down](../stl/base/037-bridge-face-down.stl) | Print one |
| Base | [046-az-guided-slider](../stl/base/046-az-guided-slider.stl) | Print one |
| Base | [051-inner-race-pedestal](../stl/base/051-inner-race-pedestal.stl) | Print one |
| Base | [056-two-bolt-hub](../stl/base/056-two-bolt-hub.stl) | Print one |
| Base | [079-east-pivot-washer](../stl/base/079-east-pivot-washer.stl) | Print one |
| Base | [081-west-pivot-washer](../stl/base/081-west-pivot-washer.stl) | Print one |
| Base | [150-GPS-receiver-carrier-unfilled](../stl/base/150-GPS-receiver-carrier-unfilled.stl) | Optional |
| Base | [164-locating-ring](../stl/base/164-locating-ring.stl) | Print one |
| Base | [175-USB-frame](../stl/base/175-USB-frame.stl) | Print one |
| Base | [177-USB-blank](../stl/base/177-USB-blank.stl) | Optional |
| Base | [183-inner-locating-ring](../stl/base/183-inner-locating-ring.stl) | Print one |
| Base | [200-reinforced-display-carrier](../stl/base/200-reinforced-display-carrier.stl) | Optional |
| Base | [214-upper-washer-catch](../stl/base/214-upper-washer-catch.stl) | Print one |
| Base | [215-tripod-saddle](../stl/base/215-tripod-saddle.stl) | Print one |
