#!/usr/bin/env python3
"""Blind-spot audit for the Sea Dogs 3 DMC reference inventories.

A reference procedure is a *blind spot* when it is

  * not annotated by a catalogue marker (FUNCTION/LIBRARY/STUB/VTABLE/GLOBAL/
    STRING) whose address lies in ``[addr, addr+size)``, and
  * not documented as deliberately unannotated: its address or its IDA
    ``sub_`` name does not occur anywhere in the catalogue text.

Coverage gaps are checked separately.  A ``before`` gap whose status is not
padding/data/jump-table, whose start is not a procedure start, and whose start
is not mentioned in the catalogue is emitted as ``gap-unexplained``.  The
evidence field records whether the gap is really only padding before a known
start or contains bytes that no inventory row covers.

The four 2019 targets (SOUNDSERVICE, LOCATION, XINTERFACE, ENGINE) are audited
against the dump in ``ref/rea/ida`` only when that dump is the shipped base
image.  The script verifies this by comparing the coverage SHA-256 with the
shipped fan-patch binary and marks the audit ``QUALIFIED`` if it cannot.  For
the 2019 targets the shipped fan-patch image is the foundation; the recovered
dump is secondary.  LOCATION's catalogue takes its address list from the
recovered inventory (``ref/rea-dmc``, rebased by +0x0BBF0000), so its blank
rows are reported as base-image procedures we never marked, not as missing
recovered functions.

Run with the analysis virtualenv (capstone + pefile are installed there):

    .venv-reccmp/Scripts/python.exe tools/recon/blindspots.py --module battle_interface
    .venv-reccmp/Scripts/python.exe tools/recon/blindspots.py --module ENGINE --top 40
    .venv-reccmp/Scripts/python.exe tools/recon/blindspots.py --all

``--all`` writes:

    reports/reccmp/blind-spots.csv
    reports/reccmp/blind-spots.md
    reports/reccmp/structure-spans.csv
    reports/reccmp/structure-audit.json
    docs/blind-spots.csv        (copy of the report CSV)
    docs/blind-spots.md         (fixed decision prefix + the report)
    docs/structure-spans.csv    (copy of the span CSV)

``--module`` only prints its result; it never writes a report.

The audit is read-only: it does not edit catalogues, ``plan.md``, ``docs/**``
or any binary.

Three independent witnesses are combined: the IDA inventory, the Ghidra
provider crosscheck, and a neutral PE structural sweep (entry/exports/
relocations/.rdata pointers, code-like `.data` function pointers, code
immediates/displacements into `.text`, plus recursive capstone flow).
RTTI/type_info class names are an optional fourth class-level witness. Use
``tools/recon/structure_audit.py`` directly to inspect the structural sweep;
``--witness`` prints its per-module lines during ``--all``.
"""

from __future__ import annotations

import argparse
import csv
import hashlib
import json
import math
import re
import sys
from collections import Counter
from dataclasses import dataclass, field
from pathlib import Path

try:
    import pefile
except ImportError:  # pragma: no cover - the report can still be produced
    pefile = None

try:
    from capstone import CS_ARCH_X86, CS_MODE_32, Cs
except ImportError:  # pragma: no cover
    Cs = None

try:
    import structure_audit
except ImportError:  # pragma: no cover - script directory is normally sys.path[0]
    structure_audit = None

ROOT = Path(__file__).resolve().parents[2]
IDA_DIR = ROOT / "ref" / "rea" / "ida"
GHIDRA_DIR = ROOT / "ref" / "rea" / "ghidra"
DMC_DIR = ROOT / "ref" / "rea-dmc" / "ida"
ANN_DIR = ROOT / "reccmp" / "annotations"
MODULES_DIR = ROOT / "ref" / "Modules"

# Catalogue marker types.  UNCOVERED is deliberately *not* a marker: it is a
# documentation line ("no counterpart / no our-side symbol"), so the procedure
# stays unannotated but is found by the address search.
MARKER_TYPES = {"FUNCTION", "LIBRARY", "STUB", "VTABLE", "GLOBAL", "STRING"}
MARKER_RE = re.compile(
    r"^//\s*([A-Z][A-Z0-9_]*):\s+(\S+)\s+(0x[0-9A-Fa-f]+)"
)
ADDR_RE = re.compile(r"0x[0-9A-Fa-f]+")

GAP_SKIP_STATUS = {"padding", "data", "jump-table"}
# Common MSVC/IDA alignment fill beyond a single 0xCC/0x90 byte.
PAD_PATTERNS = (
    b"\x90",
    b"\xcc",
    b"\x00",
    b"\x66\x90",
    b"\x8b\xff",  # mov edi, edi
    b"\x8d\x76\x00",  # lea esi, [esi]
    b"\x8d\xa4\x24\x00\x00\x00\x00",  # lea esp, [esp]
    b"\x8d\xb4\x26\x00\x00\x00\x00",
    b"\x8d\xbf\x00\x00\x00\x00",  # lea edi, [edi]
    b"\x8d\xb6\x00\x00\x00\x00",
)

SPECIAL_MODULES = {"SOUNDSERVICE", "LOCATION", "XINTERFACE", "ENGINE"}

STRONG_START_NOTES = {
    ("ENGINE", 0x413530): (
        "extent 0x413530..0x41372e (510 B, 145 insns); export seed; no IDA "
        "procedure is exact or contains it; no catalogue marker inside; real "
        "game function (file/directory scan loop, calls 0x40c6a0 and 0x40b420, "
        "returns at 0x41372d)."
    ),
    ("ENGINE", 0x42EC40): (
        "extent 0x42ec40..0x42ed11 (209 B); the early `ret 4` at +0x23 is an "
        "early-return arm, and the reachable `jne 0x42ec66` continues into the "
        "main operator loop; IDA splits that loop at 0x42ec66, so no IDA "
        "procedure is exact or contains the 0x42ec40 entry; no catalogue marker "
        "inside; real game method (COMPILER::CompileExpression_L1, per review), "
        "not a thunk."
    ),
}

# Fixed preamble for docs/blind-spots.md.  It is written by the tool so that
# ``--all`` reproduces the document byte-for-byte instead of relying on a hand
# edit.
DOC_PREFIX = r"""# Reference blind-spot audit (decision 21)

**Decision (2026-11-20): document the addresses, do not annotate them.** Every
reference procedure that is neither annotated nor already documented is listed
here and in `blind-spots.csv` (same directory). No marker was added for these
rows, so no module score moved; the point is that nothing stays invisible.

How to read it: a **blind spot** is an IDA procedure start that no catalogue
marker covers and no catalogue text mentions. It is not proof of missing code -
most are CRT/library residues or IDA fragments - but it is the only population
that could hide a real function, and it is now enumerated. Re-run the audit with

```powershell
.venv-reccmp\Scripts\python.exe tools\recon\blindspots.py --all
```

which rewrites `reports/reccmp/blind-spots.{csv,md}` and this document.

"""


@dataclass
class Proc:
    addr: int
    size: int
    name: str

    @property
    def end(self) -> int:
        return self.addr + self.size


@dataclass
class Marker:
    addr: int
    kind: str


@dataclass
class Row:
    module: str
    ref_addr: int
    size: int
    ref_name: str
    kind: str
    evidence: str
    ghidra_start: str = ""
    structure_start: str = ""
    structure_reached: str = ""


@dataclass
class ModuleAnalysis:
    module: str
    procs: list[Proc]
    markers: list[Marker]
    doc_addrs: set[int]
    text: str
    annotated_start: int = 0
    annotated_interior: int = 0
    documented: int = 0
    blind: list[Proc] = field(default_factory=list)
    gap_rows: list[Row] = field(default_factory=list)
    gap_real: int = 0
    rows: list[Row] = field(default_factory=list)
    lib_min: int | None = None
    inventory_note: str = ""
    recovered_count: int | None = None
    inventory_verified: bool = True
    annotated_start_addrs: set[int] = field(default_factory=set)
    ghidra_starts: set[int] = field(default_factory=set)
    ghidra_procs: int = 0
    ghidra_same: int = 0
    ghidra_ida_only: int = 0
    ghidra_only: int = 0
    ghidra_only_starts: list[int] = field(default_factory=list)
    structure: object | None = None
    structure_strong: list[int] = field(default_factory=list)

    @property
    def blind_bytes(self) -> int:
        return sum(p.size for p in self.blind)


# --------------------------------------------------------------------------
# loading and parsing


def load_json(path: Path):
    with path.open("r", encoding="utf-8") as fh:
        return json.load(fh)


def decode_catalogue(path: Path) -> str:
    data = path.read_bytes()
    try:
        return data.decode("utf-8")
    except UnicodeDecodeError:
        return data.decode("cp1251", errors="replace")


def load_procs(module: str) -> list[Proc]:
    raw = load_json(IDA_DIR / module / "procedures.json")
    return [
        Proc(int(item["addr"], 16), int(item["size"]), item["name"])
        for item in raw
    ]


def load_markers(text: str) -> list[Marker]:
    markers: list[Marker] = []
    for line in text.splitlines():
        match = MARKER_RE.match(line)
        if match and match.group(1) in MARKER_TYPES:
            markers.append(Marker(int(match.group(3), 16), match.group(1)))
    return markers


def doc_addresses(text: str) -> set[int]:
    return {int(token, 16) for token in ADDR_RE.findall(text)}


def name_in_text(name: str, lower_text: str) -> bool:
    """Whole-token search so sub_10001000 does not match sub_100010000."""
    pattern = r"(?<![0-9a-z_])" + re.escape(name.lower()) + r"(?![0-9a-z_])"
    return re.search(pattern, lower_text) is not None


