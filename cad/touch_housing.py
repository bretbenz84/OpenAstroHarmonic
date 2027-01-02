"""Outside-loading ESP32-2424S012C-I variants of 028, in millimeters."""
from math import pi, sqrt

from geometry import BUILD, box, cq, cut, cx, cz, union

PCB = 36.70
GLASS = 42.75
SPAN = 39.02
ROOT = 17.4
TIP = 14.4
TIP_SHIFT = 0.85
MEASURED_GAP = 1.17
CLEARANCE = 0.50  # per side
CENTER_Z = 22.5
DROP = 0.40
OUT = BUILD / "stl" / "optional" / "touch"


def profile(side, gap, depth, shift=0):
    # Both tabs face +X. This is left from +Y and right from -Y.
    r = PCB / 2 + gap
    # Offset the two sloped edges normally, then intersect the enlarged
    # circle and the new end plane. Preserve the measured taper angle.
    end = SPAN - PCB / 2
    root_x = sqrt((PCB / 2)**2 - (ROOT / 2)**2)
    slope = (ROOT - TIP) / (2 * (end - root_x))
    k = 1 + slope**2
    # Translate the taper and its flat tip together. Keep the bore fixed.
    end -= shift
    intercept = TIP / 2 + slope * end + gap * sqrt(k)
    chord = (slope * intercept + sqrt(k * r**2 - intercept**2)) / k
    end += gap
    a, b = intercept - slope * chord, intercept - slope * end
    plane = cq.Plane((0, side*64, CENTER_Z), (1, 0, 0), (0, -side, 0))
    return (cq.Workplane(plane).moveTo(chord, -a)
            .lineTo(end, -b).lineTo(end, b).lineTo(chord, a)
            .threePointArc((-r, 0), (chord, -a)).close().extrude(depth).val())


def remove_right_posts(body):
    # The right shell has integral posts. Restore the Z7 floor and fill
    # the two blind pilots without filling the adjacent MPU6050 pocket.
    for x in (-13.3, 29.5):
        y = -44.5
        body = cut(body, cz(3.31, 7, 6, x, y))
        body = union(body, cz(1.4, 3, 4, x, y))
    return body


def modify(body, lid, side, drop=0):
    # Restore the flat 3.7 mm wall through the old internal tab recess.
    # Keep the original floor relief, fasteners and controller mounts.
    wall = box(4, side*61.15, 4, 47, 3.7, 37)
    opening = profile(side, CLEARANCE, 8, TIP_SHIFT).translate((0, 0, -drop))
    result = cut(union(body, wall), opening)
    # The full opening must clear the existing Z3.05 pocket floor.
    center = CENTER_Z - drop
    assert center - GLASS / 2 > 0.5
    assert center - PCB / 2 - CLEARANCE > 3.05
    assert opening.intersect(body).intersect(box(0, side*57, 0, 50, 4.6, 43)).Volume() < 1e-6
    # Sweep the board outline from outside to 7 mm behind the glass.
    # The printed trial supersedes the original estimate at the tip.
    # Limit the nominal board envelope to the measured reach only there.
    reach = SPAN - PCB / 2 + CLEARANCE - MEASURED_GAP
    sweep = profile(side, 0, 8).intersect(box(reach - 25, side*60, 0, 50, 10, 45))
    sweep = sweep.translate((0, 0, -drop))
    assert MEASURED_GAP > TIP_SHIFT
    glass = cq.Solid.makeCylinder(GLASS/2, 2, (0, side*63, center), (0, side, 0))
    for part in (result, lid):
        for tool in (sweep, glass):
            assert part.intersect(tool).Volume() < 1e-6
    assert result.intersect(lid).Volume() < 1e-6
    return result


def save(part, name):
    assert part.isValid() and len(part.Solids()) == 1
    OUT.mkdir(parents=True, exist_ok=True)
    cq.exporters.export(part, str(BUILD / (name + ".step")))
    b = part.BoundingBox()
    flat = part.translate((-(b.xmin+b.xmax)/2, -(b.ymin+b.ymax)/2, -b.zmin))
    flat.exportStl(str(OUT / (name + ".stl")), tolerance=0.008,
                   angularTolerance=0.06, relative=False)
    print(name, round(part.Volume()/1000, 3), "cm³")


