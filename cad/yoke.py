"""Yoke for the 9:1 drive: raised cheeks with a pocket in its right wall for the motor, a longer relief under the
screw's 48T, and the left M4 foot moved from (41,-27) to (44,-24) so the block can shift sideways and a driver clears the 48T."""

from geometry import bbox, box, cq, tr
from tower import yoke as oldyoke

YP = 41.4  # how far right the motor pocket reaches. The wall was at 35
pocket = (
    cq.Workplane("XZ", origin=(0, YP, 0))
    .polyline(
        [(-10.5, 78.6), (30.4, 78.6), (30.4, 107.5), (19.5, 115.2), (-10.5, 115.2)]
    )
    .close()
    .extrude(YP - 34.0)
    .val()
)
pocket = cq.Workplane(obj=pocket).edges(">Y and |X").chamfer(3.0).val()
relief = box(31.1, -9.9, 72.0, 18.2, 25.8, 6.0)
# The left foot hole and its nut pocket, moved with their shape unchanged.
near = box(
    41, -27, oldyoke.BoundingBox().zmin, 9, 10.4, 76 - oldyoke.BoundingBox().zmin
)
hole = max(near.cut(oldyoke).Solids(), key=lambda s: s.BoundingBox().zlen)
yoke9 = oldyoke.fuse(hole).clean().cut(tr(hole, (3, 3, 0)), pocket, relief).clean()
yoke9 = max(yoke9.Solids(), key=lambda s: s.Volume())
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
