#!/usr/bin/env python3
"""Merge the offline dump into one reference inventory and split CRT from module code.

Reads ``ref/rea/<provider>/<Target>/{procedures,vtables,xrefs}.json`` and writes
``reports/inventory/<Target>.json``:

    python tools/recon/ref_inventory.py --target TOUCH
    python tools/recon/ref_inventory.py --target TOUCH --check-catalogue reccmp/annotations/TOUCH.cpp

Classes:

* ``module``  - reachable from the module's exported ``CreateEntity`` through
  calls and the module's own vtables. These must be written and marked.
* ``library`` - a third-party/CRT name (``_``/``__``/``?``/``@``/``$`` prefix,
  except the export itself).
* ``unknown`` - an unnamed body not reachable from the export. Review it: IDA
  may have missed the edge, or it may be unrecognized CRT.

The reachability walk is the guard against "IDA found only part of the module":
a body with no path from the factory is reported instead of silently counted as
library.
"""

from __future__ import annotations

import argparse
import json
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
REF = ROOT / "ref"
OUT = ROOT / "reports" / "inventory"


def export_address(binary: Path) -> int:
    data = binary.read_bytes()
    pe = struct.unpack_from("<I", data, 0x3C)[0]
    magic = struct.unpack_from("<H", data, pe + 24)[0]
    dd = pe + 24 + (96 if magic == 0x10B else 112)
    exp_rva, exp_size = struct.unpack_from("<II", data, dd)
    if not exp_rva:
        return 0
    # RVA -> file offset
    count = struct.unpack_from("<H", data, pe + 6)[0]
    opt_size = struct.unpack_from("<H", data, pe + 20)[0]
    at = pe + 24 + opt_size
    offset = exp_rva
    for _ in range(count):
        vsize, va, rsize, rptr = struct.unpack_from("<IIII", data, at + 8)
        if va <= exp_rva < va + max(vsize, rsize):
            offset = exp_rva - va + rptr
            break
        at += 40
    n_funcs = struct.unpack_from("<I", data, offset + 20)[0]
    if not n_funcs:
        return 0
    funcs = struct.unpack_from("<I", data, offset + 28)[0]
    image_base = struct.unpack_from("<I", data, pe + 24 + 28)[0]
    # functions RVA -> offset
    at = pe + 24 + opt_size
    for _ in range(count):
        vsize, va, rsize, rptr = struct.unpack_from("<IIII", data, at + 8)
        if va <= funcs < va + max(vsize, rsize):
            funcs = funcs - va + rptr
            break
        at += 40
    return struct.unpack_from("<I", data, funcs)[0] + image_base


def load(provider: str, target: str, name: str):
    path = REF / "rea" / provider / target / name
    if not path.exists():
        return None
    return json.loads(path.read_text(encoding="utf-8"))


def is_ida_switch_table(target: str, row: dict) -> bool:
    """True when IDA materialised an indirect switch table as a procedure.

    IDA names such pseudo-bodies ``sub_<addr>`` but its assembly marks the
    first entry with ``indirect table for switch statement``.  They are data
    embedded in the owning function, not module functions.
    """
    addr = int(row["addr"], 16)
    path = REF / "rea" / "ida" / target / "asm" / f"{addr:X}.asm"
    try:
        lines = path.read_text(encoding="utf-8", errors="replace").splitlines()
    except OSError:
        return False
    for line in lines:
        if not line.strip() or line.startswith("//"):
            continue
        return "; indirect table for switch statement" in line
    return False


def is_library_name(name: str) -> bool:
    if not name or name in ("sub_",):
        return False
    if name.startswith("?CreateEntity"):
        return False
    if name in ("DllEntryPoint", "RtlUnwind", "RtlUnwind@16"):
        return True
    if name.startswith("nullsub"):
        return True
    return name[0] in "_?@$"


