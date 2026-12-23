"""Separate deliberately delayed frames from subsequent recovery in a gate probe."""
import argparse
import csv
import io
import json
from pathlib import Path
import re
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from display_report import cadence, distribution, summarize


def analyze(log, trace):
    events = [int(x) for x in re.findall(r"^Forced after=(\d+) ", log, re.M)]
    if events != list(range(180, 3401, 140)):
        raise ValueError("expected all 24 ordered wakes from --simulate-late-wake")
    play = re.search(r"PLAY target_fps=([0-9.]+) refreshes=2 ", log)
    if not play or not 59.85 <= float(play[1]) <= 60.15:
        raise ValueError("expected a synchronized 120 Hz trace")
    period = 1000 / float(play[1])
    summary = summarize(io.StringIO(trace))
    if not summary["input_to_desktop"]:
        raise ValueError("input samples required")
    samples = {int(row["id"]): row for row in csv.DictReader(io.StringIO(trace))}

    def window(start, stop):
        gaps, errors, delays = [], [], []
        for event in events:
            for offset in range(start, stop):
                current = samples.get(event + offset)
                prior = samples.get(event + offset - 1)
                if not prior or not current:
                    continue
                scale = 1000 / int(current["frequency"])
                gap = (int(current["input_qpc"]) - int(prior["input_qpc"])) * scale
                if gap <= 0:
                    raise ValueError("non-monotonic input clock")
                errors.append(abs(gap - period))
                gaps.append((int(current["qpc"]) - int(prior["qpc"])) * scale)
                delays.append((int(current["qpc"]) - int(current["input_qpc"])) * scale)
        return dict(missing_pairs=len(events) * (stop - start) - len(gaps),
                    input_interval_error=distribution(errors), desktop=cadence(gaps),
                    input_to_desktop=distribution(delays))

    return dict(forced=window(1, 2), recovery=window(2, 14), settled=window(14, 121))


if __name__ == "__main__":
    args = argparse.ArgumentParser(description=__doc__)
    args.add_argument("log", type=Path)
    args.add_argument("trace", type=Path)
    paths = args.parse_args()
    raw = paths.log.read_text(encoding="utf-8-sig")
    if not re.search(r"^Output file logs[/\\]" + re.escape(paths.trace.name) + r"\s*$", raw, re.M):
        args.error("display trace does not match the motion log")
    print(json.dumps(analyze(raw, paths.trace.read_text(encoding="utf-8-sig")), indent=2))
