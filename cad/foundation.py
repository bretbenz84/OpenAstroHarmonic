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
# Remove the old AZ guide stop boss and fill the bolt bore flush with the deck.
lid = cut(lid, cz(4.95, 32, 10, -37.9, -42.25))
lid = union(lid, cz(3.3, 42, 8, -37.9, -42.25))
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

# Two underside screws outside the 63 mm saddle. Dimensions are in the
# assembly frame. Only the GPS position mirrors with the display.
GPS_FIX = (33.55, 58.3)
AZ_FIX = (-58.1, 34.15)
GPS_NUT = xy(68.5, 45)
GPS_NUT = (GPS_NUT[0] - 19.2 / 2**0.5, GPS_NUT[1] + 19.2 / 2**0.5)


def lid_sites(left=False):
    sign = -1 if left else 1
    return [(GPS_FIX[0], sign * GPS_FIX[1]), AZ_FIX, (-54.75, -40.6),
            (-32, -57.4), (32.7, -sign * 57.4), (49, -sign * 44)]


def antenna_keepout():
    # Clearance for the diagonal PCB edge during vertical extraction.
    return around(box(65, -19.8, 10, 100, 68.6, 40), 45)


def gps_leg():
    # The leg leans toward the existing cover nut boss at its upper end.
    x, y = GPS_FIX
    u, v = GPS_NUT
    ramp = (cq.Workplane("XY", origin=(x, y, 25))
            .circle(4.0).workplane(offset=11.45).center(u-x, v-y)
            .circle(4.85).loft(ruled=True).val())
    stem = box(x, y, 16, 8.1, 8.1, 9, 0.5)
    # Face down, layers grow toward decreasing Z. Expand from the round
    # neck at 1 mm per mm until all four corners of the nut block are supported.
    shoulder = cq.Solid.makeCone(13, 4, 9, (x, y, 16), Z)
    return cut(union(stem.intersect(shoulder), ramp), antenna_keepout())


def service_lid(s):
    for x, y in [(37.2, 44), (-16, 57.4)]:
        s = union(s, cz(4.25, 42, 8, x, y))
    # Side-load the existing GPS cover nut before fitting the lid.
    slot = tr(around(box(5, 0, 36.45, 10, 5.85, 3.25), 165), (*GPS_NUT, 0))
    # Load the M3 nut from +X (the USB end), flat sides along the slot.
    x, y = GPS_FIX
    trap = union(polygon(x, y, 20.1, 5.85, 2.85),
                 box(x + 5, y, 20.1, 10, 5.85, 2.85))
    s = cut(union(s, gps_leg()), slot, trap, cz(1.72, 15, 11, x, y))
    # Extend the AZ bracket to the case floor, clear of the motor bolts.
    lug = box(-56.65, 33.25, 7, 9.2, 7.5, 13, 1)
    bevel = (cq.Workplane("XZ", origin=(0, 39, 0))
             .polyline([(-63, 15.5), (-57, 21.5), (-63, 22)])
             .close().extrude(12).val())
    lug = cut(lug, box(-51, 32, 8, 13, 12, 14), bevel)
    return cut(union(s, lug), cz(1.8, 6, 9, *AZ_FIX))


def service_housing(s, left=False):
    x, y = GPS_FIX
    u, v = GPS_NUT
    # The entire leg passes upward through this tapered relief.
    sweep = (cq.Workplane("XY", origin=(x, y, 25)).circle(4.45)
             .workplane(offset=11.45).center(u-x, v-y).circle(5.35)
             .loft(ruled=True).val())
    gps_cut = union(box(x, y, 16, 9, 9, 28, 0.6), sweep, cz(5.35, 36.45, 8, u, v),
                    cz(1.72, 7.5, 10, x, y), cz(3.15, -1, 9, x, y))
    seat = box(x, y, 6, 8.1, 8.1, 10, 0.6)
    if left:
        seat, gps_cut = seat.mirror("XZ"), gps_cut.mirror("XZ")
    s = cut(union(s, seat), gps_cut)
    return cut(s, box(-57, 33.25, 7, 9.5, 8.5, 37, 1),
               cz(2.25, 4, 5, *AZ_FIX), cz(3.9, -1, 5.8, *AZ_FIX))


lid = service_lid(lid)




