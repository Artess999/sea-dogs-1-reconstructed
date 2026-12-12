"""The per-function verdict: EXACT, SEMANTIC or DIFF.

``verdict_for`` is the byte-level gate. It decides in a fixed order, so the
first real divergence is the one reported:

1. an explicit boundary mismatch;
2. a body size mismatch;
3. an instruction shape mismatch (the streams do not align);
4. an unresolved mask problem (one-sided relocation, mismatched target, ...);
5. an uncertain mask;
6. the first byte outside every verified mask that differs;
7. otherwise equal bytes.

A shape or demonstrated target mismatch whose bodies decompile to identical
normalized pseudocode is `SEMANTIC`; missing evidence (`mask-uncertain`,
one-sided relocation, unproven data extent) stays `DIFF`, because it is not a
proven difference. The byte verdict never depends on the decompiler. `EXACT` is
returned from bytes and masks alone, even when `pseudo_equal` is `None`;
pseudocode can only upgrade a proven body difference to `SEMANTIC`.
"""

from __future__ import annotations

from dataclasses import dataclass

from . import disasm
from .masks import Mask, MaskBuild, MaskProblem
from .pseudonorm import normalize_pseudocode, pseudo_equal  # re-exported

__all__ = [
    "Verdict",
    "normalize_pseudocode",
    "pseudo_equal",
    "verdict_for",
]


@dataclass(frozen=True)
class Verdict:
    """One function pair's status and the first divergence behind it.

    ``first_diff_off`` is function-relative; ``first_diff_ref`` and
    ``first_diff_our`` are the absolute addresses of that offset. ``masks``
    holds the masks that were applied to the compared bodies and ``uncertain``
    lists the ref offsets of every uncertain mask.
    """

    status: str
    first_diff_ref: int | None
    first_diff_off: int | None
    first_diff_our: int | None
    first_diff_kind: str
    note: str
    masks: tuple[Mask, ...]
    uncertain: tuple[int, ...]


def _address(base: int, offset: int | None) -> int | None:
    return None if offset is None else base + offset


def _shape_offsets(
    ref_insns: list[disasm.Insn],
    our_insns: list[disasm.Insn],
    index: int,
    ref_addr: int,
    our_addr: int,
    ref_size: int,
    our_size: int,
) -> tuple[int, int]:
    """Body-relative byte offsets of the instruction at ``index`` on each side.

    Instruction addresses are absolute and may include skipped data ranges, so
    the offset is ``insn.addr - body_addr``; summing sizes would under-count
    whenever decode skipped an inline table.
    """
    ref_off = (
        ref_insns[index].addr - ref_addr if index < len(ref_insns) else ref_size
    )
    our_off = (
        our_insns[index].addr - our_addr if index < len(our_insns) else our_size
    )
    return ref_off, our_off


def _mask_issues(masks: tuple[Mask, ...]) -> tuple[MaskProblem, ...]:
    """Turn an unusable mask into a problem instead of ignoring it.

    A verified mask whose two offsets do not line up, or a mask with a
    confidence the verdict engine does not know, cannot safely excuse a byte
    difference. Ignoring it could produce a false ``EXACT``.
    """
    issues: list[MaskProblem] = []
    for mask in masks:
        if mask.confidence not in ("verified", "uncertain"):
            issues.append(
                MaskProblem(
                    mask.ref_off,
                    mask.our_off,
                    "mask-confidence",
                    f"unknown mask confidence {mask.confidence!r}",
                )
            )
        elif mask.confidence == "verified" and mask.ref_off != mask.our_off:
            issues.append(
                MaskProblem(
                    mask.ref_off,
                    mask.our_off,
                    "mask-misaligned",
                    f"ref offset {mask.ref_off} != our offset {mask.our_off}",
                )
            )
    return tuple(issues)


#: ``MaskProblem.proven`` is set only by the mask engine when it compared two
#: proven, unequal targets (function/import/data mismatch). Missing evidence
#: (``reloc-one-sided``, ``data-uncertain``, ``reloc-unresolved``) stays
#: ``DIFF``, exactly as the design requires for an uncertain mask.
def _demonstrated(problem: MaskProblem) -> bool:
    """True when the problem compares two proven, unequal targets."""
    return problem.proven


def _uncertain_offsets(masks: tuple[Mask, ...]) -> tuple[int, ...]:
    """Every uncertain mask offset, for any verdict branch."""
    return tuple(mask.ref_off for mask in masks if mask.confidence == "uncertain")


def _covered_bytes(
    length: int, masks: tuple[Mask, ...], *, side: str
) -> bytearray:
    """Mark the bytes a verified mask covers on one side of the body."""
    covered = bytearray(length)
    for mask in masks:
        if mask.confidence != "verified":
            continue
        offset = mask.ref_off if side == "ref" else mask.our_off
        start = max(0, offset)
        end = min(length, offset + mask.width)
        for position in range(start, end):
            covered[position] = 1
    return covered


