"""Stress the real GDI sign texture and mesh without touching installed data."""
import shutil
import subprocess
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


def fixture(folder, count):
    target = folder / "assets/places"
    target.mkdir(parents=True, exist_ok=True)
    for name in ("blocks.tsv", "tenants.tsv"):
        shutil.copyfile(ROOT / "assets/places" / name, target / name)
    path = target / "tenants.tsv"
    used = int(subprocess.check_output([ROOT / "build/places-check.exe", "--atlas-used"], cwd=ROOT))
    with path.open("a", encoding="utf8", newline="") as stream:
        if not path.read_bytes().endswith(b"\n"):
            stream.write("\n")
        for slot in range(used + 1, count + 1):
            # Eight boundary plaques on a preview facade, filler elsewhere.
            key = "92-7" if (slot - 505) % 32 in (0, 31) else "106-5"
            row = [key, f"검증{slot}", "1", "-", "-", "-", "-", "listed",
                   "QA", "-", "-", "1", "QA", "index", "-"]
            stream.write("\t".join(row) + "\n")
    return max(used, count)


if __name__ == "__main__":
    exe = ROOT / "build/places-check.exe"
    with tempfile.TemporaryDirectory(dir=exe.parent) as tmp:
        for n in (505, 536, 537, 568, 569, 600, 601, 632, 633):
            n = fixture(Path(tmp), n)
            subprocess.run([exe, "--atlas", str(n)], cwd=tmp, check=True)
