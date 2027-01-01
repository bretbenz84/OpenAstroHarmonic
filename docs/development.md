# Building and checking the CAD

Use Python 3.11. Run these commands from the repository root. The checked-in STLs are ready for a slicer without Python.

```sh
python3.11 -m venv .venv
source .venv/bin/activate
python -m pip install -r requirements.txt
python tests/verify.py
python cad/export.py
python tests/verify.py --rebuilt
python cad/check.py
```

On Windows, activate with `.venv\Scripts\Activate.ps1` in PowerShell. Keep Python assertions enabled. Clearance checks can take several minutes.

The exporter writes assembly-coordinate STEP solids under `build/` and bed-oriented meshes under `build/stl/common/`, `build/stl/left/` and `build/stl/right/`. It leaves the distributed STLs untouched. Run `python cad/base.py` for the 13 numbered common parts and both three-part screen sets. The cam fit sample and screen blank go in `build/stl/optional/`. The screen blank script checks the insertion path and shoulder seating against both exported housings and checks both lids.

## Latitude variants

Run `python cad/cradle.py 19` to generate the rear-facing STEP and print STL in `build/` and `build/stl/latitude/`. Substitute 26, 32, 47, 55, 63 or 67 for a forward variant. Imports and the standard exporter retain 38.58°. The assembly checks in `cad/check.py` use the standard head position.

## Source map

| Modules in [cad](../cad) | Responsibility |
| --- | --- |
| geometry, contour | Common operations, dimensions and curved housing profile |
| left, fairing_left | Left-side screen housing, moved GPS corner, lid and carrier |
| foundation | Housing, lid, tripod saddle, locating pins, screw access and seam checks |
| electronics | GPS plate and cap, USB trim and display bracket |
| bearings | Hub, pedestal, locating rings, catch, pivot washers and AZ slider |
| tower, yoke | Pivot cheeks, rotor, motor pocket and drive-block anchors |
| layout, block, service, wide_keeper, bearing_caps | Belt pitch lengths, pulley alignment, motor slot, fixed bearing seats, removable bearing caps and motor adjustment tools |
| cradle, rear, cover | Head interface, barrel nut travel, thrust seats and curved motor cover |
| base, export, meshes | STEP and STL output and print orientation |
| check | Assembly, tool access and motion checks |

The [inputs](../cad/inputs) directory is required. Housing and lid shells, tripod boss, rotor, anchor tops, pivot recess cutters and cover skirt are editable Open CASCADE boundary representations. Python adds the remaining features. Those input solids have no parametric construction history here. The motor is a fit reference. The two NumPy arrays contain fixed and rotating head surface samples for clearance checks.

Dimensions use millimeters. X follows the screw, Z points up and the screw centerline is at Y = −8.1, Z = 90. The pivot is at (−20, 0, 150). Coordinate changes may require matching edits to multiple modules and solids.

## Verification scope

The base exporter compares the central lid bearing region and saddle contact surface of both versions. The STL test checks the three folder counts, the side-specific part IDs, binary lengths, finite coordinates, positive signed volume and bed height. With `--rebuilt` it compares all six bounds to 0.02 mm and volume to 0.05%. This comparison cannot detect every local feature change.

Run a single group with `python cad/check.py fit`, substituting `alt`, `head`, `asm` or `tools` as needed. A reported gap of −1 indicates overlap beyond the modeled volume tolerance. Review the printed clearances even when checks pass. The head test samples points and discrete angles. Printed tolerances, moving cables, bearing retention and structural performance need physical verification.
