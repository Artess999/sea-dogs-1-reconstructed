#!/usr/bin/env python3
"""Neutral structural witness for the blind-spot audit.

This script derives function starts and code coverage from the PE file alone:
entry point, exports, base relocations, code pointers in `.rdata` (vtable slots
and RTTI arrays), function pointers stored in `.data` (and `.data*` siblings),
code addresses built as instruction immediates or memory displacements, and
direct call/jmp targets found while recursively decoding with capstone.  No IDA
or Ghidra data is used to choose a start.

Data-section and immediate pointers are filtered before they become starts: the
target must decode, must not already lie in a walked body, must not be a
jump thunk, and must look like a function entry (prologue/push body) or be a
member of a pointer table whose target decodes as a short body ending in
`ret`/`jmp`.  Arbitrary data words are filtered by these plausibility gates,
but the pointer-table short-body rule is heuristic, not a proof.

Run:

    .venv-reccmp/Scripts/python.exe tools/recon/structure_audit.py --module ENGINE
    .venv-reccmp/Scripts/python.exe tools/recon/structure_audit.py --all \
        --json reports/reccmp/structure-audit.json

The JSON output is consumed by ``tools/recon/blindspots.py --all`` so the
Markdown/CSV reports can show the structural columns and unexplained spans.
Every unexplained span is classified as padding, referenced data, code, or
unclassified from its own bytes/references; code-span starts join the
structural start set.  New start sources are recorded in ``start_sources`` and
``seed_counts`` (``"data"`` and ``"imm"``).  ``seed_counts`` counts accepted
``enqueue()`` attempts/edges, not unique starts (duplicates and already-covered
targets are included); ``starts``/``start_sources`` are the unique-seed
columns.
"""

from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
import tempfile
from collections import Counter, deque
from dataclasses import dataclass, field
from pathlib import Path

try:
    import pefile
except ImportError:  # pragma: no cover
    pefile = None

try:
    from capstone import CS_ARCH_X86, CS_GRP_JUMP, CS_MODE_32, Cs
    from capstone.x86 import X86_OP_IMM, X86_OP_MEM
except ImportError:  # pragma: no cover
    Cs = None
    CS_GRP_JUMP = 1
    X86_OP_IMM = 1
    X86_OP_MEM = 3

ROOT = Path(__file__).resolve().parents[2]
IDA_DIR = ROOT / "ref" / "rea" / "ida"
GHIDRA_DIR = ROOT / "ref" / "rea" / "ghidra"
MODULES_DIR = ROOT / "ref" / "Modules"

IMAGE_SCN_MEM_EXECUTE = 0x20000000
RELOC_HIGHLOW = 3
# Instructions that end a linear decode; a candidate entry may not start here.
TERMINAL_MNEMONICS = frozenset(
    ("ret", "retf", "iret", "iretd", "int3", "ud2", "hlt")
)

RTTI_RE = re.compile(rb"\.\?A[VU][^\x00]{1,240}")

PAD_PATTERNS = (
    b"\x90",
    b"\xcc",
    b"\x00",
    b"\x66\x90",
    b"\x8b\xff",
    b"\x8d\x76\x00",
    b"\x8d\xa4\x24\x00\x00\x00\x00",
    b"\x8d\xb4\x26\x00\x00\x00\x00",
    b"\x8d\xbf\x00\x00\x00\x00",
    b"\x8d\xb6\x00\x00\x00\x00",
)

CVDUMP = ROOT / ".venv-reccmp" / "Scripts" / "reccmp-cvdump.exe"
GPROC_RE = re.compile(
    r"S_(?:G|L)PROC32: \[(\d+):([0-9A-Fa-f]+)\], Cb: ([0-9A-Fa-f]+), "
    r"Type:\s+0x[0-9A-Fa-f]+, (.*)"
)


def find_our_pdb(module: str) -> Path | None:
    candidates: list[Path] = []
    for directory in ROOT.glob("k3_source/*"):
        if not directory.is_dir():
            continue
        for config in ("Release", "Debug"):
            candidates.extend((directory / config).glob("*.pdb"))
    matched = [
        path
        for path in candidates
        if path.stem.lower() == module.lower() and path.name.lower() != "vc70.pdb"
    ]
    if matched:
        matched.sort(key=lambda p: (0 if "Release" in p.parts else 1, str(p)))
        return matched[0]
    analysis = ROOT / "k3_source" / "BUILD" / "reccmp" / module
    if analysis.is_dir():
        for pdb in analysis.glob("*.pdb"):
            return pdb
    return None


def find_our_base(module: str) -> int | None:
    candidates: list[Path] = []
    for directory in ROOT.glob("k3_source/*"):
        if not directory.is_dir():
            continue
        for config in ("Release", "Debug"):
            candidates.extend((directory / config).glob("*.map"))
    matched = [path for path in candidates if path.stem.lower() == module.lower()]
    if not matched:
        analysis = ROOT / "k3_source" / "BUILD" / "reccmp" / module
        if analysis.is_dir():
            matched = list(analysis.glob("*.map"))
    for path in matched:
        text = path.read_text(encoding="latin-1", errors="replace")
        match = re.search(r"Preferred load address is\s+([0-9A-Fa-f]+)", text)
        if match:
            return int(match.group(1), 16)
    return None


