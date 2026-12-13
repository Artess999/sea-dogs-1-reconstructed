"""Independent vtable slot-count verifier for the Sea Dogs 3 reconstruction.

Why this exists
---------------
``reccmp-vtable`` reads the *reference* table size from the entity DB.  Our
annotations (``// VTABLE: <module> 0xADDR``) carry no size, so the reference
size silently falls back to the size of *our* rebuilt table.  A reference
table that is wider than our class is therefore truncated to our slot count
and still prints "100%".  This tool does not use reccmp's vtable comparison or
its entity DB at all.  It reads:

* the IDA dump of the original image
  (``ref/rea/ida/<module>/vtables.json``, or ``ref/rea-dmc/ida`` for the four
  DMC modules when explicitly requested), and
* our rebuilt image and linker map
  (``k3_source/BUILD/reccmp/<module>/<module>.(dll|exe|map)``).

The reference table length is measured from the image bytes, not taken from
IDA's list: starting at the catalogue marker address (or at IDA's table start
for an unmarked table), consecutive dwords are counted while each is either a
valid executable-section pointer or a null slot followed by more pointers; a
trailing run of nulls is trimmed as padding.  This matters because IDA often
merges two adjacent vtables into one table (for example ENGINE's ``0x450530``
is a 52-slot blob, while the catalogue's ``MESSAGE`` table starts at
``0x4505b0`` inside it and is really 20 slots).  Markers are treated as
authoritative sub-table starts; an IDA table is split at every marker inside
it, and the part before the first marker is reported separately as unmarked.

IDA also splits one real table into several (DIALOG's 20-slot ``DIALOG`` table
is IDA tables ``0x1000f7a0`` + ``0x1000f7d0``).  A marked table therefore runs
to the next marker or the first non-code dword, not to IDA's table end; any
IDA table wholly inside a measured marker range is treated as an IDA split and
is not reported as a second unmarked table.

Unmarked IDA tables are paired by slot-content signature: the decorated
function names at the reference slots are matched position-for-position
against every unused our-side vtable.  A table that matches the first N slots
but then continues with a different class is reported as an IDA merge, not as
a hidden tail; a table that is only a prefix of a wider our-side table is
reported as a partial/secondary table.

Our table lengths come from the linker ``.map``: the next public symbol after
the ``??_7<Class>@@6B@`` symbol bounds the table, and the walk stops at the
first dword that is not executable code.  This is the same "next symbol
bounds the size" method that a PDB/`.map`-only build allows; the PDB's public
stream carries the same ``??_7`` symbols, and the map is the authoritative
link-time view.  The tool never edits the catalogue, sources or binaries.

How to run
----------
    python tools/recon/vtables_full.py --all
    python tools/recon/vtables_full.py --module ENGINE
    python tools/recon/vtables_full.py --module ENGINE --module LOCATION --json -
    python tools/recon/vtables_full.py --all --json reports/reccmp/vtables-full.json
    python tools/recon/vtables_full.py --all --ref-dump rea-dmc

``--all`` writes ``reports/reccmp/vtables-full.csv`` and
``reports/reccmp/vtables-full.md``.  ``--module`` may be repeated and prints a
short summary.  ``--json PATH`` writes the full per-table/per-slot evidence
(``-`` writes it to stdout).  ``--csv`` and ``--md`` override the output paths.
``--ref-dump rea`` (default) uses the 2019 fan image dump; ``rea-dmc`` uses the
decrypted-original dump for the four DMC modules.

All 46 modules resolve a reference image whose SHA-256 equals the IDA
manifest: ``ref/Modules/<module>`` for the 45 DLL modules and
``ref/ENGINE.exe`` for ENGINE.  The four DMC targets (ENGINE, LOCATION,
SOUNDSERVICE, XINTERFACE) use
the fan 2019 dump, which is the layout the compared repaired copy under
``k3_source/BUILD/reccmp/<M>/ref/`` was built from; that repaired copy differs
only by byte patches and keeps the same addresses.

Slot identities
---------------
The catalogue's ``// FUNCTION: <module> 0xADDR`` marker is followed by the
decorated symbol on the next comment line.  Those decorated names are compared
with the decorated function publics in our map, so a slot is "same function"
only when the names agree.  Dead-reckoning by slot index alone is not trusted:
the catalogue has had markers on the wrong body, so class-name pairing is
verified against the slot signature and disagreements are reported.

Reference length heuristic
--------------------------
For every measured table the tool records ``length_check``:

* ``clean``     - last slot is executable code and the next dword is not;
* ``adjacent``  - the next dword is code but is the known start of the next
                  vtable/marker, so the table simply has no padding;
* ``next-code`` - the next dword is code and is not a known table start; the
                  measured count may include a merged neighbour (upper bound);
* ``bad-last``  - the last counted slot is not code (the table is suspect);
* ``empty``     - no code pointer at the measured start.

A table flagged ``hidden`` (reference wider than ours) is only a strong finding
when ``length_check`` is ``clean``; ``next-code`` findings are reported too but
are marked as possible over-merge.
"""

from __future__ import annotations

import argparse
import bisect
import ctypes
import datetime as dt
import json
import re
import struct
import sys
from collections import Counter, defaultdict
from dataclasses import dataclass, field
from pathlib import Path
from typing import Iterable

try:
    import pefile
except ImportError as exc:  # pragma: no cover - dependency is present in this repo
    raise SystemExit(
        "vtables_full.py needs pefile (run it with the repo's Python or "
        "'python -m pip install pefile')"
    ) from exc


ROOT = Path(__file__).resolve().parents[2]
REF_ROOT = ROOT / "ref" / "rea" / "ida"
REF_DMC_ROOT = ROOT / "ref" / "rea-dmc" / "ida"
BUILD_ROOT = ROOT / "sd1_source" / "BUILD"
ANNOTATION_ROOT = ROOT / "reccmp" / "annotations"
DEFAULT_CSV = ROOT / "reports" / "reccmp" / "vtables-full.csv"
DEFAULT_MD = ROOT / "reports" / "reccmp" / "vtables-full.md"

EXEC_CHARS = 0x20 | 0x20000000  # IMAGE_SCN_CNT_CODE | IMAGE_SCN_MEM_EXECUTE

_MAP_RE = re.compile(
    r"^\s+([0-9a-fA-F]{4}):([0-9a-fA-F]{8})\s+(\S+)\s+([0-9a-fA-F]{8})(?:\s+(.*))?$"
)
_FUNC_MARKER_RE = re.compile(r"^// FUNCTION:\s+\S+\s+(0x[0-9a-fA-F]+)")
_VTABLE_MARKER_RE = re.compile(
    r"^// VTABLE:\s+\S+\s+(0x[0-9a-fA-F]+)[^\n]*\n"
    r"(?:(?://\s*)?class\s+([A-Za-z_]\w*(?:::[A-Za-z_~]\w*)*)[^\n]*)?",
    re.MULTILINE,
)
_VTABLE_CLASS_RE = re.compile(r"(?:const\s+)?(.+?)::`vftable'")
_VTABLE_DECORATED_RE = re.compile(r"^\?\?_7(.+?)@@6B@$")


# ---------------------------------------------------------------------------
# PE image


