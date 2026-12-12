# tools/recon/tests/test_funcover_closure.py
import sys
from pathlib import Path
from types import SimpleNamespace

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import compare
from funcover import closure, pairing


def F(addr, size):
    return SimpleNamespace(addr=addr, size=size)


def pack(bodies, image_base, va=0x1000):
    """Place each body at its own address inside one .text image."""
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


def call_to(src, target):
    rel = target - (src + 5)
    return b"\xe8" + rel.to_bytes(4, "little", signed=True) + b"\xc3"


def setup():
    ref = [F(0x10001000, 6), F(0x10001020, 1), F(0x10001030, 1)]
    our = [F(0x20001000, 6), F(0x20001020, 1), F(0x20001030, 1)]
    rb = {0x10001000: call_to(0x10001000, 0x10001020),
          0x10001020: b"\xc3", 0x10001030: b"\xc3"}
    ob = {0x20001000: call_to(0x20001000, 0x20001020),
          0x20001020: b"\xc3", 0x20001030: b"\xc3"}
    pairs = [pairing.Pair(0x10001000, 0x20001000, 6, "exact", "a", 6),
             pairing.Pair(0x10001020, 0x20001020, 1, "exact", "b", 1)]
    ref_class = {0x10001000: "a", 0x10001020: "b", 0x10001030: "b"}
    our_class = {0x20001000: "a", 0x20001020: "b", 0x20001030: "b"}
    return ref, our, rb, ob, pairs, ref_class, our_class


def close(pairs, ref, our, rb, ob, ref_class, our_class):
    return close_with(pairs, ref, our, rb, ob, ref_class, our_class)


def close_with(pairs, ref, our, rb, ob, ref_class, our_class,
               ref_image=None, our_image=None, ref_relocs=None,
               our_relocs=None, ref_imports=None, our_imports=None,
               ref_globals=None, our_globals=None):
    """``close_pairs`` with the images and evidence a test wants to vary."""
    return closure.close_pairs(
        pairs, ref, our,
        ref_image or pack(rb, 0x10000000),
        our_image or pack(ob, 0x20000000),
        rb, ob,
        ref_relocs or {}, our_relocs or {},
        ref_imports or {}, our_imports or {},
        ref_globals or {}, our_globals or {},
        ref_class, our_class)


def iat_body(slot):
    return b"\xa1" + slot.to_bytes(4, "little") + b"\xc3"


def test_matching_callee_is_verified():
    ref, our, rb, ob, pairs, rc, oc = setup()
    result = close(pairs, ref, our, rb, ob, rc, oc)
    assert result.kept == (0x10001000, 0x10001020)
    assert result.histogram["branch:verified"] >= 1


def test_callee_in_the_same_class_is_verified():
    ref, our, rb, ob, pairs, rc, oc = setup()
    ob[0x20001000] = call_to(0x20001000, 0x20001030)      # class "b", same as the ref target
    result = close(pairs, ref, our, rb, ob, rc, oc)
    assert 0x10001000 in result.kept


def test_wrong_callee_class_is_a_violation():
    ref, our, rb, ob, pairs, rc, oc = setup()
    ob[0x20001000] = call_to(0x20001000, 0x20001030)
    oc[0x20001030] = "z"                                   # counterpart target class differs
    result = close(pairs, ref, our, rb, ob, rc, oc)
    assert result.dropped[0x10001000] == "branch:violation"


def test_known_but_unpaired_target_is_unverifiable_and_kept():
    ref, our, rb, ob, pairs, rc, oc = setup()
    pairs = [pairs[0]]                                    # callee has no pair
    result = close(pairs, ref, our, rb, ob, rc, oc)
    assert 0x10001000 in result.kept
    assert result.histogram["branch:target-unpaired"] == 1


def test_unknown_target_is_unverifiable_and_kept():
    ref, our, rb, ob, pairs, rc, oc = setup()
    rb[0x10001000] = b"\xe8\x00\x00\x00\x10\xc3"          # -> 0x20001005: no function there
    result = close(pairs, ref, our, rb, ob, rc, oc)
    assert 0x10001000 in result.kept
    assert result.histogram["branch:target-unknown"] == 1


def test_data_operand_without_readable_data_is_unverifiable():
    ref, our, rb, ob, pairs, rc, oc = setup()
    rb[0x10001000] = b"\xa1" + (0x30000000).to_bytes(4, "little") + b"\xc3"
    result = close(pairs, ref, our, rb, ob, rc, oc)
    assert 0x10001000 in result.kept
    assert result.histogram["data:unverifiable"] == 1


