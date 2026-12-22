"""Extract ``attributes.h`` line sites from reference and our DLLs.

The compiler emits ``push <line>; push offset "<path>\\attributes.h"`` for
``RESIZE``/``Assert`` inside the inline ``ATTRIBUTES`` methods. The line is the
original header line; the containing function address gives its position in
``.text``. This tool prints, per module, the observed line set and the
function/site order, so the shared header's order can be derived from ref
instead of guessed.

Usage::

    python tools/recon/attributes_sites.py
    python tools/recon/attributes_sites.py --module TOUCH,SHIP --json
    python tools/recon/attributes_sites.py --ours-root sd1_source/BUILD/game/MODULES
"""

from __future__ import annotations

import argparse
import json
import struct
import sys
from dataclasses import dataclass
from pathlib import Path

import pefile

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(Path(__file__).resolve().parent))

import sd1_paths  # noqa: E402

DEFAULT_REF = sd1_paths.MODULES_DIR
DEFAULT_DUMP = ROOT / "ref" / "rea" / "ida"
DEFAULT_OURS = sd1_paths.BUILD_ROOT / "game" / "MODULES"


@dataclass(frozen=True)
class Site:
    module: str
    function: int
    site: int
    line: int


def scan_push_sites(
    text: bytes, text_va: int, file_vas: set[int]
) -> list[tuple[int, int]]:
    """Return ``(site_address, line)`` for ``push line; push file`` pairs."""
    hits: list[tuple[int, int]] = []
    for i in range(len(text)):
        line = None
        j = None
        if i + 5 > len(text):
            continue
        if text[i] == 0x68:  # push imm32 line
            line = struct.unpack_from("<I", text, i + 1)[0]
            j = i + 5
        elif text[i] == 0x6A:  # push imm8 line
            line = text[i + 1]
            j = i + 2
        if line is None or line >= 0x20000 or j + 5 > len(text):
            continue
        if text[j] != 0x68:  # push imm32 file
            continue
        ptr = struct.unpack_from("<I", text, j + 1)[0]
        if ptr in file_vas:
            hits.append((text_va + i, line))
    return hits


def unique_lines(sites: list[Site]) -> list[int]:
    """Unique line numbers in the order the sites were supplied."""
    seen: set[int] = set()
    lines: list[int] = []
    for site in sites:
        if site.line not in seen:
            seen.add(site.line)
            lines.append(site.line)
    return lines


