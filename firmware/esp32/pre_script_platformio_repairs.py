Import("env")

import os
from pathlib import Path


def cprint(*args, **kwargs):
    print("pre_script_platformio_repairs.py:", *args, **kwargs)


def add_local_pythonpath():
    project_dir = Path(env["PROJECT_DIR"]).resolve()
    existing_path = env["ENV"].get("PYTHONPATH", "")
    path_parts = [str(project_dir)]
    if existing_path:
        path_parts.append(existing_path)
    env["ENV"]["PYTHONPATH"] = os.pathsep.join(path_parts)
    cprint(f"Added project root to PYTHONPATH: {project_dir}")


def repair_ssd1306_manifest():
    libdeps_dir = Path(env["PROJECT_DIR"]) / ".pio" / "libdeps"
    if not libdeps_dir.exists():
        cprint(f"No libdeps directory yet at {libdeps_dir}, skipping manifest repair")
        return

    broken_fragment = """    }
    {
        "name": "Lutz Kretzschmar (this fork)","""
    fixed_fragment = """    },
    {
        "name": "Lutz Kretzschmar (this fork)","""

    repaired_files = []
    for manifest_path in libdeps_dir.glob("**/ESP8266 and ESP32 OLED driver for SSD1306 displays/library.json"):
        try:
            manifest_text = manifest_path.read_text(encoding="utf-8")
        except OSError as exc:
            cprint(f"Could not read {manifest_path}: {exc}")
            continue

        if fixed_fragment in manifest_text:
            continue
        if broken_fragment not in manifest_text:
            cprint(f"Expected broken fragment not found in {manifest_path}, skipping")
            continue

        manifest_path.write_text(
            manifest_text.replace(broken_fragment, fixed_fragment, 1),
            encoding="utf-8",
        )
        repaired_files.append(str(manifest_path))

    if repaired_files:
        for repaired_file in repaired_files:
            cprint(f"Repaired broken library manifest: {repaired_file}")
    else:
        cprint("No broken SSD1306 manifests needed repair")


add_local_pythonpath()
repair_ssd1306_manifest()