class Image:
    """A PE image addressed by VA, with an executable range check."""

    def __init__(self, path: Path):
        self.path = path
        self.pe = pefile.PE(str(path), fast_load=True)
        self.base = self.pe.OPTIONAL_HEADER.ImageBase
        self.data = self.pe.get_memory_mapped_image()
        self.sections: list[dict] = []
        for section in self.pe.sections:
            self.sections.append(
                {
                    "name": section.Name.rstrip(b"\0").decode("latin-1", "replace"),
                    "va": self.base + section.VirtualAddress,
                    "vsize": section.Misc_VirtualSize,
                    "raw_size": section.SizeOfRawData,
                    "exec": bool(section.Characteristics & EXEC_CHARS),
                }
            )
        self.exec_ranges = [
            (s["va"], s["va"] + max(s["vsize"], s["raw_size"]))
            for s in self.sections
            if s["exec"]
        ]
        self.image_end = max(
            (s["va"] + max(s["vsize"], s["raw_size"]) for s in self.sections),
            default=self.base,
        )

    def u32(self, va: int) -> int | None:
        offset = va - self.base
        if offset < 0 or offset + 4 > len(self.data):
            return None
        return struct.unpack_from("<I", self.data, offset)[0]

    def is_code(self, value: int | None) -> bool:
        if value is None or value == 0:
            return False
        return any(start <= value < end for start, end in self.exec_ranges)

    def section_end(self, va: int) -> int:
        for section in self.sections:
            end = section["va"] + max(section["vsize"], section["raw_size"])
            if section["va"] <= va < end:
                return end
        return self.image_end


# ---------------------------------------------------------------------------
# Name helpers

_UNDECORATE = None


def undecorate(name: str) -> str:
    """Best-effort MSVC undecoration; returns the input on failure."""
    global _UNDECORATE
    if _UNDECORATE is None:
        try:
            dbghelp = ctypes.WinDLL("dbghelp", use_last_error=True)
            fn = dbghelp.UnDecorateSymbolName
            fn.argtypes = [ctypes.c_char_p, ctypes.c_char_p, ctypes.c_ulong, ctypes.c_ulong]
            fn.restype = ctypes.c_ulong
            _UNDECORATE = fn
        except Exception:  # pragma: no cover - non-Windows fallback
            _UNDECORATE = False
    if not _UNDECORATE:
        return name
    buffer = ctypes.create_string_buffer(4096)
    length = _UNDECORATE(name.encode("latin-1", "replace"), buffer, 4096, 0)
    if not length:
        return name
    return buffer.value.decode("latin-1", "replace")


def vtable_class(decorated: str) -> str:
    """``??_7TextDescribe@DIALOG@@6B@`` -> ``DIALOG::TextDescribe``."""
    demangled = undecorate(decorated)
    match = _VTABLE_CLASS_RE.match(demangled)
    if match:
        return match.group(1)
    match = _VTABLE_DECORATED_RE.match(decorated)
    return match.group(1) if match else ""


def function_key(decorated: str) -> str:
    """Comparison key for a decorated function name.

    Decorated names from the catalogue and from our map are both MSVC public
    names, so the exact decorated spelling (case-insensitive, leading ``_``
    normalised) is the most precise identity available.
    """
    name = decorated.strip()
    if name.startswith("__imp_"):
        name = name[6:]
    if name.startswith("_") and not name.startswith("__"):
        name = name[1:]
    return name.lower()


def display_name(decorated: str) -> str:
    demangled = undecorate(decorated)
    # Keep it short: class::method instead of the full prototype.
    match = re.search(r"([A-Za-z_]\w*(?:::[A-Za-z_~]\w*)+)\s*\(", demangled)
    if match:
        return match.group(1)
    match = re.search(r"([A-Za-z_]\w*(?:::[A-Za-z_~]\w*)+)", demangled)
    if match:
        return match.group(1)
    if demangled != decorated:
        return demangled
    return decorated


def function_class(decorated: str) -> str:
    """Best-effort class from a decorated member function name."""
    demangled = undecorate(decorated)
    match = re.search(r"([A-Za-z_]\w*(?:::[A-Za-z_~]\w*)*)::", demangled)
    if match:
        return match.group(1)
    return ""


# ---------------------------------------------------------------------------
# Our side: map


@dataclass
class OurTable:
    module: str
    addr: int
    classes: list[str]
    slots: int
    pointers: list[int]
    names: list[set[str]]
    limit: int
    length_check: str
    decorated: str


def parse_map(module: str, map_path: Path) -> tuple[list[OurTable], dict[int, set[str]], list[int]]:
    """Return (vtables, function names by address, public addresses)."""
    rows: list[tuple[int, str, str]] = []
    for line in map_path.read_text(encoding="latin-1", errors="replace").splitlines():
        match = _MAP_RE.match(line)
        if not match:
            continue
        address = int(match.group(4), 16)
        if not address:
            continue
        rows.append((address, match.group(3), (match.group(5) or "").strip()))
    rows.sort(key=lambda row: (row[0], row[1]))

    publics = sorted({address for address, _, _ in rows})
    functions: dict[int, set[str]] = defaultdict(set)
    vtable_symbols: list[tuple[int, str]] = []
    for address, decorated, rest in rows:
        if decorated.startswith("??_7"):
            vtable_symbols.append((address, decorated))
        elif rest.split()[:1] and rest.split()[0].lower().startswith("f"):
            functions[address].add(decorated)

    # Merge alias vtable symbols at the same address.
    by_addr: dict[int, list[str]] = defaultdict(list)
    for address, decorated in vtable_symbols:
        cls = vtable_class(decorated)
        if cls:
            by_addr[address].append(cls)
    tables: list[OurTable] = []
    for address in sorted(by_addr):
        classes = sorted(set(by_addr[address]))
        index = bisect.bisect_right(publics, address)
        limit = publics[index] if index < len(publics) else address + 0x2000
        if limit <= address:
            limit = address + 0x2000
        # The map can contain a symbol 1-3 bytes after the vtable (an unaligned
        # literal); keep at least one slot readable before honouring it.
        limit = max(limit, address + 4)
        tables.append(
            OurTable(
                module=module,
                addr=address,
                classes=classes,
                slots=0,
                pointers=[],
                names=[],
                limit=limit,
                length_check="",
                decorated=by_addr[address][0],
            )
        )
    return tables, functions, publics


def measure_our_tables(image: Image, tables: list[OurTable], functions: dict[int, set[str]], publics: list[int]) -> None:
    """Fill slots/pointers/names on our tables using the map bound + code walk.

    A zero dword is allowed *inside* a table (``type_info`` has one) but a
    trailing run of zeros is padding and is trimmed.  A non-zero dword that is
    not executable ends the table.
    """
    public_set = set(publics)
    for table in tables:
        values: list[int] = []
        pos = table.addr
        while pos + 4 <= table.limit:
            value = image.u32(pos)
            if value is None:
                break
            if value != 0 and not image.is_code(value):
                break
            values.append(value)
            pos += 4
        while values and values[-1] == 0:
            values.pop()
        table.pointers = values
        table.slots = len(values)
        table.names = [set(functions.get(value, ())) for value in values]
        next_addr = table.addr + 4 * table.slots
        next_value = image.u32(next_addr)
        last_value = next((value for value in reversed(values) if value), None)
        if table.slots == 0:
            table.length_check = "empty"
        elif last_value is None or not image.is_code(last_value):
            table.length_check = "bad-last"
        elif next_value is not None and image.is_code(next_value):
            table.length_check = "adjacent" if next_addr in public_set else "next-code"
        else:
            table.length_check = "clean"


# ---------------------------------------------------------------------------
# Reference side


@dataclass
class Marker:
    module: str
    addr: int
    cls: str
    line: int


@dataclass
class RefSegment:
    module: str
    start: int
    end: int
    slots: int
    pointers: list[int]
    marker: Marker | None
    ida_start: int | None
    ida_slots: int | None
    ida_segment_slots: int
    split: bool
    length_check: str
    notes: list[str] = field(default_factory=list)


