"""Outer body in mm. Use exact Bezier surfaces to blend the antenna into both walls."""

import math
import numpy as np
import cadquery as cq
from OCP.Geom import Geom_BezierSurface
from OCP.TColgp import TColgp_Array2OfPnt
from OCP.gp import gp_Pnt
from OCP.BRepBuilderAPI import BRepBuilderAPI_MakeFace

Z0, Z1 = 2.7, 42


# Two halves meet along the diagonal. The curves below run from there toward the USB wall.
def curves(d=0):
    r = 25 - d
    c = 38 + r / math.sqrt(2)
    b = 4 / 3 * math.tan(math.pi / 16) * r / math.sqrt(2)
    lo = np.array(
        [
            [c, c],
            [c + b, c - b],
            [63 - d, 38 + b * math.sqrt(2)],
            [63 - d, 38],
            [63 - d, 30],
            [63 - d, 22],
            [63 - d, 14],
        ]
    )
    hi = np.array(
        [
            [70.4, 70.4],
            [77.4, 63.4],
            [79.5, 60.6],
            [79.5, 54.5],
            [79.5, 35],
            [63, 27],
            [63, 14],
        ]
    )
    return lo, hi


def controls():
    lo, hi = curves()
    # 3t²−2t³ raised to degree five for the nose. Delay lateral growth by
    # using 5t⁴−4t⁵, giving the angled USB cable room near the foot of the slope.
    rows = []
    for j, f in enumerate([0.0, 0.0, 0.3, 0.7, 1.0, 1.0]):
        p = lo + f * (hi - lo)
        p[2:5, 0] = lo[2, 0] + (hi[2, 0] - lo[2, 0]) * (1 if j >= 4 else 0)
        rows.append(np.c_[p, np.full(7, Z0 + (Z1 - Z0) * j / 5)])
    return np.array(rows)


def other(points):
    return points[..., [1, 0, 2]]


def sections(net):
    for s in [net, other(net)]:
        yield s[..., :4, :]
        yield s[..., 3:, :]


def boundary(z, inset=0, upper=False):
    pts = np.c_[curves(inset)[int(upper)], np.full(7, z)]
    edges = [cq.Edge.makeBezier([tuple(p) for p in s]) for s in sections(pts)]

    # The other three corners retain the motor and DC jack clearances.
    def seg(a, b):
        return cq.Edge.makeLine((*a, z), (*b, z))

    d = 63 - inset

    def arc(x, y, r, a):
        return cq.Edge.makeCircle(r - inset, (x, y, z), (0, 0, 1), a, a + 90)

    edges.extend(
        [
            seg((14, d), (-49, d)),
            arc(-49, 49, 14, 90),
            seg((-d, 49), (-d, -27)),
            arc(-27, -27, 36, 180),
            seg((-27, -d), (29, -d)),
            arc(29, -29, 34, 270),
            seg((d, -29), (d, 14)),
        ]
    )
    return cq.Wire.assembleEdges(edges)


def swept(net):
    a = TColgp_Array2OfPnt(1, 4, 1, 6)
    for j, row in enumerate(net, 1):
        for i, p in enumerate(row, 1):
            a.SetValue(i, j, gp_Pnt(*p))
    return cq.Face(BRepBuilderAPI_MakeFace(Geom_BezierSurface(a), 1e-7).Face())


def body():
    w0 = boundary(Z0)
    w1 = boundary(Z1, upper=True)
    faces = [cq.Face.makeFromWires(w0), cq.Face.makeFromWires(w1)]
    for e in w0.Edges():
        if e.geomType() == "BEZIER":
            continue
        faces.append(cq.Face.makeRuledSurface(e, e.translate((0, 0, Z1 - Z0))))
    faces.extend(swept(n) for n in sections(controls()))
    skin = cq.Shell.makeShell(faces)
    assert skin.Closed()
    part = cq.Solid.makeSolid(skin)
    assert part.isValid() and part.Volume() > 0
    foot = cq.Solid.makeLoft([boundary(1.5, 1.2), w0], ruled=True)
    return part.fuse(foot).clean()


def bridge():
    a = cq.Solid.extrudeLinear(boundary(42, upper=True), [], (0, 0, 8))
    return cq.Workplane(obj=a).edges(">Z").fillet(1.4).val()


if __name__ == "__main__":
    print("geometry", [e.geomType() for e in boundary(2.7).Edges()])
    for f in [body, bridge]:
        a = f()
        print(
            f.__name__, a.Volume(), len(a.Solids()), a.isValid(), a.BoundingBox().xmax
        )
