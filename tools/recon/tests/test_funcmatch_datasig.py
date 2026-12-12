import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from funcmatch import datasig


def _image(text: bytes, base=0x10000000, va=0x1000, raw=0x200):
    import compare
    data = bytearray(raw + len(text))
    data[raw:] = text
    return compare.Image(
        path=Path("x.dll"), data=bytes(data),
        sections=[compare.Section(".text", va, len(text), raw, len(text))],
        image_base=base, ts_offset=0, checksum_offset=0,
        debug_dir=(0, 0), export_dir=(0, 0),
    )


def test_string_signature_is_address_free():
    left = _image(b"hello\x00")
    right = _image(b"hello\x00")
    a = datasig.signature(left, 0x10001000, globals_by_addr={}, pair_key=lambda x: None)
    b = datasig.signature(right, 0x10001000, globals_by_addr={}, pair_key=lambda x: None)
    assert datasig.same_content(a, b)


def test_interior_offset_changes_the_signature():
    left = _image(b"hello\x00")
    right = _image(b"hello\x00")
    a = datasig.signature(left, 0x10001000, globals_by_addr={}, pair_key=lambda x: None)
    b = datasig.signature(right, 0x10001005, globals_by_addr={}, pair_key=lambda x: None)
    assert not datasig.same_content(a, b)


def test_virtual_tail_is_zero_filled():
    import compare
    data = bytearray(0x202)
    data[0x200:] = b"\x01\x02"
    image = compare.Image(
        path=Path("x.dll"), data=bytes(data),
        sections=[compare.Section(".data", 0x1000, 8, 0x200, 2)],
        image_base=0x10000000, ts_offset=0, checksum_offset=0,
        debug_dir=(0, 0), export_dir=(0, 0),
    )
    tail = datasig.signature(
        image, 0x10001000, globals_by_addr={}, pair_key=lambda x: None
    )
    raw = datasig.signature(
        _image(b"\x01\x02" + b"\x00" * 6), 0x10001000,
        globals_by_addr={}, pair_key=lambda x: None,
    )
    assert tail.size == 8
    assert tail.kind == "bytes:open"
    assert datasig.same_content(tail, raw)


def test_unmapped_pointer_stays_raw_and_unresolved():
    def make(value):
        data = bytearray(8)
        data[0:4] = value.to_bytes(4, "little")
        data[4:8] = b"\x22\x22\x22\x22"
        image = _image(bytes(data))
        return datasig.signature(
            image, 0x10001000,
            globals_by_addr={
                0x10001000: datasig.Global(0x10001000, 8, "top", "data")
            },
            pair_key=lambda x: None, pointer_proof={0x10001000},
        )

    left = make(0xDEADBEEF)
    right = make(0xFEEDFACE)
    assert left.nested_unresolved is True
    assert left.tree_proven is False
    assert left.refs == ()
    assert not datasig.same_content(left, right)


def test_interior_root_preserves_the_tree_proof_state():
    data = bytearray(0x28)
    data[4:8] = (0x10001020).to_bytes(4, "little")
    data[0x20:0x24] = b"\x11\x11\x11\x11"
    image = _image(bytes(data))
    globals_by_addr = {
        0x10001000: datasig.Global(0x10001000, 8, "top", "data"),
    }
    start = datasig.signature(
        image, 0x10001000, globals_by_addr=globals_by_addr,
        pair_key=lambda x: None, pointer_proof={0x10001004},
    )
    inner = datasig.signature(
        image, 0x10001004, globals_by_addr=globals_by_addr,
        pair_key=lambda x: None, pointer_proof={0x10001004},
    )
    assert start.nested_unproven is True
    assert start.tree_proven is False
    assert inner.nested_unproven is True
    assert inner.tree_proven is False
    assert any(ref.key.startswith("self") for ref in inner.refs)


def test_signature_memo_returns_the_same_address_free_result():
    # Memoization is a performance fix only: the cached nested signature must
    # equal a freshly computed one.
    text = (0x10001010).to_bytes(4, "little") + b"\x11" * 12
    image = _image(text)
    memo = {}
    cached = datasig.signature(
        image, 0x10001000, globals_by_addr={}, pair_key=lambda x: None,
        pointer_proof={0x10001000}, memo=memo,
    )
    fresh = datasig.signature(
        image, 0x10001000, globals_by_addr={}, pair_key=lambda x: None,
        pointer_proof={0x10001000},
    )
    assert memo
    assert datasig.same_content(cached, fresh)


