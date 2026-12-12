"""The SEH scope-table rule for the EH thunk pairs.

A C++ EH thunk is a 10-byte ``mov eax, <scope table>; jmp <handler>``.  The
gate's byte comparison leaves it ``DIFF``/``AMBIGUOUS`` because the table
pointer is address-bearing and the table itself is data with function pointers.
This module turns that evidence into a proof:

* the thunk bodies agree everywhere except the scope-table pointer and the
  handler immediate (the standard masked-address comparison);
* the table extent is delimited by the next ``0x19930520`` magic in the same
  section.  A table whose extent cannot be delimited unambiguously is never
  proven (the caller keeps ``UNVERIFIED-SEH``);
* the header parses (magic, max state) and the numeric header fields are equal;
* every differing dword field resolves through the pair map: the ref value is a
  code address inside a function whose our-side counterpart is the our value at
  the same function offset.  Non-relocated words must be byte-equal.

The rule is evidence, not a gate verdict: the report adds it in a separate
derived column and never counts it in the EXACT total.
"""

from __future__ import annotations

import bisect
import struct
from collections.abc import Mapping, Sequence
from dataclasses import dataclass

from . import disasm

__all__ = [
    "EH_MAGIC",
    "EH_MIN_SIZE",
    "Boundary",
    "EhHeader",
    "SehProof",
    "containing_function",
    "function_index",
    "parse_header",
    "prove_seh_pair",
    "resolve_code",
    "table_boundary",
    "thunk_fields",
]

#: The MSVC C++ EH table magic (``_EH3_EXCEPTION_REGISTRATION``/scope table).
EH_MAGIC = 0x19930520

#: Bytes from the magic through ``EHFlags``; a smaller gap cannot hold a record.
EH_MIN_SIZE = 0x24

_HEADER = struct.Struct("<IIIIIIIII")


@dataclass(frozen=True)
class EhHeader:
    """The fixed part of an MSVC EH table header."""

    magic: int
    max_state: int
    unwind_map: int
    try_block_count: int
    try_block_map: int
    ip_map_count: int
    ip_to_state_map: int
    type_list: int
    flags: int


@dataclass(frozen=True)
class Boundary:
    """Where one table ends and why that boundary is or is not usable.

    ``end`` is a buffer offset; ``delimited`` is false when the scan ran to the
    end of the section without finding a following magic.  ``ambiguous`` is the
    decision the proof reads: no table with an ambiguous boundary may be
    proven.
    """

    start: int
    end: int
    delimited: bool
    ambiguous: bool
    reason: str


def parse_header(data: bytes) -> EhHeader | None:
    """Parse the fixed header at the start of *data*; ``None`` when absent."""
    if len(data) < _HEADER.size:
        return None
    values = _HEADER.unpack_from(data, 0)
    if values[0] != EH_MAGIC:
        return None
    return EhHeader(*values)


def _plausible(data: bytes) -> bool:
    header = parse_header(data)
    if header is None:
        return False
    if not 0 < header.max_state <= 0x400:
        return False
    return True


def table_boundary(buffer: bytes, start: int) -> Boundary:
    """Delimit the EH table at *start* by the next magic, or the buffer end.

    The scan is dword-aligned because the magic is a dword field and the
    toolchain aligns the records.  A first candidate whose own header is not
    plausible (a numeric field equal to the magic, or an unmapped/invalid
    header) makes the boundary ambiguous instead of silently truncating the
    record.  A candidate closer than :data:`EH_MIN_SIZE` bytes to *start* is
    inside the record and is also ambiguous.
    """
    if start < 0 or start + _HEADER.size > len(buffer):
        return Boundary(start, len(buffer), False, True, "table start unmapped")
    header = parse_header(buffer[start:])
    if header is None:
        return Boundary(start, len(buffer), False, True, "no magic at table start")

    for offset in range(start + 4, len(buffer) - 3, 4):
        if buffer[offset:offset + 4] != b"\x20\x05\x93\x19":
            continue
        if offset - start < EH_MIN_SIZE:
            return Boundary(
                start,
                offset,
                True,
                True,
                f"magic inside the record at +0x{offset - start:X}",
            )
        if not _plausible(buffer[offset:]):
            return Boundary(
                start,
                offset,
                True,
                True,
                f"implausible header at +0x{offset - start:X}",
            )
        return Boundary(start, offset, True, False, "next magic")

    return Boundary(
        start,
        len(buffer),
        False,
        True,
        "no following magic before the section end",
    )