def test_cascade_counts_verdicts_that_change_after_round_one():
    ref, our, rb, ob, pairs, rc, oc = setup()
    # the callee's own call violates, so the caller's verdict flips in round two
    rb[0x10001020] = call_to(0x10001020, 0x10001030)       # ref class "b"
    ob[0x20001020] = call_to(0x20001020, 0x20001000)       # our class "a"
    pairs = pairs + [pairing.Pair(0x10001030, 0x20001030, 1, "exact", "c", 1)]
    result = close(pairs, ref, our, rb, ob, rc, oc)
    assert result.dropped[0x10001020] == "branch:violation"
    assert result.cascade == 1


def test_level_two_pairs_are_rejected():
    ref, our, rb, ob, _pairs, rc, oc = setup()
    bad = [pairing.Pair(0x10001000, 0x20001000, 6, "shape", "a", 6)]
    with pytest.raises(ValueError):
        close(bad, ref, our, rb, ob, rc, oc)


def pack_data(text, data, image_base, text_va=0x1000, data_va=0x2000):
    """Place text bodies and data objects in one image with two sections."""
    text_span = (
        max(addr + len(body) for addr, body in text.items())
        - (image_base + text_va)
    )
    data_start = image_base + data_va
    data_span = max(addr + len(body) for addr, body in data.items()) - data_start
    payload = bytearray(0x300 + data_span)
    for addr, body in text.items():
        offset = 0x200 + (addr - (image_base + text_va))
        payload[offset:offset + len(body)] = body
    for addr, body in data.items():
        offset = 0x300 + (addr - data_start)
        payload[offset:offset + len(body)] = body
    return compare.Image(
        path=Path("x.dll"), data=bytes(payload),
        sections=[compare.Section(".text", text_va, text_span, 0x200, text_span),
                  compare.Section(".data", data_va, data_span, 0x300, data_span)],
        image_base=image_base, ts_offset=0, checksum_offset=0,
        debug_dir=(0, 0), export_dir=(0, 0),
    )


def test_a_table_of_function_pointers_compares_by_its_targets():
    ref = [F(0x10001000, 6), F(0x10001030, 1)]
    our = [F(0x20001000, 6), F(0x20001030, 1)]
    rb = {0x10001000: b"\xa1\x00\x20\x00\x10\xc3", 0x10001030: b"\xc3"}
    ob = {0x20001000: b"\xa1\x00\x20\x00\x20\xc3", 0x20001030: b"\xc3"}
    pairs = [pairing.Pair(0x10001000, 0x20001000, 6, "exact", "a", 6),
             pairing.Pair(0x10001030, 0x20001030, 1, "exact", "b", 1)]
    ref_class = {0x10001000: "a", 0x10001030: "b"}
    our_class = {0x20001000: "a", 0x20001030: "b"}
    ref_globals = {0x10002000: SimpleNamespace(addr=0x10002000, size=4, kind="")}
    our_globals = {0x20002000: SimpleNamespace(addr=0x20002000, size=4, kind="")}
    ref_image = pack_data(
        rb, {0x10002000: (0x10001030).to_bytes(4, "little")}, 0x10000000)
    our_image = pack_data(
        ob, {0x20002000: (0x20001030).to_bytes(4, "little")}, 0x20000000)
    result = closure.close_pairs(
        pairs, ref, our, ref_image, our_image, rb, ob,
        {0x10002000: 0x10001030}, {0x20002000: 0x20001030},
        {}, {}, ref_globals, our_globals, ref_class, our_class)
    assert 0x10001000 in result.kept
    assert result.histogram["data:verified"] == 1


def test_counterpart_target_outside_every_our_function_is_unverifiable():
    ref, our, rb, ob, pairs, rc, oc = setup()
    ob[0x20001000] = call_to(0x20001000, 0x20009000)   # no our function there
    result = close(pairs, ref, our, rb, ob, rc, oc)
    assert 0x10001000 in result.kept
    assert result.histogram["branch:target-unknown"] == 1


def test_iat_slot_with_the_same_import_is_verified():
    ref, our, rb, ob, pairs, rc, oc = setup()
    rb[0x10001000] = iat_body(0x10004000)
    ob[0x20001000] = iat_body(0x20004000)
    result = close_with(
        pairs, ref, our, rb, ob, rc, oc,
        ref_imports={0x10004000: "KERNEL32.dll!Sleep"},
        our_imports={0x20004000: "kernel32.dll!Sleep"})
    assert 0x10001000 in result.kept
    assert result.histogram["iat:verified"] == 1


