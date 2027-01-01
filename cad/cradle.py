"""Altitude cradle: round drive face, slim head, one front slope, smooth back, offset M8 barrel nut."""

from geometry import (
    ALT_Z,
    BUILD,
    FACE,
    RA_PHASE,
    A as STANDARD,
    Y,
    Z,
    arm_port,
    around,
    box,
    cq,
    cut,
    cx,
    cy,
    cz,
    m,
    rot,
    tr,
    union,
    xy,
    xz,
)
from layout import P, rod, rotalt, yy

# Drive origin offsets (X toward the motor, Z up) in mm from the pivot.
OFFSETS = {
    19: (0, 0), 26: (6, 12), 32: (0, 6), 47: (0, 0),
    55: (0, 0), 63: (0, 0), 67: (-7, 3),
}
A = STANDARD
if __name__ == "__main__":
    import argparse

    parser = argparse.ArgumentParser(description="Build one alternative latitude cradle")
    parser.add_argument("angle", type=int, choices=OFFSETS)
    A = parser.parse_args().angle

SHIFT, LIFT = OFFSETS.get(A, (0, 0))
REVERSE = A == 19


def headframe(s):
    origin = (P[0] + SHIFT, 0, P[2] + LIFT)
    placed = tr(rot(around(s, 180), Y, 90 - A), origin)
    return rot(placed, Z, 180, P) if REVERSE else placed


DOWEL_OD = 11.5  # owner's M8 barrel nut, 11.5 x 20
POCKET_WIDTH = 11.7
ARM = (-21.4, 2.0)  # arm stops short of the motor
LEN = 20.0
STOP = 2.4  # the nut ends at 1.9 when its thread is on the rod
NUT_TRAVEL = 0.25
# The nut is centered on the screw line. The rod keeps it from sliding out.
barrel = cut(
    cy(DOWEL_OD / 2, yy - LEN / 2, LEN, P[0], ALT_Z), cx(4.1, P[0] - 20, 40, yy, ALT_Z)
)


def axial(r, lo, hi):
    return cy(r, lo, hi - lo, P[0], P[2])


def pair(s):
    return [s, rot(s, Z, 180, P)]


LAND_R = 28.0  # round drive face, 56 mm across
FLARE = 22.0  # degrees the head widens from the drive face. It prints on that face
WIDE, NARROW, TIP = (
    30.5,
    21.4,
    78.0,
)  # half width at the bearings, half width of the lever, bottom of the lever
# Bench access only. The rear of the loose cartridge swings down around
# the transverse barrel while the coupler end of the rod swings up.
HINGE = (P[0], 0, ALT_Z)
SERVICE_ANGLE = 38


def rock(shape, d):
    return rot(shape, Y, -d, HINGE)


def service_relief():
    # Sweep each half of the shaft from horizontal to its bench limit.
    # Two wedge cores join the round end positions without scalloped walls.
    r = 4.85
    slope = m.tan(m.radians(SERVICE_ANGLE))
    x, _, z = HINGE
    flares = [
        xz([(x, z), (x + dx, z), (x + dx, z + dx * slope)], 0, 2 * r)
        for dx in (-20, 20)
    ]
    end = rock(cx(r, -45, 50, 0, z), SERVICE_ANGLE)
    notch = box(-34, 0, 74, 15.6, 11.2, 11, 1.2)
    return end, notch, *flares


# One smooth back. The side view is a single spline from the top of the drive face, round the
# pivot and down to the end of the lever. The rear view narrows from the pivot to the lever.
def face(u, t):
    """Side-view point u up the drive face from its center and t behind it."""
    angle = STANDARD if REVERSE else A
    n, q = (
        (m.cos(m.radians(angle)), m.sin(m.radians(angle))),
        (-m.sin(m.radians(angle)), m.cos(m.radians(angle))),
    )
    return P[0] + SHIFT + (FACE - t) * n[0] + u * q[0], P[2] + LIFT + (FACE - t) * n[1] + u * q[1]


BACK = [face(LAND_R + 0.3, 0), (-32.6, 170.0), (-37.2, 150.0), (-34.0, 84.0)]
BACK_T = [(-0.7817, -0.6236), None, (0, -1), (0.085, -1)]
if A != STANDARD and not REVERSE:
    BACK[1] = (-36 if A >= 50 else -32.6, 168 + LIFT / 2)
    BACK_T[0] = (-m.cos(m.radians(A)), -m.sin(m.radians(A)))
ROLL = 4.5