def load_our_functions(module: str, default_base: int) -> list[tuple[int, int, str]]:
    pdb = find_our_pdb(module)
    if pdb is None or not CVDUMP.exists():
        return []
    cache = Path(tempfile.gettempdir()) / "blindspots_pdb" / f"{module}.txt"
    cache.parent.mkdir(parents=True, exist_ok=True)
    if not cache.exists() or cache.stat().st_mtime < pdb.stat().st_mtime:
        subprocess.run(
            [str(CVDUMP), "-s", "-o", str(cache), str(pdb)],
            check=True,
            stdout=subprocess.DEVNULL,
            stderr=subprocess.DEVNULL,
        )
    base = find_our_base(module) or default_base
    functions: list[tuple[int, int, str]] = []
    for line in cache.read_text(encoding="latin-1", errors="replace").splitlines():
        match = GPROC_RE.search(line)
        if not match:
            continue
        section_index = int(match.group(1))
        if section_index != 1:
            continue
        start = base + int(match.group(2), 16)
        size = int(match.group(3), 16)
        if size:
            functions.append((start, start + size, match.group(4).strip()))
    return functions


@dataclass
class StructureResult:
    module: str
    binary: str
    text_bytes: int = 0
    instruction_bytes: int = 0
    padding_bytes: int = 0
    table_bytes: int = 0
    unexplained_bytes: int = 0
    unexplained_spans: list[tuple[int, int]] = field(default_factory=list)
    starts: list[int] = field(default_factory=list)
    start_sources: dict[int, str] = field(default_factory=dict)
    body_sizes: dict[int, int] = field(default_factory=dict)
    # Accepted enqueue attempts/edges per source, not unique starts.  Duplicate
    # pending targets and already-covered targets are counted; `starts` and
    # `start_sources` above are the unique-seed columns.
    seed_counts: dict[str, int] = field(default_factory=dict)
    instruction_starts: list[int] = field(default_factory=list)
    structure_only_exact: list[int] = field(default_factory=list)
    structure_only_outside: list[int] = field(default_factory=list)
    structure_only_strong: list[int] = field(default_factory=list)
    structure_only_weak: list[int] = field(default_factory=list)
    structure_only_extents: dict[int, int] = field(default_factory=dict)
    span_classes: list[dict] = field(default_factory=list)
    class_totals: dict[str, dict] = field(default_factory=dict)
    class_stats: dict[str, dict] = field(default_factory=dict)
    code_span_starts: list[int] = field(default_factory=list)
    ida_starts_reached: int = 0
    ida_start_confirmed: int = 0
    ghidra_starts_reached: int = 0
    rtti_classes: list[tuple[str, int]] = field(default_factory=list)
    rtti_unmarked: list[str] = field(default_factory=list)
    our_pdb: str = ""
    our_function_count: int = 0

    def to_json(self) -> dict:
        return {
            "module": self.module,
            "binary": self.binary,
            "text_bytes": self.text_bytes,
            "instruction_bytes": self.instruction_bytes,
            "padding_bytes": self.padding_bytes,
            "table_bytes": self.table_bytes,
            "unexplained_bytes": self.unexplained_bytes,
            "unexplained_spans": [
                {"start": f"0x{start:x}", "size": size}
                for start, size in self.unexplained_spans
            ],
            "starts": [f"0x{addr:x}" for addr in self.starts],
            "start_sources": {
                f"0x{addr:x}": source for addr, source in self.start_sources.items()
            },
            "body_sizes": {
                f"0x{addr:x}": size for addr, size in self.body_sizes.items()
            },
            # Accepted enqueue attempts/edges per source, not unique starts;
            # `starts`/`start_sources` are the unique-seed columns.
            "seed_counts": dict(self.seed_counts),
            "structure_only_exact": [
                f"0x{addr:x}" for addr in self.structure_only_exact
            ],
            "structure_only_outside": [
                f"0x{addr:x}" for addr in self.structure_only_outside
            ],
            "structure_only_strong": [
                f"0x{addr:x}" for addr in self.structure_only_strong
            ],
            "structure_only_weak": [
                f"0x{addr:x}" for addr in self.structure_only_weak
            ],
            "structure_only_extents": {
                f"0x{addr:x}": size
                for addr, size in self.structure_only_extents.items()
            },
            "span_classes": [
                {
                    "start": f"0x{item['start']:x}",
                    "size": item["size"],
                    "class": item["class"],
                    "evidence": item["evidence"],
                    "ida_class": item.get("ida_class", ""),
                    "our_function": item.get("our_function", ""),
                }
                for item in self.span_classes
            ],
            "class_totals": self.class_totals,
            "class_stats": self.class_stats,
            "code_span_starts": [
                f"0x{addr:x}" for addr in self.code_span_starts
            ],
            "ida_starts_reached": self.ida_starts_reached,
            "ida_start_confirmed": self.ida_start_confirmed,
            "ghidra_starts_reached": self.ghidra_starts_reached,
            "rtti_classes": [
                {"name": name, "address": f"0x{addr:x}"}
                for name, addr in self.rtti_classes
            ],
            "rtti_unmarked": self.rtti_unmarked,
            "our_pdb": self.our_pdb,
            "our_function_count": self.our_function_count,
        }


