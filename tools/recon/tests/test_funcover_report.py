# tools/recon/tests/test_funcover_report.py
import sys
from pathlib import Path
from types import SimpleNamespace

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import compare
from funcmatch.errors import SetupError
from funcover import closure, keys, pairing, report


def P(ref, our, size, level="exact", matched=None):
    return pairing.Pair(ref, our, size, level, f"k{ref:X}",
                        size if matched is None else matched)


def test_mask_uncertain_is_per_module():
    assert report.mask_uncertain("ENGINE", {}, True) is True
    assert report.mask_uncertain("LOCATION", {0x1000: 0x2000}, True) is False
    assert report.mask_uncertain("sea", {0x1000: 0x2000}, False) is False
    with pytest.raises(SetupError):
        report.mask_uncertain("sea", {}, False)


def test_out_of_order_is_what_the_key_lcs_drops():
    pairs = [P(0x1000, 0x2000, 40), P(0x1010, 0x2020, 60)]
    assert report.pairs_in_order(pairs) == {0x1000, 0x1010}


def test_order_loss_drops_the_lighter_side_of_an_inversion():
    pairs = [P(0x1000, 0x2000, 40), P(0x1010, 0x1F00, 60)]
    in_order = report.pairs_in_order(pairs)
    assert in_order == {0x1010}                 # byte-weighted: the 60 B pair wins
    assert report.order_bytes(pairs, in_order) == (40, 1)


def test_coverage_never_exceeds_the_denominator():
    pairs = [P(0x1000, 0x2000, 10)]
    funcs = [SimpleNamespace(addr=0x1000, size=10)]
    result = report.assemble(
        "M", 10, 30, 0.0, pairs,
        closure.Closure((0x1000,), {}, {}, 0), keys.Excluded(0, 0, (), ()),
        funcs, (), False, 0)
    assert result.coverage == 100.0 and result.denominator == 10
    assert result.coverage_full_text == 100.0


def test_padding_share_is_a_column():
    funcs = [SimpleNamespace(addr=0x1000, size=8), SimpleNamespace(addr=0x1008, size=2)]
    result = report.assemble(
        "M", 10, 10, 0.0, [], closure.Closure((), {}, {}, 0),
        keys.Excluded(8, 0, (0x1000,), ()), funcs, (), False, 8)
    assert result.padding_score_share == 80.0


def test_diff_unpaired_share_is_the_part_level_two_cannot_reach():
    pairs = [P(0x1000, 0x2000, 4, "name-fp-size", matched=2)]
    funcs = [SimpleNamespace(addr=0x1000, size=4),
             SimpleNamespace(addr=0x1010, size=6)]
    result = report.assemble(
        "M", 10, 10, 0.0, pairs, closure.Closure((), {}, {}, 0),
        keys.Excluded(0, 0, (), ()), funcs, (), False, 0)
    assert result.diff_unpaired_bytes == 6
    assert result.diff_unpaired_share == 60.0
    assert result.coverage_partial == 20.0


def test_negative_order_contribution_is_preserved():
    pairs = [P(0x1000, 0x2000, 10, "shape", matched=2)]
    funcs = [SimpleNamespace(addr=0x1000, size=10)]
    result = report.assemble(
        "M", 10, 10, 50.0, pairs, closure.Closure((), {}, {}, 0),
        keys.Excluded(0, 0, (), ()), funcs, (), False, 0)
    assert result.coverage_partial_in_order == 20.0
    assert result.coverage_partial_in_order - result.text_score == pytest.approx(-30.0)


def test_lower_bound_and_order_loss_columns():
    pairs = [P(0x1000, 0x2000, 40), P(0x1010, 0x1F00, 60)]
    funcs = [SimpleNamespace(addr=0x1000, size=40),
             SimpleNamespace(addr=0x1010, size=60)]
    result = report.assemble(
        "M", 100, 100, 0.0, pairs, closure.Closure((0x1000,), {}, {}, 0),
        keys.Excluded(0, 0, (), ()), funcs, (), False, 0)
    assert result.coverage_lower == 40.0
    assert result.order_loss == 40.0
    assert result.out_of_order_bytes == 40
    assert result.out_of_order_pairs == 1


# --- beyond the plan's list: the exclusion and masking rules it relies on ---


