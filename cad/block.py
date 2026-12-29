"""One-piece drive block for the 9:1 drive. Holds the motor, both middle shaft bearings and the screw's front bearing.
Goes in from above 5.5 mm left of its place, then slides right into the yoke's motor pocket."""

from bearing_caps import with_pilots
from geometry import bbox, box, cq, cut, cx, cz, m, union
from layout import C1, QK, X1, X2, XE, E, F, I, K, M, S, at, loop9, yy, zz
from service import COVER_Y, COVER_Z, PIVOT, SEAT, SLOPES

SLIDE = 5.55  # sideways travel when it goes in
WF = 17.8  # front of the motor wall
FEET = [
    (44.0, -24.0),
    (41.0, 27.0),
]  # the left one sits in front of the screw's 48T so a driver reaches it
RS = 8.0  # fixed 16 mm split bearing seats
BD = (M[0] - I[0], M[1] - I[1])
BD = (BD[0] / C1, BD[1] / C1)  # the motor slides along this line to tighten its belt
IN, OUT = -1.6, 1.2  # toward the middle shaft to loosen, away to tighten


def yzp(pts, x, l):
    return cq.Workplane("YZ", origin=(x, 0, 0)).polyline(pts).close().extrude(l).val()


def fil(s, sel, r):
    return cq.Workplane(obj=s).edges(sel).fillet(r).val()


def slid(p, r, x, l, a=IN, b=OUT):  # round slot along the motor's travel
    q = [(p[0] + BD[0] * t, p[1] + BD[1] * t) for t in (a, b)]
    return union(
        at(q[0], r, x, l),
        at(q[1], r, x, l),
        yzp(
            [
                (q[i][0] + s * r * BD[1] * -1, q[i][1] + s * r * BD[0])
                for i, s in ((0, 1), (1, 1), (1, -1), (0, -1))
            ],
            x,
            l,
        ),
    )


Iy, Iz = I
LEG = (
    Iz - 6 - (15.3 - Iy - 3.2)
)  # the wall's left arm is 45 degrees underneath, so it needs no support


# Motor wall, tied to the floor and the leg beside the coupler
# A continuous rounded shoulder dips below the yoke pocket at Y35.
# The sloping web fills the former gap between the boss and the bearing tower.
def shoulder(x, length, short=False):
    pts = [
        (20 if short else -0.4, 76),
        (33, 76),
        (34.2, 77.2),
        (34.2, 79.6),
        (40.2, 85.6),
        (40.2, 112.05),
        (37.85, 114.4),
        (34.65, 114.4),
        (31.15, Iz + 4),
        (24, Iz + 4),
    ]
    pts += (
        [(20, Iz + 4)]
        if short
        else [(Iy - 15.3, Iz + 4), (Iy - 15.3, Iz - 6), (-3.2, LEG), (-0.4, LEG - 2.8)]
    )
    s = yzp(pts, x, length)
    for y, z, r in [
        (40.2, 112.05, 1.75),
        (37.85, 114.4, 1.75),
        (34.65, 114.4, 1.15),
        (31.15, Iz + 4, 4.5),
    ]:
        e = min(
            [e for e in s.Edges() if e.BoundingBox().xlen > length - 0.001],
            key=lambda e: m.hypot(e.Center().y - y, e.Center().z - z),
        )
        s = s.Solids()[0].fillet(r, [e])
    return s


