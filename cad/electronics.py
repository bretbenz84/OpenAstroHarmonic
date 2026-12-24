"""Display retainer, GPS receiver, antenna cover and USB trim."""

from geometry import (
    X,
    around,
    box,
    cap,
    cq,
    cut,
    cx,
    cy,
    cz,
    onx,
    ony,
    polygon,
    rot,
    tr,
    union,
)

USB_Y, USB_Z = -13.427, 14.28
GPS_U = 79.1
GPS_SCREWS = [(68.5, -19.2), (68.5, 19.2)]


def diag(s):
    return around(s, 45)


def corner(u, w, z, l, t, h, r=0):
    return diag(box(u, w, z, l, t, h, r))


def port(x, y, z, length, width, height, r):
    return tr(onx(box(0, 0, 0, height, width, length, r)), (x, y, z))


def lid_cover(gap=0, z=45, height=5):
    # Single rounded trapezoid following the growing corner and covering both fasteners.
    u, v = 63.3 - gap, 95.0 + gap
    slope = 7.9 / 31.7
    d = gap * (1 + slope**2) ** 0.5
    a, b = 25 + d + gap * slope, 17.1 + d - gap * slope
    p = (
        cq.Workplane("XY", origin=(0, 0, z))
        .polyline([(u, -a), (v, -b), (v, b), (u, a)])
        .close()
        .extrude(height)
    )
    return diag(p.edges("|Z").fillet(5.15 + gap).val())


RX, RZ = 9.0, 22.4
RY = 52.85
RX_HOLES = [(RX + dx, RZ + dz) for dz in [-10.5, 10.5] for dx in [-16.25, 16.25]]
FEET = [(RX + dx, 42.0) for dx in [-8.4, 8.4]]


def rxbox(x, y, z, l, t, h, r=0):
    return tr(ony(box(0, 0, 0, l, h, t, r)), (x, y, z))


Y0, Z0 = USB_Y, USB_Z


def rounded(x, depth, width, height, r, dy=0):
    return port(x, Y0 + dy, Z0, depth, width, height, r)


# 0.1 mounting tape against wall X59.3. Rear mask includes its adhesive.
frame = cut(rounded(57.14, 2.06, 18.4, 10.6, 3.2), rounded(56, 5, 13.8, 6.4, 2.9))
blank = cut(rounded(60.5, 2.50, 32.6, 9.2, 2.4, 8), cx(3, 61.6, 3, Y0 + 25.5, Z0))


def reinforced(studs, by):
    # The front pads stay on the same plane. The deep beam sits ABOVE the
    # tallest socket, where the lid ribs stop short of the display wall.
    beam = box(-1, -52.35, 33.55, 44, 6.7, 6.45, 1.2)
    left = box(-20, -51.75, 12, 7.6, 7.9, 28, 1)
    right = box(3.15, -54.6, 10.6, 6.5, 2.2, 26, 0.45)
    # Lower return clears both the USB overhang and the central chip row
    # during the vertical slide. Leave the connection end of the LCD open.
    low = union(
        box(3, -52.75, 10.6, 6.8, 5.9, 3.8, 0.55),
        box(-6, -51.8, 10.6, 24, 4, 3.8, 0.6),
        box(-12, -53.5, 10.6, 12, 4.4, 3.8, 0.5),
    )
    spine = box(-17.5, -44.4, 14.5, 3, 17.8, 15, 0.7)
    # Broad side cheeks join the full height of both screw towers.
    body = union(
        beam,
        left,
        right,
        low,
        spine,
        box(-20, -46.1, 12, 7.6, 11, 19, 1.1),
        box(23.15, -46.5, 12, 6.9, 11.8, 19, 1),
        box(23.15, -49.5, 29, 6.9, 5.8, 5.55, 0.6),
        box(21.5, -51.2, 32.2, 4, 4.8, 7.8, 0.6),
        box(19.4, -52.3, 32.2, 3.2, 6.8, 7.8, 0.4),
    )
    # Preserve the tap locations, head bearing faces and straight driver paths.
    body = cut(body, box(-13.4, -44, 12.95, 5.2, 19.2, 22.26), cz(5.75, 9, 35, 26, by))
    for t in studs:
        body = cut(body, cz(1.7, 9, 34, t, -44.5), cz(3.25, 31, 14, t, -44.5))
    return body


bracket = reinforced([-20, 22.8], -57.4)


def clear(a, b, label):
    assert a.intersect(b).Volume() < 0.0001, label


def hexY(x, y, z, af, h):
    return tr(ony(polygon(0, 0, 0, af, h)), (x, y, z))


face = 50.6
back = 58.35
zc = 27.2
plate = rxbox(RX, 54.4, zc - 0.125, 39.8, back - 54.4, 28.55, 2.5)
board = rxbox(RX, face, zc, 36.56, 1.29, 25.95, 0.4)
hardware = {}
for i, (x, y) in enumerate(FEET):
    # Drop behind the fixed post, leaving the full board width clear.
    foot = box(x, 42.95, 13.5, 8.2, 9.1, 4, 0.75)
    heel = box(x, 51.975, 8.25, 8.2, 12.75, 4.1, 0.55)
    leg = box(x, 46.975, 10, 8.2, 2.75, 6, 0.45)
    spine = box(x, 56.375, 9, 8.2, 3.95, 10, 0.5)
    plate = union(plate, foot, heel, leg, spine)
    plate = cut(plate, cz(1.75, 12, 9, x, y))
    clear(plate, cz(3.05, 17.5, 40, x, y), "foot access")
    hardware[160 + i] = union(cz(1.47, 7.5, 10, x, y), cap(2.75, 17.5, 3, 2.5, x, y))
for i, (x, z) in enumerate(
    [(RX + dx, zc + dz) for dz in (-10.475, 10.475) for dx in (-15.78, 15.78)]
):
    plate = union(plate, cy(2.8, face + 1.29, 3, x, z))
    plate = cut(plate, cy(1.72, 50, 10, x, z), hexY(x, 55.55, z, 5.95, 4))
    board = cut(board, cy(1.6, 49, 6, x, z))
    head = tr(rot(cap(2.75, 0, 3, 2.5), X, 90), (x, face, z))
    hardware[152 + i] = union(cy(1.47, face, 8, x, z), head)
    hardware[156 + i] = cut(hexY(x, 55.55, z, 5.5, 2.4), cy(1.55, 54, 6, x, z))
    clear(plate, hexY(x, 55.55, z, 5.5, 8), "nut loading")
    clear(plate, cy(2.85, 16, face - 16, x, z), "board screw insertion")
assert plate.isValid() and len(plate.Solids()) == 1

cover = cq.Workplane(obj=lid_cover()).edges(">Z").fillet(0.65).val()
# Preserve the flat print face, screw lands and pad positions.
roof = 0.60
cover = cut(cover, corner(GPS_U, 0, 40, 27.6, 27.6, 50 - 40 - roof, 1.6))
for u in (70.8, 87.4):
    for b in (-1, 1):
        cover = union(cover, corner(u, b * 13.6, 41.55, 2.6, 1.2, 4, 0.2))
for i, (u, w) in enumerate(GPS_SCREWS):
    cover = cut(cover, diag(cz(1.72, 43, 10, u, w)), diag(cz(3.08, 46.5, 10, u, w)))