def _cycle_graph():
    """R -> X, Y; X -> M -> C; Y -> C; C -> X.

    The cycle is reached through X with a different ancestor chain than
    through Y, so C's signature depends on which path signed it first.
    """
    data = bytearray(0x60)
    def put(addr, values):
        offset = addr - 0x10001000
        for i, value in enumerate(values):
            data[offset + 4 * i:offset + 4 * i + 4] = value.to_bytes(4, "little")
    put(0x10001000, (0x10001010, 0x10001020))   # R -> X, Y
    put(0x10001010, (0x10001040,))              # X -> M
    put(0x10001020, (0x10001030,))              # Y -> C
    put(0x10001030, (0x10001010,))              # C -> X
    put(0x10001040, (0x10001030,))              # M -> C
    globals_by_addr = {
        0x10001000: datasig.Global(0x10001000, 8, "R", "data"),
        0x10001010: datasig.Global(0x10001010, 4, "X", "data"),
        0x10001020: datasig.Global(0x10001020, 4, "Y", "data"),
        0x10001030: datasig.Global(0x10001030, 4, "C", "data"),
        0x10001040: datasig.Global(0x10001040, 4, "M", "data"),
    }
    proof = {
        0x10001000, 0x10001004, 0x10001010, 0x10001020,
        0x10001030, 0x10001040,
    }
    return _image(bytes(data)), globals_by_addr, proof


def test_memo_does_not_reuse_a_path_dependent_cycle_signature():
    image, globals_by_addr, proof = _cycle_graph()
    memo = {}
    root = datasig.signature(
        image, 0x10001000, globals_by_addr=globals_by_addr,
        pair_key=lambda x: None, pointer_proof=proof, memo=memo,
    )
    root_fresh = datasig.signature(
        image, 0x10001000, globals_by_addr=globals_by_addr,
        pair_key=lambda x: None, pointer_proof=proof,
    )
    cached_c = datasig.signature(
        image, 0x10001030, globals_by_addr=globals_by_addr,
        pair_key=lambda x: None, pointer_proof=proof, memo=memo,
    )
    fresh_c = datasig.signature(
        image, 0x10001030, globals_by_addr=globals_by_addr,
        pair_key=lambda x: None, pointer_proof=proof,
    )
    assert datasig.same_content(root, root_fresh)
    assert datasig.same_content(cached_c, fresh_c)


def test_max_window_caps_an_unproven_object():
    # The caller's calibrated cap, not the module default, decides the window.
    image = _image(bytes(range(64)))
    full = datasig.signature(
        image, 0x10001000, globals_by_addr={}, pair_key=lambda x: None
    )
    small = datasig.signature(
        image, 0x10001000, globals_by_addr={}, pair_key=lambda x: None,
        max_window=8,
    )
    assert full.size == 64
    assert small.size == 8
    assert small.kind == "bytes:cap"


def test_pointer_array_is_compared_through_pairs():
    left = _image((0x10001010).to_bytes(4, "little"))
    right = _image((0x20002010).to_bytes(4, "little"), base=0x20000000)
    ref_key = lambda addr: "ref:0x10001010" if addr == 0x10001010 else None
    our_key = lambda addr: "pair:0x10001010" if addr == 0x20002010 else None
    a = datasig.signature(
        left, 0x10001000, globals_by_addr={}, pair_key=ref_key,
        pointer_proof={0x10001000},
    )
    b = datasig.signature(
        right, 0x20001000, globals_by_addr={}, pair_key=our_key,
        pointer_proof={0x20001000},
    )
    assert datasig.same_content(a, b)


def test_unproven_word_is_not_a_pointer():
    left = _image((0x10001010).to_bytes(4, "little"))
    right = _image((0x20002010).to_bytes(4, "little"), base=0x20000000)
    a = datasig.signature(left, 0x10001000, globals_by_addr={}, pair_key=lambda x: "ref:0x10001010")
    b = datasig.signature(right, 0x20001000, globals_by_addr={}, pair_key=lambda x: "ref:0x10001010")
    assert not datasig.same_content(a, b)


def test_cycle_terminates():
    text = (0x10001000).to_bytes(4, "little")
    image = _image(text)
    sig = datasig.signature(
        image, 0x10001000, globals_by_addr={}, pair_key=lambda x: "ref:0x10001000",
        pointer_proof={0x10001000},
    )
    assert sig.size > 0


