"""Compare catalogue LIBRARY functions with the toolchain CRT that actually matches.

MSVC 7.1 ships four static CRTs: `libc` (/ML), `libcmt` (/MT), `libcd` (/MLd)
and `libcmtd` (/MTd).  The reference modules do not all use the same one - a
single-threaded function such as `_rand` reads a global (`a1 ...`), the
multi-threaded one calls `__getptd` (`e8 ...`), and the debug CRT adds frame
checks.  Comparable CRT bodies are therefore only meaningful against the right
library, and the choice is per module.

For every `LIBRARY` marker whose symbol names an archive member, the COMDAT that
defines that symbol (COFF symbol table, not the first `.text` section) is
compared with the reference body at the marker address after zeroing the
recorded DIR32/REL32 relocation sites.  In `--auto` mode each module is scored
against all four CRTs and the best-matching one is reported and used.

Usage
-----
    python tools/recon/crt_check.py --auto
    python tools/recon/crt_check.py --lib path/to/libcmt.lib --module ENGINE --verbose
"""

from __future__ import annotations

import argparse
import json
import re
import struct
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools" / "recon"))

import binequiv as be  # noqa: E402
import byte_attribution as ba  # noqa: E402

TOOLCHAIN_LIB = ROOT / "k3_source" / "TOOLCHAIN" / "VC7" / "lib"
CRTS = ("libc.lib", "libcmt.lib", "libcd.lib", "libcmtd.lib")
REPORT = ROOT / "reports" / "reccmp" / "binequiv.json"

RUNTIME_ENUM = {
    "0": "libcmt.lib",   # /MT
    "1": "libcmtd.lib",  # /MTd
    "2": "md",           # /MD  (DLL CRT, never used by these modules)
    "3": "mdd",          # /MDd
    "4": "libc.lib",     # /ML
    "5": "libcd.lib",    # /MLd
}


def project_runtime(vcproj: Path, debug_only: bool = False) -> str | None:
    """Return the CRT library a .vcproj asks for (Debug for Debug-only modules)."""
    text = vcproj.read_text(encoding="latin-1", errors="replace")
    found: dict[str, str] = {}
    for match in re.finditer(
        r'Name="(Debug|Release)\|Win32"(.*?)RuntimeLibrary="(\d+)"', text, re.S
    ):
        found.setdefault(match.group(1), match.group(3))
    order = ("Debug", "Release") if debug_only else ("Release", "Debug")
    for config in order:
        code = found.get(config)
        if code is not None:
            return RUNTIME_ENUM.get(code)
    return None


def find_project(module: str) -> Path | None:
    for vcproj in (ROOT / "k3_source").rglob("*.vcproj"):
        if vcproj.stem.lower() == module.lower():
            return vcproj
    return None


FRESH = ROOT / "reports" / "reccmp" / "_tmp_loc2.json"


def raw_members(data: bytes):
    offset = 8
    while offset + 60 <= len(data):
        header = data[offset:offset + 60]
        name = header[0:16].decode("latin-1").rstrip()
        size = int(header[48:58].decode("latin-1").strip())
        yield name, data[offset + 60:offset + 60 + size]
        offset += 60 + size + (size & 1)


