"""Capstone decoding, the operand model and instruction pairing.

The mask engine needs the byte position and width of every address-bearing
operand, and the verdict engine needs to know whether two bodies decode to the
same instruction forms before comparing bytes. This module provides both:
:func:`decode_body` yields instructions with their operand offsets,
:func:`instruction_shape` reduces an instruction to a value-free form, and
:func:`pair_instructions` aligns two decoded streams.

The target is x86-32 only; there is no RIP-relative addressing.
"""

from __future__ import annotations

import functools
import threading
from dataclasses import dataclass

import capstone

from .errors import DecodeError

# Constructing a capstone engine is expensive (~64 us), so shapes share one
# engine per thread; decode_body still opens one per body.
_thread_state = threading.local()

_OP_REG = capstone.x86.X86_OP_REG
_OP_IMM = capstone.x86.X86_OP_IMM
_OP_MEM = capstone.x86.X86_OP_MEM


@dataclass(frozen=True)
class Operand:
    """One instruction operand and where its value lives in the instruction.

    ``kind`` is ``"reg"``, ``"imm"``, ``"mem"`` (or ``"other"`` for an operand
    form capstone does not use on x86). ``disp_offset``/``disp_size`` locate
    the displacement inside the instruction bytes; ``imm_offset``/``imm_size``
    locate the immediate. Fields that do not apply are zero.

    ``value`` is the immediate for an immediate operand and the displacement
    capstone reports for a memory operand (the absolute address in flat 32-bit
    mode); it is ``None`` for a register.

    ``size`` is capstone's operand size: the number of bytes the instruction
    actually accesses at an address target (1/2/4/8/10/16 for the x86 forms
    this toolchain emits). It is not the width of the encoded field
    (``imm_size``/``disp_size``); the 2019 access-window amendment compares
    the accessed bytes, not the address bytes.
    """

    index: int
    kind: str
    disp_offset: int
    disp_size: int
    imm_offset: int
    imm_size: int
    value: int | None
    size: int = 0


@dataclass(frozen=True)
class Insn:
    """One decoded instruction; ``index`` is its position in the body."""

    index: int
    addr: int
    size: int
    mnemonic: str
    op_str: str
    bytes: bytes
    operands: tuple[Operand, ...]
    #: Value-free form, computed once at decode time (:func:`instruction_shape`).
    shape: str = ""


@dataclass(frozen=True)
class InstructionPairs:
    """Aligned instruction pairs and the first divergence, if any."""

    pairs: tuple[tuple[Insn, Insn], ...]
    first_mismatch: tuple[int, int, int] | None


def _disassembler() -> capstone.Cs:
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    return md


def _thread_disassembler() -> capstone.Cs:
    """Return this thread's shared engine, creating it on first use."""
    md = getattr(_thread_state, "md", None)
    if md is None:
        md = _disassembler()
        _thread_state.md = md
    return md


def _decode_one(code: bytes, addr: int) -> capstone.CsInsn:
    raw = next(_thread_disassembler().disasm(code, addr), None)
    if raw is None:
        raise DecodeError(0)
    return raw


def _operand(index: int, raw: capstone.x86.X86Op, encoding) -> Operand:
    if raw.type == _OP_REG:
        return Operand(index, "reg", 0, 0, 0, 0, None, raw.size)
    if raw.type == _OP_IMM:
        return Operand(
            index,
            "imm",
            0,
            0,
            encoding.imm_offset,
            encoding.imm_size,
            raw.imm,
            raw.size,
        )
    if raw.type == _OP_MEM:
        return Operand(
            index,
            "mem",
            encoding.disp_offset,
            encoding.disp_size,
            0,
            0,
            raw.mem.disp,
            raw.size,
        )
    return Operand(index, "other", 0, 0, 0, 0, None, raw.size)


def _insn(index: int, raw: capstone.CsInsn) -> Insn:
    encoding = raw.encoding
    operands = tuple(
        _operand(position, operand, encoding)
        for position, operand in enumerate(raw.operands)
    )
    return Insn(
        index=index,
        addr=raw.address,
        size=raw.size,
        mnemonic=raw.mnemonic,
        op_str=raw.op_str,
        bytes=bytes(raw.bytes),
        operands=operands,
        shape=_shape_of_raw(raw),
    )


