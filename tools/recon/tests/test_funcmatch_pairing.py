import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from funcmatch import pairing
from order import OurFunc, RefFunc


def _ref(addr, size, name, files=()):
    return RefFunc(addr, size, name, frozenset(files))


def _our(addr, size, names, unit="a.obj"):
    return OurFunc(addr, size, tuple(names), unit)


def test_unique_name_pairs():
    result = pairing.pair_functions(
        [_ref(0x1000, 8, "Alpha")],
        [_our(0x2000, 8, ["Alpha"])],
    )
    assert result.pairs == {0x1000: 0x2000}
    assert result.by[0x1000] == "name"


def test_order_anchor_is_used():
    result = pairing.pair_functions(
        [_ref(0x1000, 8, "sub_1000")],
        [_our(0x2000, 8, ["sub_2000"])],
        anchors={0x1000: 0x2000},
    )
    assert result.pairs == {0x1000: 0x2000}
    assert result.by[0x1000] == "anchor"


def test_same_address_identical_body_beats_a_misleading_name():
    # A byte-exact module can carry swapped/aliased symbol names (touch's
    # `_memcpy`/`_memcpy_0` vs the map's `_memmove`/`_memcpy`). The identical
    # body at the same address is stronger evidence than the name.
    result = pairing.pair_functions(
        [_ref(0x1000, 8, "MemCopy")],
        [_our(0x1000, 8, ["MemMove"]), _our(0x2000, 8, ["MemCopy"])],
        ref_body={0x1000: b"A" * 8},
        our_body={0x1000: b"A" * 8, 0x2000: b"B" * 8},
    )
    assert result.pairs[0x1000] == 0x1000
    assert result.by[0x1000] == "body"


def test_identical_bodies_form_a_body_set():
    ref = [_ref(0x1000, 8, "sub_1000"), _ref(0x1010, 8, "sub_1010")]
    our = [_our(0x2000, 8, ["sub_2000"]), _our(0x2010, 8, ["sub_2010"])]
    result = pairing.pair_functions(
        ref, our,
        ref_body={0x1000: b"A" * 8, 0x1010: b"A" * 8},
        our_body={0x2000: b"A" * 8, 0x2010: b"A" * 8},
    )
    assert result.ambiguous == ()
    assert result.body_sets == ((0x1000, 0x1010),)
    assert set(result.by.values()) == {"body-set"}


def test_equal_evidence_with_different_verdicts_is_ambiguous():
    ref = [_ref(0x1000, 8, "sub_1000")]
    our = [_our(0x2000, 8, ["sub_2000"]), _our(0x2010, 8, ["sub_2010"])]
    result = pairing.pair_functions(
        ref, our,
        equivalence_key=lambda ref_addr, our_addr: "A" if our_addr == 0x2000 else "B",
    )
    assert result.ambiguous == (0x1000,)
    assert 0x1000 not in result.pairs


def test_extras_are_reported():
    result = pairing.pair_functions(
        [],
        [_our(0x2000, 8, ["sub_2000"])],
    )
    assert result.extras == (0x2000,)


def test_result_is_deterministic():
    ref = [_ref(0x1000, 8, "Alpha")]
    our = [_our(0x2000, 8, ["Alpha"])]
    assert pairing.pair_functions(ref, our) == pairing.pair_functions(ref, our)


def test_size_tier_is_capped_for_large_classes():
    # A CRT/thunk-heavy module can hold thousands of functions with one size.
    # Materialising the whole size class for every ref is quadratic; the cap
    # is the regression guard, not a wall-clock assertion.
    ref = [
        _ref(0x10000000 + index * 0x10, 8, f"sub_{0x10000000 + index * 0x10:X}")
        for index in range(2000)
    ]
    our = [
        _our(0x20000000 + index * 0x10, 8, [f"sub_{0x20000000 + index * 0x10:X}"])
        for index in range(2000)
    ]
    result = pairing.pair_functions(ref, our)
    cap = pairing.SIZE_CANDIDATE_CAP
    assert len(result.candidates) == len(ref)
    assert (
        max(len(candidates) for candidates in result.candidates.values()) <= cap
    )
    assert (
        sum(len(candidates) for candidates in result.candidates.values())
        <= len(ref) * cap
    )


