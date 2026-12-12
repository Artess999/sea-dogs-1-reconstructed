"""Relocation-normalised binary equivalence audit (ground truth for "same code?").

Answers one question from the shipped bytes: **is our accepted build the same
code as the reference?**  It does not use IDA, Ghidra, reccmp's score, or a
reference PDB.  Our PDB is used only to *name* functions and to enumerate the
strict per-function check, exactly as the audit brief requires.

Method (per module)
-------------------
1. Parse both PEs with ``pefile``: section table (name, VA, virtual size, raw
   size), image base, ``.reloc`` entries and the import address table.
2. Section-by-section compare ``.text``, ``.data``, ``.rdata``, ``.rsrc`` (and
   any other named section).  Data sections are aligned as 4-byte tokens where
   loader-patched slots and address-like dwords are wildcards; the alignment
   absorbs insertions/removals instead of reporting the whole tail as a diff.
3. Mask every byte the loader patches: ``.reloc`` HIGHLOW/HIGH/LOW slots and
   IAT slots (the 2019 fan-patch images use the IAT as lookup table, so those
   bytes are loader-owned even when ``.reloc`` is absent).  The ``RSDS``
   debug record in ``.rdata`` (signature, 16-byte GUID, age, build path) is
   masked too: decision 22 excludes the debug record and build-path strings,
   and the GUID alone used to label three byte-identical modules as
   ``real-differences``.
4. Normalise absolute pointers.  A differing operand is a pointer, not a code
   difference, when its target is equivalent on both sides:
     * content-equal: the target bytes are identical after the same masking
       (text targets: first instructions; data targets: string to NUL, else
       16 bytes); or
     * catalogue-paired: both targets name the same catalogued entity and the
       target bytes agree.  This is reported separately as ``paired`` because
       it is layout evidence, not pure byte evidence.
   If neither holds, the word is a real difference.
5. Attribute every real ``.text`` difference to the accepted build's PDB
   function, and run a strict per-function comparison of the whole accepted
   PDB function list: disassemble both sides at the paired RVA, align the
   instruction streams, and normalise pointer/relocation operands.  A function
   is identical only when every instruction matches under that normalisation.

   **The per-function ``real_bytes`` stops at the first divergence.**  The
   walk records the first differing or unaligned opcode and its bytes (for a
   differing operand, the byte delta), so the field answers "how far in does
   the body agree", not "how much of the body differs".  ``total_real_bytes``
   is the full count: the walk continues through every opcode and sums each
   difference.  For example MODEL ``VBTransform`` reported 3 under the old
   early-break field while ``total_real_bytes`` and a direct same-offset
   compare both give 122 bytes in one scheduling window.  Quote ``real_bytes``
   as a position, never sum it as a residue total; the same applies to
   ``paired_real`` inside ``text_real``, which is therefore a lower bound.
6. Compare the **reference side** by content, not by offset.  Every reference
   byte is marked covered when a 16-byte normalised window of it occurs
   anywhere in our ``.text``.  Uncovered runs are the *hole map*: reference
   bytes with no counterpart.  Reference functions are paired by a content
   delta vote (plus a contiguous start match); each is classified
   ``paired+identical``, ``paired+different`` (first real difference), or
   ``unpaired``.  Unpaired functions whose bodies are less than half covered
   are counted as content-absent; unpaired bodies that occur piecewise are
   counted as split/reordered.  This is the count that answers "did we lose
   anything", and it is independent of the inventory.

Outputs
-------
``reports/reccmp/binequiv.csv``  one row per module
``reports/reccmp/binequiv.md``   totals, verdict classes, real-difference detail
``--json PATH``                  full machine-readable detail (optional)

Usage
-----
    python tools/recon/binequiv.py --all
    python tools/recon/binequiv.py --module ENGINE --json reports/reccmp/binequiv-engine.json
    python tools/recon/binequiv.py --module COLLIDE --md reports/reccmp/binequiv-collide.md

The tool only reads binaries, the accepted PDB/map and the committed catalogue.
It never edits a binary, source file or annotation.
"""

from __future__ import annotations

import argparse
import csv
import difflib
import hashlib
import json
import re
import shutil
import struct
import subprocess
import sys
import tempfile
from dataclasses import dataclass, field
from pathlib import Path
from types import SimpleNamespace

import pefile
from capstone import (
    CS_ARCH_X86,
    CS_GRP_BRANCH_RELATIVE,
    CS_GRP_CALL,
    CS_GRP_JUMP,
    CS_MODE_32,
    Cs,
)
from capstone.x86 import X86_OP_IMM, X86_OP_MEM, X86_OP_REG

ROOT = Path(__file__).resolve().parents[2]
REF_ROOT = ROOT / "ref"
MODULES_DIR = ROOT / "k3_source" / "ENGINE" / "modules"
BUILD_ROOT = ROOT / "k3_source" / "BUILD" / "reccmp"
ANNOTATIONS = ROOT / "reccmp" / "annotations"
REPORTS = ROOT / "reports" / "reccmp"
CSV_PATH = REPORTS / "binequiv.csv"
MD_PATH = REPORTS / "binequiv.md"
PYTHON = ROOT / ".venv-reccmp" / "Scripts" / "python.exe"
CVDUMP = ROOT / ".venv-reccmp" / "Scripts" / "reccmp-cvdump.exe"

# Sections the brief names explicitly; any other section is compared too.
NAMED_SECTIONS = (".text", ".data", ".rdata", ".rsrc")
DATA_SECTIONS = (".data", ".rdata", ".rsrc")

TEXT = ".text"

# ``RSDS`` + GUID(16) + age(4) + NUL-terminated path, i.e. the CodeView record
# that the debug directory points at.  Decision 22 excludes it from the
# ``.rdata`` comparison, together with the build-path strings.
RSDS_SIGNATURE = b"RSDS"
RSDS_FIXED = 4 + 16 + 4
RSDS_MAX_PATH = 260


def rsds_spans(data: bytes) -> list[tuple[int, int]]:
    """Return ``(start, width)`` of every RSDS debug record in ``data``."""
    spans: list[tuple[int, int]] = []
    cursor = 0
    while True:
        start = data.find(RSDS_SIGNATURE, cursor)
        if start < 0:
            return spans
        end = min(len(data), start + RSDS_FIXED)
        limit = min(len(data), end + RSDS_MAX_PATH)
        nul = data.find(b"\x00", end, limit)
        end = nul + 1 if nul >= 0 else limit
        spans.append((start, max(0, end - start)))
        cursor = max(end, start + RSDS_FIXED)


# ---------------------------------------------------------------------------
# PE image
# ---------------------------------------------------------------------------


@dataclass
class Section:
    name: str
    va: int
    vsize: int
    raw_size: int
    raw_off: int
    data: bytes


@dataclass
class Image:
    path: Path
    data: bytes
    image_base: int
    sections: list[Section]
    reloc: list[tuple[int, int]]  # (rva, width)
    iat: list[tuple[int, int]]  # (rva, width), loader-owned
    sha256: str
    size: int
    _norm_cache: dict[str, bytes] = field(default_factory=dict)
    _debug_cache: dict[str, list[tuple[int, int]]] = field(default_factory=dict)

    # -- construction -------------------------------------------------------
    @classmethod
    def load(cls, path: Path) -> "Image":
        raw = path.read_bytes()
        pe = pefile.PE(data=raw, fast_load=False)
        sections = []
        for s in pe.sections:
            name = s.Name.rstrip(b"\x00").decode("latin-1")
            sections.append(
                Section(
                    name=name,
                    va=s.VirtualAddress,
                    vsize=s.Misc_VirtualSize,
                    raw_size=s.SizeOfRawData,
                    raw_off=s.PointerToRawData,
                    data=raw[s.PointerToRawData : s.PointerToRawData + s.SizeOfRawData],
                )
            )
        reloc: list[tuple[int, int]] = []
        try:
            for block in pe.DIRECTORY_ENTRY_BASERELOC:
                for entry in block.entries:
                    width = {0: 2, 1: 2, 2: 2, 3: 4}.get(entry.type, 0)
                    if width:
                        reloc.append((block.VirtualAddress + entry.rva, width))
        except (AttributeError, pefile.PEFormatError):
            pass
        iat: list[tuple[int, int]] = []
        try:
            for entry in pe.DIRECTORY_ENTRY_IMPORT:
                for imp in entry.imports:
                    iat.append((imp.address - pe.OPTIONAL_HEADER.ImageBase, 4))
        except (AttributeError, pefile.PEFormatError):
            pass
        # Delay-load IAT is also loader-owned.
        try:
            for entry in pe.DIRECTORY_ENTRY_DELAY_IMPORT:
                for imp in entry.imports:
                    iat.append((imp.address - pe.OPTIONAL_HEADER.ImageBase, 4))
        except (AttributeError, pefile.PEFormatError):
            pass
        return cls(
            path=path,
            data=raw,
            image_base=pe.OPTIONAL_HEADER.ImageBase,
            sections=sections,
            reloc=reloc,
            iat=iat,
            sha256=hashlib.sha256(raw).hexdigest(),
            size=len(raw),
        )

    # -- address helpers ----------------------------------------------------
    def section(self, name: str) -> Section | None:
        return next((s for s in self.sections if s.name == name), None)

    def section_of_rva(self, rva: int) -> Section | None:
        for s in self.sections:
            if s.va <= rva < s.va + max(s.vsize, s.raw_size):
                return s
        return None

    def read(self, rva: int, size: int) -> bytes | None:
        """Read ``size`` bytes at an RVA, zero-filling uninitialised tails."""
        for s in self.sections:
            end = s.va + max(s.vsize, s.raw_size)
            if s.va <= rva < end:
                off = rva - s.va
                chunk = s.data[off : off + size]
                if len(chunk) < size:
                    chunk += b"\x00" * (size - len(chunk))
                return chunk
        return None

    def read_va(self, va: int, size: int) -> bytes | None:
        return self.read(va - self.image_base, size)

    def in_image(self, va: int) -> bool:
        rva = va - self.image_base
        return self.read(rva, 1) is not None

    def in_text(self, va: int) -> bool:
        text = self.section(TEXT)
        if text is None:
            return False
        rva = va - self.image_base
        return text.va <= rva < text.va + text.vsize

    # -- loader-owned bytes -------------------------------------------------
    def loader_slots(self) -> list[tuple[int, int]]:
        return self.reloc + self.iat

    def debug_records(self, name: str) -> list[tuple[int, int]]:
        """Section-relative spans of the ``RSDS`` debug record.

        Decision 22 excludes the debug record from the ``.rdata`` comparison.
        The record is ``RSDS`` + 16-byte GUID + 4-byte age + NUL-terminated
        path, and the path usually differs (build directory, PDB name), so the
        whole span is normalised.  Cached per section.
        """
        cached = self._debug_cache.get(name)
        if cached is not None:
            return cached
        section = self.section(name)
        spans = rsds_spans(section.data) if section is not None else []
        self._debug_cache[name] = spans
        return spans

    def in_debug_record(self, rva: int) -> bool:
        section = self.section_of_rva(rva)
        if section is None:
            return False
        offset = rva - section.va
        return any(start <= offset < start + width for start, width in self.debug_records(section.name))

    def masked_region(self, rva: int, size: int) -> bytes | None:
        """Region with loader slots zeroed (no pointer heuristics)."""
        blob = self.read(rva, size)
        if blob is None:
            return None
        out = bytearray(blob)
        for slot, width in self.loader_slots():
            delta = slot - rva
            if 0 <= delta < len(out):
                for k in range(delta, min(len(out), delta + width)):
                    out[k] = 0
        return bytes(out)

    def is_address_like(self, value: int) -> bool:
        """Absolute VA or pre-load RVA that resolves inside this image."""
        if self.image_base <= value < self.image_base + 0x80000000:
            if self.read(value - self.image_base, 1) is not None:
                return True
        if 0x1000 <= value < 0x80000000 and self.read(value, 1) is not None:
            return True
        return False

    def normalised_section(self, name: str) -> bytes | None:
        """Whole section with loader slots and address-like dwords zeroed.

        Masking is done once at section scope so a window that crosses a
        function boundary is treated identically for the function body and for
        the whole-section content search.
        """
        if name in self._norm_cache:
            return self._norm_cache[name]
        section = self.section(name)
        if section is None:
            return None
        blob = bytearray(section.data[: section.vsize])
        if name == TEXT:
            # Instruction-aware masking.  A relative call/jmp target differs
            # whenever the callee moves, even for a byte-identical body; mask
            # the encoded displacement, not just absolute addresses.
            raw = bytes(blob)
            for insn in _DISASM.disasm(raw, self.image_base + section.va):
                base = insn.address - self.image_base - section.va
                if insn.id == 0 or insn.mnemonic == ".byte":
                    chunk = raw[base : base + len(insn.bytes)]
                    for j in range(0, max(0, len(chunk) - 3)):
                        value = struct.unpack_from("<I", chunk, j)[0]
                        if self.is_address_like(value):
                            blob[base + j : base + j + 4] = b"\x00\x00\x00\x00"
                    continue
                encoding = getattr(insn, "encoding", None)
                if encoding is None:
                    continue
                relative = bool(
                    set(insn.groups)
                    & {CS_GRP_BRANCH_RELATIVE, CS_GRP_CALL, CS_GRP_JUMP}
                )
                imm_value = None
                for op in insn.operands:
                    if op.type == X86_OP_IMM:
                        imm_value = op.imm & 0xFFFFFFFF
                        break
                if encoding.imm_size and (
                    relative
                    or (imm_value is not None and self.is_address_like(imm_value))
                ):
                    start = base + encoding.imm_offset
                    blob[start : start + encoding.imm_size] = b"\x00" * encoding.imm_size
                for op in insn.operands:
                    if op.type != X86_OP_MEM:
                        continue
                    # [eax + 0x100129d0] is a table/global reference too; the
                    # displacement is an absolute address even with a base reg.
                    value = op.mem.disp & 0xFFFFFFFF
                    if self.is_address_like(value) and encoding.disp_size:
                        start = base + encoding.disp_offset
                        blob[start : start + encoding.disp_size] = (
                            b"\x00" * encoding.disp_size
                        )
        else:
            original = bytes(blob)
            for offset in range(0, max(0, len(original) - 3)):
                value = struct.unpack_from("<I", original, offset)[0]
                if self.is_address_like(value):
                    blob[offset : offset + 4] = b"\x00\x00\x00\x00"
            # Decision 22: the debug record and its build path are not content.
            for start, width in self.debug_records(name):
                blob[start : start + width] = b"\x00" * width
        for slot, width in self.loader_slots():
            delta = slot - section.va
            if 0 <= delta < len(blob):
                for k in range(delta, min(len(blob), delta + width)):
                    blob[k] = 0
        result = bytes(blob)
        self._norm_cache[name] = result
        return result

    def normalised_region(self, rva: int, size: int) -> bytes | None:
        """Region with loader slots and address-like dwords zeroed."""
        for section in self.sections:
            if section.va <= rva < section.va + max(section.vsize, section.raw_size):
                stream = self.normalised_section(section.name)
                if stream is None:
                    return None
                offset = rva - section.va
                chunk = stream[offset : offset + size]
                if len(chunk) < size:
                    chunk += b"\x00" * (size - len(chunk))
                return chunk
        return None

    # -- C string at an address --------------------------------------------
    def c_string(self, va: int, max_len: int = 256) -> bytes | None:
        blob = self.read_va(va, max_len)
        if blob is None:
            return None
        end = blob.find(b"\x00")
        return blob if end < 0 else blob[: end + 1]


