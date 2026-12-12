"""Direct idalib + Hex-Rays analyser: emit the shared raw format.

Opens a reference binary in idalib, runs full auto-analysis, collects every
function with a body (recognising entry points IDA missed, evidenced by a
``.rdata``/``.data`` pointer or by ``--also`` hints), and emits assembly with
quoted string references plus Hex-Rays pseudocode through
:func:`dumpkit.raw.write_raw`.

Usage::

    python tools/rea-dump/analysers/ida_dump.py <binary> <raw_dir> [--also <addrs.txt>]

``--also`` reads one entry per line: ``<addr> [size]``, where ``<addr>`` is a
hex address (``10001000`` or ``0x10001000``) and the optional ``<size>`` is the
cross-provider body length in bytes (hex or decimal).  Each address is passed to
``ida_funcs.add_func`` before assembly and recorded with ``"source":
"cross-provider"`` in ``meta["recognized"]``; the size sizes the undefine window
so a neighbouring function is not disturbed.

Exit codes:

    0  success (functions that Hex-Rays could not decompile are recorded in
       ``raw/functions.jsonl`` with ``error`` set, and counted in the warnings)
    2  usage error (argparse)
    3  Hex-Rays could not be initialised
"""

import idapro

import argparse
import faulthandler
import hashlib
import json
import os
import shutil
import sys
import tempfile
import time
from pathlib import Path

# The script runs from ``tools/rea-dump/analysers``; make ``tools/rea-dump``
# importable so ``dumpkit`` resolves.
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import ida_auto
import ida_bytes
import ida_entry
import ida_funcs
import ida_hexrays
import ida_ida
import ida_lines
import ida_name
import ida_nalt
import ida_segment
import ida_ua
import idautils

from dumpkit.contract import hex_addr
from dumpkit.coverage import find_gaps
from dumpkit.extent import extent_trim_allowed
from dumpkit.raw import Insn, RawFunction, write_raw
from dumpkit.sections import is_pointer_section
from dumpkit.vtables import group_vtable_runs, vtable_name

ANALYSER = {"name": "IDA 9.3 (idalib)", "version": "9.3"}

_EXIT_HEXRAYS_UNAVAILABLE = 3