def build(target: str) -> dict:
    ida = load("ida", target, "procedures.json") or []
    ghidra = load("ghidra", target, "procedures.json") or ida
    xrefs = load("ida", target, "xrefs.json") or {"functions": []}
    vtables = load("ida", target, "vtables.json") or {"vtables": []}

    records: dict[int, dict] = {}
    for row in ida:
        if is_ida_switch_table(target, row):
            continue
        addr = int(row["addr"], 16)
        records[addr] = {
            "addr": addr,
            "size": row.get("size", 0),
            "name": row.get("name", ""),
            "providers": ["ida"],
            "source": "ida",
            "class": "unknown",
        }
    for row in ghidra:
        addr = int(row["addr"], 16)
        if addr in records:
            records[addr]["providers"].append("ghidra")
            if records[addr]["size"] == 0:
                records[addr]["size"] = row.get("size", 0)
        else:
            records[addr] = {
                "addr": addr,
                "size": row.get("size", 0),
                "name": "",
                "providers": ["ghidra"],
                "source": "ghidra",
                "class": "unknown",
            }

    binary = REF / "MODULES" / f"{target}.dll"
    if not binary.exists():
        binary = REF / "ENGINE.exe"
    export = export_address(binary) if binary.exists() else 0
    # A shipped module can have no export directory at all (PLAYER.dll): its
    # own objects were COMDATs that /OPT:REF dropped, so there is nothing to
    # walk from. Treat the module set as empty instead of failing.
    if export and records.get(export) is None:
        raise SystemExit(f"export {export:#x} not in the dump inventory")

    # The module's own vtables are those referenced as data by the export (the
    # factory stores the vptr). Their slots are module code even when IDA gives
    # one a CRT-looking name (a known VC6 signature collision).
    calls: dict[int, list[int]] = {}
    data: dict[int, list[int]] = {}
    for row in xrefs.get("functions", []):
        addr = int(row["address"], 16)
        calls[addr] = [int(a, 16) for a in row.get("callees", [])]
        data[addr] = [int(a, 16) for a in row.get("data", [])]
    table_targets: dict[int, list[int]] = {}
    for table in vtables.get("vtables", []):
        table_targets[int(table["address"], 16)] = [
            int(entry["address"], 16) for entry in table.get("entries", [])
        ]

    module: set[int] = {export} if export else set()
    queue = [export] if export else []
    while queue:
        addr = queue.pop()
        for table in data.get(addr, []):
            for slot in table_targets.get(table, []):
                if slot in records and slot not in module:
                    module.add(slot)
                    queue.append(slot)
        for callee in calls.get(addr, []):
            if callee in module or callee not in records:
                continue
            name = records[callee]["name"]
            if is_library_name(name):
                continue
            module.add(callee)
            queue.append(callee)

    for addr, record in records.items():
        if addr in module:
            record["class"] = "module"
        elif is_library_name(record["name"]):
            record["class"] = "library"
        else:
            record["class"] = "unknown"

    # An unnamed body inside a library run is library: IDA did not give it a
    # name, but the linker's object order places it between CRT bodies.
    ordered = sorted(records.values(), key=lambda r: r["addr"])
    changed = True
    while changed:
        changed = False
        for index, record in enumerate(ordered):
            if record["class"] != "unknown":
                continue
            prev = next((r for r in reversed(ordered[:index]) if r["class"] != "unknown"), None)
            nxt = next((r for r in ordered[index + 1:] if r["class"] != "unknown"), None)
            if prev and nxt and prev["class"] == "library" and nxt["class"] == "library":
                record["class"] = "library"
                changed = True

    rows = sorted(records.values(), key=lambda r: r["addr"])
    summary = {
        "bodies": len(rows),
        "module": sum(1 for r in rows if r["class"] == "module"),
        "library": sum(1 for r in rows if r["class"] == "library"),
        "unknown": sum(1 for r in rows if r["class"] == "unknown"),
        "export": export,
    }
    return {"target": target, "summary": summary, "functions": rows}


MARKER = re.compile(r"^//\s*(FUNCTION|LIBRARY|STUB):\s*\w+\s+0x([0-9a-fA-F]+)", re.M)


def check_catalogue(inventory: dict, catalogue: Path) -> int:
    text = catalogue.read_text(encoding="utf-8")
    marked = {int(addr, 16) for _, addr in MARKER.findall(text)}
    missing = [
        r for r in inventory["functions"] if r["class"] == "module" and r["addr"] not in marked
    ]
    extra = [
        r for r in inventory["functions"] if r["class"] != "module" and r["addr"] in marked
    ]
    print(f"module bodies: {inventory['summary']['module']}, marked: {len(marked)}")
    if missing:
        print("MISSING markers:")
        for r in missing:
            print(f"  {r['addr']:#010x}  {r['size']:>4}  {r['name']}")
    if extra:
        print("markers on non-module bodies (review):")
        for r in extra:
            print(f"  {r['addr']:#010x}  {r['size']:>4}  {r['name']}  class={r['class']}")
    return 0 if not missing else 1


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--target", required=True)
    parser.add_argument("--check-catalogue", type=Path)
    args = parser.parse_args(argv)

    inventory = build(args.target)
    OUT.mkdir(parents=True, exist_ok=True)
    path = OUT / f"{args.target}.json"
    path.write_text(json.dumps(inventory, indent=2) + "\n", encoding="utf-8")

    s = inventory["summary"]
    print(f"{args.target}: {s['bodies']} bodies, {s['module']} module, "
          f"{s['library']} library, {s['unknown']} unknown; export {s['export']:#x}")
    print(f"wrote {path}")
    for row in inventory["functions"]:
        if row["class"] == "unknown":
            print(f"  unknown {row['addr']:#010x} {row['size']:>5} {row['name'] or '<unnamed>'}")

    if args.check_catalogue:
        return check_catalogue(inventory, args.check_catalogue)
    return 0


if __name__ == "__main__":
    sys.exit(main())
