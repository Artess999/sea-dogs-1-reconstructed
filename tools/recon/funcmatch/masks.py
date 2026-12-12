"""Evidence-based masks for address-bearing operand bytes.

A mask says "these four bytes may differ because they hold an address". The
bytes are only masked when both sides carry the same evidence: a base
relocation, a direct ``call``/``jmp`` target, an IAT slot, a data reference
with an equal content signature, or a jump table whose entries the caller
compared. Nothing is masked on a heuristic, and a relocation that exists on one
side only is reported as a problem instead.

An optional 2019 *witness* (``witness.py``) can supply the missing
address-bearing evidence for a one-sided relocation or a bare
``imm32``/``[disp32]``: the patch body is masked-identical to the recovered
body, so the same body-relative field is an operand there too. The witness
contributes proof and, for an import, a name - never bytes. The mask it makes
usable is still decided by the ref-vs-our content comparison, and a mask it
proves is tagged ``origin="witness"`` for the audit trail.

W3 (``docs/dmc2019-witness.md`` 1.1) extends the jump-table rule to the data
pointer tables that witness identifies: when the operand target is a run of
in-image dwords, every compared entry must be an in-image code address and must
pair through ``our_to_ref`` entry by entry. The table comparator reads only the
recovered and our images; the patch proves the operand is an address, not what
the table holds. Any mismatch or ambiguity abstains - it is not a verdict.

The access-window amendment (``W``, accepted 2026-11-13) lets a witness-proven
data operand be compared over the bytes the instruction actually accesses when
no object extent is proven: the comparator reads ``operand.size`` bytes at the
target on both sides. Equal bytes make a ``data-window`` mask; unequal bytes are
a proven difference. It proves the accessed value only, so bytes beyond the
width stay outside any claim, and the window is never used for an operand the
witness did not prove address-bearing.

The target is x86-32 only; there is no RIP-relative addressing.
"""

from __future__ import annotations

import struct
import sys
from dataclasses import dataclass
from pathlib import Path
from typing import Callable, Protocol

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import compare  # noqa: E402

from . import disasm  # noqa: E402

_HIGHLOW = 3
_ABSOLUTE = 0

# Relocation entries the PE parser could not turn into a HIGHLOW mask. The list
# is module level so a caller can surface parser drift without changing the
# return type; it is append-only across calls.
RELOCATION_WARNINGS: list[str] = []


def reset_relocation_warnings() -> None:
    """Start a module run with an empty warning list."""
    RELOCATION_WARNINGS.clear()


@dataclass(frozen=True)
class Target:
    """A resolved mask target and the proof that resolved it."""

    kind: str
    addr: int
    name: str = ""
    pair_addr: int | None = None
    digest: str = ""


@dataclass(frozen=True)
class Mask:
    """One four-byte operand range that is allowed to differ.

    ``origin`` is ``"direct"`` when the mask engine's own evidence resolved
    the operand, or ``"witness"`` when the 2019 fan-patch supplied the missing
    address-bearing proof. The verdict engine treats both alike; the field is
    the audit trail that keeps witness-assisted rows separable from
    recovered-only ones.

    ``label`` names the evidence class the report and cache use when ``kind``
    alone is not specific enough: ``"data-sig"`` for a full known extent,
    ``"data-window"`` for the access-window rule, ``"data-table"`` for the
    witness table rule and ``"static-witness"`` for the W5 staticness witness.
    It is empty for every other mask, whose ``kind`` is already the label.

    ``patch_va`` is the witness operand's patch-side target when the mask came
    from the 2019 witness, else ``0``. It is audit metadata: the mask engine
    never reads patch content, and the verdict compares only recovered and our
    bytes.
    """

    ref_off: int
    our_off: int
    width: int
    kind: str
    ref_target: Target | None
    our_target: Target | None
    confidence: str
    evidence: str
    origin: str = "direct"
    label: str = ""
    patch_va: int = 0


class _WitnessProof(Protocol):
    """The part of ``witness.WitnessOperand`` the mask engine uses."""

    kind: str
    name: str
    evidence: str
    patch_va: int


#: The witness data comparator ``(ref_addr, our_addr, access_size, patch_va)``.
WitnessCompare = Callable[[int, int, int, int], tuple[str, str]]


@dataclass(frozen=True)
class MaskProblem:
    """Evidence that an address-bearing operand could not be masked.

    ``proven`` is true only when the problem compares two proven, unequal
    targets (a function/import/data mismatch). Missing evidence - one-sided
    relocation, unproven extent, unresolved address - leaves it false, so the
    verdict can never upgrade such a row to ``SEMANTIC``.

    ``label`` names a witness evidence class the problem belongs to, so the
    report can count a proven gap separately from an abstention:
    ``"static-mismatch"`` for a W5 staticness proof whose value our build does
    not reproduce. It is empty for every ordinary problem.
    """

    ref_off: int | None
    our_off: int | None
    kind: str
    note: str
    proven: bool = False
    label: str = ""


@dataclass(frozen=True)
class MaskBuild:
    """Masks and problems for one aligned function pair."""

    masks: tuple[Mask, ...]
    problems: tuple[MaskProblem, ...]


