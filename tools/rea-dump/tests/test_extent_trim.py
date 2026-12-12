"""The compiler-extent trim: alignment padding only, bounded by the alignment."""

from dumpkit.extent import MAX_TRIM, PADDING_BYTES, extent_trim_allowed

START = 0x1004C650
CODE_END = START + 471
END = CODE_END + 9


def allow(new_end, item_head, tail, *, end=END):
    return extent_trim_allowed(START, end, new_end, item_head, tail)


def test_accepts_a_padding_tail():
    allowed, reason = allow(CODE_END, CODE_END, b"\xcc" * 9)
    assert allowed, reason


def test_accepts_a_single_padding_byte():
    allowed, _ = allow(END - 1, END - 1, b"\xcc")
    assert allowed


def test_accepts_padding_that_ida_decoded_as_code():
    """MSVC pads with 0xCC, which IDA may decode as int3 instructions."""
    allowed, reason = allow(CODE_END, CODE_END, b"\xcc" * 9)
    assert allowed, reason


def test_accepts_the_longest_alignment_gap():
    tail = b"\xcc" * MAX_TRIM
    allowed, _ = allow(CODE_END, CODE_END, tail, end=CODE_END + MAX_TRIM)
    assert allowed


def test_refuses_to_grow_a_function():
    allowed, reason = allow(END, END, b"\xcc" * 9, end=CODE_END)
    assert not allowed
    assert "shrink" in reason


def test_refuses_a_tail_longer_than_an_alignment_gap():
    """A name-join record that grabbed a whole neighbour must not truncate."""
    tail = b"\xcc" * (MAX_TRIM + 1)
    allowed, reason = allow(CODE_END, CODE_END, tail, end=CODE_END + MAX_TRIM + 1)
    assert not allowed
    assert "alignment gap" in reason


def test_refuses_when_the_tail_is_not_padding():
    allowed, reason = allow(CODE_END, CODE_END, b"\xcc\x00\xcc")
    assert not allowed
    assert "alignment" in reason


def test_refuses_when_the_new_end_splits_an_item():
    allowed, reason = allow(CODE_END, CODE_END + 1, b"\xcc" * 9)
    assert not allowed
    assert "boundary" in reason


def test_refuses_an_empty_tail():
    allowed, _ = allow(END, END, b"")
    assert not allowed


def test_refuses_an_end_before_the_start():
    allowed, _ = allow(START - 1, START - 1, b"\xcc")
    assert not allowed


def test_padding_bytes_cover_both_compilers():
    assert 0xCC in PADDING_BYTES  # MSVC between functions
    assert 0x90 in PADDING_BYTES  # GCC/NOP padding
