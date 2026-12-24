# OpenAstroHarmonic

OpenAstroHarmonic is a printable altitude and azimuth adjustment base designed for [Zach Snow’s ZXS17 3D Printable Harmonic Drive Equatorial Telescope Mount](https://www.printables.com/model/1616753-3d-printable-harmonic-drive-equatorial-telescope-m). It connects the ZXS17 head to an EQ6-style tripod.

This repository contains **Draft 28 with the 9:1 altitude drive**. Two 16-tooth pulleys each drive a 48-tooth pulley. Nine motor revolutions turn the M8 adjustment screw once. The screw sits 60 mm below the altitude pivot.

**Prototype status** — The 9:1 assembly has been modeled but has no verified load rating. Check fit and retention on an unloaded bench assembly before considering a payload. The azimuth bearing catch and its lock need particular attention.

## Start here

| What you need | Where to go |
| --- | --- |
| Source parts for one base | [Bill of materials](docs/bom.md) · [CSV](docs/bom.csv) |
| Find the OAE controller | [PCB and electronics](https://shop.openastrotech.com/products/openastroexplorer-electronics) · [Board files](https://github.com/OpenAstroTech/OpenAstroExplorer/tree/master/PCB) · [Wiring guide](https://wiki.openastrotech.com/en/Knowledge/Electronics) |
| Upgrade an existing matching base | [Six altitude print files](stl/altitude) |
| Build the complete printed mount | Also download the [16 shared base and pivot files](stl/base) |
| Identify purchased parts and check measurements | [Hardware and base assembly](docs/base.md) |
| Print and assemble the two belt stages | [Altitude build guide](docs/altitude.md) |
| Configure motion and understand the design estimates | [Calibration and limitations](docs/validation.md) |
| Edit the CAD or regenerate the STLs | [Source and verification](docs/development.md) |

Download the [complete project ZIP](https://github.com/bretbenz84/OpenAstroHarmonic/archive/refs/heads/main.zip) to keep the files together. STL dimensions are in millimeters. Print one of each file. The small-parts file includes alternative shim pairs and a spare spacer.

The shared base houses the azimuth adjuster, controller, display and GPS. Its lid, enclosure and tripod saddle stay in place during the altitude upgrade. The harmonic drive head, tripod, controller firmware and telescope are external to this project.

See [credits and geometry terms](NOTICE.md) for the source designs.
