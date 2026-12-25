"""Tripod and electronics interfaces. All heights share the lid datum."""

from geometry import (
    Z,
    around,
    box,
    cap,
    cq,
    cut,
    cz,
    polygon,
    ring,
    rot,
    source,
    tr,
    union,
    xy,
)


def print_socket(x, y, r, small, z):
    # With the deck face down, the circular recess closes first to a slot,
    # then to a square, then to a circle in two 0.2 mm print layers.
    # Keep a full, flat seat for the head on both sides of the slot.
    d = small * 2
    return union(
        cz(r, z, 8, x, y),
        cz(r, z - 0.2, 0.4, x, y).intersect(box(x, y, z - 0.25, d, 2 * r + 0.2, 0.6)),
        box(x, y, z - 0.4, d, d, 0.6),
    )


by = -57.4
post = 32.7
lid = source("lid-shell")
lid = cut(lid, cz(2.25, 32, 23, post, by), print_socket(post, by, 4.1, 2.25, 45.6))
lid = cut(lid, box(-43.5, 57.4, 41, 18, 6.6, 11, 1.2), box(54, 0, 30, 9.5, 19, 30, 1.5))

# Five 6 mm wide ribs project 7 mm from the Z42 underside. Keep the
# hub intact and ramp down to 3.6 mm at 45 degrees for cable clearance.
def relieve_lid_ribs(shape):
    tool = (
        cq.Workplane("XZ", origin=(0, 3.25, 0))
        .polyline([(17, 34), (50, 34), (50, 38.4), (21.4, 38.4)])
        .close()
        .extrude(6.5)
        .val()
    )
    return cut(shape, *(around(tool, angle) for angle in (0, 55, 118, -108, -60)))


lid = relieve_lid_ribs(lid)



def down(s):
    return tr(s, (0, 0, -rise))


def vol(a, b):
    return a.intersect(b).Volume()


def clear(a, b, label):
    v = vol(a, b)
    assert v < 1.0e-4, (label, v)


def valid(s):
    assert s.isValid() and len(s.Solids()) == 1


rise = 6.0
seam = 0.5
pad = -rise
rim = pad + 0.5
angles = [0, 50, 110, 180, 230, 310]
sites = [xy(46, a) for a in angles]
deck = source("housing-shell")
deck = union(deck, cz(12, seam, 7 - seam))
deck = cut(deck, cz(7.2, -1, 3.8))
valid(deck)
boss = source("tripod-boss")
foot = union(boss, cz(55.25, pad, seam - pad), cz(63, rim, seam - rim))
foot = cut(foot, polygon(0, 0, pad - 0.25, 19.6, rise + 2))
valid(foot)
tripod = down(
    union(
        ring(63, 33, -6, 6),
        ring(63, 56, 0, 0.5),
        ring(63, 15, -20, 14),
        ring(53, 15, -36, 16),
    )
)
nut12 = down(cut(polygon(0, 0, -8, 18.75, 9.85), cz(6, -10, 16)))
stud = down(cz(5.95, -49, 56.5))
clear(foot, tripod, "flush interface")
clear(foot, nut12, "M12 pocket")
clear(deck, stud, "M12 reach")
clear(foot, stud, "M12 reach")
clear(foot, polygon(0, 0, pad - 8, 18.75, 35), "M12 insertion")
for x, y in sites:
    q = cz(6, seam, 7 - seam, x, y)
    assert abs(vol(q, deck) - q.Volume()) < 1e-4
    clear(deck, cz(5.8, 7, 43, x, y), "driver")


# Optional straight pins cut from spare stock. One slot floats radially
# to avoid forcing two printed center distances to match exactly.
def pocket(i, z, h):
    w = cq.Workplane("XY", origin=(0, 0, z))
    w = w.slot2D(6.4, 5.35) if i else w.circle(2.675)
    return around(tr(w.extrude(h).val(), (35, 0, 0)), 25 + 180 * i)


pins = []
for i in range(2):
    x, y = xy(35, 25 + 180 * i)
    pins.append(cz(2.5, -3.3, 7, x, y))
    deck = cut(deck, pocket(i, -1, 5.2))
    foot = cut(foot, pocket(i, -3.3, 5))
    q = cz(4.3, 4.2, 1.5, x, y)
    assert abs(vol(q, deck) - q.Volume()) < 1.0e-4
    clear(pins[-1], deck, "pin upper")
    clear(pins[-1], foot, "pin lower")
print(
    "Reference lid, M12, pad, stem, pin sockets and six driver paths clear", flush=True
)
# Socket screws from inside empty housing, M4 nuts from the tripod side.
# M4x8, diameter 7 x 4 head, nut AF7 x 3.2. All heights in assembly coordinates.
head_z = 2.7
nut_z = -1.95
length = 8.0
bolts = []
nuts = []
for x, y in sites:
    screw = union(cz(2, head_z - length, length, x, y), cap(3.5, head_z, 4, 3, x, y))
    nut = cut(polygon(x, y, nut_z - 3.2, 7, 3.2), cz(2.01, -7, 8, x, y))
    bolts.append(screw)
    nuts.append(nut)
deck = cut(
    deck,
    *[
        tool
        for x, y in sites
        for tool in (cz(2.28, -1, 8, x, y), cz(4, head_z, 6, x, y))
    ],
)
foot = cut(
    foot,
    *[
        tool
        for x, y in sites
        for tool in (cz(2.28, -7, 9, x, y), polygon(x, y, -7, 7.4, 7 + nut_z))
    ],
)
valid(deck)
valid(foot)
clear(deck, foot, "seam")
clear(deck, lid, "lid")
clear(foot, tripod, "tripod")
for (x, y), s, n in zip(sites, bolts, nuts):
    clear(deck, s, "head")
    clear(foot, s, "shank")
    clear(foot, n, "nut")
    clear(foot, polygon(x, y, -45, 7, 45 + nut_z), "nut insertion")
    clear(deck, cz(3.5, head_z, 45, x, y), "head insertion")
    clear(foot, cz(2, head_z - length, 7, x, y), "screw entry")
    assert vol(foot, rot(n, Z, 30, (x, y, 0))) > 1
    assert n.BoundingBox().zmin >= s.BoundingBox().zmin > pad
    assert s.BoundingBox().zmax < 7