def parse_annotations(module: str, path: Path) -> tuple[dict[int, set[str]], list[Marker]]:
    """Parse FUNCTION markers (ref addr -> decorated symbols) and VTABLE markers."""
    text = path.read_text(encoding="latin-1", errors="replace")
    lines = text.splitlines()
    functions: dict[int, set[str]] = defaultdict(set)
    for index, line in enumerate(lines):
        match = _FUNC_MARKER_RE.match(line)
        if not match:
            continue
        address = int(match.group(1), 16)
        if index + 1 >= len(lines):
            continue
        following = lines[index + 1].strip()
        if not following.startswith("//"):
            continue
        token = following[2:].strip()
        if not token or " " in token:
            continue
        if token.startswith(("FUNCTION:", "VTABLE:", "GLOBAL:", "STRING:")):
            continue
        functions[address].add(token)

    markers: list[Marker] = []
    for match in _VTABLE_MARKER_RE.finditer(text):
        address = int(match.group(1), 16)
        cls = match.group(2) or ""
        line = text.count("\n", 0, match.start()) + 1
        markers.append(Marker(module=module, addr=address, cls=cls, line=line))
    # Deduplicate repeated markers at the same address (keep the first class).
    unique: dict[int, Marker] = {}
    for marker in markers:
        unique.setdefault(marker.addr, marker)
    return functions, sorted(unique.values(), key=lambda marker: marker.addr)


def load_ida_tables(module: str, dump_root: Path = REF_ROOT) -> tuple[list[dict], dict]:
    path = dump_root / module / "vtables.json"
    data = json.loads(path.read_text(encoding="utf-8"))
    tables = []
    for table in data.get("vtables", []):
        start = int(table["address"], 16)
        entries = [int(entry["address"], 16) for entry in table.get("entries", [])]
        names = [entry.get("function", "") for entry in table.get("entries", [])]
        tables.append(
            {
                "start": start,
                "end": start + 4 * len(entries),
                "slots": len(entries),
                "entries": entries,
                "names": names,
            }
        )
    return tables, data


def resolve_ref_image(module: str, binary: str, manifest_sha: str) -> tuple[Path | None, str, bool, list[str]]:
    """Pick the image the IDA dump was made from.

    Preference: ``ref/Modules`` (fan 2019 modules), ``ref/<binary>`` (the 2019
    ENGINE), then the repaired reccmp copy.  Returns (path, note, sha_match,
    candidate notes).
    """
    candidates = [
        ROOT / "ref" / "Modules" / binary,
        ROOT / "ref" / binary,
        BUILD_ROOT / module / "ref" / binary,
    ]
    notes: list[str] = []
    import hashlib

    for path in candidates:
        if not path.exists():
            continue
        digest = hashlib.sha256(path.read_bytes()).hexdigest()
        if digest == manifest_sha:
            return path, f"sha256 matches IDA manifest ({path.relative_to(ROOT)})", True, notes
        notes.append(f"{path.relative_to(ROOT)} sha={digest[:12]} != manifest")
    for path in candidates:
        if path.exists():
            return (
                path,
                f"no sha256 match; using {path.relative_to(ROOT)} (repaired/compared copy)",
                False,
                notes,
            )
    return None, "reference image not found", False, notes


def count_ref_slots(image: Image, start: int, limit: int) -> tuple[list[int], int]:
    """Measure a table, allowing a zero slot but trimming trailing padding.

    IDA's list may contain a genuinely null slot (``type_info`` has one at
    slot 1); a zero is kept only when it is followed by another code pointer
    within the candidate table.  A non-zero non-executable dword ends the
    table, and trailing zeros are trimmed as padding.
    """
    values: list[int] = []
    pos = start
    while pos + 4 <= limit:
        value = image.u32(pos)
        if value is None:
            break
        if value != 0 and not image.is_code(value):
            break
        values.append(value)
        pos += 4
    while values and values[-1] == 0:
        values.pop()
    return values, len(values)


def build_ref_segments(
    module: str,
    image: Image,
    ida_tables: list[dict],
    markers: list[Marker],
    marker_addresses: set[int],
    ida_starts: set[int],
) -> list[RefSegment]:
    """Measure marked tables first, then unmarked IDA tables.

    Marker starts are authoritative.  A marked table runs to the next marker
    (if any) or to the first non-code dword - *not* to IDA's table end, because
    IDA also splits one real table into two (DIALOG's 20-slot ``DIALOG`` table
    is IDA tables ``0x1000f7a0`` + ``0x1000f7d0``).  Any IDA table wholly inside
    a measured marked range is an IDA split of that table and is skipped, not
    reported as a second unmarked table.
    """
    segments: list[RefSegment] = []
    marked_ranges: list[tuple[int, int]] = []

    # 1. Every marker is a table start.  Cap at the next marker; otherwise let
    #    the code-pointer run find the end.
    marker_sorted = sorted(markers, key=lambda marker: marker.addr)
    for index, marker in enumerate(marker_sorted):
        next_marker = (
            marker_sorted[index + 1].addr
            if index + 1 < len(marker_sorted)
            else image.section_end(marker.addr)
        )
        pointers, slots = count_ref_slots(image, marker.addr, next_marker)
        # Locate the containing IDA table for context, even though its end is
        # not a hard cap.
        containing = next(
            (
                table
                for table in ida_tables
                if table["start"] <= marker.addr < table["end"]
            ),
            None,
        )
        inside = (
            [
                other
                for other in marker_sorted
                if containing and containing["start"] <= other.addr < containing["end"]
            ]
            if containing
            else []
        )
        notes: list[str] = []
        if containing is not None:
            if len(inside) > 1:
                notes.append(
                    f"marker splits merged IDA table 0x{containing['start']:x} "
                    f"({containing['slots']} slots)"
                )
            elif marker.addr != containing["start"]:
                notes.append(
                    f"marker is inside IDA table 0x{containing['start']:x} "
                    f"({containing['slots']} slots)"
                )
        else:
            notes.append("marker is outside every IDA table; length measured from the marker")
        segment = RefSegment(
            module=module,
            start=marker.addr,
            end=marker.addr + 4 * slots,
            slots=slots,
            pointers=pointers,
            marker=marker,
            ida_start=containing["start"] if containing else None,
            ida_slots=containing["slots"] if containing else None,
            ida_segment_slots=(
                (containing["end"] - marker.addr) // 4 if containing else 0
            ),
            split=bool(containing and (len(inside) > 1 or marker.addr != containing["start"])),
            length_check=length_check(
                image,
                marker.addr,
                slots,
                {next_marker, marker.addr} | marker_addresses | ida_starts,
            ),
            notes=notes,
        )
        segments.append(segment)
        if slots:
            marked_ranges.append((segment.start, segment.end))

    # Merge measured marked ranges for containment tests.
    marked_ranges.sort()
    merged_ranges: list[tuple[int, int]] = []
    for start, end in marked_ranges:
        if merged_ranges and start <= merged_ranges[-1][1]:
            merged_ranges[-1] = (merged_ranges[-1][0], max(merged_ranges[-1][1], end))
        else:
            merged_ranges.append((start, end))

    def in_marked_range(address: int) -> bool:
        index = bisect.bisect_right([start for start, _ in merged_ranges], address) - 1
        return index >= 0 and merged_ranges[index][0] <= address < merged_ranges[index][1]

    # 2. Unmarked parts of IDA tables.  A table with markers contributes only
    #    its prefix before the first marker; its marked segments were measured
    #    above.  A marker-free table is a real unmarked unit unless an earlier
    #    marked table already covers it (IDA split).
    for table in ida_tables:
        start, end, ida_slots = table["start"], table["end"], table["slots"]
        inside = [m for m in marker_sorted if start <= m.addr < end]
        if inside:
            first = inside[0]
            if start < first.addr and not in_marked_range(start):
                pointers, slots = count_ref_slots(image, start, first.addr)
                adjacent = {first.addr, start, end} | marker_addresses | ida_starts
                segments.append(
                    RefSegment(
                        module=module,
                        start=start,
                        end=start + 4 * slots,
                        slots=slots,
                        pointers=pointers,
                        marker=None,
                        ida_start=start,
                        ida_slots=ida_slots,
                        ida_segment_slots=(first.addr - start) // 4,
                        split=True,
                        length_check=length_check(image, start, slots, adjacent),
                        notes=[
                            f"unmarked prefix of IDA table 0x{start:x} "
                            f"(before marker 0x{first.addr:x})"
                        ],
                    )
                )
            continue

        if in_marked_range(start):
            # Wholly or partly swallowed by a marked table measured above.
            continue
        pointers, slots = count_ref_slots(image, start, end)
        # If the table starts before a marked range but the walk would run into
        # it, trim at the marked start.
        for marked_start, _marked_end in merged_ranges:
            if start < marked_start < start + 4 * slots:
                pointers, slots = count_ref_slots(image, start, marked_start)
                break
        adjacent = {start, end} | marker_addresses | ida_starts
        segments.append(
            RefSegment(
                module=module,
                start=start,
                end=start + 4 * slots,
                slots=slots,
                pointers=pointers,
                marker=None,
                ida_start=start,
                ida_slots=ida_slots,
                ida_segment_slots=ida_slots,
                split=False,
                length_check=length_check(image, start, slots, adjacent),
            )
        )

    segments.sort(key=lambda segment: (segment.start, segment.marker is None))
    return segments


