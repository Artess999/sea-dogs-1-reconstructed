# tools/recon/tests/test_funcover_sequence.py
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from funcover import sequence


def test_weighted_lcs_prefers_bytes_over_count():
    ref = [(0x1000, "a"), (0x1010, "b"), (0x1020, "c")]
    our = [(0x2000, "a"), (0x2010, "c"), (0x2020, "b")]
    weight = {"a": 4, "b": 100, "c": 4}
    assert sequence.weighted_key_lcs(ref, our, weight) == [(0x1000, 0x2000), (0x1010, 0x2020)]


def test_lcs_keeps_duplicate_classes_together():
    ref = [(0x1000, "a"), (0x1010, "a")]
    our = [(0x2000, "a"), (0x2010, "a")]
    assert sequence.weighted_key_lcs(ref, our, {"a": 8}) == [(0x1000, 0x2000), (0x1010, 0x2010)]


def test_empty_side_gives_no_pairs():
    assert sequence.weighted_key_lcs([], [(0x2000, "a")], {"a": 4}) == []
