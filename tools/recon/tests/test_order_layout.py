"""Tests for layout ordering: padding trim, fingerprints and alignment."""

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import order  # noqa: E402
from order import OurFunc, Pair, RefFunc  # noqa: E402


def test_trim_padding_removes_trailing_cc_bytes():
    data = b"\x55\x8b\xec\xc3" + b"\xcc" * 12
    assert order.trim_padding(data, 0, len(data)) == 4


def test_trim_padding_keeps_function_without_padding():
    data = b"\x55\x8b\xec\xc3"
    assert order.trim_padding(data, 0, len(data)) == 4


def test_trim_padding_keeps_at_least_one_byte():
    data = b"\xcc\xcc"
    assert order.trim_padding(data, 0, len(data)) == 1


def test_asm_fingerprint_is_stable_across_addresses():
    a = (
        "0x10001000: push ebp\n"
        "0x10001001: mov ebp, esp\n"
        "0x10001003: call sub_10002000\n"
        "0x10001008: pop ebp\n"
        "0x10001009: ret\n"
    )
    b = (
        "0x20001000: push ebp\n"
        "0x20001001: mov ebp, esp\n"
        "0x20001003: call sub_20003000\n"
        "0x20001008: pop ebp\n"
        "0x20001009: ret\n"
    )
    assert order.asm_fingerprint(a) == order.asm_fingerprint(b)
    assert order.asm_fingerprint(a) != ""


def test_asm_fingerprint_ignores_comments_and_data():
    asm = '0x1000: push ebp ; "hello"\n0x1001: ret\n0x1002: db 1\n'
    assert order.asm_fingerprint(asm) == order.asm_fingerprint("0x2000: push ebp\n0x2001: ret\n")

def test_align_functions_uses_fingerprint_when_names_differ():
    ref = [RefFunc(0x1000, 0x10, "ref_alpha", frozenset(), "abc123")]
    ours = [OurFunc(0x2000, 0x10, ("our_alpha",), "a.obj", "abc123")]
    pairs = order.align_functions(ref, ours)
    assert [(p.ref.addr, p.our.addr, p.by) for p in pairs] == [(0x1000, 0x2000, "fingerprint")]


def test_align_functions_prefers_name_over_fingerprint():
    ref = [RefFunc(0x1000, 0x10, "same", frozenset(), "fp1")]
    ours = [OurFunc(0x2000, 0x10, ("same",), "a.obj", "fp2")]
    pairs = order.align_functions(ref, ours)
    assert pairs and pairs[0].by == "name"


def test_order_symbols_follows_ref_order_for_non_monotonic_pairs():
    ref_a = RefFunc(0x1000, 0x10, "A")
    ref_b = RefFunc(0x1010, 0x10, "B")
    our_b = OurFunc(0x1000, 0x10, ("B",), "u.obj")
    our_a = OurFunc(0x1010, 0x10, ("A",), "u.obj")
    pairs = [Pair(ref_a, our_a), Pair(ref_b, our_b)]
    ordered = order.order_symbols([ref_a, ref_b], [our_b, our_a], pairs)
    assert [func.names[0] for func in ordered] == ["A", "B"]


def test_order_symbols_places_unmatched_by_fingerprint():
    ref_a = RefFunc(0x1000, 0x10, "A", fingerprint="fp-a")
    ref_b = RefFunc(0x1010, 0x10, "B", fingerprint="fp-b")
    our_b = OurFunc(0x1000, 0x10, ("B",), "u.obj", fingerprint="fp-b")
    our_x = OurFunc(0x1008, 0x10, ("X",), "u.obj", fingerprint="fp-a")
    pairs = [Pair(ref_b, our_b)]
    ordered = order.order_symbols([ref_a, ref_b], [our_b, our_x], pairs)
    assert [func.names[0] for func in ordered] == ["X", "B"]


def test_order_symbols_uses_unique_sub_size_fallback():
    ref_a = RefFunc(0x1000, 0x10, "sub_1000")
    ref_b = RefFunc(0x1010, 0x10, "?Known@@YAXXZ")
    our_b = OurFunc(0x1000, 0x10, ("?Known@@YAXXZ",), "u.obj")
    our_x = OurFunc(0x1018, 0x10, ("?X@@YAXXZ",), "u.obj")
    pairs = [Pair(ref_b, our_b)]
    ordered = order.order_symbols([ref_a, ref_b], [our_b, our_x], pairs)
    assert [func.names[0] for func in ordered] == ["?X@@YAXXZ", "?Known@@YAXXZ"]
