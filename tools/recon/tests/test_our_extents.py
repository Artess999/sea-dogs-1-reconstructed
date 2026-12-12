"""Tests for the object-debug function extents reader."""

from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from our_extents import records_from_bytes


def _record(name: str, size: int, dbg_start: int = 0, dbg_end: int | None = None) -> bytes:
    if dbg_end is None:
        dbg_end = size - 1
    payload = (
        b'\x00' * 12
        + struct.pack('<I', size)
        + struct.pack('<I', dbg_start)
        + struct.pack('<I', dbg_end)
        + struct.pack('<I', 0x189F)   # type index
        + struct.pack('<I', 0)        # section offset (linker fixes it)
        + struct.pack('<H', 0)        # segment
        + b'\x00'                      # flags
        + name.encode('latin-1') + b'\x00'
    )
    return struct.pack('<HH', len(payload), 0x1110) + payload


def test_reads_name_and_code_size():
    data = _record('BI_ImageLineNode::Realize', 258)
    assert records_from_bytes(data) == [('BI_ImageLineNode::Realize', 258)]


def test_skips_a_record_whose_debug_end_exceeds_the_code():
    data = _record('Broken', 10, dbg_start=2, dbg_end=99)
    assert records_from_bytes(data) == []


def test_reads_two_records_in_file_order():
    data = _record('A::First', 20) + _record('A::Second', 30)
    assert records_from_bytes(data) == [('A::First', 20), ('A::Second', 30)]
