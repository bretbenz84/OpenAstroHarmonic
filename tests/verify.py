"""Verify binary STL files and compare optional CAD rebuilds against the release."""

from pathlib import Path
import argparse
import numpy as np

ROOT = Path(__file__).resolve().parents[1]


def read(path):
    with path.open("rb") as f:
        f.seek(80)
        count = int.from_bytes(f.read(4), "little")
        assert count and path.stat().st_size == 84 + 50 * count, path
        triangles = np.fromfile(f, dtype="<3f4,(3,3)<f4,<u2")["f1"].astype(float)
    assert np.isfinite(triangles).all(), path
    if path.name == "yoke.stl":
        # Inspect the full motor pocket ceiling in upright print coordinates.
        x, y, z = triangles.mean(axis=1).T
        roof = triangles[
            (x > -10.5) & (x < 30.4) & (y > 35) & (y < 41.4)
            & (z > 49) & (z < 73)
        ]
        normals = np.cross(roof[:, 1] - roof[:, 0], roof[:, 2] - roof[:, 0])
        down = normals[normals[:, 2] < 0]
        # The projected area guards against a missing roof or stale selection.
        assert np.isclose(-down[:, 2].sum() / 2, 40.9 * 6.4), path
        assert np.all(np.linalg.norm(down[:, :2], axis=1) >= -down[:, 2] * 0.9999), (
            path, "Motor pocket roof below 45 degrees"
        )
    volume = (
        np.einsum(
            "ij,ij->", triangles[:, 0], np.cross(triangles[:, 1], triangles[:, 2])
        )
        / 6
    )
    low = triangles.min((0, 1))
    high = triangles.max((0, 1))
    assert volume > 0 and abs(low[2]) < 0.001, (path, volume, low)
    return np.r_[low, high], volume


parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument(
    "--rebuilt",
    action="store_true",
    help="Also compare bounds and volume of build/stl files",
)
args = parser.parse_args()
errors = []
for directory, total in [("common", 20), ("left", 3), ("right", 3)]:
    files = sorted((ROOT / "stl" / directory).glob("*.stl"))
    assert len(files) == total, directory
    selected = {f.name[:3] for f in files} & {"028", "037", "200"}
    assert selected == (set() if directory == "common" else {"028", "037", "200"}), (
        directory
    )
    for path in files:
        bounds, volume = read(path)
        if args.rebuilt:
            fresh, v = read(ROOT / "build" / "stl" / directory / path.name)
            delta = np.max(abs(fresh - bounds))
            diff = abs(v / volume - 1)
            if delta > 0.02 or diff > 0.0005:
                errors.append((path.name, delta, diff, bounds, fresh))
        print(f"{path.name:44} {volume / 1000:8.3f} cm³")
sample = Path("optional/cam-test.stl")
bounds, volume = read(ROOT / "stl" / sample)
if args.rebuilt:
    fresh, v = read(ROOT / "build/stl" / sample)
    assert np.max(abs(fresh - bounds)) < 0.02 and abs(v / volume - 1) < 0.0005
print("Optional cam fit sample passed.")
blank = Path("optional/screen-blank.stl")
bounds, volume = read(ROOT / "stl" / blank)
assert np.allclose(bounds, [-17.9, -17.9, 0, 17.9, 17.9, 3.7], atol=0.01)
if args.rebuilt:
    fresh, v = read(ROOT / "build" / "stl" / blank)
    assert np.max(abs(fresh - bounds)) < 0.02 and abs(v / volume - 1) < 0.0005
print("Optional screen blank passed.")
latitude = ROOT / "stl" / "latitude"
expected = {f"cradle-{a}deg.stl" for a in (19, 26, 32, 47, 55, 63, 67)}
assert {p.name for p in latitude.glob("*.stl")} == expected
for name in sorted(expected):
    bounds, volume = read(latitude / name)
    assert np.allclose(bounds[[1, 4]], [-30.5, 30.5], atol=0.01), name
    rebuilt = ROOT / "build" / "stl" / "latitude" / name
    if args.rebuilt and rebuilt.exists():
        fresh, v = read(rebuilt)
        assert np.max(abs(fresh - bounds)) < 0.02 and abs(v / volume - 1) < 0.0005
print("Seven alternative cradles passed.")
if errors:
    raise SystemExit(f"Bounds or volume mismatch: {errors}")
print("26 base STL files passed. Use 19 shared files, one cradle and 3 matching screen files.")