def test_jump_table_maps_entries_through_pairs():
    image = _image(b"".join(x.to_bytes(4, "little") for x in (0x10001000, 0x10001010)))
    entries, complete = datasig.jump_table(
        image, 0x10001000, max_entries=8,
        function_starts={0x10001000, 0x10001010},
        pair_key=lambda x: "ref:" + hex(x),
    )
    assert entries == ["ref:0x10001000", "ref:0x10001010"]
    assert complete is False


def test_jump_table_complete_only_with_a_proven_range():
    image = _image(
        b"".join(x.to_bytes(4, "little") for x in (0x10001000, 0x10001010, 0))
    )

    entries, complete = datasig.jump_table(
        image, 0x10001000, max_entries=8,
        function_starts={0x10001000, 0x10001010},
        pair_key=lambda x: "ref:" + hex(x),
    )
    assert entries == ["ref:0x10001000", "ref:0x10001010"]
    assert complete is False

    entries, complete = datasig.jump_table(
        image, 0x10001000, max_entries=8,
        function_starts={0x10001000, 0x10001010},
        pair_key=lambda x: "ref:" + hex(x),
        data_ranges=[(0x10001000, 0x10001008)],
    )
    assert entries == ["ref:0x10001000", "ref:0x10001010"]
    assert complete is True


def test_jump_table_target_key_resolves_interior_switch_arms():
    # Switch table entries are often arms inside the function, not starts.
    image = _image(
        b"".join(
            x.to_bytes(4, "little")
            for x in (0x10001010, 0x10001020, 0)
        )
    )
    arms = {0x10001010: "local:10001000:10", 0x10001020: "local:10001000:20"}

    entries, complete = datasig.jump_table(
        image, 0x10001000, max_entries=8,
        function_starts=set(),
        pair_key=lambda x: None,
        data_ranges=[(0x10001000, 0x10001008)],
        target_key=arms.get,
    )
    assert entries == ["local:10001000:10", "local:10001000:20"]
    assert complete is True


def test_jump_table_target_key_stops_on_an_unresolvable_word():
    image = _image(
        b"".join(x.to_bytes(4, "little") for x in (0x10001010, 0xDEADBEEF))
    )
    entries, complete = datasig.jump_table(
        image, 0x10001000, max_entries=8,
        function_starts=set(),
        pair_key=lambda x: None,
        data_ranges=[(0x10001000, 0x10001008)],
        target_key=lambda value: "arm" if value == 0x10001010 else None,
    )
    assert entries == ["arm"]
    assert complete is False


def test_pointer_array_permutation_is_not_equal():
    left = _image(
        (0x10001010).to_bytes(4, "little")
        + (0x10001020).to_bytes(4, "little")
    )
    right = _image(
        (0x10001020).to_bytes(4, "little")
        + (0x10001010).to_bytes(4, "little")
    )
    key = lambda addr: {
        0x10001010: "ref:A",
        0x10001020: "ref:B",
    }.get(addr)
    slots = {0x10001000, 0x10001004}
    a = datasig.signature(
        left, 0x10001000, globals_by_addr={}, pair_key=key,
        pointer_proof=slots,
    )
    b = datasig.signature(
        right, 0x10001000, globals_by_addr={}, pair_key=key,
        pointer_proof=slots,
    )
    assert not datasig.same_content(a, b)

    equal = _image(
        (0x20001010).to_bytes(4, "little")
        + (0x20001020).to_bytes(4, "little"),
        base=0x20000000,
    )
    paired = lambda addr: {
        0x20001010: "pair:A",
        0x20001020: "pair:B",
    }.get(addr)
    c = datasig.signature(
        equal, 0x20001000, globals_by_addr={}, pair_key=paired,
        pointer_proof={0x20001000, 0x20001004},
    )
    assert datasig.same_content(a, c)


def test_cycle_is_address_free_across_bases():
    left = _image((0x10001000).to_bytes(4, "little"))
    right = _image((0x20001000).to_bytes(4, "little"), base=0x20000000)
    a = datasig.signature(
        left, 0x10001000, globals_by_addr={}, pair_key=lambda x: None,
        pointer_proof={0x10001000}, depth=0,
    )
    b = datasig.signature(
        right, 0x20001000, globals_by_addr={}, pair_key=lambda x: None,
        pointer_proof={0x20001000}, depth=0,
    )
    assert datasig.same_content(a, b)
    assert a.refs[0].key.startswith("cycle:")
    assert "0x" not in a.refs[0].key


