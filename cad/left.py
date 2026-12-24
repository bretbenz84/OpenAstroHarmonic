"""Left-hand display option. Keep USB, power, saddle, bearing and AZ datums fixed."""

from geometry import around, box, cq, cut, cx, cz, onx, ony, polygon, tr, union, Z
from electronics import reinforced
from foundation import lid as original_lid, sites, pocket, print_socket
import fairing_left as fairing


def flip(s):
    return s.mirror("XZ")


def corner(u, w, z, l, t, h, r=0):
    return around(box(u, w, z, l, t, h, r), 45)


def port(x, y, z, l, w, h, r):
    return tr(onx(box(0, 0, 0, h, w, l, r)), (x, y, z))


def cavity():
    b = box(0, 0, 7, 118.6, 118.6, 44)
    for sx, sy, r in [(1, 1, 34), (1, -1, 30), (-1, -1, 36), (-1, 1, 14)]:
        e = max(
            [e for e in b.Edges() if abs(e.tangentAt().z) > 0.999],
            key=lambda e: sx * e.Center().x + sy * e.Center().y,
        )
        b = b.fillet(r - 3.7, [e])
    return b


def swap_east(shape):
    half = box(55, 0, -10, 110, 220, 100)
    return union(shape.cut(half), flip(shape.intersect(half)))


tie = (-23.4, 57.7)


def make_lid():
    s = swap_east(original_lid)
    s = union(s, cz(4.35, 42, 8, -16, 57.4))
    return cut(s, cz(2.25, 32, 23, *tie), print_socket(*tie, 4.1, 2.25, 45.6))


def make_body():
    raw = fairing.body().intersect(box(0, 0, 2.7, 200, 200, 50)).clean()
    raw = union(raw, cq.Solid.extrudeLinear(fairing.boundary(0.5), [], (0, 0, 2.2)))
    s = cut(swap_east(raw), cavity(), cz(7.2, -1, 3.8))
    print("shell", s.isValid(), flush=True)
    for x, y in [(53, -33.5), (-19, -33.5), (49.4, 33.5)]:
        s = cut(union(s, cz(4.5, 6, 5, x, y)), cz(1.4, 3, 12, x, y))
    s = union(s, box(37.2, -51, 6, 9, 18, 24, 1), box(49, 47.5, 6, 7, 9, 36, 1))
    for x, y in [
        (37.2, -44),
        tie,
        (-54.75, -40.6),
        (-32, -57.4),
        (32.7, 57.4),
        (49, 44),
    ]:
        post = cz(5, 6, 36, x, y)
        if (x, y) == tie:
            post = post.intersect(box(-22.95, 58.6, 5, 6.7, 8.5, 40))
        s = cut(union(s, post), cz(1.8, 25, 20, x, y))
    # Cable mouths kept on the +X wall.
    s = union(s, cx(8.4, 56.8, 5.35, -31, 26))
    s = cut(
        s,
        port(56.2, -13.427, 14.28, 12, 14.4, 6.6, 2.8),
        port(60.3, -5.427, 14.28, 9, 33, 9.6, 2.6),
        cx(6.35, 62.15, 23, -31, 26),
        cx(3.625, 54, 18, -31, 26),
        tr(onx(polygon(0, 0, 54, 11.35, 4.95)), (0, -31, 26)),
    )
    for x in [0.6, 17.4]:
        support = union(
            box(x, -41.6, 6, 9.4, 7.2, 7.5, 0.65),
            box(x, -40.85, 6, 9.4, 8.7, 4.5, 0.65),
        )
        s = cut(
            union(s, support),
            tr(around(polygon(0, 0, 8.2, 5.85, 2.8), 90), (x, -42, 0)),
            box(x, -45, 8.2, 5.9, 6, 2.8),
            cz(1.7, 6.7, 9, x, -42),
        )
    cuts = [
        corner(79.1, 0, 39.7, 29.5, 29.5, 8, 1),
        corner(79.1, 0, 33.7, 24.5, 24.5, 12, 2.5),
        corner(68.3, 11.4, 33.8, 10, 6.6, 11, 1.6),
        *[around(cz(5.7, 35.85, 10, 68.5, w), 45) for w in (-19.2, 19.2)],
        corner(79.1, 0, 33.7, 26.4, 26.4, 7, 0.75),
        corner(64.55, 5.8, 34.9, 5.6, 16, 8, 1),
        *[
            around(cz(2.1, 37.7, 2.4, 79.1 + a, b), 45)
            for a in (-12.6, 12.6)
            for b in (-12.6, 12.6)
        ],
    ]
    for c in cuts:
        s = cut(s, flip(c))
    print("GPS", s.isValid(), flush=True)

    def panel(obj):
        return tr(ony(obj), (0, 63, 22.5))

    window = union(
        cz(16.7, -6, 7),
        cq.Solid.makeCone(16.7, 17.6, 1.1, (0, 0, -1), Z),
        cz(18.1, -8, 6.1),
    )
    s = cut(
        s,
        panel(window),
        box(0, 53.75, 3.05, 24.8, 11.1, 4.4, 1),
        panel(box(22, 0, -5, 9.6, 19.6, 3.1, 0.6)),
    )
    for x, y in studs:
        s = cut(union(s, cz(3.3, 6, 6, x, y)), cz(1.35, 3, 11, x, y))
    s = cut(
        s,
        box(-1.35, 32.2, 4.1, 21.2, 34.5, 5, 1),
        box(-1.35, 34.35, 2.8, 20.8, 3.6, 6, 0.6),
        box(-12, 21, 4.1, 30, 6, 4, 1),
    )
    for x in (-9.45, 6.75):
        s = cut(union(s, cz(2.4, 2.7, 1.4, x, 46.75)), cz(0.82, 1, 5, x, 46.75))
    s = cut(s, pocket(0, -1, 5.2), pocket(1, -1, 5.2))
    return cut(
        s, *[t for x, y in sites for t in (cz(2.28, -1, 8, x, y), cz(4, 2.7, 6, x, y))]
    )


studs = [(-13.5, 50.9), (29.5, 44.5)]


def carrier():
    b = flip(tr(reinforced([], -57.4), (6.7, 0, 0)))
    b = cut(b, box(-10, 32, 10, 15, 11, 24), cz(3.6, 8, 4, *studs[0]))
    # Clearance for the XIAO and rear sockets beside the outer OAE driver.
    b = union(b, box(9.85, 55.8, 14, 6.5, 1.7, 20, 0.45))
    b = cut(
        b,
        box(-6.75, 45, 11.15, 5.3, 20, 23.95, 0.25),
        box(4.15, 44.85, 14.85, 16.3, 20, 18.4, 0.25),
    )
    return cut(
        b,
        *[s for x, y in studs for s in (cz(1.7, 9, 34, x, y), cz(3.25, 31, 14, x, y))],
    )
