"""Swing pivot, thrust bearing and azimuth motion hardware."""

from geometry import Y, Z, around, box, cq, cut, cy, cz, ony, rot, tr, union


def annular_profile(profile):
    return (
        cq.Workplane("XZ").polyline(profile).close().revolve(360, (0, 0), (0, 1)).val()
    )


def lower_register():
    # Dry stop at Z47.2. A shallow band on the outside takes three tiny
    # spots of epoxy well below the washer. Keep the two straight lands.
    return annular_profile(
        [
            (39.12, 47.6),
            (39.52, 47.2),
            (40.4, 47.2),
            (40.8, 47.6),
            (40.8, 48.1),
            (40.55, 48.35),
            (40.55, 48.95),
            (40.8, 49.2),
            (40.8, 54.2),
            (39.72, 54.2),
            (39.12, 53.6),
        ]
    )


Z0 = 50
Z1 = 66
LIP = 2.5
FLANGE = 3.25
POST = Z1 + LIP - (13 - FLANGE)
CAP = Z1 + LIP + FLANGE
YB = (-8.5, 8.5)
inner_locator = annular_profile(
    [
        (20, 50),
        (22.5, 50),
        (22.5, 49.2),
        (22.9, 48.8),
        (25.1, 48.8),
        (25.5, 49.2),
        (25.5, 50),
        (28.35, 50),
        (28.35, 53.6),
        (27.95, 54),
        (20.4, 54),
        (20, 53.6),
    ]
)
ped = annular_profile(
    [(13.4, 50), (17.4, 50), (17.4, POST - 1.2), (16.2, POST), (13.4, POST)]
)
# OAE AZ_coupler.STL bearing pilot and 0.5 mm lead-in, proven on the owner's print.
PILOT = 29.90 / 2
hub = annular_profile(
    [
        (0, 48.4),
        (12.8, 48.4),
        (13.15, 48.75),
        (13.15, POST + 0.4),
        (PILOT - 0.5, POST + 0.4),
        (PILOT, POST + 0.9),
        (PILOT, CAP),
        (16.2, CAP),
        (16.2, CAP + 0.6),
        (17.4, CAP + 1.8),
        (17.4, 75.7),
        (17.1, 76),
        (0, 76),
    ]
)
hub = cut(
    hub, *[cz(2.75, 46, 32, 0, y) for y in YB], *[cz(4.6, 70.6, 8, 0, y) for y in YB]
)
angles = range(65, 360, 90)


def sectors(ri, ro, z, h, start, span):
    w = (
        cq.Workplane("XZ")
        .polyline([(ri, z), (ro, z), (ro, z + h), (ri, z + h)])
        .close()
        .revolve(span, (0, 0), (0, 1))
        .val()
    )
    return [around(w, a + start) for a in angles]


rim = annular_profile(
    [(39.25, 55.5), (40.80, 55.5), (40.80, 60.8), (37, 60.8), (39.25, 59.0)]
)
ears = sectors(40.5, 43, 58.4, 2.4, -16, 32)
retainer = union(rim, *ears)

P = (-20, 0, 150)
OUTER = 32.5


def profile(points):
    return tr(ony(annular_profile(points)), P)


def flip(s):
    return rot(s, Z, 180, P)


west = profile(
    [(6.2, OUTER), (7.8, OUTER), (7.8, 33.3), (9, 34.5), (9, 34.9), (6.2, 34.9)]
)
east = flip(west)

AZ_X, AZ_Z = -46.7, 31.05
x, z = AZ_X, AZ_Z
gx, gz = x + 8.8, z - 6.6


def guide(r, a, b):
    return cy(r, a, b - a, gx, gz)


def axis(r, a, b):
    return cy(r, a, b - a, x, z)


boss = box(x, -1.95, 24.25, 13.8, 11.8, 17, 1.1)
neck = cz(4.8, 40.9, 5.5, x)
body = union(
    boss, neck, guide(6.9, -7.85, 5.15), box(x + 4.4, -1.95, 21.4, 10, 11.8, 10, 1)
)
slider = cut(
    body,
    guide(5.075, -12, 6),
    axis(3.15, -12, 6),
    cq.Solid.makeCone(3.55, 3.15, 0.4, (x, -7.85, z), Y),
    cz(2.59, 37.4, 15, x),
)