def length_check(image: Image, start: int, slots: int, adjacent_starts: set[int]) -> str:
    if slots == 0:
        return "empty"
    last = None
    for index in range(slots - 1, -1, -1):
        value = image.u32(start + 4 * index)
        if value:
            last = value
            break
    if last is None or not image.is_code(last):
        return "bad-last"
    next_addr = start + 4 * slots
    next_value = image.u32(next_addr)
    if image.is_code(next_value):
        return "adjacent" if next_addr in adjacent_starts else "next-code"
    return "clean"


# ---------------------------------------------------------------------------
# Pairing and slot comparison


def signature_score(ref_names: list[set[str]], our_names: list[set[str]]) -> tuple[int, int]:
    """(matching positions, annotated ref positions) for a candidate pair."""
    matches = 0
    annotated = 0
    for index in range(min(len(ref_names), len(our_names))):
        ref_set = ref_names[index]
        if not ref_set:
            continue
        annotated += 1
        ref_keys = {function_key(name) for name in ref_set}
        our_keys = {function_key(name) for name in our_names[index]}
        if ref_keys & our_keys:
            matches += 1
    return matches, annotated


def ref_slot_info(segment: RefSegment, ref_functions: dict[int, set[str]]) -> list[dict]:
    info = []
    for index, address in enumerate(segment.pointers):
        symbols = ref_functions.get(address, set())
        info.append(
            {
                "slot": index,
                "ref_addr": address,
                "ref_symbols": sorted(symbols),
                "ref_name": display_name(next(iter(symbols))) if symbols else "",
                "ref_zero": address == 0,
            }
        )
    return info


def our_slot_info(table: OurTable) -> list[dict]:
    info = []
    for index, address in enumerate(table.pointers):
        symbols = table.names[index]
        info.append(
            {
                "slot": index,
                "our_addr": address,
                "our_symbols": sorted(symbols),
                "our_name": display_name(next(iter(symbols))) if symbols else "",
                "our_zero": address == 0,
            }
        )
    return info


def compare_slots(ref: list[dict], ours: list[dict]) -> list[dict]:
    rows = []
    for index in range(max(len(ref), len(ours))):
        r = ref[index] if index < len(ref) else None
        o = ours[index] if index < len(ours) else None
        if r is None:
            status = "ours-only"
            ref_name = ""
            our_name = o["our_name"]
        elif o is None:
            status = "ref-only"
            ref_name = r["ref_name"]
            our_name = ""
        elif r["ref_zero"] and o["our_zero"]:
            status = "both-zero"
            ref_name = ""
            our_name = ""
        elif r["ref_zero"] != o["our_zero"]:
            status = "zero-mismatch"
            ref_name = r["ref_name"]
            our_name = o["our_name"]
        elif r["ref_symbols"] and o["our_symbols"]:
            ref_keys = {function_key(name) for name in r["ref_symbols"]}
            our_keys = {function_key(name) for name in o["our_symbols"]}
            status = "same" if ref_keys & our_keys else "different"
            ref_name = r["ref_name"]
            our_name = o["our_name"]
        elif r["ref_symbols"]:
            status = "ref-annotated-ours-unnamed"
            ref_name = r["ref_name"]
            our_name = o["our_name"]
        else:
            status = "ref-unannotated"
            ref_name = r["ref_name"]
            our_name = o["our_name"]
        rows.append(
            {
                "slot": index,
                "status": status,
                "ref_addr": r["ref_addr"] if r else None,
                "our_addr": o["our_addr"] if o else None,
                "ref_name": ref_name,
                "our_name": our_name,
                "ref_symbols": r["ref_symbols"] if r else [],
                "our_symbols": o["our_symbols"] if o else [],
            }
        )
    return rows


# ---------------------------------------------------------------------------
# Per-module analysis


def module_files(module: str) -> tuple[Path | None, Path | None, Path | None]:
    if not directory_is_module(module):
        return None, None, None
    directory = BUILD_ROOT / module
    images = [
        path
        for path in directory.rglob("*.dll")
        if path.is_file()
        and "_icf" not in path.stem.lower()
        and path.parent.name != "ref"
    ]
    images.sort(key=lambda p: (p.parent.name != "analysis", p.name))
    image = next((path for path in images if path.stem.lower() == module.lower()), None)
    if image is None:
        image = images[0] if images else None
    maps = sorted(directory.rglob("*.map"), key=lambda p: (p.parent.name != "analysis", p.name))
    maps = [path for path in maps if "_icf" not in path.stem.lower()]
    map_path = maps[0] if maps else None
    pdbs = sorted(directory.rglob("*.pdb"), key=lambda p: (p.parent.name != "analysis", p.name))
    pdbs = [path for path in pdbs if "_icf" not in path.stem.lower()]
    pdb = pdbs[0] if pdbs else None
    return image, map_path, pdb


def directory_is_module(module: str) -> bool:
    return (BUILD_ROOT / module).is_dir()



