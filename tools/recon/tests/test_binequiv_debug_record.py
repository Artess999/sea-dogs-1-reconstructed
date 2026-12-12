"""Tests for the RSDS debug-record normalisation in binequiv.

Decision 22 excludes the debug record from the `.rdata` comparison.  The record
is `RSDS` + 16-byte GUID + 4-byte age + NUL-terminated path, and it sits in
`.rdata`, not in a dedicated debug section, so it used to be counted as a real
content difference (three modules were labelled `real-differences` for 16-17
bytes of PDB signature alone).
"""

import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))

import binequiv  # noqa: E402


def record(path: bytes = b"d:\\build\\m.pdb") -> bytes:
    return b"RSDS" + bytes(range(16)) + b"\x01\x00\x00\x00" + path + b"\x00"


def test_span_covers_signature_guid_age_and_path():
    blob = b"\xaa" * 8 + record() + b"\xbb" * 4
    spans = binequiv.rsds_spans(blob)
    assert spans == [(8, len(record()))]


def test_no_record_no_spans():
    assert binequiv.rsds_spans(b"nothing here") == []


def test_two_records():
    blob = record(b"a.pdb") + b"\x00" * 16 + record(b"b.pdb")
    spans = binequiv.rsds_spans(blob)
    assert len(spans) == 2
    assert spans[0][0] == 0
    assert spans[1][0] == len(record(b"a.pdb")) + 16


def test_unterminated_path_is_capped():
    blob = b"RSDS" + bytes(16) + bytes(4) + b"x" * 400
    spans = binequiv.rsds_spans(blob)
    assert len(spans) == 1
    start, width = spans[0]
    assert start == 0
    assert width == binequiv.RSDS_FIXED + binequiv.RSDS_MAX_PATH


def test_fixed_part_always_covered():
    blob = b"RSDS" + bytes(16) + b"\x02\x00\x00\x00"  # no path, no NUL
    spans = binequiv.rsds_spans(blob)
    assert spans == [(0, binequiv.RSDS_FIXED)]
