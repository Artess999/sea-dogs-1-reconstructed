"""Collect DMC ref metadata: headers, Rich, PDB paths, __FILE__ strings, imports.

Writes a JSON report and a build-script PDB map compatible with
k3_source/tools/build_all.ps1 (-PdbPathMap) and tools/recon/compare.py.
"""

from __future__ import annotations

import argparse
import datetime as dt
import hashlib
import json
import re
import struct
from pathlib import Path

import pefile

DEBUG_DIR = 6
CODEVIEW = 2


def u16(data: bytes, off: int) -> int:
    return struct.unpack_from("<H", data, off)[0]


def u32(data: bytes, off: int) -> int:
    return struct.unpack_from("<I", data, off)[0]


def parse_rich(data: bytes) -> list[list[int]] | None:
    marker = data.find(b"Rich")
    if marker < 0:
        return None
    key = u32(data, marker + 4)
    dans = struct.pack("<I", 0x536E6144 ^ key)
    start = data.rfind(dans, 0, marker)
    if start < 0:
        return None
    values: list[list[int]] = []
    for off in range(start + 16, marker - 7, 8):
        comp, count = struct.unpack_from("<II", data, off)
        values.append([comp ^ key, count])
    return values


def sections(data: bytes) -> list[dict]:
    e = u32(data, 0x3C)
    coff = e + 4
    nsec = u16(data, coff + 2)
    opt_size = u16(data, coff + 16)
    opt = coff + 20
    table = opt + opt_size
    out = []
    for i in range(nsec):
        off = table + i * 40
        name = data[off : off + 8].rstrip(b"\0").decode("latin1", "replace")
        vsize, va, raw_size, raw_off = struct.unpack_from("<IIII", data, off + 8)
        chars = u32(data, off + 36)
        out.append(
            {
                "name": name,
                "va": va,
                "vsize": vsize,
                "raw_size": raw_size,
                "raw_off": raw_off,
                "characteristics": chars,
            }
        )
    return out


def rva_to_off(secs: list[dict], rva: int) -> int | None:
    for s in secs:
        span = max(s["vsize"], s["raw_size"])
        if s["va"] <= rva < s["va"] + span:
            delta = rva - s["va"]
            if delta < s["raw_size"]:
                return s["raw_off"] + delta
    return None


