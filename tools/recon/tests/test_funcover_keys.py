# tools/recon/tests/test_funcover_keys.py
import sys
from pathlib import Path
from types import SimpleNamespace

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import compare
from funcover import keys


def F(addr, size):
    return SimpleNamespace(addr=addr, size=size)


def image(text, base=0x10000000):
    data = bytearray(0x200 + len(text))
    data[0x200:] = text
    return compare.Image(
        path=Path("x.dll"), data=bytes(data),
        sections=[compare.Section(".text", 0x1000, len(text), 0x200, len(text))],
        image_base=base, ts_offset=0, checksum_offset=0,
        debug_dir=(0, 0), export_dir=(0, 0),
    )


def test_internal_branch_uses_its_relative_offset():
    body = bytes.fromhex("eb0190c3")          # jmp short +1; nop; ret
    assert keys.exact_key(body, 0x10001000, ()) == keys.exact_key(body, 0x20001000, ())
    other = bytes.fromhex("eb0290c3")         # same shape, different target
    assert keys.exact_key(other, 0x10001000, ()) != keys.exact_key(body, 0x10001000, ())


def test_short_and_near_jump_to_the_same_target_differ():
    short = bytes.fromhex("eb0190c3")                  # 4 B, target base+3
    near = bytes.fromhex("e90100000090c3")             # 7 B, target base+6
    assert keys.exact_key(short, 0x10001000, ()) != keys.exact_key(near, 0x10001000, ())


def test_external_call_target_is_masked():
    a = bytes.fromhex("e810000000c3")         # call #1 (target outside the 6 B body)
    b = bytes.fromhex("e820000000c3")         # call #2
    assert keys.exact_key(a, 0x10001000, ()) == keys.exact_key(b, 0x10001000, ())


def test_absolute_memory_and_relocation_slots_are_masked():
    a = bytes.fromhex("a100201001c3")         # mov eax,[0x10012000]
    b = bytes.fromhex("a100402001c3")         # mov eax,[0x10014000]
    assert keys.exact_key(a, 0x10001000, ()) == keys.exact_key(b, 0x10001000, ())
    assert keys.exact_key(b"\x90\x90", 0x10001000, (0x10001000,)) == \
        keys.exact_key(b"\x00\x00", 0x10001000, ())


def test_legacy_key_masks_internal_branches_but_exact_key_does_not():
    body = bytes.fromhex("eb0190c3")
    other = bytes.fromhex("eb0290c3")
    assert keys.legacy_key(body, 0x10001000, ()) == keys.legacy_key(other, 0x10001000, ())
    assert keys.exact_key(body, 0x10001000, ()) != keys.exact_key(other, 0x10001000, ())


def test_shape_key_ignores_numbers_but_not_operand_forms():
    a = bytes.fromhex("8b442404c3")           # mov eax,[esp+4]; ret
    b = bytes.fromhex("8b442408c3")           # mov eax,[esp+8]; ret
    c = bytes.fromhex("8b0424c3")             # mov eax,[esp]; ret
    assert keys.shape_key(a, 0x10001000) == keys.shape_key(b, 0x10001000)
    assert keys.shape_key(a, 0x10001000) != keys.shape_key(c, 0x10001000)


def test_shape_key_ignores_operand_widths():
    short = bytes.fromhex("6a01c3")            # push 1; ret
    near = bytes.fromhex("68e8030000c3")       # push 1000; ret
    assert keys.shape_key(short, 0x10001000) == keys.shape_key(near, 0x10001000)
    jump_short = bytes.fromhex("eb0190c3")     # jmp short; nop; ret
    jump_near = bytes.fromhex("e90200000090c3")  # jmp near; nop; ret
    assert keys.shape_key(jump_short, 0x10001000) == \
        keys.shape_key(jump_near, 0x10001000)


def test_a_relocation_outside_the_body_is_a_no_op():
    body = b"\x90\x90"
    # base - 2: the pre-fix clamp turned offset -2 into offset 0 and zeroed the
    # body head; the guard must leave the body untouched.
    assert keys.normalize_body(body, 0x10001000, (0x10000FFE,), []) == body
    assert keys.normalize_body(body, 0x10001000, (0x10001002,), []) == body
    assert keys.normalize_body(body, 0x10001000, (0x10001000,), []) == b"\x00\x00"


def test_padding_and_a_referenced_table_are_classified():
    table = bytes.fromhex("0010001004100010081000100c100010")   # 4 dwords
    img = image(b"\xcc" * 16 + table)
    funcs = [F(0x10001000, 16), F(0x10001010, 16)]
    bodies = {0x10001000: b"\xcc" * 16, 0x10001010: table}
    ex = keys.classify_non_code(img, funcs, bodies, {0x10001010})
    assert ex.padding == 16 and ex.padding_addrs == (0x10001000,)
    assert ex.jump_tables == 16 and ex.jump_table_addrs == (0x10001010,)
    assert keys.denominator(funcs, ex) == 0

    # the same table is not a table without an indexed reference
    ex = keys.classify_non_code(img, funcs, bodies, set())
    assert ex.jump_tables == 0 and ex.jump_table_addrs == ()

    # three dwords is not a table
    short = [F(0x10001000, 16), F(0x10001010, 12)]
    ex = keys.classify_non_code(
        img, short,
        {0x10001000: b"\xcc" * 16, 0x10001010: table[:12]}, {0x10001010})
    assert ex.jump_tables == 0 and ex.jump_table_addrs == ()

    # every dword must resolve inside the image
    bad = (0x10001000).to_bytes(4, "little") + \
        (0x10001004).to_bytes(4, "little") + \
        (0x40000000).to_bytes(4, "little") + \
        (0x1000100C).to_bytes(4, "little")
    ex = keys.classify_non_code(
        img, funcs, {0x10001000: b"\xcc" * 16, 0x10001010: bad},
        {0x10001010})
    assert ex.jump_tables == 0 and ex.jump_table_addrs == ()

    # 15 of 16 bytes is padding, 14 of 16 is not
    one = [F(0x10001000, 16)]
    ex = keys.classify_non_code(
        img, one, {0x10001000: b"\xcc" * 15 + b"\x90"}, set())
    assert ex.padding == 16 and ex.padding_addrs == (0x10001000,)
    ex = keys.classify_non_code(
        img, one, {0x10001000: b"\xcc" * 14 + b"\x90\x90"}, set())
    assert ex.padding == 0 and ex.padding_addrs == ()


def test_denominator_subtracts_only_classified_bytes():
    funcs = [F(0x10001000, 16), F(0x10001010, 10)]
    ex = keys.Excluded(16, 0, (0x10001000,), ())
    assert keys.denominator(funcs, ex) == 10