def test_depth_truncation_is_address_free():
    left = _image(
        b"".join(
            x.to_bytes(4, "little")
            for x in (0x10001004, 0x10001008, 0)
        )
    )
    right = _image(
        b"".join(
            x.to_bytes(4, "little")
            for x in (0x20001004, 0x20001008, 0)
        ),
        base=0x20000000,
    )
    a = datasig.signature(
        left, 0x10001000, globals_by_addr={}, pair_key=lambda x: None,
        pointer_proof={0x10001000, 0x10001004, 0x10001008},
        depth=1,
    )
    b = datasig.signature(
        right, 0x20001000, globals_by_addr={}, pair_key=lambda x: None,
        pointer_proof={0x20001000, 0x20001004, 0x20001008},
        depth=1,
    )
    assert datasig.same_content(a, b)

    direct = datasig.signature(
        left, 0x10001004, globals_by_addr={}, pair_key=lambda x: None,
        pointer_proof={0x10001004, 0x10001008}, depth=0,
    )
    assert direct.refs[0].key == "depth:truncated"


def test_self_reference_with_a_global_is_address_free():
    left = _image(b"ABCDEFGH")
    right = _image(b"ABCDEFGH", base=0x20000000)
    left_globals = {
        0x10001000: datasig.Global(0x10001000, 8, "g", "data"),
    }
    right_globals = {
        0x20001000: datasig.Global(0x20001000, 8, "g", "data"),
    }
    a = datasig.signature(
        left, 0x10001004, globals_by_addr=left_globals,
        pair_key=lambda x: None,
    )
    b = datasig.signature(
        right, 0x20001004, globals_by_addr=right_globals,
        pair_key=lambda x: None,
    )
    assert a.refs == (datasig.DataRef("self", 4),)
    assert datasig.same_content(a, b)

    start = datasig.signature(
        left, 0x10001000, globals_by_addr=left_globals,
        pair_key=lambda x: None,
    )
    assert not datasig.same_content(a, start)


def test_jump_table_unpaired_entry_is_address_free():
    left = _image(
        b"".join(x.to_bytes(4, "little") for x in (0x10001000, 0x10001010, 0))
    )
    right = _image(
        b"".join(x.to_bytes(4, "little") for x in (0x20001000, 0x20001010, 0)),
        base=0x20000000,
    )

    left_entries, _ = datasig.jump_table(
        left, 0x10001000, max_entries=8,
        function_starts={0x10001000, 0x10001010},
        pair_key=lambda x: "ref:0x10001000" if x == 0x10001000 else None,
    )
    right_entries, _ = datasig.jump_table(
        right, 0x20001000, max_entries=8,
        function_starts={0x20001000, 0x20001010},
        pair_key=lambda x: "ref:0x10001000" if x == 0x20001000 else None,
    )
    assert left_entries == ["ref:0x10001000", "unpaired:1"]
    assert right_entries == left_entries
    assert "0x10001010" not in "".join(left_entries)


def test_read_zero_fills_virtual_tail_without_reading_the_next_section():
    import compare

    data = bytearray(0x208)
    data[0x200:0x204] = b"\x01\x02\x03\x04"
    data[0x204:0x208] = b"WXYZ"
    image = compare.Image(
        path=Path("x.dll"), data=bytes(data),
        sections=[
            compare.Section(".data", 0x1000, 8, 0x200, 4),
            compare.Section(".rdata", 0x1008, 4, 0x204, 4),
        ],
        image_base=0x10000000, ts_offset=0, checksum_offset=0,
        debug_dir=(0, 0), export_dir=(0, 0),
    )
    globals_by_addr = {
        0x10001000: datasig.Global(0x10001000, 8, "g", "data"),
    }
    sig = datasig.signature(
        image, 0x10001000, globals_by_addr=globals_by_addr,
        pair_key=lambda x: None,
    )
    assert sig.size == 8
    assert sig.kind == "bytes"

    # The virtual tail is zero, not the following section's raw bytes.
    expected = datasig.signature(
        _image(b"\x01\x02\x03\x04" + b"\x00" * 4), 0x10001000,
        globals_by_addr=globals_by_addr, pair_key=lambda x: None,
    )
    assert datasig.same_content(sig, expected)

    wrong = datasig.signature(
        _image(b"\x01\x02\x03\x04WXYZ"), 0x10001000,
        globals_by_addr=globals_by_addr, pair_key=lambda x: None,
    )
    assert not datasig.same_content(sig, wrong)
