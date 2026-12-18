"""Correlate HUD work with desktop frame tags from a single motion --output-probe run."""
import argparse
import csv
import json
from pathlib import Path
import sys

from display_report import cadence, distribution, summarize


FIELDS = "id,rows,paint_us,transfer_us,tag_start_qpc,submit_qpc,input_qpc,frequency".split(",")


def correlate(hud, desktop):
    # Validate the display clock, ID ordering and the interval denominator
    # against the standalone report. A missing tag is never a long interval.
    desktop = list(desktop)
    timing = summarize(desktop)
    tags = csv.DictReader(desktop)
    if "input_qpc" not in tags.fieldnames:
        raise ValueError("desktop trace has no input times")
    frames = csv.reader(hud)
    if next(frames, []) != FIELDS:
        raise ValueError("unexpected HUD header")
    work = {}
    previous = 0
    frequency = None
    for i, row in enumerate(frames, 1):
        ident, rows, paint, transfer, stamp, sent, start, hz = map(int, row)
        if ident != i or not previous < start <= stamp <= sent or hz <= 0 or frequency not in (None, hz):
            raise ValueError(f"inconsistent submission {i}")
        if min(rows, paint, transfer) < 0 or (not rows and (paint or transfer)):
            raise ValueError(f"invalid HUD cost at {i}")
        if (paint + transfer) * hz > (stamp - start) * 1_000_000:
            raise ValueError(f"HUD outside frame at {i}")
        previous, frequency = sent, hz
        work[ident] = rows, paint, transfer, stamp, sent, start

    gaps = {True: [], False: []}
    prev_id = prev_time = None
    for tag in tags:
        ident, shown = int(tag["id"]), int(tag["qpc"])
        if ident not in work:
            raise ValueError(f"unknown desktop ID {ident}")
        rows, _, _, _, sent, start = work[ident]
        if (sent, start, frequency) != tuple(int(tag[k]) for k in ("submit_qpc", "input_qpc", "frequency")):
            raise ValueError(f"mismatched desktop and HUD at {ident}")
        if prev_id == ident - 1:
            gaps[bool(rows)].append((shown - prev_time) * 1000 / frequency)
        prev_id, prev_time = ident, shown

    def group(changed):
        samples = [frame for frame in work.values() if bool(frame[0]) == changed]
        return {
            "frames": len(samples),
            "rows": sum(f[0] for f in samples),
            "paint": distribution([f[1] / 1000 for f in samples]),
            "transfer": distribution([f[2] / 1000 for f in samples]),
            "hud": distribution([(f[1] + f[2]) / 1000 for f in samples]),
            "tag": distribution([(f[4] - f[3]) * 1000 / frequency for f in samples]),
            "input_to_submit": distribution([(f[4] - f[5]) * 1000 / frequency for f in samples]),
            "desktop": cadence(gaps[changed]),
        }

    return {
        "submitted": len(work), "unobserved": len(work) - timing["tags"],
        "updated": group(True), "reused": group(False),
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("hud", type=Path)
    parser.add_argument("display", type=Path)
    parser.add_argument("--require-complete", action="store_true")
    args = parser.parse_args()
    try:
        with args.hud.open(encoding="utf-8-sig", newline="") as hud, \
                args.display.open(encoding="utf-8-sig", newline="") as desktop:
            result = correlate(hud, desktop)
        print(json.dumps(result))
        return int(args.require_complete and result["unobserved"] > 0)
    except (ValueError, OSError, csv.Error) as exc:
        print(str(exc), file=sys.stderr)
        return 1


if __name__ == "__main__":
    sys.exit(main())