class Section:
    def __init__(self, pe, section):
        self.name = section.Name.rstrip(b"\x00").decode("latin1")
        self.start = pe.OPTIONAL_HEADER.ImageBase + section.VirtualAddress
        self.size = max(section.Misc_VirtualSize, section.SizeOfRawData)
        self.end = self.start + self.size
        self.raw = pe.get_data(section.VirtualAddress, section.SizeOfRawData)
        self.executable = bool(section.Characteristics & IMAGE_SCN_MEM_EXECUTE)

    def contains(self, addr: int) -> bool:
        return self.start <= addr < self.end

    def read(self, addr: int, size: int) -> bytes:
        if not self.contains(addr) or size <= 0:
            return b""
        offset = addr - self.start
        chunk = self.raw[offset : offset + size]
        if len(chunk) < size:
            chunk += b"\x00" * (size - len(chunk))
        return chunk


class StructureAuditor:
    def __init__(self, module: str):
        if pefile is None or Cs is None:
            raise RuntimeError("pefile and capstone are required")
        self.module = module
        coverage = json.loads(
            (IDA_DIR / module / "coverage.json").read_text(encoding="utf-8")
        )
        self.binary = coverage.get("binary", "")
        path = MODULES_DIR / self.binary
        if not path.exists():
            path = ROOT / "ref" / self.binary
        self.pe = pefile.PE(str(path))
        self.base = self.pe.OPTIONAL_HEADER.ImageBase
        self.sections = [Section(self.pe, s) for s in self.pe.sections]
        self.exec_sections = [s for s in self.sections if s.executable]
        self.rdata_sections = [s for s in self.sections if s.name == ".rdata"]
        self.text_start = min(s.start for s in self.exec_sections)
        self.text_end = max(s.end for s in self.exec_sections)
        self.state = bytearray(self.text_end - self.text_start)
        self.instruction_starts: set[int] = set()
        self.starts: set[int] = set()
        self.start_sources: dict[int, str] = {}
        self.body_sizes: dict[int, int] = {}
        self.body_ends: set[int] = set()
        self.references: set[int] = set()
        self.seed_counts: Counter[str] = Counter()
        self.pending: deque[tuple[int, str]] = deque()
        self.md = Cs(CS_ARCH_X86, CS_MODE_32)
        self.md.detail = True
        self.ida_procs = json.loads(
            (IDA_DIR / module / "procedures.json").read_text(encoding="utf-8")
        )
        self.ida_starts = {int(p["addr"], 16) for p in self.ida_procs}
        self.ida_intervals = [
            (int(p["addr"], 16), int(p["addr"], 16) + int(p["size"]))
            for p in self.ida_procs
        ]
        ghidra_path = GHIDRA_DIR / module / "procedures.json"
        self.ghidra_starts = (
            {int(p["addr"], 16) for p in json.loads(ghidra_path.read_text(encoding="utf-8"))}
            if ghidra_path.exists()
            else set()
        )
        self.our_functions = load_our_functions(module, self.base)
        self.our_pdb = ""
        pdb = find_our_pdb(module)
        if pdb is not None:
            self.our_pdb = str(pdb.relative_to(ROOT)).replace("\\", "/")

    # -- address helpers -------------------------------------------------

    def section_for(self, addr: int) -> Section | None:
        return next((s for s in self.exec_sections if s.contains(addr)), None)

    def in_text(self, addr: int) -> bool:
        return self.section_for(addr) is not None

    def in_any_section(self, addr: int) -> bool:
        return any(section.contains(addr) for section in self.sections)

    def read(self, addr: int, size: int) -> bytes:
        section = self.section_for(addr)
        return section.read(addr, size) if section else b""

    def state_offset(self, addr: int) -> int:
        return addr - self.text_start

    def mark(self, addr: int, size: int, value: int) -> bool:
        if size <= 0 or not self.in_text(addr):
            return False
        offset = self.state_offset(addr)
        if offset < 0 or offset + size > len(self.state):
            return False
        if any(self.state[offset : offset + size]):
            return False
        self.state[offset : offset + size] = bytes([value]) * size
        return True

    def enqueue(self, addr: int | None, source: str) -> None:
        if addr and self.in_text(addr):
            self.references.add(addr)
            self.pending.append((addr, source))
            self.seed_counts[source] += 1

    def is_covered(self, addr: int) -> bool:
        """True when the address is already inside a walked/table/padding run."""
        if not self.in_text(addr):
            return True
        offset = self.state_offset(addr)
        return offset < 0 or offset >= len(self.state) or self.state[offset] != 0

    def _first_insn(self, address: int):
        return next(self.md.disasm(self.read(address, 16), address), None)

    def _is_pointer_table_cell(self, section: Section, offset: int) -> bool:
        """Best-effort test whether a dword cell sits in a pointer table.

        A run where at least 70% of the aligned dwords resolve into any PE
        section is treated as a table of pointers (function/callback table).
        """
        start = max(0, offset - 32)
        start -= start % 4
        window = section.raw[start : offset + 36]
        hits, total = self.pointer_table_score(window)
        return total >= 3 and hits >= max(3, int(0.7 * total))

    def _decodes_to_body(self, address: int, limit: int = 256) -> bool:
        """A short linear decode that reaches a terminal instruction.

        The body must end in `ret`/`jmp` within ``limit`` bytes.  Zero bytes are
        rejected at every instruction boundary so a zero-filled `.text` gap
        cannot be mistaken for a four-instruction body.
        """
        pc = address
        count = 0
        end = address + limit
        while pc < end:
            if self.read(pc, 1) == b"\x00":
                return False
            insn = self._first_insn(pc)
            if insn is None or insn.size <= 0:
                return False
            count += 1
            if insn.mnemonic in TERMINAL_MNEMONICS or insn.mnemonic == "jmp":
                return count >= 2
            pc += insn.size
        return False

    def plausible_start(
        self,
        address: int,
        source: str,
        table_section: Section | None = None,
        table_offset: int | None = None,
    ) -> int | None:
        """Return the normalized entry address when a pointer is code-like.

        ``source`` is ``"data"`` for a pointer stored in a `.data` section or
        ``"imm"`` for an address built in code.  Already-walked bodies, terminal
        starts and jump thunks are rejected; everything else must pass the
        existing prologue/push-body confidence test.  A `.data` cell that is
        part of a pointer table may also accept a short body ending in
        `ret`/`jmp`, which covers callback entries without normal MSVC prologues.
        """
        start = self.normalize_start(address)
        if start is None or self.is_covered(start):
            return None
        first = self._first_insn(start)
        if first is None:
            return None
        if first.mnemonic in TERMINAL_MNEMONICS or first.mnemonic == "jmp":
            return None
        if self.classify_strength(start, source):
            return start
        if (
            source == "data"
            and table_section is not None
            and table_offset is not None
            and self._is_pointer_table_cell(table_section, table_offset)
            and self._decodes_to_body(start)
        ):
            return start
        return None

    def consider_code_pointer(
        self,
        address: int,
        source: str,
        table_section: Section | None = None,
        table_offset: int | None = None,
    ) -> None:
        """Enqueue an immediate/memory-displacement target if it looks like code."""
        start = self.plausible_start(address, source, table_section, table_offset)
        if start is not None:
            self.enqueue(start, source)

    # -- seeds -----------------------------------------------------------

    @staticmethod
    def direct_target(insn) -> int | None:
        if insn.operands and insn.operands[0].type == X86_OP_IMM:
            return insn.operands[0].imm & 0xFFFFFFFF
        return None

    @staticmethod
    def table_target(insn) -> int | None:
        if not insn.operands:
            return None
        operand = insn.operands[-1]
        if operand.type != X86_OP_MEM:
            return None
        mem = operand.mem
        if mem.scale == 4 and mem.disp and (mem.base == 0 or mem.index != 0):
            return mem.disp & 0xFFFFFFFF
        return None

    def add_seeds(self) -> None:
        entry = self.base + self.pe.OPTIONAL_HEADER.AddressOfEntryPoint
        self.enqueue(entry, "entry")

        if hasattr(self.pe, "DIRECTORY_ENTRY_EXPORT"):
            for symbol in self.pe.DIRECTORY_ENTRY_EXPORT.symbols:
                self.enqueue(self.base + symbol.address, "export")

        if hasattr(self.pe, "DIRECTORY_ENTRY_BASERELOC"):
            for block in self.pe.DIRECTORY_ENTRY_BASERELOC:
                for entry in block.entries:
                    if getattr(entry, "type", None) != RELOC_HIGHLOW:
                        continue
                    try:
                        raw = self.pe.get_data(entry.rva, 4)
                    except Exception:
                        continue
                    if len(raw) == 4:
                        value = int.from_bytes(raw, "little")
                        if self.in_text(value):
                            self.enqueue(value, "reloc")

        for section in self.rdata_sections:
            raw = section.raw
            for offset in range(0, len(raw) - 3, 4):
                value = int.from_bytes(raw[offset : offset + 4], "little")
                if self.in_text(value):
                    self.enqueue(value, "rdata")

        # `.data` (and `.data1`-style siblings) hold callbacks and function
        # pointer tables.  Keep every in-text value as classification evidence;
        # `seed_data_pointers` later promotes code-like ones to starts.
        for section in self.sections:
            if section.executable or section.name == ".rdata":
                continue
            raw = section.raw
            for offset in range(0, len(raw) - 3, 4):
                value = int.from_bytes(raw[offset : offset + 4], "little")
                if self.in_text(value):
                    self.references.add(value)

    def seed_data_pointers(self) -> None:
        """Promote code-like `.data` pointers into uncovered `.text` to starts.

        Runs after the first flow walk so a pointer that lands inside an
        already-walked body is skipped.  Section order and offset order keep the
        scan deterministic.
        """
        for section in self.sections:
            if section.executable or not section.name.startswith(".data"):
                continue
            raw = section.raw
            for offset in range(0, len(raw) - 3, 4):
                value = int.from_bytes(raw[offset : offset + 4], "little")
                if not self.in_text(value):
                    continue
                self.consider_code_pointer(
                    value, "data", table_section=section, table_offset=offset
                )

    # -- decoding --------------------------------------------------------

    def parse_table(self, address: int) -> None:
        section = self.section_for(address)
        data_section = section or next(
            (s for s in self.rdata_sections if s.contains(address)), None
        )
        if data_section is None:
            return
        for index in range(1024):
            entry_addr = address + 4 * index
            raw = data_section.read(entry_addr, 4)
            if len(raw) != 4:
                break
            value = int.from_bytes(raw, "little")
            if not self.in_text(value):
                break
            if self.in_text(entry_addr):
                self.mark(entry_addr, 4, 3)
            self.enqueue(value, "table")

    def normalize_start(self, address: int) -> int | None:
        """Skip leading 0xCC/0x90 fill so a pointer to padding lands on code."""
        if not self.in_text(address):
            return None
        for _ in range(32):
            raw = self.read(address, 1)
            if raw and raw[0] in (0xCC, 0x90):
                address += 1
                continue
            break
        return address if self.in_text(address) else None

    def classify_strength(self, address: int, source: str) -> bool:
        """Neutral plausibility: entry/export/prologue or a call-flow shape."""
        if source in ("entry", "export"):
            return True
        raw = self.read(address, 128)
        insns = list(self.md.disasm(raw, address))
        if not insns:
            return False
        first = insns[0]
        prologue = False
        if first.mnemonic == "push" and first.op_str == "ebp":
            if len(insns) > 1 and insns[1].mnemonic == "mov" and "ebp, esp" in insns[1].op_str:
                prologue = True
        if first.mnemonic == "sub" and first.op_str.startswith("esp"):
            prologue = True
        if first.mnemonic == "add" and (
            first.op_str.startswith("esp, -") or first.op_str.startswith("esp, 0xffffff")
        ):
            prologue = True
        if "fs:[0]" in first.op_str:
            prologue = True
        if first.mnemonic == "mov" and first.op_str == "edi, edi":
            if len(insns) > 2 and insns[1].mnemonic == "push":
                prologue = True
        if prologue:
            return True
        # Tail-call thunks from code flow are function starts; a relocation or
        # .rdata pointer to a 2-byte jmp is often a jump-table entry.
        if first.mnemonic == "jmp":
            return source in ("entry", "export", "flow", "table")
        # Relocation and .rdata pointers are usually code labels; require a
        # real prologue or a thunk above, not just any push nearby.
        if source in ("reloc", "rdata"):
            return False
        # Direct call/jmp flow: a two-push entry or push followed by a
        # mov/sub/call is the normal MSVC shape.
        if first.mnemonic == "push":
            if len(insns) > 1 and insns[1].mnemonic == "push":
                return True
            if any(insn.mnemonic in ("mov", "sub", "call") for insn in insns[1:5]):
                return True
        return False

    def walk(self, start: int, source: str) -> None:
        start = self.normalize_start(start)
        if start is None:
            return
        if self.state[self.state_offset(start)] != 0:
            return
        # A start is only recorded when at least one instruction decodes.
        first = next(self.md.disasm(self.read(start, 16), start), None)
        if first is None:
            return
        self.starts.add(start)
        self.start_sources.setdefault(start, source)

        pc = start
        last_end = start
        for _ in range(50000):
            if not self.in_text(pc):
                break
            offset = self.state_offset(pc)
            if offset < 0 or offset >= len(self.state) or self.state[offset] != 0:
                break
            data = self.read(pc, 16)
            insn = next(self.md.disasm(data, pc), None)
            if insn is None:
                break
            size = insn.size
            if size <= 0 or not self.mark(pc, size, 1):
                break
            self.instruction_starts.add(pc)
            last_end = pc + size
            mnemonic = insn.mnemonic
            is_branch = mnemonic in ("call", "jmp") or bool(
                insn.group(CS_GRP_JUMP)
            )
            direct = self.direct_target(insn) if is_branch else None
            for index, operand in enumerate(insn.operands):
                if operand.type == X86_OP_IMM:
                    value = operand.imm & 0xFFFFFFFF
                elif operand.type == X86_OP_MEM:
                    value = operand.mem.disp & 0xFFFFFFFF
                    if not value:
                        continue
                else:
                    continue
                if not self.in_text(value):
                    continue
                self.references.add(value)
                # Direct call/jmp targets are enqueued as `flow` below; every
                # other in-text immediate or displacement is a pointer built in
                # code (the GTA `lui`/`addiu` analogue).
                if index == 0 and direct is not None and value == direct:
                    continue
                self.consider_code_pointer(value, "imm")

            if mnemonic in TERMINAL_MNEMONICS:
                break

            if mnemonic == "call":
                target = self.direct_target(insn)
                if target:
                    self.enqueue(target, "flow")
                table = self.table_target(insn)
                if table:
                    self.parse_table(table)
            elif mnemonic == "jmp":
                target = self.direct_target(insn)
                if target:
                    self.enqueue(target, "flow")
                table = self.table_target(insn)
                if table:
                    self.parse_table(table)
                break
            elif insn.group(CS_GRP_JUMP):
                target = self.direct_target(insn)
                if target:
                    self.enqueue(target, "flow")
            else:
                table = self.table_target(insn)
                if table:
                    next_insn = next(self.md.disasm(self.read(pc + size, 16), pc + size), None)
                    if (
                        next_insn
                        and next_insn.mnemonic in ("jmp", "call")
                        and next_insn.operands
                        and next_insn.operands[0].type != X86_OP_IMM
                    ):
                        self.parse_table(table)
            pc += size

        if last_end > start:
            self.body_sizes[start] = last_end - start
            self.body_ends.add(last_end)

    def is_padding_data(self, data: bytes) -> bool:
        offset = 0
        while offset < len(data):
            for pattern in PAD_PATTERNS:
                if data.startswith(pattern, offset):
                    offset += len(pattern)
                    break
            else:
                return False
        return True

    def pointer_table_score(self, data: bytes) -> tuple[int, int]:
        best = (0, 0)
        for align in range(4):
            values = [
                int.from_bytes(data[i : i + 4], "little")
                for i in range(align, len(data) - 3, 4)
            ]
            if len(values) < 3:
                continue
            hits = sum(1 for value in values if self.in_any_section(value))
            if hits > best[0]:
                best = (hits, len(values))
        return best

    @staticmethod
    def ascii_score(data: bytes) -> tuple[int, int]:
        if not data:
            return 0, 0
        good = sum(1 for byte in data if byte == 0 or 0x20 <= byte < 0x7F)
        return good, len(data)

    def linear_extent(self, address: int, limit: int = 4096) -> int:
        """Reachable extent, following branch targets after early ret/jmp arms."""
        if not self.in_text(address):
            return 0
        region_end = min(self.text_end, address + limit)
        pending = [address]
        visited: set[int] = set()
        low = address
        high = address

        def in_region(candidate: int) -> bool:
            return (
                address <= candidate < region_end
                and self.in_text(candidate)
            )

        def table_entries(table: int) -> list[int]:
            entries = []
            section = self.section_for(table) or next(
                (s for s in self.rdata_sections if s.contains(table)), None
            )
            if section is None:
                return entries
            for index in range(256):
                raw = section.read(table + 4 * index, 4)
                if len(raw) != 4:
                    break
                value = int.from_bytes(raw, "little")
                if not in_region(value):
                    break
                entries.append(value)
            return entries

        while pending:
            pc = pending.pop()
            while in_region(pc) and pc not in visited:
                insn = next(self.md.disasm(self.read(pc, 16), pc), None)
                if insn is None:
                    break
                visited.add(pc)
                low = min(low, pc)
                high = max(high, pc + insn.size)
                mnemonic = insn.mnemonic
                if mnemonic in ("ret", "retf", "iret", "iretd", "int3", "ud2", "hlt"):
                    break
                if mnemonic == "call":
                    table = self.table_target(insn)
                    if table:
                        pending.extend(table_entries(table))
                elif mnemonic == "jmp":
                    target = self.direct_target(insn)
                    if target and in_region(target):
                        pending.append(target)
                    table = self.table_target(insn)
                    if table:
                        pending.extend(table_entries(table))
                    break
                elif insn.group(CS_GRP_JUMP):
                    target = self.direct_target(insn)
                    if target and in_region(target):
                        pending.append(target)
                else:
                    table = self.table_target(insn)
                    if table:
                        next_insn = next(
                            self.md.disasm(self.read(pc + insn.size, 16), pc + insn.size),
                            None,
                        )
                        if (
                            next_insn
                            and next_insn.mnemonic in ("jmp", "call")
                            and next_insn.operands
                            and next_insn.operands[0].type != X86_OP_IMM
                        ):
                            pending.extend(table_entries(table))
                pc += insn.size

        return high - low if high > low else 0

    def classify_ida_span(self, start: int, size: int) -> str:
        for proc_start, proc_end in self.ida_intervals:
            if proc_start <= start < proc_end:
                return "inside" if start + size <= proc_end else "undersized"
        for proc_start, proc_end in self.ida_intervals:
            if 0 <= start - proc_end <= 16:
                return "undersized"
        return "outside"

    def our_function_for(self, start: int, size: int) -> str:
        for our_start, our_end, name in self.our_functions:
            if our_start <= start and start + size <= our_end:
                return name
        return ""

    def is_prologue_span(self, start: int) -> bool:
        insns = list(self.md.disasm(self.read(start, 16), start))
        if not insns:
            return False
        first = insns[0]
        if first.mnemonic == "push" and first.op_str == "ebp":
            if len(insns) > 1 and insns[1].mnemonic == "mov" and "ebp, esp" in insns[1].op_str:
                return True
        if first.mnemonic == "sub" and first.op_str.startswith("esp"):
            return True
        if first.mnemonic == "add" and (
            first.op_str.startswith("esp, -") or first.op_str.startswith("esp, 0xffffff")
        ):
            return True
        if first.mnemonic == "push":
            if len(insns) > 1 and insns[1].mnemonic == "push":
                return True
            if any(insn.mnemonic == "sub" and insn.op_str.startswith("esp") for insn in insns[1:4]):
                return True
        if first.mnemonic == "mov" and first.op_str == "edi, edi":
            return len(insns) > 2 and insns[1].mnemonic == "push"
        return False

    def has_full_ret(self, start: int, size: int) -> bool:
        pc = start
        end = start + size
        for _ in range(4096):
            if pc >= end:
                return False
            insn = next(self.md.disasm(self.read(pc, 16), pc), None)
            if insn is None or pc + insn.size > end:
                return False
            if insn.mnemonic in ("ret", "retf"):
                return True
            if insn.mnemonic in ("int3", "ud2", "hlt"):
                return False
            pc += insn.size
        return False

    @staticmethod
    def entropy(histogram: list[int]) -> float:
        total = sum(histogram)
        if not total:
            return 0.0
        import math

        return -sum(
            (count / total) * math.log2(count / total)
            for count in histogram
            if count
        )

    def classify_span(self, start: int, size: int) -> tuple[str, str]:
        data = self.read(start, size)
        if self.is_padding_data(data):
            return "padding", "0xCC/0x90/0x00 or known NOP fill"
        first = next(self.md.disasm(data[:16], start), None)
        if first is None:
            return "unclassified", "no instruction decodes from the span start"
        plausible = self.classify_strength(start, "flow")
        if start in self.starts or (
            plausible and (start in self.references or start in self.body_ends)
        ):
            return "code", "plausible prologue and reachable from a body/target"
        if start in self.references:
            return "data", "span start is an absolute code/data reference"
        hits, total = self.pointer_table_score(data)
        if total >= 3 and hits >= max(3, int(0.7 * total)):
            return "data", f"pointer-table-like ({hits}/{total} dwords in sections)"
        good, total = self.ascii_score(data)
        if total >= 4 and good >= int(0.8 * total) and start in self.references:
            return "data", "ASCII/string-pool bytes referenced by code"
        if start in self.body_ends and size <= 64:
            return "padding", "gap immediately after a walked body"
        return "unclassified", "no reference, table, string or prologue evidence"

    def drain(self) -> None:
        """Walk every queued start until the queue is empty (bounded)."""
        safety = 0
        while self.pending:
            address, source = self.pending.popleft()
            self.walk(address, source)
            safety += 1
            if safety > 500000:
                break

    def run(self) -> StructureResult:
        self.add_seeds()
        self.drain()
        # `.data` function pointers are scanned only after the first flow walk
        # so pointers into already-walked bodies are skipped.  Walking new
        # starts may discover more code-built pointers; drain again.
        self.seed_data_pointers()
        self.drain()

        # Padding runs: only unclaimed 0xCC/0x90 bytes.
        for section in self.exec_sections:
            offset = section.start - self.text_start
            raw = section.raw
            for index in range(section.size):
                state_index = offset + index
                byte = raw[index] if index < len(raw) else 0
                if (
                    0 <= state_index < len(self.state)
                    and self.state[state_index] == 0
                    and byte in (0xCC, 0x90)
                ):
                    self.state[state_index] = 2

        instruction_bytes = self.state.count(1)
        padding_bytes = self.state.count(2)
        table_bytes = self.state.count(3)
        unexplained_bytes = self.state.count(0)

        spans: list[tuple[int, int]] = []
        for section in self.exec_sections:
            base_offset = section.start - self.text_start
            index = 0
            while index < section.size:
                state_index = base_offset + index
                if 0 <= state_index < len(self.state) and self.state[state_index] == 0:
                    end = index
                    while (
                        end < section.size
                        and 0 <= base_offset + end < len(self.state)
                        and self.state[base_offset + end] == 0
                    ):
                        end += 1
                    if end - index >= 1:
                        spans.append((section.start + index, end - index))
                    index = end
                else:
                    index += 1

        span_classes: list[dict] = []
        class_totals = {
            name: {"bytes": 0, "spans": 0}
            for name in ("padding", "data", "code", "unclassified")
        }
        class_hist = {name: [0] * 256 for name in class_totals}
        class_prologue = {name: 0 for name in class_totals}
        class_ret = {name: 0 for name in class_totals}
        code_span_starts: list[int] = []
        for start, size in spans:
            category, evidence = self.classify_span(start, size)
            span_classes.append(
                {
                    "start": start,
                    "size": size,
                    "class": category,
                    "evidence": evidence,
                    "ida_class": self.classify_ida_span(start, size),
                    "our_function": self.our_function_for(start, size),
                }
            )
            class_totals[category]["bytes"] += size
            class_totals[category]["spans"] += 1
            for byte in self.read(start, size):
                class_hist[category][byte] += 1
            if self.is_prologue_span(start):
                class_prologue[category] += 1
            if self.has_full_ret(start, size):
                class_ret[category] += 1
            if category == "code":
                code_span_starts.append(start)
                self.starts.add(start)
                self.start_sources.setdefault(start, "code-span")
                self.body_sizes.setdefault(start, self.linear_extent(start))

        class_stats = {}
        for name in class_totals:
            hist = class_hist[name]
            total = sum(hist)
            class_stats[name] = {
                "bytes": total,
                "spans": class_totals[name]["spans"],
                "cc": hist[0xCC],
                "90": hist[0x90],
                "00": hist[0x00],
                "other": total - hist[0xCC] - hist[0x90] - hist[0x00],
                "entropy": round(self.entropy(hist), 4),
                "prologue_spans": class_prologue[name],
                "ret_spans": class_ret[name],
                "histogram": hist,
            }

        structure_only_exact = sorted(self.starts - self.ida_starts)
        structure_only_outside = sorted(
            address
            for address in structure_only_exact
            if not any(start <= address < end for start, end in self.ida_intervals)
        )
        structure_only_strong = sorted(
            address
            for address in structure_only_outside
            if self.classify_strength(
                address, self.start_sources.get(address, "flow")
            )
        )
        structure_only_weak = sorted(
            set(structure_only_outside) - set(structure_only_strong)
        )
        structure_only_extents = {
            address: self.linear_extent(address)
            for address in structure_only_outside
        }
        ida_reached = sum(1 for address in self.ida_starts if address in self.instruction_starts)
        ida_confirmed = sum(1 for address in self.ida_starts if address in self.starts)
        ghidra_reached = sum(
            1 for address in self.ghidra_starts if address in self.instruction_starts
        )

        rtti_classes, rtti_unmarked = self.scan_rtti()

        return StructureResult(
            module=self.module,
            binary=self.binary,
            text_bytes=sum(s.size for s in self.exec_sections),
            instruction_bytes=instruction_bytes,
            padding_bytes=padding_bytes,
            table_bytes=table_bytes,
            unexplained_bytes=unexplained_bytes,
            unexplained_spans=spans,
            starts=sorted(self.starts),
            start_sources=self.start_sources,
            body_sizes=self.body_sizes,
            seed_counts=dict(self.seed_counts),
            instruction_starts=sorted(self.instruction_starts),
            structure_only_exact=structure_only_exact,
            structure_only_outside=structure_only_outside,
            structure_only_strong=structure_only_strong,
            structure_only_weak=structure_only_weak,
            structure_only_extents=structure_only_extents,
            span_classes=span_classes,
            class_totals=class_totals,
            class_stats=class_stats,
            code_span_starts=code_span_starts,
            ida_starts_reached=ida_reached,
            ida_start_confirmed=ida_confirmed,
            ghidra_starts_reached=ghidra_reached,
            rtti_classes=rtti_classes,
            rtti_unmarked=rtti_unmarked,
            our_pdb=self.our_pdb,
            our_function_count=len(self.our_functions),
        )

    # -- optional RTTI/class witness -------------------------------------

    def scan_rtti(self) -> tuple[list[tuple[str, int]], list[str]]:
        catalogue = (ROOT / "reccmp" / "annotations" / f"{self.module}.cpp").read_text(
            encoding="cp1251", errors="replace"
        )
        catalogue_lower = catalogue.lower()
        found: dict[str, int] = {}
        for section in self.sections:
            if section.executable:
                continue
            raw = section.raw
            for match in RTTI_RE.finditer(raw):
                start = section.start + match.start()
                text = match.group(0).decode("latin1", errors="ignore")
                text = text.split("\x00", 1)[0]
                if "@@" not in text:
                    continue
                name = text[4:].split("@@", 1)[0]
                if not name or name.startswith("?$"):
                    continue
                found.setdefault(name, start)
        classes = sorted(found.items())
        unmarked = sorted(
            name for name in found if name.lower() not in catalogue_lower
        )
        return classes, unmarked