wall = shoulder(F, WF - F)
pad = shoulder(WF - 0.01, 19.7 - WF + 0.01, True)
# Add backing to the blind socket. Existing ear, can and keeper reliefs
# are cut through the extension at their original positions.
back = yzp([(22.5, 110.1), (33.5, 110.1), (33.5, 120), (22.5, 120)], 10.1, 0.8)
back = back.intersect(shoulder(10.1, 0.8, True))
# Grow the rear extension from the wall at 51.3 degrees above horizontal.
back = cut(
    back,
    cq.Workplane("XZ", origin=(0, 35, 0))
    .polyline([(10, 109), (11, 109), (11, 110.15), (10, 111.40)])
    .close()
    .extrude(14)
    .val(),
)
leg = yzp(
    [
        (-0.4, 76),
        (9.4, 76),
        (9.4, 82),
        (8.2, 83.5),
        (8.2, 88),
        (9.4, 91.5),
        (9.4, 99),
        (9.4, 101),
        (16.3, 101),
        (16.3, Iz + 4),
        (Iy - 15.3, Iz + 4),
        (Iy - 15.3, Iz - 6),
        (-3.2, LEG),
        (-0.4, LEG - 2.8),
    ],
    3.9,
    F - 3.9 + 0.01,
)  # the lip's underside is the wire box cut, 50 degrees
root = yzp([(-0.4, 76), (9.4, 76), (9.4, 99.0), (-0.4, 99.0)], F, WF - F)
side = box(
    (F + 48.4) / 2, 20.45, 76, 48.4 - F, 23.9, 6.4
)  # floor from the motor wall to the front, right of the pulley
spine = yzp(
    [(8.5, 76), (21.8, 76), (21.8, 100), (8.5, 100)], F + 1, 44.7 - F - 1
)  # solid link from the motor wall to the front, between the screw's 48T and the motor belt
front = fil(box(42.4, 1.65, 76, 12, 61.5, 13), "|Z and >X", 2.0)
toe = fil(box(47.3, -24.95, 76, 5.8, 8.3, 13), "|Z and >X", 2.0)
hump = at(S, 13.2, 40.2, XE - 40.2)
nose = yzp(
    [
        (-9, 76),
        (15.4, 76),
        (15.4, 96),
        (Iy + 13.3, Iz - 9),
        (Iy + 13.3, Iz + 4),
        (Iy - 15.3, Iz + 4),
        (Iy - 15.3, Iz - 9),
        (-9, 96),
    ],
    44.6,
    XE - 44.6,
)
# Front plate. Its underside slopes 45 degrees back to the block, so it needs no support
CAP = 90.7
cap9 = yzp(
    [
        (Iy - 15.3, CAP),
        (15.4, CAP),
        (15.4, 96),
        (Iy + 13.3, Iz - 9),
        (Iy + 13.3, Iz + 4),
        (Iy - 15.3, Iz + 4),
    ],
    XE - 0.01,
    51.7 - XE + 0.01,
)
cap9 = cap9.cut(
    cq.Workplane("XZ", origin=(0, 60, 0))
    .polyline([(XE, CAP), (XE + 10, CAP + 10), (XE + 10, CAP - 5), (XE, CAP - 5)])
    .close()
    .extrude(120)
    .val()
)
brace = yzp([(-1.5, 76), (15.4, 76), (15.4, 92), (-1.5, 92)], 40.2, 4.5)
# Leave both sides clear for coupler keys.
# Continue the middle bearing support down past the coupling. The rail
# joins the existing M4 foot. Load the screw pulley vertically before
# installing the middle shaft, as the side is now closed.
buttress = yzp(
    [
        (-9, 108),
        (-16.5, 100.5),
        (-16.5, 76),
        (-22, 76),
        (-22, 103),
        (-10, 115),
        (-9, 115),
    ],
    6.4,
    7.4,
)
# Tie the rear upright to the front mounting pad below the screw head.
# The wheel and its hub load vertically, so keep the outer rail continuous.
rail = union(box(23.75, -25.25, 76, 37.5, 6.5, 10.5), box(11, -23, 76, 12, 7, 10.5))
# Rear web wraps behind the outer race and rises into the offset top
# screw pad. The sloping root grows rearwards 2.4 mm over 2.4 mm Z.
web = box(3, 7.9, 99, 3, 16.8, Iz + 4 - 99)
web = cut(
    web,
    cq.Workplane("XZ", origin=(0, 18, 0))
    .polyline([(1, 98), (5, 98), (5, 99), (3.9, 99), (1, 101.9)])
    .close()
    .extrude(20)
    .val(),
)
body9 = union(
    web,
    wall,
    pad,
    leg,
    root,
    side,
    spine,
    front,
    toe,
    hump,
    nose,
    cap9,
    brace,
    buttress,
    rail,
    back,
)


def slot(r, z, x, x1):  # round-bottomed slot, open at the top
    return union(cx(r, x, x1 - x, Iy, z), box((x + x1) / 2, Iy, z, x1 - x, 2 * r, 40))


def seat(x, x1):
    return slot(RS, Iz, x, x1)


# The motor's wire box, at both ends of its travel. Leaves 1.3 mm past its end for the wires, which come out there under the lip
def wirebox(t):
    u, w = (m.cos(QK), m.sin(QK)), 8.3
    k = (K[0] + BD[0] * t, K[1] + BD[1] * t)
    return yzp(
        [
            (k[0] + r * u[0] - v * u[1], k[1] + r * u[1] + v * u[0])
            for r, v in ((8, -w), (18.3, -w), (18.3, w), (8, w))
        ],
        -10,
        F + 10.25,
    )


