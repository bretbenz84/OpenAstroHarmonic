"""Writes the printed parts that change for the 9:1 drive, as placed on the mount (STEP), then every print file (STL, see meshes.py)."""

from base import export_base
from block import body9, spacer
from cover import hood9
from cradle import arm
from geometry import BUILD, bbox, cq
from meshes import export_meshes
from rear import bridge
from screen_blank import export_blank
from yoke import yoke9

if __name__ == "__main__":
    BUILD.mkdir(exist_ok=True)
    for n, s in {
        "cradle": arm,
        "rear-block": bridge,
        "yoke": yoke9,
        "drive-block": body9,
        "cover": hood9,
    }.items():
        assert s.isValid() and len(s.Solids()) == 1, n
        cq.exporters.export(cq.Workplane(obj=s), str(BUILD / f"{n}.step"))
        print(n, round(s.Volume() / 1000, 1), "cm3", bbox(s))
    cq.exporters.export(cq.Workplane(obj=spacer), str(BUILD / "spacer.step"))

    export_meshes()
    export_base()
    export_blank()
