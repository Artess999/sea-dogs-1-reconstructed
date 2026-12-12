"""Body normalization, order-faithful body keys and non-code classification.

``funcover`` measures how many reference ``.text`` bytes are present in our
build regardless of function order, so it needs a body key that survives the
address differences between the two images without hiding a real body change.

The normalization matches ``funcmatch`` except in one place (design doc,
"Normalization, and its divergence from ``funcmatch``"):

- a relocation slot and an absolute ``[disp32]`` memory operand of width 4 are
  zeroed, exactly as ``funcmatch.cli._normalized_body`` does;
- a branch that **leaves** the body has its immediate zeroed, as does
  ``funcmatch``;
- a branch whose target lies **inside** the same body keeps its encoded width
  and carries ``target - base`` in that width, so the relative offset is part
  of the key. Two bodies that differ only in an internal jump target therefore
  get different exact keys, while the same body at another image base gets the
  same key.

``legacy_key`` keeps every branch masked (the ``funcmatch`` rule) and exists
only to count the pairs the stricter rule splits; it is never used for the
headline coverage. ``shape_key`` is the value-free instruction-shape sequence
and is diagnostic only.

Targets come from capstone, which reports a relative branch's absolute target
in ``Operand.value`` directly (``insn.addr + insn.size + displacement`` is
already applied). A body that capstone cannot decode gets a stable key over
its bytes: it can only ever match an identical body, never fabricate a class.

The denominator helpers implement the one definition in the spec: ref
procedure sizes minus ``0xCC`` padding and minus jump tables; bytes outside
every procedure are excluded from the denominator by not being passed in.
"""

from __future__ import annotations

import hashlib
import sys
from collections.abc import Iterable
from dataclasses import dataclass
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from funcmatch import disasm, masks  # noqa: E402
from funcmatch.errors import DecodeError  # noqa: E402

NORM_PREFIX = "norm:"
SHAPE_PREFIX = "shape:"
PADDING_BYTE = 0xCC
PADDING_SHARE = 0.90

_BRANCH_PREFIXES = ("j", "loop")


def _is_branch(mnemonic: str) -> bool:
    """True for instructions whose immediate operand is a code target."""
    lowered = mnemonic.lower()
    return (
        lowered == "call"
        or lowered.startswith(_BRANCH_PREFIXES)
    )


def _zero(data: bytearray, offset: int, width: int = 4) -> None:
    """Zero a field that starts inside the body.

    A relocation whose location is before the body or at/after its end is not
    this body's address and is a no-op: clamping a negative offset to 0 would
    corrupt the body head. A field that starts inside but overruns the end is
    zeroed up to the end (the plan's ``b"\\x90\\x90"`` case).
    """
    if offset < 0 or offset >= len(data):
        return
    end = min(len(data), offset + width)
    data[offset:end] = b"\x00" * (end - offset)


def _write(data: bytearray, offset: int, value: int, width: int) -> None:
    if offset < 0 or offset + width > len(data):
        return
    data[offset:offset + width] = value.to_bytes(width, "little")


def _absolute_memory(insn: disasm.Insn, operand: disasm.Operand) -> bool:
    """True for a memory operand with neither base nor index register."""
    return masks._is_absolute_memory(masks._memory_form(insn, operand))


def _decode(body: bytes, base: int) -> list[disasm.Insn] | None:
    """Decode a body, or ``None`` when capstone cannot consume all of it."""
    try:
        return disasm.decode_body(body, base)
    except DecodeError:
        return None


def _normalized_body(
    body: bytes,
    base: int,
    relocs: Iterable[int],
    insns: list[disasm.Insn],
    *,
    internal_branches: bool,
) -> bytes:
    """Normalize address-bearing bytes; see the module docstring."""
    data = bytearray(body)
    for location in relocs:
        _zero(data, location - base)
    end = base + len(body)
    for insn in insns:
        for operand in insn.operands:
            if (
                operand.kind == "imm"
                and operand.imm_size in (1, 2, 4)
                and _is_branch(insn.mnemonic)
            ):
                offset = insn.addr + operand.imm_offset - base
                target = operand.value
                if (
                    internal_branches
                    and target is not None
                    and base <= target < end
                ):
                    width = operand.imm_size
                    _write(
                        data,
                        offset,
                        (target - base) & ((1 << (8 * width)) - 1),
                        width,
                    )
                else:
                    _zero(data, offset, operand.imm_size)
            elif (
                operand.kind == "mem"
                and operand.disp_size == 4
                and _absolute_memory(insn, operand)
            ):
                _zero(data, insn.addr + operand.disp_offset - base)
    return bytes(data)


def normalize_body(
    body: bytes,
    base: int,
    relocs: Iterable[int],
    insns: list[disasm.Insn],
) -> bytes:
    """Mask external addresses, keep internal branch targets as offsets.

    ``insns`` must be ``body`` decoded at ``base`` (``disasm.decode_body``).
    Relocation slots and absolute ``[mem]`` of width 4 are zeroed; a branch
    leaving the body has its immediate zeroed; a branch into the body carries
    ``target - base`` in its own encoded width.
    """
    return _normalized_body(
        body, base, relocs, insns, internal_branches=True
    )


