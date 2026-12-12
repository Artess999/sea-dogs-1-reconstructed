import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from funcmatch import disasm, seh


def _table(max_state=1, unwind=0x3000, ip_slots=()):
    values = [
        seh.EH_MAGIC,
        max_state,
        unwind,
        0,
        0,
        len(ip_slots) // 2,
        0,
        0xFFFFFFFF,
        0,
    ]
    return struct.pack("<9I", *values) + struct.pack(
        f"<{len(ip_slots)}I", *ip_slots
    )


def _thunk(table, handler, base):
    displacement = handler - (base + 10)
    return b"\xB8" + struct.pack("<I", table) + b"\xE9" + struct.pack(
        "<i", displacement
    )


def _image(tables, ref_addr=0x401000, our_addr=0x501000):
    """Two sections' buffers with the table at 0x100 and a next magic."""
    ref = bytearray(0x400)
    our = bytearray(0x400)
    ref[0x100:0x100 + len(tables[0])] = tables[0]
    our[0x100:0x100 + len(tables[1])] = tables[1]
    # A plausible next table header at 0x200 delimits the first one.
    ref[0x200:0x200 + 0x24] = _table(max_state=1)
    our[0x200:0x200 + 0x24] = _table(max_state=1)
    ref_body = _thunk(ref_addr + 0x100, tables[2], ref_addr)
    our_body = _thunk(our_addr + 0x100, tables[3], our_addr)
    return bytes(ref), bytes(our), ref_body, our_body


def _proof(tables, pair=None, our_funcs=None):
    ref, our, ref_body, our_body = _image(tables)
    ref_insns = disasm.decode_body(ref_body, 0x401000)
    our_insns = disasm.decode_body(our_body, 0x501000)
    ref_funcs = [(0x401000, 0x401100)]
    if our_funcs is None:
        our_funcs = [(0x501000, 0x501100)]
    ref_boundary = seh.table_boundary(ref, 0x100)
    our_boundary = seh.table_boundary(our, 0x100)
    return seh.prove_seh_pair(
        ref_body=ref_body,
        our_body=our_body,
        ref_addr=0x401000,
        our_addr=0x501000,
        ref_insns=ref_insns,
        our_insns=our_insns,
        ref_table=ref[0x100:ref_boundary.end],
        our_table=our[0x100:our_boundary.end],
        ref_boundary=ref_boundary,
        our_boundary=our_boundary,
        pair={0x401000: 0x501000} if pair is None else pair,
        ref_functions=ref_funcs,
        our_functions=our_funcs,
    )


def test_boundary_uses_the_next_magic():
    buffer = bytearray(0x400)
    buffer[0x100:0x100 + 0x2C] = _table(ip_slots=(0x401020, 0))
    buffer[0x12C:0x12C + 0x24] = _table()
    boundary = seh.table_boundary(bytes(buffer), 0x100)
    assert boundary.end == 0x12C
    assert boundary.delimited
    assert not boundary.ambiguous


def test_boundary_without_a_following_magic_is_ambiguous():
    buffer = bytearray(0x400)
    buffer[0x100:0x100 + 0x24] = _table()
    boundary = seh.table_boundary(bytes(buffer), 0x100)
    assert not boundary.delimited
    assert boundary.ambiguous
    assert "section end" in boundary.reason


def test_boundary_magic_inside_the_record_is_ambiguous():
    buffer = bytearray(0x400)
    buffer[0x100:0x100 + 0x24] = _table()
    # A numeric field equal to the magic, only 0x10 bytes into the record.
    buffer[0x110:0x114] = struct.pack("<I", seh.EH_MAGIC)
    boundary = seh.table_boundary(bytes(buffer), 0x100)
    assert boundary.ambiguous
    assert "inside the record" in boundary.reason


def test_boundary_rejects_an_implausible_following_header():
    buffer = bytearray(0x400)
    buffer[0x100:0x100 + 0x24] = _table()
    buffer[0x124:0x124 + 0x24] = _table(max_state=0)
    boundary = seh.table_boundary(bytes(buffer), 0x100)
    assert boundary.ambiguous
    assert "implausible" in boundary.reason


