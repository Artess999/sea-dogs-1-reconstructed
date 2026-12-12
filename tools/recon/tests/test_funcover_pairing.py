# tools/recon/tests/test_funcover_pairing.py
import sys
from pathlib import Path
from types import SimpleNamespace

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from funcover import pairing


def F(addr, size):
    return SimpleNamespace(addr=addr, size=size)


def N(addr, size, name, fingerprint=""):
    return SimpleNamespace(addr=addr, size=size, name=name, names=(name,),
                           fingerprint=fingerprint)


def keys_for(funcs, key):
    return {f.addr: key for f in funcs}


def bodies(funcs, data):
    return {f.addr: data for f in funcs}


def test_duplicate_classes_count_min():
    ref = [F(0x1000, 8), F(0x1010, 8)]
    our = [F(0x2000, 8), F(0x2010, 8), F(0x2020, 8)]
    pairs = pairing.pair_functions(ref, our, keys_for(ref, "k"), keys_for(our, "k"),
                                   {}, {}, bodies(ref, b"A" * 8), bodies(our, b"A" * 8))
    assert len(pairs) == 2
    assert all(p.level == "exact" and p.matched_bytes == 8 for p in pairs)


def test_shape_pair_is_level_two_and_counts_blocks():
    ref = [F(0x1000, 4)]
    our = [F(0x2000, 4)]
    pairs = pairing.pair_functions(
        ref, our, {}, {}, keys_for(ref, "sk"), keys_for(our, "sk"),
        {0x1000: bytes.fromhex("8b442404")}, {0x2000: bytes.fromhex("8b442408")})
    assert [p.level for p in pairs] == ["shape"]
    assert 0 < pairs[0].matched_bytes < 4


def test_name_match_does_not_require_address_order():
    ref = [N(0x1000, 4, "?F@@YAXXZ"), N(0x1010, 4, "?G@@YAXXZ")]
    our = [N(0x2F00, 4, "?G@@YAXXZ"), N(0x2000, 4, "?F@@YAXXZ")]
    pairs = pairing.pair_functions(
        ref, our, {}, {}, {}, {},
        {0x1000: b"\x90\x90\x90\xc3", 0x1010: b"\x90\x90\x90\xc3"},
        {0x2000: b"\x90", 0x2F00: b"\x90\x90\x90\xc3"})
    found = {(p.ref_addr, p.our_addr): p.level for p in pairs}
    assert found[(0x1010, 0x2F00)] == "name-fp-size"
    assert found[(0x1000, 0x2000)] == "name-fp-size"


def test_fingerprint_then_size_fill_the_rest():
    ref = [N(0x1000, 4, "?F@@YAXXZ", "fp1")]
    our = [N(0x2000, 8, "?G@@YAXXZ", "fp1")]
    pairs = pairing.pair_functions(
        ref, our, {}, {}, {}, {}, {0x1000: b"\x90" * 4}, {0x2000: b"\x90" * 8})
    assert [p.level for p in pairs] == ["name-fp-size"]
    ref2 = [N(0x1000, 4, "?F@@YAXXZ")]
    our2 = [N(0x2000, 4, "?G@@YAXXZ")]
    pairs2 = pairing.pair_functions(
        ref2, our2, {}, {}, {}, {}, {0x1000: b"\x90" * 4}, {0x2000: b"\x90" * 4})
    assert [p.level for p in pairs2] == ["name-fp-size"]


def test_order_is_only_a_tie_break():
    ref = [N(0x1000, 4, "?F@@YAXXZ")]
    our = [N(0x2000, 4, "?G@@YAXXZ"), N(0x2010, 4, "?H@@YAXXZ")]
    pairs = pairing.pair_functions(
        ref, our, {}, {}, {}, {},
        {0x1000: b"\x90" * 4}, {0x2000: b"\x90" * 4, 0x2010: b"\x90" * 4},
        order_pairs={0x1000: 0x2010})
    assert pairs[0].our_addr == 0x2010 and pairs[0].level == "name-fp-size"


def test_order_pairs_fill_what_shape_does_not():
    ref = [F(0x1000, 4)]
    our = [F(0x2000, 4)]
    pairs = pairing.pair_functions(
        ref, our, {}, {}, {}, {},
        {0x1000: b"\x90\x90\x90\xc3"}, {0x2000: b"\x90\x90\x90\xc3"},
        order_pairs={0x1000: 0x2000})
    assert [(p.level, p.matched_bytes) for p in pairs] == [("order", 4)]


def test_block_lcs_counts_identical_blocks_inside_a_pair():
    a = b"A" * 16 + b"B" * 16
    b = b"A" * 16 + b"C" * 16
    assert pairing.block_lcs_bytes(a, b) == 16
    assert pairing.block_lcs_bytes(a, a) == 32