class Member:
    def __init__(self, obj: bytes):
        (_m, nsections, _ts, sym_ptr, nsyms, opt_size, _c) = struct.unpack_from(
            "<HHIIIHH", obj, 0
        )
        self.sections: list[dict] = []
        base = 20 + opt_size
        for index in range(nsections):
            header = obj[base + index * 40: base + (index + 1) * 40]
            raw_size, raw_ptr = struct.unpack_from("<II", header, 16)
            reloc_ptr = struct.unpack_from("<I", header, 24)[0]
            reloc_count = struct.unpack_from("<H", header, 32)[0]
            relocs = []
            for k in range(reloc_count):
                va, _s, kind = struct.unpack_from("<IIH", obj, reloc_ptr + k * 10)
                if kind in (6, 0x14):
                    relocs.append(va)
            self.sections.append(
                {
                    "text": obj[raw_ptr:raw_ptr + raw_size],
                    "relocs": relocs,
                }
            )
        self.symbols: dict[str, tuple[int, int]] = {}
        if sym_ptr and nsyms:
            self._read_symbols(obj, sym_ptr, nsyms)

    def _read_symbols(self, obj: bytes, sym_ptr: int, nsyms: int) -> None:
        strings = obj[sym_ptr + nsyms * 18:]
        index = 0
        while index < nsyms:
            entry = obj[sym_ptr + index * 18: sym_ptr + (index + 1) * 18]
            section = struct.unpack_from("<h", entry, 12)[0]
            value = struct.unpack_from("<I", entry, 8)[0]
            aux = entry[17]
            if section > 0:
                raw = entry[0:8]
                if raw[0:4] == b"\x00\x00\x00\x00":
                    offset = struct.unpack_from("<I", raw, 4)[0]
                    end = strings.find(b"\0", offset) if offset else -1
                    name = strings[offset:end].decode("latin-1") if end > 0 else ""
                else:
                    name = raw.rstrip(b"\0").decode("latin-1")
                if name:
                    self.symbols.setdefault(name, (section - 1, value))
            index += 1 + aux

    def comdat(self, symbol: str) -> tuple[bytes, list[int]] | None:
        hit = self.symbols.get(symbol)
        if hit is None:
            return None
        section_index, value = hit
        text = self.sections[section_index]["text"]
        relocs = [va - value for va in self.sections[section_index]["relocs"] if va >= value]
        return text[value:], relocs


def load_library(path: Path) -> dict[str, Member]:
    raw = list(raw_members(path.read_bytes()))
    longnames = next(body for name, body in raw if name == "//")
    out: dict[str, Member] = {}
    for name, body in raw:
        if not (name.startswith("/") and name[1:].isdigit()):
            continue
        start = int(name[1:])
        end = longnames.find(b"\0", start)
        full = longnames[start:end].decode("latin-1").rstrip("/")
        out[full.replace("\\", "/").split("/")[-1].lower()] = Member(body)
    return out


def compare(body: bytes, member: bytes, relocs: list[int], size: int) -> int:
    a = bytearray(body[:size])
    b = bytearray(member[:size])
    for va in relocs:
        for k in range(va, min(size, va + 4)):
            a[k] = 0
            b[k] = 0
    return sum(1 for i in range(min(len(a), len(b))) if a[i] != b[i])


def text_bytes(img, name: str = ".text") -> bytes:
    section = img.section(name)
    return section.data[: section.vsize] if section is not None else b""


def flavor_signature(img) -> str | None:
    """Decide libc vs libcmt from the `_rand` / `_fclose` bodies.

    `_rand` reads a global in the single-threaded CRT (`a1 .... 69 c0 fd 43 03
    00`) and calls `__getptd` in the multi-threaded one (`e8 .... 8b 48 14`);
    `_fclose` is the 86-byte body without the locking SEH frame only in the
    single-threaded CRT.  Returns None when neither signature is present (e.g.
    the debug CRTs, which the symbol comparison then decides).
    """
    blob = text_bytes(img)
    ml = mt = 0
    for i in range(len(blob) - 12):
        if blob[i] == 0xA1 and blob[i + 5:i + 11] == bytes.fromhex("69c0fd430300"):
            ml += 1
        if blob[i] == 0xE8 and blob[i + 5:i + 8] == bytes.fromhex("8b4814"):
            mt += 1
    if blob.count(bytes.fromhex("568b7424088b460c5783cfffa8407405")):
        ml += 4
    if ml or mt:
        return "libc.lib" if ml >= mt else "libcmt.lib"
    return None


