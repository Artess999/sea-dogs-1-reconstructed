import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import pytest

from funcmatch import disasm
from funcmatch.errors import DecodeError

CODE = bytes.fromhex("e8050000008b0d00100000a1001000006800100000")


def test_decode_body_exposes_operand_offsets():
    insns = disasm.decode_body(CODE, 0x10001000)
    assert [i.mnemonic for i in insns] == ["call", "mov", "mov", "push"]
    call, mem, acc, push = insns
    assert (call.operands[0].imm_offset, call.operands[0].imm_size, call.operands[0].value) == (1, 4, 0x1000100A)
    assert (mem.operands[1].disp_offset, mem.operands[1].disp_size, mem.operands[1].value) == (2, 4, 0x1000)
    assert (acc.operands[1].disp_offset, acc.operands[1].value) == (1, 0x1000)
    assert (push.operands[0].imm_offset, push.operands[0].value) == (1, 0x1000)


def test_instruction_shape_ignores_values_but_not_forms():
    insns = disasm.decode_body(bytes.fromhex("8b0d00100000b800100000"), 0x10001000)
    assert disasm.instruction_shape(insns[0]) != disasm.instruction_shape(insns[1])
    other = disasm.decode_body(bytes.fromhex("8b0d00200000"), 0x10001000)[0]
    assert disasm.instruction_shape(insns[0]) == disasm.instruction_shape(other)


def test_pair_instructions_identical_stream():
    insns = disasm.decode_body(CODE, 0x10001000)
    result = disasm.pair_instructions(insns, insns)
    assert len(result.pairs) == len(insns)
    assert result.first_mismatch is None


def test_pair_instructions_reports_first_mismatch():
    left = disasm.decode_body(CODE, 0x10001000)
    right = disasm.decode_body(bytes.fromhex("e805000000b800000000"), 0x20001000)
    result = disasm.pair_instructions(left, right)
    assert result.first_mismatch == (1, left[1].size, right[1].size)


def test_decode_body_rejects_undecodable_bytes():
    with pytest.raises(DecodeError):
        disasm.decode_body(b"\xff\xff", 0x10001000)


def test_decode_body_skips_classified_data_ranges():
    # Inline jump tables are data inside a function; skipping them keeps the
    # surrounding code decodable and preserves absolute addresses.
    code = b"\x90" * 4 + b"\x08\x00\x10\x00" + b"\x90" * 4
    insns = disasm.decode_body(code, 0x10001000, [(0x10001004, 0x10001008)])
    assert len(insns) == 8
    assert [insn.addr for insn in insns] == [
        0x10001000, 0x10001001, 0x10001002, 0x10001003,
        0x10001008, 0x10001009, 0x1000100A, 0x1000100B,
    ]


def test_decode_body_reports_the_offset_after_a_skipped_run():
    code = b"\x90" * 4 + b"\x00" * 4 + b"\xff\xff"
    with pytest.raises(DecodeError) as error:
        disasm.decode_body(code, 0x10001000, [(0x10001004, 0x10001008)])
    assert error.value.args[0] == 8


def test_instruction_shape_does_not_decode_again(monkeypatch):
    disasm._thread_state.__dict__.pop("md", None)
    calls = []
    engine = disasm._disassembler()

    def counting():
        calls.append(1)
        return engine

    monkeypatch.setattr(disasm, "_disassembler", counting)
    insns = disasm.decode_body(bytes.fromhex("8b0d00100000" * 3), 0x10001000)
    after_body = len(calls)
    for insn in insns:
        assert disasm.instruction_shape(insn)
    assert len(calls) == after_body


def test_instruction_shape_falls_back_for_a_hand_built_instruction():
    insn = disasm.Insn(
        index=0,
        addr=0x10001000,
        size=6,
        mnemonic="mov",
        op_str="ecx, dword ptr [0x1000]",
        bytes=bytes.fromhex("8b0d00100000"),
        operands=(),
    )
    assert disasm.instruction_shape(insn) == "mov|reg|mem:b0i0s1"