def back_skin(width_only=False):
    """Everything in front of the smooth back and inside its outline, edges rolled."""
    w = (
        cq.Workplane("XZ", origin=(0, 60, 0))
        .moveTo(*BACK[0])
        .spline(BACK[1:], tangents=BACK_T, includeCurrent=True)
    )
    side = (
        w.lineTo(-33.4, TIP - 6)
        .lineTo(40, TIP - 6)
        .lineTo(40, 205 + LIFT)
        .lineTo(BACK[0][0] - BACK_T[0][0] * 20, BACK[0][1] - BACK_T[0][1] * 20)
        .close()
        .extrude(120)
        .val()
    )
    c = 5.0
    q = c * (1 - m.sqrt(0.5))
    o = (
        cq.Workplane("YZ", origin=(-60, 0, 0))
        .moveTo(-WIDE, 210 + LIFT)
        .lineTo(-WIDE, 136)
        .spline([(-NARROW, 110)], tangents=[(0, -1), (0, -1)], includeCurrent=True)
        .lineTo(-NARROW, TIP + c)
        .threePointArc((-NARROW + q, TIP + q), (-NARROW + c, TIP))
        .lineTo(NARROW - c, TIP)
        .threePointArc((NARROW - q, TIP + q), (NARROW, TIP + c))
        .lineTo(NARROW, 110)
        .spline([(WIDE, 136)], tangents=[(0, 1), (0, 1)], includeCurrent=True)
        .lineTo(WIDE, 210 + LIFT)
        .close()
        .extrude(120)
        .val()
    )
    if width_only:
        return o
    s = side.intersect(o)
    back = min(
        (f for f in s.Faces() if f.geomType() not in ("PLANE", "CYLINDER")),
        key=lambda f: f.Center().x,
    )
    rim = [e for e in back.Edges() if e.Center().z < 186 + LIFT]
    return s.fillet(ROLL, rim)


# One even slope runs from the bottom of the drive face to the lever, just clear of the top of the motor.
# Below it the lever keeps its full depth around the barrel nut, and tapers to the tip beside the motor.
SLOPE = (face(-LAND_R - 0.4, 0), (-10.6, 118.5))
NOSE = (
    -8.0,
    0.055,
)  # X of the lever's front at its bottom, and how much it leans forward per mm of height
TAPER = (-27.0, 0.39)  # the same beside the motor
BEVEL = [
    (-9.9, 78.0),
    (-7.835, 81.0),
]  # small, since the nut pushes on the plastic just above it


base_angle = m.radians(STANDARD)
face_std_x = P[0] + FACE * m.cos(base_angle) + 28.4 * m.sin(base_angle)
face_std_z = P[2] + FACE * m.sin(base_angle) - 28.4 * m.cos(base_angle)


def front(line, y0, y1, foot=()):
    """Everything behind the drive face, the slope and one lever face."""
    x0, LEAN = line
    (ax, az), (bx, bz) = SLOPE
    # Preserve the standard motor-side slope to the shoulder.
    shoulder = []
    if A != STANDARD and not REVERSE:
        shoulder = [(ax, az)]
        az = 137
        ax = bx + (az - bz) * (face_std_x - bx) / (face_std_z - bz)
    k = (ax - bx) / (az - bz)
    z = (x0 - LEAN * TIP - bx + k * bz) / (
        k - LEAN
    )  # where the lever face meets the slope
    at = lambda h: x0 + LEAN * (h - TIP)
    top = face(60, 0)
    return xz(
        [
            (-60, TIP - 6),
            *(foot or [(at(TIP - 6), TIP - 6)]),
            (at(z), z),
            (ax, az),
            *shoulder,
            top,
            (-60, top[1]),
        ],
        (y0 + y1) / 2,
        y1 - y0,
    )


