"""Motor service hardware. Front is +X. Ear 0 is below the motor."""

from geometry import (
    X,
    Y,
    cap,
    cq,
    cut,
    cx,
    cyl,
    cz,
    m,
    onx,
    polygon,
    rot,
    tr,
    union,
    xy,
)
from layout import E, K

D = xy(1, -42)
SEAT = 15.0
# A removable eccentric. The bottom of the pin socket is blind.
PIVOT = (30.5, 113.0)
ECC = 1.77
RADIUS = 4.60
# Lower socket is straight through. The upper ball key clears the cheek.
SLOPES = ((0, 0), (-0.37, -0.08))
COVER_Y = 19.0
COVER_Z = 81.6
COVER_SEAT = 54.65


def move(p, t):
    return (p[0] + t * D[0], p[1] + t * D[1])


def eccentric(angle=0):
    # Viewed from the cover side, rotate counterclockwise from low lift.
    dy, dz = xy(ECC, 138 + angle)
    disk = cx(RADIUS, 15.1, 4.85, PIVOT[0] + dy, PIVOT[1] + dz)
    pivot = cx(2.45, 11.55, 3.65, *PIVOT)
    socket = tr(rot(onx(polygon(0, 0, 0, 3.2, 5)), X, -42), (16.05, *PIVOT))
    return cut(union(disk, pivot), socket)


def cam_lift(angle):
    dy, dz = xy(ECC, 138 + angle)
    a = E[1][0] - PIVOT[0] - dy
    b = E[1][1] - PIVOT[1] - dz
    return (
        m.sqrt((RADIUS + 2.75) ** 2 - (a * D[1] - b * D[0]) ** 2) - a * D[0] - b * D[1]
    )


def driver(i, t, r=1.7, length=75):
    y, z = move(E[i], t)
    u, v = SLOPES[i]
    x = SEAT + 1.75
    return cyl(r, (x, y, z), (x + length, y + u * length, z + v * length))


def fastener():
    return onx(union(cz(1.5, -8, 8), cap(2.75, 0, 3, 2.5)))


def ear_screw(i, t):
    return tr(fastener(), (SEAT, *move(E[i], t)))


def nut_shape(i, af, h):
    # A flat parallel to the motor can keeps the nut clear of it.
    return rot(onx(polygon(0, 0, 0, af, h)), X, 50 + i * 180)


def ear_nut(i, t):
    return tr(cut(nut_shape(i, 5.5, 2.4), cx(1.5, -1, 5)), (7.4, *move(E[i], t)))


def keeper(i, t=0):
    # Flat back against the can prevents rotation. The nut bears directly
    # on the steel ear. A 1 mm floor keeps it in the pocket while loosened.
    p = move(E[i], t)
    blank = cx(4.32, 6.1, 3.55, *p)
    return cut(
        blank,
        cx(14.22, 5, 6, *move(K, t)),
        cx(1.85, 5, 6, *p),
        tr(nut_shape(i, 5.8, 4), (7.05, *p)),
    )


def service_set():
    """Print the two caps, two nut keepers and the removable cam."""
    from bearing_caps import flat_caps

    def flat(s, x):
        q = s.BoundingBox()
        return tr(s, (x - (q.xmin + q.xmax) / 2, -(q.ymin + q.ymax) / 2, -q.zmin))

    return cq.Compound.makeCompound(
        [flat(rot(keeper(i), Y, -90), x) for i, x in enumerate((-13, 0))]
        + [flat(rot(eccentric(), Y, 90), 13)]
        + [tr(q, (-13, 10, 0)) for q in flat_caps()]
    )
