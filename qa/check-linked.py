"""Fail closed for an integration run that explicitly requires local shop names.

Run from the repository after building the places checker. The normal preview
and unbound-map workflows deliberately do not require private address data.
"""
import re
import subprocess
import sys
from collections import Counter
from pathlib import Path

sys.dont_write_bytecode = True
from places.audit import rows, unique


def expected_counts():
    # Never echo a private row, even when an input is malformed.
    blocks = unique(rows("assets/places/blocks.tsv"), "road")
    reviewed = unique(rows("local/places-addresses.tsv"), "id")
    unique(reviewed.values(), "road")
    if not reviewed:
        raise ValueError("Empty local address table")
    expected = {}
    for code, row in reviewed.items():
        block = blocks.get(row["road"])
        if not block or block["profile"] == "hold":
            raise ValueError("Address has no reviewed block")
        expected[code] = block["key"]

    lines = Path("local/places-links.tsv").read_text(encoding="utf-8-sig").splitlines()
    linked = {}
    for line in lines[1:]:
        code, key, levels, use = line.split("\t")
        if code in linked or not levels.isdecimal() or not use.isdecimal():
            raise ValueError("Invalid private link")
        linked[code] = key
    if linked != expected:
        raise ValueError("Links differ from the reviewed address table")

    keys = set(expected.values())
    displays = Counter(t["display"] for t in rows("assets/places/tenants.tsv")
                       if t["key"] in keys and t["display"] != "-")
    if not displays:
        raise ValueError("No displayable tenants at linked addresses")
    print(f"Reviewed {len(keys)}, directory only {displays['index']}, "
          f"also on exterior {displays['entry'] + displays['sign']} "
          f"({displays['entry']} entrances, {displays['sign']} signs only)", flush=True)
    return len(keys), sum(displays.values())


def main():
    if not Path("assets/dongtan.map").is_file():
        raise ValueError("A local building layer is required")
    expected = expected_counts()
    # The native checker validates the map fingerprint and each feature's
    # level/use, then checks actual plaque vertices, openings and obstacles.
    run = subprocess.run([str(Path("build/places-check.exe").resolve())],
                         stdout=subprocess.PIPE, check=True)
    summary = re.search(rb"surveyed (\d+) listings (\d+) atlas ", run.stdout)
    if not summary or tuple(map(int, summary.groups())) != expected:
        raise ValueError("Rendered counts differ from the reviewed links")
    print("PASS: the local world contains all expected buildings and directory rows")


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, KeyError, subprocess.CalledProcessError) as exc:
        reason = str(exc) if type(exc) is ValueError else type(exc).__name__
        sys.exit(f"FAIL: {reason}. Check local inputs, binding and the places build.")
