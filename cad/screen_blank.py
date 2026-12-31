"""Export the optional screen blank back down. Run after cad/export.py."""

from pathlib import Path

import cadquery as cq

BUILD = Path(__file__).resolve().parents[1] / "build"


def blank():
    # Rear shoulder seats 1.9 mm behind the front face. Leave 0.20 mm
    # radial clearance at both diameters and relieve the first layer.
    profile = [
        (0, 0), (17.55, 0), (17.90, 0.35), (17.90, 1.8),
        (16.50, 1.8), (16.50, 3.7), (0, 3.7),
    ]
    return cq.Workplane("XZ").polyline(profile).close().revolve().val()


def check_fit(part):
    for sign, housing, lid in [
        (-1, "028-electronics-housing", "037-bridge-face-down"),
        (1, "028-left-electronics-housing", "037-left-lid"),
    ]:
        wall, top = [
            cq.importers.importStep(str(BUILD / (name + ".step"))).val()
            for name in (housing, lid)
        ]
        seated = part.rotate((0, 0, 0), (1, 0, 0), -90 * sign).translate(
            (0, 59.3 * sign, 22.5)
        )
        # Check the inside approach with the lid off, then the installed fit.
        for gap in (5, 3, 1.9, 1, 0.2, 0):
            moving = seated.translate((0, -sign * gap, 0))
            assert moving.intersect(wall).Volume() < 1e-6, (housing, gap)
        assert seated.intersect(top).Volume() < 1e-6
        assert seated.translate((0, sign * 0.1, 0)).intersect(wall).Volume() > 1
        print(housing, "shoulder seated, lid gap (mm)", round(seated.distance(top), 3))


def export_blank():
    folder = BUILD / "stl" / "optional"
    folder.mkdir(parents=True, exist_ok=True)
    path = BUILD / "screen-blank.step"
    cq.exporters.export(blank(), str(path))
    solid = cq.importers.importStep(str(path)).val()
    assert solid.isValid() and len(solid.Solids()) == 1
    check_fit(solid)
    solid.exportStl(str(folder / "screen-blank.stl"), tolerance=0.005,
                    angularTolerance=0.06, relative=False)


if __name__ == "__main__":
    export_blank()
