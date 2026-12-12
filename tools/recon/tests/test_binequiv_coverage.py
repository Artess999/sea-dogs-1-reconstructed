"""Tests for the our-side "extra function" coverage index.

`ref_covered` is indexed from the start of `.text`, but the PDB function RVAs are
image RVAs.  Indexing with the raw RVA shifted every function by the section VA
(0x1000 on these modules), so a body was scored against its neighbour's bytes -
LOCATION counted 26 "extra" functions instead of 140.
"""

import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))

import binequiv  # noqa: E402


def covered(spans, size=0x3000):
    buf = bytearray(size)
    for start, end in spans:
        buf[start:end] = b"\x01" * (end - start)
    return bytes(buf)


def test_function_offset_is_relative_to_text():
    buf = covered([(0x1000, 0x1100)])
    # Function at image RVA 0x2000 with .text VA 0x1000 -> offsets 0x1000..0x1100.
    assert binequiv.coverage_fraction(buf, 0x2000, 0x100, 0x1000) == 1.0


def test_raw_rva_would_score_the_neighbour():
    """The old code indexed 0x2000 (uncovered) instead of 0x1000 (covered)."""
    buf = covered([(0x1000, 0x1100)])
    assert buf[0x2000] == 0
    assert binequiv.coverage_fraction(buf, 0x2000, 0x100, 0x1000) == 1.0


def test_partial_coverage():
    buf = covered([(0x1000, 0x1080)])
    assert binequiv.coverage_fraction(buf, 0x2000, 0x100, 0x1000) == 0.5


def test_body_past_the_end_is_none():
    buf = covered([(0x1000, 0x1100)])
    assert binequiv.coverage_fraction(buf, 0x2000, 0x4000, 0x1000) is None


def test_function_before_text_is_none():
    buf = covered([(0x1000, 0x1100)])
    assert binequiv.coverage_fraction(buf, 0x800, 0x10, 0x1000) is None


def test_zero_size_is_none():
    assert binequiv.coverage_fraction(covered([(0x1000, 0x1100)]), 0x2000, 0, 0x1000) is None
