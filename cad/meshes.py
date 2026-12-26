"""Writes the seven print files in build/stl/common/ from the STEP files, turned for printing. Fine facets: within 0.005 mm of the CAD, 2 degrees each."""

from block import shims, spacer
from geometry import BUILD, Y, cq, rot, tr
from service import service_set

FINE = dict(tolerance=0.005, angularTolerance=0.035)
flat = lambda s: tr(s, (0, 0, -s.BoundingBox().zmin))


def export_meshes():
    small = []
    for i, t in enumerate(sorted(shims)):
        small += [
            tr(shims[t], (i * 16, 0, 0)),
            tr(shims[t], (i * 16, 8, 0)),
        ]  # thinnest pair at the low X end
    small += [tr(spacer, (q, 14, 0)) for q in (0, 12, 24)]
    OUT = BUILD / "stl" / "common"
    OUT.mkdir(exist_ok=True, parents=True)

    def save(s, n):
        cq.exporters.export(cq.Workplane(obj=flat(s)), str(OUT / f"{n}.stl"), **FINE)

    for n in ("yoke", "drive-block", "cover", "cradle", "rear-block"):
        s = cq.importers.importStep(str(BUILD / (n + ".step"))).val()
        assert s.isValid() and len(s.Solids()) == 1, n
        save(
            rot(s, Y, 180 - (90 - 38.578)) if n == "cradle" else s, n
        )  # the cradle prints on its round face
    save(cq.Compound.makeCompound(small), "shims-and-spacers")
    save(service_set(), "motor-service")


if __name__ == "__main__":
    export_meshes()