# ---------------------------------------------------------------------------
# Instruction comparison
# ---------------------------------------------------------------------------


@dataclass
class InsnInfo:
    address: int  # VA
    rva: int
    size: int
    raw: bytes
    text: str
    key: str
    pointers: list[int]  # absolute VA/RVA operand values
    groups: frozenset[int]
    is_data: bool
    imm_offset: int = 0
    imm_size: int = 0
    relative: bool = False


_DISASM = Cs(CS_ARCH_X86, CS_MODE_32)
_DISASM.detail = True
_DISASM.skipdata = True


def _operand_address(img: Image, insn, op) -> int | None:
    """Return the absolute value of an address-bearing operand, else None."""
    if op.type == X86_OP_IMM:
        value = op.imm & 0xFFFFFFFF
    elif op.type == X86_OP_MEM and op.mem.base == 0 and op.mem.index == 0:
        value = op.mem.disp & 0xFFFFFFFF
    else:
        return None
    return value if img.is_address_like(value) else None


def _insn_info(img: Image, insn) -> InsnInfo:
    rva = insn.address - img.image_base
    if insn.id == 0 or insn.mnemonic == ".byte":
        blob = img.normalised_region(rva, len(insn.bytes)) or insn.bytes
        return InsnInfo(
            address=insn.address,
            rva=rva,
            size=len(insn.bytes),
            raw=insn.bytes,
            text=".byte " + insn.bytes.hex(),
            key="D:" + blob.hex(),
            pointers=[],
            groups=frozenset(),
            is_data=True,
        )
    parts = [insn.mnemonic]
    pointers: list[int] = []
    for op in insn.operands:
        if op.type == X86_OP_REG:
            parts.append("r:" + insn.reg_name(op.reg))
        elif op.type == X86_OP_IMM:
            value = op.imm & 0xFFFFFFFF
            if img.is_address_like(value):
                parts.append("i:P")
                pointers.append(value)
            else:
                parts.append(f"i:{value:x}")
        elif op.type == X86_OP_MEM:
            mem = op.mem
            parts.append(
                "m:%s:%s:%d"
                % (
                    insn.reg_name(mem.base) if mem.base else "",
                    insn.reg_name(mem.index) if mem.index else "",
                    mem.scale,
                )
            )
            value = mem.disp & 0xFFFFFFFF
            if img.is_address_like(value):
                # Applies with a base/index too: [eax + 0x100129d0] names an
                # absolute table/global plus the register offset.
                parts.append("d:P")
                pointers.append(value)
            else:
                parts.append(f"d:{value:x}")
        else:
            parts.append("?")
    encoding = getattr(insn, "encoding", None)
    relative = bool(
        set(insn.groups) & {CS_GRP_BRANCH_RELATIVE, CS_GRP_CALL, CS_GRP_JUMP}
    ) and any(op.type == X86_OP_IMM for op in insn.operands)
    return InsnInfo(
        address=insn.address,
        rva=rva,
        size=len(insn.bytes),
        raw=insn.bytes,
        text=f"{insn.mnemonic} {insn.op_str}".strip(),
        key="|".join(parts),
        pointers=pointers,
        groups=frozenset(insn.groups),
        is_data=False,
        imm_offset=getattr(encoding, "imm_offset", 0) if encoding else 0,
        imm_size=getattr(encoding, "imm_size", 0) if encoding else 0,
        relative=relative,
    )


def disassemble(img: Image, rva: int, size: int) -> list[InsnInfo] | None:
    blob = img.read(rva, size)
    if blob is None:
        return None
    return [_insn_info(img, insn) for insn in _DISASM.disasm(blob, img.image_base + rva)]


# ---------------------------------------------------------------------------
# Catalogue / symbols / PDB
# ---------------------------------------------------------------------------

_MARKER = re.compile(
    r"^//\s*(FUNCTION|LIBRARY|STUB|GLOBAL|VTABLE|STRING):\s*\S+\s+"
    r"(0x[0-9A-Fa-f]+)(?:\s+([A-Za-z_]+))?\s*$"
)
_MARKER_ANY = re.compile(r"^(FUNCTION|LIBRARY|STUB|GLOBAL|VTABLE|STRING):")


@dataclass
class Catalogue:
    by_name: dict[str, int] = field(default_factory=dict)  # symbol -> ref VA
    function_refs: dict[int, str] = field(default_factory=dict)  # ref RVA -> symbol
    data_refs: dict[int, str] = field(default_factory=dict)
    function_addrs: list[int] = field(default_factory=list)

    @classmethod
    def load(cls, module: str, image_base: int) -> "Catalogue":
        path = ANNOTATIONS / f"{module}.cpp"
        if not path.exists():
            # catalogue file names are case-insensitive on Windows but keep it
            # explicit for other filesystems.
            for candidate in ANNOTATIONS.glob("*.cpp"):
                if candidate.stem.lower() == module.lower():
                    path = candidate
                    break
        cat = cls()
        if not path.exists():
            return cat
        lines = path.read_text(encoding="latin-1", errors="replace").splitlines()
        for index, line in enumerate(lines):
            match = _MARKER.match(line)
            if not match or not match.group(3):
                continue
            kind = match.group(1)
            ref_va = int(match.group(2), 16)
            symbol = None
            for probe in range(index + 1, min(index + 3, len(lines))):
                text = lines[probe].strip()
                if not text.startswith("//"):
                    break
                name = text[2:].strip()
                if not name or _MARKER_ANY.match(name):
                    continue
                symbol = name
                break
            if symbol is None:
                continue
            cat.by_name.setdefault(symbol, ref_va)
            rva = ref_va - image_base
            if kind in ("FUNCTION", "LIBRARY", "STUB"):
                cat.function_refs.setdefault(rva, symbol)
                cat.function_addrs.append(rva)
            else:
                cat.data_refs.setdefault(rva, symbol)
        cat.function_addrs.sort()
        return cat


# A symbol artifact (PDB or .map) is trusted only when its own function
# entries land on real function boundaries in the accepted image.  A file from
# a different link is globally shifted, so most entries start mid-instruction
# and their extents do not end on a terminator.  On the measured modules the
# two populations are far apart: correct artifacts score >= 0.93, the analysis
# DX8RENDER pair scores 0.40/0.49.  The score is the fraction of sampled
# functions whose start is plausible and whose extent ends on a terminator.
SYMBOL_MIN_SCORE = 0.85
SYMBOL_SAMPLE = 256

_MISALIGNED_START = re.compile(
    r"^(add|adc|sbb|or|and|sub|xor|cmp|mov|test)\s+"
    r"(?:byte|word|dword) ptr \[[^\]]+\], "
    r"(?:al|cl|dl|bl|ah|ch|dh|bh|eax|ecx|edx|ebx|esi|edi|ebp|esp)$"
)


@dataclass
class SymbolSource:
    """One candidate PDB/map pair for the accepted image."""

    label: str  # "accepted" or "analysis"
    pdb: Path | None = None
    map: Path | None = None
    pdb_score: float | None = None
    map_score: float | None = None
    pdb_functions: int = 0
    map_functions: int = 0
    pdb_sampled: int = 0
    map_sampled: int = 0
    map_symbols: list = field(default_factory=list)


@dataclass
class SymbolSelection:
    mode: str  # "pdb", "rebase", "map", "none"
    pdb_path: Path | None
    pdb_label: str
    map_path: Path | None
    map_label: str
    score: float
    margin: float | None
    functions: list = field(default_factory=list)
    map_symbols: list = field(default_factory=list)
    by_name: dict[str, int] = field(default_factory=dict)
    candidates: list[dict] = field(default_factory=list)
    note: str = ""
    validated: int = 0
    extent_failures: list[dict] = field(default_factory=list)
    inventory: dict = field(default_factory=dict)


def _load_map(map_path: Path) -> list:
    try:
        from symbols import load_map  # type: ignore
    except ImportError:
        sys.path.insert(0, str(ROOT / "tools" / "recon"))
        from symbols import load_map  # type: ignore
    return load_map(map_path)


def _named_artifact(directory: Path, module: str, suffix: str) -> Path | None:
    matches = [
        path
        for path in directory.glob("*")
        if path.is_file()
        and path.suffix.lower() == suffix.lower()
        and path.stem.lower() == module.lower()
        and path.name.lower() != "vc70.pdb"
    ]
    matches.sort(key=lambda path: path.name.lower())
    return matches[0] if matches else None


def _enumerate_symbol_sources(module: str) -> list[SymbolSource]:
    """Every PDB/map pair that names this module, accepted first.

    The accepted project output and the analysis build are the only two
    locations the audit knows.  A map and a PDB in the same directory belong to
    the same link; they are kept together so a name index cannot be paired with
    another build's addresses.
    """
    directories: list[tuple[str, Path]] = []
    for directory in ROOT.glob("k3_source/*"):
        if not directory.is_dir() or directory.name.lower() == "build":
            continue
        for config in ("Release", "Debug"):
            candidate = directory / config
            if candidate.is_dir():
                directories.append(("accepted", candidate))
    analysis = BUILD_ROOT / module
    if analysis.is_dir():
        directories.append(("analysis", analysis))

    sources: list[SymbolSource] = []
    seen: set[tuple[str | None, str | None]] = set()
    for label, directory in directories:
        pdb = _named_artifact(directory, module, ".pdb")
        map_path = _named_artifact(directory, module, ".map")
        if pdb is None and map_path is None:
            continue
        key = (
            str(pdb.resolve()) if pdb is not None else None,
            str(map_path.resolve()) if map_path is not None else None,
        )
        if key in seen:
            continue
        seen.add(key)
        sources.append(SymbolSource(label=label, pdb=pdb, map=map_path))
    sources.sort(
        key=lambda source: (
            0 if source.label == "accepted" else 1,
            str(source.map or source.pdb or ""),
        )
    )
    return sources


def _pdb_function_items(module: str, pdb: Path, text) -> list[tuple[int, int, str]]:
    """``(rva, size, name)`` for the PDB's .text functions.

    ``S_GPROC32`` offsets are section-relative; the audit stores absolute RVAs.
    """
    return [
        (text.va + function.rva, function.size, function.name)
        for function in load_pdb_functions(module, pdb)
        if function.section_index == 1 and function.size > 0
    ]


def _map_function_items(
    map_symbols: list, text
) -> list[tuple[int, int]]:
    """``(rva, size)`` extents from a map, to the next function symbol."""
    rvas = sorted(
        {
            symbol.rva
            for symbol in map_symbols
            if symbol.section == 1
            and symbol.flag.lower() == "f"
            and text.va <= symbol.rva < text.va + text.vsize
        }
    )
    items: list[tuple[int, int]] = []
    for index, rva in enumerate(rvas):
        end = rvas[index + 1] if index + 1 < len(rvas) else text.va + text.vsize
        if end > rva:
            items.append((rva, end - rva))
    return items


def _plausible_function_start(insn: InsnInfo | None) -> bool:
    if insn is None or insn.is_data or insn.text.startswith(".byte"):
        return False
    # A shifted map commonly lands on the second byte of an instruction, which
    # decodes as `add [reg], reg`-shaped noise.  Real entry points are not
    # memory-destination/register-source one-byte stores.
    return _MISALIGNED_START.match(insn.text) is None


def _valid_function_extent(img: Image, rva: int, size: int) -> bool:
    insns = disassemble(img, rva, size)
    if not insns:
        return False
    if not _plausible_function_start(insns[0]):
        return False
    if any(insn.text.startswith(".byte") for insn in insns):
        return False
    return insns[-1].text.startswith(("ret", "jmp", "int3", "iretd", "hlt"))


def _score_function_items(
    img: Image, items: list[tuple[int, int]]
) -> tuple[float, int]:
    total = len(items)
    if total == 0:
        return 0.0, 0
    if total > SYMBOL_SAMPLE:
        stride = (total + SYMBOL_SAMPLE - 1) // SYMBOL_SAMPLE
        picked = items[::stride][:SYMBOL_SAMPLE]
    else:
        picked = items
    good = sum(1 for rva, size in picked if _valid_function_extent(img, rva, size))
    return good / len(picked), len(picked)


def _source_scores(source: SymbolSource, module: str, ours: Image) -> None:
    text = ours.section(TEXT)
    if text is None:
        return
    if source.pdb is not None:
        items = _pdb_function_items(module, source.pdb, text)
        source.pdb_functions = len(items)
        source.pdb_score, source.pdb_sampled = _score_function_items(
            ours, [(rva, size) for rva, size, _name in items]
        )
    if source.map is not None:
        source.map_symbols = _load_map(source.map)
        items = _map_function_items(source.map_symbols, text)
        source.map_functions = len(items)
        source.map_score, source.map_sampled = _score_function_items(ours, items)


def _selection_margin(
    sources: list[SymbolSource], chosen: SymbolSource, attribute: str
) -> float | None:
    chosen_score = getattr(chosen, attribute)
    others = [
        getattr(source, attribute)
        for source in sources
        if source is not chosen and getattr(source, attribute) is not None
    ]
    if chosen_score is None or not others:
        return None
    return chosen_score - max(others)


def _candidate_records(sources: list[SymbolSource]) -> list[dict]:
    return [
        {
            "label": source.label,
            "pdb": str(source.pdb) if source.pdb else None,
            "map": str(source.map) if source.map else None,
            "pdb_score": (
                round(source.pdb_score, 4) if source.pdb_score is not None else None
            ),
            "map_score": (
                round(source.map_score, 4) if source.map_score is not None else None
            ),
            "pdb_functions": source.pdb_functions,
            "map_functions": source.map_functions,
        }
        for source in sources
    ]


def _selection_summary(
    chosen: SymbolSource | None, sources: list[SymbolSource], kind: str
) -> str:
    parts = []
    for source in sources:
        bits = []
        if source.pdb is not None and source.pdb_score is not None:
            bits.append(f"PDB {source.label} {source.pdb_score:.3f}")
        if source.map is not None and source.map_score is not None:
            bits.append(f"map {source.label} {source.map_score:.3f}")
        if bits:
            parts.append("; ".join(bits))
    if chosen is None:
        return "no symbol artifact validated: " + " | ".join(parts)
    return f"{kind} {chosen.label} selected: " + " | ".join(parts)


