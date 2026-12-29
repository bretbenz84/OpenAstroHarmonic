"""Fit, motion, assembly and tool checks of the 9:1 drive on the CAD. Gaps in mm, -1 means a collision."""

import sys

import numpy as np
from bearing_caps import bridge as cap625
from bearing_caps import retention_screw
from block import BD, FEET, IN, OUT, SLIDE, body9
from cover import hood9
from cradle import arm
from geometry import INPUT, X, bbox, box, cq, cut, cx, cz, m, rot, tr, union
from layout import (
    B1,
    C1,
    DROP,
    HL,
    WL,
    X2,
    P,
    S,
    at,
    az_bearing,
    belt1,
    belt2,
    coupler,
    headframe,
    hub,
    mb,
    mf,
    mid16,
    mid48,
    midrod,
    motor9,
    pin1,
    rotalt,
    sb,
    screw48,
    stub9,
    yy,
    zz,
)
from rear import bridge
from service import (
    COVER_SEAT,
    COVER_Y,
    COVER_Z,
    PIVOT,
    cam_lift,
    driver,
    ear_nut,
    ear_screw,
    eccentric,
    keeper,
)
from yoke import yoke9

barrel = cut(
    cq.Solid.makeCylinder(5.75, 20, cq.Vector(P[0], yy - 10, zz), cq.Vector(0, 1, 0)),
    cx(4, P[0] - 10, 20, yy, zz),
)
nutf = at(S, 7.51, -42.56, 6.62)
bad = []


def gap(n, a, b, need=0.0, tol=0.02):
    distance = a.distance(b)
    v = a.intersect(b).Volume() if distance < 1e-6 else 0.0
    g = -1 if v > tol else round(distance, 2)
    if g < need:
        bad.append((n, g, round(v, 2), bbox(a.intersect(b)) if v > tol else ""))
    return g


