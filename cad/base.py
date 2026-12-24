"""Export the shared parts and both screen orientations in assembly coordinates and print orientation."""

from io import BytesIO

from bearings import (
    east,
    hub,
    inner_locator,
    lower_register,
    ped,
    retainer,
    slider,
    west,
)
from electronics import blank, bracket, cover, frame, plate
from foundation import deck, foot, lid
from geometry import BUILD, X, Y, cq, rot, tr, cz
import left

parts = {
    11: (cover, X, 180),
    28: (deck, X, 0),
    37: (lid, X, 180),
    46: (slider, X, 90),
    51: (ped, X, 0),
    56: (hub, X, 180),
    79: (east, X, 90),
    81: (west, X, -90),
    150: (plate, X, -90),
    164: (lower_register(), X, 0),
    175: (frame, Y, -90),
    177: (blank, Y, -90),
    183: (inner_locator, X, 180),
    200: (bracket, X, 180),
    214: (retainer, X, 180),
    215: (foot, X, 180),
}
names = {
    11: "011-GPS-cover-unfilled",
    28: "028-electronics-housing",
    37: "037-bridge-face-down",
    46: "046-az-guided-slider",
    51: "051-inner-race-pedestal",
    56: "056-two-bolt-hub",
    79: "079-east-pivot-washer",
    81: "081-west-pivot-washer",
    150: "150-GPS-receiver-carrier-unfilled",
    164: "164-locating-ring",
    175: "175-USB-frame",
    177: "177-USB-blank",
    183: "183-inner-locating-ring",
    200: "200-reinforced-display-carrier",
    214: "214-upper-washer-catch",
    215: "215-tripod-saddle",
}


def export_part(name, part, axis, angle, folder, fine=False):
    out = BUILD / "stl" / folder
    out.mkdir(parents=True, exist_ok=True)
    path = BUILD / (name + ".step")
    assert part.isValid() and len(part.Solids()) == 1, name
    cq.exporters.export(part, str(path))
    shape = cq.importers.importStep(str(path)).val()
    assert shape.isValid() and len(shape.Solids()) == 1, name
    s = rot(shape, axis, angle)
    b = s.BoundingBox()
    s = tr(s, (-(b.xmax + b.xmin) / 2, -(b.ymax + b.ymin) / 2, -b.zmin))

    s.exportStl(
        str(out / (name + ".stl")),
        tolerance=0.008 if fine else 0.015,
        angularTolerance=0.08 if fine else 0.1,
        relative=False,
    )
    print(name, round(s.Volume() / 1000, 3), "cm³")


def check_interface(a, b, region):
    # Separate shared topology before subtracting two coincident bearing faces.
    stream = BytesIO()
    a.exportBrep(stream)
    stream.seek(0)
    first = cq.Shape.importBrep(stream).intersect(region)
    second = b.intersect(region)
    assert first.Volume() > 1
    assert first.cut(second).Volume() + second.cut(first).Volume() < 0.001


def export_base():
    for i, (part, axis, angle) in parts.items():
        folder = "right" if i in (28, 37, 200) else "common"
        export_part(names[i], part, axis, angle, folder, i in (175, 177))
    housing = left.make_body()
    bridge = left.make_lid()
    check_interface(housing, deck, cz(63, 0.5, 0.25))
    check_interface(bridge, lid, cz(42, 42, 10))
    assert housing.intersect(bridge).Volume() < 0.0001
    assert housing.intersect(foot).Volume() < 0.0001
    export_part("028-left-electronics-housing", housing, X, 0, "left")
    export_part("037-left-lid", bridge, X, 180, "left")
    export_part("200-left-display-carrier", left.carrier(), X, 180, "left")


if __name__ == "__main__":
    export_base()
