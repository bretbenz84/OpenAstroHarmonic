"""Removable bridges over the two intermediate 625ZZ bearings, in mm."""

from geometry import Y, box, cap, cq, cut, cx, cz, rot, tr, union
from layout import I

LAND = I[1] + 4
SCREWS = ((7.55, -8.85), (14.25, 18.35), (47.55, -8.85), (47.55, 13.55))
LEVELS = (119.25, 122.0, 119.25, 119.25)


# Split through the shaft axis. Keep the offset rear screw on its high
# pedestal above the lead housing. The high foot seats flush, the low feet allow 0.10 mm take-up.
Z = I[1]
GAP = 0.10


def with_pilots(s):
    return cut(
        s,
        box(48.2, 3, Z, 7.4, 34, 12),
        box(9, -2, Z, 18, 29.6, 12),
        *(cz(1.3, z - 9, 10, x, y) for (x, y), z in zip(SCREWS, LEVELS)),
    ).clean()


def bridge(front):
    if front:
        x = 44.72
        a = box(48.06, 2.0, Z + GAP, 6.68, 28.4, LAND - 1 + 4.55 - Z - GAP, 0.85)
        roof = (
            cq.Workplane("XZ", origin=(0, 12, 0))
            .polyline([(x, LAND - 1), (x, 126.95), (49.5, 124.22), (49.5, LAND - 1)])
            .close()
            .extrude(18.0)
            .val()
        )
        a = union(a, roof.intersect(cx(11.45, 44, 8, *I)))
        ids = (2, 3)
    else:
        a = union(
            box(7.3, 4.9, Z + GAP, 6.6, 34.2, LAND + 6.9 - Z - GAP, 0.8),
            box(13.1, 18.35, LAND, 9.0, 7.3, 6.9, 0.8),
        )
        a = cut(a, box(10, 20, 110, 20, 14.8, LAND - 110))
        ids = (0, 1)
    for i in ids:
        x, y = SCREWS[i]
        a = cut(a, cz(1.72, 114, 16, x, y), cz(3.12, LEVELS[i], 10, x, y))
    return cut(a, cx(8.0, 0, 55, *I)).clean()


def retention_screw(i):
    x, y = SCREWS[i]
    z = LEVELS[i]
    return union(cz(1.5, z - 8, 8, x, y), cap(2.75, z, 3, 2.5, x, y))


def flat_caps():
    shapes = []
    for front in (False, True):
        a = rot(bridge(front), Y, -90)
        b = a.BoundingBox()
        shapes.append(tr(a, ((14 if front else 0) - b.xmin, -b.ymin, -b.zmin)))
    return shapes