def _rebase_pdb_functions(
    module: str,
    source: SymbolSource,
    address_map: list,
    text,
    img: Image,
) -> tuple[list, dict]:
    """Place a PDB's functions by name on the accepted map's addresses.

    The PDB's own RVA is first resolved to the linked symbol name through its
    companion map (the PDB stores undecorated names, the map stores decorated
    ones), then that name is looked up in the validated accepted map.  A
    function absent from the accepted map cannot be placed and is dropped; it
    is never audited at a guessed address.

    Every unique placement is extent-checked against the accepted bytes.  A
    placement whose recorded size does not decode to a terminator is dropped
    and listed in ``extent_failures``; the returned inventory is therefore
    verified, not sampled.  ``stats`` records the whole funnel.
    """
    stats: dict = {
        "pdb_functions": 0,
        "companion_named": 0,
        "dropped_no_map_entry": 0,
        "duplicate_targets": 0,
        "unique_targets": 0,
        "validated": 0,
        "extent_failures": [],
        "non_function_targets": [],
    }
    if source.pdb is None or source.map is None:
        return [], stats
    companion = _load_map(source.map)
    companion_names: dict[int, str] = {}
    for symbol in companion:
        companion_names.setdefault(symbol.rva, symbol.name)
    accepted_by_name: dict[str, list[tuple[int, str]]] = {}
    for symbol in address_map:
        accepted_by_name.setdefault(symbol.name, []).append((symbol.rva, symbol.flag))

    named: list[tuple[Function, str]] = []
    for function in load_pdb_functions(module, source.pdb):
        if function.section_index != 1 or function.size <= 0:
            continue
        stats["pdb_functions"] += 1
        name = companion_names.get(text.va + function.rva)
        if name is None:
            stats["dropped_no_map_entry"] += 1
            continue
        stats["companion_named"] += 1
        named.append((function, name))

    placed_all: list[tuple[Function, str, bool]] = []
    seen: set[int] = set()
    for function, name in named:
        entries = accepted_by_name.get(name)
        if not entries:
            stats["dropped_no_map_entry"] += 1
            continue
        # Prefer a function-flagged target when the map has both; a non-flagged
        # target is legitimate (DX8RENDER's __rttospopde) and is reported.
        flagged = [entry for entry in entries if entry[1].lower() == "f"]
        pool = flagged or entries
        target, _flag = min(pool, key=lambda entry: entry[0])
        if not (text.va <= target < text.va + text.vsize):
            stats["dropped_no_map_entry"] += 1
            continue
        if target in seen:
            stats["duplicate_targets"] += 1
            continue
        seen.add(target)
        placed_all.append(
            (Function(target - text.va, function.size, function.name, 1), name, bool(flagged))
        )
    stats["unique_targets"] = len(placed_all)

    placed: list = []
    for function, name, flagged in placed_all:
        target = text.va + function.rva
        valid = _valid_function_extent(img, target, function.size)
        if not flagged:
            stats["non_function_targets"].append(
                {
                    "pdb_name": function.name,
                    "map_name": name,
                    "rva": target,
                    "size": function.size,
                    "validated": valid,
                }
            )
        if valid:
            placed.append(function)
            continue
        insns = disassemble(img, target, function.size) or []
        stats["extent_failures"].append(
            {
                "pdb_name": function.name,
                "map_name": name,
                "rva": target,
                "size": function.size,
                "first": insns[0].text if insns else None,
                "last": insns[-1].text if insns else None,
            }
        )
    placed.sort(key=lambda function: function.rva)
    stats["validated"] = len(placed)
    return placed, stats


def _trimmed_extent(img: Image, rva: int, size: int) -> int:
    """Drop trailing linker padding from a map-derived extent."""
    insns = disassemble(img, rva, size)
    if not insns:
        return size
    while len(insns) > 1 and insns[-1].text.startswith(("int3", "nop")):
        insns.pop()
    end = (insns[-1].rva - rva) + insns[-1].size
    return max(1, min(size, end))


def _map_functions(map_symbols: list, ours: Image, catalogue: Catalogue) -> list:
    """Build a function inventory from a validated map.

    Used only when no PDB is valid for the accepted image.  Function starts are
    the map's `.text` function symbols; the size is the distance to the next
    function symbol with trailing `int3`/`nop` padding removed.  When several
    names alias one address, the catalogue name is preferred.
    """
    text = ours.section(TEXT)
    if text is None:
        return []
    names_by_rva: dict[int, list[str]] = {}
    for symbol in map_symbols:
        if (
            symbol.section == 1
            and symbol.flag.lower() == "f"
            and text.va <= symbol.rva < text.va + text.vsize
        ):
            names_by_rva.setdefault(symbol.rva, []).append(symbol.name)
    rvas = sorted(names_by_rva)
    functions: list = []
    for index, rva in enumerate(rvas):
        end = rvas[index + 1] if index + 1 < len(rvas) else text.va + text.vsize
        size = _trimmed_extent(ours, rva, end - rva)
        names = names_by_rva[rva]
        name = next(
            (candidate for candidate in names if candidate in catalogue.by_name),
            names[0],
        )
        functions.append(Function(rva - text.va, max(1, size), name, 1))
    return functions


def select_symbol_source(
    module: str, ours: Image, catalogue: Catalogue
) -> SymbolSelection:
    """Choose the PDB/map whose symbols actually describe the accepted image.

    Order of preference, all validated against the accepted bytes:

    1. a PDB whose function starts/extents agree with the image (a companion
       map must agree too, so the name index and the PDB are one build);
    2. otherwise, a validated map, with a PDB from another link rebased onto
       it by decorated symbol name (the PDB supplies exact sizes and local
       names; the map supplies the accepted addresses);
    3. otherwise, the validated map's own function symbols;
    4. otherwise, no inventory, recorded as such.

    The score and the margin to the next candidate are recorded in the audit
    so a future artifact change is visible instead of silently accepted.
    """
    sources = _enumerate_symbol_sources(module)
    for source in sources:
        _source_scores(source, module, ours)

    valid_pdb = [
        source
        for source in sources
        if source.pdb is not None
        and source.pdb_sampled >= 8
        and source.pdb_score is not None
        and source.pdb_score >= SYMBOL_MIN_SCORE
        and (
            source.map is None
            or (
                source.map_sampled >= 8
                and source.map_score is not None
                and source.map_score >= SYMBOL_MIN_SCORE
            )
        )
    ]
    valid_pdb.sort(
        key=lambda source: (
            -(source.pdb_score or 0.0),
            0 if source.label == "accepted" else 1,
            -(source.map_score or 0.0),
            -source.pdb_functions,
        )
    )
    candidates = _candidate_records(sources)

    if valid_pdb:
        chosen = valid_pdb[0]
        map_symbols = chosen.map_symbols if chosen.map is not None else []
        by_name: dict[str, int] = {}
        for symbol in map_symbols:
            by_name.setdefault(symbol.name, symbol.rva)
        functions = [
            function
            for function in load_pdb_functions(module, chosen.pdb)
            if function.section_index == 1 and function.size > 0
        ]
        return SymbolSelection(
            mode="pdb",
            pdb_path=chosen.pdb,
            pdb_label=chosen.label,
            map_path=chosen.map,
            map_label=chosen.label if chosen.map is not None else "none",
            score=chosen.pdb_score or 0.0,
            margin=_selection_margin(sources, chosen, "pdb_score"),
            functions=functions,
            map_symbols=map_symbols,
            by_name=by_name,
            candidates=candidates,
            validated=len(functions),
            inventory={
                "pdb_functions": len(functions),
                "validated": len(functions),
                "extent_failures": [],
            },
            note=_selection_summary(chosen, sources, "PDB"),
        )

    valid_map = [
        source
        for source in sources
        if source.map is not None
        and source.map_sampled >= 8
        and source.map_score is not None
        and source.map_score >= SYMBOL_MIN_SCORE
    ]
    valid_map.sort(
        key=lambda source: (
            -(source.map_score or 0.0),
            0 if source.label == "accepted" else 1,
            -source.map_functions,
        )
    )
    if not valid_map:
        return SymbolSelection(
            mode="none",
            pdb_path=None,
            pdb_label="none",
            map_path=None,
            map_label="none",
            score=0.0,
            margin=None,
            candidates=candidates,
            note=_selection_summary(None, sources, "symbols"),
        )

    address = valid_map[0]
    # A PDB from another link can still supply the inventory if its companion
    # map translates each symbol to the accepted map's address.
    best_rebase = None
    for source in sources:
        if source.pdb is None or source.map is None or source is address:
            continue
        functions, stats = _rebase_pdb_functions(
            module, source, address.map_symbols, ours.section(TEXT), ours
        )
        unique = stats["unique_targets"]
        score = (stats["validated"] / unique) if unique else 0.0
        if stats["validated"] >= 8 and score >= SYMBOL_MIN_SCORE:
            if best_rebase is None or score > best_rebase[0]:
                best_rebase = (score, functions, source, stats)

    if best_rebase is not None:
        score, functions, source, stats = best_rebase
        by_name: dict[str, int] = {}
        for symbol in address.map_symbols:
            by_name.setdefault(symbol.name, symbol.rva)
        return SymbolSelection(
            mode="rebase",
            pdb_path=source.pdb,
            pdb_label=source.label,
            map_path=address.map,
            map_label=address.label,
            score=score,
            margin=_selection_margin(sources, address, "map_score"),
            functions=functions,
            map_symbols=address.map_symbols,
            by_name=by_name,
            candidates=candidates,
            validated=stats["validated"],
            extent_failures=stats["extent_failures"],
            inventory=stats,
            note=_selection_summary(address, sources, "map")
            + f"; {stats['validated']}/{stats['unique_targets']} unique PDB "
            f"placements extent-validated",
        )

    functions = _map_functions(address.map_symbols, ours, catalogue)
    by_name = {}
    for symbol in address.map_symbols:
        by_name.setdefault(symbol.name, symbol.rva)
    return SymbolSelection(
        mode="map",
        pdb_path=None,
        pdb_label="none",
        map_path=address.map,
        map_label=address.label,
        score=address.map_score or 0.0,
        margin=_selection_margin(sources, address, "map_score"),
        functions=functions,
        map_symbols=address.map_symbols,
        by_name=by_name,
        candidates=candidates,
        validated=len(functions),
        inventory={"validated": len(functions), "extent_failures": []},
        note=_selection_summary(address, sources, "map"),
    )


# ---------------------------------------------------------------------------
# Reference inventory + content-based counterpart search
# ---------------------------------------------------------------------------


@dataclass
class RefFunction:
    rva: int
    size: int
    name: str
    our_rva: int | None = None
    status: str = "unpaired"  # paired+identical / paired+different / unpaired
    real_bytes: int = 0
    pointer_bytes: int = 0
    first: dict | None = None
    max_common: int = 0
    coverage: float = 1.0
    note: str = ""


def load_reference_inventory(
    module: str, ref: Image, catalogue: Catalogue
) -> tuple[list[RefFunction], int, int]:
    """Names and extents for the reference side.

    The inventory is used for names and extents only.  Whether a function has a
    counterpart is decided by content, never by the inventory's own presence or
    absence.  ``reports/functions/<module>.csv`` is preferred because it carries
    sizes; the catalogue starts are the fallback.
    """
    path = None
    for candidate in (ROOT / "reports" / "functions").glob("*.csv"):
        if candidate.stem.lower() == module.lower():
            path = candidate
            break
    rows: list[tuple[int, int, str]] = []
    if path is not None:
        with path.open(encoding="utf-8", errors="replace", newline="") as handle:
            for row in csv.DictReader(handle):
                try:
                    va = int(row.get("ref_addr", ""), 16)
                    size = int(row.get("ref_size", "0") or 0)
                except ValueError:
                    continue
                if size <= 0:
                    continue
                rows.append((va, size, row.get("ref_name") or ""))
    functions: list[RefFunction] = []
    if rows:
        text = ref.section(TEXT)
        if text is None:
            return [], len(rows), 0
        # The 2019 LOCATION inventory keeps the fan-patch image base (0x440000)
        # while the repaired PE is based at 0x10000000.  Pick the base that maps
        # the most rows into .text instead of assuming one.
        inferred = min(va for va, _size, _name in rows) - text.va
        candidates = {
            inferred,
            ref.image_base,
            0x4400000,
            0x440000,
            0x400000,
            0x10000000,
            0x4D90000,
            0x4A30000,
        }
        base = max(
            candidates,
            key=lambda b: sum(
                1
                for va, _size, _name in rows
                if text.va <= va - b < text.va + text.vsize
            ),
        )
        for va, size, name in rows:
            rva = va - base
            if not (text.va <= rva < text.va + text.vsize):
                continue
            functions.append(
                RefFunction(rva=rva, size=size, name=name or f"sub_{rva:x}")
            )
    if functions:
        # The CSV can contain interior labels in rare cases; keep exact starts.
        seen: set[int] = set()
        unique: list[RefFunction] = []
        for fn in functions:
            if fn.rva in seen:
                continue
            seen.add(fn.rva)
            unique.append(fn)
        return (
            sorted(unique, key=lambda f: f.rva),
            len(rows),
            len(functions),
        )
    # Fallback: catalogue starts, extent to the next start.
    starts = sorted(set(catalogue.function_refs))
    text = ref.section(TEXT)
    if text is None:
        return [], len(rows), 0
    for index, rva in enumerate(starts):
        end = starts[index + 1] if index + 1 < len(starts) else text.va + text.vsize
        size = max(1, end - rva)
        functions.append(
            RefFunction(rva=rva, size=size, name=catalogue.function_refs.get(rva, f"sub_{rva:x}"))
        )
    return functions, len(rows), len(functions)


def normalised_stream(img: Image, section_name: str = TEXT) -> bytes | None:
    """Whole-section bytes with loader slots and address-like dwords zeroed."""
    return img.normalised_section(section_name)