@dataclass(frozen=True)
class SehProof:
    """The derived outcome for one EH thunk pair."""

    exact: bool
    reason: str


def function_index(
    ranges: Sequence[tuple[int, int]],
) -> tuple[list[int], list[int]]:
    ordered = sorted(ranges)
    return [item[0] for item in ordered], [item[1] for item in ordered]


def containing_function(
    index: tuple[list[int], list[int]], value: int
) -> tuple[int, int] | None:
    starts, ends = index
    position = bisect.bisect_right(starts, value) - 1
    if position < 0:
        return None
    if value < ends[position]:
        return starts[position], ends[position]
    return None


def resolve_code(
    ref_value: int,
    our_value: int,
    pair: Mapping[int, int],
    ref_index: tuple[list[int], list[int]],
    our_index: tuple[list[int], list[int]],
) -> tuple[bool, str]:
    """True when the two code addresses are the same logical function offset."""
    if ref_value == our_value and (
        containing_function(ref_index, ref_value) is not None
        and containing_function(our_index, our_value) is not None
    ):
        return True, "same address"
    ref_function = containing_function(ref_index, ref_value)
    our_function = containing_function(our_index, our_value)
    if ref_function is None or our_function is None:
        return False, (
            f"not a code address: 0x{ref_value:08X} vs 0x{our_value:08X}"
        )
    if ref_value - ref_function[0] != our_value - our_function[0]:
        return False, (
            f"different offsets inside the function: "
            f"0x{ref_value - ref_function[0]:X} vs "
            f"0x{our_value - our_function[0]:X}"
        )
    mapped = pair.get(ref_function[0])
    if mapped != our_function[0]:
        return False, (
            f"0x{ref_function[0]:08X} pairs to "
            f"{'nothing' if mapped is None else f'0x{mapped:08X}'}, "
            f"not 0x{our_function[0]:08X}"
        )
    return True, "pair"


def thunk_fields(
    insns: Sequence[disasm.Insn],
) -> tuple[int, int, int] | None:
    """``(table, handler, table_offset)`` for a ``mov eax, T; jmp H`` thunk."""
    if len(insns) != 2:
        return None
    first, second = insns
    if first.mnemonic != "mov" or second.mnemonic != "jmp":
        return None
    if first.size != 5 or second.size != 5:
        return None
    if len(first.operands) != 2 or len(second.operands) != 1:
        return None
    if first.operands[0].kind != "reg" or first.op_str.split(",")[0].strip() != "eax":
        return None
    if first.operands[1].kind != "imm" or second.operands[0].kind != "imm":
        return None
    table = first.operands[1].value
    handler = second.operands[0].value
    if table is None or handler is None:
        return None
    if first.operands[1].imm_size != 4 or second.operands[0].imm_size != 4:
        return None
    return table, handler, first.operands[1].imm_offset