def test_a_paired_padding_body_never_enters_the_coverage_numerator():
    # Two 0xCC fillers pair with our 0xCC fillers, but 10 of their 20 bytes
    # were already subtracted from the denominator; counting them would give
    # coverage 200 % and unmatched -10.
    pairs = [P(0x1000, 0x2000, 10), P(0x1010, 0x2010, 10)]
    funcs = [SimpleNamespace(addr=0x1000, size=10),
             SimpleNamespace(addr=0x1010, size=10)]
    result = report.assemble(
        "M", 20, 20, 0.0, pairs, closure.Closure((0x1000, 0x1010), {}, {}, 0),
        keys.Excluded(10, 0, (0x1000,), ()), funcs, (), False, 10)
    assert result.denominator == 10
    assert result.coverage == 100.0
    assert result.unmatched_bytes == 0
    assert result.diff_unpaired_bytes == 0


def test_mask_uncertain_blanks_the_three_headline_cells():
    pairs = [P(0x1000, 0x2000, 10)]
    funcs = [SimpleNamespace(addr=0x1000, size=10)]
    result = report.assemble(
        "ENGINE", 10, 10, 0.0, pairs,
        closure.Closure((0x1000,), {}, {}, 0), keys.Excluded(0, 0, (), ()),
        funcs, (), True, 0)
    assert result.coverage is None
    assert result.coverage_lower is None
    assert result.coverage_partial is None
    assert result.mask_uncertain is True


def test_a_pair_without_a_key_is_never_in_order():
    keyless = pairing.Pair(0x1010, 0x1F00, 4, "order", "", 4)
    pairs = [P(0x1000, 0x2000, 4), keyless]
    assert report.pairs_in_order(pairs) == {0x1000}
    assert report.order_bytes(pairs, report.pairs_in_order(pairs)) == (4, 1)


def test_level_and_class_counts_follow_the_pair_list():
    pairs = [P(0x1000, 0x2000, 4), P(0x1010, 0x2010, 4),
             P(0x1020, 0x2020, 4, "shape", matched=2)]
    funcs = [SimpleNamespace(addr=addr, size=4)
             for addr in (0x1000, 0x1010, 0x1020)]
    result = report.assemble(
        "M", 12, 12, 0.0, pairs, closure.Closure((0x1000,), {}, {}, 0),
        keys.Excluded(0, 0, (), ()), funcs, (), False, 0)
    assert (result.exact_pairs, result.name_pairs,
            result.shape_pairs, result.order_pairs) == (2, 0, 1, 0)
    assert result.exact_functions == 2 and result.lower_functions == 1
    assert result.unique_ref_bodies == 3
    assert result.unique_our_bodies == 3          # two exact keys + one body


# --- Task 7: the strict lower bound and the exact partial-vs-score split ---


def pack(bodies, image_base, va=0x1000):
    """Place bodies at their addresses inside one synthetic ``.text`` image."""
    end = max(addr + len(body) for addr, body in bodies.items())
    span = end - (image_base + va)
    data = bytearray(0x200 + span)
    for addr, body in bodies.items():
        offset = 0x200 + (addr - (image_base + va))
        data[offset:offset + len(body)] = body
    return compare.Image(
        path=Path("x.dll"), data=bytes(data),
        sections=[compare.Section(".text", va, span, 0x200, span)],
        image_base=image_base, ts_offset=0, checksum_offset=0,
        debug_dir=(0, 0), export_dir=(0, 0),
    )


def test_strict_bound_guard_rejects_an_impossible_order():
    report.assert_lower_bound(50.0, 60.0, 70.0)      # strict <= lower <= coverage
    with pytest.raises(SetupError):
        report.assert_lower_bound(70.0, 60.0, 80.0)  # strict > lower
    with pytest.raises(SetupError):
        report.assert_lower_bound(55.0, 65.0, 60.0)  # lower > coverage
    report.assert_lower_bound(None, 60.0, 70.0)      # MASK-UNCERTAIN row


