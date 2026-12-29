"""Same keeper on both ears, rotated 180 degrees. Angles in degrees."""

from geometry import cq, cx, cut, tr, union, xy
from layout import E, K


def wide_keeper(i, t, move, nut_shape):
    p = move(E[i], t)
    center = move(K, t)
    theta = 50 + 180 * (1 - i)

    def pt(a, r):
        return xy(r, a + theta)

    # Leave the short side clear of the lower motor wall and the yoke.
    a, b = -21, 38
    wing = (
        cq.Workplane("YZ", origin=(6.1, *center))
        .moveTo(*pt(a, 16.7))
        .threePointArc(pt(0, 16.7), pt(b, 16.7))
        .lineTo(*pt(b, 13.5))
        .threePointArc(pt(0, 13.5), pt(a, 13.5))
        .close()
        .extrude(3.55)
        .val()
    )
    blank = union(cx(4.32, 6.1, 3.55, *p), wing)
    body = cut(
        blank,
        cx(14.22, 5, 6, *center),
        cx(1.85, 5, 6, *p),
        tr(nut_shape(i, 5.8, 4), (7.05, *p)),
    )
    # Two shallow crush ribs, 5.40 mm between tips for a 5.50 AF nut.
    # The clear final 0.6 mm of pocket depth starts the nut square.
    ribs = []
    for side in (60, 240):
        u, v = pt(side, 3.02)
        ribs.append(cx(0.32, 7.0, 2.05, p[0] + u, p[1] + v))
    return union(body, *ribs)
