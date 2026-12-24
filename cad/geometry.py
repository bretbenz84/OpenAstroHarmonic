"""Shared geometry in millimeters. The screw runs along X and Z points up."""

import math as m
from pathlib import Path
from types import SimpleNamespace

import cadquery as cq
import contour
import numpy as np
from cadquery import Vector as V

INPUT = Path(__file__).resolve().parent / "inputs"
BUILD = INPUT.parent.parent / "build"


def source(name):
    return cq.Shape.importBrep(str(INPUT / (name + ".brep")))


def bbox(s):
    b = s.BoundingBox()
    return [round(t, 3) for t in (b.xmin, b.xmax, b.ymin, b.ymax, b.zmin, b.zmax)]


A = 38.58
FACE = 24
ALT_Z = 90
REAR_SEAT = -48.5
CARRY = [(d * 28.5, h) for d in (-1, 1) for h in (83, 98)]
RA_PHASE = 0.0
SLOT_WIDTH = 11.2
SLOT_HEIGHT = 15.6
BARREL_DROP = 0.52
ALT = SimpleNamespace(front=-47.45, back=-53.45, height=5.0, socket_radius=8.2, lip=1.1)
X = (1, 0, 0)
Y = (0, 1, 0)
Z = (0, 0, 1)
O = (0, 0, 0)


def v(x):
    return np.array(x, dtype=float)


def shift(p, **d):
    a = v(p)
    for k, w in d.items():
        a["xyz".index(k)] += w
    return tuple(a)


def rot(s, axis, angle, origin=O):
    return s.rotate(origin, tuple(v(origin) + v(axis)), angle) if angle else s


def cz(r, z, h, x=0, y=0):
    return cq.Solid.makeCylinder(r, h, (x, y, z))


def cyl(r, a, b):
    d = V(*b) - V(*a)
    return cq.Solid.makeCylinder(r, d.Length, a, d.normalized())


def cx(r, x, h, y=0, z=0):
    return cyl(r, (x, y, z), (x + h, y, z))


def cy(r, y, h, x=0, z=0):
    return cyl(r, (x, y, z), (x, y + h, z))


def ring(r, ri, z, h, x=0, y=0):
    return cz(r, z, h, x, y).cut(cz(ri, z - 1, h + 2, x, y))


def box(x, y, z, l, w, h, r=0):
    b = cq.Workplane("XY", origin=(x, y, z)).box(l, w, h, centered=(True, True, False))
    if r:
        b = b.edges("|Z").fillet(r)
    return b.val()


def bevel(s, sel, d):
    return cq.Workplane(obj=s).edges(sel).chamfer(d).val()


def polygon(x, y, z, af, h):
    return (
        cq.Workplane("XY", origin=(x, y, z))
        .polygon(6, af * 2 / m.sqrt(3))
        .extrude(h)
        .val()
    )


def xz(coords, ymid, width):
    return (
        cq.Workplane("XZ", origin=(0, ymid + width / 2, 0))
        .polyline(coords)
        .close()
        .extrude(width)
        .val()
    )


def xy(r, a):
    return r * m.cos(m.radians(a)), r * m.sin(m.radians(a))


def union(*items):
    return items[0].fuse(*items[1:]).clean()


def cut(s, *items):
    return s.cut(*items).clean()


def tr(s, p):
    return s.translate(tuple(p))


def around(s, a):
    return rot(s, Z, a)


def cap(r, z, h, af, x=0, y=0):
    return cut(bevel(cz(r, z, h, x, y), ">Z", 0.32), polygon(x, y, z + 0.44 * h, af, h))


def onx(s):
    return rot(s, Y, 90)


def ony(s):
    return rot(s, X, -90)


def end_blank(at_front):
    # Same parent solid and side running clearance for both service openings.
    w = contour.CHEEK - contour.GAP
    x = contour.FORE_X + 35 if at_front else contour.AFT_X - 35
    cutout = (
        cq.Workplane(obj=box(x, 0, contour.DECK + contour.GAP, 70, 2 * w, 95))
        .edges("|X and <Z")
        .fillet(contour.CORNER - contour.GAP)
        .val()
    )
    return contour.blank().intersect(cutout).clean().Solids()[0]


def arm_port():
    h = (SLOT_HEIGHT - SLOT_WIDTH) / 2
    z = ALT_Z - BARREL_DROP / 2
    return union(
        cx(SLOT_WIDTH / 2, -50, 60, 0, z - h),
        cx(SLOT_WIDTH / 2, -50, 60, 0, z + h),
        box(-20, 0, z - h, 60, SLOT_WIDTH, 2 * h),
    )
