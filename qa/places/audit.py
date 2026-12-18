"""Check evidence keys and optionally bind a reviewed local address list.

Run from the project root with Python 3.10+. Default mode is read-only.
The street address join is deliberately separate from the fictional preview.
"""
import argparse
import csv
import re
import subprocess
from collections import Counter
from pathlib import Path


def rows(path):
    with open(path, encoding="utf-8-sig", newline="") as stream:
        for row in csv.DictReader(stream, delimiter="\t"):
            if not all(row.values()) or None in row:
                raise ValueError(f"Bad TSV record in {path}")
            yield row


def unique(records, field):
    result = {}
    for r in records:
        if r[field] in result:
            raise ValueError(f"Duplicate {field}")
        result[r[field]] = r
    return result


def compare_ids(commit):
    """Check public atlas order without reading a map or the local join."""
    if not re.fullmatch(r"[0-9a-fA-F]{7,40}", commit):
        raise ValueError("Expected a baseline commit SHA")

    def catalog(rev):
        def table(name):
            path = f"assets/places/{name}.tsv"
            if not rev:
                return rows(path)
            data = subprocess.check_output(["git", "show", f"{rev}:{path}"])
            return csv.DictReader(data.decode("utf-8-sig").splitlines(), delimiter="\t")

        # readSurvey assigns two cells per linked block before any tenants.
        labels = [(b["key"], field) for b in table("blocks") if b["profile"] != "hold"
                  for field in ("title", "address")]
        signs = {}
        for t in table("tenants"):
            if t["display"] == "-":
                continue
            key = t["key"], t["tenant"]
            labels.append(key)
            if t["signFloor:tile"] != "-":
                signs[key] = t["signFloor:tile"]
        return labels, signs

    old, art = catalog(commit)
    current, signs = catalog(None)
    if current[:len(old)] != old:
        raise ValueError("A previous directory ID changed")
    if any(signs.get(key) != tile for key, tile in art.items()):
        raise ValueError("A previous exterior tile changed")
    print(len(old), "directory IDs and", len(art), "exterior assignments preserved")


