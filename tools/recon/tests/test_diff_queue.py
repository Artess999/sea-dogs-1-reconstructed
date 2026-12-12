"""Tests for the DIFF-queue ranking (closeness, ordering)."""

from __future__ import annotations

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from diff_queue import Entry, closeness, rank


def _entry(ref: int, size: int, value: float, order: int) -> Entry:
    return Entry(
        ref=ref, our=ref + 0x10, ref_size=size, our_size=size,
        closeness=value, first_index=None, first_ref="", first_our="",
        note="", derived="", order=order,
    )


def test_closeness_of_equal_bodies_is_one():
    assert closeness(b"abcd", b"abcd") == 1.0


def test_closeness_counts_equal_bytes_below_one_block():
    # Both bodies fit in one 16-byte block, so the comparison is byte for byte.
    assert closeness(b"abcd", b"abXd") == 0.75


def test_closeness_of_an_empty_reference_is_zero():
    assert closeness(b"", b"abcd") == 0.0


def test_rank_orders_by_closeness_then_size_then_csv_order():
    small_close = _entry(0x10, 10, 0.9, 0)
    big_close = _entry(0x20, 20, 0.9, 1)
    closer = _entry(0x30, 5, 0.95, 2)
    first = _entry(0x40, 5, 0.9, 3)
    assert [e.ref for e in rank([small_close, big_close, closer, first])] == [
        0x30, 0x20, 0x10, 0x40,
    ]