def pdb_paths(data: bytes, secs: list[dict]) -> list[str]:
    e = u32(data, 0x3C)
    coff = e + 4
    opt = coff + 20
    magic = u16(data, opt)
    dirs = opt + (96 if magic == 0x10B else 112)
    count = u32(data, opt + (92 if magic == 0x10B else 108))
    if count <= DEBUG_DIR:
        return []
    rva, size = struct.unpack_from("<II", data, dirs + DEBUG_DIR * 8)
    if not rva or not size:
        return []
    base = rva_to_off(secs, rva)
    if base is None:
        return []
    out: list[str] = []
    for i in range(size // 28):
        off = base + i * 28
        if off + 28 > len(data):
            break
        _chars, _ts, _maj, _min, typ, _size, _addr, ptr = struct.unpack_from(
            "<IIHHIIII", data, off
        )
        if typ != CODEVIEW or not ptr or ptr >= len(data):
            continue
        if data[ptr : ptr + 4] == b"RSDS" and ptr + 24 <= len(data):
            end = data.find(b"\0", ptr + 24, min(len(data), ptr + 24 + 260))
            if end > 0:
                out.append(data[ptr + 24 : end].decode("latin1", "replace"))
        elif data[ptr : ptr + 4] == b"NB10" and ptr + 16 <= len(data):
            end = data.find(b"\0", ptr + 16, min(len(data), ptr + 16 + 260))
            if end > 0:
                out.append(data[ptr + 16 : end].decode("latin1", "replace"))
    return out


def source_strings(data: bytes) -> list[str]:
    found: set[str] = set()
    for m in re.finditer(rb"[\x20-\x7e]{4,200}", data):
        text = m.group().decode("ascii")
        if re.search(r"\.(cpp|h|inl|c|pdb)\b", text, re.I):
            text = text.strip()
            if len(text) >= 4:
                found.add(text)
    return sorted(found)


def import_list(path: Path) -> list[dict]:
    try:
        pe = pefile.PE(str(path), fast_load=True)
        pe.parse_data_directories(
            directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IMPORT"]]
        )
        out = []
        for entry in getattr(pe, "DIRECTORY_ENTRY_IMPORT", []):
            out.append(
                {
                    "dll": entry.dll.decode("latin1", "replace"),
                    "functions": [
                        item.name.decode("latin1", "replace")
                        if item.name
                        else f"#{item.ordinal}"
                        for item in entry.imports
                    ],
                }
            )
        return out
    except Exception as exc:  # malformed/atypical 2019 headers
        return [{"error": repr(exc)}]


def project_names(sln: Path) -> dict[str, str]:
    if not sln.exists():
        return {}
    text = sln.read_text(encoding="latin1", errors="replace")
    out = {}
    for match in re.finditer(r'Project\("[^"]+"\)\s*=\s*"([^"]+)",\s*"([^"]+\.vcproj)"', text):
        out[match.group(1).lower()] = match.group(1)
    return out


def describe(path: Path) -> dict:
    data = path.read_bytes()
    e = u32(data, 0x3C)
    coff = e + 4
    opt = coff + 20
    magic = u16(data, opt)
    ts = u32(data, coff + 4)
    secs = sections(data)
    sources = source_strings(data)
    pdb = pdb_paths(data, secs)
    if not pdb:
        pdb = [s for s in sources if s.lower().endswith(".pdb") and "\\" in s]
    info = {
        "binary": path.name,
        "size": len(data),
        "sha256": hashlib.sha256(data).hexdigest(),
        "timestamp": ts,
        "timestamp_utc": dt.datetime.fromtimestamp(ts, dt.timezone.utc).strftime(
            "%Y-%m-%d %H:%M:%S"
        ),
        "linker": f"{data[opt + 2]}.{data[opt + 3]:02d}",
        "os_version": f"{u16(data, opt + 40)}.{u16(data, opt + 42)}",
        "image_version": f"{u16(data, opt + 44)}.{u16(data, opt + 46)}",
        "subsystem_version": f"{u16(data, opt + 48)}.{u16(data, opt + 50)}",
        "subsystem": u16(data, opt + 68),
        "file_alignment": u32(data, opt + 36),
        "section_alignment": u32(data, opt + 32),
        "sections": secs,
        "rich": parse_rich(data),
        "pdb": pdb,
        "sources": sources,
        "imports": import_list(path),
    }
    info["is_2019"] = info["timestamp_utc"].startswith("2019")
    return info


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--ref", type=Path, default=Path("ref"))
    parser.add_argument("--sln", type=Path, default=Path("k3_source/DRIVE_V2.sln"))
    parser.add_argument("--out", type=Path, default=Path("reports/refmeta.json"))
    parser.add_argument("--pdb-map", type=Path, default=None)
    args = parser.parse_args()

    targets = sorted((args.ref / "Modules").glob("*.dll"))
    engine = args.ref / "ENGINE.exe"
    if engine.exists():
        targets.append(engine)

    projects = project_names(args.sln)
    report = {"generated_from": str(args.ref), "modules": {}}
    pdb_map = {"generated_from": str(args.ref), "modules": {}}

    for path in targets:
        key = "ENGINE" if path.name.lower() == "engine.exe" else path.stem
        info = describe(path)
        report["modules"][key] = info
        project = projects.get(key.lower(), key)
        pdb_map["modules"][project] = {
            "binary": path.name,
            "size": info["size"],
            "pdb": info["pdb"],
            "sources": info["sources"],
            "source_prefix": next(
                (
                    s.rsplit("\\", 1)[0]
                    for s in info["sources"]
                    if re.match(r"^[A-Za-z]:\\", s)
                ),
                None,
            ),
        }

    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text(json.dumps(report, indent=1), encoding="utf-8")
    if args.pdb_map:
        args.pdb_map.parent.mkdir(parents=True, exist_ok=True)
        args.pdb_map.write_text(json.dumps(pdb_map, indent=1), encoding="utf-8")
    print(f"wrote {args.out} ({len(report['modules'])} targets)")
    if args.pdb_map:
        print(f"wrote {args.pdb_map}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