def down(s):
    return tr(s, (0, 0, -rise))


def vol(a, b):
    return a.intersect(b).Volume()


def clear(a, b, label):
    v = vol(a, b)
    assert v < 1.0e-4, (label, v)


def valid(s):
    assert s.isValid() and len(s.Solids()) == 1


def gps_pads(housing, side):
    """Build the carrier feet on the left or refill the right shell's nut slots."""
    for x in (0.6, 17.4):
        housing = union(
            housing,
            box(x, side * 41.6, 6, 9.4, 7.2, 7.5, 0.65),
            box(x, side * 40.85, 6, 9.4, 8.7, 4.5, 0.65),
        )
        # M3 x 10 through a 4 mm foot. Leave 1 mm below the screw tip.
        housing = cut(housing, cz(1.3, 6.5, 8, x, side * 42))
    return housing


rise = 6.0
seam = 0.5
pad = -rise
rim = pad + 0.5
angles = [0, 50, 110, 180, 230, 310]
sites = [xy(46, a) for a in angles]
deck = gps_pads(source("housing-shell"), 1)
# The right-hand reference shell includes the retired GPS lid post and web.
# Trim to the original inner wall before adding the underside screw seat.
corner_void = union(cz(26.3, 7, 36, 33, 33), box(32, 49.3, 7, 2, 20, 36))
deck = cut(deck, cz(5, 7, 36, 37.2, 44),
           box(37.2, 51, 7, 9, 18, 23, 1).intersect(corner_void))
deck = union(deck, cz(1.95, 24, 18, -16, 57.4))
deck = service_housing(deck)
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
# M4 x 8 socket screws enter from below. Flats face the left MPU recess.
head_z = -1.60
nut_z = 3.05
length = 8.0


def saddle_hex(x, y, af, height):
    return rot(polygon(x, y, nut_z, af, height), Z, 30, (x, y, 0))


def saddle_housing(body, left=False):
    for x, y in sites:
        body = cut(body, cz(2.28, -1, 8, x, y), saddle_hex(x, y, 7.4, 4.05))
    if left:
        # Open the 0.083 mm sliver to the MPU recess above the nut shoulder.
        body = cut(body, box(-11.8, sites[2][1], 4.1, 1, 3.2, 3))
    for x, y in sites:
        clear(body, saddle_hex(x, y, 7, 45), "nut insertion")
        clear(body, cz(2, head_z, length, x, y), "screw entry")
        assert vol(body, polygon(x, y, nut_z, 7, 3.2)) > 1
    return body


deck = saddle_housing(deck)
bolts = []
nuts = []
for x, y in sites:
    foot = cut(foot, cz(2.28, -7, 9, x, y), cz(4, -7, 7 + head_z, x, y))
    head = cap(3.5, head_z, 4, 3, x, y).mirror("XY", (0, 0, head_z))
    screw = union(cz(2, head_z, length, x, y), head)
    nut = cut(saddle_hex(x, y, 7, 3.2), cz(2.01, -7, 16, x, y))
    bolts.append(screw)
    nuts.append(nut)
    clear(foot, screw, "saddle screw")
    clear(foot, cz(3.5, -45, 45 + head_z, x, y), "head insertion")
    assert screw.BoundingBox().zmin > pad
    assert nut.BoundingBox().zmax <= screw.BoundingBox().zmax < 7

valid(deck)
valid(foot)
clear(deck, foot, "seam")
clear(deck, lid, "lid")
clear(foot, tripod, "tripod")


def lid_hardware(left=False):
    """Bottom-entry GPS screw and AZ screw, four top screws, GPS post nut."""
    gps, az, *above = lid_sites(left)
    def underside(pt, radius, seat, length, head, height, key):
        return union(tr(rot(cap(head, 0, height, key), (1, 0, 0), 180),
                        (*pt, seat)), cz(radius, seat, length, *pt))
    return [
        underside(gps, 1.5, 8, 16, 2.75, 3, 2.5),
        underside(az, 1.75, 4.8, 8, 3.5, 4, 3),
        *[union(cap(3.5, 45.6, 4, 3, x, y), cz(1.75, 29.6, 16, x, y))
          for x, y in above],
        cut(polygon(*gps, 20.1, 5.5, 2.4), cz(1.55, 19, 5, *gps)),
    ]
