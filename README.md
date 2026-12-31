# OpenAstroHarmonic

OpenAstroHarmonic is a 3D-printable, motorized wedge for [Zach Snow’s ZXS17 harmonic drive mount](https://www.printables.com/model/1616753-3d-printable-harmonic-drive-equatorial-telescope-m) and an EQ6-style tripod. It adjusts altitude and azimuth for polar alignment. The ZXS17 head handles tracking.

**Draft 28 passed a [loaded motion test](docs/validation.md).** With all observing equipment and the counterweight installed, the wedge moved up and down in altitude and left and right in azimuth. Maximum payload, long-term holding and positioning accuracy remain unmeasured.

## Start here

1. **Check compatibility.** The [bill of materials](docs/bom.md) covers one wedge. Supply your own ZXS17 head, tripod and drawbolt. The drive uses two 5 V 28BYJ-48 geared steppers. Two 16T-to-48T belt stages give altitude a 9:1 reduction. Azimuth uses a direct coupling to an M5 screw.
2. **Gather parts.** Use the [CSV checklist](docs/bom.csv) and [fastener totals](docs/bom.md#fastener-shopping-summary). Check rows marked **Verify** against your hardware before ordering or cutting.
3. **Print one layout.** [Choose the screen side](#choose-your-screen-side), then select the common parts and matching housing and lid. The display, level sensor and GPS are optional.
4. **Assemble and test unloaded.** Follow the [base](docs/base.md) and [altitude drive](docs/altitude.md) guides. Check [azimuth bearing retention](docs/base.md#azimuth-bearing-stack) before loading and [calibrate travel](docs/validation.md#altitude-calibration) before automatic corrections.

## Assembled mounts

| Left-hand screen | Right-hand screen |
| :---: | :---: |
| [![Left-hand display on the assembled mount](docs/previews/left.png)](docs/previews/left-assembly.stl) | [![Right-hand display on the assembled mount](docs/previews/right.png)](docs/previews/right-assembly.stl) |
| [Rotate the left assembly in 3D](docs/previews/left-assembly.stl) | [Rotate the right assembly in 3D](docs/previews/right-assembly.stl) |

Select a color render to open the detailed, monochrome 3D model on GitHub. Both views face the screen, so the counterweight appears on opposite sides. The ZXS17 head and tripod are shown for context.

The assembly previews are for viewing only. Use the [print files](#choose-your-screen-side) for fabrication.

[Build guides](#build-guides) · [Firmware and software](#firmware-and-software) · [Quick 3D previews in this README](#quick-3d-previews)

## Choose your screen side

Stand behind the rear thrust block and look toward the curved motor cover with the mount upright. Choose the side you want the round screen to face.

| Screen | Shared prints | Matching screen parts |
| --- | --- | --- |
| Left (+Y) | [20 common files](stl/common) | [Left housing, lid and display carrier](stl/left) |
| Right (−Y, original) | [20 common files](stl/common) | [Right housing, lid and display carrier](stl/right) |

**Use the common folder plus one side only.** A fully equipped build uses 23 of the 26 base STLs. Keep housing 028, lid 037 and carrier 200 together. The GPS antenna and receiver move to the opposite corner when you change sides. The OAE V1 board, USB and power ports keep their positions.

Both versions use the same yoke, tripod saddle 215 and 9:1 drive. **Upgrading from screws installed inside the housing?** Replace both 028 and 215 together. The [six saddle screws now enter from below](docs/base.md#tripod-and-housing) so the electronics can stay enclosed during saddle removal. With the current saddle, [switching sides](docs/base.md#screen-orientation) requires just the three matching prints. Check the sensor orientation and GPS cable before closing the housing.

**Choose one GPS antenna cover (011)** for either screen layout. Keep housing 028, lid 037 and the original screws.

- **NEO-6M** — Use the [original 011 cover](stl/common/011-GPS-cover-unfilled.stl) included in the common set.
- **DORHEA ATGM336H** — For the 20 × 6 mm antenna, skip the common 011 and print the [optional cover](stl/optional/ATGM336H/011-ATGM336H.stl). See the [installation guide](stl/optional/ATGM336H/README.md) and [STEP model](stl/optional/ATGM336H/011-ATGM336H.step). The receiver board needs a separate mount.

**Optional ZXS17 cover** · The [windowless cover without the electronics bay](stl/optional/zxs17-solid-no-bay.stl) fits either screen layout. It replaces the stock head cover and measures 113 × 140 × 118 mm. Check the internal wiring clearance before printing.

**9:1 motor service upgrade** · Use the [reinforced drive block](stl/common/drive-block.stl) with the [matching bearing caps and wide nut holders](stl/common/motor-service.stl). Reuse the 60 mm yoke and two-screw cover. The fixed Ø16 seats take no curved shims. Check your existing cam in the [optional socket sample](stl/optional/cam-test.stl) before printing the block. Follow the [updated tapping and installation steps](docs/altitude.md#drive-block-and-belts).

## Build guides

| What you need | Where to go |
| --- | --- |
| Source parts for one base | [Bill of materials](docs/bom.md) · [CSV](docs/bom.csv) |
| Find the OAE controller | [PCB and electronics](https://shop.openastrotech.com/products/openastroexplorer-electronics) · [Board files](https://github.com/OpenAstroTech/OpenAstroExplorer/tree/master/PCB) · [Wiring guide](https://wiki.openastrotech.com/en/Knowledge/Electronics) |
| Identify purchased parts and check measurements | [Hardware and base assembly](docs/base.md) |
| Print and assemble the two belt stages | [Altitude build guide](docs/altitude.md) |
| Configure motion and understand the design estimates | [Calibration and limitations](docs/validation.md) |
| Edit the CAD or regenerate the STLs | [Source and verification](docs/development.md) |

Download the [complete project ZIP](https://github.com/bretbenz84/OpenAstroHarmonic/archive/refs/heads/main.zip) to keep the files together. STL dimensions are in millimeters. Print one of each selected file. See the BOM for optional parts. The spacer file includes one spare ring.

The OAE controller uses two TMC2209 modules for RA and DEC and two A4988 modules for ALT and AZ. Check which modules are included with your board. The harmonic drive head, tripod and telescope are external to this project.

See [credits and geometry terms](NOTICE.md) for the source designs.

## Firmware and software

**The software comes from the earlier working mount.** The settings below preserve that build. The new 9:1 altitude drive changes how far the mount moves for a given motor command. Measure the new travel before enabling automatic corrections. See [altitude calibration](docs/validation.md).

### Level the tripod

The [OAE V1 firmware](firmware/esp32) reads the MPU-6050 and sends calibrated tilt to the [Seeed Studio XIAO SAMD21](firmware/xiao). The XIAO draws the round display so the mount controller can keep servicing the motors. With one tripod leg pointed north, the display identifies a leg to raise or lower and estimates the vertical adjustment for a 19-inch center-to-foot radius.

The original right-hand layout puts north on the right. The white dot moves over fixed red markings. The rings represent 0.5°, 1°, 2° and 4° from the center outward. The display shows **LEVEL** within 0.5° and **PERFECT** within 0.1°. It dims when level and sleeps after five stable minutes. Moving the base wakes it. The left-hand prints do not change the firmware orientation.

### Connect and align

The ESP32 runs the two 375:1 harmonic axes, the ALT/AZ adjustment motors and the NEO-6 GPS. A dedicated GPS serial connection leaves the level sensor and display on their own bus. GPS diagnostics distinguish incoming receiver data from a satellite fix.

The [Windows components](software) work together during polar alignment.

| Component | Why it is included |
| --- | --- |
| [OpenAstroTracker ASCOM 6.6.8.2](software/ASCOM) | Shares the mount connection. A later status request can recover a lost serial connection without replaying a movement command. Keep the server EXE and telescope DLL together. |
| [Three Point Polar Alignment 2.2.9.0](software/OatPaSync/TPPA) | N.I.N.A. uses solved images to measure polar error and offers a correction window to the selected controller. |
| [OAT PA Sync 1.0.2](software/OatPaSync) | Moves ALT and AZ during that window and waits for the motors to stop and settle before requesting the next exposure. This addresses streaked stars and failed plate solves when a correction overlaps a 5–8 second exposure. |
| [AvalonEdit 6.3.0.90](software/AvalonEdit) | Supplies the missing editor library that caused OATControl 1.3 to crash when opening the firmware dialog. Only needed if the library is missing. |

### Update the electronics in the housing

The [Windows firmware uploader](firmware/uploader) uses the existing mount USB connection. A paired ESP32 can receive a signed application update or relay a display update to the XIAO over I²C. This avoids pulling the ESP32 from its socket to update the assembled base. Initial programming still requires direct access. Each build needs its own pairing, and the default unpaired firmware leaves the updater disabled.

[Controller settings, wiring and builds](firmware/README.md) · [Windows setup and offline tests](software/README.md) · [Pairing and updates](firmware/uploader/README.md)

## Quick 3D previews

<details>
<summary>Rotate both simplified models here</summary>

Drag to rotate and scroll to zoom. For smoother curves and small hardware, open the [detailed assemblies](#assembled-mounts).

### Left-hand screen

```stl
solid left
facet normal -0.011 0.368 -0.93
outer loop
vertex -13.7 60.3 50.5
vertex 0.4 62 51
vertex 10.6 60.8 50.4
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex -32.2 52.9 50.4
vertex 10.6 60.8 50.4
vertex 24.3 56.8 50.4
endloop
endfacet
facet normal -0.005 0.025 -1
outer loop
vertex -13.7 60.3 50.5
vertex 10.6 60.8 50.4
vertex -32.2 52.9 50.4
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex -32.2 52.9 50.4
vertex 24.3 56.8 50.4
vertex 44.1 43.8 50.4
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex -61.3 7.2 50.4
vertex -32.2 52.9 50.4
vertex 44.1 43.8 50.4
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex -49.5 37.1 50.4
vertex -32.2 52.9 50.4
vertex -61.3 7.2 50.4
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex -61.3 7.2 50.4
vertex 44.1 43.8 50.4
vertex 39.4 -47.5 50.4
endloop
endfacet
facet normal -0.342 0.135 -0.93
outer loop
vertex -57.2 23.1 51.2
vertex -49.5 37.1 50.4
vertex -61.3 7.2 50.4
endloop
endfacet
facet normal 0.44 0.08 -0.895
outer loop
vertex 55.9 26.1 50.5
vertex 60.4 12.5 51.5
vertex 62 0.3 51.2
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex -50.5 -35.8 50.4
vertex -61.3 7.2 50.4
vertex 39.4 -47.5 50.4
endloop
endfacet
facet normal 0.211 0.023 -0.977
outer loop
vertex 55.9 26.1 50.5
vertex 62 0.3 51.2
vertex 60.3 -13.7 50.5
endloop
endfacet
facet normal 0.011 0.002 -1
outer loop
vertex 44.1 43.8 50.4
vertex 55.9 26.1 50.5
vertex 55 -27.9 50.4
endloop
endfacet
facet normal 0.015 0.002 -1
outer loop
vertex 55 -27.9 50.4
vertex 55.9 26.1 50.5
vertex 60.3 -13.7 50.5
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex 39.4 -47.5 50.4
vertex 44.1 43.8 50.4
vertex 55 -27.9 50.4
endloop
endfacet
facet normal -0.448 -0.072 -0.891
outer loop
vertex -57.9 -21.5 51
vertex -61.4 -7.1 51.6
vertex -61.3 7.2 50.4
endloop
endfacet
facet normal -0.156 -0.039 -0.987
outer loop
vertex -61.3 7.2 50.4
vertex -50.5 -35.8 50.4
vertex -57.9 -21.5 51
endloop
endfacet
facet normal 0.307 -0.244 -0.92
outer loop
vertex 55 -27.9 50.4
vertex 49 -37.7 51
vertex 39.4 -47.5 50.4
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex -38.3 -48.4 50.4
vertex -50.5 -35.8 50.4
vertex 39.4 -47.5 50.4
endloop
endfacet
facet normal 0.19 -0.371 -0.909
outer loop
vertex 15.4 -59.8 50.4
vertex 39.4 -47.5 50.4
vertex 28.5 -54.8 51.1
endloop
endfacet
facet normal -0.005 0.01 -1
outer loop
vertex -7.6 -61.4 50.5
vertex 39.4 -47.5 50.4
vertex 15.4 -59.8 50.4
endloop
endfacet
facet normal 0 -0.007 -1
outer loop
vertex -38.3 -48.4 50.4
vertex 39.4 -47.5 50.4
vertex -7.6 -61.4 50.5
endloop
endfacet
facet normal -0.082 -0.201 -0.976
outer loop
vertex -28.8 -54.7 50.9
vertex -38.3 -48.4 50.4
vertex -7.6 -61.4 50.5
endloop
endfacet
facet normal 0.036 -0.564 -0.825
outer loop
vertex -7.6 -61.4 50.5
vertex 15.4 -59.8 50.4
vertex 4.7 -61.5 51.1
endloop
endfacet
facet normal -0.673 0.737 -0.071
outer loop
vertex -32.2 52.9 50.4
vertex -49.5 37.1 50.4
vertex -38.9 48.3 66.1
endloop
endfacet
facet normal -0.968 0.251 -0.028
outer loop
vertex -57.2 23.1 51.2
vertex -61.3 7.2 50.4
vertex -57.6 23.2 66.1
endloop
endfacet
facet normal -0.301 -0.953 0.021
outer loop
vertex -6 -61.6 64.4
vertex -28.8 -54.7 50.9
vertex -7.6 -61.4 50.5
endloop
endfacet
facet normal -0.008 -1 -0.007
outer loop
vertex -7.6 -61.4 50.5
vertex 4.7 -61.5 51.1
vertex 4.8 -61.6 65.9
endloop
endfacet
facet normal 0.548 0.834 -0.06
outer loop
vertex 28.3 55.4 67.4
vertex 44.1 43.8 50.4
vertex 24.3 56.8 50.4
endloop
endfacet
facet normal 0.691 0.722 0.024
outer loop
vertex 44.1 43.8 50.4
vertex 36.9 50.1 68.2
vertex 48.6 38.9 68.1
endloop
endfacet
facet normal 0.936 -0.349 -0.045
outer loop
vertex 60.3 -13.7 50.5
vertex 57 -24.6 66.3
vertex 55 -27.9 50.4
endloop
endfacet
facet normal -0.213 -0.968 -0.135
outer loop
vertex -28.8 -54.7 50.9
vertex -6 -61.6 64.4
vertex -19.2 -59.1 67.3
endloop
endfacet
facet normal 0.118 0.993 0.017
outer loop
vertex 0.4 62 51
vertex 0.3 61.8 63.7
vertex 10.6 60.8 50.4
endloop
endfacet
facet normal -0.371 0.928 0.002
outer loop
vertex -13.7 60.3 50.5
vertex -32.2 52.9 50.4
vertex -10.6 61.5 67.2
endloop
endfacet
facet normal -0.949 0.303 -0.085
outer loop
vertex -57.6 23.2 66.1
vertex -61.3 7.2 50.4
vertex -60.1 15.7 67.3
endloop
endfacet
facet normal 0.555 -0.831 -0.032
outer loop
vertex 31.1 -53.7 67.4
vertex 28.5 -54.8 51.1
vertex 39.4 -47.5 50.4
endloop
endfacet
facet normal -0.12 0.993 0.015
outer loop
vertex 0.3 61.8 63.7
vertex 0.4 62 51
vertex -13.7 60.3 50.5
endloop
endfacet
facet normal 0.948 0.316 0.026
outer loop
vertex 60.4 12.5 51.5
vertex 55.9 26.1 50.5
vertex 61.7 7.3 67.1
endloop
endfacet
facet normal 0.991 0.131 -0.039
outer loop
vertex 60.4 12.5 51.5
vertex 61.7 7.3 67.1
vertex 62 0.3 51.2
endloop
endfacet
facet normal 0.853 -0.522 0.001
outer loop
vertex 57 -24.6 66.3
vertex 49 -37.7 51
vertex 55 -27.9 50.4
endloop
endfacet
facet normal -0.718 -0.695 -0.025
outer loop
vertex -38.2 -49.1 67.2
vertex -50.5 -35.8 50.4
vertex -38.3 -48.4 50.4
endloop
endfacet
facet normal 0.002 -1 -0.015
outer loop
vertex -7.6 -61.4 50.5
vertex 4.8 -61.6 65.9
vertex -6 -61.6 64.4
endloop
endfacet
facet normal -0.887 -0.46 0.034
outer loop
vertex -57.9 -21.5 51
vertex -50.5 -35.8 50.4
vertex -60.3 -15.6 68.1
endloop
endfacet
facet normal 0.042 0.998 -0.043
outer loop
vertex 10.6 60.8 50.4
vertex 0.3 61.8 63.7
vertex 6.7 61.8 70
endloop
endfacet
facet normal -0.797 0.605 -0.002
outer loop
vertex -52.8 32.8 68.2
vertex -46.5 41.1 67.5
vertex -49.5 37.1 50.4
endloop
endfacet
facet normal -0.986 0.168 -0.015
outer loop
vertex -61.3 7.2 50.4
vertex -61.6 6.9 67.1
vertex -60.1 15.7 67.3
endloop
endfacet
facet normal 0.992 -0.118 -0.042
outer loop
vertex 62 0.3 51.2
vertex 61.6 -9.3 68.6
vertex 60.3 -13.7 50.5
endloop
endfacet
facet normal -0.701 -0.711 -0.05
outer loop
vertex -50.5 -35.8 50.4
vertex -38.2 -49.1 67.2
vertex -47.8 -39.7 68.1
endloop
endfacet
facet normal -0.551 -0.834 -0.031
outer loop
vertex -28.8 -54.7 50.9
vertex -38.2 -49.1 67.2
vertex -38.3 -48.4 50.4
endloop
endfacet
facet normal 0.358 -0.932 -0.047
outer loop
vertex 28.5 -54.8 51.1
vertex 18.8 -59.4 68.4
vertex 15.4 -59.8 50.4
endloop
endfacet
facet normal 0.212 -0.977 -0.018
outer loop
vertex 15.4 -59.8 50.4
vertex 18.8 -59.4 68.4
vertex 8.6 -61.6 67.8
endloop
endfacet
facet normal 0.154 -0.987 -0.042
outer loop
vertex 15.4 -59.8 50.4
vertex 8.6 -61.6 67.8
vertex 4.7 -61.5 51.1
endloop
endfacet
facet normal -0.048 0.997 -0.063
outer loop
vertex -13.7 60.3 50.5
vertex -10.6 61.5 67.2
vertex 0.3 61.8 63.7
endloop
endfacet
facet normal 0.28 0.959 -0.052
outer loop
vertex 10.6 60.8 50.4
vertex 17.5 59.7 67.1
vertex 24.3 56.8 50.4
endloop
endfacet
facet normal -0.314 0.946 -0.081
outer loop
vertex -32.2 52.9 50.4
vertex -26.9 56.2 68.4
vertex -10.6 61.5 67.2
endloop
endfacet
facet normal 0.37 0.929 -0.011
outer loop
vertex 28.3 55.4 67.4
vertex 24.3 56.8 50.4
vertex 17.5 59.7 67.1
endloop
endfacet
facet normal 0.528 0.845 -0.085
outer loop
vertex 44.1 43.8 50.4
vertex 28.3 55.4 67.4
vertex 36.9 50.1 68.2
endloop
endfacet
facet normal -0.692 0.721 -0.047
outer loop
vertex -46.5 41.1 67.5
vertex -38.9 48.3 66.1
vertex -49.5 37.1 50.4
endloop
endfacet
facet normal 0.838 0.542 -0.063
outer loop
vertex 55.4 28.3 67.3
vertex 44.1 43.8 50.4
vertex 48.6 38.9 68.1
endloop
endfacet
facet normal 0.831 0.554 -0.048
outer loop
vertex 55.4 28.3 67.3
vertex 55.9 26.1 50.5
vertex 44.1 43.8 50.4
endloop
endfacet
facet normal 0.93 0.368 -0.02
outer loop
vertex 55.9 26.1 50.5
vertex 55.4 28.3 67.3
vertex 60 16.7 67.8
endloop
endfacet
facet normal -0.876 0.479 -0.047
outer loop
vertex -49.5 37.1 50.4
vertex -57.2 23.1 51.2
vertex -52.8 32.8 68.2
endloop
endfacet
facet normal -0.998 0.002 -0.063
outer loop
vertex -61.3 7.2 50.4
vertex -61.4 -7.1 51.6
vertex -62.5 0.2 69.2
endloop
endfacet
facet normal -0.99 -0.138 -0.005
outer loop
vertex -62.5 0.2 69.2
vertex -61.4 -7.1 51.6
vertex -60.3 -15.6 68.1
endloop
endfacet
facet normal 0.958 -0.288 0.001
outer loop
vertex 61.6 -9.3 68.6
vertex 57 -24.6 66.3
vertex 60.3 -13.7 50.5
endloop
endfacet
facet normal -0.971 -0.234 -0.056
outer loop
vertex -61.4 -7.1 51.6
vertex -57.9 -21.5 51
vertex -60.3 -15.6 68.1
endloop
endfacet
facet normal -0.927 -0.362 -0.1
outer loop
vertex -54.9 -29.5 68.4
vertex -60.3 -15.6 68.1
vertex -50.5 -35.8 50.4
endloop
endfacet
facet normal 0.869 -0.494 -0.031
outer loop
vertex 49.9 -37.2 68.3
vertex 49 -37.7 51
vertex 57 -24.6 66.3
endloop
endfacet
facet normal 0.715 -0.699 -0.017
outer loop
vertex 49.9 -37.2 68.3
vertex 39.4 -47.5 50.4
vertex 49 -37.7 51
endloop
endfacet
facet normal 0.723 -0.691 -0.027
outer loop
vertex 39.7 -47.9 68.9
vertex 39.4 -47.5 50.4
vertex 49.9 -37.2 68.3
endloop
endfacet
facet normal -0.466 -0.884 0.035
outer loop
vertex -38.2 -49.1 67.2
vertex -28.8 -54.7 50.9
vertex -19.2 -59.1 67.3
endloop
endfacet
facet normal 0.003 -1 -0.007
outer loop
vertex 4.8 -61.6 65.9
vertex 4.7 -61.5 51.1
vertex 8.6 -61.6 67.8
endloop
endfacet
facet normal 0.188 0.982 -0.013
outer loop
vertex 6.7 61.8 70
vertex 17.5 59.7 67.1
vertex 10.6 60.8 50.4
endloop
endfacet
facet normal -0.551 0.834 0.009
outer loop
vertex -26.9 56.2 68.4
vertex -32.2 52.9 50.4
vertex -38.9 48.3 66.1
endloop
endfacet
facet normal -0.892 0.452 -0.027
outer loop
vertex -57.2 23.1 51.2
vertex -57.6 23.2 66.1
vertex -52.8 32.8 68.2
endloop
endfacet
facet normal 0.974 0.186 -0.13
outer loop
vertex 55.9 26.1 50.5
vertex 60 16.7 67.8
vertex 61.7 7.3 67.1
endloop
endfacet
facet normal -0.992 0.128 -0.016
outer loop
vertex -61.6 6.9 67.1
vertex -61.3 7.2 50.4
vertex -62.5 0.2 69.2
endloop
endfacet
facet normal -0.821 -0.571 -0.001
outer loop
vertex -50.5 -35.8 50.4
vertex -47.8 -39.7 68.1
vertex -54.9 -29.5 68.4
endloop
endfacet
facet normal 0.562 -0.827 -0.027
outer loop
vertex 39.4 -47.5 50.4
vertex 39.7 -47.9 68.9
vertex 31.1 -53.7 67.4
endloop
endfacet
facet normal 0.42 -0.907 -0.006
outer loop
vertex 28.5 -54.8 51.1
vertex 31.1 -53.7 67.4
vertex 18.8 -59.4 68.4
endloop
endfacet
facet normal 1 -0.004 0.021
outer loop
vertex 61.7 7.3 67.1
vertex 61.6 -9.3 68.6
vertex 62 0.3 51.2
endloop
endfacet
facet normal -0.458 -0.872 -0.174
outer loop
vertex -38.2 -49.1 67.2
vertex -19.2 -59.1 67.3
vertex -27.8 -55.7 72.9
endloop
endfacet
facet normal 0.037 -0.964 -0.263
outer loop
vertex 4.8 -61.6 65.9
vertex 0 -62.6 68.9
vertex -6 -61.6 64.4
endloop
endfacet
facet normal -0.31 0.951 -0.006
outer loop
vertex -26.9 56.2 68.4
vertex -24 57.4 112.3
vertex -10.6 61.5 67.2
endloop
endfacet
facet normal -0.689 0.725 -0.01
outer loop
vertex -38.9 48.3 66.1
vertex -46.5 41.1 67.5
vertex -44.1 44 114.2
endloop
endfacet
facet normal -0.986 0.168 -0.007
outer loop
vertex -60.1 15.7 67.3
vertex -61.6 6.9 67.1
vertex -61.3 10.9 119.3
endloop
endfacet
facet normal 0.958 -0.287 -0.007
outer loop
vertex 61.7 -9.8 101.1
vertex 57 -24.6 66.3
vertex 61.6 -9.3 68.6
endloop
endfacet
facet normal -0.188 -0.982 -0.01
outer loop
vertex -19.2 -59.1 67.3
vertex -6 -61.6 64.4
vertex -9.6 -61.5 123.1
endloop
endfacet
facet normal -0.201 0.98 0.007
outer loop
vertex -7.4 61.7 129.9
vertex -10.6 61.5 67.2
vertex -14.7 60.3 116.3
endloop
endfacet
facet normal -0.949 0.316 -0.003
outer loop
vertex -60.1 15.7 67.3
vertex -58.5 21.1 121
vertex -57.6 23.2 66.1
endloop
endfacet
facet normal 0.957 -0.291 -0.006
outer loop
vertex 57.5 -23.6 99.7
vertex 57 -24.6 66.3
vertex 61.7 -9.8 101.1
endloop
endfacet
facet normal 0.208 -0.978 0.006
outer loop
vertex 4.8 -61.6 65.9
vertex -0.7 -62.3 141.9
vertex 0 -62.6 68.9
endloop
endfacet
facet normal -0.99 -0.138 -0.003
outer loop
vertex -62.5 0.2 69.2
vertex -60.3 -15.6 68.1
vertex -61.6 -7.2 120.1
endloop
endfacet
facet normal -0.549 0.836 -0.006
outer loop
vertex -38.9 48.3 66.1
vertex -32.6 52.8 114.8
vertex -26.9 56.2 68.4
endloop
endfacet
facet normal 0.871 -0.491 -0.001
outer loop
vertex 57 -24.6 66.3
vertex 50.1 -36.9 101.9
vertex 49.9 -37.2 68.3
endloop
endfacet
facet normal 0.691 0.722 -0.01
outer loop
vertex 48.6 38.9 68.1
vertex 36.9 50.1 68.2
vertex 45.4 42.5 108.6
endloop
endfacet
facet normal 0.211 -0.978 0
outer loop
vertex 18.8 -59.4 68.4
vertex 16.4 -59.9 165.2
vertex 8.6 -61.6 67.8
endloop
endfacet
facet normal 0.37 0.929 -0.003
outer loop
vertex 28.3 55.4 67.4
vertex 17.5 59.7 67.1
vertex 23.5 57.6 165.2
endloop
endfacet
facet normal 0.984 0.178 -0.001
outer loop
vertex 61.7 7.6 102.9
vertex 61.7 7.3 67.1
vertex 60 16.7 67.8
endloop
endfacet
facet normal -0.821 -0.571 -0.009
outer loop
vertex -50 -37.2 112.2
vertex -54.9 -29.5 68.4
vertex -47.8 -39.7 68.1
endloop
endfacet
facet normal -0.991 0.136 0.008
outer loop
vertex -61.6 6.9 67.1
vertex -62.5 0.2 69.2
vertex -61.6 3.7 121.6
endloop
endfacet
facet normal -0.7 -0.714 -0.003
outer loop
vertex -39.3 -48.2 114.3
vertex -47.8 -39.7 68.1
vertex -38.2 -49.1 67.2
endloop
endfacet
facet normal 0.842 0.539 0.014
outer loop
vertex 48.6 38.9 68.1
vertex 57 24.9 101.1
vertex 55.4 28.3 67.3
endloop
endfacet
facet normal -0.895 0.447 0.002
outer loop
vertex -58.5 21.1 121
vertex -52.8 32.8 68.2
vertex -57.6 23.2 66.1
endloop
endfacet
facet normal -0.932 -0.362 -0.002
outer loop
vertex -59.7 -17.5 121.2
vertex -60.3 -15.6 68.1
vertex -54.9 -29.5 68.4
endloop
endfacet
facet normal -0.536 -0.844 0
outer loop
vertex -38.2 -49.1 67.2
vertex -27.8 -55.7 72.9
vertex -28.9 -55 112.4
endloop
endfacet
facet normal -0.796 0.605 0.003
outer loop
vertex -46.5 41.1 67.5
vertex -52.8 32.8 68.2
vertex -44.1 44 114.2
endloop
endfacet
facet normal 0.675 0.738 -0.003
outer loop
vertex 36.9 50.1 68.2
vertex 41.8 45.9 133.3
vertex 45.4 42.5 108.6
endloop
endfacet
facet normal 0.874 -0.486 0.001
outer loop
vertex 57 -24.6 66.3
vertex 57.5 -23.6 99.7
vertex 50.1 -36.9 101.9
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
vertex 61.7 -9.8 101.1
vertex 61.6 -9.3 68.6
endloop
endfacet
facet normal 0.525 0.851 0
outer loop
vertex 32.3 52.9 164.4
vertex 36.9 50.1 68.2
vertex 28.3 55.4 67.4
endloop
endfacet
facet normal 0.724 -0.69 -0.005
outer loop
vertex 45.2 -42.4 109.3
vertex 39.7 -47.9 68.9
vertex 49.9 -37.2 68.3
endloop
endfacet
facet normal -0.369 -0.93 -0.002
outer loop
vertex -27.8 -55.7 72.9
vertex -19.2 -59.1 67.3
vertex -18.7 -59.4 113.6
endloop
endfacet
facet normal 1 0 0
outer loop
vertex 61.7 7.6 102.9
vertex 61.7 -9.8 101.1
vertex 61.7 7.3 67.1
endloop
endfacet
facet normal 0.42 -0.908 -0.008
outer loop
vertex 18.8 -59.4 68.4
vertex 31.1 -53.7 67.4
vertex 22.9 -57.8 100.7
endloop
endfacet
facet normal 0.964 0.264 0.022
outer loop
vertex 60 16.7 67.8
vertex 57 24.9 101.1
vertex 61.7 7.6 102.9
endloop
endfacet
facet normal 0.748 -0.664 0.001
outer loop
vertex 49.9 -37.2 68.3
vertex 50.1 -36.9 101.9
vertex 45.2 -42.4 109.3
endloop
endfacet
facet normal -0.999 0.042 0.002
outer loop
vertex -61.6 6.9 67.1
vertex -61.6 3.7 121.6
vertex -61.3 10.9 119.3
endloop
endfacet
facet normal -0.547 -0.837 0.003
outer loop
vertex -28.9 -55 112.4
vertex -39.3 -48.2 114.3
vertex -38.2 -49.1 67.2
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 8.6 -61.6 67.8
vertex 8 -61.6 159.8
vertex 4.8 -61.6 65.9
endloop
endfacet
facet normal -0.297 0.955 -0.001
outer loop
vertex -10.6 61.5 67.2
vertex -24 57.4 112.3
vertex -14.7 60.3 116.3
endloop
endfacet
facet normal 0.79 0.613 0.008
outer loop
vertex 45.4 42.5 108.6
vertex 51.2 35.1 102.6
vertex 48.6 38.9 68.1
endloop
endfacet
facet normal 0.559 -0.829 0.001
outer loop
vertex 31.1 -53.7 67.4
vertex 39.7 -47.9 68.9
vertex 30.5 -54 164.3
endloop
endfacet
facet normal -0.221 -0.975 -0.004
outer loop
vertex -19.2 -59.1 67.3
vertex -9.6 -61.5 123.1
vertex -18.7 -59.4 113.6
endloop
endfacet
facet normal -0.47 0.883 0.007
outer loop
vertex -24 57.4 112.3
vertex -26.9 56.2 68.4
vertex -32.6 52.8 114.8
endloop
endfacet
facet normal 0.882 -0.305 0.361
outer loop
vertex 56.2 -20.5 105.5
vertex 57.5 -23.6 99.7
vertex 61.7 -9.8 101.1
endloop
endfacet
facet normal 0.828 -0.395 0.397
outer loop
vertex 57.5 -23.6 99.7
vertex 56.2 -20.5 105.5
vertex 50.1 -36.9 101.9
endloop
endfacet
facet normal 0.826 0.276 0.491
outer loop
vertex 57 24.9 101.1
vertex 56.5 18.2 105.7
vertex 61.7 7.6 102.9
endloop
endfacet
facet normal -0.166 -0.986 0.002
outer loop
vertex 0 -62.6 68.9
vertex -0.7 -62.3 141.9
vertex -6 -61.6 64.4
endloop
endfacet
facet normal -0.608 0.794 0.005
outer loop
vertex -38.9 48.3 66.1
vertex -44.1 44 114.2
vertex -32.6 52.8 114.8
endloop
endfacet
facet normal -0.791 0.612 0.001
outer loop
vertex -44.1 44 114.2
vertex -52.8 32.8 68.2
vertex -52.3 33.4 115.1
endloop
endfacet
facet normal 0.745 0.339 0.575
outer loop
vertex 51.2 35.1 102.6
vertex 56.5 18.2 105.7
vertex 57 24.9 101.1
endloop
endfacet
facet normal 0.706 -0.073 0.705
outer loop
vertex 56.2 -20.5 105.5
vertex 61.7 -9.8 101.1
vertex 61.7 7.6 102.9
endloop
endfacet
facet normal -0.717 -0.697 0.004
outer loop
vertex -39.3 -48.2 114.3
vertex -50 -37.2 112.2
vertex -47.8 -39.7 68.1
endloop
endfacet
facet normal -0.983 -0.181 0.005
outer loop
vertex -60.3 -15.6 68.1
vertex -59.7 -17.5 121.2
vertex -61.6 -7.2 120.1
endloop
endfacet
facet normal 0.59 0.321 0.741
outer loop
vertex 51.2 35.1 102.6
vertex 49.3 31.2 105.8
vertex 56.5 18.2 105.7
endloop
endfacet
facet normal 0.461 -0.008 0.887
outer loop
vertex 56.2 -20.5 105.5
vertex 61.7 7.6 102.9
vertex 56.5 18.2 105.7
endloop
endfacet
facet normal 0.728 -0.394 0.561
outer loop
vertex 56.2 -20.5 105.5
vertex 48.8 -33.6 105.9
vertex 50.1 -36.9 101.9
endloop
endfacet
facet normal 0.783 0.119 0.61
outer loop
vertex 49.3 31.2 105.8
vertex 51.2 35.1 102.6
vertex 45.4 42.5 108.6
endloop
endfacet
facet normal 0.064 -0.006 0.998
outer loop
vertex 56.5 18.2 105.7
vertex 48.8 -33.6 105.9
vertex 56.2 -20.5 105.5
endloop
endfacet
facet normal 0.016 0.001 1
outer loop
vertex 49.3 31.2 105.8
vertex 48.8 -33.6 105.9
vertex 56.5 18.2 105.7
endloop
endfacet
facet normal -0.851 -0.526 0.003
outer loop
vertex -54.9 -29.5 68.4
vertex -50 -37.2 112.2
vertex -55.8 -27.8 115.7
endloop
endfacet
facet normal -0.892 0.452 0.004
outer loop
vertex -52.3 33.4 115.1
vertex -52.8 32.8 68.2
vertex -58.5 21.1 121
endloop
endfacet
facet normal -0.964 0.264 0.002
outer loop
vertex -60.1 15.7 67.3
vertex -61.3 10.9 119.3
vertex -58.5 21.1 121
endloop
endfacet
facet normal 0.577 -0.003 0.817
outer loop
vertex 48.8 -33.6 105.9
vertex 49.3 31.2 105.8
vertex 45.4 42.5 108.6
endloop
endfacet
facet normal -0.99 -0.139 -0.003
outer loop
vertex -61.6 -7.2 120.1
vertex -62.6 0 117.2
vertex -62.5 0.2 69.2
endloop
endfacet
facet normal -0.082 -0.997 -0.003
outer loop
vertex -6 -61.6 64.4
vertex -0.7 -62.3 141.9
vertex -9.6 -61.5 123.1
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 0.3 61.8 63.7
vertex 6.8 61.8 155.2
vertex 6.7 61.8 70
endloop
endfacet
facet normal -0.008 1 0.001
outer loop
vertex 0.3 61.8 63.7
vertex -7.4 61.7 129.9
vertex 6.8 61.8 155.2
endloop
endfacet
facet normal -0.028 1 -0.002
outer loop
vertex 0.3 61.8 63.7
vertex -10.6 61.5 67.2
vertex -7.4 61.7 129.9
endloop
endfacet
facet normal 0.297 0.955 0.002
outer loop
vertex 17.5 59.7 67.1
vertex 12.9 60.9 163.8
vertex 23.5 57.6 165.2
endloop
endfacet
facet normal 0.681 0.004 0.732
outer loop
vertex 45.2 -42.4 109.3
vertex 48.8 -33.6 105.9
vertex 45.4 42.5 108.6
endloop
endfacet
facet normal -0.936 -0.352 -0.005
outer loop
vertex -59.7 -17.5 121.2
vertex -54.9 -29.5 68.4
vertex -55.8 -27.8 115.7
endloop
endfacet
facet normal 0.878 -0.189 0.441
outer loop
vertex 48.8 -33.6 105.9
vertex 45.2 -42.4 109.3
vertex 50.1 -36.9 101.9
endloop
endfacet
facet normal -0.965 0.262 -0.001
outer loop
vertex -61.6 3.7 121.6
vertex -62.5 0.2 69.2
vertex -62.6 0 117.2
endloop
endfacet
facet normal 0.339 -0.941 0.004
outer loop
vertex 18.8 -59.4 68.4
vertex 22.9 -57.8 100.7
vertex 16.4 -59.9 165.2
endloop
endfacet
facet normal 0.697 -0.717 0.003
outer loop
vertex 41.5 -45.9 135.5
vertex 39.7 -47.9 68.9
vertex 45.2 -42.4 109.3
endloop
endfacet
facet normal -0.397 -0.918 0.005
outer loop
vertex -27.8 -55.7 72.9
vertex -18.7 -59.4 113.6
vertex -28.9 -55 112.4
endloop
endfacet
facet normal 0.652 0.758 0
outer loop
vertex 36.9 50.1 68.2
vertex 38.2 49 156.2
vertex 41.8 45.9 133.3
endloop
endfacet
facet normal 0.982 -0.102 0.157
outer loop
vertex 45.4 42.5 108.6
vertex 41.8 45.9 133.3
vertex 43.5 43 120.8
endloop
endfacet
facet normal 0.988 -0.001 0.154
outer loop
vertex 43.5 43 120.8
vertex 45.2 -42.4 109.3
vertex 45.4 42.5 108.6
endloop
endfacet
facet normal 0.298 -0.955 -0.001
outer loop
vertex 16.4 -59.9 165.2
vertex 22.9 -57.8 100.7
vertex 22.8 -57.9 163
endloop
endfacet
facet normal -0.385 -0.742 0.549
outer loop
vertex -39.3 -48.2 114.3
vertex -28.9 -55 112.4
vertex -18.7 -59.4 113.6
endloop
endfacet
facet normal -0.391 0.879 0.272
outer loop
vertex -24 57.4 112.3
vertex -32.6 52.8 114.8
vertex -14.7 60.3 116.3
endloop
endfacet
facet normal -0.661 -0.544 0.517
outer loop
vertex -48 -34.4 117.7
vertex -50 -37.2 112.2
vertex -39.3 -48.2 114.3
endloop
endfacet
facet normal -0.384 -0.741 0.55
outer loop
vertex -18.7 -59.4 113.6
vertex -19.2 -56.1 117.7
vertex -39.3 -48.2 114.3
endloop
endfacet
facet normal -0.616 -0.649 0.447
outer loop
vertex -19.2 -56.1 117.7
vertex -18.7 -59.4 113.6
vertex -9.6 -61.5 123.1
endloop
endfacet
facet normal 0.99 0.001 0.141
outer loop
vertex 43.5 43 120.8
vertex 43.1 -42.9 124
vertex 45.2 -42.4 109.3
endloop
endfacet
facet normal -0.77 -0.577 0.274
outer loop
vertex -53.6 -28.6 120.2
vertex -55.8 -27.8 115.7
vertex -50 -37.2 112.2
endloop
endfacet
facet normal -0.484 -0.696 0.53
outer loop
vertex -50 -37.2 112.2
vertex -48 -34.4 117.7
vertex -53.6 -28.6 120.2
endloop
endfacet
facet normal -0.481 -0.484 0.731
outer loop
vertex -48 -34.4 117.7
vertex -39.3 -48.2 114.3
vertex -36.3 -46.5 117.4
endloop
endfacet
facet normal -0.362 -0.624 0.693
outer loop
vertex -36.3 -46.5 117.4
vertex -39.3 -48.2 114.3
vertex -19.2 -56.1 117.7
endloop
endfacet
facet normal -0.259 0.447 0.856
outer loop
vertex -32.6 52.8 114.8
vertex -19.4 54.7 117.8
vertex -14.7 60.3 116.3
endloop
endfacet
facet normal -0.356 0.408 0.841
outer loop
vertex -32.6 52.8 114.8
vertex -44.1 44 114.2
vertex -46.7 34.1 117.9
endloop
endfacet
facet normal -0.448 0.414 0.792
outer loop
vertex -44.1 44 114.2
vertex -52.3 33.4 115.1
vertex -46.7 34.1 117.9
endloop
endfacet
facet normal -0.748 0.553 0.367
outer loop
vertex -52.3 33.4 115.1
vertex -58.5 21.1 121
vertex -52.9 29.4 119.9
endloop
endfacet
facet normal -0.255 0.342 0.904
outer loop
vertex -32.6 52.8 114.8
vertex -46.7 34.1 117.9
vertex -19.4 54.7 117.8
endloop
endfacet
facet normal 0.004 0 1
outer loop
vertex -46.7 34.1 117.9
vertex -19.8 34.4 117.8
vertex -19.4 54.7 117.8
endloop
endfacet
facet normal -0.375 0.735 0.565
outer loop
vertex -52.9 29.4 119.9
vertex -46.7 34.1 117.9
vertex -52.3 33.4 115.1
endloop
endfacet
facet normal -0.819 -0.479 0.315
outer loop
vertex -59.7 -17.5 121.2
vertex -55.8 -27.8 115.7
vertex -53.6 -28.6 120.2
endloop
endfacet
facet normal -0.001 -0.026 1
outer loop
vertex -48 -34.4 117.7
vertex -36.3 -46.5 117.4
vertex -20.1 -35.3 117.7
endloop
endfacet
facet normal -0.018 -0.001 1
outer loop
vertex -36.3 -46.5 117.4
vertex -19.2 -56.1 117.7
vertex -20.1 -35.3 117.7
endloop
endfacet
facet normal -0.593 0.632 0.499
outer loop
vertex -19.4 54.7 117.8
vertex -14.9 56.4 121
vertex -14.7 60.3 116.3
endloop
endfacet
facet normal -0.578 -0.007 0.816
outer loop
vertex -15 31.4 120.7
vertex -14.9 56.4 121
vertex -19.4 54.7 117.8
endloop
endfacet
facet normal -0.512 0.01 0.859
outer loop
vertex -19.4 54.7 117.8
vertex -19.8 34.4 117.8
vertex -15 31.4 120.7
endloop
endfacet
facet normal -0.019 -0.582 0.813
outer loop
vertex -48 -34.4 117.7
vertex -20.1 -35.3 117.7
vertex -14.9 -31 120.9
endloop
endfacet
facet normal -0.511 -0.022 0.86
outer loop
vertex -14.9 -31 120.9
vertex -20.1 -35.3 117.7
vertex -19.2 -56.1 117.7
endloop
endfacet
facet normal -0.005 0.691 0.723
outer loop
vertex -46.7 34.1 117.9
vertex -15 31.4 120.7
vertex -19.8 34.4 117.8
endloop
endfacet
facet normal -0.636 0.011 0.771
outer loop
vertex -14.9 -31 120.9
vertex -19.2 -56.1 117.7
vertex -14.6 -56.6 121.5
endloop
endfacet
facet normal -0.61 -0.398 0.685
outer loop
vertex -9.6 -61.5 123.1
vertex -14.6 -56.6 121.5
vertex -19.2 -56.1 117.7
endloop
endfacet
facet normal -0.888 0.173 0.425
outer loop
vertex -61.3 10.9 119.3
vertex -61.6 3.7 121.6
vertex -58.5 21.1 121
endloop
endfacet
facet normal -0.968 -0.034 0.249
outer loop
vertex -62.6 0 117.2
vertex -61.6 -7.2 120.1
vertex -61.6 3.7 121.6
endloop
endfacet
facet normal -0.171 -0.525 0.834
outer loop
vertex -53.6 -28.6 120.2
vertex -48 -34.4 117.7
vertex -36 -18.6 130.1
endloop
endfacet
facet normal 0.99 0.016 0.142
outer loop
vertex 45.2 -42.4 109.3
vertex 43.1 -42.9 124
vertex 41.5 -45.9 135.5
endloop
endfacet
facet normal 0.661 -0.75 0.005
outer loop
vertex 39.7 -47.9 68.9
vertex 41.5 -45.9 135.5
vertex 37.6 -49.2 158
endloop
endfacet
facet normal -0.147 0.545 0.825
outer loop
vertex -37 19 129.6
vertex -46.7 34.1 117.9
vertex -52.9 29.4 119.9
endloop
endfacet
facet normal 0.19 0.982 -0.003
outer loop
vertex 17.5 59.7 67.1
vertex 6.7 61.8 70
vertex 12.9 60.9 163.8
endloop
endfacet
facet normal -0.322 0.334 0.886
outer loop
vertex -37 19 129.6
vertex -52.9 29.4 119.9
vertex -58.5 21.1 121
endloop
endfacet
facet normal -0.795 -0.083 0.6
outer loop
vertex -61.6 3.7 121.6
vertex -61.6 -7.2 120.1
vertex -59.7 -17.5 121.2
endloop
endfacet
facet normal -0.014 -0.611 0.792
outer loop
vertex -36 -18.6 130.1
vertex -48 -34.4 117.7
vertex -14.9 -31 120.9
endloop
endfacet
facet normal 0.471 0.882 0.003
outer loop
vertex 32.3 52.9 164.4
vertex 28.3 55.4 67.4
vertex 23.5 57.6 165.2
endloop
endfacet
facet normal 0.554 0.833 0.002
outer loop
vertex 36.9 50.1 68.2
vertex 32.3 52.9 164.4
vertex 38.2 49 156.2
endloop
endfacet
facet normal -0.912 -0.001 0.411
outer loop
vertex -14.9 56.4 121
vertex -15 31.4 120.7
vertex -11.7 22.6 128
endloop
endfacet
facet normal -0.333 0.281 0.9
outer loop
vertex -37 19 129.6
vertex -58.5 21.1 121
vertex -44.8 7.2 130.4
endloop
endfacet
facet normal -0.034 -0.633 0.774
outer loop
vertex -36 -18.6 130.1
vertex -14.9 -31 120.9
vertex -10.9 -20.7 129.5
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 4.8 -61.6 65.9
vertex 8 -61.6 159.8
vertex 1.8 -61.6 148.8
endloop
endfacet
facet normal 0.146 0.989 0
outer loop
vertex 6.7 61.8 70
vertex 6.8 61.8 155.2
vertex 12.9 60.9 163.8
endloop
endfacet
facet normal -0.788 0.49 0.373
outer loop
vertex -14.9 56.4 121
vertex -7.4 61.7 129.9
vertex -14.7 60.3 116.3
endloop
endfacet
facet normal -0.014 0.635 0.772
outer loop
vertex -15 31.4 120.7
vertex -46.7 34.1 117.9
vertex -11.7 22.6 128
endloop
endfacet
facet normal -0.48 0.115 0.87
outer loop
vertex -58.5 21.1 121
vertex -61.6 3.7 121.6
vertex -44.8 7.2 130.4
endloop
endfacet
facet normal -0.343 -0.361 0.867
outer loop
vertex -42.4 -10.6 130.9
vertex -59.7 -17.5 121.2
vertex -36 -18.6 130.1
endloop
endfacet
facet normal -0.349 -0.273 0.896
outer loop
vertex -53.6 -28.6 120.2
vertex -36 -18.6 130.1
vertex -59.7 -17.5 121.2
endloop
endfacet
facet normal -0.906 -0.001 0.422
outer loop
vertex -10.9 -20.7 129.5
vertex -14.9 -31 120.9
vertex -14.6 -56.6 121.5
endloop
endfacet
facet normal 0.247 -0.969 0.009
outer loop
vertex 1.8 -61.6 148.8
vertex -0.7 -62.3 141.9
vertex 4.8 -61.6 65.9
endloop
endfacet
facet normal -0.47 -0.059 0.881
outer loop
vertex -61.6 3.7 121.6
vertex -59.7 -17.5 121.2
vertex -42.4 -10.6 130.9
endloop
endfacet
facet normal 0.561 -0.828 0.001
outer loop
vertex 37.6 -49.2 158
vertex 30.5 -54 164.3
vertex 39.7 -47.9 68.9
endloop
endfacet
facet normal -0.714 -0.627 0.311
outer loop
vertex -0.7 -62.3 141.9
vertex -14.6 -56.6 121.5
vertex -9.6 -61.5 123.1
endloop
endfacet
facet normal 0.198 -0.98 0.001
outer loop
vertex 8.6 -61.6 67.8
vertex 16.4 -59.9 165.2
vertex 8 -61.6 159.8
endloop
endfacet
facet normal -0.034 0.598 0.801
outer loop
vertex -46.7 34.1 117.9
vertex -37 19 129.6
vertex -11.7 22.6 128
endloop
endfacet
facet normal -0.458 -0.037 0.888
outer loop
vertex -44.8 7.2 130.4
vertex -61.6 3.7 121.6
vertex -42.4 -10.6 130.9
endloop
endfacet
facet normal -0.905 -0.001 0.425
outer loop
vertex -10.9 -20.7 129.5
vertex -14.6 -56.6 121.5
vertex -6.1 -57.1 139.6
endloop
endfacet
facet normal 0.991 0 0.135
outer loop
vertex 41.8 45.9 133.3
vertex 43.1 -42.9 124
vertex 43.5 43 120.8
endloop
endfacet
facet normal -0.354 0.294 0.887
outer loop
vertex -44.8 7.2 130.4
vertex -34.3 11.4 133.2
vertex -37 19 129.6
endloop
endfacet
facet normal -0.724 -0.609 0.323
outer loop
vertex -0.7 -62.3 141.9
vertex -6.1 -57.1 139.6
vertex -14.6 -56.6 121.5
endloop
endfacet
facet normal -0.903 0.003 0.429
outer loop
vertex -5.6 56 140.6
vertex -14.9 56.4 121
vertex -11.7 22.6 128
endloop
endfacet
facet normal -0.006 0.44 0.898
outer loop
vertex -37 19 129.6
vertex -9.5 11.8 133.3
vertex -11.7 22.6 128
endloop
endfacet
facet normal -0.011 0.425 0.905
outer loop
vertex -34.3 11.4 133.2
vertex -9.5 11.8 133.3
vertex -37 19 129.6
endloop
endfacet
facet normal -0.349 -0.021 0.937
outer loop
vertex -42.4 -10.6 130.9
vertex -34.4 -0.6 134.1
vertex -44.8 7.2 130.4
endloop
endfacet
facet normal -0.01 -0.383 0.924
outer loop
vertex -32.4 -10.5 133.5
vertex -36 -18.6 130.1
vertex -10.9 -20.7 129.5
endloop
endfacet
facet normal 0.975 0.1 -0.201
outer loop
vertex -11.7 22.6 128
vertex -9.5 11.8 133.3
vertex -8 0.4 134.9
endloop
endfacet
facet normal -0.893 0.007 0.451
outer loop
vertex -8 0.4 134.9
vertex -10.9 -20.7 129.5
vertex -6.1 -57.1 139.6
endloop
endfacet
facet normal -0.892 -0.008 0.453
outer loop
vertex -5.6 56 140.6
vertex -11.7 22.6 128
vertex -8 0.4 134.9
endloop
endfacet
facet normal -0.285 0.074 0.956
outer loop
vertex -44.8 7.2 130.4
vertex -34.4 -0.6 134.1
vertex -34.3 11.4 133.2
endloop
endfacet
facet normal -0.003 -0.371 0.929
outer loop
vertex -32.4 -10.5 133.5
vertex -10.9 -20.7 129.5
vertex -9.9 -11.7 133.1
endloop
endfacet
facet normal 0.99 0 0.138
outer loop
vertex 41.8 45.9 133.3
vertex 41.5 -45.9 135.5
vertex 43.1 -42.9 124
endloop
endfacet
facet normal -0.249 -0.109 0.962
outer loop
vertex -42.4 -10.6 130.9
vertex -32.4 -10.5 133.5
vertex -34.4 -0.6 134.1
endloop
endfacet
facet normal -0.239 -0.284 0.929
outer loop
vertex -42.4 -10.6 130.9
vertex -36 -18.6 130.1
vertex -32.4 -10.5 133.5
endloop
endfacet
facet normal -0.005 0.075 0.997
outer loop
vertex -34.3 11.4 133.2
vertex -34.4 -0.6 134.1
vertex -9.5 11.8 133.3
endloop
endfacet
facet normal 0.015 -0.058 0.998
outer loop
vertex -32.4 -10.5 133.5
vertex -9.9 -11.7 133.1
vertex -34.4 -0.6 134.1
endloop
endfacet
facet normal -0.035 0.134 0.99
outer loop
vertex -8 0.4 134.9
vertex -9.5 11.8 133.3
vertex -34.4 -0.6 134.1
endloop
endfacet
facet normal -0.025 -0.143 0.989
outer loop
vertex -34.4 -0.6 134.1
vertex -9.9 -11.7 133.1
vertex -8 0.4 134.9
endloop
endfacet
facet normal 0.968 -0.178 0.177
outer loop
vertex -8 0.4 134.9
vertex -9.9 -11.7 133.1
vertex -10.9 -20.7 129.5
endloop
endfacet
facet normal -0.792 0.473 0.385
outer loop
vertex -14.9 56.4 121
vertex -5.6 56 140.6
vertex -7.4 61.7 129.9
endloop
endfacet
facet normal -0.724 -0.609 0.324
outer loop
vertex -0.7 -62.3 141.9
vertex 1.8 -61.6 148.8
vertex -6.1 -57.1 139.6
endloop
endfacet
facet normal 0.988 -0.011 0.157
outer loop
vertex 38.2 49 156.2
vertex 40 45.4 144.6
vertex 41.8 45.9 133.3
endloop
endfacet
facet normal 0.988 0 0.157
outer loop
vertex 40 45.4 144.6
vertex 39.6 -46.1 147.4
vertex 41.8 45.9 133.3
endloop
endfacet
facet normal 0.987 0.001 0.158
outer loop
vertex 41.8 45.9 133.3
vertex 39.6 -46.1 147.4
vertex 41.5 -45.9 135.5
endloop
endfacet
facet normal -0.836 0.414 0.361
outer loop
vertex -7.4 61.7 129.9
vertex -5.6 56 140.6
vertex 2.4 57.5 157.4
endloop
endfacet
facet normal -0.924 0.001 0.382
outer loop
vertex -5.6 56 140.6
vertex -8 0.4 134.9
vertex -6.1 -57.1 139.6
endloop
endfacet
facet normal -0.903 0 0.43
outer loop
vertex 2.4 57.5 157.4
vertex -5.6 56 140.6
vertex -6.1 -57.1 139.6
endloop
endfacet
facet normal -0.738 -0.576 0.352
outer loop
vertex 1.8 -61.6 148.8
vertex 1.1 -57.4 154.2
vertex -6.1 -57.1 139.6
endloop
endfacet
facet normal -0.897 -0.002 0.442
outer loop
vertex 2.4 57.5 157.4
vertex -6.1 -57.1 139.6
vertex 1.1 -57.4 154.2
endloop
endfacet
facet normal -0.688 -0.613 0.388
outer loop
vertex 1.1 -57.4 154.2
vertex 1.8 -61.6 148.8
vertex 8 -61.6 159.8
endloop
endfacet
facet normal 0.988 0 0.153
outer loop
vertex 40 45.4 144.6
vertex 38.2 49 156.2
vertex 39.6 -46.1 147.4
endloop
endfacet
facet normal 0.982 -0.103 0.155
outer loop
vertex 37.6 -49.2 158
vertex 41.5 -45.9 135.5
vertex 39.6 -46.1 147.4
endloop
endfacet
facet normal 0.447 -0.894 0
outer loop
vertex 30.5 -54 164.3
vertex 22.9 -57.8 100.7
vertex 31.1 -53.7 67.4
endloop
endfacet
facet normal 0.983 -0.003 0.185
outer loop
vertex 38.2 49 156.2
vertex 37.6 -49.2 158
vertex 39.6 -46.1 147.4
endloop
endfacet
facet normal -0.575 0.753 0.32
outer loop
vertex -7.4 61.7 129.9
vertex 2.4 57.5 157.4
vertex 6.8 61.8 155.2
endloop
endfacet
facet normal 0.452 -0.892 -0.001
outer loop
vertex 22.9 -57.8 100.7
vertex 30.5 -54 164.3
vertex 22.8 -57.9 163
endloop
endfacet
facet normal -0.926 0 0.377
outer loop
vertex 2.4 57.5 157.4
vertex 1.1 -57.4 154.2
vertex 3.3 -56.2 159.6
endloop
endfacet
facet normal -0.507 0.743 0.437
outer loop
vertex 6.8 61.8 155.2
vertex 2.4 57.5 157.4
vertex 12.9 60.9 163.8
endloop
endfacet
facet normal 0.827 0.38 0.414
outer loop
vertex 35.8 49.1 160.9
vertex 38.2 49 156.2
vertex 32.3 52.9 164.4
endloop
endfacet
facet normal 0.891 0.003 0.455
outer loop
vertex 37.6 -49.2 158
vertex 38.2 49 156.2
vertex 35.8 49.1 160.9
endloop
endfacet
facet normal -0.694 -0.589 0.414
outer loop
vertex 1.1 -57.4 154.2
vertex 8 -61.6 159.8
vertex 3.3 -56.2 159.6
endloop
endfacet
facet normal -0.456 0.836 0.304
outer loop
vertex 12.9 60.9 163.8
vertex 2.4 57.5 157.4
vertex 6.6 57.5 163.7
endloop
endfacet
facet normal -0.832 0.004 0.555
outer loop
vertex 3.3 -56.2 159.6
vertex 6.6 57.5 163.7
vertex 2.4 57.5 157.4
endloop
endfacet
facet normal 0.743 -0.349 0.571
outer loop
vertex 37.6 -49.2 158
vertex 30.2 -51.2 166.4
vertex 30.5 -54 164.3
endloop
endfacet
facet normal 0.707 -0.001 0.707
outer loop
vertex 32.3 52.9 164.4
vertex 30.2 -51.2 166.4
vertex 35.8 49.1 160.9
endloop
endfacet
facet normal 0.751 -0.006 0.66
outer loop
vertex 35.8 49.1 160.9
vertex 30.2 -51.2 166.4
vertex 37.6 -49.2 158
endloop
endfacet
facet normal -0.593 -0.492 0.637
outer loop
vertex 10.6 -55.8 166.7
vertex 3.3 -56.2 159.6
vertex 8 -61.6 159.8
endloop
endfacet
facet normal -0.697 -0.006 0.717
outer loop
vertex 6.6 57.5 163.7
vertex 3.3 -56.2 159.6
vertex 10.6 -55.8 166.7
endloop
endfacet
facet normal 0.382 -0.864 0.327
outer loop
vertex 22.8 -57.9 163
vertex 30.5 -54 164.3
vertex 16.4 -59.9 165.2
endloop
endfacet
facet normal -0.3 -0.672 0.678
outer loop
vertex 8 -61.6 159.8
vertex 16.4 -59.9 165.2
vertex 10.6 -55.8 166.7
endloop
endfacet
facet normal -0.307 0.546 0.78
outer loop
vertex 11.4 55.2 167.2
vertex 12.9 60.9 163.8
vertex 6.6 57.5 163.7
endloop
endfacet
facet normal -0.589 0.001 0.808
outer loop
vertex 10.6 -55.8 166.7
vertex 11.4 55.2 167.2
vertex 6.6 57.5 163.7
endloop
endfacet
facet normal 0.512 0.006 0.859
outer loop
vertex 25.6 51.8 168.4
vertex 30.2 -51.2 166.4
vertex 32.3 52.9 164.4
endloop
endfacet
facet normal 0.124 0.697 0.706
outer loop
vertex 17.6 54.8 169
vertex 23.5 57.6 165.2
vertex 12.9 60.9 163.8
endloop
endfacet
facet normal -0.202 0.54 0.817
outer loop
vertex 11.4 55.2 167.2
vertex 17.6 54.8 169
vertex 12.9 60.9 163.8
endloop
endfacet
facet normal 0.361 0.547 0.755
outer loop
vertex 25.6 51.8 168.4
vertex 32.3 52.9 164.4
vertex 23.5 57.6 165.2
endloop
endfacet
facet normal -0.349 -0.002 0.937
outer loop
vertex 10.6 -55.8 166.7
vertex 16.5 -54.5 168.9
vertex 11.4 55.2 167.2
endloop
endfacet
facet normal 0.322 -0.668 0.671
outer loop
vertex 23 -52.9 169
vertex 16.4 -59.9 165.2
vertex 30.5 -54 164.3
endloop
endfacet
facet normal -0.181 -0.554 0.813
outer loop
vertex 10.6 -55.8 166.7
vertex 16.4 -59.9 165.2
vertex 16.5 -54.5 168.9
endloop
endfacet
facet normal 0.262 0.537 0.802
outer loop
vertex 25.6 51.8 168.4
vertex 23.5 57.6 165.2
vertex 17.6 54.8 169
endloop
endfacet
facet normal -0.279 0.002 0.96
outer loop
vertex 17.6 54.8 169
vertex 11.4 55.2 167.2
vertex 16.5 -54.5 168.9
endloop
endfacet
facet normal 0.34 -0.003 0.94
outer loop
vertex 23 -52.9 169
vertex 30.2 -51.2 166.4
vertex 25.6 51.8 168.4
endloop
endfacet
facet normal 0.396 -0.523 0.754
outer loop
vertex 23 -52.9 169
vertex 30.5 -54 164.3
vertex 30.2 -51.2 166.4
endloop
endfacet
facet normal 0.126 -0.562 0.817
outer loop
vertex 23 -52.9 169
vertex 16.5 -54.5 168.9
vertex 16.4 -59.9 165.2
endloop
endfacet
facet normal 0.076 0.004 0.997
outer loop
vertex 17.6 54.8 169
vertex 23 -52.9 169
vertex 25.6 51.8 168.4
endloop
endfacet
facet normal -0.015 -0.001 1
outer loop
vertex 16.5 -54.5 168.9
vertex 23 -52.9 169
vertex 17.6 54.8 169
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
vertex -76 -51.8 127
vertex -79.4 44.8 125.6
vertex -76.2 51.4 127
endloop
endfacet
facet normal 0.239 -0.006 -0.971
outer loop
vertex -79.4 44.8 125.6
vertex -76 -51.8 127
vertex -79.9 -44.8 126
endloop
endfacet
facet normal -0.548 -0.41 -0.729
outer loop
vertex -76 -51.8 127
vertex -87.6 -45.7 132.3
vertex -79.9 -44.8 126
endloop
endfacet
facet normal -0.563 0.424 -0.71
outer loop
vertex -76.2 51.4 127
vertex -79.4 44.8 125.6
vertex -92.2 44.7 135.7
endloop
endfacet
facet normal 0.804 0.002 -0.595
outer loop
vertex -76 -51.8 127
vertex -76.2 51.4 127
vertex -73.1 55.5 131.2
endloop
endfacet
facet normal -0.633 0 -0.774
outer loop
vertex -79.4 44.8 125.6
vertex -79.9 -44.8 126
vertex -87.6 -45.7 132.3
endloop
endfacet
facet normal 0.821 0 -0.571
outer loop
vertex -76 -51.8 127
vertex -73.1 55.5 131.2
vertex -72.8 -55.8 131.6
endloop
endfacet
facet normal -0.619 -0.002 -0.785
outer loop
vertex -79.4 44.8 125.6
vertex -87.6 -45.7 132.3
vertex -92.2 44.7 135.7
endloop
endfacet
facet normal -0.604 -0.001 -0.797
outer loop
vertex -94.6 -43.3 137.6
vertex -92.2 44.7 135.7
vertex -87.6 -45.7 132.3
endloop
endfacet
facet normal 0.708 -0.001 -0.707
outer loop
vertex -71.2 58.8 133.1
vertex -71.1 -59 133.3
vertex -73.1 55.5 131.2
endloop
endfacet
facet normal 0.707 -0.001 -0.708
outer loop
vertex -73.1 55.5 131.2
vertex -71.1 -59 133.3
vertex -72.8 -55.8 131.6
endloop
endfacet
facet normal -0.518 -0.526 -0.675
outer loop
vertex -96.5 -52.2 144.2
vertex -99.4 -46.4 141.9
vertex -87.6 -45.7 132.3
endloop
endfacet
facet normal -0.56 -0.475 -0.679
outer loop
vertex -96.5 -52.2 144.2
vertex -87.6 -45.7 132.3
vertex -76 -51.8 127
endloop
endfacet
facet normal -0.379 0.786 -0.488
outer loop
vertex -76.2 51.4 127
vertex -96.2 52.7 144.6
vertex -73.1 55.5 131.2
endloop
endfacet
facet normal 0.507 0.845 -0.171
outer loop
vertex -71.2 58.8 133.1
vertex -68.8 58.7 139.7
vertex -66.4 57.2 139.4
endloop
endfacet
facet normal 0.795 0 -0.606
outer loop
vertex -71.2 58.8 133.1
vertex -66.4 57.2 139.4
vertex -71.1 -59 133.3
endloop
endfacet
facet normal 0.785 0.001 -0.619
outer loop
vertex -66.4 57.2 139.4
vertex -63.3 -57.7 143.2
vertex -71.1 -59 133.3
endloop
endfacet
facet normal -0.471 0.628 -0.619
outer loop
vertex -73.1 55.5 131.2
vertex -94.6 58.6 150.7
vertex -71.2 58.8 133.1
endloop
endfacet
facet normal -0.565 0.471 -0.677
outer loop
vertex -76.2 51.4 127
vertex -92.2 44.7 135.7
vertex -96.2 52.7 144.6
endloop
endfacet
facet normal -0.548 0.485 -0.682
outer loop
vertex -99.6 45.2 142
vertex -96.2 52.7 144.6
vertex -92.2 44.7 135.7
endloop
endfacet
facet normal -0.623 -0.109 -0.774
outer loop
vertex -94.6 -43.3 137.6
vertex -87.6 -45.7 132.3
vertex -99.4 -46.4 141.9
endloop
endfacet
facet normal 0.177 -0.984 -0.01
outer loop
vertex -71.1 -59 133.3
vertex -63.3 -57.7 143.2
vertex -69.6 -58.8 140
endloop
endfacet
facet normal -0.648 -0.001 -0.761
outer loop
vertex -99.4 -46.4 141.9
vertex -99.6 45.2 142
vertex -92.2 44.7 135.7
endloop
endfacet
facet normal -0.668 0.002 -0.744
outer loop
vertex -92.2 44.7 135.7
vertex -94.6 -43.3 137.6
vertex -99.4 -46.4 141.9
endloop
endfacet
facet normal -0.503 -0.598 -0.624
outer loop
vertex -93.4 -58.8 151.1
vertex -72.8 -55.8 131.6
vertex -71.1 -59 133.3
endloop
endfacet
facet normal -0.263 0 -0.965
outer loop
vertex -105.1 46 143.5
vertex -99.6 45.2 142
vertex -105 -46.3 143.5
endloop
endfacet
facet normal -0.275 0 -0.962
outer loop
vertex -105 -46.3 143.5
vertex -99.6 45.2 142
vertex -99.4 -46.4 141.9
endloop
endfacet
facet normal -0.422 -0.742 -0.52
outer loop
vertex -76 -51.8 127
vertex -93.4 -58.8 151.1
vertex -96.5 -52.2 144.2
endloop
endfacet
facet normal -0.332 -0.814 -0.476
outer loop
vertex -93.4 -58.8 151.1
vertex -76 -51.8 127
vertex -72.8 -55.8 131.6
endloop
endfacet
facet normal -0.418 0.705 -0.573
outer loop
vertex -94.6 58.6 150.7
vertex -73.1 55.5 131.2
vertex -96.2 52.7 144.6
endloop
endfacet
facet normal -0.285 0.512 -0.811
outer loop
vertex -96.2 52.7 144.6
vertex -105.1 46 143.5
vertex -101.1 55.2 147.9
endloop
endfacet
facet normal -0.187 0.397 -0.899
outer loop
vertex -105.1 46 143.5
vertex -96.2 52.7 144.6
vertex -99.6 45.2 142
endloop
endfacet
facet normal 0.776 0 -0.63
outer loop
vertex -66.4 57.2 139.4
vertex -60.8 57.3 146.3
vertex -63.3 -57.7 143.2
endloop
endfacet
facet normal -0.361 -0.494 -0.791
outer loop
vertex -100.6 -55.6 148.2
vertex -99.4 -46.4 141.9
vertex -96.5 -52.2 144.2
endloop
endfacet
facet normal -0.242 -0.526 -0.815
outer loop
vertex -105 -46.3 143.5
vertex -99.4 -46.4 141.9
vertex -100.6 -55.6 148.2
endloop
endfacet
facet normal 0.455 0.805 -0.381
outer loop
vertex -60.8 57.3 146.3
vertex -66.4 57.2 139.4
vertex -68.8 58.7 139.7
endloop
endfacet
facet normal 0.549 0.647 -0.529
outer loop
vertex -60.8 57.3 146.3
vertex -68.8 58.7 139.7
vertex -54.9 58.5 153.9
endloop
endfacet
facet normal -0.087 0.727 -0.681
outer loop
vertex -94.6 58.6 150.7
vertex -96.2 52.7 144.6
vertex -101.1 55.2 147.9
endloop
endfacet
facet normal -0.618 -0.001 -0.786
outer loop
vertex -113.5 43.2 150.1
vertex -105.1 46 143.5
vertex -105 -46.3 143.5
endloop
endfacet
facet normal -0.618 -0.001 -0.786
outer loop
vertex -113.5 43.2 150.1
vertex -105 -46.3 143.5
vertex -116.2 -44 152.3
endloop
endfacet
facet normal -0.5 -0.567 -0.654
outer loop
vertex -127.6 -53.6 167.1
vertex -105 -46.3 143.5
vertex -100.6 -55.6 148.2
endloop
endfacet
facet normal 0.784 0 -0.62
outer loop
vertex -60.8 57.3 146.3
vertex -56.5 -57.1 151.8
vertex -63.3 -57.7 143.2
endloop
endfacet
facet normal -0.545 -0.497 -0.675
outer loop
vertex -127.6 -53.6 167.1
vertex -131.1 -46.1 164.4
vertex -105 -46.3 143.5
endloop
endfacet
facet normal -0.053 -0.733 -0.678
outer loop
vertex -96.5 -52.2 144.2
vertex -93.4 -58.8 151.1
vertex -100.6 -55.6 148.2
endloop
endfacet
facet normal 0.694 -0.504 -0.514
outer loop
vertex -63.3 -57.7 143.2
vertex -56.5 -57.1 151.8
vertex -52.7 -58.9 158.7
endloop
endfacet
facet normal 0.299 -0.913 -0.275
outer loop
vertex -63.3 -57.7 143.2
vertex -52.7 -58.9 158.7
vertex -69.6 -58.8 140
endloop
endfacet
facet normal 0.79 0 -0.613
outer loop
vertex -60.8 57.3 146.3
vertex -54.9 58.5 153.9
vertex -56.5 -57.1 151.8
endloop
endfacet
facet normal -0.509 0.541 -0.669
outer loop
vertex -105.1 46 143.5
vertex -130 50.8 166.3
vertex -101.1 55.2 147.9
endloop
endfacet
facet normal -0.624 -0.059 -0.779
outer loop
vertex -131.1 -46.1 164.4
vertex -116.2 -44 152.3
vertex -105 -46.3 143.5
endloop
endfacet
facet normal -0.62 0.009 -0.785
outer loop
vertex -124.9 43.2 159.1
vertex -105.1 46 143.5
vertex -113.5 43.2 150.1
endloop
endfacet
facet normal 0.002 1 0.014
outer loop
vertex -71.2 58.8 133.1
vertex -94.6 58.6 150.7
vertex -68.8 58.7 139.7
endloop
endfacet
facet normal -0.618 0.281 -0.734
outer loop
vertex -105.1 46 143.5
vertex -124.9 43.2 159.1
vertex -130 50.8 166.3
endloop
endfacet
facet normal -0.62 -0.001 -0.785
outer loop
vertex -113.5 43.2 150.1
vertex -116.2 -44 152.3
vertex -124.9 43.2 159.1
endloop
endfacet
facet normal 0.542 -0.691 -0.479
outer loop
vertex -56.5 -57.1 151.8
vertex -49.1 -57.6 160.9
vertex -52.7 -58.9 158.7
endloop
endfacet
facet normal 0.013 -1 0.027
outer loop
vertex -71.1 -59 133.3
vertex -69.6 -58.8 140
vertex -93.4 -58.8 151.1
endloop
endfacet
facet normal -0.624 -0.001 -0.782
outer loop
vertex -125.1 -44 159.4
vertex -124.9 43.2 159.1
vertex -116.2 -44 152.3
endloop
endfacet
facet normal 0.776 0.001 -0.631
outer loop
vertex -49.1 -57.6 160.9
vertex -56.5 -57.1 151.8
vertex -54.9 58.5 153.9
endloop
endfacet
facet normal -0.562 0.338 -0.755
outer loop
vertex -130 50.8 166.3
vertex -124.9 43.2 159.1
vertex -135.7 44.9 167.9
endloop
endfacet
facet normal 0.772 0 -0.636
outer loop
vertex -47.9 57.2 162.4
vertex -49.1 -57.6 160.9
vertex -54.9 58.5 153.9
endloop
endfacet
facet normal -0.266 -0.903 -0.337
outer loop
vertex -152.4 -56.7 192
vertex -100.6 -55.6 148.2
vertex -93.4 -58.8 151.1
endloop
endfacet
facet normal -0.299 0.879 -0.372
outer loop
vertex -101.1 55.2 147.9
vertex -148.8 58.7 194.6
vertex -94.6 58.6 150.7
endloop
endfacet
facet normal -0.622 -0.079 -0.779
outer loop
vertex -116.2 -44 152.3
vertex -131.1 -46.1 164.4
vertex -125.1 -44 159.4
endloop
endfacet
facet normal -0.01 1 -0.015
outer loop
vertex -94.6 58.6 150.7
vertex -148.8 58.7 194.6
vertex -68.8 58.7 139.7
endloop
endfacet
facet normal -0.259 -0.909 -0.327
outer loop
vertex -152.4 -56.7 192
vertex -93.4 -58.8 151.1
vertex -147.8 -58.8 194.2
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex -93.4 -58.8 151.1
vertex -69.6 -58.8 140
vertex -147.8 -58.8 194.2
endloop
endfacet
facet normal -0.632 -0.002 -0.775
outer loop
vertex -135.7 44.9 167.9
vertex -124.9 43.2 159.1
vertex -131.1 -46.1 164.4
endloop
endfacet
facet normal -0.64 -0.001 -0.768
outer loop
vertex -124.9 43.2 159.1
vertex -125.1 -44 159.4
vertex -131.1 -46.1 164.4
endloop
endfacet
facet normal 0.683 0.553 -0.478
outer loop
vertex -47.9 57.2 162.4
vertex -54.9 58.5 153.9
vertex -40.1 58.8 175.4
endloop
endfacet
facet normal 0.787 0 -0.617
outer loop
vertex -47.9 57.2 162.4
vertex -42.9 -57.6 168.8
vertex -49.1 -57.6 160.9
endloop
endfacet
facet normal -0.606 0 -0.796
outer loop
vertex -137.8 -42.8 169.5
vertex -135.7 44.9 167.9
vertex -131.1 -46.1 164.4
endloop
endfacet
facet normal -0.541 -0.497 -0.678
outer loop
vertex -127.6 -53.6 167.1
vertex -146.6 -46 176.7
vertex -131.1 -46.1 164.4
endloop
endfacet
facet normal -0.407 -0.764 -0.5
outer loop
vertex -127.6 -53.6 167.1
vertex -100.6 -55.6 148.2
vertex -152.4 -56.7 192
endloop
endfacet
facet normal 0.52 -0.75 -0.408
outer loop
vertex -49.1 -57.6 160.9
vertex -42.9 -57.6 168.8
vertex -52.7 -58.9 158.7
endloop
endfacet
facet normal 0.288 0.914 -0.285
outer loop
vertex -39.9 57.8 172.4
vertex -47.9 57.2 162.4
vertex -40.1 58.8 175.4
endloop
endfacet
facet normal 0.096 0.992 -0.08
outer loop
vertex -54.9 58.5 153.9
vertex -68.8 58.7 139.7
vertex -40.1 58.8 175.4
endloop
endfacet
facet normal 0.781 -0.001 -0.625
outer loop
vertex -39.9 57.8 172.4
vertex -42.9 -57.6 168.8
vertex -47.9 57.2 162.4
endloop
endfacet
facet normal -0.621 -0.052 -0.782
outer loop
vertex -137.8 -42.8 169.5
vertex -131.1 -46.1 164.4
vertex -146.6 -46 176.7
endloop
endfacet
facet normal -0.623 0.001 -0.783
outer loop
vertex -137.8 -42.8 169.5
vertex -144.5 43.2 174.9
vertex -135.7 44.9 167.9
endloop
endfacet
facet normal 0.642 -0.53 -0.554
outer loop
vertex -42.9 -57.6 168.8
vertex -31.8 -58.7 182.7
vertex -52.7 -58.9 158.7
endloop
endfacet
facet normal -0.356 0.89 0.284
outer loop
vertex -40.1 58.8 175.4
vertex -68.8 58.7 139.7
vertex -11.9 58.7 211.1
endloop
endfacet
facet normal -0.633 -0.001 -0.774
outer loop
vertex -146.6 -46 176.7
vertex -144.5 43.2 174.9
vertex -137.8 -42.8 169.5
endloop
endfacet
facet normal 0.778 -0.001 -0.628
outer loop
vertex -42.9 -57.6 168.8
vertex -39.9 57.8 172.4
vertex -36.6 -57.6 176.6
endloop
endfacet
facet normal 0.775 -0.089 -0.626
outer loop
vertex -42.9 -57.6 168.8
vertex -36.6 -57.6 176.6
vertex -31.8 -58.7 182.7
endloop
endfacet
facet normal -0.363 -0.874 0.324
outer loop
vertex -52.7 -58.9 158.7
vertex -31.8 -58.7 182.7
vertex -69.6 -58.8 140
endloop
endfacet
facet normal -0.481 0.635 -0.604
outer loop
vertex -101.1 55.2 147.9
vertex -130 50.8 166.3
vertex -155.5 54.4 190.4
endloop
endfacet
facet normal 0.353 0.895 -0.275
outer loop
vertex -40.1 58.8 175.4
vertex -31 57.7 183.5
vertex -39.9 57.8 172.4
endloop
endfacet
facet normal -0.574 0.354 -0.739
outer loop
vertex -130 50.8 166.3
vertex -135.7 44.9 167.9
vertex -153.3 45.4 181.8
endloop
endfacet
facet normal 0.78 0 -0.626
outer loop
vertex -39.9 57.8 172.4
vertex -31 57.7 183.5
vertex -36.6 -57.6 176.6
endloop
endfacet
facet normal 0.013 -1 -0.009
outer loop
vertex -69.6 -58.8 140
vertex -31.8 -58.7 182.7
vertex -3.3 -58.8 233.7
endloop
endfacet
facet normal -0.62 -0.02 -0.784
outer loop
vertex -144.5 43.2 174.9
vertex -153.3 45.4 181.8
vertex -135.7 44.9 167.9
endloop
endfacet
facet normal 0.786 -0.001 -0.619
outer loop
vertex -36.6 -57.6 176.6
vertex -31 57.7 183.5
vertex -31.8 -58.7 182.7
endloop
endfacet
facet normal -0.617 -0.001 -0.787
outer loop
vertex -153.3 45.4 181.8
vertex -144.5 43.2 174.9
vertex -146.6 -46 176.7
endloop
endfacet
facet normal -0.627 -0.002 -0.779
outer loop
vertex -146.6 -46 176.7
vertex -155.8 -45.5 184.1
vertex -153.3 45.4 181.8
endloop
endfacet
facet normal -0.557 0.498 -0.664
outer loop
vertex -153.3 45.4 181.8
vertex -155.5 54.4 190.4
vertex -130 50.8 166.3
endloop
endfacet
facet normal -0.569 -0.468 -0.676
outer loop
vertex -156.6 -52.9 189.9
vertex -155.8 -45.5 184.1
vertex -146.6 -46 176.7
endloop
endfacet
facet normal -0.542 -0.503 -0.673
outer loop
vertex -146.6 -46 176.7
vertex -127.6 -53.6 167.1
vertex -156.6 -52.9 189.9
endloop
endfacet
facet normal 0.775 -0.001 -0.632
outer loop
vertex -27.4 -57.6 188.1
vertex -31.8 -58.7 182.7
vertex -31 57.7 183.5
endloop
endfacet
facet normal -0.741 0.003 -0.672
outer loop
vertex -155.8 -45.5 184.1
vertex -159.1 45.5 188.2
vertex -153.3 45.4 181.8
endloop
endfacet
facet normal -0.421 -0.748 -0.512
outer loop
vertex -156.6 -52.9 189.9
vertex -127.6 -53.6 167.1
vertex -152.4 -56.7 192
endloop
endfacet
facet normal 0.768 -0.211 -0.604
outer loop
vertex -25 57.5 191.2
vertex -31 57.7 183.5
vertex -19.3 58.5 198.1
endloop
endfacet
facet normal -0.314 0.867 -0.386
outer loop
vertex -101.1 55.2 147.9
vertex -155.5 54.4 190.4
vertex -148.8 58.7 194.6
endloop
endfacet
facet normal -0.669 0.422 -0.612
outer loop
vertex -153.3 45.4 181.8
vertex -159.1 45.5 188.2
vertex -155.5 54.4 190.4
endloop
endfacet
facet normal 0.713 -0.516 -0.475
outer loop
vertex -27.4 -57.6 188.1
vertex -20 -58.9 200.6
vertex -31.8 -58.7 182.7
endloop
endfacet
facet normal 0.463 0.783 -0.414
outer loop
vertex -31 57.7 183.5
vertex -40.1 58.8 175.4
vertex -19.3 58.5 198.1
endloop
endfacet
facet normal 0.789 0 -0.615
outer loop
vertex -31 57.7 183.5
vertex -25 57.5 191.2
vertex -27.4 -57.6 188.1
endloop
endfacet
facet normal -0.877 -0.01 -0.48
outer loop
vertex -159.1 45.5 188.2
vertex -155.8 -45.5 184.1
vertex -160.6 -46.5 192.9
endloop
endfacet
facet normal -0.826 -0.29 -0.483
outer loop
vertex -160.6 -46.5 192.9
vertex -155.8 -45.5 184.1
vertex -156.6 -52.9 189.9
endloop
endfacet
facet normal -0.968 0.003 -0.251
outer loop
vertex -160.6 47 194
vertex -159.1 45.5 188.2
vertex -160.6 -46.5 192.9
endloop
endfacet
facet normal 0.782 0 -0.623
outer loop
vertex -21.1 -57.6 196
vertex -27.4 -57.6 188.1
vertex -25 57.5 191.2
endloop
endfacet
facet normal 0.425 -0.839 -0.339
outer loop
vertex -27.4 -57.6 188.1
vertex -21.1 -57.6 196
vertex -20 -58.9 200.6
endloop
endfacet
facet normal 0.082 0.995 -0.062
outer loop
vertex -40.1 58.8 175.4
vertex -11.9 58.7 211.1
vertex -19.3 58.5 198.1
endloop
endfacet
facet normal -0.845 0.423 -0.328
outer loop
vertex -155.5 54.4 190.4
vertex -159.1 45.5 188.2
vertex -160.6 47 194
endloop
endfacet
facet normal -0.091 -0.995 0.049
outer loop
vertex -31.8 -58.7 182.7
vertex -20 -58.9 200.6
vertex -3.3 -58.8 233.7
endloop
endfacet
facet normal 0.771 0 -0.637
outer loop
vertex -25 57.5 191.2
vertex -19.3 58.5 198.1
vertex -21.1 -57.6 196
endloop
endfacet
facet normal -0.565 0.823 0.058
outer loop
vertex -156 53.2 202.5
vertex -148.8 58.7 194.6
vertex -155.5 54.4 190.4
endloop
endfacet
facet normal -0.846 -0.533 0.008
outer loop
vertex -156.6 -52.9 189.9
vertex -157.3 -51.6 202.3
vertex -160.6 -46.5 192.9
endloop
endfacet
facet normal -0.665 -0.746 -0.02
outer loop
vertex -152.4 -56.7 192
vertex -153.1 -56.3 200.2
vertex -156.6 -52.9 189.9
endloop
endfacet
facet normal -0.419 -0.908 0.009
outer loop
vertex -152.4 -56.7 192
vertex -147.8 -58.8 194.2
vertex -153.1 -56.3 200.2
endloop
endfacet
facet normal -0.739 -0.673 0.029
outer loop
vertex -157.3 -51.6 202.3
vertex -156.6 -52.9 189.9
vertex -153.1 -56.3 200.2
endloop
endfacet
facet normal -0.429 0.876 0.219
outer loop
vertex -148.8 58.7 194.6
vertex -156 53.2 202.5
vertex -144.3 58.1 205.8
endloop
endfacet
facet normal -0.818 0.575 0.023
outer loop
vertex -156 53.2 202.5
vertex -155.5 54.4 190.4
vertex -160.6 47 194
endloop
endfacet
facet normal -1 0 0
outer loop
vertex -160.6 47 194
vertex -160.6 -46.5 192.9
vertex -160.6 40.8 208.9
endloop
endfacet
facet normal -1 -0.001 0.007
outer loop
vertex -160.6 40.8 208.9
vertex -160.6 -46.5 192.9
vertex -160.5 -41.7 209.1
endloop
endfacet
facet normal -0.918 -0.378 0.118
outer loop
vertex -160.6 -46.5 192.9
vertex -157.3 -51.6 202.3
vertex -160.5 -41.7 209.1
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex -69.6 -58.8 140
vertex -3.3 -58.8 233.7
vertex -109.3 -58.8 244.4
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex -69.6 -58.8 140
vertex -109.3 -58.8 244.4
vertex -147.8 -58.8 194.2
endloop
endfacet
facet normal -0.905 0.357 0.229
outer loop
vertex -158.4 45 205.8
vertex -156 53.2 202.5
vertex -160.6 47 194
endloop
endfacet
facet normal -0.527 -0.59 0.611
outer loop
vertex -160.5 -41.7 209.1
vertex -157.3 -51.6 202.3
vertex -156.3 -43.9 210.6
endloop
endfacet
facet normal -0.251 -0.952 0.175
outer loop
vertex -129.4 -58.3 223.4
vertex -153.1 -56.3 200.2
vertex -147.8 -58.8 194.2
endloop
endfacet
facet normal 0.795 0 -0.606
outer loop
vertex -11.1 -57.4 208.9
vertex -19.3 58.5 198.1
vertex -11.6 57.3 208.2
endloop
endfacet
facet normal 0.79 -0.001 -0.613
outer loop
vertex -21.1 -57.6 196
vertex -19.3 58.5 198.1
vertex -11.1 -57.4 208.9
endloop
endfacet
facet normal 0.457 -0.821 -0.341
outer loop
vertex -21.1 -57.6 196
vertex -11.1 -57.4 208.9
vertex -20 -58.9 200.6
endloop
endfacet
facet normal -0.052 0.983 0.176
outer loop
vertex -159.1 43.6 213.4
vertex -158.4 45 205.8
vertex -160.6 47 194
endloop
endfacet
facet normal -0.945 0.303 0.126
outer loop
vertex -160.6 47 194
vertex -160.6 40.8 208.9
vertex -159.1 43.6 213.4
endloop
endfacet
facet normal 0.541 0.778 -0.32
outer loop
vertex -19.3 58.5 198.1
vertex -11.9 58.7 211.1
vertex -11.6 57.3 208.2
endloop
endfacet
facet normal 0 1 0
outer loop
vertex -68.8 58.7 139.7
vertex -148.8 58.7 194.6
vertex -11.9 58.7 211.1
endloop
endfacet
facet normal -0.124 -0.988 0.095
outer loop
vertex -147.8 -58.8 194.2
vertex -109.3 -58.8 244.4
vertex -129.4 -58.3 223.4
endloop
endfacet
facet normal -0.569 -0.701 0.43
outer loop
vertex -157.3 -51.6 202.3
vertex -153.1 -56.3 200.2
vertex -142.1 -53.4 219.5
endloop
endfacet
facet normal 0.668 -0.361 -0.651
outer loop
vertex -11.1 -57.4 208.9
vertex -6.3 -58.8 214.6
vertex -20 -58.9 200.6
endloop
endfacet
facet normal 0.374 0.85 -0.372
outer loop
vertex -11.9 58.7 211.1
vertex -6 57.9 215.2
vertex -11.6 57.3 208.2
endloop
endfacet
facet normal 0.781 0 -0.625
outer loop
vertex -6 57.9 215.2
vertex -11.1 -57.4 208.9
vertex -11.6 57.3 208.2
endloop
endfacet
facet normal -0.66 0.717 -0.226
outer loop
vertex -159.1 43.6 213.4
vertex -160.6 40.8 208.9
vertex -163 39.6 212.1
endloop
endfacet
facet normal -0.799 -0.007 -0.602
outer loop
vertex -161.9 -40.1 211.6
vertex -163 39.6 212.1
vertex -160.6 40.8 208.9
endloop
endfacet
facet normal -0.873 -0.002 -0.488
outer loop
vertex -160.5 -41.7 209.1
vertex -161.9 -40.1 211.6
vertex -160.6 40.8 208.9
endloop
endfacet
facet normal -0.675 -0.499 0.544
outer loop
vertex -142.1 -53.4 219.5
vertex -156.3 -43.9 210.6
vertex -157.3 -51.6 202.3
endloop
endfacet
facet normal 0.765 0.001 -0.644
outer loop
vertex -11.1 -57.4 208.9
vertex -6 57.9 215.2
vertex -6.3 -58.8 214.6
endloop
endfacet
facet normal -0.582 -0.003 -0.813
outer loop
vertex -163 39.6 212.1
vertex -161.9 -40.1 211.6
vertex -169.6 -37.8 217.1
endloop
endfacet
facet normal -0.674 -0.482 0.56
outer loop
vertex -142.1 -53.4 219.5
vertex -145.7 -45 222.4
vertex -156.3 -43.9 210.6
endloop
endfacet
facet normal -0.516 -0.823 0.238
outer loop
vertex -160.5 -41.7 209.1
vertex -156.3 -43.9 210.6
vertex -161.9 -40.1 211.6
endloop
endfacet
facet normal 0.009 -1 -0.001
outer loop
vertex -20 -58.9 200.6
vertex -6.3 -58.8 214.6
vertex -3.3 -58.8 233.7
endloop
endfacet
facet normal -0.621 0.002 -0.784
outer loop
vertex -169.6 -37.8 217.1
vertex -170.2 37.9 217.8
vertex -163 39.6 212.1
endloop
endfacet
facet normal -0.708 0.432 0.558
outer loop
vertex -127.2 45.9 244.7
vertex -156 53.2 202.5
vertex -158.4 45 205.8
endloop
endfacet
facet normal 0.795 0.001 -0.607
outer loop
vertex -6 57.9 215.2
vertex -2.1 -57.7 220.1
vertex -6.3 -58.8 214.6
endloop
endfacet
facet normal 0.777 0 -0.629
outer loop
vertex -2.1 -57.7 220.1
vertex -6 57.9 215.2
vertex 0.8 57.3 223.6
endloop
endfacet
facet normal -0.612 -0.315 -0.725
outer loop
vertex -169.6 -37.8 217.1
vertex -161.9 -40.1 211.6
vertex -177.3 -40.1 224.6
endloop
endfacet
facet normal -0.501 0.667 -0.551
outer loop
vertex -159.1 43.6 213.4
vertex -163 39.6 212.1
vertex -174.7 43.7 227.7
endloop
endfacet
facet normal -0.386 0.779 -0.494
outer loop
vertex -174.7 43.7 227.7
vertex -163 39.6 212.1
vertex -176.7 40.3 223.9
endloop
endfacet
facet normal -0.636 0.182 -0.75
outer loop
vertex -163 39.6 212.1
vertex -170.2 37.9 217.8
vertex -176.7 40.3 223.9
endloop
endfacet
facet normal -0.533 -0.639 -0.555
outer loop
vertex -173.4 -43.8 226.9
vertex -161.9 -40.1 211.6
vertex -156.3 -43.9 210.6
endloop
endfacet
facet normal 0.778 0.069 -0.625
outer loop
vertex 0.8 57.3 223.6
vertex -6 57.9 215.2
vertex 6.7 58.7 231.1
endloop
endfacet
facet normal -0.684 0.001 -0.729
outer loop
vertex -169.6 -37.8 217.1
vertex -176.7 40.3 223.9
vertex -170.2 37.9 217.8
endloop
endfacet
facet normal -0.698 -0.001 -0.717
outer loop
vertex -177.3 -40.1 224.6
vertex -176.7 40.3 223.9
vertex -169.6 -37.8 217.1
endloop
endfacet
facet normal -0.431 -0.823 0.369
outer loop
vertex -129.4 -58.3 223.4
vertex -142.1 -53.4 219.5
vertex -153.1 -56.3 200.2
endloop
endfacet
facet normal 0.34 0.886 -0.316
outer loop
vertex -6 57.9 215.2
vertex -11.9 58.7 211.1
vertex 6.7 58.7 231.1
endloop
endfacet
facet normal -0.14 0.984 0.109
outer loop
vertex -148.8 58.7 194.6
vertex -144.3 58.1 205.8
vertex -103.1 58.7 253.4
endloop
endfacet
facet normal -0.422 -0.756 -0.5
outer loop
vertex -177.3 -40.1 224.6
vertex -161.9 -40.1 211.6
vertex -173.4 -43.8 226.9
endloop
endfacet
facet normal 0.779 -0.342 -0.526
outer loop
vertex -2.1 -57.7 220.1
vertex 6.7 -58.9 233.9
vertex -6.3 -58.8 214.6
endloop
endfacet
facet normal -0.444 0.825 0.349
outer loop
vertex -144.3 58.1 205.8
vertex -156 53.2 202.5
vertex -109.2 57.8 251.2
endloop
endfacet
facet normal -0.182 0.97 0.162
outer loop
vertex -158.4 45 205.8
vertex -159.1 43.6 213.4
vertex -136.7 43.8 237.4
endloop
endfacet
facet normal -0.488 -0.793 0.364
outer loop
vertex -156.3 -43.9 210.6
vertex -145.7 -45 222.4
vertex -133.6 -43.9 241
endloop
endfacet
facet normal -0.441 0.833 0.335
outer loop
vertex -127.2 45.9 244.7
vertex -158.4 45 205.8
vertex -136.7 43.8 237.4
endloop
endfacet
facet normal 0.782 -0.001 -0.623
outer loop
vertex 7.3 -57.5 231.9
vertex -2.1 -57.7 220.1
vertex 0.8 57.3 223.6
endloop
endfacet
facet normal 0.504 -0.771 -0.389
outer loop
vertex -2.1 -57.7 220.1
vertex 7.3 -57.5 231.9
vertex 6.7 -58.9 233.9
endloop
endfacet
facet normal 0 1 0
outer loop
vertex -148.8 58.7 194.6
vertex -52.5 58.7 280.9
vertex -11.9 58.7 211.1
endloop
endfacet
facet normal -0.201 0.966 0.162
outer loop
vertex -144.3 58.1 205.8
vertex -109.2 57.8 251.2
vertex -103.1 58.7 253.4
endloop
endfacet
facet normal -0.979 0.006 -0.203
outer loop
vertex -177.3 -40.1 224.6
vertex -177.7 39 228.7
vertex -176.7 40.3 223.9
endloop
endfacet
facet normal -0.001 1 -0.008
outer loop
vertex -159.1 43.6 213.4
vertex -174.7 43.7 227.7
vertex -136.7 43.8 237.4
endloop
endfacet
facet normal -0.846 0.533 -0.032
outer loop
vertex -177.7 39 228.7
vertex -174.7 43.7 227.7
vertex -176.7 40.3 223.9
endloop
endfacet
facet normal 0.786 0 -0.618
outer loop
vertex 7.3 -57.5 231.9
vertex 0.8 57.3 223.6
vertex 6.7 58.7 231.1
endloop
endfacet
facet normal -0.425 -0.846 0.321
outer loop
vertex -127.7 -54 237
vertex -142.1 -53.4 219.5
vertex -129.4 -58.3 223.4
endloop
endfacet
facet normal 0 1 0
outer loop
vertex -148.8 58.7 194.6
vertex -103.1 58.7 253.4
vertex -52.5 58.7 280.9
endloop
endfacet
facet normal -1 -0.005 0
outer loop
vertex -177.7 39 228.7
vertex -177.3 -40.1 224.6
vertex -177.3 -40.1 229.4
endloop
endfacet
facet normal -0.688 -0.725 0
outer loop
vertex -177.3 -40.1 224.6
vertex -173.4 -43.8 226.9
vertex -177.3 -40.1 229.4
endloop
endfacet
facet normal -0.01 -1 0.002
outer loop
vertex -6.3 -58.8 214.6
vertex 6.7 -58.9 233.9
vertex -3.3 -58.8 233.7
endloop
endfacet
facet normal -0.468 0.8 0.374
outer loop
vertex -156 53.2 202.5
vertex -109 53.1 261.5
vertex -109.2 57.8 251.2
endloop
endfacet
facet normal -0.003 -1 0.003
outer loop
vertex -156.3 -43.9 210.6
vertex -133.6 -43.9 241
vertex -173.4 -43.8 226.9
endloop
endfacet
facet normal 1 0.005 0.002
outer loop
vertex 6.7 58.7 231.1
vertex 6.7 57.7 233.6
vertex 7.3 -57.5 231.9
endloop
endfacet
facet normal -0.806 0.001 0.592
outer loop
vertex -177.7 39 228.7
vertex -177.3 -40.1 229.4
vertex -171.5 -38 237.3
endloop
endfacet
facet normal -0.685 -0.482 0.547
outer loop
vertex -145.7 -45 222.4
vertex -142.1 -53.4 219.5
vertex -127.7 -54 237
endloop
endfacet
facet normal -0.003 1 0.003
outer loop
vertex -174.7 43.7 227.7
vertex -158.7 43.7 246.3
vertex -136.7 43.8 237.4
endloop
endfacet
facet normal 0.958 0.001 0.288
outer loop
vertex 6.7 57.7 233.6
vertex 6.7 -58.9 233.9
vertex 7.3 -57.5 231.9
endloop
endfacet
facet normal -0.806 0.001 0.591
outer loop
vertex -177.7 39 228.7
vertex -171.5 -38 237.3
vertex -170 37.3 239.2
endloop
endfacet
facet normal 0.608 0.002 0.794
outer loop
vertex 0.3 -57.7 238.8
vertex 6.7 -58.9 233.9
vertex 6.7 57.7 233.6
endloop
endfacet
facet normal -0.685 -0.482 0.547
outer loop
vertex -145.7 -45 222.4
vertex -127.7 -54 237
vertex -119 -45.6 255.3
endloop
endfacet
facet normal -0.642 0.528 0.556
outer loop
vertex -177.7 39 228.7
vertex -170 37.3 239.2
vertex -174.7 43.7 227.7
endloop
endfacet
facet normal -0.411 -0.855 0.318
outer loop
vertex -119 -45.6 255.3
vertex -133.6 -43.9 241
vertex -145.7 -45 222.4
endloop
endfacet
facet normal 0.278 0.892 0.357
outer loop
vertex -3.1 57.6 241.5
vertex 6.7 57.7 233.6
vertex 6.7 58.7 231.1
endloop
endfacet
facet normal 0.628 0 0.779
outer loop
vertex 0.3 -57.7 238.8
vertex 6.7 57.7 233.6
vertex -3.1 57.6 241.5
endloop
endfacet
facet normal -0.765 0.377 0.522
outer loop
vertex -170 37.3 239.2
vertex -162.6 39.7 248.3
vertex -174.7 43.7 227.7
endloop
endfacet
facet normal -0.504 -0.781 0.37
outer loop
vertex -156.4 -42.7 252.4
vertex -177.3 -40.1 229.4
vertex -173.4 -43.8 226.9
endloop
endfacet
facet normal -0.717 -0.33 0.614
outer loop
vertex -156.4 -42.7 252.4
vertex -171.5 -38 237.3
vertex -177.3 -40.1 229.4
endloop
endfacet
facet normal -0.693 0.462 0.553
outer loop
vertex -156 53.2 202.5
vertex -127.2 45.9 244.7
vertex -109 53.1 261.5
endloop
endfacet
facet normal 0.617 0.113 0.779
outer loop
vertex 0.3 -57.7 238.8
vertex -9.5 -57.9 246.6
vertex 6.7 -58.9 233.9
endloop
endfacet
facet normal 0.301 0.876 0.376
outer loop
vertex 6.7 58.7 231.1
vertex -9.6 57.6 246.7
vertex -3.1 57.6 241.5
endloop
endfacet
facet normal -0.519 0.729 0.446
outer loop
vertex -174.7 43.7 227.7
vertex -162.6 39.7 248.3
vertex -158.7 43.7 246.3
endloop
endfacet
facet normal -0.78 0 0.626
outer loop
vertex -170 37.3 239.2
vertex -171.5 -38 237.3
vertex -163.4 -37.7 247.4
endloop
endfacet
facet normal -0.01 -1 -0.016
outer loop
vertex -3.3 -58.8 233.7
vertex 6.7 -58.9 233.9
vertex -36 -59 265.1
endloop
endfacet
facet normal 0.486 0.676 0.555
outer loop
vertex 6.7 58.7 231.1
vertex -16.1 58 251.9
vertex -9.6 57.6 246.7
endloop
endfacet
facet normal 0.625 0 0.781
outer loop
vertex -9.6 57.6 246.7
vertex -9.5 -57.9 246.6
vertex -3.1 57.6 241.5
endloop
endfacet
facet normal -0.706 -0.41 0.578
outer loop
vertex -156.4 -42.7 252.4
vertex -163.4 -37.7 247.4
vertex -171.5 -38 237.3
endloop
endfacet
facet normal 0.623 0 0.782
outer loop
vertex -9.5 -57.9 246.6
vertex 0.3 -57.7 238.8
vertex -3.1 57.6 241.5
endloop
endfacet
facet normal -0.776 0.001 0.631
outer loop
vertex -170 37.3 239.2
vertex -163.4 -37.7 247.4
vertex -162.6 39.7 248.3
endloop
endfacet
facet normal -0.697 -0.465 0.545
outer loop
vertex -127.7 -54 237
vertex -113.4 -52 257
vertex -119 -45.6 255.3
endloop
endfacet
facet normal 0.491 -0.557 0.67
outer loop
vertex -36 -59 265.1
vertex 6.7 -58.9 233.9
vertex -9.5 -57.9 246.6
endloop
endfacet
facet normal 0 1 0
outer loop
vertex -11.9 58.7 211.1
vertex -52.5 58.7 280.9
vertex 6.7 58.7 231.1
endloop
endfacet
facet normal 0.625 0 0.781
outer loop
vertex -16.1 58 251.9
vertex -9.5 -57.9 246.6
vertex -9.6 57.6 246.7
endloop
endfacet
facet normal -0.401 -0.858 0.321
outer loop
vertex -129.4 -58.3 223.4
vertex -100 -54 271.6
vertex -127.7 -54 237
endloop
endfacet
facet normal -0.003 1 0.003
outer loop
vertex -114.1 43.8 265.9
vertex -136.7 43.8 237.4
vertex -139.5 43.7 271.1
endloop
endfacet
facet normal -0.788 0.001 0.616
outer loop
vertex -156.9 38 255.6
vertex -162.6 39.7 248.3
vertex -163.4 -37.7 247.4
endloop
endfacet
facet normal 0.627 0 0.779
outer loop
vertex -16.1 58 251.9
vertex -19.8 -57.8 254.9
vertex -9.5 -57.9 246.6
endloop
endfacet
facet normal 0.32 -0.856 0.407
outer loop
vertex -9.5 -57.9 246.6
vertex -19.8 -57.8 254.9
vertex -36 -59 265.1
endloop
endfacet
facet normal -0.003 1 0.003
outer loop
vertex -158.7 43.7 246.3
vertex -139.5 43.7 271.1
vertex -136.7 43.8 237.4
endloop
endfacet
facet normal 0.231 0.93 0.285
outer loop
vertex 6.7 58.7 231.1
vertex -36.7 58.1 268.3
vertex -16.1 58 251.9
endloop
endfacet
facet normal -0.459 0.811 0.364
outer loop
vertex -136.7 43.8 237.4
vertex -114.1 43.8 265.9
vertex -127.2 45.9 244.7
endloop
endfacet
facet normal -0.649 -0.556 0.52
outer loop
vertex -113.4 -52 257
vertex -127.7 -54 237
vertex -100 -54 271.6
endloop
endfacet
facet normal -0.115 -0.99 0.086
outer loop
vertex -129.4 -58.3 223.4
vertex -109.3 -58.8 244.4
vertex -71.8 -58.8 294.3
endloop
endfacet
facet normal -0.406 -0.854 0.324
outer loop
vertex -71.8 -58.8 294.3
vertex -100 -54 271.6
vertex -129.4 -58.3 223.4
endloop
endfacet
facet normal 0.483 0.661 0.574
outer loop
vertex -52.5 58.7 280.9
vertex -36.7 58.1 268.3
vertex 6.7 58.7 231.1
endloop
endfacet
facet normal -0.774 0.092 0.626
outer loop
vertex -156.9 38 255.6
vertex -150.2 38.6 263.8
vertex -162.6 39.7 248.3
endloop
endfacet
facet normal -0.778 -0.001 0.629
outer loop
vertex -156.9 38 255.6
vertex -163.4 -37.7 247.4
vertex -152.4 -37.9 261
endloop
endfacet
facet normal 0.623 0.002 0.782
outer loop
vertex -26.9 57.4 260.5
vertex -16.1 58 251.9
vertex -36.7 58.1 268.3
endloop
endfacet
facet normal 0.623 0 0.782
outer loop
vertex -19.8 -57.8 254.9
vertex -16.1 58 251.9
vertex -26.9 57.4 260.5
endloop
endfacet
facet normal -0.707 -0.424 0.566
outer loop
vertex -156.4 -42.7 252.4
vertex -152.4 -37.9 261
vertex -163.4 -37.7 247.4
endloop
endfacet
facet normal 0.288 -0.89 0.353
outer loop
vertex -19.8 -57.8 254.9
vertex -25.5 -57.9 259.3
vertex -36 -59 265.1
endloop
endfacet
facet normal -0.003 -1 0.003
outer loop
vertex -133.6 -43.9 241
vertex -136.8 -43.8 273.8
vertex -173.4 -43.8 226.9
endloop
endfacet
facet normal 0.611 -0.001 0.792
outer loop
vertex -26.9 57.4 260.5
vertex -25.5 -57.9 259.3
vertex -19.8 -57.8 254.9
endloop
endfacet
facet normal -0.774 -0.001 0.633
outer loop
vertex -150.2 38.6 263.8
vertex -156.9 38 255.6
vertex -152.4 -37.9 261
endloop
endfacet
facet normal -0.342 -0.901 0.267
outer loop
vertex -136.8 -43.8 273.8
vertex -156.4 -42.7 252.4
vertex -173.4 -43.8 226.9
endloop
endfacet
facet normal -0.497 -0.761 0.417
outer loop
vertex -104.5 -44 275.5
vertex -133.6 -43.9 241
vertex -119 -45.6 255.3
endloop
endfacet
facet normal 0.291 -0.887 0.359
outer loop
vertex -25.5 -57.9 259.3
vertex -32.9 -57.9 265.3
vertex -36 -59 265.1
endloop
endfacet
facet normal -0.538 0.733 0.417
outer loop
vertex -158.7 43.7 246.3
vertex -162.6 39.7 248.3
vertex -139.5 43.7 271.1
endloop
endfacet
facet normal 0.63 0 0.777
outer loop
vertex -32.9 -57.9 265.3
vertex -25.5 -57.9 259.3
vertex -26.9 57.4 260.5
endloop
endfacet
facet normal -0.006 -1 0.002
outer loop
vertex -133.6 -43.9 241
vertex -104.5 -44 275.5
vertex -136.8 -43.8 273.8
endloop
endfacet
facet normal 0.623 0 0.782
outer loop
vertex -26.9 57.4 260.5
vertex -36.7 58.1 268.3
vertex -32.9 -57.9 265.3
endloop
endfacet
facet normal -0.731 -0.392 0.559
outer loop
vertex -152.4 -37.9 261
vertex -156.4 -42.7 252.4
vertex -135 -39 283
endloop
endfacet
facet normal -0.755 -0.301 0.583
outer loop
vertex -150.2 38.6 263.8
vertex -141.4 38.4 275.1
vertex -162.6 39.7 248.3
endloop
endfacet
facet normal 0.622 -0.047 0.782
outer loop
vertex -52.5 58.7 280.9
vertex -45 58.1 274.9
vertex -36.7 58.1 268.3
endloop
endfacet
facet normal -0.433 0.83 0.35
outer loop
vertex -127.2 45.9 244.7
vertex -114.1 43.8 265.9
vertex -96 45.7 283.8
endloop
endfacet
facet normal -0.61 0.605 0.512
outer loop
vertex -139.5 43.7 271.1
vertex -162.6 39.7 248.3
vertex -141.4 38.4 275.1
endloop
endfacet
facet normal -0.55 -0.691 0.468
outer loop
vertex -135 -39 283
vertex -156.4 -42.7 252.4
vertex -136.8 -43.8 273.8
endloop
endfacet
facet normal -0.694 0.457 0.556
outer loop
vertex -127.2 45.9 244.7
vertex -96 45.7 283.8
vertex -109 53.1 261.5
endloop
endfacet
facet normal -0.789 0 0.614
outer loop
vertex -150.2 38.6 263.8
vertex -152.4 -37.9 261
vertex -140.5 -36.8 276.3
endloop
endfacet
facet normal 0.623 0 0.782
outer loop
vertex -32.9 -57.9 265.3
vertex -36.7 58.1 268.3
vertex -43.7 -57.9 273.9
endloop
endfacet
facet normal -0.7 -0.469 0.539
outer loop
vertex -104.5 -44 275.5
vertex -119 -45.6 255.3
vertex -113.4 -52 257
endloop
endfacet
facet normal 0.29 -0.885 0.365
outer loop
vertex -32.9 -57.9 265.3
vertex -43.7 -57.9 273.9
vertex -36 -59 265.1
endloop
endfacet
facet normal -0.789 0 0.614
outer loop
vertex -140.5 -36.8 276.3
vertex -141.4 38.4 275.1
vertex -150.2 38.6 263.8
endloop
endfacet
facet normal -0.667 -0.511 0.542
outer loop
vertex -113.4 -52 257
vertex -100 -54 271.6
vertex -104.5 -44 275.5
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex -109.3 -58.8 244.4
vertex -3.3 -58.8 233.7
vertex -71.8 -58.8 294.3
endloop
endfacet
facet normal 0.622 0 0.783
outer loop
vertex -45 58.1 274.9
vertex -43.7 -57.9 273.9
vertex -36.7 58.1 268.3
endloop
endfacet
facet normal -0.784 -0.084 0.616
outer loop
vertex -135 -39 283
vertex -140.5 -36.8 276.3
vertex -152.4 -37.9 261
endloop
endfacet
facet normal -0.207 0.961 0.182
outer loop
vertex -109.2 57.8 251.2
vertex -75.1 56.4 297.5
vertex -103.1 58.7 253.4
endloop
endfacet
facet normal -0.474 0.798 0.373
outer loop
vertex -75.1 56.4 297.5
vertex -109.2 57.8 251.2
vertex -109 53.1 261.5
endloop
endfacet
facet normal -0.003 1 0.006
outer loop
vertex -139.5 43.7 271.1
vertex -116.7 43.6 300.6
vertex -114.1 43.8 265.9
endloop
endfacet
facet normal -0.548 0.704 0.451
outer loop
vertex -109 53.1 261.5
vertex -78.8 50.7 301.9
vertex -75.1 56.4 297.5
endloop
endfacet
facet normal -0.604 -0.652 0.458
outer loop
vertex -128.6 -39.3 291
vertex -135 -39 283
vertex -136.8 -43.8 273.8
endloop
endfacet
facet normal 0.625 0 0.781
outer loop
vertex -51.8 -57.9 280.4
vertex -45 58.1 274.9
vertex -52.5 58.7 280.9
endloop
endfacet
facet normal -0.783 0.001 0.621
outer loop
vertex -141.4 38.4 275.1
vertex -140.5 -36.8 276.3
vertex -134.5 38.1 283.8
endloop
endfacet
facet normal 0.626 0 0.78
outer loop
vertex -45 58.1 274.9
vertex -51.8 -57.9 280.4
vertex -43.7 -57.9 273.9
endloop
endfacet
facet normal 0.297 -0.881 0.37
outer loop
vertex -43.7 -57.9 273.9
vertex -51.8 -57.9 280.4
vertex -36 -59 265.1
endloop
endfacet
facet normal -0.637 0.495 0.591
outer loop
vertex -114.1 43.8 265.9
vertex -89.4 43.8 292.5
vertex -96 45.7 283.8
endloop
endfacet
facet normal -0.679 -0.511 0.527
outer loop
vertex -100 -54 271.6
vertex -87.2 -51.4 290.6
vertex -104.5 -44 275.5
endloop
endfacet
facet normal -0.071 -0.994 -0.08
outer loop
vertex -71.8 -58.8 294.3
vertex -3.3 -58.8 233.7
vertex -36 -59 265.1
endloop
endfacet
facet normal 0.002 1 -0.004
outer loop
vertex -52.5 58.7 280.9
vertex -103.1 58.7 253.4
vertex -69.4 58.8 294.6
endloop
endfacet
facet normal -0.773 -0.002 0.634
outer loop
vertex -140.5 -36.8 276.3
vertex -135 -39 283
vertex -134.5 38.1 283.8
endloop
endfacet
facet normal -0.633 0.598 0.491
outer loop
vertex -141.4 38.4 275.1
vertex -116.7 43.6 300.6
vertex -139.5 43.7 271.1
endloop
endfacet
facet normal -0.711 0.429 0.557
outer loop
vertex -109 53.1 261.5
vertex -96 45.7 283.8
vertex -78.8 50.7 301.9
endloop
endfacet
facet normal 0.633 0 0.774
outer loop
vertex -52.5 58.7 280.9
vertex -59.6 57.8 286.7
vertex -51.8 -57.9 280.4
endloop
endfacet
facet normal 0.623 -0.001 0.782
outer loop
vertex -59.7 -58 286.7
vertex -51.8 -57.9 280.4
vertex -59.6 57.8 286.7
endloop
endfacet
facet normal -0.696 -0.361 0.62
outer loop
vertex -87.2 -51.4 290.6
vertex -89.4 -43.9 292.5
vertex -104.5 -44 275.5
endloop
endfacet
facet normal 0.337 -0.848 0.409
outer loop
vertex -51.8 -57.9 280.4
vertex -59.7 -58 286.7
vertex -36 -59 265.1
endloop
endfacet
facet normal -0.278 0.934 0.225
outer loop
vertex -75.1 56.4 297.5
vertex -69.4 58.8 294.6
vertex -103.1 58.7 253.4
endloop
endfacet
facet normal -0.006 1 0.005
outer loop
vertex -114.1 43.8 265.9
vertex -116.7 43.6 300.6
vertex -89.4 43.8 292.5
endloop
endfacet
facet normal -0.672 0.495 0.55
outer loop
vertex -116.7 43.6 300.6
vertex -141.4 38.4 275.1
vertex -134.5 38.1 283.8
endloop
endfacet
facet normal 0.629 0.037 0.776
outer loop
vertex -69.4 58.8 294.6
vertex -59.6 57.8 286.7
vertex -52.5 58.7 280.9
endloop
endfacet
facet normal -0.573 -0.683 0.452
outer loop
vertex -116.3 -43.8 299.8
vertex -128.6 -39.3 291
vertex -136.8 -43.8 273.8
endloop
endfacet
facet normal -0.781 -0.001 0.625
outer loop
vertex -135 -39 283
vertex -128.6 -39.3 291
vertex -134.5 38.1 283.8
endloop
endfacet
facet normal -0.007 -1 0.012
outer loop
vertex -136.8 -43.8 273.8
vertex -104.5 -44 275.5
vertex -89.4 -43.9 292.5
endloop
endfacet
facet normal -0.003 -1 0.002
outer loop
vertex -136.8 -43.8 273.8
vertex -89.4 -43.9 292.5
vertex -116.3 -43.8 299.8
endloop
endfacet
facet normal -0.6 -0.631 0.491
outer loop
vertex -100 -54 271.6
vertex -76.5 -54.5 299.7
vertex -87.2 -51.4 290.6
endloop
endfacet
facet normal -0.407 -0.853 0.325
outer loop
vertex -76.5 -54.5 299.7
vertex -100 -54 271.6
vertex -71.8 -58.8 294.3
endloop
endfacet
facet normal 0.275 -0.898 0.343
outer loop
vertex -71.8 -58.8 294.3
vertex -36 -59 265.1
vertex -59.7 -58 286.7
endloop
endfacet
facet normal -0.733 0.284 0.618
outer loop
vertex -96 45.7 283.8
vertex -89.4 43.8 292.5
vertex -78.8 50.7 301.9
endloop
endfacet
facet normal 0.63 -0.001 0.776
outer loop
vertex -59.6 57.8 286.7
vertex -66.6 -58 292.3
vertex -59.7 -58 286.7
endloop
endfacet
facet normal -0.003 1 0.014
outer loop
vertex -89.4 43.8 292.5
vertex -116.7 43.6 300.6
vertex -83.5 43.7 300.7
endloop
endfacet
facet normal -0.78 -0.001 0.626
outer loop
vertex -134.5 38.1 283.8
vertex -128.6 -39.3 291
vertex -124.3 37.7 296.5
endloop
endfacet
facet normal 0.628 0 0.779
outer loop
vertex -59.6 57.8 286.7
vertex -69.4 58.8 294.6
vertex -66.6 -58 292.3
endloop
endfacet
facet normal 0.265 -0.907 0.327
outer loop
vertex -59.7 -58 286.7
vertex -66.6 -58 292.3
vertex -71.8 -58.8 294.3
endloop
endfacet
facet normal 0.586 -0.002 0.81
outer loop
vertex -75.8 46.6 299.2
vertex -66.6 -58 292.3
vertex -69.4 58.8 294.6
endloop
endfacet
facet normal -0.641 0.596 0.484
outer loop
vertex -134.5 38.1 283.8
vertex -117.9 39.3 304.3
vertex -116.7 43.6 300.6
endloop
endfacet
facet normal -0.785 0 0.62
outer loop
vertex -124.3 37.7 296.5
vertex -128.6 -39.3 291
vertex -118.8 -38.9 303.4
endloop
endfacet
facet normal -0.778 0.057 0.626
outer loop
vertex -117.9 39.3 304.3
vertex -134.5 38.1 283.8
vertex -124.3 37.7 296.5
endloop
endfacet
facet normal 0.599 0 0.801
outer loop
vertex -75.8 46.6 299.2
vertex -76.5 -54.5 299.7
vertex -66.6 -58 292.3
endloop
endfacet
facet normal -0.584 -0.653 0.483
outer loop
vertex -118.8 -38.9 303.4
vertex -128.6 -39.3 291
vertex -116.3 -43.8 299.8
endloop
endfacet
facet normal 0.002 -1 0.021
outer loop
vertex -89.4 -43.9 292.5
vertex -82.8 -43.7 301.6
vertex -116.3 -43.8 299.8
endloop
endfacet
facet normal 0.373 -0.54 0.755
outer loop
vertex -76.5 -54.5 299.7
vertex -71.8 -58.8 294.3
vertex -66.6 -58 292.3
endloop
endfacet
facet normal 0.211 0.508 0.835
outer loop
vertex -78.8 50.7 301.9
vertex -69.4 58.8 294.6
vertex -75.1 56.4 297.5
endloop
endfacet
facet normal 0.635 -0.043 0.771
outer loop
vertex -75.8 46.6 299.2
vertex -69.4 58.8 294.6
vertex -78.8 50.7 301.9
endloop
endfacet
facet normal -0.74 0.405 0.537
outer loop
vertex -89.4 43.8 292.5
vertex -83.5 43.7 300.7
vertex -78.8 50.7 301.9
endloop
endfacet
facet normal -0.751 -0.36 0.553
outer loop
vertex -82.8 -43.7 301.6
vertex -89.4 -43.9 292.5
vertex -87.2 -51.4 290.6
endloop
endfacet
facet normal -0.645 -0.481 0.594
outer loop
vertex -87.2 -51.4 290.6
vertex -76.5 -54.5 299.7
vertex -82.8 -43.7 301.6
endloop
endfacet
facet normal 0.669 0 0.743
outer loop
vertex -79.7 -41 302.7
vertex -75.8 46.6 299.2
vertex -78.8 50.7 301.9
endloop
endfacet
facet normal 0.681 -0.001 0.732
outer loop
vertex -76.5 -54.5 299.7
vertex -75.8 46.6 299.2
vertex -79.7 -41 302.7
endloop
endfacet
facet normal -0.004 0.714 0.7
outer loop
vertex -116.7 43.6 300.6
vertex -107.1 41.6 302.7
vertex -83.5 43.7 300.7
endloop
endfacet
facet normal -0.773 0.002 0.634
outer loop
vertex -124.3 37.7 296.5
vertex -118.8 -38.9 303.4
vertex -117.9 39.3 304.3
endloop
endfacet
facet normal -0.031 -0.789 0.613
outer loop
vertex -116.3 -43.8 299.8
vertex -82.8 -43.7 301.6
vertex -107.2 -41.9 302.7
endloop
endfacet
facet normal -0.006 -0.828 0.561
outer loop
vertex -112.7 -40.1 305.3
vertex -116.3 -43.8 299.8
vertex -107.2 -41.9 302.7
endloop
endfacet
facet normal -0.462 0.161 0.872
outer loop
vertex -78.8 50.7 301.9
vertex -83.5 43.7 300.7
vertex -80.7 40.9 302.7
endloop
endfacet
facet normal 0.016 0.592 0.806
outer loop
vertex -80.7 40.9 302.7
vertex -83.5 43.7 300.7
vertex -107.1 41.6 302.7
endloop
endfacet
facet normal -0.028 0.656 0.754
outer loop
vertex -107.1 41.6 302.7
vertex -116.7 43.6 300.6
vertex -117.9 39.3 304.3
endloop
endfacet
facet normal 0.027 0.482 0.876
outer loop
vertex -111.8 37.5 305.1
vertex -107.1 41.6 302.7
vertex -117.9 39.3 304.3
endloop
endfacet
facet normal 0 0 1
outer loop
vertex -107.1 41.6 302.7
vertex -107.2 -41.9 302.7
vertex -80.7 40.9 302.7
endloop
endfacet
facet normal 0.368 0.004 0.93
outer loop
vertex -80.7 40.9 302.7
vertex -79.7 -41 302.7
vertex -78.8 50.7 301.9
endloop
endfacet
facet normal 0 0 1
outer loop
vertex -107.2 -41.9 302.7
vertex -79.7 -41 302.7
vertex -80.7 40.9 302.7
endloop
endfacet
facet normal 0.013 -0.39 0.921
outer loop
vertex -107.2 -41.9 302.7
vertex -82.8 -43.7 301.6
vertex -79.7 -41 302.7
endloop
endfacet
facet normal -0.338 -0.663 0.668
outer loop
vertex -118.8 -38.9 303.4
vertex -116.3 -43.8 299.8
vertex -112.7 -40.1 305.3
endloop
endfacet
facet normal -0.129 -0.244 0.961
outer loop
vertex -79.7 -41 302.7
vertex -82.8 -43.7 301.6
vertex -76.5 -54.5 299.7
endloop
endfacet
facet normal 0.455 -0.001 0.89
outer loop
vertex -111.8 37.5 305.1
vertex -107.2 -41.9 302.7
vertex -107.1 41.6 302.7
endloop
endfacet
facet normal 0.427 -0.003 0.904
outer loop
vertex -112.7 -40.1 305.3
vertex -107.2 -41.9 302.7
vertex -111.8 37.5 305.1
endloop
endfacet
facet normal -0.129 0.004 0.992
outer loop
vertex -117.9 39.3 304.3
vertex -112.7 -40.1 305.3
vertex -111.8 37.5 305.1
endloop
endfacet
facet normal -0.299 -0.008 0.954
outer loop
vertex -117.9 39.3 304.3
vertex -118.8 -38.9 303.4
vertex -112.7 -40.1 305.3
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
facet normal 0.011 -0.368 -0.93
outer loop
vertex 13.7 -60.3 50.5
vertex -0.4 -62 51
vertex -10.6 -60.8 50.4
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex 32.2 -52.9 50.4
vertex -10.6 -60.8 50.4
vertex -24.3 -56.8 50.4
endloop
endfacet
facet normal 0.005 -0.025 -1
outer loop
vertex 13.7 -60.3 50.5
vertex -10.6 -60.8 50.4
vertex 32.2 -52.9 50.4
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex 32.2 -52.9 50.4
vertex -24.3 -56.8 50.4
vertex -44.1 -43.8 50.4
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex 61.3 -7.2 50.4
vertex 32.2 -52.9 50.4
vertex -44.1 -43.8 50.4
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex 49.5 -37.1 50.4
vertex 32.2 -52.9 50.4
vertex 61.3 -7.2 50.4
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex 61.3 -7.2 50.4
vertex -44.1 -43.8 50.4
vertex -39.4 47.5 50.4
endloop
endfacet
facet normal 0.342 -0.135 -0.93
outer loop
vertex 57.2 -23.1 51.2
vertex 49.5 -37.1 50.4
vertex 61.3 -7.2 50.4
endloop
endfacet
facet normal -0.44 -0.08 -0.895
outer loop
vertex -55.9 -26.1 50.5
vertex -60.4 -12.5 51.5
vertex -62 -0.3 51.2
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex 50.5 35.8 50.4
vertex 61.3 -7.2 50.4
vertex -39.4 47.5 50.4
endloop
endfacet
facet normal -0.211 -0.023 -0.977
outer loop
vertex -55.9 -26.1 50.5
vertex -62 -0.3 51.2
vertex -60.3 13.7 50.5
endloop
endfacet
facet normal -0.011 -0.002 -1
outer loop
vertex -44.1 -43.8 50.4
vertex -55.9 -26.1 50.5
vertex -55 27.9 50.4
endloop
endfacet
facet normal -0.015 -0.002 -1
outer loop
vertex -55 27.9 50.4
vertex -55.9 -26.1 50.5
vertex -60.3 13.7 50.5
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex -39.4 47.5 50.4
vertex -44.1 -43.8 50.4
vertex -55 27.9 50.4
endloop
endfacet
facet normal 0.448 0.072 -0.891
outer loop
vertex 57.9 21.5 51
vertex 61.4 7.1 51.6
vertex 61.3 -7.2 50.4
endloop
endfacet
facet normal 0.156 0.039 -0.987
outer loop
vertex 61.3 -7.2 50.4
vertex 50.5 35.8 50.4
vertex 57.9 21.5 51
endloop
endfacet
facet normal -0.307 0.244 -0.92
outer loop
vertex -55 27.9 50.4
vertex -49 37.7 51
vertex -39.4 47.5 50.4
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex 38.3 48.4 50.4
vertex 50.5 35.8 50.4
vertex -39.4 47.5 50.4
endloop
endfacet
facet normal -0.19 0.371 -0.909
outer loop
vertex -15.4 59.8 50.4
vertex -39.4 47.5 50.4
vertex -28.5 54.8 51.1
endloop
endfacet
facet normal 0.005 -0.01 -1
outer loop
vertex 7.6 61.4 50.5
vertex -39.4 47.5 50.4
vertex -15.4 59.8 50.4
endloop
endfacet
facet normal 0 0.007 -1
outer loop
vertex 38.3 48.4 50.4
vertex -39.4 47.5 50.4
vertex 7.6 61.4 50.5
endloop
endfacet
facet normal 0.082 0.201 -0.976
outer loop
vertex 28.8 54.7 50.9
vertex 38.3 48.4 50.4
vertex 7.6 61.4 50.5
endloop
endfacet
facet normal -0.036 0.564 -0.825
outer loop
vertex 7.6 61.4 50.5
vertex -15.4 59.8 50.4
vertex -4.7 61.5 51.1
endloop
endfacet
facet normal 0.673 -0.737 -0.071
outer loop
vertex 32.2 -52.9 50.4
vertex 49.5 -37.1 50.4
vertex 38.9 -48.3 66.1
endloop
endfacet
facet normal 0.968 -0.251 -0.028
outer loop
vertex 57.2 -23.1 51.2
vertex 61.3 -7.2 50.4
vertex 57.6 -23.2 66.1
endloop
endfacet
facet normal 0.301 0.953 0.021
outer loop
vertex 6 61.6 64.4
vertex 28.8 54.7 50.9
vertex 7.6 61.4 50.5
endloop
endfacet
facet normal 0.008 1 -0.007
outer loop
vertex 7.6 61.4 50.5
vertex -4.7 61.5 51.1
vertex -4.8 61.6 65.9
endloop
endfacet
facet normal -0.548 -0.834 -0.06
outer loop
vertex -28.3 -55.4 67.4
vertex -44.1 -43.8 50.4
vertex -24.3 -56.8 50.4
endloop
endfacet
facet normal -0.691 -0.722 0.024
outer loop
vertex -44.1 -43.8 50.4
vertex -36.9 -50.1 68.2
vertex -48.6 -38.9 68.1
endloop
endfacet
facet normal -0.936 0.349 -0.045
outer loop
vertex -60.3 13.7 50.5
vertex -57 24.6 66.3
vertex -55 27.9 50.4
endloop
endfacet
facet normal 0.213 0.968 -0.135
outer loop
vertex 28.8 54.7 50.9
vertex 6 61.6 64.4
vertex 19.2 59.1 67.3
endloop
endfacet
facet normal -0.118 -0.993 0.017
outer loop
vertex -0.4 -62 51
vertex -0.3 -61.8 63.7
vertex -10.6 -60.8 50.4
endloop
endfacet
facet normal 0.371 -0.928 0.002
outer loop
vertex 13.7 -60.3 50.5
vertex 32.2 -52.9 50.4
vertex 10.6 -61.5 67.2
endloop
endfacet
facet normal 0.949 -0.303 -0.085
outer loop
vertex 57.6 -23.2 66.1
vertex 61.3 -7.2 50.4
vertex 60.1 -15.7 67.3
endloop
endfacet
facet normal -0.555 0.831 -0.032
outer loop
vertex -31.1 53.7 67.4
vertex -28.5 54.8 51.1
vertex -39.4 47.5 50.4
endloop
endfacet
facet normal 0.12 -0.993 0.015
outer loop
vertex -0.3 -61.8 63.7
vertex -0.4 -62 51
vertex 13.7 -60.3 50.5
endloop
endfacet
facet normal -0.948 -0.316 0.026
outer loop
vertex -60.4 -12.5 51.5
vertex -55.9 -26.1 50.5
vertex -61.7 -7.3 67.1
endloop
endfacet
facet normal -0.991 -0.131 -0.039
outer loop
vertex -60.4 -12.5 51.5
vertex -61.7 -7.3 67.1
vertex -62 -0.3 51.2
endloop
endfacet
facet normal -0.853 0.522 0.001
outer loop
vertex -57 24.6 66.3
vertex -49 37.7 51
vertex -55 27.9 50.4
endloop
endfacet
facet normal 0.718 0.695 -0.025
outer loop
vertex 38.2 49.1 67.2
vertex 50.5 35.8 50.4
vertex 38.3 48.4 50.4
endloop
endfacet
facet normal -0.002 1 -0.015
outer loop
vertex 7.6 61.4 50.5
vertex -4.8 61.6 65.9
vertex 6 61.6 64.4
endloop
endfacet
facet normal 0.887 0.46 0.034
outer loop
vertex 57.9 21.5 51
vertex 50.5 35.8 50.4
vertex 60.3 15.6 68.1
endloop
endfacet
facet normal -0.042 -0.998 -0.043
outer loop
vertex -10.6 -60.8 50.4
vertex -0.3 -61.8 63.7
vertex -6.7 -61.8 70
endloop
endfacet
facet normal 0.797 -0.605 -0.002
outer loop
vertex 52.8 -32.8 68.2
vertex 46.5 -41.1 67.5
vertex 49.5 -37.1 50.4
endloop
endfacet
facet normal 0.986 -0.168 -0.015
outer loop
vertex 61.3 -7.2 50.4
vertex 61.6 -6.9 67.1
vertex 60.1 -15.7 67.3
endloop
endfacet
facet normal -0.992 0.118 -0.042
outer loop
vertex -62 -0.3 51.2
vertex -61.6 9.3 68.6
vertex -60.3 13.7 50.5
endloop
endfacet
facet normal 0.701 0.711 -0.05
outer loop
vertex 50.5 35.8 50.4
vertex 38.2 49.1 67.2
vertex 47.8 39.7 68.1
endloop
endfacet
facet normal 0.551 0.834 -0.031
outer loop
vertex 28.8 54.7 50.9
vertex 38.2 49.1 67.2
vertex 38.3 48.4 50.4
endloop
endfacet
facet normal -0.358 0.932 -0.047
outer loop
vertex -28.5 54.8 51.1
vertex -18.8 59.4 68.4
vertex -15.4 59.8 50.4
endloop
endfacet
facet normal -0.212 0.977 -0.018
outer loop
vertex -15.4 59.8 50.4
vertex -18.8 59.4 68.4
vertex -8.6 61.6 67.8
endloop
endfacet
facet normal -0.154 0.987 -0.042
outer loop
vertex -15.4 59.8 50.4
vertex -8.6 61.6 67.8
vertex -4.7 61.5 51.1
endloop
endfacet
facet normal 0.048 -0.997 -0.063
outer loop
vertex 13.7 -60.3 50.5
vertex 10.6 -61.5 67.2
vertex -0.3 -61.8 63.7
endloop
endfacet
facet normal -0.28 -0.959 -0.052
outer loop
vertex -10.6 -60.8 50.4
vertex -17.5 -59.7 67.1
vertex -24.3 -56.8 50.4
endloop
endfacet
facet normal 0.314 -0.946 -0.081
outer loop
vertex 32.2 -52.9 50.4
vertex 26.9 -56.2 68.4
vertex 10.6 -61.5 67.2
endloop
endfacet
facet normal -0.37 -0.929 -0.011
outer loop
vertex -28.3 -55.4 67.4
vertex -24.3 -56.8 50.4
vertex -17.5 -59.7 67.1
endloop
endfacet
facet normal -0.528 -0.845 -0.085
outer loop
vertex -44.1 -43.8 50.4
vertex -28.3 -55.4 67.4
vertex -36.9 -50.1 68.2
endloop
endfacet
facet normal 0.692 -0.721 -0.047
outer loop
vertex 46.5 -41.1 67.5
vertex 38.9 -48.3 66.1
vertex 49.5 -37.1 50.4
endloop
endfacet
facet normal -0.838 -0.542 -0.063
outer loop
vertex -55.4 -28.3 67.3
vertex -44.1 -43.8 50.4
vertex -48.6 -38.9 68.1
endloop
endfacet
facet normal -0.831 -0.554 -0.048
outer loop
vertex -55.4 -28.3 67.3
vertex -55.9 -26.1 50.5
vertex -44.1 -43.8 50.4
endloop
endfacet
facet normal -0.93 -0.368 -0.02
outer loop
vertex -55.9 -26.1 50.5
vertex -55.4 -28.3 67.3
vertex -60 -16.7 67.8
endloop
endfacet
facet normal 0.876 -0.479 -0.047
outer loop
vertex 49.5 -37.1 50.4
vertex 57.2 -23.1 51.2
vertex 52.8 -32.8 68.2
endloop
endfacet
facet normal 0.998 -0.002 -0.063
outer loop
vertex 61.3 -7.2 50.4
vertex 61.4 7.1 51.6
vertex 62.5 -0.2 69.2
endloop
endfacet
facet normal 0.99 0.138 -0.005
outer loop
vertex 62.5 -0.2 69.2
vertex 61.4 7.1 51.6
vertex 60.3 15.6 68.1
endloop
endfacet
facet normal -0.958 0.288 0.001
outer loop
vertex -61.6 9.3 68.6
vertex -57 24.6 66.3
vertex -60.3 13.7 50.5
endloop
endfacet
facet normal 0.971 0.234 -0.056
outer loop
vertex 61.4 7.1 51.6
vertex 57.9 21.5 51
vertex 60.3 15.6 68.1
endloop
endfacet
facet normal 0.927 0.362 -0.1
outer loop
vertex 54.9 29.5 68.4
vertex 60.3 15.6 68.1
vertex 50.5 35.8 50.4
endloop
endfacet
facet normal -0.869 0.494 -0.031
outer loop
vertex -49.9 37.2 68.3
vertex -49 37.7 51
vertex -57 24.6 66.3
endloop
endfacet
facet normal -0.715 0.699 -0.017
outer loop
vertex -49.9 37.2 68.3
vertex -39.4 47.5 50.4
vertex -49 37.7 51
endloop
endfacet
facet normal -0.723 0.691 -0.027
outer loop
vertex -39.7 47.9 68.9
vertex -39.4 47.5 50.4
vertex -49.9 37.2 68.3
endloop
endfacet
facet normal 0.466 0.884 0.035
outer loop
vertex 38.2 49.1 67.2
vertex 28.8 54.7 50.9
vertex 19.2 59.1 67.3
endloop
endfacet
facet normal -0.003 1 -0.007
outer loop
vertex -4.8 61.6 65.9
vertex -4.7 61.5 51.1
vertex -8.6 61.6 67.8
endloop
endfacet
facet normal -0.188 -0.982 -0.013
outer loop
vertex -6.7 -61.8 70
vertex -17.5 -59.7 67.1
vertex -10.6 -60.8 50.4
endloop
endfacet
facet normal 0.551 -0.834 0.009
outer loop
vertex 26.9 -56.2 68.4
vertex 32.2 -52.9 50.4
vertex 38.9 -48.3 66.1
endloop
endfacet
facet normal 0.892 -0.452 -0.027
outer loop
vertex 57.2 -23.1 51.2
vertex 57.6 -23.2 66.1
vertex 52.8 -32.8 68.2
endloop
endfacet
facet normal -0.974 -0.186 -0.13
outer loop
vertex -55.9 -26.1 50.5
vertex -60 -16.7 67.8
vertex -61.7 -7.3 67.1
endloop
endfacet
facet normal 0.992 -0.128 -0.016
outer loop
vertex 61.6 -6.9 67.1
vertex 61.3 -7.2 50.4
vertex 62.5 -0.2 69.2
endloop
endfacet
facet normal 0.821 0.571 -0.001
outer loop
vertex 50.5 35.8 50.4
vertex 47.8 39.7 68.1
vertex 54.9 29.5 68.4
endloop
endfacet
facet normal -0.562 0.827 -0.027
outer loop
vertex -39.4 47.5 50.4
vertex -39.7 47.9 68.9
vertex -31.1 53.7 67.4
endloop
endfacet
facet normal -0.42 0.907 -0.006
outer loop
vertex -28.5 54.8 51.1
vertex -31.1 53.7 67.4
vertex -18.8 59.4 68.4
endloop
endfacet
facet normal -1 0.004 0.021
outer loop
vertex -61.7 -7.3 67.1
vertex -61.6 9.3 68.6
vertex -62 -0.3 51.2
endloop
endfacet
facet normal 0.458 0.872 -0.174
outer loop
vertex 38.2 49.1 67.2
vertex 19.2 59.1 67.3
vertex 27.8 55.7 72.9
endloop
endfacet
facet normal -0.037 0.964 -0.263
outer loop
vertex -4.8 61.6 65.9
vertex 0 62.6 68.9
vertex 6 61.6 64.4
endloop
endfacet
facet normal 0.31 -0.951 -0.006
outer loop
vertex 26.9 -56.2 68.4
vertex 24 -57.4 112.3
vertex 10.6 -61.5 67.2
endloop
endfacet
facet normal 0.689 -0.725 -0.01
outer loop
vertex 38.9 -48.3 66.1
vertex 46.5 -41.1 67.5
vertex 44.1 -44 114.2
endloop
endfacet
facet normal 0.986 -0.168 -0.007
outer loop
vertex 60.1 -15.7 67.3
vertex 61.6 -6.9 67.1
vertex 61.3 -10.9 119.3
endloop
endfacet
facet normal -0.958 0.287 -0.007
outer loop
vertex -61.7 9.8 101.1
vertex -57 24.6 66.3
vertex -61.6 9.3 68.6
endloop
endfacet
facet normal 0.188 0.982 -0.01
outer loop
vertex 19.2 59.1 67.3
vertex 6 61.6 64.4
vertex 9.6 61.5 123.1
endloop
endfacet
facet normal 0.201 -0.98 0.007
outer loop
vertex 7.4 -61.7 129.9
vertex 10.6 -61.5 67.2
vertex 14.7 -60.3 116.3
endloop
endfacet
facet normal 0.949 -0.316 -0.003
outer loop
vertex 60.1 -15.7 67.3
vertex 58.5 -21.1 121
vertex 57.6 -23.2 66.1
endloop
endfacet
facet normal -0.957 0.291 -0.006
outer loop
vertex -57.5 23.6 99.7
vertex -57 24.6 66.3
vertex -61.7 9.8 101.1
endloop
endfacet
facet normal -0.208 0.978 0.006
outer loop
vertex -4.8 61.6 65.9
vertex 0.7 62.3 141.9
vertex 0 62.6 68.9
endloop
endfacet
facet normal 0.99 0.138 -0.003
outer loop
vertex 62.5 -0.2 69.2
vertex 60.3 15.6 68.1
vertex 61.6 7.2 120.1
endloop
endfacet
facet normal 0.549 -0.836 -0.006
outer loop
vertex 38.9 -48.3 66.1
vertex 32.6 -52.8 114.8
vertex 26.9 -56.2 68.4
endloop
endfacet
facet normal -0.871 0.491 -0.001
outer loop
vertex -57 24.6 66.3
vertex -50.1 36.9 101.9
vertex -49.9 37.2 68.3
endloop
endfacet
facet normal -0.691 -0.722 -0.01
outer loop
vertex -48.6 -38.9 68.1
vertex -36.9 -50.1 68.2
vertex -45.4 -42.5 108.6
endloop
endfacet
facet normal -0.211 0.978 0
outer loop
vertex -18.8 59.4 68.4
vertex -16.4 59.9 165.2
vertex -8.6 61.6 67.8
endloop
endfacet
facet normal -0.37 -0.929 -0.003
outer loop
vertex -28.3 -55.4 67.4
vertex -17.5 -59.7 67.1
vertex -23.5 -57.6 165.2
endloop
endfacet
facet normal -0.984 -0.178 -0.001
outer loop
vertex -61.7 -7.6 102.9
vertex -61.7 -7.3 67.1
vertex -60 -16.7 67.8
endloop
endfacet
facet normal 0.821 0.571 -0.009
outer loop
vertex 50 37.2 112.2
vertex 54.9 29.5 68.4
vertex 47.8 39.7 68.1
endloop
endfacet
facet normal 0.991 -0.136 0.008
outer loop
vertex 61.6 -6.9 67.1
vertex 62.5 -0.2 69.2
vertex 61.6 -3.7 121.6
endloop
endfacet
facet normal 0.7 0.714 -0.003
outer loop
vertex 39.3 48.2 114.3
vertex 47.8 39.7 68.1
vertex 38.2 49.1 67.2
endloop
endfacet
facet normal -0.842 -0.539 0.014
outer loop
vertex -48.6 -38.9 68.1
vertex -57 -24.9 101.1
vertex -55.4 -28.3 67.3
endloop
endfacet
facet normal 0.895 -0.447 0.002
outer loop
vertex 58.5 -21.1 121
vertex 52.8 -32.8 68.2
vertex 57.6 -23.2 66.1
endloop
endfacet
facet normal 0.932 0.362 -0.002
outer loop
vertex 59.7 17.5 121.2
vertex 60.3 15.6 68.1
vertex 54.9 29.5 68.4
endloop
endfacet
facet normal 0.536 0.844 0
outer loop
vertex 38.2 49.1 67.2
vertex 27.8 55.7 72.9
vertex 28.9 55 112.4
endloop
endfacet
facet normal 0.796 -0.605 0.003
outer loop
vertex 46.5 -41.1 67.5
vertex 52.8 -32.8 68.2
vertex 44.1 -44 114.2
endloop
endfacet
facet normal -0.675 -0.738 -0.003
outer loop
vertex -36.9 -50.1 68.2
vertex -41.8 -45.9 133.3
vertex -45.4 -42.5 108.6
endloop
endfacet
facet normal -0.874 0.486 0.001
outer loop
vertex -57 24.6 66.3
vertex -57.5 23.6 99.7
vertex -50.1 36.9 101.9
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
vertex -61.7 9.8 101.1
vertex -61.6 9.3 68.6
endloop
endfacet
facet normal -0.525 -0.851 0
outer loop
vertex -32.3 -52.9 164.4
vertex -36.9 -50.1 68.2
vertex -28.3 -55.4 67.4
endloop
endfacet
facet normal -0.724 0.69 -0.005
outer loop
vertex -45.2 42.4 109.3
vertex -39.7 47.9 68.9
vertex -49.9 37.2 68.3
endloop
endfacet
facet normal 0.369 0.93 -0.002
outer loop
vertex 27.8 55.7 72.9
vertex 19.2 59.1 67.3
vertex 18.7 59.4 113.6
endloop
endfacet
facet normal -1 0 0
outer loop
vertex -61.7 -7.6 102.9
vertex -61.7 9.8 101.1
vertex -61.7 -7.3 67.1
endloop
endfacet
facet normal -0.42 0.908 -0.008
outer loop
vertex -18.8 59.4 68.4
vertex -31.1 53.7 67.4
vertex -22.9 57.8 100.7
endloop
endfacet
facet normal -0.964 -0.264 0.022
outer loop
vertex -60 -16.7 67.8
vertex -57 -24.9 101.1
vertex -61.7 -7.6 102.9
endloop
endfacet
facet normal -0.748 0.664 0.001
outer loop
vertex -49.9 37.2 68.3
vertex -50.1 36.9 101.9
vertex -45.2 42.4 109.3
endloop
endfacet
facet normal 0.999 -0.042 0.002
outer loop
vertex 61.6 -6.9 67.1
vertex 61.6 -3.7 121.6
vertex 61.3 -10.9 119.3
endloop
endfacet
facet normal 0.547 0.837 0.003
outer loop
vertex 28.9 55 112.4
vertex 39.3 48.2 114.3
vertex 38.2 49.1 67.2
endloop
endfacet
facet normal 0 1 0
outer loop
vertex -8.6 61.6 67.8
vertex -8 61.6 159.8
vertex -4.8 61.6 65.9
endloop
endfacet
facet normal 0.297 -0.955 -0.001
outer loop
vertex 10.6 -61.5 67.2
vertex 24 -57.4 112.3
vertex 14.7 -60.3 116.3
endloop
endfacet
facet normal -0.79 -0.613 0.008
outer loop
vertex -45.4 -42.5 108.6
vertex -51.2 -35.1 102.6
vertex -48.6 -38.9 68.1
endloop
endfacet
facet normal -0.559 0.829 0.001
outer loop
vertex -31.1 53.7 67.4
vertex -39.7 47.9 68.9
vertex -30.5 54 164.3
endloop
endfacet
facet normal 0.221 0.975 -0.004
outer loop
vertex 19.2 59.1 67.3
vertex 9.6 61.5 123.1
vertex 18.7 59.4 113.6
endloop
endfacet
facet normal 0.47 -0.883 0.007
outer loop
vertex 24 -57.4 112.3
vertex 26.9 -56.2 68.4
vertex 32.6 -52.8 114.8
endloop
endfacet
facet normal -0.882 0.305 0.361
outer loop
vertex -56.2 20.5 105.5
vertex -57.5 23.6 99.7
vertex -61.7 9.8 101.1
endloop
endfacet
facet normal -0.828 0.395 0.397
outer loop
vertex -57.5 23.6 99.7
vertex -56.2 20.5 105.5
vertex -50.1 36.9 101.9
endloop
endfacet
facet normal -0.826 -0.276 0.491
outer loop
vertex -57 -24.9 101.1
vertex -56.5 -18.2 105.7
vertex -61.7 -7.6 102.9
endloop
endfacet
facet normal 0.166 0.986 0.002
outer loop
vertex 0 62.6 68.9
vertex 0.7 62.3 141.9
vertex 6 61.6 64.4
endloop
endfacet
facet normal 0.608 -0.794 0.005
outer loop
vertex 38.9 -48.3 66.1
vertex 44.1 -44 114.2
vertex 32.6 -52.8 114.8
endloop
endfacet
facet normal 0.791 -0.612 0.001
outer loop
vertex 44.1 -44 114.2
vertex 52.8 -32.8 68.2
vertex 52.3 -33.4 115.1
endloop
endfacet
facet normal -0.745 -0.339 0.575
outer loop
vertex -51.2 -35.1 102.6
vertex -56.5 -18.2 105.7
vertex -57 -24.9 101.1
endloop
endfacet
facet normal -0.706 0.073 0.705
outer loop
vertex -56.2 20.5 105.5
vertex -61.7 9.8 101.1
vertex -61.7 -7.6 102.9
endloop
endfacet
facet normal 0.717 0.697 0.004
outer loop
vertex 39.3 48.2 114.3
vertex 50 37.2 112.2
vertex 47.8 39.7 68.1
endloop
endfacet
facet normal 0.983 0.181 0.005
outer loop
vertex 60.3 15.6 68.1
vertex 59.7 17.5 121.2
vertex 61.6 7.2 120.1
endloop
endfacet
facet normal -0.59 -0.321 0.741
outer loop
vertex -51.2 -35.1 102.6
vertex -49.3 -31.2 105.8
vertex -56.5 -18.2 105.7
endloop
endfacet
facet normal -0.461 0.008 0.887
outer loop
vertex -56.2 20.5 105.5
vertex -61.7 -7.6 102.9
vertex -56.5 -18.2 105.7
endloop
endfacet
facet normal -0.728 0.394 0.561
outer loop
vertex -56.2 20.5 105.5
vertex -48.8 33.6 105.9
vertex -50.1 36.9 101.9
endloop
endfacet
facet normal -0.783 -0.119 0.61
outer loop
vertex -49.3 -31.2 105.8
vertex -51.2 -35.1 102.6
vertex -45.4 -42.5 108.6
endloop
endfacet
facet normal -0.064 0.006 0.998
outer loop
vertex -56.5 -18.2 105.7
vertex -48.8 33.6 105.9
vertex -56.2 20.5 105.5
endloop
endfacet
facet normal -0.016 -0.001 1
outer loop
vertex -49.3 -31.2 105.8
vertex -48.8 33.6 105.9
vertex -56.5 -18.2 105.7
endloop
endfacet
facet normal 0.851 0.526 0.003
outer loop
vertex 54.9 29.5 68.4
vertex 50 37.2 112.2
vertex 55.8 27.8 115.7
endloop
endfacet
facet normal 0.892 -0.452 0.004
outer loop
vertex 52.3 -33.4 115.1
vertex 52.8 -32.8 68.2
vertex 58.5 -21.1 121
endloop
endfacet
facet normal 0.964 -0.264 0.002
outer loop
vertex 60.1 -15.7 67.3
vertex 61.3 -10.9 119.3
vertex 58.5 -21.1 121
endloop
endfacet
facet normal -0.577 0.003 0.817
outer loop
vertex -48.8 33.6 105.9
vertex -49.3 -31.2 105.8
vertex -45.4 -42.5 108.6
endloop
endfacet
facet normal 0.99 0.139 -0.003
outer loop
vertex 61.6 7.2 120.1
vertex 62.6 0 117.2
vertex 62.5 -0.2 69.2
endloop
endfacet
facet normal 0.082 0.997 -0.003
outer loop
vertex 6 61.6 64.4
vertex 0.7 62.3 141.9
vertex 9.6 61.5 123.1
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex -0.3 -61.8 63.7
vertex -6.8 -61.8 155.2
vertex -6.7 -61.8 70
endloop
endfacet
facet normal 0.008 -1 0.001
outer loop
vertex -0.3 -61.8 63.7
vertex 7.4 -61.7 129.9
vertex -6.8 -61.8 155.2
endloop
endfacet
facet normal 0.028 -1 -0.002
outer loop
vertex -0.3 -61.8 63.7
vertex 10.6 -61.5 67.2
vertex 7.4 -61.7 129.9
endloop
endfacet
facet normal -0.297 -0.955 0.002
outer loop
vertex -17.5 -59.7 67.1
vertex -12.9 -60.9 163.8
vertex -23.5 -57.6 165.2
endloop
endfacet
facet normal -0.681 -0.004 0.732
outer loop
vertex -45.2 42.4 109.3
vertex -48.8 33.6 105.9
vertex -45.4 -42.5 108.6
endloop
endfacet
facet normal 0.936 0.352 -0.005
outer loop
vertex 59.7 17.5 121.2
vertex 54.9 29.5 68.4
vertex 55.8 27.8 115.7
endloop
endfacet
facet normal -0.878 0.189 0.441
outer loop
vertex -48.8 33.6 105.9
vertex -45.2 42.4 109.3
vertex -50.1 36.9 101.9
endloop
endfacet
facet normal 0.965 -0.262 -0.001
outer loop
vertex 61.6 -3.7 121.6
vertex 62.5 -0.2 69.2
vertex 62.6 0 117.2
endloop
endfacet
facet normal -0.339 0.941 0.004
outer loop
vertex -18.8 59.4 68.4
vertex -22.9 57.8 100.7
vertex -16.4 59.9 165.2
endloop
endfacet
facet normal -0.697 0.717 0.003
outer loop
vertex -41.5 45.9 135.5
vertex -39.7 47.9 68.9
vertex -45.2 42.4 109.3
endloop
endfacet
facet normal 0.397 0.918 0.005
outer loop
vertex 27.8 55.7 72.9
vertex 18.7 59.4 113.6
vertex 28.9 55 112.4
endloop
endfacet
facet normal -0.652 -0.758 0
outer loop
vertex -36.9 -50.1 68.2
vertex -38.2 -49 156.2
vertex -41.8 -45.9 133.3
endloop
endfacet
facet normal -0.982 0.102 0.157
outer loop
vertex -45.4 -42.5 108.6
vertex -41.8 -45.9 133.3
vertex -43.5 -43 120.8
endloop
endfacet
facet normal -0.988 0.001 0.154
outer loop
vertex -43.5 -43 120.8
vertex -45.2 42.4 109.3
vertex -45.4 -42.5 108.6
endloop
endfacet
facet normal -0.298 0.955 -0.001
outer loop
vertex -16.4 59.9 165.2
vertex -22.9 57.8 100.7
vertex -22.8 57.9 163
endloop
endfacet
facet normal 0.385 0.742 0.549
outer loop
vertex 39.3 48.2 114.3
vertex 28.9 55 112.4
vertex 18.7 59.4 113.6
endloop
endfacet
facet normal 0.391 -0.879 0.272
outer loop
vertex 24 -57.4 112.3
vertex 32.6 -52.8 114.8
vertex 14.7 -60.3 116.3
endloop
endfacet
facet normal 0.661 0.544 0.517
outer loop
vertex 48 34.4 117.7
vertex 50 37.2 112.2
vertex 39.3 48.2 114.3
endloop
endfacet
facet normal 0.384 0.741 0.55
outer loop
vertex 18.7 59.4 113.6
vertex 19.2 56.1 117.7
vertex 39.3 48.2 114.3
endloop
endfacet
facet normal 0.616 0.649 0.447
outer loop
vertex 19.2 56.1 117.7
vertex 18.7 59.4 113.6
vertex 9.6 61.5 123.1
endloop
endfacet
facet normal -0.99 -0.001 0.141
outer loop
vertex -43.5 -43 120.8
vertex -43.1 42.9 124
vertex -45.2 42.4 109.3
endloop
endfacet
facet normal 0.77 0.577 0.274
outer loop
vertex 53.6 28.6 120.2
vertex 55.8 27.8 115.7
vertex 50 37.2 112.2
endloop
endfacet
facet normal 0.484 0.696 0.53
outer loop
vertex 50 37.2 112.2
vertex 48 34.4 117.7
vertex 53.6 28.6 120.2
endloop
endfacet
facet normal 0.481 0.484 0.731
outer loop
vertex 48 34.4 117.7
vertex 39.3 48.2 114.3
vertex 36.3 46.5 117.4
endloop
endfacet
facet normal 0.362 0.624 0.693
outer loop
vertex 36.3 46.5 117.4
vertex 39.3 48.2 114.3
vertex 19.2 56.1 117.7
endloop
endfacet
facet normal 0.259 -0.447 0.856
outer loop
vertex 32.6 -52.8 114.8
vertex 19.4 -54.7 117.8
vertex 14.7 -60.3 116.3
endloop
endfacet
facet normal 0.356 -0.408 0.841
outer loop
vertex 32.6 -52.8 114.8
vertex 44.1 -44 114.2
vertex 46.7 -34.1 117.9
endloop
endfacet
facet normal 0.448 -0.414 0.792
outer loop
vertex 44.1 -44 114.2
vertex 52.3 -33.4 115.1
vertex 46.7 -34.1 117.9
endloop
endfacet
facet normal 0.748 -0.553 0.367
outer loop
vertex 52.3 -33.4 115.1
vertex 58.5 -21.1 121
vertex 52.9 -29.4 119.9
endloop
endfacet
facet normal 0.255 -0.342 0.904
outer loop
vertex 32.6 -52.8 114.8
vertex 46.7 -34.1 117.9
vertex 19.4 -54.7 117.8
endloop
endfacet
facet normal -0.004 0 1
outer loop
vertex 46.7 -34.1 117.9
vertex 19.8 -34.4 117.8
vertex 19.4 -54.7 117.8
endloop
endfacet
facet normal 0.375 -0.735 0.565
outer loop
vertex 52.9 -29.4 119.9
vertex 46.7 -34.1 117.9
vertex 52.3 -33.4 115.1
endloop
endfacet
facet normal 0.819 0.479 0.315
outer loop
vertex 59.7 17.5 121.2
vertex 55.8 27.8 115.7
vertex 53.6 28.6 120.2
endloop
endfacet
facet normal 0.001 0.026 1
outer loop
vertex 48 34.4 117.7
vertex 36.3 46.5 117.4
vertex 20.1 35.3 117.7
endloop
endfacet
facet normal 0.018 0.001 1
outer loop
vertex 36.3 46.5 117.4
vertex 19.2 56.1 117.7
vertex 20.1 35.3 117.7
endloop
endfacet
facet normal 0.593 -0.632 0.499
outer loop
vertex 19.4 -54.7 117.8
vertex 14.9 -56.4 121
vertex 14.7 -60.3 116.3
endloop
endfacet
facet normal 0.578 0.007 0.816
outer loop
vertex 15 -31.4 120.7
vertex 14.9 -56.4 121
vertex 19.4 -54.7 117.8
endloop
endfacet
facet normal 0.512 -0.01 0.859
outer loop
vertex 19.4 -54.7 117.8
vertex 19.8 -34.4 117.8
vertex 15 -31.4 120.7
endloop
endfacet
facet normal 0.019 0.582 0.813
outer loop
vertex 48 34.4 117.7
vertex 20.1 35.3 117.7
vertex 14.9 31 120.9
endloop
endfacet
facet normal 0.511 0.022 0.86
outer loop
vertex 14.9 31 120.9
vertex 20.1 35.3 117.7
vertex 19.2 56.1 117.7
endloop
endfacet
facet normal 0.005 -0.691 0.723
outer loop
vertex 46.7 -34.1 117.9
vertex 15 -31.4 120.7
vertex 19.8 -34.4 117.8
endloop
endfacet
facet normal 0.636 -0.011 0.771
outer loop
vertex 14.9 31 120.9
vertex 19.2 56.1 117.7
vertex 14.6 56.6 121.5
endloop
endfacet
facet normal 0.61 0.398 0.685
outer loop
vertex 9.6 61.5 123.1
vertex 14.6 56.6 121.5
vertex 19.2 56.1 117.7
endloop
endfacet
facet normal 0.888 -0.173 0.425
outer loop
vertex 61.3 -10.9 119.3
vertex 61.6 -3.7 121.6
vertex 58.5 -21.1 121
endloop
endfacet
facet normal 0.968 0.034 0.249
outer loop
vertex 62.6 0 117.2
vertex 61.6 7.2 120.1
vertex 61.6 -3.7 121.6
endloop
endfacet
facet normal 0.171 0.525 0.834
outer loop
vertex 53.6 28.6 120.2
vertex 48 34.4 117.7
vertex 36 18.6 130.1
endloop
endfacet
facet normal -0.99 -0.016 0.142
outer loop
vertex -45.2 42.4 109.3
vertex -43.1 42.9 124
vertex -41.5 45.9 135.5
endloop
endfacet
facet normal -0.661 0.75 0.005
outer loop
vertex -39.7 47.9 68.9
vertex -41.5 45.9 135.5
vertex -37.6 49.2 158
endloop
endfacet
facet normal 0.147 -0.545 0.825
outer loop
vertex 37 -19 129.6
vertex 46.7 -34.1 117.9
vertex 52.9 -29.4 119.9
endloop
endfacet
facet normal -0.19 -0.982 -0.003
outer loop
vertex -17.5 -59.7 67.1
vertex -6.7 -61.8 70
vertex -12.9 -60.9 163.8
endloop
endfacet
facet normal 0.322 -0.334 0.886
outer loop
vertex 37 -19 129.6
vertex 52.9 -29.4 119.9
vertex 58.5 -21.1 121
endloop
endfacet
facet normal 0.795 0.083 0.6
outer loop
vertex 61.6 -3.7 121.6
vertex 61.6 7.2 120.1
vertex 59.7 17.5 121.2
endloop
endfacet
facet normal 0.014 0.611 0.792
outer loop
vertex 36 18.6 130.1
vertex 48 34.4 117.7
vertex 14.9 31 120.9
endloop
endfacet
facet normal -0.471 -0.882 0.003
outer loop
vertex -32.3 -52.9 164.4
vertex -28.3 -55.4 67.4
vertex -23.5 -57.6 165.2
endloop
endfacet
facet normal -0.554 -0.833 0.002
outer loop
vertex -36.9 -50.1 68.2
vertex -32.3 -52.9 164.4
vertex -38.2 -49 156.2
endloop
endfacet
facet normal 0.912 0.001 0.411
outer loop
vertex 14.9 -56.4 121
vertex 15 -31.4 120.7
vertex 11.7 -22.6 128
endloop
endfacet
facet normal 0.333 -0.281 0.9
outer loop
vertex 37 -19 129.6
vertex 58.5 -21.1 121
vertex 44.8 -7.2 130.4
endloop
endfacet
facet normal 0.034 0.633 0.774
outer loop
vertex 36 18.6 130.1
vertex 14.9 31 120.9
vertex 10.9 20.7 129.5
endloop
endfacet
facet normal 0 1 0
outer loop
vertex -4.8 61.6 65.9
vertex -8 61.6 159.8
vertex -1.8 61.6 148.8
endloop
endfacet
facet normal -0.146 -0.989 0
outer loop
vertex -6.7 -61.8 70
vertex -6.8 -61.8 155.2
vertex -12.9 -60.9 163.8
endloop
endfacet
facet normal 0.788 -0.49 0.373
outer loop
vertex 14.9 -56.4 121
vertex 7.4 -61.7 129.9
vertex 14.7 -60.3 116.3
endloop
endfacet
facet normal 0.014 -0.635 0.772
outer loop
vertex 15 -31.4 120.7
vertex 46.7 -34.1 117.9
vertex 11.7 -22.6 128
endloop
endfacet
facet normal 0.48 -0.115 0.87
outer loop
vertex 58.5 -21.1 121
vertex 61.6 -3.7 121.6
vertex 44.8 -7.2 130.4
endloop
endfacet
facet normal 0.343 0.361 0.867
outer loop
vertex 42.4 10.6 130.9
vertex 59.7 17.5 121.2
vertex 36 18.6 130.1
endloop
endfacet
facet normal 0.349 0.273 0.896
outer loop
vertex 53.6 28.6 120.2
vertex 36 18.6 130.1
vertex 59.7 17.5 121.2
endloop
endfacet
facet normal 0.906 0.001 0.422
outer loop
vertex 10.9 20.7 129.5
vertex 14.9 31 120.9
vertex 14.6 56.6 121.5
endloop
endfacet
facet normal -0.247 0.969 0.009
outer loop
vertex -1.8 61.6 148.8
vertex 0.7 62.3 141.9
vertex -4.8 61.6 65.9
endloop
endfacet
facet normal 0.47 0.059 0.881
outer loop
vertex 61.6 -3.7 121.6
vertex 59.7 17.5 121.2
vertex 42.4 10.6 130.9
endloop
endfacet
facet normal -0.561 0.828 0.001
outer loop
vertex -37.6 49.2 158
vertex -30.5 54 164.3
vertex -39.7 47.9 68.9
endloop
endfacet
facet normal 0.714 0.627 0.311
outer loop
vertex 0.7 62.3 141.9
vertex 14.6 56.6 121.5
vertex 9.6 61.5 123.1
endloop
endfacet
facet normal -0.198 0.98 0.001
outer loop
vertex -8.6 61.6 67.8
vertex -16.4 59.9 165.2
vertex -8 61.6 159.8
endloop
endfacet
facet normal 0.034 -0.598 0.801
outer loop
vertex 46.7 -34.1 117.9
vertex 37 -19 129.6
vertex 11.7 -22.6 128
endloop
endfacet
facet normal 0.458 0.037 0.888
outer loop
vertex 44.8 -7.2 130.4
vertex 61.6 -3.7 121.6
vertex 42.4 10.6 130.9
endloop
endfacet
facet normal 0.905 0.001 0.425
outer loop
vertex 10.9 20.7 129.5
vertex 14.6 56.6 121.5
vertex 6.1 57.1 139.6
endloop
endfacet
facet normal -0.991 0 0.135
outer loop
vertex -41.8 -45.9 133.3
vertex -43.1 42.9 124
vertex -43.5 -43 120.8
endloop
endfacet
facet normal 0.354 -0.294 0.887
outer loop
vertex 44.8 -7.2 130.4
vertex 34.3 -11.4 133.2
vertex 37 -19 129.6
endloop
endfacet
facet normal 0.724 0.609 0.323
outer loop
vertex 0.7 62.3 141.9
vertex 6.1 57.1 139.6
vertex 14.6 56.6 121.5
endloop
endfacet
facet normal 0.903 -0.003 0.429
outer loop
vertex 5.6 -56 140.6
vertex 14.9 -56.4 121
vertex 11.7 -22.6 128
endloop
endfacet
facet normal 0.006 -0.44 0.898
outer loop
vertex 37 -19 129.6
vertex 9.5 -11.8 133.3
vertex 11.7 -22.6 128
endloop
endfacet
facet normal 0.011 -0.425 0.905
outer loop
vertex 34.3 -11.4 133.2
vertex 9.5 -11.8 133.3
vertex 37 -19 129.6
endloop
endfacet
facet normal 0.349 0.021 0.937
outer loop
vertex 42.4 10.6 130.9
vertex 34.4 0.6 134.1
vertex 44.8 -7.2 130.4
endloop
endfacet
facet normal 0.01 0.383 0.924
outer loop
vertex 32.4 10.5 133.5
vertex 36 18.6 130.1
vertex 10.9 20.7 129.5
endloop
endfacet
facet normal -0.975 -0.1 -0.201
outer loop
vertex 11.7 -22.6 128
vertex 9.5 -11.8 133.3
vertex 8 -0.4 134.9
endloop
endfacet
facet normal 0.893 -0.007 0.451
outer loop
vertex 8 -0.4 134.9
vertex 10.9 20.7 129.5
vertex 6.1 57.1 139.6
endloop
endfacet
facet normal 0.892 0.008 0.453
outer loop
vertex 5.6 -56 140.6
vertex 11.7 -22.6 128
vertex 8 -0.4 134.9
endloop
endfacet
facet normal 0.285 -0.074 0.956
outer loop
vertex 44.8 -7.2 130.4
vertex 34.4 0.6 134.1
vertex 34.3 -11.4 133.2
endloop
endfacet
facet normal 0.003 0.371 0.929
outer loop
vertex 32.4 10.5 133.5
vertex 10.9 20.7 129.5
vertex 9.9 11.7 133.1
endloop
endfacet
facet normal -0.99 0 0.138
outer loop
vertex -41.8 -45.9 133.3
vertex -41.5 45.9 135.5
vertex -43.1 42.9 124
endloop
endfacet
facet normal 0.249 0.109 0.962
outer loop
vertex 42.4 10.6 130.9
vertex 32.4 10.5 133.5
vertex 34.4 0.6 134.1
endloop
endfacet
facet normal 0.239 0.284 0.929
outer loop
vertex 42.4 10.6 130.9
vertex 36 18.6 130.1
vertex 32.4 10.5 133.5
endloop
endfacet
facet normal 0.005 -0.075 0.997
outer loop
vertex 34.3 -11.4 133.2
vertex 34.4 0.6 134.1
vertex 9.5 -11.8 133.3
endloop
endfacet
facet normal -0.015 0.058 0.998
outer loop
vertex 32.4 10.5 133.5
vertex 9.9 11.7 133.1
vertex 34.4 0.6 134.1
endloop
endfacet
facet normal 0.035 -0.134 0.99
outer loop
vertex 8 -0.4 134.9
vertex 9.5 -11.8 133.3
vertex 34.4 0.6 134.1
endloop
endfacet
facet normal 0.025 0.143 0.989
outer loop
vertex 34.4 0.6 134.1
vertex 9.9 11.7 133.1
vertex 8 -0.4 134.9
endloop
endfacet
facet normal -0.968 0.178 0.177
outer loop
vertex 8 -0.4 134.9
vertex 9.9 11.7 133.1
vertex 10.9 20.7 129.5
endloop
endfacet
facet normal 0.792 -0.473 0.385
outer loop
vertex 14.9 -56.4 121
vertex 5.6 -56 140.6
vertex 7.4 -61.7 129.9
endloop
endfacet
facet normal 0.724 0.609 0.324
outer loop
vertex 0.7 62.3 141.9
vertex -1.8 61.6 148.8
vertex 6.1 57.1 139.6
endloop
endfacet
facet normal -0.988 0.011 0.157
outer loop
vertex -38.2 -49 156.2
vertex -40 -45.4 144.6
vertex -41.8 -45.9 133.3
endloop
endfacet
facet normal -0.988 0 0.157
outer loop
vertex -40 -45.4 144.6
vertex -39.6 46.1 147.4
vertex -41.8 -45.9 133.3
endloop
endfacet
facet normal -0.987 -0.001 0.158
outer loop
vertex -41.8 -45.9 133.3
vertex -39.6 46.1 147.4
vertex -41.5 45.9 135.5
endloop
endfacet
facet normal 0.836 -0.414 0.361
outer loop
vertex 7.4 -61.7 129.9
vertex 5.6 -56 140.6
vertex -2.4 -57.5 157.4
endloop
endfacet
facet normal 0.924 -0.001 0.382
outer loop
vertex 5.6 -56 140.6
vertex 8 -0.4 134.9
vertex 6.1 57.1 139.6
endloop
endfacet
facet normal 0.903 0 0.43
outer loop
vertex -2.4 -57.5 157.4
vertex 5.6 -56 140.6
vertex 6.1 57.1 139.6
endloop
endfacet
facet normal 0.738 0.576 0.352
outer loop
vertex -1.8 61.6 148.8
vertex -1.1 57.4 154.2
vertex 6.1 57.1 139.6
endloop
endfacet
facet normal 0.897 0.002 0.442
outer loop
vertex -2.4 -57.5 157.4
vertex 6.1 57.1 139.6
vertex -1.1 57.4 154.2
endloop
endfacet
facet normal 0.688 0.613 0.388
outer loop
vertex -1.1 57.4 154.2
vertex -1.8 61.6 148.8
vertex -8 61.6 159.8
endloop
endfacet
facet normal -0.988 0 0.153
outer loop
vertex -40 -45.4 144.6
vertex -38.2 -49 156.2
vertex -39.6 46.1 147.4
endloop
endfacet
facet normal -0.982 0.103 0.155
outer loop
vertex -37.6 49.2 158
vertex -41.5 45.9 135.5
vertex -39.6 46.1 147.4
endloop
endfacet
facet normal -0.447 0.894 0
outer loop
vertex -30.5 54 164.3
vertex -22.9 57.8 100.7
vertex -31.1 53.7 67.4
endloop
endfacet
facet normal -0.983 0.003 0.185
outer loop
vertex -38.2 -49 156.2
vertex -37.6 49.2 158
vertex -39.6 46.1 147.4
endloop
endfacet
facet normal 0.575 -0.753 0.32
outer loop
vertex 7.4 -61.7 129.9
vertex -2.4 -57.5 157.4
vertex -6.8 -61.8 155.2
endloop
endfacet
facet normal -0.452 0.892 -0.001
outer loop
vertex -22.9 57.8 100.7
vertex -30.5 54 164.3
vertex -22.8 57.9 163
endloop
endfacet
facet normal 0.926 0 0.377
outer loop
vertex -2.4 -57.5 157.4
vertex -1.1 57.4 154.2
vertex -3.3 56.2 159.6
endloop
endfacet
facet normal 0.507 -0.743 0.437
outer loop
vertex -6.8 -61.8 155.2
vertex -2.4 -57.5 157.4
vertex -12.9 -60.9 163.8
endloop
endfacet
facet normal -0.827 -0.38 0.414
outer loop
vertex -35.8 -49.1 160.9
vertex -38.2 -49 156.2
vertex -32.3 -52.9 164.4
endloop
endfacet
facet normal -0.891 -0.003 0.455
outer loop
vertex -37.6 49.2 158
vertex -38.2 -49 156.2
vertex -35.8 -49.1 160.9
endloop
endfacet
facet normal 0.694 0.589 0.414
outer loop
vertex -1.1 57.4 154.2
vertex -8 61.6 159.8
vertex -3.3 56.2 159.6
endloop
endfacet
facet normal 0.456 -0.836 0.304
outer loop
vertex -12.9 -60.9 163.8
vertex -2.4 -57.5 157.4
vertex -6.6 -57.5 163.7
endloop
endfacet
facet normal 0.832 -0.004 0.555
outer loop
vertex -3.3 56.2 159.6
vertex -6.6 -57.5 163.7
vertex -2.4 -57.5 157.4
endloop
endfacet
facet normal -0.743 0.349 0.571
outer loop
vertex -37.6 49.2 158
vertex -30.2 51.2 166.4
vertex -30.5 54 164.3
endloop
endfacet
facet normal -0.707 0.001 0.707
outer loop
vertex -32.3 -52.9 164.4
vertex -30.2 51.2 166.4
vertex -35.8 -49.1 160.9
endloop
endfacet
facet normal -0.751 0.006 0.66
outer loop
vertex -35.8 -49.1 160.9
vertex -30.2 51.2 166.4
vertex -37.6 49.2 158
endloop
endfacet
facet normal 0.593 0.492 0.637
outer loop
vertex -10.6 55.8 166.7
vertex -3.3 56.2 159.6
vertex -8 61.6 159.8
endloop
endfacet
facet normal 0.697 0.006 0.717
outer loop
vertex -6.6 -57.5 163.7
vertex -3.3 56.2 159.6
vertex -10.6 55.8 166.7
endloop
endfacet
facet normal -0.382 0.864 0.327
outer loop
vertex -22.8 57.9 163
vertex -30.5 54 164.3
vertex -16.4 59.9 165.2
endloop
endfacet
facet normal 0.3 0.672 0.678
outer loop
vertex -8 61.6 159.8
vertex -16.4 59.9 165.2
vertex -10.6 55.8 166.7
endloop
endfacet
facet normal 0.307 -0.546 0.78
outer loop
vertex -11.4 -55.2 167.2
vertex -12.9 -60.9 163.8
vertex -6.6 -57.5 163.7
endloop
endfacet
facet normal 0.589 -0.001 0.808
outer loop
vertex -10.6 55.8 166.7
vertex -11.4 -55.2 167.2
vertex -6.6 -57.5 163.7
endloop
endfacet
facet normal -0.512 -0.006 0.859
outer loop
vertex -25.6 -51.8 168.4
vertex -30.2 51.2 166.4
vertex -32.3 -52.9 164.4
endloop
endfacet
facet normal -0.124 -0.697 0.706
outer loop
vertex -17.6 -54.8 169
vertex -23.5 -57.6 165.2
vertex -12.9 -60.9 163.8
endloop
endfacet
facet normal 0.202 -0.54 0.817
outer loop
vertex -11.4 -55.2 167.2
vertex -17.6 -54.8 169
vertex -12.9 -60.9 163.8
endloop
endfacet
facet normal -0.361 -0.547 0.755
outer loop
vertex -25.6 -51.8 168.4
vertex -32.3 -52.9 164.4
vertex -23.5 -57.6 165.2
endloop
endfacet
facet normal 0.349 0.002 0.937
outer loop
vertex -10.6 55.8 166.7
vertex -16.5 54.5 168.9
vertex -11.4 -55.2 167.2
endloop
endfacet
facet normal -0.322 0.668 0.671
outer loop
vertex -23 52.9 169
vertex -16.4 59.9 165.2
vertex -30.5 54 164.3
endloop
endfacet
facet normal 0.181 0.554 0.813
outer loop
vertex -10.6 55.8 166.7
vertex -16.4 59.9 165.2
vertex -16.5 54.5 168.9
endloop
endfacet
facet normal -0.262 -0.537 0.802
outer loop
vertex -25.6 -51.8 168.4
vertex -23.5 -57.6 165.2
vertex -17.6 -54.8 169
endloop
endfacet
facet normal 0.279 -0.002 0.96
outer loop
vertex -17.6 -54.8 169
vertex -11.4 -55.2 167.2
vertex -16.5 54.5 168.9
endloop
endfacet
facet normal -0.34 0.003 0.94
outer loop
vertex -23 52.9 169
vertex -30.2 51.2 166.4
vertex -25.6 -51.8 168.4
endloop
endfacet
facet normal -0.396 0.523 0.754
outer loop
vertex -23 52.9 169
vertex -30.5 54 164.3
vertex -30.2 51.2 166.4
endloop
endfacet
facet normal -0.126 0.562 0.817
outer loop
vertex -23 52.9 169
vertex -16.5 54.5 168.9
vertex -16.4 59.9 165.2
endloop
endfacet
facet normal -0.076 -0.004 0.997
outer loop
vertex -17.6 -54.8 169
vertex -23 52.9 169
vertex -25.6 -51.8 168.4
endloop
endfacet
facet normal 0.015 0.001 1
outer loop
vertex -16.5 54.5 168.9
vertex -23 52.9 169
vertex -17.6 -54.8 169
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
vertex 76 51.8 127
vertex 79.4 -44.8 125.6
vertex 76.2 -51.4 127
endloop
endfacet
facet normal -0.239 0.006 -0.971
outer loop
vertex 79.4 -44.8 125.6
vertex 76 51.8 127
vertex 79.9 44.8 126
endloop
endfacet
facet normal 0.548 0.41 -0.729
outer loop
vertex 76 51.8 127
vertex 87.6 45.7 132.3
vertex 79.9 44.8 126
endloop
endfacet
facet normal 0.563 -0.424 -0.71
outer loop
vertex 76.2 -51.4 127
vertex 79.4 -44.8 125.6
vertex 92.2 -44.7 135.7
endloop
endfacet
facet normal -0.804 -0.002 -0.595
outer loop
vertex 76 51.8 127
vertex 76.2 -51.4 127
vertex 73.1 -55.5 131.2
endloop
endfacet
facet normal 0.633 0 -0.774
outer loop
vertex 79.4 -44.8 125.6
vertex 79.9 44.8 126
vertex 87.6 45.7 132.3
endloop
endfacet
facet normal -0.821 0 -0.571
outer loop
vertex 76 51.8 127
vertex 73.1 -55.5 131.2
vertex 72.8 55.8 131.6
endloop
endfacet
facet normal 0.619 0.002 -0.785
outer loop
vertex 79.4 -44.8 125.6
vertex 87.6 45.7 132.3
vertex 92.2 -44.7 135.7
endloop
endfacet
facet normal 0.604 0.001 -0.797
outer loop
vertex 94.6 43.3 137.6
vertex 92.2 -44.7 135.7
vertex 87.6 45.7 132.3
endloop
endfacet
facet normal -0.708 0.001 -0.707
outer loop
vertex 71.2 -58.8 133.1
vertex 71.1 59 133.3
vertex 73.1 -55.5 131.2
endloop
endfacet
facet normal -0.707 0.001 -0.708
outer loop
vertex 73.1 -55.5 131.2
vertex 71.1 59 133.3
vertex 72.8 55.8 131.6
endloop
endfacet
facet normal 0.518 0.526 -0.675
outer loop
vertex 96.5 52.2 144.2
vertex 99.4 46.4 141.9
vertex 87.6 45.7 132.3
endloop
endfacet
facet normal 0.56 0.475 -0.679
outer loop
vertex 96.5 52.2 144.2
vertex 87.6 45.7 132.3
vertex 76 51.8 127
endloop
endfacet
facet normal 0.379 -0.786 -0.488
outer loop
vertex 76.2 -51.4 127
vertex 96.2 -52.7 144.6
vertex 73.1 -55.5 131.2
endloop
endfacet
facet normal -0.507 -0.845 -0.171
outer loop
vertex 71.2 -58.8 133.1
vertex 68.8 -58.7 139.7
vertex 66.4 -57.2 139.4
endloop
endfacet
facet normal -0.795 0 -0.606
outer loop
vertex 71.2 -58.8 133.1
vertex 66.4 -57.2 139.4
vertex 71.1 59 133.3
endloop
endfacet
facet normal -0.785 -0.001 -0.619
outer loop
vertex 66.4 -57.2 139.4
vertex 63.3 57.7 143.2
vertex 71.1 59 133.3
endloop
endfacet
facet normal 0.471 -0.628 -0.619
outer loop
vertex 73.1 -55.5 131.2
vertex 94.6 -58.6 150.7
vertex 71.2 -58.8 133.1
endloop
endfacet
facet normal 0.565 -0.471 -0.677
outer loop
vertex 76.2 -51.4 127
vertex 92.2 -44.7 135.7
vertex 96.2 -52.7 144.6
endloop
endfacet
facet normal 0.548 -0.485 -0.682
outer loop
vertex 99.6 -45.2 142
vertex 96.2 -52.7 144.6
vertex 92.2 -44.7 135.7
endloop
endfacet
facet normal 0.623 0.109 -0.774
outer loop
vertex 94.6 43.3 137.6
vertex 87.6 45.7 132.3
vertex 99.4 46.4 141.9
endloop
endfacet
facet normal -0.177 0.984 -0.01
outer loop
vertex 71.1 59 133.3
vertex 63.3 57.7 143.2
vertex 69.6 58.8 140
endloop
endfacet
facet normal 0.648 0.001 -0.761
outer loop
vertex 99.4 46.4 141.9
vertex 99.6 -45.2 142
vertex 92.2 -44.7 135.7
endloop
endfacet
facet normal 0.668 -0.002 -0.744
outer loop
vertex 92.2 -44.7 135.7
vertex 94.6 43.3 137.6
vertex 99.4 46.4 141.9
endloop
endfacet
facet normal 0.503 0.598 -0.624
outer loop
vertex 93.4 58.8 151.1
vertex 72.8 55.8 131.6
vertex 71.1 59 133.3
endloop
endfacet
facet normal 0.263 0 -0.965
outer loop
vertex 105.1 -46 143.5
vertex 99.6 -45.2 142
vertex 105 46.3 143.5
endloop
endfacet
facet normal 0.275 0 -0.962
outer loop
vertex 105 46.3 143.5
vertex 99.6 -45.2 142
vertex 99.4 46.4 141.9
endloop
endfacet
facet normal 0.422 0.742 -0.52
outer loop
vertex 76 51.8 127
vertex 93.4 58.8 151.1
vertex 96.5 52.2 144.2
endloop
endfacet
facet normal 0.332 0.814 -0.476
outer loop
vertex 93.4 58.8 151.1
vertex 76 51.8 127
vertex 72.8 55.8 131.6
endloop
endfacet
facet normal 0.418 -0.705 -0.573
outer loop
vertex 94.6 -58.6 150.7
vertex 73.1 -55.5 131.2
vertex 96.2 -52.7 144.6
endloop
endfacet
facet normal 0.285 -0.512 -0.811
outer loop
vertex 96.2 -52.7 144.6
vertex 105.1 -46 143.5
vertex 101.1 -55.2 147.9
endloop
endfacet
facet normal 0.187 -0.397 -0.899
outer loop
vertex 105.1 -46 143.5
vertex 96.2 -52.7 144.6
vertex 99.6 -45.2 142
endloop
endfacet
facet normal -0.776 0 -0.63
outer loop
vertex 66.4 -57.2 139.4
vertex 60.8 -57.3 146.3
vertex 63.3 57.7 143.2
endloop
endfacet
facet normal 0.361 0.494 -0.791
outer loop
vertex 100.6 55.6 148.2
vertex 99.4 46.4 141.9
vertex 96.5 52.2 144.2
endloop
endfacet
facet normal 0.242 0.526 -0.815
outer loop
vertex 105 46.3 143.5
vertex 99.4 46.4 141.9
vertex 100.6 55.6 148.2
endloop
endfacet
facet normal -0.455 -0.805 -0.381
outer loop
vertex 60.8 -57.3 146.3
vertex 66.4 -57.2 139.4
vertex 68.8 -58.7 139.7
endloop
endfacet
facet normal -0.549 -0.647 -0.529
outer loop
vertex 60.8 -57.3 146.3
vertex 68.8 -58.7 139.7
vertex 54.9 -58.5 153.9
endloop
endfacet
facet normal 0.087 -0.727 -0.681
outer loop
vertex 94.6 -58.6 150.7
vertex 96.2 -52.7 144.6
vertex 101.1 -55.2 147.9
endloop
endfacet
facet normal 0.618 0.001 -0.786
outer loop
vertex 113.5 -43.2 150.1
vertex 105.1 -46 143.5
vertex 105 46.3 143.5
endloop
endfacet
facet normal 0.618 0.001 -0.786
outer loop
vertex 113.5 -43.2 150.1
vertex 105 46.3 143.5
vertex 116.2 44 152.3
endloop
endfacet
facet normal 0.5 0.567 -0.654
outer loop
vertex 127.6 53.6 167.1
vertex 105 46.3 143.5
vertex 100.6 55.6 148.2
endloop
endfacet
facet normal -0.784 0 -0.62
outer loop
vertex 60.8 -57.3 146.3
vertex 56.5 57.1 151.8
vertex 63.3 57.7 143.2
endloop
endfacet
facet normal 0.545 0.497 -0.675
outer loop
vertex 127.6 53.6 167.1
vertex 131.1 46.1 164.4
vertex 105 46.3 143.5
endloop
endfacet
facet normal 0.053 0.733 -0.678
outer loop
vertex 96.5 52.2 144.2
vertex 93.4 58.8 151.1
vertex 100.6 55.6 148.2
endloop
endfacet
facet normal -0.694 0.504 -0.514
outer loop
vertex 63.3 57.7 143.2
vertex 56.5 57.1 151.8
vertex 52.7 58.9 158.7
endloop
endfacet
facet normal -0.299 0.913 -0.275
outer loop
vertex 63.3 57.7 143.2
vertex 52.7 58.9 158.7
vertex 69.6 58.8 140
endloop
endfacet
facet normal -0.79 0 -0.613
outer loop
vertex 60.8 -57.3 146.3
vertex 54.9 -58.5 153.9
vertex 56.5 57.1 151.8
endloop
endfacet
facet normal 0.509 -0.541 -0.669
outer loop
vertex 105.1 -46 143.5
vertex 130 -50.8 166.3
vertex 101.1 -55.2 147.9
endloop
endfacet
facet normal 0.624 0.059 -0.779
outer loop
vertex 131.1 46.1 164.4
vertex 116.2 44 152.3
vertex 105 46.3 143.5
endloop
endfacet
facet normal 0.62 -0.009 -0.785
outer loop
vertex 124.9 -43.2 159.1
vertex 105.1 -46 143.5
vertex 113.5 -43.2 150.1
endloop
endfacet
facet normal -0.002 -1 0.014
outer loop
vertex 71.2 -58.8 133.1
vertex 94.6 -58.6 150.7
vertex 68.8 -58.7 139.7
endloop
endfacet
facet normal 0.618 -0.281 -0.734
outer loop
vertex 105.1 -46 143.5
vertex 124.9 -43.2 159.1
vertex 130 -50.8 166.3
endloop
endfacet
facet normal 0.62 0.001 -0.785
outer loop
vertex 113.5 -43.2 150.1
vertex 116.2 44 152.3
vertex 124.9 -43.2 159.1
endloop
endfacet
facet normal -0.542 0.691 -0.479
outer loop
vertex 56.5 57.1 151.8
vertex 49.1 57.6 160.9
vertex 52.7 58.9 158.7
endloop
endfacet
facet normal -0.013 1 0.027
outer loop
vertex 71.1 59 133.3
vertex 69.6 58.8 140
vertex 93.4 58.8 151.1
endloop
endfacet
facet normal 0.624 0.001 -0.782
outer loop
vertex 125.1 44 159.4
vertex 124.9 -43.2 159.1
vertex 116.2 44 152.3
endloop
endfacet
facet normal -0.776 -0.001 -0.631
outer loop
vertex 49.1 57.6 160.9
vertex 56.5 57.1 151.8
vertex 54.9 -58.5 153.9
endloop
endfacet
facet normal 0.562 -0.338 -0.755
outer loop
vertex 130 -50.8 166.3
vertex 124.9 -43.2 159.1
vertex 135.7 -44.9 167.9
endloop
endfacet
facet normal -0.772 0 -0.636
outer loop
vertex 47.9 -57.2 162.4
vertex 49.1 57.6 160.9
vertex 54.9 -58.5 153.9
endloop
endfacet
facet normal 0.266 0.903 -0.337
outer loop
vertex 152.4 56.7 192
vertex 100.6 55.6 148.2
vertex 93.4 58.8 151.1
endloop
endfacet
facet normal 0.299 -0.879 -0.372
outer loop
vertex 101.1 -55.2 147.9
vertex 148.8 -58.7 194.6
vertex 94.6 -58.6 150.7
endloop
endfacet
facet normal 0.622 0.079 -0.779
outer loop
vertex 116.2 44 152.3
vertex 131.1 46.1 164.4
vertex 125.1 44 159.4
endloop
endfacet
facet normal 0.01 -1 -0.015
outer loop
vertex 94.6 -58.6 150.7
vertex 148.8 -58.7 194.6
vertex 68.8 -58.7 139.7
endloop
endfacet
facet normal 0.259 0.909 -0.327
outer loop
vertex 152.4 56.7 192
vertex 93.4 58.8 151.1
vertex 147.8 58.8 194.2
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 93.4 58.8 151.1
vertex 69.6 58.8 140
vertex 147.8 58.8 194.2
endloop
endfacet
facet normal 0.632 0.002 -0.775
outer loop
vertex 135.7 -44.9 167.9
vertex 124.9 -43.2 159.1
vertex 131.1 46.1 164.4
endloop
endfacet
facet normal 0.64 0.001 -0.768
outer loop
vertex 124.9 -43.2 159.1
vertex 125.1 44 159.4
vertex 131.1 46.1 164.4
endloop
endfacet
facet normal -0.683 -0.553 -0.478
outer loop
vertex 47.9 -57.2 162.4
vertex 54.9 -58.5 153.9
vertex 40.1 -58.8 175.4
endloop
endfacet
facet normal -0.787 0 -0.617
outer loop
vertex 47.9 -57.2 162.4
vertex 42.9 57.6 168.8
vertex 49.1 57.6 160.9
endloop
endfacet
facet normal 0.606 0 -0.796
outer loop
vertex 137.8 42.8 169.5
vertex 135.7 -44.9 167.9
vertex 131.1 46.1 164.4
endloop
endfacet
facet normal 0.541 0.497 -0.678
outer loop
vertex 127.6 53.6 167.1
vertex 146.6 46 176.7
vertex 131.1 46.1 164.4
endloop
endfacet
facet normal 0.407 0.764 -0.5
outer loop
vertex 127.6 53.6 167.1
vertex 100.6 55.6 148.2
vertex 152.4 56.7 192
endloop
endfacet
facet normal -0.52 0.75 -0.408
outer loop
vertex 49.1 57.6 160.9
vertex 42.9 57.6 168.8
vertex 52.7 58.9 158.7
endloop
endfacet
facet normal -0.288 -0.914 -0.285
outer loop
vertex 39.9 -57.8 172.4
vertex 47.9 -57.2 162.4
vertex 40.1 -58.8 175.4
endloop
endfacet
facet normal -0.096 -0.992 -0.08
outer loop
vertex 54.9 -58.5 153.9
vertex 68.8 -58.7 139.7
vertex 40.1 -58.8 175.4
endloop
endfacet
facet normal -0.781 0.001 -0.625
outer loop
vertex 39.9 -57.8 172.4
vertex 42.9 57.6 168.8
vertex 47.9 -57.2 162.4
endloop
endfacet
facet normal 0.621 0.052 -0.782
outer loop
vertex 137.8 42.8 169.5
vertex 131.1 46.1 164.4
vertex 146.6 46 176.7
endloop
endfacet
facet normal 0.623 -0.001 -0.783
outer loop
vertex 137.8 42.8 169.5
vertex 144.5 -43.2 174.9
vertex 135.7 -44.9 167.9
endloop
endfacet
facet normal -0.642 0.53 -0.554
outer loop
vertex 42.9 57.6 168.8
vertex 31.8 58.7 182.7
vertex 52.7 58.9 158.7
endloop
endfacet
facet normal 0.356 -0.89 0.284
outer loop
vertex 40.1 -58.8 175.4
vertex 68.8 -58.7 139.7
vertex 11.9 -58.7 211.1
endloop
endfacet
facet normal 0.633 0.001 -0.774
outer loop
vertex 146.6 46 176.7
vertex 144.5 -43.2 174.9
vertex 137.8 42.8 169.5
endloop
endfacet
facet normal -0.778 0.001 -0.628
outer loop
vertex 42.9 57.6 168.8
vertex 39.9 -57.8 172.4
vertex 36.6 57.6 176.6
endloop
endfacet
facet normal -0.775 0.089 -0.626
outer loop
vertex 42.9 57.6 168.8
vertex 36.6 57.6 176.6
vertex 31.8 58.7 182.7
endloop
endfacet
facet normal 0.363 0.874 0.324
outer loop
vertex 52.7 58.9 158.7
vertex 31.8 58.7 182.7
vertex 69.6 58.8 140
endloop
endfacet
facet normal 0.481 -0.635 -0.604
outer loop
vertex 101.1 -55.2 147.9
vertex 130 -50.8 166.3
vertex 155.5 -54.4 190.4
endloop
endfacet
facet normal -0.353 -0.895 -0.275
outer loop
vertex 40.1 -58.8 175.4
vertex 31 -57.7 183.5
vertex 39.9 -57.8 172.4
endloop
endfacet
facet normal 0.574 -0.354 -0.739
outer loop
vertex 130 -50.8 166.3
vertex 135.7 -44.9 167.9
vertex 153.3 -45.4 181.8
endloop
endfacet
facet normal -0.78 0 -0.626
outer loop
vertex 39.9 -57.8 172.4
vertex 31 -57.7 183.5
vertex 36.6 57.6 176.6
endloop
endfacet
facet normal -0.013 1 -0.009
outer loop
vertex 69.6 58.8 140
vertex 31.8 58.7 182.7
vertex 3.3 58.8 233.7
endloop
endfacet
facet normal 0.62 0.02 -0.784
outer loop
vertex 144.5 -43.2 174.9
vertex 153.3 -45.4 181.8
vertex 135.7 -44.9 167.9
endloop
endfacet
facet normal -0.786 0.001 -0.619
outer loop
vertex 36.6 57.6 176.6
vertex 31 -57.7 183.5
vertex 31.8 58.7 182.7
endloop
endfacet
facet normal 0.617 0.001 -0.787
outer loop
vertex 153.3 -45.4 181.8
vertex 144.5 -43.2 174.9
vertex 146.6 46 176.7
endloop
endfacet
facet normal 0.627 0.002 -0.779
outer loop
vertex 146.6 46 176.7
vertex 155.8 45.5 184.1
vertex 153.3 -45.4 181.8
endloop
endfacet
facet normal 0.557 -0.498 -0.664
outer loop
vertex 153.3 -45.4 181.8
vertex 155.5 -54.4 190.4
vertex 130 -50.8 166.3
endloop
endfacet
facet normal 0.569 0.468 -0.676
outer loop
vertex 156.6 52.9 189.9
vertex 155.8 45.5 184.1
vertex 146.6 46 176.7
endloop
endfacet
facet normal 0.542 0.503 -0.673
outer loop
vertex 146.6 46 176.7
vertex 127.6 53.6 167.1
vertex 156.6 52.9 189.9
endloop
endfacet
facet normal -0.775 0.001 -0.632
outer loop
vertex 27.4 57.6 188.1
vertex 31.8 58.7 182.7
vertex 31 -57.7 183.5
endloop
endfacet
facet normal 0.741 -0.003 -0.672
outer loop
vertex 155.8 45.5 184.1
vertex 159.1 -45.5 188.2
vertex 153.3 -45.4 181.8
endloop
endfacet
facet normal 0.421 0.748 -0.512
outer loop
vertex 156.6 52.9 189.9
vertex 127.6 53.6 167.1
vertex 152.4 56.7 192
endloop
endfacet
facet normal -0.768 0.211 -0.604
outer loop
vertex 25 -57.5 191.2
vertex 31 -57.7 183.5
vertex 19.3 -58.5 198.1
endloop
endfacet
facet normal 0.314 -0.867 -0.386
outer loop
vertex 101.1 -55.2 147.9
vertex 155.5 -54.4 190.4
vertex 148.8 -58.7 194.6
endloop
endfacet
facet normal 0.669 -0.422 -0.612
outer loop
vertex 153.3 -45.4 181.8
vertex 159.1 -45.5 188.2
vertex 155.5 -54.4 190.4
endloop
endfacet
facet normal -0.713 0.516 -0.475
outer loop
vertex 27.4 57.6 188.1
vertex 20 58.9 200.6
vertex 31.8 58.7 182.7
endloop
endfacet
facet normal -0.463 -0.783 -0.414
outer loop
vertex 31 -57.7 183.5
vertex 40.1 -58.8 175.4
vertex 19.3 -58.5 198.1
endloop
endfacet
facet normal -0.789 0 -0.615
outer loop
vertex 31 -57.7 183.5
vertex 25 -57.5 191.2
vertex 27.4 57.6 188.1
endloop
endfacet
facet normal 0.877 0.01 -0.48
outer loop
vertex 159.1 -45.5 188.2
vertex 155.8 45.5 184.1
vertex 160.6 46.5 192.9
endloop
endfacet
facet normal 0.826 0.29 -0.483
outer loop
vertex 160.6 46.5 192.9
vertex 155.8 45.5 184.1
vertex 156.6 52.9 189.9
endloop
endfacet
facet normal 0.968 -0.003 -0.251
outer loop
vertex 160.6 -47 194
vertex 159.1 -45.5 188.2
vertex 160.6 46.5 192.9
endloop
endfacet
facet normal -0.782 0 -0.623
outer loop
vertex 21.1 57.6 196
vertex 27.4 57.6 188.1
vertex 25 -57.5 191.2
endloop
endfacet
facet normal -0.425 0.839 -0.339
outer loop
vertex 27.4 57.6 188.1
vertex 21.1 57.6 196
vertex 20 58.9 200.6
endloop
endfacet
facet normal -0.082 -0.995 -0.062
outer loop
vertex 40.1 -58.8 175.4
vertex 11.9 -58.7 211.1
vertex 19.3 -58.5 198.1
endloop
endfacet
facet normal 0.845 -0.423 -0.328
outer loop
vertex 155.5 -54.4 190.4
vertex 159.1 -45.5 188.2
vertex 160.6 -47 194
endloop
endfacet
facet normal 0.091 0.995 0.049
outer loop
vertex 31.8 58.7 182.7
vertex 20 58.9 200.6
vertex 3.3 58.8 233.7
endloop
endfacet
facet normal -0.771 0 -0.637
outer loop
vertex 25 -57.5 191.2
vertex 19.3 -58.5 198.1
vertex 21.1 57.6 196
endloop
endfacet
facet normal 0.565 -0.823 0.058
outer loop
vertex 156 -53.2 202.5
vertex 148.8 -58.7 194.6
vertex 155.5 -54.4 190.4
endloop
endfacet
facet normal 0.846 0.533 0.008
outer loop
vertex 156.6 52.9 189.9
vertex 157.3 51.6 202.3
vertex 160.6 46.5 192.9
endloop
endfacet
facet normal 0.665 0.746 -0.02
outer loop
vertex 152.4 56.7 192
vertex 153.1 56.3 200.2
vertex 156.6 52.9 189.9
endloop
endfacet
facet normal 0.419 0.908 0.009
outer loop
vertex 152.4 56.7 192
vertex 147.8 58.8 194.2
vertex 153.1 56.3 200.2
endloop
endfacet
facet normal 0.739 0.673 0.029
outer loop
vertex 157.3 51.6 202.3
vertex 156.6 52.9 189.9
vertex 153.1 56.3 200.2
endloop
endfacet
facet normal 0.429 -0.876 0.219
outer loop
vertex 148.8 -58.7 194.6
vertex 156 -53.2 202.5
vertex 144.3 -58.1 205.8
endloop
endfacet
facet normal 0.818 -0.575 0.023
outer loop
vertex 156 -53.2 202.5
vertex 155.5 -54.4 190.4
vertex 160.6 -47 194
endloop
endfacet
facet normal 1 0 0
outer loop
vertex 160.6 -47 194
vertex 160.6 46.5 192.9
vertex 160.6 -40.8 208.9
endloop
endfacet
facet normal 1 0.001 0.007
outer loop
vertex 160.6 -40.8 208.9
vertex 160.6 46.5 192.9
vertex 160.5 41.7 209.1
endloop
endfacet
facet normal 0.918 0.378 0.118
outer loop
vertex 160.6 46.5 192.9
vertex 157.3 51.6 202.3
vertex 160.5 41.7 209.1
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 69.6 58.8 140
vertex 3.3 58.8 233.7
vertex 109.3 58.8 244.4
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 69.6 58.8 140
vertex 109.3 58.8 244.4
vertex 147.8 58.8 194.2
endloop
endfacet
facet normal 0.905 -0.357 0.229
outer loop
vertex 158.4 -45 205.8
vertex 156 -53.2 202.5
vertex 160.6 -47 194
endloop
endfacet
facet normal 0.527 0.59 0.611
outer loop
vertex 160.5 41.7 209.1
vertex 157.3 51.6 202.3
vertex 156.3 43.9 210.6
endloop
endfacet
facet normal 0.251 0.952 0.175
outer loop
vertex 129.4 58.3 223.4
vertex 153.1 56.3 200.2
vertex 147.8 58.8 194.2
endloop
endfacet
facet normal -0.795 0 -0.606
outer loop
vertex 11.1 57.4 208.9
vertex 19.3 -58.5 198.1
vertex 11.6 -57.3 208.2
endloop
endfacet
facet normal -0.79 0.001 -0.613
outer loop
vertex 21.1 57.6 196
vertex 19.3 -58.5 198.1
vertex 11.1 57.4 208.9
endloop
endfacet
facet normal -0.457 0.821 -0.341
outer loop
vertex 21.1 57.6 196
vertex 11.1 57.4 208.9
vertex 20 58.9 200.6
endloop
endfacet
facet normal 0.052 -0.983 0.176
outer loop
vertex 159.1 -43.6 213.4
vertex 158.4 -45 205.8
vertex 160.6 -47 194
endloop
endfacet
facet normal 0.945 -0.303 0.126
outer loop
vertex 160.6 -47 194
vertex 160.6 -40.8 208.9
vertex 159.1 -43.6 213.4
endloop
endfacet
facet normal -0.541 -0.778 -0.32
outer loop
vertex 19.3 -58.5 198.1
vertex 11.9 -58.7 211.1
vertex 11.6 -57.3 208.2
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 68.8 -58.7 139.7
vertex 148.8 -58.7 194.6
vertex 11.9 -58.7 211.1
endloop
endfacet
facet normal 0.124 0.988 0.095
outer loop
vertex 147.8 58.8 194.2
vertex 109.3 58.8 244.4
vertex 129.4 58.3 223.4
endloop
endfacet
facet normal 0.569 0.701 0.43
outer loop
vertex 157.3 51.6 202.3
vertex 153.1 56.3 200.2
vertex 142.1 53.4 219.5
endloop
endfacet
facet normal -0.668 0.361 -0.651
outer loop
vertex 11.1 57.4 208.9
vertex 6.3 58.8 214.6
vertex 20 58.9 200.6
endloop
endfacet
facet normal -0.374 -0.85 -0.372
outer loop
vertex 11.9 -58.7 211.1
vertex 6 -57.9 215.2
vertex 11.6 -57.3 208.2
endloop
endfacet
facet normal -0.781 0 -0.625
outer loop
vertex 6 -57.9 215.2
vertex 11.1 57.4 208.9
vertex 11.6 -57.3 208.2
endloop
endfacet
facet normal 0.66 -0.717 -0.226
outer loop
vertex 159.1 -43.6 213.4
vertex 160.6 -40.8 208.9
vertex 163 -39.6 212.1
endloop
endfacet
facet normal 0.799 0.007 -0.602
outer loop
vertex 161.9 40.1 211.6
vertex 163 -39.6 212.1
vertex 160.6 -40.8 208.9
endloop
endfacet
facet normal 0.873 0.002 -0.488
outer loop
vertex 160.5 41.7 209.1
vertex 161.9 40.1 211.6
vertex 160.6 -40.8 208.9
endloop
endfacet
facet normal 0.675 0.499 0.544
outer loop
vertex 142.1 53.4 219.5
vertex 156.3 43.9 210.6
vertex 157.3 51.6 202.3
endloop
endfacet
facet normal -0.765 -0.001 -0.644
outer loop
vertex 11.1 57.4 208.9
vertex 6 -57.9 215.2
vertex 6.3 58.8 214.6
endloop
endfacet
facet normal 0.582 0.003 -0.813
outer loop
vertex 163 -39.6 212.1
vertex 161.9 40.1 211.6
vertex 169.6 37.8 217.1
endloop
endfacet
facet normal 0.674 0.482 0.56
outer loop
vertex 142.1 53.4 219.5
vertex 145.7 45 222.4
vertex 156.3 43.9 210.6
endloop
endfacet
facet normal 0.516 0.823 0.238
outer loop
vertex 160.5 41.7 209.1
vertex 156.3 43.9 210.6
vertex 161.9 40.1 211.6
endloop
endfacet
facet normal -0.009 1 -0.001
outer loop
vertex 20 58.9 200.6
vertex 6.3 58.8 214.6
vertex 3.3 58.8 233.7
endloop
endfacet
facet normal 0.621 -0.002 -0.784
outer loop
vertex 169.6 37.8 217.1
vertex 170.2 -37.9 217.8
vertex 163 -39.6 212.1
endloop
endfacet
facet normal 0.708 -0.432 0.558
outer loop
vertex 127.2 -45.9 244.7
vertex 156 -53.2 202.5
vertex 158.4 -45 205.8
endloop
endfacet
facet normal -0.795 -0.001 -0.607
outer loop
vertex 6 -57.9 215.2
vertex 2.1 57.7 220.1
vertex 6.3 58.8 214.6
endloop
endfacet
facet normal -0.777 0 -0.629
outer loop
vertex 2.1 57.7 220.1
vertex 6 -57.9 215.2
vertex -0.8 -57.3 223.6
endloop
endfacet
facet normal 0.612 0.315 -0.725
outer loop
vertex 169.6 37.8 217.1
vertex 161.9 40.1 211.6
vertex 177.3 40.1 224.6
endloop
endfacet
facet normal 0.501 -0.667 -0.551
outer loop
vertex 159.1 -43.6 213.4
vertex 163 -39.6 212.1
vertex 174.7 -43.7 227.7
endloop
endfacet
facet normal 0.386 -0.779 -0.494
outer loop
vertex 174.7 -43.7 227.7
vertex 163 -39.6 212.1
vertex 176.7 -40.3 223.9
endloop
endfacet
facet normal 0.636 -0.182 -0.75
outer loop
vertex 163 -39.6 212.1
vertex 170.2 -37.9 217.8
vertex 176.7 -40.3 223.9
endloop
endfacet
facet normal 0.533 0.639 -0.555
outer loop
vertex 173.4 43.8 226.9
vertex 161.9 40.1 211.6
vertex 156.3 43.9 210.6
endloop
endfacet
facet normal -0.778 -0.069 -0.625
outer loop
vertex -0.8 -57.3 223.6
vertex 6 -57.9 215.2
vertex -6.7 -58.7 231.1
endloop
endfacet
facet normal 0.684 -0.001 -0.729
outer loop
vertex 169.6 37.8 217.1
vertex 176.7 -40.3 223.9
vertex 170.2 -37.9 217.8
endloop
endfacet
facet normal 0.698 0.001 -0.717
outer loop
vertex 177.3 40.1 224.6
vertex 176.7 -40.3 223.9
vertex 169.6 37.8 217.1
endloop
endfacet
facet normal 0.431 0.823 0.369
outer loop
vertex 129.4 58.3 223.4
vertex 142.1 53.4 219.5
vertex 153.1 56.3 200.2
endloop
endfacet
facet normal -0.34 -0.886 -0.316
outer loop
vertex 6 -57.9 215.2
vertex 11.9 -58.7 211.1
vertex -6.7 -58.7 231.1
endloop
endfacet
facet normal 0.14 -0.984 0.109
outer loop
vertex 148.8 -58.7 194.6
vertex 144.3 -58.1 205.8
vertex 103.1 -58.7 253.4
endloop
endfacet
facet normal 0.422 0.756 -0.5
outer loop
vertex 177.3 40.1 224.6
vertex 161.9 40.1 211.6
vertex 173.4 43.8 226.9
endloop
endfacet
facet normal -0.779 0.342 -0.526
outer loop
vertex 2.1 57.7 220.1
vertex -6.7 58.9 233.9
vertex 6.3 58.8 214.6
endloop
endfacet
facet normal 0.444 -0.825 0.349
outer loop
vertex 144.3 -58.1 205.8
vertex 156 -53.2 202.5
vertex 109.2 -57.8 251.2
endloop
endfacet
facet normal 0.182 -0.97 0.162
outer loop
vertex 158.4 -45 205.8
vertex 159.1 -43.6 213.4
vertex 136.7 -43.8 237.4
endloop
endfacet
facet normal 0.488 0.793 0.364
outer loop
vertex 156.3 43.9 210.6
vertex 145.7 45 222.4
vertex 133.6 43.9 241
endloop
endfacet
facet normal 0.441 -0.833 0.335
outer loop
vertex 127.2 -45.9 244.7
vertex 158.4 -45 205.8
vertex 136.7 -43.8 237.4
endloop
endfacet
facet normal -0.782 0.001 -0.623
outer loop
vertex -7.3 57.5 231.9
vertex 2.1 57.7 220.1
vertex -0.8 -57.3 223.6
endloop
endfacet
facet normal -0.504 0.771 -0.389
outer loop
vertex 2.1 57.7 220.1
vertex -7.3 57.5 231.9
vertex -6.7 58.9 233.9
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 148.8 -58.7 194.6
vertex 52.5 -58.7 280.9
vertex 11.9 -58.7 211.1
endloop
endfacet
facet normal 0.201 -0.966 0.162
outer loop
vertex 144.3 -58.1 205.8
vertex 109.2 -57.8 251.2
vertex 103.1 -58.7 253.4
endloop
endfacet
facet normal 0.979 -0.006 -0.203
outer loop
vertex 177.3 40.1 224.6
vertex 177.7 -39 228.7
vertex 176.7 -40.3 223.9
endloop
endfacet
facet normal 0.001 -1 -0.008
outer loop
vertex 159.1 -43.6 213.4
vertex 174.7 -43.7 227.7
vertex 136.7 -43.8 237.4
endloop
endfacet
facet normal 0.846 -0.533 -0.032
outer loop
vertex 177.7 -39 228.7
vertex 174.7 -43.7 227.7
vertex 176.7 -40.3 223.9
endloop
endfacet
facet normal -0.786 0 -0.618
outer loop
vertex -7.3 57.5 231.9
vertex -0.8 -57.3 223.6
vertex -6.7 -58.7 231.1
endloop
endfacet
facet normal 0.425 0.846 0.321
outer loop
vertex 127.7 54 237
vertex 142.1 53.4 219.5
vertex 129.4 58.3 223.4
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 148.8 -58.7 194.6
vertex 103.1 -58.7 253.4
vertex 52.5 -58.7 280.9
endloop
endfacet
facet normal 1 0.005 0
outer loop
vertex 177.7 -39 228.7
vertex 177.3 40.1 224.6
vertex 177.3 40.1 229.4
endloop
endfacet
facet normal 0.688 0.725 0
outer loop
vertex 177.3 40.1 224.6
vertex 173.4 43.8 226.9
vertex 177.3 40.1 229.4
endloop
endfacet
facet normal 0.01 1 0.002
outer loop
vertex 6.3 58.8 214.6
vertex -6.7 58.9 233.9
vertex 3.3 58.8 233.7
endloop
endfacet
facet normal 0.468 -0.8 0.374
outer loop
vertex 156 -53.2 202.5
vertex 109 -53.1 261.5
vertex 109.2 -57.8 251.2
endloop
endfacet
facet normal 0.003 1 0.003
outer loop
vertex 156.3 43.9 210.6
vertex 133.6 43.9 241
vertex 173.4 43.8 226.9
endloop
endfacet
facet normal -1 -0.005 0.002
outer loop
vertex -6.7 -58.7 231.1
vertex -6.7 -57.7 233.6
vertex -7.3 57.5 231.9
endloop
endfacet
facet normal 0.806 -0.001 0.592
outer loop
vertex 177.7 -39 228.7
vertex 177.3 40.1 229.4
vertex 171.5 38 237.3
endloop
endfacet
facet normal 0.685 0.482 0.547
outer loop
vertex 145.7 45 222.4
vertex 142.1 53.4 219.5
vertex 127.7 54 237
endloop
endfacet
facet normal 0.003 -1 0.003
outer loop
vertex 174.7 -43.7 227.7
vertex 158.7 -43.7 246.3
vertex 136.7 -43.8 237.4
endloop
endfacet
facet normal -0.958 -0.001 0.288
outer loop
vertex -6.7 -57.7 233.6
vertex -6.7 58.9 233.9
vertex -7.3 57.5 231.9
endloop
endfacet
facet normal 0.806 -0.001 0.591
outer loop
vertex 177.7 -39 228.7
vertex 171.5 38 237.3
vertex 170 -37.3 239.2
endloop
endfacet
facet normal -0.608 -0.002 0.794
outer loop
vertex -0.3 57.7 238.8
vertex -6.7 58.9 233.9
vertex -6.7 -57.7 233.6
endloop
endfacet
facet normal 0.685 0.482 0.547
outer loop
vertex 145.7 45 222.4
vertex 127.7 54 237
vertex 119 45.6 255.3
endloop
endfacet
facet normal 0.642 -0.528 0.556
outer loop
vertex 177.7 -39 228.7
vertex 170 -37.3 239.2
vertex 174.7 -43.7 227.7
endloop
endfacet
facet normal 0.411 0.855 0.318
outer loop
vertex 119 45.6 255.3
vertex 133.6 43.9 241
vertex 145.7 45 222.4
endloop
endfacet
facet normal -0.278 -0.892 0.357
outer loop
vertex 3.1 -57.6 241.5
vertex -6.7 -57.7 233.6
vertex -6.7 -58.7 231.1
endloop
endfacet
facet normal -0.628 0 0.779
outer loop
vertex -0.3 57.7 238.8
vertex -6.7 -57.7 233.6
vertex 3.1 -57.6 241.5
endloop
endfacet
facet normal 0.765 -0.377 0.522
outer loop
vertex 170 -37.3 239.2
vertex 162.6 -39.7 248.3
vertex 174.7 -43.7 227.7
endloop
endfacet
facet normal 0.504 0.781 0.37
outer loop
vertex 156.4 42.7 252.4
vertex 177.3 40.1 229.4
vertex 173.4 43.8 226.9
endloop
endfacet
facet normal 0.717 0.33 0.614
outer loop
vertex 156.4 42.7 252.4
vertex 171.5 38 237.3
vertex 177.3 40.1 229.4
endloop
endfacet
facet normal 0.693 -0.462 0.553
outer loop
vertex 156 -53.2 202.5
vertex 127.2 -45.9 244.7
vertex 109 -53.1 261.5
endloop
endfacet
facet normal -0.617 -0.113 0.779
outer loop
vertex -0.3 57.7 238.8
vertex 9.5 57.9 246.6
vertex -6.7 58.9 233.9
endloop
endfacet
facet normal -0.301 -0.876 0.376
outer loop
vertex -6.7 -58.7 231.1
vertex 9.6 -57.6 246.7
vertex 3.1 -57.6 241.5
endloop
endfacet
facet normal 0.519 -0.729 0.446
outer loop
vertex 174.7 -43.7 227.7
vertex 162.6 -39.7 248.3
vertex 158.7 -43.7 246.3
endloop
endfacet
facet normal 0.78 0 0.626
outer loop
vertex 170 -37.3 239.2
vertex 171.5 38 237.3
vertex 163.4 37.7 247.4
endloop
endfacet
facet normal 0.01 1 -0.016
outer loop
vertex 3.3 58.8 233.7
vertex -6.7 58.9 233.9
vertex 36 59 265.1
endloop
endfacet
facet normal -0.486 -0.676 0.555
outer loop
vertex -6.7 -58.7 231.1
vertex 16.1 -58 251.9
vertex 9.6 -57.6 246.7
endloop
endfacet
facet normal -0.625 0 0.781
outer loop
vertex 9.6 -57.6 246.7
vertex 9.5 57.9 246.6
vertex 3.1 -57.6 241.5
endloop
endfacet
facet normal 0.706 0.41 0.578
outer loop
vertex 156.4 42.7 252.4
vertex 163.4 37.7 247.4
vertex 171.5 38 237.3
endloop
endfacet
facet normal -0.623 0 0.782
outer loop
vertex 9.5 57.9 246.6
vertex -0.3 57.7 238.8
vertex 3.1 -57.6 241.5
endloop
endfacet
facet normal 0.776 -0.001 0.631
outer loop
vertex 170 -37.3 239.2
vertex 163.4 37.7 247.4
vertex 162.6 -39.7 248.3
endloop
endfacet
facet normal 0.697 0.465 0.545
outer loop
vertex 127.7 54 237
vertex 113.4 52 257
vertex 119 45.6 255.3
endloop
endfacet
facet normal -0.491 0.557 0.67
outer loop
vertex 36 59 265.1
vertex -6.7 58.9 233.9
vertex 9.5 57.9 246.6
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 11.9 -58.7 211.1
vertex 52.5 -58.7 280.9
vertex -6.7 -58.7 231.1
endloop
endfacet
facet normal -0.625 0 0.781
outer loop
vertex 16.1 -58 251.9
vertex 9.5 57.9 246.6
vertex 9.6 -57.6 246.7
endloop
endfacet
facet normal 0.401 0.858 0.321
outer loop
vertex 129.4 58.3 223.4
vertex 100 54 271.6
vertex 127.7 54 237
endloop
endfacet
facet normal 0.003 -1 0.003
outer loop
vertex 114.1 -43.8 265.9
vertex 136.7 -43.8 237.4
vertex 139.5 -43.7 271.1
endloop
endfacet
facet normal 0.788 -0.001 0.616
outer loop
vertex 156.9 -38 255.6
vertex 162.6 -39.7 248.3
vertex 163.4 37.7 247.4
endloop
endfacet
facet normal -0.627 0 0.779
outer loop
vertex 16.1 -58 251.9
vertex 19.8 57.8 254.9
vertex 9.5 57.9 246.6
endloop
endfacet
facet normal -0.32 0.856 0.407
outer loop
vertex 9.5 57.9 246.6
vertex 19.8 57.8 254.9
vertex 36 59 265.1
endloop
endfacet
facet normal 0.003 -1 0.003
outer loop
vertex 158.7 -43.7 246.3
vertex 139.5 -43.7 271.1
vertex 136.7 -43.8 237.4
endloop
endfacet
facet normal -0.231 -0.93 0.285
outer loop
vertex -6.7 -58.7 231.1
vertex 36.7 -58.1 268.3
vertex 16.1 -58 251.9
endloop
endfacet
facet normal 0.459 -0.811 0.364
outer loop
vertex 136.7 -43.8 237.4
vertex 114.1 -43.8 265.9
vertex 127.2 -45.9 244.7
endloop
endfacet
facet normal 0.649 0.556 0.52
outer loop
vertex 113.4 52 257
vertex 127.7 54 237
vertex 100 54 271.6
endloop
endfacet
facet normal 0.115 0.99 0.086
outer loop
vertex 129.4 58.3 223.4
vertex 109.3 58.8 244.4
vertex 71.8 58.8 294.3
endloop
endfacet
facet normal 0.406 0.854 0.324
outer loop
vertex 71.8 58.8 294.3
vertex 100 54 271.6
vertex 129.4 58.3 223.4
endloop
endfacet
facet normal -0.483 -0.661 0.574
outer loop
vertex 52.5 -58.7 280.9
vertex 36.7 -58.1 268.3
vertex -6.7 -58.7 231.1
endloop
endfacet
facet normal 0.774 -0.092 0.626
outer loop
vertex 156.9 -38 255.6
vertex 150.2 -38.6 263.8
vertex 162.6 -39.7 248.3
endloop
endfacet
facet normal 0.778 0.001 0.629
outer loop
vertex 156.9 -38 255.6
vertex 163.4 37.7 247.4
vertex 152.4 37.9 261
endloop
endfacet
facet normal -0.623 -0.002 0.782
outer loop
vertex 26.9 -57.4 260.5
vertex 16.1 -58 251.9
vertex 36.7 -58.1 268.3
endloop
endfacet
facet normal -0.623 0 0.782
outer loop
vertex 19.8 57.8 254.9
vertex 16.1 -58 251.9
vertex 26.9 -57.4 260.5
endloop
endfacet
facet normal 0.707 0.424 0.566
outer loop
vertex 156.4 42.7 252.4
vertex 152.4 37.9 261
vertex 163.4 37.7 247.4
endloop
endfacet
facet normal -0.288 0.89 0.353
outer loop
vertex 19.8 57.8 254.9
vertex 25.5 57.9 259.3
vertex 36 59 265.1
endloop
endfacet
facet normal 0.003 1 0.003
outer loop
vertex 133.6 43.9 241
vertex 136.8 43.8 273.8
vertex 173.4 43.8 226.9
endloop
endfacet
facet normal -0.611 0.001 0.792
outer loop
vertex 26.9 -57.4 260.5
vertex 25.5 57.9 259.3
vertex 19.8 57.8 254.9
endloop
endfacet
facet normal 0.774 0.001 0.633
outer loop
vertex 150.2 -38.6 263.8
vertex 156.9 -38 255.6
vertex 152.4 37.9 261
endloop
endfacet
facet normal 0.342 0.901 0.267
outer loop
vertex 136.8 43.8 273.8
vertex 156.4 42.7 252.4
vertex 173.4 43.8 226.9
endloop
endfacet
facet normal 0.497 0.761 0.417
outer loop
vertex 104.5 44 275.5
vertex 133.6 43.9 241
vertex 119 45.6 255.3
endloop
endfacet
facet normal -0.291 0.887 0.359
outer loop
vertex 25.5 57.9 259.3
vertex 32.9 57.9 265.3
vertex 36 59 265.1
endloop
endfacet
facet normal 0.538 -0.733 0.417
outer loop
vertex 158.7 -43.7 246.3
vertex 162.6 -39.7 248.3
vertex 139.5 -43.7 271.1
endloop
endfacet
facet normal -0.63 0 0.777
outer loop
vertex 32.9 57.9 265.3
vertex 25.5 57.9 259.3
vertex 26.9 -57.4 260.5
endloop
endfacet
facet normal 0.006 1 0.002
outer loop
vertex 133.6 43.9 241
vertex 104.5 44 275.5
vertex 136.8 43.8 273.8
endloop
endfacet
facet normal -0.623 0 0.782
outer loop
vertex 26.9 -57.4 260.5
vertex 36.7 -58.1 268.3
vertex 32.9 57.9 265.3
endloop
endfacet
facet normal 0.731 0.392 0.559
outer loop
vertex 152.4 37.9 261
vertex 156.4 42.7 252.4
vertex 135 39 283
endloop
endfacet
facet normal 0.755 0.301 0.583
outer loop
vertex 150.2 -38.6 263.8
vertex 141.4 -38.4 275.1
vertex 162.6 -39.7 248.3
endloop
endfacet
facet normal -0.622 0.047 0.782
outer loop
vertex 52.5 -58.7 280.9
vertex 45 -58.1 274.9
vertex 36.7 -58.1 268.3
endloop
endfacet
facet normal 0.433 -0.83 0.35
outer loop
vertex 127.2 -45.9 244.7
vertex 114.1 -43.8 265.9
vertex 96 -45.7 283.8
endloop
endfacet
facet normal 0.61 -0.605 0.512
outer loop
vertex 139.5 -43.7 271.1
vertex 162.6 -39.7 248.3
vertex 141.4 -38.4 275.1
endloop
endfacet
facet normal 0.55 0.691 0.468
outer loop
vertex 135 39 283
vertex 156.4 42.7 252.4
vertex 136.8 43.8 273.8
endloop
endfacet
facet normal 0.694 -0.457 0.556
outer loop
vertex 127.2 -45.9 244.7
vertex 96 -45.7 283.8
vertex 109 -53.1 261.5
endloop
endfacet
facet normal 0.789 0 0.614
outer loop
vertex 150.2 -38.6 263.8
vertex 152.4 37.9 261
vertex 140.5 36.8 276.3
endloop
endfacet
facet normal -0.623 0 0.782
outer loop
vertex 32.9 57.9 265.3
vertex 36.7 -58.1 268.3
vertex 43.7 57.9 273.9
endloop
endfacet
facet normal 0.7 0.469 0.539
outer loop
vertex 104.5 44 275.5
vertex 119 45.6 255.3
vertex 113.4 52 257
endloop
endfacet
facet normal -0.29 0.885 0.365
outer loop
vertex 32.9 57.9 265.3
vertex 43.7 57.9 273.9
vertex 36 59 265.1
endloop
endfacet
facet normal 0.789 0 0.614
outer loop
vertex 140.5 36.8 276.3
vertex 141.4 -38.4 275.1
vertex 150.2 -38.6 263.8
endloop
endfacet
facet normal 0.667 0.511 0.542
outer loop
vertex 113.4 52 257
vertex 100 54 271.6
vertex 104.5 44 275.5
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 109.3 58.8 244.4
vertex 3.3 58.8 233.7
vertex 71.8 58.8 294.3
endloop
endfacet
facet normal -0.622 0 0.783
outer loop
vertex 45 -58.1 274.9
vertex 43.7 57.9 273.9
vertex 36.7 -58.1 268.3
endloop
endfacet
facet normal 0.784 0.084 0.616
outer loop
vertex 135 39 283
vertex 140.5 36.8 276.3
vertex 152.4 37.9 261
endloop
endfacet
facet normal 0.207 -0.961 0.182
outer loop
vertex 109.2 -57.8 251.2
vertex 75.1 -56.4 297.5
vertex 103.1 -58.7 253.4
endloop
endfacet
facet normal 0.474 -0.798 0.373
outer loop
vertex 75.1 -56.4 297.5
vertex 109.2 -57.8 251.2
vertex 109 -53.1 261.5
endloop
endfacet
facet normal 0.003 -1 0.006
outer loop
vertex 139.5 -43.7 271.1
vertex 116.7 -43.6 300.6
vertex 114.1 -43.8 265.9
endloop
endfacet
facet normal 0.548 -0.704 0.451
outer loop
vertex 109 -53.1 261.5
vertex 78.8 -50.7 301.9
vertex 75.1 -56.4 297.5
endloop
endfacet
facet normal 0.604 0.652 0.458
outer loop
vertex 128.6 39.3 291
vertex 135 39 283
vertex 136.8 43.8 273.8
endloop
endfacet
facet normal -0.625 0 0.781
outer loop
vertex 51.8 57.9 280.4
vertex 45 -58.1 274.9
vertex 52.5 -58.7 280.9
endloop
endfacet
facet normal 0.783 -0.001 0.621
outer loop
vertex 141.4 -38.4 275.1
vertex 140.5 36.8 276.3
vertex 134.5 -38.1 283.8
endloop
endfacet
facet normal -0.626 0 0.78
outer loop
vertex 45 -58.1 274.9
vertex 51.8 57.9 280.4
vertex 43.7 57.9 273.9
endloop
endfacet
facet normal -0.297 0.881 0.37
outer loop
vertex 43.7 57.9 273.9
vertex 51.8 57.9 280.4
vertex 36 59 265.1
endloop
endfacet
facet normal 0.637 -0.495 0.591
outer loop
vertex 114.1 -43.8 265.9
vertex 89.4 -43.8 292.5
vertex 96 -45.7 283.8
endloop
endfacet
facet normal 0.679 0.511 0.527
outer loop
vertex 100 54 271.6
vertex 87.2 51.4 290.6
vertex 104.5 44 275.5
endloop
endfacet
facet normal 0.071 0.994 -0.08
outer loop
vertex 71.8 58.8 294.3
vertex 3.3 58.8 233.7
vertex 36 59 265.1
endloop
endfacet
facet normal -0.002 -1 -0.004
outer loop
vertex 52.5 -58.7 280.9
vertex 103.1 -58.7 253.4
vertex 69.4 -58.8 294.6
endloop
endfacet
facet normal 0.773 0.002 0.634
outer loop
vertex 140.5 36.8 276.3
vertex 135 39 283
vertex 134.5 -38.1 283.8
endloop
endfacet
facet normal 0.633 -0.598 0.491
outer loop
vertex 141.4 -38.4 275.1
vertex 116.7 -43.6 300.6
vertex 139.5 -43.7 271.1
endloop
endfacet
facet normal 0.711 -0.429 0.557
outer loop
vertex 109 -53.1 261.5
vertex 96 -45.7 283.8
vertex 78.8 -50.7 301.9
endloop
endfacet
facet normal -0.633 0 0.774
outer loop
vertex 52.5 -58.7 280.9
vertex 59.6 -57.8 286.7
vertex 51.8 57.9 280.4
endloop
endfacet
facet normal -0.623 0.001 0.782
outer loop
vertex 59.7 58 286.7
vertex 51.8 57.9 280.4
vertex 59.6 -57.8 286.7
endloop
endfacet
facet normal 0.696 0.361 0.62
outer loop
vertex 87.2 51.4 290.6
vertex 89.4 43.9 292.5
vertex 104.5 44 275.5
endloop
endfacet
facet normal -0.337 0.848 0.409
outer loop
vertex 51.8 57.9 280.4
vertex 59.7 58 286.7
vertex 36 59 265.1
endloop
endfacet
facet normal 0.278 -0.934 0.225
outer loop
vertex 75.1 -56.4 297.5
vertex 69.4 -58.8 294.6
vertex 103.1 -58.7 253.4
endloop
endfacet
facet normal 0.006 -1 0.005
outer loop
vertex 114.1 -43.8 265.9
vertex 116.7 -43.6 300.6
vertex 89.4 -43.8 292.5
endloop
endfacet
facet normal 0.672 -0.495 0.55
outer loop
vertex 116.7 -43.6 300.6
vertex 141.4 -38.4 275.1
vertex 134.5 -38.1 283.8
endloop
endfacet
facet normal -0.629 -0.037 0.776
outer loop
vertex 69.4 -58.8 294.6
vertex 59.6 -57.8 286.7
vertex 52.5 -58.7 280.9
endloop
endfacet
facet normal 0.573 0.683 0.452
outer loop
vertex 116.3 43.8 299.8
vertex 128.6 39.3 291
vertex 136.8 43.8 273.8
endloop
endfacet
facet normal 0.781 0.001 0.625
outer loop
vertex 135 39 283
vertex 128.6 39.3 291
vertex 134.5 -38.1 283.8
endloop
endfacet
facet normal 0.007 1 0.012
outer loop
vertex 136.8 43.8 273.8
vertex 104.5 44 275.5
vertex 89.4 43.9 292.5
endloop
endfacet
facet normal 0.003 1 0.002
outer loop
vertex 136.8 43.8 273.8
vertex 89.4 43.9 292.5
vertex 116.3 43.8 299.8
endloop
endfacet
facet normal 0.6 0.631 0.491
outer loop
vertex 100 54 271.6
vertex 76.5 54.5 299.7
vertex 87.2 51.4 290.6
endloop
endfacet
facet normal 0.407 0.853 0.325
outer loop
vertex 76.5 54.5 299.7
vertex 100 54 271.6
vertex 71.8 58.8 294.3
endloop
endfacet
facet normal -0.275 0.898 0.343
outer loop
vertex 71.8 58.8 294.3
vertex 36 59 265.1
vertex 59.7 58 286.7
endloop
endfacet
facet normal 0.733 -0.284 0.618
outer loop
vertex 96 -45.7 283.8
vertex 89.4 -43.8 292.5
vertex 78.8 -50.7 301.9
endloop
endfacet
facet normal -0.63 0.001 0.776
outer loop
vertex 59.6 -57.8 286.7
vertex 66.6 58 292.3
vertex 59.7 58 286.7
endloop
endfacet
facet normal 0.003 -1 0.014
outer loop
vertex 89.4 -43.8 292.5
vertex 116.7 -43.6 300.6
vertex 83.5 -43.7 300.7
endloop
endfacet
facet normal 0.78 0.001 0.626
outer loop
vertex 134.5 -38.1 283.8
vertex 128.6 39.3 291
vertex 124.3 -37.7 296.5
endloop
endfacet
facet normal -0.628 0 0.779
outer loop
vertex 59.6 -57.8 286.7
vertex 69.4 -58.8 294.6
vertex 66.6 58 292.3
endloop
endfacet
facet normal -0.265 0.907 0.327
outer loop
vertex 59.7 58 286.7
vertex 66.6 58 292.3
vertex 71.8 58.8 294.3
endloop
endfacet
facet normal -0.586 0.002 0.81
outer loop
vertex 75.8 -46.6 299.2
vertex 66.6 58 292.3
vertex 69.4 -58.8 294.6
endloop
endfacet
facet normal 0.641 -0.596 0.484
outer loop
vertex 134.5 -38.1 283.8
vertex 117.9 -39.3 304.3
vertex 116.7 -43.6 300.6
endloop
endfacet
facet normal 0.785 0 0.62
outer loop
vertex 124.3 -37.7 296.5
vertex 128.6 39.3 291
vertex 118.8 38.9 303.4
endloop
endfacet
facet normal 0.778 -0.057 0.626
outer loop
vertex 117.9 -39.3 304.3
vertex 134.5 -38.1 283.8
vertex 124.3 -37.7 296.5
endloop
endfacet
facet normal -0.599 0 0.801
outer loop
vertex 75.8 -46.6 299.2
vertex 76.5 54.5 299.7
vertex 66.6 58 292.3
endloop
endfacet
facet normal 0.584 0.653 0.483
outer loop
vertex 118.8 38.9 303.4
vertex 128.6 39.3 291
vertex 116.3 43.8 299.8
endloop
endfacet
facet normal -0.002 1 0.021
outer loop
vertex 89.4 43.9 292.5
vertex 82.8 43.7 301.6
vertex 116.3 43.8 299.8
endloop
endfacet
facet normal -0.373 0.54 0.755
outer loop
vertex 76.5 54.5 299.7
vertex 71.8 58.8 294.3
vertex 66.6 58 292.3
endloop
endfacet
facet normal -0.211 -0.508 0.835
outer loop
vertex 78.8 -50.7 301.9
vertex 69.4 -58.8 294.6
vertex 75.1 -56.4 297.5
endloop
endfacet
facet normal -0.635 0.043 0.771
outer loop
vertex 75.8 -46.6 299.2
vertex 69.4 -58.8 294.6
vertex 78.8 -50.7 301.9
endloop
endfacet
facet normal 0.74 -0.405 0.537
outer loop
vertex 89.4 -43.8 292.5
vertex 83.5 -43.7 300.7
vertex 78.8 -50.7 301.9
endloop
endfacet
facet normal 0.751 0.36 0.553
outer loop
vertex 82.8 43.7 301.6
vertex 89.4 43.9 292.5
vertex 87.2 51.4 290.6
endloop
endfacet
facet normal 0.645 0.481 0.594
outer loop
vertex 87.2 51.4 290.6
vertex 76.5 54.5 299.7
vertex 82.8 43.7 301.6
endloop
endfacet
facet normal -0.669 0 0.743
outer loop
vertex 79.7 41 302.7
vertex 75.8 -46.6 299.2
vertex 78.8 -50.7 301.9
endloop
endfacet
facet normal -0.681 0.001 0.732
outer loop
vertex 76.5 54.5 299.7
vertex 75.8 -46.6 299.2
vertex 79.7 41 302.7
endloop
endfacet
facet normal 0.004 -0.714 0.7
outer loop
vertex 116.7 -43.6 300.6
vertex 107.1 -41.6 302.7
vertex 83.5 -43.7 300.7
endloop
endfacet
facet normal 0.773 -0.002 0.634
outer loop
vertex 124.3 -37.7 296.5
vertex 118.8 38.9 303.4
vertex 117.9 -39.3 304.3
endloop
endfacet
facet normal 0.031 0.789 0.613
outer loop
vertex 116.3 43.8 299.8
vertex 82.8 43.7 301.6
vertex 107.2 41.9 302.7
endloop
endfacet
facet normal 0.006 0.828 0.561
outer loop
vertex 112.7 40.1 305.3
vertex 116.3 43.8 299.8
vertex 107.2 41.9 302.7
endloop
endfacet
facet normal 0.462 -0.161 0.872
outer loop
vertex 78.8 -50.7 301.9
vertex 83.5 -43.7 300.7
vertex 80.7 -40.9 302.7
endloop
endfacet
facet normal -0.016 -0.592 0.806
outer loop
vertex 80.7 -40.9 302.7
vertex 83.5 -43.7 300.7
vertex 107.1 -41.6 302.7
endloop
endfacet
facet normal 0.028 -0.656 0.754
outer loop
vertex 107.1 -41.6 302.7
vertex 116.7 -43.6 300.6
vertex 117.9 -39.3 304.3
endloop
endfacet
facet normal -0.027 -0.482 0.876
outer loop
vertex 111.8 -37.5 305.1
vertex 107.1 -41.6 302.7
vertex 117.9 -39.3 304.3
endloop
endfacet
facet normal 0 0 1
outer loop
vertex 107.1 -41.6 302.7
vertex 107.2 41.9 302.7
vertex 80.7 -40.9 302.7
endloop
endfacet
facet normal -0.368 -0.004 0.93
outer loop
vertex 80.7 -40.9 302.7
vertex 79.7 41 302.7
vertex 78.8 -50.7 301.9
endloop
endfacet
facet normal 0 0 1
outer loop
vertex 107.2 41.9 302.7
vertex 79.7 41 302.7
vertex 80.7 -40.9 302.7
endloop
endfacet
facet normal -0.013 0.39 0.921
outer loop
vertex 107.2 41.9 302.7
vertex 82.8 43.7 301.6
vertex 79.7 41 302.7
endloop
endfacet
facet normal 0.338 0.663 0.668
outer loop
vertex 118.8 38.9 303.4
vertex 116.3 43.8 299.8
vertex 112.7 40.1 305.3
endloop
endfacet
facet normal 0.129 0.244 0.961
outer loop
vertex 79.7 41 302.7
vertex 82.8 43.7 301.6
vertex 76.5 54.5 299.7
endloop
endfacet
facet normal -0.455 0.001 0.89
outer loop
vertex 111.8 -37.5 305.1
vertex 107.2 41.9 302.7
vertex 107.1 -41.6 302.7
endloop
endfacet
facet normal -0.427 0.003 0.904
outer loop
vertex 112.7 40.1 305.3
vertex 107.2 41.9 302.7
vertex 111.8 -37.5 305.1
endloop
endfacet
facet normal 0.129 -0.004 0.992
outer loop
vertex 117.9 -39.3 304.3
vertex 112.7 40.1 305.3
vertex 111.8 -37.5 305.1
endloop
endfacet
facet normal 0.299 0.008 0.954
outer loop
vertex 117.9 -39.3 304.3
vertex 118.8 38.9 303.4
vertex 112.7 40.1 305.3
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
facet normal 0.002 -0.772 -0.635
outer loop
vertex -13.4 -62.9 1.7
vertex -33.6 -62.2 0.8
vertex 34 -61.9 0.6
endloop
endfacet
facet normal -0.251 -0.634 -0.731
outer loop
vertex -40.8 -60.5 1.8
vertex -42.9 -58.4 0.7
vertex -33.6 -62.2 0.8
endloop
endfacet
facet normal -0.003 -0.033 -0.999
outer loop
vertex 34 -61.9 0.6
vertex -33.6 -62.2 0.8
vertex -42.9 -58.4 0.7
endloop
endfacet
facet normal -0.305 -0.663 -0.683
outer loop
vertex -46 -57.9 1.6
vertex -42.9 -58.4 0.7
vertex -40.8 -60.5 1.8
endloop
endfacet
facet normal 0.135 -0.423 -0.896
outer loop
vertex 47.5 -57.8 0.7
vertex 39.9 -61.5 1.3
vertex 34 -61.9 0.6
endloop
endfacet
facet normal 0 0.025 -1
outer loop
vertex 47.5 -57.8 0.7
vertex 34 -61.9 0.6
vertex -42.9 -58.4 0.7
endloop
endfacet
facet normal -0.315 -0.455 -0.833
outer loop
vertex -51.1 -54 1.4
vertex -42.9 -58.4 0.7
vertex -46 -57.9 1.6
endloop
endfacet
facet normal -0.254 -0.329 -0.909
outer loop
vertex -42.9 -58.4 0.7
vertex -51.1 -54 1.4
vertex -53 -50.6 0.7
endloop
endfacet
facet normal 0.473 -0.473 -0.743
outer loop
vertex 54.4 -52 1.4
vertex 51.7 -54.7 1.4
vertex 47.5 -57.8 0.7
endloop
endfacet
facet normal -0.413 -0.4 -0.818
outer loop
vertex -53 -50.6 0.7
vertex -51.1 -54 1.4
vertex -54.1 -51.1 1.5
endloop
endfacet
facet normal 0.393 -0.366 -0.844
outer loop
vertex 54.4 -52 1.4
vertex 47.5 -57.8 0.7
vertex 57.2 -48.3 1.1
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex 47.5 -57.8 0.7
vertex -42.9 -58.4 0.7
vertex -53 -50.6 0.7
endloop
endfacet
facet normal 0.293 -0.261 -0.92
outer loop
vertex 57.2 -48.3 1.1
vertex 47.5 -57.8 0.7
vertex 59.5 -44.3 0.7
endloop
endfacet
facet normal -0.452 -0.331 -0.828
outer loop
vertex -54.1 -51.1 1.5
vertex -60.2 -40.5 0.6
vertex -53 -50.6 0.7
endloop
endfacet
facet normal -0.042 0.037 -0.998
outer loop
vertex 59.5 -44.3 0.7
vertex 47.5 -57.8 0.7
vertex 55.6 -46 0.8
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex 47.5 -57.8 0.7
vertex -53 -50.6 0.7
vertex 56.8 52.8 0.7
endloop
endfacet
facet normal 0.014 -0.001 -1
outer loop
vertex 55.6 -46 0.8
vertex 47.5 -57.8 0.7
vertex 56.8 52.8 0.7
endloop
endfacet
facet normal 0.709 -0.153 -0.688
outer loop
vertex 61.3 -40 1.6
vertex 59.5 -44.3 0.7
vertex 62.3 -31.3 0.7
endloop
endfacet
facet normal 0.631 -0.151 -0.761
outer loop
vertex 62.5 -35.5 1.7
vertex 61.3 -40 1.6
vertex 62.3 -31.3 0.7
endloop
endfacet
facet normal -0.798 -0.206 -0.566
outer loop
vertex -60.2 -40.5 0.6
vertex -60.8 -40.1 1.3
vertex -62.4 -32.8 0.9
endloop
endfacet
facet normal -0.001 0.001 -1
outer loop
vertex 56.8 52.8 0.7
vertex -53 -50.6 0.7
vertex -57.6 57.9 0.8
endloop
endfacet
facet normal -0.025 -0.001 -1
outer loop
vertex 59.5 -44.3 0.7
vertex 55.6 -46 0.8
vertex 56.8 52.8 0.7
endloop
endfacet
facet normal 0.016 0.002 -1
outer loop
vertex -53 -50.6 0.7
vertex -60.2 -40.5 0.6
vertex -57.6 57.9 0.8
endloop
endfacet
facet normal 0.672 0.001 -0.741
outer loop
vertex 62.2 41.7 0.7
vertex 63.4 -29.5 1.7
vertex 62.3 -31.3 0.7
endloop
endfacet
facet normal 0.71 0.002 -0.705
outer loop
vertex 63.5 38.5 2
vertex 63.4 -29.5 1.7
vertex 62.2 41.7 0.7
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex 62.3 -31.3 0.7
vertex 59.5 -44.3 0.7
vertex 62.2 41.7 0.7
endloop
endfacet
facet normal 0 0 -1
outer loop
vertex 59.5 -44.3 0.7
vertex 56.8 52.8 0.7
vertex 62.2 41.7 0.7
endloop
endfacet
facet normal -0.796 0.003 -0.605
outer loop
vertex -62.9 51.7 2
vertex -61.9 55 0.7
vertex -62.4 -32.8 0.9
endloop
endfacet
facet normal -0.14 -0.001 -0.99
outer loop
vertex -60.2 -40.5 0.6
vertex -62.4 -32.8 0.9
vertex -61.9 55 0.7
endloop
endfacet
facet normal 0.022 0.001 -1
outer loop
vertex -57.6 57.9 0.8
vertex -60.2 -40.5 0.6
vertex -61.9 55 0.7
endloop
endfacet
facet normal 0.467 0.209 -0.859
outer loop
vertex 58.7 52.4 1.4
vertex 62.2 45.4 1.6
vertex 62.2 41.7 0.7
endloop
endfacet
facet normal 0.373 0.182 -0.91
outer loop
vertex 58.7 52.4 1.4
vertex 62.2 41.7 0.7
vertex 56.8 52.8 0.7
endloop
endfacet
facet normal -0.001 -0.001 -1
outer loop
vertex 56.8 52.8 0.7
vertex -57.6 57.9 0.8
vertex 46.5 60.3 0.7
endloop
endfacet
facet normal 0.39 0.39 -0.834
outer loop
vertex 58.7 52.4 1.4
vertex 56.8 52.8 0.7
vertex 52.8 58.5 1.5
endloop
endfacet
facet normal 0.178 -0.23 -0.957
outer loop
vertex -57.6 57.9 0.8
vertex -61.9 55 0.7
vertex -53.1 62.2 0.6
endloop
endfacet
facet normal 0.197 0.27 -0.942
outer loop
vertex 52.8 58.5 1.5
vertex 56.8 52.8 0.7
vertex 46.5 60.3 0.7
endloop
endfacet
facet normal -0.348 0.413 -0.842
outer loop
vertex -59.2 58.9 1.5
vertex -53.1 62.2 0.6
vertex -61.9 55 0.7
endloop
endfacet
facet normal 0.234 0.432 -0.871
outer loop
vertex 52.8 58.5 1.5
vertex 46.5 60.3 0.7
vertex 45.6 62.2 1.4
endloop
endfacet
facet normal 0 -0.047 -0.999
outer loop
vertex 46.5 60.3 0.7
vertex -57.6 57.9 0.8
vertex -53.1 62.2 0.6
endloop
endfacet
facet normal -0.471 0.74 -0.481
outer loop
vertex -59.2 58.9 1.5
vertex -55 61.9 2
vertex -53.1 62.2 0.6
endloop
endfacet
facet normal 0.005 0.234 -0.972
outer loop
vertex 38.5 63.4 1.4
vertex 46.5 60.3 0.7
vertex -53.1 62.2 0.6
endloop
endfacet
facet normal 0.063 0.371 -0.926
outer loop
vertex 45.6 62.2 1.4
vertex 46.5 60.3 0.7
vertex 38.5 63.4 1.4
endloop
endfacet
facet normal -0.003 0.712 -0.702
outer loop
vertex 38.5 63.4 1.4
vertex -53.1 62.2 0.6
vertex -49.1 63.4 1.8
endloop
endfacet
facet normal -0.014 -0.918 -0.396
outer loop
vertex -33.6 -62.2 0.8
vertex -13.4 -62.9 1.7
vertex -32.9 -62.9 2.4
endloop
endfacet
facet normal 0.001 -0.993 -0.122
outer loop
vertex -13.4 -62.9 1.7
vertex 33.4 -62.9 2.2
vertex 4.1 -63 2.7
endloop
endfacet
facet normal 0.006 -0.849 -0.528
outer loop
vertex 34 -61.9 0.6
vertex 33.4 -62.9 2.2
vertex -13.4 -62.9 1.7
endloop
endfacet
facet normal 0.117 -0.861 -0.494
outer loop
vertex 33.4 -62.9 2.2
vertex 34 -61.9 0.6
vertex 39.9 -61.5 1.3
endloop
endfacet
facet normal -0.731 -0.463 -0.5
outer loop
vertex -60.2 -40.5 0.6
vertex -54.1 -51.1 1.5
vertex -58.2 -45.6 2.4
endloop
endfacet
facet normal -0.886 -0.217 -0.409
outer loop
vertex -60.8 -40.1 1.3
vertex -63 -32.8 2.2
vertex -62.4 -32.8 0.9
endloop
endfacet
facet normal 0.764 -0.115 -0.634
outer loop
vertex 62.3 -31.3 0.7
vertex 63.4 -29.5 1.7
vertex 62.5 -35.5 1.7
endloop
endfacet
facet normal -0.908 0 -0.419
outer loop
vertex -63 -32.8 2.2
vertex -62.9 51.7 2
vertex -62.4 -32.8 0.9
endloop
endfacet
facet normal 0.841 0.128 -0.526
outer loop
vertex 63.5 38.5 2
vertex 62.2 41.7 0.7
vertex 62.2 45.4 1.6
endloop
endfacet
facet normal -0.248 0.96 -0.132
outer loop
vertex -53.1 62.2 0.6
vertex -55 61.9 2
vertex -49.1 63.4 1.8
endloop
endfacet
facet normal -0.258 -0.922 -0.29
outer loop
vertex -33.6 -62.2 0.8
vertex -32.9 -62.9 2.4
vertex -40.8 -60.5 1.8
endloop
endfacet
facet normal -0.788 -0.455 -0.415
outer loop
vertex -60.2 -40.5 0.6
vertex -58.2 -45.6 2.4
vertex -60.8 -40.1 1.3
endloop
endfacet
facet normal 0.981 0.188 0.055
outer loop
vertex 63.5 38.5 2
vertex 62.2 45.4 1.6
vertex 63.3 38.4 5.9
endloop
endfacet
facet normal 0.457 0.887 -0.072
outer loop
vertex 45.6 62.2 1.4
vertex 51.1 59.7 5.5
vertex 52.8 58.5 1.5
endloop
endfacet
facet normal 0.001 -1 0.021
outer loop
vertex -13.4 -62.9 1.7
vertex -20.7 -62.8 6.8
vertex -32.9 -62.9 2.4
endloop
endfacet
facet normal -0.009 -0.998 0.066
outer loop
vertex 4.1 -63 2.7
vertex -8.3 -62.6 7
vertex -13.4 -62.9 1.7
endloop
endfacet
facet normal -0.956 -0.291 0.027
outer loop
vertex -60.8 -40.1 1.3
vertex -62.9 -32.8 5.8
vertex -63 -32.8 2.2
endloop
endfacet
facet normal 0.988 -0.148 0.03
outer loop
vertex 63.3 -29.2 6.5
vertex 62.5 -35.5 1.7
vertex 63.4 -29.5 1.7
endloop
endfacet
facet normal -1 0.001 0.028
outer loop
vertex -62.9 -32.8 5.8
vertex -62.9 51.7 2
vertex -63 -32.8 2.2
endloop
endfacet
facet normal 0.903 0.429 -0.002
outer loop
vertex 58.6 53 4.6
vertex 62.5 44.8 8.2
vertex 62.2 45.4 1.6
endloop
endfacet
facet normal 0.894 0.445 -0.056
outer loop
vertex 62.2 45.4 1.6
vertex 58.7 52.4 1.4
vertex 58.6 53 4.6
endloop
endfacet
facet normal 0.714 0.692 -0.107
outer loop
vertex 58.6 53 4.6
vertex 58.7 52.4 1.4
vertex 52.8 58.5 1.5
endloop
endfacet
facet normal 0.669 0.741 0.062
outer loop
vertex 52.8 58.5 1.5
vertex 51.1 59.7 5.5
vertex 58.6 53 4.6
endloop
endfacet
facet normal 0.429 0.903 -0.026
outer loop
vertex 46 62.2 8.1
vertex 51.1 59.7 5.5
vertex 45.6 62.2 1.4
endloop
endfacet
facet normal 0.167 0.986 -0.01
outer loop
vertex 45.6 62.2 1.4
vertex 38.5 63.4 1.4
vertex 46 62.2 8.1
endloop
endfacet
facet normal -0.014 -0.961 0.277
outer loop
vertex 4.1 -63 2.7
vertex 3.6 -62.3 5.1
vertex -3.3 -62.2 5.1
endloop
endfacet
facet normal 0.004 -0.999 0.038
outer loop
vertex 4.1 -63 2.7
vertex 33.4 -62.9 2.2
vertex 16.1 -62.8 6.7
endloop
endfacet
facet normal 1 -0.002 0.021
outer loop
vertex 63.4 -29.5 1.7
vertex 63.5 38.5 2
vertex 63.3 -29.2 6.5
endloop
endfacet
facet normal 0.999 0 0.051
outer loop
vertex 63.3 -29.2 6.5
vertex 63.5 38.5 2
vertex 63.3 38.4 5.9
endloop
endfacet
facet normal 0.99 0.136 -0.033
outer loop
vertex 62.2 45.4 1.6
vertex 62.5 44.8 8.2
vertex 63.3 38.4 5.9
endloop
endfacet
facet normal 0.138 0.99 0.023
outer loop
vertex 38.5 63.4 1.4
vertex 38.5 63.3 5.8
vertex 46 62.2 8.1
endloop
endfacet
facet normal 0 1 0.023
outer loop
vertex 38.5 63.4 1.4
vertex -49.1 63.4 1.8
vertex 38.5 63.3 5.8
endloop
endfacet
facet normal -0.005 -1 0.013
outer loop
vertex -13.4 -62.9 1.7
vertex -12.8 -62.8 9.9
vertex -20.7 -62.8 6.8
endloop
endfacet
facet normal 0.05 -0.999 0.009
outer loop
vertex -13.4 -62.9 1.7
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
facet normal -0.052 -0.978 0.204
outer loop
vertex 3.7 -58.3 5.2
vertex 11.6 -57.8 9.6
vertex -3.7 -57.7 6.2
endloop
endfacet
facet normal -0.236 -0.823 0.517
outer loop
vertex 11.5 -58.4 8.6
vertex 11.6 -57.8 9.6
vertex 3.7 -58.3 5.2
endloop
endfacet
facet normal -0.116 -0.96 0.256
outer loop
vertex 10.9 -62.3 8.4
vertex 3.6 -62.3 5.1
vertex 4.1 -63 2.7
endloop
endfacet
facet normal 0.899 0.279 -0.338
outer loop
vertex 61.2 51.4 10.2
vertex 62.5 44.8 8.2
vertex 58.6 53 4.6
endloop
endfacet
facet normal 0.8 0.562 -0.211
outer loop
vertex 58.6 53 4.6
vertex 57.4 56.7 9.9
vertex 61.2 51.4 10.2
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
facet normal 0.596 0.716 -0.365
outer loop
vertex 51.1 59.7 5.5
vertex 57.4 56.7 9.9
vertex 58.6 53 4.6
endloop
endfacet
facet normal 0.199 0.962 -0.189
outer loop
vertex 38.5 63.3 5.8
vertex 46 63.3 13.7
vertex 46 62.2 8.1
endloop
endfacet
facet normal -0.427 0.805 0.411
outer loop
vertex 4.1 -63 2.7
vertex 16.4 -62.8 15.1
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
facet normal 0.992 0.127 -0.007
outer loop
vertex 63.3 38.4 5.9
vertex 62.5 44.8 8.2
vertex 63.4 38 12.6
endloop
endfacet
facet normal 0.585 0.74 -0.333
outer loop
vertex 57.4 56.7 9.9
vertex 51.1 59.7 5.5
vertex 52.4 61.6 12
endloop
endfacet
facet normal 0.28 0.905 -0.321
outer loop
vertex 51.1 59.7 5.5
vertex 46 62.2 8.1
vertex 52.4 61.6 12
endloop
endfacet
facet normal 0.001 1 -0.005
outer loop
vertex 38.5 63.3 5.8
vertex -49.1 63.4 1.8
vertex 21.5 63.4 19.8
endloop
endfacet
facet normal 0.438 -0.899 -0.003
outer loop
vertex 39.9 -61.5 1.3
vertex 47.5 -57.8 0.7
vertex 40.2 -61.5 48.7
endloop
endfacet
facet normal 0.008 -1 -0.019
outer loop
vertex -12.8 -62.8 9.9
vertex -18.6 -63 18
vertex -20.7 -62.8 6.8
endloop
endfacet
facet normal 0.017 -1 -0.001
outer loop
vertex 16.1 -62.8 6.7
vertex 16.4 -62.8 15.1
vertex 4.1 -63 2.7
endloop
endfacet
facet normal -0.002 -1 -0.019
outer loop
vertex -3.7 -57.7 6.2
vertex 11.6 -57.8 9.6
vertex -14 -57.8 12.7
endloop
endfacet
facet normal 0.013 1 0.009
outer loop
vertex 38.5 63.3 5.8
vertex 21.5 63.4 19.8
vertex 33.3 63.3 13.6
endloop
endfacet
facet normal -0.767 0.085 0.636
outer loop
vertex 11.5 -58.4 8.6
vertex 10.9 -62.3 8.4
vertex 16.4 -62.8 15.1
endloop
endfacet
facet normal -0.695 -0.719 -0.001
outer loop
vertex -51.2 -54 48.8
vertex -54.1 -51.1 1.5
vertex -51.1 -54 1.4
endloop
endfacet
facet normal -1 0 0
outer loop
vertex -62.9 -32.8 5.8
vertex -62.9 52.5 48.8
vertex -62.9 51.7 2
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 38.5 63.3 5.8
vertex 33.3 63.3 13.6
vertex 46 63.3 13.7
endloop
endfacet
facet normal 0.797 -0.603 0
outer loop
vertex 54.4 -52 1.4
vertex 57.2 -48.3 1.1
vertex 57.3 -48.2 48.3
endloop
endfacet
facet normal 1 -0.007 -0.015
outer loop
vertex 63.4 23.9 18.6
vertex 63.3 38.4 5.9
vertex 63.4 38 12.6
endloop
endfacet
facet normal -0.246 0.969 -0.001
outer loop
vertex -55 61.9 2
vertex -49.2 63.4 48.3
vertex -49.1 63.4 1.8
endloop
endfacet
facet normal 0.851 0.005 0.525
outer loop
vertex -12.8 -62.8 9.9
vertex -12.7 -58.6 9.7
vertex -17.2 -58.5 17
endloop
endfacet
facet normal 0.923 -0.386 -0.001
outer loop
vertex 59.5 -44.3 0.7
vertex 61.3 -40 1.6
vertex 61.3 -40.1 48.5
endloop
endfacet
facet normal 1 0 -0.006
outer loop
vertex 63.4 16.1 22.5
vertex 63.3 -29.2 6.5
vertex 63.3 38.4 5.9
endloop
endfacet
facet normal -0.005 -1 0.001
outer loop
vertex 33.4 -62.9 2.2
vertex 22 -62.8 32
vertex 16.1 -62.8 6.7
endloop
endfacet
facet normal -0.447 -0.894 0.001
outer loop
vertex -40.8 -60.5 1.8
vertex -45.9 -57.9 49.2
vertex -46 -57.9 1.6
endloop
endfacet
facet normal 0.722 -0.523 0.452
outer loop
vertex -14 -57.8 12.7
vertex -17.2 -58.5 17
vertex -12.7 -58.6 9.7
endloop
endfacet
facet normal -0.631 -0.636 0.445
outer loop
vertex 16.4 -58.3 15.7
vertex 11.6 -57.8 9.6
vertex 11.5 -58.4 8.6
endloop
endfacet
facet normal 0.707 -0.707 0.001
outer loop
vertex 51.7 -54.7 1.4
vertex 54.4 -52 1.4
vertex 54.5 -51.8 48.9
endloop
endfacet
facet normal -0.802 -0.598 0.002
outer loop
vertex -58.1 -45.6 49.3
vertex -58.2 -45.6 2.4
vertex -54.1 -51.1 1.5
endloop
endfacet
facet normal 0.984 0.016 -0.177
outer loop
vertex 63.4 38 12.6
vertex 62.5 44.8 8.2
vertex 63.7 49.4 15.3
endloop
endfacet
facet normal -0.957 0.289 -0.004
outer loop
vertex -62.3 54.2 41.2
vertex -61.9 55 0.7
vertex -62.9 51.7 2
endloop
endfacet
facet normal 0.712 0.482 -0.511
outer loop
vertex 61.2 51.4 10.2
vertex 57.4 56.7 9.9
vertex 59.9 60 16.5
endloop
endfacet
facet normal -0.581 0.814 -0.001
outer loop
vertex -59.2 58.9 1.5
vertex -55.4 61.7 49
vertex -55 61.9 2
endloop
endfacet
facet normal 0.205 0.96 -0.189
outer loop
vertex 52.4 61.6 12
vertex 46 62.2 8.1
vertex 46 63.3 13.7
endloop
endfacet
facet normal 0.878 0.147 0.455
outer loop
vertex -12.8 -62.8 9.9
vertex -17.2 -58.5 17
vertex -17.2 -61.9 18.1
endloop
endfacet
facet normal -0.82 -0.076 0.567
outer loop
vertex 16.4 -62.8 15.1
vertex 16.4 -58.3 15.7
vertex 11.5 -58.4 8.6
endloop
endfacet
facet normal 0.789 -0.614 0.001
outer loop
vertex 54.4 -52 1.4
vertex 57.3 -48.2 48.3
vertex 54.5 -51.8 48.9
endloop
endfacet
facet normal -0.904 -0.427 0.001
outer loop
vertex -60.8 -40.1 1.3
vertex -58.2 -45.6 2.4
vertex -60.7 -40.2 48.9
endloop
endfacet
facet normal -0.961 -0.277 0.001
outer loop
vertex -60.8 -40.1 1.3
vertex -60.7 -40.2 48.9
vertex -62.9 -32.8 5.8
endloop
endfacet
facet normal 0.901 0.278 -0.333
outer loop
vertex 62.5 44.8 8.2
vertex 61.2 51.4 10.2
vertex 63.7 49.4 15.3
endloop
endfacet
facet normal 0.469 0.706 -0.531
outer loop
vertex 59.9 60 16.5
vertex 57.4 56.7 9.9
vertex 52.4 61.6 12
endloop
endfacet
facet normal 0.555 -0.741 0.379
outer loop
vertex -17.2 -61.9 18.1
vertex -18.6 -63 18
vertex -12.8 -62.8 9.9
endloop
endfacet
facet normal -0.291 -0.957 -0.002
outer loop
vertex -40.8 -60.5 1.8
vertex -32.9 -62.9 2.4
vertex -40.1 -60.8 49
endloop
endfacet
facet normal 0.867 -0.499 -0.001
outer loop
vertex 57.3 -48.2 48.3
vertex 57.2 -48.3 1.1
vertex 59.5 -44.3 0.7
endloop
endfacet
facet normal 1 -0.002 0
outer loop
vertex 63.3 -29.2 6.5
vertex 63.4 16.1 22.5
vertex 63.4 17.7 47.5
endloop
endfacet
facet normal 1 -0.009 -0.018
outer loop
vertex 63.4 16.1 22.5
vertex 63.3 38.4 5.9
vertex 63.4 23.9 18.6
endloop
endfacet
facet normal 0.972 0.03 -0.233
outer loop
vertex 63.7 49.4 15.3
vertex 65 43.7 20
vertex 63.4 38 12.6
endloop
endfacet
facet normal 0.909 0.186 -0.373
outer loop
vertex 61.2 51.4 10.2
vertex 62.8 55.8 16.3
vertex 63.7 49.4 15.3
endloop
endfacet
facet normal 0.682 0.496 -0.537
outer loop
vertex 61.2 51.4 10.2
vertex 59.9 60 16.5
vertex 62.8 55.8 16.3
endloop
endfacet
facet normal 0.002 0.964 -0.267
outer loop
vertex 33.3 63.3 13.6
vertex 42.1 65 19.8
vertex 46 63.3 13.7
endloop
endfacet
facet normal 0.498 0.616 -0.611
outer loop
vertex 59.9 60 16.5
vertex 52.4 61.6 12
vertex 61.8 66.1 24.2
endloop
endfacet
facet normal 0.108 0.876 -0.469
outer loop
vertex 46 63.3 13.7
vertex 54.6 66.2 21.1
vertex 52.4 61.6 12
endloop
endfacet
facet normal -0.254 -0.96 0.121
outer loop
vertex 11.6 -57.8 9.6
vertex 16.4 -58.3 15.7
vertex 17.8 -57.8 22.6
endloop
endfacet
facet normal -0.107 0.97 -0.22
outer loop
vertex 33.3 63.3 13.6
vertex 21.5 63.4 19.8
vertex 31.6 65.2 22.8
endloop
endfacet
facet normal -0.041 0.977 -0.209
outer loop
vertex 42.1 65 19.8
vertex 33.3 63.3 13.6
vertex 31.6 65.2 22.8
endloop
endfacet
facet normal 0.01 -1 -0.005
outer loop
vertex -20.7 -62.8 6.8
vertex -16.9 -62.9 32.7
vertex -32.9 -62.9 2.4
endloop
endfacet
facet normal -0.978 -0.027 0.206
outer loop
vertex 16.4 -62.8 15.1
vertex 17.9 -62.2 22.3
vertex 16.4 -58.3 15.7
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 11.6 -57.8 9.6
vertex -12.4 -57.8 34.9
vertex -14 -57.8 12.7
endloop
endfacet
facet normal 0.983 -0.045 -0.178
outer loop
vertex 63.4 38 12.6
vertex 65 43.7 20
vertex 64.7 30.9 21.6
endloop
endfacet
facet normal 0.219 0.848 -0.482
outer loop
vertex 61.8 66.1 24.2
vertex 52.4 61.6 12
vertex 54.6 66.2 21.1
endloop
endfacet
facet normal -0.06 0.951 -0.303
outer loop
vertex 46 63.3 13.7
vertex 42.1 65 19.8
vertex 54.6 66.2 21.1
endloop
endfacet
facet normal 1 0 0
outer loop
vertex 63.4 16.1 22.5
vertex 63.4 23.9 18.6
vertex 63.4 18.4 27.6
endloop
endfacet
facet normal 0.973 -0.09 -0.212
outer loop
vertex 63.4 23.9 18.6
vertex 63.4 38 12.6
vertex 64.7 30.9 21.6
endloop
endfacet
facet normal 0.814 0.2 -0.546
outer loop
vertex 63.7 49.4 15.3
vertex 62.8 55.8 16.3
vertex 68.2 56.5 24.6
endloop
endfacet
facet normal -0.076 -0.997 0.003
outer loop
vertex 16.4 -62.8 15.1
vertex 16.1 -62.8 6.7
vertex 19.3 -63 23.2
endloop
endfacet
facet normal 0.923 -0.097 -0.373
outer loop
vertex 65 43.7 20
vertex 63.7 49.4 15.3
vertex 68.2 56.5 24.6
endloop
endfacet
facet normal 0.631 0.465 -0.621
outer loop
vertex 62.8 55.8 16.3
vertex 59.9 60 16.5
vertex 68.9 62.6 27.6
endloop
endfacet
facet normal 0.282 0.723 -0.631
outer loop
vertex 54.6 66.2 21.1
vertex 61.5 71.8 30.6
vertex 61.8 66.1 24.2
endloop
endfacet
facet normal -0.575 -0.797 0.186
outer loop
vertex 17.9 -62.2 22.3
vertex 16.4 -62.8 15.1
vertex 19.3 -63 23.2
endloop
endfacet
facet normal 0.294 -0.953 -0.069
outer loop
vertex 16.1 -62.8 6.7
vertex 22 -62.8 32
vertex 19.3 -63 23.2
endloop
endfacet
facet normal -0.979 -0.036 0.201
outer loop
vertex 17.9 -62.2 22.3
vertex 17.8 -57.8 22.6
vertex 16.4 -58.3 15.7
endloop
endfacet
facet normal 0.914 -0.071 -0.399
outer loop
vertex 64.7 30.9 21.6
vertex 65 43.7 20
vertex 67 33 26.5
endloop
endfacet
facet normal 0 1 0
outer loop
vertex -49.1 63.4 1.8
vertex -49.2 63.4 48.3
vertex 21.5 63.4 19.8
endloop
endfacet
facet normal -0.05 0.926 -0.375
outer loop
vertex 54.6 66.2 21.1
vertex 42.1 65 19.8
vertex 47.3 66.9 23.8
endloop
endfacet
facet normal -0.324 -0.945 0.044
outer loop
vertex -20.7 -62.8 6.8
vertex -18.6 -63 18
vertex -16.9 -62.9 32.7
endloop
endfacet
facet normal 0.999 0.013 0.04
outer loop
vertex -17.2 -61.9 18.1
vertex -17.2 -58.5 17
vertex -17.5 -62.4 25.7
endloop
endfacet
facet normal 0.234 -0.972 0.016
outer loop
vertex -17.2 -58.5 17
vertex -14 -57.8 12.7
vertex -17.4 -58.4 25.9
endloop
endfacet
facet normal 0.566 0.572 -0.593
outer loop
vertex 59.9 60 16.5
vertex 61.8 66.1 24.2
vertex 68.9 62.6 27.6
endloop
endfacet
facet normal 0.619 -0.785 -0.027
outer loop
vertex -17.5 -62.4 25.7
vertex -18.6 -63 18
vertex -17.2 -61.9 18.1
endloop
endfacet
facet normal 0.999 -0.026 0.023
outer loop
vertex -17.5 -62.4 25.7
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
facet normal 0.818 0.175 -0.547
outer loop
vertex 68.2 56.5 24.6
vertex 62.8 55.8 16.3
vertex 68.9 62.6 27.6
endloop
endfacet
facet normal 0.967 -0.253 -0.001
outer loop
vertex 61.3 -40.1 48.5
vertex 61.3 -40 1.6
vertex 62.4 -35.9 49.6
endloop
endfacet
facet normal 0.966 -0.258 0
outer loop
vertex 61.3 -40 1.6
vertex 62.5 -35.5 1.7
vertex 62.4 -35.9 49.6
endloop
endfacet
facet normal 0.886 -0.056 -0.461
outer loop
vertex 65 43.7 20
vertex 68.2 56.5 24.6
vertex 68.3 41.5 26.6
endloop
endfacet
facet normal 0.032 0.886 -0.463
outer loop
vertex 41.7 69.3 28
vertex 47.3 66.9 23.8
vertex 42.1 65 19.8
endloop
endfacet
facet normal -0.437 -0.892 -0.113
outer loop
vertex 17.9 -62.2 22.3
vertex 19.3 -63 23.2
vertex 17 -62.9 31.3
endloop
endfacet
facet normal 0.87 -0.127 -0.477
outer loop
vertex 65 43.7 20
vertex 68.3 41.5 26.6
vertex 67 33 26.5
endloop
endfacet
facet normal -0.138 0.982 -0.126
outer loop
vertex 31.6 65.2 22.8
vertex 21.5 63.4 19.8
vertex 24.9 65.2 30.1
endloop
endfacet
facet normal -0.116 0.877 -0.466
outer loop
vertex 31.6 65.2 22.8
vertex 41.7 69.3 28
vertex 42.1 65 19.8
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 17.8 -57.8 22.6
vertex 11.3 -57.8 34.9
vertex 11.6 -57.8 9.6
endloop
endfacet
facet normal 0.981 -0.116 -0.155
outer loop
vertex 63.4 23.9 18.6
vertex 64.7 30.9 21.6
vertex 65.3 25.1 29.7
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex -14 -57.8 12.7
vertex -12.4 -57.8 34.9
vertex -15.6 -57.8 30.7
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 11.6 -57.8 9.6
vertex 11.3 -57.8 34.9
vertex -12.4 -57.8 34.9
endloop
endfacet
facet normal -0.557 -0.822 -0.12
outer loop
vertex 17.9 -62.2 22.3
vertex 17 -62.9 31.3
vertex 15.8 -62 30.7
endloop
endfacet
facet normal 0.018 -1 0.017
outer loop
vertex 19.3 -63 23.2
vertex 22 -62.8 32
vertex 17 -62.9 31.3
endloop
endfacet
facet normal -0.97 -0.006 -0.242
outer loop
vertex 17.9 -62.2 22.3
vertex 15.8 -62 30.7
vertex 17.8 -57.8 22.6
endloop
endfacet
facet normal -0.972 0.012 -0.234
outer loop
vertex 15.8 -62 30.7
vertex 15.7 -58.5 31.3
vertex 17.8 -57.8 22.6
endloop
endfacet
facet normal 0.413 0.901 -0.129
outer loop
vertex -17.5 -62.4 25.7
vertex -14.5 -62.7 33.2
vertex -18.6 -63 18
endloop
endfacet
facet normal 0.963 -0.229 -0.14
outer loop
vertex 63.4 18.4 27.6
vertex 63.4 23.9 18.6
vertex 65.3 25.1 29.7
endloop
endfacet
facet normal 0.861 -0.126 -0.493
outer loop
vertex 68.3 41.5 26.6
vertex 69.9 36.4 30.7
vertex 67 33 26.5
endloop
endfacet
facet normal -0.164 0.904 -0.395
outer loop
vertex 41.7 69.3 28
vertex 31.6 65.2 22.8
vertex 34 69 30.5
endloop
endfacet
facet normal -0.073 0.821 -0.566
outer loop
vertex 57.6 73.2 31.6
vertex 47.3 66.9 23.8
vertex 41.7 69.3 28
endloop
endfacet
facet normal -0.115 0.841 -0.528
outer loop
vertex 47.3 66.9 23.8
vertex 57.6 73.2 31.6
vertex 54.6 66.2 21.1
endloop
endfacet
facet normal 0.937 -0.006 -0.35
outer loop
vertex -17.5 -62.4 25.7
vertex -17.4 -58.4 25.9
vertex -15.6 -57.8 30.7
endloop
endfacet
facet normal -0.267 -0.953 -0.141
outer loop
vertex 17.8 -57.8 22.6
vertex 15.7 -58.5 31.3
vertex 11.3 -57.8 34.9
endloop
endfacet
facet normal 0.992 -0.127 0.001
outer loop
vertex 62.5 -35.5 1.7
vertex 63.3 -29.2 6.5
vertex 62.4 -35.9 49.6
endloop
endfacet
facet normal 0.141 0.805 -0.577
outer loop
vertex 61.5 71.8 30.6
vertex 54.6 66.2 21.1
vertex 57.6 73.2 31.6
endloop
endfacet
facet normal 0.798 -0.074 -0.598
outer loop
vertex 68.2 56.5 24.6
vertex 73.2 53.8 31.6
vertex 68.3 41.5 26.6
endloop
endfacet
facet normal 0.566 0.572 -0.594
outer loop
vertex 67.7 69.5 33.1
vertex 68.9 62.6 27.6
vertex 61.8 66.1 24.2
endloop
endfacet
facet normal 0.084 -0.996 -0.003
outer loop
vertex -18.6 -63 18
vertex -14.5 -62.7 33.2
vertex -16.9 -62.9 32.7
endloop
endfacet
facet normal 0.929 0.019 -0.371
outer loop
vertex -14.5 -62.7 33.2
vertex -17.5 -62.4 25.7
vertex -15.6 -57.8 30.7
endloop
endfacet
facet normal -0.707 -0.707 0
outer loop
vertex -51.2 -54 48.8
vertex -53.9 -51.3 48.7
vertex -54.1 -51.1 1.5
endloop
endfacet
facet normal 0.904 -0.312 -0.291
outer loop
vertex 65.3 25.1 29.7
vertex 64.7 30.9 21.6
vertex 67 33 26.5
endloop
endfacet
facet normal 0.817 0.017 -0.577
outer loop
vertex 76.1 60.6 35.9
vertex 73.2 53.8 31.6
vertex 68.2 56.5 24.6
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 21.5 63.4 19.8
vertex -49.2 63.4 48.3
vertex 17.6 63.4 34.5
endloop
endfacet
facet normal -0.009 -1 0
outer loop
vertex 33.4 -62.9 2.2
vertex 33.3 -62.9 48.9
vertex 22 -62.8 32
endloop
endfacet
facet normal 0.763 0.213 -0.611
outer loop
vertex 76.1 60.6 35.9
vertex 68.2 56.5 24.6
vertex 68.9 62.6 27.6
endloop
endfacet
facet normal -0.281 0.957 -0.075
outer loop
vertex 24.9 65.2 30.1
vertex 21.5 63.4 19.8
vertex 17.6 63.4 34.5
endloop
endfacet
facet normal 0.478 0.667 -0.572
outer loop
vertex 67.7 69.5 33.1
vertex 61.8 66.1 24.2
vertex 61.5 71.8 30.6
endloop
endfacet
facet normal -0.212 0.802 -0.558
outer loop
vertex 41.7 75 36.2
vertex 41.7 69.3 28
vertex 34 69 30.5
endloop
endfacet
facet normal 0.78 -0.058 -0.623
outer loop
vertex 73.2 53.8 31.6
vertex 78.1 47.7 38.3
vertex 68.3 41.5 26.6
endloop
endfacet
facet normal 0.88 -0.328 -0.343
outer loop
vertex 65.3 25.1 29.7
vertex 67 33 26.5
vertex 69.4 31.6 34
endloop
endfacet
facet normal 0.88 -0.327 -0.343
outer loop
vertex 69.9 36.4 30.7
vertex 69.4 31.6 34
vertex 67 33 26.5
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex -32.9 -62.9 2.4
vertex -16.9 -62.9 32.7
vertex -32.5 -62.9 48.8
endloop
endfacet
facet normal 0.988 -0.153 -0.002
outer loop
vertex 62.8 -32.9 42.9
vertex 63.3 -29.2 6.5
vertex 63.4 -29.1 48.8
endloop
endfacet
facet normal 1 0 0
outer loop
vertex 63.4 16.1 22.5
vertex 63.4 18.4 27.6
vertex 63.4 17.7 47.5
endloop
endfacet
facet normal 0.656 0.537 -0.53
outer loop
vertex 68.9 62.6 27.6
vertex 67.7 69.5 33.1
vertex 73.4 65.5 36.1
endloop
endfacet
facet normal -0.352 0.878 -0.324
outer loop
vertex 31.6 65.2 22.8
vertex 24.9 65.2 30.1
vertex 34 69 30.5
endloop
endfacet
facet normal 0.789 -0.13 -0.601
outer loop
vertex -14.5 -62.7 33.2
vertex -15.6 -57.8 30.7
vertex -12.4 -57.8 34.9
endloop
endfacet
facet normal 0.964 -0.236 -0.119
outer loop
vertex 63.4 18.4 27.6
vertex 65.3 25.1 29.7
vertex 66.4 24.7 39.4
endloop
endfacet
facet normal 0.801 -0.202 -0.564
outer loop
vertex 78.1 47.7 38.3
vertex 69.9 36.4 30.7
vertex 68.3 41.5 26.6
endloop
endfacet
facet normal -0.95 0.312 -0.005
outer loop
vertex -62.9 51.7 2
vertex -62.9 52.5 48.8
vertex -62.3 54.2 41.2
endloop
endfacet
facet normal -0.822 0.569 -0.002
outer loop
vertex -61.9 55 0.7
vertex -59.8 58.2 49.4
vertex -59.2 58.9 1.5
endloop
endfacet
facet normal -0.304 0.945 -0.118
outer loop
vertex 24.9 65.2 30.1
vertex 17.6 63.4 34.5
vertex 24 65.9 38
endloop
endfacet
facet normal -0.037 0.754 -0.656
outer loop
vertex 41.7 69.3 28
vertex 48.3 76.4 35.8
vertex 57.6 73.2 31.6
endloop
endfacet
facet normal -0.534 -0.663 -0.524
outer loop
vertex 15.7 -58.5 31.3
vertex 9.2 -58.4 37.8
vertex 11.3 -57.8 34.9
endloop
endfacet
facet normal 0.991 -0.132 0
outer loop
vertex 62.4 -35.9 49.6
vertex 63.3 -29.2 6.5
vertex 62.8 -32.9 42.9
endloop
endfacet
facet normal -0.85 0.527 0.002
outer loop
vertex -59.8 58.2 49.4
vertex -61.9 55 0.7
vertex -62.3 54.2 41.2
endloop
endfacet
facet normal 0.475 0.702 -0.531
outer loop
vertex 67.7 69.5 33.1
vertex 61.5 71.8 30.6
vertex 61.7 76.5 37
endloop
endfacet
facet normal -0.009 0.785 -0.619
outer loop
vertex 48.3 76.4 35.8
vertex 56.3 78.7 38.6
vertex 57.6 73.2 31.6
endloop
endfacet
facet normal 0.131 0.791 -0.597
outer loop
vertex 61.5 71.8 30.6
vertex 57.6 73.2 31.6
vertex 56.3 78.7 38.6
endloop
endfacet
facet normal -0.411 -0.817 -0.405
outer loop
vertex 17 -62.9 31.3
vertex 9.1 -62.1 37.7
vertex 15.8 -62 30.7
endloop
endfacet
facet normal -0.72 0.097 -0.687
outer loop
vertex 15.7 -58.5 31.3
vertex 15.8 -62 30.7
vertex 9.1 -62.1 37.7
endloop
endfacet
facet normal -0.607 -0.794 -0.001
outer loop
vertex -51.1 -54 1.4
vertex -46 -57.9 1.6
vertex -51.2 -54 48.8
endloop
endfacet
facet normal 0.873 -0.472 -0.119
outer loop
vertex 66.4 24.7 39.4
vertex 65.3 25.1 29.7
vertex 69.4 31.6 34
endloop
endfacet
facet normal 0.791 0.048 -0.61
outer loop
vertex 73.2 53.8 31.6
vertex 76.1 60.6 35.9
vertex 79.5 55.4 39.9
endloop
endfacet
facet normal -0.622 0.783 0.004
outer loop
vertex -59.2 58.9 1.5
vertex -59.8 58.2 49.4
vertex -55.4 61.7 49
endloop
endfacet
facet normal -0.363 0.896 -0.257
outer loop
vertex 34 69 30.5
vertex 24.9 65.2 30.1
vertex 31.4 71.1 41.5
endloop
endfacet
facet normal 0.019 -1 0.004
outer loop
vertex 17 -62.9 31.3
vertex 22 -62.8 32
vertex 10.4 -63 38.5
endloop
endfacet
facet normal 0.594 -0.804 -0.001
outer loop
vertex 47.5 -57.8 0.7
vertex 51.7 -54.7 1.4
vertex 47.6 -57.8 48.9
endloop
endfacet
facet normal 0.732 0.425 -0.533
outer loop
vertex 68.9 62.6 27.6
vertex 73.4 65.5 36.1
vertex 76.1 60.6 35.9
endloop
endfacet
facet normal -0.374 0.844 -0.383
outer loop
vertex 34 69 30.5
vertex 38.3 75.4 40.4
vertex 41.7 75 36.2
endloop
endfacet
facet normal -0.374 -0.857 -0.355
outer loop
vertex 9.1 -62.1 37.7
vertex 17 -62.9 31.3
vertex 10.4 -63 38.5
endloop
endfacet
facet normal 0.798 -0.02 -0.602
outer loop
vertex 78.1 47.7 38.3
vertex 73.2 53.8 31.6
vertex 79.5 55.4 39.9
endloop
endfacet
facet normal -0.204 0.804 -0.559
outer loop
vertex 41.7 69.3 28
vertex 41.7 75 36.2
vertex 48.3 76.4 35.8
endloop
endfacet
facet normal 0.149 0.795 -0.588
outer loop
vertex 56.3 78.7 38.6
vertex 61.7 76.5 37
vertex 61.5 71.8 30.6
endloop
endfacet
facet normal 0.098 -0.993 -0.071
outer loop
vertex -16.9 -62.9 32.7
vertex -14.5 -62.7 33.2
vertex -7.5 -62.4 38.6
endloop
endfacet
facet normal 0.147 -0.962 0.232
outer loop
vertex 10.4 -63 38.5
vertex 22 -62.8 32
vertex 0 -62.8 45.9
endloop
endfacet
facet normal -0.266 -0.964 0.002
outer loop
vertex -32.9 -62.9 2.4
vertex -32.5 -62.9 48.8
vertex -40.1 -60.8 49
endloop
endfacet
facet normal -0.706 0.038 -0.707
outer loop
vertex 9.2 -58.4 37.8
vertex 15.7 -58.5 31.3
vertex 9.1 -62.1 37.7
endloop
endfacet
facet normal -0.447 -0.894 0.001
outer loop
vertex -45.9 -57.9 49.2
vertex -40.8 -60.5 1.8
vertex -40.1 -60.8 49
endloop
endfacet
facet normal -0.593 -0.805 0.001
outer loop
vertex -46 -57.9 1.6
vertex -45.9 -57.9 49.2
vertex -51.2 -54 48.8
endloop
endfacet
facet normal -0.54 0.794 -0.279
outer loop
vertex 34 69 30.5
vertex 31.4 71.1 41.5
vertex 38.3 75.4 40.4
endloop
endfacet
facet normal 0.59 0.027 -0.807
outer loop
vertex -14.5 -62.7 33.2
vertex -12.4 -57.8 34.9
vertex -6.9 -58.3 38.9
endloop
endfacet
facet normal 0 -1 0
outer loop
vertex 11.3 -57.8 34.9
vertex 0.9 -57.8 40.3
vertex -12.4 -57.8 34.9
endloop
endfacet
facet normal 0.613 -0.79 0.001
outer loop
vertex 51.7 -54.7 1.4
vertex 51.6 -54.7 48.9
vertex 47.6 -57.8 48.9
endloop
endfacet
facet normal -0.805 -0.593 0.001
outer loop
vertex -54.1 -51.1 1.5
vertex -53.9 -51.3 48.7
vertex -58.1 -45.6 49.3
endloop
endfacet
facet normal -1 -0.001 0.003
outer loop
vertex -62.9 -32.8 5.8
vertex -62.8 -32.6 44.8
vertex -62.9 52.5 48.8
endloop
endfacet
facet normal 0.839 -0.365 -0.403
outer loop
vertex 75.3 38 40.5
vertex 69.4 31.6 34
vertex 69.9 36.4 30.7
endloop
endfacet
facet normal 0.573 0.715 -0.4
outer loop
vertex 61.7 76.5 37
vertex 65.5 75.3 40.3
vertex 67.7 69.5 33.1
endloop
endfacet
facet normal 0.611 -0.032 -0.791
outer loop
vertex -7.5 -62.4 38.6
vertex -14.5 -62.7 33.2
vertex -6.9 -58.3 38.9
endloop
endfacet
facet normal 0.447 -0.894 -0.001
outer loop
vertex 47.6 -57.8 48.9
vertex 40.2 -61.5 48.7
vertex 47.5 -57.8 0.7
endloop
endfacet
facet normal -0.901 -0.434 0.002
outer loop
vertex -58.2 -45.6 2.4
vertex -58.1 -45.6 49.3
vertex -60.7 -40.2 48.9
endloop
endfacet
facet normal 0.918 -0.396 0
outer loop
vertex 59.4 -44.5 49.2
vertex 59.5 -44.3 0.7
vertex 61.3 -40.1 48.5
endloop
endfacet
facet normal 0.819 -0.53 -0.222
outer loop
vertex 66.4 24.7 39.4
vertex 69.4 31.6 34
vertex 75.3 38 40.5
endloop
endfacet
facet normal 0.847 -0.338 -0.411
outer loop
vertex 69.9 36.4 30.7
vertex 78.1 47.7 38.3
vertex 75.3 38 40.5
endloop
endfacet
facet normal -0.526 0.84 -0.134
outer loop
vertex 24.9 65.2 30.1
vertex 24 65.9 38
vertex 31.4 71.1 41.5
endloop
endfacet
facet normal 0.647 0.707 -0.286
outer loop
vertex 73.4 65.5 36.1
vertex 67.7 69.5 33.1
vertex 75.3 65.5 40.4
endloop
endfacet
facet normal 0.669 0.665 -0.332
outer loop
vertex 65.5 75.3 40.3
vertex 75.3 65.5 40.4
vertex 67.7 69.5 33.1
endloop
endfacet
facet normal 0.11 -0.956 -0.271
outer loop
vertex -12.4 -57.8 34.9
vertex 0.9 -57.8 40.3
vertex -6.9 -58.3 38.9
endloop
endfacet
facet normal -0.161 -0.937 -0.311
outer loop
vertex 11.3 -57.8 34.9
vertex 9.2 -58.4 37.8
vertex 0.9 -57.8 40.3
endloop
endfacet
facet normal -0.964 -0.264 0.004
outer loop
vertex -60.7 -40.2 48.9
vertex -62.8 -32.6 44.8
vertex -62.9 -32.8 5.8
endloop
endfacet
facet normal 0.871 0.238 -0.431
outer loop
vertex 79.5 55.4 39.9
vertex 76.1 60.6 35.9
vertex 78.6 60.5 40.9
endloop
endfacet
facet normal 0.799 0.456 -0.391
outer loop
vertex 76.1 60.6 35.9
vertex 73.4 65.5 36.1
vertex 78.6 60.5 40.9
endloop
endfacet
facet normal -0.211 0.864 -0.457
outer loop
vertex 48.3 76.4 35.8
vertex 41.7 75 36.2
vertex 47.5 78.9 40.9
endloop
endfacet
facet normal -0.098 0.888 -0.45
outer loop
vertex 56.3 78.7 38.6
vertex 48.3 76.4 35.8
vertex 47.5 78.9 40.9
endloop
endfacet
facet normal -0.04 -0.997 0.059
outer loop
vertex -16.9 -62.9 32.7
vertex -1.2 -63 41.7
vertex 0 -62.8 45.9
endloop
endfacet
facet normal 0.393 0.62 -0.679
outer loop
vertex -7.5 -62.4 38.6
vertex -1.2 -63 41.7
vertex -16.9 -62.9 32.7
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
facet normal 1 0 -0.002
outer loop
vertex 63.4 -29.1 48.8
vertex 63.3 -29.2 6.5
vertex 63.4 17.7 47.5
endloop
endfacet
facet normal -0.318 0.884 -0.342
outer loop
vertex 41.7 75 36.2
vertex 38.3 75.4 40.4
vertex 47.5 78.9 40.9
endloop
endfacet
facet normal 0.148 -0.871 -0.469
outer loop
vertex 0.3 -62.1 40.5
vertex -1.2 -63 41.7
vertex -7.5 -62.4 38.6
endloop
endfacet
facet normal 0.211 -0.978 0
outer loop
vertex 33.4 -62.9 2.2
vertex 39.9 -61.5 1.3
vertex 33.3 -62.9 48.9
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
facet normal 0.87 -0.494 0
outer loop
vertex 59.4 -44.5 49.2
vertex 57.3 -48.2 48.3
vertex 59.5 -44.3 0.7
endloop
endfacet
facet normal 0.913 -0.408 -0.014
outer loop
vertex 63.4 18.4 27.6
vertex 66.4 24.7 39.4
vertex 63.4 17.7 47.5
endloop
endfacet
facet normal 0.95 -0.112 -0.292
outer loop
vertex 79 47.5 41.3
vertex 78.1 47.7 38.3
vertex 79.5 55.4 39.9
endloop
endfacet
facet normal -0.264 0.964 0.002
outer loop
vertex -55 61.9 2
vertex -55.4 61.7 49
vertex -49.2 63.4 48.3
endloop
endfacet
facet normal 0.797 0.491 -0.352
outer loop
vertex 78.6 60.5 40.9
vertex 73.4 65.5 36.1
vertex 75.3 65.5 40.4
endloop
endfacet
facet normal 0.491 0.83 -0.263
outer loop
vertex 65.5 75.3 40.3
vertex 61.7 76.5 37
vertex 60 78.9 41.4
endloop
endfacet
facet normal 0.246 0.888 -0.389
outer loop
vertex 56.3 78.7 38.6
vertex 60 78.9 41.4
vertex 61.7 76.5 37
endloop
endfacet
facet normal -0.203 -0.644 -0.737
outer loop
vertex 10.4 -63 38.5
vertex -1.2 -63 41.7
vertex 0.3 -62.1 40.5
endloop
endfacet
facet normal 0.199 -0.98 -0.001
outer loop
vertex 39.9 -61.5 1.3
vertex 40.2 -61.5 48.7
vertex 33.3 -62.9 48.9
endloop
endfacet
facet normal 0.707 -0.707 0.001
outer loop
vertex 51.7 -54.7 1.4
vertex 54.5 -51.8 48.9
vertex 51.6 -54.7 48.9
endloop
endfacet
facet normal -0.366 0.93 0.005
outer loop
vertex 17.6 63.4 34.5
vertex 17.8 63.4 48.6
vertex 24 65.9 38
endloop
endfacet
facet normal -0.05 0.961 -0.273
outer loop
vertex 47.5 78.9 40.9
vertex 55 79.8 42.7
vertex 56.3 78.7 38.6
endloop
endfacet
facet normal 0.899 -0.326 -0.292
outer loop
vertex 75.3 38 40.5
vertex 78.1 47.7 38.3
vertex 79 47.5 41.3
endloop
endfacet
facet normal 0.116 0.968 -0.223
outer loop
vertex 60 78.9 41.4
vertex 56.3 78.7 38.6
vertex 55 79.8 42.7
endloop
endfacet
facet normal 0.003 -1 0.003
outer loop
vertex -16.9 -62.9 32.7
vertex 0 -62.8 45.9
vertex -32.5 -62.9 48.8
endloop
endfacet
facet normal 0.012 -0.999 0.044
outer loop
vertex 10.4 -63 38.5
vertex 0 -62.8 45.9
vertex -1.2 -63 41.7
endloop
endfacet
facet normal 0.927 -0.376 0.019
outer loop
vertex 63.4 17.7 47.5
vertex 66.4 24.7 39.4
vertex 65.6 23.2 49
endloop
endfacet
facet normal -0.003 -1 -0.004
outer loop
vertex 22 -62.8 32
vertex 33.3 -62.9 48.9
vertex 0 -62.8 45.9
endloop
endfacet
facet normal 0.932 -0.363 0.007
outer loop
vertex 75.3 38 40.5
vertex 79 47.5 41.3
vertex 75.2 37.9 49.2
endloop
endfacet
facet normal 0.835 0.55 -0.007
outer loop
vertex 78.6 60.5 40.9
vertex 75.3 65.5 40.4
vertex 78.8 60.3 49
endloop
endfacet
facet normal 0 1 0
outer loop
vertex 17.6 63.4 34.5
vertex -49.2 63.4 48.3
vertex 17.8 63.4 48.6
endloop
endfacet
facet normal -0.509 0.86 -0.019
outer loop
vertex 24 65.9 38
vertex 22.4 65.2 48.9
vertex 28.3 68.7 49.3
endloop
endfacet
facet normal 0.707 0.707 -0.008
outer loop
vertex 65.5 75.3 40.3
vertex 75.3 65.6 48.9
vertex 75.3 65.5 40.4
endloop
endfacet
facet normal -0.581 0.814 0.019
outer loop
vertex 24 65.9 38
vertex 28.3 68.7 49.3
vertex 31.4 71.1 41.5
endloop
endfacet
facet normal 0.704 0.711 0
outer loop
vertex 65.3 75.5 49
vertex 75.3 65.6 48.9
vertex 65.5 75.3 40.3
endloop
endfacet
facet normal -0.529 0.849 0
outer loop
vertex 35.9 73.9 49.3
vertex 38.3 75.4 40.4
vertex 31.4 71.1 41.5
endloop
endfacet
facet normal 0.547 0.837 -0.007
outer loop
vertex 65.5 75.3 40.3
vertex 60 78.9 41.4
vertex 65.3 75.5 49
endloop
endfacet
facet normal -0.352 0.934 -0.06
outer loop
vertex 38.3 75.4 40.4
vertex 45.6 78.7 48.9
vertex 47.5 78.9 40.9
endloop
endfacet
facet normal -0.119 0.993 -0.002
outer loop
vertex 55 79.8 42.7
vertex 47.5 78.9 40.9
vertex 54.9 79.8 48.4
endloop
endfacet
facet normal 0.998 -0.06 0.02
outer loop
vertex 79 47.5 41.3
vertex 79.5 55.4 39.9
vertex 78.8 46.7 49
endloop
endfacet
facet normal 0.835 0.551 -0.006
outer loop
vertex 75.3 65.6 48.9
vertex 78.8 60.3 49
vertex 75.3 65.5 40.4
endloop
endfacet
facet normal -0.365 0.931 0.006
outer loop
vertex 17.8 63.4 48.6
vertex 22.4 65.2 48.9
vertex 24 65.9 38
endloop
endfacet
facet normal 0.547 0.837 -0.007
outer loop
vertex 65.3 75.5 49
vertex 60 78.9 41.4
vertex 60.4 78.7 48.8
endloop
endfacet
facet normal 0.181 0.983 0.017
outer loop
vertex 60 78.9 41.4
vertex 55 79.8 42.7
vertex 60.4 78.7 48.8
endloop
endfacet
facet normal 0.984 0.178 -0.02
outer loop
vertex 78.6 60.5 40.9
vertex 78.8 60.3 49
vertex 79.5 55.4 39.9
endloop
endfacet
facet normal 0.831 -0.556 0.003
outer loop
vertex 75.2 37.9 49.2
vertex 66.4 24.7 39.4
vertex 75.3 38 40.5
endloop
endfacet
facet normal 0.992 -0.118 -0.037
outer loop
vertex 78.8 46.7 49
vertex 79.5 55.4 39.9
vertex 79.7 54.2 49.2
endloop
endfacet
facet normal 0.196 0.981 0.003
outer loop
vertex 55 79.8 42.7
vertex 54.9 79.8 48.4
vertex 60.4 78.7 48.8
endloop
endfacet
facet normal 0 -0.999 -0.034
outer loop
vertex 0 -62.8 45.9
vertex 33.3 -62.9 48.9
vertex -32.5 -62.9 48.8
endloop
endfacet
facet normal -0.958 -0.286 -0.039
outer loop
vertex -60.7 -40.2 48.9
vertex -63 -32.5 49
vertex -62.8 -32.6 44.8
endloop
endfacet
facet normal 0.989 -0.146 -0.006
outer loop
vertex 62.4 -35.9 49.6
vertex 62.8 -32.9 42.9
vertex 63.4 -29.1 48.8
endloop
endfacet
facet normal -0.999 0.001 -0.048
outer loop
vertex -62.8 -32.6 44.8
vertex -63 -32.5 49
vertex -62.9 52.5 48.8
endloop
endfacet
facet normal 0.925 -0.379 -0.015
outer loop
vertex 75.2 37.9 49.2
vertex 79 47.5 41.3
vertex 78.8 46.7 49
endloop
endfacet
facet normal -0.88 0.474 0.037
outer loop
vertex -62.9 52.5 48.8
vertex -59.8 58.2 49.4
vertex -62.3 54.2 41.2
endloop
endfacet
facet normal 0.989 0.146 -0.002
outer loop
vertex 78.8 60.3 49
vertex 79.7 54.2 49.2
vertex 79.5 55.4 39.9
endloop
endfacet
facet normal -0.442 0.896 0.032
outer loop
vertex 45.6 78.7 48.9
vertex 38.3 75.4 40.4
vertex 35.9 73.9 49.3
endloop
endfacet
facet normal -0.118 0.993 -0.003
outer loop
vertex 47.5 78.9 40.9
vertex 45.6 78.7 48.9
vertex 54.9 79.8 48.4
endloop
endfacet
facet normal 0.837 -0.547 -0.016
outer loop
vertex 66.4 24.7 39.4
vertex 75.2 37.9 49.2
vertex 65.6 23.2 49
endloop
endfacet
facet normal -0.564 0.825 0.03
outer loop
vertex 35.9 73.9 49.3
vertex 31.4 71.1 41.5
vertex 28.3 68.7 49.3
endloop
endfacet
facet normal -0.188 -0.74 0.646
outer loop
vertex -32.5 -62.9 48.8
vertex -33.4 -61.8 49.8
vertex -40.1 -60.8 49
endloop
endfacet
facet normal 0.973 0.006 0.23
outer loop
vertex 63.4 -29.1 48.8
vertex 63.4 17.7 47.5
vertex 63 17.3 49.2
endloop
endfacet
facet normal 0.91 -0.397 0.121
outer loop
vertex 65.6 23.2 49
vertex 63 17.3 49.2
vertex 63.4 17.7 47.5
endloop
endfacet
facet normal -0.39 -0.376 0.84
outer loop
vertex -53.9 -51.3 48.7
vertex -52.4 -50.4 49.8
vertex -58.1 -45.6 49.3
endloop
endfacet
facet normal 0.758 -0.524 0.389
outer loop
vertex 57.3 -48.2 48.3
vertex 59.4 -44.5 49.2
vertex 54.5 -51.8 48.9
endloop
endfacet
facet normal 0.878 -0.323 0.354
outer loop
vertex 59.4 -44.5 49.2
vertex 61.3 -40.1 48.5
vertex 62.4 -35.9 49.6
endloop
endfacet
facet normal -0.713 0.322 0.623
outer loop
vertex -59.8 58.2 49.4
vertex -62.9 52.5 48.8
vertex -61.8 53 49.8
endloop
endfacet
facet normal 0.41 0.287 0.866
outer loop
vertex 78.8 60.3 49
vertex 75.3 65.6 48.9
vertex 76.9 60.6 49.8
endloop
endfacet
facet normal -0.003 0.732 0.681
outer loop
vertex -49.2 63.4 48.3
vertex -50.5 62 49.8
vertex 17.8 63.4 48.6
endloop
endfacet
facet normal -0.3 0.651 0.697
outer loop
vertex 17.8 63.4 48.6
vertex 16.9 61.7 49.8
vertex 22.4 65.2 48.9
endloop
endfacet
facet normal -0.055 0.757 0.651
outer loop
vertex 54.9 79.8 48.4
vertex 45.6 78.7 48.9
vertex 49.4 78.2 49.8
endloop
endfacet
facet normal 0.007 0.646 0.764
outer loop
vertex 49.4 78.2 49.8
vertex 59.3 78.1 49.8
vertex 54.9 79.8 48.4
endloop
endfacet
facet normal 0.115 0.791 0.601
outer loop
vertex 60.4 78.7 48.8
vertex 54.9 79.8 48.4
vertex 59.3 78.1 49.8
endloop
endfacet
facet normal -0.001 -0.673 0.739
outer loop
vertex -32.5 -62.9 48.8
vertex 33.3 -62.9 48.9
vertex -33.4 -61.8 49.8
endloop
endfacet
facet normal 0.003 -0.513 0.858
outer loop
vertex 33.3 -62.9 48.9
vertex 38 -61.2 49.9
vertex -33.4 -61.8 49.8
endloop
endfacet
facet normal 0.182 -0.822 0.54
outer loop
vertex 40.2 -61.5 48.7
vertex 38 -61.2 49.9
vertex 33.3 -62.9 48.9
endloop
endfacet
facet normal 0.3 -0.638 0.709
outer loop
vertex 38 -61.2 49.9
vertex 40.2 -61.5 48.7
vertex 47.6 -57.8 48.9
endloop
endfacet
facet normal -0.167 -0.396 0.903
outer loop
vertex -45.9 -57.9 49.2
vertex -40.1 -60.8 49
vertex -33.4 -61.8 49.8
endloop
endfacet
facet normal -0.001 -0.002 1
outer loop
vertex 38 -61.2 49.9
vertex -40 -57.1 49.8
vertex -33.4 -61.8 49.8
endloop
endfacet
facet normal -0.001 0.014 1
outer loop
vertex 38 -61.2 49.9
vertex 50.7 -53.7 49.8
vertex -40 -57.1 49.8
endloop
endfacet
facet normal -0.098 -0.164 0.982
outer loop
vertex -33.4 -61.8 49.8
vertex -52.4 -50.4 49.8
vertex -45.9 -57.9 49.2
endloop
endfacet
facet normal 0.224 -0.368 0.903
outer loop
vertex 47.6 -57.8 48.9
vertex 50.7 -53.7 49.8
vertex 38 -61.2 49.9
endloop
endfacet
facet normal 0 0 1
outer loop
vertex -40 -57.1 49.8
vertex -52.4 -50.4 49.8
vertex -33.4 -61.8 49.8
endloop
endfacet
facet normal 0.341 -0.44 0.83
outer loop
vertex 47.6 -57.8 48.9
vertex 51.6 -54.7 48.9
vertex 50.7 -53.7 49.8
endloop
endfacet
facet normal -0.325 -0.352 0.878
outer loop
vertex -51.2 -54 48.8
vertex -45.9 -57.9 49.2
vertex -52.4 -50.4 49.8
endloop
endfacet
facet normal -0.397 -0.366 0.841
outer loop
vertex -53.9 -51.3 48.7
vertex -51.2 -54 48.8
vertex -52.4 -50.4 49.8
endloop
endfacet
facet normal 0.394 -0.394 0.831
outer loop
vertex 51.6 -54.7 48.9
vertex 54.5 -51.8 48.9
vertex 50.7 -53.7 49.8
endloop
endfacet
facet normal 0.348 -0.27 0.898
outer loop
vertex 54.5 -51.8 48.9
vertex 59.4 -44.5 49.2
vertex 50.7 -53.7 49.8
endloop
endfacet
facet normal 0.252 -0.176 0.952
outer loop
vertex 59.4 -44.5 49.2
vertex 59.3 -41.4 49.8
vertex 50.7 -53.7 49.8
endloop
endfacet
facet normal 0 0 1
outer loop
vertex 50.7 -53.7 49.8
vertex 61.8 19.5 49.8
vertex -40 -57.1 49.8
endloop
endfacet
facet normal 0 0 1
outer loop
vertex 59.3 -41.4 49.8
vertex 61.8 19.5 49.8
vertex 50.7 -53.7 49.8
endloop
endfacet
facet normal 0.355 -0.167 0.92
outer loop
vertex 59.4 -44.5 49.2
vertex 62.4 -35.9 49.6
vertex 59.3 -41.4 49.8
endloop
endfacet
facet normal 0 0 1
outer loop
vertex -40 -57.1 49.8
vertex -60.8 -34.1 49.8
vertex -52.4 -50.4 49.8
endloop
endfacet
facet normal 0 0 1
outer loop
vertex -40 -57.1 49.8
vertex 61.8 19.5 49.8
vertex -60.8 -34.1 49.8
endloop
endfacet
facet normal -0.426 -0.139 0.894
outer loop
vertex -60.7 -40.2 48.9
vertex -58.1 -45.6 49.3
vertex -63 -32.5 49
endloop
endfacet
facet normal -0.426 -0.139 0.894
outer loop
vertex -58.1 -45.6 49.3
vertex -60.8 -34.1 49.8
vertex -63 -32.5 49
endloop
endfacet
facet normal -0.153 -0.079 0.985
outer loop
vertex -52.4 -50.4 49.8
vertex -60.8 -34.1 49.8
vertex -58.1 -45.6 49.3
endloop
endfacet
facet normal -0.344 -0.004 0.939
outer loop
vertex -60.8 -34.1 49.8
vertex -61.8 53 49.8
vertex -63 -32.5 49
endloop
endfacet
facet normal -0.027 0.002 1
outer loop
vertex -54 53.9 49.8
vertex -57.5 56.1 49.7
vertex -60.8 -34.1 49.8
endloop
endfacet
facet normal 0.609 0.004 0.793
outer loop
vertex 62.4 -35.9 49.6
vertex 63.4 -29.1 48.8
vertex 61.8 19.5 49.8
endloop
endfacet
facet normal 0.441 -0.004 0.897
outer loop
vertex 63.4 -29.1 48.8
vertex 63 17.3 49.2
vertex 61.8 19.5 49.8
endloop
endfacet
facet normal 0.069 -0.003 0.998
outer loop
vertex 62.4 -35.9 49.6
vertex 61.8 19.5 49.8
vertex 59.3 -41.4 49.8
endloop
endfacet
facet normal -0.673 0.003 0.739
outer loop
vertex -63 -32.5 49
vertex -61.8 53 49.8
vertex -62.9 52.5 48.8
endloop
endfacet
facet normal 0.295 -0.098 0.95
outer loop
vertex 63 17.3 49.2
vertex 65.6 23.2 49
vertex 61.8 19.5 49.8
endloop
endfacet
facet normal 0 0 1
outer loop
vertex 61.8 19.5 49.8
vertex 76.9 60.6 49.8
vertex -60.8 -34.1 49.8
endloop
endfacet
facet normal 0.494 -0.333 0.803
outer loop
vertex 65.6 23.2 49
vertex 75.2 37.9 49.2
vertex 61.8 19.5 49.8
endloop
endfacet
facet normal 0 0 1
outer loop
vertex 61.8 19.5 49.8
vertex 76.7 43.7 49.8
vertex 76.9 60.6 49.8
endloop
endfacet
facet normal 0.274 -0.169 0.947
outer loop
vertex 75.2 37.9 49.2
vertex 76.7 43.7 49.8
vertex 61.8 19.5 49.8
endloop
endfacet
facet normal 0.624 -0.238 0.744
outer loop
vertex 75.2 37.9 49.2
vertex 78.8 46.7 49
vertex 76.7 43.7 49.8
endloop
endfacet
facet normal 0.023 0 1
outer loop
vertex -60.8 -34.1 49.8
vertex -57.5 56.1 49.7
vertex -61.8 53 49.8
endloop
endfacet
facet normal 0.45 -0.078 0.89
outer loop
vertex 78.8 46.7 49
vertex 79.7 54.2 49.2
vertex 76.7 43.7 49.8
endloop
endfacet
facet normal 0 0 1
outer loop
vertex 76.9 60.6 49.8
vertex -54 53.9 49.8
vertex -60.8 -34.1 49.8
endloop
endfacet
facet normal 0.204 -0.002 0.979
outer loop
vertex 79.7 54.2 49.2
vertex 76.9 60.6 49.8
vertex 76.7 43.7 49.8
endloop
endfacet
facet normal 0 0 1
outer loop
vertex 76.9 60.6 49.8
vertex 19.1 60.4 49.8
vertex -54 53.9 49.8
endloop
endfacet
facet normal 0.228 -0.287 0.931
outer loop
vertex -57.5 56.1 49.7
vertex -50.5 62 49.8
vertex -61.8 53 49.8
endloop
endfacet
facet normal -0.004 0.04 0.999
outer loop
vertex 19.1 60.4 49.8
vertex -57.5 56.1 49.7
vertex -54 53.9 49.8
endloop
endfacet
facet normal 0.398 0.089 0.913
outer loop
vertex 78.8 60.3 49
vertex 76.9 60.6 49.8
vertex 79.7 54.2 49.2
endloop
endfacet
facet normal -0.087 0.11 0.99
outer loop
vertex -50.5 62 49.8
vertex -59.8 58.2 49.4
vertex -61.8 53 49.8
endloop
endfacet
facet normal 0 -0.016 1
outer loop
vertex 19.1 60.4 49.8
vertex -50.5 62 49.8
vertex -57.5 56.1 49.7
endloop
endfacet
facet normal 0 0 1
outer loop
vertex 16.9 61.7 49.8
vertex -50.5 62 49.8
vertex 19.1 60.4 49.8
endloop
endfacet
facet normal -0.172 0.322 0.931
outer loop
vertex -50.5 62 49.8
vertex -55.4 61.7 49
vertex -59.8 58.2 49.4
endloop
endfacet
facet normal -0.147 0.783 0.604
outer loop
vertex -49.2 63.4 48.3
vertex -55.4 61.7 49
vertex -50.5 62 49.8
endloop
endfacet
facet normal 0.003 0.576 0.818
outer loop
vertex 17.8 63.4 48.6
vertex -50.5 62 49.8
vertex 16.9 61.7 49.8
endloop
endfacet
facet normal -0.512 0.845 0.157
outer loop
vertex 28.3 68.7 49.3
vertex 22.4 65.2 48.9
vertex 16.9 61.7 49.8
endloop
endfacet
facet normal 0.341 0.271 0.9
outer loop
vertex 76.9 60.6 49.8
vertex 75.3 65.6 48.9
vertex 69.4 69.7 49.9
endloop
endfacet
facet normal 0.021 0.036 0.999
outer loop
vertex 19.1 60.4 49.8
vertex 28.3 68.7 49.3
vertex 16.9 61.7 49.8
endloop
endfacet
facet normal -0.163 0.239 0.957
outer loop
vertex 19.1 60.4 49.8
vertex 35.9 73.9 49.3
vertex 28.3 68.7 49.3
endloop
endfacet
facet normal 0 0 1
outer loop
vertex 76.9 60.6 49.8
vertex 49.4 78.2 49.8
vertex 19.1 60.4 49.8
endloop
endfacet
facet normal 0.432 0.429 0.793
outer loop
vertex 75.3 65.6 48.9
vertex 65.3 75.5 49
vertex 69.4 69.7 49.9
endloop
endfacet
facet normal -0.08 0.136 0.987
outer loop
vertex 49.4 78.2 49.8
vertex 35.9 73.9 49.3
vertex 19.1 60.4 49.8
endloop
endfacet
facet normal -0.015 -0.023 1
outer loop
vertex 76.9 60.6 49.8
vertex 69.4 69.7 49.9
vertex 49.4 78.2 49.8
endloop
endfacet
facet normal 0 0.012 1
outer loop
vertex 69.4 69.7 49.9
vertex 59.3 78.1 49.8
vertex 49.4 78.2 49.8
endloop
endfacet
facet normal 0.263 0.326 0.908
outer loop
vertex 69.4 69.7 49.9
vertex 65.3 75.5 49
vertex 59.3 78.1 49.8
endloop
endfacet
facet normal -0.161 0.4 0.902
outer loop
vertex 49.4 78.2 49.8
vertex 45.6 78.7 48.9
vertex 35.9 73.9 49.3
endloop
endfacet
facet normal 0.35 0.582 0.734
outer loop
vertex 65.3 75.5 49
vertex 60.4 78.7 48.8
vertex 59.3 78.1 49.8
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