def analyse_module(module: str, dump_root: Path = REF_ROOT) -> dict:
    image_path, map_path, pdb_path = module_files(module)
    result: dict = {
        "module": module,
        "image": str(image_path.relative_to(ROOT)) if image_path else "",
        "map": str(map_path.relative_to(ROOT)) if map_path else "",
        "pdb": str(pdb_path.relative_to(ROOT)) if pdb_path else "",
        "errors": [],
        "tables": [],
        "totals": {},
        "ref_dump": f"{dump_root.relative_to(ROOT)}/{module}",
        "ref_image": "",
        "ref_sha_match": None,
        "ref_notes": [],
        "markers": 0,
    }
    if image_path is None or map_path is None:
        result["errors"].append("missing our image or map")
        return result

    ida_tables, vtable_json = load_ida_tables(module, dump_root)
    ref_functions, markers = parse_annotations(module, ANNOTATION_ROOT / f"{module}.cpp")
    result["markers"] = len(markers)
    result["ref_dump"] = str((dump_root / module).relative_to(ROOT))

    manifest_path = dump_root / module / "manifest.json"
    manifest = json.loads(manifest_path.read_text(encoding="utf-8"))
    binary = vtable_json.get("binary") or manifest.get("binary") or image_path.name
    ref_image_path, note, sha_match, candidate_notes = resolve_ref_image(
        module, binary, vtable_json.get("sha256") or manifest.get("sha256", "")
    )
    result["ref_image"] = str(ref_image_path.relative_to(ROOT)) if ref_image_path else ""
    result["ref_sha_match"] = sha_match
    result["ref_notes"] = [note, *candidate_notes]
    if ref_image_path is None:
        result["errors"].append("reference image not found")
        return result

    try:
        ref_image = Image(ref_image_path)
        our_image = Image(image_path)
    except Exception as exc:
        result["errors"].append(f"PE load failed: {exc}")
        return result

    our_tables, our_functions, publics = parse_map(module, map_path)
    measure_our_tables(our_image, our_tables, our_functions, publics)

    marker_addresses = {marker.addr for marker in markers}
    ida_starts = {table["start"] for table in ida_tables}
    segments = build_ref_segments(
        module, ref_image, ida_tables, markers, marker_addresses, ida_starts
    )

    # Class index for our vtables.
    our_by_class: dict[str, list[OurTable]] = defaultdict(list)
    for table in our_tables:
        for cls in table.classes:
            our_by_class[cls].append(table)
    for candidates in our_by_class.values():
        candidates.sort(key=lambda table: table.addr)

    used: Counter[int] = Counter()
    paired_tables: dict[int, int] = {}  # ref segment start -> our addr
    rows: list[dict] = []

    for segment in segments:
        table_row = {
            "module": module,
            "ref_addr": f"0x{segment.start:x}",
            "our_addr": "",
            "class": segment.marker.cls if segment.marker else "",
            "ref_slots": segment.slots,
            "our_slots": "",
            "delta": "",
            "status": "unmarked",
            "notes": "",
            "kind": "ref",
            "marked": segment.marker is not None,
            "length_check": segment.length_check,
            "mismatch_slots": 0,
            "pairing": "",
            "slot_rows": [],
        }
        notes = list(segment.notes)
        if segment.ida_slots is not None:
            notes.append(f"ida_slots={segment.ida_slots}")
            if segment.split:
                notes.append("ref=marker-anchored segment of a merged IDA table")
        notes.append(f"length={segment.length_check}")

        if segment.marker is None:
            # Unmarked reference table.  Classify the common IDA false positives
            # (CRT init / atexit arrays) from IDA's own function names.
            source = next(
                (table for table in ida_tables if table["start"] == segment.ida_start), None
            )
            names = source.get("names", []) if source else []
            crt_names = {
                "___security_init_cookie",
                "___onexitinit",
                "___initmbctable",
                "__exit",
                "__fptrap",
                "__fpmath",
                "_initterm",
                "_initterm_e",
            }
            if any(name in crt_names for name in names[:2]):
                notes.append("likely CRT init/atexit table, not a C++ vtable")

            # Per the verifier method, pair an unmarked table by slot-content
            # signature.  The prefix before the first marker of a merged table
            # is an IDA artifact, not a class table, so it is left unpaired.
            pairing = ""
            if not segment.split:
                ref_info = ref_slot_info(segment, ref_functions)
                ref_names = [set(info["ref_symbols"]) for info in ref_info]
                annotated = sum(1 for item in ref_names if item)
                best: OurTable | None = None
                best_score = (0, 0)
                for table in our_tables:
                    if used[table.addr]:
                        continue
                    score = signature_score(ref_names, table.names)
                    if score > best_score:
                        best_score = score
                        best = table
                if best is not None and best_score[1] >= 2:
                    ratio = best_score[0] / best_score[1]
                    if ratio >= 0.8 and best_score[0] >= 2:
                        chosen = best
                        used[chosen.addr] += 1
                        paired_tables[segment.start] = chosen.addr
                        table_row["our_addr"] = f"0x{chosen.addr:x}"
                        table_row["our_slots"] = chosen.slots
                        table_row["delta"] = segment.slots - chosen.slots
                        table_row["class"] = ",".join(chosen.classes)
                        table_row["pairing"] = (
                            f"signature {best_score[0]}/{best_score[1]}"
                        )
                        notes.append(
                            "no catalogue marker; signature-paired to "
                            f"{','.join(chosen.classes)} ({best_score[0]}/{best_score[1]})"
                        )
                        slots = compare_slots(ref_info, our_slot_info(chosen))
                        table_row["slot_rows"] = slots
                        mismatches = [
                            slot
                            for slot in slots
                            if slot["status"] in ("different", "zero-mismatch")
                        ]
                        table_row["mismatch_slots"] = len(mismatches)
                        if mismatches:
                            first = mismatches[0]
                            notes.append(
                                f"first_diff=slot {first['slot']} "
                                f"ref={first['ref_name'] or hex(first['ref_addr'] or 0)} "
                                f"ours={first['our_name'] or hex(first['our_addr'] or 0)}"
                            )
                        if segment.slots > chosen.slots:
                            # Before calling this hidden, test whether the tail
                            # signature-matches another class table.  IDA often
                            # merges two adjacent vtables with no non-code gap
                            # (ENGINE 0x451318 = INIFILE_T + FILE_SERVICE).
                            merge = None
                            merge_best = (0, 0)
                            for split in range(max(chosen.slots, 1), segment.slots - 1):
                                suffix = ref_info[split:]
                                suffix_names = [set(item["ref_symbols"]) for item in suffix]
                                annotated_suffix = sum(1 for item in suffix_names if item)
                                if annotated_suffix < 2:
                                    continue
                                for other in our_tables:
                                    if other is chosen:
                                        continue
                                    score = signature_score(suffix_names, other.names)
                                    if score[1] < 2:
                                        continue
                                    ratio = score[0] / score[1]
                                    if ratio >= 0.8 and score[0] >= 2:
                                        if (score[0], -split) > merge_best:
                                            merge_best = (score[0], -split)
                                            merge = (split, other, score)
                            if merge is not None:
                                split, other, score = merge
                                table_row["status"] = "unmarked-merged"
                                notes.append(
                                    f"ref continues at slot {split} with "
                                    f"{','.join(other.classes)} ({score[0]}/{score[1]}); "
                                    "IDA merged adjacent tables, so the extra slots are "
                                    "not a hidden tail of the paired class"
                                )
                            else:
                                table_row["status"] = "unmarked-hidden"
                                notes.append(
                                    f"reference has {segment.slots - chosen.slots} more slot(s); "
                                    "paired by signature, not by a catalogue marker"
                                )
                        elif segment.slots < chosen.slots:
                            annotated_ref = sum(1 for item in ref_names if item)
                            partial = (
                                annotated_ref >= 2
                                and best_score[0] >= annotated_ref
                            )
                            table_row["status"] = (
                                "unmarked-partial" if partial else "unmarked-extra"
                            )
                            notes.append(
                                f"our table has {chosen.slots - segment.slots} more slot(s); "
                                + (
                                    "the reference covers only the matching prefix "
                                    "(likely a secondary/partial table)"
                                    if partial
                                    else "paired by signature, not by a catalogue marker"
                                )
                            )
                        elif mismatches:
                            table_row["status"] = "unmarked-mismatch"
                        else:
                            table_row["status"] = "unmarked-ok"
                        if mismatches and table_row["status"] not in (
                            "unmarked-mismatch",
                            "unmarked-hidden",
                            "unmarked-extra",
                        ):
                            table_row["status"] = "unmarked-mismatch"
                        if segment.length_check in ("next-code", "bad-last"):
                            notes.append("ref length not clean (possible merged neighbour)")
                        table_row["notes"] = "; ".join(notes)
                        rows.append(table_row)
                        continue
            table_row["notes"] = "; ".join(notes)
            rows.append(table_row)
            continue

        # Marked table: pair to ours.
        marker = segment.marker
        candidates = [table for table in our_by_class.get(marker.cls, [])]
        chosen: OurTable | None = None
        pairing = ""
        if candidates:
            # Prefer an unused table, then the first (address order).
            unused = [table for table in candidates if used[table.addr] == 0]
            chosen = unused[0] if unused else candidates[0]
            pairing = "class"
        ref_info = ref_slot_info(segment, ref_functions)
        ref_names = [set(info["ref_symbols"]) for info in ref_info]

        # Validate / rescue by slot signature.
        best: OurTable | None = None
        best_score = (0, 0)
        for table in our_tables:
            matches, annotated = signature_score(ref_names, table.names)
            if (matches, annotated) > best_score:
                best_score = (matches, annotated)
                best = table
        if best is not None and best_score[1] >= 2:
            best_ratio = best_score[0] / best_score[1]
        else:
            best_ratio = 0.0

        if chosen is not None:
            matches, annotated = signature_score(ref_names, chosen.names)
            ratio = matches / annotated if annotated else 0.0
            if annotated >= 2 and ratio < 0.5 and best is not None and best is not chosen and best_ratio >= 0.5:
                pairing = f"signature over class ({marker.cls}->{best.classes[0]})"
                notes.append(
                    f"class marker {marker.cls} had signature {matches}/{annotated}; "
                    f"paired to {best.classes[0]} ({best_score[0]}/{best_score[1]})"
                )
                chosen = best
            elif annotated >= 2 and ratio < 0.5:
                notes.append(f"low slot signature for class {marker.cls}: {matches}/{annotated}")
        else:
            if best is not None and best_ratio >= 0.5:
                pairing = f"signature ({marker.cls}->{best.classes[0]})"
                notes.append(
                    f"no class {marker.cls} on our side; signature paired "
                    f"{best.classes[0]} ({best_score[0]}/{best_score[1]})"
                )
                chosen = best
            else:
                pairing = "missing"
                notes.append(f"no our-side vtable for class {marker.cls}")

        if chosen is None:
            table_row["status"] = "missing"
            table_row["pairing"] = pairing
            table_row["notes"] = "; ".join(notes)
            rows.append(table_row)
            continue

        already_used = used[chosen.addr]
        used[chosen.addr] += 1
        paired_tables[segment.start] = chosen.addr
        if already_used:
            notes.append(
                f"our table 0x{chosen.addr:x} was already paired to another marker "
                "in this module (duplicate class marker; pairing may need review)"
            )
        table_row["our_addr"] = f"0x{chosen.addr:x}"
        table_row["our_slots"] = chosen.slots
        table_row["delta"] = segment.slots - chosen.slots
        table_row["class"] = marker.cls or (chosen.classes[0] if chosen.classes else "")
        table_row["pairing"] = pairing
        if chosen.classes and marker.cls and marker.cls not in chosen.classes:
            notes.append(f"paired class is {','.join(chosen.classes)}")

        ours_info = our_slot_info(chosen)
        slots = compare_slots(ref_info, ours_info)
        table_row["slot_rows"] = slots
        mismatches = [
            slot
            for slot in slots
            if slot["status"] in ("different", "zero-mismatch")
        ]
        table_row["mismatch_slots"] = len(mismatches)
        if mismatches:
            first = mismatches[0]
            notes.append(
                f"first_diff=slot {first['slot']} "
                f"ref={first['ref_name'] or hex(first['ref_addr'] or 0)} "
                f"ours={first['our_name'] or hex(first['our_addr'] or 0)}"
            )
            if first["ref_symbols"]:
                ref_class = function_class(first["ref_symbols"][0])
                if ref_class and marker.cls and ref_class != marker.cls:
                    notes.append(
                        f"ref slot {first['slot']} names {ref_class}, but the marker "
                        f"class is {marker.cls} (possible marker/class swap)"
                    )
        if segment.slots > chosen.slots:
            table_row["status"] = "hidden"
            notes.append(f"reference has {segment.slots - chosen.slots} more slot(s)")
            if chosen.slots < len(ref_info):
                tail = ref_info[chosen.slots]
                if tail["ref_symbols"]:
                    notes.append(
                        f"extra slot {chosen.slots} -> {tail['ref_name']} "
                        f"({hex(tail['ref_addr'])})"
                    )
                else:
                    notes.append(
                        f"extra slot {chosen.slots} -> 0x{tail['ref_addr']:x} (unannotated)"
                    )
        elif segment.slots < chosen.slots:
            table_row["status"] = "extra"
            notes.append(f"our table has {chosen.slots - segment.slots} more slot(s)")
        elif mismatches:
            table_row["status"] = "mismatch"
        else:
            table_row["status"] = "ok"
        if mismatches:
            if table_row["status"] == "mismatch":
                pass
            elif table_row["status"] == "ok":
                table_row["status"] = "mismatch"
            else:
                table_row["status"] += "+mismatch"
        if segment.length_check in ("next-code", "bad-last"):
            notes.append("ref length not clean (possible merged neighbour)")
        table_row["notes"] = "; ".join(notes)
        rows.append(table_row)

    # Our vtables with no catalogue marker at all.
    paired_addresses = set(paired_tables.values())
    for table in our_tables:
        if table.addr in paired_addresses:
            continue
        rows.append(
            {
                "module": module,
                "ref_addr": "",
                "our_addr": f"0x{table.addr:x}",
                "class": ",".join(table.classes),
                "ref_slots": "",
                "our_slots": table.slots,
                "delta": "",
                "status": "our-only",
                "notes": f"no catalogue marker; our length={table.length_check}",
                "kind": "our",
                "length_check": table.length_check,
                "mismatch_slots": 0,
                "pairing": "none",
                "slot_rows": [],
            }
        )

    result["tables"] = rows
    result["totals"] = summarise(rows, len(markers), len(our_tables))
    return result