def test_size_tier_is_skipped_when_stronger_evidence_exists():
    ref = [_ref(0x1000, 5, "sub_1000")]
    our = [
        _our(0x2000 + index * 0x10, 5, [f"sub_{0x2000 + index * 0x10:X}"])
        for index in range(10)
    ]
    # The two bodies share a mnemonic fingerprint ("push") but not an exact
    # masked body: a plain push immediate is a value, not an address. The
    # fingerprint tier (90) is therefore what prevents the size tier.
    result = pairing.pair_functions(
        ref, our,
        ref_body={0x1000: bytes.fromhex("6801000000")},
        our_body={0x2000: bytes.fromhex("6802000000")},
    )
    assert result.pairs == {0x1000: 0x2000}
    assert result.by[0x1000] == "fingerprint"
    assert result.candidates[0x1000]
    assert all(
        candidate.score >= 70 for candidate in result.candidates[0x1000]
    )


def test_capped_size_tier_still_reports_ambiguity():
    ref = [_ref(0x1000, 8, "sub_1000")]
    our = [
        _our(0x2000 + index * 0x10, 8, [f"sub_{0x2000 + index * 0x10:X}"])
        for index in range(10)
    ]
    result = pairing.pair_functions(
        ref, our,
        equivalence_key=lambda ref_addr, our_addr: "A" if our_addr == 0x2000 else "B",
    )
    assert result.ambiguous == (0x1000,)
    assert 0x1000 not in result.pairs
    assert len(result.candidates[0x1000]) == pairing.SIZE_CANDIDATE_CAP


def test_single_same_size_candidate_is_added():
    result = pairing.pair_functions(
        [_ref(0x1000, 8, "sub_1000")],
        [_our(0x2000, 8, ["sub_2000"])],
    )
    assert result.pairs == {0x1000: 0x2000}
    assert result.by[0x1000] == "size"
    assert [candidate.score for candidate in result.candidates[0x1000]] == [50]


# --- exact-body evidence -------------------------------------------------
#
# The funclet below is the real Rank-16 shape (battle_interface): a 14-byte
# EH cleanup that loads `ecx`, adds a field offset and tail-jumps to a
# destructor. The two ref funclets differ only in that offset, and our build
# emitted them in the opposite order.

FUNCLET_178 = bytes.fromhex("8b4df081c178010000e9ba31feff")
FUNCLET_1A8 = bytes.fromhex("8b4df081c1a8010000e9ba31feff")


def test_crossed_byte_equal_funclets_pair_by_exact_body():
    # Ref order is +0x178 then +0x1A8; our order is +0x1A8 then +0x178, and
    # the caller's order anchors follow the emitted positions. Only the body
    # proves which funclet is which.
    ref = [_ref(0x1000, 14, "sub_1000"), _ref(0x1010, 14, "sub_1010")]
    our = [_our(0x2000, 14, ["sub_2000"]), _our(0x2010, 14, ["sub_2010"])]
    result = pairing.pair_functions(
        ref,
        our,
        anchors={0x1000: 0x2000, 0x1010: 0x2010},
        ref_body={0x1000: FUNCLET_178, 0x1010: FUNCLET_1A8},
        our_body={0x2000: FUNCLET_1A8, 0x2010: FUNCLET_178},
    )
    assert result.pairs == {0x1000: 0x2010, 0x1010: 0x2000}
    assert result.by[0x1000] == "exact-body"
    assert result.by[0x1010] == "exact-body"