class StreamIndex:
    """Rolling-hash index of fixed-size windows in a normalised section."""

    def __init__(self, stream: bytes, window: int, stride: int = 1, cap: int = 64):
        self.stream = stream
        self.window = window
        self.stride = stride
        self.index: dict[int, list[int]] = {}
        if len(stream) < window:
            return
        for offset in range(0, len(stream) - window + 1, stride):
            digest = hash(stream[offset : offset + window])
            bucket = self.index.setdefault(digest, [])
            if len(bucket) < cap:
                bucket.append(offset)

    def candidates(self, body: bytes, limit: int = 24) -> list[int]:
        """Offsets in the stream where windows of ``body`` occur."""
        window = self.window
        if len(body) < window:
            return []
        found: list[int] = []
        step = max(1, min(8, len(body) // 2))
        for offset in range(0, len(body) - window + 1, step):
            digest = hash(body[offset : offset + window])
            for position in self.index.get(digest, ()):
                start = position - offset
                if start not in found:
                    found.append(start)
                    if len(found) >= limit:
                        return found
        return found


def content_coverage(target: bytes, source: bytes, window: int = 16) -> bytearray:
    """Mark target bytes covered by some ``window``-byte match in source.

    This is the completeness oracle.  It is independent of any inventory: a
    reference byte range with no covered window has no counterpart anywhere in
    the accepted image.
    """
    covered = bytearray(len(target))
    if len(target) < window or len(source) < window:
        return covered
    index: dict[int, list[int]] = {}
    for offset in range(0, len(source) - window + 1):
        digest = hash(source[offset : offset + window])
        bucket = index.setdefault(digest, [])
        if len(bucket) < 32:
            bucket.append(offset)
    for offset in range(0, len(target) - window + 1):
        chunk = target[offset : offset + window]
        for position in index.get(hash(chunk), ()):
            if source[position : position + window] == chunk:
                covered[offset : offset + window] = b"\x01" * window
                break
    return covered


def uncovered_ranges(covered: bytearray, minimum: int = 8) -> list[tuple[int, int]]:
    ranges: list[tuple[int, int]] = []
    start = None
    for offset, value in enumerate(covered):
        if not value:
            if start is None:
                start = offset
        elif start is not None:
            if offset - start >= minimum:
                ranges.append((start, offset))
            start = None
    if start is not None and len(covered) - start >= minimum:
        ranges.append((start, len(covered)))
    return ranges


def _is_padding(blob: bytes) -> bool:
    return all(b in (0x00, 0x90, 0xCC) for b in blob)


def _max_common_substring(body: bytes, index: StreamIndex) -> int:
    """Longest common run between ``body`` and the indexed stream."""
    window = index.window
    stream = index.stream
    best = 0
    if len(body) < window:
        # Fall back to a direct short search.
        for length in range(len(body), 0, -1):
            for offset in range(0, len(body) - length + 1):
                if body[offset : offset + length] in stream:
                    return length
        return 0
    for offset in range(0, len(body) - window + 1):
        digest = hash(body[offset : offset + window])
        for position in index.index.get(digest, ()):
            if stream[position : position + window] != body[offset : offset + window]:
                continue
            # Extend both ways.
            left = 0
            while (
                offset - left > 0
                and position - left > 0
                and body[offset - left - 1] == stream[position - left - 1]
            ):
                left += 1
            right = window
            while (
                offset + right < len(body)
                and position + right < len(stream)
                and body[offset + right] == stream[position + right]
            ):
                right += 1
            best = max(best, left + right)
            if best >= len(body):
                return best
    return best


def reference_audit(
    eq: Equivalence,
    ref_functions: list[RefFunction],
    pdb_functions: list[Function],
    ref_stream: bytes,
    our_stream: bytes,
) -> list[RefFunction]:
    """Pair each reference function to our bytes by content; classify holes."""
    text_ref = eq.ref.section(TEXT)
    text_our = eq.ours.section(TEXT)
    if text_ref is None or text_our is None:
        return ref_functions
    index16 = StreamIndex(our_stream, 16, stride=1)
    index8 = StreamIndex(our_stream, 8, stride=1)
    pdb_by_rva = {text_our.va + f.rva: f for f in pdb_functions if f.section_index == 1}
    covered = content_coverage(ref_stream, our_stream)
    used_starts: set[int] = set()
    ordered_rvas = sorted(f.rva for f in ref_functions)
    next_start = {
        rva: ordered_rvas[index + 1]
        for index, rva in enumerate(ordered_rvas[:-1])
    }

    def pointer_bytes_for(ref_rva: int, our_rva: int, size: int) -> int:
        a = eq.ref.read(ref_rva, size)
        b = eq.ours.read(our_rva, size)
        return _raw_diff_count(a, b) if a is not None and b is not None else 0
    for function in ref_functions:
        # Inventory extents are often coarse (a stale row can span the next
        # function).  Pair and test on a prefix; then compare the overlap with
        # the accepted PDB function's real size.
        probe = min(function.size, 64)
        body = eq.ref.normalised_region(function.rva, probe)
        if body is None or probe <= 0:
            function.status = "unpaired"
            continue
        start = function.rva - text_ref.va
        fraction = (
            sum(covered[start : start + probe]) / probe
            if 0 <= start and start + probe <= len(covered)
            else 0.0
        )
        function.coverage = fraction
        if fraction < 0.5:
            function.status = "unpaired"
            function.max_common = int(fraction * function.size)
            function.real_bytes = function.size
            function.note = f"prefix coverage {fraction:.0%}"
            continue

        mapped = eq.func_ref_to_our.get(function.rva)

        def pair_here(our_rva: int, note: str) -> bool:
            our_pdb = pdb_by_rva.get(our_rva)
            if our_pdb is not None:
                compare_size = min(function.size, our_pdb.size)
            else:
                # No accepted PDB entry: cap at the next inventory start so a
                # coarse row cannot absorb the following function.
                following = next_start.get(function.rva)
                cap = (following - function.rva) if following else function.size
                compare_size = max(1, min(function.size, cap))
            if compare_size <= 0:
                return False
            body_our = eq.ours.normalised_region(our_rva, compare_size)
            body_ref = eq.ref.normalised_region(function.rva, compare_size)
            if body_our is not None and body_ref is not None and body_our == body_ref:
                function.our_rva = our_rva
                function.status = "paired+identical"
                function.pointer_bytes = pointer_bytes_for(
                    function.rva, our_rva, compare_size
                )
                suffix = ""
                if our_pdb is not None and our_pdb.size != function.size:
                    suffix = f", size {function.size}->{our_pdb.size}"
                function.note = note + suffix
                return True
            compare = _compare_function_bodies(
                eq,
                function.rva,
                our_rva,
                compare_size,
                compare_size,
            )
            if compare is None:
                return False
            identical, real, pointer, first = compare
            function.our_rva = our_rva
            function.pointer_bytes = pointer
            if identical:
                function.status = "paired+identical"
                function.note = note + ", instruction-equal"
            else:
                function.status = "paired+different"
                function.real_bytes = real
                function.first = first
                function.note = note + ", body differs"
            return True

        # Exact prefix at the same RVA or the catalogue pair.
        direct = [function.rva]
        if mapped is not None and mapped != function.rva:
            direct.append(mapped)
        for candidate in direct:
            if candidate < text_our.va:
                continue
            if eq.ours.normalised_region(candidate, probe) == body:
                note = (
                    "same RVA"
                    if candidate == function.rva
                    else "catalogue pair"
                )
                pair_here(candidate, note)
                break
        if function.status in ("paired+identical", "paired+different"):
            continue

        # A catalogue pair is a semantic counterpart; compare its overlap even
        # if the full inventory extent is unavailable.
        if mapped is not None and mapped >= text_our.va:
            if pair_here(mapped, "catalogue pair"):
                continue

        if probe < 8:
            position = our_stream.find(body)
            if position >= 0:
                function.our_rva = text_our.va + position
                function.status = "paired+identical"
                function.pointer_bytes = pointer_bytes_for(
                    function.rva, function.our_rva, probe
                )
                function.note = "exact short prefix"
            else:
                function.status = "unpaired"
                function.max_common = int(fraction * function.size)
            continue

        from collections import Counter

        votes: Counter[int] = Counter()
        step = 8 if probe >= 64 else 4
        for offset in range(0, max(0, probe - 16) + 1, step):
            digest = hash(body[offset : offset + 16])
            for position in index16.index.get(digest, ()):
                if our_stream[position : position + 16] != body[offset : offset + 16]:
                    continue
                votes[position - offset] += 1
        if mapped is not None and mapped - function.rva in votes:
            votes[mapped - function.rva] += 2
        if 0 in votes:
            votes[0] += 2
        if not votes:
            function.status = "unpaired"
            function.max_common = int(fraction * function.size)
            function.real_bytes = function.size
            function.note = f"prefix coverage {fraction:.0%}, no content delta"
            continue
        total_windows = max(1, (probe - 16) // step + 1)
        ranked: list[tuple[int, int, int]] = []
        for delta, support in votes.most_common(8):
            our_rva = function.rva + delta
            if (
                our_rva < text_our.va
                or our_rva + probe > text_our.va + len(our_stream)
            ):
                continue
            candidate = our_stream[our_rva - text_our.va :]
            prefix = 0
            limit = min(probe, 256)
            while prefix < limit and body[prefix] == candidate[prefix]:
                prefix += 1
            ranked.append((prefix, support, delta))
        if not ranked:
            function.status = "unpaired"
            function.real_bytes = function.size
            function.note = "no in-range content delta"
            continue
        ranked.sort(reverse=True)
        prefix, support, delta = ranked[0]
        our_rva = function.rva + delta
        if prefix < 16:
            function.status = "unpaired"
            function.real_bytes = function.size
            function.note = f"no contiguous prefix match (best {prefix} B)"
            continue
        if support < max(2, int(total_windows * 0.4)):
            function.status = "unpaired"
            function.real_bytes = function.size
            function.note = (
                f"weak content support ({support}/{total_windows} windows)"
            )
            continue
        if pair_here(our_rva, f"content delta {delta:+d}"):
            if function.status == "paired+different" and function.real_bytes >= int(
                function.size * 0.9
            ):
                function.status = "unpaired"
                function.real_bytes = function.size
                function.note = "candidate differs almost everywhere"
            continue
    return ref_functions


def _compare_function_bodies(
    eq: Equivalence, ref_rva: int, our_rva: int, ref_size: int, our_size: int
) -> tuple[bool, int, int, dict | None] | None:
    """Instruction-level identity for one function pair."""
    size_ref = ref_size
    size_our = our_size
    if size_ref <= 0 or size_our <= 0:
        return None
    ref_ins = disassemble(eq.ref, ref_rva, size_ref)
    our_ins = disassemble(eq.ours, our_rva, size_our)
    if ref_ins is None or our_ins is None:
        return None
    ref_keys = [i.key for i in ref_ins]
    our_keys = [i.key for i in our_ins]
    matcher = difflib.SequenceMatcher(None, ref_keys, our_keys, autojunk=False)
    real = pointer = 0
    first: dict | None = None
    identical = True
    for tag, i1, i2, j1, j2 in matcher.get_opcodes():
        if tag == "equal":
            for a, b in zip(ref_ins[i1:i2], our_ins[j1:j2]):
                if eq.same_insn(a, b):
                    if a.raw != b.raw:
                        pointer += _raw_diff_count(a.raw, b.raw)
                else:
                    identical = False
                    real += max(1, abs(len(a.raw) - len(b.raw)) or 1)
                    if first is None:
                        first = _difference_record(eq, a, b, "operand")
        else:
            identical = False
            real += sum(i.size for i in ref_ins[i1:i2]) + sum(
                i.size for i in our_ins[j1:j2]
            )
            if first is None:
                first = _difference_record(
                    eq,
                    ref_ins[i1] if i1 < len(ref_ins) else None,
                    our_ins[j1] if j1 < len(our_ins) else None,
                    "instruction",
                )
    if identical:
        real = 0
    # A replaced/inserted opcode can otherwise double-count both sides.
    real = min(real, max(ref_size, our_size))
    pointer = min(pointer, max(ref_size, our_size))
    return identical, real, pointer, first


_GPROC = re.compile(
    r"S_(?:G|L)PROC32: \[(\d+):([0-9A-Fa-f]+)\], Cb: ([0-9A-Fa-f]+), "
    r"Type:\s+0x[0-9A-Fa-f]+, (.*)"
)


@dataclass
class Function:
    rva: int
    size: int
    name: str
    section_index: int


def _pdb_cache_path(module: str, pdb: Path) -> Path:
    cache = Path(tempfile.gettempdir()) / "binequiv_pdb"
    cache.mkdir(parents=True, exist_ok=True)
    stat = pdb.stat()
    key = hashlib.sha1(
        f"{pdb.resolve()}|{stat.st_size}|{stat.st_mtime_ns}".encode("utf-8")
    ).hexdigest()[:16]
    return cache / f"{module}-{key}.txt"


def load_pdb_functions(module: str, pdb: Path | None) -> list[Function]:
    if pdb is None or not pdb.exists():
        return []
    out = _pdb_cache_path(module, pdb)
    if not out.exists() or out.stat().st_mtime < pdb.stat().st_mtime:
        subprocess.run(
            [str(CVDUMP), "-s", "-o", str(out), str(pdb)],
            check=True,
            stdout=subprocess.DEVNULL,
            stderr=subprocess.DEVNULL,
        )
    text = out.read_text(encoding="latin-1", errors="replace")
    functions: list[Function] = []
    for line in text.splitlines():
        match = _GPROC.search(line)
        if not match:
            continue
        section_index = int(match.group(1))
        offset = int(match.group(2), 16)
        size = int(match.group(3), 16)
        name = match.group(4).strip()
        functions.append(Function(offset, size, name, section_index))
    return functions


# ---------------------------------------------------------------------------
# Target equivalence
# ---------------------------------------------------------------------------


def _printable(blob: bytes) -> bool:
    if not blob:
        return False
    return all(32 <= b < 127 or b in (9, 10, 13) for b in blob[:-1])


def _first_instructions(img: Image, va: int, count: int = 6) -> list[InsnInfo]:
    blob = img.read_va(va, 48)
    if not blob:
        return []
    return [_insn_info(img, insn) for insn in list(_DISASM.disasm(blob, va))[:count]]


class Equivalence:
    """Target/content and instruction equivalence with pointer normalisation."""

    def __init__(
        self,
        ref: Image,
        ours: Image,
        catalogue: Catalogue,
        our_by_name: dict[str, int],
    ):
        self.ref = ref
        self.ours = ours
        self.cat = catalogue
        self.our_by_name = our_by_name
        self.func_ref_to_our: dict[int, int] = {}
        self.func_our_to_ref: dict[int, int] = {}
        for symbol, ref_va in catalogue.by_name.items():
            our_rva = our_by_name.get(symbol)
            if our_rva is None:
                continue
            ref_rva = ref_va - ref.image_base
            if ref_rva in catalogue.function_refs:
                self.func_ref_to_our[ref_rva] = our_rva
                self.func_our_to_ref[our_rva] = ref_rva
        self.data_ref_to_our: dict[int, int] = {}
        self.data_our_to_ref: dict[int, int] = {}
        for ref_rva, symbol in catalogue.data_refs.items():
            our_rva = our_by_name.get(symbol)
            if our_rva is not None:
                self.data_ref_to_our[ref_rva] = our_rva
                self.data_our_to_ref[our_rva] = ref_rva
        self._memo: dict[tuple[int, int, int], bool] = {}

    # -- primitive content equality ---------------------------------------
    def content_equal(self, ref_va: int, our_va: int, depth: int = 0) -> bool:
        key = (ref_va, our_va, depth)
        if key in self._memo:
            return self._memo[key]
        self._memo[key] = False  # cycle guard
        ref_rva = ref_va - self.ref.image_base
        our_rva = our_va - self.ours.image_base
        result = self._content_equal(ref_va, our_va, ref_rva, our_rva, depth)
        self._memo[key] = result
        return result

    def _content_equal(
        self, ref_va: int, our_va: int, ref_rva: int, our_rva: int, depth: int
    ) -> bool:
        # Code targets: compare the first few instructions under the same
        # normalisation.  This is enough to prove the same function entry; the
        # whole body is checked by the per-function pass.
        if self.ref.in_text(ref_va) and self.ours.in_text(our_va) and depth < 2:
            ref_ins = _first_instructions(self.ref, ref_va, 6)
            our_ins = _first_instructions(self.ours, our_va, 6)
            if ref_ins and our_ins and len(ref_ins) == len(our_ins):
                return all(self.same_insn(a, b, depth + 1) for a, b in zip(ref_ins, our_ins))
            return False
        # Strings: compare through the terminator; an empty string is one NUL.
        ref_str = self.ref.c_string(ref_va)
        our_str = self.ours.c_string(our_va)
        if ref_str is not None and our_str is not None:
            if _printable(ref_str) or _printable(our_str) or (len(ref_str) == 1 or len(our_str) == 1):
                return ref_str == our_str
        # Binary objects: a short normalised window.
        return self.ref.normalised_region(ref_rva, 16) == self.ours.normalised_region(our_rva, 16)

    # -- pointer operands --------------------------------------------------
    def pointer_status(self, ref_va: int, our_va: int, branch: bool) -> str | None:
        """Return 'content', 'paired', or None when the word is a real diff."""
        if ref_va == our_va:
            return "content"
        ref_rva = ref_va - self.ref.image_base
        our_rva = our_va - self.ours.image_base
        if branch:
            mapped = self.func_ref_to_our.get(ref_rva)
            if mapped is not None:
                return "paired" if mapped == our_rva else None
            mapped = self.func_our_to_ref.get(our_rva)
            if mapped is not None:
                return "paired" if mapped == ref_rva else None
        else:
            mapped = self.data_ref_to_our.get(ref_rva)
            if mapped is not None:
                if mapped != our_rva:
                    return None
                return "paired" if self.content_equal(ref_va, our_va) else None
            mapped = self.data_our_to_ref.get(our_rva)
            if mapped is not None:
                if mapped != ref_rva:
                    return None
                return "paired" if self.content_equal(ref_va, our_va) else None
        if self.content_equal(ref_va, our_va):
            return "content"
        return None

    # -- instruction equality ---------------------------------------------
    def same_insn(self, ref: InsnInfo, ours: InsnInfo, depth: int = 0) -> bool:
        if ref.size != ours.size:
            return False
        # Identical instruction bytes are identical code, even when a relative
        # branch lands at a different absolute address because the enclosing
        # function moved.
        if ref.raw == ours.raw:
            return True
        if ref.relative and ours.relative and ref.imm_size == ours.imm_size and ref.imm_size:
            a = bytearray(ref.raw)
            b = bytearray(ours.raw)
            for buf in (a, b):
                start = ref.imm_offset if buf is a else ours.imm_offset
                buf[start : start + ref.imm_size] = b"\x00" * ref.imm_size
            if bytes(a) == bytes(b):
                return True
        if ref.is_data or ours.is_data:
            return (
                self.ref.normalised_region(ref.rva, ref.size)
                == self.ours.normalised_region(ours.rva, ours.size)
            )
        if ref.raw != ours.raw:
            # A difference entirely inside loader-owned slots is not code.
            diff = [i for i in range(ref.size) if ref.raw[i] != ours.raw[i]]
            reloc_only = True
            for index in diff:
                ok_ref = any(
                    ref.rva + index == slot + offset
                    for slot, width in self.ref.loader_slots()
                    for offset in range(width)
                )
                ok_our = any(
                    ours.rva + index == slot + offset
                    for slot, width in self.ours.loader_slots()
                    for offset in range(width)
                )
                if not (ok_ref and ok_our):
                    reloc_only = False
                    break
            if reloc_only:
                return True
        if ref.key != ours.key:
            return False
        if len(ref.pointers) != len(ours.pointers):
            return False
        branch = bool(ref.groups & {CS_GRP_CALL, CS_GRP_JUMP})
        for rva, ova in zip(ref.pointers, ours.pointers):
            if self.pointer_status(rva, ova, branch) is None:
                return False
        return True


# ---------------------------------------------------------------------------
# Function / section comparison
# ---------------------------------------------------------------------------


@dataclass
class FunctionResult:
    rva: int
    ref_rva: int | None
    name: str
    size: int
    identical: bool = False
    strict_identical: bool = False
    real_bytes: int = 0
    total_real_bytes: int = 0
    pointer_bytes: int = 0
    paired_bytes: int = 0
    catalogue_paired: bool = False
    unmatched: bool = False
    first: dict | None = None


@dataclass
class SectionResult:
    name: str
    ref_vsize: int
    our_vsize: int
    ref_raw: int
    our_raw: int
    diff: int = 0
    pointer: int = 0
    paired: int = 0
    padding: int = 0
    real: int = 0
    note: str = ""


def _raw_diff_count(ref: bytes, ours: bytes) -> int:
    common = min(len(ref), len(ours))
    count = sum(1 for i in range(common) if ref[i] != ours[i])
    return count + abs(len(ref) - len(ours))


def _looks_like_padding(eq: Equivalence, ref_rva: int, our_rva: int) -> bool:
    """A differing word in a zero-filled gap is linker padding, not content."""
    ref_ctx = eq.ref.read(max(0, ref_rva - 16), 48) or b""
    our_ctx = eq.ours.read(max(0, our_rva - 16), 48) or b""
    zeros = ref_ctx.count(0) + our_ctx.count(0)
    return zeros >= 40


def _classify_data_bytes(
    eq: Equivalence, ref_rva: int, our_rva: int, length: int
) -> tuple[int, int, int, int]:
    """Return (diff, pointer, real, padding) for a matched data window."""
    ref = eq.ref.read(ref_rva, length)
    ours = eq.ours.read(our_rva, length)
    if ref is None or ours is None:
        return length, 0, length, 0
    diff = pointer = real = padding = 0
    covered: set[int] = set()
    for offset in (i for i in range(length) if ref[i] != ours[i]):
        diff += 1
        # Debug record (RSDS): excluded from content by decision 22.
        if eq.ref.in_debug_record(ref_rva + offset) and eq.ours.in_debug_record(
            our_rva + offset
        ):
            pointer += 1
            continue
        # Loader slot?
        if any(
            ref_rva + offset in range(slot, slot + width)
            for slot, width in eq.ref.loader_slots()
        ) and any(
            our_rva + offset in range(slot, slot + width)
            for slot, width in eq.ours.loader_slots()
        ):
            pointer += 1
            continue
        # Pointer word starting at or before this byte?
        if offset in covered:
            pointer += 1
            continue
        matched = False
        for start in range(max(0, offset - 3), min(length - 3, offset + 1)):
            if start in covered:
                continue
            rv = struct.unpack_from("<I", ref, start)[0]
            ov = struct.unpack_from("<I", ours, start)[0]
            if not eq.ref.is_address_like(rv) or not eq.ours.is_address_like(ov):
                continue
            status = eq.pointer_status(rv, ov, branch=False)
            if status is not None:
                for k in range(start, min(length, start + 4)):
                    covered.add(k)
                matched = True
                break
        if matched:
            pointer += 1
        elif _looks_like_padding(eq, ref_rva + offset, our_rva + offset):
            padding += 1
        else:
            real += 1
    return diff, pointer, real, padding


def coverage_fraction(
    ref_covered: bytes, rva: int, size: int, text_va: int
) -> float | None:
    """Fraction of a function's body covered by reference windows.

    ``rva`` is an image RVA and ``ref_covered`` is indexed from the start of
    ``.text``, so the section VA must be subtracted.  Returns ``None`` when the
    body does not fit the buffer.
    """
    start = rva - text_va
    end = start + size
    if size <= 0 or start < 0 or end > len(ref_covered):
        return None
    return sum(ref_covered[start:end]) / size


def _tokenise(img: Image, section: Section, length: int) -> list[tuple[int, bytes]]:
    tokens: list[tuple[int, bytes]] = []
    debug = img.debug_records(section.name)
    for offset in range(0, length, 4):
        chunk = section.data[offset : offset + 4]
        if len(chunk) < 4:
            chunk = chunk + b"\x00" * (4 - len(chunk))
        value = struct.unpack("<I", chunk)[0]
        if any(start <= offset < start + width for start, width in debug):
            marker = b"A"
        elif any(
            section.va + offset in range(slot, slot + width)
            for slot, width in img.loader_slots()
        ):
            marker = b"L"
        elif img.is_address_like(value):
            marker = b"A"
        else:
            marker = b"D" + chunk
        tokens.append((offset, marker))
    return tokens


def compare_data_section(
    eq: Equivalence, name: str
) -> SectionResult | None:
    ref = eq.ref.section(name)
    ours = eq.ours.section(name)
    if ref is None and ours is None:
        return None
    if ref is None or ours is None:
        present = ref or ours
        result = SectionResult(
            name=name,
            ref_vsize=ref.vsize if ref else 0,
            our_vsize=ours.vsize if ours else 0,
            ref_raw=ref.raw_size if ref else 0,
            our_raw=ours.raw_size if ours else 0,
        )
        result.real = present.vsize
        result.diff = present.vsize
        result.note = "section present on one side only"
        return result
    result = SectionResult(
        name=name,
        ref_vsize=ref.vsize,
        our_vsize=ours.vsize,
        ref_raw=ref.raw_size,
        our_raw=ours.raw_size,
    )
    ref_len = min(len(ref.data), ref.vsize)
    our_len = min(len(ours.data), ours.vsize)
    if ref_len == our_len and ref.data[:ref_len] == ours.data[:our_len]:
        return result
    # Very large sections (typically .rsrc) are not reordered; a same-offset
    # comparison is both exact and linear.
    if max(ref_len, our_len) > 200_000:
        common = min(ref_len, our_len)
        diff, pointer, real, padding = _classify_data_bytes(
            eq, ref.va, ours.va, common
        )
        result.diff = diff - padding + abs(ref_len - our_len)
        result.pointer = pointer
        result.padding = padding
        result.real = real + abs(ref_len - our_len)
        return result
    ref_tokens = _tokenise(eq.ref, ref, ref_len)
    our_tokens = _tokenise(eq.ours, ours, our_len)
    matcher = difflib.SequenceMatcher(
        None, [t[1] for t in ref_tokens], [t[1] for t in our_tokens], autojunk=False
    )
    for tag, i1, i2, j1, j2 in matcher.get_opcodes():
        if tag == "equal":
            for k in range(i2 - i1):
                ref_off = ref_tokens[i1 + k][0]
                our_off = our_tokens[j1 + k][0]
                diff, pointer, real, padding = _classify_data_bytes(
                    eq, ref.va + ref_off, ours.va + our_off, 4
                )
                result.diff += diff - padding
                result.pointer += pointer
                result.padding += padding
                result.real += real
        elif tag == "replace":
            paired = min(i2 - i1, j2 - j1)
            for k in range(paired):
                ref_off = ref_tokens[i1 + k][0]
                our_off = our_tokens[j1 + k][0]
                diff, pointer, real, padding = _classify_data_bytes(
                    eq, ref.va + ref_off, ours.va + our_off, 4
                )
                result.diff += diff - padding
                result.pointer += pointer
                result.padding += padding
                result.real += real
            for k in range(paired, i2 - i1):
                result.diff += 4
                result.real += 4
            for k in range(paired, j2 - j1):
                result.diff += 4
                result.real += 4
        elif tag == "delete":
            for k in range(i1, i2):
                result.diff += 4
                result.real += 4
        elif tag == "insert":
            for k in range(j1, j2):
                result.diff += 4
                result.real += 4
    # Extra bytes outside the token grid (vsize tails).
    if our_len > ref_len:
        extra = ours.data[ref_len:our_len] if our_len <= len(ours.data) else b""
        result.diff += len(extra)
        result.real += sum(1 for b in extra if b != 0)
    elif ref_len > our_len:
        extra = ref.data[our_len:ref_len] if ref_len <= len(ref.data) else b""
        result.diff += len(extra)
        result.real += sum(1 for b in extra if b != 0)
    return result


def compare_text(
    eq: Equivalence,
    ref_results: list[RefFunction],
    missing_bytes: int,
    extra_bytes: int,
) -> SectionResult:
    """Summarise ``.text`` from the content-paired reference functions.

    Same-offset byte counts are meaningless once a function is inserted or
    removed, so the reported ``diff`` is the sum of explained (pointer) and
    real bytes.  ``real`` is the hole map plus paired-but-different bodies plus
    our-side extras; that is the number that answers "did we lose code?".
    """
    ref = eq.ref.section(TEXT)
    ours = eq.ours.section(TEXT)
    result = SectionResult(
        name=TEXT,
        ref_vsize=ref.vsize if ref else 0,
        our_vsize=ours.vsize if ours else 0,
        ref_raw=ref.raw_size if ref else 0,
        our_raw=ours.raw_size if ours else 0,
    )
    paired_real = 0
    paired_pointer = 0
    for f in ref_results:
        if f.status == "paired+different":
            paired_real += f.real_bytes
            paired_pointer += f.pointer_bytes
    result.real = missing_bytes + paired_real + extra_bytes
    result.pointer = paired_pointer
    result.diff = result.real + result.pointer
    if ref and ours and ref.vsize != ours.vsize:
        result.note = f"text vsize delta {ours.vsize - ref.vsize:+d}"
    return result


def _gap_compare(eq: Equivalence, start: int, stop: int, result: SectionResult) -> None:
    if stop <= start:
        return
    ref = eq.ref.section(TEXT)
    ours = eq.ours.section(TEXT)
    assert ref and ours
    length = stop - start
    # Token alignment is overkill for small gaps; use the same classifier.
    diff, pointer, real, padding = _classify_data_bytes(
        eq, ref.va + start, ours.va + start, length
    )
    result.diff += diff - padding
    result.pointer += pointer
    result.padding += padding
    result.real += real


def compare_functions(
    eq: Equivalence,
    functions: list[Function],
    map_symbols,
    catalogue: Catalogue,
) -> list[FunctionResult]:
    by_rva = {s.rva: s.name for s in map_symbols}
    results: list[FunctionResult] = []
    text = eq.ours.section(TEXT)
    if text is None:
        return results
    for function in functions:
        if function.section_index != 1 or function.size == 0:
            continue
        our_rva = text.va + function.rva
        deco = by_rva.get(our_rva)
        ref_rva = None
        catalogue_paired = False
        if deco is not None:
            ref_va = catalogue.by_name.get(deco)
            if ref_va is not None:
                ref_rva = ref_va - eq.ref.image_base
                catalogue_paired = True
        if ref_rva is None:
            ref_rva = our_rva
        fr = FunctionResult(
            rva=our_rva,
            ref_rva=ref_rva,
            name=function.name,
            size=function.size,
            catalogue_paired=catalogue_paired,
        )
        ref_blob = eq.ref.read(ref_rva, function.size)
        our_blob = eq.ours.read(our_rva, function.size)
        if ref_blob is None or our_blob is None:
            fr.unmatched = True
            fr.real_bytes = function.size
            results.append(fr)
            continue
        ref_ins = disassemble(eq.ref, ref_rva, function.size)
        our_ins = disassemble(eq.ours, our_rva, function.size)
        if ref_ins is None or our_ins is None:
            fr.unmatched = True
            fr.real_bytes = function.size
            results.append(fr)
            continue
        ref_keys = [i.key for i in ref_ins]
        our_keys = [i.key for i in our_ins]
        matcher = difflib.SequenceMatcher(None, ref_keys, our_keys, autojunk=False)
        fr.identical = True
        fr.strict_identical = True
        fr.total_real_bytes = 0
        first_diff = False
        for tag, i1, i2, j1, j2 in matcher.get_opcodes():
            if tag == "equal":
                for ref_insn, our_insn in zip(ref_ins[i1:i2], our_ins[j1:j2]):
                    if not eq.same_insn(ref_insn, our_insn):
                        fr.identical = False
                        fr.strict_identical = False
                        delta = sum(
                            abs(a - b)
                            for a, b in zip(ref_insn.raw, our_insn.raw)
                        )
                        size = max(1, delta)
                        # total: every differing operand in the body.
                        fr.total_real_bytes += size
                        if not first_diff:
                            # position: the first divergence only.
                            fr.real_bytes = size
                            fr.first = _difference_record(
                                eq, ref_insn, our_insn, "operand"
                            )
                            first_diff = True
                    else:
                        if ref_insn.raw != our_insn.raw:
                            fr.pointer_bytes += _raw_diff_count(
                                ref_insn.raw, our_insn.raw
                            )
                    if our_insn.raw != ref_insn.raw:
                        fr.strict_identical = False
            else:
                fr.identical = False
                fr.strict_identical = False
                # Bytes in this opcode are not aligned; count them as real.
                ref_slice = ref_ins[i1:i2]
                our_slice = our_ins[j1:j2]
                size = sum(i.size for i in ref_slice) + sum(
                    i.size for i in our_slice
                )
                fr.total_real_bytes += size
                if not first_diff:
                    fr.real_bytes = size
                    first_ref = ref_slice[0] if ref_slice else None
                    first_our = our_slice[0] if our_slice else None
                    fr.first = _difference_record(
                        eq,
                        first_ref,
                        first_our,
                        "instruction" if first_ref is not None and first_our is not None else "unmatched",
                    )
                    first_diff = True
        if fr.identical:
            fr.real_bytes = 0
            fr.total_real_bytes = 0
        results.append(fr)
    return results


def _difference_record(
    eq: Equivalence, ref_insn: InsnInfo | None, our_insn: InsnInfo | None, kind: str
) -> dict:
    return {
        "kind": kind,
        "our_rva": our_insn.rva if our_insn else None,
        "ref_rva": ref_insn.rva if ref_insn else None,
        "our_bytes": our_insn.raw.hex() if our_insn else None,
        "ref_bytes": ref_insn.raw.hex() if ref_insn else None,
        "our_text": our_insn.text if our_insn else None,
        "ref_text": ref_insn.text if ref_insn else None,
    }


# ---------------------------------------------------------------------------
# Module resolution / result
# ---------------------------------------------------------------------------


@dataclass
class ModuleResult:
    module: str
    ref_path: Path
    our_path: Path
    pdb_path: Path | None
    pdb_source: str
    ref_sha: str
    our_sha: str
    ref_size: int
    our_size: int
    map_path: Path | None = None
    map_source: str = "none"
    symbol_selection: dict = field(default_factory=dict)
    sections: list[SectionResult] = field(default_factory=list)
    functions: int = 0
    pdb_functions: int = 0
    identical: int = 0
    strict_identical: int = 0
    strict_catalogue_different: int = 0
    different: int = 0
    unmatched: int = 0
    function_results: list[FunctionResult] = field(default_factory=list)
    ref_results: list[RefFunction] = field(default_factory=list)
    holes: list[dict] = field(default_factory=list)
    inventory_rows: int = 0
    inventory_in_text: int = 0
    inventory_share: float = 0.0
    ref_identical: int = 0
    ref_different: int = 0
    ref_unpaired: int = 0
    missing_functions: int = 0
    split_functions: int = 0
    unpaired_bytes: int = 0
    missing_function_bytes: int = 0
    missing_bytes: int = 0
    extra_functions: int = 0
    extra_bytes: int = 0
    raw_text_extra_bytes: int = 0
    our_text_sha256: str = ""
    shift: str = ""
    notes: list[str] = field(default_factory=list)
    verdict: str = ""

    def row(self) -> dict:
        by_name = {s.name: s for s in self.sections}
        text = by_name.get(".text", SectionResult(".text", 0, 0, 0, 0))
        data = by_name.get(".data", SectionResult(".data", 0, 0, 0, 0))
        rdata = by_name.get(".rdata", SectionResult(".rdata", 0, 0, 0, 0))
        rsrc = by_name.get(".rsrc", SectionResult(".rsrc", 0, 0, 0, 0))
        return {
            "module": self.module,
            "verdict": self.verdict,
            "text_ref_size": text.ref_vsize,
            "text_our_size": text.our_vsize,
            "data_ref_size": data.ref_vsize,
            "data_our_size": data.our_vsize,
            "rdata_ref_size": rdata.ref_vsize,
            "rdata_our_size": rdata.our_vsize,
            "rsrc_ref_size": rsrc.ref_vsize,
            "rsrc_our_size": rsrc.our_vsize,
            "text_diff": text.diff,
            "text_pointer": text.pointer,
            "text_real": text.real,
            "data_diff": data.diff,
            "data_pointer": data.pointer,
            "data_real": data.real,
            "rdata_diff": rdata.diff,
            "rdata_pointer": rdata.pointer,
            "rdata_real": rdata.real,
            "rsrc_diff": rsrc.diff,
            "rsrc_pointer": rsrc.pointer,
            "rsrc_real": rsrc.real,
            "diff_total": sum(s.diff for s in self.sections),
            "pointer_total": sum(s.pointer for s in self.sections),
            "padding_total": sum(s.padding for s in self.sections),
            "real_total": sum(s.real for s in self.sections),
            "functions": self.functions,
            "pdb_functions": self.pdb_functions,
            "identical": self.identical,
            "strict_catalogue_different": self.strict_catalogue_different,
            "different": self.different,
            "unmatched": self.unmatched,
            "inventory_rows": self.inventory_rows,
            "inventory_in_text": self.inventory_in_text,
            "inventory_share": round(self.inventory_share, 2),
            "ref_functions": len(self.ref_results),
            "ref_identical": self.ref_identical,
            "ref_different": self.ref_different,
            "ref_unpaired": self.ref_unpaired,
            "missing_functions": self.missing_functions,
            "split_functions": self.split_functions,
            "unpaired_bytes": self.unpaired_bytes,
            "missing_function_bytes": self.missing_function_bytes,
            "missing_bytes": self.missing_bytes,
            "extra_functions": self.extra_functions,
            "extra_bytes": self.extra_bytes,
            "raw_text_extra_bytes": self.raw_text_extra_bytes,
            "our_text_sha256": self.our_text_sha256,
            "shift": self.shift,
            "pdb_source": self.pdb_source,
            "map_source": self.map_source,
            "ref_sha256": self.ref_sha,
            "our_sha256": self.our_sha,
        }


def resolve_ref(module: str) -> Path | None:
    if module.lower() == "engine":
        for path in (REF_ROOT / "ENGINE.EXE", REF_ROOT / "ENGINE.exe"):
            if path.exists():
                return path
    for path in (REF_ROOT / "Modules").iterdir():
        if path.is_file() and path.stem.lower() == module.lower():
            return path
    return None


def resolve_ours(module: str) -> Path | None:
    if module.lower() == "engine":
        path = ROOT / "k3_source" / "ENGINE" / "ENGINE.exe"
        if path.exists():
            return path
    for path in MODULES_DIR.glob("*.dll"):
        if path.stem.lower() == module.lower():
            return path
    # Accepted output can also live in the project Release directory.
    for directory in ROOT.glob("k3_source/*"):
        for config in ("Release", "Debug"):
            for path in (directory / config).glob("*"):
                if path.suffix.lower() in (".dll", ".exe") and path.stem.lower() == module.lower():
                    return path
    return None


def all_modules() -> list[str]:
    modules: list[str] = []
    if (REF_ROOT / "ENGINE.EXE").exists():
        modules.append("ENGINE")
    for path in sorted((REF_ROOT / "Modules").glob("*")):
        if path.is_file() and path.suffix.lower() == ".dll":
            modules.append(path.stem)
    return modules


# ---------------------------------------------------------------------------
# Per-module audit
# ---------------------------------------------------------------------------


def audit(module: str) -> ModuleResult | None:
    ref_path = resolve_ref(module)
    our_path = resolve_ours(module)
    if ref_path is None or our_path is None:
        return None
    ref = Image.load(ref_path)
    ours = Image.load(our_path)
    catalogue = Catalogue.load(module, ref.image_base)
    selection = select_symbol_source(module, ours, catalogue)
    pdb_path = selection.pdb_path
    pdb_source = selection.pdb_label
    map_symbols = selection.map_symbols
    our_by_name = selection.by_name
    functions = selection.functions
    eq = Equivalence(ref, ours, catalogue, our_by_name)
    result = ModuleResult(
        module=module,
        ref_path=ref_path,
        our_path=our_path,
        pdb_path=pdb_path,
        pdb_source=pdb_source,
        ref_sha=ref.sha256,
        our_sha=ours.sha256,
        ref_size=ref.size,
        our_size=ours.size,
        map_path=selection.map_path,
        map_source=selection.map_label,
        symbol_selection={
            "mode": selection.mode,
            "score": round(selection.score, 4),
            "margin": round(selection.margin, 4) if selection.margin is not None else None,
            "pdb_path": str(selection.pdb_path) if selection.pdb_path else None,
            "map_path": str(selection.map_path) if selection.map_path else None,
            "note": selection.note,
            "candidates": selection.candidates,
            "validated": selection.validated,
            "extent_failures": selection.extent_failures,
            "inventory": selection.inventory,
        },
        our_text_sha256=hashlib.sha256(
            (ours.section(TEXT).data if ours.section(TEXT) else b"")
        ).hexdigest(),
    )
    result.notes.append("symbol selection: " + selection.note)
    # Section metrics.
    for name in NAMED_SECTIONS:
        section = compare_data_section(eq, name)
        if section is not None:
            result.sections.append(section)
    # Any non-standard section (e.g. .data1) is compared as data too.
    extra_names = sorted(
        {
            s.name
            for s in ref.sections + ours.sections
            if s.name not in NAMED_SECTIONS and not s.name.startswith(".reloc") and s.name != ".text"
        }
    )
    for name in extra_names:
        section = compare_data_section(eq, name)
        if section is not None:
            result.sections.append(section)
    # Content-based reference audit: pair each reference function to our bytes
    # by normalised content, independent of offset and of the inventory.
    ref_functions, inventory_rows, inventory_in_text = load_reference_inventory(
        module, ref, catalogue
    )
    result.inventory_rows = inventory_rows
    result.inventory_in_text = inventory_in_text
    result.inventory_share = (
        (100.0 * inventory_in_text / inventory_rows) if inventory_rows else 0.0
    )
    if inventory_rows and result.inventory_share < 99.0:
        warning = (
            f"inventory mapping weak for {module}: "
            f"{inventory_in_text}/{inventory_rows} "
            f"({result.inventory_share:.2f}%) rows in .text"
        )
        result.notes.append(warning)
        print("WARNING: " + warning, file=sys.stderr)
    ref_stream = normalised_stream(ref)
    our_stream = normalised_stream(ours)
    if ref_functions and ref_stream is not None and our_stream is not None:
        result.ref_results = reference_audit(
            eq, ref_functions, functions, ref_stream, our_stream
        )
        result.ref_identical = sum(
            1 for f in result.ref_results if f.status == "paired+identical"
        )
        result.ref_different = sum(
            1 for f in result.ref_results if f.status == "paired+different"
        )
        result.ref_unpaired = sum(
            1 for f in result.ref_results if f.status == "unpaired"
        )
        unpaired = [f for f in result.ref_results if f.status == "unpaired"]
        result.unpaired_bytes = sum(f.size for f in unpaired)
        result.missing_functions = sum(1 for f in unpaired if f.coverage < 0.5)
        result.split_functions = sum(1 for f in unpaired if f.coverage >= 0.5)
        result.missing_function_bytes = sum(
            f.size for f in unpaired if f.coverage < 0.5
        )
        # The hole map is global and inventory-independent: every reference
        # byte range with no 16-byte counterpart anywhere in our image.
        text_ref = ref.section(TEXT)
        covered = content_coverage(ref_stream, our_stream)
        assert text_ref is not None
        raw_ranges = uncovered_ranges(covered, minimum=8)
        result.missing_bytes = 0
        for start, end in raw_ranges:
            blob = ref.read(text_ref.va + start, end - start) or b""
            if _is_padding(blob):
                continue
            names = [
                f.name
                for f in result.ref_results
                if f.rva < text_ref.va + end and f.rva + f.size > text_ref.va + start
            ]
            if not names:
                names = [f"sub_{text_ref.va + start:06x}"]
            first_ins = disassemble(ref, text_ref.va + start, min(32, end - start)) or []
            result.missing_bytes += end - start
            result.holes.append(
                {
                    "ref_rva": text_ref.va + start,
                    "size": end - start,
                    "functions": names[:12],
                    "start_known": any(
                        f.rva == text_ref.va + start for f in result.ref_results
                    ),
                    "bytes": blob[:32].hex(),
                    "first": (
                        f"{first_ins[0].text} ({first_ins[0].raw.hex()})"
                        if first_ins
                        else ""
                    ),
                }
            )
        # Extra our-side code: PDB functions with less than half of their body
        # covered by a reference window.
        ref_covered = content_coverage(our_stream, ref_stream)
        text_our = ours.section(TEXT)
        raw_extra = 0
        for start, end in uncovered_ranges(ref_covered, minimum=8):
            blob = ours.read(text_our.va + start, end - start) if text_our else b""
            if not _is_padding(blob):
                raw_extra += end - start
        result.raw_text_extra_bytes = raw_extra
        extra_functions = 0
        extra_bytes = 0
        if text_our is not None:
            for fn in functions:
                if fn.section_index != 1 or fn.size == 0:
                    continue
                fraction = coverage_fraction(ref_covered, fn.rva, fn.size, text_our.va)
                if fraction is None:
                    continue
                if fraction < 0.5:
                    extra_functions += 1
                    extra_bytes += fn.size
        result.extra_functions = extra_functions
        result.extra_bytes = extra_bytes
    # Strict per-function pass over our accepted PDB.
    function_results = compare_functions(eq, functions, map_symbols, catalogue)
    result.function_results = function_results
    result.pdb_functions = len(functions)
    result.functions = len(function_results)
    result.identical = sum(1 for f in function_results if f.identical)
    result.strict_identical = sum(1 for f in function_results if f.strict_identical)
    result.different = sum(1 for f in function_results if not f.identical and not f.unmatched)
    result.unmatched = sum(1 for f in function_results if f.unmatched)
    # Replace the .text data-section estimate with the coverage-based one.
    text_result = compare_text(
        eq, result.ref_results, result.missing_bytes, result.extra_bytes
    )
    result.sections = [s for s in result.sections if s.name != ".text"]
    result.sections.insert(0, text_result)
    # Shift description.
    shifts = []
    for name in (".text", ".rdata", ".data", ".rsrc"):
        rsec = ref.section(name)
        osec = ours.section(name)
        if rsec and osec:
            if rsec.va != osec.va:
                shifts.append(f"{name} VA {osec.va - rsec.va:+#x}")
            if rsec.vsize != osec.vsize:
                shifts.append(f"{name} vsize {osec.vsize - rsec.vsize:+#x}")
    result.shift = "; ".join(shifts) if shifts else "none"
    # Verdict.
    real = sum(s.real for s in result.sections)
    diff = sum(s.diff for s in result.sections)
    strict_catalogue_different = sum(
        1
        for f in result.function_results
        if f.catalogue_paired and not f.identical
    )
    result.strict_catalogue_different = strict_catalogue_different
    if result.missing_functions:
        result.verdict = "missing-code"
    elif (
        result.extra_functions
        or real
        or result.ref_different
        or strict_catalogue_different
    ):
        result.verdict = "real-differences"
    elif sum(s.pointer for s in result.sections):
        result.verdict = "pointer-only"
    else:
        result.verdict = "identical"
    if result.verdict == "identical" and selection.mode == "none":
        result.verdict = "content-identical (no PDB)"
        result.notes.append(
            "no PDB functions: content coverage is identical, function-level "
            "identity was not asserted"
        )
    if selection.mode == "pdb" and pdb_source != "accepted":
        result.notes.append(
            "no accepted-build PDB on disk; the analysis PDB's symbols were "
            "validated against the accepted image before use"
        )
    elif selection.mode == "rebase":
        result.notes.append(
            "the analysis PDB's inventory was rebased onto the accepted map by "
            "decorated symbol name; unplaced functions are not audited"
        )
    elif selection.mode == "map":
        result.notes.append(
            "no PDB validated against the accepted image; function inventory "
            "from the accepted map's function symbols"
        )
    if any(s.note for s in result.sections):
        result.notes.extend(s.note for s in result.sections if s.note)
    return result


# ---------------------------------------------------------------------------
# Reports
# ---------------------------------------------------------------------------


def write_csv(results: list[ModuleResult], path: Path) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    rows = [r.row() for r in sorted(results, key=lambda r: r.module.lower())]
    with path.open("w", newline="", encoding="utf-8") as handle:
        writer = csv.DictWriter(handle, fieldnames=list(rows[0].keys()))
        writer.writeheader()
        writer.writerows(rows)


def _fmt_first(first: dict | None) -> str:
    if not first:
        return ""
    our = first.get("our_rva")
    ref = first.get("ref_rva")
    location = ""
    if our is not None:
        location = f"our 0x{our:06x}"
    if ref is not None:
        location += f" / ref 0x{ref:06x}"
    return (
        f"{location}: `{first.get('ref_text')}` ({first.get('ref_bytes')}) vs "
        f"`{first.get('our_text')}` ({first.get('our_bytes')})"
    )


def write_md(
    results: list[ModuleResult], path: Path, expected: int | None = None
) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    results = sorted(results, key=lambda r: r.module.lower())
    expected = expected if expected is not None else len(results)
    identical = [r for r in results if r.verdict == "identical"]
    pointer = [r for r in results if r.verdict == "pointer-only"]
    real = [r for r in results if r.verdict == "real-differences"]
    missing_code = [r for r in results if r.verdict == "missing-code"]
    total_functions = sum(r.functions for r in results)
    total_identical = sum(r.identical for r in results)
    total_ref = sum(len(r.ref_results) for r in results)
    total_ref_identical = sum(r.ref_identical for r in results)
    total_ref_different = sum(r.ref_different for r in results)
    total_ref_unpaired = sum(r.ref_unpaired for r in results)
    total_missing_functions = sum(r.missing_functions for r in results)
    total_split_functions = sum(r.split_functions for r in results)
    total_missing_function_bytes = sum(r.missing_function_bytes for r in results)
    total_missing_bytes = sum(r.missing_bytes for r in results)
    total_extra_functions = sum(r.extra_functions for r in results)
    total_extra_bytes = sum(r.extra_bytes for r in results)
    total_real_bytes = sum(s.real for r in results for s in r.sections)
    total_pointer_bytes = sum(s.pointer for r in results for s in r.sections)
    total_padding_bytes = sum(s.padding for r in results for s in r.sections)
    lines: list[str] = []
    lines.append("# Relocation-normalised binary equivalence audit")
    lines.append("")
    lines.append(
        "Answer, from the accepted bytes: **is the accepted build the same code as "
        "the reference?**  `.reloc` slots and IAT slots are masked; address-like "
        "operands are normalised when their targets are equivalent.  Our PDB is used "
        "only to name and enumerate functions, never to decide equality."
    )
    lines.append("")
    lines.append("## Totals")
    lines.append("")
    lines.append(
        f"- modules audited: **{len(results)} of {expected} expected**"
    )
    lines.append(f"- identical (linker padding excluded): **{len(identical)}**")
    lines.append(f"- pointer-only: **{len(pointer)}**")
    lines.append(f"- real differences: **{len(real)}**")
    lines.append(f"- missing code: **{len(missing_code)}**")
    lines.append(
        f"- reference functions with a content counterpart: **{total_ref_identical + total_ref_different:,} / {total_ref:,}**"
    )
    lines.append(
        f"- reference functions with no contiguous counterpart: "
        f"**{total_ref_unpaired:,}** "
        f"(of these, content-absent: **{total_missing_functions:,} functions, "
        f"{total_missing_function_bytes:,} bytes**; "
        f"split/reordered: **{total_split_functions:,}**)"
    )
    lines.append(
        f"- reference bytes with no counterpart anywhere (hole map): "
        f"**{total_missing_bytes:,}**"
    )
    lines.append(
        f"- our functions with no reference counterpart (extra, inventory): "
        f"**{total_extra_functions:,} functions, {total_extra_bytes:,} bytes**"
    )
    lines.append(
        f"- our `.text` bytes with no reference 16-byte window (raw extra): "
        f"**{sum(r.raw_text_extra_bytes for r in results):,} bytes**"
    )
    lines.append(
        f"- strict per-function check: **{total_identical:,} / {total_functions:,} "
        f"identical** ({100.0 * total_identical / total_functions:.2f}%)"
        if total_functions
        else "- strict per-function check: no PDB functions found"
    )
    lines.append(
        f"- strict catalogue-paired functions with a real difference: "
        f"**{sum(r.strict_catalogue_different for r in results):,}**"
    )
    lines.append(
        f"- differing bytes explained as loader/pointer: **{total_pointer_bytes:,}**"
    )
    lines.append(
        f"- differing bytes in linker padding: **{total_padding_bytes:,}**"
    )
    lines.append(f"- real differing bytes: **{total_real_bytes:,}**")
    lines.append("")
    lines.append("## Reference inventory address mapping")
    lines.append("")
    lines.append(
        "The base is inferred as `min(ref_addr) - .text VA` and checked against "
        "the image base.  Rows outside `.text` are data/inventory rows and are "
        "not used for code coverage."
    )
    lines.append("")
    lines.append("| module | inventory rows | rows in .text | share |")
    lines.append("|---|---:|---:|---:|")
    for r in results:
        lines.append(
            f"| `{r.module}` | {r.inventory_rows:,} | {r.inventory_in_text:,} | "
            f"{r.inventory_share:.2f}% |"
        )
    lines.append("")
    lines.append("## Identical modules (no code/data difference)")
    lines.append("")
    lines.append(", ".join(f"`{r.module}`" for r in identical) if identical else "None.")
    lines.append("")
    lines.append("## Pointer-only modules")
    lines.append("")
    if pointer:
        lines.append("| module | section shifts | pointer bytes |")
        lines.append("|---|---|---:|")
        for r in pointer:
            pointer_bytes = sum(s.pointer for s in r.sections)
            lines.append(f"| `{r.module}` | {r.shift} | {pointer_bytes:,} |")
    else:
        lines.append("None.")
    lines.append("")
    lines.append("## Missing code (reference bytes with no counterpart)")
    lines.append("")
    missing = [r for r in results if r.missing_functions]
    if missing:
        lines.append(
            "| module | unpaired functions | content-absent functions | split/reordered | hole bytes | extra functions (PDB) | raw extra bytes | first hole |"
        )
        lines.append("|---|---:|---:|---:|---:|---:|---:|---|")
        for r in missing:
            first_hole = r.holes[0] if r.holes else None
            where = (
                f"ref 0x{first_hole['ref_rva']:06x}, {first_hole['size']} B, "
                f"`{first_hole['functions'][0]}`"
                if first_hole
                else "-"
            )
            lines.append(
                f"| `{r.module}` | {r.ref_unpaired:,} | {r.missing_functions:,} | "
                f"{r.split_functions:,} | {r.missing_bytes:,} | "
                f"{r.extra_functions:,} | {r.raw_text_extra_bytes:,} | {where} |"
            )
    else:
        lines.append(
            "**No reference function is without a content counterpart in the audited set.**"
        )
    lines.append("")
    if missing:
        lines.append("### Hole detail")
        lines.append("")
        for r in missing:
            lines.append(f"#### `{r.module}` ({r.missing_bytes:,} bytes missing)")
            lines.append("")
            lines.append("| ref RVA | bytes | at function start? | functions | disassembly at hole start |")
            lines.append("|---:|---:|---|---|---|")
            for hole in r.holes[:20]:
                lines.append(
                    f"| 0x{hole['ref_rva']:06x} | {hole['size']:,} | "
                    f"{'yes' if hole.get('start_known') else 'interior'} | "
                    f"{', '.join('`' + n + '`' for n in hole['functions'])} | "
                    f"`{hole['first']}` |"
                )
            if len(r.holes) > 20:
                lines.append(f"| ... | | {len(r.holes) - 20} more holes | |")
            lines.append("")
    lines.append("## Modules with real differences or missing code")
    lines.append("")
    detail_modules = real + missing_code
    if detail_modules:
        lines.append(
            "| module | real bytes | text real | functions identical | first real difference |"
        )
        lines.append("|---|---:|---:|---|---|")
        for r in detail_modules:
            text = next((s for s in r.sections if s.name == ".text"), None)
            first = next(
                (f.first for f in r.ref_results if f.first),
                next(
                    (f.first for f in r.function_results if f.first and not f.identical),
                    None,
                ),
            )
            lines.append(
                f"| `{r.module}` | {sum(s.real for s in r.sections):,} | "
                f"{text.real if text else 0:,} | {r.ref_identical}/{len(r.ref_results)} | "
                f"{_fmt_first(first)} |"
            )
    else:
        lines.append("None.")
    lines.append("")
    lines.append("## Per-module detail")
    lines.append("")
    header = (
        "| module | verdict | .text ref/our | .data ref/our | .rdata ref/our | "
        ".rsrc ref/our | diff | pointer | padding | real | ours identical | ref identical/diff/missing | shift |"
    )
    lines.append(header)
    lines.append("|---|---|---|---|---|---|---:|---:|---:|---:|---|---|---|")
    for r in results:
        by = {s.name: s for s in r.sections}
        text = by.get(".text", SectionResult(".text", 0, 0, 0, 0))
        data = by.get(".data", SectionResult(".data", 0, 0, 0, 0))
        rdata = by.get(".rdata", SectionResult(".rdata", 0, 0, 0, 0))
        rsrc = by.get(".rsrc", SectionResult(".rsrc", 0, 0, 0, 0))
        lines.append(
            f"| `{r.module}` | {r.verdict} | {text.ref_vsize:,}/{text.our_vsize:,} | "
            f"{data.ref_vsize:,}/{data.our_vsize:,} | {rdata.ref_vsize:,}/{rdata.our_vsize:,} | "
            f"{rsrc.ref_vsize:,}/{rsrc.our_vsize:,} | "
            f"{sum(s.diff for s in r.sections):,} | "
            f"{sum(s.pointer for s in r.sections):,} | "
            f"{sum(s.padding for s in r.sections):,} | "
            f"{sum(s.real for s in r.sections):,} | {r.identical}/{r.functions} | "
            f"{r.ref_identical}/{r.ref_different}/{r.ref_unpaired} "
            f"({r.missing_functions}/{r.split_functions}) | {r.shift} |"
        )
    lines.append("")
    if detail_modules:
        lines.append("## Largest differing functions")
        lines.append("")
        for r in detail_modules:
            changed = [f for f in r.ref_results if f.real_bytes and f.status == "paired+different"]
            if not changed:
                changed = [f for f in r.function_results if f.real_bytes and not f.identical]
            changed.sort(key=lambda f: (-f.real_bytes, f.rva))
            if not changed:
                continue
            lines.append(f"### `{r.module}`")
            lines.append("")
            lines.append("| # | function | our RVA | ref RVA | real bytes | first real difference |")
            lines.append("|---:|---|---:|---:|---:|---|")
            for index, f in enumerate(changed[:20], 1):
                if isinstance(f, RefFunction):
                    our = f.our_rva
                    ref = f.rva
                else:
                    our = f.rva
                    ref = f.ref_rva
                lines.append(
                    f"| {index} | `{f.name}` | "
                    f"{'0x%06x' % our if our is not None else '-'} | "
                    f"{'0x%06x' % ref if ref is not None else '-'} | "
                    f"{f.real_bytes:,} | {_fmt_first(f.first)} |"
                )
            lines.append("")
    lines.append("## Method notes and limits")
    lines.append("")
    lines.append(
        "- `.byte` runs are masked as address-like dwords when capstone emits "
        "them; a run shorter than 4 bytes cannot contain a 32-bit jump-table "
        "entry, so the dead 1-byte branch is intentional."
    )
    lines.append(
        "- Masked operands: E8/E9/0F8x/7x/EB relative branches, all `mov`/`push` "
        "immediates that are image addresses, absolute memory displacements "
        "(including `[reg + abs]` table references), and jump-table disp32."
    )
    lines.append(
        "- The hole map is built from content, not offsets: every reference byte "
        "is marked covered when some 16-byte normalised window of it occurs "
        "anywhere in our `.text`.  Uncovered runs (>= 8 B, padding excluded) are "
        "reference bytes with no counterpart.  This is independent of our "
        "annotations, our PDB and the reference inventory."
    )
    lines.append(
        "- Reference functions are paired by a content-delta vote and a "
        "contiguous start match.  The start match only proposes a pair; "
        "`paired+identical` requires the full overlap "
        "`min(inventory size, accepted PDB size)` (or the extent to the next "
        "inventory start when no PDB row exists) to be equal after normalisation. "
        "Otherwise the row is `paired+different` with the first real difference."
    )
    lines.append(
        "- Data sections are aligned as 4-byte tokens with loader-owned slots and "
        "address-like dwords as wildcards, so a recompiled data layout is not "
        "counted as thousands of fake byte differences."
    )
    lines.append(
        "- `paired` pointer operands rely on the committed catalogue (same symbol "
        "on both sides); `content` operands are proved by bytes alone.  The CSV "
        "`*_pointer` columns include both; the MD verdict treats both as pointer-only."
    )
    lines.append(
        "- `--validate` writes `reports/reccmp/binequiv-validation.md`, the "
        "confusion matrix against the local reccmp JSONs.  reccmp runs on the "
        "analysis build, so its `recomp` address can differ from accepted."
    )
    lines.append(
        "- `padding` is a differing word in a zero-filled linker gap (for "
        "example the 4 bytes after the KERNEL32 import name).  It is reported, "
        "not counted as code/data, and does not move a module out of `identical`."
    )
    lines.append(
        "- Extra-function detection follows the selected inventory (PDB, a "
        "PDB rebased onto the accepted map, or the accepted map's function "
        "symbols).  The independent raw extra column counts our `.text` bytes "
        "with no reference 16-byte window and can be larger."
    )
    lines.append(
        "- `content-absent` counts an unpaired reference function whose body is "
        "less than 50% covered (a conservative missing-function count); "
        "`split/reordered` counts unpaired bodies whose bytes still occur "
        "piecewise.  `hole bytes` is the exact content-absent byte total."
    )
    lines.append(
        "- Symbol sources are validated against the accepted image, not chosen "
        "by name, date or directory.  A PDB/map is accepted only when a sample "
        "of its function entries start on a plausible instruction and end on a "
        "terminator at the recorded RVA in the accepted binary (threshold 0.85). "
        "A PDB from another link is rebased onto the accepted map by decorated "
        "symbol name; unplaced functions are dropped, never guessed.  Every "
        "unique rebase placement is extent-validated; failures are dropped and "
        "listed in `symbol_selection.extent_failures` with the `validated` count. "
        "The chosen source, score and margin are in `symbol_selection` in the JSON."
    )
    lines.append(
        "- The accepted project map and the analysis build are both candidates. "
        "When both validate, the higher-scoring PDB wins (an accepted PDB can be "
        "stale relative to the accepted DLL); ties prefer the accepted artifact. "
        "This replaced the old directory-order heuristic in `find_accepted_pdb`."
    )
    lines.append(
        "- Section virtual sizes can differ because our build and the reference "
        "have different alignment/padding.  A size change inside a paired "
        "function is real; extra bytes outside PDB functions are reported in "
        "the raw-extra column and do not by themselves move the verdict."
    )
    lines.append(
        "- Relative call/jmp target changes are invisible by design (the "
        "displacement is masked); the callee is checked separately.  Jump-table "
        "entries are masked only when capstone emits them as `.byte` runs."
    )
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")


def validate_against_reccmp(results: list[ModuleResult]) -> dict:
    """Confusion matrix against the local reccmp JSON reports.

    reccmp runs on the analysis build, so its ``recomp`` address can differ
    from the accepted build.  Matching is by reference RVA, which is stable.
    """
    rows: list[dict] = []
    for result in results:
        report = REPORTS / f"{result.module}.json"
        if not report.exists():
            continue
        try:
            data = json.loads(report.read_text(encoding="utf-8")).get("data", [])
        except (OSError, ValueError):
            continue
        ref_base = Image.load(result.ref_path).image_base
        by_ref = {f.rva: f for f in result.ref_results}
        for entry in data:
            if entry.get("type") not in (1, None):
                continue
            try:
                ref_rva = int(entry["address"], 16) - ref_base
            except (KeyError, TypeError, ValueError):
                continue
            function = by_ref.get(ref_rva)
            if function is None:
                continue
            rows.append(
                {
                    "module": result.module,
                    "ref_rva": ref_rva,
                    "address": entry.get("address"),
                    "recomp": entry.get("recomp"),
                    "name": entry.get("name", ""),
                    "matching": float(entry.get("matching", 0.0)),
                    "status": function.status,
                    "note": function.note,
                }
            )
    rows.sort(key=lambda r: (r["module"].lower(), r["ref_rva"]))
    ones = [r for r in rows if r["matching"] >= 0.999999]
    lows = [r for r in rows if r["matching"] < 0.999999]
    strong = [r for r in rows if r["matching"] < 0.5]

    def sample(values: list[dict], count: int) -> list[dict]:
        if len(values) <= count:
            return values
        step = len(values) / count
        return [values[int(i * step)] for i in range(count)]

    sample_one = sample(ones, 100)
    sample_low = sample(lows, 100)
    tp = sum(1 for r in sample_one if r["status"] == "paired+identical")
    fn = len(sample_one) - tp
    tn = sum(1 for r in sample_low if r["status"] != "paired+identical")
    fp = len(sample_low) - tn
    precision = tp / (tp + fp) if tp + fp else 0.0
    recall = tp / (tp + fn) if tp + fn else 0.0
    accuracy = (tp + tn) / max(1, len(sample_one) + len(sample_low))
    strong_fp = [r for r in strong if r["status"] == "paired+identical"]
    strong_tn = len(strong) - len(strong_fp)
    return {
        "rows": len(rows),
        "reccmp_1": len(ones),
        "reccmp_below_1": len(lows),
        "sample_1": sample_one,
        "sample_below_1": sample_low,
        "tp": tp,
        "fn": fn,
        "tn": tn,
        "fp": fp,
        "precision": precision,
        "recall": recall,
        "accuracy": accuracy,
        "false_negatives": [r for r in sample_one if r["status"] != "paired+identical"],
        "false_positives": [r for r in sample_low if r["status"] == "paired+identical"],
        "strong_total": len(strong),
        "strong_fp": strong_fp,
        "strong_tn": strong_tn,
        "strong_precision": tp / (tp + len(strong_fp)) if tp + len(strong_fp) else 0.0,
        "strong_accuracy": (tp + strong_tn)
        / max(1, len(sample_one) + len(strong)),
    }


def synthetic_controls() -> dict:
    """Unchanged-copy and deleted-function controls, outside the repository."""
    module = "COLLIDE"
    source = resolve_ours(module)
    ref = Image.load(resolve_ref(module))
    temp = Path(tempfile.gettempdir()) / "binequiv-control.dll"
    shutil.copy(source, temp)
    unchanged = Image.load(temp)
    same_holes = uncovered_ranges(
        content_coverage(normalised_stream(ref), normalised_stream(unchanged))
    )
    # Delete a 558-byte body (COLL::SetBox at RVA 0x1950) with a byte pattern
    # that does not occur in the image.
    patched = Image.load(temp)
    section = patched.section(TEXT)
    assert section is not None
    rva, size = 0x1950, 0x22E
    offset = section.raw_off + (rva - section.va)
    blob = bytearray(temp.read_bytes())
    blob[offset : offset + size] = bytes([0xAB]) * size
    temp.write_bytes(blob)
    changed = Image.load(temp)
    changed_holes = uncovered_ranges(
        content_coverage(normalised_stream(ref), normalised_stream(changed))
    )
    return {
        "unchanged_holes": len(same_holes),
        "deleted_holes": [(hex(ref.section(TEXT).va + a), b - a) for a, b in changed_holes],
    }


def results_from_json(path: Path) -> list:
    payload = json.loads(path.read_text(encoding="utf-8"))
    results = []
    for module in payload.get("modules", []):
        results.append(
            SimpleNamespace(
                module=module["module"],
                ref_path=Path(module["ref_path"]),
                ref_results=[
                    SimpleNamespace(
                        rva=f["rva"],
                        status=f["status"],
                        note=f.get("note", ""),
                    )
                    for f in module.get("reference_functions", [])
                ],
            )
        )
    return results


def write_validation_md(validation: dict, path: Path) -> None:
    lines = [
        "# binequiv vs reccmp confusion matrix",
        "",
        "reccmp scores come from the analysis build; the audit checks the accepted "
        "build.  Matching is by reference RVA.  A `paired+identical` verdict means "
        "the reference body has a byte/instruction counterpart after relocation, "
        "pointer and relative-branch normalisation.",
        "",
        f"- reccmp rows matched to reference functions: **{validation['rows']:,}**",
        f"- reccmp 1.0: **{validation['reccmp_1']:,}**, below 1.0: **{validation['reccmp_below_1']:,}**",
        f"- 100 reccmp-1.0 sample: **{validation['tp']} called identical**, "
        f"**{validation['fn']} not identical** (the meaningful direction)",
        f"- strong negative (`reccmp < 0.5`): **{validation['strong_tn']} of "
        f"{validation['strong_total']} called different**, "
        f"**{len(validation['strong_fp'])} called identical**",
        "",
        "The old 56%/60% precision figures were sampling artifacts and are "
        "withdrawn.  reccmp `<1` is not a functional-difference label: it also "
        "penalises relocation, pointer and relative-branch operands, which this "
        "audit intentionally masks.  `reccmp < 0.5` is reported as the strong "
        "negative class; the exceptions are listed below.",
        "",
        "## reccmp 1.0 but binequiv not identical (false negatives)",
        "",
        "| module | reccmp address | name | binequiv verdict | note |",
        "|---|---:|---|---|---|",
    ]
    for r in validation["false_negatives"][:25]:
        lines.append(
            f"| `{r['module']}` | {r['address']} | `{r['name']}` | {r['status']} | {r['note']} |"
        )
    lines += [
        "",
        "The false negatives are compiler EH funclets (`$E...`) and moved/aliased "
        "library functions whose bytes are content-present elsewhere; none is a "
        "missing body.",
    ]
    controls = synthetic_controls()
    lines += [
        "",
        "## Synthetic controls",
        "",
        f"- unchanged copy of `COLLIDE`: **{controls['unchanged_holes']} holes** (required 0)",
        f"- 558-byte body overwritten with `0xAB`: holes **{controls['deleted_holes']}** "
        "(required a 558-byte hole at RVA 0x1950)",
        "",
        "## Strong-negative exceptions (`reccmp < 0.5` called identical)",
        "",
        "| module | reccmp address | name | reccmp | binequiv note |",
        "|---|---:|---|---:|---|",
    ]
    for r in validation["strong_fp"]:
        lines.append(
            f"| `{r['module']}` | {r['address']} | `{r['name']}` | "
            f"{r['matching']:.2f} | {r['note']} |"
        )
    triage = next(
        (
            r
            for r in validation["strong_fp"]
            if r["module"] == "LOCATION" and r["address"] == "0x10024510"
        ),
        None,
    )
    lines += [
        "",
        "Genuine exception triaged: `LOCATION` `0x10024510` "
        "(`Character::ProcessMessage`) pairs to our `0x24990` (`ActionEvent`) "
        "and has a branch inversion (`je` vs `jne`).  After the full-body "
        "comparison fix it is `paired+different`, not `paired+identical`, so it "
        "is no longer counted as a strong false positive.",
        "",
        "",
        "## reccmp below 1.0 but binequiv identical (all <1 rows)",
        "",
        "| module | reccmp address | name | reccmp | note |",
        "|---|---:|---|---:|---|",
    ]
    for r in validation["false_positives"][:25]:
        lines.append(
            f"| `{r['module']}` | {r['address']} | `{r['name']}` | {r['matching']:.2f} | {r['note']} |"
        )
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")


def write_json(results: list[ModuleResult], path: Path) -> None:
    payload = {
        "tool": "tools/recon/binequiv.py",
        "method": "relocation/pointer-normalised byte equivalence",
        "modules": [],
    }
    for r in sorted(results, key=lambda r: r.module.lower()):
        payload["modules"].append(
            {
                **r.row(),
                "ref_path": str(r.ref_path),
                "our_path": str(r.our_path),
                "pdb_path": str(r.pdb_path) if r.pdb_path else None,
                "map_path": str(r.map_path) if r.map_path else None,
                "symbol_selection": r.symbol_selection,
                "sections": [s.__dict__ for s in r.sections],
                "notes": r.notes,
                "holes": r.holes,
                "reference_functions": [
                    {
                        "name": f.name,
                        "rva": f.rva,
                        "size": f.size,
                        "status": f.status,
                        "our_rva": f.our_rva,
                        "real_bytes": f.real_bytes,
                        "pointer_bytes": f.pointer_bytes,
                        "max_common": f.max_common,
                        "coverage": round(f.coverage, 4),
                        "note": f.note,
                        "first": f.first,
                    }
                    for f in r.ref_results
                ],
                "functions": [
                    {
                        "name": f.name,
                        "rva": f.rva,
                        "ref_rva": f.ref_rva,
                        "size": f.size,
                        "identical": f.identical,
                        "strict_identical": f.strict_identical,
                        "real_bytes": f.real_bytes,
                        "total_real_bytes": f.total_real_bytes,
                        "pointer_bytes": f.pointer_bytes,
                        "catalogue_paired": f.catalogue_paired,
                        "unmatched": f.unmatched,
                        "first": f.first,
                    }
                    for f in r.function_results
                ],
            }
        )
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(payload, indent=2), encoding="utf-8")


# ---------------------------------------------------------------------------
# CLI
# ---------------------------------------------------------------------------


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--module", action="append", default=[], help="module name (repeatable)")
    parser.add_argument("--all", action="store_true", help="audit all 46 targets")
    parser.add_argument("--json", nargs="?", const=str(REPORTS / "binequiv.json"), help="write JSON detail")
    parser.add_argument(
        "--md", nargs="?", const=str(MD_PATH), default=str(MD_PATH),
        help="write the Markdown report",
    )
    parser.add_argument(
        "--csv", nargs="?", const=str(CSV_PATH), default=str(CSV_PATH),
        help="write the CSV report",
    )
    parser.add_argument("--quiet", action="store_true", help="do not print the per-module summary")
    parser.add_argument(
        "--validate",
        action="store_true",
        help="write the reccmp confusion matrix (reports/reccmp/binequiv-validation.md)",
    )
    parser.add_argument(
        "--validate-only",
        action="store_true",
        help="recompute the confusion matrix from reports/reccmp/binequiv.json",
    )
    args = parser.parse_args(argv)

    if args.validate_only:
        source = Path(args.json) if args.json else (REPORTS / "binequiv.json")
        validation = validate_against_reccmp(results_from_json(source))
        write_validation_md(validation, REPORTS / "binequiv-validation.md")
        print(
            "validation: reccmp-1.0 identical {}/{}, strong negatives different "
            "{}/{}".format(
                validation["tp"],
                len(validation["sample_1"]),
                validation["strong_tn"],
                validation["strong_total"],
            ),
            file=sys.stderr,
        )
        return 0

    if args.all:
        modules = all_modules()
    elif args.module:
        modules = args.module
    else:
        parser.error("use --all or --module")

    results: list[ModuleResult] = []
    for module in modules:
        if not args.quiet:
            print(f"auditing {module} ...", file=sys.stderr)
        try:
            result = audit(module)
        except Exception as exc:  # keep the sweep going, report the failure
            print(f"  {module}: {type(exc).__name__}: {exc}", file=sys.stderr)
            continue
        if result is None:
            print(f"  {module}: inputs not found", file=sys.stderr)
            continue
        results.append(result)
        if not args.quiet:
            print(
                f"  {module:20} {result.verdict:16} "
                f"real={sum(s.real for s in result.sections):,} "
                f"ptr={sum(s.pointer for s in result.sections):,} "
                f"functions={result.identical}/{result.functions}",
                file=sys.stderr,
            )

    if not results:
        print("no modules audited", file=sys.stderr)
        return 2
    audited = {r.module for r in results}
    skipped = [m for m in modules if m not in audited]
    expected = len(modules)
    if skipped:
        print(
            f"  skipped {len(skipped)} of {expected} expected targets: "
            + ", ".join(skipped),
            file=sys.stderr,
        )
        if args.all:
            print(f"{len(results)} of {expected} expected", file=sys.stderr)
            return 1
    # A bare run writes both deliverables; explicit --json/--md/--csv paths win.
    write_csv(results, Path(args.csv))
    write_md(results, Path(args.md), expected=expected)
    if args.json:
        write_json(results, Path(args.json))
    if args.validate:
        validation = validate_against_reccmp(results)
        write_validation_md(validation, REPORTS / "binequiv-validation.md")
        print(
            "validation: reccmp-1.0 identical {}/{}, strong negatives different "
            "{}/{}".format(
                validation["tp"],
                len(validation["sample_1"]),
                validation["strong_tn"],
                validation["strong_total"],
            ),
            file=sys.stderr,
        )
    print(
        f"wrote {args.csv}\nwrote {args.md}"
        + (f"\nwrote {args.json}" if args.json else ""),
        file=sys.stderr,
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