def exact_key(body: bytes, base: int, relocs: Iterable[int]) -> str:
    """Return the order-faithful body key, ``norm:<sha1>``."""
    decoded = _decode(body, base)
    if decoded is None:
        data = bytearray(body)
        for location in relocs:
            _zero(data, location - base)
        return NORM_PREFIX + hashlib.sha1(bytes(data)).hexdigest()
    normalized = normalize_body(body, base, relocs, decoded)
    return NORM_PREFIX + hashlib.sha1(normalized).hexdigest()


def legacy_key(body: bytes, base: int, relocs: Iterable[int]) -> str:
    """Return the ``funcmatch``-compatible key, every branch masked.

    Used only to report how many pairs the stricter internal-branch rule
    splits; it is never a coverage input.
    """
    decoded = _decode(body, base)
    if decoded is None:
        data = bytearray(body)
        for location in relocs:
            _zero(data, location - base)
        return NORM_PREFIX + hashlib.sha1(bytes(data)).hexdigest()
    normalized = _normalized_body(
        body, base, relocs, decoded, internal_branches=False
    )
    return NORM_PREFIX + hashlib.sha1(normalized).hexdigest()


def _operand_shape(insn: disasm.Insn, operand: disasm.Operand, parts: list[str]) -> str:
    """The value-free form of one operand, plus whether it carries a disp.

    The displacement *presence* is an addressing form (``[esp+4]`` is a
    different ModRM form from ``[esp]``); its width and its value are not part
    of the shape, and an immediate is always just ``imm``.
    """
    position = operand.index + 1
    form = parts[position] if position < len(parts) else "other"
    if operand.kind == "mem" and operand.disp_size > 0:
        form += "+disp"
    return form


def _shape_text(insn: disasm.Insn) -> str:
    """Mnemonic, operand count and each operand's shape: no values, no widths."""
    parts = disasm.instruction_shape(insn).split("|")
    operands = ",".join(
        _operand_shape(insn, operand, parts) for operand in insn.operands
    )
    return f"{parts[0]}:{len(insn.operands)}:{operands}"


def shape_key(body: bytes, base: int) -> str:
    """Return ``shape:<sha1>`` over the value-free instruction shapes.

    The key is the mnemonic, the operand count and each operand's shape. No
    numeric value and no encoded width enters it, so ``push 1`` and
    ``push 1000`` (``6a 01`` vs ``68 e8 03 00 00``) and a short and a near
    branch to the same target share a class. The one form detail kept is
    whether a memory operand carries a displacement at all, because
    ``[esp+4]`` and ``[esp]`` are different ModRM addressing forms; its
    width and value are still erased.
    """
    decoded = _decode(body, base)
    if decoded is None:
        material = b"undecodable\x00" + body
    else:
        material = "\n".join(_shape_text(insn) for insn in decoded).encode(
            "utf-8"
        )
    return SHAPE_PREFIX + hashlib.sha1(material).hexdigest()


@dataclass(frozen=True)
class Excluded:
    """Non-code bytes subtracted from the denominator, and where they are."""

    padding: int
    jump_tables: int
    padding_addrs: tuple[int, ...]
    jump_table_addrs: tuple[int, ...]


def _is_padding(body: bytes) -> bool:
    return bool(body) and body.count(PADDING_BYTE) >= PADDING_SHARE * len(body)


def _is_jump_table(image, body: bytes, indexed_refs: set[int], start: int) -> bool:
    """A table: >= 4 dwords, all mapped, and referenced as an indexed base."""
    if start not in indexed_refs:
        return False
    dwords = len(body) // 4
    if dwords < 4:
        return False
    for index in range(dwords):
        value = int.from_bytes(body[index * 4:index * 4 + 4], "little")
        if not masks._mapped(image, value):
            return False
    return True


def classify_non_code(
    image,
    funcs,
    bodies,
    indexed_refs: set[int],
) -> Excluded:
    """Classify ref procedures that hold padding or a referenced jump table.

    ``indexed_refs`` are the table starts the caller collected from
    ``funcmatch.masks._is_indexed_table`` operands; a procedure is only a table
    when its start is one of them, it holds at least four dwords, and every
    dword resolves inside ``image``. ``bodies`` maps procedure address to its
    bytes; a procedure without a body is left unclassified.
    """
    padding = 0
    jump_tables = 0
    padding_addrs: list[int] = []
    jump_table_addrs: list[int] = []
    for func in funcs:
        body = bodies.get(func.addr)
        if body is None:
            continue
        if _is_padding(body):
            padding += func.size
            padding_addrs.append(func.addr)
        elif _is_jump_table(image, body, indexed_refs, func.addr):
            jump_tables += func.size
            jump_table_addrs.append(func.addr)
    return Excluded(
        padding,
        jump_tables,
        tuple(sorted(padding_addrs)),
        tuple(sorted(jump_table_addrs)),
    )


def denominator(funcs, excluded: Excluded) -> int:
    """Ref code bytes: every procedure size minus padding and jump tables."""
    return sum(func.size for func in funcs) - excluded.padding - excluded.jump_tables
