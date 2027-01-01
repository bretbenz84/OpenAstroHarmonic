# Offline time zones

The mount and standalone demo use the same precomputed map. Normal builds need only the checked-in headers. No network access or phone is required in the field.

## Data and attribution

The map in [ZoneData.hpp](../esp32/src/ZoneData.hpp) is a derivative database made from [Timezone Boundary Builder 2026c](https://github.com/evansiroky/timezone-boundary-builder/releases/tag/2026c) via [timezonefinder-data](https://pypi.org/project/timezonefinder-data/3.2026.3.post1/). Contains information from [OpenStreetMap contributors](https://www.openstreetmap.org/copyright). The map is available under the [Open Database License 1.0](ODbL-1.0.txt). Include this attribution, the license and access to the derivative database with distributions. The script below describes the modifications.

Clock rules and the [label table](../esp32/src/ZoneLabels.hpp) derive from [IANA tzdb 2026f](https://www.iana.org/time-zones), using the public-domain time zone data shipped by the Python tzdata package. The tables cover UTC years 2020 through 2050. Governments can change future dates. Regenerate both headers when updating rules and rebuild both ends together. Label indexes are shared by the mount and panel.

## Rebuild the tables

Use Python 3.11 in a clean virtual environment from the repository root.

```sh
python3.11 -m venv /tmp/oawpa-zones
/tmp/oawpa-zones/bin/python -m pip install timezonefinder==9.0.0 timezonefinder-data==3.2026.3.post1 tzdata==2026.6 numpy==2.4.6 shapely==2.2.0
/tmp/oawpa-zones/bin/python firmware/tools/build_zones.py
c++ -std=c++11 -Wall -Wextra -Werror tests/touch_zones.cpp -o /tmp/touch-zones
/tmp/touch-zones
```

The generator skips fixed-offset ocean regions, simplifies polygon rings, rounds vertices to millidegrees and encodes signed deltas. It uses a 0.004° tolerance for the detailed North America and Europe windows and 0.035° elsewhere. These tolerances do not guarantee positional accuracy. Islands, enclaves, coasts and borders are approximate. A gap gets a zone only if nearby land samples agree. Unresolved sites and out-of-range dates use UTC.

Zones sharing a sequence of abbreviations and offsets share a schedule. Weekly samples bracket changes and binary search finds the transition minute. The generator assumes no two transitions in the same weekly interval. Check the tests, flash size and transition dates after changing dependencies. When changing label ordering, update the TouchLink version to prevent mixing incompatible tables.

## Touchscreen fonts

The panel uses pre-rendered DejaVu Sans Bold glyphs with 4-bit coverage.
The checked-in header lets firmware builds run without Python or a font file.
To regenerate it from the repository root with Pillow installed, run
`python3 firmware/tools/build_panel_font.py /path/to/DejaVuSans-Bold.ttf`.
See `firmware/touch/LICENSE-DejaVu.txt` for the font license. Add new
direction or clock characters to the corresponding subset before rebuilding.
