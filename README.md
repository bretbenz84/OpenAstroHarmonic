# OpenAstroHarmonic

OpenAstroHarmonic is a printable altitude and azimuth adjustment base designed for [Zach Snow’s ZXS17 3D Printable Harmonic Drive Equatorial Telescope Mount](https://www.printables.com/model/1616753-3d-printable-harmonic-drive-equatorial-telescope-m). It connects the ZXS17 head to an EQ6-style tripod.

This repository contains **Draft 28 with the 9:1 altitude drive**. Two 16-tooth pulleys each drive a 48-tooth pulley. Nine motor revolutions turn the M8 adjustment screw once. The screw sits 60 mm below the altitude pivot.

**Prototype status** — The 9:1 assembly has been modeled but has no verified load rating. Check fit and retention on an unloaded bench assembly before considering a payload. The azimuth bearing catch and its lock need particular attention.

## Choose your screen side

Stand behind the rear thrust block and look toward the curved motor cover with the mount upright. Choose the side you want the round screen to face.

| Screen | Shared prints | Matching screen parts |
| --- | --- | --- |
| Left (+Y) | [19 common files](stl/common) | [Left housing, lid and display carrier](stl/left) |
| Right (−Y, original) | [19 common files](stl/common) | [Right housing, lid and display carrier](stl/right) |

**Use the common folder plus one side only.** A fully equipped build uses 22 of the 25 STLs. Keep housing 028, lid 037 and carrier 200 together. The GPS antenna and receiver move to the opposite corner when you change sides. The OAE V1 board, USB and power ports keep their positions.

Both versions use the same yoke, tripod saddle 215 and 9:1 drive. If you already built one version, [switching sides](docs/base.md#screen-orientation) requires just the three matching prints. Check the sensor orientation and GPS cable before closing the housing.

## Build guides

| What you need | Where to go |
| --- | --- |
| Source parts for one base | [Bill of materials](docs/bom.md) · [CSV](docs/bom.csv) |
| Find the OAE controller | [PCB and electronics](https://shop.openastrotech.com/products/openastroexplorer-electronics) · [Board files](https://github.com/OpenAstroTech/OpenAstroExplorer/tree/master/PCB) · [Wiring guide](https://wiki.openastrotech.com/en/Knowledge/Electronics) |
| Identify purchased parts and check measurements | [Hardware and base assembly](docs/base.md) |
| Print and assemble the two belt stages | [Altitude build guide](docs/altitude.md) |
| Configure motion and understand the design estimates | [Calibration and limitations](docs/validation.md) |
| Edit the CAD or regenerate the STLs | [Source and verification](docs/development.md) |

Download the [complete project ZIP](https://github.com/bretbenz84/OpenAstroHarmonic/archive/refs/heads/main.zip) to keep the files together. STL dimensions are in millimeters. Print one of each selected file. See the BOM for optional parts. The small-parts file includes alternative shim pairs and a spare spacer.

The OAE controller uses two TMC2209 modules for RA and DEC and two A4988 modules for ALT and AZ. Check which modules are included with your board. The harmonic drive head, tripod, controller firmware and telescope are external to this project.

See [credits and geometry terms](NOTICE.md) for the source designs.