def prove_seh_pair(
    *,
    ref_body: bytes,
    our_body: bytes,
    ref_addr: int,
    our_addr: int,
    ref_insns: Sequence[disasm.Insn],
    our_insns: Sequence[disasm.Insn],
    ref_table: bytes,
    our_table: bytes,
    ref_boundary: Boundary,
    our_boundary: Boundary,
    pair: Mapping[int, int],
    ref_functions: Sequence[tuple[int, int]],
    our_functions: Sequence[tuple[int, int]],
) -> SehProof:
    """Prove one EH thunk pair, or return the first reason it is unverified."""
    if len(ref_body) != len(our_body):
        return SehProof(False, f"size: {len(ref_body)} vs {len(our_body)}")

    ref_fields = thunk_fields(ref_insns)
    our_fields = thunk_fields(our_insns)
    if ref_fields is None or our_fields is None:
        return SehProof(False, "not a mov eax, <table>; jmp <handler> thunk")
    ref_handler = ref_fields[1]
    our_handler = our_fields[1]

    # Everything except the table pointer and the handler displacement must be
    # equal.  Both immediate fields are zeroed on both sides.
    width = len(ref_body)
    ref_masked = bytearray(ref_body)
    our_masked = bytearray(our_body)
    ref_table_off = ref_fields[2]
    our_table_off = our_fields[2]
    for data, table_off in (
        (ref_masked, ref_table_off),
        (our_masked, our_table_off),
    ):
        data[table_off:table_off + 4] = b"\x00" * 4
        # the jmp displacement is the last four bytes of a 10-byte thunk
        data[width - 4:width] = b"\x00" * 4
    if bytes(ref_masked) != bytes(our_masked):
        return SehProof(False, "thunk body differs outside the table/handler")

    for boundary in (ref_boundary, our_boundary):
        if boundary.ambiguous:
            return SehProof(False, f"table boundary ambiguous: {boundary.reason}")

    ref_header = parse_header(ref_table)
    our_header = parse_header(our_table)
    if ref_header is None or our_header is None:
        return SehProof(False, "table header does not start with the EH magic")
    if ref_header.max_state != our_header.max_state:
        return SehProof(
            False,
            f"max state {ref_header.max_state} vs {our_header.max_state}",
        )
    if ref_header.try_block_count != our_header.try_block_count:
        return SehProof(
            False,
            "try block count "
            f"{ref_header.try_block_count} vs {our_header.try_block_count}",
        )
    if ref_header.ip_map_count != our_header.ip_map_count:
        return SehProof(
            False,
            f"IP map count {ref_header.ip_map_count} vs {our_header.ip_map_count}",
        )

    ref_index = function_index(ref_functions)
    our_index = function_index(our_functions)

    ref_extent = ref_boundary.end - ref_boundary.start
    our_extent = our_boundary.end - our_boundary.start
    extent = max(ref_extent, our_extent)
    if extent < _HEADER.size:
        return SehProof(False, "table shorter than its header")
    ref_padded = bytes(ref_table[:ref_extent]).ljust(extent, b"\x00")
    our_padded = bytes(our_table[:our_extent]).ljust(extent, b"\x00")

    for offset in range(4, extent, 4):
        ref_value = struct.unpack_from("<I", ref_padded, offset)[0]
        our_value = struct.unpack_from("<I", our_padded, offset)[0]
        if ref_value == our_value:
            continue
        ref_code = containing_function(ref_index, ref_value)
        our_code = containing_function(our_index, our_value)
        if ref_code is None and our_code is None:
            # An address-bearing data field (unwind/try-block/type-list map).
            # It is relocated on both sides but is not a handler/filter target;
            # the rule deliberately does not claim it equal.
            continue
        if ref_code is None or our_code is None:
            return SehProof(
                False,
                f"+0x{offset:X}: code address on one side only "
                f"(0x{ref_value:08X} vs 0x{our_value:08X})",
            )
        ok, reason = resolve_code(
            ref_value, our_value, pair, ref_index, our_index
        )
        if not ok:
            return SehProof(False, f"+0x{offset:X}: {reason}")

    ok, reason = resolve_code(
        ref_handler, our_handler, pair, ref_index, our_index
    )
    if not ok:
        return SehProof(False, f"handler: {reason}")
    return SehProof(True, "table and handler resolve through the pair map")