def relocations(image: compare.Image) -> dict[int, int]:
    """Map each HIGHLOW relocation location VA to the absolute VA stored there.

    The key is ``image_base + RVA`` so it can be compared with a decoded
    operand address directly. Non-HIGHLOW entries are skipped; actionable ones
    are recorded in :data:`RELOCATION_WARNINGS`.
    """
    result: dict[int, int] = {}
    pe = image.pe
    if pe is None:
        return result

    for block in getattr(pe, "DIRECTORY_ENTRY_BASERELOC", []):
        for entry in getattr(block, "entries", ()):
            if entry.type == _ABSOLUTE:
                continue
            if entry.type != _HIGHLOW:
                RELOCATION_WARNINGS.append(
                    f"{image.path}: unsupported relocation type {entry.type} "
                    f"at RVA 0x{entry.rva:X}"
                )
                continue
            offset = compare._rva_to_offset(image, entry.rva)
            if offset is None or offset + 4 > len(image.data):
                RELOCATION_WARNINGS.append(
                    f"{image.path}: relocation RVA 0x{entry.rva:X} is not mapped"
                )
                continue
            value = struct.unpack_from("<I", image.data, offset)[0]
            result[image.image_base + entry.rva] = value
    return result


def _mapped(image: compare.Image, va: int) -> bool:
    if va < image.image_base:
        return False
    return compare._rva_to_offset(image, va - image.image_base) is not None


def relocation_coverage(image: compare.Image, entries: dict[int, int]) -> str:
    """Report how many stored relocation targets land in a mapped section.

    ``none`` also covers an empty table and a table whose every entry is
    invalid, which is how the caller decides whether the table proves anything.
    """
    if not entries:
        return "none"
    valid = sum(1 for value in entries.values() if _mapped(image, value))
    if valid == len(entries):
        return "full"
    if valid:
        return "partial"
    return "none"


def _text(value: object) -> str:
    if isinstance(value, bytes):
        return value.decode("latin-1")
    return "" if value is None else str(value)


def imports(image: compare.Image) -> dict[int, str]:
    """Map each IAT slot VA to ``<dll>!<name>`` or ``<dll>!#<ordinal>``."""
    result: dict[int, str] = {}
    pe = image.pe
    if pe is None:
        return result

    for entry in getattr(pe, "DIRECTORY_ENTRY_IMPORT", []):
        dll = _text(getattr(entry, "dll", b""))
        for imp in getattr(entry, "imports", ()):
            address = getattr(imp, "address", 0)
            if not address:
                continue
            name = getattr(imp, "name", None)
            if name:
                key = f"{dll}!{_text(name)}"
            elif getattr(imp, "ordinal", None) is not None:
                key = f"{dll}!#{imp.ordinal}"
            else:
                continue
            result[address] = key
    return result


def ref_imports(
    image: compare.Image, companion: compare.Image | None = None
) -> dict[int, str]:
    """Map the ref IAT slots to import names, with a same-module fallback.

    The recovered originals of the four 2019 modules are StarForce-packed: the
    import directory is a stub (``OriginalFirstThunk`` zeroed, 8-byte-thunk
    arrays) and the IAT holds loader-filled addresses, so :func:`imports` on
    the image itself names nothing.

    The unpacked 2019 copy of the same module keeps the module's real import
    table at the same RVAs.  Rebased onto the ref image's base it names the
    slots; the gate's own IAT proof then compares ``<dll>!<name>`` on both
    sides.  Without a companion, or when the image already names its slots,
    nothing is added.
    """
    named = imports(image)
    if named or companion is None:
        return named
    shift = image.image_base - companion.image_base
    return {address + shift: name for address, name in imports(companion).items()}


def _width(operand: disasm.Operand) -> int:
    if operand.kind == "imm":
        return operand.imm_size
    if operand.kind == "mem":
        return operand.disp_size
    return 0


def _value_offset(operand: disasm.Operand) -> int:
    if operand.kind == "imm":
        return operand.imm_offset
    return operand.disp_offset


def _in_ranges(value: int, ranges: list[tuple[int, int]]) -> bool:
    return any(start <= value < end for start, end in ranges)


def _memory_form(insn: disasm.Insn, operand: disasm.Operand) -> str:
    """Return ``mem:b<0|1>i<0|1>s<scale>`` for a memory operand, else ``""``."""
    parts = disasm.instruction_shape(insn).split("|")
    position = operand.index + 1
    if position >= len(parts):
        return ""
    form = parts[position]
    return form if form.startswith("mem:") else ""


def _is_absolute_memory(form: str) -> bool:
    """True for a memory operand with neither base nor index register."""
    return "b0i0" in form


def _is_indexed_table(form: str) -> bool:
    """True for the ``[reg*scale + disp32]`` form used by jump tables.

    A base register disqualifies the operand: ``[base + disp32]`` is an
    ordinary field access, and ``[base + index*scale + disp32]`` needs its base
    proven before it can be a table.
    """
    return "b0i1" in form


def _target(
    value: int,
    func_starts: set[int],
    import_map: dict[int, str],
    *,
    pair_addr: int | None = None,
    digest: str = "",
    default_kind: str = "data",
) -> Target:
    if value in import_map:
        return Target("import", value, name=import_map[value], pair_addr=pair_addr)
    if value in func_starts:
        return Target("function", value, pair_addr=pair_addr, digest=digest)
    return Target(default_kind, value, pair_addr=pair_addr, digest=digest)


def _import_key(name: str) -> tuple[str, str] | None:
    """Split ``dll!name`` into a case-folded DLL and an exact entry name."""
    dll, separator, entry = name.partition("!")
    if not separator:
        return None
    return dll.casefold(), entry


def _same_import(left: str, right: str) -> bool:
    """``dll!name`` equality: case-insensitive DLL, exact name/ordinal.

    The patch and our build spell the DLL differently often enough that the
    DLL name is compared case-insensitively; the entry name and an ordinal
    (``#7``) are identity, so they are compared exactly.
    """
    left_key = _import_key(left)
    right_key = _import_key(right)
    return left_key is not None and left_key == right_key