def _string_vas(path: Path, needle: bytes) -> set[int]:
    """Return VAs of every null-terminated string containing *needle*."""
    pe = pefile.PE(str(path), fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    data = path.read_bytes()
    values: set[int] = set()
    pos = 0
    while True:
        index = data.find(needle, pos)
        if index < 0:
            break
        start = data.rfind(b"\x00", 0, index) + 1
        raw = data[start:index + len(needle)]
        if 0 < len(raw) < 300:
            for section in pe.sections:
                lo = section.PointerToRawData
                hi = lo + section.SizeOfRawData
                if lo <= start < hi:
                    values.add(
                        base + section.VirtualAddress + (start - lo)
                    )
                    break
        pos = index + 1
    pe.close()
    return values


def _text(path: Path) -> tuple[bytes, int]:
    pe = pefile.PE(str(path), fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    section = next(
        (
            item
            for item in pe.sections
            if item.Name.rstrip(b"\x00") == b".text"
        ),
        None,
    )
    if section is None:
        pe.close()
        raise ValueError(f"no .text in {path}")
    data = section.get_data()
    va = base + section.VirtualAddress
    pe.close()
    return data, va


def _procedures(dump_root: Path, module: str) -> list[dict]:
    path = dump_root / module / "procedures.json"
    if not path.is_file():
        return []
    return json.loads(path.read_text(encoding="utf-8"))


def _start_size(item: dict) -> tuple[int, int]:
    start = int(str(item["addr"]), 16) if not isinstance(item["addr"], int) else item["addr"]
    size = int(str(item["size"]), 16) if not isinstance(item["size"], int) else item["size"]
    return start, size


def _containing(procedures: list[dict], address: int) -> int:
    for item in procedures:
        start, size = _start_size(item)
        if start <= address < start + size:
            return start
    return address


def scan_module(
    path: Path,
    module: str,
    dump_root: Path,
    needle: bytes,
) -> list[Site]:
    """Scan one DLL; the function start comes from the ref dump when present."""
    file_vas = _string_vas(path, needle)
    if not file_vas:
        return []
    text, text_va = _text(path)
    procedures = _procedures(dump_root, module)
    return [
        Site(module, _containing(procedures, site), site, line)
        for site, line in scan_push_sites(text, text_va, file_vas)
    ]


def scan_tree(
    root: Path,
    dump_root: Path,
    modules: set[str] | None,
    needle: bytes,
) -> dict[str, list[Site]]:
    result: dict[str, list[Site]] = {}
    if not root.is_dir():
        return result
    for path in sorted(root.glob("*.dll")):
        module = path.stem
        if modules and module.lower() not in modules:
            continue
        sites = scan_module(path, module, dump_root, needle)
        if sites:
            result[module] = sorted(sites, key=lambda item: (item.function, item.site))
    return result


def _parse_only(values: list[str]) -> set[str] | None:
    names = {
        part.strip().lower()
        for value in values
        for part in str(value).split(",")
        if part.strip()
    }
    return names or None


def _print_module(
    module: str,
    ref_sites: list[Site],
    our_sites: list[Site],
) -> None:
    ref_lines = sorted(set(unique_lines(ref_sites)))
    our_lines = sorted(set(unique_lines(our_sites)))
    print(f"{module:18} ref={ref_lines}")
    if our_sites:
        marker = "" if ref_lines == our_lines else "  <-- DIFF"
        print(f"{'':18} our={our_lines}{marker}")
    for site in ref_sites:
        print(
            f"  ref {site.function:08X} line={site.line:3d} site={site.site:08X}"
        )
    for site in our_sites:
        print(
            f"  our {site.function:08X} line={site.line:3d} site={site.site:08X}"
        )


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--module", action="append", default=[])
    parser.add_argument("--ref-root", type=Path, default=DEFAULT_REF)
    parser.add_argument("--dump-root", type=Path, default=DEFAULT_DUMP)
    parser.add_argument(
        "--ours-root",
        type=Path,
        default=DEFAULT_OURS if DEFAULT_OURS.is_dir() else None,
        help="our build modules directory (default: sd1_source/BUILD/game/MODULES if it exists)",
    )
    parser.add_argument("--file", default="attributes.h")
    parser.add_argument("--json", action="store_true")
    args = parser.parse_args(argv)

    only = _parse_only(args.module)
    needle = args.file.encode("ascii")
    ref = scan_tree(args.ref_root, args.dump_root, only, needle)
    ours = (
        scan_tree(args.ours_root, args.dump_root, only, needle)
        if args.ours_root
        else {}
    )

    if args.json:
        payload = []
        for module, sites in sorted(ref.items()):
            for site in sites:
                payload.append(
                    {
                        "module": module,
                        "source": "ref",
                        "function": f"0x{site.function:08X}",
                        "site": f"0x{site.site:08X}",
                        "line": site.line,
                    }
                )
        for module, sites in sorted(ours.items()):
            for site in sites:
                payload.append(
                    {
                        "module": module,
                        "source": "ours",
                        "function": f"0x{site.function:08X}",
                        "site": f"0x{site.site:08X}",
                        "line": site.line,
                    }
                )
        print(json.dumps(payload, indent=2))
        return 0

    names = sorted(set(ref) | set(ours), key=str.lower)
    for module in names:
        _print_module(module, ref.get(module, []), ours.get(module, []))
    if not names:
        print(f"no {args.file} line sites found")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
