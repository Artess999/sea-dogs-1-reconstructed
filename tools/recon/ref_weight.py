#!/usr/bin/env python3
"""Rank the 105 targets by how much module code they contain.

The work queue in ``plan.md`` is ordered by increasing complexity, and
complexity has to come from the reference, not from a guess.  A module's own
translation units are linked first and the VC6 CRT members after them, so the
module's own code is a **prefix of ``.text``**: everything before the first CRT
function body.  The tool learns CRT bodies from the ``LIBRARY`` markers of the
catalogues that exist (``reccmp/annotations/*.cpp``) and takes the lowest
offset in ``.text`` where one of those bodies starts.

Measured against the seven catalogued modules the estimate is exact for five,
+14 bytes for ``TOUCH`` and +32 bytes for ``WS_BUTTON`` (the first CRT body is
shorter than the 32-byte probe).  It is a code-volume proxy: the number of
module functions per byte is roughly constant (``TOUCH`` 734 B / 9 functions,
``WS_BACKGROUND`` 4704 B / 19), so the order is the order of function count.
``.data`` is reported next to it because a few modules carry large static
tables or embedded assets (``MAP`` 375 KB, ``WaterTrail`` 309 KB) that add
`datacmp`/`GLOBAL` work without adding code.

``units`` is the module translation-unit count from the Rich header: the
``0x0b/8447`` object count for the SP3 targets, and the ``0x0b/8168`` count
minus the three C++ CRT objects for the RTM triple (``ENGINE``, ``NAVIGATOR``,
``RANSACK``), marked with ``*``.

Usage (from the repository root, system Python - pefile is not in the reccmp
venv)::

    python tools/recon/ref_weight.py             # ordered table
    python tools/recon/ref_weight.py --md        # the plan.md queue table
    python tools/recon/ref_weight.py --json reports/recon/ref-weight.json
    python tools/recon/ref_weight.py --check     # validate against catalogues

The measurement is static and offline: it reads ``ref/`` and the catalogues,
never builds anything.

``--open`` drops the targets whose first pass is done (``Implemented ==
function_count``): that is the queue rule in ``plan.md`` - a module leaves the
list once it is implemented, and its unresolved residue stays tracked by
``reports/reccmp/index.html`` and ``notes/``.
"""

from __future__ import annotations

import argparse
import glob
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(Path(__file__).resolve().parent))

import regress  # noqa: E402  (same-directory helper: row accounting)
from toolchain_fingerprint import read_rich  # noqa: E402  (same-directory helper)

import pefile  # noqa: E402  (system Python only)

MARK = re.compile(r"^// (FUNCTION|LIBRARY|STUB): (\S+) 0x([0-9a-fA-F]+)")
PROBE = 32
RTM_TARGETS = {"ENGINE", "NAVIGATOR", "RANSACK"}
CRT_CPP_OBJECTS = 3  # 0b/8168 objects in every module's Rich table


def targets() -> dict:
    return json.loads((ROOT / "tools" / "recon" / "targets.json").read_text(encoding="utf-8"))


def reference_path(name: str, config: dict) -> Path:
    sub = "MODULES" if config["kind"] == "dll" else ""
    return ROOT / "ref" / sub / config["filename"]