def _witness_proof(
    witness,
    ref_body: bytes | None,
    ref_addr: int,
    ref_insns: list[disasm.Insn],
    off: int,
) -> _WitnessProof | None:
    """Ask the witness whether the recovered operand at *off* is an address."""
    if witness is None or ref_body is None:
        return None
    proof = witness.operand(ref_addr, ref_body, ref_insns, off)
    # ``table`` is the W3 claim of the design doc; no shipped witness makes it
    # yet, so a caller can supply one in tests without a protocol change.
    if proof is None or getattr(proof, "kind", "") not in (
        "address",
        "iat",
        "table",
    ):
        return None
    return proof


def _witness_table_mask(
    proof: _WitnessProof,
    table_compare: Callable[[int, int], tuple[bool, str]] | None,
    *,
    ref_off: int,
    our_off: int,
    ref_value: int,
    our_value: int,
) -> tuple[Mask | None, str]:
    """Try the W3 table rule before the content rule.

    ``table_compare(ref_table, our_table)`` returns ``(verified, evidence)``:
    ``True`` means every compared entry is an in-image code address on both
    sides and pairs entry by entry, and the evidence names the entry count.
    A ``False`` result is returned with its evidence so the caller can tell an
    ordinary array (``not-a-table``) from a table-like run that did not pair
    (``mismatch``/``ambiguous``); the latter must not fall back to the access
    window.
    """
    if table_compare is None or proof.kind == "iat":
        return None, ""
    verified, evidence = table_compare(ref_value, our_value)
    if not verified:
        return None, evidence
    return (
        Mask(
            ref_off,
            our_off,
            4,
            "data",
            Target("data", ref_value),
            Target("data", our_value),
            "verified",
            f"{proof.evidence}; {evidence}",
            "witness",
            "data-table",
            getattr(proof, "patch_va", 0),
        ),
        evidence,
    )


def _witness_resolve(
    proof: _WitnessProof,
    *,
    ref_off: int,
    our_off: int,
    ref_value: int,
    our_value: int,
    access_size: int,
    ref_imports: dict[int, str],
    our_imports: dict[int, str],
    data_compare: WitnessCompare | None,
    table_compare: Callable[[int, int], tuple[bool, str]] | None,
) -> tuple[Mask | None, MaskProblem | None]:
    """Resolve a witness-proven operand: table (W3), then import/content.

    A table-like run whose entries did not pair (``mismatch``/``ambiguous``)
    is not retried as raw data: the access window could otherwise verify a
    table whose entries disagree, or turn two valid image addresses into a
    false content mismatch. An ordinary array (``not-a-table``) and a missing
    comparator fall through to the W2/content resolution, so a row keeps the
    diagnosis it had before W3. A witness that explicitly claims ``table`` is
    different: only an entry-by-entry proof can resolve it, so a failed proof
    abstains instead of letting the content rule answer for it.
    """
    table, table_evidence = _witness_table_mask(
        proof,
        table_compare,
        ref_off=ref_off,
        our_off=our_off,
        ref_value=ref_value,
        our_value=our_value,
    )
    if table is not None:
        return table, None
    if proof.kind == "table":
        return None, None
    table_refused = table_evidence.lower().startswith(
        ("mismatch", "ambiguous")
    )
    return _witness_mask(
        proof,
        ref_off=ref_off,
        our_off=our_off,
        ref_value=ref_value,
        our_value=our_value,
        access_size=access_size,
        allow_window=not table_refused,
        ref_imports=ref_imports,
        our_imports=our_imports,
        data_compare=data_compare,
    )