def test_exact_body_outranks_a_name_match_at_another_address():
    ref = [_ref(0x1000, 14, "sub_1000")]
    our = [_our(0x2000, 14, ["sub_1000"]), _our(0x2010, 14, ["sub_2010"])]
    result = pairing.pair_functions(
        ref,
        our,
        anchors={0x1000: 0x2000},
        ref_body={0x1000: FUNCLET_178},
        our_body={0x2000: FUNCLET_1A8, 0x2010: FUNCLET_178},
    )
    assert result.pairs == {0x1000: 0x2010}
    assert result.by[0x1000] == "exact-body"


def test_name_pair_with_a_different_body_still_pairs_by_name():
    result = pairing.pair_functions(
        [_ref(0x1000, 8, "Alpha")],
        [_our(0x2000, 8, ["Alpha"])],
        ref_body={0x1000: b"\x90" * 8},
        our_body={0x2000: b"\x91" * 8},
    )
    assert result.pairs == {0x1000: 0x2000}
    assert result.by[0x1000] == "name"


def test_duplicate_exact_body_class_pairs_the_minimum():
    body = FUNCLET_178
    ref = [
        _ref(0x1000, 14, "sub_1000"),
        _ref(0x1010, 14, "sub_1010"),
        _ref(0x1020, 14, "sub_1020"),
    ]
    our = [_our(0x2000, 14, ["sub_2000"]), _our(0x2010, 14, ["sub_2010"])]
    result = pairing.pair_functions(
        ref,
        our,
        ref_body={func.addr: body for func in ref},
        our_body={func.addr: body for func in our},
    )
    assert len(result.pairs) == 2
    assert result.pairs == {0x1000: 0x2000, 0x1010: 0x2010}
    assert set(result.by.values()) == {"body-set"}
    assert 0x1020 not in result.pairs


def test_duplicate_exact_body_class_keeps_the_anchor_member():
    # A key class can hold several byte-equal copies. Address order alone would
    # take 0x2000; the caller's anchor is the order-consistent member and is
    # kept, so the fix never loses an existing pair to an arbitrary address.
    body = FUNCLET_178
    result = pairing.pair_functions(
        [_ref(0x1000, 14, "sub_1000")],
        [_our(0x2000, 14, ["sub_2000"]), _our(0x2010, 14, ["sub_2010"])],
        anchors={0x1000: 0x2010},
        ref_body={0x1000: body},
        our_body={0x2000: body, 0x2010: body},
    )
    assert result.pairs == {0x1000: 0x2010}


def test_duplicate_exact_body_class_prefers_an_exact_name():
    body = FUNCLET_178
    result = pairing.pair_functions(
        [_ref(0x1000, 14, "Alpha")],
        [_our(0x2000, 14, ["Beta"]), _our(0x2010, 14, ["Alpha"])],
        ref_body={0x1000: body},
        our_body={0x2000: body, 0x2010: body},
    )
    assert result.pairs == {0x1000: 0x2010}


def test_exact_body_key_masks_like_the_verdict():
    # The same body at another address with the branch immediate and an
    # absolute [disp32] operand relaid out must key identically; an operand
    # value that the mask does not cover must not.
    left = bytes.fromhex("8b4df081c178010000e9ba31feff")
    right = bytes.fromhex("8b4df081c178010000e9ba31fcff")
    assert pairing.normalized_body_key(left, 0x1000) == \
        pairing.normalized_body_key(right, 0x2000)
    # `add ecx,0x1A8` is a field offset, not an address: it stays in the key.
    assert pairing.normalized_body_key(left, 0x1000) != \
        pairing.normalized_body_key(FUNCLET_1A8, 0x2000)
    # A relocation slot is address-bearing even where no branch or memory
    # operand proves it, exactly as in the verdict's normalization.
    push_ref = bytes.fromhex("68bca303108b4df0c3")
    push_our = bytes.fromhex("68bca313108b4df0c3")
    assert pairing.normalized_body_key(push_ref, 0x1000) != \
        pairing.normalized_body_key(push_our, 0x2000)
    assert pairing.normalized_body_key(
        push_ref, 0x1000, (0x1001,)
    ) == pairing.normalized_body_key(push_our, 0x2000, (0x2001,))