def test_iat_slot_with_a_different_import_is_a_violation():
    ref, our, rb, ob, pairs, rc, oc = setup()
    rb[0x10001000] = iat_body(0x10004000)
    ob[0x20001000] = iat_body(0x20004000)
    result = close_with(
        pairs, ref, our, rb, ob, rc, oc,
        ref_imports={0x10004000: "KERNEL32.dll!Sleep"},
        our_imports={0x20004000: "KERNEL32.dll!ExitProcess"})
    assert result.dropped[0x10001000] == "iat:violation"


def test_iat_slot_with_an_unresolved_side_is_unverifiable():
    ref, our, rb, ob, pairs, rc, oc = setup()
    rb[0x10001000] = iat_body(0x10004000)
    ob[0x20001000] = iat_body(0x20004000)
    result = close_with(
        pairs, ref, our, rb, ob, rc, oc,
        ref_imports={0x10004000: "KERNEL32.dll!Sleep"})
    assert 0x10001000 in result.kept
    assert result.histogram["iat:unverifiable"] == 1


def test_declared_data_with_proven_different_content_is_a_violation():
    ref = [F(0x10001000, 6)]
    our = [F(0x20001000, 6)]
    rb = {0x10001000: b"\xa1\x00\x20\x00\x10\xc3"}
    ob = {0x20001000: b"\xa1\x00\x20\x00\x20\xc3"}
    pairs = [pairing.Pair(0x10001000, 0x20001000, 6, "exact", "a", 6)]
    ref_class = {0x10001000: "a"}
    our_class = {0x20001000: "a"}
    ref_globals = {0x10002000: SimpleNamespace(addr=0x10002000, size=4, kind="")}
    our_globals = {0x20002000: SimpleNamespace(addr=0x20002000, size=4, kind="")}
    ref_image = pack_data(rb, {0x10002000: (1).to_bytes(4, "little")},
                          0x10000000)
    our_image = pack_data(ob, {0x20002000: (2).to_bytes(4, "little")},
                          0x20000000)
    result = close_with(
        pairs, ref, our, rb, ob, ref_class, our_class,
        ref_image=ref_image, our_image=our_image,
        ref_globals=ref_globals, our_globals=our_globals)
    assert result.dropped[0x10001000] == "data:violation"


def test_declared_data_with_unproven_extents_is_unverifiable():
    ref = [F(0x10001000, 6)]
    our = [F(0x20001000, 6)]
    rb = {0x10001000: b"\xa1\x00\x20\x00\x10\xc3"}
    ob = {0x20001000: b"\xa1\x00\x20\x00\x20\xc3"}
    pairs = [pairing.Pair(0x10001000, 0x20001000, 6, "exact", "a", 6)]
    ref_class = {0x10001000: "a"}
    our_class = {0x20001000: "a"}
    ref_globals = {0x10002000: SimpleNamespace(addr=0x10002000, size=4, kind="")}
    our_globals = {0x20002000: SimpleNamespace(addr=0x20002000, size=8, kind="")}
    ref_image = pack_data(rb, {0x10002000: (1).to_bytes(4, "little")},
                          0x10000000)
    our_image = pack_data(ob, {0x20002000: (2).to_bytes(8, "little")},
                          0x20000000)
    result = close_with(
        pairs, ref, our, rb, ob, ref_class, our_class,
        ref_image=ref_image, our_image=our_image,
        ref_globals=ref_globals, our_globals=our_globals)
    assert 0x10001000 in result.kept
    assert result.histogram["data:unverifiable"] == 1


def test_an_undecodable_body_makes_its_pair_unverifiable():
    ref = [F(0x10001000, 1)]
    our = [F(0x20001000, 1)]
    rb = {0x10001000: b"\x0f"}
    ob = {0x20001000: b"\x0f"}
    pairs = [pairing.Pair(0x10001000, 0x20001000, 1, "exact", "a", 1)]
    result = close(pairs, ref, our, rb, ob,
                   {0x10001000: "a"}, {0x20001000: "a"})
    assert result.kept == (0x10001000,)
    assert result.histogram == {"body:undecodable": 1}


def test_unverifiable_reasons_are_recorded_per_pair_and_kind():
    # One fully verified pair and one whose only unverifiable reference is a
    # data operand: the strict lower bound keeps only the first, and the
    # reasons are addressable per pair.
    ref, our, rb, ob, pairs, rc, oc = setup()
    rb[0x10001000] = b"\xa1" + (0x30000000).to_bytes(4, "little") + b"\xc3"
    result = close(pairs, ref, our, rb, ob, rc, oc)
    assert result.kept == (0x10001000, 0x10001020)
    assert result.unverifiable == {0x10001000: ("data:unverifiable",)}
    # A pair with no reference at all is fully verified, not unknown.
    assert 0x10001020 not in result.unverifiable