def _witness_mask(
    proof: _WitnessProof,
    *,
    ref_off: int,
    our_off: int,
    ref_value: int,
    our_value: int,
    access_size: int,
    allow_window: bool = True,
    ref_imports: dict[int, str],
    our_imports: dict[int, str],
    data_compare: WitnessCompare | None,
) -> tuple[Mask | None, MaskProblem | None]:
    """Resolve a witness-proven operand through import or data evidence.

    Only the proof (``kind``), the patch-side target (``patch_va``) and, for an
    import, the patch's ``name`` are used. The data comparator receives
    ``(ref_value, our_value, access_size, patch_va)`` and applies the
    staticness witness first (W5): when the recovered dword at the target
    equals the patch's file dword there, the value is compile-time static, so
    an equal our-side dword verifies the mask (``same-static``, label
    ``static-witness``) and an unequal one is a proven difference
    (``static-differs``, ``static-mismatch``). Otherwise it runs the strict
    ``S`` rule: both sides are compared at the our-side dump's known extent,
    and only a ``same`` result verifies the mask. When that comparison cannot
    prove the extent and ``allow_window`` is set, the comparator may return
    ``same-window`` (the accessed bytes at ``access_size`` are equal) or
    ``window-differs`` (they are not); a zero access size tells it the window
    is not offered.

    The static dword is never offered for a table-like run whose entries did
    not pair: ``allow_window`` guards both the W record and W5, so such a run
    is compared only over its strict extent. Patch content is never a compared
    value; ``patch_va`` only classifies staticness.
    """
    if proof.kind == "iat":
        patch_name = proof.name
        ref_name = ref_imports.get(ref_value)
        our_name = our_imports.get(our_value)
        # Two named sides that agree are the proof: the operand holds the same
        # import. Before ``funcmatch/8`` the packed recovered modules never had
        # a ref name, so only the witness could supply one; the unpacked
        # counterpart's table makes the comparison two-sided. A witness name
        # keeps its own branch below so witness-assisted rows stay tagged.
        if (
            patch_name is None
            and ref_name is not None
            and our_name is not None
            and _same_import(ref_name, our_name)
        ):
            return (
                Mask(
                    ref_off,
                    our_off,
                    4,
                    "iat",
                    Target("import", ref_value, name=ref_name),
                    Target("import", our_value, name=our_name),
                    "verified",
                    f"{proof.evidence}; iat {our_name}",
                    "direct",
                ),
                None,
            )
        # W2's proof is the patch name against our import table. The
        # recovered image may have no import table at all (ENGINE's dump has
        # none), so a missing ref name is not a disagreement; a ref name that
        # exists must still agree, or the mask would hide a real difference.
        if (
            patch_name
            and our_name is not None
            and _same_import(patch_name, our_name)
            and (ref_name is None or _same_import(patch_name, ref_name))
        ):
            return (
                Mask(
                    ref_off,
                    our_off,
                    4,
                    "iat",
                    Target("import", ref_value, name=ref_name or ""),
                    Target("import", our_value, name=our_name),
                    "verified",
                    f"{proof.evidence}; iat {our_name}",
                    "witness",
                ),
                None,
            )
        return None, MaskProblem(
            ref_off,
            our_off,
            "iat-mismatch",
            f"{proof.evidence}; import {patch_name or 'none'} vs "
            f"ref {ref_name or 'none'} / our {our_name or 'none'}",
            True,
        )

    if data_compare is None:
        return None, MaskProblem(
            ref_off,
            our_off,
            "data-uncertain",
            f"{proof.evidence}; data reference without a content comparison",
            False,
        )
    status, detail = data_compare(
        ref_value,
        our_value,
        access_size if allow_window else 0,
        getattr(proof, "patch_va", 0) if allow_window else 0,
    )
    if status == "same-static":
        # W5: the recovered dword equals the patch's file dword (the value is
        # compile-time static) and ours reproduces it.
        return (
            Mask(
                ref_off,
                our_off,
                4,
                "data",
                Target("data", ref_value),
                Target("data", our_value),
                "verified",
                f"{proof.evidence}; data static ref=patch {detail}",
                "witness",
                "static-witness",
                getattr(proof, "patch_va", 0),
            ),
            None,
        )
    if status == "same":
        # The full known extent is equal: the strict S evidence class.
        return (
            Mask(
                ref_off,
                our_off,
                4,
                "data",
                Target("data", ref_value, digest=detail),
                Target("data", our_value, digest=detail),
                "verified",
                f"{proof.evidence}; data digest {detail}",
                "witness",
                "data-sig",
                getattr(proof, "patch_va", 0),
            ),
            None,
        )
    if status == "same-window":
        # The extent is unproven; the bytes the instruction accesses are equal.
        # ``detail`` is the access width (e.g. ``4B``) from the comparator.
        return (
            Mask(
                ref_off,
                our_off,
                4,
                "data",
                Target("data", ref_value),
                Target("data", our_value),
                "verified",
                f"{proof.evidence}; data-window {detail}",
                "witness",
                "data-window",
                getattr(proof, "patch_va", 0),
            ),
            None,
        )
    if status == "static-differs":
        # W5: the value is provably static and ours does not reproduce it, so
        # this is a real data gap, not an uncertain runtime value.
        return None, MaskProblem(
            ref_off,
            our_off,
            "data-mismatch",
            f"{proof.evidence}; data static mismatch: {detail}",
            True,
            "static-mismatch",
        )
    if status in ("differs", "window-differs"):
        note = (
            f"{proof.evidence}; data content differs: "
            f"0x{ref_value:X} vs 0x{our_value:X}"
            if status == "differs"
            else f"{proof.evidence}; data-window {detail} differs: "
            f"0x{ref_value:X} vs 0x{our_value:X}"
        )
        return None, MaskProblem(
            ref_off,
            our_off,
            "data-mismatch",
            note,
            True,
        )
    # Unproven or unmapped content is missing evidence, not a mismatch: the
    # row stays DIFF and never becomes SEMANTIC through a witness guess.
    reason = f": {detail}" if detail else ""
    return None, MaskProblem(
        ref_off,
        our_off,
        "data-uncertain",
        f"{proof.evidence}; data content unproven ({status}{reason}): "
        f"0x{ref_value:X} vs 0x{our_value:X}",
        False,
    )


