"""One-piece drive block for the 9:1 drive. Holds the motor, both middle shaft bearings and the screw's front bearing.
Goes in from above 5.5 mm left of its place, then slides right into the yoke's motor pocket."""

from geometry import bbox, box, cq, cut, cx, cz, m, onx, polygon, tr, union
from layout import C1, QK, X1, X2, XE, E, F, I, K, M, S, at, loop9, yy, zz

SLIDE = 5.55  # sideways travel when it goes in
WF = 17.8  # front of the motor wall
FEET = [
    (44.0, -24.0),
    (41.0, 27.0),
]  # the left one sits in front of the screw's 48T so a driver reaches it
SHIM = 1.0  # curved printed shim under each middle bearing. Thicker tightens the screw belt
RS = 8.12  # radius of the round bearing seats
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
LIP, LZ = (
    10.2,
    Iz - SHIM - RS * m.cos(m.radians(46)),
)  # short lip that carries the rear seat's round floor up its right side to 46 degrees
# Motor wall, tied to the floor and the leg beside the coupler
wall = fil(
    yzp(
        [
            (-0.4, 76),
            (33.0, 76),
            (34.2, 77.2),
            (34.2, 79.6),
            (40.2, 85.6),
            (40.2, 113.6),
            (28.0, 113.6),
            (22.8, Iz + 4),
            (Iy - 15.3, Iz + 4),
            (Iy - 15.3, Iz - 6),
            (-3.2, LEG),
            (-0.4, LEG - 2.8),
        ],
        F,
        WF - F,
    ),
    cq.selectors.NearestToPointSelector((14.3, 40.2, 113.6)),
    3.0,
)
pad = yzp(
    [
        (20.0, 76),
        (33.0, 76),
        (34.2, 77.2),
        (34.2, 79.6),
        (40.2, 85.6),
        (40.2, 110.6),
        (37.2, 113.6),
        (28.0, 113.6),
        (22.8, Iz + 4),
        (20.0, Iz + 4),
    ],
    WF - 0.01,
    19.7 - WF,
)  # thicker beside the middle 48T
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
        (LIP, 101),
        (LIP, LZ),
        (Iy + 3.0, LZ),
        (Iy + 3.0, Iz + 4),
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
body9 = union(wall, pad, leg, root, side, spine, front, toe, hump, nose, cap9, brace)


def slot(r, z, x, x1):  # round-bottomed slot, open at the top
    return union(cx(r, x, x1 - x, Iy, z), box((x + x1) / 2, Iy, z, x1 - x, 2 * r, 40))


def seat(x, x1):
    return slot(RS, Iz - SHIM, x, x1)  # the curved shim lies on the round floor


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
    slid(K, 14.4, F - 8, 8.25),
    *WIREBOX,
    seat(5.35, 10.95),
    seat(44.55, 50.55),
    slot(3.4, Iz, 3, 6),
    slot(3.4, Iz, 49.5, 52.5),
    box(4.18, Iy + 10, Iz - 3.4, 2.36, 20, 20),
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
    box((21.8 + 40.2) / 2, yy - 20, zz, 18.4, 40, 60),
    box((28.7 + 40.2) / 2, yy - 20, 70, 11.5, 40, 30),
    at(S, 8.13, 40.1, 45.75 - 40.1),
    at(S, 6.2, 45, 2.0),
    at(S, 3.1, 45, 6),
    slid(M, 7.3, F - 1, WF - F + 2),
    slid(M, 7.6, WF - 0.01, 29.0 - WF),
]
for p in E:
    cutters += [
        slid(p, 1.75, F - 1, 11),
        slid(p, 4.4, F - 1.4, 1.65),
        slid(p, 3.2, -3, F + 2),
    ]
cutters += [
    slid(E[1], 2.9, WF - 2.7, 5),
    slid(E[0], 2.9, WF - 2.7, 2.65, IN, 10.0),
]  # upper nut goes in from the front, lower one slides up a slot from underneath
for x, y in FEET:
    cutters += [cz(2.22, 75, 20, x, y)]
cutters += [
    cz(4.35, 86.5, 40, *FEET[1]),
    box(45, -29.6, 86.5, 20, 20, 40),
]  # the left screw head sits on an open pad
# Existing cover screws: captive nut on the motor side, tapped pilot on the other. Pockets for the yoke's two bumps are long enough for the slide.
nutpocket = tr(onx(polygon(0, 0, 0, 5.85, 2.8)), (41.2, 15, 81.5))
b = nutpocket.BoundingBox()
cutters += [
    nutpocket,
    box(42.6, 15, 75, 2.8, 5.85, 6.5),
    cx(1.75, 38, 12, 15, 81.5),
    cx(1.3, 40.6, 12, -15, 81.5),
    box(42.63, 15 + SLIDE / 2, 75, 3.1, 6.2 + SLIDE, 3.9),
    box(42.63, -15 + SLIDE / 2, 75, 3.1, 6.2 + SLIDE, 3.9),
]
# Motor lead: under the motor wall, up behind the front foot, over the block and down the yoke's cable slot
cutters += [box(12, 25.9, 75, 60, 8.0, 3.7), box(32.3, 25.9, 75, 7.4, 8.0, 20)]
cutters += [
    *[cz(18.9, 75, 2.5, 0, q) for q in (0, SLIDE / 2, SLIDE)],
    yzp([(-31, 75.9), (-26.8, 75.9), (-29.2, 78.3), (-31, 78.3)], 30, 25),
    yzp([(33.4, 75.9), (34.6, 75.9), (34.6, 77.2)], -20, 80),
]
body9 = cut(body9, *cutters).clean()
parts9 = sorted(body9.Solids(), key=lambda s: -s.Volume())
body9 = parts9[0]
spacer = cut(
    cz(3.9, 0, 1.1), cz(2.6, -1, 3)
)  # two, between each middle bearing and its pulley. They set where the belts run


def shim(
    t,
):  # crescent on end, as printed: outside fits the seat, inside fits the bearing, t thick in the middle
    s = cut(cz(RS - 0.04, 0, 4.9), cz(8.03, -1, 7, 0, t))
    return s.intersect(
        cq.Workplane("XY")
        .polyline([(0, 2), (-12, -10), (12, -10)])
        .close()
        .extrude(5)
        .val()
    )


shims = {t: shim(t) for t in (0.6, 0.8, 1.0, 1.2, 1.4)}
if __name__ == "__main__":
    print(
        bbox(body9),
        body9.isValid(),
        "pieces",
        [round(s.Volume(), 1) for s in parts9],
        round(body9.Volume() / 1000, 1),
        "cm3",
    )