def test_lower_strict_keeps_only_fully_verified_pairs():
    funcs = [SimpleNamespace(addr=0x1000, size=4),
             SimpleNamespace(addr=0x1010, size=4)]
    pairs = [P(0x1000, 0x1000, 4), P(0x1010, 0x1010, 4)]
    closed = closure.Closure(
        (0x1000, 0x1010), {}, {"data:unverifiable": 1}, 0,
        unverifiable={0x1010: ("data:unverifiable",)})
    result = report.assemble(
        "M", 8, 8, 0.0, pairs, closed, keys.Excluded(0, 0, (), ()),
        funcs, (), False, 0)
    assert result.coverage_lower == 100.0
    assert result.coverage_lower_strict == 50.0      # only the verified pair
    assert result.lower_strict_drop_pairs == 1
    assert result.lower_strict_drop_bytes == 4
    assert result.lower_unverifiable_pairs == 1
    assert result.lower_unverifiable_data == 1
    assert result.lower_unverifiable_branch == 0
    assert result.lower_exclusive_data == 1


def test_partial_vs_score_decomposition_splits_mask_and_shift():
    # A: byte-identical at the same .text offset -> P and S.
    same = b"\x90" * 8
    # B: the same .text offset, but a relocation-sized dword differs -> mask.
    b_ref = b"\xb8\x11\x22\x33\x44\x90\x90\x90"
    b_our = b"\xb8\x55\x66\x77\x88\x90\x90\x90"
    # C: identical body, but our copy lives at another .text offset -> shift.
    shifted = b"\x55\x8b\xec\x90\x90\x90\x90\xc3"
    rb = {0x10001000: same, 0x10001010: b_ref, 0x10001020: shifted}
    ob = {0x20001000: same, 0x20001010: b_our, 0x20002020: shifted}
    funcs = [SimpleNamespace(addr=addr, size=8)
             for addr in (0x10001000, 0x10001010, 0x10001020)]
    pairs = [P(0x10001000, 0x20001000, 8),
             P(0x10001010, 0x20001010, 8),
             P(0x10001020, 0x20002020, 8)]
    split = report.score_split(
        pairs, {pair.ref_addr for pair in pairs},
        pack(rb, 0x10000000), pack(ob, 0x20000000),
        funcs, keys.Excluded(0, 0, (), ()), rb, ob)
    assert split.pair_bytes == 24
    assert split.score_bytes == 12            # A 8 + B's 4 equal bytes
    assert split.intersection == 12
    assert split.pair_only == 12
    assert split.pair_only_mask == 4          # B's relocated dword
    assert split.pair_only_shift == 8         # C lives at another offset
    assert split.pair_only_block == 0
    assert split.pair_only_unknown == 0
    assert split.score_only == 0
    assert split.score_only_in_pairs == 0
    assert split.same_offset_score == pytest.approx(50.0)
    report.assert_score_split(split, 100.0, 33.0)


def test_level_two_matched_blocks_are_the_block_category():
    block = bytes(range(16))
    ref_body = block + b"\xaa" * 16
    our_body = b"\xbb" * 16 + block
    rb = {0x10001000: ref_body}
    ob = {0x20001000: our_body}
    funcs = [SimpleNamespace(addr=0x10001000, size=32)]
    pairs = [pairing.Pair(0x10001000, 0x20001000, 32, "shape", "k", 16)]
    split = report.score_split(
        pairs, {0x10001000}, pack(rb, 0x10000000), pack(ob, 0x20000000),
        funcs, keys.Excluded(0, 0, (), ()), rb, ob)
    assert split.pair_bytes == 16
    assert split.pair_only_block == 16
    assert split.score_bytes == 0


def test_score_only_bytes_split_inside_and_outside_pairs():
    same = b"\x90" * 8
    paired = {0x10001000: same, 0x10001010: same, 0x10001020: same}
    our = {0x20001000: same, 0x20001010: same, 0x20001020: same}
    funcs = [SimpleNamespace(addr=addr, size=8)
             for addr in (0x10001000, 0x10001010, 0x10001020)]
    # 0x10001000 is in order; 0x10001010 is paired but out of order; 0x10001020
    # has no pair at all.
    pairs = [P(0x10001000, 0x20001000, 8),
             P(0x10001010, 0x20001010, 8)]
    split = report.score_split(
        pairs, {0x10001000}, pack(paired, 0x10000000),
        pack(our, 0x20000000), funcs, keys.Excluded(0, 0, (), ()),
        paired, our)
    assert split.pair_bytes == 8
    assert split.score_bytes == 24
    assert split.score_only == 16
    assert split.score_only_in_pairs == 8
    assert split.score_only_outside_pairs == 8