def _relocation_mask(
    *,
    ref_off: int,
    our_off: int,
    ref_value: int,
    our_value: int,
    ref_loc: int,
    our_loc: int,
    ref_base: int,
    our_base: int,
    ref_func_starts: set[int],
    our_func_starts: set[int],
    ref_imports: dict[int, str],
    our_imports: dict[int, str],
    our_to_ref: dict[int, int],
    data_compare: Callable[[int, int], tuple[str, str]] | None,
    ref_range: tuple[int, int],
    our_range: tuple[int, int],
) -> tuple[Mask | None, MaskProblem | None]:
    """Resolve a relocation present on both sides into a mask or a problem."""
    evidence = f"reloc 0x{ref_loc - ref_base:X}/0x{our_loc - our_base:X}"
    our_pair = our_to_ref.get(our_value)

    if ref_value in ref_func_starts or our_value in our_func_starts:
        if (
            ref_value in ref_func_starts
            and our_value in our_func_starts
            and our_pair == ref_value
        ):
            return (
                Mask(
                    ref_off,
                    our_off,
                    4,
                    "reloc",
                    _target(ref_value, ref_func_starts, ref_imports,
                            pair_addr=our_value),
                    _target(our_value, our_func_starts, our_imports,
                            pair_addr=our_pair),
                    "verified",
                    f"{evidence}; function pair 0x{ref_value:X}=0x{our_value:X}",
                ),
                None,
            )
        return None, MaskProblem(
            ref_off,
            our_off,
            "reloc-target",
            f"{evidence}; function targets do not pair: "
            f"0x{ref_value:X} vs 0x{our_value:X}",
            True,
        )

    # A relocation to an interior address of the same paired function at the
    # same offset is the same local destination (SEH handler pointers and
    # other self-references). This mirrors the call/jmp local-target rule.
    if (
        ref_range[0] <= ref_value < ref_range[1]
        and our_range[0] <= our_value < our_range[1]
        and ref_value - ref_range[0] == our_value - our_range[0]
    ):
        return (
            Mask(
                ref_off,
                our_off,
                4,
                "reloc",
                Target("address", ref_value),
                Target("address", our_value),
                "verified",
                f"{evidence}; local target off 0x{ref_value - ref_range[0]:X}",
            ),
            None,
        )

    if ref_value in ref_imports or our_value in our_imports:
        ref_name = ref_imports.get(ref_value)
        our_name = our_imports.get(our_value)
        if (
            ref_name is not None
            and our_name is not None
            and _same_import(ref_name, our_name)
        ):
            return (
                Mask(
                    ref_off,
                    our_off,
                    4,
                    "reloc",
                    _target(ref_value, ref_func_starts, ref_imports),
                    _target(our_value, our_func_starts, our_imports),
                    "verified",
                    f"{evidence}; import {ref_name}",
                ),
                None,
            )
        return None, MaskProblem(
            ref_off,
            our_off,
            "reloc-target",
            f"{evidence}; import targets differ: {ref_name} vs {our_name}",
            True,
        )

    if data_compare is not None:
        status, detail = data_compare(ref_value, our_value)
        if status == "same":
            digest = detail
            return (
                Mask(
                    ref_off,
                    our_off,
                    4,
                    "reloc",
                    _target(ref_value, ref_func_starts, ref_imports,
                            digest=digest),
                    _target(our_value, our_func_starts, our_imports,
                            digest=digest),
                    "verified",
                    f"{evidence}; data digest {digest}",
                ),
                None,
            )
        if status == "differs":
            return None, MaskProblem(
                ref_off,
                our_off,
                "reloc-target",
                f"{evidence}; data content differs: "
                f"0x{ref_value:X} vs 0x{our_value:X}",
                True,
            )
        # Unproven or unmapped data is missing evidence, not a demonstrated
        # mismatch: it must stay DIFF and never become SEMANTIC. This holds even
        # when both sides store the same address: identical bytes at the same
        # VA do not prove equal content in two different images.
        kind = "data-uncertain" if status == "unproven" else "reloc-unresolved"
        note = (
            f"{evidence}; data content unproven: {detail}"
            if status == "unproven"
            else f"{evidence}; target not mapped: "
            f"0x{ref_value:X} vs 0x{our_value:X}"
        )
        return None, MaskProblem(ref_off, our_off, kind, note, False)

    # An unequal target without a content comparator is missing evidence, not a
    # proven difference.
    return None, MaskProblem(
        ref_off,
        our_off,
        "data-uncertain",
        f"{evidence}; data target not compared: "
        f"0x{ref_value:X} vs 0x{our_value:X}",
        False,
    )


def _call_mask(
    *,
    insn: disasm.Insn,
    ref_off: int,
    our_off: int,
    ref_target_addr: int,
    our_target_addr: int,
    ref_func_starts: set[int],
    our_func_starts: set[int],
    ref_imports: dict[int, str],
    our_imports: dict[int, str],
    our_to_ref: dict[int, int],
    ref_range: tuple[int, int],
    our_range: tuple[int, int],
) -> Mask:
    """Build a direct call/jmp mask; unpaired targets stay uncertain."""
    kind = insn.mnemonic
    ref_name = ref_imports.get(ref_target_addr)
    our_name = our_imports.get(our_target_addr)
    our_pair = our_to_ref.get(our_target_addr)

    if (
        ref_target_addr in ref_func_starts
        and our_target_addr in our_func_starts
        and our_pair == ref_target_addr
    ):
        confidence = "verified"
        evidence = (
            f"{kind} function pair "
            f"0x{ref_target_addr:X}=0x{our_target_addr:X}"
        )
        ref_pair: int | None = our_target_addr
    elif ref_name is not None and ref_name == our_name:
        confidence = "verified"
        evidence = f"{kind} import {ref_name}"
        ref_pair = None
    elif (
        ref_range[0] <= ref_target_addr < ref_range[1]
        and our_range[0] <= our_target_addr < our_range[1]
        and ref_target_addr - ref_range[0]
        == our_target_addr - our_range[0]
    ):
        # A branch to the same function-relative offset is the same local
        # destination even when the target is an interior code fragment (a
        # switch arm or a shared tail) rather than a function start.
        confidence = "verified"
        evidence = (
            f"{kind} local target off 0x{ref_target_addr - ref_range[0]:X}"
        )
        ref_pair = None
    else:
        confidence = "uncertain"
        evidence = (
            f"{kind} target unpaired "
            f"0x{ref_target_addr:X} vs 0x{our_target_addr:X}"
        )
        ref_pair = None

    return Mask(
        ref_off,
        our_off,
        4,
        kind,
        _target(
            ref_target_addr, ref_func_starts, ref_imports, pair_addr=ref_pair,
            default_kind="address",
        ),
        _target(
            our_target_addr, our_func_starts, our_imports,
            pair_addr=our_pair, default_kind="address",
        ),
        confidence,
        evidence,
    )


