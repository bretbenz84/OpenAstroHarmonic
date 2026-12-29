"""Yoke for the 9:1 drive: raised cheeks with a pocket in its right wall for the motor, a longer relief under the
screw's 48T, and the left M4 foot moved from (41,-27) to (44,-24) so the block can shift sideways and a driver clears the 48T."""

from geometry import bbox, box, cq, tr
from tower import yoke as oldyoke

YP = 41.4  # how far right the motor pocket reaches. The wall was at 35
# Upright print. Two 45° planes meet over the motor shoulder. The
# first rises from the back wall to Z118.15 at Y35. The second rises
# from the forward end, keeping the roof below the cheek bevel.
pocket = (
    cq.Workplane("YZ", origin=(-10.5, 0, 0))
    .polyline([(34, 78.6), (YP - 3, 78.6), (YP, 81.6),
               (YP, 118.15 - (YP - 35)), (34, 119.15)])
    .close()
    .extrude(30.4 + 10.5)
    .val()
)
# Angle the forward plane in plan to clear the upper key and cam.
# The horizontal gradient (0.8, 0.6) has length 1, preserving 45°.
end_trim = (
    cq.Workplane(cq.Plane(origin=(0, 35, 129.25), normal=(0.8, 0.6, 1)))
    .rect(100, 100)
    .extrude(50)
    .val()
)
pocket = pocket.cut(end_trim)
relief = box(31.1, -9.9, 72.0, 18.2, 25.8, 6.0)
# The left foot hole and its nut pocket, moved with their shape unchanged.
near = box(
    41, -27, oldyoke.BoundingBox().zmin, 9, 10.4, 76 - oldyoke.BoundingBox().zmin
)
hole = max(near.cut(oldyoke).Solids(), key=lambda s: s.BoundingBox().zlen)
yoke9 = oldyoke.fuse(hole).clean().cut(tr(hole, (3, 3, 0)), pocket, relief).clean()
yoke9 = max(yoke9.Solids(), key=lambda s: s.Volume())
# Upper 51111 washer, measured OD 78 mm. ASA-CF printed the original
# 78.35 mm seat at 77.60 mm. Target about 0.20 mm diametral clearance.
UPPER_SEAT_DIAMETER = 78.95
seat_r = UPPER_SEAT_DIAMETER / 2
# Retain the 0.05 mm entry chamfer and the axial stop at Z66.
seat_tool = (
    cq.Workplane("XZ")
    .polyline([(0, 61.05), (seat_r + 0.05, 61.05), (seat_r, 61.10),
               (seat_r, 66.0), (0, 66.0)])
    .close()
    .revolve()
    .val()
)
yoke9 = yoke9.cut(seat_tool).clean()
assert yoke9.isValid()
if __name__ == "__main__":
    print(
        "hole",
        bbox(hole),
        round(hole.Volume(), 1),
        "volume",
        round(oldyoke.Volume() / 1000, 1),
        round(yoke9.Volume() / 1000, 1),
        bbox(yoke9),
    )