def _first_unmasked_difference(
    ref_body: bytes, our_body: bytes, masks: tuple[Mask, ...]
) -> int | None:
    """First offset that differs and is not covered on both sides.

    Coverage is computed per side. A verified mask excuses a difference only
    when it covers the ref byte and the corresponding our byte; a misaligned
    mask therefore keeps the difference visible.
    """
    ref_covered = _covered_bytes(len(ref_body), masks, side="ref")
    our_covered = _covered_bytes(len(our_body), masks, side="our")
    for offset in range(len(ref_body)):
        if (
            ref_body[offset] != our_body[offset]
            and not (ref_covered[offset] and our_covered[offset])
        ):
            return offset
    return None


def verdict_for(
    *,
    ref_addr: int,
    our_addr: int,
    ref_body: bytes,
    our_body: bytes,
    ref_insns: list[disasm.Insn],
    our_insns: list[disasm.Insn],
    mask_build: MaskBuild,
    pseudo_equal: bool | None,
    boundary: str | None = None,
) -> Verdict:
    """Return the verdict for one aligned ref/our function pair."""
    uncertain = _uncertain_offsets(mask_build.masks)
    if boundary is not None:
        return Verdict(
            "DIFF", None, None, None, "boundary", boundary, mask_build.masks,
            uncertain
        )

    if len(ref_body) != len(our_body):
        offset = min(len(ref_body), len(our_body))
        return Verdict(
            "DIFF",
            _address(ref_addr, offset),
            offset,
            _address(our_addr, offset),
            "size",
            f"size: ref 0x{len(ref_body):X} our 0x{len(our_body):X}",
            mask_build.masks,
            uncertain,
        )

    pairs = disasm.pair_instructions(ref_insns, our_insns)
    if pairs.first_mismatch is not None:
        index, ref_size, our_size = pairs.first_mismatch
        ref_off, our_off = _shape_offsets(
            ref_insns,
            our_insns,
            index,
            ref_addr,
            our_addr,
            len(ref_body),
            len(our_body),
        )
        note = f"shape: instruction {index} ref size {ref_size} our size {our_size}"
        if pseudo_equal is True:
            return Verdict(
                "SEMANTIC",
                _address(ref_addr, ref_off),
                ref_off,
                _address(our_addr, our_off),
                "shape",
                f"pseudo-equal: {note}",
                mask_build.masks,
                uncertain,
            )
        return Verdict(
            "DIFF",
            _address(ref_addr, ref_off),
            ref_off,
            _address(our_addr, our_off),
            "shape",
            note,
            mask_build.masks,
            uncertain,
        )

    problems = mask_build.problems
    issues = _mask_issues(mask_build.masks)
    if problems:
        problem = problems[0]
        offset = (
            problem.ref_off if problem.ref_off is not None else problem.our_off
        )
        note = f"{problem.kind}: {problem.note}"
        if (
            pseudo_equal is True
            and not issues
            and all(_demonstrated(item) for item in problems)
        ):
            return Verdict(
                "SEMANTIC",
                _address(ref_addr, problem.ref_off),
                offset,
                _address(our_addr, problem.our_off),
                "target",
                f"pseudo-equal: {note}",
                mask_build.masks,
                uncertain,
            )
        return Verdict(
            "DIFF",
            _address(ref_addr, problem.ref_off),
            offset,
            _address(our_addr, problem.our_off),
            "target",
            note,
            mask_build.masks,
            uncertain,
        )

    if issues:
        problem = issues[0]
        offset = (
            problem.ref_off if problem.ref_off is not None else problem.our_off
        )
        return Verdict(
            "DIFF",
            _address(ref_addr, problem.ref_off),
            offset,
            _address(our_addr, problem.our_off),
            "target",
            f"{problem.kind}: {problem.note}",
            mask_build.masks,
            uncertain,
        )

    uncertain_masks = tuple(
        mask for mask in mask_build.masks if mask.confidence == "uncertain"
    )
    if uncertain_masks:
        first = uncertain_masks[0]
        return Verdict(
            "DIFF",
            _address(ref_addr, first.ref_off),
            first.ref_off,
            _address(our_addr, first.our_off),
            "target",
            f"mask-uncertain: {first.evidence}",
            mask_build.masks,
            tuple(mask.ref_off for mask in uncertain_masks),
        )

    difference = _first_unmasked_difference(
        ref_body, our_body, mask_build.masks
    )
    if difference is not None:
        ref_diff = _address(ref_addr, difference)
        our_diff = _address(our_addr, difference)
        if pseudo_equal is True:
            return Verdict(
                "SEMANTIC",
                ref_diff,
                difference,
                our_diff,
                "byte",
                "pseudo-equal",
                mask_build.masks,
                uncertain,
            )
        if pseudo_equal is None:
            return Verdict(
                "DIFF",
                ref_diff,
                difference,
                our_diff,
                "byte",
                "pseudo-unavailable",
                mask_build.masks,
                uncertain,
            )
        return Verdict(
            "DIFF",
            ref_diff,
            difference,
            our_diff,
            "byte",
            f"byte: offset 0x{difference:X}",
            mask_build.masks,
            uncertain,
        )

    return Verdict(
        "EXACT", None, None, None, "", "", mask_build.masks, uncertain
    )