def audit():
    blocks = unique(rows("assets/places/blocks.tsv"), "key")
    sources = unique(rows("docs/places/sources.tsv"), "id")
    by_road = unique(blocks.values(), "road")
    for r in sources.values():
        if not r["url"].startswith(("https://", "http://")):
            raise ValueError("Missing source URL")
    for b in blocks.values():
        if not b["source"].startswith("https://"):
            raise ValueError(f"Missing building evidence for {b['key']}")
        if b["status"] == "record" and int(b["above"]) < 1:
            raise ValueError("Invalid building height")
        if int(b["baseTop"]) and not b["programmeSource"].startswith("https://"):
            raise ValueError("Missing podium evidence")
    statuses, displays, seen = Counter(), Counter(), set()
    units = entrances = faces = records = 0
    for t in rows("assets/places/tenants.tsv"):
        b = blocks[t["key"]]
        if set(t["source"].split("+")) - sources.keys():
            raise ValueError(f"Unresolved citation for {t['key']}")
        statuses[t["floorStatus"]] += 1
        displays[t["display"]] += 1
        units += any(c.isdigit() for c in t["unit"])
        entrances += t["entry"] != "-"
        faces += t["facing"] != "-"
        records += int(t["records"])
        if t["display"] == "-":
            continue
        pair = t["key"], t["tenant"]
        if pair in seen or b["profile"] == "hold":
            raise ValueError(f"Duplicate or unbound tenant at {t['key']}")
        seen.add(pair)
        if t["floorStatus"] not in {"listed", "checked"}:
            raise ValueError("Unresolved tenant on directory")
        if t["key"] == "107-2" and t["display"] in {"entry", "sign"}:
            confirmed = {"1F:46": ("104", "남광장대박수산"), "1F:47": ("105", "놀부포차")}
            if (confirmed.get(t["signFloor:tile"]) != (t["unit"], t["tenant"])
                    or (t["floor"], t["facing"], t["entry"], t["display"]) != ("1", "N", "-", "sign")
                    or t["floorStatus"] != "checked"
                    or not {"NV2", "WV" + t["unit"]}.issubset(t["source"].split("+"))):
                raise ValueError("Unconfirmed Water Valley sign or entrance")
        elif t["key"] == "106-6" and t["display"] in {"entry", "sign"}:
            # Unit 104 and the doorway below the 4B sign are not assigned.
            fronts = {
                "1F:32": "109~111", "1F:33": "112", "1F:34": "113·114",
                "2F:35": "206-1·206-2·207", "1F:36": "101~103", "1F:38": "105",
                "1F:39": "106", "1F:40": "107", "1F:41": "108", "2F:42": "201·202",
                "2F:43": "203·204·205-1·205-2",
            }
            cell = t["signFloor:tile"]
            if fronts.get(cell) != t["unit"] or t["floorStatus"] != "checked":
                raise ValueError("Unknown Highvill header or unit")
            art = int(cell.split(":")[1])
            direction = "W" if art <= 35 else "E"
            if (t["floor"] != cell[0] or t["facing"] != direction
                    or f"+N{direction}" not in t["source"] or (art <= 34) != (t["display"] == "entry")
                    or (art <= 34) != (t["entry"] != "-")
                    or (art == 32 and ("+NN1" not in t["source"] or not t["entry"].startswith("북면")))):
                raise ValueError("Unconfirmed Highvill direction or door")
        elif t["signFloor:tile"] == "2F:55.7":
            if ((t["key"], t["floor"], t["unit"], t["facing"], t["entry"], t["display"])
                    != ("104-6", "2", "202", "E", "-", "sign")
                    or t["floorStatus"] != "checked" or "V27" not in t["source"].split("+")):
                raise ValueError("Unconfirmed Prime upper fascia")
        elif t["display"] in {"entry", "sign"}:
            if ((t["entry"] == "-") != (t["display"] == "sign")
                    or t["facing"] == "-" or not t["signFloor:tile"].startswith("1F:")
                    or t["floorStatus"] != "checked" or t["floor"] != "1" or "+V" not in t["source"]):
                raise ValueError("Unsigned facade assignment")
        elif t["display"] != "index" or t["signFloor:tile"] != "-":
            raise ValueError("Unexpected exterior sign")
        floor = t["floor"]
        limit = b["below" if floor.startswith("B") else "above"]
        n = int(floor.removeprefix("B"))
        last = n if t["through"] == "-" else int(t["through"])
        if n < 1 or last < n or (limit != "-" and last > int(limit)):
            raise ValueError(f"Outside storey range at {t['key']}")
    print(len(blocks), "addresses", dict(Counter(b["status"] for b in blocks.values())))
    print(records, "registry rows", dict(statuses), dict(displays))
    print(units, "numeric unit references,", entrances, "access notes,", faces, "facings")
    return by_road


def bind(by_road, map_path):
    # Neither the private id/address pairs nor the map signature belong in Git.
    data = map_path.read_bytes()
    signature = 2166136261
    for byte in data:
        signature = ((signature ^ byte) * 16777619) & 0xffffffff
    features = {}
    for line in data.decode("utf-8-sig").splitlines():
        if line.startswith("B "):
            _, code, levels, use, *_ = line.split()
            if code in features:
                raise ValueError("Duplicate local id")
            features[code] = (int(levels), int(use))
    addresses = unique(rows("local/places-addresses.tsv"), "id")
    unique(addresses.values(), "road")
    lines = [str(signature)]
    for code, address in addresses.items():
        b = by_road[address["road"]]
        levels, use = features[code]
        if b["profile"] == "hold":
            raise ValueError("Unreviewed block in local links")
        lines.append(f"{int(code)}\t{b['key']}\t{levels}\t{use}")
    dest = Path("local/places-links.tsv")
    temp = dest.with_suffix(".tmp")
    temp.write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")
    temp.replace(dest)
    print(len(addresses), "private links written")


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--compare-ids", metavar="SHA", help="verify earlier label and sign IDs")
    parser.add_argument("--bind", metavar="MAP", type=Path,
                        help="write local/places-links.tsv from reviewed local/places-addresses.tsv")
    args = parser.parse_args()
    inventory = audit()
    if args.compare_ids:
        compare_ids(args.compare_ids)
    if args.bind:
        bind(inventory, args.bind)