WIREBOX = [wirebox(t) for t in (IN, 0, OUT)]
cutters = [
    box(34, 40, 70, 31.4, 15.2, 60),
    at(K, 14.5, -12, F + 12.25),  # motor can, with room to slide
    slid(K, 14.4, 1, F - 0.75),
    *WIREBOX,
    seat(5.35, 10.95),
    seat(44.55, 50.55),
    slot(4.4, Iz, 1, 5.2),
    slot(6.9, Iz, 4.85, 5.5),
    slot(3.4, Iz, 49.5, 52.5),
    at(I, 11.2, F - 0.01, 18.75 - F),
    box((F + 18.75) / 2, Iy, Iz, 18.75 - F + 0.02, 22.4, 40),
    at(I, 17.2, 17.9, 29.3 - 17.9),
    box(23.6, Iy, Iz, 11.4, 34.4, 40),
    at(I, 7.6, 29.2, 15.41),
    loop9(I, M, X1, 1.5, 7.8),
    loop9(S, I, X2, 2.2, 8.0),
    at(S, 7.7, -10, 31.9),
    at(S, 11.0, 21.8, 8.0),
    at(S, 17.3, 28.7, 40.2 - 28.7),
    box(25.3, yy - 5.5, zz, 7.0, 11.0, 60),
    box(34.45, yy - 8.65, zz, 11.5, 17.3, 60),
    at(S, 8.13, 40.1, 45.75 - 40.1),
    at(S, 6.2, 45, 2.0),
    at(S, 3.1, 45, 6),
    slid(M, 7.3, F - 1, WF - F + 2),
    slid(M, 7.6, WF - 0.01, 29.0 - WF),
]
for i, p in enumerate(E):
    cutters += [
        slid(p, 1.75, F - 1, 11),
        slid(p, 4.4, F - 1.4, 1.65),
        slid(p, 4.65, 5.8, 4.1),
        slid(p, 3.15, SEAT, 6.0),
    ]


def passage(i):
    # Extrude the whole slot on a bias so the driver clears at both limits.
    u, v = SLOPES[i]
    start = SEAT + 1.75
    wire = max(slid(E[i], 1.97, start, 1).Faces(), key=lambda f: f.Center().x)
    return cq.Solid.extrudeLinear(
        wire.outerWire().translate((-1, 0, 0)), [], (40, u * 40, v * 40)
    )


# The front lip slopes away from both flat clamping faces. A tangent
# arc clears the eccentric, followed by a ramp below the upper bolt.
edge = (
    cq.Workplane("YZ", origin=(SEAT, 0, 0))
    .moveTo(23.86, 128)
    .lineTo(23.86, 113)
    .radiusArc((27.9, 113 - m.sqrt(6.64**2 - 2.6**2)), -6.64)
    .lineTo(36.3, 103.30)
    .lineTo(43, 102.8)
    .lineTo(43, 128)
    .close()
    .val()
)
ramp = cq.Solid.extrudeLinear(edge, [], (6, 0, -7.5))
cutters += [
    passage(0),
    passage(1),
    # Stage the lower screw from below before mounting the motor.
    box(21.1, E[0][0], 74, 12.2, 6.5, E[0][1] - 74),
    cx(3.25, SEAT, 12.2, *E[0]),
    # Nominal line fit and a small entry chamfer, no change to the printed tool.
    cx(2.45, 11.3, 4.0, *PIVOT),
    cq.Solid.makeCone(2.45, 2.75, 0.30, cq.Vector(14.75, *PIVOT), cq.Vector(1, 0, 0)),
    # Open, common access pocket. Remove the delicate fins between
    # the eccentric swing and screw recess while keeping the bolt land.
    ramp,
]
for x, y in FEET:
    cutters += [cz(2.22, 75, 20, x, y)]
cutters += [
    cz(4.35, 86.5, 40, *FEET[1]),
    box(45, -29.6, 86.5, 20, 20, 40),
]  # the left screw head sits on an open pad
# Both M3 cover screws thread into plastic. Preserve the two
# underside reliefs independently of the screw locations for the old yoke.
cutters += [
    cx(1.3, 36.4, 14, COVER_Y, COVER_Z),
    cx(1.3, 40.55, 12, -COVER_Y, COVER_Z),
    box(42.63, 15 + SLIDE / 2, 75, 3.1, 6.2 + SLIDE, 3.9),
    box(42.63, -15 + SLIDE / 2, 75, 3.1, 6.2 + SLIDE, 3.9),
]
# Motor lead: under the motor wall, up behind the front foot, over the block and down the yoke's cable slot
cutters += [box(12, 25.9, 75, 60, 8.0, 3.7), box(32.3, 25.9, 75, 7.4, 8.0, 20)]
cutters += [
    *[cz(18.9, 75, 2.5, 0, q) for q in (0, SLIDE / 2, SLIDE)],
    yzp([(-31, 75.9), (-26.8, 75.9), (-29.2, 78.3), (-31, 78.3)], 0, 55),
    yzp([(33.4, 75.9), (34.6, 75.9), (34.6, 77.2)], -20, 80),
]
body9 = cut(body9, *cutters).clean()
parts9 = sorted(body9.Solids(), key=lambda s: -s.Volume())
body9 = with_pilots(parts9[0])
spacer = cut(
    cz(3.9, 0, 1.1), cz(2.6, -1, 3)
)  # two, between each middle bearing and its pulley. They set where the belts run