def wire_relief(left):
    # Widen the existing floor pocket on the USB side (+X). Overlap its
    # 1 mm corner round so no thin fin remains beside the inner wall.
    width, depth, run = 6.0, 3.0, 4.0
    edge, corner, inner, floor = 12.4, 1.0, 59.3, 7.0
    tool = box(edge + (width - corner) / 2, inner - run / 2, floor - depth,
               width + corner, run, depth)
    routed = cut(left, tool)
    assert routed.intersect(tool).Volume() < 1e-6
    removed = left.cut(routed)
    assert removed.BoundingBox().ymax <= inner + 1e-5
    assert removed.BoundingBox().zmin >= floor - depth - 1e-5
    assert abs(removed.Volume() - (width * run + corner**2 * (1 - pi / 4)) * depth) < 1e-4
    return routed


def usb_post_relief(left):
    # Leave the +X M4 screw and wall in place. Round the back of the
    # recess in elevation and stop 0.9 mm below the M4 x 16 screw tip.
    tool = box(26.5, 53.3, 15.5, 16, 12, 13.2)
    tool = cq.Workplane(obj=tool).edges("|Y and >X").fillet(1.5).val()
    # Bow a second round rib around the back of the USB opening. The
    # horizontal sections blend into the original post at both ends.
    rings = []
    for t in (-1, -0.75, -0.5, -0.25, 0, 0.25, 0.5, 0.75, 1):
        offset = (1 - t*t)**2
        center = (32.7 + 5.2*offset, 57.4 - 2.45*offset, 22.1 + 15*t)
        rings.append(cq.Wire.makeCircle(4.8, center, (0, 0, 1)))
    rib = cq.Solid.makeLoft(rings)
    pilot = cz(1.8, 25, 20, 32.7, 57.4)
    routed = cut(union(left, rib), tool, pilot)
    assert routed.intersect(tool).Volume() < 1e-6
    assert routed.intersect(pilot).Volume() < 1e-6
    # Model the 11.3 mm pigtail from X20 with a square 8.6 mm section.
    plug = box(25.65, 55, CENTER_Z - DROP - 4.3, 11.3, 8.6, 8.6)
    post = routed.intersect(box(32.7, 53.29, 7.1, 11, 12, 34))
    screw = cz(2, 29.6, 16, 32.7, 57.4)
    assert left.intersect(plug).Volume() > 0
    assert routed.intersect(plug).Volume() < 1e-6
    assert post.distance(plug) >= 2.3 - 1e-6
    assert screw.distance(plug) >= 3.2 - 1e-6
    return routed


def power_clearance(left):
    # Keep the panel seat at X62.15 and the nut shoulder at X58.95.
    bore = cx(7.65 / 2, 54, 18, -31, 26)
    recess = cx(13.10 / 2, 62.15, 23, -31, 26)
    widened = cut(left, bore, recess)
    assert widened.intersect(bore).Volume() < 1e-6
    assert widened.intersect(recess).Volume() < 1e-6
    return widened


def export_touch(left_body, left_lid, right_body, right_lid, drop=0):
    suffix = f"-down-{drop:.1f}mm" if drop else ""
    left = modify(left_body, left_lid, 1, drop)
    sample = left.intersect(box(0, 59, 0, 50, 9, 43)).clean()
    save(sample, "touch-fit" + suffix)
    right = modify(remove_right_posts(right_body), right_lid, -1, drop)
    other = right.mirror("XZ").intersect(box(0, 59, 0, 50, 9, 43))
    assert sample.cut(other).Volume() + other.cut(sample).Volume() < 1e-6
    if drop == DROP:
        left = usb_post_relief(power_clearance(wire_relief(left)))
        jack_sample = left.intersect(box(64, -31, 16, 18, 18, 19)).clean()
        save(jack_sample, "power-jack-fit-left")
        routed_sample = left.intersect(box(9.5, 56, 0, 69, 15, 43)).clean()
        save(routed_sample, "touch-fit-left-4pin" + suffix)
    save(left, "028-left-touch" + suffix)
    save(right, "028-right-touch" + suffix)


if __name__ == "__main__":
    import left
    import foundation
    body = left.make_body(display_posts=False)
    lid = left.make_lid()
    for drop in (0, DROP):
        export_touch(body, lid, foundation.deck, foundation.lid, drop)