def _sha256(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open("rb") as handle:
        for chunk in iter(lambda: handle.read(1 << 20), b""):
            digest.update(chunk)
    return digest.hexdigest()


def _parse_addr(text: str) -> int | None:
    """Parse one hex address (``10001000`` or ``0x10001000``), else ``None``."""
    value = text.strip()
    if not value or value.startswith("#"):
        return None
    if value.lower().startswith("0x"):
        value = value[2:]
    try:
        return int(value, 16)
    except ValueError:
        return None


def _read_force_pairs(path: str) -> list[tuple[int, int]]:
    """Read ``start end`` hex pairs from a forced-function file."""
    pairs: list[tuple[int, int]] = []
    for line in Path(path).read_text(encoding="utf-8").splitlines():
        stripped = line.strip()
        if not stripped or stripped.startswith("#"):
            continue
        parts = stripped.split()
        if len(parts) < 2:
            continue
        start = _parse_addr(parts[0])
        end = _parse_addr(parts[1])
        if start is not None and end is not None and end > start:
            pairs.append((start, end))
    return pairs


def _force_function(
    start: int, end: int, meta: dict, warnings: list[str]
) -> None:
    """Replace any interior functions with one body ``[start, end)``.

    This is an explicit recovery hint, used only for an address whose bytes
    and the other provider prove the boundary; normal recognition never
    invents a start this way.
    """
    for fn in _collect_functions():
        if start <= fn.start_ea < end:
            try:
                ida_funcs.del_func(fn.start_ea)
            except Exception:
                warnings.append(
                    f"could not delete interior function at {hex_addr(fn.start_ea)}"
                )
    ida_bytes.del_items(start, ida_bytes.DELIT_EXPAND, end - start)
    ida_auto.auto_make_code(start)
    ida_auto.auto_wait()
    _detach_tail(start)
    try:
        accepted = bool(ida_funcs.add_func(start, end))
    except TypeError:
        accepted = False
    except Exception:
        accepted = False
    if not accepted:
        # ``add_func(start, end)`` is not accepted by every IDA build; retry
        # the one-argument form and set the end afterwards.
        try:
            accepted = bool(ida_funcs.add_func(start))
        except Exception:
            accepted = False
    if not accepted:
        warnings.append(f"forced function rejected at {hex_addr(start)}")
        return
    try:
        ida_funcs.set_func_end(start, end)
    except Exception as exc:
        warnings.append(
            f"could not set end of forced function {hex_addr(start)}: {exc}"
        )
    meta["recognized"].append(
        {"address": hex_addr(start), "source": "forced"}
    )


def _trim_extents(
    path: str, meta: dict, warnings: list[str]
) -> int:
    """Shrink functions to the compiler extents read from ``path``."""
    trimmed = 0
    for start, end in _read_force_pairs(path):
        fn = ida_funcs.get_func(start)
        if fn is None or fn.start_ea != start:
            warnings.append(
                f"extent trim skipped at {hex_addr(start)}: no function starts there"
            )
            continue
        if end >= fn.end_ea:
            continue
        tail = bytes(
            ida_bytes.get_byte(ea) for ea in range(end, fn.end_ea)
        )
        allowed, reason = extent_trim_allowed(
            start,
            fn.end_ea,
            end,
            ida_bytes.get_item_head(end),
            tail,
        )
        if not allowed:
            warnings.append(
                f"extent trim skipped at {hex_addr(start)}: {reason}"
            )
            continue
        try:
            accepted = bool(ida_funcs.set_func_end(start, end))
        except Exception as exc:
            accepted = False
            warnings.append(
                f"could not trim {hex_addr(start)}: {exc}"
            )
        if not accepted:
            warnings.append(f"set_func_end refused at {hex_addr(start)}")
            continue
        trimmed += 1
        meta.setdefault("extent_trims", []).append(
            {"address": hex_addr(start), "end": hex_addr(end)}
        )
    return trimmed


def _sections() -> list[dict]:
    """Return ``{"name", "start", "end", "exec"}`` for every segment."""
    sections = []
    for index in range(ida_segment.get_segm_qty()):
        seg = ida_segment.getnseg(index)
        if seg is None:
            continue
        sections.append(
            {
                "name": ida_segment.get_segm_name(seg),
                "start": seg.start_ea,
                "end": seg.end_ea,
                "exec": bool(seg.perm & ida_segment.SEGPERM_EXEC),
            }
        )
    return sections


def _exec_ranges(sections: list[dict]) -> list[tuple[int, int]]:
    return [
        (section["start"], section["end"])
        for section in sections
        if section["exec"]
    ]


def _image_base() -> int:
    return ida_nalt.get_imagebase()


def _entry_point() -> int:
    try:
        return ida_ida.inf_get_start_ea()
    except Exception:
        return ida_entry.get_entry(ida_entry.get_entry_ordinal(0))


def _externals() -> list[int]:
    """Return imported-symbol addresses (the IAT slots in ``.idata``)."""
    addresses: list[int] = []
    for module in range(ida_nalt.get_import_module_qty()):
        def collect(ea, name, ordinal):
            addresses.append(ea)
            return True

        ida_nalt.enum_import_names(module, collect)
    return addresses


def _thunks() -> list[int]:
    """Return start addresses of functions flagged ``FUNC_THUNK``."""
    thunks = []
    for index in range(ida_funcs.get_func_qty()):
        fn = ida_funcs.getn_func(index)
        if fn is not None and fn.flags & ida_funcs.FUNC_THUNK:
            thunks.append(fn.start_ea)
    return thunks


def _data_pointer_targets(sections: list[dict]) -> dict[int, list[int]]:
    """Map every 32-bit pointer (in non-exec sections) into code to its sources.

    Returns ``{target_address: [source_address, ...]}`` for every dword read
    from a non-executable section whose value lands inside an executable range.
    """
    ranges = _exec_ranges(sections)
    targets: dict[int, list[int]] = {}
    for section in sections:
        if section["exec"] or not is_pointer_section(section["name"]):
            continue
        ea = section["start"]
        while ea < section["end"]:
            try:
                value = ida_bytes.get_dword(ea)
            except Exception:
                value = 0
            if value and any(lo <= value < hi for lo, hi in ranges):
                targets.setdefault(value, []).append(ea)
            ea += 4
    return targets


def _in_ranges(ea: int, ranges: list[tuple[int, int]]) -> bool:
    """True when *ea* lies inside one ``[lo, hi)`` range."""
    return any(lo <= ea < hi for lo, hi in ranges)


def _data_ranges(sections: list[dict]) -> list[list[int]]:
    """Return ``[start, end)`` runs of data bytes inside executable segments.

    Adjacent data items are merged into a single run; each item is skipped by
    its full size so multi-byte items (strings, jump tables, alignment blobs)
    are captured whole rather than one head byte at a time.
    """
    runs: list[list[int]] = []
    for start, end in _exec_ranges(sections):
        ea = start
        run_start: int | None = None
        run_end: int | None = None
        while ea < end:
            size = ida_bytes.get_item_size(ea)
            if size <= 0:
                size = 1
            if ida_bytes.is_data(ida_bytes.get_flags(ea)):
                if run_start is None:
                    run_start = ea
                run_end = ea + size
            elif run_start is not None:
                runs.append([run_start, run_end])
                run_start = None
                run_end = None
            ea += size
        if run_start is not None:
            runs.append([run_start, run_end])
    return runs


def _function_intervals() -> list[tuple[int, int]]:
    """Return ``(start, end)`` spans of every current IDA function."""
    intervals: list[tuple[int, int]] = []
    for index in range(ida_funcs.get_func_qty()):
        fn = ida_funcs.getn_func(index)
        if fn is not None:
            intervals.append((fn.start_ea, fn.end_ea))
    return intervals


def _mark_inline_strings(sections: list[dict]) -> None:
    """Mark unreferenced printable-ASCII code islands as string literals.

    IDA decodes an embedded string that sits in a gap between functions (for
    example ``"VC00XC00"``) as code; there is no ``is_data`` flag to classify
    it.  A gap whose non-padding bytes are *all* printable, non-data code is a
    string, not a function: undefine it and create the string literal so the
    later ``is_data`` collection sees it as data.  Leading/trailing ``0xCC``/
    ``0x90``/``0x00`` padding is ignored, but a run of printable bytes inside a
    larger non-printable body (a real function) is left alone.
    """
    ranges = _exec_ranges(sections)
    gaps = find_gaps(ranges, _function_intervals())
    for gap_start, gap_end in gaps:
        lo, hi = gap_start, gap_end
        while lo < hi and ida_bytes.get_byte(lo) in (0xCC, 0x90, 0x00):
            lo += 1
        while hi > lo and ida_bytes.get_byte(hi - 1) in (0xCC, 0x90, 0x00):
            hi -= 1
        if hi - lo < 4:
            continue
        if not all(0x20 <= ida_bytes.get_byte(ea) < 0x7F for ea in range(lo, hi)):
            continue
        if any(ida_bytes.is_data(ida_bytes.get_flags(ea)) for ea in range(lo, hi)):
            continue
        _try_mark_string(lo, hi)


def _try_mark_string(start: int, end: int) -> None:
    """Convert ``[start, end)`` to a string literal when it is unreferenced."""
    if any(
        list(idautils.DataRefsTo(ea)) or list(idautils.CodeRefsTo(ea, 0))
        for ea in range(start, end)
    ):
        return
    ida_bytes.del_items(start, ida_bytes.DELIT_EXPAND, end - start)
    if not ida_bytes.create_strlit(start, end - start, ida_nalt.STRTYPE_C):
        # create_strlit failed: the bytes stay undefined and the gap is
        # reported "unexplained" rather than silently classified as data.
        return


def _is_seh_handler(start: int, end: int) -> bool:
    """True when ``[start, end)`` is an MSVC ``__ehhandler$`` thunk.

    The thunk is ``mov eax, offset <FuncInfo>; jmp ___CxxFrameHandler``; it is
    referenced by unwind data, not by code, and is not a body function in
    either analyser, so it must be explained rather than materialised.
    """
    text: list[str] = []
    for ea in idautils.Heads(start, end):
        if not ida_bytes.is_code(ida_bytes.get_flags(ea)):
            continue
        text.append(ida_lines.tag_remove(ida_lines.generate_disasm_line(ea, 0)))
    return "CxxFrameHandler" in " ".join(text)


def _switch_table_bases(sections: list[dict]) -> set[int]:
    """Return the jump-table base of every switch idiom in executable segments."""
    bases: set[int] = set()
    for start, end in _exec_ranges(sections):
        for ea in idautils.Heads(start, end):
            if not ida_bytes.is_code(ida_bytes.get_flags(ea)):
                continue
            info = ida_nalt.get_switch_info(ea)
            if info is not None:
                bases.add(info.jumps)
    return bases


def _switch_table_ranges(
    sections: list[dict], switch_bases: set[int]
) -> list[list[int]]:
    """Return ``[start, end)`` of every executable gap that starts at a switch
    jump-table address.

    IDA marks only the jump-table entry array as data; the trailing case-index
    table is left undecorated, so the gap it occupies stays ``unexplained``.
    The whole gap up to the next function is table data.
    """
    ranges = _exec_ranges(sections)
    return [
        [gap_start, gap_end]
        for gap_start, gap_end in find_gaps(ranges, _function_intervals())
        if gap_start in switch_bases
    ]


#: Canonical mnemonics of an unconditional transfer that ends a function body.
_TERMINATOR_MNEMS = frozenset(
    {"ret", "retn", "retf", "iret", "retnq", "retfq", "jmp", "jmpfi", "jmpni"}
)


#: Longest linear decode accepted when validating a data-pointer target.  A
#: vtable/function-pointer target is a real function, so a 64 KiB window is
#: enough for the largest body while still bounding the scan of a data blob.
_MAX_DECODE = 0x10000




def _decode_reaches_terminator(start: int, stop: int) -> int | None:
    """Non-destructively decode ``[start, stop)`` and return the terminator.

    Uses :func:`ida_ua.decode_insn` (which mutates nothing) so a data target
    that turns out not to be a function can be rejected before any
    ``del_items``/``create_insn``/``add_func``.  Returns the address of the
    first ``ret``/``retn``/``jmp`` terminator reached before ``stop`` and within
    :data:`_MAX_DECODE` bytes, or ``None``.
    """
    insn = ida_ua.insn_t()
    ea = start
    while ea < stop and ea - start < _MAX_DECODE:
        length = ida_ua.decode_insn(insn, ea)
        if length <= 0:
            return None
        mnem = insn.get_canon_mnem()
        if isinstance(mnem, bytes):
            mnem = mnem.decode("ascii", "replace")
        if mnem in _TERMINATOR_MNEMS:
            return ea
        ea += length
    return None


def _gap_end(target: int, gaps: list[tuple[int, int]]) -> int | None:
    """Return the end of the gap containing *target*, or ``None``."""
    for gap_start, gap_end in gaps:
        if gap_start <= target < gap_end:
            return gap_end
    return None


def _is_boundary_start(ea: int) -> bool:
    """True when *ea* is an item head rather than a tail byte of another item.

    A function start must sit on a real instruction/data boundary.  A tail byte
    (``get_item_head(ea) != ea`` or ``is_tail``) is inside another item; adding
    a function there splits a real body, so such a candidate must be rejected.
    """
    flags = ida_bytes.get_flags(ea)
    return ida_bytes.get_item_head(ea) == ea and not ida_bytes.is_tail(flags)


def _is_post_terminator_start(ea: int) -> bool:
    """True when *ea* is the instruction right after a terminator or padding.

    A real function entry follows a ``ret``/``jmp`` terminator (or alignment
    padding).  A start reached by fall-through from a conditional branch is
    internal to its caller, not a separate entry.
    """
    if ea == 0:
        return False
    if ida_bytes.get_byte(ea - 1) in (0xCC, 0x90, 0x00):
        return True
    head = ida_bytes.get_item_head(ea - 1)
    if head >= ea:
        return False
    insn = ida_ua.insn_t()
    length = ida_ua.decode_insn(insn, head)
    if length <= 0 or head + length != ea:
        return False
    mnem = insn.get_canon_mnem()
    if isinstance(mnem, bytes):
        mnem = mnem.decode("ascii", "replace")
    return mnem in _TERMINATOR_MNEMS


def _xref_candidates(sections: list[dict]) -> set[int]:
    """Orphan code targeted by a data/code reference from a decoded instruction."""
    ranges = _exec_ranges(sections)
    candidates: set[int] = set()
    for start, end in ranges:
        for ea in idautils.Heads(start, end):
            if not ida_bytes.is_code(ida_bytes.get_flags(ea)):
                continue
            for target in idautils.DataRefsFrom(ea):
                if _in_ranges(target, ranges) and ida_funcs.get_func(target) is None:
                    candidates.add(target)
            for target in idautils.CodeRefsFrom(ea, 0):
                if _in_ranges(target, ranges) and ida_funcs.get_func(target) is None:
                    candidates.add(target)
    return candidates


def _short_code_candidates(sections: list[dict]) -> set[int]:
    """Start of every code run inside an executable gap.

    A code run is a maximal run of decoded instruction bytes between two
    function bodies.  IDA has already decoded these bytes as code (an SEH
    handler, an unwind funclet, or a fragment of the x87 CRT math helpers in
    the Debug build), so each run start is handed to ``add_func``, which follows
    the control flow to its real function boundary.  Jump tables, inline
    strings and alignment padding are data and never appear here
    (``_mark_inline_strings``, ``_data_ranges`` and ``_switch_table_bases`` run
    first).
    """
    ranges = _exec_ranges(sections)
    gaps = find_gaps(ranges, _function_intervals())
    candidates: set[int] = set()
    for gap_start, gap_end in gaps:
        ea = gap_start
        run_start: int | None = None
        while ea < gap_end:
            size = ida_bytes.get_item_size(ea)
            if size <= 0:
                size = 1
            if ida_bytes.is_code(ida_bytes.get_flags(ea)):
                if run_start is None:
                    run_start = ea
            elif run_start is not None:
                candidates.add(run_start)
                run_start = None
            ea += size
        if run_start is not None:
            candidates.add(run_start)
    return candidates


def _materialize_body(island: int, body_end: int) -> bool:
    """Undefine ``[island, body_end)``, re-decode as code, and add a function.

    Any function already materialised inside the body (an internal branch
    target or a spurious short-code fragment) is released first so ``add_func``
    can follow flow to the real terminator.  Returns whether ``add_func``
    accepted the island.
    """
    for fn in _collect_functions():
        if island < fn.start_ea < body_end:
            ida_funcs.del_func(fn.start_ea)
    head = ida_bytes.get_item_head(island)
    ida_bytes.del_items(head, 0, body_end - head)
    ida_auto.auto_make_code(island)
    ida_auto.auto_wait()
    _detach_tail(island)
    try:
        return bool(ida_funcs.add_func(island))
    except Exception:
        return False


def _overlaps_data(start: int, end: int) -> bool:
    """True when any byte of ``[start, end)`` is a real IDA data item.

    The island-head check alone is not enough: a code island can begin after a
    data item (an inline string, alignment blob, or jump table) that starts
    deeper in the gap.  Walk every item head in the range.  A data item whose
    bytes decode as an instruction running past the item boundary is a
    misclassified fragment of the island's code (e.g. the front of a split
    ``mov`` at a function boundary), not real data, so it does not trigger a
    skip.
    """
    ea = start
    while ea < end:
        size = ida_bytes.get_item_size(ea)
        if size <= 0:
            size = 1
        if ida_bytes.is_data(ida_bytes.get_flags(ea)):
            insn = ida_ua.insn_t()
            length = ida_ua.decode_insn(insn, ea)
            if length <= size:
                return True
        ea += size
    return False


def _fill_gap_islands(
    sections: list[dict], switch_bases: set[int]
) -> tuple[list[dict], list[str]]:
    """Materialise code islands IDA left as gaps, one gap at a time.

    A gap island is a function body IDA decoded as data (or undefined) rather
    than a function.  Skip leading padding and any gap that overlaps IDA data
    (a string, alignment blob, or jump table stays data for the coverage gate),
    then undefine and re-decode a misclassified island and let ``add_func``
    follow flow to the real terminator.  Only ``add_func``-accepted starts are
    reported; a rejection is returned as a warning, never as success.
    """
    recognized: list[dict] = []
    warnings: list[str] = []
    ranges = _exec_ranges(sections)
    for _pass in range(64):
        gaps = find_gaps(ranges, _function_intervals())
        progressed = False
        for gap_start, gap_end in gaps:
            if gap_start in switch_bases:
                continue
            island = gap_start
            while island < gap_end and ida_bytes.get_byte(island) in (0xCC, 0x90, 0x00):
                island += 1
            if island >= gap_end:
                continue
            # A switch jump table is data, never a function body; the table base
            # may sit one byte past the gap start (after leading padding), so
            # skip it by the island rather than only by the gap start.
            if island in switch_bases:
                continue
            if not _is_boundary_start(island):
                continue
            # An SEH handler thunk (``mov eax, offset; jmp ___CxxFrameHandler``)
            # is code, but the coverage gate treats it as explained data rather
            # than a function; leave it for the SEH classification below.
            if _is_seh_handler(island, gap_end):
                continue
            # Never materialise a gap that overlaps IDA data (a string literal,
            # alignment blob, or jump table): leave it for the coverage gate to
            # classify as data.  Check both the island head and the whole
            # ``[island, gap_end)`` range, since a code island may sit past a
            # data item that begins later in the gap.
            if ida_bytes.is_data(ida_bytes.get_flags(island)):
                continue
            if _overlaps_data(island, gap_end):
                continue
            if ida_bytes.is_code(ida_bytes.get_flags(island)):
                # Already decoded as code: let add_func follow flow.
                _detach_tail(island)
                accepted = False
                try:
                    accepted = bool(ida_funcs.add_func(island))
                except Exception:
                    accepted = False
                if accepted:
                    recognized.append({"address": hex_addr(island), "source": "gap-island"})
                    progressed = True
                    break
                # The body is fragmented by an internal branch target (a
                # spurious short-code function already at the gap boundary):
                # re-decode the whole body up to its real terminator (which may
                # lie beyond the gap) and let add_func follow flow again.
                term = _decode_reaches_terminator(island, island + _MAX_DECODE)
                if term is not None:
                    insn = ida_ua.insn_t()
                    length = ida_ua.decode_insn(insn, term)
                    if length > 0:
                        accepted = _materialize_body(island, term + length)
                else:
                    # No linear terminator: re-decode the gap and retry (a code
                    # island that falls through into the next function).
                    head = ida_bytes.get_item_head(island)
                    ida_bytes.del_items(head, 0, gap_end - head)
                    ida_auto.auto_make_code(island)
                    ida_auto.auto_wait()
                    _detach_tail(island)
                    try:
                        accepted = bool(ida_funcs.add_func(island))
                    except Exception:
                        accepted = False
                if not accepted:
                    warnings.append(f"gap-island rejected at {hex_addr(island)}")
                    continue
                recognized.append({"address": hex_addr(island), "source": "gap-island"})
                progressed = True
                break
            # Undefined bytes: only materialise them when they decode to a
            # function within the gap; otherwise they are data IDA left
            # undefined.
            term = _decode_reaches_terminator(island, gap_end)
            if term is None:
                continue
            insn = ida_ua.insn_t()
            length = ida_ua.decode_insn(insn, term)
            if length <= 0:
                continue
            # Undefine only this island's body (up to its terminator), so a
            # neighbouring function that was already materialised is not wiped.
            if not _materialize_body(island, term + length):
                warnings.append(f"gap-island rejected at {hex_addr(island)}")
                continue
            recognized.append({"address": hex_addr(island), "source": "gap-island"})
            progressed = True
            break
        if not progressed:
            break
        ida_auto.auto_wait()
    return recognized, warnings


def _collect_functions() -> list:
    """Return functions with a body, skipping ``None`` and empty ones."""
    functions = []
    for index in range(ida_funcs.get_func_qty()):
        fn = ida_funcs.getn_func(index)
        if fn is None:
            continue
        if not ida_bytes.is_code(ida_bytes.get_flags(fn.start_ea)):
            continue
        functions.append(fn)
    return functions


def _tail_chunk_starts(functions: list) -> set[int]:
    """Return the start address of every tail chunk across *functions*.

    A tail chunk is code IDA folded into a parent function: a shared
    constructor/destructor tail or an ``__ehhandler$``/``__unwindfunclet$``
    helper.  Each is an independently-addressable function in the original
    object (they are separate COMDATs in the linker map), so they must become
    their own inventory entries rather than inflate a parent's size.
    """
    starts: set[int] = set()
    for fn in functions:
        try:
            iterator = ida_funcs.func_tail_iterator_t(fn)
            has_chunk = iterator.main()
            while has_chunk:
                chunk = iterator.chunk()
                if chunk.start_ea != fn.start_ea:
                    starts.add(chunk.start_ea)
                has_chunk = iterator.next()
        except Exception:
            continue
    return starts


def _detach_tail(address: int) -> bool:
    """Remove *address* as a tail chunk from every function that owns it.

    A shared tail can belong to several parents at once; ``add_func`` refuses
    an address already inside a function, so every parent must release it
    first.  Returns ``True`` when at least one tail chunk was removed.
    """
    detached = False
    for index in range(ida_funcs.get_func_qty()):
        fn = ida_funcs.getn_func(index)
        if fn is None or fn.start_ea == address:
            continue
        try:
            iterator = ida_funcs.func_tail_iterator_t(fn)
            has_chunk = iterator.main()
        except Exception:
            continue
        while has_chunk:
            chunk = iterator.chunk()
            if chunk.start_ea == address:
                ida_funcs.remove_func_tail(fn, address)
                detached = True
                break
            has_chunk = iterator.next()
    return detached


def _func_size(fn) -> int:
    """Function byte size of the main chunk.

    Tail chunks are split into their own functions during recognition, so a
    function's body is its ``[start_ea, end_ea)`` span and nothing more.
    """
    return fn.end_ea - fn.start_ea


def _func_name(fn) -> str:
    name = ida_funcs.get_func_name(fn.start_ea)
    return name if name else f"sub_{fn.start_ea:X}"


def _disassemble(fn) -> list[Insn]:
    """Emit instructions with the ``; comment`` split off and string refs added."""
    insns: list[Insn] = []
    for ea in idautils.FuncItems(fn.start_ea):
        line = ida_lines.tag_remove(ida_lines.generate_disasm_line(ea, 0))
        text = line
        comment = None
        if ";" in line:
            text, _, comment = line.partition(";")
            text = text.rstrip()
            comment = comment.strip()
        # When IDA did not already render the referenced string inline, quote
        # it into the comment so the string reference survives the dump.
        if '"' not in line:
            for ref in idautils.DataRefsFrom(ea):
                if not ida_bytes.is_strlit(ida_bytes.get_flags(ref)):
                    continue
                value = ida_bytes.get_strlit_contents(ref, -1, 0)
                if value is None:
                    continue
                if isinstance(value, bytes):
                    value = value.decode("utf-8", "replace")
                else:
                    value = str(value)
                comment = json.dumps(value, ensure_ascii=False)
                break
        insns.append(Insn(ea, text, comment))
    return insns


def _collect_vtables(sections: list[dict], functions: list) -> list[dict]:
    """Group dword slots in non-executable sections into vtables."""
    code = {fn.start_ea for fn in functions}
    function_names = {fn.start_ea: _func_name(fn) for fn in functions}
    vtables: list[dict] = []
    for section in sections:
        if section["exec"] or not is_pointer_section(section["name"]):
            continue
        slots: list[tuple[int, int]] = []
        ea = section["start"]
        while ea + 4 <= section["end"]:
            try:
                value = ida_bytes.get_dword(ea)
            except Exception:
                value = 0
            slots.append((ea, value))
            ea += 4
        for run in group_vtable_runs(slots, code):
            address = int(run["address"], 16)
            name, class_name = vtable_name(
                ida_name.get_name(address), address
            )
            run["name"] = name
            run["class"] = class_name
            for entry in run["entries"]:
                target = int(entry["address"], 16)
                entry["function"] = function_names.get(target, "")
            vtables.append(run)
    return vtables


def _collect_globals(
    sections: list[dict],
    vtables: list[dict],
    externals: set[int] | None = None,
) -> tuple[list[dict], str | None]:
    """Collect named data items outside executable sections.

    Vtable slot addresses are skipped because they are represented by
    ``vtables.json``. The result is capped so a pathological module cannot
    grow the dump without bound; the cap is reported as a warning.
    """
    exec_ranges = _exec_ranges(sections)
    vtable_slots: set[int] = set()
    for vtable in vtables:
        start = int(vtable["address"], 16)
        for index in range(len(vtable["entries"])):
            vtable_slots.add(start + index * 4)

    externals = externals or set()
    globals_list: list[dict] = []
    for ea, name in idautils.Names():
        if _in_ranges(ea, exec_ranges) or ea in vtable_slots:
            continue
        if ea in externals or name.lower().startswith("__imp_"):
            continue
        flags = ida_bytes.get_flags(ea)
        if not ida_bytes.is_data(flags):
            continue
        size = ida_bytes.get_item_size(ea)
        globals_list.append(
            {
                "address": hex_addr(ea),
                "size": size if size > 0 else 0,
                "name": name,
                "kind": "string" if ida_bytes.is_strlit(flags) else "data",
            }
        )
        if len(globals_list) >= 20000:
            return globals_list, "globals capped at 20000 entries"
    return globals_list, None


def _string_value(ea: int) -> str | None:
    """Return the string literal at *ea*, or ``None`` when it is not one."""
    if not ida_bytes.is_strlit(ida_bytes.get_flags(ea)):
        return None
    value = ida_bytes.get_strlit_contents(ea, -1, 0)
    if value is None:
        return None
    if isinstance(value, bytes):
        return value.decode("utf-8", "replace")
    return str(value)


def _collect_xrefs(functions: list) -> dict[int, dict]:
    """Collect callers, callees, string refs and data refs per function.

    One pass over the decoded instructions keeps the cost linear. A reference
    to an address inside another function is attributed to that function's
    start; a self-reference (a local jump) is ignored. Data references are
    capped at 256 per function so a table-heavy body cannot dominate the tree.
    """
    result: dict[int, dict] = {
        fn.start_ea: {
            "callers": set(),
            "callees": set(),
            "strings": set(),
            "data": set(),
        }
        for fn in functions
    }

    for fn in functions:
        source = result[fn.start_ea]
        for ea in idautils.FuncItems(fn.start_ea):
            for target in idautils.CodeRefsFrom(ea, 0):
                target_fn = ida_funcs.get_func(target)
                if target_fn is None or target_fn.start_ea == fn.start_ea:
                    continue
                source["callees"].add(target_fn.start_ea)
                if target_fn.start_ea in result:
                    result[target_fn.start_ea]["callers"].add(fn.start_ea)
            for target in idautils.DataRefsFrom(ea):
                value = _string_value(target)
                if value is not None:
                    source["strings"].add((target, value))
                elif len(source["data"]) < 256:
                    source["data"].add(target)

    return {
        start: {
            "callers": sorted(info["callers"]),
            "callees": sorted(info["callees"]),
            "strings": [
                {"address": address, "value": value}
                for address, value in sorted(info["strings"])
            ],
            "data_refs": sorted(info["data"]),
        }
        for start, info in result.items()
    }


def _decompile(ea: int):
    try:
        return ida_hexrays.decompile(ea)
    except Exception:
        return None


def _warm_up(ea: int) -> None:
    """Decompile the functions *ea* depends on so a retry can succeed.

    A body with no direct ``call``/``jmp`` (for example ``_strchr`` falling
    through into ``__from_strstr_to_strchr``) is refused by Hex-Rays until the
    fall-through successor has been decompiled.  Decompiling code-flow targets
    and the successor function first makes the retry deterministic.
    """
    fn = ida_funcs.get_func(ea)
    if fn is None:
        return
    starts = set()
    for item in idautils.FuncItems(fn.start_ea):
        for ref in idautils.CodeRefsFrom(item, 1):
            target = ida_funcs.get_func(ref)
            if target is not None and target.start_ea != ea:
                starts.add(target.start_ea)
    successor = ida_funcs.get_func(fn.end_ea)
    if successor is not None and successor.start_ea == fn.end_ea:
        starts.add(successor.start_ea)
    for start in starts:
        _decompile(start)


def _pseudocode(ea: int) -> str | None:
    """Return Hex-Rays pseudocode for *ea*, warming up dependencies and retrying."""
    code = _decompile(ea)
    if code is not None and str(code).strip():
        return str(code)
    _warm_up(ea)
    ida_hexrays.clear_cached_cfuncs()
    code = _decompile(ea)
    if code is not None and str(code).strip():
        return str(code)
    return None


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        prog="ida_dump.py",
        description="Dump one binary to the shared raw format with idalib + Hex-Rays.",
    )
    parser.add_argument("binary", help="path to the PE to analyse")
    parser.add_argument("raw_dir", help="directory to write raw/meta.json + functions.jsonl")
    parser.add_argument("--also", metavar="ADDRS", help="file of hex addresses to recognise")
    parser.add_argument(
        "--force-functions",
        metavar="FILE",
        help="file of 'start end' hex pairs for explicit function recovery",
    )
    parser.add_argument(
        "--trim-extents",
        metavar="FILE",
        help=(
            "file of 'start end' hex pairs from the compiler's records; each "
            "pair may only shrink the recognised function, and only when the "
            "removed tail is alignment that IDA did not decode as code"
        ),
    )
    args = parser.parse_args(argv)

    binary = Path(args.binary)
    raw_dir = Path(args.raw_dir)

    debug_handle = None
    def mark(message: str) -> None:
        if debug_handle is not None:
            debug_handle.write(
                f"{time.strftime('%H:%M:%S')} {message}\n"
            )
            debug_handle.flush()

    debug_dir = os.environ.get("REA_IDA_DEBUG")
    if debug_dir:
        path = Path(debug_dir)
        path.mkdir(parents=True, exist_ok=True)
        debug_handle = (
            path / f"{binary.stem}-{os.getpid()}.log"
        ).open("a", encoding="utf-8", buffering=1)
        faulthandler.dump_traceback_later(
            60, repeat=True, file=debug_handle
        )
        mark(f"START {binary}")

    # Analyse a private copy so idalib never writes or deletes next to the
    # original (``ref/`` is a read-only analysis cache in this project).  The
    # raw metadata still names the original binary, its bytes and its sha256.
    work = Path(tempfile.mkdtemp(prefix="rea-dump-ida-"))
    work_binary = work / binary.name
    opened = False
    try:
        mark("copy")
        shutil.copy2(binary, work_binary)
        mark("open_database")
        idapro.open_database(str(work_binary), True)
        opened = True
        mark("opened")
        ida_auto.auto_wait()
        mark("auto_wait done")

        sections = _sections()
        mark("sections")
        meta = {
            "binary": binary.name,
            "binary_path": str(binary.resolve()),
            "sha256": _sha256(binary),
            "provider": "ida",
            "analyser": ANALYSER,
            "image_base": _image_base(),
            "sections": sections,
            "entry": hex_addr(_entry_point()),
            "externals": _externals(),
            "thunks": _thunks(),
            "vtable_targets": [],
            "recognized": [],
            "warnings": [],
        }

        warnings: list[str] = []

        # --- Recognition: evidence IDA missed, before we re-collect. ---
        # Inline strings (unreferenced printable-ASCII code) are data, not code.
        mark("recognition start")
        _mark_inline_strings(sections)

        # Switch jump tables are data; they must not become functions.
        switch_bases = _switch_table_bases(sections)

        targets = _data_pointer_targets(sections)
        meta["vtable_targets"] = [
            {"address": hex_addr(target), "sources": [hex_addr(src) for src in sources]}
            for target, sources in sorted(targets.items())
        ]

        also_sizes: dict[int, int] = {}
        if args.also:
            try:
                lines = Path(args.also).read_text(encoding="utf-8").splitlines()
            except OSError as exc:
                parser.error(f"cannot read --also file: {exc}")
            for line in lines:
                stripped = line.strip()
                if not stripped or stripped.startswith("#"):
                    continue
                parts = stripped.split()
                address = _parse_addr(parts[0])
                if address is None:
                    warnings.append(f"unparseable --also address: {line!r}")
                    continue
                size = int(parts[1], 0) if len(parts) > 1 else 0
                also_sizes[address] = size

        # Tail bytes of fresh data items: an xref target inside one (a branch
        # target within a misclassified data body) is a misdecode, not a function
        # entry.  Capture them before recognition re-decodes the region as code.
        fresh_data_tails: set[int] = set()
        for start, end in _exec_ranges(sections):
            ea = start
            while ea < end:
                size = ida_bytes.get_item_size(ea)
                if size <= 0:
                    size = 1
                if ida_bytes.is_data(ida_bytes.get_flags(ea)):
                    fresh_data_tails.update(range(ea + 1, ea + size))
                ea += size

        # Recognition runs to a fixpoint: splitting a tail chunk (or adding any
        # function) exposes the SEH handler/unwind funclet that immediately
        # follows it as a fresh code gap, so a single pass would under-report.
        materialized: set[int] = set()
        for _pass in range(16):
            # Executable gaps (for sizing the data-target undefine window).
            exec_gaps = find_gaps(_exec_ranges(sections), _function_intervals())

            # Candidates, weakest evidence first; stronger sources override.
            candidates: dict[int, str] = {}
            for address in _short_code_candidates(sections):
                candidates[address] = "short-code"
            for address in _xref_candidates(sections):
                candidates[address] = "xref"
            # Tail chunks are real functions IDA folded into a parent (shared
            # constructor tails and SEH unwind helpers); every one becomes its
            # own entry so the inventory matches the linker map's COMDATs.
            for address in _tail_chunk_starts(_collect_functions()):
                candidates.setdefault(address, "tail-chunk")
            for target in targets:
                if ida_funcs.get_func(target) is None:
                    candidates.setdefault(target, "data-pointer")
            for address in also_sizes:
                # A Ghidra body is the strongest evidence: it must override a
                # weaker short-code/xref classification, otherwise the
                # cross-provider recovery path never runs.
                candidates[address] = "cross-provider"

            added = 0
            # Materialise the "destructive" candidates first (cross-provider and
            # data-pointer undefine a window), then the code-run candidates, so
            # an undefine never destroys a function already split out.
            def _priority(source: str) -> int:
                return {"cross-provider": 0, "data-pointer": 1}.get(source, 2)

            ordered_candidates = sorted(
                candidates, key=lambda a: (_priority(candidates[a]), a)
            )
            for address in ordered_candidates:
                if address in materialized or address in switch_bases:
                    continue
                redecode_tail = False
                if candidates[address] == "xref" and address in fresh_data_tails:
                    # A branch target inside a fresh data item is a misdecode; it
                    # would split a real body.  A target that follows a real
                    # terminator is a tail-called body and must be re-decoded.
                    if _is_post_terminator_start(address):
                        redecode_tail = True
                    else:
                        warnings.append(
                            f"non-boundary candidate rejected at {hex_addr(address)} "
                            f"({candidates[address]})"
                        )
                        materialized.add(address)
                        continue
                flags = ida_bytes.get_flags(address)
                is_cross = candidates[address] == "cross-provider"
                term = None
                if ida_bytes.is_data(flags) and not is_cross:
                    # A data target referenced by code is only materialised when
                    # it actually decodes to a function; otherwise it is a
                    # referenced inline string, jump table, or data blob and
                    # must stay data.
                    term = _decode_reaches_terminator(address, address + _MAX_DECODE)
                    if term is None:
                        warnings.append(
                            f"unmaterialised data xref at {hex_addr(address)}"
                        )
                        materialized.add(address)
                        continue
                if is_cross:
                    # Ghidra proved a body function here.  Undefine a window
                    # sized from its reported length (plus a safety margin) so
                    # an earlier candidate's undefine cannot reach a
                    # neighbouring function, then decode it as code and let
                    # add_func follow the flow.
                    span = max(also_sizes.get(address, 0) + 0x100, 0x300)
                    ida_bytes.del_items(address, ida_bytes.DELIT_EXPAND, span)
                    ida_auto.auto_make_code(address)
                elif redecode_tail:
                    # Re-decode only the tail-called body (up to its terminator)
                    # so a neighbouring function is not wiped.
                    tail_term = _decode_reaches_terminator(address, address + _MAX_DECODE)
                    tail_insn = ida_ua.insn_t()
                    tail_len = (
                        ida_ua.decode_insn(tail_insn, tail_term)
                        if tail_term is not None
                        else 0
                    )
                    if tail_term is None or tail_len <= 0:
                        materialized.add(address)
                        continue
                    ida_bytes.del_items(
                        address, ida_bytes.DELIT_EXPAND, tail_term + tail_len - address
                    )
                    ida_auto.auto_make_code(address)
                    ida_auto.auto_wait()
                elif ida_bytes.is_data(ida_bytes.get_flags(address)):
                    # Undefine the data gap (plus a small margin) so IDA can
                    # re-decode a vtable/function-pointer body it left as data,
                    # then decode it as code; add_func follows the control flow
                    # to the true boundary.
                    stop = _gap_end(address, exec_gaps)
                    span = (stop - address + 0x40) if stop is not None else _MAX_DECODE
                    ida_bytes.del_items(address, ida_bytes.DELIT_EXPAND, span)
                    ida_auto.auto_make_code(address)
                elif not ida_bytes.is_code(ida_bytes.get_flags(address)):
                    ida_ua.create_insn(address)
                # A tail chunk is already inside one or more functions; release
                # it first or add_func will refuse the address.
                _detach_tail(address)
                try:
                    accepted = bool(ida_funcs.add_func(address))
                except Exception:
                    accepted = False
                if not accepted:
                    # A pending analysis from an earlier candidate in the same
                    # pass can leave the address in an inconsistent state;
                    # flush once and retry before giving up on it.
                    ida_auto.auto_wait()
                    try:
                        accepted = bool(ida_funcs.add_func(address))
                    except Exception:
                        accepted = False
                if not accepted and is_cross:
                    # A Ghidra-proven body inside IDA data or a tail chunk can
                    # still be rejected by add_func. Bound it by the first
                    # linear terminator and materialise that exact span.
                    term = _decode_reaches_terminator(
                        address, address + _MAX_DECODE
                    )
                    if term is not None:
                        term_insn = ida_ua.insn_t()
                        term_len = ida_ua.decode_insn(term_insn, term)
                        if term_len > 0:
                            accepted = _materialize_body(
                                address, term + term_len
                            )
                materialized.add(address)
                if accepted:
                    added += 1
                    meta["recognized"].append(
                        {"address": hex_addr(address), "source": candidates[address]}
                    )

            if added == 0:
                break
            ida_auto.auto_wait()

        # Re-analysis during the loop can re-attach a tail chunk that an
        # earlier pass already split; detach and re-add it one last time.  No
        # auto_wait afterwards, so the split survives.
        for address in sorted(_tail_chunk_starts(_collect_functions())):
            _detach_tail(address)
            try:
                accepted = bool(ida_funcs.add_func(address))
            except Exception:
                accepted = False
            if accepted and address not in materialized:
                meta["recognized"].append(
                    {"address": hex_addr(address), "source": "tail-chunk"}
                )

        # Switch jump tables are data through the end of their gap: the entry
        # array is ``is_data`` but the trailing case-index table is not, so the
        # gap stays unexplained.  Record the whole gap as data (never
        # materialise it).
        switch_ranges = _switch_table_ranges(sections, switch_bases)

        # Gap islands: code IDA decoded but could not turn into a function (its
        # terminator is in a tail chunk, or it falls through into the next
        # function).  Materialise each island one at a time.
        mark("recognition loop done")
        mark("gap islands start")
        gap_recognized, gap_warnings = _fill_gap_islands(sections, switch_bases)
        meta["recognized"].extend(gap_recognized)
        warnings.extend(gap_warnings)
        mark("gap islands done")

        # SEH handler thunks (``mov eax, offset <stru>; jmp ___CxxFrameHandler``)
        # are not functions and not data, yet neither analyser reports them as a
        # body function.  Classify them as explained so the coverage gate does
        # not flag them as unexplained code.
        seh_ranges: list[list[int]] = []
        for gap_start, gap_end in find_gaps(
            _exec_ranges(sections), _function_intervals()
        ):
            ea = gap_start
            while ea < gap_end:
                size = ida_bytes.get_item_size(ea)
                if size <= 0:
                    size = 1
                if not ida_bytes.is_code(ida_bytes.get_flags(ea)):
                    ea += size
                    continue
                run_start = ea
                while run_start < gap_end and ida_bytes.is_code(
                    ida_bytes.get_flags(run_start)
                ):
                    s = ida_bytes.get_item_size(run_start)
                    run_start += s if s > 0 else 1
                if _is_seh_handler(ea, run_start):
                    seh_ranges.append([ea, run_start])
                ea = run_start

        # --- Re-collect after recognition. ---
        # Data bytes inside executable segments explain non-code gaps.  Compute
        # them now: recognition can del_items + auto_make_code + add_func a
        # candidate IDA had left as data, so a pre-recognition value would still
        # list those bytes as data and let a missed function pass as an
        # explained gap.  The SEH thunks and whole switch-table gaps are folded
        # in as explained ranges too.
        if args.force_functions:
            try:
                pairs = _read_force_pairs(args.force_functions)
            except OSError as exc:
                parser.error(f"cannot read --force-functions file: {exc}")
            for start, end in pairs:
                _force_function(start, end, meta, warnings)

        if args.trim_extents:
            try:
                trimmed = _trim_extents(args.trim_extents, meta, warnings)
            except OSError as exc:
                parser.error(f"cannot read --trim-extents file: {exc}")
            mark(f"extent trims: {trimmed}")

        meta["data_ranges"] = _data_ranges(sections) + seh_ranges + switch_ranges

        functions = _collect_functions()
        mark(f"functions collected: {len(functions)}")

        # A recognition can be accepted by add_func and still not persist in
        # the final inventory (IDA may fold it into a neighbouring body). Drop
        # such entries and warn: keeping them makes coverage and the manifest
        # claim a function that is not there.
        final_starts = {fn.start_ea for fn in functions}
        persisted = []
        for entry in meta["recognized"]:
            if int(entry["address"], 16) in final_starts:
                persisted.append(entry)
            else:
                warnings.append(
                    f"recognition did not persist at {entry['address']}"
                )
        meta["recognized"] = persisted

        mark("vtables/globals start")
        meta["vtables"] = _collect_vtables(sections, functions)
        meta["globals"], globals_warning = _collect_globals(
            sections, meta["vtables"], set(meta["externals"])
        )
        if globals_warning:
            warnings.append(globals_warning)
        mark("vtables/globals done")

        # --- Hex-Rays. ---
        mark("hexrays init")
        if not ida_hexrays.init_hexrays_plugin():
            meta["warnings"] = warnings
            write_raw(raw_dir, meta, [])
            print("ida_dump: Hex-Rays failed to initialise", file=sys.stderr)
            return _EXIT_HEXRAYS_UNAVAILABLE

        mark("hexrays ready; xrefs start")
        xrefs = _collect_xrefs(functions)
        mark("xrefs done")
        raw_functions: list[RawFunction] = []
        pseudo_failed = 0
        for fn in sorted(functions, key=lambda f: f.start_ea):
            name = _func_name(fn)
            mark(f"decompile {hex_addr(fn.start_ea)} {name}")
            pseudocode = _pseudocode(fn.start_ea)
            error = None
            if pseudocode is None:
                error = "Hex-Rays produced no pseudocode"
                pseudo_failed += 1
                warnings.append(f"pseudocode failed for {hex_addr(fn.start_ea)} ({name})")
            info = xrefs.get(fn.start_ea, {})
            raw_functions.append(
                RawFunction(
                    addr=fn.start_ea,
                    size=_func_size(fn),
                    name=name,
                    insns=_disassemble(fn),
                    pseudocode=pseudocode,
                    error=error,
                    callers=info.get("callers", []),
                    callees=info.get("callees", []),
                    strings=info.get("strings", []),
                    data_refs=info.get("data_refs", []),
                )
            )

        mark("decompile loop done")
        meta["warnings"] = warnings
        mark("write_raw")
        write_raw(raw_dir, meta, raw_functions)
        mark("written")

        if pseudo_failed:
            print(
                f"ida_dump: {pseudo_failed} function(s) failed to decompile",
                file=sys.stderr,
            )

        print(f"ida_dump: wrote {len(raw_functions)} functions to {raw_dir}")
        return 0
    finally:
        faulthandler.cancel_dump_traceback_later()
        if debug_handle is not None:
            debug_handle.close()
        if opened:
            idapro.close_database(False)
        shutil.rmtree(work, ignore_errors=True)


if __name__ == "__main__":
    raise SystemExit(main())
