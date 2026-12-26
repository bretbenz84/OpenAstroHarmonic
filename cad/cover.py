"""Cover for the 9:1 drive: one smooth rounded shell over the pulleys. Its edges meet the yoke's roof and rounded rim, and its
back edge is a shallow curve just behind the middle 48T, well clear of the cradle. Below Z 109 it uses the common skirt, with the right wall
shortened beside the motor pocket. Slides on from the front and uses M3x12 left and M3x16 right, viewed from the cover."""

import numpy as np
from geometry import bbox, box, cq, cut, cx, cz, source
from layout import WR, I
from service import COVER_SEAT, COVER_Y, COVER_Z

WALL = 2.4  # roof thickness
ROOF, RIM = 117.9, 6.0  # the yoke's roof height and rim rounding, so the seams line up
CREST = I[1] + WR + 0.9 + WALL  # as low as the middle 48T allows
SPLIT = 109.0  # the common skirt is kept below this
HALF = 34.65  # half width of the common skirt
BACK, BOW = (
    17.9,
    2.55,
)  # back edge at the middle, and how much further forward it is at the sides
X0, X1_ = 30.0, 76.0  # the crest starts to fall at X0


def roof(x, y):
    h = np.where(
        x < X0, 1.0, (1 + np.cos(np.pi * np.clip((x - X0) / (X1_ - X0), 0, 1))) / 2
    )
    f = np.clip(1 - (np.abs(y) / HALF) ** 2.6, 0, None) ** 1.3
    return ROOF + (CREST - ROOF) * h * f


def skin(z, xs, ys):
    return cq.Face.makeSplineApprox(
        [
            [cq.Vector(x, y, float(z[i, j])) for j, y in enumerate(ys)]
            for i, x in enumerate(xs)
        ],
        tol=0.01,
        minDeg=3,
        maxDeg=6,
    )


def below(face):  # solid from the surface straight down
    return cq.Solid.extrudeLinear(face, cq.Vector(0, 0, -60))


def grid(t, xs, ys):  # the roof moved inward by t, measured square to its surface
    x, y = np.meshgrid(xs, ys, indexing="ij")
    u, v = x, y
    e = 1e-3
    for _ in range(60):
        gx, gy = (
            (roof(u + e, v) - roof(u - e, v)) / (2 * e),
            (roof(u, v + e) - roof(u, v - e)) / (2 * e),
        )
        n = np.sqrt(1 + gx**2 + gy**2)
        u, v = (u + x - t * gx / n) / 2, (v + y - t * gy / n) / 2
    return roof(u, v) - t / n


xs, ys = np.linspace(8, 72, 41), np.linspace(-40, 40, 51)


def rounded(s, r):  # round the front rim, where the roof meets the curved wall
    e = [
        e
        for e in s.Edges()
        if e.BoundingBox().zmin > SPLIT + 3 and e.BoundingBox().xmax > 58
    ]
    assert len(e) == 1, [bbox(q) for q in e]
    return s.fillet(r, e)


def front(r, h, x0, z):
    return cz(r, z, 60).intersect(box(x0 + 40, 0, z, 80, 2 * h, 60))


outer = rounded(
    below(skin(grid(0, xs, ys), xs, ys)).intersect(front(62.0, HALF, 8, SPLIT)).clean(),
    RIM,
)
inner = rounded(
    below(skin(grid(WALL, xs, ys), xs, ys))
    .intersect(front(59.3, 33.0, 9, SPLIT - 0.01))
    .clean(),
    RIM - 1.8,
)
R_ = (HALF**2 + BOW**2) / (2 * BOW)
back = cut(box(0, 0, 60, 60, 90, 120), cz(R_, 50, 140, BACK + R_, 0))
shell = cut(outer, back, inner).clean()
# Restore the smooth skirt under both original bosses. Keep the two
# head recesses symmetric and clear the projecting left M4 mounting pad.
patch = box(56, 0, 75, 16, 41, 24)
wall = cz(62, 76.35, 25).cut(cz(59.25, 75, 28))
lower = source("cover-skirt").cut(patch).fuse(wall.intersect(patch)).clean()
for y in (-COVER_Y, COVER_Y):
    boss = cx(4.65, 48.5, 14, y, COVER_Z)
    web = box(55.5, y, COVER_Z, 14, 3.4, 14.5)
    support = boss.fuse(web).intersect(cz(61.5, 75, 26))
    if y < 0:
        support = support.cut(box(49, -25.55, 75, 3, 10, 24))
    lower = lower.fuse(support).cut(
        cx(1.75, 47, 15, y, COVER_Z),
        cx(3.35, COVER_SEAT, 12, y, COVER_Z),
    )
assert lower.Volume() > 10000
hood9 = lower.fuse(shell).cut(box(25.5, 36, 70, 11.2, 8, 45.5))
hs = sorted(hood9.Solids(), key=lambda s: -s.Volume())
hood9 = hs[0]
lip = max(
    (
        e
        for e in hood9.Edges()
        if e.BoundingBox().xmax < 21 and e.BoundingBox().ylen > 50
    ),
    key=lambda e: e.BoundingBox().zmax,
)
hood9 = hood9.fillet(1.8, [lip])  # soft back edge
assert hood9.Volume() > 19000 and hood9.isValid() and len(hood9.Solids()) == 1
if __name__ == "__main__":
    print(bbox(hood9), "pieces", [round(s.Volume()) for s in hs], "crest", CREST)
