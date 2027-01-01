# Bill of materials for one 9:1 adjustment base

[Download the CSV](bom.csv) · [Base assembly](base.md) · [Altitude assembly](altitude.md)

These quantities cover the Open AstroWedge PA base, yoke, cradle and both adjustment axes. The six screws joining the cradle to the head are included. The ZXS17 head itself, its internal hardware, tripod and tripod drawbolt are excluded. Count parts you already own before ordering.

**Drive summary** — Two geared steppers, no servos, four pulleys and two closed belts. The bearing count is **12 complete units** including the linear bearing and four thrust sets for the adjustment screws. All shaft and fastener dimensions are in millimeters. Screw lengths are measured under the head.

## One-build budget in US dollars

**$249.33 to buy the parts** with ELEGOO ASA-CF and the SKDIN flanged hub bearing. **$265.50 with the [VXB sealed hub bearing](https://vxb.com/products/f6006-2rs-flange-ball-bearing-sealed-bore-dia-30mm)** instead. These are item prices for a US buyer checked December 31, 2026 (Pacific time). Add shipping, import charges and tax. A small saving on a single part can disappear at checkout.

**Add the cost of one [USB-C power pigtail](../firmware/touch/README.md#wiring) for the touchscreen.** It is unpriced and excluded from all totals.

This basket includes the 9:1 base, left-hand housing, carrier 200 allowance, OAE PCB and electronics, power supply, C3 touchscreen, MPU6050 and ATGM336H kit. It excludes the head, tripod, tools, optional alignment pins, mounting tape, spare material and alternate display and GPS kits. Right-hand prints use the same hardware and spool count.

| Group | Buy whole packs | One build |
| --- | ---: | ---: |
| Motors and transmission | $20.11 | $20.11 |
| Bearings | $33.59 | $30.20 |
| Rods and traveling nuts | $28.02 | $6.74 |
| Screws and bolts | $7.52 | $7.52 |
| Nuts | $1.67 | $1.67 |
| Controller and power | $58.03 | $58.03 |
| Optional electronics and fasteners | $48.83 | $48.83 |
| Workshop supplies | $51.56 | $34.48 |
| **Total** | **$249.33** | **$207.58** |

**Buy** counts whole packs. **One build** allocates bearings, rods, inserts, barrel nuts and filament by quantity used. Small workshop supplies and wiring kits count at full cost in both columns. The difference represents leftover inventory. **Already have the populated OAE and its plug-in electronics?** Subtract $37.00 for a remaining purchase of **$212.33** with SKDIN.

[Download the itemized CSV](bom.csv) for quantities, pack sizes, product links, Amazon comparisons and estimated grams per print. Sum only **Buy USD** for the shopping total. **Used USD** is a separate estimate. Rows with zero selected quantity are alternatives. Amazon search links are provided for comparison when no specific listing was selected.

### Check before buying

- **Central AZ hub** uses a flanged F6006. [SKDIN F6006ZZ](https://www.skdin.com/products/productid-F6006zz) lists a 58.25 mm flange, 3.25 mm thick, with metal shields. [VXB F6006-2RS, item 1119-9453](https://vxb.com/products/f6006-2rs-flange-ball-bearing-sealed-bore-dia-30mm) is the sealed option from the original build supplier. Its listing gives 30 × 55 × 13 mm. Verify the flange dimensions with VXB. The [Amazon multi-size listing](https://www.amazon.com/dp/B0HT2HG641) does not confirm the flange dimensions. Avoid plain 6006 bearings. The 51111 thrust set sits separately in the turntable.
- **ALT drive** needs two each of the 16T and 48T pulleys for 6 mm belts, with 5 mm bores. Confirm hub clearance and set screws. At [DIYCNC](https://diycncmart.com/product/2gt-6mm-timing-belt-closed-loop/), select the 96–142 mm range twice and put **one 122 mm loop and one 142 mm loop** in the order notes.
- **M8 barrel nut** is a price allowance. The linked listing confirms M8 × 20 but omits the body diameter. Require a centered M8 × 1.25 thread and Ø11.5 body for the 11.7 pocket. A Ø12 body is too large. Check the five **Verify** rows, pivot grip length, tripod thread, bearing clearances and positive lock before use.
- **Electronics** use the populated OAE board and one Electronics option. Keep the [C3 housing fit and wiring checks](../firmware/touch/README.md). Confirm the supply connector, polarity and available current for your hardware.

### Filament options

Estimated **990.3 g ASA-CF** for the left build or **992.9 g** for the right, plus **7.8 g plain ASA** for the ATGM336H cap and carrier. A single structural spool has very little margin. Slice before ordering. With a second full ELEGOO ASA-CF spool the SKDIN basket is **$272.32**.

| Structural filament | 1 kg | Build with SKDIN | Build with VXB |
| --- | ---: | ---: | ---: |
| [ELEGOO ASA-CF](https://us.elegoo.com/products/asa-cf?variant=44479874433127) | $22.99 | $249.33 | $265.50 |
| [VOXELAB Carbon Fiber ASA](https://www.amazon.com/dp/B0CKWS6DRX) | $18.99 | $245.33 | $261.50 |
| [FilaBees ASA-CF](https://www.amazon.com/dp/B0D7VZCF88) | $18.99 | $245.33 | $261.50 |
| [Creator Carbon Fiber ASA](https://www.amazon.com/dp/B0DWMCWDNS) | $18.99 | $245.33 | $261.50 |
| [IEMAI ASA-CF](https://www.amazon.com/dp/B0GRV5Y8DK) | $19.70 | $246.04 | $262.21 |
| [Flashforge ASA-CF](https://www.flashforge.com/products/asa-cf) | $25.99 | $252.33 | $268.50 |

Each total also includes [one 1 kg spool of unfilled ELEGOO ASA](https://us.elegoo.com/products/asa-filament-1-75mm-colored-1kg?variant=43734194651317) at $16.99. Subtract that if you have suitable scraps. Compare the material and print profile before switching brands. These prices assume the same spool count. Mechanical performance can vary.

The estimate uses STL volume and 0.4 mm cross sections to approximate walls, skins and infill. It follows the [altitude print settings](altitude.md), assumes six walls and 50% infill elsewhere, 1.2 mm skins, 1.10 g/cm³ density and 10% extra for supports and waste. It includes the three spacers, excludes the USB blank and test pieces, and counts the selected prints once. Actual slicer results take precedence.

### Supplier subtotals

| Seller | Buy |
| --- | ---: |
| Amazon | $127.58 |
| ELEGOO | $39.98 |
| OpenAstroTech | $37.00 |
| SKDIN | $10.10 |
| Bolt Depot | $9.99 |
| DIYCNC | $7.14 |
| 123Bearing | $6.51 |
| Harfington | $6.43 |
| Avid RC | $3.00 |
| Makerfabs | $1.60 |

**Fewer orders.** To reduce ten sellers to six, move [three 625ZZ bearings](https://www.skdin.com/products/productid-625zz) to SKDIN at $1.13 each. Buy [two motors](https://www.amazon.com/dp/B07V5V2FZX) at $2.95 each, [the 5 to 5 mm coupling](https://www.amazon.com/dp/B07P6X8WF1) at $9.09 and [the 51111 set](https://www.amazon.com/dp/B0CM6JYR4L) at $8.99 on Amazon. These replace the Avid RC, Makerfabs, Harfington and 123Bearing orders. The SKDIN/ELEGOO basket becomes **$259.16**. Choose this route if it saves more than $9.83 in shipping. The ULN2003 boards supplied with those motors are spares.

The [OAE PCB](https://shop.openastrotech.com/products/openastroexplorer-electronics) (€10.49) and [Electronics option](https://shop.openastrotech.com/products/openastroexplorer-electronics?variant=51481320456459) (€24.47) use the [December 31 ECB reference rate](https://www.ecb.europa.eu/stats/policy_and_exchange_rates/euro_reference_exchange_rates/html/eurofxref-graph-usd.en.html) of $1.0585 per euro. Board-mounted parts are counted in the PCB. The electronics option covers the ESP32, both pairs of drivers, barrel jack and two cables. The two adjustment motors are purchased separately. Check the options in your region before ordering.

**Reading the tables.** Prices are per purchase unit. The last column is the amount included in the selected build. Alternate parts show their purchase price and a dash. Shared parts are charged once. The CSV retains the full accessory quantities. The ATGM336H build uses only two of the six optional M3 nuts.

## Before ordering

1. Choose one [screen layout](base.md#screen-orientation). Print the common parts and the matching housing and lid. Choose [one display option](#optional-electronics-and-fasteners) first. Only the XIAO uses carrier 200.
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

| Qty | Part | Use and fit | Unit or pack | Buy |
| ---: | --- | --- | ---: | ---: |
| 2 | 28BYJ-48 geared stepper, 5 V | One per axis. Ø5 shaft, 9.5 projection, 35 mounting centers. Check bipolar conversion for the selected drivers. | [$0.80](https://www.makerfabs.com/28byj-48-stepper-motor-5v.html) | $1.60 |
| 2 | 16T 2GT pulley, Ø5 bore | Motor and middle shaft. Ø12.88 × 14, with set screws. | [$0.69](https://diycncmart.com/product/gt2-synchronous-pulley-6mm-belt/) | $1.38 |
| 2 | 48T 2GT pulley, Ø5 bore | Middle and screw shafts. Ø32.56 rim, 9.95 toothed section, Ø20 × 7 hub. Include set screws. | [$1.99](https://diycncmart.com/product/gt2-30-80-teeth-synchronous-pulley-for-6mm-belt/) | $3.98 |
| 1 | 142-2GT-6 closed belt | Motor to middle shaft. 142 mm pitch length, 71 teeth. | [$0.89](https://diycncmart.com/product/2gt-6mm-timing-belt-closed-loop/) | $0.89 |
| 1 | 122-2GT-6 closed belt | Middle shaft to screw. 122 mm pitch length, 61 teeth. | [$0.89](https://diycncmart.com/product/2gt-6mm-timing-belt-closed-loop/) | $0.89 |
| 1 | Ø5 to Ø8 shaft coupler | ALT. Ø14 × 22, set screws 5 from ends. | [$4.94](https://www.amazon.com/dp/B0DC6X9R9R) | $4.94 |
| 1 | Ø5 to Ø5 shaft coupler | AZ. Ø14 × 22, set screws 5 from ends. | [$6.43](https://www.harfington.com/products/p-1151243) | $6.43 |

## Bearings

| Qty | Part | Use and fit | Unit or pack | Buy |
| ---: | --- | --- | ---: | ---: |
| 3 | 625ZZ, 5 × 16 × 5 | Two middle shaft bearings and one ALT screw-side support. | [$1.00](https://www.avidrc.com/product/p/558/5x16x5-Metal) | $3.00 |
| 2 | F8-16M thrust set, 8 × 16 × 5 | One each side of the ALT rear block. Measured stack 4.89. | [$1.62](https://www.skdin.com/products/productid-F8-16M) | $3.24 |
| 2 | F5-10M thrust set, 5 × 10 × 4 | One each side of the AZ bridge. | [$1.52](https://www.skdin.com/products/productid-F5-10M) | $3.04 |
| 2 | F6001ZZ flanged radial bearing, 12 × 28 × 8 | ALT pivot. Ø30 flange, 2 thick within overall 8. Buy by dimensions. | [$7.19 / 2](https://www.amazon.com/dp/B07SKWJLHR) | $7.19 |
| 1 | LM5UU, 5 × 10 × 15 | AZ slider. The original bearing measured 14 mm long. A 15 mm bearing also fits this build. | [$6.79 / 2](https://www.amazon.com/dp/B0FQV5HLFK) | $6.79 |
| 1 | 51111 thrust set, 16 overall | AZ turntable. Ø78 washers, 4.74 thick. Lower bore Ø57. Verify tapered cage clearance. | [$6.51](https://www.123bearing.com/bearing-housing/deep-groove-bearing/thrust/51111) | $6.51 |
| 1 | F6006 flanged bearing, 30 × 55 × 13 | Central AZ hub. [VXB sealed option $19.99](https://vxb.com/products/f6006-2rs-flange-ball-bearing-sealed-bore-dia-30mm). Ø58.25 flange, 3.25 thick. | [$3.82](https://www.skdin.com/products/productid-F6006zz) | $3.82 |

## Rods and traveling nuts

| Qty | Part | Use and fit | Unit or pack | Buy |
| ---: | --- | --- | ---: | ---: |
| 1 | Ø5 × 48.3 smooth shaft | **Verify.** ALT intermediate shaft. Estimated length. Measure pulley stack before cutting. Share the rod pack with the other smooth cuts. | [$5.76 / 2 × 200 mm](https://www.amazon.com/dp/B0HPFRDZRN) | $5.76 |
| 1 | Ø5 × 38 smooth shaft | ALT stub from coupler to front bearing. | [Included](https://www.amazon.com/dp/B0HPFRDZRN) | $0.00 |
| 1 | M8 × 1.25 threaded rod, 80 overall | **Verify.** ALT. Confirm usable length, pitch and coupler engagement before cutting. | [$6.09 / 2 × 100 mm](https://www.amazon.com/dp/B0HCZYR625) | $6.09 |
| 1 | M8 × 1.25 barrel nut, Ø11.5 × 20 mm | ALT. Confirm diameter with seller. Centered transverse thread, 11.7 cradle pocket. | [$3.99 / 12](https://www.amazon.com/dp/B0D2NDW98T) | $3.99 |
| 1 | Ø5 × 59.69 smooth guide | AZ. Measured Ø4.99. | [Included](https://www.amazon.com/dp/B0HPFRDZRN) | $0.00 |
| 1 | Ø5 × 22 output pin | AZ. Seat 9 in slider, leave 13 exposed. | [Included](https://www.amazon.com/dp/B0HPFRDZRN) | $0.00 |
| 1 | M5 × 0.8 threaded rod | AZ. Leave 54.5 exposed beyond coupler. Add engagement length for the cut. | [$4.99 / 250 mm](https://www.amazon.com/dp/B087LTNSMN) | $4.99 |
| 1 | M5 × 0.8 brass heat-set insert | AZ. Length 10, Ø5.90 root, Ø6.99 knurls. Trial pilot Ø6.3. | [$7.19 / 30](https://www.amazon.com/dp/B0HC6QHXY5) | $7.19 |
| 2 | Ø5 × 7 alignment pins | **Optional.** Saddle to housing. Use shaft offcuts. | [Included](https://www.amazon.com/dp/B0HPFRDZRN) | — |

## Screws and bolts

The base uses **40 screws and bolts plus 25 nuts** in the fastener tables, including the six head attachment screws. The full accessory set adds 12 screws and six nuts. These counts exclude the barrel nut, heat-set insert, jack nut and set screws supplied with pulleys and couplers. Rows marked **Verify** are included at their modeled sizes. Check them before ordering.

| Qty | Part | Use and fit | Unit or pack | Buy |
| ---: | --- | --- | ---: | ---: |
| 3 | M3 × 8 socket screw | OAE PCB. Check post depth. | [$0.11](https://boltdepot.com/Product-Details?product=13635) | $0.33 |
| 2 | M3 × 8 socket screw | ALT motor ears. | [$0.11](https://boltdepot.com/Product-Details?product=13635) | $0.22 |
| 4 | M3 × 8 socket screw | Two per intermediate bearing cap, into tapped plastic. | [$0.11](https://boltdepot.com/Product-Details?product=13635) | $0.44 |
| 1 | M3 × 12 socket screw | Left ALT cover hole when facing the cover. Tap both cover holes M3 in the drive block. | [$0.12](https://boltdepot.com/Product-Details?product=13637) | $0.12 |
| 4 | M3 × 16 socket screw | Two AZ motor, right ALT cover and underside GPS post. | [$0.12](https://boltdepot.com/Product-Details?product=13638) | $0.48 |
| 7 | M4 × 8 socket screw | Six saddle joint and one underside AZ lid screw. Ø7 × 4 heads. | [$0.12](https://boltdepot.com/Product-Details?product=6505) | $0.84 |
| 4 | M4 × 16 socket screw | Housing lid from above. | [$0.13](https://boltdepot.com/Product-Details?product=6509) | $0.52 |
| 4 | M4 × 30 socket screw | **Verify.** ALT rear block. Check seating and thread reach. | [$0.17](https://boltdepot.com/Product-Details?product=6512) | $0.68 |
| 2 | M4 × 35 socket screw | **Verify.** ALT drive block. Confirm clearance at both feet. | [$0.20](https://boltdepot.com/Product-Details?product=6513) | $0.40 |
| 6 | M5 × 16 socket screw | **Verify.** Cradle to head only. Nominal 9 grip leaves 7 engagement. Verify actual tapped depth before use. | [$0.14](https://boltdepot.com/Product-Details?product=6522) | $0.84 |
| 2 | M5 × 35 socket screw | Two-bolt azimuth hub. | [$0.21](https://boltdepot.com/Product-Details?product=6526) | $0.42 |
| 1 | M12 × 100 socket bolt | ALT pivot. Ø18 × 12 head and 60 smooth shank. | [$2.23](https://boltdepot.com/Product-Details?product=6616) | $2.23 |

## Nuts

| Qty | Part | Use and fit | Unit or pack | Buy |
| ---: | --- | --- | ---: | ---: |
| 5 | M3 hex nut | Two ALT motor, two AZ motor and one GPS lid post. | [$0.05](https://boltdepot.com/Product-Details?product=4783) | $0.25 |
| 12 | M4 hex nut | Six saddle, four rear block and two drive block. Saddle requires 7 across flats × 3.2. | [$0.05](https://boltdepot.com/Product-Details?product=4784) | $0.60 |
| 2 | M5 hex nut | AZ hub. 8 across flats × 4. | [$0.05](https://boltdepot.com/Product-Details?product=4785) | $0.10 |
| 2 | M5 × 0.8 thin hex nut | AZ screw thrust stack. 8 across flats × 2.7. | [$0.06](https://boltdepot.com/Product-Details?product=13571) | $0.12 |
| 2 | M8 × 1.25 hex nut | ALT screw thrust stack. 13 across flats, measured 6.62 thick. | [$0.06](https://boltdepot.com/Product-Details?product=4788) | $0.12 |
| 2 | M12 hex nut | One tripod captive nut and one ALT pivot nut. 18.75 across flats × 9.85. Match each thread. | [$0.24](https://boltdepot.com/Product-Details?product=4790) | $0.48 |

## Controller and power

| Qty | Part | Use and fit | Unit or pack | Buy |
| ---: | --- | --- | ---: | ---: |
| 1 | OpenAstroExplorer V1.0 controller PCB | Populated board with headers and terminals. Check the approximately 75 × 80 footprint. | [$11.10](https://shop.openastrotech.com/products/openastroexplorer-electronics) | $11.10 |
| 1 | ESP32 development board | OAE Electronics kit, including drivers, jack and leads. 30-pin layout. Check USB alignment. | [OAE kit $25.90](https://shop.openastrotech.com/products/openastroexplorer-electronics?variant=51481320456459) | $25.90 |
| 2 | TMC2209 stepper driver modules | One each for RA and DEC on the OAE controller. Check whether your electronics kit includes them. | [Included](https://shop.openastrotech.com/products/openastroexplorer-electronics?variant=51481320456459) | $0.00 |
| 2 | A4988 stepper driver modules | OAE reference configuration for ALT and AZ. Match driver pinout, motor conversion and current settings. | [Included](https://shop.openastrotech.com/products/openastroexplorer-electronics?variant=51481320456459) | $0.00 |
| 1 | 5.5 × 2.1 DC panel jack with nut | 12 V input. Ø7.25 hole, 8 barrel length, internal nut 11 across flats × 1.9. | [Included](https://shop.openastrotech.com/products/openastroexplorer-electronics?variant=51481320456459) | $0.00 |
| 1 | Compatible 12 V DC supply | Match jack polarity and size for the installed controller and loads. | [$9.99](https://www.amazon.com/dp/B08C594VNP) | $9.99 |
| 2 | Motor leads with matching connectors | One per axis. Verify pinout and connector size for the actual motor wiring. | [Included](https://shop.openastrotech.com/products/openastroexplorer-electronics?variant=51481320456459) | $0.00 |
| 1 | Power wiring kit | Jack leads, terminal connections, insulation and strain relief. | [$5.55 / 10 ft](https://www.amazon.com/dp/B0D967M3XJ) | $5.55 |
| 1 | Heat shrink kit | Insulate wiring terminations. | [$5.49 / 114 pcs](https://www.amazon.com/dp/B0DRKLWLY5) | $5.49 |

## Optional electronics and fasteners

**Choose one display setup.** For new builds, use the [ESP32-C3 touchscreen](../firmware/touch/README.md). It replaces both the XIAO and the round LCD. Keep the OAE V1 and add an MPU6050 for leveling and a GPS receiver for satellite time and location. Verify the P1 pinout and [test the touchscreen opening](../stl/optional/touch/README.md) before assembly. Omit carrier 200. The packing and bracket hardware below describe the original XIAO assembly.


| Qty | Part | Use and fit | Unit or pack | Buy |
| ---: | --- | --- | ---: | ---: |
| 1 | [DIYmalls / Guition ESP32-2424S012C-I](../firmware/touch/README.md) | Preferred. Integrated ESP32-C3, 240 × 240 GC9A01 display and CST816 touch controller. | [$23.98](https://www.amazon.com/dp/B0D63DRLGG) | $23.98 |
| 1 | [Matching four-pin P1 lead](../firmware/touch/README.md#wiring) | Touchscreen only. Included with the linked DIYmalls board. Use GND, SDA and SCL. Insulate the 3.3 V wire and leave it disconnected. | [Included](https://www.amazon.com/dp/B0D63DRLGG) | $0.00 |
| 1 | [Low-profile USB-C male power pigtail](../firmware/touch/README.md#wiring) | Touchscreen only. Two solderable leads for 5 V VBUS and GND from OAE POWERPINS. Check plug and cable clearance before bonding. | [Search](https://www.amazon.com/s?k=low+profile+USB+C+male+2+wire+power+pigtail) | Unpriced |
| 1 | Round LCD module | XIAO option only. Ø35.3 glass, Ø38.01 PCB, 4.68 glass to highest chip, 8.2 header projection. | [$6.99](https://www.amazon.com/dp/B0GR44PSBL) | — |
| 1 | Seeed Studio XIAO SAMD21 | Alternative level-only display controller, 21.06 × 17.79 PCB. | [$9.50](https://www.amazon.com/dp/B08CN5YSQF) | — |
| 1 | MPU6050 breakout | 20.2 × 15.7, mounting holes 16.2 apart. | [$1.99](https://www.amazon.com/dp/B07K8TVD2H) | $1.99 |
| 1 | GPS receiver PCB | NEO-6M only. 36.56 × 25.95, hole pattern 31.56 × 20.95. | [$8.99](https://www.amazon.com/dp/B0BBM2H5TX) | — |
| 1 | GPS patch antenna with coax | NEO-6M only. 28.46 × 28.3 backing, 25.5 square ceramic. | [Included](https://www.amazon.com/dp/B0BBM2H5TX) | — |
| 1 | DORHEA ATGM336H kit | Alternative to NEO-6M. Check 13 × 16 PCB and 20.2 × 6.1 × 6.18 antenna. | [$9.99](https://www.amazon.com/dp/B0GSZY9ZYB) | $9.99 |
| 1 | Electronics-safe neutral-cure silicone | Retains the optional screen blank or the ATGM336H receiver and antenna. | [$7.49](https://www.amazon.com/dp/B07PKRJPCR) | $7.49 |
| 1 | Accessory wiring kit | Headers, Dupont sockets and leads for installed modules. | [$4.58 / 40 leads](https://www.amazon.com/dp/B0H6ZDKT7B) | $4.58 |
| 1 | Display packing set | XIAO option. Two PCB pads, edge gasket and insulating film. Adjust to fit. | [Pads](https://www.adafruit.com/product/5019) + [film](https://www.adafruit.com/product/3057) $5.70 | — |
| 2 | M2 × 4 screw | MPU6050. Verify post depth. | [$0.13](https://boltdepot.com/Product-Details?product=22445) | $0.26 |
| 2 | M3 × 25 socket screw | XIAO display bracket. | [$0.13](https://boltdepot.com/Product-Details?product=13640) | — |
| 4 | M3 × 8 socket screw | NEO-6M only. GPS board to carrier. | [$0.11](https://boltdepot.com/Product-Details?product=13635) | — |
| 4 | M3 × 10 socket screw | Two GPS carrier feet and two antenna cover screws. | [$0.11](https://boltdepot.com/Product-Details?product=13636) | $0.44 |
| 6 | M3 hex nut | Two antenna cover nuts for either kit. Add four PCB nuts for NEO-6M only. | [$0.05](https://boltdepot.com/Product-Details?product=4783) | $0.10 |

## Workshop supplies

| Qty | Part | Use and fit | Unit or pack | Buy |
| ---: | --- | --- | ---: | ---: |
| 1 | ELEGOO ASA-CF | Structural prints. Check sliced weight against the 1 kg spool. | [$22.99 / 1 kg](https://us.elegoo.com/products/asa-cf?variant=44479874433127) | $22.99 |
| 1 | Plain ASA | GPS cover and carrier. | [$16.99 / 1 kg](https://us.elegoo.com/products/asa-filament-1-75mm-colored-1kg?variant=43734194651317) | $16.99 |
| 1 | Compatible grease | ALT rod and barrel nut. | [$5.59](https://www.amazon.com/dp/B00KU85W4G) | $5.59 |
| 1 | Thread retention supplies | For the screw retaining nuts. Keep compound away from bearings and plastic. Check compatibility. | [$5.99](https://www.amazon.com/dp/B0GCLBRL6Z) | $5.99 |
| 1 | Mounting tape | **Optional.** USB frame. Check fit against the connector. | [$0.75](https://www.adafruit.com/product/5019) | — |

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
| Common or latitude | [Choose one cradle](../README.md#choose-one-latitude-cradle) | Substitute the latitude version for the standard 38.58° part as needed |
| Optional | [screen-blank](../stl/optional/screen-blank.stl) | One for either standard housing without a display. [Fit instead of carrier 200](base.md#screen-blank). |
| Optional | [cam-test](../stl/optional/cam-test.stl) | Check cam pin fit before printing the drive block |
| Common | [drive-block](../stl/common/drive-block.stl) | Print one |
| Common | [motor-service](../stl/common/motor-service.stl) | Two caps, two nut keepers and the removable cam |
| Common | [rear-block](../stl/common/rear-block.stl) | Print one |
| Common | [spacers](../stl/common/spacers.stl) | Use two axial spacers and keep one spare |
| Common | [yoke](../stl/common/yoke.stl) | Print one |
| Touchscreen | [028 touchscreen housings and fit samples](../stl/optional/touch/README.md) | Print the matching sample first. Replace standard 028, keep the same-side 037 and omit 200. |
| Left | [028-left-electronics-housing](../stl/left/028-left-electronics-housing.stl) | Left screen only |
| Left | [037-left-lid](../stl/left/037-left-lid.stl) | Left screen only |
| Left | [200-left-display-carrier](../stl/left/200-left-display-carrier.stl) | Left XIAO only |
| Right | [028-electronics-housing](../stl/right/028-electronics-housing.stl) | Right screen only |
| Right | [037-bridge-face-down](../stl/right/037-bridge-face-down.stl) | Right screen only |
| Right | [200-reinforced-display-carrier](../stl/right/200-reinforced-display-carrier.stl) | Right XIAO only |
