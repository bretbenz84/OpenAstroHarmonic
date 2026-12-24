"""Common exterior of the two removable end pieces and the one-piece yoke.
X is along the adjustment screw. All dimensions in mm.
"""

import math
from functools import lru_cache

import cadquery as cq

RADIUS = 62.0
CHEEK = 35.0
GAP = 0.35
DECK = 76.0
REAR = 106.0
ROOF = 117.9
ROLL = 6.0
CORNER = 1.55
FORE_X = 20.5
AFT_X = -41.0


def transition(x, z, r, sign):
    # External tangency of the crown and each reversed shoulder arc,
    # with a straight common tangent in between. Angles grow from vertical.
    sx = sign * (x + 20)
    dz = z + r - 138
    t = math.atan2(sx, dz) - math.acos((19 + r) / math.hypot(sx, dz))
    nx, nz = sign * math.sin(t), math.cos(t)
    return (
        (x, z),
        (x - r * math.sin(t / 2) * sign, z + r * (1 - math.cos(t / 2))),
        (x - r * nx, z + r - r * nz),
        (-20 + 19 * nx, 138 + 19 * nz),
    )


@lru_cache(None)
def blank():
    back, mid1, p1, q1 = transition(-50.0, REAR, 5.0, -1)
    fore, mid2, p2, q2 = transition(21.0, ROOF, 7.50, 1)
    sweep = (
        cq.Workplane("XZ", origin=(0, 70, 0))
        .moveTo(-70, 66)
        .lineTo(-70, REAR)
        .lineTo(*back)
        .threePointArc(mid1, p1)
        .lineTo(*q1)
        .threePointArc((-20, 157), q2)
        .lineTo(*p2)
        .threePointArc(mid2, fore)
        .lineTo(70, ROOF)
        .lineTo(70, 66)
        .close()
        .extrude(140)
        .val()
    )
    # Rotate the cylindrical seam to the back of the pivot, clear of both
    # screw bosses. Run the same edge roll around both shoulders and the crown.
    drum = cq.Solid.makeCylinder(RADIUS, 105, (0, 0, 61)).rotate(
        (0, 0, 0), (0, 0, 1), 90
    )
    body = drum.intersect(sweep).clean().Solids()[0]
    edge = next(
        e
        for e in body.Edges()
        if e.geomType() == "CIRCLE" and e.Center().z > ROOF - 0.01
    )
    skin = body.fillet(ROLL, [edge])
    assert skin.isValid()
    # Roll only the exposed inside of the cradle window. The radius runs
    # out into the two end pieces before splitting. Rounding every edge
    # separately would leave deep valleys along the sliding seams.
    mouth = -45.15
    window = (
        cq.Workplane("XY", origin=((mouth + FORE_X) / 2, 0, 105.5))
        .box(FORE_X - mouth, CHEEK * 2, 90, centered=(True, True, False))
        .edges("|Z")
        .fillet(2.6)
        .val()
    )
    cut = skin.cut(window).clean().Solids()[0]
    seed = next(
        e
        for e in cut.Edges()
        if e.Center().z > 145 and abs(e.Center().y - CHEEK) < 0.001
    )
    shell = cut.fillet(1.25, [seed])
    assert shell.isValid()
    return shell
