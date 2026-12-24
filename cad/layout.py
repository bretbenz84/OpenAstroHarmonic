"""Two 16T to 48T stages with 142 mm and 122 mm belts."""

from geometry import A, X, Y, around, bbox, cq, cut, cx, cz, m, rot, source, tr, union
from tower import RISE

P = (-20, 0, 138 + RISE)
yy = -8.1
zz = 90.0
DROP = P[2] - zz


def headframe(s):
    return tr(rot(around(s, 180), Y, 90 - A), P)


def rotalt(s, d):
    return rot(s, Y, -d, P)


# Fixed parts under the yoke's opening. They stay still while the yoke turns in azimuth.
hub = cz(17.4, 50, 26, 0, 0)
az_bearing = cz(29.13, 58.8, 12.95, 0, 0)
WR, WL, HR, HL = 32.56 / 2, 9.95, 10.0, 7.0
PR, PL = 12.88 / 2, 14.0


def axle(r, x, l):
    return cx(r, x, l, yy, zz)


XC = (
    -0.9
)  # coupler start. Rod sits 2 mm further back so each shaft stays in its own half
coupler = rot(
    cut(
        cx(7, XC, 22),
        cx(4.1, XC - 1, 12),
        cx(2.55, XC + 10.9, 12),
        *[cz(1.55, 0, 9, x) for x in (XC + 5, XC + 17)],
    ),
    X,
    0,
)
coupler = tr(coupler, (0, yy, zz))
rod = axle(4, -70.4, 80)
B1 = 40.6  # 625ZZ, slid in from the pulley slot
XE = 48.4


def belt_length(C, p=2.0):
    R, r = 48 * p / 2 / m.pi, 16 * p / 2 / m.pi
    a = m.asin((R - r) / C)
    return 2 * C * m.cos(a) + m.pi * (R + r) + 2 * a * (R - r)


def centers(L):
    lo_, hi_ = 10.3, 100.0
    for _ in range(60):
        c = (lo_ + hi_) / 2
        lo_, hi_ = (c, hi_) if belt_length(c) < L else (lo_, c)
    return c


C1, C2 = centers(142.0), centers(122.0)  # motor to middle shaft, middle shaft to screw
S = (yy, zz)
TI, TM, QK = m.radians(66), m.radians(-42), m.radians(140)
I = (S[0] + C2 * m.cos(TI), S[1] + C2 * m.sin(TI))  # middle shaft
M = (I[0] + C1 * m.cos(TM), I[1] + C1 * m.sin(TM))  # motor shaft
K = (M[0] + 8 * m.cos(QK), M[1] + 8 * m.sin(QK))  # middle of the motor can
E = [
    (K[0] - s * 17.5 * m.sin(QK), K[1] + s * 17.5 * m.cos(QK)) for s in (1, -1)
]  # motor ears
X1, X2 = 23.6, 34.4  # middle of the motor belt and of the screw belt
BT = 9.8  # 16T: hub end to middle of the teeth, from the owner's photo
F = X1 - BT - 3.0  # motor mounting face, 3 mm behind the 16T hub


def at(p, r, x, l):
    return cx(r, x, l, *p)


def big(p, xm, hub):  # 48T, hub on the +X (1) or -X (-1) side
    a = xm - WL / 2
    return union(at(p, WR, a, WL), at(p, HR, a + WL if hub > 0 else a - HL, HL))


def little(p, xm, hub):  # 16T
    a = xm - BT if hub < 0 else xm + BT - PL
    return at(p, PR, a, PL)


def loop9(p, q, x, extra, w=6):  # belt outline, 48T at p, 16T at q
    C = m.dist(p, q)
    r = 48 / m.pi + extra
    t = 16 / m.pi + extra
    u = (r - t) / C
    v = m.sqrt(1 - u * u)
    s = (
        cq.Workplane("YZ", origin=(x - w / 2, *p))
        .moveTo(r * u, r * v)
        .lineTo(C + t * u, t * v)
        .threePointArc((C + t, 0), (C + t * u, -t * v))
        .lineTo(r * u, -r * v)
        .threePointArc((-r, 0), (r * u, r * v))
        .close()
        .extrude(w)
        .val()
    )
    return rot(s, X, m.degrees(m.atan2(q[1] - p[1], q[0] - p[0])), (0, *p))


def belt9(p, q, x):
    return cut(loop9(p, q, x, 0.9), loop9(p, q, x, -0.2))


motor9 = tr(rot(around(source("motor"), -90), X, m.degrees(QK) - 90), (F, *K))
pin1 = little(M, X1, -1)
mid48 = big(I, X1, -1)
mid16 = little(I, X2, 1)
screw48 = big(S, X2, -1)
belt1 = belt9(I, M, X1)
belt2 = belt9(S, I, X2)
BB, BF = 5.4, 45.4  # middle shaft bearings, rear and front


def brg(p, x):
    return cut(at(p, 8, x, 5), at(p, 2.5, x - 1, 7))


mb, mf, sb = brg(I, BB), brg(I, BF), brg(S, B1)
midrod = at(I, 2.5, 3.2, 48.3)
stub9 = at(S, 2.5, 10.4, 38.0)
if __name__ == "__main__":
    print(
        "centers", round(C1, 2), round(C2, 2), "I", I, "M", M, "K", K, "E", E, "face", F
    )
    for n, s in dict(
        motor=motor9,
        pin1=pin1,
        mid48=mid48,
        mid16=mid16,
        screw48=screw48,
        belt1=belt1,
        belt2=belt2,
    ).items():
        print(n, bbox(s))
