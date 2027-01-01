# Open AstroWedge PA

Open AstroWedge PA is a 3D-printable automatic polar alignment wedge for [Zach Snow’s ZXS17 harmonic drive mount](https://www.printables.com/model/1616753-3d-printable-harmonic-drive-equatorial-telescope-m) and an EQ6-style tripod. It adjusts altitude and azimuth for polar alignment. The ZXS17 head handles tracking. In our build, the wedge carries approximately **13.6 kg**, including the head, observing equipment and counterweight.

[Download the print files on Printables](https://www.printables.com/model/1993740-open-astrowedge-pa)

**Budget about US$245–$270** plus a [USB-C power pigtail](firmware/touch/README.md#wiring) for a new wedge with the controller, touchscreen, GPS, bearings and filament. The [itemized budget](docs/bom.md#one-build-budget-in-us-dollars) excludes the ZXS17 head, tripod, drawbolt, tools, shipping and tax.

**Already built an [OpenAstroExplorer](https://wiki.openastrotech.com/OpenAstroExplorer)?** If you’re willing to dismantle it and give up the working mount, you can salvage its OAE V1 controller, ESP32, stepper drivers, cables and two 5 V 28BYJ-48 adjustment motors. Reusing the controller and electronics alone saves about **$37**. Check your parts against the [bill of materials](docs/bom.md) before ordering.

[Watch Open AstroWedge PA on YouTube Shorts](https://youtube.com/shorts/lfolvYtNEZA?feature=share)

**Recommended filament — ASA-CF (carbon-fiber-reinforced ASA).** Use it for the load-bearing parts, including the housing, lid, tripod saddle, yoke, cradle and drive blocks. Avoid PLA and PETG for these parts. Flex under load or distortion in heat can shift polar alignment. Print the GPS antenna cover (011) and receiver carrier (150) in **unfilled plastic**. Dry-fit bearings and hardware after the prints cool.

## Start here

1. **Check compatibility.** The [bill of materials](docs/bom.md) covers one wedge. Supply your own ZXS17 head, tripod and drawbolt. The drive uses two 5 V 28BYJ-48 geared steppers. Two 16T-to-48T belt stages give altitude a 9:1 reduction. Azimuth uses a direct coupling to an M5 screw.
2. **Gather parts.** Use the [CSV checklist](docs/bom.csv) and [fastener totals](docs/bom.md#fastener-shopping-summary). Check rows marked **Verify** against your hardware before ordering or cutting.
3. **Print one layout.** [Choose the screen side](#choose-your-screen-side), then [select one cradle for your latitude](#choose-one-latitude-cradle) and the matching housing and lid. The display, level sensor and GPS are optional.
4. **Assemble and test unloaded.** Follow the [base](docs/base.md) and [altitude drive](docs/altitude.md) guides. Check [azimuth bearing retention](docs/base.md#azimuth-bearing-stack) before loading and [calibrate travel](docs/calibration.md#altitude-calibration) before automatic corrections.

## Assembled mounts

| Left-hand screen | Right-hand screen |
| :---: | :---: |
| [![Left-hand display on the assembled mount](docs/previews/left.png)](docs/previews/left-assembly.stl) | [![Right-hand display on the assembled mount](docs/previews/right.png)](docs/previews/right-assembly.stl) |
| [Rotate the left assembly in 3D](docs/previews/left-assembly.stl) | [Rotate the right assembly in 3D](docs/previews/right-assembly.stl) |

Select a color render to open the detailed, monochrome 3D model on GitHub. Both views face the screen, so the counterweight appears on opposite sides. Both models show the [solid ZXS17 housing without the electronics bay](stl/optional/zxs17-solid-no-bay.stl). The head and tripod are shown for context.

The assembly previews are for viewing only. Use the [print files](#choose-your-screen-side) for fabrication.

[Inside the 9:1 drive](#91-altitude-drive) · [Cutaways](#drive-cutaways) · [Build guides](#build-guides) · [Firmware and software](#firmware-and-software) · [Quick 3D previews in this README](#quick-3d-previews)

## Choose one latitude cradle

Use the latitude of your observing site. Pick the closest center so you have room to level and align the mount. For example, use **19° for Mexico City** and **63° for a site at 62° N**. Each cradle provides up to ±5° of adjustment.

| Center | Latitude range | Print one file | Suggested walls |
| --- | --- | --- | --- |
| 19° | 14°–24° | [cradle-19deg.stl](stl/latitude/cradle-19deg.stl) | 12 |
| 26° | 21°–31° | [cradle-26deg.stl](stl/latitude/cradle-26deg.stl) | 12 |
| 32° | 27°–37° | [cradle-32deg.stl](stl/latitude/cradle-32deg.stl) | 12 |
| 38.58° | 33.58°–43.58° | [cradle.stl](stl/common/cradle.stl) | 8 |
| 47° | 42°–52° | [cradle-47deg.stl](stl/latitude/cradle-47deg.stl) | 10 |
| 55° | 50°–60° | [cradle-55deg.stl](stl/latitude/cradle-55deg.stl) | 10 |
| 63° | 58°–68° | [cradle-63deg.stl](stl/latitude/cradle-63deg.stl) | 12 |
| 67° | 62°–72° | [cradle-67deg.stl](stl/latitude/cradle-67deg.stl) | 12 |

**Print only one cradle.** For any of the seven alternatives, skip `stl/common/cradle.stl` and use the selected [latitude STL](stl/latitude) in its place. Both screen layouts take the same cradle. Use ASA-CF with the round face down, 70% infill and supports. See the [print and fit checks](docs/altitude.md#choose-the-cradle).

**19° points over the rear thrust block.** Turn the base so that end faces the celestial pole. Reverse the ALT correction direction relative to the forward cradles and verify it manually before enabling automatic corrections.

The seven alternatives are CAD-checked prototypes. The wall counts are starting settings. Physical clearance, strength and holding performance still need testing with your equipment.

## Choose your screen side

Stand behind the rear thrust block and look toward the curved motor cover with the mount upright. Choose the side you want the round screen to face.

| Screen | Shared prints | Matching screen parts |
| --- | --- | --- |
| Left (+Y) | [20 common files](stl/common) | [Left housing, lid and display carrier](stl/left) |
| Right (−Y) | [20 common files](stl/common) | [Right housing, lid and display carrier](stl/right) |

**Use 19 common files plus one selected cradle and one screen set.** Use the matching 028 housing and 037 lid. Only the separate LCD and XIAO use carrier 200. The GPS antenna and receiver move to the opposite corner when you change sides. The OAE V1 board, USB and power ports keep their positions.

**Preferred display for new builds** · Choose the [ESP32-C3 touchscreen](#esp32-c3-touchscreen) for local mount controls. Print the [fit sample and matching touchscreen housing](stl/optional/touch/README.md) in place of the standard housing. Test the sample first.

**Building without a screen?** Print one [screen blank](stl/optional/screen-blank.stl) instead of carrier 200. It fits either standard housing from the inside and sits flush with the outside wall. See [installation instructions](docs/base.md#screen-blank) and the [STEP model](stl/optional/screen-blank.step).

Both layouts use the same yoke, tripod saddle 215 and 9:1 altitude drive. The [six saddle screws enter from below](docs/base.md#tripod-and-housing) so the electronics can stay enclosed during saddle removal. Check the sensor orientation and GPS cable before closing the housing.

## 9:1 altitude drive

| Gearbox with the cover removed | Belt routing with the drive block hidden |
| :---: | :---: |
| ![Two bearing caps on the red drive block with the motor on the right](docs/previews/gearbox.png) | ![Gold motor stage and teal output stage sharing the upper shaft](docs/previews/belts.png) |

Follow the power path from right to left. The colors identify the two stages.

1. **Gold · 142 mm belt** — The motor’s 16T pulley drives the 48T pulley on the upper shaft.
2. **Teal · 122 mm belt** — A second 16T pulley on that shaft drives the lower 48T pulley. The motor output turns nine times for each turn of the M8 altitude screw.

Every build uses the [60 mm drop yoke](stl/common/yoke.stl), [drive block](stl/common/drive-block.stl) and [two-screw cover](stl/common/cover.stl). Print all five pieces in [motor-service.stl](stl/common/motor-service.stl) for the two bearing caps, two nut holders and belt tensioning cam. The Ø16 bearing seats take no curved shims. Use the [optional socket sample](stl/optional/cam-test.stl) to check cam fit before printing the block. Follow the [tapping and assembly instructions](docs/altitude.md#drive-block-and-belts).

## Drive cutaways

Tan surfaces show where the printed parts have been cut away. The shafts, bearings and fasteners are shown intact.

| Altitude · side view | Azimuth · drive and housing |
| :---: | :---: |
| ![M8 altitude screw passing through the gold barrel nut below the cradle pivot](docs/previews/alt-section.png) | ![Azimuth motor, coupler, guided slider and thrust bearings](docs/previews/azimuth.png)<br>![Section through the base with the slider pin projecting above the lid](docs/previews/az-section.png) |

**Altitude.** The pulley on the right turns the M8 screw. The gold barrel nut travels along the screw, tilting the cradle around the pivot above it. The two thrust bearings on the left keep the screw from shifting lengthwise. [Assemble the altitude drive](docs/altitude.md).

**Azimuth.** The motor on the left turns the M5 screw through a coupler. The teal slider moves along the guide rod. Its upright pin engages the slot in the yoke to turn the mount left or right. [Fit the slider and output pin](docs/base.md#azimuth-drive).

## Inside the base

| Right-hand housing with the lid removed | Underside of the lid |
| :---: | :---: |
| ![Controller and driver heat sinks between the round display and GPS receiver](docs/previews/electronics.png) | ![Lid with the azimuth motor and slider mounted along the edge](docs/previews/lid.png) |

Before closing the [electronics housing](docs/base.md#electronics), route the leads clear of the center hub and the slider’s full travel. Lower the lid without forcing it and check for trapped wires.

## Optional accessories

**Choose one GPS kit** for either screen layout. Print the matching antenna cover (011) and receiver carrier (150).

- **NEO-6M** — Use the common [cover](stl/common/011-GPS-cover-unfilled.stl) and [carrier](stl/common/150-GPS-receiver-carrier-unfilled.stl).
- **DORHEA ATGM336H** — Skip both common GPS prints. Use the [cover with a 0.24 mm antenna window](stl/optional/ATGM336H/011-ATGM336H.stl) and [receiver carrier](stl/optional/ATGM336H/150-ATGM336H.stl). Check the [installation guide](stl/optional/ATGM336H/README.md) for board fit and mounting hardware.

**Optional ZXS17 cover** · The [windowless cover without the electronics bay](stl/optional/zxs17-solid-no-bay.stl) fits either screen layout. It replaces the stock head cover and measures 113 × 140 × 118 mm. Check the internal wiring clearance before printing.

## Build guides

| What you need | Where to go |
| --- | --- |
| Source parts for one base | [Bill of materials](docs/bom.md) · [CSV](docs/bom.csv) |
| Find the OAE controller | [PCB and electronics](https://shop.openastrotech.com/products/openastroexplorer-electronics) · [Board files](https://github.com/OpenAstroTech/OpenAstroExplorer/tree/master/PCB) · [Wiring guide](https://wiki.openastrotech.com/en/Knowledge/Electronics) |
| Identify purchased parts and check measurements | [Hardware and base assembly](docs/base.md) |
| Print and assemble the two belt stages | [Altitude build guide](docs/altitude.md) |
| Set travel limits and calibrate the drive | [Motion setup and calibration](docs/calibration.md) |
| Edit the CAD or regenerate the STLs | [Source and verification](docs/development.md) |

Download the [complete project ZIP](https://github.com/bretbenz84/OpenAstroWedgePA/archive/refs/heads/main.zip) to keep the files together. STL dimensions are in millimeters. Print one of each selected file. See the BOM for optional parts. The spacer file includes one spare ring.

The OAE controller uses two TMC2209 modules for RA and DEC and two A4988 modules for ALT and AZ. Check which modules are included with your board. The harmonic drive head, tripod and telescope are external to this project.

See [credits and geometry terms](NOTICE.md) for the source designs.

## Firmware and software

[Calibrate altitude travel](docs/calibration.md#altitude-calibration) for the 9:1 drive and measure actual movement before enabling automatic corrections.

### ESP32-C3 touchscreen

For a new build, we recommend the **DIYmalls / Guition ESP32-2424S012C-I**. One board combines the ESP32-C3, a round 240 × 240 display and touch input. Keep the OAE V1 as the mount controller. You can skip the separate LCD and XIAO SAMD21.

Use the side arrows to move between Time, GPS, Level, RA/DEC, Alt/Az and Settings. You can check the saved observing site before GPS locks, level the tripod, jog all four axes, set or return home and switch tracking on or off. Settings opens Display, Mount and About.

[![All nine touchscreen views, including the six main pages and three settings pages](docs/previews/touchscreen.png)](docs/previews/touchscreen.png)

*Left-hand demo with simulated readings. Select the image to view it at full resolution.*

| Screen side | Try on USB alone | Connect to the mount | OAE V1 firmware |
| --- | --- | --- | --- |
| [Left preview](docs/previews/touchscreen.png) | `demo_left` | `touch_left` | `oaetouch` |
| [Right preview](docs/previews/touchscreen-right.png) | `demo` | `touch` | `oaetouch` |

Start with the [touchscreen wiring and installation guide](firmware/touch/README.md). The demo runs on the screen alone. **Cable clearance and operation with a connected mount still need bench verification.** Program each board directly over USB.

The [XIAO and separate round LCD](firmware/README.md#choose-the-screen-side) remain supported for a level-only display and the paired Windows updater.

### Level the tripod

The OAE V1 reads the MPU-6050. Point one leg north and select the display build that matches the housing. The dial identifies which leg to raise or lower and estimates the adjustment for a 19-inch center-to-foot radius. From the center outward, the rings mark 0.5°, 1°, 2° and 4°. **LEVEL** means within 0.5° and **PERFECT** means within 0.1°.

### Connect and align

The ESP32 runs the two 375:1 harmonic axes, the ALT/AZ adjustment motors and the GPS receiver. The default firmware selects the ATGM336H. For the NEO-6M, [change the receiver profile](firmware/README.md#gps-and-beidou) before building. A dedicated GPS serial connection leaves the level sensor and display on their own bus. GPS diagnostics distinguish incoming receiver data from a satellite fix.

The [Windows components](software) work together during polar alignment.

| Component | Why it is included |
| --- | --- |
| [OpenAstroTracker ASCOM 6.6.8.2](software/ASCOM) | Shares the mount connection. A later status request can recover a lost serial connection without replaying a movement command. Keep the server EXE and telescope DLL together. |
| [Three Point Polar Alignment 2.2.9.0](software/OatPaSync/TPPA) | N.I.N.A. uses solved images to measure polar error and offers a correction window to the selected controller. |
| [OAT PA Sync 1.0.2](software/OatPaSync) | Moves ALT and AZ during that window and waits for the motors to stop and settle before requesting the next exposure. This addresses streaked stars and failed plate solves when a correction overlaps a 5–8 second exposure. |
| [AvalonEdit 6.3.0.90](software/AvalonEdit) | Supplies the missing editor library that caused OATControl 1.3 to crash when opening the firmware dialog. Only needed if the library is missing. |

### Update the electronics in the housing

For the XIAO configuration, the [Windows firmware uploader](firmware/uploader) uses the existing mount USB connection. A paired ESP32 can receive a signed application update or relay a display update to the XIAO over I²C. This avoids pulling the ESP32 from its socket to update the assembled base. Initial programming still requires direct access. Each build needs its own pairing, and the default unpaired firmware leaves the updater disabled.

[Controller settings, wiring and builds](firmware/README.md) · [Windows setup and offline tests](software/README.md) · [Pairing and updates](firmware/uploader/README.md)

## Quick 3D previews

<details>
<summary>Rotate both simplified models here</summary>

Drag to rotate and scroll to zoom. For smoother curves and small hardware, open the [detailed assemblies](#assembled-mounts).

### Left-hand screen

```stl
solid left
facet normal 0.011 0.201 -0.98
outer loop
vertex -13.7 60.3 50.5
vertex -0.1 62 51
vertex 21.3 57.9 50.4
endloop
endfacet
facet normal 0.038 0.337 -0.941
outer loop
vertex -0.1 62 51
vertex 10.5 60.8 51
vertex 21.3 57.9 50.4
endloop
endfacet
facet normal -0.002 0.01 -1
outer loop
vertex -43.2 44.1 50.4
vertex -13.7 60.3 50.5
vertex 21.3 57.9 50.4
endloop
endfacet
facet normal -0.142 0.265 -0.954
outer loop
vertex -29.2 54.5 51.2
vertex -13.7 60.3 50.5
vertex -43.2 44.1 50.4
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex -43.2 44.1 50.4
vertex 21.3 57.9 50.4
vertex 46.9 40.1 50.4
endloop
endfacet
facet normal 0.171 0.247 -0.954
outer loop
vertex 21.3 57.9 50.4
vertex 36.7 49.9 51.1
vertex 46.9 40.1 50.4
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex -43.2 44.1 50.4
vertex 46.9 40.1 50.4
vertex 27.2 -55.4 50.4
endloop
endfacet
facet normal 0.018 0.004 -1
outer loop
vertex 46.9 40.1 50.4
vertex 55.9 26.1 50.5
vertex 62 0.9 50.5
endloop
endfacet
facet normal -0.016 0.006 -1
outer loop
vertex -54.6 29.1 50.5
vertex -43.2 44.1 50.4
vertex -61.2 -7.4 50.4
endloop
endfacet
facet normal -0.021 0.007 -1
outer loop
vertex -61.4 7.2 50.5
vertex -54.6 29.1 50.5
vertex -61.2 -7.4 50.4
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex -61.2 -7.4 50.4
vertex -43.2 44.1 50.4
vertex 27.2 -55.4 50.4
endloop
endfacet
facet normal 0.63 0.153 -0.761
outer loop
vertex 55.9 26.1 50.5
vertex 60.4 12.5 51.5
vertex 62 0.9 50.5
endloop
endfacet
facet normal 0.011 0.002 -1
outer loop
vertex 46.9 40.1 50.4
vertex 62 0.9 50.5
vertex 56.6 -25 50.4
endloop
endfacet
facet normal 0.04 -0.005 -0.999
outer loop
vertex 56.6 -25 50.4
vertex 62 0.9 50.5
vertex 60.8 -9.7 50.5
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex -61.2 -7.4 50.4
vertex 27.2 -55.4 50.4
vertex -38.2 -48.5 50.4
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex -61.2 -7.4 50.4
vertex -38.2 -48.5 50.4
vertex -50.5 -35.9 50.4
endloop
endfacet
facet normal -0.287 -0.108 -0.952
outer loop
vertex -61.2 -7.4 50.4
vertex -50.5 -35.9 50.4
vertex -57.9 -21.5 51
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex 46.9 40.1 50.4
vertex 56.6 -25 50.4
vertex 27.2 -55.4 50.4
endloop
endfacet
facet normal 0.268 -0.205 -0.941
outer loop
vertex 56.6 -25 50.4
vertex 49 -37.7 51
vertex 39.4 -47.5 50.4
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex 27.2 -55.4 50.4
vertex 56.6 -25 50.4
vertex 39.4 -47.5 50.4
endloop
endfacet
facet normal -0.001 -0.01 -1
outer loop
vertex -38.2 -48.5 50.4
vertex 27.2 -55.4 50.4
vertex -7.6 -61.4 50.5
endloop
endfacet
facet normal -0.083 -0.205 -0.975
outer loop
vertex -28.8 -54.7 50.9
vertex -38.2 -48.5 50.4
vertex -7.6 -61.4 50.5
endloop
endfacet
facet normal 0.031 -0.197 -0.98
outer loop
vertex -7.6 -61.4 50.5
vertex 27.2 -55.4 50.4
vertex 11.3 -60.9 51
endloop
endfacet
facet normal -0.594 0.803 -0.051
outer loop
vertex -39.6 47.8 66.7
vertex -29.2 54.5 51.2
vertex -43.2 44.1 50.4
endloop
endfacet
facet normal -0.952 0.296 -0.081
outer loop
vertex -54.6 29.1 50.5
vertex -61.4 7.2 50.5
vertex -58.5 21.2 67.5
endloop
endfacet
facet normal -0.301 -0.953 0.031
outer loop
vertex -5.9 -61.5 63.9
vertex -28.8 -54.7 50.9
vertex -7.6 -61.4 50.5
endloop
endfacet
facet normal 0.027 -0.999 -0.035
outer loop
vertex -7.6 -61.4 50.5
vertex 11.3 -60.9 51
vertex 4.7 -61.6 65.9
endloop
endfacet
facet normal 0.697 0.717 -0.024
outer loop
vertex 36.7 49.9 51.1
vertex 37.9 49.3 68
vertex 48.6 38.9 68.1
endloop
endfacet
facet normal 0.692 0.722 -0.018
outer loop
vertex 46.9 40.1 50.4
vertex 36.7 49.9 51.1
vertex 48.6 38.9 68.1
endloop
endfacet
facet normal -0.23 -0.968 -0.101
outer loop
vertex -28.8 -54.7 50.9
vertex -5.9 -61.5 63.9
vertex -22.5 -57.8 66.3
endloop
endfacet
facet normal 0.112 0.993 -0.03
outer loop
vertex 10.5 60.8 51
vertex -0.1 62 51
vertex 6.9 61.7 67.1
endloop
endfacet
facet normal -0.351 0.936 -0.025
outer loop
vertex -13.7 60.3 50.5
vertex -29.2 54.5 51.2
vertex -15.1 60.2 66.3
endloop
endfacet
facet normal -0.977 0.212 -0.008
outer loop
vertex -61.4 7.2 50.5
vertex -61.5 7.3 65.9
vertex -58.5 21.2 67.5
endloop
endfacet
facet normal 0.993 -0.112 -0.041
outer loop
vertex 62 0.9 50.5
vertex 61.6 -9.3 68.6
vertex 60.8 -9.7 50.5
endloop
endfacet
facet normal 0.543 -0.839 -0.041
outer loop
vertex 31.1 -53.7 67.4
vertex 27.2 -55.4 50.4
vertex 39.4 -47.5 50.4
endloop
endfacet
facet normal -0.123 0.992 -0.036
outer loop
vertex -6.9 61.8 68.5
vertex -0.1 62 51
vertex -13.7 60.3 50.5
endloop
endfacet
facet normal -0.896 0.444 0.001
outer loop
vertex -52.8 32.7 68.8
vertex -54.6 29.1 50.5
vertex -58.5 21.2 67.5
endloop
endfacet
facet normal 0.948 0.316 0.026
outer loop
vertex 60.4 12.5 51.5
vertex 55.9 26.1 50.5
vertex 61.7 7.3 67.1
endloop
endfacet
facet normal 0.99 0.14 -0.036
outer loop
vertex 60.4 12.5 51.5
vertex 61.7 7.3 67.1
vertex 62 0.9 50.5
endloop
endfacet
facet normal 0.964 -0.265 -0.018
outer loop
vertex 60.8 -9.7 50.5
vertex 57 -24.6 66.3
vertex 56.6 -25 50.4
endloop
endfacet
facet normal 0.858 -0.514 -0.009
outer loop
vertex 57 -24.6 66.3
vertex 49 -37.7 51
vertex 56.6 -25 50.4
endloop
endfacet
facet normal -0.715 -0.698 -0.02
outer loop
vertex -37.8 -49.4 67.3
vertex -50.5 -35.9 50.4
vertex -38.2 -48.5 50.4
endloop
endfacet
facet normal -0.008 -1 -0.006
outer loop
vertex -7.6 -61.4 50.5
vertex 4.7 -61.6 65.9
vertex -5.9 -61.5 63.9
endloop
endfacet
facet normal -0.889 -0.457 0.005
outer loop
vertex -57.9 -21.5 51
vertex -50.5 -35.9 50.4
vertex -59.4 -18.4 68.1
endloop
endfacet
facet normal -0.795 0.604 -0.053
outer loop
vertex -43.2 44.1 50.4
vertex -54.6 29.1 50.5
vertex -46.8 40.9 67.9
endloop
endfacet
facet normal -0.697 -0.715 -0.048
outer loop
vertex -50.5 -35.9 50.4
vertex -37.8 -49.4 67.3
vertex -47.7 -39.8 68
endloop
endfacet
facet normal -0.549 -0.835 -0.031
outer loop
vertex -28.8 -54.7 50.9
vertex -37.8 -49.4 67.3
vertex -38.2 -48.5 50.4
endloop
endfacet
facet normal 0.324 -0.944 -0.058
outer loop
vertex 27.2 -55.4 50.4
vertex 19.1 -59.3 68.6
vertex 11.3 -60.9 51
endloop
endfacet
facet normal 0.214 -0.977 -0.006
outer loop
vertex 11.3 -60.9 51
vertex 19.1 -59.3 68.6
vertex 8.6 -61.6 67.9
endloop
endfacet
facet normal -0.189 0.982 -0.011
outer loop
vertex -13.7 60.3 50.5
vertex -15.1 60.2 66.3
vertex -6.9 61.8 68.5
endloop
endfacet
facet normal 0.258 0.966 -0.032
outer loop
vertex 10.5 60.8 51
vertex 20 58.8 67
vertex 21.3 57.9 50.4
endloop
endfacet
facet normal -0.328 0.943 -0.05
outer loop
vertex -29.2 54.5 51.2
vertex -26 56.5 68
vertex -15.1 60.2 66.3
endloop
endfacet
facet normal 0.461 0.887 -0.012
outer loop
vertex 20 58.8 67
vertex 36.7 49.9 51.1
vertex 21.3 57.9 50.4
endloop
endfacet
facet normal 0.376 0.919 -0.12
outer loop
vertex 28.2 55.5 67.4
vertex 36.7 49.9 51.1
vertex 20 58.8 67
endloop
endfacet
facet normal 0.539 0.842 -0.008
outer loop
vertex 36.7 49.9 51.1
vertex 28.2 55.5 67.4
vertex 37.9 49.3 68
endloop
endfacet
facet normal -0.693 0.721 -0.011
outer loop
vertex -46.8 40.9 67.9
vertex -39.6 47.8 66.7
vertex -43.2 44.1 50.4
endloop
endfacet
facet normal 0.839 0.542 -0.044
outer loop
vertex 55.4 28.3 67.3
vertex 46.9 40.1 50.4
vertex 48.6 38.9 68.1
endloop
endfacet
facet normal -0.808 0.588 -0.036
outer loop
vertex -46.8 40.9 67.9
vertex -54.6 29.1 50.5
vertex -52.8 32.7 68.8
endloop
endfacet
facet normal 0.84 0.54 -0.046
outer loop
vertex 55.4 28.3 67.3
vertex 55.9 26.1 50.5
vertex 46.9 40.1 50.4
endloop
endfacet
facet normal 0.93 0.368 -0.02
outer loop
vertex 55.9 26.1 50.5
vertex 55.4 28.3 67.3
vertex 60 16.7 67.8
endloop
endfacet
facet normal -0.998 -0.013 -0.063
outer loop
vertex -61.4 7.2 50.5
vertex -61.2 -7.4 50.4
vertex -62.5 0 69.3
endloop
endfacet
facet normal -0.994 -0.109 -0.026
outer loop
vertex -62.5 0 69.3
vertex -61.2 -7.4 50.4
vertex -61.5 -8.8 67.8
endloop
endfacet
facet normal 0.959 -0.283 -0.036
outer loop
vertex 61.6 -9.3 68.6
vertex 57 -24.6 66.3
vertex 60.8 -9.7 50.5
endloop
endfacet
facet normal -0.973 -0.229 -0.035
outer loop
vertex -61.2 -7.4 50.4
vertex -57.9 -21.5 51
vertex -61.5 -8.8 67.8
endloop
endfacet
facet normal -0.921 -0.38 -0.087
outer loop
vertex -54.7 -29.9 68.6
vertex -59.4 -18.4 68.1
vertex -50.5 -35.9 50.4
endloop
endfacet
facet normal 0.851 -0.526 0.005
outer loop
vertex 47.3 -40.3 66.5
vertex 49 -37.7 51
vertex 57 -24.6 66.3
endloop
endfacet
facet normal 0.715 -0.698 -0.039
outer loop
vertex 47.3 -40.3 66.5
vertex 39.4 -47.5 50.4
vertex 49 -37.7 51
endloop
endfacet
facet normal 0.703 -0.711 -0.027
outer loop
vertex 39.7 -47.9 68.9
vertex 39.4 -47.5 50.4
vertex 47.3 -40.3 66.5
endloop
endfacet
facet normal -0.48 -0.877 0.02
outer loop
vertex -37.8 -49.4 67.3
vertex -28.8 -54.7 50.9
vertex -22.5 -57.8 66.3
endloop
endfacet
facet normal 0.02 -0.999 -0.038
outer loop
vertex 4.7 -61.6 65.9
vertex 11.3 -60.9 51
vertex 8.6 -61.6 67.9
endloop
endfacet
facet normal 0.216 0.976 -0.006
outer loop
vertex 6.9 61.7 67.1
vertex 20 58.8 67
vertex 10.5 60.8 51
endloop
endfacet
facet normal -0.539 0.842 0.002
outer loop
vertex -26 56.5 68
vertex -29.2 54.5 51.2
vertex -39.6 47.8 66.7
endloop
endfacet
facet normal 0.974 0.186 -0.13
outer loop
vertex 55.9 26.1 50.5
vertex 60 16.7 67.8
vertex 61.7 7.3 67.1
endloop
endfacet
facet normal -0.991 0.132 -0.007
outer loop
vertex -61.5 7.3 65.9
vertex -61.4 7.2 50.5
vertex -62.5 0 69.3
endloop
endfacet
facet normal -0.816 -0.577 0.002
outer loop
vertex -50.5 -35.9 50.4
vertex -47.7 -39.8 68
vertex -54.7 -29.9 68.6
endloop
endfacet
facet normal 0.562 -0.827 -0.027
outer loop
vertex 39.4 -47.5 50.4
vertex 39.7 -47.9 68.9
vertex 31.1 -53.7 67.4
endloop
endfacet
facet normal 0.422 -0.906 -0.006
outer loop
vertex 27.2 -55.4 50.4
vertex 31.1 -53.7 67.4
vertex 19.1 -59.3 68.6
endloop
endfacet
facet normal 0.009 1 0.015
outer loop
vertex -0.1 62 51
vertex -6.9 61.8 68.5
vertex 6.9 61.7 67.1
endloop
endfacet
facet normal 1 -0.004 0.02
outer loop
vertex 61.7 7.3 67.1
vertex 61.6 -9.3 68.6
vertex 62 0.9 50.5
endloop
endfacet
facet normal -0.976 -0.215 -0.047
outer loop
vertex -57.9 -21.5 51
vertex -59.4 -18.4 68.1
vertex -61.5 -8.8 67.8
endloop
endfacet
facet normal 0.803 -0.5 -0.326
outer loop
vertex 47.3 -40.3 66.5
vertex 57 -24.6 66.3
vertex 52.7 -33 68.6
endloop
endfacet
facet normal -0.484 -0.868 -0.112
outer loop
vertex -37.8 -49.4 67.3
vertex -22.5 -57.8 66.3
vertex -27.8 -55.7 72.9
endloop
endfacet
facet normal -0.247 -0.929 -0.276
outer loop
vertex -22.5 -57.8 66.3
vertex -5.9 -61.5 63.9
vertex -10.6 -61.5 68.1
endloop
endfacet
facet normal 0.04 -0.965 -0.259
outer loop
vertex 4.7 -61.6 65.9
vertex 0 -62.6 68.9
vertex -5.9 -61.5 63.9
endloop
endfacet
facet normal -0.696 -0.718 -0.004
outer loop
vertex -39.3 -48.2 114.3
vertex -47.7 -39.8 68
vertex -37.8 -49.4 67.3
endloop
endfacet
facet normal -0.321 0.947 0.002
outer loop
vertex -26 56.5 68
vertex -27.2 56 114.7
vertex -15.1 60.2 66.3
endloop
endfacet
facet normal -0.539 0.843 -0.005
outer loop
vertex -27.2 56 114.7
vertex -26 56.5 68
vertex -39.6 47.8 66.7
endloop
endfacet
facet normal -0.692 0.722 -0.001
outer loop
vertex -39.6 47.8 66.7
vertex -46.8 40.9 67.9
vertex -45.6 42.1 114.8
endloop
endfacet
facet normal 0.958 -0.287 -0.005
outer loop
vertex 57.4 -23.8 100.3
vertex 57 -24.6 66.3
vertex 61.6 -9.3 68.6
endloop
endfacet
facet normal -0.192 0.981 0.001
outer loop
vertex -15.1 60.2 66.3
vertex -6.6 61.8 131.8
vertex -6.9 61.8 68.5
endloop
endfacet
facet normal 0.373 0.928 -0.002
outer loop
vertex 28.2 55.5 67.4
vertex 20 58.8 67
vertex 24.2 57.3 163.3
endloop
endfacet
facet normal -0.977 0.212 -0.012
outer loop
vertex -58.5 21.2 67.5
vertex -61.5 7.3 65.9
vertex -61.3 11.1 118.7
endloop
endfacet
facet normal -0.977 -0.214 -0.005
outer loop
vertex -61.5 -8.8 67.8
vertex -59.4 -18.4 68.1
vertex -61.2 -11.3 119.2
endloop
endfacet
facet normal 0.21 -0.978 0.002
outer loop
vertex 4.7 -61.6 65.9
vertex -0.3 -62.5 135.7
vertex 0 -62.6 68.9
endloop
endfacet
facet normal -0.994 -0.113 0.002
outer loop
vertex -62.5 0 69.3
vertex -61.5 -8.8 67.8
vertex -62.3 -0.9 119.3
endloop
endfacet
facet normal 0.89 -0.455 0.002
outer loop
vertex 57 -24.6 66.3
vertex 53 -32.3 101.9
vertex 52.7 -33 68.6
endloop
endfacet
facet normal 0.697 0.717 -0.007
outer loop
vertex 48.6 38.9 68.1
vertex 37.9 49.3 68
vertex 45.3 42.5 108.7
endloop
endfacet
facet normal 0.214 -0.977 0
outer loop
vertex 19.1 -59.3 68.6
vertex 20.3 -59 165.4
vertex 8.6 -61.6 67.9
endloop
endfacet
facet normal -0.702 0.712 -0.003
outer loop
vertex -39.4 48.2 113
vertex -39.6 47.8 66.7
vertex -45.6 42.1 114.8
endloop
endfacet
facet normal 0.984 0.178 -0.001
outer loop
vertex 61.7 7.6 102.9
vertex 61.7 7.3 67.1
vertex 60 16.7 67.8
endloop
endfacet
facet normal 0.959 -0.284 -0.003
outer loop
vertex 61.6 -9.3 68.6
vertex 61.7 -9.3 101.2
vertex 57.4 -23.8 100.3
endloop
endfacet
facet normal 0.007 1 0
outer loop
vertex -6.9 61.8 68.5
vertex -6.6 61.8 131.8
vertex 6.9 61.7 67.1
endloop
endfacet
facet normal 0.842 0.539 0.014
outer loop
vertex 48.6 38.9 68.1
vertex 57 24.9 101.1
vertex 55.4 28.3 67.3
endloop
endfacet
facet normal -0.896 0.444 0.002
outer loop
vertex -58.4 21.2 121
vertex -52.8 32.7 68.8
vertex -58.5 21.2 67.5
endloop
endfacet
facet normal -0.926 -0.379 -0.005
outer loop
vertex -56.3 -26.7 118.2
vertex -59.4 -18.4 68.1
vertex -54.7 -29.9 68.6
endloop
endfacet
facet normal -0.533 -0.846 0
outer loop
vertex -37.8 -49.4 67.3
vertex -27.8 -55.7 72.9
vertex -28.9 -55 112.4
endloop
endfacet
facet normal -0.807 0.591 0
outer loop
vertex -46.8 40.9 67.9
vertex -52.8 32.7 68.8
vertex -52.2 33.5 114.6
endloop
endfacet
facet normal -0.817 -0.577 -0.008
outer loop
vertex -49.9 -37.3 112
vertex -54.7 -29.9 68.6
vertex -47.7 -39.8 68
endloop
endfacet
facet normal -0.296 -0.955 -0.006
outer loop
vertex -14.8 -60.5 114.8
vertex -22.5 -57.8 66.3
vertex -10.6 -61.5 68.1
endloop
endfacet
facet normal 0.686 0.728 -0.003
outer loop
vertex 37.9 49.3 68
vertex 41.9 45.8 131.8
vertex 45.3 42.5 108.7
endloop
endfacet
facet normal 0.888 -0.46 0
outer loop
vertex 53 -32.3 101.9
vertex 57 -24.6 66.3
vertex 57.4 -23.8 100.3
endloop
endfacet
facet normal 0.806 -0.591 0.005
outer loop
vertex 53 -32.3 101.9
vertex 45.7 -42.2 107.9
vertex 52.7 -33 68.6
endloop
endfacet
facet normal 0.869 0.495 -0.011
outer loop
vertex 48.6 38.9 68.1
vertex 51.2 35.1 102.6
vertex 57 24.9 101.1
endloop
endfacet
facet normal 0.93 0.368 -0.007
outer loop
vertex 57 24.9 101.1
vertex 60 16.7 67.8
vertex 55.4 28.3 67.3
endloop
endfacet
facet normal 1 -0.006 -0.003
outer loop
vertex 61.7 7.3 67.1
vertex 61.7 -9.3 101.2
vertex 61.6 -9.3 68.6
endloop
endfacet
facet normal 0.706 -0.708 -0.005
outer loop
vertex 45.7 -42.2 107.9
vertex 39.7 -47.9 68.9
vertex 47.3 -40.3 66.5
endloop
endfacet
facet normal -0.793 0.609 0.005
outer loop
vertex -45.6 42.1 114.8
vertex -46.8 40.9 67.9
vertex -52.2 33.5 114.6
endloop
endfacet
facet normal -0.362 -0.932 0.006
outer loop
vertex -27.8 -55.7 72.9
vertex -22.5 -57.8 66.3
vertex -14.8 -60.5 114.8
endloop
endfacet
facet normal 1 0 0
outer loop
vertex 61.7 7.6 102.9
vertex 61.7 -9.3 101.2
vertex 61.7 7.3 67.1
endloop
endfacet
facet normal 0.422 -0.906 -0.008
outer loop
vertex 19.1 -59.3 68.6
vertex 31.1 -53.7 67.4
vertex 22.5 -58 102
endloop
endfacet
facet normal 0.803 -0.595 0.004
outer loop
vertex 52.7 -33 68.6
vertex 45.7 -42.2 107.9
vertex 47.3 -40.3 66.5
endloop
endfacet
facet normal 0.964 0.264 0.022
outer loop
vertex 60 16.7 67.8
vertex 57 24.9 101.1
vertex 61.7 7.6 102.9
endloop
endfacet
facet normal 0.539 0.843 -0.002
outer loop
vertex 37.9 49.3 68
vertex 28.2 55.5 67.4
vertex 35.3 51.2 161.5
endloop
endfacet
facet normal -0.547 -0.837 0.004
outer loop
vertex -28.9 -55 112.4
vertex -39.3 -48.2 114.3
vertex -37.8 -49.4 67.3
endloop
endfacet
facet normal 0.785 0.619 0.009
outer loop
vertex 45.3 42.5 108.7
vertex 51.2 35.1 102.6
vertex 48.6 38.9 68.1
endloop
endfacet
facet normal -0.18 0.984 -0.001
outer loop
vertex -15.1 60.2 66.3
vertex -14.2 60.4 116.4
vertex -6.6 61.8 131.8
endloop
endfacet
facet normal 0.216 0.976 -0.005
outer loop
vertex 6.9 61.7 67.1
vertex 8.4 61.8 151.4
vertex 20 58.8 67
endloop
endfacet
facet normal -0.994 -0.105 0.001
outer loop
vertex -62.3 -0.9 119.3
vertex -61.5 -8.8 67.8
vertex -61.2 -11.3 119.2
endloop
endfacet
facet normal 0.559 -0.829 -0.002
outer loop
vertex 31.1 -53.7 67.4
vertex 39.7 -47.9 68.9
vertex 35.2 -51.2 161.6
endloop
endfacet
facet normal 0.871 -0.283 0.401
outer loop
vertex 56.7 -18.6 105.5
vertex 57.4 -23.8 100.3
vertex 61.7 -9.3 101.2
endloop
endfacet
facet normal 0.826 0.276 0.491
outer loop
vertex 57 24.9 101.1
vertex 56.5 18.2 105.7
vertex 61.7 7.6 102.9
endloop
endfacet
facet normal 0.824 -0.341 0.452
outer loop
vertex 56.7 -18.6 105.5
vertex 53 -32.3 101.9
vertex 57.4 -23.8 100.3
endloop
endfacet
facet normal -0.855 -0.519 0.006
outer loop
vertex -56.3 -26.7 118.2
vertex -54.7 -29.9 68.6
vertex -49.9 -37.3 112
endloop
endfacet
facet normal -0.186 -0.983 0.003
outer loop
vertex 0 -62.6 68.9
vertex -4.8 -61.5 135.4
vertex -5.9 -61.5 63.9
endloop
endfacet
facet normal -0.217 -0.976 0
outer loop
vertex -0.3 -62.5 135.7
vertex -4.8 -61.5 135.4
vertex 0 -62.6 68.9
endloop
endfacet
facet normal -0.538 0.843 -0.005
outer loop
vertex -39.6 47.8 66.7
vertex -39.4 48.2 113
vertex -27.2 56 114.7
endloop
endfacet
facet normal 0.745 0.339 0.575
outer loop
vertex 51.2 35.1 102.6
vertex 56.5 18.2 105.7
vertex 57 24.9 101.1
endloop
endfacet
facet normal 0.721 -0.069 0.689
outer loop
vertex 56.7 -18.6 105.5
vertex 61.7 -9.3 101.2
vertex 61.7 7.6 102.9
endloop
endfacet
facet normal -0.717 -0.697 0.004
outer loop
vertex -39.3 -48.2 114.3
vertex -49.9 -37.3 112
vertex -47.7 -39.8 68
endloop
endfacet
facet normal -0.321 0.947 0.002
outer loop
vertex -15.1 60.2 66.3
vertex -27.2 56 114.7
vertex -14.2 60.4 116.4
endloop
endfacet
facet normal -0.961 0.276 0.002
outer loop
vertex -58.4 21.2 121
vertex -58.5 21.2 67.5
vertex -61.3 11.1 118.7
endloop
endfacet
facet normal 0.684 -0.353 0.639
outer loop
vertex 56.7 -18.6 105.5
vertex 48.8 -33.2 105.9
vertex 53 -32.3 101.9
endloop
endfacet
facet normal 0.211 0.977 -0.006
outer loop
vertex 20 58.8 67
vertex 8.4 61.8 151.4
vertex 12.9 60.9 163.7
endloop
endfacet
facet normal 0.59 0.321 0.741
outer loop
vertex 51.2 35.1 102.6
vertex 49.3 31.2 105.8
vertex 56.5 18.2 105.7
endloop
endfacet
facet normal -0.999 0.042 0.001
outer loop
vertex -61.3 11.1 118.7
vertex -61.5 7.3 65.9
vertex -61.6 3.9 121.6
endloop
endfacet
facet normal -0.99 0.139 0.007
outer loop
vertex -61.6 3.9 121.6
vertex -61.5 7.3 65.9
vertex -62.5 0 69.3
endloop
endfacet
facet normal 0.471 -0.002 0.882
outer loop
vertex 56.7 -18.6 105.5
vertex 61.7 7.6 102.9
vertex 56.5 18.2 105.7
endloop
endfacet
facet normal 0.782 0.12 0.611
outer loop
vertex 49.3 31.2 105.8
vertex 51.2 35.1 102.6
vertex 45.3 42.5 108.7
endloop
endfacet
facet normal -0.99 0.141 0.007
outer loop
vertex -62.3 -0.9 119.3
vertex -61.6 3.9 121.6
vertex -62.5 0 69.3
endloop
endfacet
facet normal 0.06 -0.005 0.998
outer loop
vertex 56.5 18.2 105.7
vertex 48.8 -33.2 105.9
vertex 56.7 -18.6 105.5
endloop
endfacet
facet normal 0.016 0.001 1
outer loop
vertex 49.3 31.2 105.8
vertex 48.8 -33.2 105.9
vertex 56.5 18.2 105.7
endloop
endfacet
facet normal -0.892 0.452 0.004
outer loop
vertex -52.2 33.5 114.6
vertex -52.8 32.7 68.8
vertex -58.4 21.2 121
endloop
endfacet
facet normal 0.696 -0.081 0.713
outer loop
vertex 48.8 -33.2 105.9
vertex 45.7 -42.2 107.9
vertex 53 -32.3 101.9
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex -10.6 -61.5 68.1
vertex -5.9 -61.5 63.9
vertex -4.8 -61.5 135.4
endloop
endfacet
facet normal 0.581 -0.003 0.814
outer loop
vertex 48.8 -33.2 105.9
vertex 49.3 31.2 105.8
vertex 45.3 42.5 108.7
endloop
endfacet
facet normal -0.121 -0.993 0.01
outer loop
vertex -10.6 -61.5 68.1
vertex -4.8 -61.5 135.4
vertex -14.8 -60.5 114.8
endloop
endfacet
facet normal 0.002 1 -0.001
outer loop
vertex 6.9 61.7 67.1
vertex -6.6 61.8 131.8
vertex 8.4 61.8 151.4
endloop
endfacet
facet normal 0.553 -0.005 0.833
outer loop
vertex 45.7 -42.2 107.9
vertex 48.8 -33.2 105.9
vertex 45.3 42.5 108.7
endloop
endfacet
facet normal -0.953 -0.304 0.009
outer loop
vertex -59.4 -18.4 68.1
vertex -56.3 -26.7 118.2
vertex -61.2 -11.3 119.2
endloop
endfacet
facet normal 0.452 -0.892 0.002
outer loop
vertex 31.1 -53.7 67.4
vertex 20.3 -59 165.4
vertex 22.5 -58 102
endloop
endfacet
facet normal 0.676 -0.737 0.004
outer loop
vertex 41.4 -46 136.1
vertex 39.7 -47.9 68.9
vertex 45.7 -42.2 107.9
endloop
endfacet
facet normal -0.364 -0.931 0.006
outer loop
vertex -27.8 -55.7 72.9
vertex -14.8 -60.5 114.8
vertex -28.9 -55 112.4
endloop
endfacet
facet normal 0.654 0.756 0
outer loop
vertex 37.9 49.3 68
vertex 38.3 48.9 155.9
vertex 41.9 45.8 131.8
endloop
endfacet
facet normal 0.988 0.003 0.157
outer loop
vertex 45.3 42.5 108.7
vertex 43.3 -42.4 123
vertex 45.7 -42.2 107.9
endloop
endfacet
facet normal 0.372 -0.928 -0.002
outer loop
vertex 22.5 -58 102
vertex 20.3 -59 165.4
vertex 19.1 -59.3 68.6
endloop
endfacet
facet normal -0.383 -0.74 0.553
outer loop
vertex -39.3 -48.2 114.3
vertex -28.9 -55 112.4
vertex -14.8 -60.5 114.8
endloop
endfacet
facet normal -0.506 0.673 0.54
outer loop
vertex -45.6 42.1 114.8
vertex -27.2 56 114.7
vertex -39.4 48.2 113
endloop
endfacet
facet normal -0.697 -0.594 0.401
outer loop
vertex -49.2 -34.2 117.8
vertex -49.9 -37.3 112
vertex -39.3 -48.2 114.3
endloop
endfacet
facet normal -0.391 -0.758 0.522
outer loop
vertex -14.8 -60.5 114.8
vertex -18.8 -56.3 117.9
vertex -39.3 -48.2 114.3
endloop
endfacet
facet normal 0.991 -0.001 0.135
outer loop
vertex 45.3 42.5 108.7
vertex 43.9 41.6 119
vertex 43.3 -42.4 123
endloop
endfacet
facet normal -0.648 -0.636 0.418
outer loop
vertex -49.2 -34.2 117.8
vertex -56.3 -26.7 118.2
vertex -49.9 -37.3 112
endloop
endfacet
facet normal -0.44 -0.498 0.747
outer loop
vertex -49.2 -34.2 117.8
vertex -39.3 -48.2 114.3
vertex -34.2 -47.6 117.7
endloop
endfacet
facet normal -0.371 -0.642 0.671
outer loop
vertex -34.2 -47.6 117.7
vertex -39.3 -48.2 114.3
vertex -18.8 -56.3 117.9
endloop
endfacet
facet normal -0.268 0.464 0.844
outer loop
vertex -27.2 56 114.7
vertex -19.5 54.8 117.8
vertex -14.2 60.4 116.4
endloop
endfacet
facet normal -0.289 0.388 0.875
outer loop
vertex -27.2 56 114.7
vertex -45.6 42.1 114.8
vertex -47 34.3 117.8
endloop
endfacet
facet normal -0.526 0.386 0.758
outer loop
vertex -45.6 42.1 114.8
vertex -52.2 33.5 114.6
vertex -47 34.3 117.8
endloop
endfacet
facet normal -0.291 0.39 0.874
outer loop
vertex -27.2 56 114.7
vertex -47 34.3 117.8
vertex -19.5 54.8 117.8
endloop
endfacet
facet normal 0.989 0.048 0.139
outer loop
vertex 41.9 45.8 131.8
vertex 43.9 41.6 119
vertex 45.3 42.5 108.7
endloop
endfacet
facet normal 0.004 -0.005 1
outer loop
vertex -47 34.3 117.8
vertex -20 35.9 117.7
vertex -19.5 54.8 117.8
endloop
endfacet
facet normal -0.025 0.477 0.879
outer loop
vertex -47 34.3 117.8
vertex -15.5 31.9 120
vertex -20 35.9 117.7
endloop
endfacet
facet normal -0.458 0.678 0.575
outer loop
vertex -52.2 33.5 114.6
vertex -52.9 27.6 121
vertex -47 34.3 117.8
endloop
endfacet
facet normal -0.673 0.579 0.46
outer loop
vertex -52.9 27.6 121
vertex -52.2 33.5 114.6
vertex -58.4 21.2 121
endloop
endfacet
facet normal 0 -0.007 1
outer loop
vertex -49.2 -34.2 117.8
vertex -34.2 -47.6 117.7
vertex -19.6 -34.2 117.8
endloop
endfacet
facet normal -0.011 0.004 1
outer loop
vertex -19.6 -34.2 117.8
vertex -34.2 -47.6 117.7
vertex -18.8 -56.3 117.9
endloop
endfacet
facet normal -0.513 -0.769 0.381
outer loop
vertex -14.8 -60.5 114.8
vertex -14.4 -57.4 121.6
vertex -18.8 -56.3 117.9
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 4.7 -61.6 65.9
vertex 8.6 -61.6 67.9
vertex 1.8 -61.6 148.8
endloop
endfacet
facet normal -0.575 0.664 0.479
outer loop
vertex -19.5 54.8 117.8
vertex -14.9 56.4 121.1
vertex -14.2 60.4 116.4
endloop
endfacet
facet normal -0.578 -0.022 0.816
outer loop
vertex -15.5 31.9 120
vertex -14.9 56.4 121.1
vertex -19.5 54.8 117.8
endloop
endfacet
facet normal -0.45 0.007 0.893
outer loop
vertex -19.5 54.8 117.8
vertex -20 35.9 117.7
vertex -15.5 31.9 120
endloop
endfacet
facet normal -0.565 -0.017 0.825
outer loop
vertex -19.6 -34.2 117.8
vertex -18.8 -56.3 117.9
vertex -14.6 -30.5 121.3
endloop
endfacet
facet normal -0.916 0.182 0.357
outer loop
vertex -61.6 3.9 121.6
vertex -58.4 21.2 121
vertex -61.3 11.1 118.7
endloop
endfacet
facet normal -0.505 -0.515 0.692
outer loop
vertex -56.3 -26.7 118.2
vertex -49.2 -34.2 117.8
vertex -56.6 -20.9 122.3
endloop
endfacet
facet normal -0.643 0.004 0.766
outer loop
vertex -14.6 -30.5 121.3
vertex -18.8 -56.3 117.9
vertex -14.4 -57.4 121.6
endloop
endfacet
facet normal -0.663 -0.077 0.745
outer loop
vertex -61.2 -11.3 119.2
vertex -56.6 -20.9 122.3
vertex -62.3 -0.9 119.3
endloop
endfacet
facet normal -0.88 -0.304 0.365
outer loop
vertex -61.2 -11.3 119.2
vertex -56.3 -26.7 118.2
vertex -56.6 -20.9 122.3
endloop
endfacet
facet normal 0 -0.687 0.726
outer loop
vertex -49.2 -34.2 117.8
vertex -19.6 -34.2 117.8
vertex -14.6 -30.5 121.3
endloop
endfacet
facet normal 0.986 0.052 0.157
outer loop
vertex 45.7 -42.2 107.9
vertex 43.3 -42.4 123
vertex 41.4 -46 136.1
endloop
endfacet
facet normal 0.683 -0.73 0.003
outer loop
vertex 39.7 -47.9 68.9
vertex 41.4 -46 136.1
vertex 38.2 -48.9 156.2
endloop
endfacet
facet normal -0.148 0.529 0.835
outer loop
vertex -36.4 25.9 125
vertex -47 34.3 117.8
vertex -52.9 27.6 121
endloop
endfacet
facet normal -0.816 -0.149 0.559
outer loop
vertex -61.6 3.9 121.6
vertex -62.3 -0.9 119.3
vertex -56.6 -20.9 122.3
endloop
endfacet
facet normal -0.003 0.654 0.756
outer loop
vertex -15.5 31.9 120
vertex -47 34.3 117.8
vertex -11.7 22.9 127.8
endloop
endfacet
facet normal -0.008 0.645 0.764
outer loop
vertex -11.7 22.9 127.8
vertex -47 34.3 117.8
vertex -36.4 25.9 125
endloop
endfacet
facet normal -0.012 -0.623 0.782
outer loop
vertex -36.8 -20.9 128.6
vertex -49.2 -34.2 117.8
vertex -14.6 -30.5 121.3
endloop
endfacet
facet normal -0.349 0.3 0.888
outer loop
vertex -36.7 16.3 131.2
vertex -52.9 27.6 121
vertex -58.4 21.2 121
endloop
endfacet
facet normal -0.486 -0.073 0.871
outer loop
vertex -56.6 -20.9 122.3
vertex -46.9 3.9 129.8
vertex -61.6 3.9 121.6
endloop
endfacet
facet normal 0.482 0.876 0.004
outer loop
vertex 24.2 57.3 163.3
vertex 35.3 51.2 161.5
vertex 28.2 55.5 67.4
endloop
endfacet
facet normal -0.898 0.002 0.44
outer loop
vertex -14.9 56.4 121.1
vertex -15.5 31.9 120
vertex -11.7 22.9 127.8
endloop
endfacet
facet normal -0.145 0.54 0.829
outer loop
vertex -36.7 16.3 131.2
vertex -36.4 25.9 125
vertex -52.9 27.6 121
endloop
endfacet
facet normal -0.272 -0.441 0.855
outer loop
vertex -49.2 -34.2 117.8
vertex -36.8 -20.9 128.6
vertex -56.6 -20.9 122.3
endloop
endfacet
facet normal -0.723 -0.612 0.321
outer loop
vertex -14.4 -57.4 121.6
vertex -14.8 -60.5 114.8
vertex -4.8 -61.5 135.4
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 8.6 -61.6 67.9
vertex 8 -61.6 159.8
vertex 1.8 -61.6 148.8
endloop
endfacet
facet normal 0.988 0 0.154
outer loop
vertex 43.3 -42.4 123
vertex 43.9 41.6 119
vertex 41.9 45.8 131.8
endloop
endfacet
facet normal -0.913 -0.002 0.408
outer loop
vertex -14.6 -30.5 121.3
vertex -14.4 -57.4 121.6
vertex -11 -20.8 129.4
endloop
endfacet
facet normal 0.332 -0.943 0.012
outer loop
vertex 1.8 -61.6 148.8
vertex -0.3 -62.5 135.7
vertex 4.7 -61.6 65.9
endloop
endfacet
facet normal -0.484 0.12 0.867
outer loop
vertex -58.4 21.2 121
vertex -61.6 3.9 121.6
vertex -46.9 3.9 129.8
endloop
endfacet
facet normal -0.463 -0.086 0.882
outer loop
vertex -46.9 3.9 129.8
vertex -56.6 -20.9 122.3
vertex -38.4 -8.1 133.1
endloop
endfacet
facet normal -0.021 -0.636 0.771
outer loop
vertex -36.8 -20.9 128.6
vertex -14.6 -30.5 121.3
vertex -11 -20.8 129.4
endloop
endfacet
facet normal 0.61 -0.792 0.001
outer loop
vertex 38.2 -48.9 156.2
vertex 35.2 -51.2 161.6
vertex 39.7 -47.9 68.9
endloop
endfacet
facet normal 0.304 0.953 0.002
outer loop
vertex 20 58.8 67
vertex 12.9 60.9 163.7
vertex 24.2 57.3 163.3
endloop
endfacet
facet normal -0.377 0.208 0.902
outer loop
vertex -36.7 16.3 131.2
vertex -58.4 21.2 121
vertex -46.9 3.9 129.8
endloop
endfacet
facet normal -0.907 -0.005 0.421
outer loop
vertex -11 -20.8 129.4
vertex -14.4 -57.4 121.6
vertex -6.1 -57.1 139.5
endloop
endfacet
facet normal -0.284 -0.349 0.893
outer loop
vertex -56.6 -20.9 122.3
vertex -36.8 -20.9 128.6
vertex -38.4 -8.1 133.1
endloop
endfacet
facet normal -0.029 0.543 0.839
outer loop
vertex -11.7 22.9 127.8
vertex -36.4 25.9 125
vertex -36.7 16.3 131.2
endloop
endfacet
facet normal 0.206 -0.979 0.001
outer loop
vertex 8.6 -61.6 67.9
vertex 20.3 -59 165.4
vertex 8 -61.6 159.8
endloop
endfacet
facet normal -0.751 -0.555 0.358
outer loop
vertex -4.8 -61.5 135.4
vertex -6.1 -57.1 139.5
vertex -14.4 -57.4 121.6
endloop
endfacet
facet normal 0.001 0.454 0.891
outer loop
vertex -36.7 16.3 131.2
vertex -10.1 12.9 132.9
vertex -11.7 22.9 127.8
endloop
endfacet
facet normal -0.026 -0.448 0.893
outer loop
vertex -11 -20.8 129.4
vertex -32.2 -12.2 133.1
vertex -36.8 -20.9 128.6
endloop
endfacet
facet normal -0.892 0.005 0.451
outer loop
vertex -11 -20.8 129.4
vertex -6.1 -57.1 139.5
vertex -8.1 -0.6 134.9
endloop
endfacet
facet normal -0.23 -0.348 0.909
outer loop
vertex -38.4 -8.1 133.1
vertex -36.8 -20.9 128.6
vertex -32.2 -12.2 133.1
endloop
endfacet
facet normal -0.778 0.531 0.336
outer loop
vertex -14.9 56.4 121.1
vertex -6.6 61.8 131.8
vertex -14.2 60.4 116.4
endloop
endfacet
facet normal -0.904 -0.001 0.427
outer loop
vertex -5.7 55.9 140.6
vertex -14.9 56.4 121.1
vertex -11.7 22.9 127.8
endloop
endfacet
facet normal -0.498 0.329 0.802
outer loop
vertex -10.1 12.9 132.9
vertex -7.7 10.2 135.5
vertex -11.7 22.9 127.8
endloop
endfacet
facet normal -0.021 0.312 0.95
outer loop
vertex -36.7 16.3 131.2
vertex -33.6 8.6 133.8
vertex -10.1 12.9 132.9
endloop
endfacet
facet normal -0.34 0.175 0.924
outer loop
vertex -36.7 16.3 131.2
vertex -46.9 3.9 129.8
vertex -33.6 8.6 133.8
endloop
endfacet
facet normal 0.007 -0.381 0.925
outer loop
vertex -32.2 -12.2 133.1
vertex -11 -20.8 129.4
vertex -9.9 -11.8 133.1
endloop
endfacet
facet normal -0.303 0.047 0.952
outer loop
vertex -46.9 3.9 129.8
vertex -38.4 -8.1 133.1
vertex -33.6 8.6 133.8
endloop
endfacet
facet normal 0.972 -0.18 0.149
outer loop
vertex -9.9 -11.8 133.1
vertex -11 -20.8 129.4
vertex -8.1 -0.6 134.9
endloop
endfacet
facet normal 0.014 0.131 0.991
outer loop
vertex -33.6 8.6 133.8
vertex -28.6 0.5 134.8
vertex -10.1 12.9 132.9
endloop
endfacet
facet normal -0.18 0.01 0.984
outer loop
vertex -33.6 8.6 133.8
vertex -38.4 -8.1 133.1
vertex -28.6 0.5 134.8
endloop
endfacet
facet normal -0.013 -0.157 0.988
outer loop
vertex -8.1 -0.6 134.9
vertex -28.6 0.5 134.8
vertex -9.9 -11.8 133.1
endloop
endfacet
facet normal 0.002 -0.133 0.991
outer loop
vertex -32.2 -12.2 133.1
vertex -9.9 -11.8 133.1
vertex -28.6 0.5 134.8
endloop
endfacet
facet normal -0.074 -0.112 0.991
outer loop
vertex -38.4 -8.1 133.1
vertex -32.2 -12.2 133.1
vertex -28.6 0.5 134.8
endloop
endfacet
facet normal 0.99 0.001 0.144
outer loop
vertex 41.9 45.8 131.8
vertex 41.4 -46 136.1
vertex 43.3 -42.4 123
endloop
endfacet
facet normal -0.894 -0.011 0.447
outer loop
vertex -7.7 10.2 135.5
vertex -5.7 55.9 140.6
vertex -11.7 22.9 127.8
endloop
endfacet
facet normal -0.74 -0.01 0.673
outer loop
vertex -7.7 10.2 135.5
vertex -10.1 12.9 132.9
vertex -8.1 -0.6 134.9
endloop
endfacet
facet normal 0.003 0.147 0.989
outer loop
vertex -10.1 12.9 132.9
vertex -28.6 0.5 134.8
vertex -8.1 -0.6 134.9
endloop
endfacet
facet normal -0.799 0.458 0.389
outer loop
vertex -14.9 56.4 121.1
vertex -5.7 55.9 140.6
vertex -6.6 61.8 131.8
endloop
endfacet
facet normal -0.222 -0.97 0.102
outer loop
vertex -4.8 -61.5 135.4
vertex -0.3 -62.5 135.7
vertex 1.8 -61.6 148.8
endloop
endfacet
facet normal -0.884 0.007 0.467
outer loop
vertex -7.7 10.2 135.5
vertex -8.1 -0.6 134.9
vertex -6.1 -57.1 139.5
endloop
endfacet
facet normal 0.989 0.002 0.148
outer loop
vertex 41.9 45.8 131.8
vertex 40 45.6 144.5
vertex 41.4 -46 136.1
endloop
endfacet
facet normal -0.746 -0.559 0.363
outer loop
vertex -4.8 -61.5 135.4
vertex 1.8 -61.6 148.8
vertex -6.1 -57.1 139.5
endloop
endfacet
facet normal 0.609 0.793 0.001
outer loop
vertex 37.9 49.3 68
vertex 35.3 51.2 161.5
vertex 38.3 48.9 155.9
endloop
endfacet
facet normal -0.93 0 0.367
outer loop
vertex -5.7 55.9 140.6
vertex -7.7 10.2 135.5
vertex -6.1 -57.1 139.5
endloop
endfacet
facet normal 0.988 0.001 0.155
outer loop
vertex 39.7 -46 146.9
vertex 41.4 -46 136.1
vertex 40 45.6 144.5
endloop
endfacet
facet normal -0.835 0.413 0.362
outer loop
vertex -6.6 61.8 131.8
vertex -5.7 55.9 140.6
vertex 2.3 57.6 157.1
endloop
endfacet
facet normal 0.989 -0.002 0.148
outer loop
vertex 40 45.6 144.5
vertex 41.9 45.8 131.8
vertex 38.3 48.9 155.9
endloop
endfacet
facet normal 0.988 -0.012 0.155
outer loop
vertex 38.2 -48.9 156.2
vertex 41.4 -46 136.1
vertex 39.7 -46 146.9
endloop
endfacet
facet normal -0.903 -0.001 0.431
outer loop
vertex -5.7 55.9 140.6
vertex -6.1 -57.1 139.5
vertex 3.3 -56.7 159.2
endloop
endfacet
facet normal -0.748 -0.552 0.368
outer loop
vertex 1.8 -61.6 148.8
vertex 3.3 -56.7 159.2
vertex -6.1 -57.1 139.5
endloop
endfacet
facet normal -0.688 -0.613 0.388
outer loop
vertex 3.3 -56.7 159.2
vertex 1.8 -61.6 148.8
vertex 8 -61.6 159.8
endloop
endfacet
facet normal 0.989 0.001 0.147
outer loop
vertex 38.3 48.9 155.9
vertex 39.7 -46 146.9
vertex 40 45.6 144.5
endloop
endfacet
facet normal -0.9 0 0.436
outer loop
vertex 3.3 -56.7 159.2
vertex 2.3 57.6 157.1
vertex -5.7 55.9 140.6
endloop
endfacet
facet normal 0.987 -0.001 0.159
outer loop
vertex 39.7 -46 146.9
vertex 38.3 48.9 155.9
vertex 38.2 -48.9 156.2
endloop
endfacet
facet normal 0.464 -0.886 0.003
outer loop
vertex 31.1 -53.7 67.4
vertex 35.2 -51.2 161.6
vertex 20.3 -59 165.4
endloop
endfacet
facet normal -0.448 0.843 0.297
outer loop
vertex -6.6 61.8 131.8
vertex 2.3 57.6 157.1
vertex 12.9 60.9 163.7
endloop
endfacet
facet normal -0.178 0.974 0.137
outer loop
vertex 8.4 61.8 151.4
vertex -6.6 61.8 131.8
vertex 12.9 60.9 163.7
endloop
endfacet
facet normal 0.882 0.001 0.472
outer loop
vertex 38.2 -48.9 156.2
vertex 38.3 48.9 155.9
vertex 35.3 51.2 161.5
endloop
endfacet
facet normal 0.874 0 0.486
outer loop
vertex 35.3 51.2 161.5
vertex 35.2 -51.2 161.6
vertex 38.2 -48.9 156.2
endloop
endfacet
facet normal -0.511 0.727 0.458
outer loop
vertex 12.9 60.9 163.7
vertex 2.3 57.6 157.1
vertex 6.5 56.4 163.7
endloop
endfacet
facet normal -0.843 0.002 0.537
outer loop
vertex 2.3 57.6 157.1
vertex 3.3 -56.7 159.2
vertex 6.5 56.4 163.7
endloop
endfacet
facet normal -0.795 -0.002 0.607
outer loop
vertex 6.5 56.4 163.7
vertex 3.3 -56.7 159.2
vertex 7.5 -56.7 164.7
endloop
endfacet
facet normal 0.499 -0.711 0.496
outer loop
vertex 35.2 -51.2 161.6
vertex 29.8 -51.5 166.6
vertex 20.3 -59 165.4
endloop
endfacet
facet normal -0.655 -0.567 0.5
outer loop
vertex 3.3 -56.7 159.2
vertex 8 -61.6 159.8
vertex 7.5 -56.7 164.7
endloop
endfacet
facet normal 0.692 0 0.722
outer loop
vertex 30.6 50.8 166
vertex 35.2 -51.2 161.6
vertex 35.3 51.2 161.5
endloop
endfacet
facet normal 0.679 -0.001 0.734
outer loop
vertex 35.2 -51.2 161.6
vertex 30.6 50.8 166
vertex 29.8 -51.5 166.6
endloop
endfacet
facet normal -0.055 -0.854 0.517
outer loop
vertex 20.3 -59 165.4
vertex 16.5 -56.7 168.8
vertex 8 -61.6 159.8
endloop
endfacet
facet normal -0.39 0.554 0.736
outer loop
vertex 6.5 56.4 163.7
vertex 11.4 55.2 167.2
vertex 12.9 60.9 163.7
endloop
endfacet
facet normal 0.473 0.705 0.529
outer loop
vertex 20.7 55 169.5
vertex 35.3 51.2 161.5
vertex 24.2 57.3 163.3
endloop
endfacet
facet normal 0.283 0.836 0.47
outer loop
vertex 12.9 60.9 163.7
vertex 20.7 55 169.5
vertex 24.2 57.3 163.3
endloop
endfacet
facet normal 0.483 0.669 0.564
outer loop
vertex 35.3 51.2 161.5
vertex 20.7 55 169.5
vertex 30.6 50.8 166
endloop
endfacet
facet normal -0.581 0.002 0.814
outer loop
vertex 6.5 56.4 163.7
vertex 7.5 -56.7 164.7
vertex 11.4 55.2 167.2
endloop
endfacet
facet normal -0.3 -0.69 0.659
outer loop
vertex 16.5 -56.7 168.8
vertex 7.5 -56.7 164.7
vertex 8 -61.6 159.8
endloop
endfacet
facet normal -0.189 0.55 0.814
outer loop
vertex 11.4 55.2 167.2
vertex 20.7 55 169.5
vertex 12.9 60.9 163.7
endloop
endfacet
facet normal 0.334 0.003 0.942
outer loop
vertex 29.8 -51.5 166.6
vertex 30.6 50.8 166
vertex 20.7 55 169.5
endloop
endfacet
facet normal -0.415 -0.006 0.91
outer loop
vertex 7.5 -56.7 164.7
vertex 16.5 -56.7 168.8
vertex 11.4 55.2 167.2
endloop
endfacet
facet normal 0.374 -0.589 0.717
outer loop
vertex 29.8 -51.5 166.6
vertex 23 -52.9 169
vertex 20.3 -59 165.4
endloop
endfacet
facet normal 0.317 -0.582 0.749
outer loop
vertex 23 -52.9 169
vertex 16.5 -56.7 168.8
vertex 20.3 -59 165.4
endloop
endfacet
facet normal -0.24 0.003 0.971
outer loop
vertex 11.4 55.2 167.2
vertex 16.5 -56.7 168.8
vertex 20.7 55 169.5
endloop
endfacet
facet normal 0.332 0.003 0.943
outer loop
vertex 23 -52.9 169
vertex 29.8 -51.5 166.6
vertex 20.7 55 169.5
endloop
endfacet
facet normal -0.028 -0.005 1
outer loop
vertex 16.5 -56.7 168.8
vertex 23 -52.9 169
vertex 20.7 55 169.5
endloop
endfacet
facet normal -0.01 0.022 -1
outer loop
vertex 8.2 20.9 78.9
vertex 33.2 18.9 78.6
vertex 26.6 -2.5 78.2
endloop
endfacet
facet normal -0.016 0.017 -1
outer loop
vertex 8.6 -1.9 78.5
vertex 8.2 20.9 78.9
vertex 26.6 -2.5 78.2
endloop
endfacet
facet normal 0.158 -0.03 -0.987
outer loop
vertex 26.6 -2.5 78.2
vertex 33.2 18.9 78.6
vertex 33.5 -18.5 79.8
endloop
endfacet
facet normal 0.041 -0.082 -0.996
outer loop
vertex 26.5 -22 79.8
vertex 26.6 -2.5 78.2
vertex 33.5 -18.5 79.8
endloop
endfacet
facet normal 0.078 0.989 -0.128
outer loop
vertex 35 21 95.9
vertex 33.2 18.9 78.6
vertex 8.2 20.9 78.9
endloop
endfacet
facet normal 0.995 0.005 -0.104
outer loop
vertex 35 21 95.9
vertex 33.5 -18.5 79.8
vertex 33.2 18.9 78.6
endloop
endfacet
facet normal -0.996 -0.016 -0.086
outer loop
vertex 8.2 20.9 78.9
vertex 8.6 -1.9 78.5
vertex 6.8 -1 99.1
endloop
endfacet
facet normal 0.446 -0.892 -0.078
outer loop
vertex 35.2 -19.5 100.9
vertex 26.5 -22 79.8
vertex 33.5 -18.5 79.8
endloop
endfacet
facet normal -0.033 -0.999 -0.008
outer loop
vertex 26.6 -2.5 78.2
vertex 19.9 -2.4 94.1
vertex 8.6 -1.9 78.5
endloop
endfacet
facet normal 0.997 -0.005 -0.081
outer loop
vertex 35 21 95.9
vertex 35.2 -19.5 100.9
vertex 33.5 -18.5 79.8
endloop
endfacet
facet normal 0.563 -0.815 -0.136
outer loop
vertex 36.5 -21.2 116.5
vertex 26.5 -22 79.8
vertex 35.2 -19.5 100.9
endloop
endfacet
facet normal -0.931 -0.025 -0.364
outer loop
vertex 26.6 -2.5 78.2
vertex 26.5 -22 79.8
vertex 12.3 -21.9 116.1
endloop
endfacet
facet normal 0 1 -0.007
outer loop
vertex 35 21 95.9
vertex 8.2 20.9 78.9
vertex 6.4 21.1 109.4
endloop
endfacet
facet normal -0.998 0.009 -0.059
outer loop
vertex 6.4 21.1 109.4
vertex 8.2 20.9 78.9
vertex 6.8 -1 99.1
endloop
endfacet
facet normal -0.001 1 -0.01
outer loop
vertex 35 21 95.9
vertex 6.4 21.1 109.4
vertex 36.5 21.2 115.3
endloop
endfacet
facet normal -0.919 -0.078 -0.387
outer loop
vertex 19.9 -2.4 94.1
vertex 26.6 -2.5 78.2
vertex 12.3 -21.9 116.1
endloop
endfacet
facet normal 0.029 -0.999 0.014
outer loop
vertex 26.5 -22 79.8
vertex 36.5 -21.2 116.5
vertex 12.3 -21.9 116.1
endloop
endfacet
facet normal -0.093 -0.995 0.035
outer loop
vertex 8.6 -1.9 78.5
vertex 19.9 -2.4 94.1
vertex 6.8 -1 99.1
endloop
endfacet
facet normal -0.129 -0.99 -0.06
outer loop
vertex 19.9 -2.4 94.1
vertex 6.9 -2.4 122.1
vertex 6.8 -1 99.1
endloop
endfacet
facet normal 0.997 -0.002 -0.077
outer loop
vertex 35 21 95.9
vertex 36.5 21.2 115.3
vertex 36.5 -21.2 116.5
endloop
endfacet
facet normal 0.996 -0.005 -0.084
outer loop
vertex 35 21 95.9
vertex 36.5 -21.2 116.5
vertex 35.2 -19.5 100.9
endloop
endfacet
facet normal -0.9 -0.121 -0.418
outer loop
vertex 19.9 -2.4 94.1
vertex 12.3 -21.9 116.1
vertex 6.9 -2.4 122.1
endloop
endfacet
facet normal 0.056 0.952 -0.3
outer loop
vertex 6.4 21.1 109.4
vertex 5.5 25.4 122.9
vertex 36.5 21.2 115.3
endloop
endfacet
facet normal -0.997 0.015 -0.071
outer loop
vertex 6.4 21.1 109.4
vertex 6.8 -1 99.1
vertex 5.5 25.4 122.9
endloop
endfacet
facet normal -0.999 -0.05 0.001
outer loop
vertex 5.5 25.4 122.9
vertex 6.8 -1 99.1
vertex 6.9 -2.4 122.1
endloop
endfacet
facet normal -0.007 0.862 -0.507
outer loop
vertex 35.5 29.6 129.6
vertex 36.5 21.2 115.3
vertex 5.5 25.4 122.9
endloop
endfacet
facet normal -0.594 -0.583 -0.554
outer loop
vertex 6.2 -30.8 132
vertex -3.1 -20 130.6
vertex 12.3 -21.9 116.1
endloop
endfacet
facet normal 0.033 -0.854 -0.519
outer loop
vertex 12.3 -21.9 116.1
vertex 36.5 -21.2 116.5
vertex 36.3 -30.5 131.8
endloop
endfacet
facet normal 0.005 -0.873 -0.487
outer loop
vertex 6.2 -30.8 132
vertex 12.3 -21.9 116.1
vertex 36.3 -30.5 131.8
endloop
endfacet
facet normal -0.683 0.035 -0.73
outer loop
vertex 6.9 -2.4 122.1
vertex 12.3 -21.9 116.1
vertex -3.1 -20 130.6
endloop
endfacet
facet normal -0.005 0.858 -0.514
outer loop
vertex 5.5 25.4 122.9
vertex 5.8 30.2 130.9
vertex 35.5 29.6 129.6
endloop
endfacet
facet normal -0.637 -0.01 -0.77
outer loop
vertex -3.1 -20 130.6
vertex 5.5 25.4 122.9
vertex 6.9 -2.4 122.1
endloop
endfacet
facet normal 1 0 -0.01
outer loop
vertex 36.5 21.2 115.3
vertex 36.9 -27.7 156.7
vertex 36.5 -21.2 116.5
endloop
endfacet
facet normal 1 0 -0.01
outer loop
vertex 36.9 27.5 157
vertex 36.9 -27.7 156.7
vertex 36.5 21.2 115.3
endloop
endfacet
facet normal -0.674 0.002 -0.739
outer loop
vertex 5.5 25.4 122.9
vertex -3.1 -20 130.6
vertex -16.5 7 142.9
endloop
endfacet
facet normal 0.983 0.179 -0.037
outer loop
vertex 35.5 29.6 129.6
vertex 36.9 27.5 157
vertex 36.5 21.2 115.3
endloop
endfacet
facet normal -0.732 0.596 -0.33
outer loop
vertex 5.5 25.4 122.9
vertex -9.3 22.3 150.1
vertex 5.8 30.2 130.9
endloop
endfacet
facet normal 0.02 1 -0.012
outer loop
vertex 5.8 30.2 130.9
vertex 33.6 30.1 167.8
vertex 35.5 29.6 129.6
endloop
endfacet
facet normal -0.769 0.53 -0.358
outer loop
vertex -16.5 7 142.9
vertex -9.3 22.3 150.1
vertex 5.5 25.4 122.9
endloop
endfacet
facet normal 0.999 -0.052 -0.018
outer loop
vertex 36.5 -21.2 116.5
vertex 36.9 -27.7 156.7
vertex 36.3 -30.5 131.8
endloop
endfacet
facet normal -0.719 -0.651 -0.244
outer loop
vertex -5.3 -26.4 154.2
vertex -3.1 -20 130.6
vertex 6.2 -30.8 132
endloop
endfacet
facet normal -0.846 -0.193 -0.498
outer loop
vertex -3.1 -20 130.6
vertex -13.3 -15.8 146.3
vertex -16.5 7 142.9
endloop
endfacet
facet normal -0.673 -0.695 -0.251
outer loop
vertex -3.1 -20 130.6
vertex -5.3 -26.4 154.2
vertex -13.3 -15.8 146.3
endloop
endfacet
facet normal -0.527 0.236 -0.816
outer loop
vertex -19.3 19.1 148.2
vertex -16.5 7 142.9
vertex -22.1 -3.1 143.6
endloop
endfacet
facet normal 0.113 -0.131 -0.985
outer loop
vertex -22.1 -3.1 143.6
vertex -16.5 7 142.9
vertex -13.3 -15.8 146.3
endloop
endfacet
facet normal 0.042 0.409 -0.912
outer loop
vertex -9.3 22.3 150.1
vertex -16.5 7 142.9
vertex -19.3 19.1 148.2
endloop
endfacet
facet normal -0.251 -0.364 -0.897
outer loop
vertex -22.1 -3.1 143.6
vertex -13.3 -15.8 146.3
vertex -18 -20.2 149.4
endloop
endfacet
facet normal 0.665 0.747 0.023
outer loop
vertex 33.6 30.1 167.8
vertex 36.9 27.5 157
vertex 35.5 29.6 129.6
endloop
endfacet
facet normal -0.569 0.235 -0.788
outer loop
vertex -19.3 19.1 148.2
vertex -22.1 -3.1 143.6
vertex -33 -1.3 152
endloop
endfacet
facet normal 0.01 -1 -0.002
outer loop
vertex 36.3 -30.5 131.8
vertex 33.6 -30.6 167.9
vertex 6.2 -30.8 132
endloop
endfacet
facet normal -0.573 -0.383 -0.725
outer loop
vertex -26.9 -20.7 156.7
vertex -22.1 -3.1 143.6
vertex -18 -20.2 149.4
endloop
endfacet
facet normal -0.587 0.251 -0.77
outer loop
vertex -33 -1.3 152
vertex -29.5 16.4 155.1
vertex -19.3 19.1 148.2
endloop
endfacet
facet normal -0.606 -0.362 -0.708
outer loop
vertex -33 -1.3 152
vertex -22.1 -3.1 143.6
vertex -26.9 -20.7 156.7
endloop
endfacet
facet normal 0.018 -0.589 -0.808
outer loop
vertex -13.3 -15.8 146.3
vertex -5.3 -26.4 154.2
vertex -18 -20.2 149.4
endloop
endfacet
facet normal -0.518 0.854 -0.056
outer loop
vertex 5.8 30.2 130.9
vertex -9.3 22.3 150.1
vertex 2.4 30.5 166.8
endloop
endfacet
facet normal 0.027 0.167 -0.986
outer loop
vertex -29.5 16.4 155.1
vertex -33 -1.3 152
vertex -46.3 -0.9 151.7
endloop
endfacet
facet normal 0.016 -1 -0.007
outer loop
vertex 6.2 -30.8 132
vertex 33.6 -30.6 167.9
vertex 0.9 -31.1 163.6
endloop
endfacet
facet normal -0.475 0.787 -0.394
outer loop
vertex -19.3 19.1 148.2
vertex -29.5 16.4 155.1
vertex -12.6 30.7 163.3
endloop
endfacet
facet normal -0.039 0.229 -0.973
outer loop
vertex -43.4 20 156.5
vertex -29.5 16.4 155.1
vertex -46.3 -0.9 151.7
endloop
endfacet
facet normal 0.015 -0.231 -0.973
outer loop
vertex -46.3 -0.9 151.7
vertex -33 -1.3 152
vertex -26.9 -20.7 156.7
endloop
endfacet
facet normal -0.508 -0.856 -0.093
outer loop
vertex 6.2 -30.8 132
vertex 0.9 -31.1 163.6
vertex -5.3 -26.4 154.2
endloop
endfacet
facet normal -0.432 0.258 -0.864
outer loop
vertex -46.3 -0.9 151.7
vertex -52.8 4.3 156.5
vertex -43.4 20 156.5
endloop
endfacet
facet normal -0.698 -0.255 -0.669
outer loop
vertex -45.4 -23.6 159.4
vertex -52.8 4.3 156.5
vertex -46.3 -0.9 151.7
endloop
endfacet
facet normal -0.087 -0.323 -0.942
outer loop
vertex -46.3 -0.9 151.7
vertex -26.9 -20.7 156.7
vertex -45.4 -23.6 159.4
endloop
endfacet
facet normal 0.032 0.468 -0.883
outer loop
vertex -29.5 16.4 155.1
vertex -43.4 20 156.5
vertex -12.6 30.7 163.3
endloop
endfacet
facet normal -0.155 0.815 -0.558
outer loop
vertex -19.3 19.1 148.2
vertex -12.6 30.7 163.3
vertex -9.3 22.3 150.1
endloop
endfacet
facet normal -0.277 -0.875 -0.397
outer loop
vertex -26.9 -20.7 156.7
vertex -18 -20.2 149.4
vertex -5.3 -26.4 154.2
endloop
endfacet
facet normal 0.13 0.851 -0.509
outer loop
vertex -12.6 30.7 163.3
vertex 2.4 30.5 166.8
vertex -9.3 22.3 150.1
endloop
endfacet
facet normal -0.275 -0.92 -0.279
outer loop
vertex -26.9 -20.7 156.7
vertex -5.3 -26.4 154.2
vertex 0.9 -31.1 163.6
endloop
endfacet
facet normal -0.024 0.585 -0.811
outer loop
vertex -12.6 30.7 163.3
vertex -43.4 20 156.5
vertex -36.3 31.1 164.3
endloop
endfacet
facet normal 0.758 -0.65 0.055
outer loop
vertex 36.9 -27.7 156.7
vertex 33.6 -30.6 167.9
vertex 36.3 -30.5 131.8
endloop
endfacet
facet normal -0.735 0.44 -0.515
outer loop
vertex -52.8 4.3 156.5
vertex -45.7 26.8 165.6
vertex -43.4 20 156.5
endloop
endfacet
facet normal 0.956 -0.002 0.293
outer loop
vertex 36.9 27.5 157
vertex 33.6 30.1 167.8
vertex 36.9 -27.7 156.7
endloop
endfacet
facet normal -0.967 -0.255 0.011
outer loop
vertex -45.4 -23.6 159.4
vertex -43.8 -29.3 168
vertex -52.8 4.3 156.5
endloop
endfacet
facet normal -0.024 -0.593 -0.805
outer loop
vertex -26.9 -20.7 156.7
vertex -36 -30.9 164.5
vertex -45.4 -23.6 159.4
endloop
endfacet
facet normal -0.023 -0.594 -0.804
outer loop
vertex -26.9 -20.7 156.7
vertex 0.9 -31.1 163.6
vertex -36 -30.9 164.5
endloop
endfacet
facet normal 0.013 1 -0.007
outer loop
vertex 5.8 30.2 130.9
vertex 2.4 30.5 166.8
vertex 33.6 30.1 167.8
endloop
endfacet
facet normal -0.397 0.684 -0.612
outer loop
vertex -36.3 31.1 164.3
vertex -43.4 20 156.5
vertex -45.7 26.8 165.6
endloop
endfacet
facet normal -0.788 0 0.616
outer loop
vertex -45.7 26.8 165.6
vertex -52.8 4.3 156.5
vertex -43.8 -29.3 168
endloop
endfacet
facet normal 0.959 0 0.283
outer loop
vertex 33.6 30.1 167.8
vertex 33.6 -30.6 167.9
vertex 36.9 -27.7 156.7
endloop
endfacet
facet normal 0.86 0.007 -0.51
outer loop
vertex -45.7 26.8 165.6
vertex -43.8 -29.3 168
vertex -45.4 -1.6 165.7
endloop
endfacet
facet normal -0.386 -0.808 -0.445
outer loop
vertex -45.4 -23.6 159.4
vertex -36 -30.9 164.5
vertex -31.3 -37.5 172.4
endloop
endfacet
facet normal -0.365 -0.806 -0.466
outer loop
vertex -43.8 -29.3 168
vertex -45.4 -23.6 159.4
vertex -31.3 -37.5 172.4
endloop
endfacet
facet normal 0.011 1 0.01
outer loop
vertex -4.6 30.4 183.6
vertex 2.4 30.5 166.8
vertex -12.6 30.7 163.3
endloop
endfacet
facet normal -0.429 0.833 -0.35
outer loop
vertex -36.3 31.1 164.3
vertex -45.7 26.8 165.6
vertex -35.1 37.9 179
endloop
endfacet
facet normal -0.778 -0.006 0.628
outer loop
vertex -45.7 26.8 165.6
vertex -45.4 -1.6 165.7
vertex -35.6 24.9 178.1
endloop
endfacet
facet normal -0.782 0.007 0.623
outer loop
vertex -45.4 -1.6 165.7
vertex -43.8 -29.3 168
vertex -36.9 -24 176.6
endloop
endfacet
facet normal -0.035 -0.926 0.377
outer loop
vertex 33.6 -30.6 167.9
vertex 8.3 -27.6 172.9
vertex 0.9 -31.1 163.6
endloop
endfacet
facet normal 0.017 1 0.008
outer loop
vertex -36.3 31.1 164.3
vertex -4.6 30.4 183.6
vertex -12.6 30.7 163.3
endloop
endfacet
facet normal -0.921 0.111 0.373
outer loop
vertex -37.1 20.4 179.7
vertex -45.4 -1.6 165.7
vertex -43.5 -7 172
endloop
endfacet
facet normal -0.497 -0.85 -0.173
outer loop
vertex -43.8 -29.3 168
vertex -31.3 -37.5 172.4
vertex -31.9 -39.3 183
endloop
endfacet
facet normal 0.787 -0.018 -0.617
outer loop
vertex -20.8 40.2 183.8
vertex -22.1 31.3 182.4
vertex -36.3 31.1 164.3
endloop
endfacet
facet normal -0.01 0.787 0.617
outer loop
vertex 33.6 30.1 167.8
vertex 2.4 30.5 166.8
vertex 14.1 18.8 181.9
endloop
endfacet
facet normal -0.943 0.329 0.042
outer loop
vertex -35.6 24.9 178.1
vertex -45.4 -1.6 165.7
vertex -37.1 20.4 179.7
endloop
endfacet
facet normal 0.869 0.001 0.495
outer loop
vertex 33.6 30.1 167.8
vertex 26.6 18.1 180.1
vertex 33.6 -30.6 167.9
endloop
endfacet
facet normal -0.928 -0.371 -0.038
outer loop
vertex -45.4 -1.6 165.7
vertex -36.9 -24 176.6
vertex -43.5 -7 172
endloop
endfacet
facet normal -0.005 0.908 -0.419
outer loop
vertex -36.3 31.1 164.3
vertex -35.1 37.9 179
vertex -20.8 40.2 183.8
endloop
endfacet
facet normal -0.779 -0.013 0.627
outer loop
vertex -35.1 37.9 179
vertex -45.7 26.8 165.6
vertex -35.6 24.9 178.1
endloop
endfacet
facet normal 0.037 0.999 -0.025
outer loop
vertex -36.3 31.1 164.3
vertex -5.3 30.9 202.4
vertex -4.6 30.4 183.6
endloop
endfacet
facet normal 0.143 0.667 0.732
outer loop
vertex 14.1 18.8 181.9
vertex 26.6 18.1 180.1
vertex 33.6 30.1 167.8
endloop
endfacet
facet normal -0.782 0.005 0.624
outer loop
vertex -43.8 -29.3 168
vertex -31.9 -39.3 183
vertex -36.9 -24 176.6
endloop
endfacet
facet normal -0.005 -1 0.02
outer loop
vertex 0.9 -31.1 163.6
vertex -6.2 -30.7 181.5
vertex -36 -30.9 164.5
endloop
endfacet
facet normal 0.455 0.812 -0.366
outer loop
vertex -36.3 31.1 164.3
vertex -22.1 31.3 182.4
vertex -5.3 30.9 202.4
endloop
endfacet
facet normal 0.468 0.861 0.2
outer loop
vertex 12.5 20.3 187.1
vertex 2.4 30.5 166.8
vertex -4.6 30.4 183.6
endloop
endfacet
facet normal 0.701 0.713 0.01
outer loop
vertex 2.4 30.5 166.8
vertex 12.5 20.3 187.1
vertex 14.1 18.8 181.9
endloop
endfacet
facet normal 0.826 -0.022 0.563
outer loop
vertex 33.6 -30.6 167.9
vertex 26.6 18.1 180.1
vertex 23.3 -10.8 183.8
endloop
endfacet
facet normal -0.857 -0.204 0.474
outer loop
vertex -31.8 -22.9 186.3
vertex -43.5 -7 172
vertex -36.9 -24 176.6
endloop
endfacet
facet normal 0.677 -0.315 -0.666
outer loop
vertex -36 -30.9 164.5
vertex -18.9 -39.6 186
vertex -31.3 -37.5 172.4
endloop
endfacet
facet normal -0.773 0.002 0.635
outer loop
vertex -37.1 20.4 179.7
vertex -43.5 -7 172
vertex -31.8 -22.9 186.3
endloop
endfacet
facet normal 0.074 -0.645 0.761
outer loop
vertex 33.6 -30.6 167.9
vertex 16.8 -9.4 187.5
vertex 8.3 -27.6 172.9
endloop
endfacet
facet normal 0.282 -0.95 0.133
outer loop
vertex 0.9 -31.1 163.6
vertex 8.3 -27.6 172.9
vertex -6.2 -30.7 181.5
endloop
endfacet
facet normal 0.04 -0.997 -0.059
outer loop
vertex -36 -30.9 164.5
vertex -6.2 -30.7 181.5
vertex -18 -31.5 187
endloop
endfacet
facet normal 0.361 -0.462 0.81
outer loop
vertex 33.6 -30.6 167.9
vertex 23.3 -10.8 183.8
vertex 16.8 -9.4 187.5
endloop
endfacet
facet normal 0.781 -0.01 -0.625
outer loop
vertex -18 -31.5 187
vertex -18.9 -39.6 186
vertex -36 -30.9 164.5
endloop
endfacet
facet normal 0.016 -0.986 -0.167
outer loop
vertex -31.3 -37.5 172.4
vertex -18.9 -39.6 186
vertex -31.9 -39.3 183
endloop
endfacet
facet normal -0.208 0.965 0.158
outer loop
vertex -20.8 40.2 183.8
vertex -35.1 37.9 179
vertex -19.4 38.1 198.5
endloop
endfacet
facet normal 0.919 -0.39 -0.049
outer loop
vertex 12.7 -19.1 187.8
vertex 8.3 -27.6 172.9
vertex 16.8 -9.4 187.5
endloop
endfacet
facet normal 0.265 -0.869 0.418
outer loop
vertex 8.3 -27.6 172.9
vertex 12.7 -19.1 187.8
vertex 1.2 -16.7 200.1
endloop
endfacet
facet normal 0.151 0.206 0.967
outer loop
vertex 16.8 -9.4 187.5
vertex 26.6 18.1 180.1
vertex 14.1 18.8 181.9
endloop
endfacet
facet normal 0.425 -0.796 0.43
outer loop
vertex 8.3 -27.6 172.9
vertex 1.2 -16.7 200.1
vertex -6.2 -30.7 181.5
endloop
endfacet
facet normal 0.069 -0.998 0.002
outer loop
vertex -6.2 -30.7 181.5
vertex -5.4 -30.6 203.3
vertex -18 -31.5 187
endloop
endfacet
facet normal 0.503 0.053 0.863
outer loop
vertex 26.6 18.1 180.1
vertex 16.8 -9.4 187.5
vertex 23.3 -10.8 183.8
endloop
endfacet
facet normal -0.069 -0.977 0.203
outer loop
vertex -18.9 -39.6 186
vertex -17.3 -36.6 201
vertex -31.9 -39.3 183
endloop
endfacet
facet normal -0.684 0.436 0.585
outer loop
vertex -37.1 20.4 179.7
vertex -19.5 18.6 201.6
vertex -35.6 24.9 178.1
endloop
endfacet
facet normal 0.943 0.254 0.217
outer loop
vertex 12.5 20.3 187.1
vertex 16.9 -1.2 193.2
vertex 14.1 18.8 181.9
endloop
endfacet
facet normal 0.99 0.071 -0.12
outer loop
vertex 16.9 -1.2 193.2
vertex 16.8 -9.4 187.5
vertex 14.1 18.8 181.9
endloop
endfacet
facet normal 0.821 -0.333 0.464
outer loop
vertex 16.9 -1.2 193.2
vertex 12.7 -19.1 187.8
vertex 16.8 -9.4 187.5
endloop
endfacet
facet normal -0.779 0 0.626
outer loop
vertex -19.5 18.6 201.6
vertex -37.1 20.4 179.7
vertex -31.8 -22.9 186.3
endloop
endfacet
facet normal -0.807 -0.017 0.59
outer loop
vertex -17.6 -17 203.2
vertex -36.9 -24 176.6
vertex -31.9 -39.3 183
endloop
endfacet
facet normal 0.791 -0.012 -0.611
outer loop
vertex -18.9 -39.6 186
vertex -18 -31.5 187
vertex -5.4 -30.6 203.3
endloop
endfacet
facet normal -0.667 0.465 0.582
outer loop
vertex -35.6 24.9 178.1
vertex -19.5 18.6 201.6
vertex -18.3 22.7 199.7
endloop
endfacet
facet normal 0.585 -0.781 -0.219
outer loop
vertex -17.6 -17 203.2
vertex -31.8 -22.9 186.3
vertex -36.9 -24 176.6
endloop
endfacet
facet normal -0.779 -0.013 0.627
outer loop
vertex -35.1 37.9 179
vertex -35.6 24.9 178.1
vertex -19.4 38.1 198.5
endloop
endfacet
facet normal -0.781 -0.007 0.625
outer loop
vertex -35.6 24.9 178.1
vertex -18.3 22.7 199.7
vertex -19.4 38.1 198.5
endloop
endfacet
facet normal 0.28 0.701 0.656
outer loop
vertex 12.5 20.3 187.1
vertex -4.6 30.4 183.6
vertex 2.5 9.4 203
endloop
endfacet
facet normal -0.768 -0.083 0.635
outer loop
vertex -17.6 -17 203.2
vertex -31.9 -39.3 183
vertex -17.3 -36.6 201
endloop
endfacet
facet normal 0.766 -0.011 -0.643
outer loop
vertex -22.1 31.3 182.4
vertex -20.8 40.2 183.8
vertex -5.3 30.9 202.4
endloop
endfacet
facet normal 0.9 -0.435 -0.031
outer loop
vertex -6.2 -30.7 181.5
vertex 1.2 -16.7 200.1
vertex -5.4 -30.6 203.3
endloop
endfacet
facet normal 0.684 0.325 0.653
outer loop
vertex 12.5 20.3 187.1
vertex 2.5 9.4 203
vertex 16.9 -1.2 193.2
endloop
endfacet
facet normal -0.764 -0.012 0.646
outer loop
vertex -31.8 -22.9 186.3
vertex -17.6 -17 203.2
vertex -19.5 18.6 201.6
endloop
endfacet
facet normal 0.434 0.897 0.087
outer loop
vertex -20.8 40.2 183.8
vertex -19.4 38.1 198.5
vertex -5.3 30.9 202.4
endloop
endfacet
facet normal 0.647 -0.355 0.674
outer loop
vertex 16.9 -1.2 193.2
vertex 1.2 -16.7 200.1
vertex 12.7 -19.1 187.8
endloop
endfacet
facet normal 0.425 -0.895 0.134
outer loop
vertex -18.9 -39.6 186
vertex -5.4 -30.6 203.3
vertex -17.3 -36.6 201
endloop
endfacet
facet normal 0.497 -0.12 0.86
outer loop
vertex 16.9 -1.2 193.2
vertex 2.5 9.4 203
vertex 1.2 -16.7 200.1
endloop
endfacet
facet normal 0.94 0.342 0.026
outer loop
vertex -4.6 30.4 183.6
vertex -5.3 30.9 202.4
vertex 2.5 9.4 203
endloop
endfacet
facet normal -0.021 0.426 0.905
outer loop
vertex -18.3 22.7 199.7
vertex -19.5 18.6 201.6
vertex -10.1 1 210.1
endloop
endfacet
facet normal 0.903 -0.384 0.194
outer loop
vertex 4 -2.7 214.8
vertex -5.4 -30.6 203.3
vertex 1.2 -16.7 200.1
endloop
endfacet
facet normal -0.795 -0.009 0.607
outer loop
vertex -19.4 38.1 198.5
vertex -18.3 22.7 199.7
vertex -10.1 1 210.1
endloop
endfacet
facet normal 0.913 0.338 0.23
outer loop
vertex 2.5 9.4 203
vertex -5.3 30.9 202.4
vertex 4 -2.7 214.8
endloop
endfacet
facet normal -0.529 -0.103 0.843
outer loop
vertex -10.1 1 210.1
vertex -17.6 -17 203.2
vertex -17.3 -36.6 201
endloop
endfacet
facet normal 0.186 0.724 0.664
outer loop
vertex -5.5 18.3 216.2
vertex -5.3 30.9 202.4
vertex -19.4 38.1 198.5
endloop
endfacet
facet normal -0.674 -0.003 0.739
outer loop
vertex -19.5 18.6 201.6
vertex -17.6 -17 203.2
vertex -10.1 1 210.1
endloop
endfacet
facet normal -0.79 -0.006 0.613
outer loop
vertex -19.4 38.1 198.5
vertex -10.1 1 210.1
vertex -5.5 18.3 216.2
endloop
endfacet
facet normal 0.987 -0.032 -0.158
outer loop
vertex 2.5 9.4 203
vertex 4 -2.7 214.8
vertex 1.2 -16.7 200.1
endloop
endfacet
facet normal -0.798 0 0.603
outer loop
vertex -4.8 -14.2 217.1
vertex -5.5 18.3 216.2
vertex -10.1 1 210.1
endloop
endfacet
facet normal -0.793 0.004 0.61
outer loop
vertex -4.8 -14.2 217.1
vertex -10.1 1 210.1
vertex -17.3 -36.6 201
endloop
endfacet
facet normal 0.176 -0.638 0.75
outer loop
vertex -5.4 -30.6 203.3
vertex -4.8 -14.2 217.1
vertex -17.3 -36.6 201
endloop
endfacet
facet normal 0.863 0.367 0.348
outer loop
vertex -5.3 30.9 202.4
vertex -5.5 18.3 216.2
vertex 4 -2.7 214.8
endloop
endfacet
facet normal 0.729 -0.456 0.51
outer loop
vertex 4 -2.7 214.8
vertex -4.8 -14.2 217.1
vertex -5.4 -30.6 203.3
endloop
endfacet
facet normal 0.214 0.032 0.976
outer loop
vertex -5.5 18.3 216.2
vertex -4.8 -14.2 217.1
vertex 4 -2.7 214.8
endloop
endfacet
facet normal 0.399 0.001 -0.917
outer loop
vertex -79.3 -45.9 125.5
vertex -79.3 44.8 125.6
vertex -76.1 51.5 127
endloop
endfacet
facet normal 0.516 -0.004 -0.857
outer loop
vertex -76.1 51.5 127
vertex -75.2 -53 128
vertex -79.3 -45.9 125.5
endloop
endfacet
facet normal -0.617 0.001 -0.787
outer loop
vertex -79.3 44.8 125.6
vertex -79.3 -45.9 125.5
vertex -88.1 44.7 132.5
endloop
endfacet
facet normal -0.625 0 -0.781
outer loop
vertex -88.1 44.7 132.5
vertex -79.3 -45.9 125.5
vertex -86.3 -44.2 131.1
endloop
endfacet
facet normal -0.563 0.418 -0.713
outer loop
vertex -76.1 51.5 127
vertex -79.3 44.8 125.6
vertex -88.1 44.7 132.5
endloop
endfacet
facet normal 0.822 0.002 -0.569
outer loop
vertex -76.1 51.5 127
vertex -73.2 55.4 131.2
vertex -75.2 -53 128
endloop
endfacet
facet normal 0.82 0.002 -0.572
outer loop
vertex -73.2 55.4 131.2
vertex -72.4 -56.3 132
vertex -75.2 -53 128
endloop
endfacet
facet normal 0.235 0.665 -0.709
outer loop
vertex -73.5 58.7 134.2
vertex -70.4 57.5 134.1
vertex -73.2 55.4 131.2
endloop
endfacet
facet normal -0.632 -0.001 -0.775
outer loop
vertex -92.8 -44.9 136.4
vertex -88.1 44.7 132.5
vertex -86.3 -44.2 131.1
endloop
endfacet
facet normal -0.629 -0.034 -0.776
outer loop
vertex -86.3 -44.2 131.1
vertex -79.3 -45.9 125.5
vertex -92.8 -44.9 136.4
endloop
endfacet
facet normal -0.37 0.794 -0.482
outer loop
vertex -73.2 55.4 131.2
vertex -76.1 51.5 127
vertex -97.2 52.3 144.5
endloop
endfacet
facet normal 0.719 0 -0.695
outer loop
vertex -70.4 57.5 134.1
vertex -72.4 -56.3 132
vertex -73.2 55.4 131.2
endloop
endfacet
facet normal -0.594 -0.397 -0.699
outer loop
vertex -96.9 -51.8 143.8
vertex -92.8 -44.9 136.4
vertex -79.3 -45.9 125.5
endloop
endfacet
facet normal -0.517 -0.534 -0.669
outer loop
vertex -96.9 -51.8 143.8
vertex -79.3 -45.9 125.5
vertex -75.2 -53 128
endloop
endfacet
facet normal 0.338 0.896 -0.288
outer loop
vertex -70.4 57.5 134.1
vertex -73.5 58.7 134.2
vertex -66 58.8 143.3
endloop
endfacet
facet normal -0.352 0.824 -0.444
outer loop
vertex -73.2 55.4 131.2
vertex -97.2 52.3 144.5
vertex -93.3 55.1 146.6
endloop
endfacet
facet normal -0.563 0.416 -0.714
outer loop
vertex -76.1 51.5 127
vertex -88.1 44.7 132.5
vertex -99.7 45.3 142
endloop
endfacet
facet normal -0.628 0.097 -0.772
outer loop
vertex -88.1 44.7 132.5
vertex -96.3 42.6 138.9
vertex -99.7 45.3 142
endloop
endfacet
facet normal -0.615 -0.002 -0.789
outer loop
vertex -92.8 -44.9 136.4
vertex -96.3 42.6 138.9
vertex -88.1 44.7 132.5
endloop
endfacet
facet normal 0.779 -0.002 -0.628
outer loop
vertex -66.6 -57.7 139.2
vertex -72.4 -56.3 132
vertex -70.4 57.5 134.1
endloop
endfacet
facet normal 0.577 -0.577 -0.577
outer loop
vertex -72.4 -56.3 132
vertex -66.6 -57.7 139.2
vertex -72.7 -59 134.4
endloop
endfacet
facet normal 0.493 0.797 -0.349
outer loop
vertex -70.4 57.5 134.1
vertex -66 58.8 143.3
vertex -64.9 57.2 141.2
endloop
endfacet
facet normal 0.791 -0.001 -0.612
outer loop
vertex -64.9 57.2 141.2
vertex -66.6 -57.7 139.2
vertex -70.4 57.5 134.1
endloop
endfacet
facet normal -0.56 0.449 -0.696
outer loop
vertex -76.1 51.5 127
vertex -99.7 45.3 142
vertex -97.2 52.3 144.5
endloop
endfacet
facet normal -0.623 -0.003 -0.782
outer loop
vertex -99.7 -44.8 141.9
vertex -96.3 42.6 138.9
vertex -92.8 -44.9 136.4
endloop
endfacet
facet normal -0.569 -0.42 -0.707
outer loop
vertex -99.7 -44.8 141.9
vertex -92.8 -44.9 136.4
vertex -96.9 -51.8 143.8
endloop
endfacet
facet normal -0.499 0.558 -0.663
outer loop
vertex -73.5 58.7 134.2
vertex -73.2 55.4 131.2
vertex -96.3 58.3 151
endloop
endfacet
facet normal -0.546 0.456 -0.703
outer loop
vertex -93.3 55.1 146.6
vertex -96.3 58.3 151
vertex -73.2 55.4 131.2
endloop
endfacet
facet normal -0.673 0.001 -0.739
outer loop
vertex -99.7 -44.8 141.9
vertex -99.7 45.3 142
vertex -96.3 42.6 138.9
endloop
endfacet
facet normal -0.259 -0.001 -0.966
outer loop
vertex -105.3 46.6 143.5
vertex -99.7 45.3 142
vertex -105 -46 143.5
endloop
endfacet
facet normal -0.289 0.001 -0.957
outer loop
vertex -99.7 45.3 142
vertex -99.7 -44.8 141.9
vertex -105 -46 143.5
endloop
endfacet
facet normal 0.781 -0.001 -0.625
outer loop
vertex -64.9 57.2 141.2
vertex -62.2 -57.8 144.7
vertex -66.6 -57.7 139.2
endloop
endfacet
facet normal -0.203 -0.331 -0.921
outer loop
vertex -105 -46 143.5
vertex -99.7 -44.8 141.9
vertex -96.9 -51.8 143.8
endloop
endfacet
facet normal -0.36 -0.828 -0.431
outer loop
vertex -96.9 -51.8 143.8
vertex -75.2 -53 128
vertex -72.4 -56.3 132
endloop
endfacet
facet normal 0.48 -0.782 -0.398
outer loop
vertex -66.6 -57.7 139.2
vertex -62.2 -57.8 144.7
vertex -72.7 -59 134.4
endloop
endfacet
facet normal -0.252 0.503 -0.826
outer loop
vertex -97.2 52.3 144.5
vertex -105.3 46.6 143.5
vertex -101.8 54.1 147
endloop
endfacet
facet normal -0.156 0.381 -0.911
outer loop
vertex -105.3 46.6 143.5
vertex -97.2 52.3 144.5
vertex -99.7 45.3 142
endloop
endfacet
facet normal -0.304 -0.467 -0.83
outer loop
vertex -96.9 -51.8 143.8
vertex -101 -55 147.1
vertex -105 -46 143.5
endloop
endfacet
facet normal 0.784 0 -0.621
outer loop
vertex -62.2 -57.8 144.7
vertex -64.9 57.2 141.2
vertex -59.2 57.1 148.4
endloop
endfacet
facet normal -0.601 -0.002 -0.799
outer loop
vertex -105.3 46.6 143.5
vertex -105 -46 143.5
vertex -110.2 -41.3 147.4
endloop
endfacet
facet normal -0.533 -0.528 -0.661
outer loop
vertex -93.6 -58.8 151.1
vertex -72.4 -56.3 132
vertex -72.7 -59 134.4
endloop
endfacet
facet normal 0.473 0.802 -0.364
outer loop
vertex -59.2 57.1 148.4
vertex -64.9 57.2 141.2
vertex -66 58.8 143.3
endloop
endfacet
facet normal -0.628 0.001 -0.778
outer loop
vertex -113.1 44.4 149.8
vertex -105.3 46.6 143.5
vertex -110.2 -41.3 147.4
endloop
endfacet
facet normal -0.395 -0.746 -0.536
outer loop
vertex -93.6 -58.8 151.1
vertex -96.9 -51.8 143.8
vertex -72.4 -56.3 132
endloop
endfacet
facet normal 0.498 0.764 -0.41
outer loop
vertex -59.2 57.1 148.4
vertex -66 58.8 143.3
vertex -53.5 58.8 158.5
endloop
endfacet
facet normal -0.176 0.735 -0.655
outer loop
vertex -93.3 55.1 146.6
vertex -97.2 52.3 144.5
vertex -96.3 58.3 151
endloop
endfacet
facet normal -0.076 0.738 -0.671
outer loop
vertex -96.3 58.3 151
vertex -97.2 52.3 144.5
vertex -101.8 54.1 147
endloop
endfacet
facet normal 0.779 0 -0.628
outer loop
vertex -59.2 57.1 148.4
vertex -56.8 -58 151.4
vertex -62.2 -57.8 144.7
endloop
endfacet
facet normal -0.619 -0.033 -0.785
outer loop
vertex -110.2 -41.3 147.4
vertex -105 -46 143.5
vertex -119.3 -44.3 154.7
endloop
endfacet
facet normal 0.005 -0.721 -0.693
outer loop
vertex -96.9 -51.8 143.8
vertex -93.6 -58.8 151.1
vertex -101 -55 147.1
endloop
endfacet
facet normal 0.175 -0.97 -0.17
outer loop
vertex -62.2 -57.8 144.7
vertex -56.8 -58 151.4
vertex -46.9 -59 167.3
endloop
endfacet
facet normal 0.419 -0.846 -0.329
outer loop
vertex -62.2 -57.8 144.7
vertex -46.9 -59 167.3
vertex -72.7 -59 134.4
endloop
endfacet
facet normal -0.626 0.001 -0.78
outer loop
vertex -119.3 -44.3 154.7
vertex -113.1 44.4 149.8
vertex -110.2 -41.3 147.4
endloop
endfacet
facet normal 0.477 0.782 -0.401
outer loop
vertex -53.4 57.2 155.5
vertex -59.2 57.1 148.4
vertex -53.5 58.8 158.5
endloop
endfacet
facet normal -0.622 -0.035 -0.782
outer loop
vertex -118.8 45.1 154.3
vertex -105.3 46.6 143.5
vertex -113.1 44.4 149.8
endloop
endfacet
facet normal 0.774 0 -0.633
outer loop
vertex -53.4 57.2 155.5
vertex -56.8 -58 151.4
vertex -59.2 57.1 148.4
endloop
endfacet
facet normal -0.62 0 -0.785
outer loop
vertex -119.3 -44.3 154.7
vertex -118.8 45.1 154.3
vertex -113.1 44.4 149.8
endloop
endfacet
facet normal -0.022 -1 0.017
outer loop
vertex -72.7 -59 134.4
vertex -46.9 -59 167.3
vertex -75 -58.8 143.1
endloop
endfacet
facet normal -0.083 0.995 0.058
outer loop
vertex -66 58.8 143.3
vertex -73.5 58.7 134.2
vertex -16.8 58.7 216
endloop
endfacet
facet normal 0.776 0 -0.631
outer loop
vertex -53.4 57.2 155.5
vertex -51.6 -57.6 157.8
vertex -56.8 -58 151.4
endloop
endfacet
facet normal -0.53 -0.507 -0.68
outer loop
vertex -105 -46 143.5
vertex -101 -55 147.1
vertex -129 -53.5 167.8
endloop
endfacet
facet normal 0.011 -1 0.026
outer loop
vertex -72.7 -59 134.4
vertex -75 -58.8 143.1
vertex -93.6 -58.8 151.1
endloop
endfacet
facet normal -0.621 0 -0.784
outer loop
vertex -126 43 160
vertex -118.8 45.1 154.3
vertex -119.3 -44.3 154.7
endloop
endfacet
facet normal -0.009 1 0.008
outer loop
vertex -66 58.8 143.3
vertex -16.8 58.7 216
vertex -53.5 58.8 158.5
endloop
endfacet
facet normal -0.177 0.96 -0.218
outer loop
vertex -96.3 58.3 151
vertex -148.8 58.7 195.5
vertex -73.5 58.7 134.2
endloop
endfacet
facet normal -0.63 -0.001 -0.777
outer loop
vertex -126 43 160
vertex -119.3 -44.3 154.7
vertex -128.8 -45.5 162.4
endloop
endfacet
facet normal 0.512 -0.776 -0.368
outer loop
vertex -51.6 -57.6 157.8
vertex -46.9 -59 167.3
vertex -56.8 -58 151.4
endloop
endfacet
facet normal 0.49 0.776 -0.397
outer loop
vertex -53.5 58.8 158.5
vertex -47.4 57.3 163.1
vertex -53.4 57.2 155.5
endloop
endfacet
facet normal -0.513 0.548 -0.661
outer loop
vertex -105.3 46.6 143.5
vertex -136.3 51.2 171.4
vertex -101.8 54.1 147
endloop
endfacet
facet normal -0.618 0.283 -0.733
outer loop
vertex -118.8 45.1 154.3
vertex -136.3 51.2 171.4
vertex -105.3 46.6 143.5
endloop
endfacet
facet normal 0.785 0 -0.62
outer loop
vertex -47.4 57.3 163.1
vertex -51.6 -57.6 157.8
vertex -53.4 57.2 155.5
endloop
endfacet
facet normal -0.621 -0.087 -0.779
outer loop
vertex -119.3 -44.3 154.7
vertex -105 -46 143.5
vertex -128.8 -45.5 162.4
endloop
endfacet
facet normal 0.786 0 -0.619
outer loop
vertex -51.6 -57.6 157.8
vertex -47.4 57.3 163.1
vertex -45.3 -57.6 165.8
endloop
endfacet
facet normal -0.56 -0.454 -0.693
outer loop
vertex -129 -53.5 167.8
vertex -128.8 -45.5 162.4
vertex -105 -46 143.5
endloop
endfacet
facet normal 0.424 -0.842 -0.334
outer loop
vertex -51.6 -57.6 157.8
vertex -45.3 -57.6 165.8
vertex -46.9 -59 167.3
endloop
endfacet
facet normal -0.625 0.023 -0.781
outer loop
vertex -118.8 45.1 154.3
vertex -126 43 160
vertex -135.1 43.6 167.3
endloop
endfacet
facet normal -0.626 -0.001 -0.78
outer loop
vertex -135.1 43.6 167.3
vertex -126 43 160
vertex -128.8 -45.5 162.4
endloop
endfacet
facet normal 0.54 0.681 -0.494
outer loop
vertex -47.4 57.3 163.1
vertex -53.5 58.8 158.5
vertex -43 57.8 168.6
endloop
endfacet
facet normal -0.333 0.841 -0.426
outer loop
vertex -96.3 58.3 151
vertex -101.8 54.1 147
vertex -150.6 56 188.9
endloop
endfacet
facet normal -0.455 0.691 -0.562
outer loop
vertex -101.8 54.1 147
vertex -136.3 51.2 171.4
vertex -150.6 56 188.9
endloop
endfacet
facet normal -0.621 -0.001 -0.784
outer loop
vertex -136.5 -44.4 168.5
vertex -135.1 43.6 167.3
vertex -128.8 -45.5 162.4
endloop
endfacet
facet normal -0.612 0.299 -0.733
outer loop
vertex -118.8 45.1 154.3
vertex -135.1 43.6 167.3
vertex -136.3 51.2 171.4
endloop
endfacet
facet normal 0.781 0 -0.625
outer loop
vertex -47.4 57.3 163.1
vertex -43 57.8 168.6
vertex -45.3 -57.6 165.8
endloop
endfacet
facet normal -0.599 0.305 -0.74
outer loop
vertex -135.1 43.6 167.3
vertex -143.9 43.3 174.3
vertex -136.3 51.2 171.4
endloop
endfacet
facet normal -0.623 -0.001 -0.783
outer loop
vertex -143.9 43.3 174.3
vertex -135.1 43.6 167.3
vertex -136.5 -44.4 168.5
endloop
endfacet
facet normal 0.785 -0.001 -0.619
outer loop
vertex -43 57.8 168.6
vertex -39.7 -52.2 172.9
vertex -45.3 -57.6 165.8
endloop
endfacet
facet normal -0.596 -0.439 -0.673
outer loop
vertex -128.8 -45.5 162.4
vertex -129 -53.5 167.8
vertex -136.5 -44.4 168.5
endloop
endfacet
facet normal 0.371 0.88 -0.298
outer loop
vertex -43 57.8 168.6
vertex -53.5 58.8 158.5
vertex -36.2 58.8 180
endloop
endfacet
facet normal 0.547 0.74 -0.391
outer loop
vertex -36.2 58.8 180
vertex -35.6 57.3 178
vertex -43 57.8 168.6
endloop
endfacet
facet normal 0.786 -0.001 -0.619
outer loop
vertex -35.6 57.3 178
vertex -39.7 -52.2 172.9
vertex -43 57.8 168.6
endloop
endfacet
facet normal -0.63 -0.002 -0.777
outer loop
vertex -136.5 -44.4 168.5
vertex -145.5 -44.4 175.8
vertex -143.9 43.3 174.3
endloop
endfacet
facet normal 0.779 0.017 -0.627
outer loop
vertex -45.3 -57.6 165.8
vertex -39.7 -52.2 172.9
vertex -36.6 -57.6 176.6
endloop
endfacet
facet normal -0.271 -0.897 -0.35
outer loop
vertex -101 -55 147.1
vertex -93.6 -58.8 151.1
vertex -148.7 -58.8 193.8
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex -93.6 -58.8 151.1
vertex -75 -58.8 143.1
vertex -148.7 -58.8 193.8
endloop
endfacet
facet normal 0.767 0.001 -0.641
outer loop
vertex -36.6 -57.6 176.6
vertex -39.7 -52.2 172.9
vertex -35.6 57.3 178
endloop
endfacet
facet normal 0.42 -0.842 -0.338
outer loop
vertex -45.3 -57.6 165.8
vertex -36.6 -57.6 176.6
vertex -46.9 -59 167.3
endloop
endfacet
facet normal -0.01 1 0.008
outer loop
vertex -53.5 58.8 158.5
vertex -16.8 58.7 216
vertex -36.2 58.8 180
endloop
endfacet
facet normal -0.582 0.381 -0.718
outer loop
vertex -145.5 -44.4 175.8
vertex -136.5 -44.4 168.5
vertex -152.5 -45.3 181
endloop
endfacet
facet normal -0.551 -0.398 -0.734
outer loop
vertex -129 -53.5 167.8
vertex -152.5 -45.3 181
vertex -136.5 -44.4 168.5
endloop
endfacet
facet normal -0.626 -0.002 -0.78
outer loop
vertex -151.5 43.3 180.4
vertex -143.9 43.3 174.3
vertex -145.5 -44.4 175.8
endloop
endfacet
facet normal -0.446 0.701 -0.557
outer loop
vertex -150.6 56 188.9
vertex -136.3 51.2 171.4
vertex -156.6 52.1 188.8
endloop
endfacet
facet normal -0.552 -0.453 -0.7
outer loop
vertex -129 -53.5 167.8
vertex -153.7 -52.8 186.8
vertex -152.5 -45.3 181
endloop
endfacet
facet normal -0.597 0.301 -0.744
outer loop
vertex -136.3 51.2 171.4
vertex -143.9 43.3 174.3
vertex -151.5 43.3 180.4
endloop
endfacet
facet normal -0.596 0.001 -0.803
outer loop
vertex -152.5 -45.3 181
vertex -151.5 43.3 180.4
vertex -145.5 -44.4 175.8
endloop
endfacet
facet normal 0.786 0.001 -0.618
outer loop
vertex -30.7 -57.7 184.1
vertex -36.6 -57.6 176.6
vertex -35.6 57.3 178
endloop
endfacet
facet normal -0.376 -0.81 -0.45
outer loop
vertex -148.7 -58.8 193.8
vertex -129 -53.5 167.8
vertex -101 -55 147.1
endloop
endfacet
facet normal 0.427 -0.835 -0.347
outer loop
vertex -36.6 -57.6 176.6
vertex -30.7 -57.7 184.1
vertex -46.9 -59 167.3
endloop
endfacet
facet normal -0.578 0.425 -0.697
outer loop
vertex -158.4 46.7 187
vertex -156.6 52.1 188.8
vertex -136.3 51.2 171.4
endloop
endfacet
facet normal -0.591 0.273 -0.759
outer loop
vertex -151.5 43.3 180.4
vertex -158.4 46.7 187
vertex -136.3 51.2 171.4
endloop
endfacet
facet normal -0.364 -0.82 -0.443
outer loop
vertex -153.7 -52.8 186.8
vertex -129 -53.5 167.8
vertex -148.7 -58.8 193.8
endloop
endfacet
facet normal 0.409 -0.851 -0.329
outer loop
vertex -30.7 -57.7 184.1
vertex -25 -58.9 194.3
vertex -46.9 -59 167.3
endloop
endfacet
facet normal 0.506 0.756 -0.415
outer loop
vertex -36.2 58.8 180
vertex -29.2 57.3 185.8
vertex -35.6 57.3 178
endloop
endfacet
facet normal 0.773 -0.001 -0.634
outer loop
vertex -35.6 57.3 178
vertex -29.2 57.3 185.8
vertex -30.7 -57.7 184.1
endloop
endfacet
facet normal -0.69 0.003 -0.723
outer loop
vertex -151.5 43.3 180.4
vertex -152.5 -45.3 181
vertex -158.4 46.7 187
endloop
endfacet
facet normal -0.719 -0.001 -0.695
outer loop
vertex -158.4 46.7 187
vertex -152.5 -45.3 181
vertex -158.4 -45.9 187.1
endloop
endfacet
facet normal -0.637 -0.405 -0.656
outer loop
vertex -152.5 -45.3 181
vertex -153.7 -52.8 186.8
vertex -158.4 -45.9 187.1
endloop
endfacet
facet normal -0.034 -0.999 0.031
outer loop
vertex -46.9 -59 167.3
vertex -25 -58.9 194.3
vertex -75 -58.8 143.1
endloop
endfacet
facet normal 0.604 0.535 -0.59
outer loop
vertex -29.2 57.3 185.8
vertex -36.2 58.8 180
vertex -24.3 58.5 191.9
endloop
endfacet
facet normal 0.788 -0.001 -0.616
outer loop
vertex -29.2 57.3 185.8
vertex -26 -52.3 190.1
vertex -30.7 -57.7 184.1
endloop
endfacet
facet normal 0.78 -0.002 -0.626
outer loop
vertex -24.3 58.5 191.9
vertex -26 -52.3 190.1
vertex -29.2 57.3 185.8
endloop
endfacet
facet normal -0.923 0 -0.385
outer loop
vertex -158.4 46.7 187
vertex -158.4 -45.9 187.1
vertex -160.4 -44.5 191.9
endloop
endfacet
facet normal -0.253 0.918 -0.306
outer loop
vertex -96.3 58.3 151
vertex -150.6 56 188.9
vertex -148.8 58.7 195.5
endloop
endfacet
facet normal -0.927 0 -0.374
outer loop
vertex -160.5 44.2 192.2
vertex -158.4 46.7 187
vertex -160.4 -44.5 191.9
endloop
endfacet
facet normal -0.756 -0.497 -0.425
outer loop
vertex -158.4 -45.9 187.1
vertex -153.7 -52.8 186.8
vertex -158.8 -51.2 194
endloop
endfacet
facet normal 0.78 0.016 -0.625
outer loop
vertex -30.7 -57.7 184.1
vertex -26 -52.3 190.1
vertex -21.4 -57.7 195.7
endloop
endfacet
facet normal -0.586 -0.773 -0.244
outer loop
vertex -158.8 -51.2 194
vertex -153.7 -52.8 186.8
vertex -148.7 -58.8 193.8
endloop
endfacet
facet normal -0.533 0.824 -0.192
outer loop
vertex -156.6 52.1 188.8
vertex -148.8 58.7 195.5
vertex -150.6 56 188.9
endloop
endfacet
facet normal -0.91 0.367 -0.191
outer loop
vertex -156.6 52.1 188.8
vertex -158.4 46.7 187
vertex -160.5 44.2 192.2
endloop
endfacet
facet normal 0.411 -0.85 -0.33
outer loop
vertex -30.7 -57.7 184.1
vertex -21.4 -57.7 195.7
vertex -25 -58.9 194.3
endloop
endfacet
facet normal 0.049 0.999 -0.023
outer loop
vertex -36.2 58.8 180
vertex -16.8 58.7 216
vertex -24.3 58.5 191.9
endloop
endfacet
facet normal 0 1 0
outer loop
vertex -73.5 58.7 134.2
vertex -148.8 58.7 195.5
vertex -91.1 58.7 267.3
endloop
endfacet
facet normal 0.772 -0.002 -0.636
outer loop
vertex -24.3 58.5 191.9
vertex -21.4 -57.7 195.7
vertex -26 -52.3 190.1
endloop
endfacet
facet normal -0.599 -0.793 -0.115
outer loop
vertex -158.8 -51.2 194
vertex -148.7 -58.8 193.8
vertex -154.7 -55.2 200.2
endloop
endfacet
facet normal -0.568 0.811 -0.138
outer loop
vertex -155.2 55 200.1
vertex -148.8 58.7 195.5
vertex -156.6 52.1 188.8
endloop
endfacet
facet normal -0.907 0.413 -0.081
outer loop
vertex -160.5 44.2 192.2
vertex -160.6 45.8 201.5
vertex -156.6 52.1 188.8
endloop
endfacet
facet normal 0.779 -0.001 -0.628
outer loop
vertex -18.9 57.4 198.6
vertex -21.4 -57.7 195.7
vertex -24.3 58.5 191.9
endloop
endfacet
facet normal -0.907 -0.307 -0.288
outer loop
vertex -158.4 -45.9 187.1
vertex -158.8 -51.2 194
vertex -160.4 -44.5 191.9
endloop
endfacet
facet normal -0.01 -1 0.008
outer loop
vertex -75 -58.8 143.1
vertex -25 -58.9 194.3
vertex -3.8 -58.8 234
endloop
endfacet
facet normal -0.544 0.835 -0.086
outer loop
vertex -155.2 55 200.1
vertex -150.5 57.9 198.5
vertex -148.8 58.7 195.5
endloop
endfacet
facet normal -1 -0.001 -0.011
outer loop
vertex -160.6 45.8 201.5
vertex -160.5 44.2 192.2
vertex -160.4 -44.5 191.9
endloop
endfacet
facet normal -0.486 -0.873 0.035
outer loop
vertex -154.7 -55.2 200.2
vertex -148.7 -58.8 193.8
vertex -149.4 -58.2 199
endloop
endfacet
facet normal -0.864 0.504 -0.022
outer loop
vertex -160.6 45.8 201.5
vertex -155.2 55 200.1
vertex -156.6 52.1 188.8
endloop
endfacet
facet normal -1 0 -0.024
outer loop
vertex -160.6 45.8 201.5
vertex -160.4 -44.5 191.9
vertex -160.6 -43.9 200.1
endloop
endfacet
facet normal 0.664 0.608 -0.435
outer loop
vertex -24.3 58.5 191.9
vertex -13.1 58.8 209.4
vertex -18.9 57.4 198.6
endloop
endfacet
facet normal -0.972 -0.234 -0.007
outer loop
vertex -160.6 -43.9 200.1
vertex -160.4 -44.5 191.9
vertex -158.8 -51.2 194
endloop
endfacet
facet normal 0.79 -0.002 -0.613
outer loop
vertex -18.9 57.4 198.6
vertex -11.3 -57.4 208.7
vertex -21.4 -57.7 195.7
endloop
endfacet
facet normal -0.946 -0.311 0.092
outer loop
vertex -158.8 -51.2 194
vertex -159.3 -46.7 204
vertex -160.6 -43.9 200.1
endloop
endfacet
facet normal -0.822 -0.534 0.199
outer loop
vertex -154.7 -55.2 200.2
vertex -159.3 -46.7 204
vertex -158.8 -51.2 194
endloop
endfacet
facet normal -0.764 0.509 0.398
outer loop
vertex -160.6 45.8 201.5
vertex -154.9 49.9 207.2
vertex -155.2 55 200.1
endloop
endfacet
facet normal 0.801 0 -0.598
outer loop
vertex -18.9 57.4 198.6
vertex -12.7 57.3 206.9
vertex -11.3 -57.4 208.7
endloop
endfacet
facet normal -0.95 -0.005 0.313
outer loop
vertex -160.6 45.8 201.5
vertex -160.6 -43.9 200.1
vertex -159.3 -46.7 204
endloop
endfacet
facet normal -0.027 1 0
outer loop
vertex -24.3 58.5 191.9
vertex -16.8 58.7 216
vertex -13.1 58.8 209.4
endloop
endfacet
facet normal -0.41 -0.853 0.322
outer loop
vertex -143.3 -55.1 215
vertex -154.7 -55.2 200.2
vertex -149.4 -58.2 199
endloop
endfacet
facet normal 0.403 -0.867 -0.293
outer loop
vertex -21.4 -57.7 195.7
vertex -11.3 -57.4 208.7
vertex -25 -58.9 194.3
endloop
endfacet
facet normal 0.717 -0.227 -0.659
outer loop
vertex -25 -58.9 194.3
vertex -11.3 -57.4 208.7
vertex -6.6 -58.8 214.3
endloop
endfacet
facet normal 0.518 0.768 -0.378
outer loop
vertex -18.9 57.4 198.6
vertex -13.1 58.8 209.4
vertex -12.7 57.3 206.9
endloop
endfacet
facet normal -0.191 0.97 0.151
outer loop
vertex -148.8 58.7 195.5
vertex -150.5 57.9 198.5
vertex -127.9 58.7 222
endloop
endfacet
facet normal -0.766 0.23 0.601
outer loop
vertex -154.9 49.9 207.2
vertex -160.6 45.8 201.5
vertex -155.6 42.6 209.1
endloop
endfacet
facet normal -0.835 0.003 0.551
outer loop
vertex -160.6 45.8 201.5
vertex -159.3 -46.7 204
vertex -155.6 42.6 209.1
endloop
endfacet
facet normal -0.809 0 0.587
outer loop
vertex -155.6 42.6 209.1
vertex -159.3 -46.7 204
vertex -154.8 -44.9 210.2
endloop
endfacet
facet normal -0.647 -0.574 0.502
outer loop
vertex -159.3 -46.7 204
vertex -154.7 -55.2 200.2
vertex -143.3 -55.1 215
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex -75 -58.8 143.1
vertex -3.8 -58.8 234
vertex -6.2 -58.8 233.3
endloop
endfacet
facet normal 0.006 -1 -0.001
outer loop
vertex -25 -58.9 194.3
vertex -6.6 -58.8 214.3
vertex -3.8 -58.8 234
endloop
endfacet
facet normal 0 1 0
outer loop
vertex -148.8 58.7 195.5
vertex -127.9 58.7 222
vertex -91.1 58.7 267.3
endloop
endfacet
facet normal -0.786 0.225 0.576
outer loop
vertex -150.1 44.4 215.9
vertex -154.9 49.9 207.2
vertex -155.6 42.6 209.1
endloop
endfacet
facet normal -0.715 -0.331 0.615
outer loop
vertex -154.8 -44.9 210.2
vertex -159.3 -46.7 204
vertex -146.6 -50.9 216.5
endloop
endfacet
facet normal -0.632 -0.648 0.424
outer loop
vertex -159.3 -46.7 204
vertex -143.3 -55.1 215
vertex -146.6 -50.9 216.5
endloop
endfacet
facet normal 0.482 0.783 -0.393
outer loop
vertex -13.1 58.8 209.4
vertex -7 57.3 213.9
vertex -12.7 57.3 206.9
endloop
endfacet
facet normal -0.719 -0.355 0.598
outer loop
vertex -154.8 -44.9 210.2
vertex -146.6 -50.9 216.5
vertex -144.9 -44.4 222.4
endloop
endfacet
facet normal 0.775 0 -0.631
outer loop
vertex -12.7 57.3 206.9
vertex -7 57.3 213.9
vertex -11.3 -57.4 208.7
endloop
endfacet
facet normal -0.778 0.001 0.629
outer loop
vertex -155.6 42.6 209.1
vertex -154.8 -44.9 210.2
vertex -150.1 44.4 215.9
endloop
endfacet
facet normal 0.766 0 -0.643
outer loop
vertex -6.6 -58.8 214.3
vertex -11.3 -57.4 208.7
vertex -7 57.3 213.9
endloop
endfacet
facet normal -0.003 1 0.014
outer loop
vertex -13.1 58.8 209.4
vertex -16.8 58.7 216
vertex 3.6 58.6 227.2
endloop
endfacet
facet normal 0 1 0
outer loop
vertex -73.5 58.7 134.2
vertex -91.1 58.7 267.3
vertex -16.8 58.7 216
endloop
endfacet
facet normal -0.413 0.85 0.327
outer loop
vertex -150.5 57.9 198.5
vertex -155.2 55 200.1
vertex -111 58 248.1
endloop
endfacet
facet normal 0.528 0.699 -0.482
outer loop
vertex -7 57.3 213.9
vertex -13.1 58.8 209.4
vertex -1.4 57.9 220.9
endloop
endfacet
facet normal -0.188 0.971 0.148
outer loop
vertex -127.9 58.7 222
vertex -150.5 57.9 198.5
vertex -111 58 248.1
endloop
endfacet
facet normal 0.781 0.001 -0.625
outer loop
vertex -7 57.3 213.9
vertex -1.4 57.9 220.9
vertex -6.6 -58.8 214.3
endloop
endfacet
facet normal 0.798 -0.001 -0.603
outer loop
vertex -1.4 57.9 220.9
vertex -3.5 -57.7 218.4
vertex -6.6 -58.8 214.3
endloop
endfacet
facet normal -0.777 0.001 0.63
outer loop
vertex -150.1 44.4 215.9
vertex -154.8 -44.9 210.2
vertex -144.9 -44.4 222.4
endloop
endfacet
facet normal -0.761 0.269 0.59
outer loop
vertex -150.1 44.4 215.9
vertex -138.2 45.4 230.8
vertex -154.9 49.9 207.2
endloop
endfacet
facet normal -0.131 -0.987 0.096
outer loop
vertex -117.6 -58.8 236.3
vertex -149.4 -58.2 199
vertex -148.7 -58.8 193.8
endloop
endfacet
facet normal -0.773 -0.303 0.557
outer loop
vertex -139.3 -46.2 229.2
vertex -144.9 -44.4 222.4
vertex -146.6 -50.9 216.5
endloop
endfacet
facet normal -0.777 -0.067 0.625
outer loop
vertex -144.9 43.8 222.3
vertex -138.2 45.4 230.8
vertex -150.1 44.4 215.9
endloop
endfacet
facet normal -0.776 0.001 0.631
outer loop
vertex -150.1 44.4 215.9
vertex -144.9 -44.4 222.4
vertex -144.9 43.8 222.3
endloop
endfacet
facet normal 0.788 -0.001 -0.616
outer loop
vertex -1.4 57.9 220.9
vertex 0.8 -58.1 223.9
vertex -3.5 -57.7 218.4
endloop
endfacet
facet normal 0.555 0.655 -0.513
outer loop
vertex -1.4 57.9 220.9
vertex -13.1 58.8 209.4
vertex 3.6 58.6 227.2
endloop
endfacet
facet normal 0.789 0.059 -0.612
outer loop
vertex -3.5 -57.7 218.4
vertex 0.8 -58.1 223.9
vertex -6.6 -58.8 214.3
endloop
endfacet
facet normal -0.702 -0.497 0.509
outer loop
vertex -139.3 -46.2 229.2
vertex -143.3 -55.1 215
vertex -130.7 -52.3 235.1
endloop
endfacet
facet normal -0.551 -0.629 0.549
outer loop
vertex -146.6 -50.9 216.5
vertex -143.3 -55.1 215
vertex -139.3 -46.2 229.2
endloop
endfacet
facet normal 0.783 -0.001 -0.622
outer loop
vertex 0.8 -58.1 223.9
vertex -1.4 57.9 220.9
vertex 3.6 58.6 227.2
endloop
endfacet
facet normal 0.765 0.219 -0.606
outer loop
vertex -6.6 -58.8 214.3
vertex 0.8 -58.1 223.9
vertex 6.6 -59 230.9
endloop
endfacet
facet normal -0.428 0.837 0.341
outer loop
vertex -155.2 55 200.1
vertex -115.9 54.6 250.3
vertex -111 58 248.1
endloop
endfacet
facet normal -0.785 0.001 0.619
outer loop
vertex -144.9 43.8 222.3
vertex -144.9 -44.4 222.4
vertex -138.2 45.4 230.8
endloop
endfacet
facet normal -0.386 -0.867 0.315
outer loop
vertex -143.3 -55.1 215
vertex -149.4 -58.2 199
vertex -117.6 -58.8 236.3
endloop
endfacet
facet normal -0.607 0.633 0.48
outer loop
vertex -155.2 55 200.1
vertex -154.9 49.9 207.2
vertex -115.9 54.6 250.3
endloop
endfacet
facet normal -0.73 0.354 0.584
outer loop
vertex -154.9 49.9 207.2
vertex -138.2 45.4 230.8
vertex -125.2 49.6 244.5
endloop
endfacet
facet normal -0.772 -0.002 0.635
outer loop
vertex -138.2 45.4 230.8
vertex -144.9 -44.4 222.4
vertex -139.3 -46.2 229.2
endloop
endfacet
facet normal 0.77 0 -0.638
outer loop
vertex 3.6 58.6 227.2
vertex 6.6 -59 230.9
vertex 0.8 -58.1 223.9
endloop
endfacet
facet normal -0.632 0.586 0.508
outer loop
vertex -125.2 49.6 244.5
vertex -115.9 54.6 250.3
vertex -154.9 49.9 207.2
endloop
endfacet
facet normal -0.018 -1 0.003
outer loop
vertex -6.6 -58.8 214.3
vertex 6.6 -59 230.9
vertex -3.8 -58.8 234
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex -148.7 -58.8 193.8
vertex -75 -58.8 143.1
vertex -6.2 -58.8 233.3
endloop
endfacet
facet normal 0.784 0 -0.62
outer loop
vertex 3.6 58.6 227.2
vertex 7 58.8 231.5
vertex 6.6 -59 230.9
endloop
endfacet
facet normal 0.973 -0.002 -0.232
outer loop
vertex 7.2 -57.9 233.4
vertex 6.6 -59 230.9
vertex 7 58.8 231.5
endloop
endfacet
facet normal -0.793 -0.001 0.61
outer loop
vertex -139.3 -46.2 229.2
vertex -133.3 -45 237
vertex -138.2 45.4 230.8
endloop
endfacet
facet normal 1 0.002 0.001
outer loop
vertex 7 57.5 233.6
vertex 7.2 -57.9 233.4
vertex 7 58.8 231.5
endloop
endfacet
facet normal 0.598 0 0.802
outer loop
vertex 7.2 -57.9 233.4
vertex 7 57.5 233.6
vertex 1.5 57.7 237.7
endloop
endfacet
facet normal 0.607 0 0.794
outer loop
vertex 2.1 -57.9 237.3
vertex 7.2 -57.9 233.4
vertex 1.5 57.7 237.7
endloop
endfacet
facet normal -0.695 -0.403 0.596
outer loop
vertex -139.3 -46.2 229.2
vertex -130.7 -52.3 235.1
vertex -133.3 -45 237
endloop
endfacet
facet normal 0.257 -0.906 0.337
outer loop
vertex 7.2 -57.9 233.4
vertex 2.1 -57.9 237.3
vertex 6.6 -59 230.9
endloop
endfacet
facet normal -0.739 0.262 0.621
outer loop
vertex -138.2 45.4 230.8
vertex -129.6 44.3 241.5
vertex -125.2 49.6 244.5
endloop
endfacet
facet normal -0.779 0.001 0.627
outer loop
vertex -138.2 45.4 230.8
vertex -133.3 -45 237
vertex -129.6 44.3 241.5
endloop
endfacet
facet normal 0.39 0.783 0.485
outer loop
vertex 1.5 57.7 237.7
vertex 7 57.5 233.6
vertex 7 58.8 231.5
endloop
endfacet
facet normal -0.159 0.979 0.129
outer loop
vertex -127.9 58.7 222
vertex -111 58 248.1
vertex -91.1 58.7 267.3
endloop
endfacet
facet normal 0.611 0 0.792
outer loop
vertex 1.5 57.7 237.7
vertex -2.7 -57.6 241
vertex 2.1 -57.9 237.3
endloop
endfacet
facet normal 0.146 -0.953 0.266
outer loop
vertex 2.1 -57.9 237.3
vertex -2.7 -57.6 241
vertex 6.6 -59 230.9
endloop
endfacet
facet normal 0.372 0.8 0.472
outer loop
vertex -7.8 57.6 245.2
vertex 1.5 57.7 237.7
vertex 7 58.8 231.5
endloop
endfacet
facet normal 0.628 -0.001 0.778
outer loop
vertex 1.5 57.7 237.7
vertex -7.8 57.6 245.2
vertex -2.7 -57.6 241
endloop
endfacet
facet normal -0.782 0.001 0.624
outer loop
vertex -129.6 44.3 241.5
vertex -133.3 -45 237
vertex -125.4 -44 246.9
endloop
endfacet
facet normal -0.773 -0.099 0.627
outer loop
vertex -121.4 -46.1 251.5
vertex -125.4 -44 246.9
vertex -133.3 -45 237
endloop
endfacet
facet normal -0.722 -0.403 0.562
outer loop
vertex -133.3 -45 237
vertex -130.7 -52.3 235.1
vertex -121.4 -46.1 251.5
endloop
endfacet
facet normal -0.573 -0.682 0.454
outer loop
vertex -143.3 -55.1 215
vertex -97.8 -54.5 273.3
vertex -130.7 -52.3 235.1
endloop
endfacet
facet normal 0.463 -0.715 0.525
outer loop
vertex -2.7 -57.6 241
vertex -10.2 -57.9 247.2
vertex 6.6 -59 230.9
endloop
endfacet
facet normal -0.031 -0.999 -0.038
outer loop
vertex -3.8 -58.8 234
vertex 6.6 -59 230.9
vertex -36 -59 265.1
endloop
endfacet
facet normal 0.549 0.537 0.641
outer loop
vertex 7 58.8 231.5
vertex -15.4 58.1 251.3
vertex -7.8 57.6 245.2
endloop
endfacet
facet normal 0.637 0 0.771
outer loop
vertex -10.2 -57.9 247.2
vertex -2.7 -57.6 241
vertex -7.8 57.6 245.2
endloop
endfacet
facet normal -0.378 -0.875 0.304
outer loop
vertex -117.6 -58.8 236.3
vertex -97.8 -54.5 273.3
vertex -143.3 -55.1 215
endloop
endfacet
facet normal -0.78 0.001 0.626
outer loop
vertex -125.4 -44 246.9
vertex -121.9 45.3 251.1
vertex -129.6 44.3 241.5
endloop
endfacet
facet normal -0.704 -0.434 0.563
outer loop
vertex -121.4 -46.1 251.5
vertex -130.7 -52.3 235.1
vertex -113.1 -52.3 257.1
endloop
endfacet
facet normal -0.601 -0.639 0.481
outer loop
vertex -130.7 -52.3 235.1
vertex -97.8 -54.5 273.3
vertex -113.1 -52.3 257.1
endloop
endfacet
facet normal 0.281 -0.894 0.35
outer loop
vertex -36 -59 265.1
vertex 6.6 -59 230.9
vertex -10.2 -57.9 247.2
endloop
endfacet
facet normal -0.759 0.303 0.577
outer loop
vertex -129.6 44.3 241.5
vertex -121.9 45.3 251.1
vertex -125.2 49.6 244.5
endloop
endfacet
facet normal 0.626 0 0.78
outer loop
vertex -15.4 58.1 251.3
vertex -10.2 -57.9 247.2
vertex -7.8 57.6 245.2
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex -117.6 -58.8 236.3
vertex -148.7 -58.8 193.8
vertex -88.6 -58.8 272.7
endloop
endfacet
facet normal -0.755 -0.001 0.656
outer loop
vertex -121.9 45.3 251.1
vertex -125.4 -44 246.9
vertex -121.4 -46.1 251.5
endloop
endfacet
facet normal 0.626 0.001 0.78
outer loop
vertex -16.3 -57.4 252.1
vertex -10.2 -57.9 247.2
vertex -15.4 58.1 251.3
endloop
endfacet
facet normal 0.624 -0.035 0.781
outer loop
vertex -16.3 -57.4 252.1
vertex -22.2 -57.8 256.8
vertex -10.2 -57.9 247.2
endloop
endfacet
facet normal 0.321 -0.854 0.41
outer loop
vertex -10.2 -57.9 247.2
vertex -22.2 -57.8 256.8
vertex -36 -59 265.1
endloop
endfacet
facet normal 0.003 1 0.004
outer loop
vertex -16.8 58.7 216
vertex -73.9 58.6 292.5
vertex 3.6 58.6 227.2
endloop
endfacet
facet normal 0.002 1 0.003
outer loop
vertex -91.1 58.7 267.3
vertex -73.9 58.6 292.5
vertex -16.8 58.7 216
endloop
endfacet
facet normal 0.28 0.895 0.348
outer loop
vertex 7 58.8 231.5
vertex -30.9 58.2 263.5
vertex -15.4 58.1 251.3
endloop
endfacet
facet normal 0.618 0.001 0.786
outer loop
vertex -15.4 58.1 251.3
vertex -30.9 58.2 263.5
vertex -20.1 57.7 255
endloop
endfacet
facet normal 0.619 0.001 0.786
outer loop
vertex -20.1 57.7 255
vertex -16.3 -57.4 252.1
vertex -15.4 58.1 251.3
endloop
endfacet
facet normal 0.623 0.001 0.782
outer loop
vertex -22.2 -57.8 256.8
vertex -16.3 -57.4 252.1
vertex -20.1 57.7 255
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex -88.6 -58.8 272.7
vertex -6.2 -58.8 233.3
vertex -3.8 -58.8 234
endloop
endfacet
facet normal -0.795 -0.002 0.607
outer loop
vertex -113.5 43.7 262.1
vertex -121.9 45.3 251.1
vertex -121.4 -46.1 251.5
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex -6.2 -58.8 233.3
vertex -88.6 -58.8 272.7
vertex -148.7 -58.8 193.8
endloop
endfacet
facet normal -0.386 -0.869 0.308
outer loop
vertex -88.6 -58.8 272.7
vertex -97.8 -54.5 273.3
vertex -117.6 -58.8 236.3
endloop
endfacet
facet normal -0.696 -0.383 0.607
outer loop
vertex -121.4 -46.1 251.5
vertex -113.1 -52.3 257.1
vertex -115 -44.1 260.1
endloop
endfacet
facet normal 0.606 0.248 0.756
outer loop
vertex -30.9 58.2 263.5
vertex -26.5 57.5 260.2
vertex -20.1 57.7 255
endloop
endfacet
facet normal -0.711 0.371 0.597
outer loop
vertex -125.2 49.6 244.5
vertex -121.9 45.3 251.1
vertex -113.5 43.7 262.1
endloop
endfacet
facet normal 0.631 0.001 0.776
outer loop
vertex -26.5 57.5 260.2
vertex -22.2 -57.8 256.8
vertex -20.1 57.7 255
endloop
endfacet
facet normal -0.802 0 0.597
outer loop
vertex -113.5 43.7 262.1
vertex -121.4 -46.1 251.5
vertex -115 -44.1 260.1
endloop
endfacet
facet normal 0.63 0.001 0.776
outer loop
vertex -26.5 57.5 260.2
vertex -30.7 -57.7 263.7
vertex -22.2 -57.8 256.8
endloop
endfacet
facet normal 0.317 -0.859 0.403
outer loop
vertex -22.2 -57.8 256.8
vertex -30.7 -57.7 263.7
vertex -36 -59 265.1
endloop
endfacet
facet normal -0.765 0.253 0.593
outer loop
vertex -106.6 45.1 270.4
vertex -125.2 49.6 244.5
vertex -113.5 43.7 262.1
endloop
endfacet
facet normal 0.6 0.002 0.8
outer loop
vertex -30.9 58.2 263.5
vertex -30.7 -57.7 263.7
vertex -26.5 57.5 260.2
endloop
endfacet
facet normal -0.784 -0.001 0.621
outer loop
vertex -115 -44.1 260.1
vertex -107.8 -43 269.2
vertex -113.5 43.7 262.1
endloop
endfacet
facet normal -0.63 0.597 0.496
outer loop
vertex -79.2 53.3 298.5
vertex -115.9 54.6 250.3
vertex -125.2 49.6 244.5
endloop
endfacet
facet normal -0.735 -0.377 0.564
outer loop
vertex -113.1 -52.3 257.1
vertex -99.6 -45.4 279.3
vertex -115 -44.1 260.1
endloop
endfacet
facet normal -0.713 0.393 0.58
outer loop
vertex -106.6 45.1 270.4
vertex -79.2 53.3 298.5
vertex -125.2 49.6 244.5
endloop
endfacet
facet normal 0.317 -0.86 0.4
outer loop
vertex -30.7 -57.7 263.7
vertex -38.4 -57.7 269.8
vertex -36 -59 265.1
endloop
endfacet
facet normal -0.024 0.999 -0.027
outer loop
vertex 3.6 58.6 227.2
vertex -49.5 58.7 278.4
vertex 7 58.8 231.5
endloop
endfacet
facet normal 0.634 0.002 0.773
outer loop
vertex -30.7 -57.7 263.7
vertex -30.9 58.2 263.5
vertex -37 57.7 268.5
endloop
endfacet
facet normal 0.158 0.966 0.205
outer loop
vertex 7 58.8 231.5
vertex -42.5 58.1 272.9
vertex -30.9 58.2 263.5
endloop
endfacet
facet normal 0.626 0.098 0.774
outer loop
vertex -30.9 58.2 263.5
vertex -42.5 58.1 272.9
vertex -37 57.7 268.5
endloop
endfacet
facet normal -0.769 0.002 0.639
outer loop
vertex -106.6 45.1 270.4
vertex -113.5 43.7 262.1
vertex -107.8 -43 269.2
endloop
endfacet
facet normal 0.621 0.001 0.784
outer loop
vertex -37 57.7 268.5
vertex -38.4 -57.7 269.8
vertex -30.7 -57.7 263.7
endloop
endfacet
facet normal 0.595 0.364 0.717
outer loop
vertex -49.5 58.7 278.4
vertex -42.5 58.1 272.9
vertex 7 58.8 231.5
endloop
endfacet
facet normal -0.663 -0.499 0.558
outer loop
vertex -113.1 -52.3 257.1
vertex -97.8 -54.5 273.3
vertex -99.6 -45.4 279.3
endloop
endfacet
facet normal -0.781 -0.045 0.623
outer loop
vertex -99.6 -45.4 279.3
vertex -107.8 -43 269.2
vertex -115 -44.1 260.1
endloop
endfacet
facet normal 0.327 -0.855 0.403
outer loop
vertex -38.4 -57.7 269.8
vertex -43.6 -57.8 273.8
vertex -36 -59 265.1
endloop
endfacet
facet normal 0.625 0.001 0.781
outer loop
vertex -42.5 58.1 272.9
vertex -38.4 -57.7 269.8
vertex -37 57.7 268.5
endloop
endfacet
facet normal 0.61 0 0.793
outer loop
vertex -42.5 58.1 272.9
vertex -43.6 -57.8 273.8
vertex -38.4 -57.7 269.8
endloop
endfacet
facet normal -0.426 0.837 0.345
outer loop
vertex -111 58 248.1
vertex -115.9 54.6 250.3
vertex -73.9 58.6 292.5
endloop
endfacet
facet normal -0.795 0.003 0.607
outer loop
vertex -107.8 -43 269.2
vertex -101.8 42.9 276.7
vertex -106.6 45.1 270.4
endloop
endfacet
facet normal 0.337 -0.847 0.411
outer loop
vertex -43.6 -57.8 273.8
vertex -49.7 -57.8 278.8
vertex -36 -59 265.1
endloop
endfacet
facet normal -0.013 1 -0.015
outer loop
vertex -73.9 58.6 292.5
vertex -49.5 58.7 278.4
vertex 3.6 58.6 227.2
endloop
endfacet
facet normal 0.618 0 0.786
outer loop
vertex -43.6 -57.8 273.8
vertex -42.5 58.1 272.9
vertex -49.5 58.7 278.4
endloop
endfacet
facet normal -0.776 -0.001 0.63
outer loop
vertex -101.8 42.9 276.7
vertex -107.8 -43 269.2
vertex -99.6 -45.4 279.3
endloop
endfacet
facet normal -0.113 0.99 0.081
outer loop
vertex -91.1 58.7 267.3
vertex -111 58 248.1
vertex -73.9 58.6 292.5
endloop
endfacet
facet normal 0.634 0.002 0.773
outer loop
vertex -49.5 58.7 278.4
vertex -49.7 -57.8 278.8
vertex -43.6 -57.8 273.8
endloop
endfacet
facet normal -0.701 0.453 0.551
outer loop
vertex -106.6 45.1 270.4
vertex -96.3 45.1 283.5
vertex -79.2 53.3 298.5
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex -88.6 -58.8 272.7
vertex -3.8 -58.8 234
vertex -71.6 -58.8 294.4
endloop
endfacet
facet normal -0.785 0.055 0.617
outer loop
vertex -101.8 42.9 276.7
vertex -96.3 45.1 283.5
vertex -106.6 45.1 270.4
endloop
endfacet
facet normal 0.334 -0.849 0.409
outer loop
vertex -49.7 -57.8 278.8
vertex -54.6 -57.9 282.6
vertex -36 -59 265.1
endloop
endfacet
facet normal -0.432 0.83 0.352
outer loop
vertex -79.2 53.3 298.5
vertex -73.9 58.6 292.5
vertex -115.9 54.6 250.3
endloop
endfacet
facet normal -0.777 -0.001 0.629
outer loop
vertex -99.6 -45.4 279.3
vertex -96.3 45.1 283.5
vertex -101.8 42.9 276.7
endloop
endfacet
facet normal -0.073 -0.994 -0.082
outer loop
vertex -71.6 -58.8 294.4
vertex -3.8 -58.8 234
vertex -36 -59 265.1
endloop
endfacet
facet normal 0.613 0.002 0.79
outer loop
vertex -54.6 -57.9 282.6
vertex -49.7 -57.8 278.8
vertex -49.5 58.7 278.4
endloop
endfacet
facet normal -0.722 -0.3 0.624
outer loop
vertex -99.6 -45.4 279.3
vertex -90.4 -50.5 287.5
vertex -93.1 -44 287.5
endloop
endfacet
facet normal -0.717 -0.477 0.508
outer loop
vertex -90.4 -50.5 287.5
vertex -99.6 -45.4 279.3
vertex -97.8 -54.5 273.3
endloop
endfacet
facet normal 0.629 0 0.777
outer loop
vertex -49.5 58.7 278.4
vertex -59.5 57.6 286.5
vertex -54.6 -57.9 282.6
endloop
endfacet
facet normal 0.328 -0.854 0.403
outer loop
vertex -54.6 -57.9 282.6
vertex -61.1 -57.9 287.9
vertex -36 -59 265.1
endloop
endfacet
facet normal -0.784 0 0.621
outer loop
vertex -96.3 45.1 283.5
vertex -99.6 -45.4 279.3
vertex -93.1 -44 287.5
endloop
endfacet
facet normal 0.623 0.074 0.779
outer loop
vertex -49.5 58.7 278.4
vertex -66.7 58.2 292.2
vertex -59.5 57.6 286.5
endloop
endfacet
facet normal 0.632 0.001 0.775
outer loop
vertex -61.1 -57.9 287.9
vertex -54.6 -57.9 282.6
vertex -59.5 57.6 286.5
endloop
endfacet
facet normal 0.06 0.992 0.11
outer loop
vertex -73.9 58.6 292.5
vertex -66.7 58.2 292.2
vertex -49.5 58.7 278.4
endloop
endfacet
facet normal -0.781 0 0.625
outer loop
vertex -96.3 45.1 283.5
vertex -93.1 -44 287.5
vertex -91.5 43.5 289.5
endloop
endfacet
facet normal -0.761 -0.316 0.566
outer loop
vertex -86.3 -45.5 295.8
vertex -93.1 -44 287.5
vertex -90.4 -50.5 287.5
endloop
endfacet
facet normal -0.63 -0.597 0.497
outer loop
vertex -90.4 -50.5 287.5
vertex -97.8 -54.5 273.3
vertex -77.8 -53.9 299.4
endloop
endfacet
facet normal -0.387 -0.871 0.303
outer loop
vertex -97.8 -54.5 273.3
vertex -88.6 -58.8 272.7
vertex -71.6 -58.8 294.4
endloop
endfacet
facet normal 0.314 -0.866 0.388
outer loop
vertex -71.6 -58.8 294.4
vertex -36 -59 265.1
vertex -61.1 -57.9 287.9
endloop
endfacet
facet normal -0.406 -0.852 0.331
outer loop
vertex -97.8 -54.5 273.3
vertex -71.6 -58.8 294.4
vertex -77.8 -53.9 299.4
endloop
endfacet
facet normal 0.621 0.001 0.784
outer loop
vertex -66.7 58.2 292.2
vertex -61.1 -57.9 287.9
vertex -59.5 57.6 286.5
endloop
endfacet
facet normal -0.774 0 0.634
outer loop
vertex -91.5 43.5 289.5
vertex -93.1 -44 287.5
vertex -86.3 -45.5 295.8
endloop
endfacet
facet normal 0.623 0.001 0.782
outer loop
vertex -66.7 58.2 292.2
vertex -67.5 -57.8 293
vertex -61.1 -57.9 287.9
endloop
endfacet
facet normal -0.773 0 0.635
outer loop
vertex -86.9 44.9 295.1
vertex -91.5 43.5 289.5
vertex -86.3 -45.5 295.8
endloop
endfacet
facet normal 0.356 -0.812 0.463
outer loop
vertex -61.1 -57.9 287.9
vertex -67.5 -57.8 293
vertex -71.6 -58.8 294.4
endloop
endfacet
facet normal -0.704 0.412 0.578
outer loop
vertex -86.9 44.9 295.1
vertex -79.2 53.3 298.5
vertex -96.3 45.1 283.5
endloop
endfacet
facet normal -0.776 0.032 0.63
outer loop
vertex -91.5 43.5 289.5
vertex -86.9 44.9 295.1
vertex -96.3 45.1 283.5
endloop
endfacet
facet normal -0.678 -0.431 0.595
outer loop
vertex -86.3 -45.5 295.8
vertex -90.4 -50.5 287.5
vertex -77.8 -53.9 299.4
endloop
endfacet
facet normal 0.069 0.844 0.532
outer loop
vertex -73.9 58.6 292.5
vertex -75.5 54.7 298.9
vertex -66.7 58.2 292.2
endloop
endfacet
facet normal 0.606 0.001 0.796
outer loop
vertex -75.9 -51.7 299.3
vertex -66.7 58.2 292.2
vertex -75.5 54.7 298.9
endloop
endfacet
facet normal 0.601 0.001 0.8
outer loop
vertex -66.7 58.2 292.2
vertex -75.9 -51.7 299.3
vertex -67.5 -57.8 293
endloop
endfacet
facet normal -0.361 0.834 0.418
outer loop
vertex -79.2 53.3 298.5
vertex -75.5 54.7 298.9
vertex -73.9 58.6 292.5
endloop
endfacet
facet normal 0.379 -0.359 0.853
outer loop
vertex -75.9 -51.7 299.3
vertex -71.6 -58.8 294.4
vertex -67.5 -57.8 293
endloop
endfacet
facet normal 0.423 -0.327 0.845
outer loop
vertex -71.6 -58.8 294.4
vertex -75.9 -51.7 299.3
vertex -77.8 -53.9 299.4
endloop
endfacet
facet normal -0.748 -0.146 0.647
outer loop
vertex -86.3 -45.5 295.8
vertex -80.1 -47.6 302.5
vertex -82.5 -41.5 301.1
endloop
endfacet
facet normal -0.716 0.436 0.544
outer loop
vertex -86.9 44.9 295.1
vertex -81.9 45 301.6
vertex -79.2 53.3 298.5
endloop
endfacet
facet normal -0.793 0.002 0.61
outer loop
vertex -81.9 45 301.6
vertex -86.9 44.9 295.1
vertex -82.5 -41.5 301.1
endloop
endfacet
facet normal -0.812 -0.001 0.583
outer loop
vertex -86.9 44.9 295.1
vertex -86.3 -45.5 295.8
vertex -82.5 -41.5 301.1
endloop
endfacet
facet normal -0.707 -0.503 0.497
outer loop
vertex -86.3 -45.5 295.8
vertex -77.8 -53.9 299.4
vertex -80.1 -47.6 302.5
endloop
endfacet
facet normal -0.294 0.553 0.779
outer loop
vertex -79.1 48 302.3
vertex -75.5 54.7 298.9
vertex -79.2 53.3 298.5
endloop
endfacet
facet normal -0.633 0.443 0.635
outer loop
vertex -81.9 45 301.6
vertex -79.1 48 302.3
vertex -79.2 53.3 298.5
endloop
endfacet
facet normal 0.686 0 0.727
outer loop
vertex -75.9 -51.7 299.3
vertex -75.5 54.7 298.9
vertex -79.1 48 302.3
endloop
endfacet
facet normal 0.383 -0.291 0.876
outer loop
vertex -77.8 -53.9 299.4
vertex -75.9 -51.7 299.3
vertex -80.1 -47.6 302.5
endloop
endfacet
facet normal -0.507 -0.001 0.862
outer loop
vertex -80.1 -47.6 302.5
vertex -81.9 45 301.6
vertex -82.5 -41.5 301.1
endloop
endfacet
facet normal 0.603 -0.005 0.798
outer loop
vertex -75.9 -51.7 299.3
vertex -79.1 48 302.3
vertex -80.1 -47.6 302.5
endloop
endfacet
facet normal -0.247 0.005 0.969
outer loop
vertex -81.9 45 301.6
vertex -80.1 -47.6 302.5
vertex -79.1 48 302.3
endloop
endfacet
facet normal -0.482 0.037 -0.875
outer loop
vertex -7 -12 244.4
vertex -14 27.3 249.9
vertex -5.3 8 244.3
endloop
endfacet
facet normal 0.786 -0.07 -0.615
outer loop
vertex -0.2 5.5 251.1
vertex -7 -12 244.4
vertex -5.3 8 244.3
endloop
endfacet
facet normal 0.364 0.407 -0.838
outer loop
vertex -10.9 27 251.1
vertex -5.3 8 244.3
vertex -14 27.3 249.9
endloop
endfacet
facet normal 0.798 0.397 -0.453
outer loop
vertex -0.2 5.5 251.1
vertex -5.3 8 244.3
vertex -10.9 27 251.1
endloop
endfacet
facet normal -0.621 -0.001 -0.784
outer loop
vertex -14 27.3 249.9
vertex -7 -12 244.4
vertex -16.2 -29.3 251.7
endloop
endfacet
facet normal 0.795 -0.079 -0.601
outer loop
vertex -2 -12.7 251.1
vertex -7 -12 244.4
vertex -0.2 5.5 251.1
endloop
endfacet
facet normal 0.099 -0.431 -0.897
outer loop
vertex -11.2 -26.9 251.1
vertex -16.2 -29.3 251.7
vertex -7 -12 244.4
endloop
endfacet
facet normal 0.693 -0.449 -0.564
outer loop
vertex -2 -12.7 251.1
vertex -11.2 -26.9 251.1
vertex -7 -12 244.4
endloop
endfacet
facet normal -0.563 -0.004 -0.827
outer loop
vertex -14 27.3 249.9
vertex -16.2 -29.3 251.7
vertex -15.8 -5.4 251.3
endloop
endfacet
facet normal 0.192 0.073 -0.979
outer loop
vertex 43.5 28.7 251.1
vertex 42.8 45.2 252.2
vertex 46.7 39 252.5
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex -10.9 27 251.1
vertex 43.5 28.7 251.1
vertex -0.2 5.5 251.1
endloop
endfacet
facet normal -0.634 0.002 -0.774
outer loop
vertex -15.8 -5.4 251.3
vertex -22.8 22.8 257.1
vertex -14 27.3 249.9
endloop
endfacet
facet normal 0.395 0.002 -0.919
outer loop
vertex 43.8 -28.8 251.1
vertex 43.5 28.7 251.1
vertex 46.7 39 252.5
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex -2 -12.7 251.1
vertex -0.2 5.5 251.1
vertex 43.5 28.7 251.1
endloop
endfacet
facet normal 0.536 -0.005 -0.844
outer loop
vertex 47.8 -38.5 253.7
vertex 43.8 -28.8 251.1
vertex 46.7 39 252.5
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex -11.2 -26.9 251.1
vertex 43.5 28.7 251.1
vertex 43.8 -28.8 251.1
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex -2 -12.7 251.1
vertex 43.5 28.7 251.1
vertex -11.2 -26.9 251.1
endloop
endfacet
facet normal -0.008 -0.227 -0.974
outer loop
vertex -16.2 -29.3 251.7
vertex -11.2 -26.9 251.1
vertex 43.8 -28.8 251.1
endloop
endfacet
facet normal 0.223 -0.166 -0.961
outer loop
vertex 40.5 -48.3 253.7
vertex 43.8 -28.8 251.1
vertex 47.8 -38.5 253.7
endloop
endfacet
facet normal 0.03 -0.949 -0.314
outer loop
vertex -10.9 27 251.1
vertex -14 27.3 249.9
vertex 43.5 28.7 251.1
endloop
endfacet
facet normal 0.372 0.275 -0.887
outer loop
vertex -22.8 22.8 257.1
vertex -15.8 -5.4 251.3
vertex -21.7 8.4 253.1
endloop
endfacet
facet normal -0.408 -0.056 -0.911
outer loop
vertex -21.7 8.4 253.1
vertex -15.8 -5.4 251.3
vertex -25.2 -16.6 256.2
endloop
endfacet
facet normal -0.637 0.024 -0.77
outer loop
vertex 42.8 45.2 252.2
vertex 43.5 28.7 251.1
vertex 35.2 36.1 258.2
endloop
endfacet
facet normal -0.612 -0.01 -0.791
outer loop
vertex 35.2 36.1 258.2
vertex 36.9 50.5 256.7
vertex 42.8 45.2 252.2
endloop
endfacet
facet normal -0.627 -0.003 -0.779
outer loop
vertex -15.8 -5.4 251.3
vertex -16.2 -29.3 251.7
vertex -24.5 -36.3 258.4
endloop
endfacet
facet normal -0.001 -0.691 -0.723
outer loop
vertex -16.2 -29.3 251.7
vertex 43.8 -28.8 251.1
vertex -24.5 -36.3 258.4
endloop
endfacet
facet normal -0.002 0.691 -0.723
outer loop
vertex -14 27.3 249.9
vertex 35.2 36.1 258.2
vertex 43.5 28.7 251.1
endloop
endfacet
facet normal -0.001 0.69 -0.723
outer loop
vertex -24.9 36.5 258.7
vertex 35.2 36.1 258.2
vertex -14 27.3 249.9
endloop
endfacet
facet normal -0.646 -0.004 -0.763
outer loop
vertex -25.2 -16.6 256.2
vertex -31 21.7 260.9
vertex -21.7 8.4 253.1
endloop
endfacet
facet normal 0.178 -0.516 -0.838
outer loop
vertex -25.2 -16.6 256.2
vertex -15.8 -5.4 251.3
vertex -27.1 -24.4 260.6
endloop
endfacet
facet normal 0 -0.698 -0.716
outer loop
vertex 43.8 -28.8 251.1
vertex 34.6 -36.4 258.5
vertex -24.5 -36.3 258.4
endloop
endfacet
facet normal -0.628 0.003 -0.778
outer loop
vertex 34.6 -36.4 258.5
vertex 43.8 -28.8 251.1
vertex 40.5 -48.3 253.7
endloop
endfacet
facet normal 0.683 0.4 -0.611
outer loop
vertex 42.8 45.2 252.2
vertex 54.4 40.5 262.1
vertex 46.7 39 252.5
endloop
endfacet
facet normal -0.631 -0.006 -0.775
outer loop
vertex -22.8 22.8 257.1
vertex -24.9 36.5 258.7
vertex -14 27.3 249.9
endloop
endfacet
facet normal -0.434 0.21 -0.876
outer loop
vertex -31 21.7 260.9
vertex -22.8 22.8 257.1
vertex -21.7 8.4 253.1
endloop
endfacet
facet normal -0.638 0.003 -0.77
outer loop
vertex -24.5 -36.3 258.4
vertex -27.1 -24.4 260.6
vertex -15.8 -5.4 251.3
endloop
endfacet
facet normal 0.66 -0.491 -0.569
outer loop
vertex 63.2 -41.2 273.9
vertex 40.5 -48.3 253.7
vertex 47.8 -38.5 253.7
endloop
endfacet
facet normal 0.78 0.001 -0.626
outer loop
vertex 46.7 39 252.5
vertex 54.4 40.5 262.1
vertex 47.8 -38.5 253.7
endloop
endfacet
facet normal 0.003 0.921 -0.389
outer loop
vertex 24.6 39.6 266.4
vertex 35.2 36.1 258.2
vertex -24.9 36.5 258.7
endloop
endfacet
facet normal -0.627 0.007 -0.779
outer loop
vertex -24.5 -36.3 258.4
vertex -34.1 -39.5 266.1
vertex -27.1 -24.4 260.6
endloop
endfacet
facet normal -0.628 -0.007 -0.778
outer loop
vertex 35.2 36.1 258.2
vertex 20.3 50.6 270.1
vertex 36.9 50.5 256.7
endloop
endfacet
facet normal -0.626 0.001 -0.78
outer loop
vertex -31 21.7 260.9
vertex -25.2 -16.6 256.2
vertex -40.4 -23.5 268.4
endloop
endfacet
facet normal -0.494 -0.333 -0.803
outer loop
vertex -25.2 -16.6 256.2
vertex -27.1 -24.4 260.6
vertex -40.4 -23.5 268.4
endloop
endfacet
facet normal -0.653 -0.018 -0.757
outer loop
vertex 40.5 -48.3 253.7
vertex 33.4 -51.6 259.9
vertex 34.6 -36.4 258.5
endloop
endfacet
facet normal -0.001 -0.929 -0.371
outer loop
vertex 34.6 -36.4 258.5
vertex 21.7 -39.5 266.3
vertex -24.5 -36.3 258.4
endloop
endfacet
facet normal 0.001 -0.924 -0.382
outer loop
vertex 21.7 -39.5 266.3
vertex -34.1 -39.5 266.1
vertex -24.5 -36.3 258.4
endloop
endfacet
facet normal -0.605 0.031 -0.796
outer loop
vertex 20.3 50.6 270.1
vertex 35.2 36.1 258.2
vertex 24.6 39.6 266.4
endloop
endfacet
facet normal -0.625 -0.023 -0.78
outer loop
vertex 18.9 -40.8 271.2
vertex 34.6 -36.4 258.5
vertex 33.4 -51.6 259.9
endloop
endfacet
facet normal -0.009 0.947 -0.321
outer loop
vertex -24.9 36.5 258.7
vertex -37.9 39.8 268.8
vertex 24.6 39.6 266.4
endloop
endfacet
facet normal -0.614 -0.002 -0.789
outer loop
vertex -22.8 22.8 257.1
vertex -37.9 39.8 268.8
vertex -24.9 36.5 258.7
endloop
endfacet
facet normal 0.656 0.565 -0.501
outer loop
vertex 42.8 45.2 252.2
vertex 60.2 46.7 276.7
vertex 54.4 40.5 262.1
endloop
endfacet
facet normal 0.119 -0.974 -0.191
outer loop
vertex 34.6 -36.4 258.5
vertex 18.9 -40.8 271.2
vertex 21.7 -39.5 266.3
endloop
endfacet
facet normal 0.025 0.999 -0.026
outer loop
vertex 54.4 50.7 281.2
vertex 36.9 50.5 256.7
vertex 38.4 50.6 262
endloop
endfacet
facet normal -0.619 -0.009 -0.786
outer loop
vertex -37.9 39.8 268.8
vertex -22.8 22.8 257.1
vertex -41.5 25 271.8
endloop
endfacet
facet normal -0.602 -0.012 -0.798
outer loop
vertex -39.8 -39.5 270.4
vertex -27.1 -24.4 260.6
vertex -34.1 -39.5 266.1
endloop
endfacet
facet normal -0.223 0.953 -0.205
outer loop
vertex -31 21.7 260.9
vertex -47.6 20.7 274.3
vertex -22.8 22.8 257.1
endloop
endfacet
facet normal -0.628 0.002 -0.778
outer loop
vertex -31 21.7 260.9
vertex -40.4 -23.5 268.4
vertex -47.6 20.7 274.3
endloop
endfacet
facet normal 0.802 -0.004 -0.597
outer loop
vertex 47.8 -38.5 253.7
vertex 54.4 40.5 262.1
vertex 63.4 39.7 274.2
endloop
endfacet
facet normal 0.795 0 -0.606
outer loop
vertex 63.2 -41.2 273.9
vertex 47.8 -38.5 253.7
vertex 63.4 39.7 274.2
endloop
endfacet
facet normal -0.221 -0.937 -0.27
outer loop
vertex -40.4 -23.5 268.4
vertex -27.1 -24.4 260.6
vertex -46.2 -24.2 275.6
endloop
endfacet
facet normal -0.618 0.009 -0.786
outer loop
vertex -46.2 -24.2 275.6
vertex -27.1 -24.4 260.6
vertex -39.8 -39.5 270.4
endloop
endfacet
facet normal -0.007 1 -0.017
outer loop
vertex 36.9 50.5 256.7
vertex 20.3 50.6 270.1
vertex 38.4 50.6 262
endloop
endfacet
facet normal 0.449 0.814 -0.369
outer loop
vertex 42.8 45.2 252.2
vertex 36.9 50.5 256.7
vertex 60.2 46.7 276.7
endloop
endfacet
facet normal -0.554 0.346 -0.757
outer loop
vertex -22.8 22.8 257.1
vertex -47.6 20.7 274.3
vertex -41.5 25 271.8
endloop
endfacet
facet normal -0.256 0.944 0.208
outer loop
vertex 38.4 50.6 262
vertex 51.1 50.6 277.6
vertex 54.4 50.7 281.2
endloop
endfacet
facet normal 0.606 -0.655 -0.451
outer loop
vertex 57.8 -49.5 278.7
vertex 40.5 -48.3 253.7
vertex 63.2 -41.2 273.9
endloop
endfacet
facet normal -0.622 -0.016 -0.783
outer loop
vertex 18.9 -40.8 271.2
vertex 33.4 -51.6 259.9
vertex 11.5 -51.4 277.3
endloop
endfacet
facet normal 0.386 0.878 -0.283
outer loop
vertex 54.4 50.7 281.2
vertex 60.2 46.7 276.7
vertex 36.9 50.5 256.7
endloop
endfacet
facet normal 0.71 0.501 -0.495
outer loop
vertex 54.4 40.5 262.1
vertex 60.2 46.7 276.7
vertex 63.4 39.7 274.2
endloop
endfacet
facet normal 0.263 -0.944 -0.201
outer loop
vertex 33.4 -51.6 259.9
vertex 40.5 -48.3 253.7
vertex 51.6 -51.6 283.7
endloop
endfacet
facet normal -0.581 0.814 -0.018
outer loop
vertex -41.5 25 271.8
vertex -47.6 20.7 274.3
vertex -55 15.6 282.7
endloop
endfacet
facet normal 0.186 -0.967 -0.175
outer loop
vertex 40.5 -48.3 253.7
vertex 57.8 -49.5 278.7
vertex 51.6 -51.6 283.7
endloop
endfacet
facet normal -0.638 -0.001 -0.77
outer loop
vertex -37.9 39.8 268.8
vertex -41.5 25 271.8
vertex -47.8 36.8 277
endloop
endfacet
facet normal -0.63 0.005 -0.776
outer loop
vertex -55 15.6 282.7
vertex -47.8 36.8 277
vertex -41.5 25 271.8
endloop
endfacet
facet normal -0.379 -0.818 -0.433
outer loop
vertex 21.7 -39.5 266.3
vertex 18.9 -40.8 271.2
vertex -8.3 -39.6 292.7
endloop
endfacet
facet normal 0.617 0.001 0.787
outer loop
vertex 57.8 -49.5 278.7
vertex 63.4 39.7 274.2
vertex 60.2 46.7 276.7
endloop
endfacet
facet normal 0.668 -0.004 0.744
outer loop
vertex 63.2 -41.2 273.9
vertex 63.4 39.7 274.2
vertex 57.8 -49.5 278.7
endloop
endfacet
facet normal -0.63 0.015 -0.777
outer loop
vertex 20.3 50.6 270.1
vertex 24.6 39.6 266.4
vertex 1.3 39.6 285.3
endloop
endfacet
facet normal -0.606 0.008 -0.796
outer loop
vertex -47.6 20.7 274.3
vertex -40.4 -23.5 268.4
vertex -55.8 -4.9 280.3
endloop
endfacet
facet normal -0.749 -0.22 -0.625
outer loop
vertex -55.8 -4.9 280.3
vertex -40.4 -23.5 268.4
vertex -46.2 -24.2 275.6
endloop
endfacet
facet normal -0.625 0.004 -0.781
outer loop
vertex -39.8 -39.5 270.4
vertex -50.4 -35.5 278.9
vertex -46.2 -24.2 275.6
endloop
endfacet
facet normal -0.013 -1 -0.005
outer loop
vertex 33.4 -51.6 259.9
vertex 20.3 -51.6 292.7
vertex 11.5 -51.4 277.3
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 33.4 -51.6 259.9
vertex 51.6 -51.6 283.7
vertex 20.3 -51.6 292.7
endloop
endfacet
facet normal -0.627 0.007 -0.779
outer loop
vertex 1.3 39.6 285.3
vertex -0.2 50.5 286.6
vertex 20.3 50.6 270.1
endloop
endfacet
facet normal 0.003 1 0.004
outer loop
vertex -37.9 39.8 268.8
vertex -39.8 39.6 317.7
vertex 24.6 39.6 266.4
endloop
endfacet
facet normal -0.613 -0.004 -0.79
outer loop
vertex -55 15.6 282.7
vertex -56 30.7 283.4
vertex -47.8 36.8 277
endloop
endfacet
facet normal -0.812 -0.279 -0.514
outer loop
vertex -56.7 -9.1 284
vertex -55.8 -4.9 280.3
vertex -46.2 -24.2 275.6
endloop
endfacet
facet normal -0.418 -0.782 -0.462
outer loop
vertex 1.5 -50.6 285
vertex 11.5 -51.4 277.3
vertex 11.3 -53.3 280.7
endloop
endfacet
facet normal 0.613 0.001 0.79
outer loop
vertex 57.8 -49.5 278.7
vertex 60.2 46.7 276.7
vertex 54.4 50.7 281.2
endloop
endfacet
facet normal -0.777 0.103 -0.622
outer loop
vertex -47.6 20.7 274.3
vertex -55.8 -4.9 280.3
vertex -55 15.6 282.7
endloop
endfacet
facet normal -0.622 0.003 -0.783
outer loop
vertex -56.7 -9.1 284
vertex -46.2 -24.2 275.6
vertex -50.4 -35.5 278.9
endloop
endfacet
facet normal -0.611 -0.028 -0.791
outer loop
vertex 18.9 -40.8 271.2
vertex 11.5 -51.4 277.3
vertex 1.5 -50.6 285
endloop
endfacet
facet normal 0.627 0.002 0.779
outer loop
vertex 57.8 -49.5 278.7
vertex 54.4 50.7 281.2
vertex 51.6 -51.6 283.7
endloop
endfacet
facet normal -0.983 0.059 -0.173
outer loop
vertex -55 15.6 282.7
vertex -55.8 -4.9 280.3
vertex -56.7 -9.1 284
endloop
endfacet
facet normal -0.62 -0.003 -0.784
outer loop
vertex -8.3 -39.6 292.7
vertex 18.9 -40.8 271.2
vertex 1.5 -50.6 285
endloop
endfacet
facet normal 0.39 -0.813 -0.432
outer loop
vertex 11.5 -51.4 277.3
vertex 18.1 -52.8 285.9
vertex 11.3 -53.3 280.7
endloop
endfacet
facet normal -0.376 0.102 -0.921
outer loop
vertex 5.8 -66.4 281.5
vertex 1.5 -50.6 285
vertex 11.3 -53.3 280.7
endloop
endfacet
facet normal 0.425 -0.232 -0.875
outer loop
vertex 5.8 -66.4 281.5
vertex 11.3 -53.3 280.7
vertex 20 -66.4 288.4
endloop
endfacet
facet normal -0.62 0.003 -0.784
outer loop
vertex -50.4 -35.5 278.9
vertex -59.2 -27 285.9
vertex -56.7 -9.1 284
endloop
endfacet
facet normal 0.609 -0.06 -0.791
outer loop
vertex 20 -66.4 288.4
vertex 11.3 -53.3 280.7
vertex 18.1 -52.8 285.9
endloop
endfacet
facet normal -0.018 1 -0.011
outer loop
vertex 51.1 50.6 277.6
vertex 33.4 50.5 298.1
vertex 54.4 50.7 281.2
endloop
endfacet
facet normal -0.591 -0.002 -0.807
outer loop
vertex -56 30.7 283.4
vertex -55 15.6 282.7
vertex -56.7 -9.1 284
endloop
endfacet
facet normal -0.598 -0.002 -0.802
outer loop
vertex -59.2 -27 285.9
vertex -56 30.7 283.4
vertex -56.7 -9.1 284
endloop
endfacet
facet normal 0.575 0.753 -0.319
outer loop
vertex 18.1 -52.8 285.9
vertex 11.5 -51.4 277.3
vertex 20.3 -51.6 292.7
endloop
endfacet
facet normal 0.627 0.002 0.779
outer loop
vertex 54.4 50.7 281.2
vertex 44.4 -50.7 289.5
vertex 51.6 -51.6 283.7
endloop
endfacet
facet normal 0.605 -0.173 0.777
outer loop
vertex 51.6 -51.6 283.7
vertex 44.4 -50.7 289.5
vertex 35.4 -51.6 296.3
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 24.6 39.6 266.4
vertex -39.8 39.6 317.7
vertex 1.3 39.6 285.3
endloop
endfacet
facet normal 0.629 0.002 0.777
outer loop
vertex 44.4 -50.7 289.5
vertex 54.4 50.7 281.2
vertex 43.9 49.7 289.7
endloop
endfacet
facet normal -0.636 0.002 -0.772
outer loop
vertex -59.2 -27 285.9
vertex -62.7 20.9 288.9
vertex -56 30.7 283.4
endloop
endfacet
facet normal -0.891 -0.147 -0.43
outer loop
vertex 1.5 -50.6 285
vertex 5.8 -66.4 281.5
vertex -0.6 -51.9 289.8
endloop
endfacet
facet normal -0.887 -0.14 -0.44
outer loop
vertex 5.8 -66.4 281.5
vertex -0.4 -66.4 294
vertex -0.6 -51.9 289.8
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 5.8 -66.4 281.5
vertex 20 -66.4 288.4
vertex -0.4 -66.4 294
endloop
endfacet
facet normal -0.605 0.006 -0.796
outer loop
vertex -59.2 -27 285.9
vertex -66.9 8.1 292
vertex -62.7 20.9 288.9
endloop
endfacet
facet normal -0.625 -0.001 -0.781
outer loop
vertex -65.1 -15.2 290.6
vertex -66.9 8.1 292
vertex -59.2 -27 285.9
endloop
endfacet
facet normal 0.945 0.073 -0.319
outer loop
vertex 18.1 -52.8 285.9
vertex 20.3 -51.6 292.7
vertex 20 -66.4 288.4
endloop
endfacet
facet normal -0.031 -0.999 -0.039
outer loop
vertex -39.3 -39.6 317.3
vertex 21.7 -39.5 266.3
vertex -8.3 -39.6 292.7
endloop
endfacet
facet normal -0.615 0.009 -0.788
outer loop
vertex 1.3 39.6 285.3
vertex -20.2 50.4 302.2
vertex -0.2 50.5 286.6
endloop
endfacet
facet normal -0.784 -0.023 -0.62
outer loop
vertex -66.9 8.1 292
vertex -65.1 -15.2 290.6
vertex -67.3 -5 293
endloop
endfacet
facet normal -0.352 -0.936 0.002
outer loop
vertex -39.8 -39.5 270.4
vertex -39.3 -39.6 317.3
vertex -50.4 -35.5 278.9
endloop
endfacet
facet normal 0 -1 -0.002
outer loop
vertex -39.3 -39.6 317.3
vertex -34.1 -39.5 266.1
vertex 21.7 -39.5 266.3
endloop
endfacet
facet normal 0.626 0.043 0.779
outer loop
vertex 54.4 50.7 281.2
vertex 33.4 50.5 298.1
vertex 43.9 49.7 289.7
endloop
endfacet
facet normal -0.603 0.226 -0.765
outer loop
vertex -39.8 39.6 317.7
vertex -22.6 39.8 304.2
vertex 1.3 39.6 285.3
endloop
endfacet
facet normal -0.287 0.958 0.004
outer loop
vertex -47.8 36.8 277
vertex -49.8 36 325.8
vertex -37.9 39.8 268.8
endloop
endfacet
facet normal 0.625 0.002 0.781
outer loop
vertex 33.4 50.5 298.1
vertex 44.4 -50.7 289.5
vertex 43.9 49.7 289.7
endloop
endfacet
facet normal 0.603 -0.002 0.798
outer loop
vertex 35.4 -51.6 296.3
vertex 44.4 -50.7 289.5
vertex 33.4 50.5 298.1
endloop
endfacet
facet normal 0.004 -1 0.015
outer loop
vertex 20.3 -51.6 292.7
vertex 51.6 -51.6 283.7
vertex 13.5 -51.5 301.3
endloop
endfacet
facet normal 0.006 1 0.014
outer loop
vertex 20.3 50.6 270.1
vertex -0.2 50.5 286.6
vertex 38.4 50.6 262
endloop
endfacet
facet normal -0.311 -0.95 -0.012
outer loop
vertex -50.4 -35.5 278.9
vertex -39.3 -39.6 317.3
vertex -47.5 -37 324
endloop
endfacet
facet normal -0.62 -0.008 -0.784
outer loop
vertex -22.6 39.8 304.2
vertex -20.2 50.4 302.2
vertex 1.3 39.6 285.3
endloop
endfacet
facet normal -0.942 0.081 0.325
outer loop
vertex -0.4 -66.4 294
vertex 2.6 -51.6 299
vertex -0.6 -51.9 289.8
endloop
endfacet
facet normal 0.917 -0.128 0.377
outer loop
vertex 20.3 -51.6 292.7
vertex 15.1 -66.5 300.3
vertex 20 -66.4 288.4
endloop
endfacet
facet normal -0.011 -1 -0.013
outer loop
vertex 20 -66.4 288.4
vertex 15.1 -66.5 300.3
vertex 5.6 -66.4 300.6
endloop
endfacet
facet normal 0.784 0.042 0.619
outer loop
vertex 13.5 -51.5 301.3
vertex 15.1 -66.5 300.3
vertex 20.3 -51.6 292.7
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex -0.4 -66.4 294
vertex 20 -66.4 288.4
vertex 5.6 -66.4 300.6
endloop
endfacet
facet normal -0.002 -1 -0.002
outer loop
vertex -34.1 -39.5 266.1
vertex -39.3 -39.6 317.3
vertex -39.8 -39.5 270.4
endloop
endfacet
facet normal -0.699 -0.715 -0.009
outer loop
vertex -59.2 -27 285.9
vertex -50.4 -35.5 278.9
vertex -55.6 -31.1 330.5
endloop
endfacet
facet normal 0.654 -0.001 0.756
outer loop
vertex 33.4 50.5 298.1
vertex 30.2 -51 300.8
vertex 35.4 -51.6 296.3
endloop
endfacet
facet normal 0.04 0.998 0.04
outer loop
vertex 51.1 50.6 277.6
vertex 5.8 50.8 318.6
vertex 33.4 50.5 298.1
endloop
endfacet
facet normal -0.006 -1 -0.008
outer loop
vertex 51.6 -51.6 283.7
vertex 35.4 -51.6 296.3
vertex 13.5 -51.5 301.3
endloop
endfacet
facet normal -0.738 -0.077 0.671
outer loop
vertex 2.6 -51.6 299
vertex -0.4 -66.4 294
vertex 5.6 -66.4 300.6
endloop
endfacet
facet normal -0.829 0.56 -0.012
outer loop
vertex -62.7 20.9 288.9
vertex -59 27.3 333.1
vertex -56 30.7 283.4
endloop
endfacet
facet normal -0.627 -0.013 -0.779
outer loop
vertex -28.2 -51.4 308.9
vertex -8.3 -39.6 292.7
vertex 1.5 -50.6 285
endloop
endfacet
facet normal -0.005 -1 -0.001
outer loop
vertex 13.5 -51.5 301.3
vertex 35.4 -51.6 296.3
vertex 11.6 -51.5 315.6
endloop
endfacet
facet normal -0.264 -0.896 -0.358
outer loop
vertex 1.5 -50.6 285
vertex -0.6 -51.9 289.8
vertex -28.2 -51.4 308.9
endloop
endfacet
facet normal 0.428 0.705 0.565
outer loop
vertex 5.8 50.8 318.6
vertex 21.3 49.9 308
vertex 33.4 50.5 298.1
endloop
endfacet
facet normal -0.896 -0.444 -0.01
outer loop
vertex -59.2 -27 285.9
vertex -62.8 -20.9 336.3
vertex -65.1 -15.2 290.6
endloop
endfacet
facet normal 0.031 -0.063 0.998
outer loop
vertex 5.6 -66.4 300.6
vertex 15.1 -66.5 300.3
vertex 13.5 -51.5 301.3
endloop
endfacet
facet normal -0.207 0.064 0.976
outer loop
vertex 13.5 -51.5 301.3
vertex 2.6 -51.6 299
vertex 5.6 -66.4 300.6
endloop
endfacet
facet normal 0.633 0.001 0.774
outer loop
vertex 30.2 -51 300.8
vertex 33.4 50.5 298.1
vertex 21.3 49.9 308
endloop
endfacet
facet normal 0.588 -0.356 0.727
outer loop
vertex 11.6 -51.5 315.6
vertex 35.4 -51.6 296.3
vertex 30.2 -51 300.8
endloop
endfacet
facet normal 0.004 -1 0.031
outer loop
vertex -0.6 -51.9 289.8
vertex 2.6 -51.6 299
vertex -28.2 -51.4 308.9
endloop
endfacet
facet normal -0.346 0.938 -0.01
outer loop
vertex -37.9 39.8 268.8
vertex -49.8 36 325.8
vertex -39.8 39.6 317.7
endloop
endfacet
facet normal -0.621 -0.027 -0.783
outer loop
vertex -8.3 -39.6 292.7
vertex -28.2 -51.4 308.9
vertex -39.3 -39.6 317.3
endloop
endfacet
facet normal -0.02 -0.999 -0.042
outer loop
vertex 2.6 -51.6 299
vertex -17.2 -51.7 310.8
vertex -28.2 -51.4 308.9
endloop
endfacet
facet normal -1 0.03 -0.007
outer loop
vertex -66.9 8.1 292
vertex -67.3 -5 293
vertex -67.3 5.6 340
endloop
endfacet
facet normal 0.627 0 0.779
outer loop
vertex 21.3 49.9 308
vertex 19.9 -49.8 309.1
vertex 30.2 -51 300.8
endloop
endfacet
facet normal -0.593 0.016 -0.805
outer loop
vertex -28.2 -51.4 308.9
vertex -32.8 -50.7 312.3
vertex -39.3 -39.6 317.3
endloop
endfacet
facet normal 0.008 -1 0.006
outer loop
vertex 2.6 -51.6 299
vertex 13.5 -51.5 301.3
vertex -19.3 -51.6 327.8
endloop
endfacet
facet normal -0.013 1 -0.016
outer loop
vertex -0.2 50.5 286.6
vertex -59.1 50.6 339.9
vertex 38.4 50.6 262
endloop
endfacet
facet normal -0.603 0.798 -0.012
outer loop
vertex -49.8 36 325.8
vertex -47.8 36.8 277
vertex -56 30.7 283.4
endloop
endfacet
facet normal -0.978 -0.209 -0.007
outer loop
vertex -65.1 -15.2 290.6
vertex -67.1 -7.6 339.8
vertex -67.3 -5 293
endloop
endfacet
facet normal -0.951 -0.31 0.009
outer loop
vertex -67.1 -7.6 339.8
vertex -65.1 -15.2 290.6
vertex -62.8 -20.9 336.3
endloop
endfacet
facet normal -0.951 0.309 -0.011
outer loop
vertex -62.7 20.9 288.9
vertex -66.9 8.1 292
vertex -65.1 15.3 338.1
endloop
endfacet
facet normal 0.623 -0.055 0.781
outer loop
vertex 19.9 -49.8 309.1
vertex 11.6 -51.5 315.6
vertex 30.2 -51 300.8
endloop
endfacet
facet normal -0.583 -0.812 0.01
outer loop
vertex -50.4 -35.5 278.9
vertex -47.5 -37 324
vertex -55.6 -31.1 330.5
endloop
endfacet
facet normal 0.172 0.078 -0.982
outer loop
vertex -28.2 -51.4 308.9
vertex -17.2 -51.7 310.8
vertex -23.3 -66 308.6
endloop
endfacet
facet normal -0.625 -0.006 -0.78
outer loop
vertex -22.6 39.8 304.2
vertex -40.3 50.5 318.3
vertex -20.2 50.4 302.2
endloop
endfacet
facet normal -0.599 -0.061 -0.798
outer loop
vertex -34.8 -66.4 315
vertex -32.8 -50.7 312.3
vertex -28.2 -51.4 308.9
endloop
endfacet
facet normal -0.478 -0.142 -0.867
outer loop
vertex -28.2 -51.4 308.9
vertex -23.3 -66 308.6
vertex -34.8 -66.4 315
endloop
endfacet
facet normal -0.047 0.997 -0.053
outer loop
vertex -0.2 50.5 286.6
vertex -20.2 50.4 302.2
vertex -59.1 50.6 339.9
endloop
endfacet
facet normal 0.566 -0.116 -0.816
outer loop
vertex -17.2 -51.7 310.8
vertex -16.2 -66.5 313.6
vertex -23.3 -66 308.6
endloop
endfacet
facet normal 0.617 0 0.787
outer loop
vertex 21.3 49.9 308
vertex 11.6 -51.5 315.6
vertex 19.9 -49.8 309.1
endloop
endfacet
facet normal 0.009 -1 0.007
outer loop
vertex 2.6 -51.6 299
vertex -19.3 -51.6 327.8
vertex -17.2 -51.7 310.8
endloop
endfacet
facet normal -0.012 -0.996 -0.083
outer loop
vertex -23.3 -66 308.6
vertex -16.2 -66.5 313.6
vertex -34.8 -66.4 315
endloop
endfacet
facet normal 0.408 0.74 0.534
outer loop
vertex 5.8 50.8 318.6
vertex 8.5 49.6 318.2
vertex 21.3 49.9 308
endloop
endfacet
facet normal -0.617 0.015 -0.786
outer loop
vertex -39.8 39.6 317.7
vertex -40.3 50.5 318.3
vertex -22.6 39.8 304.2
endloop
endfacet
facet normal 0.623 -0.001 0.782
outer loop
vertex 21.3 49.9 308
vertex 8.5 49.6 318.2
vertex 11.6 -51.5 315.6
endloop
endfacet
facet normal -0.683 0.73 0.009
outer loop
vertex -56 30.7 283.4
vertex -59 27.3 333.1
vertex -49.8 36 325.8
endloop
endfacet
facet normal -0.635 -0.024 -0.772
outer loop
vertex -39.3 -39.6 317.3
vertex -32.8 -50.7 312.3
vertex -42 -51.5 319.9
endloop
endfacet
facet normal -0.228 -0.9 -0.37
outer loop
vertex -42 -51.5 319.9
vertex -32.8 -50.7 312.3
vertex -35 -52.9 319
endloop
endfacet
facet normal 0.984 0.034 -0.173
outer loop
vertex -17.2 -51.7 310.8
vertex -14.8 -65.3 321.8
vertex -16.2 -66.5 313.6
endloop
endfacet
facet normal 0.985 0.038 -0.168
outer loop
vertex -17.2 -51.7 310.8
vertex -15.2 -52.8 322.3
vertex -14.8 -65.3 321.8
endloop
endfacet
facet normal -0.954 0.072 -0.29
outer loop
vertex -35 -52.9 319
vertex -32.8 -50.7 312.3
vertex -34.8 -66.4 315
endloop
endfacet
facet normal -0.006 -1 -0.006
outer loop
vertex -34.8 -66.4 315
vertex -16.2 -66.5 313.6
vertex -30.9 -66.5 327.1
endloop
endfacet
facet normal 0.004 1 -0.001
outer loop
vertex -20.2 50.4 302.2
vertex -40.3 50.5 318.3
vertex -59.1 50.6 339.9
endloop
endfacet
facet normal -0.89 0.456 0.008
outer loop
vertex -62.7 20.9 288.9
vertex -65.1 15.3 338.1
vertex -59 27.3 333.1
endloop
endfacet
facet normal 0.308 -0.947 0.086
outer loop
vertex -16.2 -66.5 313.6
vertex -14.8 -65.3 321.8
vertex -20.5 -66.6 327.9
endloop
endfacet
facet normal 0.415 0.774 0.479
outer loop
vertex 5.8 50.8 318.6
vertex -0.9 50 325.7
vertex 8.5 49.6 318.2
endloop
endfacet
facet normal -0.814 -0.581 0.012
outer loop
vertex -59.2 -27 285.9
vertex -55.6 -31.1 330.5
vertex -62.8 -20.9 336.3
endloop
endfacet
facet normal 0.624 -0.001 0.781
outer loop
vertex 8.5 49.6 318.2
vertex -2.3 -50.5 326.7
vertex 11.6 -51.5 315.6
endloop
endfacet
facet normal -0.637 -0.024 -0.77
outer loop
vertex -42 -51.5 319.9
vertex -47.5 -37 324
vertex -39.3 -39.6 317.3
endloop
endfacet
facet normal 0.323 0.946 0.034
outer loop
vertex -19.3 -51.6 327.8
vertex -15.2 -52.8 322.3
vertex -17.2 -51.7 310.8
endloop
endfacet
facet normal -0.167 -0.965 0.201
outer loop
vertex -31 -51.8 327.6
vertex -42 -51.5 319.9
vertex -35 -52.9 319
endloop
endfacet
facet normal -0.632 0.014 -0.775
outer loop
vertex -40.3 50.5 318.3
vertex -39.8 39.6 317.7
vertex -49.8 36 325.8
endloop
endfacet
facet normal 0.624 -0.001 0.782
outer loop
vertex 8.5 49.6 318.2
vertex -0.9 50 325.7
vertex -2.3 -50.5 326.7
endloop
endfacet
facet normal -0.891 -0.141 0.432
outer loop
vertex -35 -52.9 319
vertex -34.8 -66.4 315
vertex -31 -51.8 327.6
endloop
endfacet
facet normal -0.952 -0.017 0.307
outer loop
vertex -31 -51.8 327.6
vertex -34.8 -66.4 315
vertex -30.9 -66.5 327.1
endloop
endfacet
facet normal -0.009 -1 -0.01
outer loop
vertex -16.2 -66.5 313.6
vertex -20.5 -66.6 327.9
vertex -30.9 -66.5 327.1
endloop
endfacet
facet normal -0.626 0.007 -0.78
outer loop
vertex -49.8 36 325.8
vertex -63.6 50.6 337
vertex -40.3 50.5 318.3
endloop
endfacet
facet normal 0.003 -1 0
outer loop
vertex 13.5 -51.5 301.3
vertex 11.6 -51.5 315.6
vertex -25.4 -51.6 345
endloop
endfacet
facet normal 0.802 0.002 0.597
outer loop
vertex -14.8 -65.3 321.8
vertex -15.2 -52.8 322.3
vertex -19.3 -51.6 327.8
endloop
endfacet
facet normal -0.975 0.222 0.003
outer loop
vertex -65.1 15.3 338.1
vertex -66.9 8.1 292
vertex -67.3 5.6 340
endloop
endfacet
facet normal 0.735 -0.054 0.676
outer loop
vertex -19.3 -51.6 327.8
vertex -20.5 -66.6 327.9
vertex -14.8 -65.3 321.8
endloop
endfacet
facet normal -1 -0.015 0.003
outer loop
vertex -67.3 5.6 340
vertex -67.3 -5 293
vertex -67.1 -7.6 339.8
endloop
endfacet
facet normal -0.636 -0.023 -0.771
outer loop
vertex -55.6 -31.1 330.5
vertex -47.5 -37 324
vertex -42 -51.5 319.9
endloop
endfacet
facet normal 0.004 -1 0.002
outer loop
vertex 13.5 -51.5 301.3
vertex -25.4 -51.6 345
vertex -19.3 -51.6 327.8
endloop
endfacet
facet normal -0.626 0.007 -0.78
outer loop
vertex -59 27.3 333.1
vertex -63.6 50.6 337
vertex -49.8 36 325.8
endloop
endfacet
facet normal -0.016 -0.034 0.999
outer loop
vertex -31 -51.8 327.6
vertex -30.9 -66.5 327.1
vertex -19.3 -51.6 327.8
endloop
endfacet
facet normal -0.077 0.013 0.997
outer loop
vertex -19.3 -51.6 327.8
vertex -30.9 -66.5 327.1
vertex -20.5 -66.6 327.9
endloop
endfacet
facet normal 0.626 0.061 0.778
outer loop
vertex -2.3 -50.5 326.7
vertex -14.6 -50.6 336.6
vertex 11.6 -51.5 315.6
endloop
endfacet
facet normal 0.624 -0.001 0.781
outer loop
vertex -0.9 50 325.7
vertex -13.3 49.9 335.6
vertex -2.3 -50.5 326.7
endloop
endfacet
facet normal -0.623 -0.009 -0.782
outer loop
vertex -63.6 -51.3 337.1
vertex -55.6 -31.1 330.5
vertex -42 -51.5 319.9
endloop
endfacet
facet normal 0.616 -0.145 0.774
outer loop
vertex 11.6 -51.5 315.6
vertex -14.6 -50.6 336.6
vertex -25.4 -51.6 345
endloop
endfacet
facet normal -0.046 -0.999 0.026
outer loop
vertex -31 -51.8 327.6
vertex -25.4 -51.6 345
vertex -42 -51.5 319.9
endloop
endfacet
facet normal 0.292 0.88 0.375
outer loop
vertex 5.8 50.8 318.6
vertex -13.3 49.9 335.6
vertex -0.9 50 325.7
endloop
endfacet
facet normal 0.627 0 0.779
outer loop
vertex -2.3 -50.5 326.7
vertex -13.3 49.9 335.6
vertex -14.6 -50.6 336.6
endloop
endfacet
facet normal 0.017 -1 0.006
outer loop
vertex -31 -51.8 327.6
vertex -19.3 -51.6 327.8
vertex -25.4 -51.6 345
endloop
endfacet
facet normal 0.002 1 -0.003
outer loop
vertex -40.3 50.5 318.3
vertex -63.6 50.6 337
vertex -59.1 50.6 339.9
endloop
endfacet
facet normal -0.631 -0.004 -0.776
outer loop
vertex -55.6 -31.1 330.5
vertex -63.6 -51.3 337.1
vertex -62.8 -20.9 336.3
endloop
endfacet
facet normal 0 1 0
outer loop
vertex -59.1 50.6 339.9
vertex 51.1 50.6 277.6
vertex 38.4 50.6 262
endloop
endfacet
facet normal -0.638 0.003 -0.77
outer loop
vertex -65.1 15.3 338.1
vertex -63.6 50.6 337
vertex -59 27.3 333.1
endloop
endfacet
facet normal -0.008 -1 0.001
outer loop
vertex -42 -51.5 319.9
vertex -25.4 -51.6 345
vertex -63.6 -51.3 337.1
endloop
endfacet
facet normal 0 1 0
outer loop
vertex -59.1 50.6 339.9
vertex -45.4 50.6 360.8
vertex 51.1 50.6 277.6
endloop
endfacet
facet normal -0.666 0.005 -0.746
outer loop
vertex -63.6 50.6 337
vertex -65.1 15.3 338.1
vertex -67.3 5.6 340
endloop
endfacet
facet normal -0.638 -0.003 -0.77
outer loop
vertex -67.1 -7.6 339.8
vertex -62.8 -20.9 336.3
vertex -63.6 -51.3 337.1
endloop
endfacet
facet normal -0.628 0 -0.778
outer loop
vertex -72.4 39.2 344.1
vertex -63.6 50.6 337
vertex -67.3 5.6 340
endloop
endfacet
facet normal 0.362 0.816 0.45
outer loop
vertex 5.8 50.8 318.6
vertex -26.8 50.1 346.1
vertex -13.3 49.9 335.6
endloop
endfacet
facet normal -0.825 0.371 -0.427
outer loop
vertex -68.2 46.7 342.5
vertex -63.6 50.6 337
vertex -72.4 39.2 344.1
endloop
endfacet
facet normal -0.006 -1 -0.008
outer loop
vertex -25.4 -51.6 345
vertex -41.7 -51.6 358
vertex -63.6 -51.3 337.1
endloop
endfacet
facet normal -0.088 0.991 -0.102
outer loop
vertex 51.1 50.6 277.6
vertex -45.4 50.6 360.8
vertex 5.8 50.8 318.6
endloop
endfacet
facet normal 0.614 0 0.789
outer loop
vertex -26.8 50.1 346.1
vertex -14.6 -50.6 336.6
vertex -13.3 49.9 335.6
endloop
endfacet
facet normal -0.614 0.003 -0.789
outer loop
vertex -72.4 39.2 344.1
vertex -67.3 5.6 340
vertex -70.9 -44.5 342.6
endloop
endfacet
facet normal -0.61 0.003 -0.792
outer loop
vertex -67.3 5.6 340
vertex -67.1 -7.6 339.8
vertex -70.9 -44.5 342.6
endloop
endfacet
facet normal -0.601 0.001 -0.799
outer loop
vertex -67.1 -7.6 339.8
vertex -63.6 -51.3 337.1
vertex -70.9 -44.5 342.6
endloop
endfacet
facet normal -0.957 -0.012 -0.291
outer loop
vertex -71.7 -38.8 345
vertex -72.4 39.2 344.1
vertex -70.9 -44.5 342.6
endloop
endfacet
facet normal 0.614 0 0.789
outer loop
vertex -25.4 -51.6 345
vertex -14.6 -50.6 336.6
vertex -26.8 50.1 346.1
endloop
endfacet
facet normal 0 1 0
outer loop
vertex -59.1 50.6 339.9
vertex -63.6 50.6 337
vertex -45.4 50.6 360.8
endloop
endfacet
facet normal -0.225 -0.949 0.222
outer loop
vertex -41.7 -51.6 358
vertex -49.4 -48.3 364.3
vertex -63.6 -51.3 337.1
endloop
endfacet
facet normal -0.777 0 0.629
outer loop
vertex -72.4 39.2 344.1
vertex -71.7 -38.8 345
vertex -67.3 37.9 350.4
endloop
endfacet
facet normal 0.62 0 0.785
outer loop
vertex -33 -51 351
vertex -25.4 -51.6 345
vertex -26.8 50.1 346.1
endloop
endfacet
facet normal -0.387 0.873 0.296
outer loop
vertex -63.6 50.6 337
vertex -68.2 46.7 342.5
vertex -45.4 50.6 360.8
endloop
endfacet
facet normal -0.488 -0.802 0.343
outer loop
vertex -49.4 -48.3 364.3
vertex -70.9 -44.5 342.6
vertex -63.6 -51.3 337.1
endloop
endfacet
facet normal 0.624 0 0.782
outer loop
vertex -33 -51 351
vertex -26.8 50.1 346.1
vertex -37.2 49.9 354.4
endloop
endfacet
facet normal 0.622 0.08 0.779
outer loop
vertex -25.4 -51.6 345
vertex -33 -51 351
vertex -41.7 -51.6 358
endloop
endfacet
facet normal -0.746 -0.345 0.57
outer loop
vertex -60.3 -39.8 359.3
vertex -71.7 -38.8 345
vertex -70.9 -44.5 342.6
endloop
endfacet
facet normal 0.02 0.999 0.049
outer loop
vertex 5.8 50.8 318.6
vertex -37.2 49.9 354.4
vertex -26.8 50.1 346.1
endloop
endfacet
facet normal -0.782 0.001 0.623
outer loop
vertex -71.7 -38.8 345
vertex -60.3 -39.8 359.3
vertex -67.3 37.9 350.4
endloop
endfacet
facet normal 0.594 0.354 0.722
outer loop
vertex -45.4 50.6 360.8
vertex -37.2 49.9 354.4
vertex 5.8 50.8 318.6
endloop
endfacet
facet normal -0.676 0.495 0.546
outer loop
vertex -72.4 39.2 344.1
vertex -50.2 46.7 364.8
vertex -68.2 46.7 342.5
endloop
endfacet
facet normal -0.782 -0.054 0.622
outer loop
vertex -58.5 38.3 361.5
vertex -72.4 39.2 344.1
vertex -67.3 37.9 350.4
endloop
endfacet
facet normal -0.412 0.848 0.333
outer loop
vertex -68.2 46.7 342.5
vertex -50.2 46.7 364.8
vertex -45.4 50.6 360.8
endloop
endfacet
facet normal -0.784 0.001 0.621
outer loop
vertex -67.3 37.9 350.4
vertex -60.3 -39.8 359.3
vertex -58.5 38.3 361.5
endloop
endfacet
facet normal 0.627 0 0.779
outer loop
vertex -41.7 -51.6 358
vertex -33 -51 351
vertex -37.2 49.9 354.4
endloop
endfacet
facet normal -0.667 0.531 0.523
outer loop
vertex -72.4 39.2 344.1
vertex -53.1 40.5 367.4
vertex -50.2 46.7 364.8
endloop
endfacet
facet normal -0.654 -0.51 0.559
outer loop
vertex -70.9 -44.5 342.6
vertex -49.4 -48.3 364.3
vertex -60.3 -39.8 359.3
endloop
endfacet
facet normal -0.759 0.208 0.617
outer loop
vertex -58.5 38.3 361.5
vertex -53.1 40.5 367.4
vertex -72.4 39.2 344.1
endloop
endfacet
facet normal 0.615 0.001 0.788
outer loop
vertex -41.7 -51.6 358
vertex -37.2 49.9 354.4
vertex -45.4 50.6 360.8
endloop
endfacet
facet normal 0.64 0.001 0.769
outer loop
vertex -49.4 -48.3 364.3
vertex -45.4 50.6 360.8
vertex -50.2 46.7 364.8
endloop
endfacet
facet normal 0.634 0.002 0.774
outer loop
vertex -45.4 50.6 360.8
vertex -49.4 -48.3 364.3
vertex -41.7 -51.6 358
endloop
endfacet
facet normal -0.656 -0.517 0.55
outer loop
vertex -60.3 -39.8 359.3
vertex -49.4 -48.3 364.3
vertex -53.6 -40 367.1
endloop
endfacet
facet normal -0.759 -0.001 0.652
outer loop
vertex -58.5 38.3 361.5
vertex -60.3 -39.8 359.3
vertex -53.6 -40 367.1
endloop
endfacet
facet normal 0.666 0.002 0.746
outer loop
vertex -53.1 40.5 367.4
vertex -49.4 -48.3 364.3
vertex -50.2 46.7 364.8
endloop
endfacet
facet normal -0.738 0.002 0.675
outer loop
vertex -58.5 38.3 361.5
vertex -53.6 -40 367.1
vertex -53.1 40.5 367.4
endloop
endfacet
facet normal 0.546 -0.007 0.838
outer loop
vertex -49.4 -48.3 364.3
vertex -53.1 40.5 367.4
vertex -53.6 -40 367.1
endloop
endfacet
facet normal 0.011 0.01 -1
outer loop
vertex 16.3 51.6 -41.5
vertex 41.7 34 -41.4
vertex 54.5 -1.1 -41.6
endloop
endfacet
facet normal 0.003 0.004 -1
outer loop
vertex 16.3 51.6 -41.5
vertex 54.5 -1.1 -41.6
vertex -20.5 50.3 -41.6
endloop
endfacet
facet normal -0.082 0.045 -0.996
outer loop
vertex -46.6 27.2 -40.5
vertex -20.5 50.3 -41.6
vertex -53.6 -7.4 -41.5
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex -20.5 50.3 -41.6
vertex 54.5 -1.1 -41.6
vertex -30.9 -45.1 -41.6
endloop
endfacet
facet normal -0.004 0 -1
outer loop
vertex -53.6 -7.4 -41.5
vertex -20.5 50.3 -41.6
vertex -30.9 -45.1 -41.6
endloop
endfacet
facet normal 0.007 -0.006 -1
outer loop
vertex 54.5 -1.1 -41.6
vertex 41.5 -34.5 -41.5
vertex 12.5 -52.9 -41.6
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex -30.9 -45.1 -41.6
vertex 54.5 -1.1 -41.6
vertex 12.5 -52.9 -41.6
endloop
endfacet
facet normal 0.568 0.82 -0.074
outer loop
vertex 41.7 34 -41.4
vertex 16.3 51.6 -41.5
vertex 23.2 48.2 -26.1
endloop
endfacet
facet normal 0.606 0.795 -0.005
outer loop
vertex 41.7 34 -41.4
vertex 23.2 48.2 -26.1
vertex 41.3 34.4 -26.3
endloop
endfacet
facet normal 0.925 0.379 0.014
outer loop
vertex 54.5 2.2 -26.1
vertex 41.7 34 -41.4
vertex 41.3 34.4 -26.3
endloop
endfacet
facet normal -0.845 -0.508 -0.169
outer loop
vertex -53.6 -7.4 -41.5
vertex -30.9 -45.1 -41.6
vertex -38.1 -38.2 -26.4
endloop
endfacet
facet normal 0.937 0.342 -0.073
outer loop
vertex 41.7 34 -41.4
vertex 54.5 2.2 -26.1
vertex 54.5 -1.1 -41.6
endloop
endfacet
facet normal -0.967 0.2 -0.156
outer loop
vertex -46.6 27.2 -40.5
vertex -53.6 -7.4 -41.5
vertex -50.9 17.8 -25.9
endloop
endfacet
facet normal 0.534 -0.841 -0.082
outer loop
vertex 12.5 -52.9 -41.6
vertex 41.5 -34.5 -41.5
vertex 17.9 -51 -26
endloop
endfacet
facet normal -0.172 -0.959 -0.226
outer loop
vertex 12.5 -52.9 -41.6
vertex -12 -52.1 -26.3
vertex -30.9 -45.1 -41.6
endloop
endfacet
facet normal -0.034 0.986 -0.166
outer loop
vertex -20.5 50.3 -41.6
vertex 0.2 53.6 -26.3
vertex 16.3 51.6 -41.5
endloop
endfacet
facet normal 0.95 -0.305 0.065
outer loop
vertex 54.5 2.2 -26.1
vertex 43.6 -31.7 -26.1
vertex 54.5 -1.1 -41.6
endloop
endfacet
facet normal 0.93 -0.362 -0.061
outer loop
vertex 54.5 -1.1 -41.6
vertex 43.6 -31.7 -26.1
vertex 41.5 -34.5 -41.5
endloop
endfacet
facet normal -0.264 0.952 0.152
outer loop
vertex -20.5 50.3 -41.6
vertex -31 44.9 -26
vertex 0.2 53.6 -26.3
endloop
endfacet
facet normal -0.994 0.041 0.105
outer loop
vertex -50.9 17.8 -25.9
vertex -53.6 -7.4 -41.5
vertex -52.2 -12.6 -26.2
endloop
endfacet
facet normal -0.873 -0.48 -0.083
outer loop
vertex -53.6 -7.4 -41.5
vertex -38.1 -38.2 -26.4
vertex -52.2 -12.6 -26.2
endloop
endfacet
facet normal 0.035 -0.993 0.109
outer loop
vertex 12.5 -52.9 -41.6
vertex 17.9 -51 -26
vertex -12 -52.1 -26.3
endloop
endfacet
facet normal -0.655 0.732 -0.188
outer loop
vertex -20.5 50.3 -41.6
vertex -46.6 27.2 -40.5
vertex -31 44.9 -26
endloop
endfacet
facet normal -0.798 0.586 0.143
outer loop
vertex -31 44.9 -26
vertex -46.6 27.2 -40.5
vertex -50.9 17.8 -25.9
endloop
endfacet
facet normal -0.463 -0.869 0.175
outer loop
vertex -38.1 -38.2 -26.4
vertex -30.9 -45.1 -41.6
vertex -12 -52.1 -26.3
endloop
endfacet
facet normal 0.226 0.968 0.112
outer loop
vertex 16.3 51.6 -41.5
vertex 0.2 53.6 -26.3
vertex 23.2 48.2 -26.1
endloop
endfacet
facet normal 0.599 -0.798 0.063
outer loop
vertex 41.5 -34.5 -41.5
vertex 43.6 -31.7 -26.1
vertex 17.9 -51 -26
endloop
endfacet
facet normal 0.013 0.141 -0.99
outer loop
vertex -28.1 56.9 -26.1
vertex 1.5 64 -24.7
vertex 34.3 53.9 -25.7
endloop
endfacet
facet normal 0.016 0.193 -0.981
outer loop
vertex -28.1 56.9 -26.1
vertex 34.3 53.9 -25.7
vertex 0.2 53.6 -26.3
endloop
endfacet
facet normal -0.008 -0.006 -1
outer loop
vertex -31 44.9 -26
vertex -28.1 56.9 -26.1
vertex 0.2 53.6 -26.3
endloop
endfacet
facet normal 0.017 0.037 -0.999
outer loop
vertex 0.2 53.6 -26.3
vertex 34.3 53.9 -25.7
vertex 23.2 48.2 -26.1
endloop
endfacet
facet normal 0.026 0.02 -0.999
outer loop
vertex 34.3 53.9 -25.7
vertex 55.4 32.5 -25.6
vertex 23.2 48.2 -26.1
endloop
endfacet
facet normal 0.009 -0.011 -1
outer loop
vertex -28.1 56.9 -26.1
vertex -31 44.9 -26
vertex -50.9 17.8 -25.9
endloop
endfacet
facet normal 0.062 0.096 -0.993
outer loop
vertex 23.2 48.2 -26.1
vertex 55.4 32.5 -25.6
vertex 41.3 34.4 -26.3
endloop
endfacet
facet normal -0.2 0.177 -0.964
outer loop
vertex -44.9 45 -24.8
vertex -28.1 56.9 -26.1
vertex -59.9 22.1 -25.9
endloop
endfacet
facet normal -0.002 -0.004 -1
outer loop
vertex -59.9 22.1 -25.9
vertex -28.1 56.9 -26.1
vertex -50.9 17.8 -25.9
endloop
endfacet
facet normal 0.052 0.015 -0.999
outer loop
vertex 41.3 34.4 -26.3
vertex 55.4 32.5 -25.6
vertex 54.5 2.2 -26.1
endloop
endfacet
facet normal 0.062 0.015 -0.998
outer loop
vertex 54.5 2.2 -26.1
vertex 55.4 32.5 -25.6
vertex 63.4 -1.4 -25.6
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex -63.4 -0.2 -25.9
vertex -59.9 22.1 -25.9
vertex -50.9 17.8 -25.9
endloop
endfacet
facet normal 0.058 0.006 -0.998
outer loop
vertex 54.5 2.2 -26.1
vertex 63.4 -1.4 -25.6
vertex 57.3 -27.1 -26.1
endloop
endfacet
facet normal -0.015 0.011 -1
outer loop
vertex -63.4 -0.2 -25.9
vertex -50.9 17.8 -25.9
vertex -52.2 -12.6 -26.2
endloop
endfacet
facet normal -0.044 -0.015 -0.999
outer loop
vertex -58.6 -26.7 -25.7
vertex -63.4 -0.2 -25.9
vertex -52.2 -12.6 -26.2
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex 43.6 -31.7 -26.1
vertex 54.5 2.2 -26.1
vertex 57.3 -27.1 -26.1
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex 43.6 -31.7 -26.1
vertex 57.3 -27.1 -26.1
vertex 42.5 -47.6 -26.1
endloop
endfacet
facet normal -0.043 -0.016 -0.999
outer loop
vertex -52.2 -12.6 -26.2
vertex -38.1 -38.2 -26.4
vertex -58.6 -26.7 -25.7
endloop
endfacet
facet normal -0.004 0 -1
outer loop
vertex 17.9 -51 -26
vertex 43.6 -31.7 -26.1
vertex 42.5 -47.6 -26.1
endloop
endfacet
facet normal -0.073 -0.07 -0.995
outer loop
vertex -58.6 -26.7 -25.7
vertex -38.1 -38.2 -26.4
vertex -34.2 -53.7 -25.6
endloop
endfacet
facet normal -0.027 -0.058 -0.998
outer loop
vertex -34.2 -53.7 -25.6
vertex -38.1 -38.2 -26.4
vertex -12 -52.1 -26.3
endloop
endfacet
facet normal -0.004 0 -1
outer loop
vertex 17.9 -51 -26
vertex 42.5 -47.6 -26.1
vertex -6.4 -63.7 -25.9
endloop
endfacet
facet normal 0.011 -0.029 -1
outer loop
vertex -12 -52.1 -26.3
vertex 17.9 -51 -26
vertex -6.4 -63.7 -25.9
endloop
endfacet
facet normal -0.028 -0.048 -0.998
outer loop
vertex -34.2 -53.7 -25.6
vertex -12 -52.1 -26.3
vertex -6.4 -63.7 -25.9
endloop
endfacet
facet normal 0.078 -0.248 -0.966
outer loop
vertex 42.5 -47.6 -26.1
vertex 17.1 -61.4 -24.6
vertex -6.4 -63.7 -25.9
endloop
endfacet
facet normal -0.578 0.816 -0.001
outer loop
vertex -44.8 45.1 -0.3
vertex -28.1 56.9 -26.1
vertex -44.9 45 -24.8
endloop
endfacet
facet normal -0.984 -0.178 0.004
outer loop
vertex -63.6 1.5 0.2
vertex -63.4 -0.2 -25.9
vertex -58.6 -26.7 -25.7
endloop
endfacet
facet normal 0.291 0.953 -0.08
outer loop
vertex 14.3 62.2 0.3
vertex 34.3 53.9 -25.7
vertex 1.5 64 -24.7
endloop
endfacet
facet normal 0.417 0.908 0.031
outer loop
vertex 34.3 53.9 -25.7
vertex 14.3 62.2 0.3
vertex 36.5 52 0.4
endloop
endfacet
facet normal 0.712 0.702 -0.009
outer loop
vertex 34.3 53.9 -25.7
vertex 36.5 52 0.4
vertex 55.4 32.5 -25.6
endloop
endfacet
facet normal -0.817 0.576 0.001
outer loop
vertex -57 27.8 0.5
vertex -44.8 45.1 -0.3
vertex -44.9 45 -24.8
endloop
endfacet
facet normal -0.836 0.549 -0.027
outer loop
vertex -59.9 22.1 -25.9
vertex -57 27.8 0.5
vertex -44.9 45 -24.8
endloop
endfacet
facet normal 0.909 0.413 0.052
outer loop
vertex 52.2 36.3 0.4
vertex 62.1 14.6 -0.4
vertex 55.4 32.5 -25.6
endloop
endfacet
facet normal 0.969 0.229 -0.095
outer loop
vertex 55.4 32.5 -25.6
vertex 62.1 14.6 -0.4
vertex 63.4 -1.4 -25.6
endloop
endfacet
facet normal -0.988 0.155 -0.018
outer loop
vertex -59.9 22.1 -25.9
vertex -63.4 -0.2 -25.9
vertex -63.6 1.5 0.2
endloop
endfacet
facet normal 0.971 -0.229 -0.075
outer loop
vertex 63.4 -1.4 -25.6
vertex 61.1 -19.7 0.5
vertex 57.3 -27.1 -26.1
endloop
endfacet
facet normal 0.81 -0.585 0.047
outer loop
vertex 42.5 -47.6 -26.1
vertex 57.3 -27.1 -26.1
vertex 61.1 -19.7 0.5
endloop
endfacet
facet normal -0.739 -0.668 -0.09
outer loop
vertex -34.2 -53.7 -25.6
vertex -47.6 -42.4 0.5
vertex -58.6 -26.7 -25.7
endloop
endfacet
facet normal -0.338 -0.938 -0.069
outer loop
vertex -6.4 -63.7 -25.9
vertex -22.3 -59.9 0.2
vertex -34.2 -53.7 -25.6
endloop
endfacet
facet normal 0.1 -0.993 -0.056
outer loop
vertex -6.4 -63.7 -25.9
vertex 17.1 -61.4 -24.6
vertex 8.4 -63.7 0.4
endloop
endfacet
facet normal -0.123 -0.99 0.069
outer loop
vertex -6.4 -63.7 -25.9
vertex 8.4 -63.7 0.4
vertex -22.3 -59.9 0.2
endloop
endfacet
facet normal -0.027 0.996 0.085
outer loop
vertex 1.5 64 -24.7
vertex -18.7 61.3 0.4
vertex 14.3 62.2 0.3
endloop
endfacet
facet normal -0.229 0.97 -0.08
outer loop
vertex 1.5 64 -24.7
vertex -28.1 56.9 -26.1
vertex -18.7 61.3 0.4
endloop
endfacet
facet normal 0.477 -0.879 -0.007
outer loop
vertex 41.8 -48.2 0.4
vertex 17.1 -61.4 -24.6
vertex 42.5 -47.6 -26.1
endloop
endfacet
facet normal -0.528 0.848 0.046
outer loop
vertex -44.8 45.1 -0.3
vertex -18.7 61.3 0.4
vertex -28.1 56.9 -26.1
endloop
endfacet
facet normal -0.969 0.242 0.054
outer loop
vertex -59.9 22.1 -25.9
vertex -63.6 1.5 0.2
vertex -57 27.8 0.5
endloop
endfacet
facet normal 0.997 -0.027 0.069
outer loop
vertex 62.1 14.6 -0.4
vertex 61.1 -19.7 0.5
vertex 63.4 -1.4 -25.6
endloop
endfacet
facet normal -0.988 -0.153 -0.024
outer loop
vertex -63.6 1.5 0.2
vertex -58.6 -26.7 -25.7
vertex -60.2 -20.5 0.3
endloop
endfacet
facet normal -0.865 -0.497 0.065
outer loop
vertex -60.2 -20.5 0.3
vertex -58.6 -26.7 -25.7
vertex -47.6 -42.4 0.5
endloop
endfacet
facet normal 0.42 -0.905 0.063
outer loop
vertex 17.1 -61.4 -24.6
vertex 41.8 -48.2 0.4
vertex 8.4 -63.7 0.4
endloop
endfacet
facet normal 0.707 0.707 -0.016
outer loop
vertex 55.4 32.5 -25.6
vertex 36.5 52 0.4
vertex 52.2 36.3 0.4
endloop
endfacet
facet normal 0.828 -0.561 0.009
outer loop
vertex 42.5 -47.6 -26.1
vertex 61.1 -19.7 0.5
vertex 41.8 -48.2 0.4
endloop
endfacet
facet normal -0.567 -0.821 0.064
outer loop
vertex -34.2 -53.7 -25.6
vertex -22.3 -59.9 0.2
vertex -47.6 -42.4 0.5
endloop
endfacet
facet normal 0.003 0.015 1
outer loop
vertex -18.7 61.3 0.4
vertex 36.5 52 0.4
vertex 14.3 62.2 0.3
endloop
endfacet
facet normal 0 0.001 1
outer loop
vertex -18.7 61.3 0.4
vertex 61.1 -19.7 0.5
vertex 36.5 52 0.4
endloop
endfacet
facet normal 0.001 0.002 1
outer loop
vertex -57 27.8 0.5
vertex 61.1 -19.7 0.5
vertex -18.7 61.3 0.4
endloop
endfacet
facet normal -0.098 0.115 0.989
outer loop
vertex -44.8 45.1 -0.3
vertex -57 27.8 0.5
vertex -18.7 61.3 0.4
endloop
endfacet
facet normal 0.002 0.002 1
outer loop
vertex 36.5 52 0.4
vertex 61.1 -19.7 0.5
vertex 52.2 36.3 0.4
endloop
endfacet
facet normal 0.129 0.022 0.991
outer loop
vertex 52.2 36.3 0.4
vertex 61.1 -19.7 0.5
vertex 62.1 14.6 -0.4
endloop
endfacet
facet normal -0.03 -0.004 1
outer loop
vertex -57 27.8 0.5
vertex -63.6 1.5 0.2
vertex -47.6 -42.4 0.5
endloop
endfacet
facet normal 0 0 1
outer loop
vertex -57 27.8 0.5
vertex -47.6 -42.4 0.5
vertex 61.1 -19.7 0.5
endloop
endfacet
facet normal -0.011 0.003 1
outer loop
vertex -63.6 1.5 0.2
vertex -60.2 -20.5 0.3
vertex -47.6 -42.4 0.5
endloop
endfacet
facet normal 0.001 -0.003 1
outer loop
vertex -47.6 -42.4 0.5
vertex 8.4 -63.7 0.4
vertex 61.1 -19.7 0.5
endloop
endfacet
facet normal 0.002 -0.005 1
outer loop
vertex 8.4 -63.7 0.4
vertex 41.8 -48.2 0.4
vertex 61.1 -19.7 0.5
endloop
endfacet
facet normal -0.011 -0.032 0.999
outer loop
vertex -47.6 -42.4 0.5
vertex -22.3 -59.9 0.2
vertex 8.4 -63.7 0.4
endloop
endfacet
facet normal -0.859 0.34 0.383
outer loop
vertex -58.8 0 -26.8
vertex -53.5 16.1 -29.2
vertex -99.5 0 -118.2
endloop
endfacet
facet normal -0.859 0.34 0.383
outer loop
vertex -99.5 0 -118.2
vertex -53.5 16.1 -29.2
vertex -94.2 16.1 -120.6
endloop
endfacet
facet normal -0.456 0.867 0.203
outer loop
vertex -53.5 16.1 -29.2
vertex -40 24.6 -35.2
vertex -94.2 16.1 -120.6
endloop
endfacet
facet normal -0.456 0.867 0.203
outer loop
vertex -94.2 16.1 -120.6
vertex -40 24.6 -35.2
vertex -80.7 24.6 -126.6
endloop
endfacet
facet normal 0.404 0.003 0.915
outer loop
vertex -58.8 0 -26.8
vertex -40 24.6 -35.2
vertex -53.5 16.1 -29.2
endloop
endfacet
facet normal -0.404 -0.003 -0.915
outer loop
vertex -99.5 0 -118.2
vertex -94.2 16.1 -120.6
vertex -80.7 24.6 -126.6
endloop
endfacet
facet normal 0.155 0.986 -0.069
outer loop
vertex -40 24.6 -35.2
vertex -24.6 21.7 -42.1
vertex -80.7 24.6 -126.6
endloop
endfacet
facet normal 0.155 0.985 -0.069
outer loop
vertex -80.7 24.6 -126.6
vertex -24.6 21.7 -42.1
vertex -65.3 21.7 -133.4
endloop
endfacet
facet normal 0.409 -0.001 0.913
outer loop
vertex -58.8 0 -26.8
vertex -24.6 21.7 -42.1
vertex -40 24.6 -35.2
endloop
endfacet
facet normal -0.404 -0.003 -0.915
outer loop
vertex -99.5 0 -118.2
vertex -80.7 24.6 -126.6
vertex -65.3 21.7 -133.4
endloop
endfacet
facet normal 0.699 0.644 -0.312
outer loop
vertex -24.6 21.7 -42.1
vertex -14.5 8.6 -46.5
vertex -65.3 21.7 -133.4
endloop
endfacet
facet normal 0.698 0.645 -0.311
outer loop
vertex -65.3 21.7 -133.4
vertex -14.5 8.6 -46.5
vertex -55.2 8.6 -137.9
endloop
endfacet
facet normal 0.405 0.006 0.914
outer loop
vertex -58.8 0 -26.8
vertex -14.5 8.6 -46.5
vertex -24.6 21.7 -42.1
endloop
endfacet
facet normal -0.406 0.001 -0.914
outer loop
vertex -99.5 0 -118.2
vertex -65.3 21.7 -133.4
vertex -55.2 8.6 -137.9
endloop
endfacet
facet normal 0.914 0 -0.407
outer loop
vertex -14.5 8.6 -46.5
vertex -14.5 -8.6 -46.5
vertex -55.2 8.6 -137.9
endloop
endfacet
facet normal 0.914 0 -0.407
outer loop
vertex -55.2 8.6 -137.9
vertex -14.5 -8.6 -46.5
vertex -55.2 -8.6 -137.9
endloop
endfacet
facet normal 0.406 0 0.914
outer loop
vertex -58.8 0 -26.8
vertex -14.5 -8.6 -46.5
vertex -14.5 8.6 -46.5
endloop
endfacet
facet normal -0.406 0 -0.914
outer loop
vertex -99.5 0 -118.2
vertex -55.2 8.6 -137.9
vertex -55.2 -8.6 -137.9
endloop
endfacet
facet normal 0.699 -0.644 -0.311
outer loop
vertex -14.5 -8.6 -46.5
vertex -24.6 -21.7 -42.1
vertex -55.2 -8.6 -137.9
endloop
endfacet
facet normal 0.698 -0.645 -0.311
outer loop
vertex -55.2 -8.6 -137.9
vertex -24.6 -21.7 -42.1
vertex -65.3 -21.7 -133.4
endloop
endfacet
facet normal 0.405 -0.006 0.914
outer loop
vertex -58.8 0 -26.8
vertex -24.6 -21.7 -42.1
vertex -14.5 -8.6 -46.5
endloop
endfacet
facet normal -0.406 -0.001 -0.914
outer loop
vertex -99.5 0 -118.2
vertex -55.2 -8.6 -137.9
vertex -65.3 -21.7 -133.4
endloop
endfacet
facet normal 0.155 -0.986 -0.069
outer loop
vertex -24.6 -21.7 -42.1
vertex -40 -24.6 -35.2
vertex -65.3 -21.7 -133.4
endloop
endfacet
facet normal 0.155 -0.985 -0.069
outer loop
vertex -65.3 -21.7 -133.4
vertex -40 -24.6 -35.2
vertex -80.7 -24.6 -126.6
endloop
endfacet
facet normal 0.409 0.001 0.913
outer loop
vertex -58.8 0 -26.8
vertex -40 -24.6 -35.2
vertex -24.6 -21.7 -42.1
endloop
endfacet
facet normal -0.404 0.003 -0.915
outer loop
vertex -99.5 0 -118.2
vertex -65.3 -21.7 -133.4
vertex -80.7 -24.6 -126.6
endloop
endfacet
facet normal -0.456 -0.867 0.203
outer loop
vertex -40 -24.6 -35.2
vertex -53.5 -16.1 -29.2
vertex -80.7 -24.6 -126.6
endloop
endfacet
facet normal -0.456 -0.867 0.203
outer loop
vertex -80.7 -24.6 -126.6
vertex -53.5 -16.1 -29.2
vertex -94.2 -16.1 -120.6
endloop
endfacet
facet normal 0.404 -0.003 0.915
outer loop
vertex -58.8 0 -26.8
vertex -53.5 -16.1 -29.2
vertex -40 -24.6 -35.2
endloop
endfacet
facet normal -0.404 0.003 -0.915
outer loop
vertex -99.5 0 -118.2
vertex -80.7 -24.6 -126.6
vertex -94.2 -16.1 -120.6
endloop
endfacet
facet normal -0.859 -0.34 0.383
outer loop
vertex -53.5 -16.1 -29.2
vertex -58.8 0 -26.8
vertex -94.2 -16.1 -120.6
endloop
endfacet
facet normal -0.859 -0.34 0.383
outer loop
vertex -94.2 -16.1 -120.6
vertex -58.8 0 -26.8
vertex -99.5 0 -118.2
endloop
endfacet
facet normal -0.893 0.317 -0.32
outer loop
vertex -6.4 -31.2 -42.4
vertex 0.5 -16.1 -46.7
vertex 13.9 -66.4 -133.8
endloop
endfacet
facet normal -0.889 0.324 -0.324
outer loop
vertex 13.9 -66.4 -133.8
vertex 0.5 -16.1 -46.7
vertex 20.9 -51.4 -138
endloop
endfacet
facet normal -0.421 0.81 -0.407
outer loop
vertex 0.5 -16.1 -46.7
vertex 15.6 -8.1 -46.4
vertex 20.9 -51.4 -138
endloop
endfacet
facet normal -0.423 0.809 -0.407
outer loop
vertex 20.9 -51.4 -138
vertex 15.6 -8.1 -46.4
vertex 36 -43.4 -137.8
endloop
endfacet
facet normal -0.206 0.354 0.912
outer loop
vertex -6.4 -31.2 -42.4
vertex 15.6 -8.1 -46.4
vertex 0.5 -16.1 -46.7
endloop
endfacet
facet normal 0.197 -0.348 -0.916
outer loop
vertex 13.9 -66.4 -133.8
vertex 20.9 -51.4 -138
vertex 36 -43.4 -137.8
endloop
endfacet
facet normal 0.245 0.922 -0.301
outer loop
vertex 15.6 -8.1 -46.4
vertex 31.9 -10.9 -41.7
vertex 36 -43.4 -137.8
endloop
endfacet
facet normal 0.241 0.922 -0.302
outer loop
vertex 36 -43.4 -137.8
vertex 31.9 -10.9 -41.7
vertex 52.2 -46.1 -133.1
endloop
endfacet
facet normal -0.203 0.352 0.914
outer loop
vertex -6.4 -31.2 -42.4
vertex 31.9 -10.9 -41.7
vertex 15.6 -8.1 -46.4
endloop
endfacet
facet normal 0.205 -0.356 -0.912
outer loop
vertex 13.9 -66.4 -133.8
vertex 36 -43.4 -137.8
vertex 52.2 -46.1 -133.1
endloop
endfacet
facet normal 0.798 0.6 -0.054
outer loop
vertex 31.9 -10.9 -41.7
vertex 41.6 -23.2 -34.8
vertex 52.2 -46.1 -133.1
endloop
endfacet
facet normal 0.798 0.6 -0.054
outer loop
vertex 52.2 -46.1 -133.1
vertex 41.6 -23.2 -34.8
vertex 61.9 -58.4 -126.2
endloop
endfacet
facet normal -0.203 0.352 0.914
outer loop
vertex -6.4 -31.2 -42.4
vertex 41.6 -23.2 -34.8
vertex 31.9 -10.9 -41.7
endloop
endfacet
facet normal 0.203 -0.352 -0.914
outer loop
vertex 13.9 -66.4 -133.8
vertex 52.2 -46.1 -133.1
vertex 61.9 -58.4 -126.2
endloop
endfacet
facet normal 0.976 0.001 0.217
outer loop
vertex 41.6 -23.2 -34.8
vertex 40.3 -39.2 -28.9
vertex 61.9 -58.4 -126.2
endloop
endfacet
facet normal 0.976 0.001 0.217
outer loop
vertex 61.9 -58.4 -126.2
vertex 40.3 -39.2 -28.9
vertex 60.6 -74.4 -120.3
endloop
endfacet
facet normal -0.203 0.353 0.913
outer loop
vertex -6.4 -31.2 -42.4
vertex 40.3 -39.2 -28.9
vertex 41.6 -23.2 -34.8
endloop
endfacet
facet normal 0.203 -0.353 -0.913
outer loop
vertex 13.9 -66.4 -133.8
vertex 61.9 -58.4 -126.2
vertex 60.6 -74.4 -120.3
endloop
endfacet
facet normal 0.695 -0.606 0.388
outer loop
vertex 40.3 -39.2 -28.9
vertex 28.5 -51.4 -26.8
vertex 60.6 -74.4 -120.3
endloop
endfacet
facet normal 0.7 -0.6 0.388
outer loop
vertex 60.6 -74.4 -120.3
vertex 28.5 -51.4 -26.8
vertex 48.9 -86.7 -118.2
endloop
endfacet
facet normal -0.203 0.354 0.913
outer loop
vertex -6.4 -31.2 -42.4
vertex 28.5 -51.4 -26.8
vertex 40.3 -39.2 -28.9
endloop
endfacet
facet normal 0.204 -0.35 -0.914
outer loop
vertex 13.9 -66.4 -133.8
vertex 60.6 -74.4 -120.3
vertex 48.9 -86.7 -118.2
endloop
endfacet
facet normal 0.094 -0.921 0.377
outer loop
vertex 28.5 -51.4 -26.8
vertex 11.9 -54.2 -29.5
vertex 48.9 -86.7 -118.2
endloop
endfacet
facet normal 0.096 -0.921 0.377
outer loop
vertex 48.9 -86.7 -118.2
vertex 11.9 -54.2 -29.5
vertex 32.2 -89.5 -120.8
endloop
endfacet
facet normal -0.207 0.348 0.914
outer loop
vertex -6.4 -31.2 -42.4
vertex 11.9 -54.2 -29.5
vertex 28.5 -51.4 -26.8
endloop
endfacet
facet normal 0.202 -0.354 -0.913
outer loop
vertex 13.9 -66.4 -133.8
vertex 48.9 -86.7 -118.2
vertex 32.2 -89.5 -120.8
endloop
endfacet
facet normal -0.554 -0.811 0.19
outer loop
vertex 11.9 -54.2 -29.5
vertex -1.9 -46.2 -35.6
vertex 32.2 -89.5 -120.8
endloop
endfacet
facet normal -0.555 -0.81 0.19
outer loop
vertex 32.2 -89.5 -120.8
vertex -1.9 -46.2 -35.6
vertex 18.4 -81.5 -127
endloop
endfacet
facet normal -0.198 0.355 0.914
outer loop
vertex -6.4 -31.2 -42.4
vertex -1.9 -46.2 -35.6
vertex 11.9 -54.2 -29.5
endloop
endfacet
facet normal 0.208 -0.349 -0.914
outer loop
vertex 13.9 -66.4 -133.8
vertex 32.2 -89.5 -120.8
vertex 18.4 -81.5 -127
endloop
endfacet
facet normal -0.943 -0.322 -0.085
outer loop
vertex -1.9 -46.2 -35.6
vertex -6.4 -31.2 -42.4
vertex 18.4 -81.5 -127
endloop
endfacet
facet normal -0.943 -0.32 -0.086
outer loop
vertex 18.4 -81.5 -127
vertex -6.4 -31.2 -42.4
vertex 13.9 -66.4 -133.8
endloop
endfacet
facet normal -0.943 0.322 -0.086
outer loop
vertex -6.4 31.2 -42.4
vertex -1.9 46.2 -35.6
vertex 13.9 66.4 -133.8
endloop
endfacet
facet normal -0.944 0.32 -0.086
outer loop
vertex 13.9 66.4 -133.8
vertex -1.9 46.2 -35.6
vertex 18.4 81.5 -127
endloop
endfacet
facet normal -0.554 0.811 0.19
outer loop
vertex -1.9 46.2 -35.6
vertex 11.9 54.2 -29.5
vertex 18.4 81.5 -127
endloop
endfacet
facet normal -0.555 0.81 0.19
outer loop
vertex 18.4 81.5 -127
vertex 11.9 54.2 -29.5
vertex 32.2 89.5 -120.8
endloop
endfacet
facet normal -0.198 -0.355 0.914
outer loop
vertex -6.4 31.2 -42.4
vertex 11.9 54.2 -29.5
vertex -1.9 46.2 -35.6
endloop
endfacet
facet normal 0.208 0.349 -0.914
outer loop
vertex 13.9 66.4 -133.8
vertex 18.4 81.5 -127
vertex 32.2 89.5 -120.8
endloop
endfacet
facet normal 0.094 0.921 0.377
outer loop
vertex 11.9 54.2 -29.5
vertex 28.5 51.4 -26.8
vertex 32.2 89.5 -120.8
endloop
endfacet
facet normal 0.096 0.921 0.377
outer loop
vertex 32.2 89.5 -120.8
vertex 28.5 51.4 -26.8
vertex 48.9 86.7 -118.2
endloop
endfacet
facet normal -0.207 -0.348 0.914
outer loop
vertex -6.4 31.2 -42.4
vertex 28.5 51.4 -26.8
vertex 11.9 54.2 -29.5
endloop
endfacet
facet normal 0.202 0.354 -0.913
outer loop
vertex 13.9 66.4 -133.8
vertex 32.2 89.5 -120.8
vertex 48.9 86.7 -118.2
endloop
endfacet
facet normal 0.695 0.605 0.389
outer loop
vertex 28.5 51.4 -26.8
vertex 40.3 39.2 -28.9
vertex 48.9 86.7 -118.2
endloop
endfacet
facet normal 0.7 0.6 0.387
outer loop
vertex 48.9 86.7 -118.2
vertex 40.3 39.2 -28.9
vertex 60.6 74.4 -120.3
endloop
endfacet
facet normal -0.203 -0.354 0.913
outer loop
vertex -6.4 31.2 -42.4
vertex 40.3 39.2 -28.9
vertex 28.5 51.4 -26.8
endloop
endfacet
facet normal 0.204 0.35 -0.914
outer loop
vertex 13.9 66.4 -133.8
vertex 48.9 86.7 -118.2
vertex 60.6 74.4 -120.3
endloop
endfacet
facet normal 0.976 -0.001 0.217
outer loop
vertex 40.3 39.2 -28.9
vertex 41.6 23.2 -34.8
vertex 60.6 74.4 -120.3
endloop
endfacet
facet normal 0.976 -0.001 0.217
outer loop
vertex 60.6 74.4 -120.3
vertex 41.6 23.2 -34.8
vertex 61.9 58.4 -126.2
endloop
endfacet
facet normal -0.203 -0.353 0.913
outer loop
vertex -6.4 31.2 -42.4
vertex 41.6 23.2 -34.8
vertex 40.3 39.2 -28.9
endloop
endfacet
facet normal 0.203 0.353 -0.913
outer loop
vertex 13.9 66.4 -133.8
vertex 60.6 74.4 -120.3
vertex 61.9 58.4 -126.2
endloop
endfacet
facet normal 0.798 -0.6 -0.054
outer loop
vertex 41.6 23.2 -34.8
vertex 31.9 10.9 -41.7
vertex 61.9 58.4 -126.2
endloop
endfacet
facet normal 0.798 -0.6 -0.054
outer loop
vertex 61.9 58.4 -126.2
vertex 31.9 10.9 -41.7
vertex 52.2 46.1 -133.1
endloop
endfacet
facet normal -0.203 -0.352 0.914
outer loop
vertex -6.4 31.2 -42.4
vertex 31.9 10.9 -41.7
vertex 41.6 23.2 -34.8
endloop
endfacet
facet normal 0.203 0.352 -0.914
outer loop
vertex 13.9 66.4 -133.8
vertex 61.9 58.4 -126.2
vertex 52.2 46.1 -133.1
endloop
endfacet
facet normal 0.245 -0.922 -0.301
outer loop
vertex 31.9 10.9 -41.7
vertex 15.6 8.1 -46.4
vertex 52.2 46.1 -133.1
endloop
endfacet
facet normal 0.241 -0.922 -0.302
outer loop
vertex 52.2 46.1 -133.1
vertex 15.6 8.1 -46.4
vertex 36 43.4 -137.8
endloop
endfacet
facet normal -0.203 -0.352 0.914
outer loop
vertex -6.4 31.2 -42.4
vertex 15.6 8.1 -46.4
vertex 31.9 10.9 -41.7
endloop
endfacet
facet normal 0.205 0.356 -0.912
outer loop
vertex 13.9 66.4 -133.8
vertex 52.2 46.1 -133.1
vertex 36 43.4 -137.8
endloop
endfacet
facet normal -0.421 -0.81 -0.407
outer loop
vertex 15.6 8.1 -46.4
vertex 0.5 16.1 -46.7
vertex 36 43.4 -137.8
endloop
endfacet
facet normal -0.423 -0.809 -0.407
outer loop
vertex 36 43.4 -137.8
vertex 0.5 16.1 -46.7
vertex 20.9 51.4 -138
endloop
endfacet
facet normal -0.206 -0.354 0.912
outer loop
vertex -6.4 31.2 -42.4
vertex 0.5 16.1 -46.7
vertex 15.6 8.1 -46.4
endloop
endfacet
facet normal 0.197 0.348 -0.916
outer loop
vertex 13.9 66.4 -133.8
vertex 36 43.4 -137.8
vertex 20.9 51.4 -138
endloop
endfacet
facet normal -0.892 -0.316 -0.322
outer loop
vertex 0.5 16.1 -46.7
vertex -6.4 31.2 -42.4
vertex 20.9 51.4 -138
endloop
endfacet
facet normal -0.889 -0.325 -0.323
outer loop
vertex 20.9 51.4 -138
vertex -6.4 31.2 -42.4
vertex 13.9 66.4 -133.8
endloop
endfacet
facet normal -0.716 0.372 0.591
outer loop
vertex -96.9 0 139.7
vertex -94.9 6.4 138.1
vertex -219.9 0 -9.3
endloop
endfacet
facet normal -0.716 0.372 0.591
outer loop
vertex -219.9 0 -9.3
vertex -94.9 6.4 138.1
vertex -217.9 6.4 -10.9
endloop
endfacet
facet normal -0.291 0.926 0.24
outer loop
vertex -94.9 6.4 138.1
vertex -90 9 134
vertex -217.9 6.4 -10.9
endloop
endfacet
facet normal -0.291 0.926 0.24
outer loop
vertex -217.9 6.4 -10.9
vertex -90 9 134
vertex -213 9 -15
endloop
endfacet
facet normal 0.645 -0.011 0.764
outer loop
vertex -96.9 0 139.7
vertex -90 9 134
vertex -94.9 6.4 138.1
endloop
endfacet
facet normal -0.645 0.011 -0.764
outer loop
vertex -219.9 0 -9.3
vertex -217.9 6.4 -10.9
vertex -213 9 -15
endloop
endfacet
facet normal 0.291 0.926 -0.24
outer loop
vertex -90 9 134
vertex -85.1 6.4 129.9
vertex -213 9 -15
endloop
endfacet
facet normal 0.291 0.926 -0.24
outer loop
vertex -213 9 -15
vertex -85.1 6.4 129.9
vertex -208.1 6.4 -19.1
endloop
endfacet
facet normal 0.64 -0.004 0.768
outer loop
vertex -96.9 0 139.7
vertex -85.1 6.4 129.9
vertex -90 9 134
endloop
endfacet
facet normal -0.64 0.004 -0.768
outer loop
vertex -219.9 0 -9.3
vertex -213 9 -15
vertex -208.1 6.4 -19.1
endloop
endfacet
facet normal 0.716 0.372 -0.591
outer loop
vertex -85.1 6.4 129.9
vertex -83.1 0 128.3
vertex -208.1 6.4 -19.1
endloop
endfacet
facet normal 0.716 0.372 -0.591
outer loop
vertex -208.1 6.4 -19.1
vertex -83.1 0 128.3
vertex -206.1 0 -20.7
endloop
endfacet
facet normal 0.637 0.006 0.771
outer loop
vertex -96.9 0 139.7
vertex -83.1 0 128.3
vertex -85.1 6.4 129.9
endloop
endfacet
facet normal -0.637 -0.006 -0.771
outer loop
vertex -219.9 0 -9.3
vertex -208.1 6.4 -19.1
vertex -206.1 0 -20.7
endloop
endfacet
facet normal 0.716 -0.372 -0.591
outer loop
vertex -83.1 0 128.3
vertex -85.1 -6.4 129.9
vertex -206.1 0 -20.7
endloop
endfacet
facet normal 0.716 -0.372 -0.591
outer loop
vertex -206.1 0 -20.7
vertex -85.1 -6.4 129.9
vertex -208.1 -6.4 -19.1
endloop
endfacet
facet normal 0.637 -0.006 0.771
outer loop
vertex -96.9 0 139.7
vertex -85.1 -6.4 129.9
vertex -83.1 0 128.3
endloop
endfacet
facet normal -0.637 0.006 -0.771
outer loop
vertex -219.9 0 -9.3
vertex -206.1 0 -20.7
vertex -208.1 -6.4 -19.1
endloop
endfacet
facet normal 0.291 -0.926 -0.24
outer loop
vertex -85.1 -6.4 129.9
vertex -90 -9 134
vertex -208.1 -6.4 -19.1
endloop
endfacet
facet normal 0.291 -0.926 -0.24
outer loop
vertex -208.1 -6.4 -19.1
vertex -90 -9 134
vertex -213 -9 -15
endloop
endfacet
facet normal 0.64 0.004 0.768
outer loop
vertex -96.9 0 139.7
vertex -90 -9 134
vertex -85.1 -6.4 129.9
endloop
endfacet
facet normal -0.64 -0.004 -0.768
outer loop
vertex -219.9 0 -9.3
vertex -208.1 -6.4 -19.1
vertex -213 -9 -15
endloop
endfacet
facet normal -0.291 -0.926 0.24
outer loop
vertex -90 -9 134
vertex -94.9 -6.4 138.1
vertex -213 -9 -15
endloop
endfacet
facet normal -0.291 -0.926 0.24
outer loop
vertex -213 -9 -15
vertex -94.9 -6.4 138.1
vertex -217.9 -6.4 -10.9
endloop
endfacet
facet normal 0.645 0.011 0.764
outer loop
vertex -96.9 0 139.7
vertex -94.9 -6.4 138.1
vertex -90 -9 134
endloop
endfacet
facet normal -0.645 -0.011 -0.764
outer loop
vertex -219.9 0 -9.3
vertex -213 -9 -15
vertex -217.9 -6.4 -10.9
endloop
endfacet
facet normal -0.716 -0.372 0.591
outer loop
vertex -94.9 -6.4 138.1
vertex -96.9 0 139.7
vertex -217.9 -6.4 -10.9
endloop
endfacet
facet normal -0.716 -0.372 0.591
outer loop
vertex -217.9 -6.4 -10.9
vertex -96.9 0 139.7
vertex -219.9 0 -9.3
endloop
endfacet
facet normal -0.766 0.195 0.612
outer loop
vertex -209.7 0 73.7
vertex -206.4 21.4 71
vertex -245.9 0 28.4
endloop
endfacet
facet normal -0.766 0.195 0.612
outer loop
vertex -245.9 0 28.4
vertex -206.4 21.4 71
vertex -242.6 21.4 25.7
endloop
endfacet
facet normal -0.649 0.556 0.519
outer loop
vertex -206.4 21.4 71
vertex -196.9 39.6 63.4
vertex -242.6 21.4 25.7
endloop
endfacet
facet normal -0.649 0.556 0.519
outer loop
vertex -242.6 21.4 25.7
vertex -196.9 39.6 63.4
vertex -233.1 39.6 18.1
endloop
endfacet
facet normal 0.621 0.003 0.784
outer loop
vertex -209.7 0 73.7
vertex -196.9 39.6 63.4
vertex -206.4 21.4 71
endloop
endfacet
facet normal -0.621 -0.003 -0.784
outer loop
vertex -245.9 0 28.4
vertex -242.6 21.4 25.7
vertex -233.1 39.6 18.1
endloop
endfacet
facet normal -0.433 0.832 0.346
outer loop
vertex -196.9 39.6 63.4
vertex -182.7 51.7 52.1
vertex -233.1 39.6 18.1
endloop
endfacet
facet normal -0.434 0.831 0.348
outer loop
vertex -233.1 39.6 18.1
vertex -182.7 51.7 52.1
vertex -219 51.7 6.8
endloop
endfacet
facet normal 0.621 0.003 0.784
outer loop
vertex -209.7 0 73.7
vertex -182.7 51.7 52.1
vertex -196.9 39.6 63.4
endloop
endfacet
facet normal -0.625 -0.001 -0.781
outer loop
vertex -245.9 0 28.4
vertex -233.1 39.6 18.1
vertex -219 51.7 6.8
endloop
endfacet
facet normal -0.154 0.98 0.123
outer loop
vertex -182.7 51.7 52.1
vertex -166 56 38.7
vertex -219 51.7 6.8
endloop
endfacet
facet normal -0.153 0.981 0.122
outer loop
vertex -219 51.7 6.8
vertex -166 56 38.7
vertex -202.2 56 -6.6
endloop
endfacet
facet normal 0.626 -0.001 0.78
outer loop
vertex -209.7 0 73.7
vertex -166 56 38.7
vertex -182.7 51.7 52.1
endloop
endfacet
facet normal -0.623 -0.003 -0.782
outer loop
vertex -245.9 0 28.4
vertex -219 51.7 6.8
vertex -202.2 56 -6.6
endloop
endfacet
facet normal 0.153 0.981 -0.122
outer loop
vertex -166 56 38.7
vertex -149.2 51.7 25.3
vertex -202.2 56 -6.6
endloop
endfacet
facet normal 0.154 0.98 -0.123
outer loop
vertex -202.2 56 -6.6
vertex -149.2 51.7 25.3
vertex -185.5 51.7 -20
endloop
endfacet
facet normal 0.624 0.002 0.782
outer loop
vertex -209.7 0 73.7
vertex -149.2 51.7 25.3
vertex -166 56 38.7
endloop
endfacet
facet normal -0.626 0.001 -0.78
outer loop
vertex -245.9 0 28.4
vertex -202.2 56 -6.6
vertex -185.5 51.7 -20
endloop
endfacet
facet normal 0.433 0.832 -0.347
outer loop
vertex -149.2 51.7 25.3
vertex -135.1 39.6 13.9
vertex -185.5 51.7 -20
endloop
endfacet
facet normal 0.432 0.833 -0.345
outer loop
vertex -185.5 51.7 -20
vertex -135.1 39.6 13.9
vertex -171.3 39.6 -31.4
endloop
endfacet
facet normal 0.627 -0.004 0.779
outer loop
vertex -209.7 0 73.7
vertex -135.1 39.6 13.9
vertex -149.2 51.7 25.3
endloop
endfacet
facet normal -0.626 0.001 -0.78
outer loop
vertex -245.9 0 28.4
vertex -185.5 51.7 -20
vertex -171.3 39.6 -31.4
endloop
endfacet
facet normal 0.65 0.554 -0.52
outer loop
vertex -135.1 39.6 13.9
vertex -125.6 21.4 6.4
vertex -171.3 39.6 -31.4
endloop
endfacet
facet normal 0.65 0.554 -0.52
outer loop
vertex -171.3 39.6 -31.4
vertex -125.6 21.4 6.4
vertex -161.8 21.4 -38.9
endloop
endfacet
facet normal 0.624 0.004 0.781
outer loop
vertex -209.7 0 73.7
vertex -125.6 21.4 6.4
vertex -135.1 39.6 13.9
endloop
endfacet
facet normal -0.624 -0.004 -0.781
outer loop
vertex -245.9 0 28.4
vertex -171.3 39.6 -31.4
vertex -161.8 21.4 -38.9
endloop
endfacet
facet normal 0.766 0.195 -0.612
outer loop
vertex -125.6 21.4 6.4
vertex -122.3 0 3.7
vertex -161.8 21.4 -38.9
endloop
endfacet
facet normal 0.766 0.195 -0.612
outer loop
vertex -161.8 21.4 -38.9
vertex -122.3 0 3.7
vertex -158.5 0 -41.6
endloop
endfacet
facet normal 0.625 -0.002 0.781
outer loop
vertex -209.7 0 73.7
vertex -122.3 0 3.7
vertex -125.6 21.4 6.4
endloop
endfacet
facet normal -0.625 0.002 -0.781
outer loop
vertex -245.9 0 28.4
vertex -161.8 21.4 -38.9
vertex -158.5 0 -41.6
endloop
endfacet
facet normal 0.766 -0.195 -0.612
outer loop
vertex -122.3 0 3.7
vertex -125.6 -21.4 6.4
vertex -158.5 0 -41.6
endloop
endfacet
facet normal 0.766 -0.195 -0.612
outer loop
vertex -158.5 0 -41.6
vertex -125.6 -21.4 6.4
vertex -161.8 -21.4 -38.9
endloop
endfacet
facet normal 0.625 0.002 0.781
outer loop
vertex -209.7 0 73.7
vertex -125.6 -21.4 6.4
vertex -122.3 0 3.7
endloop
endfacet
facet normal -0.625 -0.002 -0.781
outer loop
vertex -245.9 0 28.4
vertex -158.5 0 -41.6
vertex -161.8 -21.4 -38.9
endloop
endfacet
facet normal 0.65 -0.554 -0.52
outer loop
vertex -125.6 -21.4 6.4
vertex -135.1 -39.6 13.9
vertex -161.8 -21.4 -38.9
endloop
endfacet
facet normal 0.65 -0.554 -0.52
outer loop
vertex -161.8 -21.4 -38.9
vertex -135.1 -39.6 13.9
vertex -171.3 -39.6 -31.4
endloop
endfacet
facet normal 0.624 -0.004 0.781
outer loop
vertex -209.7 0 73.7
vertex -135.1 -39.6 13.9
vertex -125.6 -21.4 6.4
endloop
endfacet
facet normal -0.624 0.004 -0.781
outer loop
vertex -245.9 0 28.4
vertex -161.8 -21.4 -38.9
vertex -171.3 -39.6 -31.4
endloop
endfacet
facet normal 0.434 -0.832 -0.347
outer loop
vertex -135.1 -39.6 13.9
vertex -149.2 -51.7 25.3
vertex -171.3 -39.6 -31.4
endloop
endfacet
facet normal 0.432 -0.833 -0.346
outer loop
vertex -171.3 -39.6 -31.4
vertex -149.2 -51.7 25.3
vertex -185.5 -51.7 -20
endloop
endfacet
facet normal 0.627 0.004 0.779
outer loop
vertex -209.7 0 73.7
vertex -149.2 -51.7 25.3
vertex -135.1 -39.6 13.9
endloop
endfacet
facet normal -0.626 -0.001 -0.78
outer loop
vertex -245.9 0 28.4
vertex -171.3 -39.6 -31.4
vertex -185.5 -51.7 -20
endloop
endfacet
facet normal 0.153 -0.981 -0.123
outer loop
vertex -149.2 -51.7 25.3
vertex -166 -56 38.7
vertex -185.5 -51.7 -20
endloop
endfacet
facet normal 0.154 -0.98 -0.123
outer loop
vertex -185.5 -51.7 -20
vertex -166 -56 38.7
vertex -202.2 -56 -6.6
endloop
endfacet
facet normal 0.624 -0.002 0.782
outer loop
vertex -209.7 0 73.7
vertex -166 -56 38.7
vertex -149.2 -51.7 25.3
endloop
endfacet
facet normal -0.626 -0.001 -0.78
outer loop
vertex -245.9 0 28.4
vertex -185.5 -51.7 -20
vertex -202.2 -56 -6.6
endloop
endfacet
facet normal -0.154 -0.98 0.123
outer loop
vertex -166 -56 38.7
vertex -182.7 -51.7 52.1
vertex -202.2 -56 -6.6
endloop
endfacet
facet normal -0.153 -0.981 0.123
outer loop
vertex -202.2 -56 -6.6
vertex -182.7 -51.7 52.1
vertex -219 -51.7 6.8
endloop
endfacet
facet normal 0.626 0.001 0.78
outer loop
vertex -209.7 0 73.7
vertex -182.7 -51.7 52.1
vertex -166 -56 38.7
endloop
endfacet
facet normal -0.623 0.003 -0.782
outer loop
vertex -245.9 0 28.4
vertex -202.2 -56 -6.6
vertex -219 -51.7 6.8
endloop
endfacet
facet normal -0.433 -0.832 0.347
outer loop
vertex -182.7 -51.7 52.1
vertex -196.9 -39.6 63.4
vertex -219 -51.7 6.8
endloop
endfacet
facet normal -0.435 -0.831 0.347
outer loop
vertex -219 -51.7 6.8
vertex -196.9 -39.6 63.4
vertex -233.1 -39.6 18.1
endloop
endfacet
facet normal 0.621 -0.003 0.784
outer loop
vertex -209.7 0 73.7
vertex -196.9 -39.6 63.4
vertex -182.7 -51.7 52.1
endloop
endfacet
facet normal -0.625 0.001 -0.781
outer loop
vertex -245.9 0 28.4
vertex -219 -51.7 6.8
vertex -233.1 -39.6 18.1
endloop
endfacet
facet normal -0.649 -0.556 0.519
outer loop
vertex -196.9 -39.6 63.4
vertex -206.4 -21.4 71
vertex -233.1 -39.6 18.1
endloop
endfacet
facet normal -0.649 -0.556 0.519
outer loop
vertex -233.1 -39.6 18.1
vertex -206.4 -21.4 71
vertex -242.6 -21.4 25.7
endloop
endfacet
facet normal 0.621 -0.003 0.784
outer loop
vertex -209.7 0 73.7
vertex -206.4 -21.4 71
vertex -196.9 -39.6 63.4
endloop
endfacet
facet normal -0.621 0.003 -0.784
outer loop
vertex -245.9 0 28.4
vertex -233.1 -39.6 18.1
vertex -242.6 -21.4 25.7
endloop
endfacet
facet normal -0.766 -0.195 0.612
outer loop
vertex -206.4 -21.4 71
vertex -209.7 0 73.7
vertex -242.6 -21.4 25.7
endloop
endfacet
facet normal -0.766 -0.195 0.612
outer loop
vertex -242.6 -21.4 25.7
vertex -209.7 0 73.7
vertex -245.9 0 28.4
endloop
endfacet
facet normal 0.376 0 0.926
outer loop
vertex 20 54 159
vertex 26.4 54 156.4
vertex 20 57 159
endloop
endfacet
facet normal 0.376 0 0.926
outer loop
vertex 20 57 159
vertex 26.4 54 156.4
vertex 26.4 57 156.4
endloop
endfacet
facet normal 0.926 0 0.376
outer loop
vertex 26.4 54 156.4
vertex 29 54 150
vertex 26.4 57 156.4
endloop
endfacet
facet normal 0.926 0 0.376
outer loop
vertex 26.4 57 156.4
vertex 29 54 150
vertex 29 57 150
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 20 54 159
vertex 29 54 150
vertex 26.4 54 156.4
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 20 57 159
vertex 26.4 57 156.4
vertex 29 57 150
endloop
endfacet
facet normal 0.926 0 -0.376
outer loop
vertex 29 54 150
vertex 26.4 54 143.6
vertex 29 57 150
endloop
endfacet
facet normal 0.926 0 -0.376
outer loop
vertex 29 57 150
vertex 26.4 54 143.6
vertex 26.4 57 143.6
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 20 54 159
vertex 26.4 54 143.6
vertex 29 54 150
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 20 57 159
vertex 29 57 150
vertex 26.4 57 143.6
endloop
endfacet
facet normal 0.376 0 -0.926
outer loop
vertex 26.4 54 143.6
vertex 20 54 141
vertex 26.4 57 143.6
endloop
endfacet
facet normal 0.376 0 -0.926
outer loop
vertex 26.4 57 143.6
vertex 20 54 141
vertex 20 57 141
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 20 54 159
vertex 20 54 141
vertex 26.4 54 143.6
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 20 57 159
vertex 26.4 57 143.6
vertex 20 57 141
endloop
endfacet
facet normal -0.376 0 -0.926
outer loop
vertex 20 54 141
vertex 13.6 54 143.6
vertex 20 57 141
endloop
endfacet
facet normal -0.376 0 -0.926
outer loop
vertex 20 57 141
vertex 13.6 54 143.6
vertex 13.6 57 143.6
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 20 54 159
vertex 13.6 54 143.6
vertex 20 54 141
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 20 57 159
vertex 20 57 141
vertex 13.6 57 143.6
endloop
endfacet
facet normal -0.926 0 -0.376
outer loop
vertex 13.6 54 143.6
vertex 11 54 150
vertex 13.6 57 143.6
endloop
endfacet
facet normal -0.926 0 -0.376
outer loop
vertex 13.6 57 143.6
vertex 11 54 150
vertex 11 57 150
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 20 54 159
vertex 11 54 150
vertex 13.6 54 143.6
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 20 57 159
vertex 13.6 57 143.6
vertex 11 57 150
endloop
endfacet
facet normal -0.926 0 0.376
outer loop
vertex 11 54 150
vertex 13.6 54 156.4
vertex 11 57 150
endloop
endfacet
facet normal -0.926 0 0.376
outer loop
vertex 11 57 150
vertex 13.6 54 156.4
vertex 13.6 57 156.4
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 20 54 159
vertex 13.6 54 156.4
vertex 11 54 150
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 20 57 159
vertex 11 57 150
vertex 13.6 57 156.4
endloop
endfacet
facet normal -0.376 0 0.926
outer loop
vertex 13.6 54 156.4
vertex 20 54 159
vertex 13.6 57 156.4
endloop
endfacet
facet normal -0.376 0 0.926
outer loop
vertex 13.6 57 156.4
vertex 20 54 159
vertex 20 57 159
endloop
endfacet
facet normal 0.376 0 -0.926
outer loop
vertex 20 -54 141
vertex 26.4 -54 143.6
vertex 20 -57 141
endloop
endfacet
facet normal 0.376 0 -0.926
outer loop
vertex 20 -57 141
vertex 26.4 -54 143.6
vertex 26.4 -57 143.6
endloop
endfacet
facet normal 0.926 0 -0.376
outer loop
vertex 26.4 -54 143.6
vertex 29 -54 150
vertex 26.4 -57 143.6
endloop
endfacet
facet normal 0.926 0 -0.376
outer loop
vertex 26.4 -57 143.6
vertex 29 -54 150
vertex 29 -57 150
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 20 -54 141
vertex 29 -54 150
vertex 26.4 -54 143.6
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 20 -57 141
vertex 26.4 -57 143.6
vertex 29 -57 150
endloop
endfacet
facet normal 0.926 0 0.376
outer loop
vertex 29 -54 150
vertex 26.4 -54 156.4
vertex 29 -57 150
endloop
endfacet
facet normal 0.926 0 0.376
outer loop
vertex 29 -57 150
vertex 26.4 -54 156.4
vertex 26.4 -57 156.4
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 20 -54 141
vertex 26.4 -54 156.4
vertex 29 -54 150
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 20 -57 141
vertex 29 -57 150
vertex 26.4 -57 156.4
endloop
endfacet
facet normal 0.376 0 0.926
outer loop
vertex 26.4 -54 156.4
vertex 20 -54 159
vertex 26.4 -57 156.4
endloop
endfacet
facet normal 0.376 0 0.926
outer loop
vertex 26.4 -57 156.4
vertex 20 -54 159
vertex 20 -57 159
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 20 -54 141
vertex 20 -54 159
vertex 26.4 -54 156.4
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 20 -57 141
vertex 26.4 -57 156.4
vertex 20 -57 159
endloop
endfacet
facet normal -0.376 0 0.926
outer loop
vertex 20 -54 159
vertex 13.6 -54 156.4
vertex 20 -57 159
endloop
endfacet
facet normal -0.376 0 0.926
outer loop
vertex 20 -57 159
vertex 13.6 -54 156.4
vertex 13.6 -57 156.4
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 20 -54 141
vertex 13.6 -54 156.4
vertex 20 -54 159
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 20 -57 141
vertex 20 -57 159
vertex 13.6 -57 156.4
endloop
endfacet
facet normal -0.926 0 0.376
outer loop
vertex 13.6 -54 156.4
vertex 11 -54 150
vertex 13.6 -57 156.4
endloop
endfacet
facet normal -0.926 0 0.376
outer loop
vertex 13.6 -57 156.4
vertex 11 -54 150
vertex 11 -57 150
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 20 -54 141
vertex 11 -54 150
vertex 13.6 -54 156.4
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 20 -57 141
vertex 13.6 -57 156.4
vertex 11 -57 150
endloop
endfacet
facet normal -0.926 0 -0.376
outer loop
vertex 11 -54 150
vertex 13.6 -54 143.6
vertex 11 -57 150
endloop
endfacet
facet normal -0.926 0 -0.376
outer loop
vertex 11 -57 150
vertex 13.6 -54 143.6
vertex 13.6 -57 143.6
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 20 -54 141
vertex 13.6 -54 143.6
vertex 11 -54 150
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 20 -57 141
vertex 11 -57 150
vertex 13.6 -57 143.6
endloop
endfacet
facet normal -0.376 0 -0.926
outer loop
vertex 13.6 -54 143.6
vertex 20 -54 141
vertex 13.6 -57 143.6
endloop
endfacet
facet normal -0.376 0 -0.926
outer loop
vertex 13.6 -57 143.6
vertex 20 -54 141
vertex 20 -57 141
endloop
endfacet
facet normal -0.002 0.384 -0.923
outer loop
vertex -43.3 61.2 0.6
vertex -43.4 62.4 1.1
vertex 34 61.9 0.7
endloop
endfacet
facet normal -0.354 0.786 -0.507
outer loop
vertex -43.4 62.4 1.1
vertex -53.5 57.6 0.7
vertex -43.8 62.8 2
endloop
endfacet
facet normal 0.001 0.003 -1
outer loop
vertex -43.3 61.2 0.6
vertex 34 61.9 0.7
vertex 46.9 56 0.7
endloop
endfacet
facet normal -0.14 0.371 -0.918
outer loop
vertex -53.5 57.6 0.7
vertex -43.4 62.4 1.1
vertex -43.3 61.2 0.6
endloop
endfacet
facet normal 0 -0.027 -1
outer loop
vertex -53.5 57.6 0.7
vertex -43.3 61.2 0.6
vertex 46.9 56 0.7
endloop
endfacet
facet normal 0.369 0.631 -0.682
outer loop
vertex 45 58.3 1.8
vertex 46.9 56 0.7
vertex 40.5 60.5 1.4
endloop
endfacet
facet normal 0.183 0.4 -0.898
outer loop
vertex 34 61.9 0.7
vertex 40.5 60.5 1.4
vertex 46.9 56 0.7
endloop
endfacet
facet normal 0.442 0.523 -0.729
outer loop
vertex 46.9 56 0.7
vertex 50.3 54.8 1.9
vertex 54.8 50.3 1.4
endloop
endfacet
facet normal 0.269 0.259 -0.928
outer loop
vertex 46.9 56 0.7
vertex 54.8 50.3 1.4
vertex 57.2 45.3 0.7
endloop
endfacet
facet normal -0.234 0.131 -0.963
outer loop
vertex -58.2 52.9 1.2
vertex -53.5 57.6 0.7
vertex -61.9 41.9 0.6
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex 58 -59.9 0.7
vertex -53.5 57.6 0.7
vertex 46.9 56 0.7
endloop
endfacet
facet normal -0.438 0.195 -0.878
outer loop
vertex -62.1 45.5 1.5
vertex -58.2 52.9 1.2
vertex -61.9 41.9 0.6
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex -53.5 57.6 0.7
vertex 58 -59.9 0.7
vertex -56.7 -47.4 0.7
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex 58 -59.9 0.7
vertex 46.9 56 0.7
vertex 57.2 45.3 0.7
endloop
endfacet
facet normal 0.463 0.187 -0.866
outer loop
vertex 57.2 45.3 0.7
vertex 60.8 40.1 1.5
vertex 62.2 33.4 0.8
endloop
endfacet
facet normal 0.013 0 -1
outer loop
vertex -61.9 41.9 0.6
vertex -53.5 57.6 0.7
vertex -56.7 -47.4 0.7
endloop
endfacet
facet normal -0.385 -0.001 -0.923
outer loop
vertex -61.9 41.9 0.6
vertex -61.8 -31.7 0.6
vertex -63 -31.3 1.1
endloop
endfacet
facet normal -0.629 0.004 -0.777
outer loop
vertex -63 -31.3 1.1
vertex -63.4 39.1 1.8
vertex -61.9 41.9 0.6
endloop
endfacet
facet normal -0.025 0 -1
outer loop
vertex 57.2 45.3 0.7
vertex 61.9 -54.5 0.6
vertex 58 -59.9 0.7
endloop
endfacet
facet normal 0.02 0 -1
outer loop
vertex -61.8 -31.7 0.6
vertex -61.9 41.9 0.6
vertex -56.7 -47.4 0.7
endloop
endfacet
facet normal -0.412 -0.104 -0.905
outer loop
vertex -62.3 -36.7 1.4
vertex -63 -31.3 1.1
vertex -61.8 -31.7 0.6
endloop
endfacet
facet normal -0.404 -0.105 -0.909
outer loop
vertex -62.3 -36.7 1.4
vertex -61.8 -31.7 0.6
vertex -59.6 -44.5 1.1
endloop
endfacet
facet normal 0.025 0.002 -1
outer loop
vertex 57.2 45.3 0.7
vertex 62.2 33.4 0.8
vertex 61.9 -54.5 0.6
endloop
endfacet
facet normal -0.208 -0.074 -0.975
outer loop
vertex -59.6 -44.5 1.1
vertex -61.8 -31.7 0.6
vertex -56.7 -47.4 0.7
endloop
endfacet
facet normal -0.45 -0.336 -0.827
outer loop
vertex -59.6 -44.5 1.1
vertex -56.7 -47.4 0.7
vertex -55.3 -51 1.4
endloop
endfacet
facet normal -0.259 -0.28 -0.924
outer loop
vertex -55.3 -51 1.4
vertex -56.7 -47.4 0.7
vertex -45.1 -58.1 0.7
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex -45.1 -58.1 0.7
vertex -56.7 -47.4 0.7
vertex 58 -59.9 0.7
endloop
endfacet
facet normal -0.325 -0.381 -0.866
outer loop
vertex -50.7 -55.6 1.7
vertex -55.3 -51 1.4
vertex -45.1 -58.1 0.7
endloop
endfacet
facet normal 0.695 -0.511 -0.506
outer loop
vertex 60.2 -57.8 1.6
vertex 58 -59.9 0.7
vertex 61.9 -54.5 0.6
endloop
endfacet
facet normal -0.387 -0.581 -0.716
outer loop
vertex -50.7 -55.6 1.7
vertex -45.1 -58.1 0.7
vertex -45.3 -59.2 1.7
endloop
endfacet
facet normal 0.001 0.032 -0.999
outer loop
vertex -29.7 -61.5 0.6
vertex -45.1 -58.1 0.7
vertex 58 -59.9 0.7
endloop
endfacet
facet normal 0.001 -0.002 -1
outer loop
vertex -29.7 -61.5 0.6
vertex 58 -59.9 0.7
vertex 54.4 -62.1 0.7
endloop
endfacet
facet normal -0.274 -0.619 -0.736
outer loop
vertex -45.3 -59.2 1.7
vertex -45.1 -58.1 0.7
vertex -39.8 -61.4 1.5
endloop
endfacet
facet normal -0.067 -0.275 -0.959
outer loop
vertex -45.1 -58.1 0.7
vertex -29.7 -61.5 0.6
vertex -35.2 -62.6 1.3
endloop
endfacet
facet normal -0.16 -0.467 -0.87
outer loop
vertex -39.8 -61.4 1.5
vertex -45.1 -58.1 0.7
vertex -35.2 -62.6 1.3
endloop
endfacet
facet normal 0 -0.224 -0.975
outer loop
vertex -29.7 -61.5 0.6
vertex 54.4 -62.1 0.7
vertex -31.4 -62.8 0.9
endloop
endfacet
facet normal 0.002 -0.503 -0.864
outer loop
vertex -31.4 -62.8 0.9
vertex 54.4 -62.1 0.7
vertex 48.1 -63.5 1.5
endloop
endfacet
facet normal -0.109 -0.086 -0.99
outer loop
vertex -35.2 -62.6 1.3
vertex -29.7 -61.5 0.6
vertex -31.4 -62.8 0.9
endloop
endfacet
facet normal -0.002 -0.784 -0.621
outer loop
vertex -8 -63.5 1.7
vertex -31.4 -62.8 0.9
vertex 48.1 -63.5 1.5
endloop
endfacet
facet normal -0.003 -0.794 -0.607
outer loop
vertex -28.3 -63.5 1.8
vertex -31.4 -62.8 0.9
vertex -8 -63.5 1.7
endloop
endfacet
facet normal 0.003 0.873 -0.488
outer loop
vertex -43.4 62.4 1.1
vertex 32.5 62.8 2.3
vertex 34 61.9 0.7
endloop
endfacet
facet normal 0.003 0.867 -0.499
outer loop
vertex -43.4 62.4 1.1
vertex -12.6 62.8 2
vertex 32.5 62.8 2.3
endloop
endfacet
facet normal 0 0.914 -0.406
outer loop
vertex -43.4 62.4 1.1
vertex -43.8 62.8 2
vertex -12.6 62.8 2
endloop
endfacet
facet normal 0.446 0.658 -0.606
outer loop
vertex 46.9 56 0.7
vertex 45 58.3 1.8
vertex 50.3 54.8 1.9
endloop
endfacet
facet normal 0.66 0.405 -0.633
outer loop
vertex 58.5 44.9 1.8
vertex 57.2 45.3 0.7
vertex 54.8 50.3 1.4
endloop
endfacet
facet normal 0.665 0.359 -0.655
outer loop
vertex 57.2 45.3 0.7
vertex 58.5 44.9 1.8
vertex 60.8 40.1 1.5
endloop
endfacet
facet normal -0.748 0.121 -0.652
outer loop
vertex -61.9 41.9 0.6
vertex -63.4 39.1 1.8
vertex -62.1 45.5 1.5
endloop
endfacet
facet normal 0.939 0.003 -0.345
outer loop
vertex 62.9 32.5 2.7
vertex 62.9 -52 2
vertex 62.2 33.4 0.8
endloop
endfacet
facet normal 0.815 -0.001 -0.58
outer loop
vertex 62.2 33.4 0.8
vertex 62.9 -52 2
vertex 61.9 -54.5 0.6
endloop
endfacet
facet normal 0.232 0.924 -0.303
outer loop
vertex 34 61.9 0.7
vertex 32.5 62.8 2.3
vertex 40.5 60.5 1.4
endloop
endfacet
facet normal 0.944 0.223 -0.242
outer loop
vertex 62.2 33.4 0.8
vertex 60.8 40.1 1.5
vertex 62.9 32.5 2.7
endloop
endfacet
facet normal 0 -0.999 -0.045
outer loop
vertex -8 -63.5 1.7
vertex 48.1 -63.5 1.5
vertex 3.8 -63.6 3.9
endloop
endfacet
facet normal -0.447 0.878 -0.173
outer loop
vertex -43.8 62.8 2
vertex -53.5 57.6 0.7
vertex -51.9 59.4 5.7
endloop
endfacet
facet normal -0.708 0.705 -0.027
outer loop
vertex -53.5 57.6 0.7
vertex -58.2 52.9 1.2
vertex -51.9 59.4 5.7
endloop
endfacet
facet normal -0.882 0.46 -0.105
outer loop
vertex -58.2 52.9 1.2
vertex -62.1 45.5 1.5
vertex -61.9 47 6.4
endloop
endfacet
facet normal -0.994 -0.005 -0.108
outer loop
vertex -63.4 39.1 1.8
vertex -63 -31.3 1.1
vertex -63.4 -29.4 4.7
endloop
endfacet
facet normal 0 0.993 -0.12
outer loop
vertex -43.8 62.8 2
vertex -16.1 63.5 7.8
vertex -12.6 62.8 2
endloop
endfacet
facet normal -0.113 0.896 0.429
outer loop
vertex -43.8 62.8 2
vertex -33.5 62.8 4.7
vertex -16.1 63.5 7.8
endloop
endfacet
facet normal -0.671 0.732 -0.118
outer loop
vertex -58.2 52.9 1.2
vertex -58.4 53.6 6.7
vertex -51.9 59.4 5.7
endloop
endfacet
facet normal -0.878 0.47 -0.092
outer loop
vertex -58.4 53.6 6.7
vertex -58.2 52.9 1.2
vertex -61.9 47 6.4
endloop
endfacet
facet normal -0.979 0.201 0.045
outer loop
vertex -63.4 39.1 1.8
vertex -63.3 38.5 6.7
vertex -62.1 45.5 1.5
endloop
endfacet
facet normal -1 0.001 0.021
outer loop
vertex -63.3 38.5 6.7
vertex -63.4 39.1 1.8
vertex -63.4 -29.4 4.7
endloop
endfacet
facet normal -0.037 -0.987 0.156
outer loop
vertex -8 -63.5 1.7
vertex 3.8 -63.6 3.9
vertex -4 -63.1 5.2
endloop
endfacet
facet normal -0.004 1 0.015
outer loop
vertex -43.8 62.8 2
vertex -44.4 62.7 8.5
vertex -33.5 62.8 4.7
endloop
endfacet
facet normal -0.396 0.918 -0.022
outer loop
vertex -44.4 62.7 8.5
vertex -43.8 62.8 2
vertex -51.9 59.4 5.7
endloop
endfacet
facet normal -0.987 0.162 -0.009
outer loop
vertex -62.1 45.5 1.5
vertex -63.3 38.5 6.7
vertex -61.9 47 6.4
endloop
endfacet
facet normal 0.005 -0.998 0.058
outer loop
vertex 3.8 -63.6 3.9
vertex 48.1 -63.5 1.5
vertex 19.2 -63.4 5.9
endloop
endfacet
facet normal 0.01 -1 0.023
outer loop
vertex 3.8 -63.6 3.9
vertex 19.2 -63.4 5.9
vertex 12.6 -63.4 8.7
endloop
endfacet
facet normal 0.016 -0.753 0.658
outer loop
vertex 5.4 -58.5 5.2
vertex -5.5 -57.6 6.5
vertex -4.4 -58.8 5.1
endloop
endfacet
facet normal 0.012 -0.771 0.637
outer loop
vertex 4.8 -57.6 6.3
vertex -5.5 -57.6 6.5
vertex 5.4 -58.5 5.2
endloop
endfacet
facet normal -0.011 0.022 1
outer loop
vertex -4 -63.1 5.2
vertex 5.4 -58.5 5.2
vertex -4.4 -58.8 5.1
endloop
endfacet
facet normal -0.028 0.057 0.998
outer loop
vertex -4 -63.1 5.2
vertex 4.8 -62.3 5.4
vertex 5.4 -58.5 5.2
endloop
endfacet
facet normal 0.056 -0.773 0.632
outer loop
vertex -4 -63.1 5.2
vertex 3.8 -63.6 3.9
vertex 4.8 -62.3 5.4
endloop
endfacet
facet normal 0.053 -0.997 0.053
outer loop
vertex -8 -63.5 1.7
vertex -4 -63.1 5.2
vertex -10.6 -63.3 8.1
endloop
endfacet
facet normal 0.002 0.973 -0.229
outer loop
vertex -16.1 63.5 7.8
vertex -33.5 62.8 4.7
vertex -33.2 63.6 8.1
endloop
endfacet
facet normal -0.291 0.91 -0.295
outer loop
vertex -44.4 62.7 8.5
vertex -51.9 59.4 5.7
vertex -53.9 60.8 12
endloop
endfacet
facet normal 0.396 -0.52 0.757
outer loop
vertex -12.7 -57.7 10.2
vertex -4.4 -58.8 5.1
vertex -5.5 -57.6 6.5
endloop
endfacet
facet normal -0.336 -0.775 0.535
outer loop
vertex 4.8 -62.3 5.4
vertex 12.6 -63.4 8.7
vertex 13 -62.4 10.4
endloop
endfacet
facet normal -0.39 -0.551 0.738
outer loop
vertex 4.8 -62.3 5.4
vertex 3.8 -63.6 3.9
vertex 12.6 -63.4 8.7
endloop
endfacet
facet normal 0.129 -0.988 0.083
outer loop
vertex -8 -63.5 1.7
vertex -10.6 -63.3 8.1
vertex -15.5 -63.5 13.3
endloop
endfacet
facet normal -0.519 0.126 0.846
outer loop
vertex 4.8 -62.3 5.4
vertex 12.9 -58.5 9.8
vertex 5.4 -58.5 5.2
endloop
endfacet
facet normal 0.507 -0.13 0.852
outer loop
vertex -10.6 -63.3 8.1
vertex -4.4 -58.8 5.1
vertex -12.7 -57.7 10.2
endloop
endfacet
facet normal 0.4 0.058 0.915
outer loop
vertex -4.4 -58.8 5.1
vertex -10.6 -63.3 8.1
vertex -4 -63.1 5.2
endloop
endfacet
facet normal -0.652 0.669 -0.356
outer loop
vertex -53.9 60.8 12
vertex -51.9 59.4 5.7
vertex -58.4 53.6 6.7
endloop
endfacet
facet normal -1 0.002 -0.016
outer loop
vertex -63.4 45.9 13.7
vertex -63.3 38.5 6.7
vertex -63.4 20.7 10.8
endloop
endfacet
facet normal -1 0.002 -0.016
outer loop
vertex -63.4 20.7 10.8
vertex -63.3 38.5 6.7
vertex -63.4 -29.4 4.7
endloop
endfacet
facet normal -0.305 -0.812 0.498
outer loop
vertex 12.9 -58.5 9.8
vertex 4.8 -57.6 6.3
vertex 5.4 -58.5 5.2
endloop
endfacet
facet normal -0.001 -1 -0.028
outer loop
vertex -5.5 -57.6 6.5
vertex 4.8 -57.6 6.3
vertex -12.7 -57.7 10.2
endloop
endfacet
facet normal -0.516 0.117 0.849
outer loop
vertex 12.9 -58.5 9.8
vertex 4.8 -62.3 5.4
vertex 13 -62.4 10.4
endloop
endfacet
facet normal -0.794 0.44 -0.42
outer loop
vertex -61.3 55.9 14.6
vertex -58.4 53.6 6.7
vertex -61.9 47 6.4
endloop
endfacet
facet normal -0.928 0.285 -0.241
outer loop
vertex -61.3 55.9 14.6
vertex -61.9 47 6.4
vertex -62.5 50.3 12.6
endloop
endfacet
facet normal -0.972 0.154 -0.176
outer loop
vertex -61.9 47 6.4
vertex -63.3 38.5 6.7
vertex -62.5 50.3 12.6
endloop
endfacet
facet normal -0.223 -0.935 0.276
outer loop
vertex 4.8 -57.6 6.3
vertex 12.9 -58.5 9.8
vertex 13.5 -57.7 13
endloop
endfacet
facet normal 0.002 -1 -0.017
outer loop
vertex 4.8 -57.6 6.3
vertex 13.5 -57.7 13
vertex -12.7 -57.7 10.2
endloop
endfacet
facet normal 0.006 1 0.029
outer loop
vertex -33.2 63.6 8.1
vertex -28.9 63.4 14.1
vertex -16.1 63.5 7.8
endloop
endfacet
facet normal -0.086 0.971 -0.221
outer loop
vertex -44.4 62.7 8.5
vertex -33.2 63.6 8.1
vertex -33.5 62.8 4.7
endloop
endfacet
facet normal 0.727 0.016 0.686
outer loop
vertex -15.5 -63.5 13.3
vertex -10.6 -63.3 8.1
vertex -12.7 -57.7 10.2
endloop
endfacet
facet normal -0.004 -1 -0.004
outer loop
vertex 48.1 -63.5 1.5
vertex 18.2 -63.5 29.7
vertex 19.2 -63.4 5.9
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 12.6 -63.4 8.7
vertex 19.2 -63.4 5.9
vertex 17.3 -63.4 17.9
endloop
endfacet
facet normal 0 1 0
outer loop
vertex -12.6 62.8 2
vertex -12.8 62.8 44.9
vertex 32.5 62.8 2.3
endloop
endfacet
facet normal -0.316 0.866 -0.387
outer loop
vertex -53.9 60.8 12
vertex -49.8 63.5 14.7
vertex -44.4 62.7 8.5
endloop
endfacet
facet normal -0.505 0.694 -0.514
outer loop
vertex -53.9 60.8 12
vertex -58.4 53.6 6.7
vertex -59 59.9 15.8
endloop
endfacet
facet normal -0.972 0.155 -0.177
outer loop
vertex -62.5 50.3 12.6
vertex -63.3 38.5 6.7
vertex -63.4 45.9 13.7
endloop
endfacet
facet normal -1 0 0
outer loop
vertex -63.4 20.7 10.8
vertex -63.4 -29.4 4.7
vertex -63.4 17.5 33
endloop
endfacet
facet normal -0.707 -0.707 0
outer loop
vertex -55.5 -50.8 48.7
vertex -55.3 -51 1.4
vertex -50.7 -55.6 1.7
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 48.1 -63.5 1.5
vertex 48.1 -63.5 48.1
vertex 18.2 -63.5 29.7
endloop
endfacet
facet normal -0.038 -0.999 -0.024
outer loop
vertex -8 -63.5 1.7
vertex -15.5 -63.5 13.3
vertex -24.1 -63.4 22.5
endloop
endfacet
facet normal -0.086 0.976 -0.2
outer loop
vertex -33.2 63.6 8.1
vertex -44.4 62.7 8.5
vertex -49.8 63.5 14.7
endloop
endfacet
facet normal 0.276 0.961 -0.004
outer loop
vertex 40.5 60.5 1.4
vertex 32.5 62.8 2.3
vertex 32.9 62.9 48.3
endloop
endfacet
facet normal -0.724 0.544 -0.424
outer loop
vertex -58.4 53.6 6.7
vertex -61.3 55.9 14.6
vertex -59 59.9 15.8
endloop
endfacet
facet normal 0.551 0.834 0.001
outer loop
vertex 50.1 54.9 48.7
vertex 50.3 54.8 1.9
vertex 45 58.3 1.8
endloop
endfacet
facet normal 0.902 0.432 0
outer loop
vertex 58.5 44.9 1.8
vertex 60.5 40.7 48.7
vertex 60.8 40.1 1.5
endloop
endfacet
facet normal -0.999 -0.005 0.04
outer loop
vertex -63.4 45.9 13.7
vertex -63.4 20.7 10.8
vertex -63.3 31 14.5
endloop
endfacet
facet normal -0.422 -0.858 0.294
outer loop
vertex 12.9 -58.5 9.8
vertex 17.3 -58.1 17.3
vertex 13.5 -57.7 13
endloop
endfacet
facet normal 0.521 -0.853 -0.003
outer loop
vertex 54.4 -62.1 0.7
vertex 58 -59.9 0.7
vertex 54.7 -62.1 49
endloop
endfacet
facet normal 0 -1 0.005
outer loop
vertex -8 -63.5 1.7
vertex -24.1 -63.4 22.5
vertex -28.3 -63.5 1.8
endloop
endfacet
facet normal 0.006 1 0.029
outer loop
vertex -33.2 63.6 8.1
vertex -49.8 63.5 14.7
vertex -28.9 63.4 14.1
endloop
endfacet
facet normal -0.945 -0.327 -0.001
outer loop
vertex -59.8 -44.1 48.9
vertex -62.3 -36.7 1.4
vertex -59.6 -44.5 1.1
endloop
endfacet
facet normal 0.816 -0.089 0.571
outer loop
vertex -16.4 -58.3 15.4
vertex -15.5 -63.5 13.3
vertex -12.7 -57.7 10.2
endloop
endfacet
facet normal 0.217 -0.976 0
outer loop
vertex 48.1 -63.5 1.5
vertex 54.4 -62.1 0.7
vertex 48.1 -63.5 48.1
endloop
endfacet
facet normal 0.208 -0.978 -0.001
outer loop
vertex 54.4 -62.1 0.7
vertex 54.7 -62.1 49
vertex 48.1 -63.5 48.1
endloop
endfacet
facet normal -0.822 -0.385 0.42
outer loop
vertex 13 -62.4 10.4
vertex 12.6 -63.4 8.7
vertex 17.3 -63.4 17.9
endloop
endfacet
facet normal 0.707 0.707 0.002
outer loop
vertex 50.3 54.8 1.9
vertex 50.1 54.9 48.7
vertex 54.8 50.3 1.4
endloop
endfacet
facet normal 0.825 0.565 -0.002
outer loop
vertex 54.9 50.3 48.7
vertex 58.5 44.9 1.8
vertex 54.8 50.3 1.4
endloop
endfacet
facet normal 1 0 0
outer loop
vertex 62.9 32.5 2.7
vertex 62.9 -51.8 47.9
vertex 62.9 -52 2
endloop
endfacet
facet normal -0.992 -0.129 -0.003
outer loop
vertex -63 -31.3 1.1
vertex -62.3 -36.7 1.4
vertex -62.5 -36.4 48.9
endloop
endfacet
facet normal -0.555 -0.832 0.001
outer loop
vertex -45.4 -59.1 48.2
vertex -50.7 -55.6 1.7
vertex -45.3 -59.2 1.7
endloop
endfacet
facet normal -0.862 0.055 0.503
outer loop
vertex 13 -62.4 10.4
vertex 17.3 -58.1 17.3
vertex 12.9 -58.5 9.8
endloop
endfacet
facet normal 0.938 0.023 0.345
outer loop
vertex -16.4 -58.3 15.4
vertex -16.4 -62.8 15.7
vertex -15.5 -63.5 13.3
endloop
endfacet
facet normal 0.439 0.898 -0.003
outer loop
vertex 45 58.3 1.8
vertex 40.5 60.5 1.4
vertex 43.7 59.1 48.9
endloop
endfacet
facet normal -1 0 0
outer loop
vertex -63.4 17.5 33
vertex -63.4 -29.4 4.7
vertex -63.4 -29.9 48.4
endloop
endfacet
facet normal -0.998 -0.056 0.004
outer loop
vertex -62.7 -32.8 49.3
vertex -63 -31.3 1.1
vertex -62.5 -36.4 48.9
endloop
endfacet
facet normal -0.834 -0.552 -0.001
outer loop
vertex -55.5 -50.8 48.7
vertex -59.6 -44.5 1.1
vertex -55.3 -51 1.4
endloop
endfacet
facet normal 0.929 -0.37 -0.002
outer loop
vertex 61.9 -54.5 0.6
vertex 62.9 -52 2
vertex 62.5 -53.3 49.4
endloop
endfacet
facet normal -0.231 -0.973 0.001
outer loop
vertex -31.4 -62.8 0.9
vertex -28.3 -63.5 47.5
vertex -30.4 -63 49.2
endloop
endfacet
facet normal -0.22 -0.975 0
outer loop
vertex -28.3 -63.5 47.5
vertex -31.4 -62.8 0.9
vertex -28.3 -63.5 1.8
endloop
endfacet
facet normal 0.964 0.266 0.001
outer loop
vertex 60.8 40.1 1.5
vertex 62.8 32.7 44.8
vertex 62.9 32.5 2.7
endloop
endfacet
facet normal 0.198 0.98 0.001
outer loop
vertex -12.8 62.8 44.9
vertex -12.6 62.8 2
vertex -16.1 63.5 7.8
endloop
endfacet
facet normal -0.942 0.337 0.007
outer loop
vertex 32.5 62.8 2.3
vertex 32.8 62.7 44.7
vertex 32.9 62.9 48.3
endloop
endfacet
facet normal -0.524 0.652 -0.549
outer loop
vertex -57.8 67.6 23.8
vertex -53.9 60.8 12
vertex -59 59.9 15.8
endloop
endfacet
facet normal -0.965 -0.021 -0.262
outer loop
vertex -65.6 36.9 22.5
vertex -63.4 45.9 13.7
vertex -63.3 31 14.5
endloop
endfacet
facet normal -0.863 0.057 0.502
outer loop
vertex 17.3 -58.1 17.3
vertex 13 -62.4 10.4
vertex 17.3 -63.4 17.9
endloop
endfacet
facet normal -0.189 0.823 -0.536
outer loop
vertex -49.8 63.5 14.7
vertex -53.9 60.8 12
vertex -57.8 67.6 23.8
endloop
endfacet
facet normal -0.848 0.33 -0.415
outer loop
vertex -64.8 51.3 18.1
vertex -61.3 55.9 14.6
vertex -62.5 50.3 12.6
endloop
endfacet
facet normal -0.913 0.087 -0.398
outer loop
vertex -62.5 50.3 12.6
vertex -63.4 45.9 13.7
vertex -64.8 51.3 18.1
endloop
endfacet
facet normal -0.974 -0.123 -0.19
outer loop
vertex -65.6 36.9 22.5
vertex -63.3 31 14.5
vertex -64.2 31.5 18.8
endloop
endfacet
facet normal -0.981 -0.097 -0.17
outer loop
vertex -63.3 31 14.5
vertex -63.3 21.9 19.7
vertex -64.1 23.7 23.3
endloop
endfacet
facet normal -1 0.006 0.01
outer loop
vertex -63.3 31 14.5
vertex -63.4 20.7 10.8
vertex -63.3 21.9 19.7
endloop
endfacet
facet normal -0.002 0.973 -0.231
outer loop
vertex -49.8 63.5 14.7
vertex -35.4 65 20.9
vertex -28.9 63.4 14.1
endloop
endfacet
facet normal -0.011 1 -0.006
outer loop
vertex -28.9 63.4 14.1
vertex -23.4 63.5 20.8
vertex -16.1 63.5 7.8
endloop
endfacet
facet normal 0.122 0.986 -0.115
outer loop
vertex -28.9 63.4 14.1
vertex -35.4 65 20.9
vertex -23.4 63.5 20.8
endloop
endfacet
facet normal 0.164 0.945 -0.282
outer loop
vertex -57.8 67.6 23.8
vertex -51.4 65 18.8
vertex -49.8 63.5 14.7
endloop
endfacet
facet normal -0.962 -0.029 -0.27
outer loop
vertex -64.8 51.3 18.1
vertex -63.4 45.9 13.7
vertex -65.6 36.9 22.5
endloop
endfacet
facet normal -0.974 -0.122 -0.19
outer loop
vertex -64.2 31.5 18.8
vertex -63.3 31 14.5
vertex -64.1 23.7 23.3
endloop
endfacet
facet normal 0.979 0.014 0.204
outer loop
vertex -16.4 -58.3 15.4
vertex -18 -58.5 23.1
vertex -16.4 -62.8 15.7
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 13.5 -57.7 13
vertex 11.3 -57.7 35.9
vertex -12.7 -57.7 10.2
endloop
endfacet
facet normal 0.359 -0.921 0.149
outer loop
vertex -12.7 -57.7 10.2
vertex -17.1 -57.6 21.4
vertex -16.4 -58.3 15.4
endloop
endfacet
facet normal 0.974 -0.023 0.224
outer loop
vertex -18 -58.5 23.1
vertex -18 -63.4 22.6
vertex -16.4 -62.8 15.7
endloop
endfacet
facet normal -0.036 -0.999 -0.006
outer loop
vertex 17.3 -63.4 17.9
vertex 19.2 -63.4 5.9
vertex 18.2 -63.5 29.7
endloop
endfacet
facet normal 0.908 0.343 0.24
outer loop
vertex -15.5 -63.5 13.3
vertex -16.4 -62.8 15.7
vertex -18 -63.4 22.6
endloop
endfacet
facet normal 0 -1 0.011
outer loop
vertex -24.1 -63.4 22.5
vertex -15.5 -63.5 13.3
vertex -18 -63.4 22.6
endloop
endfacet
facet normal 0.021 0.941 -0.336
outer loop
vertex -49.8 63.5 14.7
vertex -51.4 65 18.8
vertex -41.6 66.5 23.6
endloop
endfacet
facet normal -0.312 0.707 -0.634
outer loop
vertex -57.8 67.6 23.8
vertex -59 59.9 15.8
vertex -61.9 65.7 23.7
endloop
endfacet
facet normal 0.063 0.927 -0.37
outer loop
vertex -49.8 63.5 14.7
vertex -41.6 66.5 23.6
vertex -35.4 65 20.9
endloop
endfacet
facet normal -0.593 0.524 -0.611
outer loop
vertex -68.6 62.1 27
vertex -59 59.9 15.8
vertex -61.3 55.9 14.6
endloop
endfacet
facet normal -0.587 0.535 -0.608
outer loop
vertex -61.9 65.7 23.7
vertex -59 59.9 15.8
vertex -68.6 62.1 27
endloop
endfacet
facet normal -0.902 -0.08 -0.425
outer loop
vertex -64.8 51.3 18.1
vertex -65.6 36.9 22.5
vertex -67.7 48.4 24.8
endloop
endfacet
facet normal -0.999 0.011 0.041
outer loop
vertex -64.2 31.5 18.8
vertex -64.1 23.7 23.3
vertex -64 30.3 24
endloop
endfacet
facet normal 0.832 -0.532 0.159
outer loop
vertex -16.4 -58.3 15.4
vertex -17.1 -57.6 21.4
vertex -18 -58.5 23.1
endloop
endfacet
facet normal -0.805 0.182 -0.565
outer loop
vertex -68.6 62.1 27
vertex -61.3 55.9 14.6
vertex -64.8 51.3 18.1
endloop
endfacet
facet normal -0.999 0.04 0.006
outer loop
vertex -63.3 21.9 19.7
vertex -63.4 20.7 10.8
vertex -63.4 17.5 33
endloop
endfacet
facet normal -1 0 0
outer loop
vertex 17.3 -58.1 17.3
vertex 17.3 -63.4 17.9
vertex 17.3 -62.4 25.4
endloop
endfacet
facet normal 0.118 0.959 -0.256
outer loop
vertex -35.4 65 20.9
vertex -29.2 66 27.5
vertex -23.4 63.5 20.8
endloop
endfacet
facet normal -0.758 0.235 -0.609
outer loop
vertex -68.5 57.5 25.1
vertex -68.6 62.1 27
vertex -64.8 51.3 18.1
endloop
endfacet
facet normal -0.113 -0.994 0.008
outer loop
vertex 13.5 -57.7 13
vertex 17.3 -58.1 17.3
vertex 14.8 -57.7 32.3
endloop
endfacet
facet normal -0.017 -1 0.002
outer loop
vertex -12.7 -57.7 10.2
vertex -9.1 -57.7 36.6
vertex -17.1 -57.6 21.4
endloop
endfacet
facet normal -0.879 -0.473 0.063
outer loop
vertex 17.3 -62.4 25.4
vertex 17.3 -63.4 17.9
vertex 18.2 -63.5 29.7
endloop
endfacet
facet normal -0.905 -0.066 -0.42
outer loop
vertex -67.7 48.4 24.8
vertex -68.5 57.5 25.1
vertex -64.8 51.3 18.1
endloop
endfacet
facet normal -0.966 -0.26 0.014
outer loop
vertex -65.6 36.9 22.5
vertex -64.2 31.5 18.8
vertex -65.2 35.8 29.9
endloop
endfacet
facet normal -1 0 0
outer loop
vertex 17.3 -58.1 26.3
vertex 17.3 -58.1 17.3
vertex 17.3 -62.4 25.4
endloop
endfacet
facet normal 0.057 0.914 -0.402
outer loop
vertex -51.4 65 18.8
vertex -57.8 67.6 23.8
vertex -41.6 66.5 23.6
endloop
endfacet
facet normal 0.04 0.91 -0.413
outer loop
vertex -35.4 65 20.9
vertex -41.6 66.5 23.6
vertex -35.6 69 29.7
endloop
endfacet
facet normal -0.834 -0.042 -0.55
outer loop
vertex -65.6 36.9 22.5
vertex -69.9 42.3 28.6
vertex -67.7 48.4 24.8
endloop
endfacet
facet normal -0.979 -0.204 -0.009
outer loop
vertex -64.2 31.5 18.8
vertex -64 30.3 24
vertex -65.2 35.8 29.9
endloop
endfacet
facet normal -0.158 -0.987 0
outer loop
vertex 17.3 -58.1 17.3
vertex 17.3 -58.1 26.3
vertex 14.8 -57.7 32.3
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 13.5 -57.7 13
vertex 14.8 -57.7 32.3
vertex 11.3 -57.7 35.9
endloop
endfacet
facet normal -0.012 1 -0.007
outer loop
vertex -16.1 63.5 7.8
vertex -23.4 63.5 20.8
vertex -17.9 63.7 40.6
endloop
endfacet
facet normal 0.834 0.551 0.001
outer loop
vertex 54.9 50.3 48.7
vertex 58.4 45 48.9
vertex 58.5 44.9 1.8
endloop
endfacet
facet normal 0.036 -0.999 -0.026
outer loop
vertex -17.1 -57.6 21.4
vertex -9.1 -57.7 36.6
vertex -14.7 -57.8 32.6
endloop
endfacet
facet normal 0.961 0.028 -0.274
outer loop
vertex -18 -58.5 23.1
vertex -15.6 -62.7 31.1
vertex -18 -63.4 22.6
endloop
endfacet
facet normal -0.866 -0.153 -0.476
outer loop
vertex -69.9 42.3 28.6
vertex -65.6 36.9 22.5
vertex -69 37.5 28.5
endloop
endfacet
facet normal -0.555 -0.832 0.001
outer loop
vertex -50.8 -55.5 49.3
vertex -50.7 -55.6 1.7
vertex -45.4 -59.1 48.2
endloop
endfacet
facet normal 0.171 0.985 0.003
outer loop
vertex -17.9 63.7 40.6
vertex -12.8 62.8 44.9
vertex -16.1 63.5 7.8
endloop
endfacet
facet normal -0.976 -0.174 -0.13
outer loop
vertex -63.3 21.9 19.7
vertex -65.1 24.9 29.2
vertex -64.1 23.7 23.3
endloop
endfacet
facet normal 0.562 -0.816 -0.135
outer loop
vertex -17.1 -57.6 21.4
vertex -14.7 -57.8 32.6
vertex -18 -58.5 23.1
endloop
endfacet
facet normal 0.685 -0.716 -0.135
outer loop
vertex -18 -63.4 22.6
vertex -15.6 -62.7 31.1
vertex -16.2 -63.5 32.3
endloop
endfacet
facet normal 0.276 0.877 -0.392
outer loop
vertex -35.4 65 20.9
vertex -35.6 69 29.7
vertex -29.2 66 27.5
endloop
endfacet
facet normal -0.584 0.5 -0.64
outer loop
vertex -61.9 65.7 23.7
vertex -68.6 62.1 27
vertex -67.5 67.1 29.9
endloop
endfacet
facet normal 0.166 0.962 -0.215
outer loop
vertex -29.2 66 27.5
vertex -27.1 67 33.6
vertex -23.4 63.5 20.8
endloop
endfacet
facet normal -0.984 0.033 -0.174
outer loop
vertex -64 30.3 24
vertex -64.1 23.7 23.3
vertex -65.1 24.9 29.2
endloop
endfacet
facet normal 0.691 -0.722 -0.005
outer loop
vertex 58 -59.9 0.7
vertex 60.2 -57.8 1.6
vertex 59.9 -58.4 49
endloop
endfacet
facet normal -0.349 -0.923 -0.163
outer loop
vertex 17.3 -62.4 25.4
vertex 18.2 -63.5 29.7
vertex 14.5 -62.7 33.1
endloop
endfacet
facet normal 0.024 -1 0
outer loop
vertex -28.3 -63.5 1.8
vertex -24.1 -63.4 22.5
vertex -28.3 -63.5 47.5
endloop
endfacet
facet normal 0.048 0.815 -0.577
outer loop
vertex -41.6 66.5 23.6
vertex -57.8 67.6 23.8
vertex -44.1 71.6 30.6
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex -12.7 -57.7 10.2
vertex 11.3 -57.7 35.9
vertex -9.1 -57.7 36.6
endloop
endfacet
facet normal -0.802 -0.08 -0.592
outer loop
vertex -73.8 53.3 32.4
vertex -67.7 48.4 24.8
vertex -69.9 42.3 28.6
endloop
endfacet
facet normal -0.369 -0.922 -0.117
outer loop
vertex -69 37.5 28.5
vertex -65.6 36.9 22.5
vertex -65.2 35.8 29.9
endloop
endfacet
facet normal -0.979 0.004 -0.203
outer loop
vertex -65.2 35.8 29.9
vertex -64 30.3 24
vertex -65.1 24.9 29.2
endloop
endfacet
facet normal -0.938 0.071 -0.338
outer loop
vertex 17.3 -58.1 26.3
vertex 17.3 -62.4 25.4
vertex 14.5 -62.7 33.1
endloop
endfacet
facet normal 0.071 0.791 -0.608
outer loop
vertex -44.1 71.6 30.6
vertex -57.8 67.6 23.8
vertex -53.6 74.3 33
endloop
endfacet
facet normal 0.211 0.814 -0.541
outer loop
vertex -44.1 76.6 37.8
vertex -35.6 69 29.7
vertex -41.6 66.5 23.6
endloop
endfacet
facet normal -0.767 0.231 -0.599
outer loop
vertex -76.7 59.6 36.4
vertex -68.6 62.1 27
vertex -68.5 57.5 25.1
endloop
endfacet
facet normal -0.958 -0.27 -0.096
outer loop
vertex -65.1 24.9 29.2
vertex -63.3 21.9 19.7
vertex -63.4 17.5 33
endloop
endfacet
facet normal -0.923 -0.006 -0.384
outer loop
vertex 14.5 -62.7 33.1
vertex 14.8 -57.7 32.3
vertex 17.3 -58.1 26.3
endloop
endfacet
facet normal -0.044 0.817 -0.575
outer loop
vertex -61.1 77.2 37.7
vertex -53.6 74.3 33
vertex -57.8 67.6 23.8
endloop
endfacet
facet normal 0.078 0.819 -0.569
outer loop
vertex -41.6 66.5 23.6
vertex -44.1 71.6 30.6
vertex -44.1 76.6 37.8
endloop
endfacet
facet normal 0.418 0.9 -0.125
outer loop
vertex -23.4 63.5 20.8
vertex -27.1 67 33.6
vertex -17.9 63.7 40.6
endloop
endfacet
facet normal -0.809 0 -0.587
outer loop
vertex -73.8 53.3 32.4
vertex -76.7 59.6 36.4
vertex -68.5 57.5 25.1
endloop
endfacet
facet normal -0.794 -0.05 -0.605
outer loop
vertex -67.7 48.4 24.8
vertex -73.8 53.3 32.4
vertex -68.5 57.5 25.1
endloop
endfacet
facet normal 0.967 -0.257 0.001
outer loop
vertex 62.9 -52 2
vertex 62.9 -51.8 47.9
vertex 62.5 -53.3 49.4
endloop
endfacet
facet normal 0.944 -0.075 -0.322
outer loop
vertex -15.6 -62.7 31.1
vertex -18 -58.5 23.1
vertex -14.7 -57.8 32.6
endloop
endfacet
facet normal -0.328 0.739 -0.588
outer loop
vertex -57.8 67.6 23.8
vertex -61.9 65.7 23.7
vertex -61.1 77.2 37.7
endloop
endfacet
facet normal -0.958 -0.27 -0.097
outer loop
vertex -65.1 24.9 29.2
vertex -63.4 17.5 33
vertex -65.4 22.9 37.7
endloop
endfacet
facet normal 0 -1 -0.01
outer loop
vertex -18 -63.4 22.6
vertex -16.2 -63.5 32.3
vertex -24.1 -63.4 22.5
endloop
endfacet
facet normal -0.437 0.708 -0.554
outer loop
vertex -61.9 65.7 23.7
vertex -67.5 67.1 29.9
vertex -66.4 73.1 36.7
endloop
endfacet
facet normal 0.404 0.909 -0.103
outer loop
vertex -17.9 63.7 40.6
vertex -27.1 67 33.6
vertex -24.6 66.5 39
endloop
endfacet
facet normal -0.098 -0.754 -0.65
outer loop
vertex -65.2 35.8 29.9
vertex -69.9 34.6 32
vertex -69 37.5 28.5
endloop
endfacet
facet normal -0.818 0.029 -0.574
outer loop
vertex -65.2 35.8 29.9
vertex -65.1 24.9 29.2
vertex -67.7 28.7 33.1
endloop
endfacet
facet normal -0.441 0.706 -0.554
outer loop
vertex -61.9 65.7 23.7
vertex -66.4 73.1 36.7
vertex -61.1 77.2 37.7
endloop
endfacet
facet normal -0.754 0.348 -0.557
outer loop
vertex -76.7 59.6 36.4
vertex -73.2 65.1 35.1
vertex -68.6 62.1 27
endloop
endfacet
facet normal -0.914 -0.164 -0.371
outer loop
vertex -69.9 42.3 28.6
vertex -69 37.5 28.5
vertex -69.9 34.6 32
endloop
endfacet
facet normal -0.678 0.475 -0.561
outer loop
vertex -68.6 62.1 27
vertex -73.2 65.1 35.1
vertex -67.5 67.1 29.9
endloop
endfacet
facet normal -0.787 -0.067 -0.614
outer loop
vertex -76 45.2 36.1
vertex -73.8 53.3 32.4
vertex -69.9 42.3 28.6
endloop
endfacet
facet normal -0.824 -0.229 -0.518
outer loop
vertex -77.1 42.2 40.1
vertex -69.9 42.3 28.6
vertex -69.9 34.6 32
endloop
endfacet
facet normal -0.328 -0.29 -0.899
outer loop
vertex -65.2 35.8 29.9
vertex -67.7 28.7 33.1
vertex -69.9 34.6 32
endloop
endfacet
facet normal 0.296 0.832 -0.469
outer loop
vertex -41.3 76.9 40.1
vertex -35.6 69 29.7
vertex -44.1 76.6 37.8
endloop
endfacet
facet normal 0.288 0.884 -0.368
outer loop
vertex -35.6 69 29.7
vertex -34.4 72.9 40
vertex -29.2 66 27.5
endloop
endfacet
facet normal 0.435 0.853 -0.29
outer loop
vertex -27.1 67 33.6
vertex -29.2 66 27.5
vertex -34.4 72.9 40
endloop
endfacet
facet normal -0.785 -0.372 -0.495
outer loop
vertex -77.1 42.2 40.1
vertex -76 45.2 36.1
vertex -69.9 42.3 28.6
endloop
endfacet
facet normal -0.849 -0.384 -0.363
outer loop
vertex -69.9 34.6 32
vertex -67.7 28.7 33.1
vertex -74.4 36.7 40.3
endloop
endfacet
facet normal 1 0.001 0.002
outer loop
vertex 62.8 32.7 44.8
vertex 62.9 -51.8 47.9
vertex 62.9 32.5 2.7
endloop
endfacet
facet normal 0.464 0.809 -0.36
outer loop
vertex -41.3 76.9 40.1
vertex -34.4 72.9 40
vertex -35.6 69 29.7
endloop
endfacet
facet normal -0.878 -0.458 -0.139
outer loop
vertex -65.4 22.9 37.7
vertex -67.7 28.7 33.1
vertex -65.1 24.9 29.2
endloop
endfacet
facet normal -0.979 -0.202 -0.002
outer loop
vertex -63.4 -29.4 4.7
vertex -63 -31.3 1.1
vertex -63.4 -29.9 48.4
endloop
endfacet
facet normal -0.707 -0.707 0
outer loop
vertex -55.5 -50.8 48.7
vertex -50.7 -55.6 1.7
vertex -50.8 -55.5 49.3
endloop
endfacet
facet normal -0.715 -0.068 -0.695
outer loop
vertex 14.5 -62.7 33.1
vertex 11.3 -57.7 35.9
vertex 14.8 -57.7 32.3
endloop
endfacet
facet normal 0.727 0.075 -0.683
outer loop
vertex -10.1 -58.7 37.4
vertex -15.6 -62.7 31.1
vertex -14.7 -57.8 32.6
endloop
endfacet
facet normal -0.684 -0.082 -0.725
outer loop
vertex 14.5 -62.7 33.1
vertex 18.2 -63.5 29.7
vertex 4.3 -63.4 42.8
endloop
endfacet
facet normal -0.052 -0.998 0.032
outer loop
vertex -24.1 -63.4 22.5
vertex -16.2 -63.5 32.3
vertex -10.8 -63.4 44.3
endloop
endfacet
facet normal 0.089 0.818 -0.568
outer loop
vertex -44.1 76.6 37.8
vertex -44.1 71.6 30.6
vertex -53.6 74.3 33
endloop
endfacet
facet normal -0.633 0.628 -0.452
outer loop
vertex -73.2 65.1 35.1
vertex -66.4 73.1 36.7
vertex -67.5 67.1 29.9
endloop
endfacet
facet normal -0.792 -0.063 -0.608
outer loop
vertex -79.2 50.7 39.7
vertex -73.8 53.3 32.4
vertex -76 45.2 36.1
endloop
endfacet
facet normal -0.837 -0.423 -0.347
outer loop
vertex -69.9 34.6 32
vertex -74.4 36.7 40.3
vertex -77.1 42.2 40.1
endloop
endfacet
facet normal 0.374 -0.778 -0.505
outer loop
vertex -10.1 -58.7 37.4
vertex -14.7 -57.8 32.6
vertex -9.1 -57.7 36.6
endloop
endfacet
facet normal 0.698 0.145 -0.701
outer loop
vertex -10.1 -58.7 37.4
vertex -8.5 -63 38.1
vertex -15.6 -62.7 31.1
endloop
endfacet
facet normal -0.371 -0.928 0.001
outer loop
vertex -45.3 -59.2 1.7
vertex -39.8 -61.4 1.5
vertex -45.4 -59.1 48.2
endloop
endfacet
facet normal -0.053 -0.999 0
outer loop
vertex -35.2 -62.6 1.3
vertex -31.4 -62.8 0.9
vertex -35.3 -62.6 49.5
endloop
endfacet
facet normal -0.142 0.725 -0.674
outer loop
vertex -61.1 77.2 37.7
vertex -55.6 78 37.4
vertex -53.6 74.3 33
endloop
endfacet
facet normal 0.002 1 0.002
outer loop
vertex 32.5 62.8 2.3
vertex -12.8 62.8 44.9
vertex 32.8 62.7 44.7
endloop
endfacet
facet normal 0.332 0.943 0.005
outer loop
vertex 40.5 60.5 1.4
vertex 32.9 62.9 48.3
vertex 43.7 59.1 48.9
endloop
endfacet
facet normal -0.805 0.006 -0.593
outer loop
vertex -73.8 53.3 32.4
vertex -79.2 50.7 39.7
vertex -76.7 59.6 36.4
endloop
endfacet
facet normal -0.972 -0.235 -0.001
outer loop
vertex -62.7 -32.8 49.3
vertex -63.4 -29.9 48.4
vertex -63 -31.3 1.1
endloop
endfacet
facet normal 0.889 -0.458 0
outer loop
vertex 61.9 -54.5 0.6
vertex 62.5 -53.3 49.4
vertex 60.2 -57.8 1.6
endloop
endfacet
facet normal 0.001 -0.999 0.033
outer loop
vertex -9.1 -57.7 36.6
vertex 11.3 -57.7 35.9
vertex -0.3 -57.6 39.3
endloop
endfacet
facet normal -0.252 -0.968 0.002
outer loop
vertex -35.2 -62.6 1.3
vertex -39.8 -61.3 49
vertex -39.8 -61.4 1.5
endloop
endfacet
facet normal 0.35 -0.851 -0.392
outer loop
vertex -15.6 -62.7 31.1
vertex -8.5 -63 38.1
vertex -16.2 -63.5 32.3
endloop
endfacet
facet normal -0.082 -0.997 -0.002
outer loop
vertex -31.4 -62.8 0.9
vertex -30.4 -63 49.2
vertex -35.3 -62.6 49.5
endloop
endfacet
facet normal -0.794 0.397 -0.46
outer loop
vertex -78.6 60.9 40.8
vertex -73.2 65.1 35.1
vertex -76.7 59.6 36.4
endloop
endfacet
facet normal 0.961 0.275 0.003
outer loop
vertex 60.8 40.1 1.5
vertex 60.5 40.7 48.7
vertex 62.8 32.7 44.8
endloop
endfacet
facet normal -0.938 -0.347 0
outer loop
vertex -65.4 22.9 37.7
vertex -63.4 17.5 33
vertex -65.4 22.9 49.1
endloop
endfacet
facet normal -0.944 -0.331 -0.002
outer loop
vertex -62.5 -36.4 48.9
vertex -62.3 -36.7 1.4
vertex -59.8 -44.1 48.9
endloop
endfacet
facet normal -0.589 0.074 -0.805
outer loop
vertex 7.1 -58.5 38.9
vertex 11.3 -57.7 35.9
vertex 14.5 -62.7 33.1
endloop
endfacet
facet normal 0.58 -0.815 0.002
outer loop
vertex 58 -59.9 0.7
vertex 59.9 -58.4 49
vertex 54.7 -62.1 49
endloop
endfacet
facet normal -0.597 0.053 -0.8
outer loop
vertex 7.1 -58.5 38.9
vertex 14.5 -62.7 33.1
vertex 6.7 -63 38.9
endloop
endfacet
facet normal 0.139 0.788 -0.6
outer loop
vertex -53.6 74.3 33
vertex -55.6 78 37.4
vertex -49.6 79.3 40.5
endloop
endfacet
facet normal 0.104 0.801 -0.589
outer loop
vertex -44.1 76.6 37.8
vertex -53.6 74.3 33
vertex -49.6 79.3 40.5
endloop
endfacet
facet normal 0.692 0.722 -0.001
outer loop
vertex 54.8 50.3 1.4
vertex 50.1 54.9 48.7
vertex 54.9 50.3 48.7
endloop
endfacet
facet normal -0.842 -0.54 0.001
outer loop
vertex -59.6 -44.5 1.1
vertex -55.5 -50.8 48.7
vertex -59.8 -44.1 48.9
endloop
endfacet
facet normal -0.69 0.65 -0.318
outer loop
vertex -73.2 65.1 35.1
vertex -66.7 74.2 39.6
vertex -66.4 73.1 36.7
endloop
endfacet
facet normal 0.549 0.836 0.001
outer loop
vertex 45 58.3 1.8
vertex 43.7 59.1 48.9
vertex 50.1 54.9 48.7
endloop
endfacet
facet normal -0.877 -0.236 -0.418
outer loop
vertex -79.2 50.7 39.7
vertex -76 45.2 36.1
vertex -77.1 42.2 40.1
endloop
endfacet
facet normal 0.891 -0.454 0
outer loop
vertex 62.5 -53.3 49.4
vertex 59.9 -58.4 49
vertex 60.2 -57.8 1.6
endloop
endfacet
facet normal 0.151 -0.876 -0.458
outer loop
vertex -9.1 -57.7 36.6
vertex -0.3 -57.6 39.3
vertex -1 -58.4 40.6
endloop
endfacet
facet normal 0.244 -0.743 -0.624
outer loop
vertex -9.1 -57.7 36.6
vertex -1 -58.4 40.6
vertex -10.1 -58.7 37.4
endloop
endfacet
facet normal -0.069 -0.987 -0.144
outer loop
vertex 6.7 -63 38.9
vertex 14.5 -62.7 33.1
vertex 4.3 -63.4 42.8
endloop
endfacet
facet normal 0.236 0.884 -0.403
outer loop
vertex -49.6 79.3 40.5
vertex -41.3 76.9 40.1
vertex -44.1 76.6 37.8
endloop
endfacet
facet normal -0.903 0.098 -0.419
outer loop
vertex -76.7 59.6 36.4
vertex -79.2 50.7 39.7
vertex -78.6 60.9 40.8
endloop
endfacet
facet normal -0.836 -0.504 -0.218
outer loop
vertex -67.7 28.7 33.1
vertex -65.4 22.9 37.7
vertex -74.4 36.7 40.3
endloop
endfacet
facet normal -0.132 -0.896 -0.424
outer loop
vertex 7.1 -58.5 38.9
vertex -0.3 -57.6 39.3
vertex 11.3 -57.7 35.9
endloop
endfacet
facet normal 0.332 -0.03 -0.943
outer loop
vertex -10.1 -58.7 37.4
vertex -1 -58.4 40.6
vertex -8.5 -63 38.1
endloop
endfacet
facet normal -0.366 -0.931 0.002
outer loop
vertex -39.8 -61.4 1.5
vertex -39.8 -61.3 49
vertex -45.4 -59.1 48.2
endloop
endfacet
facet normal -0.008 0.928 -0.373
outer loop
vertex -58.5 79.3 40.7
vertex -49.6 79.3 40.5
vertex -55.6 78 37.4
endloop
endfacet
facet normal -0.736 0.638 -0.227
outer loop
vertex -66.7 74.2 39.6
vertex -73.2 65.1 35.1
vertex -78.6 60.9 40.8
endloop
endfacet
facet normal -0.13 -0.812 -0.569
outer loop
vertex 7.1 -58.5 38.9
vertex -1 -58.4 40.6
vertex -0.3 -57.6 39.3
endloop
endfacet
facet normal -0.205 0.018 -0.979
outer loop
vertex -1 -58.4 40.6
vertex 7.1 -58.5 38.9
vertex 6.7 -63 38.9
endloop
endfacet
facet normal -0.212 0.007 -0.977
outer loop
vertex -1 -58.4 40.6
vertex 6.7 -63 38.9
vertex -0.7 -63.5 40.5
endloop
endfacet
facet normal 0.296 0.036 -0.955
outer loop
vertex -8.5 -63 38.1
vertex -1 -58.4 40.6
vertex -0.7 -63.5 40.5
endloop
endfacet
facet normal 0.052 -0.996 -0.07
outer loop
vertex 6.7 -63 38.9
vertex 4.3 -63.4 42.8
vertex -0.7 -63.5 40.5
endloop
endfacet
facet normal 0.146 0.95 -0.275
outer loop
vertex -8.5 -63 38.1
vertex -0.7 -63.5 40.5
vertex -16.2 -63.5 32.3
endloop
endfacet
facet normal 0.005 -1 -0.003
outer loop
vertex -24.1 -63.4 22.5
vertex -10.8 -63.4 44.3
vertex -28.3 -63.5 47.5
endloop
endfacet
facet normal -0.152 0.867 -0.475
outer loop
vertex -58.5 79.3 40.7
vertex -55.6 78 37.4
vertex -61.1 77.2 37.7
endloop
endfacet
facet normal -0.953 0.087 -0.29
outer loop
vertex -78.6 60.9 40.8
vertex -79.2 50.7 39.7
vertex -79.6 54.3 42.1
endloop
endfacet
facet normal 0.899 0.439 0.001
outer loop
vertex 58.5 44.9 1.8
vertex 58.4 45 48.9
vertex 60.5 40.7 48.7
endloop
endfacet
facet normal -0.277 -0.961 -0.001
outer loop
vertex -35.2 -62.6 1.3
vertex -35.3 -62.6 49.5
vertex -39.8 -61.3 49
endloop
endfacet
facet normal -0.532 0.772 -0.348
outer loop
vertex -66.4 73.1 36.7
vertex -66.7 74.2 39.6
vertex -61.1 77.2 37.7
endloop
endfacet
facet normal -1 0 0
outer loop
vertex -63.4 16.8 48.9
vertex -63.4 17.5 33
vertex -63.4 -29.9 48.4
endloop
endfacet
facet normal -0.003 -1 0.005
outer loop
vertex 18.2 -63.5 29.7
vertex 48.1 -63.5 48.1
vertex 4.3 -63.4 42.8
endloop
endfacet
facet normal -0.006 -1 0.011
outer loop
vertex -16.2 -63.5 32.3
vertex -0.7 -63.5 40.5
vertex -10.8 -63.4 44.3
endloop
endfacet
facet normal -0.507 0.848 -0.154
outer loop
vertex -58.5 79.3 40.7
vertex -61.1 77.2 37.7
vertex -66.7 74.2 39.6
endloop
endfacet
facet normal 0.527 0.833 -0.167
outer loop
vertex -27.1 67 33.6
vertex -34.4 72.9 40
vertex -24.6 66.5 39
endloop
endfacet
facet normal -0.746 0.661 -0.078
outer loop
vertex -66.7 74.2 39.6
vertex -78.6 60.9 40.8
vertex -75.3 65.6 49
endloop
endfacet
facet normal 0.435 0.899 0.046
outer loop
vertex -17.9 63.7 40.6
vertex -24.4 66.4 49.3
vertex -19.2 63.9 49
endloop
endfacet
facet normal 0.385 0.923 0.001
outer loop
vertex -24.4 66.4 49.3
vertex -17.9 63.7 40.6
vertex -24.6 66.5 39
endloop
endfacet
facet normal 0.171 0.985 0.003
outer loop
vertex -19.2 63.9 49
vertex -12.8 62.8 44.9
vertex -17.9 63.7 40.6
endloop
endfacet
facet normal 0 1 -0.012
outer loop
vertex -58.5 79.3 40.7
vertex -57.7 79.4 49
vertex -49.6 79.3 40.5
endloop
endfacet
facet normal -0.519 0.851 -0.076
outer loop
vertex -64 76.7 49.1
vertex -58.5 79.3 40.7
vertex -66.7 74.2 39.6
endloop
endfacet
facet normal 0.501 0.865 -0.042
outer loop
vertex -34.4 72.9 40
vertex -41.3 76.9 40.1
vertex -39.7 76.4 48.8
endloop
endfacet
facet normal 0.547 0.837 -0.004
outer loop
vertex -39.7 76.4 48.8
vertex -24.6 66.5 39
vertex -34.4 72.9 40
endloop
endfacet
facet normal -0.994 -0.107 -0.005
outer loop
vertex -79.7 54.9 48.7
vertex -79.6 54.3 42.1
vertex -79.2 50.7 39.7
endloop
endfacet
facet normal -0.897 -0.441 -0.025
outer loop
vertex -77.1 42.2 40.1
vertex -74.4 36.7 40.3
vertex -77.4 42.3 49
endloop
endfacet
facet normal -0.95 -0.311 -0.014
outer loop
vertex -63.4 16.8 48.9
vertex -65.4 22.9 49.1
vertex -63.4 17.5 33
endloop
endfacet
facet normal 0.004 -0.999 0.036
outer loop
vertex -0.7 -63.5 40.5
vertex 4.3 -63.4 42.8
vertex -10.8 -63.4 44.3
endloop
endfacet
facet normal 0.547 0.837 -0.002
outer loop
vertex -24.6 66.5 39
vertex -39.7 76.4 48.8
vertex -24.4 66.4 49.3
endloop
endfacet
facet normal -0.989 0.15 0.002
outer loop
vertex -78.6 60.9 40.8
vertex -79.6 54.3 42.1
vertex -78.7 60.1 49.7
endloop
endfacet
facet normal -0.98 0.195 -0.033
outer loop
vertex -79.6 54.3 42.1
vertex -79.7 54.9 48.7
vertex -78.7 60.1 49.7
endloop
endfacet
facet normal -0.996 -0.091 -0.013
outer loop
vertex -79.7 54.9 48.7
vertex -79.2 50.7 39.7
vertex -79.1 48.3 49.1
endloop
endfacet
facet normal -0.969 -0.242 -0.051
outer loop
vertex -79.2 50.7 39.7
vertex -77.1 42.2 40.1
vertex -79.1 48.3 49.1
endloop
endfacet
facet normal -0.962 -0.272 -0.029
outer loop
vertex -77.1 42.2 40.1
vertex -77.4 42.3 49
vertex -79.1 48.3 49.1
endloop
endfacet
facet normal -0.838 -0.546 0
outer loop
vertex -65.4 22.9 37.7
vertex -65.4 22.9 49.1
vertex -74.4 36.7 40.3
endloop
endfacet
facet normal 0 -1 -0.02
outer loop
vertex 4.3 -63.4 42.8
vertex 48.1 -63.5 48.1
vertex -28.3 -63.5 47.5
endloop
endfacet
facet normal 0 1 -0.012
outer loop
vertex -49.6 79.3 40.5
vertex -57.7 79.4 49
vertex -49.4 79.4 49
endloop
endfacet
facet normal 0.278 0.961 0.004
outer loop
vertex -41.3 76.9 40.1
vertex -49.6 79.3 40.5
vertex -39.7 76.4 48.8
endloop
endfacet
facet normal 0.002 0.998 -0.056
outer loop
vertex -12.8 62.8 44.9
vertex 32.9 62.9 48.3
vertex 32.8 62.7 44.7
endloop
endfacet
facet normal 0.201 0.978 0.051
outer loop
vertex -13.4 62.7 49.2
vertex -12.8 62.8 44.9
vertex -19.2 63.9 49
endloop
endfacet
facet normal -0.848 0.529 0.038
outer loop
vertex -78.6 60.9 40.8
vertex -78.7 60.1 49.7
vertex -75.3 65.6 49
endloop
endfacet
facet normal 0.952 0.302 -0.058
outer loop
vertex 60.5 40.7 48.7
vertex 63 32.8 48.6
vertex 62.8 32.7 44.8
endloop
endfacet
facet normal -0.873 -0.488 0.013
outer loop
vertex -72.2 33 49.2
vertex -77.4 42.3 49
vertex -74.4 36.7 40.3
endloop
endfacet
facet normal 0.999 -0.001 -0.053
outer loop
vertex 62.8 32.7 44.8
vertex 63 32.8 48.6
vertex 62.9 -51.8 47.9
endloop
endfacet
facet normal -0.007 -0.998 -0.068
outer loop
vertex -10.8 -63.4 44.3
vertex 4.3 -63.4 42.8
vertex -28.3 -63.5 47.5
endloop
endfacet
facet normal 0.295 0.955 -0.018
outer loop
vertex -49.6 79.3 40.5
vertex -49.4 79.4 49
vertex -39.7 76.4 48.8
endloop
endfacet
facet normal -0.393 0.919 0.027
outer loop
vertex -58.5 79.3 40.7
vertex -64 76.7 49.1
vertex -57.7 79.4 49
endloop
endfacet
facet normal -0.701 0.713 0.011
outer loop
vertex -64 76.7 49.1
vertex -66.7 74.2 39.6
vertex -75.3 65.6 49
endloop
endfacet
facet normal -0.453 -0.719 -0.527
outer loop
vertex -39.7 76.4 48.8
vertex -31.6 71.3 48.8
vertex -24.4 66.4 49.3
endloop
endfacet
facet normal -0.004 1 0.023
outer loop
vertex -12.8 62.8 44.9
vertex -13.4 62.7 49.2
vertex 32.9 62.9 48.3
endloop
endfacet
facet normal -0.829 -0.558 -0.027
outer loop
vertex -74.4 36.7 40.3
vertex -65.4 22.9 49.1
vertex -72.2 33 49.2
endloop
endfacet
facet normal 0.801 0.247 0.545
outer loop
vertex 60.5 40.7 48.7
vertex 61.5 34.8 49.9
vertex 63 32.8 48.6
endloop
endfacet
facet normal 0.967 -0.003 0.255
outer loop
vertex 63 32.8 48.6
vertex 62.5 -53.3 49.4
vertex 62.9 -51.8 47.9
endloop
endfacet
facet normal 0.156 -0.937 0.312
outer loop
vertex 48.1 -63.5 48.1
vertex 54.7 -62.1 49
vertex 51.5 -62.4 49.7
endloop
endfacet
facet normal -0.002 -0.96 0.28
outer loop
vertex -28.3 -63.5 47.5
vertex 48.1 -63.5 48.1
vertex -30.4 -63 49.2
endloop
endfacet
facet normal 0.006 0.867 0.498
outer loop
vertex -13.4 62.7 49.2
vertex 32.4 62.1 49.7
vertex 32.9 62.9 48.3
endloop
endfacet
facet normal 0.202 0.685 0.7
outer loop
vertex 32.9 62.9 48.3
vertex 41.6 58.8 49.8
vertex 43.7 59.1 48.9
endloop
endfacet
facet normal 0.452 0.472 0.757
outer loop
vertex 50.1 54.9 48.7
vertex 51.7 51.6 49.8
vertex 54.9 50.3 48.7
endloop
endfacet
facet normal -0.318 -0.223 0.921
outer loop
vertex -65.4 22.9 49.1
vertex -61.9 20.8 49.8
vertex -72.2 33 49.2
endloop
endfacet
facet normal -0.799 -0.006 0.601
outer loop
vertex -63.4 -29.9 48.4
vertex -62.7 -32.8 49.3
vertex -63.4 16.8 48.9
endloop
endfacet
facet normal -0.369 -0.729 0.576
outer loop
vertex -45.4 -59.1 48.2
vertex -39.8 -61.3 49
vertex -50.8 -55.5 49.3
endloop
endfacet
facet normal -0.242 -0.521 0.818
outer loop
vertex -39.8 -61.3 49
vertex -35.3 -62.6 49.5
vertex -38.6 -60.6 49.8
endloop
endfacet
facet normal 0 -0.603 0.797
outer loop
vertex 51.5 -62.4 49.7
vertex -35.3 -62.6 49.5
vertex -30.4 -63 49.2
endloop
endfacet
facet normal 0.003 -0.827 0.563
outer loop
vertex -30.4 -63 49.2
vertex 48.1 -63.5 48.1
vertex 51.5 -62.4 49.7
endloop
endfacet
facet normal 0 0.625 0.781
outer loop
vertex -57.7 79.4 49
vertex -53.9 78.4 49.8
vertex -49.4 79.4 49
endloop
endfacet
facet normal -0.117 0.309 0.944
outer loop
vertex -57.7 79.4 49
vertex -64 76.7 49.1
vertex -53.9 78.4 49.8
endloop
endfacet
facet normal 0.171 0.496 0.852
outer loop
vertex -39.7 76.4 48.8
vertex -49.4 79.4 49
vertex -38.8 74.2 49.9
endloop
endfacet
facet normal 0.09 0.344 0.935
outer loop
vertex -53.9 78.4 49.8
vertex -38.8 74.2 49.9
vertex -49.4 79.4 49
endloop
endfacet
facet normal -0.105 0.224 0.969
outer loop
vertex -68.8 71 49.9
vertex -53.9 78.4 49.8
vertex -64 76.7 49.1
endloop
endfacet
facet normal 0.332 0.527 0.782
outer loop
vertex -39.7 76.4 48.8
vertex -38.8 74.2 49.9
vertex -31.6 71.3 48.8
endloop
endfacet
facet normal -0.014 -0.026 1
outer loop
vertex -53.9 78.4 49.8
vertex -21.6 61.2 49.8
vertex -38.8 74.2 49.9
endloop
endfacet
facet normal -0.542 0.546 0.639
outer loop
vertex -64 76.7 49.1
vertex -75.3 65.6 49
vertex -68.8 71 49.9
endloop
endfacet
facet normal 0.029 -0.044 0.999
outer loop
vertex -68.8 71 49.9
vertex -78.7 60.1 49.7
vertex -53.9 78.4 49.8
endloop
endfacet
facet normal 0.348 0.586 0.732
outer loop
vertex -24.4 66.4 49.3
vertex -31.6 71.3 48.8
vertex -38.8 74.2 49.9
endloop
endfacet
facet normal 0.129 0.164 0.978
outer loop
vertex -38.8 74.2 49.9
vertex -21.6 61.2 49.8
vertex -24.4 66.4 49.3
endloop
endfacet
facet normal 0.137 0.168 0.976
outer loop
vertex -19.2 63.9 49
vertex -24.4 66.4 49.3
vertex -21.6 61.2 49.8
endloop
endfacet
facet normal 0.022 0.266 0.964
outer loop
vertex -21.6 61.2 49.8
vertex -13.4 62.7 49.2
vertex -19.2 63.9 49
endloop
endfacet
facet normal 0 0 1
outer loop
vertex -61.9 20.8 49.8
vertex -21.6 61.2 49.8
vertex -53.9 78.4 49.8
endloop
endfacet
facet normal -0.418 0.364 0.832
outer loop
vertex -75.3 65.6 49
vertex -78.7 60.1 49.7
vertex -68.8 71 49.9
endloop
endfacet
facet normal 0.277 0.788 0.549
outer loop
vertex 32.9 62.9 48.3
vertex 32.4 62.1 49.7
vertex 41.6 58.8 49.8
endloop
endfacet
facet normal -0.005 0.394 0.919
outer loop
vertex -21.6 61.2 49.8
vertex 32.4 62.1 49.7
vertex -13.4 62.7 49.2
endloop
endfacet
facet normal -0.004 0.001 1
outer loop
vertex -78.7 60.1 49.7
vertex -61.9 20.8 49.8
vertex -53.9 78.4 49.8
endloop
endfacet
facet normal 0.001 0.034 0.999
outer loop
vertex -21.6 61.2 49.8
vertex 41.6 58.8 49.8
vertex 32.4 62.1 49.7
endloop
endfacet
facet normal 0.31 0.433 0.846
outer loop
vertex 43.7 59.1 48.9
vertex 51.7 51.6 49.8
vertex 50.1 54.9 48.7
endloop
endfacet
facet normal 0.304 0.427 0.852
outer loop
vertex 51.7 51.6 49.8
vertex 43.7 59.1 48.9
vertex 41.6 58.8 49.8
endloop
endfacet
facet normal -0.304 -0.038 0.952
outer loop
vertex -78.7 60.1 49.7
vertex -79.1 48.3 49.1
vertex -75.8 42 49.9
endloop
endfacet
facet normal -0.666 -0.015 0.746
outer loop
vertex -79.7 54.9 48.7
vertex -79.1 48.3 49.1
vertex -78.7 60.1 49.7
endloop
endfacet
facet normal 0.394 0.293 0.871
outer loop
vertex 54.9 50.3 48.7
vertex 57.3 44.1 49.7
vertex 58.4 45 48.9
endloop
endfacet
facet normal 0.417 0.3 0.858
outer loop
vertex 54.9 50.3 48.7
vertex 51.7 51.6 49.8
vertex 57.3 44.1 49.7
endloop
endfacet
facet normal -0.506 -0.158 0.848
outer loop
vertex -79.1 48.3 49.1
vertex -77.4 42.3 49
vertex -75.8 42 49.9
endloop
endfacet
facet normal -0.02 -0.028 0.999
outer loop
vertex 51.7 51.6 49.8
vertex 41.6 58.8 49.8
vertex 57.3 44.1 49.7
endloop
endfacet
facet normal 0 0 1
outer loop
vertex -61.9 20.8 49.8
vertex 41.6 58.8 49.8
vertex -21.6 61.2 49.8
endloop
endfacet
facet normal 0.471 0.19 0.861
outer loop
vertex 58.4 45 48.9
vertex 57.3 44.1 49.7
vertex 60.5 40.7 48.7
endloop
endfacet
facet normal 0.524 0.254 0.813
outer loop
vertex 60.5 40.7 48.7
vertex 57.3 44.1 49.7
vertex 61.5 34.8 49.9
endloop
endfacet
facet normal 0.032 0.016 0.999
outer loop
vertex -75.8 42 49.9
vertex -61.9 20.8 49.8
vertex -78.7 60.1 49.7
endloop
endfacet
facet normal -0.51 -0.268 0.817
outer loop
vertex -77.4 42.3 49
vertex -72.2 33 49.2
vertex -75.8 42 49.9
endloop
endfacet
facet normal -0.27 -0.182 0.946
outer loop
vertex -72.2 33 49.2
vertex -61.9 20.8 49.8
vertex -75.8 42 49.9
endloop
endfacet
facet normal 0.008 0.001 1
outer loop
vertex 41.6 58.8 49.8
vertex 60.3 -56.1 49.8
vertex 57.3 44.1 49.7
endloop
endfacet
facet normal -0.049 0 0.999
outer loop
vertex 57.3 44.1 49.7
vertex 60.3 -56.1 49.8
vertex 61.5 34.8 49.9
endloop
endfacet
facet normal 0.657 0.003 0.754
outer loop
vertex 61.5 34.8 49.9
vertex 62.5 -53.3 49.4
vertex 63 32.8 48.6
endloop
endfacet
facet normal -0.262 -0.117 0.958
outer loop
vertex -65.4 22.9 49.1
vertex -63.4 16.8 48.9
vertex -61.9 20.8 49.8
endloop
endfacet
facet normal 0.024 0.002 1
outer loop
vertex -60.5 -37.8 49.9
vertex -55.4 -48.6 49.8
vertex -61.9 20.8 49.8
endloop
endfacet
facet normal -0.514 0 0.858
outer loop
vertex -63.4 16.8 48.9
vertex -62.7 -32.8 49.3
vertex -61.9 20.8 49.8
endloop
endfacet
facet normal -0.273 -0.005 0.962
outer loop
vertex -62.7 -32.8 49.3
vertex -60.5 -37.8 49.9
vertex -61.9 20.8 49.8
endloop
endfacet
facet normal -0.511 -0.123 0.851
outer loop
vertex -62.7 -32.8 49.3
vertex -62.5 -36.4 48.9
vertex -60.5 -37.8 49.9
endloop
endfacet
facet normal 0 0 1
outer loop
vertex -55.4 -48.6 49.8
vertex -38.6 -60.6 49.8
vertex -61.9 20.8 49.8
endloop
endfacet
facet normal -0.542 -0.19 0.818
outer loop
vertex -62.5 -36.4 48.9
vertex -59.8 -44.1 48.9
vertex -60.5 -37.8 49.9
endloop
endfacet
facet normal 0.183 -0.003 0.983
outer loop
vertex 60.3 -56.1 49.8
vertex 62.5 -53.3 49.4
vertex 61.5 34.8 49.9
endloop
endfacet
facet normal 0 0 1
outer loop
vertex -61.9 20.8 49.8
vertex 60.3 -56.1 49.8
vertex 41.6 58.8 49.8
endloop
endfacet
facet normal 0 0 1
outer loop
vertex -61.9 20.8 49.8
vertex -38.6 -60.6 49.8
vertex 60.3 -56.1 49.8
endloop
endfacet
facet normal -0.376 -0.186 0.908
outer loop
vertex -59.8 -44.1 48.9
vertex -55.4 -48.6 49.8
vertex -60.5 -37.8 49.9
endloop
endfacet
facet normal -0.527 -0.361 0.77
outer loop
vertex -55.5 -50.8 48.7
vertex -55.4 -48.6 49.8
vertex -59.8 -44.1 48.9
endloop
endfacet
facet normal -0.477 -0.376 0.795
outer loop
vertex -55.5 -50.8 48.7
vertex -50.8 -55.5 49.3
vertex -55.4 -48.6 49.8
endloop
endfacet
facet normal -0.097 -0.136 0.986
outer loop
vertex -55.4 -48.6 49.8
vertex -50.8 -55.5 49.3
vertex -38.6 -60.6 49.8
endloop
endfacet
facet normal 0.585 -0.355 0.729
outer loop
vertex 60.3 -56.1 49.8
vertex 59.9 -58.4 49
vertex 62.5 -53.3 49.4
endloop
endfacet
facet normal 0.001 -0.017 1
outer loop
vertex -38.6 -60.6 49.8
vertex 51.5 -62.4 49.7
vertex 60.3 -56.1 49.8
endloop
endfacet
facet normal -0.248 -0.513 0.822
outer loop
vertex -50.8 -55.5 49.3
vertex -39.8 -61.3 49
vertex -38.6 -60.6 49.8
endloop
endfacet
facet normal 0.245 -0.356 0.902
outer loop
vertex 59.9 -58.4 49
vertex 60.3 -56.1 49.8
vertex 51.5 -62.4 49.7
endloop
endfacet
facet normal 0.231 -0.325 0.917
outer loop
vertex 54.7 -62.1 49
vertex 59.9 -58.4 49
vertex 51.5 -62.4 49.7
endloop
endfacet
facet normal -0.002 -0.151 0.988
outer loop
vertex -38.6 -60.6 49.8
vertex -35.3 -62.6 49.5
vertex 51.5 -62.4 49.7
endloop
endfacet
facet normal 0.158 0 -0.987
outer loop
vertex 0 -57.2 6.2
vertex 5 -57.2 7
vertex 0 -59 6.2
endloop
endfacet
facet normal 0.158 0 -0.987
outer loop
vertex 0 -59 6.2
vertex 5 -57.2 7
vertex 5 -59 7
endloop
endfacet
facet normal 0.447 0 -0.894
outer loop
vertex 5 -57.2 7
vertex 9.6 -57.2 9.3
vertex 5 -59 7
endloop
endfacet
facet normal 0.447 0 -0.894
outer loop
vertex 5 -59 7
vertex 9.6 -57.2 9.3
vertex 9.6 -59 9.3
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0 -57.2 6.2
vertex 9.6 -57.2 9.3
vertex 5 -57.2 7
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 0 -59 6.2
vertex 5 -59 7
vertex 9.6 -59 9.3
endloop
endfacet
facet normal 0.707 0 -0.707
outer loop
vertex 9.6 -57.2 9.3
vertex 13.2 -57.2 12.9
vertex 9.6 -59 9.3
endloop
endfacet
facet normal 0.707 0 -0.707
outer loop
vertex 9.6 -59 9.3
vertex 13.2 -57.2 12.9
vertex 13.2 -59 12.9
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0 -57.2 6.2
vertex 13.2 -57.2 12.9
vertex 9.6 -57.2 9.3
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 0 -59 6.2
vertex 9.6 -59 9.3
vertex 13.2 -59 12.9
endloop
endfacet
facet normal 0.894 0 -0.447
outer loop
vertex 13.2 -57.2 12.9
vertex 15.5 -57.2 17.5
vertex 13.2 -59 12.9
endloop
endfacet
facet normal 0.894 0 -0.447
outer loop
vertex 13.2 -59 12.9
vertex 15.5 -57.2 17.5
vertex 15.5 -59 17.5
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0 -57.2 6.2
vertex 15.5 -57.2 17.5
vertex 13.2 -57.2 12.9
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 0 -59 6.2
vertex 13.2 -59 12.9
vertex 15.5 -59 17.5
endloop
endfacet
facet normal 0.987 0 -0.158
outer loop
vertex 15.5 -57.2 17.5
vertex 16.3 -57.2 22.5
vertex 15.5 -59 17.5
endloop
endfacet
facet normal 0.987 0 -0.158
outer loop
vertex 15.5 -59 17.5
vertex 16.3 -57.2 22.5
vertex 16.3 -59 22.5
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0 -57.2 6.2
vertex 16.3 -57.2 22.5
vertex 15.5 -57.2 17.5
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 0 -59 6.2
vertex 15.5 -59 17.5
vertex 16.3 -59 22.5
endloop
endfacet
facet normal 0.987 0 0.158
outer loop
vertex 16.3 -57.2 22.5
vertex 15.5 -57.2 27.5
vertex 16.3 -59 22.5
endloop
endfacet
facet normal 0.987 0 0.158
outer loop
vertex 16.3 -59 22.5
vertex 15.5 -57.2 27.5
vertex 15.5 -59 27.5
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0 -57.2 6.2
vertex 15.5 -57.2 27.5
vertex 16.3 -57.2 22.5
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 0 -59 6.2
vertex 16.3 -59 22.5
vertex 15.5 -59 27.5
endloop
endfacet
facet normal 0.894 0 0.447
outer loop
vertex 15.5 -57.2 27.5
vertex 13.2 -57.2 32.1
vertex 15.5 -59 27.5
endloop
endfacet
facet normal 0.894 0 0.447
outer loop
vertex 15.5 -59 27.5
vertex 13.2 -57.2 32.1
vertex 13.2 -59 32.1
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0 -57.2 6.2
vertex 13.2 -57.2 32.1
vertex 15.5 -57.2 27.5
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 0 -59 6.2
vertex 15.5 -59 27.5
vertex 13.2 -59 32.1
endloop
endfacet
facet normal 0.707 0 0.707
outer loop
vertex 13.2 -57.2 32.1
vertex 9.6 -57.2 35.7
vertex 13.2 -59 32.1
endloop
endfacet
facet normal 0.707 0 0.707
outer loop
vertex 13.2 -59 32.1
vertex 9.6 -57.2 35.7
vertex 9.6 -59 35.7
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0 -57.2 6.2
vertex 9.6 -57.2 35.7
vertex 13.2 -57.2 32.1
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 0 -59 6.2
vertex 13.2 -59 32.1
vertex 9.6 -59 35.7
endloop
endfacet
facet normal 0.447 0 0.894
outer loop
vertex 9.6 -57.2 35.7
vertex 5 -57.2 38
vertex 9.6 -59 35.7
endloop
endfacet
facet normal 0.447 0 0.894
outer loop
vertex 9.6 -59 35.7
vertex 5 -57.2 38
vertex 5 -59 38
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0 -57.2 6.2
vertex 5 -57.2 38
vertex 9.6 -57.2 35.7
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 0 -59 6.2
vertex 9.6 -59 35.7
vertex 5 -59 38
endloop
endfacet
facet normal 0.158 0 0.987
outer loop
vertex 5 -57.2 38
vertex 0 -57.2 38.8
vertex 5 -59 38
endloop
endfacet
facet normal 0.158 0 0.987
outer loop
vertex 5 -59 38
vertex 0 -57.2 38.8
vertex 0 -59 38.8
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0 -57.2 6.2
vertex 0 -57.2 38.8
vertex 5 -57.2 38
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 0 -59 6.2
vertex 5 -59 38
vertex 0 -59 38.8
endloop
endfacet
facet normal -0.158 0 0.987
outer loop
vertex 0 -57.2 38.8
vertex -5 -57.2 38
vertex 0 -59 38.8
endloop
endfacet
facet normal -0.158 0 0.987
outer loop
vertex 0 -59 38.8
vertex -5 -57.2 38
vertex -5 -59 38
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0 -57.2 6.2
vertex -5 -57.2 38
vertex 0 -57.2 38.8
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 0 -59 6.2
vertex 0 -59 38.8
vertex -5 -59 38
endloop
endfacet
facet normal -0.447 0 0.894
outer loop
vertex -5 -57.2 38
vertex -9.6 -57.2 35.7
vertex -5 -59 38
endloop
endfacet
facet normal -0.447 0 0.894
outer loop
vertex -5 -59 38
vertex -9.6 -57.2 35.7
vertex -9.6 -59 35.7
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0 -57.2 6.2
vertex -9.6 -57.2 35.7
vertex -5 -57.2 38
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 0 -59 6.2
vertex -5 -59 38
vertex -9.6 -59 35.7
endloop
endfacet
facet normal -0.707 0 0.707
outer loop
vertex -9.6 -57.2 35.7
vertex -13.2 -57.2 32.1
vertex -9.6 -59 35.7
endloop
endfacet
facet normal -0.707 0 0.707
outer loop
vertex -9.6 -59 35.7
vertex -13.2 -57.2 32.1
vertex -13.2 -59 32.1
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0 -57.2 6.2
vertex -13.2 -57.2 32.1
vertex -9.6 -57.2 35.7
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 0 -59 6.2
vertex -9.6 -59 35.7
vertex -13.2 -59 32.1
endloop
endfacet
facet normal -0.894 0 0.447
outer loop
vertex -13.2 -57.2 32.1
vertex -15.5 -57.2 27.5
vertex -13.2 -59 32.1
endloop
endfacet
facet normal -0.894 0 0.447
outer loop
vertex -13.2 -59 32.1
vertex -15.5 -57.2 27.5
vertex -15.5 -59 27.5
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0 -57.2 6.2
vertex -15.5 -57.2 27.5
vertex -13.2 -57.2 32.1
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 0 -59 6.2
vertex -13.2 -59 32.1
vertex -15.5 -59 27.5
endloop
endfacet
facet normal -0.987 0 0.158
outer loop
vertex -15.5 -57.2 27.5
vertex -16.3 -57.2 22.5
vertex -15.5 -59 27.5
endloop
endfacet
facet normal -0.987 0 0.158
outer loop
vertex -15.5 -59 27.5
vertex -16.3 -57.2 22.5
vertex -16.3 -59 22.5
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0 -57.2 6.2
vertex -16.3 -57.2 22.5
vertex -15.5 -57.2 27.5
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 0 -59 6.2
vertex -15.5 -59 27.5
vertex -16.3 -59 22.5
endloop
endfacet
facet normal -0.987 0 -0.158
outer loop
vertex -16.3 -57.2 22.5
vertex -15.5 -57.2 17.5
vertex -16.3 -59 22.5
endloop
endfacet
facet normal -0.987 0 -0.158
outer loop
vertex -16.3 -59 22.5
vertex -15.5 -57.2 17.5
vertex -15.5 -59 17.5
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0 -57.2 6.2
vertex -15.5 -57.2 17.5
vertex -16.3 -57.2 22.5
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 0 -59 6.2
vertex -16.3 -59 22.5
vertex -15.5 -59 17.5
endloop
endfacet
facet normal -0.894 0 -0.447
outer loop
vertex -15.5 -57.2 17.5
vertex -13.2 -57.2 12.9
vertex -15.5 -59 17.5
endloop
endfacet
facet normal -0.894 0 -0.447
outer loop
vertex -15.5 -59 17.5
vertex -13.2 -57.2 12.9
vertex -13.2 -59 12.9
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0 -57.2 6.2
vertex -13.2 -57.2 12.9
vertex -15.5 -57.2 17.5
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 0 -59 6.2
vertex -15.5 -59 17.5
vertex -13.2 -59 12.9
endloop
endfacet
facet normal -0.707 0 -0.707
outer loop
vertex -13.2 -57.2 12.9
vertex -9.6 -57.2 9.3
vertex -13.2 -59 12.9
endloop
endfacet
facet normal -0.707 0 -0.707
outer loop
vertex -13.2 -59 12.9
vertex -9.6 -57.2 9.3
vertex -9.6 -59 9.3
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0 -57.2 6.2
vertex -9.6 -57.2 9.3
vertex -13.2 -57.2 12.9
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 0 -59 6.2
vertex -13.2 -59 12.9
vertex -9.6 -59 9.3
endloop
endfacet
facet normal -0.447 0 -0.894
outer loop
vertex -9.6 -57.2 9.3
vertex -5 -57.2 7
vertex -9.6 -59 9.3
endloop
endfacet
facet normal -0.447 0 -0.894
outer loop
vertex -9.6 -59 9.3
vertex -5 -57.2 7
vertex -5 -59 7
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0 -57.2 6.2
vertex -5 -57.2 7
vertex -9.6 -57.2 9.3
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 0 -59 6.2
vertex -9.6 -59 9.3
vertex -5 -59 7
endloop
endfacet
facet normal -0.158 0 -0.987
outer loop
vertex -5 -57.2 7
vertex 0 -57.2 6.2
vertex -5 -59 7
endloop
endfacet
facet normal -0.158 0 -0.987
outer loop
vertex -5 -59 7
vertex 0 -57.2 6.2
vertex 0 -59 6.2
endloop
endfacet
facet normal 0 0.394 0.919
outer loop
vertex -60 31 31
vertex -60 34.5 29.5
vertex -65 31 31
endloop
endfacet
facet normal 0 0.394 0.919
outer loop
vertex -65 31 31
vertex -60 34.5 29.5
vertex -65 34.5 29.5
endloop
endfacet
facet normal 0 0.919 0.394
outer loop
vertex -60 34.5 29.5
vertex -60 36 26
vertex -65 34.5 29.5
endloop
endfacet
facet normal 0 0.919 0.394
outer loop
vertex -65 34.5 29.5
vertex -60 36 26
vertex -65 36 26
endloop
endfacet
facet normal 1 0 0
outer loop
vertex -60 31 31
vertex -60 36 26
vertex -60 34.5 29.5
endloop
endfacet
facet normal -1 0 0
outer loop
vertex -65 31 31
vertex -65 34.5 29.5
vertex -65 36 26
endloop
endfacet
facet normal 0 0.919 -0.394
outer loop
vertex -60 36 26
vertex -60 34.5 22.5
vertex -65 36 26
endloop
endfacet
facet normal 0 0.919 -0.394
outer loop
vertex -65 36 26
vertex -60 34.5 22.5
vertex -65 34.5 22.5
endloop
endfacet
facet normal 1 0 0
outer loop
vertex -60 31 31
vertex -60 34.5 22.5
vertex -60 36 26
endloop
endfacet
facet normal -1 0 0
outer loop
vertex -65 31 31
vertex -65 36 26
vertex -65 34.5 22.5
endloop
endfacet
facet normal 0 0.394 -0.919
outer loop
vertex -60 34.5 22.5
vertex -60 31 21
vertex -65 34.5 22.5
endloop
endfacet
facet normal 0 0.394 -0.919
outer loop
vertex -65 34.5 22.5
vertex -60 31 21
vertex -65 31 21
endloop
endfacet
facet normal 1 0 0
outer loop
vertex -60 31 31
vertex -60 31 21
vertex -60 34.5 22.5
endloop
endfacet
facet normal -1 0 0
outer loop
vertex -65 31 31
vertex -65 34.5 22.5
vertex -65 31 21
endloop
endfacet
facet normal 0 -0.394 -0.919
outer loop
vertex -60 31 21
vertex -60 27.5 22.5
vertex -65 31 21
endloop
endfacet
facet normal 0 -0.394 -0.919
outer loop
vertex -65 31 21
vertex -60 27.5 22.5
vertex -65 27.5 22.5
endloop
endfacet
facet normal 1 0 0
outer loop
vertex -60 31 31
vertex -60 27.5 22.5
vertex -60 31 21
endloop
endfacet
facet normal -1 0 0
outer loop
vertex -65 31 31
vertex -65 31 21
vertex -65 27.5 22.5
endloop
endfacet
facet normal 0 -0.919 -0.394
outer loop
vertex -60 27.5 22.5
vertex -60 26 26
vertex -65 27.5 22.5
endloop
endfacet
facet normal 0 -0.919 -0.394
outer loop
vertex -65 27.5 22.5
vertex -60 26 26
vertex -65 26 26
endloop
endfacet
facet normal 1 0 0
outer loop
vertex -60 31 31
vertex -60 26 26
vertex -60 27.5 22.5
endloop
endfacet
facet normal -1 0 0
outer loop
vertex -65 31 31
vertex -65 27.5 22.5
vertex -65 26 26
endloop
endfacet
facet normal 0 -0.919 0.394
outer loop
vertex -60 26 26
vertex -60 27.5 29.5
vertex -65 26 26
endloop
endfacet
facet normal 0 -0.919 0.394
outer loop
vertex -65 26 26
vertex -60 27.5 29.5
vertex -65 27.5 29.5
endloop
endfacet
facet normal 1 0 0
outer loop
vertex -60 31 31
vertex -60 27.5 29.5
vertex -60 26 26
endloop
endfacet
facet normal -1 0 0
outer loop
vertex -65 31 31
vertex -65 26 26
vertex -65 27.5 29.5
endloop
endfacet
facet normal 0 -0.394 0.919
outer loop
vertex -60 27.5 29.5
vertex -60 31 31
vertex -65 27.5 29.5
endloop
endfacet
facet normal 0 -0.394 0.919
outer loop
vertex -65 27.5 29.5
vertex -60 31 31
vertex -65 31 31
endloop
endfacet
endsolid left
```

### Right-hand screen

```stl
solid right
facet normal -0.011 -0.201 -0.98
outer loop
vertex 13.7 -60.3 50.5
vertex 0.1 -62 51
vertex -21.3 -57.9 50.4
endloop
endfacet
facet normal -0.038 -0.337 -0.941
outer loop
vertex 0.1 -62 51
vertex -10.5 -60.8 51
vertex -21.3 -57.9 50.4
endloop
endfacet
facet normal 0.002 -0.01 -1
outer loop
vertex 43.2 -44.1 50.4
vertex 13.7 -60.3 50.5
vertex -21.3 -57.9 50.4
endloop
endfacet
facet normal 0.142 -0.265 -0.954
outer loop
vertex 29.2 -54.5 51.2
vertex 13.7 -60.3 50.5
vertex 43.2 -44.1 50.4
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex 43.2 -44.1 50.4
vertex -21.3 -57.9 50.4
vertex -46.9 -40.1 50.4
endloop
endfacet
facet normal -0.171 -0.247 -0.954
outer loop
vertex -21.3 -57.9 50.4
vertex -36.7 -49.9 51.1
vertex -46.9 -40.1 50.4
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex 43.2 -44.1 50.4
vertex -46.9 -40.1 50.4
vertex -27.2 55.4 50.4
endloop
endfacet
facet normal -0.018 -0.004 -1
outer loop
vertex -46.9 -40.1 50.4
vertex -55.9 -26.1 50.5
vertex -62 -0.9 50.5
endloop
endfacet
facet normal 0.016 -0.006 -1
outer loop
vertex 54.6 -29.1 50.5
vertex 43.2 -44.1 50.4
vertex 61.2 7.4 50.4
endloop
endfacet
facet normal 0.021 -0.007 -1
outer loop
vertex 61.4 -7.2 50.5
vertex 54.6 -29.1 50.5
vertex 61.2 7.4 50.4
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex 61.2 7.4 50.4
vertex 43.2 -44.1 50.4
vertex -27.2 55.4 50.4
endloop
endfacet
facet normal -0.63 -0.153 -0.761
outer loop
vertex -55.9 -26.1 50.5
vertex -60.4 -12.5 51.5
vertex -62 -0.9 50.5
endloop
endfacet
facet normal -0.011 -0.002 -1
outer loop
vertex -46.9 -40.1 50.4
vertex -62 -0.9 50.5
vertex -56.6 25 50.4
endloop
endfacet
facet normal -0.04 0.005 -0.999
outer loop
vertex -56.6 25 50.4
vertex -62 -0.9 50.5
vertex -60.8 9.7 50.5
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex 61.2 7.4 50.4
vertex -27.2 55.4 50.4
vertex 38.2 48.5 50.4
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex 61.2 7.4 50.4
vertex 38.2 48.5 50.4
vertex 50.5 35.9 50.4
endloop
endfacet
facet normal 0.287 0.108 -0.952
outer loop
vertex 61.2 7.4 50.4
vertex 50.5 35.9 50.4
vertex 57.9 21.5 51
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex -46.9 -40.1 50.4
vertex -56.6 25 50.4
vertex -27.2 55.4 50.4
endloop
endfacet
facet normal -0.268 0.205 -0.941
outer loop
vertex -56.6 25 50.4
vertex -49 37.7 51
vertex -39.4 47.5 50.4
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex -27.2 55.4 50.4
vertex -56.6 25 50.4
vertex -39.4 47.5 50.4
endloop
endfacet
facet normal 0.001 0.01 -1
outer loop
vertex 38.2 48.5 50.4
vertex -27.2 55.4 50.4
vertex 7.6 61.4 50.5
endloop
endfacet
facet normal 0.083 0.205 -0.975
outer loop
vertex 28.8 54.7 50.9
vertex 38.2 48.5 50.4
vertex 7.6 61.4 50.5
endloop
endfacet
facet normal -0.031 0.197 -0.98
outer loop
vertex 7.6 61.4 50.5
vertex -27.2 55.4 50.4
vertex -11.3 60.9 51
endloop
endfacet
facet normal 0.594 -0.803 -0.051
outer loop
vertex 39.6 -47.8 66.7
vertex 29.2 -54.5 51.2
vertex 43.2 -44.1 50.4
endloop
endfacet
facet normal 0.952 -0.296 -0.081
outer loop
vertex 54.6 -29.1 50.5
vertex 61.4 -7.2 50.5
vertex 58.5 -21.2 67.5
endloop
endfacet
facet normal 0.301 0.953 0.031
outer loop
vertex 5.9 61.5 63.9
vertex 28.8 54.7 50.9
vertex 7.6 61.4 50.5
endloop
endfacet
facet normal -0.027 0.999 -0.035
outer loop
vertex 7.6 61.4 50.5
vertex -11.3 60.9 51
vertex -4.7 61.6 65.9
endloop
endfacet
facet normal -0.697 -0.717 -0.024
outer loop
vertex -36.7 -49.9 51.1
vertex -37.9 -49.3 68
vertex -48.6 -38.9 68.1
endloop
endfacet
facet normal -0.692 -0.722 -0.018
outer loop
vertex -46.9 -40.1 50.4
vertex -36.7 -49.9 51.1
vertex -48.6 -38.9 68.1
endloop
endfacet
facet normal 0.23 0.968 -0.101
outer loop
vertex 28.8 54.7 50.9
vertex 5.9 61.5 63.9
vertex 22.5 57.8 66.3
endloop
endfacet
facet normal -0.112 -0.993 -0.03
outer loop
vertex -10.5 -60.8 51
vertex 0.1 -62 51
vertex -6.9 -61.7 67.1
endloop
endfacet
facet normal 0.351 -0.936 -0.025
outer loop
vertex 13.7 -60.3 50.5
vertex 29.2 -54.5 51.2
vertex 15.1 -60.2 66.3
endloop
endfacet
facet normal 0.977 -0.212 -0.008
outer loop
vertex 61.4 -7.2 50.5
vertex 61.5 -7.3 65.9
vertex 58.5 -21.2 67.5
endloop
endfacet
facet normal -0.993 0.112 -0.041
outer loop
vertex -62 -0.9 50.5
vertex -61.6 9.3 68.6
vertex -60.8 9.7 50.5
endloop
endfacet
facet normal -0.543 0.839 -0.041
outer loop
vertex -31.1 53.7 67.4
vertex -27.2 55.4 50.4
vertex -39.4 47.5 50.4
endloop
endfacet
facet normal 0.123 -0.992 -0.036
outer loop
vertex 6.9 -61.8 68.5
vertex 0.1 -62 51
vertex 13.7 -60.3 50.5
endloop
endfacet
facet normal 0.896 -0.444 0.001
outer loop
vertex 52.8 -32.7 68.8
vertex 54.6 -29.1 50.5
vertex 58.5 -21.2 67.5
endloop
endfacet
facet normal -0.948 -0.316 0.026
outer loop
vertex -60.4 -12.5 51.5
vertex -55.9 -26.1 50.5
vertex -61.7 -7.3 67.1
endloop
endfacet
facet normal -0.99 -0.14 -0.036
outer loop
vertex -60.4 -12.5 51.5
vertex -61.7 -7.3 67.1
vertex -62 -0.9 50.5
endloop
endfacet
facet normal -0.964 0.265 -0.018
outer loop
vertex -60.8 9.7 50.5
vertex -57 24.6 66.3
vertex -56.6 25 50.4
endloop
endfacet
facet normal -0.858 0.514 -0.009
outer loop
vertex -57 24.6 66.3
vertex -49 37.7 51
vertex -56.6 25 50.4
endloop
endfacet
facet normal 0.715 0.698 -0.02
outer loop
vertex 37.8 49.4 67.3
vertex 50.5 35.9 50.4
vertex 38.2 48.5 50.4
endloop
endfacet
facet normal 0.008 1 -0.006
outer loop
vertex 7.6 61.4 50.5
vertex -4.7 61.6 65.9
vertex 5.9 61.5 63.9
endloop
endfacet
facet normal 0.889 0.457 0.005
outer loop
vertex 57.9 21.5 51
vertex 50.5 35.9 50.4
vertex 59.4 18.4 68.1
endloop
endfacet
facet normal 0.795 -0.604 -0.053
outer loop
vertex 43.2 -44.1 50.4
vertex 54.6 -29.1 50.5
vertex 46.8 -40.9 67.9
endloop
endfacet
facet normal 0.697 0.715 -0.048
outer loop
vertex 50.5 35.9 50.4
vertex 37.8 49.4 67.3
vertex 47.7 39.8 68
endloop
endfacet
facet normal 0.549 0.835 -0.031
outer loop
vertex 28.8 54.7 50.9
vertex 37.8 49.4 67.3
vertex 38.2 48.5 50.4
endloop
endfacet
facet normal -0.324 0.944 -0.058
outer loop
vertex -27.2 55.4 50.4
vertex -19.1 59.3 68.6
vertex -11.3 60.9 51
endloop
endfacet
facet normal -0.214 0.977 -0.006
outer loop
vertex -11.3 60.9 51
vertex -19.1 59.3 68.6
vertex -8.6 61.6 67.9
endloop
endfacet
facet normal 0.189 -0.982 -0.011
outer loop
vertex 13.7 -60.3 50.5
vertex 15.1 -60.2 66.3
vertex 6.9 -61.8 68.5
endloop
endfacet
facet normal -0.258 -0.966 -0.032
outer loop
vertex -10.5 -60.8 51
vertex -20 -58.8 67
vertex -21.3 -57.9 50.4
endloop
endfacet
facet normal 0.328 -0.943 -0.05
outer loop
vertex 29.2 -54.5 51.2
vertex 26 -56.5 68
vertex 15.1 -60.2 66.3
endloop
endfacet
facet normal -0.461 -0.887 -0.012
outer loop
vertex -20 -58.8 67
vertex -36.7 -49.9 51.1
vertex -21.3 -57.9 50.4
endloop
endfacet
facet normal -0.376 -0.919 -0.12
outer loop
vertex -28.2 -55.5 67.4
vertex -36.7 -49.9 51.1
vertex -20 -58.8 67
endloop
endfacet
facet normal -0.539 -0.842 -0.008
outer loop
vertex -36.7 -49.9 51.1
vertex -28.2 -55.5 67.4
vertex -37.9 -49.3 68
endloop
endfacet
facet normal 0.693 -0.721 -0.011
outer loop
vertex 46.8 -40.9 67.9
vertex 39.6 -47.8 66.7
vertex 43.2 -44.1 50.4
endloop
endfacet
facet normal -0.839 -0.542 -0.044
outer loop
vertex -55.4 -28.3 67.3
vertex -46.9 -40.1 50.4
vertex -48.6 -38.9 68.1
endloop
endfacet
facet normal 0.808 -0.588 -0.036
outer loop
vertex 46.8 -40.9 67.9
vertex 54.6 -29.1 50.5
vertex 52.8 -32.7 68.8
endloop
endfacet
facet normal -0.84 -0.54 -0.046
outer loop
vertex -55.4 -28.3 67.3
vertex -55.9 -26.1 50.5
vertex -46.9 -40.1 50.4
endloop
endfacet
facet normal -0.93 -0.368 -0.02
outer loop
vertex -55.9 -26.1 50.5
vertex -55.4 -28.3 67.3
vertex -60 -16.7 67.8
endloop
endfacet
facet normal 0.998 0.013 -0.063
outer loop
vertex 61.4 -7.2 50.5
vertex 61.2 7.4 50.4
vertex 62.5 0 69.3
endloop
endfacet
facet normal 0.994 0.109 -0.026
outer loop
vertex 62.5 0 69.3
vertex 61.2 7.4 50.4
vertex 61.5 8.8 67.8
endloop
endfacet
facet normal -0.959 0.283 -0.036
outer loop
vertex -61.6 9.3 68.6
vertex -57 24.6 66.3
vertex -60.8 9.7 50.5
endloop
endfacet
facet normal 0.973 0.229 -0.035
outer loop
vertex 61.2 7.4 50.4
vertex 57.9 21.5 51
vertex 61.5 8.8 67.8
endloop
endfacet
facet normal 0.921 0.38 -0.087
outer loop
vertex 54.7 29.9 68.6
vertex 59.4 18.4 68.1
vertex 50.5 35.9 50.4
endloop
endfacet
facet normal -0.851 0.526 0.005
outer loop
vertex -47.3 40.3 66.5
vertex -49 37.7 51
vertex -57 24.6 66.3
endloop
endfacet
facet normal -0.715 0.698 -0.039
outer loop
vertex -47.3 40.3 66.5
vertex -39.4 47.5 50.4
vertex -49 37.7 51
endloop
endfacet
facet normal -0.703 0.711 -0.027
outer loop
vertex -39.7 47.9 68.9
vertex -39.4 47.5 50.4
vertex -47.3 40.3 66.5
endloop
endfacet
facet normal 0.48 0.877 0.02
outer loop
vertex 37.8 49.4 67.3
vertex 28.8 54.7 50.9
vertex 22.5 57.8 66.3
endloop
endfacet
facet normal -0.02 0.999 -0.038
outer loop
vertex -4.7 61.6 65.9
vertex -11.3 60.9 51
vertex -8.6 61.6 67.9
endloop
endfacet
facet normal -0.216 -0.976 -0.006
outer loop
vertex -6.9 -61.7 67.1
vertex -20 -58.8 67
vertex -10.5 -60.8 51
endloop
endfacet
facet normal 0.539 -0.842 0.002
outer loop
vertex 26 -56.5 68
vertex 29.2 -54.5 51.2
vertex 39.6 -47.8 66.7
endloop
endfacet
facet normal -0.974 -0.186 -0.13
outer loop
vertex -55.9 -26.1 50.5
vertex -60 -16.7 67.8
vertex -61.7 -7.3 67.1
endloop
endfacet
facet normal 0.991 -0.132 -0.007
outer loop
vertex 61.5 -7.3 65.9
vertex 61.4 -7.2 50.5
vertex 62.5 0 69.3
endloop
endfacet
facet normal 0.816 0.577 0.002
outer loop
vertex 50.5 35.9 50.4
vertex 47.7 39.8 68
vertex 54.7 29.9 68.6
endloop
endfacet
facet normal -0.562 0.827 -0.027
outer loop
vertex -39.4 47.5 50.4
vertex -39.7 47.9 68.9
vertex -31.1 53.7 67.4
endloop
endfacet
facet normal -0.422 0.906 -0.006
outer loop
vertex -27.2 55.4 50.4
vertex -31.1 53.7 67.4
vertex -19.1 59.3 68.6
endloop
endfacet
facet normal -0.009 -1 0.015
outer loop
vertex 0.1 -62 51
vertex 6.9 -61.8 68.5
vertex -6.9 -61.7 67.1
endloop
endfacet
facet normal -1 0.004 0.02
outer loop
vertex -61.7 -7.3 67.1
vertex -61.6 9.3 68.6
vertex -62 -0.9 50.5
endloop
endfacet
facet normal 0.976 0.215 -0.047
outer loop
vertex 57.9 21.5 51
vertex 59.4 18.4 68.1
vertex 61.5 8.8 67.8
endloop
endfacet
facet normal -0.803 0.5 -0.326
outer loop
vertex -47.3 40.3 66.5
vertex -57 24.6 66.3
vertex -52.7 33 68.6
endloop
endfacet
facet normal 0.484 0.868 -0.112
outer loop
vertex 37.8 49.4 67.3
vertex 22.5 57.8 66.3
vertex 27.8 55.7 72.9
endloop
endfacet
facet normal 0.247 0.929 -0.276
outer loop
vertex 22.5 57.8 66.3
vertex 5.9 61.5 63.9
vertex 10.6 61.5 68.1
endloop
endfacet
facet normal -0.04 0.965 -0.259
outer loop
vertex -4.7 61.6 65.9
vertex 0 62.6 68.9
vertex 5.9 61.5 63.9
endloop
endfacet
facet normal 0.696 0.718 -0.004
outer loop
vertex 39.3 48.2 114.3
vertex 47.7 39.8 68
vertex 37.8 49.4 67.3
endloop
endfacet
facet normal 0.321 -0.947 0.002
outer loop
vertex 26 -56.5 68
vertex 27.2 -56 114.7
vertex 15.1 -60.2 66.3
endloop
endfacet
facet normal 0.539 -0.843 -0.005
outer loop
vertex 27.2 -56 114.7
vertex 26 -56.5 68
vertex 39.6 -47.8 66.7
endloop
endfacet
facet normal 0.692 -0.722 -0.001
outer loop
vertex 39.6 -47.8 66.7
vertex 46.8 -40.9 67.9
vertex 45.6 -42.1 114.8
endloop
endfacet
facet normal -0.958 0.287 -0.005
outer loop
vertex -57.4 23.8 100.3
vertex -57 24.6 66.3
vertex -61.6 9.3 68.6
endloop
endfacet
facet normal 0.192 -0.981 0.001
outer loop
vertex 15.1 -60.2 66.3
vertex 6.6 -61.8 131.8
vertex 6.9 -61.8 68.5
endloop
endfacet
facet normal -0.373 -0.928 -0.002
outer loop
vertex -28.2 -55.5 67.4
vertex -20 -58.8 67
vertex -24.2 -57.3 163.3
endloop
endfacet
facet normal 0.977 -0.212 -0.012
outer loop
vertex 58.5 -21.2 67.5
vertex 61.5 -7.3 65.9
vertex 61.3 -11.1 118.7
endloop
endfacet
facet normal 0.977 0.214 -0.005
outer loop
vertex 61.5 8.8 67.8
vertex 59.4 18.4 68.1
vertex 61.2 11.3 119.2
endloop
endfacet
facet normal -0.21 0.978 0.002
outer loop
vertex -4.7 61.6 65.9
vertex 0.3 62.5 135.7
vertex 0 62.6 68.9
endloop
endfacet
facet normal 0.994 0.113 0.002
outer loop
vertex 62.5 0 69.3
vertex 61.5 8.8 67.8
vertex 62.3 0.9 119.3
endloop
endfacet
facet normal -0.89 0.455 0.002
outer loop
vertex -57 24.6 66.3
vertex -53 32.3 101.9
vertex -52.7 33 68.6
endloop
endfacet
facet normal -0.697 -0.717 -0.007
outer loop
vertex -48.6 -38.9 68.1
vertex -37.9 -49.3 68
vertex -45.3 -42.5 108.7
endloop
endfacet
facet normal -0.214 0.977 0
outer loop
vertex -19.1 59.3 68.6
vertex -20.3 59 165.4
vertex -8.6 61.6 67.9
endloop
endfacet
facet normal 0.702 -0.712 -0.003
outer loop
vertex 39.4 -48.2 113
vertex 39.6 -47.8 66.7
vertex 45.6 -42.1 114.8
endloop
endfacet
facet normal -0.984 -0.178 -0.001
outer loop
vertex -61.7 -7.6 102.9
vertex -61.7 -7.3 67.1
vertex -60 -16.7 67.8
endloop
endfacet
facet normal -0.959 0.284 -0.003
outer loop
vertex -61.6 9.3 68.6
vertex -61.7 9.3 101.2
vertex -57.4 23.8 100.3
endloop
endfacet
facet normal -0.007 -1 0
outer loop
vertex 6.9 -61.8 68.5
vertex 6.6 -61.8 131.8
vertex -6.9 -61.7 67.1
endloop
endfacet
facet normal -0.842 -0.539 0.014
outer loop
vertex -48.6 -38.9 68.1
vertex -57 -24.9 101.1
vertex -55.4 -28.3 67.3
endloop
endfacet
facet normal 0.896 -0.444 0.002
outer loop
vertex 58.4 -21.2 121
vertex 52.8 -32.7 68.8
vertex 58.5 -21.2 67.5
endloop
endfacet
facet normal 0.926 0.379 -0.005
outer loop
vertex 56.3 26.7 118.2
vertex 59.4 18.4 68.1
vertex 54.7 29.9 68.6
endloop
endfacet
facet normal 0.533 0.846 0
outer loop
vertex 37.8 49.4 67.3
vertex 27.8 55.7 72.9
vertex 28.9 55 112.4
endloop
endfacet
facet normal 0.807 -0.591 0
outer loop
vertex 46.8 -40.9 67.9
vertex 52.8 -32.7 68.8
vertex 52.2 -33.5 114.6
endloop
endfacet
facet normal 0.817 0.577 -0.008
outer loop
vertex 49.9 37.3 112
vertex 54.7 29.9 68.6
vertex 47.7 39.8 68
endloop
endfacet
facet normal 0.296 0.955 -0.006
outer loop
vertex 14.8 60.5 114.8
vertex 22.5 57.8 66.3
vertex 10.6 61.5 68.1
endloop
endfacet
facet normal -0.686 -0.728 -0.003
outer loop
vertex -37.9 -49.3 68
vertex -41.9 -45.8 131.8
vertex -45.3 -42.5 108.7
endloop
endfacet
facet normal -0.888 0.46 0
outer loop
vertex -53 32.3 101.9
vertex -57 24.6 66.3
vertex -57.4 23.8 100.3
endloop
endfacet
facet normal -0.806 0.591 0.005
outer loop
vertex -53 32.3 101.9
vertex -45.7 42.2 107.9
vertex -52.7 33 68.6
endloop
endfacet
facet normal -0.869 -0.495 -0.011
outer loop
vertex -48.6 -38.9 68.1
vertex -51.2 -35.1 102.6
vertex -57 -24.9 101.1
endloop
endfacet
facet normal -0.93 -0.368 -0.007
outer loop
vertex -57 -24.9 101.1
vertex -60 -16.7 67.8
vertex -55.4 -28.3 67.3
endloop
endfacet
facet normal -1 0.006 -0.003
outer loop
vertex -61.7 -7.3 67.1
vertex -61.7 9.3 101.2
vertex -61.6 9.3 68.6
endloop
endfacet
facet normal -0.706 0.708 -0.005
outer loop
vertex -45.7 42.2 107.9
vertex -39.7 47.9 68.9
vertex -47.3 40.3 66.5
endloop
endfacet
facet normal 0.793 -0.609 0.005
outer loop
vertex 45.6 -42.1 114.8
vertex 46.8 -40.9 67.9
vertex 52.2 -33.5 114.6
endloop
endfacet
facet normal 0.362 0.932 0.006
outer loop
vertex 27.8 55.7 72.9
vertex 22.5 57.8 66.3
vertex 14.8 60.5 114.8
endloop
endfacet
facet normal -1 0 0
outer loop
vertex -61.7 -7.6 102.9
vertex -61.7 9.3 101.2
vertex -61.7 -7.3 67.1
endloop
endfacet
facet normal -0.422 0.906 -0.008
outer loop
vertex -19.1 59.3 68.6
vertex -31.1 53.7 67.4
vertex -22.5 58 102
endloop
endfacet
facet normal -0.803 0.595 0.004
outer loop
vertex -52.7 33 68.6
vertex -45.7 42.2 107.9
vertex -47.3 40.3 66.5
endloop
endfacet
facet normal -0.964 -0.264 0.022
outer loop
vertex -60 -16.7 67.8
vertex -57 -24.9 101.1
vertex -61.7 -7.6 102.9
endloop
endfacet
facet normal -0.539 -0.843 -0.002
outer loop
vertex -37.9 -49.3 68
vertex -28.2 -55.5 67.4
vertex -35.3 -51.2 161.5
endloop
endfacet
facet normal 0.547 0.837 0.004
outer loop
vertex 28.9 55 112.4
vertex 39.3 48.2 114.3
vertex 37.8 49.4 67.3
endloop
endfacet
facet normal -0.785 -0.619 0.009
outer loop
vertex -45.3 -42.5 108.7
vertex -51.2 -35.1 102.6
vertex -48.6 -38.9 68.1
endloop
endfacet
facet normal 0.18 -0.984 -0.001
outer loop
vertex 15.1 -60.2 66.3
vertex 14.2 -60.4 116.4
vertex 6.6 -61.8 131.8
endloop
endfacet
facet normal -0.216 -0.976 -0.005
outer loop
vertex -6.9 -61.7 67.1
vertex -8.4 -61.8 151.4
vertex -20 -58.8 67
endloop
endfacet
facet normal 0.994 0.105 0.001
outer loop
vertex 62.3 0.9 119.3
vertex 61.5 8.8 67.8
vertex 61.2 11.3 119.2
endloop
endfacet
facet normal -0.559 0.829 -0.002
outer loop
vertex -31.1 53.7 67.4
vertex -39.7 47.9 68.9
vertex -35.2 51.2 161.6
endloop
endfacet
facet normal -0.871 0.283 0.401
outer loop
vertex -56.7 18.6 105.5
vertex -57.4 23.8 100.3
vertex -61.7 9.3 101.2
endloop
endfacet
facet normal -0.826 -0.276 0.491
outer loop
vertex -57 -24.9 101.1
vertex -56.5 -18.2 105.7
vertex -61.7 -7.6 102.9
endloop
endfacet
facet normal -0.824 0.341 0.452
outer loop
vertex -56.7 18.6 105.5
vertex -53 32.3 101.9
vertex -57.4 23.8 100.3
endloop
endfacet
facet normal 0.855 0.519 0.006
outer loop
vertex 56.3 26.7 118.2
vertex 54.7 29.9 68.6
vertex 49.9 37.3 112
endloop
endfacet
facet normal 0.186 0.983 0.003
outer loop
vertex 0 62.6 68.9
vertex 4.8 61.5 135.4
vertex 5.9 61.5 63.9
endloop
endfacet
facet normal 0.217 0.976 0
outer loop
vertex 0.3 62.5 135.7
vertex 4.8 61.5 135.4
vertex 0 62.6 68.9
endloop
endfacet
facet normal 0.538 -0.843 -0.005
outer loop
vertex 39.6 -47.8 66.7
vertex 39.4 -48.2 113
vertex 27.2 -56 114.7
endloop
endfacet
facet normal -0.745 -0.339 0.575
outer loop
vertex -51.2 -35.1 102.6
vertex -56.5 -18.2 105.7
vertex -57 -24.9 101.1
endloop
endfacet
facet normal -0.721 0.069 0.689
outer loop
vertex -56.7 18.6 105.5
vertex -61.7 9.3 101.2
vertex -61.7 -7.6 102.9
endloop
endfacet
facet normal 0.717 0.697 0.004
outer loop
vertex 39.3 48.2 114.3
vertex 49.9 37.3 112
vertex 47.7 39.8 68
endloop
endfacet
facet normal 0.321 -0.947 0.002
outer loop
vertex 15.1 -60.2 66.3
vertex 27.2 -56 114.7
vertex 14.2 -60.4 116.4
endloop
endfacet
facet normal 0.961 -0.276 0.002
outer loop
vertex 58.4 -21.2 121
vertex 58.5 -21.2 67.5
vertex 61.3 -11.1 118.7
endloop
endfacet
facet normal -0.684 0.353 0.639
outer loop
vertex -56.7 18.6 105.5
vertex -48.8 33.2 105.9
vertex -53 32.3 101.9
endloop
endfacet
facet normal -0.211 -0.977 -0.006
outer loop
vertex -20 -58.8 67
vertex -8.4 -61.8 151.4
vertex -12.9 -60.9 163.7
endloop
endfacet
facet normal -0.59 -0.321 0.741
outer loop
vertex -51.2 -35.1 102.6
vertex -49.3 -31.2 105.8
vertex -56.5 -18.2 105.7
endloop
endfacet
facet normal 0.999 -0.042 0.001
outer loop
vertex 61.3 -11.1 118.7
vertex 61.5 -7.3 65.9
vertex 61.6 -3.9 121.6
endloop
endfacet
facet normal 0.99 -0.139 0.007
outer loop
vertex 61.6 -3.9 121.6
vertex 61.5 -7.3 65.9
vertex 62.5 0 69.3
endloop
endfacet
facet normal -0.471 0.002 0.882
outer loop
vertex -56.7 18.6 105.5
vertex -61.7 -7.6 102.9
vertex -56.5 -18.2 105.7
endloop
endfacet
facet normal -0.782 -0.12 0.611
outer loop
vertex -49.3 -31.2 105.8
vertex -51.2 -35.1 102.6
vertex -45.3 -42.5 108.7
endloop
endfacet
facet normal 0.99 -0.141 0.007
outer loop
vertex 62.3 0.9 119.3
vertex 61.6 -3.9 121.6
vertex 62.5 0 69.3
endloop
endfacet
facet normal -0.06 0.005 0.998
outer loop
vertex -56.5 -18.2 105.7
vertex -48.8 33.2 105.9
vertex -56.7 18.6 105.5
endloop
endfacet
facet normal -0.016 -0.001 1
outer loop
vertex -49.3 -31.2 105.8
vertex -48.8 33.2 105.9
vertex -56.5 -18.2 105.7
endloop
endfacet
facet normal 0.892 -0.452 0.004
outer loop
vertex 52.2 -33.5 114.6
vertex 52.8 -32.7 68.8
vertex 58.4 -21.2 121
endloop
endfacet
facet normal -0.696 0.081 0.713
outer loop
vertex -48.8 33.2 105.9
vertex -45.7 42.2 107.9
vertex -53 32.3 101.9
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 10.6 61.5 68.1
vertex 5.9 61.5 63.9
vertex 4.8 61.5 135.4
endloop
endfacet
facet normal -0.581 0.003 0.814
outer loop
vertex -48.8 33.2 105.9
vertex -49.3 -31.2 105.8
vertex -45.3 -42.5 108.7
endloop
endfacet
facet normal 0.121 0.993 0.01
outer loop
vertex 10.6 61.5 68.1
vertex 4.8 61.5 135.4
vertex 14.8 60.5 114.8
endloop
endfacet
facet normal -0.002 -1 -0.001
outer loop
vertex -6.9 -61.7 67.1
vertex 6.6 -61.8 131.8
vertex -8.4 -61.8 151.4
endloop
endfacet
facet normal -0.553 0.005 0.833
outer loop
vertex -45.7 42.2 107.9
vertex -48.8 33.2 105.9
vertex -45.3 -42.5 108.7
endloop
endfacet
facet normal 0.953 0.304 0.009
outer loop
vertex 59.4 18.4 68.1
vertex 56.3 26.7 118.2
vertex 61.2 11.3 119.2
endloop
endfacet
facet normal -0.452 0.892 0.002
outer loop
vertex -31.1 53.7 67.4
vertex -20.3 59 165.4
vertex -22.5 58 102
endloop
endfacet
facet normal -0.676 0.737 0.004
outer loop
vertex -41.4 46 136.1
vertex -39.7 47.9 68.9
vertex -45.7 42.2 107.9
endloop
endfacet
facet normal 0.364 0.931 0.006
outer loop
vertex 27.8 55.7 72.9
vertex 14.8 60.5 114.8
vertex 28.9 55 112.4
endloop
endfacet
facet normal -0.654 -0.756 0
outer loop
vertex -37.9 -49.3 68
vertex -38.3 -48.9 155.9
vertex -41.9 -45.8 131.8
endloop
endfacet
facet normal -0.988 -0.003 0.157
outer loop
vertex -45.3 -42.5 108.7
vertex -43.3 42.4 123
vertex -45.7 42.2 107.9
endloop
endfacet
facet normal -0.372 0.928 -0.002
outer loop
vertex -22.5 58 102
vertex -20.3 59 165.4
vertex -19.1 59.3 68.6
endloop
endfacet
facet normal 0.383 0.74 0.553
outer loop
vertex 39.3 48.2 114.3
vertex 28.9 55 112.4
vertex 14.8 60.5 114.8
endloop
endfacet
facet normal 0.506 -0.673 0.54
outer loop
vertex 45.6 -42.1 114.8
vertex 27.2 -56 114.7
vertex 39.4 -48.2 113
endloop
endfacet
facet normal 0.697 0.594 0.401
outer loop
vertex 49.2 34.2 117.8
vertex 49.9 37.3 112
vertex 39.3 48.2 114.3
endloop
endfacet
facet normal 0.391 0.758 0.522
outer loop
vertex 14.8 60.5 114.8
vertex 18.8 56.3 117.9
vertex 39.3 48.2 114.3
endloop
endfacet
facet normal -0.991 0.001 0.135
outer loop
vertex -45.3 -42.5 108.7
vertex -43.9 -41.6 119
vertex -43.3 42.4 123
endloop
endfacet
facet normal 0.648 0.636 0.418
outer loop
vertex 49.2 34.2 117.8
vertex 56.3 26.7 118.2
vertex 49.9 37.3 112
endloop
endfacet
facet normal 0.44 0.498 0.747
outer loop
vertex 49.2 34.2 117.8
vertex 39.3 48.2 114.3
vertex 34.2 47.6 117.7
endloop
endfacet
facet normal 0.371 0.642 0.671
outer loop
vertex 34.2 47.6 117.7
vertex 39.3 48.2 114.3
vertex 18.8 56.3 117.9
endloop
endfacet
facet normal 0.268 -0.464 0.844
outer loop
vertex 27.2 -56 114.7
vertex 19.5 -54.8 117.8
vertex 14.2 -60.4 116.4
endloop
endfacet
facet normal 0.289 -0.388 0.875
outer loop
vertex 27.2 -56 114.7
vertex 45.6 -42.1 114.8
vertex 47 -34.3 117.8
endloop
endfacet
facet normal 0.526 -0.386 0.758
outer loop
vertex 45.6 -42.1 114.8
vertex 52.2 -33.5 114.6
vertex 47 -34.3 117.8
endloop
endfacet
facet normal 0.291 -0.39 0.874
outer loop
vertex 27.2 -56 114.7
vertex 47 -34.3 117.8
vertex 19.5 -54.8 117.8
endloop
endfacet
facet normal -0.989 -0.048 0.139
outer loop
vertex -41.9 -45.8 131.8
vertex -43.9 -41.6 119
vertex -45.3 -42.5 108.7
endloop
endfacet
facet normal -0.004 0.005 1
outer loop
vertex 47 -34.3 117.8
vertex 20 -35.9 117.7
vertex 19.5 -54.8 117.8
endloop
endfacet
facet normal 0.025 -0.477 0.879
outer loop
vertex 47 -34.3 117.8
vertex 15.5 -31.9 120
vertex 20 -35.9 117.7
endloop
endfacet
facet normal 0.458 -0.678 0.575
outer loop
vertex 52.2 -33.5 114.6
vertex 52.9 -27.6 121
vertex 47 -34.3 117.8
endloop
endfacet
facet normal 0.673 -0.579 0.46
outer loop
vertex 52.9 -27.6 121
vertex 52.2 -33.5 114.6
vertex 58.4 -21.2 121
endloop
endfacet
facet normal 0 0.007 1
outer loop
vertex 49.2 34.2 117.8
vertex 34.2 47.6 117.7
vertex 19.6 34.2 117.8
endloop
endfacet
facet normal 0.011 -0.004 1
outer loop
vertex 19.6 34.2 117.8
vertex 34.2 47.6 117.7
vertex 18.8 56.3 117.9
endloop
endfacet
facet normal 0.513 0.769 0.381
outer loop
vertex 14.8 60.5 114.8
vertex 14.4 57.4 121.6
vertex 18.8 56.3 117.9
endloop
endfacet
facet normal 0 1 0
outer loop
vertex -4.7 61.6 65.9
vertex -8.6 61.6 67.9
vertex -1.8 61.6 148.8
endloop
endfacet
facet normal 0.575 -0.664 0.479
outer loop
vertex 19.5 -54.8 117.8
vertex 14.9 -56.4 121.1
vertex 14.2 -60.4 116.4
endloop
endfacet
facet normal 0.578 0.022 0.816
outer loop
vertex 15.5 -31.9 120
vertex 14.9 -56.4 121.1
vertex 19.5 -54.8 117.8
endloop
endfacet
facet normal 0.45 -0.007 0.893
outer loop
vertex 19.5 -54.8 117.8
vertex 20 -35.9 117.7
vertex 15.5 -31.9 120
endloop
endfacet
facet normal 0.565 0.017 0.825
outer loop
vertex 19.6 34.2 117.8
vertex 18.8 56.3 117.9
vertex 14.6 30.5 121.3
endloop
endfacet
facet normal 0.916 -0.182 0.357
outer loop
vertex 61.6 -3.9 121.6
vertex 58.4 -21.2 121
vertex 61.3 -11.1 118.7
endloop
endfacet
facet normal 0.505 0.515 0.692
outer loop
vertex 56.3 26.7 118.2
vertex 49.2 34.2 117.8
vertex 56.6 20.9 122.3
endloop
endfacet
facet normal 0.643 -0.004 0.766
outer loop
vertex 14.6 30.5 121.3
vertex 18.8 56.3 117.9
vertex 14.4 57.4 121.6
endloop
endfacet
facet normal 0.663 0.077 0.745
outer loop
vertex 61.2 11.3 119.2
vertex 56.6 20.9 122.3
vertex 62.3 0.9 119.3
endloop
endfacet
facet normal 0.88 0.304 0.365
outer loop
vertex 61.2 11.3 119.2
vertex 56.3 26.7 118.2
vertex 56.6 20.9 122.3
endloop
endfacet
facet normal 0 0.687 0.726
outer loop
vertex 49.2 34.2 117.8
vertex 19.6 34.2 117.8
vertex 14.6 30.5 121.3
endloop
endfacet
facet normal -0.986 -0.052 0.157
outer loop
vertex -45.7 42.2 107.9
vertex -43.3 42.4 123
vertex -41.4 46 136.1
endloop
endfacet
facet normal -0.683 0.73 0.003
outer loop
vertex -39.7 47.9 68.9
vertex -41.4 46 136.1
vertex -38.2 48.9 156.2
endloop
endfacet
facet normal 0.148 -0.529 0.835
outer loop
vertex 36.4 -25.9 125
vertex 47 -34.3 117.8
vertex 52.9 -27.6 121
endloop
endfacet
facet normal 0.816 0.149 0.559
outer loop
vertex 61.6 -3.9 121.6
vertex 62.3 0.9 119.3
vertex 56.6 20.9 122.3
endloop
endfacet
facet normal 0.003 -0.654 0.756
outer loop
vertex 15.5 -31.9 120
vertex 47 -34.3 117.8
vertex 11.7 -22.9 127.8
endloop
endfacet
facet normal 0.008 -0.645 0.764
outer loop
vertex 11.7 -22.9 127.8
vertex 47 -34.3 117.8
vertex 36.4 -25.9 125
endloop
endfacet
facet normal 0.012 0.623 0.782
outer loop
vertex 36.8 20.9 128.6
vertex 49.2 34.2 117.8
vertex 14.6 30.5 121.3
endloop
endfacet
facet normal 0.349 -0.3 0.888
outer loop
vertex 36.7 -16.3 131.2
vertex 52.9 -27.6 121
vertex 58.4 -21.2 121
endloop
endfacet
facet normal 0.486 0.073 0.871
outer loop
vertex 56.6 20.9 122.3
vertex 46.9 -3.9 129.8
vertex 61.6 -3.9 121.6
endloop
endfacet
facet normal -0.482 -0.876 0.004
outer loop
vertex -24.2 -57.3 163.3
vertex -35.3 -51.2 161.5
vertex -28.2 -55.5 67.4
endloop
endfacet
facet normal 0.898 -0.002 0.44
outer loop
vertex 14.9 -56.4 121.1
vertex 15.5 -31.9 120
vertex 11.7 -22.9 127.8
endloop
endfacet
facet normal 0.145 -0.54 0.829
outer loop
vertex 36.7 -16.3 131.2
vertex 36.4 -25.9 125
vertex 52.9 -27.6 121
endloop
endfacet
facet normal 0.272 0.441 0.855
outer loop
vertex 49.2 34.2 117.8
vertex 36.8 20.9 128.6
vertex 56.6 20.9 122.3
endloop
endfacet
facet normal 0.723 0.612 0.321
outer loop
vertex 14.4 57.4 121.6
vertex 14.8 60.5 114.8
vertex 4.8 61.5 135.4
endloop
endfacet
facet normal 0 1 0
outer loop
vertex -8.6 61.6 67.9
vertex -8 61.6 159.8
vertex -1.8 61.6 148.8
endloop
endfacet
facet normal -0.988 0 0.154
outer loop
vertex -43.3 42.4 123
vertex -43.9 -41.6 119
vertex -41.9 -45.8 131.8
endloop
endfacet
facet normal 0.913 0.002 0.408
outer loop
vertex 14.6 30.5 121.3
vertex 14.4 57.4 121.6
vertex 11 20.8 129.4
endloop
endfacet
facet normal -0.332 0.943 0.012
outer loop
vertex -1.8 61.6 148.8
vertex 0.3 62.5 135.7
vertex -4.7 61.6 65.9
endloop
endfacet
facet normal 0.484 -0.12 0.867
outer loop
vertex 58.4 -21.2 121
vertex 61.6 -3.9 121.6
vertex 46.9 -3.9 129.8
endloop
endfacet
facet normal 0.463 0.086 0.882
outer loop
vertex 46.9 -3.9 129.8
vertex 56.6 20.9 122.3
vertex 38.4 8.1 133.1
endloop
endfacet
facet normal 0.021 0.636 0.771
outer loop
vertex 36.8 20.9 128.6
vertex 14.6 30.5 121.3
vertex 11 20.8 129.4
endloop
endfacet
facet normal -0.61 0.792 0.001
outer loop
vertex -38.2 48.9 156.2
vertex -35.2 51.2 161.6
vertex -39.7 47.9 68.9
endloop
endfacet
facet normal -0.304 -0.953 0.002
outer loop
vertex -20 -58.8 67
vertex -12.9 -60.9 163.7
vertex -24.2 -57.3 163.3
endloop
endfacet
facet normal 0.377 -0.208 0.902
outer loop
vertex 36.7 -16.3 131.2
vertex 58.4 -21.2 121
vertex 46.9 -3.9 129.8
endloop
endfacet
facet normal 0.907 0.005 0.421
outer loop
vertex 11 20.8 129.4
vertex 14.4 57.4 121.6
vertex 6.1 57.1 139.5
endloop
endfacet
facet normal 0.284 0.349 0.893
outer loop
vertex 56.6 20.9 122.3
vertex 36.8 20.9 128.6
vertex 38.4 8.1 133.1
endloop
endfacet
facet normal 0.029 -0.543 0.839
outer loop
vertex 11.7 -22.9 127.8
vertex 36.4 -25.9 125
vertex 36.7 -16.3 131.2
endloop
endfacet
facet normal -0.206 0.979 0.001
outer loop
vertex -8.6 61.6 67.9
vertex -20.3 59 165.4
vertex -8 61.6 159.8
endloop
endfacet
facet normal 0.751 0.555 0.358
outer loop
vertex 4.8 61.5 135.4
vertex 6.1 57.1 139.5
vertex 14.4 57.4 121.6
endloop
endfacet
facet normal -0.001 -0.454 0.891
outer loop
vertex 36.7 -16.3 131.2
vertex 10.1 -12.9 132.9
vertex 11.7 -22.9 127.8
endloop
endfacet
facet normal 0.026 0.448 0.893
outer loop
vertex 11 20.8 129.4
vertex 32.2 12.2 133.1
vertex 36.8 20.9 128.6
endloop
endfacet
facet normal 0.892 -0.005 0.451
outer loop
vertex 11 20.8 129.4
vertex 6.1 57.1 139.5
vertex 8.1 0.6 134.9
endloop
endfacet
facet normal 0.23 0.348 0.909
outer loop
vertex 38.4 8.1 133.1
vertex 36.8 20.9 128.6
vertex 32.2 12.2 133.1
endloop
endfacet
facet normal 0.778 -0.531 0.336
outer loop
vertex 14.9 -56.4 121.1
vertex 6.6 -61.8 131.8
vertex 14.2 -60.4 116.4
endloop
endfacet
facet normal 0.904 0.001 0.427
outer loop
vertex 5.7 -55.9 140.6
vertex 14.9 -56.4 121.1
vertex 11.7 -22.9 127.8
endloop
endfacet
facet normal 0.498 -0.329 0.802
outer loop
vertex 10.1 -12.9 132.9
vertex 7.7 -10.2 135.5
vertex 11.7 -22.9 127.8
endloop
endfacet
facet normal 0.021 -0.312 0.95
outer loop
vertex 36.7 -16.3 131.2
vertex 33.6 -8.6 133.8
vertex 10.1 -12.9 132.9
endloop
endfacet
facet normal 0.34 -0.175 0.924
outer loop
vertex 36.7 -16.3 131.2
vertex 46.9 -3.9 129.8
vertex 33.6 -8.6 133.8
endloop
endfacet
facet normal -0.007 0.381 0.925
outer loop
vertex 32.2 12.2 133.1
vertex 11 20.8 129.4
vertex 9.9 11.8 133.1
endloop
endfacet
facet normal 0.303 -0.047 0.952
outer loop
vertex 46.9 -3.9 129.8
vertex 38.4 8.1 133.1
vertex 33.6 -8.6 133.8
endloop
endfacet
facet normal -0.972 0.18 0.149
outer loop
vertex 9.9 11.8 133.1
vertex 11 20.8 129.4
vertex 8.1 0.6 134.9
endloop
endfacet
facet normal -0.014 -0.131 0.991
outer loop
vertex 33.6 -8.6 133.8
vertex 28.6 -0.5 134.8
vertex 10.1 -12.9 132.9
endloop
endfacet
facet normal 0.18 -0.01 0.984
outer loop
vertex 33.6 -8.6 133.8
vertex 38.4 8.1 133.1
vertex 28.6 -0.5 134.8
endloop
endfacet
facet normal 0.013 0.157 0.988
outer loop
vertex 8.1 0.6 134.9
vertex 28.6 -0.5 134.8
vertex 9.9 11.8 133.1
endloop
endfacet
facet normal -0.002 0.133 0.991
outer loop
vertex 32.2 12.2 133.1
vertex 9.9 11.8 133.1
vertex 28.6 -0.5 134.8
endloop
endfacet
facet normal 0.074 0.112 0.991
outer loop
vertex 38.4 8.1 133.1
vertex 32.2 12.2 133.1
vertex 28.6 -0.5 134.8
endloop
endfacet
facet normal -0.99 -0.001 0.144
outer loop
vertex -41.9 -45.8 131.8
vertex -41.4 46 136.1
vertex -43.3 42.4 123
endloop
endfacet
facet normal 0.894 0.011 0.447
outer loop
vertex 7.7 -10.2 135.5
vertex 5.7 -55.9 140.6
vertex 11.7 -22.9 127.8
endloop
endfacet
facet normal 0.74 0.01 0.673
outer loop
vertex 7.7 -10.2 135.5
vertex 10.1 -12.9 132.9
vertex 8.1 0.6 134.9
endloop
endfacet
facet normal -0.003 -0.147 0.989
outer loop
vertex 10.1 -12.9 132.9
vertex 28.6 -0.5 134.8
vertex 8.1 0.6 134.9
endloop
endfacet
facet normal 0.799 -0.458 0.389
outer loop
vertex 14.9 -56.4 121.1
vertex 5.7 -55.9 140.6
vertex 6.6 -61.8 131.8
endloop
endfacet
facet normal 0.222 0.97 0.102
outer loop
vertex 4.8 61.5 135.4
vertex 0.3 62.5 135.7
vertex -1.8 61.6 148.8
endloop
endfacet
facet normal 0.884 -0.007 0.467
outer loop
vertex 7.7 -10.2 135.5
vertex 8.1 0.6 134.9
vertex 6.1 57.1 139.5
endloop
endfacet
facet normal -0.989 -0.002 0.148
outer loop
vertex -41.9 -45.8 131.8
vertex -40 -45.6 144.5
vertex -41.4 46 136.1
endloop
endfacet
facet normal 0.746 0.559 0.363
outer loop
vertex 4.8 61.5 135.4
vertex -1.8 61.6 148.8
vertex 6.1 57.1 139.5
endloop
endfacet
facet normal -0.609 -0.793 0.001
outer loop
vertex -37.9 -49.3 68
vertex -35.3 -51.2 161.5
vertex -38.3 -48.9 155.9
endloop
endfacet
facet normal 0.93 0 0.367
outer loop
vertex 5.7 -55.9 140.6
vertex 7.7 -10.2 135.5
vertex 6.1 57.1 139.5
endloop
endfacet
facet normal -0.988 -0.001 0.155
outer loop
vertex -39.7 46 146.9
vertex -41.4 46 136.1
vertex -40 -45.6 144.5
endloop
endfacet
facet normal 0.835 -0.413 0.362
outer loop
vertex 6.6 -61.8 131.8
vertex 5.7 -55.9 140.6
vertex -2.3 -57.6 157.1
endloop
endfacet
facet normal -0.989 0.002 0.148
outer loop
vertex -40 -45.6 144.5
vertex -41.9 -45.8 131.8
vertex -38.3 -48.9 155.9
endloop
endfacet
facet normal -0.988 0.012 0.155
outer loop
vertex -38.2 48.9 156.2
vertex -41.4 46 136.1
vertex -39.7 46 146.9
endloop
endfacet
facet normal 0.903 0.001 0.431
outer loop
vertex 5.7 -55.9 140.6
vertex 6.1 57.1 139.5
vertex -3.3 56.7 159.2
endloop
endfacet
facet normal 0.748 0.552 0.368
outer loop
vertex -1.8 61.6 148.8
vertex -3.3 56.7 159.2
vertex 6.1 57.1 139.5
endloop
endfacet
facet normal 0.688 0.613 0.388
outer loop
vertex -3.3 56.7 159.2
vertex -1.8 61.6 148.8
vertex -8 61.6 159.8
endloop
endfacet
facet normal -0.989 -0.001 0.147
outer loop
vertex -38.3 -48.9 155.9
vertex -39.7 46 146.9
vertex -40 -45.6 144.5
endloop
endfacet
facet normal 0.9 0 0.436
outer loop
vertex -3.3 56.7 159.2
vertex -2.3 -57.6 157.1
vertex 5.7 -55.9 140.6
endloop
endfacet
facet normal -0.987 0.001 0.159
outer loop
vertex -39.7 46 146.9
vertex -38.3 -48.9 155.9
vertex -38.2 48.9 156.2
endloop
endfacet
facet normal -0.464 0.886 0.003
outer loop
vertex -31.1 53.7 67.4
vertex -35.2 51.2 161.6
vertex -20.3 59 165.4
endloop
endfacet
facet normal 0.448 -0.843 0.297
outer loop
vertex 6.6 -61.8 131.8
vertex -2.3 -57.6 157.1
vertex -12.9 -60.9 163.7
endloop
endfacet
facet normal 0.178 -0.974 0.137
outer loop
vertex -8.4 -61.8 151.4
vertex 6.6 -61.8 131.8
vertex -12.9 -60.9 163.7
endloop
endfacet
facet normal -0.882 -0.001 0.472
outer loop
vertex -38.2 48.9 156.2
vertex -38.3 -48.9 155.9
vertex -35.3 -51.2 161.5
endloop
endfacet
facet normal -0.874 0 0.486
outer loop
vertex -35.3 -51.2 161.5
vertex -35.2 51.2 161.6
vertex -38.2 48.9 156.2
endloop
endfacet
facet normal 0.511 -0.727 0.458
outer loop
vertex -12.9 -60.9 163.7
vertex -2.3 -57.6 157.1
vertex -6.5 -56.4 163.7
endloop
endfacet
facet normal 0.843 -0.002 0.537
outer loop
vertex -2.3 -57.6 157.1
vertex -3.3 56.7 159.2
vertex -6.5 -56.4 163.7
endloop
endfacet
facet normal 0.795 0.002 0.607
outer loop
vertex -6.5 -56.4 163.7
vertex -3.3 56.7 159.2
vertex -7.5 56.7 164.7
endloop
endfacet
facet normal -0.499 0.711 0.496
outer loop
vertex -35.2 51.2 161.6
vertex -29.8 51.5 166.6
vertex -20.3 59 165.4
endloop
endfacet
facet normal 0.655 0.567 0.5
outer loop
vertex -3.3 56.7 159.2
vertex -8 61.6 159.8
vertex -7.5 56.7 164.7
endloop
endfacet
facet normal -0.692 0 0.722
outer loop
vertex -30.6 -50.8 166
vertex -35.2 51.2 161.6
vertex -35.3 -51.2 161.5
endloop
endfacet
facet normal -0.679 0.001 0.734
outer loop
vertex -35.2 51.2 161.6
vertex -30.6 -50.8 166
vertex -29.8 51.5 166.6
endloop
endfacet
facet normal 0.055 0.854 0.517
outer loop
vertex -20.3 59 165.4
vertex -16.5 56.7 168.8
vertex -8 61.6 159.8
endloop
endfacet
facet normal 0.39 -0.554 0.736
outer loop
vertex -6.5 -56.4 163.7
vertex -11.4 -55.2 167.2
vertex -12.9 -60.9 163.7
endloop
endfacet
facet normal -0.473 -0.705 0.529
outer loop
vertex -20.7 -55 169.5
vertex -35.3 -51.2 161.5
vertex -24.2 -57.3 163.3
endloop
endfacet
facet normal -0.283 -0.836 0.47
outer loop
vertex -12.9 -60.9 163.7
vertex -20.7 -55 169.5
vertex -24.2 -57.3 163.3
endloop
endfacet
facet normal -0.483 -0.669 0.564
outer loop
vertex -35.3 -51.2 161.5
vertex -20.7 -55 169.5
vertex -30.6 -50.8 166
endloop
endfacet
facet normal 0.581 -0.002 0.814
outer loop
vertex -6.5 -56.4 163.7
vertex -7.5 56.7 164.7
vertex -11.4 -55.2 167.2
endloop
endfacet
facet normal 0.3 0.69 0.659
outer loop
vertex -16.5 56.7 168.8
vertex -7.5 56.7 164.7
vertex -8 61.6 159.8
endloop
endfacet
facet normal 0.189 -0.55 0.814
outer loop
vertex -11.4 -55.2 167.2
vertex -20.7 -55 169.5
vertex -12.9 -60.9 163.7
endloop
endfacet
facet normal -0.334 -0.003 0.942
outer loop
vertex -29.8 51.5 166.6
vertex -30.6 -50.8 166
vertex -20.7 -55 169.5
endloop
endfacet
facet normal 0.415 0.006 0.91
outer loop
vertex -7.5 56.7 164.7
vertex -16.5 56.7 168.8
vertex -11.4 -55.2 167.2
endloop
endfacet
facet normal -0.374 0.589 0.717
outer loop
vertex -29.8 51.5 166.6
vertex -23 52.9 169
vertex -20.3 59 165.4
endloop
endfacet
facet normal -0.317 0.582 0.749
outer loop
vertex -23 52.9 169
vertex -16.5 56.7 168.8
vertex -20.3 59 165.4
endloop
endfacet
facet normal 0.24 -0.003 0.971
outer loop
vertex -11.4 -55.2 167.2
vertex -16.5 56.7 168.8
vertex -20.7 -55 169.5
endloop
endfacet
facet normal -0.332 -0.003 0.943
outer loop
vertex -23 52.9 169
vertex -29.8 51.5 166.6
vertex -20.7 -55 169.5
endloop
endfacet
facet normal 0.028 0.005 1
outer loop
vertex -16.5 56.7 168.8
vertex -23 52.9 169
vertex -20.7 -55 169.5
endloop
endfacet
facet normal 0.01 -0.022 -1
outer loop
vertex -8.2 -20.9 78.9
vertex -33.2 -18.9 78.6
vertex -26.6 2.5 78.2
endloop
endfacet
facet normal 0.016 -0.017 -1
outer loop
vertex -8.6 1.9 78.5
vertex -8.2 -20.9 78.9
vertex -26.6 2.5 78.2
endloop
endfacet
facet normal -0.158 0.03 -0.987
outer loop
vertex -26.6 2.5 78.2
vertex -33.2 -18.9 78.6
vertex -33.5 18.5 79.8
endloop
endfacet
facet normal -0.041 0.082 -0.996
outer loop
vertex -26.5 22 79.8
vertex -26.6 2.5 78.2
vertex -33.5 18.5 79.8
endloop
endfacet
facet normal -0.078 -0.989 -0.128
outer loop
vertex -35 -21 95.9
vertex -33.2 -18.9 78.6
vertex -8.2 -20.9 78.9
endloop
endfacet
facet normal -0.995 -0.005 -0.104
outer loop
vertex -35 -21 95.9
vertex -33.5 18.5 79.8
vertex -33.2 -18.9 78.6
endloop
endfacet
facet normal 0.996 0.016 -0.086
outer loop
vertex -8.2 -20.9 78.9
vertex -8.6 1.9 78.5
vertex -6.8 1 99.1
endloop
endfacet
facet normal -0.446 0.892 -0.078
outer loop
vertex -35.2 19.5 100.9
vertex -26.5 22 79.8
vertex -33.5 18.5 79.8
endloop
endfacet
facet normal 0.033 0.999 -0.008
outer loop
vertex -26.6 2.5 78.2
vertex -19.9 2.4 94.1
vertex -8.6 1.9 78.5
endloop
endfacet
facet normal -0.997 0.005 -0.081
outer loop
vertex -35 -21 95.9
vertex -35.2 19.5 100.9
vertex -33.5 18.5 79.8
endloop
endfacet
facet normal -0.563 0.815 -0.136
outer loop
vertex -36.5 21.2 116.5
vertex -26.5 22 79.8
vertex -35.2 19.5 100.9
endloop
endfacet
facet normal 0.931 0.025 -0.364
outer loop
vertex -26.6 2.5 78.2
vertex -26.5 22 79.8
vertex -12.3 21.9 116.1
endloop
endfacet
facet normal 0 -1 -0.007
outer loop
vertex -35 -21 95.9
vertex -8.2 -20.9 78.9
vertex -6.4 -21.1 109.4
endloop
endfacet
facet normal 0.998 -0.009 -0.059
outer loop
vertex -6.4 -21.1 109.4
vertex -8.2 -20.9 78.9
vertex -6.8 1 99.1
endloop
endfacet
facet normal 0.001 -1 -0.01
outer loop
vertex -35 -21 95.9
vertex -6.4 -21.1 109.4
vertex -36.5 -21.2 115.3
endloop
endfacet
facet normal 0.919 0.078 -0.387
outer loop
vertex -19.9 2.4 94.1
vertex -26.6 2.5 78.2
vertex -12.3 21.9 116.1
endloop
endfacet
facet normal -0.029 0.999 0.014
outer loop
vertex -26.5 22 79.8
vertex -36.5 21.2 116.5
vertex -12.3 21.9 116.1
endloop
endfacet
facet normal 0.093 0.995 0.035
outer loop
vertex -8.6 1.9 78.5
vertex -19.9 2.4 94.1
vertex -6.8 1 99.1
endloop
endfacet
facet normal 0.129 0.99 -0.06
outer loop
vertex -19.9 2.4 94.1
vertex -6.9 2.4 122.1
vertex -6.8 1 99.1
endloop
endfacet
facet normal -0.997 0.002 -0.077
outer loop
vertex -35 -21 95.9
vertex -36.5 -21.2 115.3
vertex -36.5 21.2 116.5
endloop
endfacet
facet normal -0.996 0.005 -0.084
outer loop
vertex -35 -21 95.9
vertex -36.5 21.2 116.5
vertex -35.2 19.5 100.9
endloop
endfacet
facet normal 0.9 0.121 -0.418
outer loop
vertex -19.9 2.4 94.1
vertex -12.3 21.9 116.1
vertex -6.9 2.4 122.1
endloop
endfacet
facet normal -0.056 -0.952 -0.3
outer loop
vertex -6.4 -21.1 109.4
vertex -5.5 -25.4 122.9
vertex -36.5 -21.2 115.3
endloop
endfacet
facet normal 0.997 -0.015 -0.071
outer loop
vertex -6.4 -21.1 109.4
vertex -6.8 1 99.1
vertex -5.5 -25.4 122.9
endloop
endfacet
facet normal 0.999 0.05 0.001
outer loop
vertex -5.5 -25.4 122.9
vertex -6.8 1 99.1
vertex -6.9 2.4 122.1
endloop
endfacet
facet normal 0.007 -0.862 -0.507
outer loop
vertex -35.5 -29.6 129.6
vertex -36.5 -21.2 115.3
vertex -5.5 -25.4 122.9
endloop
endfacet
facet normal 0.594 0.583 -0.554
outer loop
vertex -6.2 30.8 132
vertex 3.1 20 130.6
vertex -12.3 21.9 116.1
endloop
endfacet
facet normal -0.033 0.854 -0.519
outer loop
vertex -12.3 21.9 116.1
vertex -36.5 21.2 116.5
vertex -36.3 30.5 131.8
endloop
endfacet
facet normal -0.005 0.873 -0.487
outer loop
vertex -6.2 30.8 132
vertex -12.3 21.9 116.1
vertex -36.3 30.5 131.8
endloop
endfacet
facet normal 0.683 -0.035 -0.73
outer loop
vertex -6.9 2.4 122.1
vertex -12.3 21.9 116.1
vertex 3.1 20 130.6
endloop
endfacet
facet normal 0.005 -0.858 -0.514
outer loop
vertex -5.5 -25.4 122.9
vertex -5.8 -30.2 130.9
vertex -35.5 -29.6 129.6
endloop
endfacet
facet normal 0.637 0.01 -0.77
outer loop
vertex 3.1 20 130.6
vertex -5.5 -25.4 122.9
vertex -6.9 2.4 122.1
endloop
endfacet
facet normal -1 0 -0.01
outer loop
vertex -36.5 -21.2 115.3
vertex -36.9 27.7 156.7
vertex -36.5 21.2 116.5
endloop
endfacet
facet normal -1 0 -0.01
outer loop
vertex -36.9 -27.5 157
vertex -36.9 27.7 156.7
vertex -36.5 -21.2 115.3
endloop
endfacet
facet normal 0.674 -0.002 -0.739
outer loop
vertex -5.5 -25.4 122.9
vertex 3.1 20 130.6
vertex 16.5 -7 142.9
endloop
endfacet
facet normal -0.983 -0.179 -0.037
outer loop
vertex -35.5 -29.6 129.6
vertex -36.9 -27.5 157
vertex -36.5 -21.2 115.3
endloop
endfacet
facet normal 0.732 -0.596 -0.33
outer loop
vertex -5.5 -25.4 122.9
vertex 9.3 -22.3 150.1
vertex -5.8 -30.2 130.9
endloop
endfacet
facet normal -0.02 -1 -0.012
outer loop
vertex -5.8 -30.2 130.9
vertex -33.6 -30.1 167.8
vertex -35.5 -29.6 129.6
endloop
endfacet
facet normal 0.769 -0.53 -0.358
outer loop
vertex 16.5 -7 142.9
vertex 9.3 -22.3 150.1
vertex -5.5 -25.4 122.9
endloop
endfacet
facet normal -0.999 0.052 -0.018
outer loop
vertex -36.5 21.2 116.5
vertex -36.9 27.7 156.7
vertex -36.3 30.5 131.8
endloop
endfacet
facet normal 0.719 0.651 -0.244
outer loop
vertex 5.3 26.4 154.2
vertex 3.1 20 130.6
vertex -6.2 30.8 132
endloop
endfacet
facet normal 0.846 0.193 -0.498
outer loop
vertex 3.1 20 130.6
vertex 13.3 15.8 146.3
vertex 16.5 -7 142.9
endloop
endfacet
facet normal 0.673 0.695 -0.251
outer loop
vertex 3.1 20 130.6
vertex 5.3 26.4 154.2
vertex 13.3 15.8 146.3
endloop
endfacet
facet normal 0.527 -0.236 -0.816
outer loop
vertex 19.3 -19.1 148.2
vertex 16.5 -7 142.9
vertex 22.1 3.1 143.6
endloop
endfacet
facet normal -0.113 0.131 -0.985
outer loop
vertex 22.1 3.1 143.6
vertex 16.5 -7 142.9
vertex 13.3 15.8 146.3
endloop
endfacet
facet normal -0.042 -0.409 -0.912
outer loop
vertex 9.3 -22.3 150.1
vertex 16.5 -7 142.9
vertex 19.3 -19.1 148.2
endloop
endfacet
facet normal 0.251 0.364 -0.897
outer loop
vertex 22.1 3.1 143.6
vertex 13.3 15.8 146.3
vertex 18 20.2 149.4
endloop
endfacet
facet normal -0.665 -0.747 0.023
outer loop
vertex -33.6 -30.1 167.8
vertex -36.9 -27.5 157
vertex -35.5 -29.6 129.6
endloop
endfacet
facet normal 0.569 -0.235 -0.788
outer loop
vertex 19.3 -19.1 148.2
vertex 22.1 3.1 143.6
vertex 33 1.3 152
endloop
endfacet
facet normal -0.01 1 -0.002
outer loop
vertex -36.3 30.5 131.8
vertex -33.6 30.6 167.9
vertex -6.2 30.8 132
endloop
endfacet
facet normal 0.573 0.383 -0.725
outer loop
vertex 26.9 20.7 156.7
vertex 22.1 3.1 143.6
vertex 18 20.2 149.4
endloop
endfacet
facet normal 0.587 -0.251 -0.77
outer loop
vertex 33 1.3 152
vertex 29.5 -16.4 155.1
vertex 19.3 -19.1 148.2
endloop
endfacet
facet normal 0.606 0.362 -0.708
outer loop
vertex 33 1.3 152
vertex 22.1 3.1 143.6
vertex 26.9 20.7 156.7
endloop
endfacet
facet normal -0.018 0.589 -0.808
outer loop
vertex 13.3 15.8 146.3
vertex 5.3 26.4 154.2
vertex 18 20.2 149.4
endloop
endfacet
facet normal 0.518 -0.854 -0.056
outer loop
vertex -5.8 -30.2 130.9
vertex 9.3 -22.3 150.1
vertex -2.4 -30.5 166.8
endloop
endfacet
facet normal -0.027 -0.167 -0.986
outer loop
vertex 29.5 -16.4 155.1
vertex 33 1.3 152
vertex 46.3 0.9 151.7
endloop
endfacet
facet normal -0.016 1 -0.007
outer loop
vertex -6.2 30.8 132
vertex -33.6 30.6 167.9
vertex -0.9 31.1 163.6
endloop
endfacet
facet normal 0.475 -0.787 -0.394
outer loop
vertex 19.3 -19.1 148.2
vertex 29.5 -16.4 155.1
vertex 12.6 -30.7 163.3
endloop
endfacet
facet normal 0.039 -0.229 -0.973
outer loop
vertex 43.4 -20 156.5
vertex 29.5 -16.4 155.1
vertex 46.3 0.9 151.7
endloop
endfacet
facet normal -0.015 0.231 -0.973
outer loop
vertex 46.3 0.9 151.7
vertex 33 1.3 152
vertex 26.9 20.7 156.7
endloop
endfacet
facet normal 0.508 0.856 -0.093
outer loop
vertex -6.2 30.8 132
vertex -0.9 31.1 163.6
vertex 5.3 26.4 154.2
endloop
endfacet
facet normal 0.432 -0.258 -0.864
outer loop
vertex 46.3 0.9 151.7
vertex 52.8 -4.3 156.5
vertex 43.4 -20 156.5
endloop
endfacet
facet normal 0.698 0.255 -0.669
outer loop
vertex 45.4 23.6 159.4
vertex 52.8 -4.3 156.5
vertex 46.3 0.9 151.7
endloop
endfacet
facet normal 0.087 0.323 -0.942
outer loop
vertex 46.3 0.9 151.7
vertex 26.9 20.7 156.7
vertex 45.4 23.6 159.4
endloop
endfacet
facet normal -0.032 -0.468 -0.883
outer loop
vertex 29.5 -16.4 155.1
vertex 43.4 -20 156.5
vertex 12.6 -30.7 163.3
endloop
endfacet
facet normal 0.155 -0.815 -0.558
outer loop
vertex 19.3 -19.1 148.2
vertex 12.6 -30.7 163.3
vertex 9.3 -22.3 150.1
endloop
endfacet
facet normal 0.277 0.875 -0.397
outer loop
vertex 26.9 20.7 156.7
vertex 18 20.2 149.4
vertex 5.3 26.4 154.2
endloop
endfacet
facet normal -0.13 -0.851 -0.509
outer loop
vertex 12.6 -30.7 163.3
vertex -2.4 -30.5 166.8
vertex 9.3 -22.3 150.1
endloop
endfacet
facet normal 0.275 0.92 -0.279
outer loop
vertex 26.9 20.7 156.7
vertex 5.3 26.4 154.2
vertex -0.9 31.1 163.6
endloop
endfacet
facet normal 0.024 -0.585 -0.811
outer loop
vertex 12.6 -30.7 163.3
vertex 43.4 -20 156.5
vertex 36.3 -31.1 164.3
endloop
endfacet
facet normal -0.758 0.65 0.055
outer loop
vertex -36.9 27.7 156.7
vertex -33.6 30.6 167.9
vertex -36.3 30.5 131.8
endloop
endfacet
facet normal 0.735 -0.44 -0.515
outer loop
vertex 52.8 -4.3 156.5
vertex 45.7 -26.8 165.6
vertex 43.4 -20 156.5
endloop
endfacet
facet normal -0.956 0.002 0.293
outer loop
vertex -36.9 -27.5 157
vertex -33.6 -30.1 167.8
vertex -36.9 27.7 156.7
endloop
endfacet
facet normal 0.967 0.255 0.011
outer loop
vertex 45.4 23.6 159.4
vertex 43.8 29.3 168
vertex 52.8 -4.3 156.5
endloop
endfacet
facet normal 0.024 0.593 -0.805
outer loop
vertex 26.9 20.7 156.7
vertex 36 30.9 164.5
vertex 45.4 23.6 159.4
endloop
endfacet
facet normal 0.023 0.594 -0.804
outer loop
vertex 26.9 20.7 156.7
vertex -0.9 31.1 163.6
vertex 36 30.9 164.5
endloop
endfacet
facet normal -0.013 -1 -0.007
outer loop
vertex -5.8 -30.2 130.9
vertex -2.4 -30.5 166.8
vertex -33.6 -30.1 167.8
endloop
endfacet
facet normal 0.397 -0.684 -0.612
outer loop
vertex 36.3 -31.1 164.3
vertex 43.4 -20 156.5
vertex 45.7 -26.8 165.6
endloop
endfacet
facet normal 0.788 0 0.616
outer loop
vertex 45.7 -26.8 165.6
vertex 52.8 -4.3 156.5
vertex 43.8 29.3 168
endloop
endfacet
facet normal -0.959 0 0.283
outer loop
vertex -33.6 -30.1 167.8
vertex -33.6 30.6 167.9
vertex -36.9 27.7 156.7
endloop
endfacet
facet normal -0.86 -0.007 -0.51
outer loop
vertex 45.7 -26.8 165.6
vertex 43.8 29.3 168
vertex 45.4 1.6 165.7
endloop
endfacet
facet normal 0.386 0.808 -0.445
outer loop
vertex 45.4 23.6 159.4
vertex 36 30.9 164.5
vertex 31.3 37.5 172.4
endloop
endfacet
facet normal 0.365 0.806 -0.466
outer loop
vertex 43.8 29.3 168
vertex 45.4 23.6 159.4
vertex 31.3 37.5 172.4
endloop
endfacet
facet normal -0.011 -1 0.01
outer loop
vertex 4.6 -30.4 183.6
vertex -2.4 -30.5 166.8
vertex 12.6 -30.7 163.3
endloop
endfacet
facet normal 0.429 -0.833 -0.35
outer loop
vertex 36.3 -31.1 164.3
vertex 45.7 -26.8 165.6
vertex 35.1 -37.9 179
endloop
endfacet
facet normal 0.778 0.006 0.628
outer loop
vertex 45.7 -26.8 165.6
vertex 45.4 1.6 165.7
vertex 35.6 -24.9 178.1
endloop
endfacet
facet normal 0.782 -0.007 0.623
outer loop
vertex 45.4 1.6 165.7
vertex 43.8 29.3 168
vertex 36.9 24 176.6
endloop
endfacet
facet normal 0.035 0.926 0.377
outer loop
vertex -33.6 30.6 167.9
vertex -8.3 27.6 172.9
vertex -0.9 31.1 163.6
endloop
endfacet
facet normal -0.017 -1 0.008
outer loop
vertex 36.3 -31.1 164.3
vertex 4.6 -30.4 183.6
vertex 12.6 -30.7 163.3
endloop
endfacet
facet normal 0.921 -0.111 0.373
outer loop
vertex 37.1 -20.4 179.7
vertex 45.4 1.6 165.7
vertex 43.5 7 172
endloop
endfacet
facet normal 0.497 0.85 -0.173
outer loop
vertex 43.8 29.3 168
vertex 31.3 37.5 172.4
vertex 31.9 39.3 183
endloop
endfacet
facet normal -0.787 0.018 -0.617
outer loop
vertex 20.8 -40.2 183.8
vertex 22.1 -31.3 182.4
vertex 36.3 -31.1 164.3
endloop
endfacet
facet normal 0.01 -0.787 0.617
outer loop
vertex -33.6 -30.1 167.8
vertex -2.4 -30.5 166.8
vertex -14.1 -18.8 181.9
endloop
endfacet
facet normal 0.943 -0.329 0.042
outer loop
vertex 35.6 -24.9 178.1
vertex 45.4 1.6 165.7
vertex 37.1 -20.4 179.7
endloop
endfacet
facet normal -0.869 -0.001 0.495
outer loop
vertex -33.6 -30.1 167.8
vertex -26.6 -18.1 180.1
vertex -33.6 30.6 167.9
endloop
endfacet
facet normal 0.928 0.371 -0.038
outer loop
vertex 45.4 1.6 165.7
vertex 36.9 24 176.6
vertex 43.5 7 172
endloop
endfacet
facet normal 0.005 -0.908 -0.419
outer loop
vertex 36.3 -31.1 164.3
vertex 35.1 -37.9 179
vertex 20.8 -40.2 183.8
endloop
endfacet
facet normal 0.779 0.013 0.627
outer loop
vertex 35.1 -37.9 179
vertex 45.7 -26.8 165.6
vertex 35.6 -24.9 178.1
endloop
endfacet
facet normal -0.037 -0.999 -0.025
outer loop
vertex 36.3 -31.1 164.3
vertex 5.3 -30.9 202.4
vertex 4.6 -30.4 183.6
endloop
endfacet
facet normal -0.143 -0.667 0.732
outer loop
vertex -14.1 -18.8 181.9
vertex -26.6 -18.1 180.1
vertex -33.6 -30.1 167.8
endloop
endfacet
facet normal 0.782 -0.005 0.624
outer loop
vertex 43.8 29.3 168
vertex 31.9 39.3 183
vertex 36.9 24 176.6
endloop
endfacet
facet normal 0.005 1 0.02
outer loop
vertex -0.9 31.1 163.6
vertex 6.2 30.7 181.5
vertex 36 30.9 164.5
endloop
endfacet
facet normal -0.455 -0.812 -0.366
outer loop
vertex 36.3 -31.1 164.3
vertex 22.1 -31.3 182.4
vertex 5.3 -30.9 202.4
endloop
endfacet
facet normal -0.468 -0.861 0.2
outer loop
vertex -12.5 -20.3 187.1
vertex -2.4 -30.5 166.8
vertex 4.6 -30.4 183.6
endloop
endfacet
facet normal -0.701 -0.713 0.01
outer loop
vertex -2.4 -30.5 166.8
vertex -12.5 -20.3 187.1
vertex -14.1 -18.8 181.9
endloop
endfacet
facet normal -0.826 0.022 0.563
outer loop
vertex -33.6 30.6 167.9
vertex -26.6 -18.1 180.1
vertex -23.3 10.8 183.8
endloop
endfacet
facet normal 0.857 0.204 0.474
outer loop
vertex 31.8 22.9 186.3
vertex 43.5 7 172
vertex 36.9 24 176.6
endloop
endfacet
facet normal -0.677 0.315 -0.666
outer loop
vertex 36 30.9 164.5
vertex 18.9 39.6 186
vertex 31.3 37.5 172.4
endloop
endfacet
facet normal 0.773 -0.002 0.635
outer loop
vertex 37.1 -20.4 179.7
vertex 43.5 7 172
vertex 31.8 22.9 186.3
endloop
endfacet
facet normal -0.074 0.645 0.761
outer loop
vertex -33.6 30.6 167.9
vertex -16.8 9.4 187.5
vertex -8.3 27.6 172.9
endloop
endfacet
facet normal -0.282 0.95 0.133
outer loop
vertex -0.9 31.1 163.6
vertex -8.3 27.6 172.9
vertex 6.2 30.7 181.5
endloop
endfacet
facet normal -0.04 0.997 -0.059
outer loop
vertex 36 30.9 164.5
vertex 6.2 30.7 181.5
vertex 18 31.5 187
endloop
endfacet
facet normal -0.361 0.462 0.81
outer loop
vertex -33.6 30.6 167.9
vertex -23.3 10.8 183.8
vertex -16.8 9.4 187.5
endloop
endfacet
facet normal -0.781 0.01 -0.625
outer loop
vertex 18 31.5 187
vertex 18.9 39.6 186
vertex 36 30.9 164.5
endloop
endfacet
facet normal -0.016 0.986 -0.167
outer loop
vertex 31.3 37.5 172.4
vertex 18.9 39.6 186
vertex 31.9 39.3 183
endloop
endfacet
facet normal 0.208 -0.965 0.158
outer loop
vertex 20.8 -40.2 183.8
vertex 35.1 -37.9 179
vertex 19.4 -38.1 198.5
endloop
endfacet
facet normal -0.919 0.39 -0.049
outer loop
vertex -12.7 19.1 187.8
vertex -8.3 27.6 172.9
vertex -16.8 9.4 187.5
endloop
endfacet
facet normal -0.265 0.869 0.418
outer loop
vertex -8.3 27.6 172.9
vertex -12.7 19.1 187.8
vertex -1.2 16.7 200.1
endloop
endfacet
facet normal -0.151 -0.206 0.967
outer loop
vertex -16.8 9.4 187.5
vertex -26.6 -18.1 180.1
vertex -14.1 -18.8 181.9
endloop
endfacet
facet normal -0.425 0.796 0.43
outer loop
vertex -8.3 27.6 172.9
vertex -1.2 16.7 200.1
vertex 6.2 30.7 181.5
endloop
endfacet
facet normal -0.069 0.998 0.002
outer loop
vertex 6.2 30.7 181.5
vertex 5.4 30.6 203.3
vertex 18 31.5 187
endloop
endfacet
facet normal -0.503 -0.053 0.863
outer loop
vertex -26.6 -18.1 180.1
vertex -16.8 9.4 187.5
vertex -23.3 10.8 183.8
endloop
endfacet
facet normal 0.069 0.977 0.203
outer loop
vertex 18.9 39.6 186
vertex 17.3 36.6 201
vertex 31.9 39.3 183
endloop
endfacet
facet normal 0.684 -0.436 0.585
outer loop
vertex 37.1 -20.4 179.7
vertex 19.5 -18.6 201.6
vertex 35.6 -24.9 178.1
endloop
endfacet
facet normal -0.943 -0.254 0.217
outer loop
vertex -12.5 -20.3 187.1
vertex -16.9 1.2 193.2
vertex -14.1 -18.8 181.9
endloop
endfacet
facet normal -0.99 -0.071 -0.12
outer loop
vertex -16.9 1.2 193.2
vertex -16.8 9.4 187.5
vertex -14.1 -18.8 181.9
endloop
endfacet
facet normal -0.821 0.333 0.464
outer loop
vertex -16.9 1.2 193.2
vertex -12.7 19.1 187.8
vertex -16.8 9.4 187.5
endloop
endfacet
facet normal 0.779 0 0.626
outer loop
vertex 19.5 -18.6 201.6
vertex 37.1 -20.4 179.7
vertex 31.8 22.9 186.3
endloop
endfacet
facet normal 0.807 0.017 0.59
outer loop
vertex 17.6 17 203.2
vertex 36.9 24 176.6
vertex 31.9 39.3 183
endloop
endfacet
facet normal -0.791 0.012 -0.611
outer loop
vertex 18.9 39.6 186
vertex 18 31.5 187
vertex 5.4 30.6 203.3
endloop
endfacet
facet normal 0.667 -0.465 0.582
outer loop
vertex 35.6 -24.9 178.1
vertex 19.5 -18.6 201.6
vertex 18.3 -22.7 199.7
endloop
endfacet
facet normal -0.585 0.781 -0.219
outer loop
vertex 17.6 17 203.2
vertex 31.8 22.9 186.3
vertex 36.9 24 176.6
endloop
endfacet
facet normal 0.779 0.013 0.627
outer loop
vertex 35.1 -37.9 179
vertex 35.6 -24.9 178.1
vertex 19.4 -38.1 198.5
endloop
endfacet
facet normal 0.781 0.007 0.625
outer loop
vertex 35.6 -24.9 178.1
vertex 18.3 -22.7 199.7
vertex 19.4 -38.1 198.5
endloop
endfacet
facet normal -0.28 -0.701 0.656
outer loop
vertex -12.5 -20.3 187.1
vertex 4.6 -30.4 183.6
vertex -2.5 -9.4 203
endloop
endfacet
facet normal 0.768 0.083 0.635
outer loop
vertex 17.6 17 203.2
vertex 31.9 39.3 183
vertex 17.3 36.6 201
endloop
endfacet
facet normal -0.766 0.011 -0.643
outer loop
vertex 22.1 -31.3 182.4
vertex 20.8 -40.2 183.8
vertex 5.3 -30.9 202.4
endloop
endfacet
facet normal -0.9 0.435 -0.031
outer loop
vertex 6.2 30.7 181.5
vertex -1.2 16.7 200.1
vertex 5.4 30.6 203.3
endloop
endfacet
facet normal -0.684 -0.325 0.653
outer loop
vertex -12.5 -20.3 187.1
vertex -2.5 -9.4 203
vertex -16.9 1.2 193.2
endloop
endfacet
facet normal 0.764 0.012 0.646
outer loop
vertex 31.8 22.9 186.3
vertex 17.6 17 203.2
vertex 19.5 -18.6 201.6
endloop
endfacet
facet normal -0.434 -0.897 0.087
outer loop
vertex 20.8 -40.2 183.8
vertex 19.4 -38.1 198.5
vertex 5.3 -30.9 202.4
endloop
endfacet
facet normal -0.647 0.355 0.674
outer loop
vertex -16.9 1.2 193.2
vertex -1.2 16.7 200.1
vertex -12.7 19.1 187.8
endloop
endfacet
facet normal -0.425 0.895 0.134
outer loop
vertex 18.9 39.6 186
vertex 5.4 30.6 203.3
vertex 17.3 36.6 201
endloop
endfacet
facet normal -0.497 0.12 0.86
outer loop
vertex -16.9 1.2 193.2
vertex -2.5 -9.4 203
vertex -1.2 16.7 200.1
endloop
endfacet
facet normal -0.94 -0.342 0.026
outer loop
vertex 4.6 -30.4 183.6
vertex 5.3 -30.9 202.4
vertex -2.5 -9.4 203
endloop
endfacet
facet normal 0.021 -0.426 0.905
outer loop
vertex 18.3 -22.7 199.7
vertex 19.5 -18.6 201.6
vertex 10.1 -1 210.1
endloop
endfacet
facet normal -0.903 0.384 0.194
outer loop
vertex -4 2.7 214.8
vertex 5.4 30.6 203.3
vertex -1.2 16.7 200.1
endloop
endfacet
facet normal 0.795 0.009 0.607
outer loop
vertex 19.4 -38.1 198.5
vertex 18.3 -22.7 199.7
vertex 10.1 -1 210.1
endloop
endfacet
facet normal -0.913 -0.338 0.23
outer loop
vertex -2.5 -9.4 203
vertex 5.3 -30.9 202.4
vertex -4 2.7 214.8
endloop
endfacet
facet normal 0.529 0.103 0.843
outer loop
vertex 10.1 -1 210.1
vertex 17.6 17 203.2
vertex 17.3 36.6 201
endloop
endfacet
facet normal -0.186 -0.724 0.664
outer loop
vertex 5.5 -18.3 216.2
vertex 5.3 -30.9 202.4
vertex 19.4 -38.1 198.5
endloop
endfacet
facet normal 0.674 0.003 0.739
outer loop
vertex 19.5 -18.6 201.6
vertex 17.6 17 203.2
vertex 10.1 -1 210.1
endloop
endfacet
facet normal 0.79 0.006 0.613
outer loop
vertex 19.4 -38.1 198.5
vertex 10.1 -1 210.1
vertex 5.5 -18.3 216.2
endloop
endfacet
facet normal -0.987 0.032 -0.158
outer loop
vertex -2.5 -9.4 203
vertex -4 2.7 214.8
vertex -1.2 16.7 200.1
endloop
endfacet
facet normal 0.798 0 0.603
outer loop
vertex 4.8 14.2 217.1
vertex 5.5 -18.3 216.2
vertex 10.1 -1 210.1
endloop
endfacet
facet normal 0.793 -0.004 0.61
outer loop
vertex 4.8 14.2 217.1
vertex 10.1 -1 210.1
vertex 17.3 36.6 201
endloop
endfacet
facet normal -0.176 0.638 0.75
outer loop
vertex 5.4 30.6 203.3
vertex 4.8 14.2 217.1
vertex 17.3 36.6 201
endloop
endfacet
facet normal -0.863 -0.367 0.348
outer loop
vertex 5.3 -30.9 202.4
vertex 5.5 -18.3 216.2
vertex -4 2.7 214.8
endloop
endfacet
facet normal -0.729 0.456 0.51
outer loop
vertex -4 2.7 214.8
vertex 4.8 14.2 217.1
vertex 5.4 30.6 203.3
endloop
endfacet
facet normal -0.214 -0.032 0.976
outer loop
vertex 5.5 -18.3 216.2
vertex 4.8 14.2 217.1
vertex -4 2.7 214.8
endloop
endfacet
facet normal -0.399 -0.001 -0.917
outer loop
vertex 79.3 45.9 125.5
vertex 79.3 -44.8 125.6
vertex 76.1 -51.5 127
endloop
endfacet
facet normal -0.516 0.004 -0.857
outer loop
vertex 76.1 -51.5 127
vertex 75.2 53 128
vertex 79.3 45.9 125.5
endloop
endfacet
facet normal 0.617 -0.001 -0.787
outer loop
vertex 79.3 -44.8 125.6
vertex 79.3 45.9 125.5
vertex 88.1 -44.7 132.5
endloop
endfacet
facet normal 0.625 0 -0.781
outer loop
vertex 88.1 -44.7 132.5
vertex 79.3 45.9 125.5
vertex 86.3 44.2 131.1
endloop
endfacet
facet normal 0.563 -0.418 -0.713
outer loop
vertex 76.1 -51.5 127
vertex 79.3 -44.8 125.6
vertex 88.1 -44.7 132.5
endloop
endfacet
facet normal -0.822 -0.002 -0.569
outer loop
vertex 76.1 -51.5 127
vertex 73.2 -55.4 131.2
vertex 75.2 53 128
endloop
endfacet
facet normal -0.82 -0.002 -0.572
outer loop
vertex 73.2 -55.4 131.2
vertex 72.4 56.3 132
vertex 75.2 53 128
endloop
endfacet
facet normal -0.235 -0.665 -0.709
outer loop
vertex 73.5 -58.7 134.2
vertex 70.4 -57.5 134.1
vertex 73.2 -55.4 131.2
endloop
endfacet
facet normal 0.632 0.001 -0.775
outer loop
vertex 92.8 44.9 136.4
vertex 88.1 -44.7 132.5
vertex 86.3 44.2 131.1
endloop
endfacet
facet normal 0.629 0.034 -0.776
outer loop
vertex 86.3 44.2 131.1
vertex 79.3 45.9 125.5
vertex 92.8 44.9 136.4
endloop
endfacet
facet normal 0.37 -0.794 -0.482
outer loop
vertex 73.2 -55.4 131.2
vertex 76.1 -51.5 127
vertex 97.2 -52.3 144.5
endloop
endfacet
facet normal -0.719 0 -0.695
outer loop
vertex 70.4 -57.5 134.1
vertex 72.4 56.3 132
vertex 73.2 -55.4 131.2
endloop
endfacet
facet normal 0.594 0.397 -0.699
outer loop
vertex 96.9 51.8 143.8
vertex 92.8 44.9 136.4
vertex 79.3 45.9 125.5
endloop
endfacet
facet normal 0.517 0.534 -0.669
outer loop
vertex 96.9 51.8 143.8
vertex 79.3 45.9 125.5
vertex 75.2 53 128
endloop
endfacet
facet normal -0.338 -0.896 -0.288
outer loop
vertex 70.4 -57.5 134.1
vertex 73.5 -58.7 134.2
vertex 66 -58.8 143.3
endloop
endfacet
facet normal 0.352 -0.824 -0.444
outer loop
vertex 73.2 -55.4 131.2
vertex 97.2 -52.3 144.5
vertex 93.3 -55.1 146.6
endloop
endfacet
facet normal 0.563 -0.416 -0.714
outer loop
vertex 76.1 -51.5 127
vertex 88.1 -44.7 132.5
vertex 99.7 -45.3 142
endloop
endfacet
facet normal 0.628 -0.097 -0.772
outer loop
vertex 88.1 -44.7 132.5
vertex 96.3 -42.6 138.9
vertex 99.7 -45.3 142
endloop
endfacet
facet normal 0.615 0.002 -0.789
outer loop
vertex 92.8 44.9 136.4
vertex 96.3 -42.6 138.9
vertex 88.1 -44.7 132.5
endloop
endfacet
facet normal -0.779 0.002 -0.628
outer loop
vertex 66.6 57.7 139.2
vertex 72.4 56.3 132
vertex 70.4 -57.5 134.1
endloop
endfacet
facet normal -0.577 0.577 -0.577
outer loop
vertex 72.4 56.3 132
vertex 66.6 57.7 139.2
vertex 72.7 59 134.4
endloop
endfacet
facet normal -0.493 -0.797 -0.349
outer loop
vertex 70.4 -57.5 134.1
vertex 66 -58.8 143.3
vertex 64.9 -57.2 141.2
endloop
endfacet
facet normal -0.791 0.001 -0.612
outer loop
vertex 64.9 -57.2 141.2
vertex 66.6 57.7 139.2
vertex 70.4 -57.5 134.1
endloop
endfacet
facet normal 0.56 -0.449 -0.696
outer loop
vertex 76.1 -51.5 127
vertex 99.7 -45.3 142
vertex 97.2 -52.3 144.5
endloop
endfacet
facet normal 0.623 0.003 -0.782
outer loop
vertex 99.7 44.8 141.9
vertex 96.3 -42.6 138.9
vertex 92.8 44.9 136.4
endloop
endfacet
facet normal 0.569 0.42 -0.707
outer loop
vertex 99.7 44.8 141.9
vertex 92.8 44.9 136.4
vertex 96.9 51.8 143.8
endloop
endfacet
facet normal 0.499 -0.558 -0.663
outer loop
vertex 73.5 -58.7 134.2
vertex 73.2 -55.4 131.2
vertex 96.3 -58.3 151
endloop
endfacet
facet normal 0.546 -0.456 -0.703
outer loop
vertex 93.3 -55.1 146.6
vertex 96.3 -58.3 151
vertex 73.2 -55.4 131.2
endloop
endfacet
facet normal 0.673 -0.001 -0.739
outer loop
vertex 99.7 44.8 141.9
vertex 99.7 -45.3 142
vertex 96.3 -42.6 138.9
endloop
endfacet
facet normal 0.259 0.001 -0.966
outer loop
vertex 105.3 -46.6 143.5
vertex 99.7 -45.3 142
vertex 105 46 143.5
endloop
endfacet
facet normal 0.289 -0.001 -0.957
outer loop
vertex 99.7 -45.3 142
vertex 99.7 44.8 141.9
vertex 105 46 143.5
endloop
endfacet
facet normal -0.781 0.001 -0.625
outer loop
vertex 64.9 -57.2 141.2
vertex 62.2 57.8 144.7
vertex 66.6 57.7 139.2
endloop
endfacet
facet normal 0.203 0.331 -0.921
outer loop
vertex 105 46 143.5
vertex 99.7 44.8 141.9
vertex 96.9 51.8 143.8
endloop
endfacet
facet normal 0.36 0.828 -0.431
outer loop
vertex 96.9 51.8 143.8
vertex 75.2 53 128
vertex 72.4 56.3 132
endloop
endfacet
facet normal -0.48 0.782 -0.398
outer loop
vertex 66.6 57.7 139.2
vertex 62.2 57.8 144.7
vertex 72.7 59 134.4
endloop
endfacet
facet normal 0.252 -0.503 -0.826
outer loop
vertex 97.2 -52.3 144.5
vertex 105.3 -46.6 143.5
vertex 101.8 -54.1 147
endloop
endfacet
facet normal 0.156 -0.381 -0.911
outer loop
vertex 105.3 -46.6 143.5
vertex 97.2 -52.3 144.5
vertex 99.7 -45.3 142
endloop
endfacet
facet normal 0.304 0.467 -0.83
outer loop
vertex 96.9 51.8 143.8
vertex 101 55 147.1
vertex 105 46 143.5
endloop
endfacet
facet normal -0.784 0 -0.621
outer loop
vertex 62.2 57.8 144.7
vertex 64.9 -57.2 141.2
vertex 59.2 -57.1 148.4
endloop
endfacet
facet normal 0.601 0.002 -0.799
outer loop
vertex 105.3 -46.6 143.5
vertex 105 46 143.5
vertex 110.2 41.3 147.4
endloop
endfacet
facet normal 0.533 0.528 -0.661
outer loop
vertex 93.6 58.8 151.1
vertex 72.4 56.3 132
vertex 72.7 59 134.4
endloop
endfacet
facet normal -0.473 -0.802 -0.364
outer loop
vertex 59.2 -57.1 148.4
vertex 64.9 -57.2 141.2
vertex 66 -58.8 143.3
endloop
endfacet
facet normal 0.628 -0.001 -0.778
outer loop
vertex 113.1 -44.4 149.8
vertex 105.3 -46.6 143.5
vertex 110.2 41.3 147.4
endloop
endfacet
facet normal 0.395 0.746 -0.536
outer loop
vertex 93.6 58.8 151.1
vertex 96.9 51.8 143.8
vertex 72.4 56.3 132
endloop
endfacet
facet normal -0.498 -0.764 -0.41
outer loop
vertex 59.2 -57.1 148.4
vertex 66 -58.8 143.3
vertex 53.5 -58.8 158.5
endloop
endfacet
facet normal 0.176 -0.735 -0.655
outer loop
vertex 93.3 -55.1 146.6
vertex 97.2 -52.3 144.5
vertex 96.3 -58.3 151
endloop
endfacet
facet normal 0.076 -0.738 -0.671
outer loop
vertex 96.3 -58.3 151
vertex 97.2 -52.3 144.5
vertex 101.8 -54.1 147
endloop
endfacet
facet normal -0.779 0 -0.628
outer loop
vertex 59.2 -57.1 148.4
vertex 56.8 58 151.4
vertex 62.2 57.8 144.7
endloop
endfacet
facet normal 0.619 0.033 -0.785
outer loop
vertex 110.2 41.3 147.4
vertex 105 46 143.5
vertex 119.3 44.3 154.7
endloop
endfacet
facet normal -0.005 0.721 -0.693
outer loop
vertex 96.9 51.8 143.8
vertex 93.6 58.8 151.1
vertex 101 55 147.1
endloop
endfacet
facet normal -0.175 0.97 -0.17
outer loop
vertex 62.2 57.8 144.7
vertex 56.8 58 151.4
vertex 46.9 59 167.3
endloop
endfacet
facet normal -0.419 0.846 -0.329
outer loop
vertex 62.2 57.8 144.7
vertex 46.9 59 167.3
vertex 72.7 59 134.4
endloop
endfacet
facet normal 0.626 -0.001 -0.78
outer loop
vertex 119.3 44.3 154.7
vertex 113.1 -44.4 149.8
vertex 110.2 41.3 147.4
endloop
endfacet
facet normal -0.477 -0.782 -0.401
outer loop
vertex 53.4 -57.2 155.5
vertex 59.2 -57.1 148.4
vertex 53.5 -58.8 158.5
endloop
endfacet
facet normal 0.622 0.035 -0.782
outer loop
vertex 118.8 -45.1 154.3
vertex 105.3 -46.6 143.5
vertex 113.1 -44.4 149.8
endloop
endfacet
facet normal -0.774 0 -0.633
outer loop
vertex 53.4 -57.2 155.5
vertex 56.8 58 151.4
vertex 59.2 -57.1 148.4
endloop
endfacet
facet normal 0.62 0 -0.785
outer loop
vertex 119.3 44.3 154.7
vertex 118.8 -45.1 154.3
vertex 113.1 -44.4 149.8
endloop
endfacet
facet normal 0.022 1 0.017
outer loop
vertex 72.7 59 134.4
vertex 46.9 59 167.3
vertex 75 58.8 143.1
endloop
endfacet
facet normal 0.083 -0.995 0.058
outer loop
vertex 66 -58.8 143.3
vertex 73.5 -58.7 134.2
vertex 16.8 -58.7 216
endloop
endfacet
facet normal -0.776 0 -0.631
outer loop
vertex 53.4 -57.2 155.5
vertex 51.6 57.6 157.8
vertex 56.8 58 151.4
endloop
endfacet
facet normal 0.53 0.507 -0.68
outer loop
vertex 105 46 143.5
vertex 101 55 147.1
vertex 129 53.5 167.8
endloop
endfacet
facet normal -0.011 1 0.026
outer loop
vertex 72.7 59 134.4
vertex 75 58.8 143.1
vertex 93.6 58.8 151.1
endloop
endfacet
facet normal 0.621 0 -0.784
outer loop
vertex 126 -43 160
vertex 118.8 -45.1 154.3
vertex 119.3 44.3 154.7
endloop
endfacet
facet normal 0.009 -1 0.008
outer loop
vertex 66 -58.8 143.3
vertex 16.8 -58.7 216
vertex 53.5 -58.8 158.5
endloop
endfacet
facet normal 0.177 -0.96 -0.218
outer loop
vertex 96.3 -58.3 151
vertex 148.8 -58.7 195.5
vertex 73.5 -58.7 134.2
endloop
endfacet
facet normal 0.63 0.001 -0.777
outer loop
vertex 126 -43 160
vertex 119.3 44.3 154.7
vertex 128.8 45.5 162.4
endloop
endfacet
facet normal -0.512 0.776 -0.368
outer loop
vertex 51.6 57.6 157.8
vertex 46.9 59 167.3
vertex 56.8 58 151.4
endloop
endfacet
facet normal -0.49 -0.776 -0.397
outer loop
vertex 53.5 -58.8 158.5
vertex 47.4 -57.3 163.1
vertex 53.4 -57.2 155.5
endloop
endfacet
facet normal 0.513 -0.548 -0.661
outer loop
vertex 105.3 -46.6 143.5
vertex 136.3 -51.2 171.4
vertex 101.8 -54.1 147
endloop
endfacet
facet normal 0.618 -0.283 -0.733
outer loop
vertex 118.8 -45.1 154.3
vertex 136.3 -51.2 171.4
vertex 105.3 -46.6 143.5
endloop
endfacet
facet normal -0.785 0 -0.62
outer loop
vertex 47.4 -57.3 163.1
vertex 51.6 57.6 157.8
vertex 53.4 -57.2 155.5
endloop
endfacet
facet normal 0.621 0.087 -0.779
outer loop
vertex 119.3 44.3 154.7
vertex 105 46 143.5
vertex 128.8 45.5 162.4
endloop
endfacet
facet normal -0.786 0 -0.619
outer loop
vertex 51.6 57.6 157.8
vertex 47.4 -57.3 163.1
vertex 45.3 57.6 165.8
endloop
endfacet
facet normal 0.56 0.454 -0.693
outer loop
vertex 129 53.5 167.8
vertex 128.8 45.5 162.4
vertex 105 46 143.5
endloop
endfacet
facet normal -0.424 0.842 -0.334
outer loop
vertex 51.6 57.6 157.8
vertex 45.3 57.6 165.8
vertex 46.9 59 167.3
endloop
endfacet
facet normal 0.625 -0.023 -0.781
outer loop
vertex 118.8 -45.1 154.3
vertex 126 -43 160
vertex 135.1 -43.6 167.3
endloop
endfacet
facet normal 0.626 0.001 -0.78
outer loop
vertex 135.1 -43.6 167.3
vertex 126 -43 160
vertex 128.8 45.5 162.4
endloop
endfacet
facet normal -0.54 -0.681 -0.494
outer loop
vertex 47.4 -57.3 163.1
vertex 53.5 -58.8 158.5
vertex 43 -57.8 168.6
endloop
endfacet
facet normal 0.333 -0.841 -0.426
outer loop
vertex 96.3 -58.3 151
vertex 101.8 -54.1 147
vertex 150.6 -56 188.9
endloop
endfacet
facet normal 0.455 -0.691 -0.562
outer loop
vertex 101.8 -54.1 147
vertex 136.3 -51.2 171.4
vertex 150.6 -56 188.9
endloop
endfacet
facet normal 0.621 0.001 -0.784
outer loop
vertex 136.5 44.4 168.5
vertex 135.1 -43.6 167.3
vertex 128.8 45.5 162.4
endloop
endfacet
facet normal 0.612 -0.299 -0.733
outer loop
vertex 118.8 -45.1 154.3
vertex 135.1 -43.6 167.3
vertex 136.3 -51.2 171.4
endloop
endfacet
facet normal -0.781 0 -0.625
outer loop
vertex 47.4 -57.3 163.1
vertex 43 -57.8 168.6
vertex 45.3 57.6 165.8
endloop
endfacet
facet normal 0.599 -0.305 -0.74
outer loop
vertex 135.1 -43.6 167.3
vertex 143.9 -43.3 174.3
vertex 136.3 -51.2 171.4
endloop
endfacet
facet normal 0.623 0.001 -0.783
outer loop
vertex 143.9 -43.3 174.3
vertex 135.1 -43.6 167.3
vertex 136.5 44.4 168.5
endloop
endfacet
facet normal -0.785 0.001 -0.619
outer loop
vertex 43 -57.8 168.6
vertex 39.7 52.2 172.9
vertex 45.3 57.6 165.8
endloop
endfacet
facet normal 0.596 0.439 -0.673
outer loop
vertex 128.8 45.5 162.4
vertex 129 53.5 167.8
vertex 136.5 44.4 168.5
endloop
endfacet
facet normal -0.371 -0.88 -0.298
outer loop
vertex 43 -57.8 168.6
vertex 53.5 -58.8 158.5
vertex 36.2 -58.8 180
endloop
endfacet
facet normal -0.547 -0.74 -0.391
outer loop
vertex 36.2 -58.8 180
vertex 35.6 -57.3 178
vertex 43 -57.8 168.6
endloop
endfacet
facet normal -0.786 0.001 -0.619
outer loop
vertex 35.6 -57.3 178
vertex 39.7 52.2 172.9
vertex 43 -57.8 168.6
endloop
endfacet
facet normal 0.63 0.002 -0.777
outer loop
vertex 136.5 44.4 168.5
vertex 145.5 44.4 175.8
vertex 143.9 -43.3 174.3
endloop
endfacet
facet normal -0.779 -0.017 -0.627
outer loop
vertex 45.3 57.6 165.8
vertex 39.7 52.2 172.9
vertex 36.6 57.6 176.6
endloop
endfacet
facet normal 0.271 0.897 -0.35
outer loop
vertex 101 55 147.1
vertex 93.6 58.8 151.1
vertex 148.7 58.8 193.8
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 93.6 58.8 151.1
vertex 75 58.8 143.1
vertex 148.7 58.8 193.8
endloop
endfacet
facet normal -0.767 -0.001 -0.641
outer loop
vertex 36.6 57.6 176.6
vertex 39.7 52.2 172.9
vertex 35.6 -57.3 178
endloop
endfacet
facet normal -0.42 0.842 -0.338
outer loop
vertex 45.3 57.6 165.8
vertex 36.6 57.6 176.6
vertex 46.9 59 167.3
endloop
endfacet
facet normal 0.01 -1 0.008
outer loop
vertex 53.5 -58.8 158.5
vertex 16.8 -58.7 216
vertex 36.2 -58.8 180
endloop
endfacet
facet normal 0.582 -0.381 -0.718
outer loop
vertex 145.5 44.4 175.8
vertex 136.5 44.4 168.5
vertex 152.5 45.3 181
endloop
endfacet
facet normal 0.551 0.398 -0.734
outer loop
vertex 129 53.5 167.8
vertex 152.5 45.3 181
vertex 136.5 44.4 168.5
endloop
endfacet
facet normal 0.626 0.002 -0.78
outer loop
vertex 151.5 -43.3 180.4
vertex 143.9 -43.3 174.3
vertex 145.5 44.4 175.8
endloop
endfacet
facet normal 0.446 -0.701 -0.557
outer loop
vertex 150.6 -56 188.9
vertex 136.3 -51.2 171.4
vertex 156.6 -52.1 188.8
endloop
endfacet
facet normal 0.552 0.453 -0.7
outer loop
vertex 129 53.5 167.8
vertex 153.7 52.8 186.8
vertex 152.5 45.3 181
endloop
endfacet
facet normal 0.597 -0.301 -0.744
outer loop
vertex 136.3 -51.2 171.4
vertex 143.9 -43.3 174.3
vertex 151.5 -43.3 180.4
endloop
endfacet
facet normal 0.596 -0.001 -0.803
outer loop
vertex 152.5 45.3 181
vertex 151.5 -43.3 180.4
vertex 145.5 44.4 175.8
endloop
endfacet
facet normal -0.786 -0.001 -0.618
outer loop
vertex 30.7 57.7 184.1
vertex 36.6 57.6 176.6
vertex 35.6 -57.3 178
endloop
endfacet
facet normal 0.376 0.81 -0.45
outer loop
vertex 148.7 58.8 193.8
vertex 129 53.5 167.8
vertex 101 55 147.1
endloop
endfacet
facet normal -0.427 0.835 -0.347
outer loop
vertex 36.6 57.6 176.6
vertex 30.7 57.7 184.1
vertex 46.9 59 167.3
endloop
endfacet
facet normal 0.578 -0.425 -0.697
outer loop
vertex 158.4 -46.7 187
vertex 156.6 -52.1 188.8
vertex 136.3 -51.2 171.4
endloop
endfacet
facet normal 0.591 -0.273 -0.759
outer loop
vertex 151.5 -43.3 180.4
vertex 158.4 -46.7 187
vertex 136.3 -51.2 171.4
endloop
endfacet
facet normal 0.364 0.82 -0.443
outer loop
vertex 153.7 52.8 186.8
vertex 129 53.5 167.8
vertex 148.7 58.8 193.8
endloop
endfacet
facet normal -0.409 0.851 -0.329
outer loop
vertex 30.7 57.7 184.1
vertex 25 58.9 194.3
vertex 46.9 59 167.3
endloop
endfacet
facet normal -0.506 -0.756 -0.415
outer loop
vertex 36.2 -58.8 180
vertex 29.2 -57.3 185.8
vertex 35.6 -57.3 178
endloop
endfacet
facet normal -0.773 0.001 -0.634
outer loop
vertex 35.6 -57.3 178
vertex 29.2 -57.3 185.8
vertex 30.7 57.7 184.1
endloop
endfacet
facet normal 0.69 -0.003 -0.723
outer loop
vertex 151.5 -43.3 180.4
vertex 152.5 45.3 181
vertex 158.4 -46.7 187
endloop
endfacet
facet normal 0.719 0.001 -0.695
outer loop
vertex 158.4 -46.7 187
vertex 152.5 45.3 181
vertex 158.4 45.9 187.1
endloop
endfacet
facet normal 0.637 0.405 -0.656
outer loop
vertex 152.5 45.3 181
vertex 153.7 52.8 186.8
vertex 158.4 45.9 187.1
endloop
endfacet
facet normal 0.034 0.999 0.031
outer loop
vertex 46.9 59 167.3
vertex 25 58.9 194.3
vertex 75 58.8 143.1
endloop
endfacet
facet normal -0.604 -0.535 -0.59
outer loop
vertex 29.2 -57.3 185.8
vertex 36.2 -58.8 180
vertex 24.3 -58.5 191.9
endloop
endfacet
facet normal -0.788 0.001 -0.616
outer loop
vertex 29.2 -57.3 185.8
vertex 26 52.3 190.1
vertex 30.7 57.7 184.1
endloop
endfacet
facet normal -0.78 0.002 -0.626
outer loop
vertex 24.3 -58.5 191.9
vertex 26 52.3 190.1
vertex 29.2 -57.3 185.8
endloop
endfacet
facet normal 0.923 0 -0.385
outer loop
vertex 158.4 -46.7 187
vertex 158.4 45.9 187.1
vertex 160.4 44.5 191.9
endloop
endfacet
facet normal 0.253 -0.918 -0.306
outer loop
vertex 96.3 -58.3 151
vertex 150.6 -56 188.9
vertex 148.8 -58.7 195.5
endloop
endfacet
facet normal 0.927 0 -0.374
outer loop
vertex 160.5 -44.2 192.2
vertex 158.4 -46.7 187
vertex 160.4 44.5 191.9
endloop
endfacet
facet normal 0.756 0.497 -0.425
outer loop
vertex 158.4 45.9 187.1
vertex 153.7 52.8 186.8
vertex 158.8 51.2 194
endloop
endfacet
facet normal -0.78 -0.016 -0.625
outer loop
vertex 30.7 57.7 184.1
vertex 26 52.3 190.1
vertex 21.4 57.7 195.7
endloop
endfacet
facet normal 0.586 0.773 -0.244
outer loop
vertex 158.8 51.2 194
vertex 153.7 52.8 186.8
vertex 148.7 58.8 193.8
endloop
endfacet
facet normal 0.533 -0.824 -0.192
outer loop
vertex 156.6 -52.1 188.8
vertex 148.8 -58.7 195.5
vertex 150.6 -56 188.9
endloop
endfacet
facet normal 0.91 -0.367 -0.191
outer loop
vertex 156.6 -52.1 188.8
vertex 158.4 -46.7 187
vertex 160.5 -44.2 192.2
endloop
endfacet
facet normal -0.411 0.85 -0.33
outer loop
vertex 30.7 57.7 184.1
vertex 21.4 57.7 195.7
vertex 25 58.9 194.3
endloop
endfacet
facet normal -0.049 -0.999 -0.023
outer loop
vertex 36.2 -58.8 180
vertex 16.8 -58.7 216
vertex 24.3 -58.5 191.9
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 73.5 -58.7 134.2
vertex 148.8 -58.7 195.5
vertex 91.1 -58.7 267.3
endloop
endfacet
facet normal -0.772 0.002 -0.636
outer loop
vertex 24.3 -58.5 191.9
vertex 21.4 57.7 195.7
vertex 26 52.3 190.1
endloop
endfacet
facet normal 0.599 0.793 -0.115
outer loop
vertex 158.8 51.2 194
vertex 148.7 58.8 193.8
vertex 154.7 55.2 200.2
endloop
endfacet
facet normal 0.568 -0.811 -0.138
outer loop
vertex 155.2 -55 200.1
vertex 148.8 -58.7 195.5
vertex 156.6 -52.1 188.8
endloop
endfacet
facet normal 0.907 -0.413 -0.081
outer loop
vertex 160.5 -44.2 192.2
vertex 160.6 -45.8 201.5
vertex 156.6 -52.1 188.8
endloop
endfacet
facet normal -0.779 0.001 -0.628
outer loop
vertex 18.9 -57.4 198.6
vertex 21.4 57.7 195.7
vertex 24.3 -58.5 191.9
endloop
endfacet
facet normal 0.907 0.307 -0.288
outer loop
vertex 158.4 45.9 187.1
vertex 158.8 51.2 194
vertex 160.4 44.5 191.9
endloop
endfacet
facet normal 0.01 1 0.008
outer loop
vertex 75 58.8 143.1
vertex 25 58.9 194.3
vertex 3.8 58.8 234
endloop
endfacet
facet normal 0.544 -0.835 -0.086
outer loop
vertex 155.2 -55 200.1
vertex 150.5 -57.9 198.5
vertex 148.8 -58.7 195.5
endloop
endfacet
facet normal 1 0.001 -0.011
outer loop
vertex 160.6 -45.8 201.5
vertex 160.5 -44.2 192.2
vertex 160.4 44.5 191.9
endloop
endfacet
facet normal 0.486 0.873 0.035
outer loop
vertex 154.7 55.2 200.2
vertex 148.7 58.8 193.8
vertex 149.4 58.2 199
endloop
endfacet
facet normal 0.864 -0.504 -0.022
outer loop
vertex 160.6 -45.8 201.5
vertex 155.2 -55 200.1
vertex 156.6 -52.1 188.8
endloop
endfacet
facet normal 1 0 -0.024
outer loop
vertex 160.6 -45.8 201.5
vertex 160.4 44.5 191.9
vertex 160.6 43.9 200.1
endloop
endfacet
facet normal -0.664 -0.608 -0.435
outer loop
vertex 24.3 -58.5 191.9
vertex 13.1 -58.8 209.4
vertex 18.9 -57.4 198.6
endloop
endfacet
facet normal 0.972 0.234 -0.007
outer loop
vertex 160.6 43.9 200.1
vertex 160.4 44.5 191.9
vertex 158.8 51.2 194
endloop
endfacet
facet normal -0.79 0.002 -0.613
outer loop
vertex 18.9 -57.4 198.6
vertex 11.3 57.4 208.7
vertex 21.4 57.7 195.7
endloop
endfacet
facet normal 0.946 0.311 0.092
outer loop
vertex 158.8 51.2 194
vertex 159.3 46.7 204
vertex 160.6 43.9 200.1
endloop
endfacet
facet normal 0.822 0.534 0.199
outer loop
vertex 154.7 55.2 200.2
vertex 159.3 46.7 204
vertex 158.8 51.2 194
endloop
endfacet
facet normal 0.764 -0.509 0.398
outer loop
vertex 160.6 -45.8 201.5
vertex 154.9 -49.9 207.2
vertex 155.2 -55 200.1
endloop
endfacet
facet normal -0.801 0 -0.598
outer loop
vertex 18.9 -57.4 198.6
vertex 12.7 -57.3 206.9
vertex 11.3 57.4 208.7
endloop
endfacet
facet normal 0.95 0.005 0.313
outer loop
vertex 160.6 -45.8 201.5
vertex 160.6 43.9 200.1
vertex 159.3 46.7 204
endloop
endfacet
facet normal 0.027 -1 0
outer loop
vertex 24.3 -58.5 191.9
vertex 16.8 -58.7 216
vertex 13.1 -58.8 209.4
endloop
endfacet
facet normal 0.41 0.853 0.322
outer loop
vertex 143.3 55.1 215
vertex 154.7 55.2 200.2
vertex 149.4 58.2 199
endloop
endfacet
facet normal -0.403 0.867 -0.293
outer loop
vertex 21.4 57.7 195.7
vertex 11.3 57.4 208.7
vertex 25 58.9 194.3
endloop
endfacet
facet normal -0.717 0.227 -0.659
outer loop
vertex 25 58.9 194.3
vertex 11.3 57.4 208.7
vertex 6.6 58.8 214.3
endloop
endfacet
facet normal -0.518 -0.768 -0.378
outer loop
vertex 18.9 -57.4 198.6
vertex 13.1 -58.8 209.4
vertex 12.7 -57.3 206.9
endloop
endfacet
facet normal 0.191 -0.97 0.151
outer loop
vertex 148.8 -58.7 195.5
vertex 150.5 -57.9 198.5
vertex 127.9 -58.7 222
endloop
endfacet
facet normal 0.766 -0.23 0.601
outer loop
vertex 154.9 -49.9 207.2
vertex 160.6 -45.8 201.5
vertex 155.6 -42.6 209.1
endloop
endfacet
facet normal 0.835 -0.003 0.551
outer loop
vertex 160.6 -45.8 201.5
vertex 159.3 46.7 204
vertex 155.6 -42.6 209.1
endloop
endfacet
facet normal 0.809 0 0.587
outer loop
vertex 155.6 -42.6 209.1
vertex 159.3 46.7 204
vertex 154.8 44.9 210.2
endloop
endfacet
facet normal 0.647 0.574 0.502
outer loop
vertex 159.3 46.7 204
vertex 154.7 55.2 200.2
vertex 143.3 55.1 215
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 75 58.8 143.1
vertex 3.8 58.8 234
vertex 6.2 58.8 233.3
endloop
endfacet
facet normal -0.006 1 -0.001
outer loop
vertex 25 58.9 194.3
vertex 6.6 58.8 214.3
vertex 3.8 58.8 234
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 148.8 -58.7 195.5
vertex 127.9 -58.7 222
vertex 91.1 -58.7 267.3
endloop
endfacet
facet normal 0.786 -0.225 0.576
outer loop
vertex 150.1 -44.4 215.9
vertex 154.9 -49.9 207.2
vertex 155.6 -42.6 209.1
endloop
endfacet
facet normal 0.715 0.331 0.615
outer loop
vertex 154.8 44.9 210.2
vertex 159.3 46.7 204
vertex 146.6 50.9 216.5
endloop
endfacet
facet normal 0.632 0.648 0.424
outer loop
vertex 159.3 46.7 204
vertex 143.3 55.1 215
vertex 146.6 50.9 216.5
endloop
endfacet
facet normal -0.482 -0.783 -0.393
outer loop
vertex 13.1 -58.8 209.4
vertex 7 -57.3 213.9
vertex 12.7 -57.3 206.9
endloop
endfacet
facet normal 0.719 0.355 0.598
outer loop
vertex 154.8 44.9 210.2
vertex 146.6 50.9 216.5
vertex 144.9 44.4 222.4
endloop
endfacet
facet normal -0.775 0 -0.631
outer loop
vertex 12.7 -57.3 206.9
vertex 7 -57.3 213.9
vertex 11.3 57.4 208.7
endloop
endfacet
facet normal 0.778 -0.001 0.629
outer loop
vertex 155.6 -42.6 209.1
vertex 154.8 44.9 210.2
vertex 150.1 -44.4 215.9
endloop
endfacet
facet normal -0.766 0 -0.643
outer loop
vertex 6.6 58.8 214.3
vertex 11.3 57.4 208.7
vertex 7 -57.3 213.9
endloop
endfacet
facet normal 0.003 -1 0.014
outer loop
vertex 13.1 -58.8 209.4
vertex 16.8 -58.7 216
vertex -3.6 -58.6 227.2
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 73.5 -58.7 134.2
vertex 91.1 -58.7 267.3
vertex 16.8 -58.7 216
endloop
endfacet
facet normal 0.413 -0.85 0.327
outer loop
vertex 150.5 -57.9 198.5
vertex 155.2 -55 200.1
vertex 111 -58 248.1
endloop
endfacet
facet normal -0.528 -0.699 -0.482
outer loop
vertex 7 -57.3 213.9
vertex 13.1 -58.8 209.4
vertex 1.4 -57.9 220.9
endloop
endfacet
facet normal 0.188 -0.971 0.148
outer loop
vertex 127.9 -58.7 222
vertex 150.5 -57.9 198.5
vertex 111 -58 248.1
endloop
endfacet
facet normal -0.781 -0.001 -0.625
outer loop
vertex 7 -57.3 213.9
vertex 1.4 -57.9 220.9
vertex 6.6 58.8 214.3
endloop
endfacet
facet normal -0.798 0.001 -0.603
outer loop
vertex 1.4 -57.9 220.9
vertex 3.5 57.7 218.4
vertex 6.6 58.8 214.3
endloop
endfacet
facet normal 0.777 -0.001 0.63
outer loop
vertex 150.1 -44.4 215.9
vertex 154.8 44.9 210.2
vertex 144.9 44.4 222.4
endloop
endfacet
facet normal 0.761 -0.269 0.59
outer loop
vertex 150.1 -44.4 215.9
vertex 138.2 -45.4 230.8
vertex 154.9 -49.9 207.2
endloop
endfacet
facet normal 0.131 0.987 0.096
outer loop
vertex 117.6 58.8 236.3
vertex 149.4 58.2 199
vertex 148.7 58.8 193.8
endloop
endfacet
facet normal 0.773 0.303 0.557
outer loop
vertex 139.3 46.2 229.2
vertex 144.9 44.4 222.4
vertex 146.6 50.9 216.5
endloop
endfacet
facet normal 0.777 0.067 0.625
outer loop
vertex 144.9 -43.8 222.3
vertex 138.2 -45.4 230.8
vertex 150.1 -44.4 215.9
endloop
endfacet
facet normal 0.776 -0.001 0.631
outer loop
vertex 150.1 -44.4 215.9
vertex 144.9 44.4 222.4
vertex 144.9 -43.8 222.3
endloop
endfacet
facet normal -0.788 0.001 -0.616
outer loop
vertex 1.4 -57.9 220.9
vertex -0.8 58.1 223.9
vertex 3.5 57.7 218.4
endloop
endfacet
facet normal -0.555 -0.655 -0.513
outer loop
vertex 1.4 -57.9 220.9
vertex 13.1 -58.8 209.4
vertex -3.6 -58.6 227.2
endloop
endfacet
facet normal -0.789 -0.059 -0.612
outer loop
vertex 3.5 57.7 218.4
vertex -0.8 58.1 223.9
vertex 6.6 58.8 214.3
endloop
endfacet
facet normal 0.702 0.497 0.509
outer loop
vertex 139.3 46.2 229.2
vertex 143.3 55.1 215
vertex 130.7 52.3 235.1
endloop
endfacet
facet normal 0.551 0.629 0.549
outer loop
vertex 146.6 50.9 216.5
vertex 143.3 55.1 215
vertex 139.3 46.2 229.2
endloop
endfacet
facet normal -0.783 0.001 -0.622
outer loop
vertex -0.8 58.1 223.9
vertex 1.4 -57.9 220.9
vertex -3.6 -58.6 227.2
endloop
endfacet
facet normal -0.765 -0.219 -0.606
outer loop
vertex 6.6 58.8 214.3
vertex -0.8 58.1 223.9
vertex -6.6 59 230.9
endloop
endfacet
facet normal 0.428 -0.837 0.341
outer loop
vertex 155.2 -55 200.1
vertex 115.9 -54.6 250.3
vertex 111 -58 248.1
endloop
endfacet
facet normal 0.785 -0.001 0.619
outer loop
vertex 144.9 -43.8 222.3
vertex 144.9 44.4 222.4
vertex 138.2 -45.4 230.8
endloop
endfacet
facet normal 0.386 0.867 0.315
outer loop
vertex 143.3 55.1 215
vertex 149.4 58.2 199
vertex 117.6 58.8 236.3
endloop
endfacet
facet normal 0.607 -0.633 0.48
outer loop
vertex 155.2 -55 200.1
vertex 154.9 -49.9 207.2
vertex 115.9 -54.6 250.3
endloop
endfacet
facet normal 0.73 -0.354 0.584
outer loop
vertex 154.9 -49.9 207.2
vertex 138.2 -45.4 230.8
vertex 125.2 -49.6 244.5
endloop
endfacet
facet normal 0.772 0.002 0.635
outer loop
vertex 138.2 -45.4 230.8
vertex 144.9 44.4 222.4
vertex 139.3 46.2 229.2
endloop
endfacet
facet normal -0.77 0 -0.638
outer loop
vertex -3.6 -58.6 227.2
vertex -6.6 59 230.9
vertex -0.8 58.1 223.9
endloop
endfacet
facet normal 0.632 -0.586 0.508
outer loop
vertex 125.2 -49.6 244.5
vertex 115.9 -54.6 250.3
vertex 154.9 -49.9 207.2
endloop
endfacet
facet normal 0.018 1 0.003
outer loop
vertex 6.6 58.8 214.3
vertex -6.6 59 230.9
vertex 3.8 58.8 234
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 148.7 58.8 193.8
vertex 75 58.8 143.1
vertex 6.2 58.8 233.3
endloop
endfacet
facet normal -0.784 0 -0.62
outer loop
vertex -3.6 -58.6 227.2
vertex -7 -58.8 231.5
vertex -6.6 59 230.9
endloop
endfacet
facet normal -0.973 0.002 -0.232
outer loop
vertex -7.2 57.9 233.4
vertex -6.6 59 230.9
vertex -7 -58.8 231.5
endloop
endfacet
facet normal 0.793 0.001 0.61
outer loop
vertex 139.3 46.2 229.2
vertex 133.3 45 237
vertex 138.2 -45.4 230.8
endloop
endfacet
facet normal -1 -0.002 0.001
outer loop
vertex -7 -57.5 233.6
vertex -7.2 57.9 233.4
vertex -7 -58.8 231.5
endloop
endfacet
facet normal -0.598 0 0.802
outer loop
vertex -7.2 57.9 233.4
vertex -7 -57.5 233.6
vertex -1.5 -57.7 237.7
endloop
endfacet
facet normal -0.607 0 0.794
outer loop
vertex -2.1 57.9 237.3
vertex -7.2 57.9 233.4
vertex -1.5 -57.7 237.7
endloop
endfacet
facet normal 0.695 0.403 0.596
outer loop
vertex 139.3 46.2 229.2
vertex 130.7 52.3 235.1
vertex 133.3 45 237
endloop
endfacet
facet normal -0.257 0.906 0.337
outer loop
vertex -7.2 57.9 233.4
vertex -2.1 57.9 237.3
vertex -6.6 59 230.9
endloop
endfacet
facet normal 0.739 -0.262 0.621
outer loop
vertex 138.2 -45.4 230.8
vertex 129.6 -44.3 241.5
vertex 125.2 -49.6 244.5
endloop
endfacet
facet normal 0.779 -0.001 0.627
outer loop
vertex 138.2 -45.4 230.8
vertex 133.3 45 237
vertex 129.6 -44.3 241.5
endloop
endfacet
facet normal -0.39 -0.783 0.485
outer loop
vertex -1.5 -57.7 237.7
vertex -7 -57.5 233.6
vertex -7 -58.8 231.5
endloop
endfacet
facet normal 0.159 -0.979 0.129
outer loop
vertex 127.9 -58.7 222
vertex 111 -58 248.1
vertex 91.1 -58.7 267.3
endloop
endfacet
facet normal -0.611 0 0.792
outer loop
vertex -1.5 -57.7 237.7
vertex 2.7 57.6 241
vertex -2.1 57.9 237.3
endloop
endfacet
facet normal -0.146 0.953 0.266
outer loop
vertex -2.1 57.9 237.3
vertex 2.7 57.6 241
vertex -6.6 59 230.9
endloop
endfacet
facet normal -0.372 -0.8 0.472
outer loop
vertex 7.8 -57.6 245.2
vertex -1.5 -57.7 237.7
vertex -7 -58.8 231.5
endloop
endfacet
facet normal -0.628 0.001 0.778
outer loop
vertex -1.5 -57.7 237.7
vertex 7.8 -57.6 245.2
vertex 2.7 57.6 241
endloop
endfacet
facet normal 0.782 -0.001 0.624
outer loop
vertex 129.6 -44.3 241.5
vertex 133.3 45 237
vertex 125.4 44 246.9
endloop
endfacet
facet normal 0.773 0.099 0.627
outer loop
vertex 121.4 46.1 251.5
vertex 125.4 44 246.9
vertex 133.3 45 237
endloop
endfacet
facet normal 0.722 0.403 0.562
outer loop
vertex 133.3 45 237
vertex 130.7 52.3 235.1
vertex 121.4 46.1 251.5
endloop
endfacet
facet normal 0.573 0.682 0.454
outer loop
vertex 143.3 55.1 215
vertex 97.8 54.5 273.3
vertex 130.7 52.3 235.1
endloop
endfacet
facet normal -0.463 0.715 0.525
outer loop
vertex 2.7 57.6 241
vertex 10.2 57.9 247.2
vertex -6.6 59 230.9
endloop
endfacet
facet normal 0.031 0.999 -0.038
outer loop
vertex 3.8 58.8 234
vertex -6.6 59 230.9
vertex 36 59 265.1
endloop
endfacet
facet normal -0.549 -0.537 0.641
outer loop
vertex -7 -58.8 231.5
vertex 15.4 -58.1 251.3
vertex 7.8 -57.6 245.2
endloop
endfacet
facet normal -0.637 0 0.771
outer loop
vertex 10.2 57.9 247.2
vertex 2.7 57.6 241
vertex 7.8 -57.6 245.2
endloop
endfacet
facet normal 0.378 0.875 0.304
outer loop
vertex 117.6 58.8 236.3
vertex 97.8 54.5 273.3
vertex 143.3 55.1 215
endloop
endfacet
facet normal 0.78 -0.001 0.626
outer loop
vertex 125.4 44 246.9
vertex 121.9 -45.3 251.1
vertex 129.6 -44.3 241.5
endloop
endfacet
facet normal 0.704 0.434 0.563
outer loop
vertex 121.4 46.1 251.5
vertex 130.7 52.3 235.1
vertex 113.1 52.3 257.1
endloop
endfacet
facet normal 0.601 0.639 0.481
outer loop
vertex 130.7 52.3 235.1
vertex 97.8 54.5 273.3
vertex 113.1 52.3 257.1
endloop
endfacet
facet normal -0.281 0.894 0.35
outer loop
vertex 36 59 265.1
vertex -6.6 59 230.9
vertex 10.2 57.9 247.2
endloop
endfacet
facet normal 0.759 -0.303 0.577
outer loop
vertex 129.6 -44.3 241.5
vertex 121.9 -45.3 251.1
vertex 125.2 -49.6 244.5
endloop
endfacet
facet normal -0.626 0 0.78
outer loop
vertex 15.4 -58.1 251.3
vertex 10.2 57.9 247.2
vertex 7.8 -57.6 245.2
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 117.6 58.8 236.3
vertex 148.7 58.8 193.8
vertex 88.6 58.8 272.7
endloop
endfacet
facet normal 0.755 0.001 0.656
outer loop
vertex 121.9 -45.3 251.1
vertex 125.4 44 246.9
vertex 121.4 46.1 251.5
endloop
endfacet
facet normal -0.626 -0.001 0.78
outer loop
vertex 16.3 57.4 252.1
vertex 10.2 57.9 247.2
vertex 15.4 -58.1 251.3
endloop
endfacet
facet normal -0.624 0.035 0.781
outer loop
vertex 16.3 57.4 252.1
vertex 22.2 57.8 256.8
vertex 10.2 57.9 247.2
endloop
endfacet
facet normal -0.321 0.854 0.41
outer loop
vertex 10.2 57.9 247.2
vertex 22.2 57.8 256.8
vertex 36 59 265.1
endloop
endfacet
facet normal -0.003 -1 0.004
outer loop
vertex 16.8 -58.7 216
vertex 73.9 -58.6 292.5
vertex -3.6 -58.6 227.2
endloop
endfacet
facet normal -0.002 -1 0.003
outer loop
vertex 91.1 -58.7 267.3
vertex 73.9 -58.6 292.5
vertex 16.8 -58.7 216
endloop
endfacet
facet normal -0.28 -0.895 0.348
outer loop
vertex -7 -58.8 231.5
vertex 30.9 -58.2 263.5
vertex 15.4 -58.1 251.3
endloop
endfacet
facet normal -0.618 -0.001 0.786
outer loop
vertex 15.4 -58.1 251.3
vertex 30.9 -58.2 263.5
vertex 20.1 -57.7 255
endloop
endfacet
facet normal -0.619 -0.001 0.786
outer loop
vertex 20.1 -57.7 255
vertex 16.3 57.4 252.1
vertex 15.4 -58.1 251.3
endloop
endfacet
facet normal -0.623 -0.001 0.782
outer loop
vertex 22.2 57.8 256.8
vertex 16.3 57.4 252.1
vertex 20.1 -57.7 255
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 88.6 58.8 272.7
vertex 6.2 58.8 233.3
vertex 3.8 58.8 234
endloop
endfacet
facet normal 0.795 0.002 0.607
outer loop
vertex 113.5 -43.7 262.1
vertex 121.9 -45.3 251.1
vertex 121.4 46.1 251.5
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 6.2 58.8 233.3
vertex 88.6 58.8 272.7
vertex 148.7 58.8 193.8
endloop
endfacet
facet normal 0.386 0.869 0.308
outer loop
vertex 88.6 58.8 272.7
vertex 97.8 54.5 273.3
vertex 117.6 58.8 236.3
endloop
endfacet
facet normal 0.696 0.383 0.607
outer loop
vertex 121.4 46.1 251.5
vertex 113.1 52.3 257.1
vertex 115 44.1 260.1
endloop
endfacet
facet normal -0.606 -0.248 0.756
outer loop
vertex 30.9 -58.2 263.5
vertex 26.5 -57.5 260.2
vertex 20.1 -57.7 255
endloop
endfacet
facet normal 0.711 -0.371 0.597
outer loop
vertex 125.2 -49.6 244.5
vertex 121.9 -45.3 251.1
vertex 113.5 -43.7 262.1
endloop
endfacet
facet normal -0.631 -0.001 0.776
outer loop
vertex 26.5 -57.5 260.2
vertex 22.2 57.8 256.8
vertex 20.1 -57.7 255
endloop
endfacet
facet normal 0.802 0 0.597
outer loop
vertex 113.5 -43.7 262.1
vertex 121.4 46.1 251.5
vertex 115 44.1 260.1
endloop
endfacet
facet normal -0.63 -0.001 0.776
outer loop
vertex 26.5 -57.5 260.2
vertex 30.7 57.7 263.7
vertex 22.2 57.8 256.8
endloop
endfacet
facet normal -0.317 0.859 0.403
outer loop
vertex 22.2 57.8 256.8
vertex 30.7 57.7 263.7
vertex 36 59 265.1
endloop
endfacet
facet normal 0.765 -0.253 0.593
outer loop
vertex 106.6 -45.1 270.4
vertex 125.2 -49.6 244.5
vertex 113.5 -43.7 262.1
endloop
endfacet
facet normal -0.6 -0.002 0.8
outer loop
vertex 30.9 -58.2 263.5
vertex 30.7 57.7 263.7
vertex 26.5 -57.5 260.2
endloop
endfacet
facet normal 0.784 0.001 0.621
outer loop
vertex 115 44.1 260.1
vertex 107.8 43 269.2
vertex 113.5 -43.7 262.1
endloop
endfacet
facet normal 0.63 -0.597 0.496
outer loop
vertex 79.2 -53.3 298.5
vertex 115.9 -54.6 250.3
vertex 125.2 -49.6 244.5
endloop
endfacet
facet normal 0.735 0.377 0.564
outer loop
vertex 113.1 52.3 257.1
vertex 99.6 45.4 279.3
vertex 115 44.1 260.1
endloop
endfacet
facet normal 0.713 -0.393 0.58
outer loop
vertex 106.6 -45.1 270.4
vertex 79.2 -53.3 298.5
vertex 125.2 -49.6 244.5
endloop
endfacet
facet normal -0.317 0.86 0.4
outer loop
vertex 30.7 57.7 263.7
vertex 38.4 57.7 269.8
vertex 36 59 265.1
endloop
endfacet
facet normal 0.024 -0.999 -0.027
outer loop
vertex -3.6 -58.6 227.2
vertex 49.5 -58.7 278.4
vertex -7 -58.8 231.5
endloop
endfacet
facet normal -0.634 -0.002 0.773
outer loop
vertex 30.7 57.7 263.7
vertex 30.9 -58.2 263.5
vertex 37 -57.7 268.5
endloop
endfacet
facet normal -0.158 -0.966 0.205
outer loop
vertex -7 -58.8 231.5
vertex 42.5 -58.1 272.9
vertex 30.9 -58.2 263.5
endloop
endfacet
facet normal -0.626 -0.098 0.774
outer loop
vertex 30.9 -58.2 263.5
vertex 42.5 -58.1 272.9
vertex 37 -57.7 268.5
endloop
endfacet
facet normal 0.769 -0.002 0.639
outer loop
vertex 106.6 -45.1 270.4
vertex 113.5 -43.7 262.1
vertex 107.8 43 269.2
endloop
endfacet
facet normal -0.621 -0.001 0.784
outer loop
vertex 37 -57.7 268.5
vertex 38.4 57.7 269.8
vertex 30.7 57.7 263.7
endloop
endfacet
facet normal -0.595 -0.364 0.717
outer loop
vertex 49.5 -58.7 278.4
vertex 42.5 -58.1 272.9
vertex -7 -58.8 231.5
endloop
endfacet
facet normal 0.663 0.499 0.558
outer loop
vertex 113.1 52.3 257.1
vertex 97.8 54.5 273.3
vertex 99.6 45.4 279.3
endloop
endfacet
facet normal 0.781 0.045 0.623
outer loop
vertex 99.6 45.4 279.3
vertex 107.8 43 269.2
vertex 115 44.1 260.1
endloop
endfacet
facet normal -0.327 0.855 0.403
outer loop
vertex 38.4 57.7 269.8
vertex 43.6 57.8 273.8
vertex 36 59 265.1
endloop
endfacet
facet normal -0.625 -0.001 0.781
outer loop
vertex 42.5 -58.1 272.9
vertex 38.4 57.7 269.8
vertex 37 -57.7 268.5
endloop
endfacet
facet normal -0.61 0 0.793
outer loop
vertex 42.5 -58.1 272.9
vertex 43.6 57.8 273.8
vertex 38.4 57.7 269.8
endloop
endfacet
facet normal 0.426 -0.837 0.345
outer loop
vertex 111 -58 248.1
vertex 115.9 -54.6 250.3
vertex 73.9 -58.6 292.5
endloop
endfacet
facet normal 0.795 -0.003 0.607
outer loop
vertex 107.8 43 269.2
vertex 101.8 -42.9 276.7
vertex 106.6 -45.1 270.4
endloop
endfacet
facet normal -0.337 0.847 0.411
outer loop
vertex 43.6 57.8 273.8
vertex 49.7 57.8 278.8
vertex 36 59 265.1
endloop
endfacet
facet normal 0.013 -1 -0.015
outer loop
vertex 73.9 -58.6 292.5
vertex 49.5 -58.7 278.4
vertex -3.6 -58.6 227.2
endloop
endfacet
facet normal -0.618 0 0.786
outer loop
vertex 43.6 57.8 273.8
vertex 42.5 -58.1 272.9
vertex 49.5 -58.7 278.4
endloop
endfacet
facet normal 0.776 0.001 0.63
outer loop
vertex 101.8 -42.9 276.7
vertex 107.8 43 269.2
vertex 99.6 45.4 279.3
endloop
endfacet
facet normal 0.113 -0.99 0.081
outer loop
vertex 91.1 -58.7 267.3
vertex 111 -58 248.1
vertex 73.9 -58.6 292.5
endloop
endfacet
facet normal -0.634 -0.002 0.773
outer loop
vertex 49.5 -58.7 278.4
vertex 49.7 57.8 278.8
vertex 43.6 57.8 273.8
endloop
endfacet
facet normal 0.701 -0.453 0.551
outer loop
vertex 106.6 -45.1 270.4
vertex 96.3 -45.1 283.5
vertex 79.2 -53.3 298.5
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 88.6 58.8 272.7
vertex 3.8 58.8 234
vertex 71.6 58.8 294.4
endloop
endfacet
facet normal 0.785 -0.055 0.617
outer loop
vertex 101.8 -42.9 276.7
vertex 96.3 -45.1 283.5
vertex 106.6 -45.1 270.4
endloop
endfacet
facet normal -0.334 0.849 0.409
outer loop
vertex 49.7 57.8 278.8
vertex 54.6 57.9 282.6
vertex 36 59 265.1
endloop
endfacet
facet normal 0.432 -0.83 0.352
outer loop
vertex 79.2 -53.3 298.5
vertex 73.9 -58.6 292.5
vertex 115.9 -54.6 250.3
endloop
endfacet
facet normal 0.777 0.001 0.629
outer loop
vertex 99.6 45.4 279.3
vertex 96.3 -45.1 283.5
vertex 101.8 -42.9 276.7
endloop
endfacet
facet normal 0.073 0.994 -0.082
outer loop
vertex 71.6 58.8 294.4
vertex 3.8 58.8 234
vertex 36 59 265.1
endloop
endfacet
facet normal -0.613 -0.002 0.79
outer loop
vertex 54.6 57.9 282.6
vertex 49.7 57.8 278.8
vertex 49.5 -58.7 278.4
endloop
endfacet
facet normal 0.722 0.3 0.624
outer loop
vertex 99.6 45.4 279.3
vertex 90.4 50.5 287.5
vertex 93.1 44 287.5
endloop
endfacet
facet normal 0.717 0.477 0.508
outer loop
vertex 90.4 50.5 287.5
vertex 99.6 45.4 279.3
vertex 97.8 54.5 273.3
endloop
endfacet
facet normal -0.629 0 0.777
outer loop
vertex 49.5 -58.7 278.4
vertex 59.5 -57.6 286.5
vertex 54.6 57.9 282.6
endloop
endfacet
facet normal -0.328 0.854 0.403
outer loop
vertex 54.6 57.9 282.6
vertex 61.1 57.9 287.9
vertex 36 59 265.1
endloop
endfacet
facet normal 0.784 0 0.621
outer loop
vertex 96.3 -45.1 283.5
vertex 99.6 45.4 279.3
vertex 93.1 44 287.5
endloop
endfacet
facet normal -0.623 -0.074 0.779
outer loop
vertex 49.5 -58.7 278.4
vertex 66.7 -58.2 292.2
vertex 59.5 -57.6 286.5
endloop
endfacet
facet normal -0.632 -0.001 0.775
outer loop
vertex 61.1 57.9 287.9
vertex 54.6 57.9 282.6
vertex 59.5 -57.6 286.5
endloop
endfacet
facet normal -0.06 -0.992 0.11
outer loop
vertex 73.9 -58.6 292.5
vertex 66.7 -58.2 292.2
vertex 49.5 -58.7 278.4
endloop
endfacet
facet normal 0.781 0 0.625
outer loop
vertex 96.3 -45.1 283.5
vertex 93.1 44 287.5
vertex 91.5 -43.5 289.5
endloop
endfacet
facet normal 0.761 0.316 0.566
outer loop
vertex 86.3 45.5 295.8
vertex 93.1 44 287.5
vertex 90.4 50.5 287.5
endloop
endfacet
facet normal 0.63 0.597 0.497
outer loop
vertex 90.4 50.5 287.5
vertex 97.8 54.5 273.3
vertex 77.8 53.9 299.4
endloop
endfacet
facet normal 0.387 0.871 0.303
outer loop
vertex 97.8 54.5 273.3
vertex 88.6 58.8 272.7
vertex 71.6 58.8 294.4
endloop
endfacet
facet normal -0.314 0.866 0.388
outer loop
vertex 71.6 58.8 294.4
vertex 36 59 265.1
vertex 61.1 57.9 287.9
endloop
endfacet
facet normal 0.406 0.852 0.331
outer loop
vertex 97.8 54.5 273.3
vertex 71.6 58.8 294.4
vertex 77.8 53.9 299.4
endloop
endfacet
facet normal -0.621 -0.001 0.784
outer loop
vertex 66.7 -58.2 292.2
vertex 61.1 57.9 287.9
vertex 59.5 -57.6 286.5
endloop
endfacet
facet normal 0.774 0 0.634
outer loop
vertex 91.5 -43.5 289.5
vertex 93.1 44 287.5
vertex 86.3 45.5 295.8
endloop
endfacet
facet normal -0.623 -0.001 0.782
outer loop
vertex 66.7 -58.2 292.2
vertex 67.5 57.8 293
vertex 61.1 57.9 287.9
endloop
endfacet
facet normal 0.773 0 0.635
outer loop
vertex 86.9 -44.9 295.1
vertex 91.5 -43.5 289.5
vertex 86.3 45.5 295.8
endloop
endfacet
facet normal -0.356 0.812 0.463
outer loop
vertex 61.1 57.9 287.9
vertex 67.5 57.8 293
vertex 71.6 58.8 294.4
endloop
endfacet
facet normal 0.704 -0.412 0.578
outer loop
vertex 86.9 -44.9 295.1
vertex 79.2 -53.3 298.5
vertex 96.3 -45.1 283.5
endloop
endfacet
facet normal 0.776 -0.032 0.63
outer loop
vertex 91.5 -43.5 289.5
vertex 86.9 -44.9 295.1
vertex 96.3 -45.1 283.5
endloop
endfacet
facet normal 0.678 0.431 0.595
outer loop
vertex 86.3 45.5 295.8
vertex 90.4 50.5 287.5
vertex 77.8 53.9 299.4
endloop
endfacet
facet normal -0.069 -0.844 0.532
outer loop
vertex 73.9 -58.6 292.5
vertex 75.5 -54.7 298.9
vertex 66.7 -58.2 292.2
endloop
endfacet
facet normal -0.606 -0.001 0.796
outer loop
vertex 75.9 51.7 299.3
vertex 66.7 -58.2 292.2
vertex 75.5 -54.7 298.9
endloop
endfacet
facet normal -0.601 -0.001 0.8
outer loop
vertex 66.7 -58.2 292.2
vertex 75.9 51.7 299.3
vertex 67.5 57.8 293
endloop
endfacet
facet normal 0.361 -0.834 0.418
outer loop
vertex 79.2 -53.3 298.5
vertex 75.5 -54.7 298.9
vertex 73.9 -58.6 292.5
endloop
endfacet
facet normal -0.379 0.359 0.853
outer loop
vertex 75.9 51.7 299.3
vertex 71.6 58.8 294.4
vertex 67.5 57.8 293
endloop
endfacet
facet normal -0.423 0.327 0.845
outer loop
vertex 71.6 58.8 294.4
vertex 75.9 51.7 299.3
vertex 77.8 53.9 299.4
endloop
endfacet
facet normal 0.748 0.146 0.647
outer loop
vertex 86.3 45.5 295.8
vertex 80.1 47.6 302.5
vertex 82.5 41.5 301.1
endloop
endfacet
facet normal 0.716 -0.436 0.544
outer loop
vertex 86.9 -44.9 295.1
vertex 81.9 -45 301.6
vertex 79.2 -53.3 298.5
endloop
endfacet
facet normal 0.793 -0.002 0.61
outer loop
vertex 81.9 -45 301.6
vertex 86.9 -44.9 295.1
vertex 82.5 41.5 301.1
endloop
endfacet
facet normal 0.812 0.001 0.583
outer loop
vertex 86.9 -44.9 295.1
vertex 86.3 45.5 295.8
vertex 82.5 41.5 301.1
endloop
endfacet
facet normal 0.707 0.503 0.497
outer loop
vertex 86.3 45.5 295.8
vertex 77.8 53.9 299.4
vertex 80.1 47.6 302.5
endloop
endfacet
facet normal 0.294 -0.553 0.779
outer loop
vertex 79.1 -48 302.3
vertex 75.5 -54.7 298.9
vertex 79.2 -53.3 298.5
endloop
endfacet
facet normal 0.633 -0.443 0.635
outer loop
vertex 81.9 -45 301.6
vertex 79.1 -48 302.3
vertex 79.2 -53.3 298.5
endloop
endfacet
facet normal -0.686 0 0.727
outer loop
vertex 75.9 51.7 299.3
vertex 75.5 -54.7 298.9
vertex 79.1 -48 302.3
endloop
endfacet
facet normal -0.383 0.291 0.876
outer loop
vertex 77.8 53.9 299.4
vertex 75.9 51.7 299.3
vertex 80.1 47.6 302.5
endloop
endfacet
facet normal 0.507 0.001 0.862
outer loop
vertex 80.1 47.6 302.5
vertex 81.9 -45 301.6
vertex 82.5 41.5 301.1
endloop
endfacet
facet normal -0.603 0.005 0.798
outer loop
vertex 75.9 51.7 299.3
vertex 79.1 -48 302.3
vertex 80.1 47.6 302.5
endloop
endfacet
facet normal 0.247 -0.005 0.969
outer loop
vertex 81.9 -45 301.6
vertex 80.1 47.6 302.5
vertex 79.1 -48 302.3
endloop
endfacet
facet normal 0.482 -0.037 -0.875
outer loop
vertex 7 12 244.4
vertex 14 -27.3 249.9
vertex 5.3 -8 244.3
endloop
endfacet
facet normal -0.786 0.07 -0.615
outer loop
vertex 0.2 -5.5 251.1
vertex 7 12 244.4
vertex 5.3 -8 244.3
endloop
endfacet
facet normal -0.364 -0.407 -0.838
outer loop
vertex 10.9 -27 251.1
vertex 5.3 -8 244.3
vertex 14 -27.3 249.9
endloop
endfacet
facet normal -0.798 -0.397 -0.453
outer loop
vertex 0.2 -5.5 251.1
vertex 5.3 -8 244.3
vertex 10.9 -27 251.1
endloop
endfacet
facet normal 0.621 0.001 -0.784
outer loop
vertex 14 -27.3 249.9
vertex 7 12 244.4
vertex 16.2 29.3 251.7
endloop
endfacet
facet normal -0.795 0.079 -0.601
outer loop
vertex 2 12.7 251.1
vertex 7 12 244.4
vertex 0.2 -5.5 251.1
endloop
endfacet
facet normal -0.099 0.431 -0.897
outer loop
vertex 11.2 26.9 251.1
vertex 16.2 29.3 251.7
vertex 7 12 244.4
endloop
endfacet
facet normal -0.693 0.449 -0.564
outer loop
vertex 2 12.7 251.1
vertex 11.2 26.9 251.1
vertex 7 12 244.4
endloop
endfacet
facet normal 0.563 0.004 -0.827
outer loop
vertex 14 -27.3 249.9
vertex 16.2 29.3 251.7
vertex 15.8 5.4 251.3
endloop
endfacet
facet normal -0.192 -0.073 -0.979
outer loop
vertex -43.5 -28.7 251.1
vertex -42.8 -45.2 252.2
vertex -46.7 -39 252.5
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex 10.9 -27 251.1
vertex -43.5 -28.7 251.1
vertex 0.2 -5.5 251.1
endloop
endfacet
facet normal 0.634 -0.002 -0.774
outer loop
vertex 15.8 5.4 251.3
vertex 22.8 -22.8 257.1
vertex 14 -27.3 249.9
endloop
endfacet
facet normal -0.395 -0.002 -0.919
outer loop
vertex -43.8 28.8 251.1
vertex -43.5 -28.7 251.1
vertex -46.7 -39 252.5
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex 2 12.7 251.1
vertex 0.2 -5.5 251.1
vertex -43.5 -28.7 251.1
endloop
endfacet
facet normal -0.536 0.005 -0.844
outer loop
vertex -47.8 38.5 253.7
vertex -43.8 28.8 251.1
vertex -46.7 -39 252.5
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex 11.2 26.9 251.1
vertex -43.5 -28.7 251.1
vertex -43.8 28.8 251.1
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex 2 12.7 251.1
vertex -43.5 -28.7 251.1
vertex 11.2 26.9 251.1
endloop
endfacet
facet normal 0.008 0.227 -0.974
outer loop
vertex 16.2 29.3 251.7
vertex 11.2 26.9 251.1
vertex -43.8 28.8 251.1
endloop
endfacet
facet normal -0.223 0.166 -0.961
outer loop
vertex -40.5 48.3 253.7
vertex -43.8 28.8 251.1
vertex -47.8 38.5 253.7
endloop
endfacet
facet normal -0.03 0.949 -0.314
outer loop
vertex 10.9 -27 251.1
vertex 14 -27.3 249.9
vertex -43.5 -28.7 251.1
endloop
endfacet
facet normal -0.372 -0.275 -0.887
outer loop
vertex 22.8 -22.8 257.1
vertex 15.8 5.4 251.3
vertex 21.7 -8.4 253.1
endloop
endfacet
facet normal 0.408 0.056 -0.911
outer loop
vertex 21.7 -8.4 253.1
vertex 15.8 5.4 251.3
vertex 25.2 16.6 256.2
endloop
endfacet
facet normal 0.637 -0.024 -0.77
outer loop
vertex -42.8 -45.2 252.2
vertex -43.5 -28.7 251.1
vertex -35.2 -36.1 258.2
endloop
endfacet
facet normal 0.612 0.01 -0.791
outer loop
vertex -35.2 -36.1 258.2
vertex -36.9 -50.5 256.7
vertex -42.8 -45.2 252.2
endloop
endfacet
facet normal 0.627 0.003 -0.779
outer loop
vertex 15.8 5.4 251.3
vertex 16.2 29.3 251.7
vertex 24.5 36.3 258.4
endloop
endfacet
facet normal 0.001 0.691 -0.723
outer loop
vertex 16.2 29.3 251.7
vertex -43.8 28.8 251.1
vertex 24.5 36.3 258.4
endloop
endfacet
facet normal 0.002 -0.691 -0.723
outer loop
vertex 14 -27.3 249.9
vertex -35.2 -36.1 258.2
vertex -43.5 -28.7 251.1
endloop
endfacet
facet normal 0.001 -0.69 -0.723
outer loop
vertex 24.9 -36.5 258.7
vertex -35.2 -36.1 258.2
vertex 14 -27.3 249.9
endloop
endfacet
facet normal 0.646 0.004 -0.763
outer loop
vertex 25.2 16.6 256.2
vertex 31 -21.7 260.9
vertex 21.7 -8.4 253.1
endloop
endfacet
facet normal -0.178 0.516 -0.838
outer loop
vertex 25.2 16.6 256.2
vertex 15.8 5.4 251.3
vertex 27.1 24.4 260.6
endloop
endfacet
facet normal 0 0.698 -0.716
outer loop
vertex -43.8 28.8 251.1
vertex -34.6 36.4 258.5
vertex 24.5 36.3 258.4
endloop
endfacet
facet normal 0.628 -0.003 -0.778
outer loop
vertex -34.6 36.4 258.5
vertex -43.8 28.8 251.1
vertex -40.5 48.3 253.7
endloop
endfacet
facet normal -0.683 -0.4 -0.611
outer loop
vertex -42.8 -45.2 252.2
vertex -54.4 -40.5 262.1
vertex -46.7 -39 252.5
endloop
endfacet
facet normal 0.631 0.006 -0.775
outer loop
vertex 22.8 -22.8 257.1
vertex 24.9 -36.5 258.7
vertex 14 -27.3 249.9
endloop
endfacet
facet normal 0.434 -0.21 -0.876
outer loop
vertex 31 -21.7 260.9
vertex 22.8 -22.8 257.1
vertex 21.7 -8.4 253.1
endloop
endfacet
facet normal 0.638 -0.003 -0.77
outer loop
vertex 24.5 36.3 258.4
vertex 27.1 24.4 260.6
vertex 15.8 5.4 251.3
endloop
endfacet
facet normal -0.66 0.491 -0.569
outer loop
vertex -63.2 41.2 273.9
vertex -40.5 48.3 253.7
vertex -47.8 38.5 253.7
endloop
endfacet
facet normal -0.78 -0.001 -0.626
outer loop
vertex -46.7 -39 252.5
vertex -54.4 -40.5 262.1
vertex -47.8 38.5 253.7
endloop
endfacet
facet normal -0.003 -0.921 -0.389
outer loop
vertex -24.6 -39.6 266.4
vertex -35.2 -36.1 258.2
vertex 24.9 -36.5 258.7
endloop
endfacet
facet normal 0.627 -0.007 -0.779
outer loop
vertex 24.5 36.3 258.4
vertex 34.1 39.5 266.1
vertex 27.1 24.4 260.6
endloop
endfacet
facet normal 0.628 0.007 -0.778
outer loop
vertex -35.2 -36.1 258.2
vertex -20.3 -50.6 270.1
vertex -36.9 -50.5 256.7
endloop
endfacet
facet normal 0.626 -0.001 -0.78
outer loop
vertex 31 -21.7 260.9
vertex 25.2 16.6 256.2
vertex 40.4 23.5 268.4
endloop
endfacet
facet normal 0.494 0.333 -0.803
outer loop
vertex 25.2 16.6 256.2
vertex 27.1 24.4 260.6
vertex 40.4 23.5 268.4
endloop
endfacet
facet normal 0.653 0.018 -0.757
outer loop
vertex -40.5 48.3 253.7
vertex -33.4 51.6 259.9
vertex -34.6 36.4 258.5
endloop
endfacet
facet normal 0.001 0.929 -0.371
outer loop
vertex -34.6 36.4 258.5
vertex -21.7 39.5 266.3
vertex 24.5 36.3 258.4
endloop
endfacet
facet normal -0.001 0.924 -0.382
outer loop
vertex -21.7 39.5 266.3
vertex 34.1 39.5 266.1
vertex 24.5 36.3 258.4
endloop
endfacet
facet normal 0.605 -0.031 -0.796
outer loop
vertex -20.3 -50.6 270.1
vertex -35.2 -36.1 258.2
vertex -24.6 -39.6 266.4
endloop
endfacet
facet normal 0.625 0.023 -0.78
outer loop
vertex -18.9 40.8 271.2
vertex -34.6 36.4 258.5
vertex -33.4 51.6 259.9
endloop
endfacet
facet normal 0.009 -0.947 -0.321
outer loop
vertex 24.9 -36.5 258.7
vertex 37.9 -39.8 268.8
vertex -24.6 -39.6 266.4
endloop
endfacet
facet normal 0.614 0.002 -0.789
outer loop
vertex 22.8 -22.8 257.1
vertex 37.9 -39.8 268.8
vertex 24.9 -36.5 258.7
endloop
endfacet
facet normal -0.656 -0.565 -0.501
outer loop
vertex -42.8 -45.2 252.2
vertex -60.2 -46.7 276.7
vertex -54.4 -40.5 262.1
endloop
endfacet
facet normal -0.119 0.974 -0.191
outer loop
vertex -34.6 36.4 258.5
vertex -18.9 40.8 271.2
vertex -21.7 39.5 266.3
endloop
endfacet
facet normal -0.025 -0.999 -0.026
outer loop
vertex -54.4 -50.7 281.2
vertex -36.9 -50.5 256.7
vertex -38.4 -50.6 262
endloop
endfacet
facet normal 0.619 0.009 -0.786
outer loop
vertex 37.9 -39.8 268.8
vertex 22.8 -22.8 257.1
vertex 41.5 -25 271.8
endloop
endfacet
facet normal 0.602 0.012 -0.798
outer loop
vertex 39.8 39.5 270.4
vertex 27.1 24.4 260.6
vertex 34.1 39.5 266.1
endloop
endfacet
facet normal 0.223 -0.953 -0.205
outer loop
vertex 31 -21.7 260.9
vertex 47.6 -20.7 274.3
vertex 22.8 -22.8 257.1
endloop
endfacet
facet normal 0.628 -0.002 -0.778
outer loop
vertex 31 -21.7 260.9
vertex 40.4 23.5 268.4
vertex 47.6 -20.7 274.3
endloop
endfacet
facet normal -0.802 0.004 -0.597
outer loop
vertex -47.8 38.5 253.7
vertex -54.4 -40.5 262.1
vertex -63.4 -39.7 274.2
endloop
endfacet
facet normal -0.795 0 -0.606
outer loop
vertex -63.2 41.2 273.9
vertex -47.8 38.5 253.7
vertex -63.4 -39.7 274.2
endloop
endfacet
facet normal 0.221 0.937 -0.27
outer loop
vertex 40.4 23.5 268.4
vertex 27.1 24.4 260.6
vertex 46.2 24.2 275.6
endloop
endfacet
facet normal 0.618 -0.009 -0.786
outer loop
vertex 46.2 24.2 275.6
vertex 27.1 24.4 260.6
vertex 39.8 39.5 270.4
endloop
endfacet
facet normal 0.007 -1 -0.017
outer loop
vertex -36.9 -50.5 256.7
vertex -20.3 -50.6 270.1
vertex -38.4 -50.6 262
endloop
endfacet
facet normal -0.449 -0.814 -0.369
outer loop
vertex -42.8 -45.2 252.2
vertex -36.9 -50.5 256.7
vertex -60.2 -46.7 276.7
endloop
endfacet
facet normal 0.554 -0.346 -0.757
outer loop
vertex 22.8 -22.8 257.1
vertex 47.6 -20.7 274.3
vertex 41.5 -25 271.8
endloop
endfacet
facet normal 0.256 -0.944 0.208
outer loop
vertex -38.4 -50.6 262
vertex -51.1 -50.6 277.6
vertex -54.4 -50.7 281.2
endloop
endfacet
facet normal -0.606 0.655 -0.451
outer loop
vertex -57.8 49.5 278.7
vertex -40.5 48.3 253.7
vertex -63.2 41.2 273.9
endloop
endfacet
facet normal 0.622 0.016 -0.783
outer loop
vertex -18.9 40.8 271.2
vertex -33.4 51.6 259.9
vertex -11.5 51.4 277.3
endloop
endfacet
facet normal -0.386 -0.878 -0.283
outer loop
vertex -54.4 -50.7 281.2
vertex -60.2 -46.7 276.7
vertex -36.9 -50.5 256.7
endloop
endfacet
facet normal -0.71 -0.501 -0.495
outer loop
vertex -54.4 -40.5 262.1
vertex -60.2 -46.7 276.7
vertex -63.4 -39.7 274.2
endloop
endfacet
facet normal -0.263 0.944 -0.201
outer loop
vertex -33.4 51.6 259.9
vertex -40.5 48.3 253.7
vertex -51.6 51.6 283.7
endloop
endfacet
facet normal 0.581 -0.814 -0.018
outer loop
vertex 41.5 -25 271.8
vertex 47.6 -20.7 274.3
vertex 55 -15.6 282.7
endloop
endfacet
facet normal -0.186 0.967 -0.175
outer loop
vertex -40.5 48.3 253.7
vertex -57.8 49.5 278.7
vertex -51.6 51.6 283.7
endloop
endfacet
facet normal 0.638 0.001 -0.77
outer loop
vertex 37.9 -39.8 268.8
vertex 41.5 -25 271.8
vertex 47.8 -36.8 277
endloop
endfacet
facet normal 0.63 -0.005 -0.776
outer loop
vertex 55 -15.6 282.7
vertex 47.8 -36.8 277
vertex 41.5 -25 271.8
endloop
endfacet
facet normal 0.379 0.818 -0.433
outer loop
vertex -21.7 39.5 266.3
vertex -18.9 40.8 271.2
vertex 8.3 39.6 292.7
endloop
endfacet
facet normal -0.617 -0.001 0.787
outer loop
vertex -57.8 49.5 278.7
vertex -63.4 -39.7 274.2
vertex -60.2 -46.7 276.7
endloop
endfacet
facet normal -0.668 0.004 0.744
outer loop
vertex -63.2 41.2 273.9
vertex -63.4 -39.7 274.2
vertex -57.8 49.5 278.7
endloop
endfacet
facet normal 0.63 -0.015 -0.777
outer loop
vertex -20.3 -50.6 270.1
vertex -24.6 -39.6 266.4
vertex -1.3 -39.6 285.3
endloop
endfacet
facet normal 0.606 -0.008 -0.796
outer loop
vertex 47.6 -20.7 274.3
vertex 40.4 23.5 268.4
vertex 55.8 4.9 280.3
endloop
endfacet
facet normal 0.749 0.22 -0.625
outer loop
vertex 55.8 4.9 280.3
vertex 40.4 23.5 268.4
vertex 46.2 24.2 275.6
endloop
endfacet
facet normal 0.625 -0.004 -0.781
outer loop
vertex 39.8 39.5 270.4
vertex 50.4 35.5 278.9
vertex 46.2 24.2 275.6
endloop
endfacet
facet normal 0.013 1 -0.005
outer loop
vertex -33.4 51.6 259.9
vertex -20.3 51.6 292.7
vertex -11.5 51.4 277.3
endloop
endfacet
facet normal 0 1 0
outer loop
vertex -33.4 51.6 259.9
vertex -51.6 51.6 283.7
vertex -20.3 51.6 292.7
endloop
endfacet
facet normal 0.627 -0.007 -0.779
outer loop
vertex -1.3 -39.6 285.3
vertex 0.2 -50.5 286.6
vertex -20.3 -50.6 270.1
endloop
endfacet
facet normal -0.003 -1 0.004
outer loop
vertex 37.9 -39.8 268.8
vertex 39.8 -39.6 317.7
vertex -24.6 -39.6 266.4
endloop
endfacet
facet normal 0.613 0.004 -0.79
outer loop
vertex 55 -15.6 282.7
vertex 56 -30.7 283.4
vertex 47.8 -36.8 277
endloop
endfacet
facet normal 0.812 0.279 -0.514
outer loop
vertex 56.7 9.1 284
vertex 55.8 4.9 280.3
vertex 46.2 24.2 275.6
endloop
endfacet
facet normal 0.418 0.782 -0.462
outer loop
vertex -1.5 50.6 285
vertex -11.5 51.4 277.3
vertex -11.3 53.3 280.7
endloop
endfacet
facet normal -0.613 -0.001 0.79
outer loop
vertex -57.8 49.5 278.7
vertex -60.2 -46.7 276.7
vertex -54.4 -50.7 281.2
endloop
endfacet
facet normal 0.777 -0.103 -0.622
outer loop
vertex 47.6 -20.7 274.3
vertex 55.8 4.9 280.3
vertex 55 -15.6 282.7
endloop
endfacet
facet normal 0.622 -0.003 -0.783
outer loop
vertex 56.7 9.1 284
vertex 46.2 24.2 275.6
vertex 50.4 35.5 278.9
endloop
endfacet
facet normal 0.611 0.028 -0.791
outer loop
vertex -18.9 40.8 271.2
vertex -11.5 51.4 277.3
vertex -1.5 50.6 285
endloop
endfacet
facet normal -0.627 -0.002 0.779
outer loop
vertex -57.8 49.5 278.7
vertex -54.4 -50.7 281.2
vertex -51.6 51.6 283.7
endloop
endfacet
facet normal 0.983 -0.059 -0.173
outer loop
vertex 55 -15.6 282.7
vertex 55.8 4.9 280.3
vertex 56.7 9.1 284
endloop
endfacet
facet normal 0.62 0.003 -0.784
outer loop
vertex 8.3 39.6 292.7
vertex -18.9 40.8 271.2
vertex -1.5 50.6 285
endloop
endfacet
facet normal -0.39 0.813 -0.432
outer loop
vertex -11.5 51.4 277.3
vertex -18.1 52.8 285.9
vertex -11.3 53.3 280.7
endloop
endfacet
facet normal 0.376 -0.102 -0.921
outer loop
vertex -5.8 66.4 281.5
vertex -1.5 50.6 285
vertex -11.3 53.3 280.7
endloop
endfacet
facet normal -0.425 0.232 -0.875
outer loop
vertex -5.8 66.4 281.5
vertex -11.3 53.3 280.7
vertex -20 66.4 288.4
endloop
endfacet
facet normal 0.62 -0.003 -0.784
outer loop
vertex 50.4 35.5 278.9
vertex 59.2 27 285.9
vertex 56.7 9.1 284
endloop
endfacet
facet normal -0.609 0.06 -0.791
outer loop
vertex -20 66.4 288.4
vertex -11.3 53.3 280.7
vertex -18.1 52.8 285.9
endloop
endfacet
facet normal 0.018 -1 -0.011
outer loop
vertex -51.1 -50.6 277.6
vertex -33.4 -50.5 298.1
vertex -54.4 -50.7 281.2
endloop
endfacet
facet normal 0.591 0.002 -0.807
outer loop
vertex 56 -30.7 283.4
vertex 55 -15.6 282.7
vertex 56.7 9.1 284
endloop
endfacet
facet normal 0.598 0.002 -0.802
outer loop
vertex 59.2 27 285.9
vertex 56 -30.7 283.4
vertex 56.7 9.1 284
endloop
endfacet
facet normal -0.575 -0.753 -0.319
outer loop
vertex -18.1 52.8 285.9
vertex -11.5 51.4 277.3
vertex -20.3 51.6 292.7
endloop
endfacet
facet normal -0.627 -0.002 0.779
outer loop
vertex -54.4 -50.7 281.2
vertex -44.4 50.7 289.5
vertex -51.6 51.6 283.7
endloop
endfacet
facet normal -0.605 0.173 0.777
outer loop
vertex -51.6 51.6 283.7
vertex -44.4 50.7 289.5
vertex -35.4 51.6 296.3
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex -24.6 -39.6 266.4
vertex 39.8 -39.6 317.7
vertex -1.3 -39.6 285.3
endloop
endfacet
facet normal -0.629 -0.002 0.777
outer loop
vertex -44.4 50.7 289.5
vertex -54.4 -50.7 281.2
vertex -43.9 -49.7 289.7
endloop
endfacet
facet normal 0.636 -0.002 -0.772
outer loop
vertex 59.2 27 285.9
vertex 62.7 -20.9 288.9
vertex 56 -30.7 283.4
endloop
endfacet
facet normal 0.891 0.147 -0.43
outer loop
vertex -1.5 50.6 285
vertex -5.8 66.4 281.5
vertex 0.6 51.9 289.8
endloop
endfacet
facet normal 0.887 0.14 -0.44
outer loop
vertex -5.8 66.4 281.5
vertex 0.4 66.4 294
vertex 0.6 51.9 289.8
endloop
endfacet
facet normal 0 1 0
outer loop
vertex -5.8 66.4 281.5
vertex -20 66.4 288.4
vertex 0.4 66.4 294
endloop
endfacet
facet normal 0.605 -0.006 -0.796
outer loop
vertex 59.2 27 285.9
vertex 66.9 -8.1 292
vertex 62.7 -20.9 288.9
endloop
endfacet
facet normal 0.625 0.001 -0.781
outer loop
vertex 65.1 15.2 290.6
vertex 66.9 -8.1 292
vertex 59.2 27 285.9
endloop
endfacet
facet normal -0.945 -0.073 -0.319
outer loop
vertex -18.1 52.8 285.9
vertex -20.3 51.6 292.7
vertex -20 66.4 288.4
endloop
endfacet
facet normal 0.031 0.999 -0.039
outer loop
vertex 39.3 39.6 317.3
vertex -21.7 39.5 266.3
vertex 8.3 39.6 292.7
endloop
endfacet
facet normal 0.615 -0.009 -0.788
outer loop
vertex -1.3 -39.6 285.3
vertex 20.2 -50.4 302.2
vertex 0.2 -50.5 286.6
endloop
endfacet
facet normal 0.784 0.023 -0.62
outer loop
vertex 66.9 -8.1 292
vertex 65.1 15.2 290.6
vertex 67.3 5 293
endloop
endfacet
facet normal 0.352 0.936 0.002
outer loop
vertex 39.8 39.5 270.4
vertex 39.3 39.6 317.3
vertex 50.4 35.5 278.9
endloop
endfacet
facet normal 0 1 -0.002
outer loop
vertex 39.3 39.6 317.3
vertex 34.1 39.5 266.1
vertex -21.7 39.5 266.3
endloop
endfacet
facet normal -0.626 -0.043 0.779
outer loop
vertex -54.4 -50.7 281.2
vertex -33.4 -50.5 298.1
vertex -43.9 -49.7 289.7
endloop
endfacet
facet normal 0.603 -0.226 -0.765
outer loop
vertex 39.8 -39.6 317.7
vertex 22.6 -39.8 304.2
vertex -1.3 -39.6 285.3
endloop
endfacet
facet normal 0.287 -0.958 0.004
outer loop
vertex 47.8 -36.8 277
vertex 49.8 -36 325.8
vertex 37.9 -39.8 268.8
endloop
endfacet
facet normal -0.625 -0.002 0.781
outer loop
vertex -33.4 -50.5 298.1
vertex -44.4 50.7 289.5
vertex -43.9 -49.7 289.7
endloop
endfacet
facet normal -0.603 0.002 0.798
outer loop
vertex -35.4 51.6 296.3
vertex -44.4 50.7 289.5
vertex -33.4 -50.5 298.1
endloop
endfacet
facet normal -0.004 1 0.015
outer loop
vertex -20.3 51.6 292.7
vertex -51.6 51.6 283.7
vertex -13.5 51.5 301.3
endloop
endfacet
facet normal -0.006 -1 0.014
outer loop
vertex -20.3 -50.6 270.1
vertex 0.2 -50.5 286.6
vertex -38.4 -50.6 262
endloop
endfacet
facet normal 0.311 0.95 -0.012
outer loop
vertex 50.4 35.5 278.9
vertex 39.3 39.6 317.3
vertex 47.5 37 324
endloop
endfacet
facet normal 0.62 0.008 -0.784
outer loop
vertex 22.6 -39.8 304.2
vertex 20.2 -50.4 302.2
vertex -1.3 -39.6 285.3
endloop
endfacet
facet normal 0.942 -0.081 0.325
outer loop
vertex 0.4 66.4 294
vertex -2.6 51.6 299
vertex 0.6 51.9 289.8
endloop
endfacet
facet normal -0.917 0.128 0.377
outer loop
vertex -20.3 51.6 292.7
vertex -15.1 66.5 300.3
vertex -20 66.4 288.4
endloop
endfacet
facet normal 0.011 1 -0.013
outer loop
vertex -20 66.4 288.4
vertex -15.1 66.5 300.3
vertex -5.6 66.4 300.6
endloop
endfacet
facet normal -0.784 -0.042 0.619
outer loop
vertex -13.5 51.5 301.3
vertex -15.1 66.5 300.3
vertex -20.3 51.6 292.7
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0.4 66.4 294
vertex -20 66.4 288.4
vertex -5.6 66.4 300.6
endloop
endfacet
facet normal 0.002 1 -0.002
outer loop
vertex 34.1 39.5 266.1
vertex 39.3 39.6 317.3
vertex 39.8 39.5 270.4
endloop
endfacet
facet normal 0.699 0.715 -0.009
outer loop
vertex 59.2 27 285.9
vertex 50.4 35.5 278.9
vertex 55.6 31.1 330.5
endloop
endfacet
facet normal -0.654 0.001 0.756
outer loop
vertex -33.4 -50.5 298.1
vertex -30.2 51 300.8
vertex -35.4 51.6 296.3
endloop
endfacet
facet normal -0.04 -0.998 0.04
outer loop
vertex -51.1 -50.6 277.6
vertex -5.8 -50.8 318.6
vertex -33.4 -50.5 298.1
endloop
endfacet
facet normal 0.006 1 -0.008
outer loop
vertex -51.6 51.6 283.7
vertex -35.4 51.6 296.3
vertex -13.5 51.5 301.3
endloop
endfacet
facet normal 0.738 0.077 0.671
outer loop
vertex -2.6 51.6 299
vertex 0.4 66.4 294
vertex -5.6 66.4 300.6
endloop
endfacet
facet normal 0.829 -0.56 -0.012
outer loop
vertex 62.7 -20.9 288.9
vertex 59 -27.3 333.1
vertex 56 -30.7 283.4
endloop
endfacet
facet normal 0.627 0.013 -0.779
outer loop
vertex 28.2 51.4 308.9
vertex 8.3 39.6 292.7
vertex -1.5 50.6 285
endloop
endfacet
facet normal 0.005 1 -0.001
outer loop
vertex -13.5 51.5 301.3
vertex -35.4 51.6 296.3
vertex -11.6 51.5 315.6
endloop
endfacet
facet normal 0.264 0.896 -0.358
outer loop
vertex -1.5 50.6 285
vertex 0.6 51.9 289.8
vertex 28.2 51.4 308.9
endloop
endfacet
facet normal -0.428 -0.705 0.565
outer loop
vertex -5.8 -50.8 318.6
vertex -21.3 -49.9 308
vertex -33.4 -50.5 298.1
endloop
endfacet
facet normal 0.896 0.444 -0.01
outer loop
vertex 59.2 27 285.9
vertex 62.8 20.9 336.3
vertex 65.1 15.2 290.6
endloop
endfacet
facet normal -0.031 0.063 0.998
outer loop
vertex -5.6 66.4 300.6
vertex -15.1 66.5 300.3
vertex -13.5 51.5 301.3
endloop
endfacet
facet normal 0.207 -0.064 0.976
outer loop
vertex -13.5 51.5 301.3
vertex -2.6 51.6 299
vertex -5.6 66.4 300.6
endloop
endfacet
facet normal -0.633 -0.001 0.774
outer loop
vertex -30.2 51 300.8
vertex -33.4 -50.5 298.1
vertex -21.3 -49.9 308
endloop
endfacet
facet normal -0.588 0.356 0.727
outer loop
vertex -11.6 51.5 315.6
vertex -35.4 51.6 296.3
vertex -30.2 51 300.8
endloop
endfacet
facet normal -0.004 1 0.031
outer loop
vertex 0.6 51.9 289.8
vertex -2.6 51.6 299
vertex 28.2 51.4 308.9
endloop
endfacet
facet normal 0.346 -0.938 -0.01
outer loop
vertex 37.9 -39.8 268.8
vertex 49.8 -36 325.8
vertex 39.8 -39.6 317.7
endloop
endfacet
facet normal 0.621 0.027 -0.783
outer loop
vertex 8.3 39.6 292.7
vertex 28.2 51.4 308.9
vertex 39.3 39.6 317.3
endloop
endfacet
facet normal 0.02 0.999 -0.042
outer loop
vertex -2.6 51.6 299
vertex 17.2 51.7 310.8
vertex 28.2 51.4 308.9
endloop
endfacet
facet normal 1 -0.03 -0.007
outer loop
vertex 66.9 -8.1 292
vertex 67.3 5 293
vertex 67.3 -5.6 340
endloop
endfacet
facet normal -0.627 0 0.779
outer loop
vertex -21.3 -49.9 308
vertex -19.9 49.8 309.1
vertex -30.2 51 300.8
endloop
endfacet
facet normal 0.593 -0.016 -0.805
outer loop
vertex 28.2 51.4 308.9
vertex 32.8 50.7 312.3
vertex 39.3 39.6 317.3
endloop
endfacet
facet normal -0.008 1 0.006
outer loop
vertex -2.6 51.6 299
vertex -13.5 51.5 301.3
vertex 19.3 51.6 327.8
endloop
endfacet
facet normal 0.013 -1 -0.016
outer loop
vertex 0.2 -50.5 286.6
vertex 59.1 -50.6 339.9
vertex -38.4 -50.6 262
endloop
endfacet
facet normal 0.603 -0.798 -0.012
outer loop
vertex 49.8 -36 325.8
vertex 47.8 -36.8 277
vertex 56 -30.7 283.4
endloop
endfacet
facet normal 0.978 0.209 -0.007
outer loop
vertex 65.1 15.2 290.6
vertex 67.1 7.6 339.8
vertex 67.3 5 293
endloop
endfacet
facet normal 0.951 0.31 0.009
outer loop
vertex 67.1 7.6 339.8
vertex 65.1 15.2 290.6
vertex 62.8 20.9 336.3
endloop
endfacet
facet normal 0.951 -0.309 -0.011
outer loop
vertex 62.7 -20.9 288.9
vertex 66.9 -8.1 292
vertex 65.1 -15.3 338.1
endloop
endfacet
facet normal -0.623 0.055 0.781
outer loop
vertex -19.9 49.8 309.1
vertex -11.6 51.5 315.6
vertex -30.2 51 300.8
endloop
endfacet
facet normal 0.583 0.812 0.01
outer loop
vertex 50.4 35.5 278.9
vertex 47.5 37 324
vertex 55.6 31.1 330.5
endloop
endfacet
facet normal -0.172 -0.078 -0.982
outer loop
vertex 28.2 51.4 308.9
vertex 17.2 51.7 310.8
vertex 23.3 66 308.6
endloop
endfacet
facet normal 0.625 0.006 -0.78
outer loop
vertex 22.6 -39.8 304.2
vertex 40.3 -50.5 318.3
vertex 20.2 -50.4 302.2
endloop
endfacet
facet normal 0.599 0.061 -0.798
outer loop
vertex 34.8 66.4 315
vertex 32.8 50.7 312.3
vertex 28.2 51.4 308.9
endloop
endfacet
facet normal 0.478 0.142 -0.867
outer loop
vertex 28.2 51.4 308.9
vertex 23.3 66 308.6
vertex 34.8 66.4 315
endloop
endfacet
facet normal 0.047 -0.997 -0.053
outer loop
vertex 0.2 -50.5 286.6
vertex 20.2 -50.4 302.2
vertex 59.1 -50.6 339.9
endloop
endfacet
facet normal -0.566 0.116 -0.816
outer loop
vertex 17.2 51.7 310.8
vertex 16.2 66.5 313.6
vertex 23.3 66 308.6
endloop
endfacet
facet normal -0.617 0 0.787
outer loop
vertex -21.3 -49.9 308
vertex -11.6 51.5 315.6
vertex -19.9 49.8 309.1
endloop
endfacet
facet normal -0.009 1 0.007
outer loop
vertex -2.6 51.6 299
vertex 19.3 51.6 327.8
vertex 17.2 51.7 310.8
endloop
endfacet
facet normal 0.012 0.996 -0.083
outer loop
vertex 23.3 66 308.6
vertex 16.2 66.5 313.6
vertex 34.8 66.4 315
endloop
endfacet
facet normal -0.408 -0.74 0.534
outer loop
vertex -5.8 -50.8 318.6
vertex -8.5 -49.6 318.2
vertex -21.3 -49.9 308
endloop
endfacet
facet normal 0.617 -0.015 -0.786
outer loop
vertex 39.8 -39.6 317.7
vertex 40.3 -50.5 318.3
vertex 22.6 -39.8 304.2
endloop
endfacet
facet normal -0.623 0.001 0.782
outer loop
vertex -21.3 -49.9 308
vertex -8.5 -49.6 318.2
vertex -11.6 51.5 315.6
endloop
endfacet
facet normal 0.683 -0.73 0.009
outer loop
vertex 56 -30.7 283.4
vertex 59 -27.3 333.1
vertex 49.8 -36 325.8
endloop
endfacet
facet normal 0.635 0.024 -0.772
outer loop
vertex 39.3 39.6 317.3
vertex 32.8 50.7 312.3
vertex 42 51.5 319.9
endloop
endfacet
facet normal 0.228 0.9 -0.37
outer loop
vertex 42 51.5 319.9
vertex 32.8 50.7 312.3
vertex 35 52.9 319
endloop
endfacet
facet normal -0.984 -0.034 -0.173
outer loop
vertex 17.2 51.7 310.8
vertex 14.8 65.3 321.8
vertex 16.2 66.5 313.6
endloop
endfacet
facet normal -0.985 -0.038 -0.168
outer loop
vertex 17.2 51.7 310.8
vertex 15.2 52.8 322.3
vertex 14.8 65.3 321.8
endloop
endfacet
facet normal 0.954 -0.072 -0.29
outer loop
vertex 35 52.9 319
vertex 32.8 50.7 312.3
vertex 34.8 66.4 315
endloop
endfacet
facet normal 0.006 1 -0.006
outer loop
vertex 34.8 66.4 315
vertex 16.2 66.5 313.6
vertex 30.9 66.5 327.1
endloop
endfacet
facet normal -0.004 -1 -0.001
outer loop
vertex 20.2 -50.4 302.2
vertex 40.3 -50.5 318.3
vertex 59.1 -50.6 339.9
endloop
endfacet
facet normal 0.89 -0.456 0.008
outer loop
vertex 62.7 -20.9 288.9
vertex 65.1 -15.3 338.1
vertex 59 -27.3 333.1
endloop
endfacet
facet normal -0.308 0.947 0.086
outer loop
vertex 16.2 66.5 313.6
vertex 14.8 65.3 321.8
vertex 20.5 66.6 327.9
endloop
endfacet
facet normal -0.415 -0.774 0.479
outer loop
vertex -5.8 -50.8 318.6
vertex 0.9 -50 325.7
vertex -8.5 -49.6 318.2
endloop
endfacet
facet normal 0.814 0.581 0.012
outer loop
vertex 59.2 27 285.9
vertex 55.6 31.1 330.5
vertex 62.8 20.9 336.3
endloop
endfacet
facet normal -0.624 0.001 0.781
outer loop
vertex -8.5 -49.6 318.2
vertex 2.3 50.5 326.7
vertex -11.6 51.5 315.6
endloop
endfacet
facet normal 0.637 0.024 -0.77
outer loop
vertex 42 51.5 319.9
vertex 47.5 37 324
vertex 39.3 39.6 317.3
endloop
endfacet
facet normal -0.323 -0.946 0.034
outer loop
vertex 19.3 51.6 327.8
vertex 15.2 52.8 322.3
vertex 17.2 51.7 310.8
endloop
endfacet
facet normal 0.167 0.965 0.201
outer loop
vertex 31 51.8 327.6
vertex 42 51.5 319.9
vertex 35 52.9 319
endloop
endfacet
facet normal 0.632 -0.014 -0.775
outer loop
vertex 40.3 -50.5 318.3
vertex 39.8 -39.6 317.7
vertex 49.8 -36 325.8
endloop
endfacet
facet normal -0.624 0.001 0.782
outer loop
vertex -8.5 -49.6 318.2
vertex 0.9 -50 325.7
vertex 2.3 50.5 326.7
endloop
endfacet
facet normal 0.891 0.141 0.432
outer loop
vertex 35 52.9 319
vertex 34.8 66.4 315
vertex 31 51.8 327.6
endloop
endfacet
facet normal 0.952 0.017 0.307
outer loop
vertex 31 51.8 327.6
vertex 34.8 66.4 315
vertex 30.9 66.5 327.1
endloop
endfacet
facet normal 0.009 1 -0.01
outer loop
vertex 16.2 66.5 313.6
vertex 20.5 66.6 327.9
vertex 30.9 66.5 327.1
endloop
endfacet
facet normal 0.626 -0.007 -0.78
outer loop
vertex 49.8 -36 325.8
vertex 63.6 -50.6 337
vertex 40.3 -50.5 318.3
endloop
endfacet
facet normal -0.003 1 0
outer loop
vertex -13.5 51.5 301.3
vertex -11.6 51.5 315.6
vertex 25.4 51.6 345
endloop
endfacet
facet normal -0.802 -0.002 0.597
outer loop
vertex 14.8 65.3 321.8
vertex 15.2 52.8 322.3
vertex 19.3 51.6 327.8
endloop
endfacet
facet normal 0.975 -0.222 0.003
outer loop
vertex 65.1 -15.3 338.1
vertex 66.9 -8.1 292
vertex 67.3 -5.6 340
endloop
endfacet
facet normal -0.735 0.054 0.676
outer loop
vertex 19.3 51.6 327.8
vertex 20.5 66.6 327.9
vertex 14.8 65.3 321.8
endloop
endfacet
facet normal 1 0.015 0.003
outer loop
vertex 67.3 -5.6 340
vertex 67.3 5 293
vertex 67.1 7.6 339.8
endloop
endfacet
facet normal 0.636 0.023 -0.771
outer loop
vertex 55.6 31.1 330.5
vertex 47.5 37 324
vertex 42 51.5 319.9
endloop
endfacet
facet normal -0.004 1 0.002
outer loop
vertex -13.5 51.5 301.3
vertex 25.4 51.6 345
vertex 19.3 51.6 327.8
endloop
endfacet
facet normal 0.626 -0.007 -0.78
outer loop
vertex 59 -27.3 333.1
vertex 63.6 -50.6 337
vertex 49.8 -36 325.8
endloop
endfacet
facet normal 0.016 0.034 0.999
outer loop
vertex 31 51.8 327.6
vertex 30.9 66.5 327.1
vertex 19.3 51.6 327.8
endloop
endfacet
facet normal 0.077 -0.013 0.997
outer loop
vertex 19.3 51.6 327.8
vertex 30.9 66.5 327.1
vertex 20.5 66.6 327.9
endloop
endfacet
facet normal -0.626 -0.061 0.778
outer loop
vertex 2.3 50.5 326.7
vertex 14.6 50.6 336.6
vertex -11.6 51.5 315.6
endloop
endfacet
facet normal -0.624 0.001 0.781
outer loop
vertex 0.9 -50 325.7
vertex 13.3 -49.9 335.6
vertex 2.3 50.5 326.7
endloop
endfacet
facet normal 0.623 0.009 -0.782
outer loop
vertex 63.6 51.3 337.1
vertex 55.6 31.1 330.5
vertex 42 51.5 319.9
endloop
endfacet
facet normal -0.616 0.145 0.774
outer loop
vertex -11.6 51.5 315.6
vertex 14.6 50.6 336.6
vertex 25.4 51.6 345
endloop
endfacet
facet normal 0.046 0.999 0.026
outer loop
vertex 31 51.8 327.6
vertex 25.4 51.6 345
vertex 42 51.5 319.9
endloop
endfacet
facet normal -0.292 -0.88 0.375
outer loop
vertex -5.8 -50.8 318.6
vertex 13.3 -49.9 335.6
vertex 0.9 -50 325.7
endloop
endfacet
facet normal -0.627 0 0.779
outer loop
vertex 2.3 50.5 326.7
vertex 13.3 -49.9 335.6
vertex 14.6 50.6 336.6
endloop
endfacet
facet normal -0.017 1 0.006
outer loop
vertex 31 51.8 327.6
vertex 19.3 51.6 327.8
vertex 25.4 51.6 345
endloop
endfacet
facet normal -0.002 -1 -0.003
outer loop
vertex 40.3 -50.5 318.3
vertex 63.6 -50.6 337
vertex 59.1 -50.6 339.9
endloop
endfacet
facet normal 0.631 0.004 -0.776
outer loop
vertex 55.6 31.1 330.5
vertex 63.6 51.3 337.1
vertex 62.8 20.9 336.3
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 59.1 -50.6 339.9
vertex -51.1 -50.6 277.6
vertex -38.4 -50.6 262
endloop
endfacet
facet normal 0.638 -0.003 -0.77
outer loop
vertex 65.1 -15.3 338.1
vertex 63.6 -50.6 337
vertex 59 -27.3 333.1
endloop
endfacet
facet normal 0.008 1 0.001
outer loop
vertex 42 51.5 319.9
vertex 25.4 51.6 345
vertex 63.6 51.3 337.1
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 59.1 -50.6 339.9
vertex 45.4 -50.6 360.8
vertex -51.1 -50.6 277.6
endloop
endfacet
facet normal 0.666 -0.005 -0.746
outer loop
vertex 63.6 -50.6 337
vertex 65.1 -15.3 338.1
vertex 67.3 -5.6 340
endloop
endfacet
facet normal 0.638 0.003 -0.77
outer loop
vertex 67.1 7.6 339.8
vertex 62.8 20.9 336.3
vertex 63.6 51.3 337.1
endloop
endfacet
facet normal 0.628 0 -0.778
outer loop
vertex 72.4 -39.2 344.1
vertex 63.6 -50.6 337
vertex 67.3 -5.6 340
endloop
endfacet
facet normal -0.362 -0.816 0.45
outer loop
vertex -5.8 -50.8 318.6
vertex 26.8 -50.1 346.1
vertex 13.3 -49.9 335.6
endloop
endfacet
facet normal 0.825 -0.371 -0.427
outer loop
vertex 68.2 -46.7 342.5
vertex 63.6 -50.6 337
vertex 72.4 -39.2 344.1
endloop
endfacet
facet normal 0.006 1 -0.008
outer loop
vertex 25.4 51.6 345
vertex 41.7 51.6 358
vertex 63.6 51.3 337.1
endloop
endfacet
facet normal 0.088 -0.991 -0.102
outer loop
vertex -51.1 -50.6 277.6
vertex 45.4 -50.6 360.8
vertex -5.8 -50.8 318.6
endloop
endfacet
facet normal -0.614 0 0.789
outer loop
vertex 26.8 -50.1 346.1
vertex 14.6 50.6 336.6
vertex 13.3 -49.9 335.6
endloop
endfacet
facet normal 0.614 -0.003 -0.789
outer loop
vertex 72.4 -39.2 344.1
vertex 67.3 -5.6 340
vertex 70.9 44.5 342.6
endloop
endfacet
facet normal 0.61 -0.003 -0.792
outer loop
vertex 67.3 -5.6 340
vertex 67.1 7.6 339.8
vertex 70.9 44.5 342.6
endloop
endfacet
facet normal 0.601 -0.001 -0.799
outer loop
vertex 67.1 7.6 339.8
vertex 63.6 51.3 337.1
vertex 70.9 44.5 342.6
endloop
endfacet
facet normal 0.957 0.012 -0.291
outer loop
vertex 71.7 38.8 345
vertex 72.4 -39.2 344.1
vertex 70.9 44.5 342.6
endloop
endfacet
facet normal -0.614 0 0.789
outer loop
vertex 25.4 51.6 345
vertex 14.6 50.6 336.6
vertex 26.8 -50.1 346.1
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 59.1 -50.6 339.9
vertex 63.6 -50.6 337
vertex 45.4 -50.6 360.8
endloop
endfacet
facet normal 0.225 0.949 0.222
outer loop
vertex 41.7 51.6 358
vertex 49.4 48.3 364.3
vertex 63.6 51.3 337.1
endloop
endfacet
facet normal 0.777 0 0.629
outer loop
vertex 72.4 -39.2 344.1
vertex 71.7 38.8 345
vertex 67.3 -37.9 350.4
endloop
endfacet
facet normal -0.62 0 0.785
outer loop
vertex 33 51 351
vertex 25.4 51.6 345
vertex 26.8 -50.1 346.1
endloop
endfacet
facet normal 0.387 -0.873 0.296
outer loop
vertex 63.6 -50.6 337
vertex 68.2 -46.7 342.5
vertex 45.4 -50.6 360.8
endloop
endfacet
facet normal 0.488 0.802 0.343
outer loop
vertex 49.4 48.3 364.3
vertex 70.9 44.5 342.6
vertex 63.6 51.3 337.1
endloop
endfacet
facet normal -0.624 0 0.782
outer loop
vertex 33 51 351
vertex 26.8 -50.1 346.1
vertex 37.2 -49.9 354.4
endloop
endfacet
facet normal -0.622 -0.08 0.779
outer loop
vertex 25.4 51.6 345
vertex 33 51 351
vertex 41.7 51.6 358
endloop
endfacet
facet normal 0.746 0.345 0.57
outer loop
vertex 60.3 39.8 359.3
vertex 71.7 38.8 345
vertex 70.9 44.5 342.6
endloop
endfacet
facet normal -0.02 -0.999 0.049
outer loop
vertex -5.8 -50.8 318.6
vertex 37.2 -49.9 354.4
vertex 26.8 -50.1 346.1
endloop
endfacet
facet normal 0.782 -0.001 0.623
outer loop
vertex 71.7 38.8 345
vertex 60.3 39.8 359.3
vertex 67.3 -37.9 350.4
endloop
endfacet
facet normal -0.594 -0.354 0.722
outer loop
vertex 45.4 -50.6 360.8
vertex 37.2 -49.9 354.4
vertex -5.8 -50.8 318.6
endloop
endfacet
facet normal 0.676 -0.495 0.546
outer loop
vertex 72.4 -39.2 344.1
vertex 50.2 -46.7 364.8
vertex 68.2 -46.7 342.5
endloop
endfacet
facet normal 0.782 0.054 0.622
outer loop
vertex 58.5 -38.3 361.5
vertex 72.4 -39.2 344.1
vertex 67.3 -37.9 350.4
endloop
endfacet
facet normal 0.412 -0.848 0.333
outer loop
vertex 68.2 -46.7 342.5
vertex 50.2 -46.7 364.8
vertex 45.4 -50.6 360.8
endloop
endfacet
facet normal 0.784 -0.001 0.621
outer loop
vertex 67.3 -37.9 350.4
vertex 60.3 39.8 359.3
vertex 58.5 -38.3 361.5
endloop
endfacet
facet normal -0.627 0 0.779
outer loop
vertex 41.7 51.6 358
vertex 33 51 351
vertex 37.2 -49.9 354.4
endloop
endfacet
facet normal 0.667 -0.531 0.523
outer loop
vertex 72.4 -39.2 344.1
vertex 53.1 -40.5 367.4
vertex 50.2 -46.7 364.8
endloop
endfacet
facet normal 0.654 0.51 0.559
outer loop
vertex 70.9 44.5 342.6
vertex 49.4 48.3 364.3
vertex 60.3 39.8 359.3
endloop
endfacet
facet normal 0.759 -0.208 0.617
outer loop
vertex 58.5 -38.3 361.5
vertex 53.1 -40.5 367.4
vertex 72.4 -39.2 344.1
endloop
endfacet
facet normal -0.615 -0.001 0.788
outer loop
vertex 41.7 51.6 358
vertex 37.2 -49.9 354.4
vertex 45.4 -50.6 360.8
endloop
endfacet
facet normal -0.64 -0.001 0.769
outer loop
vertex 49.4 48.3 364.3
vertex 45.4 -50.6 360.8
vertex 50.2 -46.7 364.8
endloop
endfacet
facet normal -0.634 -0.002 0.774
outer loop
vertex 45.4 -50.6 360.8
vertex 49.4 48.3 364.3
vertex 41.7 51.6 358
endloop
endfacet
facet normal 0.656 0.517 0.55
outer loop
vertex 60.3 39.8 359.3
vertex 49.4 48.3 364.3
vertex 53.6 40 367.1
endloop
endfacet
facet normal 0.759 0.001 0.652
outer loop
vertex 58.5 -38.3 361.5
vertex 60.3 39.8 359.3
vertex 53.6 40 367.1
endloop
endfacet
facet normal -0.666 -0.002 0.746
outer loop
vertex 53.1 -40.5 367.4
vertex 49.4 48.3 364.3
vertex 50.2 -46.7 364.8
endloop
endfacet
facet normal 0.738 -0.002 0.675
outer loop
vertex 58.5 -38.3 361.5
vertex 53.6 40 367.1
vertex 53.1 -40.5 367.4
endloop
endfacet
facet normal -0.546 0.007 0.838
outer loop
vertex 49.4 48.3 364.3
vertex 53.1 -40.5 367.4
vertex 53.6 40 367.1
endloop
endfacet
facet normal -0.011 -0.01 -1
outer loop
vertex -16.3 -51.6 -41.5
vertex -41.7 -34 -41.4
vertex -54.5 1.1 -41.6
endloop
endfacet
facet normal -0.003 -0.004 -1
outer loop
vertex -16.3 -51.6 -41.5
vertex -54.5 1.1 -41.6
vertex 20.5 -50.3 -41.6
endloop
endfacet
facet normal 0.082 -0.045 -0.996
outer loop
vertex 46.6 -27.2 -40.5
vertex 20.5 -50.3 -41.6
vertex 53.6 7.4 -41.5
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex 20.5 -50.3 -41.6
vertex -54.5 1.1 -41.6
vertex 30.9 45.1 -41.6
endloop
endfacet
facet normal 0.004 0 -1
outer loop
vertex 53.6 7.4 -41.5
vertex 20.5 -50.3 -41.6
vertex 30.9 45.1 -41.6
endloop
endfacet
facet normal -0.007 0.006 -1
outer loop
vertex -54.5 1.1 -41.6
vertex -41.5 34.5 -41.5
vertex -12.5 52.9 -41.6
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex 30.9 45.1 -41.6
vertex -54.5 1.1 -41.6
vertex -12.5 52.9 -41.6
endloop
endfacet
facet normal -0.568 -0.82 -0.074
outer loop
vertex -41.7 -34 -41.4
vertex -16.3 -51.6 -41.5
vertex -23.2 -48.2 -26.1
endloop
endfacet
facet normal -0.606 -0.795 -0.005
outer loop
vertex -41.7 -34 -41.4
vertex -23.2 -48.2 -26.1
vertex -41.3 -34.4 -26.3
endloop
endfacet
facet normal -0.925 -0.379 0.014
outer loop
vertex -54.5 -2.2 -26.1
vertex -41.7 -34 -41.4
vertex -41.3 -34.4 -26.3
endloop
endfacet
facet normal 0.845 0.508 -0.169
outer loop
vertex 53.6 7.4 -41.5
vertex 30.9 45.1 -41.6
vertex 38.1 38.2 -26.4
endloop
endfacet
facet normal -0.937 -0.342 -0.073
outer loop
vertex -41.7 -34 -41.4
vertex -54.5 -2.2 -26.1
vertex -54.5 1.1 -41.6
endloop
endfacet
facet normal 0.967 -0.2 -0.156
outer loop
vertex 46.6 -27.2 -40.5
vertex 53.6 7.4 -41.5
vertex 50.9 -17.8 -25.9
endloop
endfacet
facet normal -0.534 0.841 -0.082
outer loop
vertex -12.5 52.9 -41.6
vertex -41.5 34.5 -41.5
vertex -17.9 51 -26
endloop
endfacet
facet normal 0.172 0.959 -0.226
outer loop
vertex -12.5 52.9 -41.6
vertex 12 52.1 -26.3
vertex 30.9 45.1 -41.6
endloop
endfacet
facet normal 0.034 -0.986 -0.166
outer loop
vertex 20.5 -50.3 -41.6
vertex -0.2 -53.6 -26.3
vertex -16.3 -51.6 -41.5
endloop
endfacet
facet normal -0.95 0.305 0.065
outer loop
vertex -54.5 -2.2 -26.1
vertex -43.6 31.7 -26.1
vertex -54.5 1.1 -41.6
endloop
endfacet
facet normal -0.93 0.362 -0.061
outer loop
vertex -54.5 1.1 -41.6
vertex -43.6 31.7 -26.1
vertex -41.5 34.5 -41.5
endloop
endfacet
facet normal 0.264 -0.952 0.152
outer loop
vertex 20.5 -50.3 -41.6
vertex 31 -44.9 -26
vertex -0.2 -53.6 -26.3
endloop
endfacet
facet normal 0.994 -0.041 0.105
outer loop
vertex 50.9 -17.8 -25.9
vertex 53.6 7.4 -41.5
vertex 52.2 12.6 -26.2
endloop
endfacet
facet normal 0.873 0.48 -0.083
outer loop
vertex 53.6 7.4 -41.5
vertex 38.1 38.2 -26.4
vertex 52.2 12.6 -26.2
endloop
endfacet
facet normal -0.035 0.993 0.109
outer loop
vertex -12.5 52.9 -41.6
vertex -17.9 51 -26
vertex 12 52.1 -26.3
endloop
endfacet
facet normal 0.655 -0.732 -0.188
outer loop
vertex 20.5 -50.3 -41.6
vertex 46.6 -27.2 -40.5
vertex 31 -44.9 -26
endloop
endfacet
facet normal 0.798 -0.586 0.143
outer loop
vertex 31 -44.9 -26
vertex 46.6 -27.2 -40.5
vertex 50.9 -17.8 -25.9
endloop
endfacet
facet normal 0.463 0.869 0.175
outer loop
vertex 38.1 38.2 -26.4
vertex 30.9 45.1 -41.6
vertex 12 52.1 -26.3
endloop
endfacet
facet normal -0.226 -0.968 0.112
outer loop
vertex -16.3 -51.6 -41.5
vertex -0.2 -53.6 -26.3
vertex -23.2 -48.2 -26.1
endloop
endfacet
facet normal -0.599 0.798 0.063
outer loop
vertex -41.5 34.5 -41.5
vertex -43.6 31.7 -26.1
vertex -17.9 51 -26
endloop
endfacet
facet normal -0.013 -0.141 -0.99
outer loop
vertex 28.1 -56.9 -26.1
vertex -1.5 -64 -24.7
vertex -34.3 -53.9 -25.7
endloop
endfacet
facet normal -0.016 -0.193 -0.981
outer loop
vertex 28.1 -56.9 -26.1
vertex -34.3 -53.9 -25.7
vertex -0.2 -53.6 -26.3
endloop
endfacet
facet normal 0.008 0.006 -1
outer loop
vertex 31 -44.9 -26
vertex 28.1 -56.9 -26.1
vertex -0.2 -53.6 -26.3
endloop
endfacet
facet normal -0.017 -0.037 -0.999
outer loop
vertex -0.2 -53.6 -26.3
vertex -34.3 -53.9 -25.7
vertex -23.2 -48.2 -26.1
endloop
endfacet
facet normal -0.026 -0.02 -0.999
outer loop
vertex -34.3 -53.9 -25.7
vertex -55.4 -32.5 -25.6
vertex -23.2 -48.2 -26.1
endloop
endfacet
facet normal -0.009 0.011 -1
outer loop
vertex 28.1 -56.9 -26.1
vertex 31 -44.9 -26
vertex 50.9 -17.8 -25.9
endloop
endfacet
facet normal -0.062 -0.096 -0.993
outer loop
vertex -23.2 -48.2 -26.1
vertex -55.4 -32.5 -25.6
vertex -41.3 -34.4 -26.3
endloop
endfacet
facet normal 0.2 -0.177 -0.964
outer loop
vertex 44.9 -45 -24.8
vertex 28.1 -56.9 -26.1
vertex 59.9 -22.1 -25.9
endloop
endfacet
facet normal 0.002 0.004 -1
outer loop
vertex 59.9 -22.1 -25.9
vertex 28.1 -56.9 -26.1
vertex 50.9 -17.8 -25.9
endloop
endfacet
facet normal -0.052 -0.015 -0.999
outer loop
vertex -41.3 -34.4 -26.3
vertex -55.4 -32.5 -25.6
vertex -54.5 -2.2 -26.1
endloop
endfacet
facet normal -0.062 -0.015 -0.998
outer loop
vertex -54.5 -2.2 -26.1
vertex -55.4 -32.5 -25.6
vertex -63.4 1.4 -25.6
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex 63.4 0.2 -25.9
vertex 59.9 -22.1 -25.9
vertex 50.9 -17.8 -25.9
endloop
endfacet
facet normal -0.058 -0.006 -0.998
outer loop
vertex -54.5 -2.2 -26.1
vertex -63.4 1.4 -25.6
vertex -57.3 27.1 -26.1
endloop
endfacet
facet normal 0.015 -0.011 -1
outer loop
vertex 63.4 0.2 -25.9
vertex 50.9 -17.8 -25.9
vertex 52.2 12.6 -26.2
endloop
endfacet
facet normal 0.044 0.015 -0.999
outer loop
vertex 58.6 26.7 -25.7
vertex 63.4 0.2 -25.9
vertex 52.2 12.6 -26.2
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex -43.6 31.7 -26.1
vertex -54.5 -2.2 -26.1
vertex -57.3 27.1 -26.1
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex -43.6 31.7 -26.1
vertex -57.3 27.1 -26.1
vertex -42.5 47.6 -26.1
endloop
endfacet
facet normal 0.043 0.016 -0.999
outer loop
vertex 52.2 12.6 -26.2
vertex 38.1 38.2 -26.4
vertex 58.6 26.7 -25.7
endloop
endfacet
facet normal 0.004 0 -1
outer loop
vertex -17.9 51 -26
vertex -43.6 31.7 -26.1
vertex -42.5 47.6 -26.1
endloop
endfacet
facet normal 0.073 0.07 -0.995
outer loop
vertex 58.6 26.7 -25.7
vertex 38.1 38.2 -26.4
vertex 34.2 53.7 -25.6
endloop
endfacet
facet normal 0.027 0.058 -0.998
outer loop
vertex 34.2 53.7 -25.6
vertex 38.1 38.2 -26.4
vertex 12 52.1 -26.3
endloop
endfacet
facet normal 0.004 0 -1
outer loop
vertex -17.9 51 -26
vertex -42.5 47.6 -26.1
vertex 6.4 63.7 -25.9
endloop
endfacet
facet normal -0.011 0.029 -1
outer loop
vertex 12 52.1 -26.3
vertex -17.9 51 -26
vertex 6.4 63.7 -25.9
endloop
endfacet
facet normal 0.028 0.048 -0.998
outer loop
vertex 34.2 53.7 -25.6
vertex 12 52.1 -26.3
vertex 6.4 63.7 -25.9
endloop
endfacet
facet normal -0.078 0.248 -0.966
outer loop
vertex -42.5 47.6 -26.1
vertex -17.1 61.4 -24.6
vertex 6.4 63.7 -25.9
endloop
endfacet
facet normal 0.578 -0.816 -0.001
outer loop
vertex 44.8 -45.1 -0.3
vertex 28.1 -56.9 -26.1
vertex 44.9 -45 -24.8
endloop
endfacet
facet normal 0.984 0.178 0.004
outer loop
vertex 63.6 -1.5 0.2
vertex 63.4 0.2 -25.9
vertex 58.6 26.7 -25.7
endloop
endfacet
facet normal -0.291 -0.953 -0.08
outer loop
vertex -14.3 -62.2 0.3
vertex -34.3 -53.9 -25.7
vertex -1.5 -64 -24.7
endloop
endfacet
facet normal -0.417 -0.908 0.031
outer loop
vertex -34.3 -53.9 -25.7
vertex -14.3 -62.2 0.3
vertex -36.5 -52 0.4
endloop
endfacet
facet normal -0.712 -0.702 -0.009
outer loop
vertex -34.3 -53.9 -25.7
vertex -36.5 -52 0.4
vertex -55.4 -32.5 -25.6
endloop
endfacet
facet normal 0.817 -0.576 0.001
outer loop
vertex 57 -27.8 0.5
vertex 44.8 -45.1 -0.3
vertex 44.9 -45 -24.8
endloop
endfacet
facet normal 0.836 -0.549 -0.027
outer loop
vertex 59.9 -22.1 -25.9
vertex 57 -27.8 0.5
vertex 44.9 -45 -24.8
endloop
endfacet
facet normal -0.909 -0.413 0.052
outer loop
vertex -52.2 -36.3 0.4
vertex -62.1 -14.6 -0.4
vertex -55.4 -32.5 -25.6
endloop
endfacet
facet normal -0.969 -0.229 -0.095
outer loop
vertex -55.4 -32.5 -25.6
vertex -62.1 -14.6 -0.4
vertex -63.4 1.4 -25.6
endloop
endfacet
facet normal 0.988 -0.155 -0.018
outer loop
vertex 59.9 -22.1 -25.9
vertex 63.4 0.2 -25.9
vertex 63.6 -1.5 0.2
endloop
endfacet
facet normal -0.971 0.229 -0.075
outer loop
vertex -63.4 1.4 -25.6
vertex -61.1 19.7 0.5
vertex -57.3 27.1 -26.1
endloop
endfacet
facet normal -0.81 0.585 0.047
outer loop
vertex -42.5 47.6 -26.1
vertex -57.3 27.1 -26.1
vertex -61.1 19.7 0.5
endloop
endfacet
facet normal 0.739 0.668 -0.09
outer loop
vertex 34.2 53.7 -25.6
vertex 47.6 42.4 0.5
vertex 58.6 26.7 -25.7
endloop
endfacet
facet normal 0.338 0.938 -0.069
outer loop
vertex 6.4 63.7 -25.9
vertex 22.3 59.9 0.2
vertex 34.2 53.7 -25.6
endloop
endfacet
facet normal -0.1 0.993 -0.056
outer loop
vertex 6.4 63.7 -25.9
vertex -17.1 61.4 -24.6
vertex -8.4 63.7 0.4
endloop
endfacet
facet normal 0.123 0.99 0.069
outer loop
vertex 6.4 63.7 -25.9
vertex -8.4 63.7 0.4
vertex 22.3 59.9 0.2
endloop
endfacet
facet normal 0.027 -0.996 0.085
outer loop
vertex -1.5 -64 -24.7
vertex 18.7 -61.3 0.4
vertex -14.3 -62.2 0.3
endloop
endfacet
facet normal 0.229 -0.97 -0.08
outer loop
vertex -1.5 -64 -24.7
vertex 28.1 -56.9 -26.1
vertex 18.7 -61.3 0.4
endloop
endfacet
facet normal -0.477 0.879 -0.007
outer loop
vertex -41.8 48.2 0.4
vertex -17.1 61.4 -24.6
vertex -42.5 47.6 -26.1
endloop
endfacet
facet normal 0.528 -0.848 0.046
outer loop
vertex 44.8 -45.1 -0.3
vertex 18.7 -61.3 0.4
vertex 28.1 -56.9 -26.1
endloop
endfacet
facet normal 0.969 -0.242 0.054
outer loop
vertex 59.9 -22.1 -25.9
vertex 63.6 -1.5 0.2
vertex 57 -27.8 0.5
endloop
endfacet
facet normal -0.997 0.027 0.069
outer loop
vertex -62.1 -14.6 -0.4
vertex -61.1 19.7 0.5
vertex -63.4 1.4 -25.6
endloop
endfacet
facet normal 0.988 0.153 -0.024
outer loop
vertex 63.6 -1.5 0.2
vertex 58.6 26.7 -25.7
vertex 60.2 20.5 0.3
endloop
endfacet
facet normal 0.865 0.497 0.065
outer loop
vertex 60.2 20.5 0.3
vertex 58.6 26.7 -25.7
vertex 47.6 42.4 0.5
endloop
endfacet
facet normal -0.42 0.905 0.063
outer loop
vertex -17.1 61.4 -24.6
vertex -41.8 48.2 0.4
vertex -8.4 63.7 0.4
endloop
endfacet
facet normal -0.707 -0.707 -0.016
outer loop
vertex -55.4 -32.5 -25.6
vertex -36.5 -52 0.4
vertex -52.2 -36.3 0.4
endloop
endfacet
facet normal -0.828 0.561 0.009
outer loop
vertex -42.5 47.6 -26.1
vertex -61.1 19.7 0.5
vertex -41.8 48.2 0.4
endloop
endfacet
facet normal 0.567 0.821 0.064
outer loop
vertex 34.2 53.7 -25.6
vertex 22.3 59.9 0.2
vertex 47.6 42.4 0.5
endloop
endfacet
facet normal -0.003 -0.015 1
outer loop
vertex 18.7 -61.3 0.4
vertex -36.5 -52 0.4
vertex -14.3 -62.2 0.3
endloop
endfacet
facet normal 0 -0.001 1
outer loop
vertex 18.7 -61.3 0.4
vertex -61.1 19.7 0.5
vertex -36.5 -52 0.4
endloop
endfacet
facet normal -0.001 -0.002 1
outer loop
vertex 57 -27.8 0.5
vertex -61.1 19.7 0.5
vertex 18.7 -61.3 0.4
endloop
endfacet
facet normal 0.098 -0.115 0.989
outer loop
vertex 44.8 -45.1 -0.3
vertex 57 -27.8 0.5
vertex 18.7 -61.3 0.4
endloop
endfacet
facet normal -0.002 -0.002 1
outer loop
vertex -36.5 -52 0.4
vertex -61.1 19.7 0.5
vertex -52.2 -36.3 0.4
endloop
endfacet
facet normal -0.129 -0.022 0.991
outer loop
vertex -52.2 -36.3 0.4
vertex -61.1 19.7 0.5
vertex -62.1 -14.6 -0.4
endloop
endfacet
facet normal 0.03 0.004 1
outer loop
vertex 57 -27.8 0.5
vertex 63.6 -1.5 0.2
vertex 47.6 42.4 0.5
endloop
endfacet
facet normal 0 0 1
outer loop
vertex 57 -27.8 0.5
vertex 47.6 42.4 0.5
vertex -61.1 19.7 0.5
endloop
endfacet
facet normal 0.011 -0.003 1
outer loop
vertex 63.6 -1.5 0.2
vertex 60.2 20.5 0.3
vertex 47.6 42.4 0.5
endloop
endfacet
facet normal -0.001 0.003 1
outer loop
vertex 47.6 42.4 0.5
vertex -8.4 63.7 0.4
vertex -61.1 19.7 0.5
endloop
endfacet
facet normal -0.002 0.005 1
outer loop
vertex -8.4 63.7 0.4
vertex -41.8 48.2 0.4
vertex -61.1 19.7 0.5
endloop
endfacet
facet normal 0.011 0.032 0.999
outer loop
vertex 47.6 42.4 0.5
vertex 22.3 59.9 0.2
vertex -8.4 63.7 0.4
endloop
endfacet
facet normal 0.859 -0.34 0.383
outer loop
vertex 58.8 0 -26.8
vertex 53.5 -16.1 -29.2
vertex 99.5 0 -118.2
endloop
endfacet
facet normal 0.859 -0.34 0.383
outer loop
vertex 99.5 0 -118.2
vertex 53.5 -16.1 -29.2
vertex 94.2 -16.1 -120.6
endloop
endfacet
facet normal 0.456 -0.867 0.203
outer loop
vertex 53.5 -16.1 -29.2
vertex 40 -24.6 -35.2
vertex 94.2 -16.1 -120.6
endloop
endfacet
facet normal 0.456 -0.867 0.203
outer loop
vertex 94.2 -16.1 -120.6
vertex 40 -24.6 -35.2
vertex 80.7 -24.6 -126.6
endloop
endfacet
facet normal -0.404 -0.003 0.915
outer loop
vertex 58.8 0 -26.8
vertex 40 -24.6 -35.2
vertex 53.5 -16.1 -29.2
endloop
endfacet
facet normal 0.404 0.003 -0.915
outer loop
vertex 99.5 0 -118.2
vertex 94.2 -16.1 -120.6
vertex 80.7 -24.6 -126.6
endloop
endfacet
facet normal -0.155 -0.986 -0.069
outer loop
vertex 40 -24.6 -35.2
vertex 24.6 -21.7 -42.1
vertex 80.7 -24.6 -126.6
endloop
endfacet
facet normal -0.155 -0.985 -0.069
outer loop
vertex 80.7 -24.6 -126.6
vertex 24.6 -21.7 -42.1
vertex 65.3 -21.7 -133.4
endloop
endfacet
facet normal -0.409 0.001 0.913
outer loop
vertex 58.8 0 -26.8
vertex 24.6 -21.7 -42.1
vertex 40 -24.6 -35.2
endloop
endfacet
facet normal 0.404 0.003 -0.915
outer loop
vertex 99.5 0 -118.2
vertex 80.7 -24.6 -126.6
vertex 65.3 -21.7 -133.4
endloop
endfacet
facet normal -0.699 -0.644 -0.312
outer loop
vertex 24.6 -21.7 -42.1
vertex 14.5 -8.6 -46.5
vertex 65.3 -21.7 -133.4
endloop
endfacet
facet normal -0.698 -0.645 -0.311
outer loop
vertex 65.3 -21.7 -133.4
vertex 14.5 -8.6 -46.5
vertex 55.2 -8.6 -137.9
endloop
endfacet
facet normal -0.405 -0.006 0.914
outer loop
vertex 58.8 0 -26.8
vertex 14.5 -8.6 -46.5
vertex 24.6 -21.7 -42.1
endloop
endfacet
facet normal 0.406 -0.001 -0.914
outer loop
vertex 99.5 0 -118.2
vertex 65.3 -21.7 -133.4
vertex 55.2 -8.6 -137.9
endloop
endfacet
facet normal -0.914 0 -0.407
outer loop
vertex 14.5 -8.6 -46.5
vertex 14.5 8.6 -46.5
vertex 55.2 -8.6 -137.9
endloop
endfacet
facet normal -0.914 0 -0.407
outer loop
vertex 55.2 -8.6 -137.9
vertex 14.5 8.6 -46.5
vertex 55.2 8.6 -137.9
endloop
endfacet
facet normal -0.406 0 0.914
outer loop
vertex 58.8 0 -26.8
vertex 14.5 8.6 -46.5
vertex 14.5 -8.6 -46.5
endloop
endfacet
facet normal 0.406 0 -0.914
outer loop
vertex 99.5 0 -118.2
vertex 55.2 -8.6 -137.9
vertex 55.2 8.6 -137.9
endloop
endfacet
facet normal -0.699 0.644 -0.311
outer loop
vertex 14.5 8.6 -46.5
vertex 24.6 21.7 -42.1
vertex 55.2 8.6 -137.9
endloop
endfacet
facet normal -0.698 0.645 -0.311
outer loop
vertex 55.2 8.6 -137.9
vertex 24.6 21.7 -42.1
vertex 65.3 21.7 -133.4
endloop
endfacet
facet normal -0.405 0.006 0.914
outer loop
vertex 58.8 0 -26.8
vertex 24.6 21.7 -42.1
vertex 14.5 8.6 -46.5
endloop
endfacet
facet normal 0.406 0.001 -0.914
outer loop
vertex 99.5 0 -118.2
vertex 55.2 8.6 -137.9
vertex 65.3 21.7 -133.4
endloop
endfacet
facet normal -0.155 0.986 -0.069
outer loop
vertex 24.6 21.7 -42.1
vertex 40 24.6 -35.2
vertex 65.3 21.7 -133.4
endloop
endfacet
facet normal -0.155 0.985 -0.069
outer loop
vertex 65.3 21.7 -133.4
vertex 40 24.6 -35.2
vertex 80.7 24.6 -126.6
endloop
endfacet
facet normal -0.409 -0.001 0.913
outer loop
vertex 58.8 0 -26.8
vertex 40 24.6 -35.2
vertex 24.6 21.7 -42.1
endloop
endfacet
facet normal 0.404 -0.003 -0.915
outer loop
vertex 99.5 0 -118.2
vertex 65.3 21.7 -133.4
vertex 80.7 24.6 -126.6
endloop
endfacet
facet normal 0.456 0.867 0.203
outer loop
vertex 40 24.6 -35.2
vertex 53.5 16.1 -29.2
vertex 80.7 24.6 -126.6
endloop
endfacet
facet normal 0.456 0.867 0.203
outer loop
vertex 80.7 24.6 -126.6
vertex 53.5 16.1 -29.2
vertex 94.2 16.1 -120.6
endloop
endfacet
facet normal -0.404 0.003 0.915
outer loop
vertex 58.8 0 -26.8
vertex 53.5 16.1 -29.2
vertex 40 24.6 -35.2
endloop
endfacet
facet normal 0.404 -0.003 -0.915
outer loop
vertex 99.5 0 -118.2
vertex 80.7 24.6 -126.6
vertex 94.2 16.1 -120.6
endloop
endfacet
facet normal 0.859 0.34 0.383
outer loop
vertex 53.5 16.1 -29.2
vertex 58.8 0 -26.8
vertex 94.2 16.1 -120.6
endloop
endfacet
facet normal 0.859 0.34 0.383
outer loop
vertex 94.2 16.1 -120.6
vertex 58.8 0 -26.8
vertex 99.5 0 -118.2
endloop
endfacet
facet normal 0.893 -0.317 -0.32
outer loop
vertex 6.4 31.2 -42.4
vertex -0.5 16.1 -46.7
vertex -13.9 66.4 -133.8
endloop
endfacet
facet normal 0.889 -0.324 -0.324
outer loop
vertex -13.9 66.4 -133.8
vertex -0.5 16.1 -46.7
vertex -20.9 51.4 -138
endloop
endfacet
facet normal 0.421 -0.81 -0.407
outer loop
vertex -0.5 16.1 -46.7
vertex -15.6 8.1 -46.4
vertex -20.9 51.4 -138
endloop
endfacet
facet normal 0.423 -0.809 -0.407
outer loop
vertex -20.9 51.4 -138
vertex -15.6 8.1 -46.4
vertex -36 43.4 -137.8
endloop
endfacet
facet normal 0.206 -0.354 0.912
outer loop
vertex 6.4 31.2 -42.4
vertex -15.6 8.1 -46.4
vertex -0.5 16.1 -46.7
endloop
endfacet
facet normal -0.197 0.348 -0.916
outer loop
vertex -13.9 66.4 -133.8
vertex -20.9 51.4 -138
vertex -36 43.4 -137.8
endloop
endfacet
facet normal -0.245 -0.922 -0.301
outer loop
vertex -15.6 8.1 -46.4
vertex -31.9 10.9 -41.7
vertex -36 43.4 -137.8
endloop
endfacet
facet normal -0.241 -0.922 -0.302
outer loop
vertex -36 43.4 -137.8
vertex -31.9 10.9 -41.7
vertex -52.2 46.1 -133.1
endloop
endfacet
facet normal 0.203 -0.352 0.914
outer loop
vertex 6.4 31.2 -42.4
vertex -31.9 10.9 -41.7
vertex -15.6 8.1 -46.4
endloop
endfacet
facet normal -0.205 0.356 -0.912
outer loop
vertex -13.9 66.4 -133.8
vertex -36 43.4 -137.8
vertex -52.2 46.1 -133.1
endloop
endfacet
facet normal -0.798 -0.6 -0.054
outer loop
vertex -31.9 10.9 -41.7
vertex -41.6 23.2 -34.8
vertex -52.2 46.1 -133.1
endloop
endfacet
facet normal -0.798 -0.6 -0.054
outer loop
vertex -52.2 46.1 -133.1
vertex -41.6 23.2 -34.8
vertex -61.9 58.4 -126.2
endloop
endfacet
facet normal 0.203 -0.352 0.914
outer loop
vertex 6.4 31.2 -42.4
vertex -41.6 23.2 -34.8
vertex -31.9 10.9 -41.7
endloop
endfacet
facet normal -0.203 0.352 -0.914
outer loop
vertex -13.9 66.4 -133.8
vertex -52.2 46.1 -133.1
vertex -61.9 58.4 -126.2
endloop
endfacet
facet normal -0.976 -0.001 0.217
outer loop
vertex -41.6 23.2 -34.8
vertex -40.3 39.2 -28.9
vertex -61.9 58.4 -126.2
endloop
endfacet
facet normal -0.976 -0.001 0.217
outer loop
vertex -61.9 58.4 -126.2
vertex -40.3 39.2 -28.9
vertex -60.6 74.4 -120.3
endloop
endfacet
facet normal 0.203 -0.353 0.913
outer loop
vertex 6.4 31.2 -42.4
vertex -40.3 39.2 -28.9
vertex -41.6 23.2 -34.8
endloop
endfacet
facet normal -0.203 0.353 -0.913
outer loop
vertex -13.9 66.4 -133.8
vertex -61.9 58.4 -126.2
vertex -60.6 74.4 -120.3
endloop
endfacet
facet normal -0.695 0.606 0.388
outer loop
vertex -40.3 39.2 -28.9
vertex -28.5 51.4 -26.8
vertex -60.6 74.4 -120.3
endloop
endfacet
facet normal -0.7 0.6 0.388
outer loop
vertex -60.6 74.4 -120.3
vertex -28.5 51.4 -26.8
vertex -48.9 86.7 -118.2
endloop
endfacet
facet normal 0.203 -0.354 0.913
outer loop
vertex 6.4 31.2 -42.4
vertex -28.5 51.4 -26.8
vertex -40.3 39.2 -28.9
endloop
endfacet
facet normal -0.204 0.35 -0.914
outer loop
vertex -13.9 66.4 -133.8
vertex -60.6 74.4 -120.3
vertex -48.9 86.7 -118.2
endloop
endfacet
facet normal -0.094 0.921 0.377
outer loop
vertex -28.5 51.4 -26.8
vertex -11.9 54.2 -29.5
vertex -48.9 86.7 -118.2
endloop
endfacet
facet normal -0.096 0.921 0.377
outer loop
vertex -48.9 86.7 -118.2
vertex -11.9 54.2 -29.5
vertex -32.2 89.5 -120.8
endloop
endfacet
facet normal 0.207 -0.348 0.914
outer loop
vertex 6.4 31.2 -42.4
vertex -11.9 54.2 -29.5
vertex -28.5 51.4 -26.8
endloop
endfacet
facet normal -0.202 0.354 -0.913
outer loop
vertex -13.9 66.4 -133.8
vertex -48.9 86.7 -118.2
vertex -32.2 89.5 -120.8
endloop
endfacet
facet normal 0.554 0.811 0.19
outer loop
vertex -11.9 54.2 -29.5
vertex 1.9 46.2 -35.6
vertex -32.2 89.5 -120.8
endloop
endfacet
facet normal 0.555 0.81 0.19
outer loop
vertex -32.2 89.5 -120.8
vertex 1.9 46.2 -35.6
vertex -18.4 81.5 -127
endloop
endfacet
facet normal 0.198 -0.355 0.914
outer loop
vertex 6.4 31.2 -42.4
vertex 1.9 46.2 -35.6
vertex -11.9 54.2 -29.5
endloop
endfacet
facet normal -0.208 0.349 -0.914
outer loop
vertex -13.9 66.4 -133.8
vertex -32.2 89.5 -120.8
vertex -18.4 81.5 -127
endloop
endfacet
facet normal 0.943 0.322 -0.085
outer loop
vertex 1.9 46.2 -35.6
vertex 6.4 31.2 -42.4
vertex -18.4 81.5 -127
endloop
endfacet
facet normal 0.943 0.32 -0.086
outer loop
vertex -18.4 81.5 -127
vertex 6.4 31.2 -42.4
vertex -13.9 66.4 -133.8
endloop
endfacet
facet normal 0.943 -0.322 -0.086
outer loop
vertex 6.4 -31.2 -42.4
vertex 1.9 -46.2 -35.6
vertex -13.9 -66.4 -133.8
endloop
endfacet
facet normal 0.944 -0.32 -0.086
outer loop
vertex -13.9 -66.4 -133.8
vertex 1.9 -46.2 -35.6
vertex -18.4 -81.5 -127
endloop
endfacet
facet normal 0.554 -0.811 0.19
outer loop
vertex 1.9 -46.2 -35.6
vertex -11.9 -54.2 -29.5
vertex -18.4 -81.5 -127
endloop
endfacet
facet normal 0.555 -0.81 0.19
outer loop
vertex -18.4 -81.5 -127
vertex -11.9 -54.2 -29.5
vertex -32.2 -89.5 -120.8
endloop
endfacet
facet normal 0.198 0.355 0.914
outer loop
vertex 6.4 -31.2 -42.4
vertex -11.9 -54.2 -29.5
vertex 1.9 -46.2 -35.6
endloop
endfacet
facet normal -0.208 -0.349 -0.914
outer loop
vertex -13.9 -66.4 -133.8
vertex -18.4 -81.5 -127
vertex -32.2 -89.5 -120.8
endloop
endfacet
facet normal -0.094 -0.921 0.377
outer loop
vertex -11.9 -54.2 -29.5
vertex -28.5 -51.4 -26.8
vertex -32.2 -89.5 -120.8
endloop
endfacet
facet normal -0.096 -0.921 0.377
outer loop
vertex -32.2 -89.5 -120.8
vertex -28.5 -51.4 -26.8
vertex -48.9 -86.7 -118.2
endloop
endfacet
facet normal 0.207 0.348 0.914
outer loop
vertex 6.4 -31.2 -42.4
vertex -28.5 -51.4 -26.8
vertex -11.9 -54.2 -29.5
endloop
endfacet
facet normal -0.202 -0.354 -0.913
outer loop
vertex -13.9 -66.4 -133.8
vertex -32.2 -89.5 -120.8
vertex -48.9 -86.7 -118.2
endloop
endfacet
facet normal -0.695 -0.605 0.389
outer loop
vertex -28.5 -51.4 -26.8
vertex -40.3 -39.2 -28.9
vertex -48.9 -86.7 -118.2
endloop
endfacet
facet normal -0.7 -0.6 0.387
outer loop
vertex -48.9 -86.7 -118.2
vertex -40.3 -39.2 -28.9
vertex -60.6 -74.4 -120.3
endloop
endfacet
facet normal 0.203 0.354 0.913
outer loop
vertex 6.4 -31.2 -42.4
vertex -40.3 -39.2 -28.9
vertex -28.5 -51.4 -26.8
endloop
endfacet
facet normal -0.204 -0.35 -0.914
outer loop
vertex -13.9 -66.4 -133.8
vertex -48.9 -86.7 -118.2
vertex -60.6 -74.4 -120.3
endloop
endfacet
facet normal -0.976 0.001 0.217
outer loop
vertex -40.3 -39.2 -28.9
vertex -41.6 -23.2 -34.8
vertex -60.6 -74.4 -120.3
endloop
endfacet
facet normal -0.976 0.001 0.217
outer loop
vertex -60.6 -74.4 -120.3
vertex -41.6 -23.2 -34.8
vertex -61.9 -58.4 -126.2
endloop
endfacet
facet normal 0.203 0.353 0.913
outer loop
vertex 6.4 -31.2 -42.4
vertex -41.6 -23.2 -34.8
vertex -40.3 -39.2 -28.9
endloop
endfacet
facet normal -0.203 -0.353 -0.913
outer loop
vertex -13.9 -66.4 -133.8
vertex -60.6 -74.4 -120.3
vertex -61.9 -58.4 -126.2
endloop
endfacet
facet normal -0.798 0.6 -0.054
outer loop
vertex -41.6 -23.2 -34.8
vertex -31.9 -10.9 -41.7
vertex -61.9 -58.4 -126.2
endloop
endfacet
facet normal -0.798 0.6 -0.054
outer loop
vertex -61.9 -58.4 -126.2
vertex -31.9 -10.9 -41.7
vertex -52.2 -46.1 -133.1
endloop
endfacet
facet normal 0.203 0.352 0.914
outer loop
vertex 6.4 -31.2 -42.4
vertex -31.9 -10.9 -41.7
vertex -41.6 -23.2 -34.8
endloop
endfacet
facet normal -0.203 -0.352 -0.914
outer loop
vertex -13.9 -66.4 -133.8
vertex -61.9 -58.4 -126.2
vertex -52.2 -46.1 -133.1
endloop
endfacet
facet normal -0.245 0.922 -0.301
outer loop
vertex -31.9 -10.9 -41.7
vertex -15.6 -8.1 -46.4
vertex -52.2 -46.1 -133.1
endloop
endfacet
facet normal -0.241 0.922 -0.302
outer loop
vertex -52.2 -46.1 -133.1
vertex -15.6 -8.1 -46.4
vertex -36 -43.4 -137.8
endloop
endfacet
facet normal 0.203 0.352 0.914
outer loop
vertex 6.4 -31.2 -42.4
vertex -15.6 -8.1 -46.4
vertex -31.9 -10.9 -41.7
endloop
endfacet
facet normal -0.205 -0.356 -0.912
outer loop
vertex -13.9 -66.4 -133.8
vertex -52.2 -46.1 -133.1
vertex -36 -43.4 -137.8
endloop
endfacet
facet normal 0.421 0.81 -0.407
outer loop
vertex -15.6 -8.1 -46.4
vertex -0.5 -16.1 -46.7
vertex -36 -43.4 -137.8
endloop
endfacet
facet normal 0.423 0.809 -0.407
outer loop
vertex -36 -43.4 -137.8
vertex -0.5 -16.1 -46.7
vertex -20.9 -51.4 -138
endloop
endfacet
facet normal 0.206 0.354 0.912
outer loop
vertex 6.4 -31.2 -42.4
vertex -0.5 -16.1 -46.7
vertex -15.6 -8.1 -46.4
endloop
endfacet
facet normal -0.197 -0.348 -0.916
outer loop
vertex -13.9 -66.4 -133.8
vertex -36 -43.4 -137.8
vertex -20.9 -51.4 -138
endloop
endfacet
facet normal 0.892 0.316 -0.322
outer loop
vertex -0.5 -16.1 -46.7
vertex 6.4 -31.2 -42.4
vertex -20.9 -51.4 -138
endloop
endfacet
facet normal 0.889 0.325 -0.323
outer loop
vertex -20.9 -51.4 -138
vertex 6.4 -31.2 -42.4
vertex -13.9 -66.4 -133.8
endloop
endfacet
facet normal 0.716 -0.372 0.591
outer loop
vertex 96.9 0 139.7
vertex 94.9 -6.4 138.1
vertex 219.9 0 -9.3
endloop
endfacet
facet normal 0.716 -0.372 0.591
outer loop
vertex 219.9 0 -9.3
vertex 94.9 -6.4 138.1
vertex 217.9 -6.4 -10.9
endloop
endfacet
facet normal 0.291 -0.926 0.24
outer loop
vertex 94.9 -6.4 138.1
vertex 90 -9 134
vertex 217.9 -6.4 -10.9
endloop
endfacet
facet normal 0.291 -0.926 0.24
outer loop
vertex 217.9 -6.4 -10.9
vertex 90 -9 134
vertex 213 -9 -15
endloop
endfacet
facet normal -0.645 0.011 0.764
outer loop
vertex 96.9 0 139.7
vertex 90 -9 134
vertex 94.9 -6.4 138.1
endloop
endfacet
facet normal 0.645 -0.011 -0.764
outer loop
vertex 219.9 0 -9.3
vertex 217.9 -6.4 -10.9
vertex 213 -9 -15
endloop
endfacet
facet normal -0.291 -0.926 -0.24
outer loop
vertex 90 -9 134
vertex 85.1 -6.4 129.9
vertex 213 -9 -15
endloop
endfacet
facet normal -0.291 -0.926 -0.24
outer loop
vertex 213 -9 -15
vertex 85.1 -6.4 129.9
vertex 208.1 -6.4 -19.1
endloop
endfacet
facet normal -0.64 0.004 0.768
outer loop
vertex 96.9 0 139.7
vertex 85.1 -6.4 129.9
vertex 90 -9 134
endloop
endfacet
facet normal 0.64 -0.004 -0.768
outer loop
vertex 219.9 0 -9.3
vertex 213 -9 -15
vertex 208.1 -6.4 -19.1
endloop
endfacet
facet normal -0.716 -0.372 -0.591
outer loop
vertex 85.1 -6.4 129.9
vertex 83.1 0 128.3
vertex 208.1 -6.4 -19.1
endloop
endfacet
facet normal -0.716 -0.372 -0.591
outer loop
vertex 208.1 -6.4 -19.1
vertex 83.1 0 128.3
vertex 206.1 0 -20.7
endloop
endfacet
facet normal -0.637 -0.006 0.771
outer loop
vertex 96.9 0 139.7
vertex 83.1 0 128.3
vertex 85.1 -6.4 129.9
endloop
endfacet
facet normal 0.637 0.006 -0.771
outer loop
vertex 219.9 0 -9.3
vertex 208.1 -6.4 -19.1
vertex 206.1 0 -20.7
endloop
endfacet
facet normal -0.716 0.372 -0.591
outer loop
vertex 83.1 0 128.3
vertex 85.1 6.4 129.9
vertex 206.1 0 -20.7
endloop
endfacet
facet normal -0.716 0.372 -0.591
outer loop
vertex 206.1 0 -20.7
vertex 85.1 6.4 129.9
vertex 208.1 6.4 -19.1
endloop
endfacet
facet normal -0.637 0.006 0.771
outer loop
vertex 96.9 0 139.7
vertex 85.1 6.4 129.9
vertex 83.1 0 128.3
endloop
endfacet
facet normal 0.637 -0.006 -0.771
outer loop
vertex 219.9 0 -9.3
vertex 206.1 0 -20.7
vertex 208.1 6.4 -19.1
endloop
endfacet
facet normal -0.291 0.926 -0.24
outer loop
vertex 85.1 6.4 129.9
vertex 90 9 134
vertex 208.1 6.4 -19.1
endloop
endfacet
facet normal -0.291 0.926 -0.24
outer loop
vertex 208.1 6.4 -19.1
vertex 90 9 134
vertex 213 9 -15
endloop
endfacet
facet normal -0.64 -0.004 0.768
outer loop
vertex 96.9 0 139.7
vertex 90 9 134
vertex 85.1 6.4 129.9
endloop
endfacet
facet normal 0.64 0.004 -0.768
outer loop
vertex 219.9 0 -9.3
vertex 208.1 6.4 -19.1
vertex 213 9 -15
endloop
endfacet
facet normal 0.291 0.926 0.24
outer loop
vertex 90 9 134
vertex 94.9 6.4 138.1
vertex 213 9 -15
endloop
endfacet
facet normal 0.291 0.926 0.24
outer loop
vertex 213 9 -15
vertex 94.9 6.4 138.1
vertex 217.9 6.4 -10.9
endloop
endfacet
facet normal -0.645 -0.011 0.764
outer loop
vertex 96.9 0 139.7
vertex 94.9 6.4 138.1
vertex 90 9 134
endloop
endfacet
facet normal 0.645 0.011 -0.764
outer loop
vertex 219.9 0 -9.3
vertex 213 9 -15
vertex 217.9 6.4 -10.9
endloop
endfacet
facet normal 0.716 0.372 0.591
outer loop
vertex 94.9 6.4 138.1
vertex 96.9 0 139.7
vertex 217.9 6.4 -10.9
endloop
endfacet
facet normal 0.716 0.372 0.591
outer loop
vertex 217.9 6.4 -10.9
vertex 96.9 0 139.7
vertex 219.9 0 -9.3
endloop
endfacet
facet normal 0.766 -0.195 0.612
outer loop
vertex 209.7 0 73.7
vertex 206.4 -21.4 71
vertex 245.9 0 28.4
endloop
endfacet
facet normal 0.766 -0.195 0.612
outer loop
vertex 245.9 0 28.4
vertex 206.4 -21.4 71
vertex 242.6 -21.4 25.7
endloop
endfacet
facet normal 0.649 -0.556 0.519
outer loop
vertex 206.4 -21.4 71
vertex 196.9 -39.6 63.4
vertex 242.6 -21.4 25.7
endloop
endfacet
facet normal 0.649 -0.556 0.519
outer loop
vertex 242.6 -21.4 25.7
vertex 196.9 -39.6 63.4
vertex 233.1 -39.6 18.1
endloop
endfacet
facet normal -0.621 -0.003 0.784
outer loop
vertex 209.7 0 73.7
vertex 196.9 -39.6 63.4
vertex 206.4 -21.4 71
endloop
endfacet
facet normal 0.621 0.003 -0.784
outer loop
vertex 245.9 0 28.4
vertex 242.6 -21.4 25.7
vertex 233.1 -39.6 18.1
endloop
endfacet
facet normal 0.433 -0.832 0.346
outer loop
vertex 196.9 -39.6 63.4
vertex 182.7 -51.7 52.1
vertex 233.1 -39.6 18.1
endloop
endfacet
facet normal 0.434 -0.831 0.348
outer loop
vertex 233.1 -39.6 18.1
vertex 182.7 -51.7 52.1
vertex 219 -51.7 6.8
endloop
endfacet
facet normal -0.621 -0.003 0.784
outer loop
vertex 209.7 0 73.7
vertex 182.7 -51.7 52.1
vertex 196.9 -39.6 63.4
endloop
endfacet
facet normal 0.625 0.001 -0.781
outer loop
vertex 245.9 0 28.4
vertex 233.1 -39.6 18.1
vertex 219 -51.7 6.8
endloop
endfacet
facet normal 0.154 -0.98 0.123
outer loop
vertex 182.7 -51.7 52.1
vertex 166 -56 38.7
vertex 219 -51.7 6.8
endloop
endfacet
facet normal 0.153 -0.981 0.122
outer loop
vertex 219 -51.7 6.8
vertex 166 -56 38.7
vertex 202.2 -56 -6.6
endloop
endfacet
facet normal -0.626 0.001 0.78
outer loop
vertex 209.7 0 73.7
vertex 166 -56 38.7
vertex 182.7 -51.7 52.1
endloop
endfacet
facet normal 0.623 0.003 -0.782
outer loop
vertex 245.9 0 28.4
vertex 219 -51.7 6.8
vertex 202.2 -56 -6.6
endloop
endfacet
facet normal -0.153 -0.981 -0.122
outer loop
vertex 166 -56 38.7
vertex 149.2 -51.7 25.3
vertex 202.2 -56 -6.6
endloop
endfacet
facet normal -0.154 -0.98 -0.123
outer loop
vertex 202.2 -56 -6.6
vertex 149.2 -51.7 25.3
vertex 185.5 -51.7 -20
endloop
endfacet
facet normal -0.624 -0.002 0.782
outer loop
vertex 209.7 0 73.7
vertex 149.2 -51.7 25.3
vertex 166 -56 38.7
endloop
endfacet
facet normal 0.626 -0.001 -0.78
outer loop
vertex 245.9 0 28.4
vertex 202.2 -56 -6.6
vertex 185.5 -51.7 -20
endloop
endfacet
facet normal -0.433 -0.832 -0.347
outer loop
vertex 149.2 -51.7 25.3
vertex 135.1 -39.6 13.9
vertex 185.5 -51.7 -20
endloop
endfacet
facet normal -0.432 -0.833 -0.345
outer loop
vertex 185.5 -51.7 -20
vertex 135.1 -39.6 13.9
vertex 171.3 -39.6 -31.4
endloop
endfacet
facet normal -0.627 0.004 0.779
outer loop
vertex 209.7 0 73.7
vertex 135.1 -39.6 13.9
vertex 149.2 -51.7 25.3
endloop
endfacet
facet normal 0.626 -0.001 -0.78
outer loop
vertex 245.9 0 28.4
vertex 185.5 -51.7 -20
vertex 171.3 -39.6 -31.4
endloop
endfacet
facet normal -0.65 -0.554 -0.52
outer loop
vertex 135.1 -39.6 13.9
vertex 125.6 -21.4 6.4
vertex 171.3 -39.6 -31.4
endloop
endfacet
facet normal -0.65 -0.554 -0.52
outer loop
vertex 171.3 -39.6 -31.4
vertex 125.6 -21.4 6.4
vertex 161.8 -21.4 -38.9
endloop
endfacet
facet normal -0.624 -0.004 0.781
outer loop
vertex 209.7 0 73.7
vertex 125.6 -21.4 6.4
vertex 135.1 -39.6 13.9
endloop
endfacet
facet normal 0.624 0.004 -0.781
outer loop
vertex 245.9 0 28.4
vertex 171.3 -39.6 -31.4
vertex 161.8 -21.4 -38.9
endloop
endfacet
facet normal -0.766 -0.195 -0.612
outer loop
vertex 125.6 -21.4 6.4
vertex 122.3 0 3.7
vertex 161.8 -21.4 -38.9
endloop
endfacet
facet normal -0.766 -0.195 -0.612
outer loop
vertex 161.8 -21.4 -38.9
vertex 122.3 0 3.7
vertex 158.5 0 -41.6
endloop
endfacet
facet normal -0.625 0.002 0.781
outer loop
vertex 209.7 0 73.7
vertex 122.3 0 3.7
vertex 125.6 -21.4 6.4
endloop
endfacet
facet normal 0.625 -0.002 -0.781
outer loop
vertex 245.9 0 28.4
vertex 161.8 -21.4 -38.9
vertex 158.5 0 -41.6
endloop
endfacet
facet normal -0.766 0.195 -0.612
outer loop
vertex 122.3 0 3.7
vertex 125.6 21.4 6.4
vertex 158.5 0 -41.6
endloop
endfacet
facet normal -0.766 0.195 -0.612
outer loop
vertex 158.5 0 -41.6
vertex 125.6 21.4 6.4
vertex 161.8 21.4 -38.9
endloop
endfacet
facet normal -0.625 -0.002 0.781
outer loop
vertex 209.7 0 73.7
vertex 125.6 21.4 6.4
vertex 122.3 0 3.7
endloop
endfacet
facet normal 0.625 0.002 -0.781
outer loop
vertex 245.9 0 28.4
vertex 158.5 0 -41.6
vertex 161.8 21.4 -38.9
endloop
endfacet
facet normal -0.65 0.554 -0.52
outer loop
vertex 125.6 21.4 6.4
vertex 135.1 39.6 13.9
vertex 161.8 21.4 -38.9
endloop
endfacet
facet normal -0.65 0.554 -0.52
outer loop
vertex 161.8 21.4 -38.9
vertex 135.1 39.6 13.9
vertex 171.3 39.6 -31.4
endloop
endfacet
facet normal -0.624 0.004 0.781
outer loop
vertex 209.7 0 73.7
vertex 135.1 39.6 13.9
vertex 125.6 21.4 6.4
endloop
endfacet
facet normal 0.624 -0.004 -0.781
outer loop
vertex 245.9 0 28.4
vertex 161.8 21.4 -38.9
vertex 171.3 39.6 -31.4
endloop
endfacet
facet normal -0.434 0.832 -0.347
outer loop
vertex 135.1 39.6 13.9
vertex 149.2 51.7 25.3
vertex 171.3 39.6 -31.4
endloop
endfacet
facet normal -0.432 0.833 -0.346
outer loop
vertex 171.3 39.6 -31.4
vertex 149.2 51.7 25.3
vertex 185.5 51.7 -20
endloop
endfacet
facet normal -0.627 -0.004 0.779
outer loop
vertex 209.7 0 73.7
vertex 149.2 51.7 25.3
vertex 135.1 39.6 13.9
endloop
endfacet
facet normal 0.626 0.001 -0.78
outer loop
vertex 245.9 0 28.4
vertex 171.3 39.6 -31.4
vertex 185.5 51.7 -20
endloop
endfacet
facet normal -0.153 0.981 -0.123
outer loop
vertex 149.2 51.7 25.3
vertex 166 56 38.7
vertex 185.5 51.7 -20
endloop
endfacet
facet normal -0.154 0.98 -0.123
outer loop
vertex 185.5 51.7 -20
vertex 166 56 38.7
vertex 202.2 56 -6.6
endloop
endfacet
facet normal -0.624 0.002 0.782
outer loop
vertex 209.7 0 73.7
vertex 166 56 38.7
vertex 149.2 51.7 25.3
endloop
endfacet
facet normal 0.626 0.001 -0.78
outer loop
vertex 245.9 0 28.4
vertex 185.5 51.7 -20
vertex 202.2 56 -6.6
endloop
endfacet
facet normal 0.154 0.98 0.123
outer loop
vertex 166 56 38.7
vertex 182.7 51.7 52.1
vertex 202.2 56 -6.6
endloop
endfacet
facet normal 0.153 0.981 0.123
outer loop
vertex 202.2 56 -6.6
vertex 182.7 51.7 52.1
vertex 219 51.7 6.8
endloop
endfacet
facet normal -0.626 -0.001 0.78
outer loop
vertex 209.7 0 73.7
vertex 182.7 51.7 52.1
vertex 166 56 38.7
endloop
endfacet
facet normal 0.623 -0.003 -0.782
outer loop
vertex 245.9 0 28.4
vertex 202.2 56 -6.6
vertex 219 51.7 6.8
endloop
endfacet
facet normal 0.433 0.832 0.347
outer loop
vertex 182.7 51.7 52.1
vertex 196.9 39.6 63.4
vertex 219 51.7 6.8
endloop
endfacet
facet normal 0.435 0.831 0.347
outer loop
vertex 219 51.7 6.8
vertex 196.9 39.6 63.4
vertex 233.1 39.6 18.1
endloop
endfacet
facet normal -0.621 0.003 0.784
outer loop
vertex 209.7 0 73.7
vertex 196.9 39.6 63.4
vertex 182.7 51.7 52.1
endloop
endfacet
facet normal 0.625 -0.001 -0.781
outer loop
vertex 245.9 0 28.4
vertex 219 51.7 6.8
vertex 233.1 39.6 18.1
endloop
endfacet
facet normal 0.649 0.556 0.519
outer loop
vertex 196.9 39.6 63.4
vertex 206.4 21.4 71
vertex 233.1 39.6 18.1
endloop
endfacet
facet normal 0.649 0.556 0.519
outer loop
vertex 233.1 39.6 18.1
vertex 206.4 21.4 71
vertex 242.6 21.4 25.7
endloop
endfacet
facet normal -0.621 0.003 0.784
outer loop
vertex 209.7 0 73.7
vertex 206.4 21.4 71
vertex 196.9 39.6 63.4
endloop
endfacet
facet normal 0.621 -0.003 -0.784
outer loop
vertex 245.9 0 28.4
vertex 233.1 39.6 18.1
vertex 242.6 21.4 25.7
endloop
endfacet
facet normal 0.766 0.195 0.612
outer loop
vertex 206.4 21.4 71
vertex 209.7 0 73.7
vertex 242.6 21.4 25.7
endloop
endfacet
facet normal 0.766 0.195 0.612
outer loop
vertex 242.6 21.4 25.7
vertex 209.7 0 73.7
vertex 245.9 0 28.4
endloop
endfacet
facet normal -0.376 0 0.926
outer loop
vertex -20 -54 159
vertex -26.4 -54 156.4
vertex -20 -57 159
endloop
endfacet
facet normal -0.376 0 0.926
outer loop
vertex -20 -57 159
vertex -26.4 -54 156.4
vertex -26.4 -57 156.4
endloop
endfacet
facet normal -0.926 0 0.376
outer loop
vertex -26.4 -54 156.4
vertex -29 -54 150
vertex -26.4 -57 156.4
endloop
endfacet
facet normal -0.926 0 0.376
outer loop
vertex -26.4 -57 156.4
vertex -29 -54 150
vertex -29 -57 150
endloop
endfacet
facet normal 0 1 0
outer loop
vertex -20 -54 159
vertex -29 -54 150
vertex -26.4 -54 156.4
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex -20 -57 159
vertex -26.4 -57 156.4
vertex -29 -57 150
endloop
endfacet
facet normal -0.926 0 -0.376
outer loop
vertex -29 -54 150
vertex -26.4 -54 143.6
vertex -29 -57 150
endloop
endfacet
facet normal -0.926 0 -0.376
outer loop
vertex -29 -57 150
vertex -26.4 -54 143.6
vertex -26.4 -57 143.6
endloop
endfacet
facet normal 0 1 0
outer loop
vertex -20 -54 159
vertex -26.4 -54 143.6
vertex -29 -54 150
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex -20 -57 159
vertex -29 -57 150
vertex -26.4 -57 143.6
endloop
endfacet
facet normal -0.376 0 -0.926
outer loop
vertex -26.4 -54 143.6
vertex -20 -54 141
vertex -26.4 -57 143.6
endloop
endfacet
facet normal -0.376 0 -0.926
outer loop
vertex -26.4 -57 143.6
vertex -20 -54 141
vertex -20 -57 141
endloop
endfacet
facet normal 0 1 0
outer loop
vertex -20 -54 159
vertex -20 -54 141
vertex -26.4 -54 143.6
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex -20 -57 159
vertex -26.4 -57 143.6
vertex -20 -57 141
endloop
endfacet
facet normal 0.376 0 -0.926
outer loop
vertex -20 -54 141
vertex -13.6 -54 143.6
vertex -20 -57 141
endloop
endfacet
facet normal 0.376 0 -0.926
outer loop
vertex -20 -57 141
vertex -13.6 -54 143.6
vertex -13.6 -57 143.6
endloop
endfacet
facet normal 0 1 0
outer loop
vertex -20 -54 159
vertex -13.6 -54 143.6
vertex -20 -54 141
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex -20 -57 159
vertex -20 -57 141
vertex -13.6 -57 143.6
endloop
endfacet
facet normal 0.926 0 -0.376
outer loop
vertex -13.6 -54 143.6
vertex -11 -54 150
vertex -13.6 -57 143.6
endloop
endfacet
facet normal 0.926 0 -0.376
outer loop
vertex -13.6 -57 143.6
vertex -11 -54 150
vertex -11 -57 150
endloop
endfacet
facet normal 0 1 0
outer loop
vertex -20 -54 159
vertex -11 -54 150
vertex -13.6 -54 143.6
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex -20 -57 159
vertex -13.6 -57 143.6
vertex -11 -57 150
endloop
endfacet
facet normal 0.926 0 0.376
outer loop
vertex -11 -54 150
vertex -13.6 -54 156.4
vertex -11 -57 150
endloop
endfacet
facet normal 0.926 0 0.376
outer loop
vertex -11 -57 150
vertex -13.6 -54 156.4
vertex -13.6 -57 156.4
endloop
endfacet
facet normal 0 1 0
outer loop
vertex -20 -54 159
vertex -13.6 -54 156.4
vertex -11 -54 150
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex -20 -57 159
vertex -11 -57 150
vertex -13.6 -57 156.4
endloop
endfacet
facet normal 0.376 0 0.926
outer loop
vertex -13.6 -54 156.4
vertex -20 -54 159
vertex -13.6 -57 156.4
endloop
endfacet
facet normal 0.376 0 0.926
outer loop
vertex -13.6 -57 156.4
vertex -20 -54 159
vertex -20 -57 159
endloop
endfacet
facet normal -0.376 0 -0.926
outer loop
vertex -20 54 141
vertex -26.4 54 143.6
vertex -20 57 141
endloop
endfacet
facet normal -0.376 0 -0.926
outer loop
vertex -20 57 141
vertex -26.4 54 143.6
vertex -26.4 57 143.6
endloop
endfacet
facet normal -0.926 0 -0.376
outer loop
vertex -26.4 54 143.6
vertex -29 54 150
vertex -26.4 57 143.6
endloop
endfacet
facet normal -0.926 0 -0.376
outer loop
vertex -26.4 57 143.6
vertex -29 54 150
vertex -29 57 150
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex -20 54 141
vertex -29 54 150
vertex -26.4 54 143.6
endloop
endfacet
facet normal 0 1 0
outer loop
vertex -20 57 141
vertex -26.4 57 143.6
vertex -29 57 150
endloop
endfacet
facet normal -0.926 0 0.376
outer loop
vertex -29 54 150
vertex -26.4 54 156.4
vertex -29 57 150
endloop
endfacet
facet normal -0.926 0 0.376
outer loop
vertex -29 57 150
vertex -26.4 54 156.4
vertex -26.4 57 156.4
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex -20 54 141
vertex -26.4 54 156.4
vertex -29 54 150
endloop
endfacet
facet normal 0 1 0
outer loop
vertex -20 57 141
vertex -29 57 150
vertex -26.4 57 156.4
endloop
endfacet
facet normal -0.376 0 0.926
outer loop
vertex -26.4 54 156.4
vertex -20 54 159
vertex -26.4 57 156.4
endloop
endfacet
facet normal -0.376 0 0.926
outer loop
vertex -26.4 57 156.4
vertex -20 54 159
vertex -20 57 159
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex -20 54 141
vertex -20 54 159
vertex -26.4 54 156.4
endloop
endfacet
facet normal 0 1 0
outer loop
vertex -20 57 141
vertex -26.4 57 156.4
vertex -20 57 159
endloop
endfacet
facet normal 0.376 0 0.926
outer loop
vertex -20 54 159
vertex -13.6 54 156.4
vertex -20 57 159
endloop
endfacet
facet normal 0.376 0 0.926
outer loop
vertex -20 57 159
vertex -13.6 54 156.4
vertex -13.6 57 156.4
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex -20 54 141
vertex -13.6 54 156.4
vertex -20 54 159
endloop
endfacet
facet normal 0 1 0
outer loop
vertex -20 57 141
vertex -20 57 159
vertex -13.6 57 156.4
endloop
endfacet
facet normal 0.926 0 0.376
outer loop
vertex -13.6 54 156.4
vertex -11 54 150
vertex -13.6 57 156.4
endloop
endfacet
facet normal 0.926 0 0.376
outer loop
vertex -13.6 57 156.4
vertex -11 54 150
vertex -11 57 150
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex -20 54 141
vertex -11 54 150
vertex -13.6 54 156.4
endloop
endfacet
facet normal 0 1 0
outer loop
vertex -20 57 141
vertex -13.6 57 156.4
vertex -11 57 150
endloop
endfacet
facet normal 0.926 0 -0.376
outer loop
vertex -11 54 150
vertex -13.6 54 143.6
vertex -11 57 150
endloop
endfacet
facet normal 0.926 0 -0.376
outer loop
vertex -11 57 150
vertex -13.6 54 143.6
vertex -13.6 57 143.6
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex -20 54 141
vertex -13.6 54 143.6
vertex -11 54 150
endloop
endfacet
facet normal 0 1 0
outer loop
vertex -20 57 141
vertex -11 57 150
vertex -13.6 57 143.6
endloop
endfacet
facet normal 0.376 0 -0.926
outer loop
vertex -13.6 54 143.6
vertex -20 54 141
vertex -13.6 57 143.6
endloop
endfacet
facet normal 0.376 0 -0.926
outer loop
vertex -13.6 57 143.6
vertex -20 54 141
vertex -20 57 141
endloop
endfacet
facet normal -0.003 -0.765 -0.644
outer loop
vertex -17.7 -62.8 1.6
vertex -34 -61.9 0.6
vertex 33.4 -62.9 1.5
endloop
endfacet
facet normal 0.004 -0.51 -0.86
outer loop
vertex 33.4 -62.9 1.5
vertex -34 -61.9 0.6
vertex 39.9 -61.5 0.7
endloop
endfacet
facet normal -0.26 -0.652 -0.712
outer loop
vertex -40.8 -60.5 1.8
vertex -42.8 -58.5 0.7
vertex -34 -61.9 0.6
endloop
endfacet
facet normal -0.322 -0.683 -0.655
outer loop
vertex -45.9 -57.9 1.6
vertex -42.8 -58.5 0.7
vertex -40.8 -60.5 1.8
endloop
endfacet
facet normal 0.001 -0.002 -1
outer loop
vertex 44.4 -58.1 0.7
vertex 39.9 -61.5 0.7
vertex -34 -61.9 0.6
endloop
endfacet
facet normal 0.28 -0.37 -0.886
outer loop
vertex 47.2 -57.9 1.5
vertex 39.9 -61.5 0.7
vertex 44.4 -58.1 0.7
endloop
endfacet
facet normal 0 0.029 -1
outer loop
vertex 44.4 -58.1 0.7
vertex -34 -61.9 0.6
vertex -42.8 -58.5 0.7
endloop
endfacet
facet normal -0.329 -0.477 -0.815
outer loop
vertex -51.2 -53.9 1.4
vertex -42.8 -58.5 0.7
vertex -45.9 -57.9 1.6
endloop
endfacet
facet normal -0.294 -0.405 -0.866
outer loop
vertex -42.8 -58.5 0.7
vertex -51.2 -53.9 1.4
vertex -51.6 -51.9 0.6
endloop
endfacet
facet normal 0.275 -0.442 -0.854
outer loop
vertex 47.2 -57.9 1.5
vertex 44.4 -58.1 0.7
vertex 54.5 -51.8 0.7
endloop
endfacet
facet normal 0.331 -0.501 -0.8
outer loop
vertex 51.5 -54.9 1.4
vertex 47.2 -57.9 1.5
vertex 54.5 -51.8 0.7
endloop
endfacet
facet normal 0.037 0.035 -0.999
outer loop
vertex -42.8 -58.5 0.7
vertex -51.6 -51.9 0.6
vertex -58.3 -41.8 0.7
endloop
endfacet
facet normal -0.436 -0.408 -0.802
outer loop
vertex -51.6 -51.9 0.6
vertex -51.2 -53.9 1.4
vertex -54.1 -51 1.5
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex 44.4 -58.1 0.7
vertex -42.8 -58.5 0.7
vertex -58.3 -41.8 0.7
endloop
endfacet
facet normal -0.015 0.023 -1
outer loop
vertex 54.5 -51.8 0.7
vertex 44.4 -58.1 0.7
vertex 55 -47.2 0.8
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex 45.9 60.6 0.7
vertex 44.4 -58.1 0.7
vertex -58.3 -41.8 0.7
endloop
endfacet
facet normal 0.01 0 -1
outer loop
vertex 55 -47.2 0.8
vertex 44.4 -58.1 0.7
vertex 45.9 60.6 0.7
endloop
endfacet
facet normal -0.423 -0.33 -0.844
outer loop
vertex -54.1 -51 1.5
vertex -58.2 -45.5 1.4
vertex -51.6 -51.9 0.6
endloop
endfacet
facet normal -0.293 -0.185 -0.938
outer loop
vertex -51.6 -51.9 0.6
vertex -58.2 -45.5 1.4
vertex -58.3 -41.8 0.7
endloop
endfacet
facet normal 0.7 -0.42 -0.577
outer loop
vertex 57.3 -48.1 1.4
vertex 54.5 -51.8 0.7
vertex 59.5 -44.3 1.3
endloop
endfacet
facet normal -0.346 -0.183 -0.92
outer loop
vertex -58.2 -45.5 1.4
vertex -60.9 -39.9 1.3
vertex -58.3 -41.8 0.7
endloop
endfacet
facet normal 0.361 -0.167 -0.918
outer loop
vertex 59.5 -44.3 1.3
vertex 54.5 -51.8 0.7
vertex 61.1 -37 0.6
endloop
endfacet
facet normal 0.57 -0.201 -0.797
outer loop
vertex 61.1 -37 0.6
vertex 61.9 -38.3 1.5
vertex 59.5 -44.3 1.3
endloop
endfacet
facet normal -0.084 0.031 -0.996
outer loop
vertex 61.1 -37 0.6
vertex 54.5 -51.8 0.7
vertex 55 -47.2 0.8
endloop
endfacet
facet normal -0.308 -0.124 -0.943
outer loop
vertex -58.3 -41.8 0.7
vertex -60.9 -39.9 1.3
vertex -62.1 -33.1 0.8
endloop
endfacet
facet normal 0.603 -0.168 -0.779
outer loop
vertex 61.9 -38.3 1.5
vertex 61.1 -37 0.6
vertex 62.9 -32.4 1
endloop
endfacet
facet normal -0.001 -0.001 -1
outer loop
vertex 55 -47.2 0.8
vertex 45.9 60.6 0.7
vertex 57.2 52.3 0.7
endloop
endfacet
facet normal -0.032 0 -0.999
outer loop
vertex 61.1 -37 0.6
vertex 55 -47.2 0.8
vertex 57.2 52.3 0.7
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex 45.9 60.6 0.7
vertex -58.3 -41.8 0.7
vertex -56.4 58.2 0.7
endloop
endfacet
facet normal -0.031 -0.002 -1
outer loop
vertex -58.3 -41.8 0.7
vertex -62.1 -33.1 0.8
vertex -61.1 54.4 0.6
endloop
endfacet
facet normal 0.221 -0.002 -0.975
outer loop
vertex 62.9 -32.4 1
vertex 61.1 -37 0.6
vertex 62.2 44.5 0.7
endloop
endfacet
facet normal 0.529 0.002 -0.848
outer loop
vertex 63.5 38.3 1.5
vertex 62.9 -32.4 1
vertex 62.2 44.5 0.7
endloop
endfacet
facet normal 0.002 0.001 -1
outer loop
vertex 61.1 -37 0.6
vertex 57.2 52.3 0.7
vertex 62.2 44.5 0.7
endloop
endfacet
facet normal -0.373 0.002 -0.928
outer loop
vertex -62.1 -33.1 0.8
vertex -62.6 53.1 1.2
vertex -61.1 54.4 0.6
endloop
endfacet
facet normal 0.022 0 -1
outer loop
vertex -56.4 58.2 0.7
vertex -58.3 -41.8 0.7
vertex -61.1 54.4 0.6
endloop
endfacet
facet normal 0.375 0.24 -0.895
outer loop
vertex 59 52.1 1.4
vertex 62.2 44.5 0.7
vertex 57.2 52.3 0.7
endloop
endfacet
facet normal -0.582 0.328 -0.745
outer loop
vertex -59.8 58.3 1.3
vertex -61.1 54.4 0.6
vertex -62.6 53.1 1.2
endloop
endfacet
facet normal 0.373 0.354 -0.858
outer loop
vertex 59 52.1 1.4
vertex 57.2 52.3 0.7
vertex 52.6 58.6 1.3
endloop
endfacet
facet normal 0.146 0.199 -0.969
outer loop
vertex 57.2 52.3 0.7
vertex 45.9 60.6 0.7
vertex 52.6 58.6 1.3
endloop
endfacet
facet normal 0.064 -0.052 -0.997
outer loop
vertex -56.4 58.2 0.7
vertex -61.1 54.4 0.6
vertex -55 61.8 0.6
endloop
endfacet
facet normal -0.33 0.272 -0.904
outer loop
vertex -55 61.8 0.6
vertex -61.1 54.4 0.6
vertex -59.8 58.3 1.3
endloop
endfacet
facet normal 0.001 -0.028 -1
outer loop
vertex 45.9 60.6 0.7
vertex -56.4 58.2 0.7
vertex -55 61.8 0.6
endloop
endfacet
facet normal 0.141 0.179 -0.974
outer loop
vertex 44.3 62.4 0.8
vertex 52.6 58.6 1.3
vertex 45.9 60.6 0.7
endloop
endfacet
facet normal 0 0.342 -0.94
outer loop
vertex 44.3 62.4 0.8
vertex -55 61.8 0.6
vertex -50 62.9 1
endloop
endfacet
facet normal 0.002 0.057 -0.998
outer loop
vertex 45.9 60.6 0.7
vertex -55 61.8 0.6
vertex 44.3 62.4 0.8
endloop
endfacet
facet normal 0.002 0.713 -0.701
outer loop
vertex 44.3 62.4 0.8
vertex -50 62.9 1
vertex 38.7 63.5 1.9
endloop
endfacet
facet normal -0.019 -0.879 -0.477
outer loop
vertex -34 -61.9 0.6
vertex -17.7 -62.8 1.6
vertex -32.9 -62.9 2.4
endloop
endfacet
facet normal -0.002 -0.991 -0.136
outer loop
vertex -17.7 -62.8 1.6
vertex 33.4 -62.9 1.5
vertex 4.1 -63 2.7
endloop
endfacet
facet normal -0.905 -0.188 -0.382
outer loop
vertex -60.9 -39.9 1.3
vertex -62.9 -32.7 2.5
vertex -62.1 -33.1 0.8
endloop
endfacet
facet normal -0.905 -0.003 -0.425
outer loop
vertex -62.9 -32.7 2.5
vertex -62.6 53.1 1.2
vertex -62.1 -33.1 0.8
endloop
endfacet
facet normal 0.899 -0.005 -0.438
outer loop
vertex 62.9 -32.4 1
vertex 63.5 38.3 1.5
vertex 63.4 -30 2
endloop
endfacet
facet normal -0.002 0.911 -0.412
outer loop
vertex -50 62.9 1
vertex -49.1 63.4 2.1
vertex 38.7 63.5 1.9
endloop
endfacet
facet normal -0.248 -0.903 -0.35
outer loop
vertex -34 -61.9 0.6
vertex -32.9 -62.9 2.4
vertex -40.8 -60.5 1.8
endloop
endfacet
facet normal -0.99 0.001 -0.14
outer loop
vertex -62.9 -32.7 2.5
vertex -62.9 51.6 3.3
vertex -62.6 53.1 1.2
endloop
endfacet
facet normal -0.185 0.943 -0.277
outer loop
vertex -50 62.9 1
vertex -55 61.8 0.6
vertex -49.1 63.4 2.1
endloop
endfacet
facet normal 0.917 0.393 -0.071
outer loop
vertex 62.2 44.5 0.7
vertex 59 52.1 1.4
vertex 62.1 45.6 5.5
endloop
endfacet
facet normal 0.71 0.698 -0.092
outer loop
vertex 52.6 58.6 1.3
vertex 57.5 54.1 5
vertex 59 52.1 1.4
endloop
endfacet
facet normal 0.419 0.903 -0.098
outer loop
vertex 52.6 58.6 1.3
vertex 44.3 62.4 0.8
vertex 51.6 59.5 5.3
endloop
endfacet
facet normal -0.012 -0.998 0.058
outer loop
vertex 4.1 -63 2.7
vertex -8.3 -62.6 7
vertex -17.7 -62.8 1.6
endloop
endfacet
facet normal 0.976 0.211 0.053
outer loop
vertex 63.3 38.1 6
vertex 63.5 38.3 1.5
vertex 62.2 44.5 0.7
endloop
endfacet
facet normal 0.987 0.157 -0.015
outer loop
vertex 62.1 45.6 5.5
vertex 63.3 38.1 6
vertex 62.2 44.5 0.7
endloop
endfacet
facet normal 0.926 0.348 -0.149
outer loop
vertex 62.1 45.6 5.5
vertex 59 52.1 1.4
vertex 60.5 51.1 8.4
endloop
endfacet
facet normal 0.741 0.669 -0.063
outer loop
vertex 59 52.1 1.4
vertex 57.5 54.1 5
vertex 60.5 51.1 8.4
endloop
endfacet
facet normal 0.675 0.738 0.003
outer loop
vertex 52.6 58.6 1.3
vertex 51.6 59.5 5.3
vertex 57.5 54.1 5
endloop
endfacet
facet normal 0.196 0.981 0.015
outer loop
vertex 44.3 62.4 0.8
vertex 38.7 63.5 1.9
vertex 44.8 62.2 7.5
endloop
endfacet
facet normal -0.014 -0.961 0.277
outer loop
vertex 4.1 -63 2.7
vertex 3.6 -62.3 5.1
vertex -3.3 -62.2 5.1
endloop
endfacet
facet normal 0.004 -1 0.022
outer loop
vertex 4.1 -63 2.7
vertex 33.4 -62.9 1.5
vertex 14.9 -62.8 9.8
endloop
endfacet
facet normal 0.999 -0.001 0.044
outer loop
vertex 63.4 -30 2
vertex 63.5 38.3 1.5
vertex 63.3 38.1 6
endloop
endfacet
facet normal 0.369 0.929 0
outer loop
vertex 51.6 59.5 5.3
vertex 44.3 62.4 0.8
vertex 44.8 62.2 7.5
endloop
endfacet
facet normal -0.001 0.999 0.047
outer loop
vertex 38.7 63.5 1.9
vertex -49.1 63.4 2.1
vertex 38.1 63.3 6.1
endloop
endfacet
facet normal 0.148 0.987 0.068
outer loop
vertex 38.1 63.3 6.1
vertex 44.8 62.2 7.5
vertex 38.7 63.5 1.9
endloop
endfacet
facet normal 0.032 -0.999 -0.019
outer loop
vertex -17.7 -62.8 1.6
vertex -8.3 -62.6 7
vertex -12.8 -62.8 9.9
endloop
endfacet
facet normal 0.323 0.269 0.907
outer loop
vertex 4.1 -63 2.7
vertex -3.3 -62.2 5.1
vertex -8.3 -62.6 7
endloop
endfacet
facet normal 0.013 -0.049 0.999
outer loop
vertex 3.7 -58.3 5.2
vertex -5.5 -58.7 5.3
vertex -3.3 -62.2 5.1
endloop
endfacet
facet normal 0 -0.025 1
outer loop
vertex 3.6 -62.3 5.1
vertex 3.7 -58.3 5.2
vertex -3.3 -62.2 5.1
endloop
endfacet
facet normal 0.038 -0.706 0.707
outer loop
vertex 3.7 -58.3 5.2
vertex -3.7 -57.7 6.2
vertex -5.5 -58.7 5.3
endloop
endfacet
facet normal 0.339 0.16 0.927
outer loop
vertex -3.3 -62.2 5.1
vertex -5.5 -58.7 5.3
vertex -8.3 -62.6 7
endloop
endfacet
facet normal -0.4 -0.013 0.917
outer loop
vertex 11.5 -58.4 8.6
vertex 3.7 -58.3 5.2
vertex 3.6 -62.3 5.1
endloop
endfacet
facet normal -0.412 0.017 0.911
outer loop
vertex 10.9 -62.3 8.4
vertex 11.5 -58.4 8.6
vertex 3.6 -62.3 5.1
endloop
endfacet
facet normal -0.052 -0.978 0.2
outer loop
vertex 3.7 -58.3 5.2
vertex 11.6 -57.8 9.7
vertex -3.7 -57.7 6.2
endloop
endfacet
facet normal -0.221 -0.848 0.482
outer loop
vertex 11.5 -58.4 8.6
vertex 11.6 -57.8 9.7
vertex 3.7 -58.3 5.2
endloop
endfacet
facet normal 0.88 0.395 -0.263
outer loop
vertex 62.1 45.6 5.5
vertex 60.5 51.1 8.4
vertex 62.4 49 11.6
endloop
endfacet
facet normal 0.814 0.518 -0.262
outer loop
vertex 57.5 54.1 5
vertex 57.2 57.1 10
vertex 60.5 51.1 8.4
endloop
endfacet
facet normal 0.277 0.921 -0.275
outer loop
vertex 53.4 60.9 11.8
vertex 51.6 59.5 5.3
vertex 44.8 62.2 7.5
endloop
endfacet
facet normal -0.116 -0.96 0.256
outer loop
vertex 10.9 -62.3 8.4
vertex 3.6 -62.3 5.1
vertex 4.1 -63 2.7
endloop
endfacet
facet normal 0.614 0.692 -0.379
outer loop
vertex 51.6 59.5 5.3
vertex 57.2 57.1 10
vertex 57.5 54.1 5
endloop
endfacet
facet normal 0.521 -0.002 0.853
outer loop
vertex -5.5 -58.7 5.3
vertex -12.7 -58.6 9.7
vertex -8.3 -62.6 7
endloop
endfacet
facet normal 0.272 -0.867 0.418
outer loop
vertex -5.5 -58.7 5.3
vertex -3.7 -57.7 6.2
vertex -14 -57.8 12.7
endloop
endfacet
facet normal -0.253 -0.877 0.409
outer loop
vertex 4.1 -63 2.7
vertex 14.9 -62.8 9.8
vertex 10.9 -62.3 8.4
endloop
endfacet
facet normal 0.541 0.027 0.841
outer loop
vertex -8.3 -62.6 7
vertex -12.7 -58.6 9.7
vertex -12.8 -62.8 9.9
endloop
endfacet
facet normal 0.188 -0.926 0.328
outer loop
vertex -5.5 -58.7 5.3
vertex -14 -57.8 12.7
vertex -12.7 -58.6 9.7
endloop
endfacet
facet normal 1 0.002 -0.011
outer loop
vertex 63.4 -30 2
vertex 63.3 38.1 6
vertex 63.4 28.8 13.3
endloop
endfacet
facet normal 0.984 0.151 -0.094
outer loop
vertex 62.1 45.6 5.5
vertex 63.3 42.6 13.2
vertex 63.3 38.1 6
endloop
endfacet
facet normal 0.589 0.741 -0.323
outer loop
vertex 53.4 60.9 11.8
vertex 57.2 57.1 10
vertex 51.6 59.5 5.3
endloop
endfacet
facet normal 0.002 1 -0.011
outer loop
vertex 38.1 63.3 6.1
vertex -49.1 63.4 2.1
vertex 26.3 63.4 13.7
endloop
endfacet
facet normal 0.019 -1 -0.011
outer loop
vertex -12.8 -62.8 9.9
vertex -18.6 -63 18
vertex -17.7 -62.8 1.6
endloop
endfacet
facet normal -0.002 -1 -0.019
outer loop
vertex -3.7 -57.7 6.2
vertex 11.6 -57.8 9.7
vertex -14 -57.8 12.7
endloop
endfacet
facet normal -1 0 0
outer loop
vertex -62.9 -32.7 2.5
vertex -62.9 51.3 45.2
vertex -62.9 51.6 3.3
endloop
endfacet
facet normal 1 0 0
outer loop
vertex 63.4 -30 2
vertex 63.4 28.8 13.3
vertex 63.4 14.7 25.5
endloop
endfacet
facet normal 0.988 0.111 -0.111
outer loop
vertex 63.3 42.6 13.2
vertex 62.1 45.6 5.5
vertex 62.4 49 11.6
endloop
endfacet
facet normal 0 1 -0.014
outer loop
vertex 38.1 63.3 6.1
vertex 26.3 63.4 13.7
vertex 43.6 63.4 13.3
endloop
endfacet
facet normal 0.192 0.968 -0.16
outer loop
vertex 44.8 62.2 7.5
vertex 38.1 63.3 6.1
vertex 43.6 63.4 13.3
endloop
endfacet
facet normal -0.776 0.087 0.625
outer loop
vertex 11.5 -58.4 8.6
vertex 10.9 -62.3 8.4
vertex 16.3 -62.3 15.1
endloop
endfacet
facet normal -0.707 -0.707 0
outer loop
vertex -54.1 -51 49
vertex -54.1 -51 1.5
vertex -51.2 -53.9 1.4
endloop
endfacet
facet normal 1 0.007 -0.005
outer loop
vertex 63.4 28.8 13.3
vertex 63.3 38.1 6
vertex 63.3 42.6 13.2
endloop
endfacet
facet normal -0.17 -0.976 0.137
outer loop
vertex 16.3 -62.3 15.1
vertex 10.9 -62.3 8.4
vertex 14.9 -62.8 9.8
endloop
endfacet
facet normal 0.798 -0.603 -0.001
outer loop
vertex 54.5 -51.8 0.7
vertex 57.3 -48.1 1.4
vertex 54.5 -51.9 47.4
endloop
endfacet
facet normal 0.941 0.048 -0.336
outer loop
vertex 63.3 42.6 13.2
vertex 62.4 49 11.6
vertex 64.1 50 16.5
endloop
endfacet
facet normal 0.463 0.713 -0.527
outer loop
vertex 57.2 57.1 10
vertex 53.4 60.9 11.8
vertex 59.3 60.1 15.9
endloop
endfacet
facet normal 0.325 0.861 -0.391
outer loop
vertex 53.4 60.9 11.8
vertex 44.8 62.2 7.5
vertex 50.6 64 16.3
endloop
endfacet
facet normal -0.262 0.965 -0.001
outer loop
vertex -55 61.8 0.6
vertex -49.2 63.4 48.4
vertex -49.1 63.4 2.1
endloop
endfacet
facet normal 0.003 0.979 -0.202
outer loop
vertex 44.8 62.2 7.5
vertex 43.6 63.4 13.3
vertex 50.6 64 16.3
endloop
endfacet
facet normal 0.851 0.005 0.525
outer loop
vertex -12.8 -62.8 9.9
vertex -12.7 -58.6 9.7
vertex -17.2 -58.5 17
endloop
endfacet
facet normal -0.589 0.808 -0.002
outer loop
vertex -59.8 58.3 1.3
vertex -59.7 58.5 49.3
vertex -55 61.8 0.6
endloop
endfacet
facet normal 0.722 -0.523 0.452
outer loop
vertex -14 -57.8 12.7
vertex -17.2 -58.5 17
vertex -12.7 -58.6 9.7
endloop
endfacet
facet normal -0.601 -0.678 0.424
outer loop
vertex 16.4 -58.3 15.7
vertex 11.6 -57.8 9.7
vertex 11.5 -58.4 8.6
endloop
endfacet
facet normal -0.802 -0.598 0
outer loop
vertex -54.1 -51 1.5
vertex -54.1 -51 49
vertex -58.2 -45.5 1.4
endloop
endfacet
facet normal 0.806 -0.592 0
outer loop
vertex 57.3 -48.1 1.4
vertex 57 -48.5 49.4
vertex 54.5 -51.9 47.4
endloop
endfacet
facet normal -1 -0.001 0.002
outer loop
vertex -62.9 -32.7 2.5
vertex -62.8 -33.1 44.8
vertex -62.9 51.3 45.2
endloop
endfacet
facet normal -0.981 0.192 -0.003
outer loop
vertex -62.9 51.6 3.3
vertex -62.9 52.3 48.7
vertex -62.6 53.1 1.2
endloop
endfacet
facet normal 0.691 0.515 -0.508
outer loop
vertex 60.5 51.1 8.4
vertex 57.2 57.1 10
vertex 59.3 60.1 15.9
endloop
endfacet
facet normal 0.878 0.147 0.455
outer loop
vertex -12.8 -62.8 9.9
vertex -17.2 -58.5 17
vertex -17.2 -61.9 18.1
endloop
endfacet
facet normal -0.821 -0.065 0.567
outer loop
vertex 16.3 -62.3 15.1
vertex 16.4 -58.3 15.7
vertex 11.5 -58.4 8.6
endloop
endfacet
facet normal -0.454 -0.891 -0.003
outer loop
vertex -40.8 -60.5 1.8
vertex -45.2 -58.4 48.9
vertex -45.9 -57.9 1.6
endloop
endfacet
facet normal -0.602 -0.798 0
outer loop
vertex -45.9 -57.9 1.6
vertex -45.2 -58.4 48.9
vertex -51.2 -53.9 1.4
endloop
endfacet
facet normal 0.928 -0.371 0
outer loop
vertex 61.9 -38.3 1.5
vertex 59.5 -44.3 48.8
vertex 59.5 -44.3 1.3
endloop
endfacet
facet normal 0.922 -0.386 -0.002
outer loop
vertex 59.5 -44.3 48.8
vertex 61.9 -38.3 1.5
vertex 61.3 -40 48.5
endloop
endfacet
facet normal -0.901 -0.434 0
outer loop
vertex -58.2 -45.5 1.4
vertex -60.5 -40.7 49
vertex -60.9 -39.9 1.3
endloop
endfacet
facet normal -0.964 -0.268 0
outer loop
vertex -60.9 -39.9 1.3
vertex -62.8 -33.1 44.8
vertex -62.9 -32.7 2.5
endloop
endfacet
facet normal 0.986 -0.167 -0.001
outer loop
vertex 61.9 -38.3 1.5
vertex 62.9 -32.4 1
vertex 62.4 -35.6 49.5
endloop
endfacet
facet normal 0.895 0.219 -0.388
outer loop
vertex 60.5 51.1 8.4
vertex 63 57.5 17.8
vertex 62.4 49 11.6
endloop
endfacet
facet normal 0.652 0.535 -0.538
outer loop
vertex 60.5 51.1 8.4
vertex 59.3 60.1 15.9
vertex 63 57.5 17.8
endloop
endfacet
facet normal 0.555 -0.741 0.379
outer loop
vertex -17.2 -61.9 18.1
vertex -18.6 -63 18
vertex -12.8 -62.8 9.9
endloop
endfacet
facet normal -0.29 -0.957 -0.003
outer loop
vertex -40.8 -60.5 1.8
vertex -32.9 -62.9 2.4
vertex -39.6 -61 49
endloop
endfacet
facet normal 0.996 0.055 0.063
outer loop
vertex 63.4 14.7 25.5
vertex 63.4 28.8 13.3
vertex 63.3 21.6 21.1
endloop
endfacet
facet normal -0.005 0.983 -0.184
outer loop
vertex 50.6 64 16.3
vertex 43.6 63.4 13.3
vertex 35.2 64.4 18.9
endloop
endfacet
facet normal 0.442 -0.897 0
outer loop
vertex 47.2 -57.9 1.5
vertex 47.2 -57.9 36.8
vertex 39.9 -61.5 0.7
endloop
endfacet
facet normal -0.251 -0.961 0.12
outer loop
vertex 11.6 -57.8 9.7
vertex 16.4 -58.3 15.7
vertex 17.8 -57.8 22.6
endloop
endfacet
facet normal 0.983 0.006 -0.186
outer loop
vertex 63.4 28.8 13.3
vertex 63.3 42.6 13.2
vertex 64.5 34.4 19.3
endloop
endfacet
facet normal 0.978 -0.012 -0.209
outer loop
vertex 64.5 34.4 19.3
vertex 63.3 42.6 13.2
vertex 64.1 50 16.5
endloop
endfacet
facet normal 0.913 0.196 -0.357
outer loop
vertex 63 57.5 17.8
vertex 64.1 50 16.5
vertex 62.4 49 11.6
endloop
endfacet
facet normal 0.978 -0.16 -0.135
outer loop
vertex 63.4 28.8 13.3
vertex 64.3 25 24.3
vertex 63.3 21.6 21.1
endloop
endfacet
facet normal 0.467 0.704 -0.535
outer loop
vertex 59.3 60.1 15.9
vertex 53.4 60.9 11.8
vertex 57.1 69 25.7
endloop
endfacet
facet normal -0.004 0.983 -0.182
outer loop
vertex 43.6 63.4 13.3
vertex 26.3 63.4 13.7
vertex 35.2 64.4 18.9
endloop
endfacet
facet normal 0.007 -1 0
outer loop
vertex -17.7 -62.8 1.6
vertex -19.5 -62.8 33.3
vertex -32.9 -62.9 2.4
endloop
endfacet
facet normal -0.965 0.083 0.247
outer loop
vertex 14.9 -62.8 9.8
vertex 18.8 -63 25.1
vertex 16.3 -62.3 15.1
endloop
endfacet
facet normal -0.976 -0.008 0.217
outer loop
vertex 16.3 -62.3 15.1
vertex 17.9 -62.2 22.3
vertex 16.4 -58.3 15.7
endloop
endfacet
facet normal 0.991 -0.079 -0.108
outer loop
vertex 64.3 25 24.3
vertex 63.4 28.8 13.3
vertex 64.5 34.4 19.3
endloop
endfacet
facet normal -0.057 0.994 -0.093
outer loop
vertex 26.3 63.4 13.7
vertex 25.2 64.3 24
vertex 35.2 64.4 18.9
endloop
endfacet
facet normal 0.101 0.848 -0.521
outer loop
vertex 57.1 69 25.7
vertex 53.4 60.9 11.8
vertex 50.6 64 16.3
endloop
endfacet
facet normal -0.037 0.931 -0.364
outer loop
vertex 50.6 64 16.3
vertex 35.2 64.4 18.9
vertex 46.2 66.6 23.4
endloop
endfacet
facet normal -0.593 -0.805 -0.001
outer loop
vertex -51.2 -53.9 1.4
vertex -45.2 -58.4 48.9
vertex -50.9 -54.2 49
endloop
endfacet
facet normal 0.785 0.216 -0.581
outer loop
vertex 64.1 50 16.5
vertex 63 57.5 17.8
vertex 69.1 57.1 25.9
endloop
endfacet
facet normal -0.928 -0.307 0.21
outer loop
vertex 17.9 -62.2 22.3
vertex 16.3 -62.3 15.1
vertex 18.8 -63 25.1
endloop
endfacet
facet normal 0.197 -0.978 -0.063
outer loop
vertex 14.9 -62.8 9.8
vertex 22 -62.8 32
vertex 18.8 -63 25.1
endloop
endfacet
facet normal -0.979 -0.036 0.201
outer loop
vertex 17.9 -62.2 22.3
vertex 17.8 -57.8 22.6
vertex 16.4 -58.3 15.7
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex -14 -57.8 12.7
vertex 11.6 -57.8 9.7
vertex -12.3 -57.8 35.1
endloop
endfacet
facet normal 0.929 -0.189 -0.318
outer loop
vertex 64.3 25 24.3
vertex 64.5 34.4 19.3
vertex 66.6 35.8 24.6
endloop
endfacet
facet normal 0.933 -0.04 -0.359
outer loop
vertex 64.5 34.4 19.3
vertex 64.1 50 16.5
vertex 66.6 35.8 24.6
endloop
endfacet
facet normal 0.906 -0.089 -0.415
outer loop
vertex 64.1 50 16.5
vertex 69.1 57.1 25.9
vertex 68 48.7 25.3
endloop
endfacet
facet normal -0.18 0.925 -0.335
outer loop
vertex 35.2 64.4 18.9
vertex 25.2 64.3 24
vertex 36 66.8 25.1
endloop
endfacet
facet normal -0.041 0.934 -0.356
outer loop
vertex 35.2 64.4 18.9
vertex 36 66.8 25.1
vertex 46.2 66.6 23.4
endloop
endfacet
facet normal 0.246 0.744 -0.621
outer loop
vertex 59.3 60.1 15.9
vertex 57.1 69 25.7
vertex 62.4 72 31.4
endloop
endfacet
facet normal -0.986 -0.154 -0.056
outer loop
vertex -17.7 -62.8 1.6
vertex -18.6 -63 18
vertex -19.5 -62.8 33.3
endloop
endfacet
facet normal 1 0.004 0.011
outer loop
vertex -17.2 -61.9 18.1
vertex -17.2 -58.5 17
vertex -17.3 -62.6 27.5
endloop
endfacet
facet normal 0.234 -0.972 0.016
outer loop
vertex -17.2 -58.5 17
vertex -14 -57.8 12.7
vertex -17.4 -58.4 25.9
endloop
endfacet
facet normal 0.875 -0.115 -0.471
outer loop
vertex 69 42.2 27.5
vertex 66.6 35.8 24.6
vertex 64.1 50 16.5
endloop
endfacet
facet normal 0.619 -0.783 -0.052
outer loop
vertex -17.3 -62.6 27.5
vertex -18.6 -63 18
vertex -17.2 -61.9 18.1
endloop
endfacet
facet normal 0.999 0.032 0.022
outer loop
vertex -17.3 -62.6 27.5
vertex -17.2 -58.5 17
vertex -17.4 -58.4 25.9
endloop
endfacet
facet normal 0.26 -0.965 0.023
outer loop
vertex -14 -57.8 12.7
vertex -15.6 -57.8 30.7
vertex -17.4 -58.4 25.9
endloop
endfacet
facet normal 0.64 0.46 -0.616
outer loop
vertex 59.3 60.1 15.9
vertex 66.9 66.8 28.8
vertex 63 57.5 17.8
endloop
endfacet
facet normal 0.94 -0.192 -0.282
outer loop
vertex 64.3 25 24.3
vertex 66.6 35.8 24.6
vertex 66.9 29.5 29.9
endloop
endfacet
facet normal 0.914 0.004 -0.405
outer loop
vertex 69 42.2 27.5
vertex 64.1 50 16.5
vertex 68 48.7 25.3
endloop
endfacet
facet normal 0.429 0.673 -0.602
outer loop
vertex 59.3 60.1 15.9
vertex 62.4 72 31.4
vertex 66.9 66.8 28.8
endloop
endfacet
facet normal -0.115 0.908 -0.404
outer loop
vertex 50.6 64 16.3
vertex 46.2 66.6 23.4
vertex 57.1 69 25.7
endloop
endfacet
facet normal -0.005 -1 0.002
outer loop
vertex 14.9 -62.8 9.8
vertex 33.4 -62.9 1.5
vertex 22 -62.8 32
endloop
endfacet
facet normal 0.971 -0.232 -0.057
outer loop
vertex 63.3 21.6 21.1
vertex 64.3 25 24.3
vertex 63.4 18.1 37.2
endloop
endfacet
facet normal -0.078 0.821 -0.565
outer loop
vertex 46.2 66.6 23.4
vertex 36 66.8 25.1
vertex 42.5 69 27.4
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 17.8 -57.8 22.6
vertex 11.4 -57.8 34.9
vertex 11.6 -57.8 9.7
endloop
endfacet
facet normal 1 0.012 -0.004
outer loop
vertex 63.4 14.7 25.5
vertex 63.3 21.6 21.1
vertex 63.4 18.1 37.2
endloop
endfacet
facet normal -0.186 0.936 -0.299
outer loop
vertex 30.1 67.7 31.6
vertex 36 66.8 25.1
vertex 25.2 64.3 24
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex -14 -57.8 12.7
vertex -12.3 -57.8 35.1
vertex -15.6 -57.8 30.7
endloop
endfacet
facet normal 0 1 0.003
outer loop
vertex 26.3 63.4 13.7
vertex -49.1 63.4 2.1
vertex 16.3 63.3 44.2
endloop
endfacet
facet normal -0.348 0.93 -0.118
outer loop
vertex 18.5 63.5 37.4
vertex 25.2 64.3 24
vertex 26.3 63.4 13.7
endloop
endfacet
facet normal -0.397 -0.908 -0.132
outer loop
vertex 17.9 -62.2 22.3
vertex 18.8 -63 25.1
vertex 15.7 -62.5 31
endloop
endfacet
facet normal -0.969 -0.005 -0.245
outer loop
vertex 17.9 -62.2 22.3
vertex 15.7 -62.5 31
vertex 17.8 -57.8 22.6
endloop
endfacet
facet normal -0.972 0.017 -0.233
outer loop
vertex 15.7 -62.5 31
vertex 15.7 -58.5 31.3
vertex 17.8 -57.8 22.6
endloop
endfacet
facet normal -0.938 -0.156 -0.308
outer loop
vertex 26.3 63.4 13.7
vertex 16.3 63.3 44.2
vertex 18.5 63.5 37.4
endloop
endfacet
facet normal 0.935 -0.106 -0.337
outer loop
vertex -17.3 -62.6 27.5
vertex -17.4 -58.4 25.9
vertex -15.6 -57.8 30.7
endloop
endfacet
facet normal -0.274 -0.951 -0.143
outer loop
vertex 17.8 -57.8 22.6
vertex 15.7 -58.5 31.3
vertex 11.4 -57.8 34.9
endloop
endfacet
facet normal -0.122 0.866 -0.484
outer loop
vertex 36 66.8 25.1
vertex 37.3 71.9 33.9
vertex 42.5 69 27.4
endloop
endfacet
facet normal 0.572 -0.82 0
outer loop
vertex 47.2 -57.9 1.5
vertex 51.5 -54.9 1.4
vertex 47.2 -57.9 36.8
endloop
endfacet
facet normal 0.844 -0.321 -0.429
outer loop
vertex 66.9 29.5 29.9
vertex 66.6 35.8 24.6
vertex 71.9 37.3 33.9
endloop
endfacet
facet normal 0.871 -0.11 -0.479
outer loop
vertex 71.9 37.3 33.9
vertex 66.6 35.8 24.6
vertex 69 42.2 27.5
endloop
endfacet
facet normal -0.88 0.474 0
outer loop
vertex -59.8 58.3 1.3
vertex -62.6 53.1 1.2
vertex -59.7 58.5 49.3
endloop
endfacet
facet normal 0.798 0.071 -0.598
outer loop
vertex 69.1 57.1 25.9
vertex 63 57.5 17.8
vertex 73.5 59.8 32.1
endloop
endfacet
facet normal 0.147 -0.989 0.022
outer loop
vertex -18.6 -63 18
vertex -17.3 -62.6 27.5
vertex -19.5 -62.8 33.3
endloop
endfacet
facet normal 0.569 -0.822 -0.001
outer loop
vertex 47.2 -57.9 36.8
vertex 51.5 -54.9 1.4
vertex 51.4 -55 48.1
endloop
endfacet
facet normal 0.71 0.394 -0.584
outer loop
vertex 73.5 59.8 32.1
vertex 63 57.5 17.8
vertex 66.9 66.8 28.8
endloop
endfacet
facet normal -0.05 0.801 -0.597
outer loop
vertex 46.2 66.6 23.4
vertex 45 74.8 34.5
vertex 57.1 69 25.7
endloop
endfacet
facet normal -0.006 -0.999 -0.037
outer loop
vertex -17.3 -62.6 27.5
vertex -12.9 -62.9 34.9
vertex -19.5 -62.8 33.3
endloop
endfacet
facet normal -0.009 -1 0
outer loop
vertex 33.4 -62.9 1.5
vertex 33.3 -62.9 48.7
vertex 22 -62.8 32
endloop
endfacet
facet normal 0.979 -0.205 0.001
outer loop
vertex 63.4 -30 2
vertex 63.2 -30.7 39.4
vertex 62.9 -32.4 1
endloop
endfacet
facet normal 0.819 -0.067 -0.569
outer loop
vertex 69.1 57.1 25.9
vertex 69 42.2 27.5
vertex 68 48.7 25.3
endloop
endfacet
facet normal -0.348 0.833 -0.431
outer loop
vertex 36 66.8 25.1
vertex 30.1 67.7 31.6
vertex 37.3 71.9 33.9
endloop
endfacet
facet normal -0.134 0.79 -0.598
outer loop
vertex 46.2 66.6 23.4
vertex 42.5 69 27.4
vertex 45 74.8 34.5
endloop
endfacet
facet normal -0.033 0.813 -0.582
outer loop
vertex 58.6 74 32.6
vertex 57.1 69 25.7
vertex 45 74.8 34.5
endloop
endfacet
facet normal 0.789 -0.26 -0.557
outer loop
vertex 75.9 44.5 36.2
vertex 71.9 37.3 33.9
vertex 69 42.2 27.5
endloop
endfacet
facet normal 0.807 0.039 -0.59
outer loop
vertex 75 53 33.7
vertex 69.1 57.1 25.9
vertex 73.5 59.8 32.1
endloop
endfacet
facet normal -0.383 0.91 -0.16
outer loop
vertex 25.2 64.3 24
vertex 23.8 66 37
vertex 30.1 67.7 31.6
endloop
endfacet
facet normal 0.929 -0.33 -0.166
outer loop
vertex 64.3 25 24.3
vertex 66.9 29.5 29.9
vertex 66.7 25.1 37.5
endloop
endfacet
facet normal 0.777 -0.072 -0.626
outer loop
vertex 69.1 57.1 25.9
vertex 75 53 33.7
vertex 69 42.2 27.5
endloop
endfacet
facet normal -0.431 0.888 -0.162
outer loop
vertex 25.2 64.3 24
vertex 18.5 63.5 37.4
vertex 23.8 66 37
endloop
endfacet
facet normal 0.214 0.768 -0.603
outer loop
vertex 57.1 69 25.7
vertex 58.6 74 32.6
vertex 62.4 72 31.4
endloop
endfacet
facet normal 0.008 -1 0
outer loop
vertex -32.9 -62.9 2.4
vertex -19.5 -62.8 33.3
vertex -32.5 -62.9 48.7
endloop
endfacet
facet normal 0.442 -0.897 0
outer loop
vertex 47.2 -57.9 36.8
vertex 39.9 -61.5 48.1
vertex 39.9 -61.5 0.7
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 11.6 -57.8 9.7
vertex 11.4 -57.8 34.9
vertex -12.3 -57.8 35.1
endloop
endfacet
facet normal 0.719 -0.695 0
outer loop
vertex 51.5 -54.9 1.4
vertex 54.5 -51.8 0.7
vertex 51.4 -55 48.1
endloop
endfacet
facet normal -0.255 0.791 -0.556
outer loop
vertex 37.3 71.9 33.9
vertex 45 74.8 34.5
vertex 42.5 69 27.4
endloop
endfacet
facet normal 0.86 0.035 -0.51
outer loop
vertex -17.3 -62.6 27.5
vertex -15.6 -57.8 30.7
vertex -12.9 -62.9 34.9
endloop
endfacet
facet normal 0.798 -0.07 -0.599
outer loop
vertex -12.9 -62.9 34.9
vertex -15.6 -57.8 30.7
vertex -12.3 -57.8 35.1
endloop
endfacet
facet normal 0.99 -0.139 0.003
outer loop
vertex 63.2 -30.7 39.4
vertex 63.4 -30 2
vertex 63.4 -29.1 48.5
endloop
endfacet
facet normal 0.716 0.408 -0.567
outer loop
vertex 73.5 59.8 32.1
vertex 66.9 66.8 28.8
vertex 73.4 65.4 36
endloop
endfacet
facet normal -0.564 -0.612 -0.554
outer loop
vertex 15.7 -58.5 31.3
vertex 9.2 -58.4 37.8
vertex 11.4 -57.8 34.9
endloop
endfacet
facet normal 0.792 -0.094 -0.603
outer loop
vertex 75.9 44.5 36.2
vertex 69 42.2 27.5
vertex 75 53 33.7
endloop
endfacet
facet normal 0.488 0.69 -0.535
outer loop
vertex 66.9 66.8 28.8
vertex 62.4 72 31.4
vertex 66.2 72.8 35.9
endloop
endfacet
facet normal -0.71 0.053 -0.702
outer loop
vertex 15.7 -58.5 31.3
vertex 15.7 -62.5 31
vertex 9.1 -62.1 37.7
endloop
endfacet
facet normal 0.707 -0.707 -0.002
outer loop
vertex 54.5 -51.8 0.7
vertex 54.5 -51.9 47.4
vertex 51.4 -55 48.1
endloop
endfacet
facet normal 0.868 -0.418 -0.27
outer loop
vertex 66.9 29.5 29.9
vertex 71.9 37.3 33.9
vertex 69.4 30.3 36.7
endloop
endfacet
facet normal 0.244 0.796 -0.555
outer loop
vertex 62.4 72 31.4
vertex 58.6 74 32.6
vertex 60.1 78.7 40
endloop
endfacet
facet normal -0.056 -0.997 0.055
outer loop
vertex 18.8 -63 25.1
vertex 22 -62.8 32
vertex 15.7 -62.5 31
endloop
endfacet
facet normal -0.033 -0.995 -0.09
outer loop
vertex 15.7 -62.5 31
vertex 22 -62.8 32
vertex 10.4 -63 38.5
endloop
endfacet
facet normal 0.987 -0.162 -0.001
outer loop
vertex 62.4 -35.6 49.5
vertex 62.9 -32.4 1
vertex 63.2 -30.7 39.4
endloop
endfacet
facet normal 0.896 -0.415 -0.16
outer loop
vertex 64.3 25 24.3
vertex 66.7 25.1 37.5
vertex 63.4 18.1 37.2
endloop
endfacet
facet normal 0.842 -0.476 -0.254
outer loop
vertex 66.9 29.5 29.9
vertex 69.4 30.3 36.7
vertex 66.7 25.1 37.5
endloop
endfacet
facet normal 0.805 0.039 -0.591
outer loop
vertex 75 53 33.7
vertex 73.5 59.8 32.1
vertex 79.2 52.7 39.4
endloop
endfacet
facet normal 0.64 0.617 -0.458
outer loop
vertex 66.9 66.8 28.8
vertex 66.2 72.8 35.9
vertex 73.4 65.4 36
endloop
endfacet
facet normal -0.038 0.794 -0.607
outer loop
vertex 58.6 74 32.6
vertex 45 74.8 34.5
vertex 55.2 79.5 40
endloop
endfacet
facet normal -0.39 -0.859 -0.333
outer loop
vertex 9.1 -62.1 37.7
vertex 15.7 -62.5 31
vertex 10.4 -63 38.5
endloop
endfacet
facet normal 0.8 -0.09 -0.594
outer loop
vertex 75 53 33.7
vertex 79.2 52.7 39.4
vertex 75.9 44.5 36.2
endloop
endfacet
facet normal 0.828 0.096 -0.553
outer loop
vertex 79.2 52.7 39.4
vertex 73.5 59.8 32.1
vertex 78.6 60.2 39.8
endloop
endfacet
facet normal 0.762 0.379 -0.525
outer loop
vertex 78.6 60.2 39.8
vertex 73.5 59.8 32.1
vertex 73.4 65.4 36
endloop
endfacet
facet normal -0.42 0.882 -0.212
outer loop
vertex 23.8 66 37
vertex 28.8 69.2 40.4
vertex 30.1 67.7 31.6
endloop
endfacet
facet normal 0.061 -0.995 0.079
outer loop
vertex 10.4 -63 38.5
vertex 22 -62.8 32
vertex 4.4 -62.8 45.7
endloop
endfacet
facet normal -0.258 -0.966 0.002
outer loop
vertex -32.9 -62.9 2.4
vertex -32.5 -62.9 48.7
vertex -39.6 -61 49
endloop
endfacet
facet normal -0.706 0.038 -0.707
outer loop
vertex 9.2 -58.4 37.8
vertex 15.7 -58.5 31.3
vertex 9.1 -62.1 37.7
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 11.4 -57.8 34.9
vertex 0.9 -57.8 40.3
vertex -12.3 -57.8 35.1
endloop
endfacet
facet normal 0.859 -0.511 0
outer loop
vertex 59.5 -44.3 1.3
vertex 59.5 -44.3 48.8
vertex 57 -48.5 49.4
endloop
endfacet
facet normal -0.958 -0.288 0.003
outer loop
vertex -60.9 -39.9 1.3
vertex -60.5 -40.7 49
vertex -62.8 -33.1 44.8
endloop
endfacet
facet normal -1 0 0
outer loop
vertex -62.9 51.6 3.3
vertex -62.9 51.3 45.2
vertex -62.9 52.3 48.7
endloop
endfacet
facet normal -0.35 0.834 -0.427
outer loop
vertex 37.3 71.9 33.9
vertex 30.1 67.7 31.6
vertex 40.8 76.7 40.4
endloop
endfacet
facet normal 0.135 0.824 -0.551
outer loop
vertex 60.1 78.7 40
vertex 58.6 74 32.6
vertex 55.2 79.5 40
endloop
endfacet
facet normal 0.573 -0.035 -0.819
outer loop
vertex -12.9 -62.9 34.9
vertex -12.3 -57.8 35.1
vertex -6.9 -58.3 38.9
endloop
endfacet
facet normal 0.865 -0.501 0.001
outer loop
vertex 57 -48.5 49.4
vertex 57.3 -48.1 1.4
vertex 59.5 -44.3 1.3
endloop
endfacet
facet normal -0.894 -0.447 0.002
outer loop
vertex -57.9 -45.9 48.8
vertex -60.5 -40.7 49
vertex -58.2 -45.5 1.4
endloop
endfacet
facet normal 0.97 -0.243 0.004
outer loop
vertex 61.3 -40 48.5
vertex 61.9 -38.3 1.5
vertex 62.4 -35.6 49.5
endloop
endfacet
facet normal -0.279 0.838 -0.469
outer loop
vertex 45 74.8 34.5
vertex 37.3 71.9 33.9
vertex 40.8 76.7 40.4
endloop
endfacet
facet normal 0.415 0.768 -0.487
outer loop
vertex 60.1 78.7 40
vertex 66.2 72.8 35.9
vertex 62.4 72 31.4
endloop
endfacet
facet normal -0.078 0.825 -0.56
outer loop
vertex 45 74.8 34.5
vertex 48.5 79 40.2
vertex 55.2 79.5 40
endloop
endfacet
facet normal 0.567 -0.023 -0.824
outer loop
vertex -7.5 -62.4 38.6
vertex -12.9 -62.9 34.9
vertex -6.9 -58.3 38.9
endloop
endfacet
facet normal 1 0 0
outer loop
vertex 63.4 17.4 48.6
vertex 63.4 14.7 25.5
vertex 63.4 18.1 37.2
endloop
endfacet
facet normal 0.821 -0.439 -0.365
outer loop
vertex 76.3 40.2 40.3
vertex 69.4 30.3 36.7
vertex 71.9 37.3 33.9
endloop
endfacet
facet normal 0.841 -0.33 -0.428
outer loop
vertex 76.3 40.2 40.3
vertex 71.9 37.3 33.9
vertex 75.9 44.5 36.2
endloop
endfacet
facet normal 0.211 -0.978 0
outer loop
vertex 39.9 -61.5 0.7
vertex 33.3 -62.9 48.7
vertex 33.4 -62.9 1.5
endloop
endfacet
facet normal 0.208 -0.978 0
outer loop
vertex 39.9 -61.5 0.7
vertex 39.9 -61.5 48.1
vertex 33.3 -62.9 48.7
endloop
endfacet
facet normal -0.421 -0.907 0.001
outer loop
vertex -40.8 -60.5 1.8
vertex -39.6 -61 49
vertex -45.2 -58.4 48.9
endloop
endfacet
facet normal 0.112 -0.952 -0.285
outer loop
vertex -12.3 -57.8 35.1
vertex 0.9 -57.8 40.3
vertex -6.9 -58.3 38.9
endloop
endfacet
facet normal -0.163 -0.934 -0.317
outer loop
vertex 11.4 -57.8 34.9
vertex 9.2 -58.4 37.8
vertex 0.9 -57.8 40.3
endloop
endfacet
facet normal -0.586 0.81 -0.002
outer loop
vertex -55 61.8 0.6
vertex -59.7 58.5 49.3
vertex -55 61.9 49.1
endloop
endfacet
facet normal 0.682 0.659 -0.316
outer loop
vertex 75.1 65.7 40.3
vertex 73.4 65.4 36
vertex 66.2 72.8 35.9
endloop
endfacet
facet normal -0.02 -1 0.019
outer loop
vertex -12.9 -62.9 34.9
vertex -1.2 -63 41.7
vertex -19.5 -62.8 33.3
endloop
endfacet
facet normal 0.38 0.663 -0.645
outer loop
vertex -7.5 -62.4 38.6
vertex -1.2 -63 41.7
vertex -12.9 -62.9 34.9
endloop
endfacet
facet normal -0.186 -0.789 -0.585
outer loop
vertex 0.3 -62.1 40.5
vertex 9.1 -62.1 37.7
vertex 10.4 -63 38.5
endloop
endfacet
facet normal 0.235 0.037 -0.971
outer loop
vertex -6.9 -58.3 38.9
vertex 0.3 -62.1 40.5
vertex -7.5 -62.4 38.6
endloop
endfacet
facet normal -0.286 0.034 -0.958
outer loop
vertex 9.2 -58.4 37.8
vertex 9.1 -62.1 37.7
vertex 0.9 -57.8 40.3
endloop
endfacet
facet normal 1 0 0
outer loop
vertex 63.4 -29.1 48.5
vertex 63.4 -30 2
vertex 63.4 14.7 25.5
endloop
endfacet
facet normal 0.912 -0.236 -0.336
outer loop
vertex 76.3 40.2 40.3
vertex 75.9 44.5 36.2
vertex 79.2 52.7 39.4
endloop
endfacet
facet normal 0.928 0.093 -0.361
outer loop
vertex 79.2 52.7 39.4
vertex 78.6 60.2 39.8
vertex 79.6 55.3 41.1
endloop
endfacet
facet normal 0.778 0.526 -0.344
outer loop
vertex 73.4 65.4 36
vertex 75.1 65.7 40.3
vertex 78.6 60.2 39.8
endloop
endfacet
facet normal 0.002 1 0
outer loop
vertex -49.1 63.4 2.1
vertex -49.2 63.4 48.4
vertex 16.3 63.3 44.2
endloop
endfacet
facet normal -0.517 0.828 -0.218
outer loop
vertex 30.1 67.7 31.6
vertex 28.8 69.2 40.4
vertex 40.8 76.7 40.4
endloop
endfacet
facet normal 0.676 0.696 -0.244
outer loop
vertex 66.2 72.8 35.9
vertex 65.3 75.5 41.1
vertex 75.1 65.7 40.3
endloop
endfacet
facet normal 0.545 0.779 -0.31
outer loop
vertex 65.3 75.5 41.1
vertex 66.2 72.8 35.9
vertex 60.1 78.7 40
endloop
endfacet
facet normal -0.265 0.847 -0.461
outer loop
vertex 48.5 79 40.2
vertex 45 74.8 34.5
vertex 40.8 76.7 40.4
endloop
endfacet
facet normal 0.148 -0.871 -0.469
outer loop
vertex 0.3 -62.1 40.5
vertex -1.2 -63 41.7
vertex -7.5 -62.4 38.6
endloop
endfacet
facet normal -0.303 -0.002 -0.953
outer loop
vertex 9.1 -62.1 37.7
vertex 0.3 -62.1 40.5
vertex 0.9 -57.8 40.3
endloop
endfacet
facet normal 0.181 -0.071 -0.981
outer loop
vertex 0.3 -62.1 40.5
vertex -6.9 -58.3 38.9
vertex 0.9 -57.8 40.3
endloop
endfacet
facet normal -0.707 -0.707 0
outer loop
vertex -50.9 -54.2 49
vertex -54.1 -51 49
vertex -51.2 -53.9 1.4
endloop
endfacet
facet normal -0.251 0.968 -0.002
outer loop
vertex -55 61.8 0.6
vertex -55 61.9 49.1
vertex -49.2 63.4 48.4
endloop
endfacet
facet normal -0.093 -0.979 0.179
outer loop
vertex -1.2 -63 41.7
vertex 4.4 -62.8 45.7
vertex -19.5 -62.8 33.3
endloop
endfacet
facet normal -0.203 -0.644 -0.737
outer loop
vertex 10.4 -63 38.5
vertex -1.2 -63 41.7
vertex 0.3 -62.1 40.5
endloop
endfacet
facet normal -0.802 -0.597 0
outer loop
vertex -54.1 -51 49
vertex -57.9 -45.9 48.8
vertex -58.2 -45.5 1.4
endloop
endfacet
facet normal 1 0 0
outer loop
vertex 63.4 -29.1 48.5
vertex 63.4 14.7 25.5
vertex 63.4 17.4 48.6
endloop
endfacet
facet normal 0.863 -0.475 -0.174
outer loop
vertex 69.4 30.3 36.7
vertex 71.6 32.1 42.7
vertex 66.7 25.1 37.5
endloop
endfacet
facet normal 0.901 -0.235 -0.364
outer loop
vertex 76.3 40.2 40.3
vertex 79.2 52.7 39.4
vertex 79.1 48.3 42
endloop
endfacet
facet normal -0.889 0.458 0.002
outer loop
vertex -62.9 52.3 48.7
vertex -59.7 58.5 49.3
vertex -62.6 53.1 1.2
endloop
endfacet
facet normal -0.05 0.999 0.013
outer loop
vertex 17.5 63.3 48.7
vertex 18.5 63.5 37.4
vertex 16.3 63.3 44.2
endloop
endfacet
facet normal 0.836 -0.529 -0.148
outer loop
vertex 69.4 30.3 36.7
vertex 76.3 40.2 40.3
vertex 71.6 32.1 42.7
endloop
endfacet
facet normal 0.002 -1 -0.005
outer loop
vertex -19.5 -62.8 33.3
vertex 4.4 -62.8 45.7
vertex -32.5 -62.9 48.7
endloop
endfacet
facet normal 0.943 -0.333 -0.02
outer loop
vertex 63.4 18.1 37.2
vertex 65 21.9 49
vertex 63.4 17.4 48.6
endloop
endfacet
facet normal -0.427 0.904 -0.005
outer loop
vertex 24.3 66.3 49
vertex 23.8 66 37
vertex 18.5 63.5 37.4
endloop
endfacet
facet normal 0.01 -0.999 0.036
outer loop
vertex 10.4 -63 38.5
vertex 4.4 -62.8 45.7
vertex -1.2 -63 41.7
endloop
endfacet
facet normal 0.436 -0.9 -0.005
outer loop
vertex 39.9 -61.5 48.1
vertex 47.2 -57.9 36.8
vertex 45.9 -58.6 49
endloop
endfacet
facet normal 0.904 -0.427 0.015
outer loop
vertex 63.4 18.1 37.2
vertex 66.7 25.1 37.5
vertex 65 21.9 49
endloop
endfacet
facet normal -0.54 0.842 0.001
outer loop
vertex 28.8 69.2 40.4
vertex 23.8 66 37
vertex 24.3 66.3 49
endloop
endfacet
facet normal 0.707 0.707 0
outer loop
vertex 65.3 75.5 49
vertex 75.1 65.7 40.3
vertex 65.3 75.5 41.1
endloop
endfacet
facet normal -0.003 -1 -0.004
outer loop
vertex 22 -62.8 32
vertex 33.3 -62.9 48.7
vertex 4.4 -62.8 45.7
endloop
endfacet
facet normal 0.988 -0.151 0.005
outer loop
vertex 62.4 -35.6 49.5
vertex 63.2 -30.7 39.4
vertex 63.4 -29.1 48.5
endloop
endfacet
facet normal 0.842 0.538 -0.027
outer loop
vertex 75.1 65.7 40.3
vertex 78.9 60.2 49
vertex 78.6 60.2 39.8
endloop
endfacet
facet normal -0.403 0.915 -0.019
outer loop
vertex 24.3 66.3 49
vertex 18.5 63.5 37.4
vertex 17.5 63.3 48.7
endloop
endfacet
facet normal -0.53 0.848 -0.034
outer loop
vertex 28.8 69.2 40.4
vertex 36.4 74.3 49.2
vertex 40.8 76.7 40.4
endloop
endfacet
facet normal 0.524 0.852 0
outer loop
vertex 65.3 75.5 41.1
vertex 60.1 78.7 40
vertex 65.3 75.5 49
endloop
endfacet
facet normal -0.076 0.996 -0.038
outer loop
vertex 54.9 79.8 48.4
vertex 55.2 79.5 40
vertex 48.5 79 40.2
endloop
endfacet
facet normal 0.806 -0.591 0.036
outer loop
vertex 71.6 32.1 42.7
vertex 68.8 28.7 49.7
vertex 66.7 25.1 37.5
endloop
endfacet
facet normal 0.947 -0.317 -0.052
outer loop
vertex 76.3 40.2 40.3
vertex 79.1 48.3 42
vertex 77.6 42.8 48.2
endloop
endfacet
facet normal 1 -0.015 0.014
outer loop
vertex 79.1 48.3 42
vertex 79.2 52.7 39.4
vertex 79 48.3 49.4
endloop
endfacet
facet normal 0.988 -0.148 -0.046
outer loop
vertex 79.2 52.7 39.4
vertex 79.9 54.6 48.4
vertex 79 48.3 49.4
endloop
endfacet
facet normal 0.992 -0.118 -0.052
outer loop
vertex 79.9 54.6 48.4
vertex 79.2 52.7 39.4
vertex 79.6 55.3 41.1
endloop
endfacet
facet normal 0.981 0.194 -0.022
outer loop
vertex 79.6 55.3 41.1
vertex 78.6 60.2 39.8
vertex 79.9 54.6 48.4
endloop
endfacet
facet normal 0.825 0.565 -0.004
outer loop
vertex 75 65.9 48.9
vertex 78.9 60.2 49
vertex 75.1 65.7 40.3
endloop
endfacet
facet normal 0.703 0.711 -0.008
outer loop
vertex 75.1 65.7 40.3
vertex 65.3 75.5 49
vertex 75 65.9 48.9
endloop
endfacet
facet normal 0.555 0.831 -0.025
outer loop
vertex 60.1 78.7 40
vertex 60.5 78.7 48.8
vertex 65.3 75.5 49
endloop
endfacet
facet normal 0.161 0.987 -0.007
outer loop
vertex 60.1 78.7 40
vertex 55.2 79.5 40
vertex 60.5 78.7 48.8
endloop
endfacet
facet normal 0.861 -0.508 -0.027
outer loop
vertex 71.6 32.1 42.7
vertex 76.3 40.2 40.3
vertex 74.1 36 49.1
endloop
endfacet
facet normal 0.889 -0.457 0.004
outer loop
vertex 74.1 36 49.1
vertex 76.3 40.2 40.3
vertex 77.6 42.8 48.2
endloop
endfacet
facet normal -0.286 0.958 0.003
outer loop
vertex 48.5 79 40.2
vertex 40.8 76.7 40.4
vertex 48.6 79 49.4
endloop
endfacet
facet normal -0.126 0.992 0.001
outer loop
vertex 48.5 79 40.2
vertex 48.6 79 49.4
vertex 54.9 79.8 48.4
endloop
endfacet
facet normal 0.195 0.98 -0.028
outer loop
vertex 55.2 79.5 40
vertex 54.9 79.8 48.4
vertex 60.5 78.7 48.8
endloop
endfacet
facet normal 0 -0.999 -0.033
outer loop
vertex 4.4 -62.8 45.7
vertex 33.3 -62.9 48.7
vertex -32.5 -62.9 48.7
endloop
endfacet
facet normal 0.549 -0.836 0.011
outer loop
vertex 47.2 -57.9 36.8
vertex 51.4 -55 48.1
vertex 45.9 -58.6 49
endloop
endfacet
facet normal -0.958 -0.287 0.005
outer loop
vertex -60.5 -40.7 49
vertex -62.9 -32.7 48.6
vertex -62.8 -33.1 44.8
endloop
endfacet
facet normal -1 0 -0.026
outer loop
vertex -62.9 -32.7 48.6
vertex -62.9 52.3 48.7
vertex -62.8 -33.1 44.8
endloop
endfacet
facet normal 0.873 -0.487 -0.007
outer loop
vertex 68.8 28.7 49.7
vertex 65 21.9 49
vertex 66.7 25.1 37.5
endloop
endfacet
facet normal 0.81 -0.585 0.04
outer loop
vertex 74.1 36 49.1
vertex 68.8 28.7 49.7
vertex 71.6 32.1 42.7
endloop
endfacet
facet normal -1 -0.001 0
outer loop
vertex -62.8 -33.1 44.8
vertex -62.9 52.3 48.7
vertex -62.9 51.3 45.2
endloop
endfacet
facet normal 0.968 -0.249 0.013
outer loop
vertex 77.6 42.8 48.2
vertex 79.1 48.3 42
vertex 79 48.3 49.4
endloop
endfacet
facet normal 0.002 1 0
outer loop
vertex 16.3 63.3 44.2
vertex -49.2 63.4 48.4
vertex 17.5 63.3 48.7
endloop
endfacet
facet normal -0.551 0.834 -0.007
outer loop
vertex 36.4 74.3 49.2
vertex 28.8 69.2 40.4
vertex 24.3 66.3 49
endloop
endfacet
facet normal -0.433 0.901 0.03
outer loop
vertex 36.4 74.3 49.2
vertex 42.9 77.4 49.8
vertex 40.8 76.7 40.4
endloop
endfacet
facet normal -0.271 0.963 -0.011
outer loop
vertex 40.8 76.7 40.4
vertex 42.9 77.4 49.8
vertex 48.6 79 49.4
endloop
endfacet
facet normal 0.983 0.179 -0.032
outer loop
vertex 79.9 54.6 48.4
vertex 78.6 60.2 39.8
vertex 78.9 60.2 49
endloop
endfacet
facet normal -0.17 -0.739 0.652
outer loop
vertex -32.5 -62.9 48.7
vertex -33.5 -61.7 49.8
vertex -39.6 -61 49
endloop
endfacet
facet normal 0.332 -0.828 0.452
outer loop
vertex 37.2 -61.6 49.9
vertex 39.9 -61.5 48.1
vertex 45.9 -58.6 49
endloop
endfacet
facet normal 0.545 -0.73 0.413
outer loop
vertex 51.4 -55 48.1
vertex 46.9 -57.4 49.8
vertex 45.9 -58.6 49
endloop
endfacet
facet normal 0.714 -0.661 0.232
outer loop
vertex 54.5 -51.9 47.4
vertex 57 -48.5 49.4
vertex 51.4 -55 48.1
endloop
endfacet
facet normal -0.152 0.834 0.531
outer loop
vertex -49.2 63.4 48.4
vertex -55 61.9 49.1
vertex -50.5 62.4 49.6
endloop
endfacet
facet normal 0.224 -0.933 0.284
outer loop
vertex 33.3 -62.9 48.7
vertex 39.9 -61.5 48.1
vertex 37.2 -61.6 49.9
endloop
endfacet
facet normal 0.541 -0.586 0.603
outer loop
vertex 51.4 -55 48.1
vertex 57 -48.5 49.4
vertex 46.9 -57.4 49.8
endloop
endfacet
facet normal 0.757 -0.275 0.593
outer loop
vertex 59.5 -44.3 48.8
vertex 61.3 -40 48.5
vertex 60.9 -38.3 49.8
endloop
endfacet
facet normal 0.703 -0.32 0.635
outer loop
vertex 61.3 -40 48.5
vertex 62.4 -35.6 49.5
vertex 60.9 -38.3 49.8
endloop
endfacet
facet normal 0.707 0 0.707
outer loop
vertex 62.1 19.3 49.8
vertex 62.4 -35.6 49.5
vertex 63.4 -29.1 48.5
endloop
endfacet
facet normal 0.677 -0.002 0.736
outer loop
vertex 63.4 17.4 48.6
vertex 62.1 19.3 49.8
vertex 63.4 -29.1 48.5
endloop
endfacet
facet normal 0.762 -0.317 0.565
outer loop
vertex 77.6 42.8 48.2
vertex 79 48.3 49.4
vertex 74.1 36 49.1
endloop
endfacet
facet normal -0.701 0.299 0.647
outer loop
vertex -61.8 52.5 49.8
vertex -59.7 58.5 49.3
vertex -62.9 52.3 48.7
endloop
endfacet
facet normal 0.441 0.317 0.84
outer loop
vertex 78.9 60.2 49
vertex 75 65.9 48.9
vertex 76.9 60.6 49.9
endloop
endfacet
facet normal -0.002 0.769 0.639
outer loop
vertex -49.2 63.4 48.4
vertex -50.5 62.4 49.6
vertex 17.5 63.3 48.7
endloop
endfacet
facet normal 0.026 0.696 0.718
outer loop
vertex 48.6 79 49.4
vertex 59.1 78.2 49.8
vertex 54.9 79.8 48.4
endloop
endfacet
facet normal 0.119 0.812 0.572
outer loop
vertex 60.5 78.7 48.8
vertex 54.9 79.8 48.4
vertex 59.1 78.2 49.8
endloop
endfacet
facet normal 0 -0.676 0.737
outer loop
vertex -32.5 -62.9 48.7
vertex 33.3 -62.9 48.7
vertex -33.5 -61.7 49.8
endloop
endfacet
facet normal 0 -0.678 0.735
outer loop
vertex -33.5 -61.7 49.8
vertex 33.3 -62.9 48.7
vertex 37.2 -61.6 49.9
endloop
endfacet
facet normal -0.158 -0.304 0.939
outer loop
vertex -45.2 -58.4 48.9
vertex -39.6 -61 49
vertex -33.5 -61.7 49.8
endloop
endfacet
facet normal -0.001 0.025 1
outer loop
vertex 46.9 -57.4 49.8
vertex -30.7 -57.5 49.7
vertex -33.5 -61.7 49.8
endloop
endfacet
facet normal -0.001 0.027 1
outer loop
vertex 37.2 -61.6 49.9
vertex 46.9 -57.4 49.8
vertex -33.5 -61.7 49.8
endloop
endfacet
facet normal 0.306 -0.691 0.654
outer loop
vertex 45.9 -58.6 49
vertex 46.9 -57.4 49.8
vertex 37.2 -61.6 49.9
endloop
endfacet
facet normal -0.166 -0.335 0.928
outer loop
vertex -33.5 -61.7 49.8
vertex -49.1 -53.7 49.9
vertex -45.2 -58.4 48.9
endloop
endfacet
facet normal -0.304 -0.433 0.849
outer loop
vertex -50.9 -54.2 49
vertex -45.2 -58.4 48.9
vertex -49.1 -53.7 49.9
endloop
endfacet
facet normal 0.012 0.016 1
outer loop
vertex -30.7 -57.5 49.7
vertex -58.1 -42.9 49.8
vertex -33.5 -61.7 49.8
endloop
endfacet
facet normal 0.019 0.025 0.999
outer loop
vertex -58.1 -42.9 49.8
vertex -49.1 -53.7 49.9
vertex -33.5 -61.7 49.8
endloop
endfacet
facet normal -0.001 -0.009 1
outer loop
vertex 46.9 -57.4 49.8
vertex -58.1 -42.9 49.8
vertex -30.7 -57.5 49.7
endloop
endfacet
facet normal -0.342 -0.342 0.875
outer loop
vertex -50.9 -54.2 49
vertex -49.1 -53.7 49.9
vertex -54.1 -51 49
endloop
endfacet
facet normal -0.295 -0.237 0.926
outer loop
vertex -54.1 -51 49
vertex -49.1 -53.7 49.9
vertex -58.1 -42.9 49.8
endloop
endfacet
facet normal 0.111 -0.081 0.991
outer loop
vertex 57 -48.5 49.4
vertex 60.9 -38.3 49.8
vertex 46.9 -57.4 49.8
endloop
endfacet
facet normal -0.458 -0.308 0.834
outer loop
vertex -54.1 -51 49
vertex -58.1 -42.9 49.8
vertex -57.9 -45.9 48.8
endloop
endfacet
facet normal 0.626 -0.268 0.732
outer loop
vertex 59.5 -44.3 48.8
vertex 60.9 -38.3 49.8
vertex 57 -48.5 49.4
endloop
endfacet
facet normal -0.537 -0.299 0.789
outer loop
vertex -57.9 -45.9 48.8
vertex -58.1 -42.9 49.8
vertex -60.5 -40.7 49
endloop
endfacet
facet normal -0.742 -0.191 0.642
outer loop
vertex -60.5 -40.7 49
vertex -62 -32.5 49.7
vertex -62.9 -32.7 48.6
endloop
endfacet
facet normal -0.438 -0.156 0.885
outer loop
vertex -58.1 -42.9 49.8
vertex -62 -32.5 49.7
vertex -60.5 -40.7 49
endloop
endfacet
facet normal 0 0 1
outer loop
vertex 60.9 -38.3 49.8
vertex 62.1 19.3 49.8
vertex 46.9 -57.4 49.8
endloop
endfacet
facet normal -0.029 -0.001 1
outer loop
vertex -58.1 -42.9 49.8
vertex -61.8 52.5 49.8
vertex -62 -32.5 49.7
endloop
endfacet
facet normal -0.774 -0.001 0.633
outer loop
vertex -62.9 -32.7 48.6
vertex -62 -32.5 49.7
vertex -62.9 52.3 48.7
endloop
endfacet
facet normal 0.203 -0.004 0.979
outer loop
vertex 62.4 -35.6 49.5
vertex 62.1 19.3 49.8
vertex 60.9 -38.3 49.8
endloop
endfacet
facet normal -0.707 0.001 0.707
outer loop
vertex -62 -32.5 49.7
vertex -61.8 52.5 49.8
vertex -62.9 52.3 48.7
endloop
endfacet
facet normal 0 0 1
outer loop
vertex 46.9 -57.4 49.8
vertex 62.1 19.3 49.8
vertex -58.1 -42.9 49.8
endloop
endfacet
facet normal 0.45 -0.236 0.861
outer loop
vertex 63.4 17.4 48.6
vertex 65 21.9 49
vertex 62.1 19.3 49.8
endloop
endfacet
facet normal 0.548 -0.383 0.743
outer loop
vertex 65 21.9 49
vertex 68.8 28.7 49.7
vertex 62.1 19.3 49.8
endloop
endfacet
facet normal 0.067 -0.037 0.997
outer loop
vertex 68.8 28.7 49.7
vertex 77.3 46.7 49.8
vertex 62.1 19.3 49.8
endloop
endfacet
facet normal 0 0 1
outer loop
vertex 62.1 19.3 49.8
vertex 77.3 46.7 49.8
vertex -58.1 -42.9 49.8
endloop
endfacet
facet normal 0.323 -0.158 0.933
outer loop
vertex 74.1 36 49.1
vertex 77.3 46.7 49.8
vertex 68.8 28.7 49.7
endloop
endfacet
facet normal 0 0 1
outer loop
vertex 77.3 46.7 49.8
vertex 59.1 78.2 49.8
vertex -58.1 -42.9 49.8
endloop
endfacet
facet normal 0 0 1
outer loop
vertex -57.6 59.2 49.8
vertex -61.8 52.5 49.8
vertex -58.1 -42.9 49.8
endloop
endfacet
facet normal 0.376 -0.172 0.91
outer loop
vertex 74.1 36 49.1
vertex 79 48.3 49.4
vertex 77.3 46.7 49.8
endloop
endfacet
facet normal 0 0 1
outer loop
vertex -58.1 -42.9 49.8
vertex 17 61.7 49.8
vertex -57.6 59.2 49.8
endloop
endfacet
facet normal 0.229 0 0.973
outer loop
vertex 79 48.3 49.4
vertex 76.9 60.6 49.9
vertex 77.3 46.7 49.8
endloop
endfacet
facet normal 0 0 1
outer loop
vertex 59.1 78.2 49.8
vertex 17 61.7 49.8
vertex -58.1 -42.9 49.8
endloop
endfacet
facet normal 0.416 0.034 0.909
outer loop
vertex 78.9 60.2 49
vertex 76.9 60.6 49.9
vertex 79 48.3 49.4
endloop
endfacet
facet normal 0.637 0.031 0.77
outer loop
vertex 79 48.3 49.4
vertex 79.9 54.6 48.4
vertex 78.9 60.2 49
endloop
endfacet
facet normal -0.284 0.178 0.942
outer loop
vertex -57.6 59.2 49.8
vertex -59.7 58.5 49.3
vertex -61.8 52.5 49.8
endloop
endfacet
facet normal -0.362 0.544 0.757
outer loop
vertex -57.6 59.2 49.8
vertex -55 61.9 49.1
vertex -59.7 58.5 49.3
endloop
endfacet
facet normal 0 0 1
outer loop
vertex 59.1 78.2 49.8
vertex 28.7 67.5 49.8
vertex 17 61.7 49.8
endloop
endfacet
facet normal -0.143 0.376 0.916
outer loop
vertex -50.5 62.4 49.6
vertex -55 61.9 49.1
vertex -57.6 59.2 49.8
endloop
endfacet
facet normal -0.002 0.067 0.998
outer loop
vertex 17 61.7 49.8
vertex -50.5 62.4 49.6
vertex -57.6 59.2 49.8
endloop
endfacet
facet normal 0.003 0.566 0.825
outer loop
vertex 17.5 63.3 48.7
vertex -50.5 62.4 49.6
vertex 17 61.7 49.8
endloop
endfacet
facet normal -0.021 -0.008 1
outer loop
vertex 76.9 60.6 49.9
vertex 68.4 70.7 49.8
vertex 77.3 46.7 49.8
endloop
endfacet
facet normal -0.298 0.602 0.74
outer loop
vertex 24.3 66.3 49
vertex 17.5 63.3 48.7
vertex 17 61.7 49.8
endloop
endfacet
facet normal 0.332 0.289 0.898
outer loop
vertex 76.9 60.6 49.9
vertex 75 65.9 48.9
vertex 68.4 70.7 49.8
endloop
endfacet
facet normal -0.299 0.603 0.74
outer loop
vertex 28.7 67.5 49.8
vertex 24.3 66.3 49
vertex 17 61.7 49.8
endloop
endfacet
facet normal 0 0 1
outer loop
vertex 68.4 70.7 49.8
vertex 59.1 78.2 49.8
vertex 77.3 46.7 49.8
endloop
endfacet
facet normal -0.264 0.378 0.887
outer loop
vertex 28.7 67.5 49.8
vertex 36.4 74.3 49.2
vertex 24.3 66.3 49
endloop
endfacet
facet normal -0.26 0.373 0.891
outer loop
vertex 42.9 77.4 49.8
vertex 36.4 74.3 49.2
vertex 28.7 67.5 49.8
endloop
endfacet
facet normal 0.401 0.397 0.826
outer loop
vertex 75 65.9 48.9
vertex 65.3 75.5 49
vertex 68.4 70.7 49.8
endloop
endfacet
facet normal 0 0 1
outer loop
vertex 59.1 78.2 49.8
vertex 42.9 77.4 49.8
vertex 28.7 67.5 49.8
endloop
endfacet
facet normal 0.256 0.318 0.913
outer loop
vertex 65.3 75.5 49
vertex 59.1 78.2 49.8
vertex 68.4 70.7 49.8
endloop
endfacet
facet normal -0.014 0.29 0.957
outer loop
vertex 59.1 78.2 49.8
vertex 48.6 79 49.4
vertex 42.9 77.4 49.8
endloop
endfacet
facet normal 0.341 0.558 0.756
outer loop
vertex 65.3 75.5 49
vertex 60.5 78.7 48.8
vertex 59.1 78.2 49.8
endloop
endfacet
facet normal -0.158 0 0.987
outer loop
vertex 0 -57.2 38.8
vertex -5 -57.2 38
vertex 0 -59 38.8
endloop
endfacet
facet normal -0.158 0 0.987
outer loop
vertex 0 -59 38.8
vertex -5 -57.2 38
vertex -5 -59 38
endloop
endfacet
facet normal -0.447 0 0.894
outer loop
vertex -5 -57.2 38
vertex -9.6 -57.2 35.7
vertex -5 -59 38
endloop
endfacet
facet normal -0.447 0 0.894
outer loop
vertex -5 -59 38
vertex -9.6 -57.2 35.7
vertex -9.6 -59 35.7
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0 -57.2 38.8
vertex -9.6 -57.2 35.7
vertex -5 -57.2 38
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 0 -59 38.8
vertex -5 -59 38
vertex -9.6 -59 35.7
endloop
endfacet
facet normal -0.707 0 0.707
outer loop
vertex -9.6 -57.2 35.7
vertex -13.2 -57.2 32.1
vertex -9.6 -59 35.7
endloop
endfacet
facet normal -0.707 0 0.707
outer loop
vertex -9.6 -59 35.7
vertex -13.2 -57.2 32.1
vertex -13.2 -59 32.1
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0 -57.2 38.8
vertex -13.2 -57.2 32.1
vertex -9.6 -57.2 35.7
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 0 -59 38.8
vertex -9.6 -59 35.7
vertex -13.2 -59 32.1
endloop
endfacet
facet normal -0.894 0 0.447
outer loop
vertex -13.2 -57.2 32.1
vertex -15.5 -57.2 27.5
vertex -13.2 -59 32.1
endloop
endfacet
facet normal -0.894 0 0.447
outer loop
vertex -13.2 -59 32.1
vertex -15.5 -57.2 27.5
vertex -15.5 -59 27.5
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0 -57.2 38.8
vertex -15.5 -57.2 27.5
vertex -13.2 -57.2 32.1
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 0 -59 38.8
vertex -13.2 -59 32.1
vertex -15.5 -59 27.5
endloop
endfacet
facet normal -0.987 0 0.158
outer loop
vertex -15.5 -57.2 27.5
vertex -16.3 -57.2 22.5
vertex -15.5 -59 27.5
endloop
endfacet
facet normal -0.987 0 0.158
outer loop
vertex -15.5 -59 27.5
vertex -16.3 -57.2 22.5
vertex -16.3 -59 22.5
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0 -57.2 38.8
vertex -16.3 -57.2 22.5
vertex -15.5 -57.2 27.5
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 0 -59 38.8
vertex -15.5 -59 27.5
vertex -16.3 -59 22.5
endloop
endfacet
facet normal -0.987 0 -0.158
outer loop
vertex -16.3 -57.2 22.5
vertex -15.5 -57.2 17.5
vertex -16.3 -59 22.5
endloop
endfacet
facet normal -0.987 0 -0.158
outer loop
vertex -16.3 -59 22.5
vertex -15.5 -57.2 17.5
vertex -15.5 -59 17.5
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0 -57.2 38.8
vertex -15.5 -57.2 17.5
vertex -16.3 -57.2 22.5
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 0 -59 38.8
vertex -16.3 -59 22.5
vertex -15.5 -59 17.5
endloop
endfacet
facet normal -0.894 0 -0.447
outer loop
vertex -15.5 -57.2 17.5
vertex -13.2 -57.2 12.9
vertex -15.5 -59 17.5
endloop
endfacet
facet normal -0.894 0 -0.447
outer loop
vertex -15.5 -59 17.5
vertex -13.2 -57.2 12.9
vertex -13.2 -59 12.9
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0 -57.2 38.8
vertex -13.2 -57.2 12.9
vertex -15.5 -57.2 17.5
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 0 -59 38.8
vertex -15.5 -59 17.5
vertex -13.2 -59 12.9
endloop
endfacet
facet normal -0.707 0 -0.707
outer loop
vertex -13.2 -57.2 12.9
vertex -9.6 -57.2 9.3
vertex -13.2 -59 12.9
endloop
endfacet
facet normal -0.707 0 -0.707
outer loop
vertex -13.2 -59 12.9
vertex -9.6 -57.2 9.3
vertex -9.6 -59 9.3
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0 -57.2 38.8
vertex -9.6 -57.2 9.3
vertex -13.2 -57.2 12.9
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 0 -59 38.8
vertex -13.2 -59 12.9
vertex -9.6 -59 9.3
endloop
endfacet
facet normal -0.447 0 -0.894
outer loop
vertex -9.6 -57.2 9.3
vertex -5 -57.2 7
vertex -9.6 -59 9.3
endloop
endfacet
facet normal -0.447 0 -0.894
outer loop
vertex -9.6 -59 9.3
vertex -5 -57.2 7
vertex -5 -59 7
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0 -57.2 38.8
vertex -5 -57.2 7
vertex -9.6 -57.2 9.3
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 0 -59 38.8
vertex -9.6 -59 9.3
vertex -5 -59 7
endloop
endfacet
facet normal -0.158 0 -0.987
outer loop
vertex -5 -57.2 7
vertex 0 -57.2 6.2
vertex -5 -59 7
endloop
endfacet
facet normal -0.158 0 -0.987
outer loop
vertex -5 -59 7
vertex 0 -57.2 6.2
vertex 0 -59 6.2
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0 -57.2 38.8
vertex 0 -57.2 6.2
vertex -5 -57.2 7
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 0 -59 38.8
vertex -5 -59 7
vertex 0 -59 6.2
endloop
endfacet
facet normal 0.158 0 -0.987
outer loop
vertex 0 -57.2 6.2
vertex 5 -57.2 7
vertex 0 -59 6.2
endloop
endfacet
facet normal 0.158 0 -0.987
outer loop
vertex 0 -59 6.2
vertex 5 -57.2 7
vertex 5 -59 7
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0 -57.2 38.8
vertex 5 -57.2 7
vertex 0 -57.2 6.2
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 0 -59 38.8
vertex 0 -59 6.2
vertex 5 -59 7
endloop
endfacet
facet normal 0.447 0 -0.894
outer loop
vertex 5 -57.2 7
vertex 9.6 -57.2 9.3
vertex 5 -59 7
endloop
endfacet
facet normal 0.447 0 -0.894
outer loop
vertex 5 -59 7
vertex 9.6 -57.2 9.3
vertex 9.6 -59 9.3
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0 -57.2 38.8
vertex 9.6 -57.2 9.3
vertex 5 -57.2 7
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 0 -59 38.8
vertex 5 -59 7
vertex 9.6 -59 9.3
endloop
endfacet
facet normal 0.707 0 -0.707
outer loop
vertex 9.6 -57.2 9.3
vertex 13.2 -57.2 12.9
vertex 9.6 -59 9.3
endloop
endfacet
facet normal 0.707 0 -0.707
outer loop
vertex 9.6 -59 9.3
vertex 13.2 -57.2 12.9
vertex 13.2 -59 12.9
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0 -57.2 38.8
vertex 13.2 -57.2 12.9
vertex 9.6 -57.2 9.3
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 0 -59 38.8
vertex 9.6 -59 9.3
vertex 13.2 -59 12.9
endloop
endfacet
facet normal 0.894 0 -0.447
outer loop
vertex 13.2 -57.2 12.9
vertex 15.5 -57.2 17.5
vertex 13.2 -59 12.9
endloop
endfacet
facet normal 0.894 0 -0.447
outer loop
vertex 13.2 -59 12.9
vertex 15.5 -57.2 17.5
vertex 15.5 -59 17.5
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0 -57.2 38.8
vertex 15.5 -57.2 17.5
vertex 13.2 -57.2 12.9
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 0 -59 38.8
vertex 13.2 -59 12.9
vertex 15.5 -59 17.5
endloop
endfacet
facet normal 0.987 0 -0.158
outer loop
vertex 15.5 -57.2 17.5
vertex 16.3 -57.2 22.5
vertex 15.5 -59 17.5
endloop
endfacet
facet normal 0.987 0 -0.158
outer loop
vertex 15.5 -59 17.5
vertex 16.3 -57.2 22.5
vertex 16.3 -59 22.5
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0 -57.2 38.8
vertex 16.3 -57.2 22.5
vertex 15.5 -57.2 17.5
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 0 -59 38.8
vertex 15.5 -59 17.5
vertex 16.3 -59 22.5
endloop
endfacet
facet normal 0.987 0 0.158
outer loop
vertex 16.3 -57.2 22.5
vertex 15.5 -57.2 27.5
vertex 16.3 -59 22.5
endloop
endfacet
facet normal 0.987 0 0.158
outer loop
vertex 16.3 -59 22.5
vertex 15.5 -57.2 27.5
vertex 15.5 -59 27.5
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0 -57.2 38.8
vertex 15.5 -57.2 27.5
vertex 16.3 -57.2 22.5
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 0 -59 38.8
vertex 16.3 -59 22.5
vertex 15.5 -59 27.5
endloop
endfacet
facet normal 0.894 0 0.447
outer loop
vertex 15.5 -57.2 27.5
vertex 13.2 -57.2 32.1
vertex 15.5 -59 27.5
endloop
endfacet
facet normal 0.894 0 0.447
outer loop
vertex 15.5 -59 27.5
vertex 13.2 -57.2 32.1
vertex 13.2 -59 32.1
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0 -57.2 38.8
vertex 13.2 -57.2 32.1
vertex 15.5 -57.2 27.5
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 0 -59 38.8
vertex 15.5 -59 27.5
vertex 13.2 -59 32.1
endloop
endfacet
facet normal 0.707 0 0.707
outer loop
vertex 13.2 -57.2 32.1
vertex 9.6 -57.2 35.7
vertex 13.2 -59 32.1
endloop
endfacet
facet normal 0.707 0 0.707
outer loop
vertex 13.2 -59 32.1
vertex 9.6 -57.2 35.7
vertex 9.6 -59 35.7
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0 -57.2 38.8
vertex 9.6 -57.2 35.7
vertex 13.2 -57.2 32.1
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 0 -59 38.8
vertex 13.2 -59 32.1
vertex 9.6 -59 35.7
endloop
endfacet
facet normal 0.447 0 0.894
outer loop
vertex 9.6 -57.2 35.7
vertex 5 -57.2 38
vertex 9.6 -59 35.7
endloop
endfacet
facet normal 0.447 0 0.894
outer loop
vertex 9.6 -59 35.7
vertex 5 -57.2 38
vertex 5 -59 38
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0 -57.2 38.8
vertex 5 -57.2 38
vertex 9.6 -57.2 35.7
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 0 -59 38.8
vertex 9.6 -59 35.7
vertex 5 -59 38
endloop
endfacet
facet normal 0.158 0 0.987
outer loop
vertex 5 -57.2 38
vertex 0 -57.2 38.8
vertex 5 -59 38
endloop
endfacet
facet normal 0.158 0 0.987
outer loop
vertex 5 -59 38
vertex 0 -57.2 38.8
vertex 0 -59 38.8
endloop
endfacet
facet normal 0 -0.394 0.919
outer loop
vertex 60 -31 31
vertex 60 -34.5 29.5
vertex 65 -31 31
endloop
endfacet
facet normal 0 -0.394 0.919
outer loop
vertex 65 -31 31
vertex 60 -34.5 29.5
vertex 65 -34.5 29.5
endloop
endfacet
facet normal 0 -0.919 0.394
outer loop
vertex 60 -34.5 29.5
vertex 60 -36 26
vertex 65 -34.5 29.5
endloop
endfacet
facet normal 0 -0.919 0.394
outer loop
vertex 65 -34.5 29.5
vertex 60 -36 26
vertex 65 -36 26
endloop
endfacet
facet normal -1 0 0
outer loop
vertex 60 -31 31
vertex 60 -36 26
vertex 60 -34.5 29.5
endloop
endfacet
facet normal 1 0 0
outer loop
vertex 65 -31 31
vertex 65 -34.5 29.5
vertex 65 -36 26
endloop
endfacet
facet normal 0 -0.919 -0.394
outer loop
vertex 60 -36 26
vertex 60 -34.5 22.5
vertex 65 -36 26
endloop
endfacet
facet normal 0 -0.919 -0.394
outer loop
vertex 65 -36 26
vertex 60 -34.5 22.5
vertex 65 -34.5 22.5
endloop
endfacet
facet normal -1 0 0
outer loop
vertex 60 -31 31
vertex 60 -34.5 22.5
vertex 60 -36 26
endloop
endfacet
facet normal 1 0 0
outer loop
vertex 65 -31 31
vertex 65 -36 26
vertex 65 -34.5 22.5
endloop
endfacet
facet normal 0 -0.394 -0.919
outer loop
vertex 60 -34.5 22.5
vertex 60 -31 21
vertex 65 -34.5 22.5
endloop
endfacet
facet normal 0 -0.394 -0.919
outer loop
vertex 65 -34.5 22.5
vertex 60 -31 21
vertex 65 -31 21
endloop
endfacet
facet normal -1 0 0
outer loop
vertex 60 -31 31
vertex 60 -31 21
vertex 60 -34.5 22.5
endloop
endfacet
facet normal 1 0 0
outer loop
vertex 65 -31 31
vertex 65 -34.5 22.5
vertex 65 -31 21
endloop
endfacet
facet normal 0 0.394 -0.919
outer loop
vertex 60 -31 21
vertex 60 -27.5 22.5
vertex 65 -31 21
endloop
endfacet
facet normal 0 0.394 -0.919
outer loop
vertex 65 -31 21
vertex 60 -27.5 22.5
vertex 65 -27.5 22.5
endloop
endfacet
facet normal -1 0 0
outer loop
vertex 60 -31 31
vertex 60 -27.5 22.5
vertex 60 -31 21
endloop
endfacet
facet normal 1 0 0
outer loop
vertex 65 -31 31
vertex 65 -31 21
vertex 65 -27.5 22.5
endloop
endfacet
facet normal 0 0.919 -0.394
outer loop
vertex 60 -27.5 22.5
vertex 60 -26 26
vertex 65 -27.5 22.5
endloop
endfacet
facet normal 0 0.919 -0.394
outer loop
vertex 65 -27.5 22.5
vertex 60 -26 26
vertex 65 -26 26
endloop
endfacet
facet normal -1 0 0
outer loop
vertex 60 -31 31
vertex 60 -26 26
vertex 60 -27.5 22.5
endloop
endfacet
facet normal 1 0 0
outer loop
vertex 65 -31 31
vertex 65 -27.5 22.5
vertex 65 -26 26
endloop
endfacet
facet normal 0 0.919 0.394
outer loop
vertex 60 -26 26
vertex 60 -27.5 29.5
vertex 65 -26 26
endloop
endfacet
facet normal 0 0.919 0.394
outer loop
vertex 65 -26 26
vertex 60 -27.5 29.5
vertex 65 -27.5 29.5
endloop
endfacet
facet normal -1 0 0
outer loop
vertex 60 -31 31
vertex 60 -27.5 29.5
vertex 60 -26 26
endloop
endfacet
facet normal 1 0 0
outer loop
vertex 65 -31 31
vertex 65 -26 26
vertex 65 -27.5 29.5
endloop
endfacet
facet normal 0 0.394 0.919
outer loop
vertex 60 -27.5 29.5
vertex 60 -31 31
vertex 65 -27.5 29.5
endloop
endfacet
facet normal 0 0.394 0.919
outer loop
vertex 65 -27.5 29.5
vertex 60 -31 31
vertex 65 -31 31
endloop
endfacet
endsolid right
```

</details>