def full_plate():
    x, _, z = P
    keep = union(
        front(NOSE, -40, ARM[1], [(-14.03, TIP - 6), *BEVEL]), front(TAPER, ARM[1], 40)
    )
    step = [
        e
        for e in keep.Edges()
        if e.geomType() == "LINE"
        and abs(e.Center().y - ARM[1]) < 0.01
        and e.Center().x > -12
        and 76 < e.Center().z < 112
    ]
    keep = keep.fillet(2.2, step)
    for side in (1, -1):  # soften the bend where the lever meets the slope
        bend = [
            e
            for e in keep.Edges()
            if e.geomType() == "LINE"
            and abs(e.tangentAt(0.5).y) > 0.999
            and 114 < e.Center().z < 124
            and e.Center().x > -20
            and e.Center().y * side > 0
        ]
        k = keep.fillet(5.0, bend)
        if k.isValid():
            keep = k
        else:
            print("bend left sharp on side", side)
    w = 60 * m.tan(m.radians(FLARE))
    cone = headframe(
        around(
            cq.Solid.makeCone(
                LAND_R + w * 2, LAND_R, 120, (0, 0, FACE - 120), (0, 0, 1)
            ),
            17,
        )
    )
    cone = union(
        cone, box(0, 0, 0, 200, 200, 122)
    )  # the cone shapes the head only, not the lever
    block = back_skin().intersect(keep)
    if REVERSE:
        # The lever still points toward the motor. Above it, widen toward
        # the rear and take the drive face down to a full 56 mm circle.
        def rear(u, depth):
            return headframe(cq.Vertex.makeVertex(u, 0, FACE-depth)).Center().toTuple()[::2]

        side = xz([(-35,122), rear(-28.4,0), rear(28.4,0),
                   rear(28.4,12), (-2.8,163), (-2.8,136), (-5,122)],0,80)
        upper = side.intersect(back_skin(True))
        block = union(block.intersect(box(0,0,0,200,200,124)),upper)
    block = block.intersect(cone).clean()
    back = [
        f
        for f in block.Faces()
        if f.geomType() == "EXTRUSION" and f.Center().x < -20 and f.Area() > 1500
    ]
    cones = [f for f in block.Faces() if f.geomType() == "CONE"]
    near = [e for c in cones for e in c.Edges()]
    crease = [
        e
        for f in back
        for e in f.Edges()
        if e.Length() > 4 and any(e.isSame(q) for q in near)
    ]
    print(
        "creases",
        [
            (round(e.Length(), 1), [round(v) for v in e.Center().toTuple()])
            for e in crease
        ],
    )
    for r in (4.0, 3.0, 2.0, 1.2):
        try:
            b = block.fillet(r, crease)
            if b.isValid() and len(b.Solids()) == 1:
                block = b
                print("crease rounded", r)
                break
        except Exception as ex:
            print("no", r)
    assert block.isValid() and len(block.Solids()) == 1
    r = POCKET_WIDTH / 2
    # The nut slides in from the -Y side as far as a stop, which lines its thread up with the rod.
    a = -38
    l = STOP - a
    bore = union(
        cy(r, a, l, x, ALT_Z),
        cy(r, a, l, x, ALT_Z - NUT_TRAVEL),
        box(x, a + l / 2, ALT_Z - NUT_TRAVEL, 2 * r, l, NUT_TRAVEL),
    )
    block = cut(
        block,
        cy(6.2, -52, 104, x, z),
        bore,
        *[tr(t, (0, yy, 0)) for t in (arm_port(), *service_relief())],
    )
    block = block.cut(
        rotalt(cx(9.6, -46, 10.9, yy, ALT_Z), 5)
    ).clean()  # inner nut, all the way through the tilt
    for i in range(6):
        xx, boltY = xy(13.5, RA_PHASE + 60 * i)
        block = block.cut(headframe(cz(5.2, -80, 95, xx, boltY))).cut(
            headframe(cz(2.7, 14, 13, xx, boltY))
        )
    return block


# The head is as wide as the bearing shoulders, so the bearing flanges rest on its flat sides.
SEAT = WIDE
INWARD = SEAT - 6
arm = cut(full_plate(), *pair(axial(14.10, INWARD - 0.2, 36)))

assert arm.isValid() and len(arm.Solids()) == 1
for seat in pair(axial(8.1, 24.5, 32.5)):
    assert arm.distance(seat) > 0.199
for k in range(6):
    assert arm.distance(headframe(cz(5, -60, 73.9, *xy(13.5, 60 * k)))) > 0.09

# The separate M8 passage arm_port() keeps its nominal height.
# In arm coordinates the barrel center drops R(sec(theta)-1).
radius = P[2] - ALT_Z
fall = radius * (1 / m.cos(m.radians(5)) - 1)
assert fall < NUT_TRAVEL
# The nut swept through the drop checks the entire insertion path.
sweep = union(
    cy(DOWEL_OD / 2, -36, 38, P[0], ALT_Z),
    cy(DOWEL_OD / 2, -36, 38, P[0], ALT_Z - fall),
    box(P[0], -17, ALT_Z - fall, DOWEL_OD, 38, fall),
)
assert abs(arm.distance(sweep) - 0.10) < 0.0001

for d in range(-5, 6):
    a = rotalt(arm, d)
    assert a.distance(rod) > 0.001
    assert (
        abs(a.distance(tr(barrel, (radius * m.tan(m.radians(d)), 0, 0))) - 0.10)
        < 0.0001
    )
print(
    "Verified bare rod and barrel ±5°, drop",
    fall,
    "mm, radial clearance",
    arm.distance(sweep),
    flush=True,
)

if __name__ == "__main__":
    out = BUILD / "stl" / "latitude"
    out.mkdir(parents=True, exist_ok=True)
    name = f"cradle-{A}deg"
    arm.exportStep(str(BUILD / f"{name}.step"))
    part = rot(arm, Z, 180, P) if REVERSE else arm
    part = rot(part, Y, 90 + A)
    part = tr(part, (0, 0, -part.BoundingBox().zmin))
    part.exportStl(str(out / f"{name}.stl"), 0.005, 0.035, relative=False)