def text_of(path: Path) -> tuple[int, bytes, dict[str, int]]:
    pe = pefile.PE(str(path), fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    sections = {s.Name.rstrip(b"\x00").decode(): max(s.Misc_VirtualSize, s.SizeOfRawData)
                for s in pe.sections}
    sec = next(s for s in pe.sections if s.Name.rstrip(b"\x00") == b".text")
    return base + sec.VirtualAddress, sec.get_data(), sections


def trim(blob: bytes) -> bytes:
    end = len(blob)
    while end and blob[end - 1] in (0xCC, 0x90, 0x00):
        end -= 1
    return blob[:end]


def markers(path: Path) -> list[tuple[str, int]]:
    out = []
    for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
        m = MARK.match(line)
        if m:
            out.append((m.group(1), int(m.group(3), 16)))
    return out


def crt_bodies() -> tuple[set[bytes], dict[str, int]]:
    """Learn CRT function bodies and the known module-code extents."""
    known = targets()
    sigs: set[bytes] = set()
    for path in glob.glob(str(ROOT / "reccmp" / "annotations" / "*.cpp")):
        name = Path(path).stem
        if name not in known or known[name]["kind"] != "dll":
            continue
        va0, blob, _ = text_of(reference_path(name, known[name]))
        ms = sorted(markers(Path(path)), key=lambda m: m[1])
        starts = [m[1] for m in ms]
        for kind, va in ms:
            if kind == "FUNCTION":
                continue
            following = [s for s in starts if s > va]
            end = min(following) if following else va0 + len(blob)
            body = trim(blob[va - va0:end - va0])
            if len(body) >= PROBE:
                sigs.add(body[:PROBE])
    extents = {}
    for name in known:
        path = ROOT / "reccmp" / "annotations" / f"{name}.cpp"
        if not path.exists() or known[name]["kind"] != "dll":
            continue
        va0, _, _ = text_of(reference_path(name, known[name]))
        libs = [va for kind, va in markers(path) if kind in ("LIBRARY", "STUB")]
        if libs:
            extents[name] = min(libs) - va0
    return sigs, extents


def units(path: Path) -> tuple[int, bool]:
    counts: dict[int, int] = {}
    for comp, count in read_rich(path.read_bytes()):
        if (comp >> 16) == 0x0B:
            counts[comp & 0xFFFF] = counts.get(comp & 0xFFFF, 0) + count
    if counts.get(8447):
        return counts[8447], False
    return max(counts.get(8168, 0) - CRT_CPP_OBJECTS, 0), True


def state(name: str) -> str:
    """``open`` before the first pass, ``partial`` inside it, ``implemented`` after."""
    path = ROOT / "reports" / "reccmp" / f"{name}.json"
    if not path.exists():
        return "open"
    try:
        ledger = regress.parse_document(
            json.loads(path.read_text(encoding="utf-8")), path, name
        )
    except (ValueError, KeyError, regress.ConfigError):
        return "partial"
    functions = [r for r in ledger["rows"].values() if regress.is_function(r)]
    implemented = sum(1 for r in functions if r["recomp"])
    return "implemented" if implemented >= ledger["function_count"] else "partial"


def measure() -> list[dict]:
    sigs, extents = crt_bodies()
    rows = []
    for name, config in targets().items():
        path = reference_path(name, config)
        _, blob, sections = text_of(path)
        boundary = len(blob)
        for off in range(0, max(0, len(blob) - PROBE)):
            if blob[off:off + PROBE] in sigs:
                boundary = off
                break
        count, rtm = units(path)
        rows.append({
            "target": name,
            "code": boundary,
            "text": len(blob),
            "data": sections.get(".data", 0),
            "rdata": sections.get(".rdata", 0),
            "units": count,
            "rtm": rtm,
            "state": state(name),
            "catalogue": extents.get(name),
            "error": (boundary - extents[name]) if name in extents else None,
        })
    rows.sort(key=lambda r: (r["code"], r["data"]))
    return rows


def print_table(rows: list[dict]) -> None:
    print("| # | target | own code B | .text B | .data B | units | state |")
    print("|---:|---|---:|---:|---:|---:|---|")
    for index, row in enumerate(rows, 1):
        mark = "*" if row["rtm"] else ""
        print("| %d | `%s` | %d | %d | %d | %d%s | %s |" % (
            index, row["target"], row["code"], row["text"], row["data"],
            row["units"], mark, row["state"],
        ))


def print_check(rows: list[dict]) -> None:
    print("| target | catalogue extent | estimate | error |")
    print("|---|---:|---:|---:|")
    for row in rows:
        if row["catalogue"] is None:
            continue
        print("| `%s` | %d | %d | %+d |" % (
            row["target"], row["catalogue"], row["code"], row["error"]
        ))


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--md", action="store_true",
                        help="emit the plan.md queue table (default is a long table)")
    parser.add_argument("--open", action="store_true",
                        help="leave out targets that already had their first pass")
    parser.add_argument("--check", action="store_true",
                        help="compare the estimate with the catalogued module extents")
    parser.add_argument("--json", type=Path, help="also write the ranking as JSON")
    args = parser.parse_args(argv)

    rows = measure()
    if args.open:
        rows = [r for r in rows if r["state"] != "implemented"]
    if args.check:
        print_check(rows)
    elif args.md:
        print_table(rows)
    else:
        print("%3s %-18s %8s %8s %9s %5s  %s" % ("#", "target", "code", ".text", ".data", "units", "state"))
        for index, row in enumerate(rows, 1):
            print("%3d %-18s %8d %8d %9d %5d%s %s" % (
                index, row["target"], row["code"], row["text"], row["data"],
                row["units"], "*" if row["rtm"] else " ", row["state"],
            ))
        print()
        print("%d targets, %d bytes of module code in total"
              % (len(rows), sum(r["code"] for r in rows)))

    if args.json:
        args.json.parent.mkdir(parents=True, exist_ok=True)
        args.json.write_text(json.dumps(rows, indent=1) + "\n", encoding="utf-8")
        print("wrote %s" % args.json)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