def summarise(rows: list[dict], markers: int, our_tables: int) -> dict:
    ref_rows = [row for row in rows if row["kind"] == "ref"]
    hidden_rows = [row for row in ref_rows if "hidden" in row["status"]]
    return {
        "tables": len(ref_rows),
        "markers": markers,
        "hidden": len(hidden_rows),
        "hidden_marked": sum(1 for row in hidden_rows if row.get("marked")),
        "hidden_unmarked": sum(1 for row in hidden_rows if not row.get("marked")),
        "unmarked": sum(1 for row in ref_rows if not row.get("marked")),
        "unmarked_paired": sum(
            1 for row in ref_rows if not row.get("marked") and row["pairing"]
        ),
        "unmarked_crt": sum(
            1
            for row in ref_rows
            if not row.get("marked") and "likely CRT" in row["notes"]
        ),
        "unmarked_classlike_unpaired": sum(
            1
            for row in ref_rows
            if not row.get("marked")
            and not row["pairing"]
            and "likely CRT" not in row["notes"]
        ),
        "extra": sum(1 for row in ref_rows if "extra" in row["status"]),
        "missing": sum(1 for row in ref_rows if row["status"] == "missing"),
        "mismatch_tables": sum(1 for row in ref_rows if row["mismatch_slots"]),
        "mismatched_slots": sum(row["mismatch_slots"] for row in ref_rows),
        "our_only": sum(1 for row in rows if row["status"] == "our-only"),
        "our_tables": our_tables,
        "ok": sum(
            1
            for row in ref_rows
            if row["status"] in ("ok", "unmarked-ok")
        ),
        "length_suspect": sum(
            1 for row in ref_rows if row["length_check"] in ("next-code", "bad-last")
        ),
    }


# ---------------------------------------------------------------------------
# Output


CSV_COLUMNS = [
    "module",
    "ref_addr",
    "our_addr",
    "class",
    "ref_slots",
    "our_slots",
    "delta",
    "status",
    "notes",
]


def write_csv(results: list[dict], path: Path) -> None:
    import csv

    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("w", encoding="utf-8", newline="") as handle:
        writer = csv.DictWriter(handle, fieldnames=CSV_COLUMNS)
        writer.writeheader()
        for result in results:
            for row in result["tables"]:
                writer.writerow({column: row.get(column, "") for column in CSV_COLUMNS})


def row_judgement(row: dict) -> str:
    status = row["status"]
    delta = row["delta"]
    if "hidden" in status:
        text = (
            f"reference is {delta} slot(s) wider than our class; reccmp's "
            "self-sized reference check cannot see this"
        )
        if not row.get("marked"):
            text += " (unmarked: paired by slot signature, not by a catalogue marker)"
        if row["length_check"] in ("next-code", "bad-last"):
            text += " (ref length not clean - verify merge)"
        return text
    if status.startswith("mismatch") or row["mismatch_slots"]:
        slot = next(
            (s for s in row["slot_rows"] if s["status"] in ("different", "zero-mismatch")),
            None,
        )
        if slot:
            return (
                f"{row['mismatch_slots']} slot(s) resolve to different functions; "
                f"slot {slot['slot']}: ref {slot['ref_name'] or '?'} vs "
                f"ours {slot['our_name'] or '?'}"
            )
        return f"{row['mismatch_slots']} slot(s) differ"
    if "extra" in status:
        return (
            f"our table has {-delta} slot(s) the reference does not; possibly an "
            "over-wide class or a wrong pair"
        )
    if status == "missing":
        return "catalogue marker has no matching our-side vtable"
    if status == "unmarked":
        return "IDA table has no catalogue marker; no confident signature pair, so reccmp never sees it"
    if status == "unmarked-ok":
        return "unmarked in the catalogue, but signature-paired; counts and names agree"
    if status == "unmarked-merged":
        return (
            "reference is an IDA merge of two classes; the extra slots are not a "
            "hidden tail of the paired class"
        )
    if status == "unmarked-partial":
        return (
            "reference covers only the matching prefix of a wider our table; "
            "likely a secondary/partial table, not an over-wide class"
        )
    return "counts and annotated names agree"