def audit_module(module: str) -> StructureResult:
    return StructureAuditor(module).run()


def audit_all() -> dict[str, StructureResult]:
    modules = sorted(
        path.name
        for path in IDA_DIR.iterdir()
        if path.is_dir() and (path / "procedures.json").exists()
    )
    return {module: audit_module(module) for module in modules}


def write_json(path: Path, results: dict[str, StructureResult]) -> None:
    payload = {
        "version": 1,
        "modules": {module: result.to_json() for module, result in results.items()},
    }
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(payload, indent=2), encoding="utf-8")


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="Neutral PE structural witness")
    group = parser.add_mutually_exclusive_group(required=True)
    group.add_argument("--module", help="audit one module")
    group.add_argument("--all", action="store_true", help="audit all modules")
    parser.add_argument(
        "--json",
        type=Path,
        default=ROOT / "reports" / "reccmp" / "structure-audit.json",
        help="JSON cache path",
    )
    args = parser.parse_args(argv)

    if args.module:
        result = audit_module(args.module)
        print(json.dumps(result.to_json(), indent=2))
        return 0

    results = audit_all()
    write_json(args.json, results)
    print(
        f"{len(results)} modules, {sum(r.text_bytes for r in results.values())} text bytes, "
        f"{sum(r.unexplained_bytes for r in results.values())} unexplained, "
        f"{sum(len(r.structure_only_outside) for r in results.values())} structure-only starts outside IDA"
    )
    print(f"wrote {args.json}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