def test_seh_pair_with_a_resolvable_handler_and_table_is_exact():
    ref_table = _table(ip_slots=(0x401020, 0, 0x401040, 0))
    our_table = _table(ip_slots=(0x501020, 0, 0x501040, 0))
    proof = _proof((ref_table, our_table, 0x401050, 0x501050))
    assert proof.exact, proof.reason


def test_seh_pair_with_an_unpaired_handler_is_unverified():
    ref_table = _table()
    our_table = _table()
    proof = _proof(
        (ref_table, our_table, 0x401050, 0x502050),
        our_funcs=[(0x501000, 0x501100), (0x502000, 0x502100)],
    )
    assert not proof.exact
    assert "handler" in proof.reason
    assert "pairs to" in proof.reason


def test_seh_pair_with_a_different_numeric_field_is_unverified():
    ref_table = _table(max_state=2)
    our_table = _table(max_state=3)
    proof = _proof((ref_table, our_table, 0x401050, 0x501050))
    assert not proof.exact
    assert "max state 2 vs 3" in proof.reason


def test_seh_pair_with_a_data_map_pointer_differs_but_proves():
    # Move the unwind map pointer on both sides; it is a data map, not a
    # handler/filter target, so the rule does not claim it equal and does not
    # fail the pair on it.
    ref_table = _table(unwind=0x1200)
    our_table = _table(unwind=0x2200)
    proof = _proof((ref_table, our_table, 0x401050, 0x501050))
    assert proof.exact, proof.reason


def test_seh_pair_with_a_thunk_body_difference_is_unverified():
    ref_table = _table()
    our_table = _table()
    ref, our, ref_body, our_body = _image(
        (ref_table, our_table, 0x401050, 0x501050)
    )
    mutated = bytearray(our_body)
    mutated[0] = 0xB9  # not the accepted mov eax form
    proof = _proof(
        (ref_table, our_table, 0x401050, 0x501050)
    )
    assert proof.exact
    bad = _proof_with_bodies(
        ref, our, ref_body, bytes(mutated), ref_table, our_table
    )
    assert not bad.exact
    assert "thunk" in bad.reason


def _proof_with_bodies(ref, our, ref_body, our_body, ref_table, our_table):
    ref_insns = disasm.decode_body(ref_body, 0x401000)
    our_insns = disasm.decode_body(our_body, 0x501000)
    return seh.prove_seh_pair(
        ref_body=ref_body,
        our_body=our_body,
        ref_addr=0x401000,
        our_addr=0x501000,
        ref_insns=ref_insns,
        our_insns=our_insns,
        ref_table=ref[0x100:0x200],
        our_table=our[0x100:0x200],
        ref_boundary=seh.table_boundary(ref, 0x100),
        our_boundary=seh.table_boundary(our, 0x100),
        pair={0x401000: 0x501000},
        ref_functions=[(0x401000, 0x401100)],
        our_functions=[(0x501000, 0x501100)],
    )


def test_seh_pair_with_an_ambiguous_boundary_is_unverified():
    ref, our, ref_body, our_body = _image(
        (_table(), _table(), 0x401050, 0x501050)
    )
    ref_insns = disasm.decode_body(ref_body, 0x401000)
    our_insns = disasm.decode_body(our_body, 0x501000)
    boundary = seh.table_boundary(ref, 0x100)
    proof = seh.prove_seh_pair(
        ref_body=ref_body,
        our_body=our_body,
        ref_addr=0x401000,
        our_addr=0x501000,
        ref_insns=ref_insns,
        our_insns=our_insns,
        ref_table=ref[0x100:0x200],
        our_table=our[0x100:0x200],
        ref_boundary=seh.Boundary(0x100, 0x200, False, True, "no magic"),
        our_boundary=boundary,
        pair={0x401000: 0x501000},
        ref_functions=[(0x401000, 0x401100)],
        our_functions=[(0x501000, 0x501100)],
    )
    assert not proof.exact
    assert "boundary" in proof.reason
