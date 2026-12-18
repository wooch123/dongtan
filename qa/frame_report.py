"""Summarize Dongtan Plus FRAME/SPIKE diagnostics without printing map or player data."""
import argparse
from bisect import bisect_right
from collections import Counter
import json
from pathlib import Path
import re
from statistics import median
import sys


FIELDS = re.compile(r"(\w+)=([^\s]+)")
STAMP = re.compile(r"\+([\d.]+)s (FRAME|END) (.+)")
STAGES = ("events", "sim", "audio", "submit", "present", "cap_wait")


def summarize(lines):
    totals = Counter()
    stages = Counter()
    minutes = Counter()
    peaks = []
    seen = set()
    worst = 0.0
    end = None
    window = None
    environment = None
    transitions = []
    kinds = {}
    samples = {}
    for line in lines:
        if " STATE next_id=" in line:
            fields = dict(FIELDS.findall(line))
            state = (fields.get("weather"), fields.get("time"))
            if environment is not None and environment != state:
                frame = int(fields["next_id"])
                transitions.append(frame)
                if state[1] == environment[1]:
                    kinds[frame] = "weather"
                else:
                    kinds[frame] = "combined" if state[0] != environment[0] else "light"
            environment = state
            continue
        if " GPU_SKY id=" in line:
            fields = dict(FIELDS.findall(line))
            frame = int(fields["id"])
            # Asynchronous queries can arrive after a later change. Match
            # by frame ID and ignore a repeated sample for the same switch.
            if frame in kinds:
                setup, probe, *_ = map(float, fields["passes"].split("/"))
                samples[frame] = (float(fields["ms"]), setup + probe)
            continue
        stamp = STAMP.match(line)
        if stamp:
            second, kind, text = stamp.groups()
            values = dict(FIELDS.findall(text))
            if kind == "END":
                end = values
                window = None
                continue
            start, stop = map(int, values["id"].split("-"))
            n = int(values["n"])
            late = int(values["over25"])
            if stop - start + 1 != n or not 0 <= late <= n:
                raise ValueError("Inconsistent FRAME counters")
            totals.update(frames=n, over25=late, over50=int(values["over50"]))
            worst = max(worst, float(values["max"]))
            if late:
                minutes[int(float(second) // 60)] += late
            window = (start, stop, float(second)) if late else None
        elif window and line.lstrip().startswith("SPIKE "):
            # One maximum per reporting window. Do not count a NEAR record,
            # F9 marker, or a second copy of the same maximum as another delay.
            fields = dict(FIELDS.findall(line))
            frame = int(fields["worst_id"])
            if not window[0] <= frame <= window[1] or frame in seen:
                continue
            seen.add(frame)
            stage = max(STAGES, key=lambda k: float(fields[k]))
            stages[stage] += 1
            # Count from the first frame rendered with changed light or
            # weather. Presentation may block several frames after submission.
            index = bisect_right(transitions, frame)
            lag = frame - transitions[index - 1] if index else None
            peaks.append(dict(frame=frame, frames_since_change=lag,
                              window_end_s=window[2], ms=float(fields["ms"]),
                              stage=stage, stage_ms=float(fields[stage])))
            window = None
    if not totals["frames"]:
        raise ValueError("No completed FRAME windows")
    if end and any(int(end[k]) != totals[k] for k in ("frames", "over25", "over50")):
        raise ValueError("END does not match FRAME totals")
    sky = {}
    for kind, count in Counter(kinds.values()).items():
        points = [v for frame, v in samples.items() if kinds[frame] == kind]
        sky[kind] = dict(changes=count, samples=len(points))
        if points:
            total, lighting = zip(*points)
            sky[kind].update(gpu_median_ms=median(total),
                             setup_probe_median_ms=round(median(lighting), 3))
    return dict(sky=sky, status=end["status"] if end else "incomplete",
                fps=float(end["fps"]) if end else None, worst_ms=worst, **totals,
                stages=dict(stages), unclassified=totals["over25"] - len(peaks),
                late_by_log_minute=dict(sorted(minutes.items())),
                peaks=sorted(peaks, key=lambda p: -p["ms"]))


def display(name, result, limit):
    fps = result["fps"]
    rate = f"{fps:.2f}" if fps is not None else "unavailable"
    print(f"{name}  {result['status']}  {result['frames']:,} frames  {rate} fps  "
          f"max {result['worst_ms']:.2f} ms  >25 ms {result['over25']}  >50 ms {result['over50']}")
    for kind, info in result["sky"].items():
        stats = ("  GPU median {gpu_median_ms:.3f} ms  setup+probe median "
                 "{setup_probe_median_ms:.3f} ms").format(**info) if info["samples"] else ""
        print(f"  {kind}  first frame samples {info['samples']}/{info['changes']}{stats}")
    if not result["over25"]:
        return
    print("  Largest measured stage of each window peak",
          *(f"{k}={v}" for k, v in sorted(result["stages"].items())),
          f"unclassified frames={result['unclassified']}")
    print("  Late frames by window end (minutes from log start)",
          *(f"+{k}m={v}" for k, v in result["late_by_log_minute"].items()))
    for peak in result["peaks"][:limit]:
        age = peak["frames_since_change"]
        timing = f"  light/weather +{age} frames" if age is not None else ""
        print("  +{window_end_s:.2f}s  frame {frame}  {ms:.2f} ms  {stage} {stage_ms:.2f} ms".format(**peak)
              + timing)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("logs", nargs="*", type=Path, help="defaults to the newest game log")
    parser.add_argument("--limit", default=5, type=int, help="peak records per text summary")
    parser.add_argument("--json", action="store_true", help="emit all available peaks")
    parser.add_argument("--strict", action="store_true", help="fail if any frame exceeded 25 ms")
    args = parser.parse_args()
    if args.limit < 0:
        parser.error("limit must be non-negative")
    files = args.logs or sorted(Path("logs").glob("DongtanPlus-*.log"),
                                key=lambda p: p.stat().st_mtime, reverse=True)[:1]
    if not files:
        parser.error("no game log found")
    results = []
    failed = False
    for path in files:
        try:
            with path.open(encoding="utf-8-sig") as stream:
                report = summarize(stream)
        except (OSError, ValueError, KeyError) as exc:
            print(f"{path.name}: {exc}", file=sys.stderr)
            failed = True
            continue
        if report["status"] != "ok" or (args.strict and report["over25"]):
            failed = True
        if args.json:
            results.append(dict(name=path.name, **report))
        else:
            display(path.name, report, args.limit)
    if args.json:
        print(json.dumps(results, ensure_ascii=True, indent=2))
    return int(failed)


if __name__ == "__main__":
    sys.exit(main())
