"""Join the raised pivot cheeks to the bearing rotor."""

import contour as ct
from geometry import box, cq, cut, m, source, tr

RISE = 12.0
SPLIT = 99.9
RIM_DROP = 0.77


def shell(pz):
    def side(x, z, r, s):
        sx = s * (x + 20)
        dz = z + r - pz
        t = m.atan2(sx, dz) - m.acos((19 + r) / m.hypot(sx, dz))
        nx, nz = s * m.sin(t), m.cos(t)
        return (
            (x, z),
            (x - r * m.sin(t / 2) * s, z + r * (1 - m.cos(t / 2))),
            (x - r * nx, z + r - r * nz),
            (-20 + 19 * nx, pz + 19 * nz),
        )

    back, m1, p1, q1 = side(-50.0, ct.REAR, 5.0, -1)
    fore, m2, p2, q2 = side(21.0, ct.ROOF, 7.5, 1)
    sweep = (
        cq.Workplane("XZ", origin=(0, 70, 0))
        .moveTo(-70, 66)
        .lineTo(-70, ct.REAR)
        .lineTo(*back)
        .threePointArc(m1, p1)
        .lineTo(*q1)
        .threePointArc((-20, pz + 19), q2)
        .lineTo(*p2)
        .threePointArc(m2, fore)
        .lineTo(70, ct.ROOF)
        .lineTo(70, 66)
        .close()
        .extrude(140)
        .val()
    )
    drum = cq.Solid.makeCylinder(ct.RADIUS, 130, (0, 0, 61)).rotate(
        (0, 0, 0), (0, 0, 1), 90
    )
    body = drum.intersect(sweep).clean().Solids()[0]
    skin = body.fillet(
        ct.ROLL,
        [
            next(
                e
                for e in body.Edges()
                if e.geomType() == "CIRCLE" and e.Center().z > ct.ROOF - 0.01
            )
        ],
    )
    mouth = -45.15
    window = (
        cq.Workplane("XY", origin=((mouth + ct.FORE_X) / 2, 0, 105.5))
        .box(ct.FORE_X - mouth, ct.CHEEK * 2, 110, centered=(True, True, False))
        .edges("|Z")
        .fillet(2.6)
        .val()
    )
    c = skin.cut(window).clean().Solids()[0]
    s = c.fillet(
        1.25,
        [
            next(
                e
                for e in c.Edges()
                if e.Center().z > pz + 7 and abs(e.Center().y - ct.CHEEK) < 0.001
            )
        ],
    )
    assert s.isValid()
    slot = (
        cq.Workplane(obj=box(0, 0, ct.DECK, 150, 2 * ct.CHEEK, 125))
        .edges("|X and <Z")
        .fillet(ct.CORNER)
        .val()
    )
    return cut(s, slot)


top = shell(138.0 + RISE)
for s in source("pivot-pockets").Solids():
    top = top.cut(tr(s, (0, 0, RISE)))
top = top.intersect(box(0, 0, SPLIT, 300, 300, 100))
yoke = source("rotor").fuse(top, source("anchor-tops")).clean()

yoke = max(yoke.Solids(), key=lambda s: s.Volume())
# Carry the whole flat underside down, openings and all, so it still prints flat on the bed.
under = max(
    (
        f
        for f in yoke.Faces()
        if f.geomType() == "PLANE"
        and f.normalAt().z < -0.99
        and abs(f.Center().z - 51) < 0.01
    ),
    key=lambda f: f.Area(),
)
yoke = yoke.fuse(
    cq.Solid.extrudeLinear(
        under.outerWire(), under.innerWires(), cq.Vector(0, 0, -RIM_DROP)
    )
).clean()
yoke = max(yoke.Solids(), key=lambda s: s.Volume())
yoke = yoke.chamfer(
    0.3,
    None,
    [
        max(
            (
                e
                for e in yoke.Edges()
                if abs(e.Center().z - 51 + RIM_DROP) < 0.01 and e.geomType() == "CIRCLE"
            ),
            key=lambda e: e.Length(),
        )
    ],
)
assert yoke.isValid()