def build_masks(
    ref_insns: list[disasm.Insn],
    our_insns: list[disasm.Insn],
    *,
    ref_relocs: dict[int, int],
    our_relocs: dict[int, int],
    ref_imports: dict[int, str],
    our_imports: dict[int, str],
    ref_base: int,
    our_base: int,
    ref_func_starts: set[int],
    our_func_starts: set[int],
    our_to_ref: dict[int, int],
    data_compare: Callable[[int, int], tuple[str, str]] | None = None,
    ref_ranges: list[tuple[int, int]] = (),
    our_ranges: list[tuple[int, int]] = (),
    jump_table_compare: Callable[[int, int], tuple[bool, str]] | None = None,
    ref_body_addr: int | None = None,
    our_body_addr: int | None = None,
    ref_body_size: int | None = None,
    our_body_size: int | None = None,
    witness=None,
    ref_body: bytes | None = None,
    witness_ref_insns: list[disasm.Insn] | None = None,
    witness_data_compare: WitnessCompare | None = None,
    witness_table_compare: Callable[[int, int], tuple[bool, str]] | None = None,
) -> MaskBuild:
    """Mask address-bearing operand pairs that both sides can prove equal.

    Masks are emitted in ``ref_off`` then ``our_off`` order. Offsets are
    body-relative byte offsets. ``ref_body_addr``/``ref_body_size`` (and the
    our-side pair) are the authoritative function extent when decode skipped an
    inline data range; without them the first decoded instruction and the sum
    of instruction sizes are used, which is correct only for a gapless body.

    ``jump_table_compare(ref_table_va, our_table_va)`` returns
    ``(verified, evidence)``. ``True`` marks the mask ``verified`` and uses the
    evidence verbatim. A ``False`` result whose evidence begins with
    ``"mismatch"`` (case-insensitive) records a ``jump-table-mismatch``
    problem; any other ``False`` records an ``uncertain`` mask because the
    caller could not prove the table extent. Without the callback a mapped
    indexed base is an ``uncertain`` mask, never a silent skip.

    ``witness`` is the optional 2019 patch witness (an object with
    ``operand(ref_addr, ref_body, ref_insns, off)``); *ref_body* is the
    recovered body it hashes for the masked-identity check.
    ``witness_ref_insns`` is the instruction stream the witness should hash.
    The caller passes a gapless decode when the mask decode skipped inline
    data: the patch index is gapless, so a shape key built from a body with
    skipped ranges could never match. It is used only for identity/location;
    mask pairing still uses ``ref_insns``.
    ``witness_data_compare`` is the content comparator used for a
    witness-proven data operand: it receives ``(ref_addr, our_addr,
    access_size, patch_va)``. It applies the W5 staticness witness first when
    ``patch_va`` is nonzero (recovered dword == patch file dword means the
    value is static), then the strict ``S`` rule at the full known extent;
    when that extent is unproven it may return ``same-window`` (the bytes at
    the access width are equal) under the accepted 2019 access-window
    amendment, or ``window-differs``. Without it a witness-proven data operand
    stays ``data-uncertain``; the direct ``data_compare`` rule deliberately
    never uses the access window or the patch dword, because it is not scoped
    to a witness-proven address operand.

    ``witness_table_compare`` is the W3 proof: ``(verified, evidence)`` for a
    target that is a run of in-image dwords whose entries pair through
    ``our_to_ref``. It is tried before the content rule; a failed proof falls
    through to it and never emits a mask by itself.
    """
    if not ref_insns or not our_insns:
        return MaskBuild((), ())

    ref_start = (
        ref_body_addr if ref_body_addr is not None else ref_insns[0].addr
    )
    our_start = (
        our_body_addr if our_body_addr is not None else our_insns[0].addr
    )
    ref_end = (
        ref_start + ref_body_size
        if ref_body_size is not None
        else ref_start + sum(insn.size for insn in ref_insns)
    )
    our_end = (
        our_start + our_body_size
        if our_body_size is not None
        else our_start + sum(insn.size for insn in our_insns)
    )
    masks: list[Mask] = []
    problems: list[MaskProblem] = []
    witness_insns = (
        ref_insns if witness_ref_insns is None else witness_ref_insns
    )

    for left, right in disasm.pair_instructions(ref_insns, our_insns).pairs:
        for left_operand, right_operand in zip(left.operands, right.operands):
            if left_operand.kind != right_operand.kind:
                continue
            width = _width(left_operand)
            if width != 4 or _width(right_operand) != 4:
                continue
            # The 2019 access-window amendment compares the bytes the
            # instruction accesses at the target. Both instructions pair by
            # shape and size, so their access widths agree; a disagreement is
            # unknown and must not be guessed.
            access_size = (
                left_operand.size
                if left_operand.size == right_operand.size
                else 0
            )

            ref_loc = left.addr + _value_offset(left_operand)
            our_loc = right.addr + _value_offset(right_operand)
            ref_off = ref_loc - ref_start
            our_off = our_loc - our_start

            # 1. Base relocation. The table is authoritative only when both
            # sides carry the entry at the same operand.
            if ref_loc in ref_relocs or our_loc in our_relocs:
                if ref_loc not in ref_relocs or our_loc not in our_relocs:
                    # The 2019 witness can supply the missing address-bearing
                    # evidence: the patch body is masked-identical, so the
                    # same field is an operand there. The content comparison
                    # below is still ref-vs-our, never patch-vs-anything.
                    mask: Mask | None = None
                    problem: MaskProblem | None = None
                    proof = _witness_proof(
                        witness, ref_body, ref_start, witness_insns, ref_off
                    )
                    if proof is not None:
                        ref_value = (
                            ref_relocs[ref_loc]
                            if ref_loc in ref_relocs
                            else left_operand.value
                        )
                        our_value = (
                            our_relocs[our_loc]
                            if our_loc in our_relocs
                            else right_operand.value
                        )
                        if ref_value is not None and our_value is not None:
                            mask, problem = _witness_resolve(
                                proof,
                                ref_off=ref_off,
                                our_off=our_off,
                                ref_value=ref_value,
                                our_value=our_value,
                                access_size=access_size,
                                ref_imports=ref_imports,
                                our_imports=our_imports,
                                data_compare=witness_data_compare,
                                table_compare=witness_table_compare,
                            )
                    if mask is not None:
                        masks.append(mask)
                    elif problem is not None:
                        problems.append(problem)
                    else:
                        # A one-sided relocation entry is what a memory-dumped
                        # ref image looks like: the loader applied the entry,
                        # so only our build still carries it. An IAT target
                        # that names the same import on both sides is direct
                        # evidence and does not need the missing entry.
                        ref_target = ref_relocs.get(ref_loc, left_operand.value)
                        our_target = our_relocs.get(our_loc, right_operand.value)
                        ref_name = (
                            None
                            if ref_target is None
                            else ref_imports.get(ref_target)
                        )
                        our_name = (
                            None
                            if our_target is None
                            else our_imports.get(our_target)
                        )
                        if (
                            ref_name is not None
                            and our_name is not None
                            and _same_import(ref_name, our_name)
                        ):
                            masks.append(
                                Mask(
                                    ref_off,
                                    our_off,
                                    4,
                                    "iat",
                                    Target("import", ref_target, name=ref_name),
                                    Target("import", our_target, name=our_name),
                                    "verified",
                                    f"iat {ref_name}; one-sided relocation",
                                )
                            )
                            continue
                        side = "ref" if ref_loc in ref_relocs else "our"
                        problems.append(
                            MaskProblem(
                                ref_off if ref_loc in ref_relocs else None,
                                our_off if our_loc in our_relocs else None,
                                "reloc-one-sided",
                                f"{side} has a relocation at "
                                f"0x{ref_loc if side == 'ref' else our_loc:X}",
                            )
                        )
                else:
                    mask, problem = _relocation_mask(
                        ref_off=ref_off,
                        our_off=our_off,
                        ref_value=ref_relocs[ref_loc],
                        our_value=our_relocs[our_loc],
                        ref_loc=ref_loc,
                        our_loc=our_loc,
                        ref_base=ref_base,
                        our_base=our_base,
                        ref_func_starts=ref_func_starts,
                        our_func_starts=our_func_starts,
                        ref_imports=ref_imports,
                        our_imports=our_imports,
                        our_to_ref=our_to_ref,
                        data_compare=data_compare,
                        ref_range=(ref_start, ref_end),
                        our_range=(our_start, our_end),
                    )
                    if mask is not None:
                        masks.append(mask)
                    if problem is not None:
                        problems.append(problem)
                continue

            ref_value = left_operand.value
            our_value = right_operand.value
            if ref_value is None or our_value is None:
                continue

            # 2. Direct call/jmp: the instruction semantics prove the operand
            # is an address. The target pair is the evidence.
            if left_operand.kind == "imm" and left.mnemonic in ("call", "jmp"):
                masks.append(
                    _call_mask(
                        insn=left,
                        ref_off=ref_off,
                        our_off=our_off,
                        ref_target_addr=ref_value,
                        our_target_addr=our_value,
                        ref_func_starts=ref_func_starts,
                        our_func_starts=our_func_starts,
                        ref_imports=ref_imports,
                        our_imports=our_imports,
                        our_to_ref=our_to_ref,
                        ref_range=(ref_start, ref_end),
                        our_range=(our_start, our_end),
                    )
                )
                continue

            # 3. IAT: only an address-bearing operand can point at a slot.
            mem_form = (
                _memory_form(left, left_operand)
                if left_operand.kind == "mem"
                else ""
            )
            address_bearing = left_operand.kind == "imm" or _is_absolute_memory(
                mem_form
            )
            if address_bearing:
                ref_import = ref_imports.get(ref_value)
                our_import = our_imports.get(our_value)
                if ref_import is not None and our_import is not None:
                    if _same_import(ref_import, our_import):
                        masks.append(
                            Mask(
                                ref_off,
                                our_off,
                                4,
                                "iat",
                                Target("import", ref_value, name=ref_import),
                                Target("import", our_value, name=our_import),
                                "verified",
                                f"iat {ref_import}",
                            )
                        )
                    else:
                        problems.append(
                            MaskProblem(
                                ref_off,
                                our_off,
                                "iat-mismatch",
                                f"{ref_import} vs {our_import}",
                                True,
                            )
                        )
                    continue

            # 4. Absolute memory reference into a mapped data range. Content
            # must be proven by the caller, not guessed from the address.
            if _is_absolute_memory(mem_form):
                ref_data = _in_ranges(ref_value, ref_ranges)
                our_data = _in_ranges(our_value, our_ranges)
                if ref_data and our_data:
                    if data_compare is None:
                        problems.append(
                            MaskProblem(
                                ref_off,
                                our_off,
                                "data-uncertain",
                                "data reference without a content comparison",
                            )
                        )
                    else:
                        status, detail = data_compare(ref_value, our_value)
                        if status == "same":
                            digest = detail
                            masks.append(
                                Mask(
                                    ref_off,
                                    our_off,
                                    4,
                                    "data",
                                    Target("data", ref_value, digest=digest),
                                    Target("data", our_value, digest=digest),
                                    "verified",
                                    f"data digest {digest}",
                                )
                            )
                        elif status == "differs":
                            problems.append(
                                MaskProblem(
                                    ref_off,
                                    our_off,
                                    "data-mismatch",
                                    f"data content differs: "
                                    f"0x{ref_value:X} vs 0x{our_value:X}",
                                    True,
                                )
                            )
                        else:
                            problems.append(
                                MaskProblem(
                                    ref_off,
                                    our_off,
                                    "data-uncertain",
                                    f"data content unproven ({status}): "
                                    f"0x{ref_value:X} vs 0x{our_value:X}",
                                    False,
                                )
                            )
                elif ref_data or our_data:
                    # One side's data ranges know the target, the other's do
                    # not. The witness can prove the operand is still an
                    # address; the ref-vs-our content comparison then decides.
                    mask = None
                    problem = None
                    proof = _witness_proof(
                        witness, ref_body, ref_start, witness_insns, ref_off
                    )
                    if proof is not None:
                        mask, problem = _witness_resolve(
                            proof,
                            ref_off=ref_off,
                            our_off=our_off,
                            ref_value=ref_value,
                            our_value=our_value,
                            access_size=access_size,
                            ref_imports=ref_imports,
                            our_imports=our_imports,
                            data_compare=witness_data_compare,
                            table_compare=witness_table_compare,
                        )
                    if mask is not None:
                        masks.append(mask)
                    elif problem is not None:
                        problems.append(problem)
                    else:
                        problems.append(
                            MaskProblem(
                                ref_off,
                                our_off,
                                "data-mismatch",
                                "data reference on one side only",
                                False,
                            )
                        )
                elif ref_value != our_value:
                    # Neither side classifies the target as data, but the
                    # witness can still prove the operand is an address (the
                    # ENGINE shape: its recovered image declares few globals).
                    # An equal operand needs no mask, so it is left alone.
                    mask = None
                    problem = None
                    proof = _witness_proof(
                        witness, ref_body, ref_start, witness_insns, ref_off
                    )
                    if proof is not None:
                        mask, problem = _witness_resolve(
                            proof,
                            ref_off=ref_off,
                            our_off=our_off,
                            ref_value=ref_value,
                            our_value=our_value,
                            access_size=access_size,
                            ref_imports=ref_imports,
                            our_imports=our_imports,
                            data_compare=witness_data_compare,
                            table_compare=witness_table_compare,
                        )
                    if mask is not None:
                        masks.append(mask)
                    elif problem is not None:
                        problems.append(problem)
                continue

            # 5. Jump table: an indexed operand is a candidate table only when
            # its displacement could be an image address. `[reg*4 + 4]` is an
            # array index, not a table; a mapped but unclassified base is still
            # a candidate and must be compared or reported uncertain.
            if _is_indexed_table(mem_form):
                if ref_value < ref_base and our_value < our_base:
                    continue
                if jump_table_compare is None:
                    masks.append(
                        Mask(
                            ref_off,
                            our_off,
                            4,
                            "jump-table",
                            Target("jump-table", ref_value),
                            Target("jump-table", our_value),
                            "uncertain",
                            "table base not compared",
                        )
                    )
                    continue
                same, evidence = jump_table_compare(ref_value, our_value)
                if evidence.lower().startswith("not-a-table"):
                    continue
                if same:
                    masks.append(
                        Mask(
                            ref_off,
                            our_off,
                            4,
                            "jump-table",
                            Target("jump-table", ref_value),
                            Target("jump-table", our_value),
                            "verified",
                            evidence,
                        )
                    )
                elif evidence.lower().startswith("mismatch"):
                    problems.append(
                        MaskProblem(
                            ref_off,
                            our_off,
                            "jump-table-mismatch",
                            evidence,
                            True,
                        )
                    )
                else:
                    masks.append(
                        Mask(
                            ref_off,
                            our_off,
                            4,
                            "jump-table",
                            Target("jump-table", ref_value),
                            Target("jump-table", our_value),
                            "uncertain",
                            evidence,
                        )
                    )
                continue

            # 6. Everything else stays byte-compared; a plain imm32 is not an
            # address without a relocation or an xref. A witness can prove it
            # is one, but only when the bytes differ: an equal operand needs no
            # mask, and asking would turn a byte-equal row into an uncertain
            # problem.
            if ref_value == our_value:
                continue
            proof = _witness_proof(
                witness, ref_body, ref_start, ref_insns, ref_off
            )
            if proof is None:
                continue
            mask, problem = _witness_resolve(
                proof,
                ref_off=ref_off,
                our_off=our_off,
                ref_value=ref_value,
                our_value=our_value,
                access_size=access_size,
                ref_imports=ref_imports,
                our_imports=our_imports,
                data_compare=witness_data_compare,
                table_compare=witness_table_compare,
            )
            if mask is not None:
                masks.append(mask)
            elif problem is not None:
                problems.append(problem)

    masks.sort(key=lambda mask: (mask.ref_off, mask.our_off))
    problems.sort(
        key=lambda problem: (
            problem.ref_off is None,
            problem.ref_off if problem.ref_off is not None else 0,
            problem.our_off is None,
            problem.our_off if problem.our_off is not None else 0,
        )
    )
    return MaskBuild(tuple(masks), tuple(problems))
