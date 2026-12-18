"""Summarize game tag timing from motion --output-probe, including v6 traces."""
import argparse
import csv
import json
from pathlib import Path
import sys


def distribution(values):
    if not values:
        return None
    values.sort()
    n = len(values)
    return {
        "count": n,
        "median_ms": values[n // 2],
        "p95_ms": values[(n * 95 - 1) // 100],
        "p99_ms": values[(n * 99 - 1) // 100],
        "max_ms": values[-1],
        "over25": sum(v > 25 for v in values),
    }


def cadence(intervals):
    """Use the same boundaries as OutputProbe. Values are desktop gaps in ms."""
    result = distribution(intervals)
    if result is not None:
        result["short"] = sum(v < 12.5 for v in intervals)
        result["long"] = sum(v >= 20.8 for v in intervals)
    return result


def summarize(lines):
    rows = csv.DictReader(lines)
    columns = ["id", "qpc", "frequency", "accumulated"]
    if rows.fieldnames not in (columns, columns + ["submit_qpc", "input_qpc"]):
        raise ValueError("unexpected display header")
    last = None
    gaps, single, submitted, inputs, startup = [], [], [], [], []
    missing = total = 0
    for row in rows:
        if None in row or None in row.values():
            raise ValueError(f"incomplete row {rows.line_num}")
        ident, shown, hz, updates = (int(row[k]) for k in columns)
        if min(ident, shown, hz, updates) <= 0:
            raise ValueError(f"invalid sample at row {rows.line_num}")
        if last is None:
            first = ident
        else:
            prev, stamp, frequency, count = last
            if ident <= prev or shown <= stamp or frequency != hz:
                raise ValueError(f"inconsistent clock or ID at row {rows.line_num}")
            if ident == prev + 1:
                ms = 1000 * (shown - stamp) / hz
                gaps.append(ms)
                # ID 1 has no preceding image. Do not substitute later
                # samples when a tag in the startup window is missing.
                if ident <= 120:
                    startup.append(ms)
                if updates == count == 1:
                    single.append(ms)
            else:
                missing += ident - prev - 1
        if "submit_qpc" in row:
            sent, began = int(row["submit_qpc"]), int(row["input_qpc"])
            if not 0 < began <= sent < shown:
                raise ValueError(f"invalid timing order at row {rows.line_num}")
            submitted.append(1000 * (shown - sent) / hz)
            inputs.append(1000 * (shown - began) / hz)
        total += 1
        last = ident, shown, hz, updates
    if not gaps:
        raise ValueError("no consecutive game frames")
    return {
        "first_id": first, "last_id": ident, "tags": total, "missing_between": missing,
        "interval": cadence(gaps), "uncoalesced": cadence(single),
        "first_120": cadence(startup),
        "submit_to_desktop": distribution(submitted), "input_to_desktop": distribution(inputs),
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("csv", type=Path, nargs="+")
    parser.add_argument("--require-first", action="store_true", help="fail if tag 1 is missing")
    parser.add_argument("--require-startup", action="store_true", help="require all tags from 1 to 120")
    failed = False
    args = parser.parse_args()
    for path in args.csv:
        try:
            with path.open(encoding="utf-8-sig", newline="") as source:
                result = summarize(source)
            print(json.dumps(dict(file=path.name, **result), ensure_ascii=False))
            failed |= args.require_first and result["first_id"] != 1
            if args.require_startup:
                failed |= not result["first_120"] or result["first_120"]["count"] != 119
        except (ValueError, OSError, csv.Error) as exc:
            print(f"{path.name}  {exc}", file=sys.stderr)
            failed = True
    return int(failed)


if __name__ == "__main__":
    sys.exit(main())