def test_level_one_is_order_independent_across_crossed_classes():
    """Crossed classes must both pair: coverage is not an order metric.

    A single weighted LCS over the two whole key sequences would keep only the
    heavier class (40 B) and lose the 4 B one; the per-class ``min`` rule is
    what makes ``coverage`` order-free, so this test fails on that revert.
    """
    ref = [F(0x1000, 4), F(0x1010, 40)]
    our = [F(0x2000, 40), F(0x2010, 4)]
    pairs = pairing.pair_functions(
        ref, our, {0x1000: "a", 0x1010: "b"}, {0x2000: "b", 0x2010: "a"},
        {}, {},
        {0x1000: b"A" * 4, 0x1010: b"B" * 40},
        {0x2000: b"B" * 40, 0x2010: b"A" * 4})
    assert [(p.ref_addr, p.our_addr, p.level) for p in pairs] == [
        (0x1000, 0x2010, "exact"), (0x1010, 0x2000, "exact")]
    assert sum(p.matched_bytes for p in pairs) == 44


def test_level_one_counts_duplicates_min_across_a_crossing():
    """Two duplicate ``k`` copies plus a crossed ``j``: all three must pair."""
    ref = [F(0x1000, 8), F(0x1010, 8), F(0x1020, 12)]
    our = [F(0x2000, 12), F(0x2010, 8), F(0x2020, 8)]
    pairs = pairing.pair_functions(
        ref, our,
        {0x1000: "k", 0x1010: "k", 0x1020: "j"},
        {0x2000: "j", 0x2010: "k", 0x2020: "k"},
        {}, {},
        {f.addr: b"K" * f.size for f in ref},
        {f.addr: b"K" * f.size for f in our})
    assert sorted((p.ref_addr, p.our_addr) for p in pairs) == [
        (0x1000, 0x2010), (0x1010, 0x2020), (0x1020, 0x2000)]
    assert all(p.level == "exact" for p in pairs)
    assert sum(p.matched_bytes for p in pairs) == 28


def test_internal_branch_only_pairs_counts_legacy_matches():
    pair = pairing.Pair(0x1000, 0x2000, 4, "shape", "s", 3)
    div = pairing.internal_branch_only_pairs([pair], {0x1000: "L"}, {0x2000: "L"})
    assert div == (0x1000,)


def test_internal_branch_only_uses_the_relative_offset():
    """Deferred Task 1 case: bodies differing only in an internal branch offset.

    ``legacy_key`` masks every branch, so the two bodies share a legacy key;
    ``exact_key`` keeps the relative offset, so they are different bodies.
    ``internal_branch_only_pairs`` reports exactly this case: it is the pair the
    gate would call EXACT and ``funcover`` must not.
    """
    from funcover import keys

    ref_body = bytes.fromhex("eb0190c3")      # jmp +1; nop; ret
    our_body = bytes.fromhex("eb0290c3")      # jmp +2; nop; ret
    ref_legacy = {0x1000: keys.legacy_key(ref_body, 0x1000, ())}
    our_legacy = {0x2000: keys.legacy_key(our_body, 0x2000, ())}
    assert ref_legacy[0x1000] == our_legacy[0x2000]
    assert keys.exact_key(ref_body, 0x1000, ()) != \
        keys.exact_key(our_body, 0x2000, ())
    pair = pairing.Pair(
        0x1000, 0x2000, 4, "shape", keys.shape_key(ref_body, 0x1000), 3)
    assert pairing.internal_branch_only_pairs(
        [pair], ref_legacy, our_legacy) == (0x1000,)


def test_internal_branch_only_skips_exact_pairs_and_other_differences():
    from funcover import keys

    same = bytes.fromhex("eb0190c3")
    other = bytes.fromhex("eb0190cc")         # differs in a non-branch byte
    same_legacy = {0x1000: keys.legacy_key(same, 0x1000, ())}
    same_our = {0x2000: keys.legacy_key(same, 0x2000, ())}
    exact_pair = pairing.Pair(
        0x1000, 0x2000, 4, "exact", keys.exact_key(same, 0x1000, ()), 4)
    assert pairing.internal_branch_only_pairs([exact_pair], same_legacy,
                                              same_our) == ()

    other_our = {0x2000: keys.legacy_key(other, 0x2000, ())}
    assert same_legacy[0x1000] != other_our[0x2000]
    shape_pair = pairing.Pair(0x1000, 0x2000, 4, "shape", "s", 3)
    assert pairing.internal_branch_only_pairs([shape_pair], same_legacy,
                                              other_our) == ()

    # a missing legacy key is unknown, never a divergence
    assert pairing.internal_branch_only_pairs([shape_pair], {}, {}) == ()