mv = lambda s, dx=0, dy=0, dz=0: tr(s, (dx, dy, dz))
parts = {
    "motor": motor9,
    "motor 16T": pin1,
    "middle 48T": mid48,
    "middle 16T": mid16,
    "screw 48T": screw48,
    "motor belt": belt1,
    "screw belt": belt2,
    "middle bearing r": mb,
    "middle bearing f": mf,
    "screw bearing": sb,
    "middle rod": midrod,
    "stub": stub9,
    "coupler": coupler,
}
part_ = sys.argv[1] if len(sys.argv) > 1 else "all"
caps = [cap625(False), cap625(True)]
tops = cq.Compound.makeCompound(caps + [retention_screw(i) for i in range(4)])
if part_ in ("all", "caps"):
    for j, bearing in enumerate((mb, mf)):
        for obj in (body9, caps[j]):
            assert gap("race", obj, bearing) == 0
        assert gap("land", caps[j], body9) == (0.10 if j else 0.0)
    for k, obj in {**parts, "cover": hood9, "yoke": yoke9}.items():
        print(
            "bearing caps",
            k,
            gap(f"top / {k}", tops, obj, 0 if k.startswith("middle bearing") else 0.05),
            flush=True,
        )
    for z in (1, 5, 10, 20):
        gap(
            f"cap drop{z}",
            mv(tops, 0, 0, z),
            cq.Compound.makeCompound(list(parts.values())),
            0.05,
        )
    for i in range(4):
        gap(f"cap screw{i}", retention_screw(i), caps[i // 2])
if part_ not in ("all", "caps", "head", "asm", "tools", "fit", "alt"):
    raise SystemExit("Expected all, caps, head, asm, tools, fit or alt")
if part_ in ("all", "fit"):
    # A single valid solid can still have a severed rail if an old side-entry
    # cut remains. Verify a continuous core from the upright to the M4 pad.
    core = box(25, -26.8, 78, 34, 2.2, 8)
    missing = core.Volume() - body9.intersect(core).Volume()
    if missing > 0.01:
        bad.append(("interrupted side rail, missing mm³", missing))

    for n, s in {"block": body9, "yoke": yoke9, "cover": hood9}.items():
        print(
            n,
            {
                k: gap(
                    n + " / " + k,
                    s,
                    q,
                    0.0
                    if n == "block" and (k == "motor" or k.startswith("middle bearing"))
                    else 0.04,
                )
                for k, q in parts.items()
            },
            flush=True,
        )
    print(
        "block-yoke",
        gap("by", mv(body9, 0, 0, 0.03), yoke9, 0.02),
        "cover-yoke",
        gap("hy", hood9, yoke9, 0.2),
        "cover-block",
        gap("hb", hood9, body9, 0.09),
        "rear block-yoke",
        gap("ry", bridge, yoke9),
    )
    K_ = list(parts)
    touch = {
        ("motor", "motor 16T"),
        ("middle 48T", "motor belt"),
        ("motor 16T", "motor belt"),
        ("screw 48T", "screw belt"),
        ("middle 16T", "screw belt"),
    } | {
        (a, b)
        for a in K_
        for b in K_
        if "rod" in b or "rod" in a or "stub" in a or "stub" in b
    }
    r = {}
    for i, a in enumerate(K_):
        for b in K_[i + 1 :]:
            if (a, b) in touch or (b, a) in touch:
                continue
            g = gap(a + " / " + b, parts[a], parts[b], 0.5)
            if g < 3:
                r[a + " / " + b] = g
    print("moving parts", r)
    print(
        "fixed hub and azimuth bearing",
        {
            k: (gap("hub " + k, s, hub, 0.5), gap("azb " + k, s, az_bearing, 0.5))
            for k, s in {**parts, "block": body9}.items()
        },
    )
if part_ in ("all", "alt"):
    for d in range(-5, 6):
        a = rotalt(arm, d)
        print(
            "altitude",
            d,
            {
                k: gap(f"alt{d} {k}", a, s, 0.3)
                for k, s in {
                    "motor": motor9,
                    "block": body9,
                    "middle 48T": mid48,
                    "rear bearing": mb,
                    "caps": tops,
                    "middle rod": midrod,
                    "coupler": coupler,
                    "cover": hood9,
                    "yoke": yoke9,
                    "rear block": bridge,
                    "inner nut": nutf,
                    "hub": hub,
                }.items()
            },
            "barrel nut",
            gap("bn", mv(barrel, DROP * m.tan(m.radians(d))), a, 0.05),
            flush=True,
        )
if part_ in ("all", "head"):
    fix, spin = (
        np.load(INPUT / "head-fixed-points.npy"),
        np.load(INPUT / "head-turning-points.npy"),
    )  # points on the harmonic head
    pt = lambda s: np.array(s.Center().toTuple())
    org = pt(headframe(cq.Vertex.makeVertex(0, 0, 0)))
    H = np.array(
        [
            pt(headframe(cq.Vertex.makeVertex(*v))) - org
            for v in ((1, 0, 0), (0, 1, 0), (0, 0, 1))
        ]
    )
    v, _ = hood9.tessellate(0.3, 0.3)
    roof = np.array([w.toTuple() for w in v])
    v, f = hood9.tessellate(0.3, 0.3)
    t = roof[np.array(f)]
    n = 8
    roof = np.concatenate(
        [
            (t * np.array([i, j, n - i - j])[None, :, None] / n).sum(1)
            for i in range(n + 1)
            for j in range(n + 1 - i)
        ]
    )
    roof = np.unique(np.round(roof[roof[:, 2] > 112]), axis=0)

    def ry(p, d):
        a = m.radians(-d)
        w = p - np.array(P)
        c, s = m.cos(a), m.sin(a)
        return np.stack(
            [w[:, 0] * c + w[:, 2] * s, w[:, 1], -w[:, 0] * s + w[:, 2] * c], 1
        ) + np.array(P)

    best = (99,)
    for ra in list(range(-95, 96, 3)) + ["fixed"]:
        if ra == "fixed":
            w = fix @ H + org
        else:
            a = m.radians(ra)
            R = np.array([[m.cos(a), m.sin(a), 0], [-m.sin(a), m.cos(a), 0], [0, 0, 1]])
            w = (spin @ R) @ H + org
        for d in (-5, 0, 5):
            p = ry(w, d)
            p = p[
                (p[:, 2] < 146)
                & (p[:, 2] > 105)
                & (p[:, 0] > 3)
                & (p[:, 0] < 72)
                & (abs(p[:, 1]) < 45)
            ]
            for c in range(0, len(p), 400):
                D = np.sqrt(((p[c : c + 400, None] - roof[None]) ** 2).sum(2))
                i = D.argmin()
                if D.flat[i] < best[0]:
                    best = (
                        round(float(D.flat[i]), 1),
                        ra,
                        d,
                        p[c + i // len(roof)].round(1).tolist(),
                        roof[i % len(roof)].tolist(),
                    )
    print(
        "head over the cover, RA +-95, ALT +-5: smallest gap, RA, ALT, head point, cover point",
        best,
    )
    if best[0] < 3.5:
        bad.append(("head", best))
if part_ in ("all", "asm"):
    sl_ = lambda s, t: tr(s, (0, BD[0] * t, BD[1] * t))
    for t in (IN, 0, OUT):
        print(
            "motor slot",
            t,
            "center",
            round(C1 + t, 2),
            {
                k: gap(f"slot{t} {k}", sl_(union(motor9, pin1), t), s, 0)
                for k, s in {
                    "block": body9,
                    "yoke": yoke9,
                    "cover": hood9,
                    "middle 48T": mid48,
                    "rear bearing": mb,
                }.items()
            },
        )
    print(
        "motor and 16T in from the rear",
        [
            gap(f"min{x}", mv(sl_(union(motor9, pin1), 0), -x), body9)
            for x in (0.5, 2, 5, 10, 16, 24, 34)
        ],
    )
    print(
        "middle shaft from above",
        [
            gap(
                f"mid{z}",
                mv(union(mid48, mid16, mb, mf, midrod), 0, 0, z),
                body9,
                tol=0.05,
            )
            for z in (1, 3, 6, 10, 16, 24, 40)
        ],
    )
    print(
        "screw 48T from above",
        [gap(f"s48{y}", mv(screw48, 0, 0, y), body9) for y in (1, 4, 10, 20, 35, 55)],
    )
    print(
        "stub from the front",
        gap("stub", at(S, 2.5, 10.4, 90), body9),
        "screw bearing from the pulley slot",
        [gap(f"sb{x}", mv(at(S, 8, B1, 5), -x), body9) for x in (1, 3, 6)],
    )
    # Keep the motor inward during the drop. Tension only after seating.
    L = [
        tops,
        body9,
        sl_(motor9, IN),
        mid48,
        mid16,
        screw48,
        sl_(pin1, IN),
        *(keeper(i, IN) for i in (0, 1)),
        *(ear_screw(i, IN) for i in (0, 1)),
        coupler,
        mb,
        mf,
        belt1,
        belt2,
        stub9,
    ]
    print(
        "block down, 5.55 left of its place",
        [
            min(
                gap(f"drop{z} {i}", mv(s, 0, -SLIDE, z), yoke9, 0.02, 0.02)
                for i, s in enumerate(L)
            )
            for z in (0.05, 2, 6, 14, 26, 45, 70)
        ],
    )
    print(
        "then right",
        [
            min(
                gap(f"right{y} {i}", mv(s, 0, -y, 0.05), yoke9, 0.02)
                for i, s in enumerate(L)
            )
            for y in (5, 4, 3, 2, 1, 0.4)
        ],
    )
    print(
        "over the hub",
        [min(gap(f"hub{y}", mv(s, 0, -y), hub, 0.3) for s in L) for y in (SLIDE, 3, 1)],
    )
    print(
        "cover on from the front",
        [
            min(
                gap(f"cov{x} {i}", mv(hood9, x), s, 0.05)
                for i, s in enumerate(L + [yoke9])
            )
            for x in (0.5, 2, 5, 10, 18, 30, 45)
        ],
    )
    print(
        "cradle from above",
        [
            min(gap(f"cr{z}", mv(arm, 0, 0, z), s, 0.3) for s in L + [yoke9])
            for z in (1, 10, 30, 60)
        ],
    )
if part_ in ("all", "tools"):
    All = cq.Compound.makeCompound(
        [
            tops,
            body9,
            motor9,
            mid48,
            mid16,
            screw48,
            pin1,
            belt1,
            belt2,
            mb,
            mf,
            midrod,
            yoke9,
        ]
    )
    print(
        "M4 feet from above", [gap(f"foot{p}", cz(3.4, 87, 90, *p), All) for p in FEET]
    )
    # Both M3 heads seat on the cover. The shanks intentionally
    # engage the tapped pilots, so test the wheel and key independently.
    seat = COVER_SEAT
    for y, length in ((-COVER_Y, 12), (COVER_Y, 16)):
        bolt = union(
            cx(1.5, seat - length, length, y, COVER_Z), cx(2.75, seat, 3, y, COVER_Z)
        )
        gap(f"cover bolt seat {y}", bolt, hood9)
        gap(f"cover bolt / wheel {y}", bolt, screw48, 0.5)
        gap(f"cover bolt / belt {y}", bolt, belt2, 0.5)
        # Remove the cover and its screws before using the key. Check the
        # plastic between the tapped bore and the full straight passage.
        bore = cx(1.5, seat - length, 48.4 - (seat - length), y, COVER_Z)
        for t in (IN, 0, OUT):
            gap(f"key passage / thread {y}/{t}", driver(0, t, 1.97), bore, 1.2)
        for foot in FEET:
            gap(f"cover bolt / foot {y}/{foot}", bolt, cz(2.22, 75, 12, *foot), 1.0)
    # Service with the cover removed for the cam and upper driver.
    for t in (IN, 0, OUT):
        # The shell must close off the service path with the cover fitted.
        if driver(0, t).intersect(hood9).Volume() < 20:
            bad.append(("open lower key hole in cover", t))
        moving = lambda s, t=t: mv(s, 0, BD[0] * t, BD[1] * t)
        surroundings = cq.Compound.makeCompound(
            [
                tops,
                body9,
                yoke9,
                arm,
                bridge,
                mid48,
                mid16,
                screw48,
                belt1,
                belt2,
                moving(pin1),
                moving(motor9),
                coupler,
                midrod,
                mb,
                mf,
            ]
        )
        for i in (0, 1):
            print(
                "cover-side key",
                t,
                i,
                gap(f"driver{i}/{t}", driver(i, t), surroundings, 0.02),
            )
            for obj in (keeper(i, t), ear_nut(i, t)):
                gap(f"nut keeper{i}/{t}", obj, surroundings)
            for obj in (keeper(i, t), ear_nut(i, t), ear_screw(i, t)):
                gap(f"fastener{i}/{t}", obj, body9)
                gap(f"hood{i}/{t}", obj, hood9, 0.05)
                gap(f"yoke{i}/{t}", obj, yoke9, 0.05)
            gap(f"keepers moving{i}/{t}", keeper(i, t), moving(motor9), 0.05)
    for x in (0, 2, 4, 8, 12, 16, 20, 24, 30, 38):
        gap(f"load cam{x}", mv(eccentric(), x), All)
    gap("cam handle", cx(1.85, 18, 75, *PIVOT), All, 0.05)
    for angle in (*range(0, 131, 10), 135, 137):
        cam = eccentric(angle)
        gap(f"turn cam{angle}", cam, All)
        travel = max(IN, cam_lift(angle))
        gap(f"contact{angle}", cam, ear_screw(1, travel))
        gap(f"lower key{angle}", cam, driver(0, travel), 1)
    for z in (0, -2, -5, -10):
        gap(f"lower bolt entry{z}", mv(ear_screw(0, 0), 8.45, 0, z), body9)
    for n, x, o in (("rod side", 4.1, 1), ("stub side", 16.1, 1)):
        ok = [
            t
            for t in range(-90, 91, 10)
            if (
                lambda q: all(
                    q.intersect(s).Volume() < 0.02
                    for s in (
                        body9,
                        motor9,
                        yoke9,
                        screw48,
                        mid48,
                        pin1,
                        belt1,
                        belt2,
                        mb,
                        midrod,
                    )
                )
            )(rot(cz(1.6, zz + 7.5, 60, x, yy), X, t, (x, *S)))
        ]
        if not ok:
            bad.append(("coupler access", n))
        print("coupler screw", n, "straight tool angles from vertical that clear", ok)
    ok = [
        t
        for t in range(-90, 181, 10)
        if (
            lambda q: all(
                q.intersect(s).Volume() < 0.02
                for s in (body9, motor9, yoke9, mid48, pin1, belt1, belt2)
            )
        )(rot(cz(1.5, zz + 10.5, 60, X2 - WL / 2 - HL / 2, yy), X, t, (0, *S)))
    ]
    if not ok:
        bad.append(("screw pulley access",))
    print("screw 48T set screw, tool angles that clear", ok)
print("PROBLEMS", bad if bad else "none")

if bad:
    raise SystemExit(1)