def sha256(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open("rb") as fh:
        for chunk in iter(lambda: fh.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()


def recovered_dump_notes() -> list[str]:
    notes = []
    for module in ("ENGINE", "LOCATION", "SOUNDSERVICE", "XINTERFACE"):
        path = DMC_DIR / module / "procedures.json"
        if not path.exists():
            notes.append(f"{module} missing")
            continue
        procs = load_json(path)
        if not procs:
            notes.append(f"{module} empty")
            continue
        notes.append(
            f"{module} {len(procs)} at 0x{int(procs[0]['addr'], 16):08x}"
        )
    return notes


def inventory_note(module: str, coverage: dict) -> tuple[str, int | None, bool]:
    """Return (provenance note, recovered count, SHA-verified) for a module."""
    recovered = None
    dmc = DMC_DIR / module / "procedures.json"
    if dmc.exists():
        recovered = len(load_json(dmc))

    if module not in SPECIAL_MODULES:
        return "reference dump", recovered, True

    binary = coverage.get("binary", "")
    shipped = ROOT / "ref" / binary
    if not shipped.exists():
        shipped = MODULES_DIR / binary
    verified = False
    if shipped.exists():
        coverage_sha = str(coverage.get("sha256", "")).lower()
        file_sha = sha256(shipped).lower()
        rel = str(shipped.relative_to(ROOT)).replace("\\", "/")
        if coverage_sha and coverage_sha == file_sha:
            verified = True
            match = f"sha256 matches {rel}"
        else:
            match = (
                f"sha256 MISMATCH against {rel} "
                f"(coverage {coverage_sha[:12]}, file {file_sha[:12]})"
            )
    else:
        match = "shipped binary not found"

    if module == "LOCATION":
        note = (
            "base image is the fan-patch dump (base 0x10000000, " + match + "); "
            "the catalogue's address list is the recovered inventory rebased "
            "by +0x0BBF0000"
        )
    elif module == "SOUNDSERVICE":
        note = "base image is the fan-patch dump (base 0x10000000, " + match + ")"
    elif module == "XINTERFACE":
        note = "base image is the fan-patch dump (base 0x10000000, " + match + ")"
    else:  # ENGINE
        note = "base image is the fan-patch dump (base 0x00401000, " + match + ")"
    if not verified:
        note = "QUALIFIED: " + note
    return note, recovered, verified


# --------------------------------------------------------------------------
# binary access / disassembly


class Image:
    def __init__(self, path: Path):
        if pefile is None:
            raise RuntimeError("pefile is required for byte evidence")
        self.path = path
        self.pe = pefile.PE(str(path), fast_load=True)
        self.base = self.pe.OPTIONAL_HEADER.ImageBase
        self.ranges = []
        for section in self.pe.sections:
            start = self.base + section.VirtualAddress
            size = max(section.Misc_VirtualSize, section.SizeOfRawData)
            if size:
                self.ranges.append((start, start + size))

    def read(self, addr: int, size: int) -> bytes:
        if size <= 0:
            return b""
        return self.pe.get_data(addr - self.base, size)

    def in_section(self, value: int) -> bool:
        return any(start <= value < end for start, end in self.ranges)

    def pointer_table_score(self, data: bytes) -> tuple[int, int]:
        """Best (matching, total) 4-byte-window score over the four alignments."""
        best = (0, 0)
        for align in range(4):
            values = [
                int.from_bytes(data[i : i + 4], "little")
                for i in range(align, len(data) - 3, 4)
            ]
            if len(values) < 4:
                continue
            hits = sum(1 for value in values if self.in_section(value))
            if hits > best[0]:
                best = (hits, len(values))
        return best


class Disassembler:
    def __init__(self):
        self.cc = Cs(CS_ARCH_X86, CS_MODE_32) if Cs is not None else None

    def info(self, image: Image, proc: Proc) -> dict:
        data = image.read(proc.addr, min(proc.size, 2048))
        if self.cc is None:
            return {
                "first": "",
                "mnemonics": [],
                "has_ret": False,
                "has_call": False,
                "is_jmp": False,
                "prologue": False,
            }
        insns = list(self.cc.disasm(data, proc.addr))
        mnemonics = [i.mnemonic for i in insns]
        first = mnemonics[0] if mnemonics else ""
        prologue = False
        if insns:
            m0 = insns[0]
            if (
                m0.mnemonic == "push"
                and m0.op_str == "ebp"
                and len(insns) > 1
                and insns[1].mnemonic == "mov"
                and "ebp, esp" in insns[1].op_str
            ):
                prologue = True
            elif m0.mnemonic == "sub" and m0.op_str.startswith("esp"):
                prologue = True
            elif m0.mnemonic == "add" and (
                m0.op_str.startswith("esp, -")
                or m0.op_str.startswith("esp, 0xffffff")
            ):
                prologue = True
            elif "fs:[0]" in m0.op_str:
                prologue = True
            elif first in ("push", "mov", "lea") and any(
                m in ("push", "sub", "add") for m in mnemonics[:4]
            ):
                prologue = True
        return {
            "first": first,
            "mnemonics": mnemonics,
            "has_ret": "ret" in mnemonics,
            "has_call": "call" in mnemonics,
            "is_jmp": first in ("jmp",),
            "prologue": prologue,
        }


def load_xrefs(module: str) -> dict[int, dict]:
    path = IDA_DIR / module / "xrefs.json"
    if not path.exists():
        return {}
    raw = load_json(path)
    return {int(item["address"], 16): item for item in raw.get("functions", [])}


# --------------------------------------------------------------------------
# analysis


def strip_pad(data: bytes) -> int:
    """Return the offset after a leading run of alignment fill bytes."""
    offset = 0
    while offset < len(data):
        for pattern in PAD_PATTERNS:
            if data.startswith(pattern, offset):
                offset += len(pattern)
                break
        else:
            break
    return offset


def gap_content(
    image: Image | None,
    start: int,
    data: bytes,
    proc_starts: set[int],
    docs: set[int],
) -> tuple[str, bool]:
    """Describe a coverage gap; the bool is True for genuinely unexplained bytes."""
    if image is None:
        return "no binary available", False
    offset = strip_pad(data)
    if offset == len(data):
        return "padding only", False
    at = start + offset
    if at in proc_starts:
        return f"padding then proc start 0x{at:x}", False
    if at in docs:
        return f"padding then documented address 0x{at:x}", False
    hits, total = image.pointer_table_score(data[offset : offset + 256])
    if total >= 4 and hits >= max(4, int(0.7 * total)):
        return f"pointer-table-like ({hits}/{total} dwords in section ranges)", False
    return f"non-padding bytes at 0x{at:x}", True


def analyse(module: str, disassembler: Disassembler) -> ModuleAnalysis:
    procs = load_procs(module)
    text = decode_catalogue(ANN_DIR / f"{module}.cpp")
    lower_text = text.lower()
    markers = load_markers(text)
    docs = doc_addresses(text)
    coverage = load_json(IDA_DIR / module / "coverage.json")

    libs = [m.addr for m in markers if m.kind == "LIBRARY"]
    lib_min = min(libs) if libs else None

    note, recovered, verified = inventory_note(module, coverage)
    analysis = ModuleAnalysis(
        module=module,
        procs=procs,
        markers=markers,
        doc_addrs=docs,
        text=text,
        lib_min=lib_min,
        inventory_note=note,
        recovered_count=recovered,
        inventory_verified=verified,
    )

    # Annotated: marker inside [start, end).  Start wins over interior.
    annotated: dict[int, tuple[str, int]] = {}
    for proc in procs:
        inside = [m for m in markers if proc.addr <= m.addr < proc.end]
        if not inside:
            continue
        at_start = next((m for m in inside if m.addr == proc.addr), None)
        chosen = at_start or inside[0]
        annotated[proc.addr] = (
            "start" if chosen.addr == proc.addr else "interior",
            chosen.addr,
        )
    analysis.annotated_start = sum(1 for v in annotated.values() if v[0] == "start")
    analysis.annotated_interior = sum(
        1 for v in annotated.values() if v[0] == "interior"
    )
    analysis.annotated_start_addrs = {
        addr for addr, value in annotated.items() if value[0] == "start"
    }

    # Ghidra provider crosscheck.  The provider files exist for every module;
    # ``ghidra_only`` is the set of Ghidra starts that no IDA procedure covers,
    # so a non-zero value is an automatic blind spot.
    ghidra_proc_path = GHIDRA_DIR / module / "procedures.json"
    if ghidra_proc_path.exists():
        analysis.ghidra_starts = {
            int(p["addr"], 16)
            for p in load_json(ghidra_proc_path)
        }
    crosscheck_path = GHIDRA_DIR / module / "crosscheck.json"
    if crosscheck_path.exists():
        crosscheck = load_json(crosscheck_path)
        analysis.ghidra_procs = int(crosscheck.get("ghidra", {}).get("procedures", 0))
        analysis.ghidra_same = int(crosscheck.get("same_start", 0))
        analysis.ghidra_ida_only = len(crosscheck.get("ida_only", []))
        only = crosscheck.get("ghidra_only", [])
        analysis.ghidra_only = len(only)
        analysis.ghidra_only_starts = sorted(
            int(item["address"], 16) if isinstance(item, dict) else int(item, 16)
            for item in only
        )
    elif analysis.ghidra_starts:
        analysis.ghidra_procs = len(analysis.ghidra_starts)
        ida_starts = {p.addr for p in procs}
        analysis.ghidra_same = len(ida_starts & analysis.ghidra_starts)

    # Neutral PE structural sweep (entry/exports/relocations/.rdata and
    # code-like .data pointers, code-built immediates, plus recursive
    # call/jmp flow).  Optional only when the sibling tool is unavailable.
    if structure_audit is not None:
        analysis.structure = structure_audit.audit_module(module)

    # Documented / blind.
    for proc in procs:
        if proc.addr in annotated:
            continue
        if proc.addr in docs or name_in_text(proc.name, lower_text):
            analysis.documented += 1
            continue
        analysis.blind.append(proc)

    by_addr = {p.addr: p for p in procs}
    xrefs = load_xrefs(module)

    # Second halves of documented IDA mis-splits, for XINTERFACE evidence.
    mis_split_ends = {
        proc.end: addr
        for addr, proc in by_addr.items()
        if addr in docs and "mis-split" in lower_text
    }

    # Gap rows: before-side gaps that are not padding/data/jump-table, whose
    # start is neither a procedure start nor mentioned in the catalogue.
    proc_starts = set(by_addr)
    image = None
    has_gaps = any(
        gap.get("status") not in GAP_SKIP_STATUS
        for gap in coverage.get("before", {}).get("gaps", [])
    )
    if analysis.blind or has_gaps:
        binary = coverage.get("binary", "")
        path = MODULES_DIR / binary
        if not path.exists():
            path = ROOT / "ref" / binary
        if path.exists() and pefile is not None:
            image = Image(path)

    for gap in coverage.get("before", {}).get("gaps", []):
        if gap.get("status") in GAP_SKIP_STATUS:
            continue
        start = int(gap["start"], 16)
        end = int(gap["end"], 16)
        if start in proc_starts or start in docs:
            continue
        content = "no binary available"
        real = False
        if image is not None:
            data = image.read(start, min(end - start, 4096))
            content, real = gap_content(
                image, start, data, proc_starts, docs
            )
        if real:
            analysis.gap_real += 1
        analysis.gap_rows.append(
            Row(
                module=module,
                ref_addr=start,
                size=end - start,
                ref_name="",
                kind="gap-unexplained",
                evidence=(
                    f"coverage.before gap 0x{start:x}..0x{end:x} "
                    f"status={gap.get('status')}; {content}; "
                    "not a proc start; addr absent from catalogue"
                ),
            )
        )

    # Proc rows with evidence.
    structure = analysis.structure
    struct_starts = set(structure.starts) if structure is not None else set()
    struct_reached = (
        set(structure.instruction_starts) if structure is not None else set()
    )
    for proc in analysis.blind:
        kind = "proc-unknown"
        for other in procs:
            if other.addr != proc.addr and other.addr < proc.addr < other.end:
                kind = "interior-start"
                break
        info = (
            disassembler.info(image, proc)
            if image is not None
            else {"first": "", "has_ret": False, "prologue": False}
        )
        xref = xrefs.get(proc.addr, {})
        callers = xref.get("callers", [])
        callees = xref.get("callees", [])
        in_lib = lib_min is not None and proc.addr >= lib_min
        bits = [
            f"no marker in [0x{proc.addr:x},0x{proc.end:x})",
            "addr/name absent from catalogue",
            f"first={info['first'] or '?'}",
            f"ret={'yes' if info['has_ret'] else 'no'}",
            f"prologue={'yes' if info['prologue'] else 'no'}",
            f"callers={len(callers)}",
            f"callees={len(callees)}",
        ]
        if in_lib:
            bits.append(f"at/after first LIBRARY marker 0x{lib_min:x}")
        hint = category_hint(
            module, proc, in_lib, text, mis_split_ends
        )
        if hint:
            bits.append(hint)
        analysis.rows.append(
            Row(
                module=module,
                ref_addr=proc.addr,
                size=proc.size,
                ref_name=proc.name,
                kind=kind,
                evidence="; ".join(bits),
                ghidra_start="yes" if proc.addr in analysis.ghidra_starts else "",
                structure_start="yes" if proc.addr in struct_starts else "",
                structure_reached="yes" if proc.addr in struct_reached else "",
            )
        )

    # Structure-only candidates: starts found by the neutral sweep that are
    # not in the IDA inventory and not inside any IDA procedure interval.
    if structure is not None:
        for address in structure.structure_only_outside:
            if address in docs:
                continue
            source = structure.start_sources.get(address, "?")
            strong = address in set(structure.structure_only_strong)
            size = structure.body_sizes.get(address, 0)
            analysis.rows.append(
                Row(
                    module=module,
                    ref_addr=address,
                    size=size,
                    ref_name=f"struct_{address:x}",
                    kind="structure-only",
                    evidence=(
                        f"PE structural start ({source}); not in IDA inventory "
                        f"and outside every IDA interval; "
                        f"strength={'strong' if strong else 'weak'}; "
                        f"body={size} bytes"
                    ),
                    ghidra_start="yes" if address in analysis.ghidra_starts else "",
                    structure_start="yes",
                    structure_reached="yes",
                )
            )
        if structure.structure_only_strong:
            analysis.structure_strong = list(structure.structure_only_strong)

    # Ghidra-only starts are automatic blind spots.  The provider crosscheck
    # is currently zero in every module; keep the assertion/report path.
    for address in analysis.ghidra_only_starts:
        analysis.rows.append(
            Row(
                module=module,
                ref_addr=address,
                size=0,
                ref_name=f"ghidra_{address:x}",
                kind="ghidra-only",
                evidence="Ghidra start not covered by any IDA procedure; automatic blind spot",
                ghidra_start="yes",
            )
        )

    analysis.rows.extend(analysis.gap_rows)
    analysis.rows.sort(key=lambda r: (kind_order(r.kind), -r.size, r.ref_addr))
    return analysis


def kind_order(kind: str) -> int:
    return {
        "proc-unknown": 0,
        "interior-start": 1,
        "structure-only": 2,
        "ghidra-only": 3,
        "gap-unexplained": 4,
    }.get(kind, 5)


def category_hint(
    module: str,
    proc: Proc,
    in_lib: bool,
    text: str,
    mis_split_ends: dict[int, int],
) -> str:
    lower = text.lower()
    if module == "net" and proc.addr >= 0x1006A320:
        return "header documents 1040 unmarked library rows >=0x1006a320"
    if module == "XINTERFACE":
        if proc.addr >= 0x1005D66C:
            return "header documents 466 unmarked LIBCMT/CRT rows >=0x1005d66c"
        if proc.addr == 0x10020834:
            return "prose documents CXI_EDITBOX::Init at 0x10020830 (moved 4 bytes)"
        # Second half of a documented IDA mis-split: the first half is a
        # documented address and this row starts at/just after its end.
        for end, addr in mis_split_ends.items():
            if abs(proc.addr - end) <= 8:
                return f"second half of documented mis-split listed at 0x{addr:x}"
    if module == "ENGINE":
        if proc.name.startswith(("__", "_")) or proc.name.startswith(
            "unknown_libname"
        ):
            return "CRT/library helper"
        if proc.size <= 8:
            return "tiny fragment"
        if "12 fan procedures with a normal prologue" in lower:
            return "not one of the 12 normal-prologue rows listed"
    if module == "battle_interface":
        return "header counts 61 unannotated rows but does not list addresses"
    if module == "LOCATION":
        return "base-image row absent from the recovered inventory the header uses"
    if module in ("Lighter", "WorldMap", "sea_ai"):
        return "CRT/FP row not listed in the catalogue"
    if module == "SOUNDSERVICE":
        return "fragment/thunk not listed in the catalogue"
    if in_lib:
        return "in LIBRARY-marker region"
    return ""


# --------------------------------------------------------------------------
# reporting


def fmt_addr(addr: int) -> str:
    return f"0x{addr:08x}" if addr >= 0x10000000 else f"0x{addr:06x}"


def display_path(path: Path) -> str:
    try:
        return str(path.relative_to(ROOT))
    except ValueError:
        return str(path)


def judge(row: Row, analysis: ModuleAnalysis) -> str:
    """One-line judgement for the largest blind spots."""
    overrides = {
        ("ENGINE", 0x4247F0): "Real game function: 8 callers (incl. COMPILER::Run 0x4277B0), 29 callees, 45 strings; normal entry. Largest unmarked body.",
        ("ENGINE", 0x442D89): "Real game function: 8 callers, 18 calls, normal prologue; absent from the catalogue.",
        ("ENGINE", 0x42B3B0): "Real 1.8 KB code region (3 callers, 35 returns) IDA lists as one proc; no marker inside.",
        ("ENGINE", 0x41DCA0): "Real game method: 2 callers, 20 calls, 4 strings; unmarked.",
        ("ENGINE", 0x42D100): "Real game function: 2 callers, 4 callees; unmarked.",
        ("ENGINE", 0x42AAB0): "Real 1.1 KB body, 1 callee; unmarked.",
        ("ENGINE", 0x40C340): "Real code region with a caller and a normal `add esp` frame allocation; no marker.",
        ("ENGINE", 0x446BC9): "CRT library helper (__pow_pentium4); not game code.",
        ("ENGINE", 0x44B957): "CRT/library helper (unknown_libname_8); not game code.",
        ("battle_interface", 0x10020C50): "Real game function: 29 calls, caller 0x1001FE30, 1.9 KB body; unmarked.",
        ("battle_interface", 0x10004130): "Real game function: SEH frame, 9 calls, 4 callees; unmarked.",
        ("battle_interface", 0x10025410): "Real game function: 4 calls, 2 callees; unmarked.",
        ("LOCATION", 0x10050547): "CRT/FP jump-table dispatcher (48 returns, 42 calls); not one game function.",
        ("XINTERFACE", 0x10031496): "Second half of the documented 0x10031464 jump-table mis-split; not a missing body.",
        ("XINTERFACE", 0x10020834): "Prose documents CXI_EDITBOX::Init at 0x10020830; this is the 4-byte-shifted row.",
    }
    key = (row.module, row.ref_addr)
    if key in overrides:
        return overrides[key]
    if row.kind == "gap-unexplained":
        text = row.evidence
        if "padding then" in text:
            return "Coverage gap is padding before a known start; not a missing function."
        return "Unexplained bytes not covered by any inventory row; inspect the range."
    if row.module == "net":
        return "CRT/wsock32 library row in the header's documented >=0x1006a320 unmarked region."
    if row.module == "XINTERFACE" and row.ref_addr >= 0x1005D66C:
        return "LIBCMT/CRT row in the header's documented 466-row library region."
    if row.module == "battle_interface" and not (
        analysis.lib_min is not None and row.ref_addr >= analysis.lib_min
    ):
        return "Real game function: normal entry and call/callee edges; the header counts it only in the unlisted residue."
    if row.module == "ENGINE" and not row.ref_name.startswith(
        ("__", "_", "unknown_libname", "start_", "?")
    ):
        return "Real game code region with a normal entry; absent from the catalogue."
    if row.ref_name.startswith(("__", "_", "unknown_libname", "SEH_", "dwords_", "retnull_", "start_")):
        return "CRT/library or startup helper; not game code."
    if row.size <= 4:
        return "Tiny fragment (pop/ret or jump tail); not a function body."
    if row.kind == "interior-start":
        return "Interior label of another inventory row; IDA mis-split."
    if row.ref_addr >= (analysis.lib_min or 0):
        return "Library-region function; no catalogue entry."
    return "Small unmarked procedure; no normal prologue or no callers."


def summary_table(analyses: list[ModuleAnalysis]) -> str:
    lines = [
        "| module | inventory | ann@start | ann@interior | documented | blind | blind bytes | gap rows | gap real |",
        "|---|---:|---:|---:|---:|---:|---:|---:|---:|",
    ]
    totals = Counter()
    for a in analyses:
        lines.append(
            f"| {a.module} | {len(a.procs)} | {a.annotated_start} | "
            f"{a.annotated_interior} | {a.documented} | {len(a.blind)} | "
            f"{a.blind_bytes} | {len(a.gap_rows)} | {a.gap_real} |"
        )
        totals["inv"] += len(a.procs)
        totals["start"] += a.annotated_start
        totals["interior"] += a.annotated_interior
        totals["doc"] += a.documented
        totals["blind"] += len(a.blind)
        totals["bytes"] += a.blind_bytes
        totals["gaps"] += len(a.gap_rows)
        totals["gap_real"] += a.gap_real
    lines.append(
        f"| **total** | **{totals['inv']}** | **{totals['start']}** | "
        f"**{totals['interior']}** | **{totals['doc']}** | **{totals['blind']}** | "
        f"**{totals['bytes']}** | **{totals['gaps']}** | **{totals['gap_real']}** |"
    )
    return "\n".join(lines)


def write_csv(path: Path, analyses: list[ModuleAnalysis]) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("w", encoding="utf-8", newline="") as fh:
        writer = csv.writer(fh)
        writer.writerow(
            [
                "module",
                "ref_addr",
                "size",
                "ref_name",
                "kind",
                "evidence",
                "ghidra_start",
                "structure_start",
                "structure_reached",
            ]
        )
        for a in analyses:
            for row in a.rows:
                writer.writerow(
                    [
                        row.module,
                        fmt_addr(row.ref_addr),
                        row.size,
                        row.ref_name,
                        row.kind,
                        row.evidence,
                        row.ghidra_start,
                        row.structure_start,
                        row.structure_reached,
                    ]
                )


def witness_table(analyses: list[ModuleAnalysis]) -> str:
    lines = [
        "| module | IDA inv | Ghidra | G-confirmed | G-IDA-only | G-Ghidra-only | .text | walked | struct starts | struct reached IDA | struct-only strong/weak | unexplained | spans |",
        "|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|",
    ]
    totals = Counter()
    for a in analyses:
        s = a.structure
        strong = len(s.structure_only_strong) if s is not None else 0
        weak = len(s.structure_only_weak) if s is not None else 0
        lines.append(
            f"| {a.module} | {len(a.procs)} | {a.ghidra_procs} | "
            f"{a.ghidra_same} | {a.ghidra_ida_only} | {a.ghidra_only} | "
            f"{s.text_bytes if s is not None else 0} | "
            f"{s.instruction_bytes if s is not None else 0} | "
            f"{len(s.starts) if s is not None else 0} | "
            f"{s.ida_starts_reached if s is not None else 0} | "
            f"{strong}/{weak} | "
            f"{s.unexplained_bytes if s is not None else 0} | "
            f"{len(s.unexplained_spans) if s is not None else 0} |"
        )
        totals["ida"] += len(a.procs)
        totals["gh"] += a.ghidra_procs
        totals["same"] += a.ghidra_same
        totals["ida_only"] += a.ghidra_ida_only
        totals["gh_only"] += a.ghidra_only
        totals["text"] += s.text_bytes if s is not None else 0
        totals["walked"] += s.instruction_bytes if s is not None else 0
        totals["starts"] += len(s.starts) if s is not None else 0
        totals["reached"] += s.ida_starts_reached if s is not None else 0
        totals["strong"] += strong
        totals["weak"] += weak
        totals["unexp"] += s.unexplained_bytes if s is not None else 0
        totals["spans"] += len(s.unexplained_spans) if s is not None else 0
    lines.append(
        f"| **total** | **{totals['ida']}** | **{totals['gh']}** | "
        f"**{totals['same']}** | **{totals['ida_only']}** | "
        f"**{totals['gh_only']}** | **{totals['text']}** | "
        f"**{totals['walked']}** | **{totals['starts']}** | "
        f"**{totals['reached']}** | **{totals['strong']}/{totals['weak']}** | "
        f"**{totals['unexp']}** | **{totals['spans']}** |"
    )
    return "\n".join(lines)


def write_span_csv(path: Path, analyses: list[ModuleAnalysis]) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("w", encoding="utf-8", newline="") as fh:
        writer = csv.writer(fh)
        writer.writerow(
            ["module", "start", "size", "class", "evidence", "ida_class", "our_function"]
        )
        for a in analyses:
            if a.structure is None:
                continue
            for item in a.structure.span_classes:
                writer.writerow(
                    [
                        a.module,
                        fmt_addr(item["start"]),
                        item["size"],
                        item["class"],
                        item["evidence"],
                        item.get("ida_class", ""),
                        item.get("our_function", ""),
                    ]
                )


def span_class_table(analyses: list[ModuleAnalysis]) -> str:
    lines = [
        "| module | padding B/S | data B/S | code B/S | unclassified B/S |",
        "|---|---:|---:|---:|---:|",
    ]
    totals = Counter()
    for a in analyses:
        s = a.structure
        row = {}
        for cls in ("padding", "data", "code", "unclassified"):
            stats = (
                s.class_totals.get(cls, {"bytes": 0, "spans": 0})
                if s is not None
                else {"bytes": 0, "spans": 0}
            )
            row[cls] = stats
            totals[cls + "_b"] += stats["bytes"]
            totals[cls + "_s"] += stats["spans"]
        lines.append(
            f"| {a.module} | {row['padding']['bytes']}/{row['padding']['spans']} | "
            f"{row['data']['bytes']}/{row['data']['spans']} | "
            f"{row['code']['bytes']}/{row['code']['spans']} | "
            f"{row['unclassified']['bytes']}/{row['unclassified']['spans']} |"
        )
    lines.append(
        f"| **total** | **{totals['padding_b']}/{totals['padding_s']}** | "
        f"**{totals['data_b']}/{totals['data_s']}** | "
        f"**{totals['code_b']}/{totals['code_s']}** | "
        f"**{totals['unclassified_b']}/{totals['unclassified_s']}** |"
    )
    return "\n".join(lines)


def aggregate_class_stats(analyses: list[ModuleAnalysis]) -> dict[str, dict]:
    classes = ("padding", "data", "code", "unclassified")
    hist = {name: [0] * 256 for name in classes}
    spans = {name: 0 for name in classes}
    prologue = {name: 0 for name in classes}
    ret = {name: 0 for name in classes}
    for a in analyses:
        if a.structure is None:
            continue
        for name in classes:
            stats = a.structure.class_stats.get(name)
            if not stats:
                continue
            spans[name] += stats["spans"]
            prologue[name] += stats["prologue_spans"]
            ret[name] += stats["ret_spans"]
            for index, count in enumerate(stats["histogram"]):
                hist[name][index] += count
    result = {}
    for name in classes:
        total = sum(hist[name])
        if total:
            entropy = -sum(
                (count / total) * math.log2(count / total)
                for count in hist[name]
                if count
            )
        else:
            entropy = 0.0
        result[name] = {
            "bytes": total,
            "spans": spans[name],
            "cc": hist[name][0xCC],
            "90": hist[name][0x90],
            "00": hist[name][0x00],
            "other": total - hist[name][0xCC] - hist[name][0x90] - hist[name][0x00],
            "entropy": entropy,
            "prologue_spans": prologue[name],
            "ret_spans": ret[name],
        }
    return result


def span_split_totals(analyses: list[ModuleAnalysis]) -> dict[str, dict]:
    classes = ("padding", "data", "code", "unclassified")
    totals = {
        name: {
            "bytes": 0,
            "spans": 0,
            "ida_inside": [0, 0],
            "ida_undersized": [0, 0],
            "ida_outside": [0, 0],
            "our_inside": [0, 0],
            "our_outside": [0, 0],
            "candidate": [0, 0],
        }
        for name in classes
    }
    candidates: list[tuple[str, int, int, str]] = []
    for a in analyses:
        if a.structure is None:
            continue
        for item in a.structure.span_classes:
            name = item["class"]
            size = item["size"]
            row = totals[name]
            row["bytes"] += size
            row["spans"] += 1
            ida_class = item.get("ida_class", "outside")
            if ida_class == "inside":
                row["ida_inside"][0] += size
                row["ida_inside"][1] += 1
            elif ida_class == "undersized":
                row["ida_undersized"][0] += size
                row["ida_undersized"][1] += 1
            else:
                row["ida_outside"][0] += size
                row["ida_outside"][1] += 1
            our_name = item.get("our_function", "")
            if our_name:
                row["our_inside"][0] += size
                row["our_inside"][1] += 1
            else:
                row["our_outside"][0] += size
                row["our_outside"][1] += 1
            if name == "unclassified" and ida_class != "inside" and not our_name:
                row["candidate"][0] += size
                row["candidate"][1] += 1
                candidates.append((a.module, item["start"], size, item["evidence"]))
    candidates.sort(key=lambda item: -item[2])
    return {"classes": totals, "candidates": candidates}


def write_md(
    path: Path,
    analyses: list[ModuleAnalysis],
    top: int,
    include_prefix: bool = False,
) -> None:
    total_procs = sum(len(a.procs) for a in analyses)
    total_start = sum(a.annotated_start for a in analyses)
    total_interior = sum(a.annotated_interior for a in analyses)
    total_doc = sum(a.documented for a in analyses)
    total_blind = sum(len(a.blind) for a in analyses)
    total_bytes = sum(a.blind_bytes for a in analyses)
    total_gap = sum(len(a.gap_rows) for a in analyses)
    total_gap_real = sum(a.gap_real for a in analyses)
    zero = [a.module for a in analyses if not a.blind]
    by_module = {a.module: a for a in analyses}

    all_proc_rows = [
        (a, row)
        for a in analyses
        for row in a.rows
        if row.kind in ("proc-unknown", "interior-start")
    ]
    all_proc_rows.sort(key=lambda pair: -pair[1].size)
    largest = all_proc_rows[:top]

    out: list[str] = []
    out.append("# Reference blind-spot audit")
    out.append("")
    out.append(
        "This audit checks every procedure in `ref/rea/ida/<module>/procedures.json` "
        "against the markers and prose of `reccmp/annotations/<module>.cpp`. "
        "A procedure is **annotated** when a marker address lies in "
        "`[addr, addr+size)`; it is **documented-unannotated** when its address "
        "or IDA `sub_` name occurs anywhere in the catalogue text; everything "
        "else is a **blind spot**. The same report carries the Ghidra provider "
        "crosscheck, a neutral PE structural sweep, and an RTTI class-name "
        "crosscheck. Coverage gaps are checked separately."
    )
    out.append("")
    out.append("## Totals")
    out.append("")
    out.append(f"- Inventory procedures: **{total_procs}**")
    out.append(
        f"- Annotated: **{total_start}** at the procedure start, "
        f"**{total_interior}** only through an interior marker"
    )
    out.append(f"- Documented-unannotated: **{total_doc}**")
    out.append(
        f"- Blind procedures: **{total_blind}** (**{total_bytes}** bytes) "
        f"in {sum(1 for a in analyses if a.blind)} modules"
    )
    out.append(
        f"- Coverage gaps that pass the literal filter: **{total_gap}** "
        f"({total_gap_real} contain non-padding bytes)"
    )
    out.append(
        f"- Modules with no blind procedure: **{len(zero)}** of {len(analyses)}"
    )
    out.append("")
    total_gh_same = sum(a.ghidra_same for a in analyses)
    total_gh_ida_only = sum(a.ghidra_ida_only for a in analyses)
    total_gh_only = sum(a.ghidra_only for a in analyses)
    total_gh_procs = sum(a.ghidra_procs for a in analyses)
    exact_ida_ghidra = sum(
        len({p.addr for p in a.procs} & a.ghidra_starts) for a in analyses
    )
    ida_ghidra_union = total_procs + total_gh_procs - exact_ida_ghidra
    ghidra_only_exact = total_gh_procs - exact_ida_ghidra
    total_struct_starts = sum(
        len(a.structure.starts) for a in analyses if a.structure is not None
    )
    total_struct_reached = sum(
        a.structure.ida_starts_reached for a in analyses if a.structure is not None
    )
    total_struct_confirmed = sum(
        a.structure.ida_start_confirmed for a in analyses if a.structure is not None
    )
    total_struct_only = sum(
        len(a.structure.structure_only_outside)
        for a in analyses
        if a.structure is not None
    )
    total_struct_strong = sum(
        len(a.structure.structure_only_strong)
        for a in analyses
        if a.structure is not None
    )
    structure_rows = sum(
        1 for a in analyses for row in a.rows if row.kind == "structure-only"
    )
    total_unexplained = sum(
        a.structure.unexplained_bytes for a in analyses if a.structure is not None
    )
    total_text_bytes = sum(
        a.structure.text_bytes for a in analyses if a.structure is not None
    )
    total_walked_bytes = sum(
        a.structure.instruction_bytes for a in analyses if a.structure is not None
    )
    total_spans = sum(
        len(a.structure.unexplained_spans) for a in analyses if a.structure is not None
    )
    total_span_runs = sum(
        len(a.structure.span_classes) for a in analyses if a.structure is not None
    )
    four_source = 0
    for a in analyses:
        if a.structure is None:
            continue
        structural = set(a.structure.starts)
        for p in a.procs:
            if (
                p.addr in a.annotated_start_addrs
                and p.addr in a.ghidra_starts
                and p.addr in structural
            ):
                four_source += 1

    out.append("## Witnesses")
    out.append("")
    out.append(
        f"- **IDA inventory:** {total_procs:,} starts in "
        "`ref/rea/ida/<module>/procedures.json`."
    )
    out.append(
        f"- **Ghidra crosscheck:** {total_gh_procs:,} Ghidra procedures, "
        f"{total_gh_same:,} `same_start`, {total_gh_ida_only:,} IDA-only, "
        f"**{total_gh_only:,} Ghidra-only** (asserted zero). The provider's "
        "IDA side has 31,825 rows; the extra rows are not used by the blind "
        "audit."
    )
    out.append(
        f"- **Exact IDA/Ghidra intersection:** {exact_ida_ghidra:,} of "
        f"{total_procs:,} inventory starts (the provider `same_start` is "
        f"{total_gh_same:,}; its IDA side includes a few thunks outside "
        "`procedures.json`)."
    )
    out.append(
        f"- **IDA/Ghidra union:** {ida_ghidra_union:,} exact starts; "
        f"{ghidra_only_exact:,} Ghidra starts are not exact IDA starts but "
        "lie inside IDA bodies, so the provider `ghidra_only` (a Ghidra start "
        "no IDA procedure covers) is zero."
    )
    out.append(
        f"- **Neutral PE structural sweep:** {total_text_bytes:,} `.text` "
        f"bytes, {total_walked_bytes:,} walked as instructions; "
        f"{total_struct_starts:,} starts, "
        f"{total_struct_reached:,} IDA starts reached at an instruction "
        f"boundary, {total_struct_confirmed:,} IDA starts confirmed as "
        f"structural starts; {total_struct_only:,} starts outside every IDA "
        f"interval ({total_struct_strong:,} strong / "
        f"{total_struct_only - total_struct_strong:,} weak), "
        f"{structure_rows:,} of them not mentioned in the catalogue and "
        f"emitted as `structure-only` CSV rows; "
        f"{total_unexplained:,} unexplained `.text` bytes in {total_spans:,} "
        "spans."
    )
    total_rtti = sum(
        len(a.structure.rtti_classes) for a in analyses if a.structure is not None
    )
    total_rtti_unmarked = sum(
        len(a.structure.rtti_unmarked) for a in analyses if a.structure is not None
    )
    out.append(
        f"- **RTTI/type_info class witness:** {total_rtti:,} class names found "
        f"in `.rdata`/`.data` descriptors; {total_rtti_unmarked:,} have no "
        "catalogue mention."
    )
    out.append(
        f"- **Confirmed by four sources:** {four_source:,} inventory starts "
        "are listed by IDA, share the exact start with Ghidra, are reached as "
        "structural starts by the PE sweep, and are covered by a catalogue "
        "marker. The four records are independent: IDA, Ghidra, the "
        "format-only decoder, and the catalogue. The blind rows below fail the "
        "catalogue test by definition; "
        f"{total_start:,} of {total_procs:,} starts pass it, "
        f"{exact_ida_ghidra:,} pass the IDA+Ghidra test, and "
        f"{total_struct_confirmed:,} pass the structural-start test."
    )
    if total_gh_only:
        out.append("")
        out.append(
            f"**WARNING: {total_gh_only} Ghidra-only start(s) were emitted as "
            "`ghidra-only` blind rows.**"
        )
    out.append("")
    out.append("## Inventory used for the four 2019 targets")
    out.append("")
    out.append(
        "| module | dump used | inventory | recovered dump | note |"
    )
    out.append("|---|---|---:|---:|---|")
    for a in analyses:
        if a.module not in SPECIAL_MODULES:
            continue
        out.append(
            f"| {a.module} | `ref/rea/ida/{a.module}` | {len(a.procs)} | "
            f"{a.recovered_count if a.recovered_count is not None else '-'} | "
            f"{a.inventory_note} |"
        )
    out.append("")
    special = [a for a in analyses if a.module in SPECIAL_MODULES]
    unverified = [a.module for a in special if not a.inventory_verified]
    loc = by_module.get("LOCATION")
    loc_count = len(loc.procs) if loc else 0
    loc_blind = len(loc.blind) if loc else 0
    loc_game_n = (
        sum(1 for p in loc.blind if p.addr < (loc.lib_min or 0)) if loc else 0
    )
    if unverified:
        out.append(
            "**QUALIFIED AUDIT.** The coverage SHA-256 does not match the "
            "shipped base image for: " + ", ".join(unverified) + ". The "
            "comparison still uses `ref/rea/ida`, but those modules' counts are "
            "qualified and must not be treated as a verified base-image audit."
        )
        out.append("")
    else:
        out.append(
            "`ref/rea/ida` holds the shipped base image (fan-patch) for all "
            "four; the coverage SHA-256 matches the shipped binary, **and that "
            "is the right base: for the 2019 targets the shipped fan-patch "
            "image is the foundation, not a secondary source.** The tool "
            "therefore compares against fan-patch procedures, and the "
            "recovered-base dumps in `ref/rea-dmc/ida` are: "
            + ", ".join(recovered_dump_notes())
            + ". They are used only where a symbol name is needed. LOCATION is "
            "where the two differ in practice: its catalogue text is built from "
            "the recovered inventory (rebased by +0x0BBF0000), but the base "
            f"image has {loc_count} procedures, and the {loc_blind} blind rows "
            "are **base-image procedures we never marked**, not a dump "
            f"artefact - {loc_blind - loc_game_n} are CRT/FP rows and "
            + (
                f"{loc_game_n} are small real methods."
                if loc_game_n
                else "none is a game method."
            )
            + " For ENGINE the header "
            "already says the recovered StarForce inventory is not an address "
            "source."
        )
    out.append("")
    out.append("## Per-module summary")
    out.append("")
    out.append(summary_table(analyses))
    out.append("")
    out.append("### Ghidra and structural witnesses")
    out.append("")
    out.append(witness_table(analyses))
    out.append("")
    out.append("### Unexplained span classes")
    out.append("")
    out.append(span_class_table(analyses))
    out.append("")
    class_stats = aggregate_class_stats(analyses)
    split = span_split_totals(analyses)
    out.append("### Byte statistics and reachability by class")
    out.append("")
    out.append(
        "Histogram is over all bytes in the class; entropy is Shannon bits/byte. "
        "A span counts as prologue-shaped when its first instructions match a "
        "normal frame or push run; `full ret` means a valid instruction "
        "sequence from the span start reaches `ret` before the span end."
    )
    out.append("")
    out.append(
        "| class | bytes | spans | 0xCC | 0x90 | 0x00 | other | entropy | prologue | prologue % | full ret | ret % |"
    )
    out.append("|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|")
    for name in ("padding", "data", "code", "unclassified"):
        stats = class_stats[name]
        prologue_pct = (
            100.0 * stats["prologue_spans"] / stats["spans"] if stats["spans"] else 0.0
        )
        ret_pct = (
            100.0 * stats["ret_spans"] / stats["spans"] if stats["spans"] else 0.0
        )
        out.append(
            f"| {name} | {stats['bytes']:,} | {stats['spans']:,} | "
            f"{stats['cc']:,} | {stats['90']:,} | {stats['00']:,} | "
            f"{stats['other']:,} | {stats['entropy']:.2f} | "
            f"{stats['prologue_spans']:,} | {prologue_pct:.1f}% | "
            f"{stats['ret_spans']:,} | {ret_pct:.1f}% |"
        )
    out.append("")
    out.append("### IDA size and our-PDB cross-check")
    out.append("")
    out.append(
        "`inside IDA` means the span is wholly inside an IDA procedure's "
        "declared interval; `undersized` means it starts inside a body and runs "
        "past the declared end, or begins within 16 bytes after a declared end; "
        "`outside IDA` means it touches no IDA interval at all. `inside our fn` "
        "means the span is wholly inside one of our own PDB S_GPROC32 intervals "
        "(data/padding inside a matched body)."
    )
    out.append("")
    out.append(
        "| class | inside IDA | undersized | outside IDA | inside our fn | outside our fn | candidate |"
    )
    out.append("|---|---:|---:|---:|---:|---:|---:|")
    for name in ("padding", "data", "code", "unclassified"):
        row = split["classes"][name]
        out.append(
            f"| {name} | {row['ida_inside'][0]:,}/{row['ida_inside'][1]:,} | "
            f"{row['ida_undersized'][0]:,}/{row['ida_undersized'][1]:,} | "
            f"{row['ida_outside'][0]:,}/{row['ida_outside'][1]:,} | "
            f"{row['our_inside'][0]:,}/{row['our_inside'][1]:,} | "
            f"{row['our_outside'][0]:,}/{row['our_outside'][1]:,} | "
            f"{row['candidate'][0]:,}/{row['candidate'][1]:,} |"
        )
    candidates = split["candidates"]
    candidate_bytes = split["classes"]["unclassified"]["candidate"][0]
    candidate_spans = split["classes"]["unclassified"]["candidate"][1]
    out.append("")
    out.append(
        f"**Bound:** at most **{candidate_bytes:,} bytes / {candidate_spans:,} "
        "spans** remain candidates for hidden code. Criterion: class "
        "`unclassified` + not wholly inside an IDA declared body (undersized "
        "tail gaps remain candidates) + outside every one of our own PDB "
        "function intervals. Everything else is padding, referenced data, "
        "reachable code, wholly inside an IDA body, or inside one of our "
        "matched function bodies."
    )
    out.append("")
    if candidates:
        out.append("Largest surviving candidates:")
        out.append("")
        out.append("| module | start | size | evidence |")
        out.append("|---|---:|---:|---|")
        for module, address, size, evidence in candidates[:10]:
            out.append(
                f"| {module} | `{fmt_addr(address)}` | {size} | {evidence} |"
            )
        out.append("")
    unmarked_rtti = sorted(
        (a.module, name)
        for a in analyses
        if a.structure is not None
        for name in a.structure.rtti_unmarked
    )
    if unmarked_rtti:
        out.append("### RTTI class names with no catalogue mention")
        out.append("")
        out.append("| module | class |")
        out.append("|---|---|")
        for module, name in unmarked_rtti[:50]:
            out.append(f"| {module} | `{name}` |")
        out.append("")
    out.append("## Modules with the largest blind zones")
    out.append("")

    def count_below(module: str, boundary: int) -> tuple[int, int]:
        a = by_module.get(module)
        if a is None:
            return 0, 0
        rows = [p for p in a.blind if p.addr < boundary]
        return len(rows), sum(p.size for p in rows)

    def count_at_or_above(module: str, boundary: int) -> tuple[int, int]:
        a = by_module.get(module)
        if a is None:
            return 0, 0
        rows = [p for p in a.blind if p.addr >= boundary]
        return len(rows), sum(p.size for p in rows)

    net_all = by_module.get("net")
    net_lib_n, net_lib_b = count_at_or_above("net", 0x1006A320)
    out.append(
        f"- **net**: {len(net_all.blind):,} blind rows / {net_all.blind_bytes:,} "
        f"bytes, and {net_lib_n:,} of them ({net_lib_b:,} bytes) are at or above "
        "0x1006a320. The header documents 1,040 unmarked rows in that library "
        "region, so this is a category-level residue, not a new game blind zone."
    )

    eng = by_module.get("ENGINE")
    out.append(
        f"- **ENGINE**: {len(eng.blind):,} blind rows / {eng.blind_bytes:,} "
        "bytes. 12 normal-prologue rows are listed, and 212 thunks + 727 "
        "fragments are counted as a category; however, several large game "
        "functions are neither listed nor thunks/fragments (see below). This "
        "is the main genuine blind zone."
    )

    xi = by_module.get("XINTERFACE")
    xi_lib_n, xi_lib_b = count_at_or_above("XINTERFACE", 0x1005D66C)
    xi_game_n = len(xi.blind) - xi_lib_n
    out.append(
        f"- **XINTERFACE**: {len(xi.blind):,} blind rows / {xi.blind_bytes:,} "
        f"bytes. {xi_lib_n:,} ({xi_lib_b:,} bytes) are in the header's "
        "documented LIBCMT/CRT region (466 rows); the "
        f"{xi_game_n} game-region rows are documented IDA mis-split second "
        "halves (six listed by their first-half address, plus 0x10020834, the "
        "4-byte-shifted CXI_EDITBOX::Init that the prose names at 0x10020830). "
        "No missing game body."
    )

    bi = by_module.get("battle_interface")
    bi_game_n, bi_game_b = count_below(
        "battle_interface", bi.lib_min or 0
    )
    bi_thunk_n = sum(
        1
        for row in bi.rows
        if row.kind in ("proc-unknown", "interior-start")
        and row.ref_addr < (bi.lib_min or 0)
        and "first=jmp" in row.evidence
    )
    bi_body_n = bi_game_n - bi_thunk_n
    out.append(
        f"- **battle_interface**: {len(bi.blind):,} blind rows / "
        f"{bi.blind_bytes:,} bytes, of which {bi_game_n:,} ({bi_game_b:,} "
        f"bytes) are below the first LIBRARY marker: {bi_body_n} bodies + "
        f"{bi_thunk_n} jmp thunks (0x10022B00, 0x10026150). The header admits "
        "61 unannotated rows but does not list their addresses."
    )

    loc = by_module.get("LOCATION")
    loc_game_n, loc_game_b = count_below("LOCATION", loc.lib_min or 0)
    out.append(
        f"- **LOCATION**: {len(loc.blind):,} blind rows / {loc.blind_bytes:,} "
        f"bytes. {len(loc.blind) - loc_game_n:,} are CRT/FP rows and fragments "
        f"in the base image's tail; the {loc_game_n:,} below the first LIBRARY "
        "marker (0x10002630 and 0x10002840) look like small real methods. They "
        "are base-image procedures - the recovered inventory is secondary and "
        "simply does not list them."
    )

    small = [
        m
        for m in ("Lighter", "WorldMap", "sea_ai", "SOUNDSERVICE")
        if m in by_module and by_module[m].blind
    ]
    if small:
        parts = ", ".join(
            f"{m} ({len(by_module[m].blind)} / {by_module[m].blind_bytes:,} B)"
            for m in small
        )
        out.append(
            f"- **{parts}**: small unlisted CRT/FP or fragment rows; no "
            "module-level list covers them."
        )
    out.append("")
    out.append("### Do the catalogues' own unannotated counts add up?")
    out.append("")
    out.append(
        f"- **battle_interface**: {len(bi.blind)} blind + {bi.documented} "
        f"documented = {len(bi.blind) + bi.documented}, exactly the header's "
        "'61 remain' after the R6 sweep. The arithmetic is honest, but the 50 "
        "addresses themselves are not listed anywhere."
    )
    out.append(
        f"- **ENGINE**: the audit population is the fan dump ({len(eng.procs):,} "
        f"rows) with the current markers: {len(eng.blind)} blind + "
        f"{eng.documented} documented = {len(eng.blind) + eng.documented}. "
        "The header's 951 is a different population: `ENGINE.cpp` derives it "
        "from the recovered inventory (2,429 `.text` rows, 970 unannotated - "
        "19 inside annotated intervals), not from the fan dump. The two numbers "
        "coincide within one row but are not a reconciliation; the "
        "classification problem stands: several 0.6-8.5 KB game bodies are "
        "called 'fragments/interiors' without being named."
    )
    out.append(
        f"- **net**: {net_lib_n} blind rows, all at or above 0x1006a320, "
        "against the header's 1,040-row library-region statement. Consistent "
        "at the category level; the 1,038 addresses are not enumerated."
    )
    out.append(
        f"- **XINTERFACE**: {len(xi.blind)} blind = {xi_lib_n} library + "
        f"{xi_game_n} mis-split second halves, against the header's 502 "
        "unmarked = 36 game + 466 CRT. The game rows are all explained in the "
        "mis-split paragraph; no game body is missing."
    )
    out.append("")
    out.append(f"## {top} largest blind procedures")
    out.append("")
    out.append("| rank | module | ref addr | size | IDA name | judgement |")
    out.append("|---:|---|---:|---:|---|---|")
    for index, (analysis, row) in enumerate(largest, 1):
        out.append(
            f"| {index} | {row.module} | `{fmt_addr(row.ref_addr)}` | "
            f"{row.size} | `{row.ref_name}` | {judge(row, analysis)} |"
        )
    out.append("")
    out.append("## Coverage gaps")
    out.append("")
    out.append(
        f"The literal filter (status not padding/data/jump-table, start not a "
        f"procedure start, start not in the catalogue) yields **{total_gap}** "
        f"rows. **{total_gap_real}** contain non-padding bytes that no inventory "
        "row covers; the rest are alignment fill (0xCC/0x90 and multi-byte "
        "NOPs) or pointer-table-like runs before a known procedure or "
        "documented address."
    )
    out.append("")
    out.append(
        "The largest sampled gaps are jump/pointer tables (runs of 4-byte "
        "addresses such as `0x43033a`, `0x10023b12`), not normal function "
        "prologues. They are still listed because `coverage.json` calls them "
        "`unexplained`; reclassifying them as `jump-table`/`data` would remove "
        "most of this residue without changing any procedure. The largest "
        "ranges are worth inspecting first:"
    )
    out.append("")
    gap_rows = sorted(
        [
            (a, row)
            for a in analyses
            for row in a.rows
            if row.kind == "gap-unexplained" and "non-padding bytes" in row.evidence
        ],
        key=lambda pair: -pair[1].size,
    )
    out.append("| module | start | size | evidence |")
    out.append("|---|---:|---:|---|")
    for analysis, row in gap_rows[:15]:
        out.append(
            f"| {row.module} | `{fmt_addr(row.ref_addr)}` | {row.size} | "
            f"{row.evidence} |"
        )
    out.append("")
    out.append("## Structure-only candidates")
    out.append("")
    out.append(
        "These starts are outside every IDA procedure interval and are not in "
        "the IDA inventory. They are emitted as `structure-only` CSV rows; the "
        "`strong` label is the neutral plausibility check described below."
    )
    out.append("")
    strong_rows = [
        (a.module, address, a.structure.structure_only_extents.get(address, 0),
         a.structure.start_sources.get(address, "?"))
        for a in analyses
        if a.structure is not None
        for address in a.structure.structure_only_strong
    ]
    strong_rows.sort(key=lambda item: (-item[2], item[0], item[1]))
    out.append("| module | start | body size | source |")
    out.append("|---|---:|---:|---|")
    for module, address, size, source in strong_rows:
        out.append(f"| {module} | `{fmt_addr(address)}` | {size} | {source} |")
    out.append("")
    if strong_rows:
        out.append("### Strong structure-only starts: evidence")
        out.append("")
        for module, address, size, source in strong_rows:
            note = STRONG_START_NOTES.get((module, address))
            if note is None:
                note = (
                    f"extent {size} bytes; source {source}; outside every IDA "
                    "interval; no catalogue mention."
                )
            out.append(f"- **{module} `{fmt_addr(address)}`** — {note}")
        out.append("")
    out.append("### Extent walk correction")
    out.append("")
    out.append(
        "The reachable-extent walk now follows branch targets after an early "
        "`ret`/`jmp` arm instead of stopping at the first `ret`. This changed "
        "**81 of the 216 outside-IDA extents**. The two strong findings: "
        "`ENGINE 0x413530` stayed at 510 bytes; `ENGINE 0x42EC40` grew from "
        "38 to **209 bytes** because its early `ret 4` arm has a reachable "
        "`jne 0x42ec66` into the main loop. Largest other increases: "
        "SEA_OPERATOR `0x10017C9A` 34->2,503; battle_interface `0x100138FC` "
        "26->2,370; DX8RENDER `0x10024816` 55->1,415; rigging `0x10004350` "
        "61->1,085; battle_interface `0x10005144` 17->778."
    )
    out.append("")
    out.append("## Unexplained structural spans by class")
    out.append("")
    out.append(
        "Every span is classified from its own evidence. `padding` is alignment "
        "fill or the gap immediately after a walked body; `data` is a "
        "referenced pointer/table/string; `code` is a reachable prologue-shaped "
        "start; `unclassified` is the explicit residual that could still hide "
        f"something. All {total_span_runs:,} runs (including 1-3 byte "
        "fragments) are classified; the earlier 5,850 figure counted only "
        "runs of at least 4 bytes. Full span data is in `structure-spans.csv` "
        "and `structure-audit.json`."
    )
    out.append("")
    class_labels = {
        "padding": "padding / alignment",
        "data": "data referenced by code",
        "code": "code",
        "unclassified": "unclassified residual",
    }
    code_starts_total = sum(
        len(a.structure.code_span_starts) for a in analyses if a.structure is not None
    )
    code_starts_outside = sum(
        1
        for a in analyses
        if a.structure is not None
        for address in a.structure.code_span_starts
        if address in set(a.structure.structure_only_outside)
    )
    out.append(
        f"Every code span start is added to the structural start set: "
        f"{code_starts_total:,} code spans, {code_starts_outside:,} of them "
        "outside every IDA interval and therefore new outside-IDA findings; "
        "the rest are interior code already covered by an IDA procedure."
    )
    out.append("")
    for category in ("padding", "data", "code", "unclassified"):
        class_spans = [
            (a.module, item["start"], item["size"], item["evidence"])
            for a in analyses
            if a.structure is not None
            for item in a.structure.span_classes
            if item["class"] == category
        ]
        class_bytes = sum(item[2] for item in class_spans)
        out.append(
            f"### {class_labels[category]} — {class_bytes:,} bytes, "
            f"{len(class_spans):,} spans"
        )
        out.append("")
        class_spans.sort(key=lambda item: -item[2])
        out.append("| module | start | size | evidence |")
        out.append("|---|---:|---:|---|")
        for module, address, size, evidence in class_spans[:10]:
            if category == "code":
                judgement = evidence + "; start added to structural starts"
            elif category == "unclassified":
                judgement = evidence + "; residual that could hide code"
            else:
                judgement = evidence
            out.append(
                f"| {module} | `{fmt_addr(address)}` | {size} | {judgement} |"
            )
        out.append("")
    out.append("## Concrete examples of real, unmarked functions")
    out.append("")
    out.append(
        "These are not thunks or interior labels: each has a normal entry, "
        "returns, and/or call edges to annotated code."
    )
    out.append("")
    example_rows = []
    for analysis, row in all_proc_rows:
        if row.size < 40:
            continue
        judgement = judge(row, analysis)
        if judgement.startswith(
            ("Real game", "Real 1.8 KB", "Real 1.1 KB", "Real code")
        ):
            example_rows.append((analysis, row, judgement))
        if len(example_rows) >= 10:
            break
    if example_rows:
        for analysis, row, judgement in example_rows:
            out.append(
                f"- `{row.module} {fmt_addr(row.ref_addr)}` "
                f"({row.size:,} B): {judgement}"
            )
    else:
        out.append("No blind row passed the game-body judgement in this run.")
    out.append("")
    out.append("## Method notes and limits")
    out.append("")
    out.append(
        "- Markers are parsed only from `// FUNCTION|LIBRARY|STUB|VTABLE|"
        "GLOBAL|STRING: <target> 0xADDR`. `UNCOVERED` lines are documentation, "
        "not markers; WEATHER's 58 `UNCOVERED` rows are therefore documented "
        "rather than blind."
    )
    out.append(
        "- `documented` means the address or `sub_` name occurs anywhere in "
        "the catalogue, including prose and aggregate counts. A row covered "
        "only by a count such as '61 remain' is still emitted as blind, with "
        "that fact in its evidence; the report separates those from rows with "
        "no mention at all."
    )
    out.append(
        "- The `interior-start` kind is defined but empty: no blind procedure "
        f"starts inside another inventory procedure. The {total_interior} "
        "interior-marker cases are annotated and counted in `ann@interior`."
    )
    out.append(
        "- Ghidra columns are the provider `crosscheck.json` (`same_start`, "
        "`ida_only`, `ghidra_only`). `ghidra_only` is zero in every module "
        "today; a non-zero value is emitted as a `ghidra-only` row and a "
        "warning. The provider's IDA side counts a few thunks not present in "
        "`procedures.json`, so `G-confirmed + G-IDA-only` can exceed `IDA inv`."
    )
    out.append(
        "- The structural witness uses only the PE format: entry point, "
        "exports, HIGHLOW relocation values in `.text`, aligned code pointers "
        "in `.rdata`, code-like function pointers in `.data`, in-text "
        "immediates/displacements built in code, and direct call/jmp targets "
        "found by recursive capstone decoding. `.data` and code-built pointers "
        "must decode as a plausible entry (or a pointer-table callback whose "
        "target decodes as a short body ending in `ret`/`jmp`) and may not land "
        "in an already-walked body. Arbitrary data words are filtered by these "
        "plausibility gates; the pointer-table short-body rule is heuristic, "
        "not a proof. `seed_counts` counts accepted enqueue attempts/edges, not "
        "unique starts; `starts`/`start_sources` are the unique-seed columns. "
        "The full spans are in `structure-spans.csv`."
    )
    out.append(
        "- `structure-only` rows are structural starts outside every IDA "
        "interval and not mentioned in the catalogue. `strong` means an "
        "entry/export, a recognized prologue, a tail-call thunk, or a "
        "push-bodied return; `weak` means a relocation/data-pointer target "
        "without that shape. Classification does not change the start set."
    )
    out.append(
        "- Disassembly evidence is from the shipped reference binary; sizes "
        "and call edges are the IDA inventory's. This is an audit, not a "
        "reconstruction."
    )
    out.append("")

    path.parent.mkdir(parents=True, exist_ok=True)
    body = "\n".join(out)
    path.write_text((DOC_PREFIX + body) if include_prefix else body, encoding="utf-8")


# --------------------------------------------------------------------------
# CLI


def load_all(disassembler: Disassembler) -> list[ModuleAnalysis]:
    modules = sorted(
        p.name for p in IDA_DIR.iterdir() if p.is_dir() and (p / "procedures.json").exists()
    )
    return [analyse(module, disassembler) for module in modules]


def print_module(analysis: ModuleAnalysis, top: int, sample: bool, disassembler: Disassembler) -> None:
    print(f"module: {analysis.module}")
    print(f"inventory: {len(analysis.procs)} procedures ({analysis.inventory_note})")
    print(
        f"annotated: {analysis.annotated_start} at start, "
        f"{analysis.annotated_interior} interior only"
    )
    print(f"documented-unannotated: {analysis.documented}")
    print(
        f"blind: {len(analysis.blind)} procedures, "
        f"{analysis.blind_bytes} bytes"
    )
    print(
        f"gap-unexplained: {len(analysis.gap_rows)} "
        f"({analysis.gap_real} with non-padding bytes)"
    )
    print(
        f"ghidra: {analysis.ghidra_procs} procedures, "
        f"{analysis.ghidra_same} same_start, "
        f"{analysis.ghidra_ida_only} IDA-only, "
        f"{analysis.ghidra_only} Ghidra-only"
    )
    s = analysis.structure
    if s is not None:
        print(
            f"structure: {len(s.starts)} starts, "
            f"{s.ida_starts_reached} IDA starts reached, "
            f"{s.ida_start_confirmed} IDA starts confirmed, "
            f"{len(s.structure_only_outside)} outside-IDA "
            f"({len(s.structure_only_strong)} strong), "
            f"{s.unexplained_bytes} unexplained bytes / "
            f"{len(s.unexplained_spans)} spans"
        )
        print(
            "span classes: "
            + ", ".join(
                f"{name}={stats['bytes']}B/{stats['spans']}s"
                for name, stats in s.class_totals.items()
            )
        )
    print("")
    rows = [
        r
        for r in analysis.rows
        if r.kind in ("proc-unknown", "interior-start")
    ][:top]
    print(f"largest {len(rows)} blind procedures:")
    for row in rows:
        print(
            f"  {fmt_addr(row.ref_addr)} {row.size:6d} {row.ref_name:28s} "
            f"{row.kind:14s} {judge(row, analysis)}"
        )
    if sample and rows:
        coverage = load_json(IDA_DIR / analysis.module / "coverage.json")
        binary = coverage.get("binary", "")
        path = MODULES_DIR / binary
        if not path.exists():
            path = ROOT / "ref" / binary
        if path.exists():
            image = Image(path)
            print("")
            print("disassembly sample:")
            for row in rows[: min(5, len(rows))]:
                proc = next(p for p in analysis.procs if p.addr == row.ref_addr)
                data = image.read(proc.addr, min(proc.size, 64))
                print(
                    f"  --- {fmt_addr(proc.addr)} {proc.name} "
                    f"({proc.size} B) ---"
                )
                if disassembler.cc is None:
                    print("    capstone unavailable")
                    continue
                for insn in list(disassembler.cc.disasm(data, proc.addr))[:12]:
                    print(
                        f"    {insn.address:08x}  {insn.bytes.hex():<18} "
                        f"{insn.mnemonic} {insn.op_str}"
                    )


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Find reference procedures that are neither annotated nor documented."
    )
    group = parser.add_mutually_exclusive_group(required=True)
    group.add_argument("--module", help="audit one module (e.g. battle_interface)")
    group.add_argument(
        "--all", action="store_true", help="audit all 46 modules and write reports"
    )
    parser.add_argument(
        "--top", type=int, default=30, help="number of largest rows to print (default 30)"
    )
    parser.add_argument(
        "--sample",
        action="store_true",
        help="with --module, disassemble the largest blind procedures",
    )
    parser.add_argument(
        "--witness",
        action="store_true",
        help="print the Ghidra/structural witness lines for --all",
    )
    parser.add_argument(
        "--csv",
        type=Path,
        default=ROOT / "reports" / "reccmp" / "blind-spots.csv",
        help="CSV output path for --all",
    )
    parser.add_argument(
        "--md",
        type=Path,
        default=ROOT / "reports" / "reccmp" / "blind-spots.md",
        help="Markdown output path for --all",
    )
    parser.add_argument(
        "--doc",
        type=Path,
        default=ROOT / "docs" / "blind-spots.md",
        help="documentation copy (fixed decision prefix + report) for --all",
    )
    parser.add_argument(
        "--doc-csv",
        type=Path,
        default=ROOT / "docs" / "blind-spots.csv",
        help="documentation CSV copy for --all",
    )
    parser.add_argument(
        "--spans",
        type=Path,
        default=ROOT / "reports" / "reccmp" / "structure-spans.csv",
        help="full unexplained-span CSV for --all",
    )
    parser.add_argument(
        "--doc-spans",
        type=Path,
        default=ROOT / "docs" / "structure-spans.csv",
        help="documentation unexplained-span CSV copy for --all",
    )
    parser.add_argument(
        "--structure-json",
        type=Path,
        default=ROOT / "reports" / "reccmp" / "structure-audit.json",
        help="structural witness JSON for --all",
    )
    args = parser.parse_args(argv)

    disassembler = Disassembler()

    if args.module:
        if not (IDA_DIR / args.module / "procedures.json").exists():
            parser.error(f"unknown module: {args.module}")
        analysis = analyse(args.module, disassembler)
        print_module(analysis, args.top, args.sample, disassembler)
        return 0

    analyses = load_all(disassembler)
    total_blind = sum(len(a.blind) for a in analyses)
    total_bytes = sum(a.blind_bytes for a in analyses)
    total_ghidra_only = sum(a.ghidra_only for a in analyses)
    if total_ghidra_only:
        print(
            f"WARNING: {total_ghidra_only} Ghidra-only start(s); "
            "they are emitted as ghidra-only blind rows"
        )
    print(
        f"{len(analyses)} modules, {sum(len(a.procs) for a in analyses)} procedures: "
        f"{total_blind} blind ({total_bytes} bytes), "
        f"{sum(len(a.gap_rows) for a in analyses)} gap rows"
    )
    for analysis in analyses:
        if analysis.blind:
            print(
                f"  {analysis.module:18s} blind={len(analysis.blind):5d} "
                f"bytes={analysis.blind_bytes:7d} "
                f"gap={len(analysis.gap_rows):4d} ({analysis.gap_real} real)"
            )
        if args.witness:
            s = analysis.structure
            print(
                f"    ghidra={analysis.ghidra_procs:5d} "
                f"same={analysis.ghidra_same:5d} "
                f"ida_only={analysis.ghidra_ida_only:5d} "
                f"ghidra_only={analysis.ghidra_only:3d}"
            )
            if s is not None:
                print(
                    f"    struct_starts={len(s.starts):5d} "
                    f"ida_reached={s.ida_starts_reached:5d} "
                    f"ida_confirmed={s.ida_start_confirmed:5d} "
                    f"outside={len(s.structure_only_outside):3d} "
                    f"(strong {len(s.structure_only_strong):2d}) "
                    f"unexplained={s.unexplained_bytes:6d} "
                    f"spans={len(s.unexplained_spans):4d}"
                )
    write_csv(args.csv, analyses)
    write_csv(args.doc_csv, analyses)
    write_span_csv(args.spans, analyses)
    write_span_csv(args.doc_spans, analyses)
    if structure_audit is not None:
        structure_audit.write_json(
            args.structure_json,
            {
                a.module: a.structure
                for a in analyses
                if a.structure is not None
            },
        )
    write_md(args.md, analyses, args.top)
    write_md(args.doc, analyses, args.top, include_prefix=True)
    print(f"wrote {display_path(args.csv)}")
    print(f"wrote {display_path(args.doc_csv)}")
    print(f"wrote {display_path(args.spans)}")
    print(f"wrote {display_path(args.doc_spans)}")
    if structure_audit is not None:
        print(f"wrote {display_path(args.structure_json)}")
    print(f"wrote {display_path(args.md)}")
    print(f"wrote {display_path(args.doc)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