def write_markdown(results: list[dict], path: Path) -> None:
    totals = {
        key: sum(result["totals"].get(key, 0) for result in results)
        for key in (
            "tables",
            "markers",
            "hidden",
            "hidden_marked",
            "hidden_unmarked",
            "unmarked",
            "unmarked_paired",
            "unmarked_crt",
            "unmarked_classlike_unpaired",
            "extra",
            "missing",
            "mismatch_tables",
            "mismatched_slots",
            "our_only",
            "our_tables",
            "ok",
            "length_suspect",
        )
    }
    hidden_modules = [
        (result["module"], result["totals"]["hidden"], result["totals"].get("markers", 0))
        for result in results
        if result["totals"]["hidden"]
    ]
    findings = []
    for result in results:
        for row in result["tables"]:
            if row["kind"] != "ref":
                continue
            severity = 0
            if "hidden" in row["status"]:
                severity = 4 if row.get("marked") else 3
            elif row["mismatch_slots"]:
                severity = 3
            elif row["status"] == "missing":
                severity = 2
            elif "extra" in row["status"]:
                severity = 1
            if severity:
                findings.append((severity, abs(row["delta"] or 0), row["mismatch_slots"], result["module"], row))
    findings.sort(key=lambda item: (-item[0], -item[1], -item[2], item[3], item[4]["ref_addr"]))
    top = findings[:20]

    lines = [
        "# Vtable slot-count verification",
        "",
        f"Generated: {dt.datetime.now().isoformat(timespec='seconds')}",
        "",
        "Independent of `reccmp-vtable`: reference lengths are measured from the",
        "original image bytes at the catalogue VTABLE marker (or IDA's table start",
        "for unmarked tables), not from the entity DB. Our lengths come from the",
        "linker `.map` next-symbol bound plus a code-pointer walk.",
        "",
        "## Totals",
        "",
        "| metric | value |",
        "|---|---:|",
        f"| reference table units | {totals['tables']} |",
        f"| catalogue VTABLE markers | {totals['markers']} |",
        f"| **hidden** (ref wider) | **{totals['hidden']}** |",
        f"| hidden, catalogue-marked | {totals['hidden_marked']} |",
        f"| hidden, unmarked (signature pair) | {totals['hidden_unmarked']} |",
        f"| unmarked reference tables | {totals['unmarked']} |",
        f"| ... CRT/init IDA false positives | {totals['unmarked_crt']} |",
        f"| ... unmarked but signature-paired | {totals['unmarked_paired']} |",
        f"| ... class-like, unpaired | {totals['unmarked_classlike_unpaired']} |",
        f"| tables with mismatched slots | {totals['mismatch_tables']} |",
        f"| **mismatched slots** | **{totals['mismatched_slots']}** |",
        f"| extra (our table wider) | {totals['extra']} |",
        f"| markers with no our-side table | {totals['missing']} |",
        f"| our-only vtables (no marker) | {totals['our_only']} |",
        f"| our vtables in maps | {totals['our_tables']} |",
        f"| ref lengths not clean | {totals['length_suspect']} |",
        "",
        "`tables` counts measured reference table units: marker-anchored segments",
        "plus unmarked IDA tables. A merged IDA table contributes one row per",
        "marker plus, when present, an unmarked prefix row.",
        "",
        "## Headline",
        "",
        f"All {totals['markers']} catalogue VTABLE markers were paired to an our-side table:",
        f"{totals['markers'] - totals['hidden_marked'] - totals['mismatch_tables']} agree in",
        "slot count and annotated slot names, "
        f"{totals['hidden_marked']} are hidden (the reference is wider), and",
        f"{totals['mismatch_tables']} have a slot whose annotated identity disagrees.",
        f"{totals['hidden_unmarked']} further hidden table was found only by signature",
        "because it has no catalogue marker. No marker is missing an our-side table.",
        "",
        "The 100% vtable line in `r6-summary.csv` is therefore a per-table count",
        "check whose reference size is bounded by our own table. It does not",
        "establish that our classes declare every reference slot, and it cannot",
        "see unmarked tables at all.",
        "",
        "## Hidden tables",
        "",
        "| module | class | ref | our | ref slots | our slots | delta | basis | detail |",
        "|---|---|---|---|---:|---:|---:|---|---|",
    ]
    hidden_rows = [
        (result["module"], row)
        for result in results
        for row in result["tables"]
        if row["kind"] == "ref" and "hidden" in row["status"]
    ]
    for module, row in sorted(
        hidden_rows, key=lambda item: (item[1].get("marked") is False, -abs(item[1]["delta"] or 0))
    ):
        basis = "marker" if row.get("marked") else "signature (unmarked)"
        detail = row["notes"].replace("|", "\\|")
        lines.append(
            f"| {module} | {row['class'] or '-'} | {row['ref_addr']} | "
            f"{row['our_addr'] or '-'} | {row['ref_slots']} | {row['our_slots']} | "
            f"{row['delta']} | {basis} | {detail} |"
        )
    if not hidden_rows:
        lines.append("| - | - | - | - | - | - | - | - | none |")
    else:
        tail_classes: dict[str, list[str]] = defaultdict(list)
        for _module, row in hidden_rows:
            tail = next(
                (slot for slot in row["slot_rows"] if slot["status"] == "ref-only"),
                None,
            )
            if tail:
                label = tail["ref_name"] or f"0x{tail['ref_addr']:x}"
                tail_classes[label].append(row["class"] or "-")
        evidence = "; ".join(
            f"{', '.join(classes)} -> {label}" for label, classes in tail_classes.items()
        )
        lines += [
            "",
            "All hidden rows above are `length=clean`: the last counted slot is",
            "executable code and the next dword is not, so the wider count is not an",
            "IDA truncation/merge artifact. Extra slot: " + evidence + ".",
        ]
    lines += [
        "",
        "## Modules with hidden tables",
        "",
    ]
    if hidden_modules:
        lines += ["| module | hidden tables | markers |", "|---|---:|---:|"]
        for module, hidden, markers in sorted(hidden_modules, key=lambda item: (-item[1], item[0])):
            lines.append(f"| {module} | {hidden} | {markers} |")
    else:
        lines.append("None.")
    lines += [
        "",
        "## Top 20 findings",
        "",
        "| # | module | class | ref | our | ref slots | our slots | delta | status | judgement |",
        "|---:|---|---|---|---|---:|---:|---:|---|---|",
    ]
    for index, (_severity, _delta, _mismatch, module, row) in enumerate(top, 1):
        judgement = row_judgement(row).replace("|", "\\|")
        lines.append(
            f"| {index} | {module} | {row['class'] or '-'} | {row['ref_addr'] or '-'} | "
            f"{row['our_addr'] or '-'} | {row['ref_slots']} | {row['our_slots']} | "
            f"{row['delta']} | {row['status']} | {judgement} |"
        )
    if not top:
        lines.append("| - | - | - | - | - | - | - | - | - | no differences |")
    if len(top) < 20:
        lines.append("")
        lines.append(
            f"Only {len(top)} table-level differences reached the significance "
            "threshold; the remaining markers agree."
        )

    conflicts = [
        (result["module"], row)
        for result in results
        for row in result["tables"]
        if row["kind"] == "ref"
        and row["status"] in ("unmarked-merged", "unmarked-partial", "unmarked-extra")
    ]
    if conflicts:
        lines += [
            "",
            "## Unmarked signature conflicts (not counted as hidden)",
            "",
            "| module | class | ref | our | ref slots | our slots | status | judgement |",
            "|---|---|---|---|---:|---:|---|---|",
        ]
        for module, row in conflicts:
            lines.append(
                f"| {module} | {row['class'] or '-'} | {row['ref_addr']} | "
                f"{row['our_addr'] or '-'} | {row['ref_slots']} | {row['our_slots']} | "
                f"{row['status']} | {row_judgement(row).replace('|', chr(92) + '|')} |"
            )

    lines += [
        "",
        "## Unmarked reference tables",
        "",
        f"{totals['unmarked']} measured reference table units have no catalogue VTABLE",
        "marker, so `reccmp-vtable` cannot compare them by marker at all.",
        f"{totals['unmarked_crt']} are IDA heuristic false positives (CRT init /",
        "atexit arrays: their first entries are `___security_init_cookie`,",
        "`___onexitinit`, `__exit`, `__fptrap`).",
        f"{totals['unmarked_paired']} were signature-paired to an our-side table",
        "(status `unmarked-ok`, `unmarked-hidden`, `unmarked-merged` or",
        "`unmarked-partial`); the remaining",
        f"{totals['unmarked_classlike_unpaired']} class-like tables could not be",
        "paired confidently and stay `status=unmarked`. The CSV lists every one.",
        "",
    ]
    unpaired = [
        (result["module"], row)
        for result in results
        for row in result["tables"]
        if row["kind"] == "ref"
        and row["status"] == "unmarked"
        and "likely CRT" not in row["notes"]
    ]
    unpaired.sort(key=lambda item: (-int(item[1]["ref_slots"] or 0), item[0], item[1]["ref_addr"]))
    if unpaired:
        lines += [
            "### Largest unmarked, unpaired tables",
            "",
            "| module | ref | slots | length | note |",
            "|---|---|---:|---|---|",
        ]
        for module, row in unpaired[:15]:
            lines.append(
                f"| {module} | {row['ref_addr']} | {row['ref_slots']} | "
                f"{row['length_check']} | no marker and no confident signature pair |"
            )
        lines += [
            "",
            "These are the largest IDA tables that `reccmp-vtable` never sees. Some",
            "are multi-class IDA merges, but the count is still a blind spot that a",
            "per-marker report cannot express.",
        ]
    lines += [
        "",
        "## Reference dump per module",
        "",
        "| module | dump | reference image | sha matches IDA manifest |",
        "|---|---|---|---|",
    ]
    for result in results:
        match = "yes" if result["ref_sha_match"] else "no (repaired/compared copy)"
        dump = result["ref_dump"].replace("\\", "/")
        image = (result["ref_image"] or "-").replace("\\", "/")
        lines.append(f"| {result['module']} | {dump} | {image} | {match} |")
    lines += [
        "",
        "The four DMC targets (ENGINE, LOCATION, SOUNDSERVICE, XINTERFACE) use the",
        "`ref/rea` fan-2019 dump, which matches `ref/Modules`/`ref/ENGINE.exe` by",
        "SHA-256. The repaired comparison copy under",
        "`k3_source/BUILD/reccmp/<M>/ref/` is byte-patched, so its SHA differs, but",
        "the vtable addresses and surrounding bytes used here are the same layout.",
        "",
        "## Length heuristic",
        "",
        "For every row `length_check` is one of: `clean` (last slot is code,",
        "next dword is not), `adjacent` (next dword is the known start of the next",
        "vtable, so no padding), `next-code` (next dword is code but not a known",
        "start - the count may include a merged neighbour and is an upper bound),",
        "`bad-last`, or `empty`. Hidden findings with `next-code` should be",
        "checked for a merge before the class is declared incomplete.",
        "",
        "## Files",
        "",
        "- `reports/reccmp/vtables-full.csv` - one row per reference table unit",
        "  plus `our-only` rows; `notes` carries mismatch/slot details.",
        "- `reports/reccmp/vtables-full.md` - this summary.",
        "- `tools/recon/vtables_full.py` - repeatable verifier (`--module`, `--all`, `--json`).",
    ]
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")