def _code_runs(
    length: int, base: int, skip_ranges
) -> list[tuple[int, int]]:
    """Byte runs of ``[base, base+length)`` left after removing data ranges.

    ``skip_ranges`` holds absolute ``(start, end)`` intervals classified as
    data (an inline jump table, alignment padding) inside the function. They
    are clipped to the body; a range that covers the whole body leaves no code.
    """
    clipped: list[tuple[int, int]] = []
    end = base + length
    for start, stop in skip_ranges:
        start = max(start, base)
        stop = min(stop, end)
        if stop > start:
            clipped.append((start, stop))
    clipped.sort()

    runs: list[tuple[int, int]] = []
    position = base
    for start, stop in clipped:
        if start > position:
            runs.append((position, start))
        position = max(position, stop)
    if position < end:
        runs.append((position, end))
    return runs


def decode_body(code: bytes, base: int, skip_ranges=()) -> list[Insn]:
    """Decode ``code`` at ``base`` until it is exhausted.

    ``skip_ranges`` removes classified data intervals (inline jump tables,
    padding) from the instruction stream; each remaining run is decoded
    separately. Raises :class:`DecodeError` with the byte offset into ``code``
    where capstone could not produce an instruction.

    Decoded bodies are cached per (bytes, base, skip ranges): the gate decodes
    the same body several times (body keys, pairing, evaluation), and decoding
    is the most expensive step.
    """
    return list(_decode_body_cached(code, base, tuple(skip_ranges)))


@functools.lru_cache(maxsize=512)
def _decode_body_cached(
    code: bytes, base: int, skip_ranges: tuple[tuple[int, int], ...]
) -> tuple[Insn, ...]:
    insns: list[Insn] = []
    for run_start, run_end in _code_runs(len(code), base, skip_ranges):
        chunk = code[run_start - base:run_end - base]
        offset = 0
        for raw in _disassembler().disasm(chunk, run_start):
            if raw.address != run_start + offset:
                raise DecodeError(run_start - base + offset)
            insns.append(_insn(len(insns), raw))
            offset += raw.size
        if offset != len(chunk):
            raise DecodeError(run_start - base + offset)
    return tuple(insns)


def _shape_operand(raw: capstone.x86.X86Op) -> str:
    if raw.type == _OP_REG:
        return "reg"
    if raw.type == _OP_IMM:
        return "imm"
    if raw.type == _OP_MEM:
        return "mem:b{0}i{1}s{2}".format(
            int(bool(raw.mem.base)), int(bool(raw.mem.index)), raw.mem.scale
        )
    return "other"


def _shape_of_raw(raw: capstone.CsInsn) -> str:
    """Value-free form of a just-decoded instruction."""
    parts = [raw.mnemonic]
    parts.extend(_shape_operand(operand) for operand in raw.operands)
    return "|".join(parts)


def instruction_shape(insn: Insn) -> str:
    """Return the value-free form of ``insn``.

    The shape keeps the mnemonic, the operand kinds and the memory addressing
    form (base and index presence, index scale). Immediate and displacement
    values, register numbers and mnemonic aliases are not part of it, so two
    instructions that differ only in an address compare equal.

    The shape is computed once while the body is decoded (:func:`_insn`) and
    kept on the instruction; only an instruction built by hand has to decode
    itself again.
    """
    if insn.shape:
        return insn.shape
    return _shape_of_raw(_decode_one(insn.bytes, insn.addr))


def pair_instructions(ref: list[Insn], our: list[Insn]) -> InstructionPairs:
    """Align two instruction streams by index.

    A pair is kept only while both instructions have the same size and shape.
    The first divergence is returned as ``(index, ref_size, our_size)``; a
    stream that ends early uses size ``0`` for the missing side.
    """
    pairs: list[tuple[Insn, Insn]] = []
    for index in range(min(len(ref), len(our))):
        left, right = ref[index], our[index]
        if (
            left.size != right.size
            or instruction_shape(left) != instruction_shape(right)
        ):
            return InstructionPairs(tuple(pairs), (index, left.size, right.size))
        pairs.append((left, right))
    if len(ref) != len(our):
        index = min(len(ref), len(our))
        ref_size = ref[index].size if index < len(ref) else 0
        our_size = our[index].size if index < len(our) else 0
        return InstructionPairs(tuple(pairs), (index, ref_size, our_size))
    return InstructionPairs(tuple(pairs), None)