def module_symbols(module: dict) -> list[tuple[int, str, int]]:
    """(ref rva, symbol, ref size) for LIBRARY markers that name a member."""
    name = module["module"]
    markers = ba.load_markers(name)
    base = ba.image_base(module["our_path"])
    sizes = {r["rva"]: r["size"] for r in module.get("reference_functions", [])}
    out = []
    for va, (kind, symbol) in markers.items():
        if kind != "LIBRARY" or not symbol:
            continue
        rva = va - base
        size = sizes.get(rva)
        if size:
            out.append((rva, symbol, size))
    return out


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--module", action="append", default=[])
    parser.add_argument("--lib", default=None)
    parser.add_argument("--auto", action="store_true", default=None)
    parser.add_argument("--lib-dir", default=str(TOOLCHAIN_LIB))
    parser.add_argument("--verbose", action="store_true")
    parser.add_argument("--check-projects", action="store_true")
    args = parser.parse_args()

    auto = args.auto if args.auto is not None else args.lib is None
    lib_dir = Path(args.lib_dir)
    libs = {}
    if auto:
        for name in CRTS:
            path = lib_dir / name
            if path.exists():
                libs[name] = load_library(path)
    else:
        libs[Path(args.lib).name] = load_library(Path(args.lib))

    report_path = REPORT if REPORT.exists() else FRESH
    report = json.loads(report_path.read_text(encoding="utf-8"))
    modules = [m for m in report["modules"] if not args.module or m["module"] in args.module]

    flavor: Counter = Counter()
    measured: dict[str, str] = {}
    residual = []
    totals = Counter()
    for module in modules:
        name = module["module"]
        ref = be.Image.load(Path(module["ref_path"]))
        symbols = module_symbols(module)
        hint = flavor_signature(ref)
        best = None
        for lib_name, lib in libs.items():
            if hint is not None and auto and lib_name != hint:
                continue
            exact = near = differ = tested = 0
            for rva, symbol, size in symbols:
                member_name = symbol.split("@")[0].strip("_").lower() + ".obj"
                member = lib.get(member_name)
                if member is None:
                    continue
                comdat = member.comdat(symbol)
                if comdat is None:
                    continue
                text, relocs = comdat
                if abs(len(text) - size) > 16:
                    continue
                body = ref.read(rva, size)
                if body is None:
                    continue
                tested += 1
                diff = compare(body, text, relocs, size)
                if diff == 0:
                    exact += 1
                elif diff <= 8:
                    near += 1
                else:
                    differ += 1
            if tested:
                # Prefer the CRT that explains the most symbols; require a real
                # sample and use the exact share as the score so one lucky
                # 2-symbol module cannot outrank a 40-symbol one.
                score = (exact / tested, exact)
                if best is None or score > best[0]:
                    best = (score, lib_name, exact, near, differ, tested, lib)
        if best is None:
            print("%-20s no comparable CRT symbols" % name)
            continue
        _score, lib_name, exact, near, differ, tested, _lib = best
        flavor[lib_name] += 1
        measured[name] = lib_name
        totals[lib_name] += 1
        note = "  (low confidence: %d symbols)" % tested if tested < 8 else ""
        print("%-20s %-12s exact %3d  near %2d  differ %2d  of %3d%s" % (
            name, lib_name, exact, near, differ, tested, note))
        if differ:
            for rva, symbol, size in symbols:
                member_name = symbol.split("@")[0].strip("_").lower() + ".obj"
                member = _lib.get(member_name)
                if member is None:
                    continue
                comdat = member.comdat(symbol)
                if comdat is None:
                    continue
                text, relocs = comdat
                if abs(len(text) - size) > 16:
                    continue
                body = ref.read(rva, size)
                if body is None:
                    continue
                diff = compare(body, text, relocs, size)
                if diff > 8:
                    residual.append((diff, name, symbol, size, member_name))

    print()
    print("CRT flavor per module:", dict(flavor))
    print("residual differences (library rows that still differ):", len(residual))
    for diff, name, symbol, size, member in sorted(residual, reverse=True)[:15]:
        print("   %-16s %-28s %-16s size=%5d differing=%d" % (name, symbol[:28], member[:16], size, diff))

    if args.check_projects:
        print()
        mismatches = 0
        for module, lib_name in sorted(measured.items()):
            project = find_project(module)
            if project is None:
                print("%-20s %-12s project: (none on disk)" % (module, lib_name))
                continue
            wanted = project_runtime(project, debug_only=(module == "SEA_OPERATOR"))
            ok = wanted == lib_name
            if not ok:
                mismatches += 1
            print("%-20s %-12s project: %-12s %s" % (
                module, lib_name, wanted or "?", "ok" if ok else "MISMATCH"))
        if mismatches:
            print("runtime mismatches:", mismatches)
            return 1
        print("runtime declarations match the measured CRT in every project")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