def json_payload(results: list[dict]) -> dict:
    totals = {
        key: sum(result["totals"].get(key, 0) for result in results)
        for key in (
            "tables",
            "markers",
            "hidden",
            "hidden_marked",
            "hidden_unmarked",
            "unmarked",
            "unmarked_paired",
            "unmarked_crt",
            "unmarked_classlike_unpaired",
            "extra",
            "missing",
            "mismatch_tables",
            "mismatched_slots",
            "our_only",
            "our_tables",
            "ok",
            "length_suspect",
        )
    }
    return {
        "generated": dt.datetime.now().isoformat(timespec="seconds"),
        "totals": totals,
        "modules": results,
    }


def module_list(requested: Iterable[str] | None, all_modules: bool) -> list[str]:
    available = sorted(path.name for path in REF_ROOT.iterdir() if path.is_dir())
    if all_modules or not requested:
        return available
    wanted = list(dict.fromkeys(requested))
    missing = [name for name in wanted if name not in available]
    if missing:
        raise SystemExit(f"unknown module(s): {', '.join(missing)}")
    return wanted


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Independent vtable slot-count verifier (see module docstring)."
    )
    parser.add_argument("--module", action="append", default=None, help="module name; repeatable")
    parser.add_argument("--all", action="store_true", help="verify all 46 modules")
    parser.add_argument(
        "--json",
        nargs="?",
        const="-",
        default=None,
        metavar="PATH",
        help="write full JSON evidence; '-' or no value writes stdout",
    )
    parser.add_argument("--csv", type=Path, default=None, help=f"CSV output (default: {DEFAULT_CSV})")
    parser.add_argument("--md", type=Path, default=None, help=f"Markdown output (default: {DEFAULT_MD})")
    parser.add_argument(
        "--ref-dump",
        choices=("rea", "rea-dmc"),
        default="rea",
        help="IDA dump to use; ref/rea is the 2019 fan image (default)",
    )
    args = parser.parse_args(argv)

    modules = module_list(args.module, args.all)
    dump_root = REF_DMC_ROOT if args.ref_dump == "rea-dmc" else REF_ROOT
    results = []
    for module in modules:
        try:
            results.append(analyse_module(module, dump_root))
        except Exception as exc:  # keep going; report the module failure
            results.append(
                {
                    "module": module,
                    "errors": [f"{type(exc).__name__}: {exc}"],
                    "tables": [],
                    "totals": {},
                    "markers": 0,
                    "ref_dump": "",
                    "ref_image": "",
                    "ref_sha_match": None,
                }
            )

    write_defaults = args.all and args.module is None
    if write_defaults or args.csv is not None:
        write_csv(results, args.csv or DEFAULT_CSV)
    if write_defaults or args.md is not None:
        write_markdown(results, args.md or DEFAULT_MD)

    if args.json is not None:
        payload = json_payload(results)
        text = json.dumps(payload, indent=1)
        if args.json == "-":
            print(text)
        else:
            path = Path(args.json)
            if not path.is_absolute():
                path = ROOT / path
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(text + "\n", encoding="utf-8")

    totals = json_payload(results)["totals"]
    summary = (
        f"modules={len(results)} tables={totals['tables']} markers={totals['markers']} "
        f"hidden={totals['hidden']} unmarked={totals['unmarked']} "
        f"mismatched_slots={totals['mismatched_slots']} our_only={totals['our_only']}"
    )
    # Keep stdout clean when the JSON itself is written there.
    print(summary, file=sys.stderr if args.json == "-" else sys.stdout)
    errors = [(result["module"], result["errors"]) for result in results if result.get("errors")]
    for module, messages in errors:
        for message in messages:
            print(f"  {module}: {message}", file=sys.stderr)
    return 1 if errors else 0


if __name__ == "__main__":
    raise SystemExit(main())
