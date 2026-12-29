"""Writes the seven print files in build/stl/common/ from the STEP files, turned for printing. Fine facets: within 0.005 mm of the CAD, 2 degrees each."""

from block import body9, spacer
from geometry import BUILD, Y, box, cq, rot, tr
from service import service_set

FINE = dict(tolerance=0.005, angularTolerance=0.035)
flat = lambda s: tr(s, (0, 0, -s.BoundingBox().zmin))


def export_meshes():
    small = [tr(spacer, (q, 14, 0)) for q in (0, 12, 24)]
    OUT = BUILD / "stl" / "common"
    OUT.mkdir(exist_ok=True, parents=True)

    def save(s, n):
        cq.exporters.export(cq.Workplane(obj=flat(s)), str(OUT / f"{n}.stl"), **FINE)

    for n in ("yoke", "cover", "cradle", "rear-block"):
        s = cq.importers.importStep(str(BUILD / (n + ".step"))).val()
        assert s.isValid() and len(s.Solids()) == 1, n
        save(
            rot(s, Y, 180 - (90 - 38.578)) if n == "cradle" else s, n
        )  # the cradle prints on its round face
    save(cq.Compound.makeCompound(small), "spacers")
    service = service_set()
    assert service.isValid() and len(service.Solids()) == 5
    save(service, "motor-service")

    # Preserve the bore orientation and mesh resolution on the fit sample.
    optional = OUT.parent / "optional"
    optional.mkdir(exist_ok=True)
    sample = body9.intersect(box(12.5, 31, 104, 5, 19, 16)).clean()
    for part, path in (
        (body9, OUT / "drive-block.stl"),
        (sample, optional / "cam-test.stl"),
    ):
        assert part.isValid() and len(part.Solids()) == 1
        flat(part).exportStl(
            str(path), tolerance=0.003, angularTolerance=0.035, relative=False
        )


if __name__ == "__main__":
    export_meshes()
