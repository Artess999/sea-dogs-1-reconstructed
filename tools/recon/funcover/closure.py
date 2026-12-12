"""Class-level target closure over the level-1 (exact-body) pairs.

``coverage`` says a pair's body is byte-equal after address normalization; the
normalization masks branch immediates, IAT slots and absolute ``[disp32]``
operands, so it cannot see whether those addresses *correspond*. This module
checks that correspondence at class level and turns ``coverage`` into the lower
bound ``coverage_lower``:

- **branch** -- a target inside the pair's own function is internal and already
  carried by the exact key's relative-offset rule. A target inside another ref
  function resolves that function's class:
  - the target function is paired and the counterpart branch lands in a
    function of the same class -> ``branch:verified``;
  - it lands elsewhere -> ``branch:violation``;
  - the target function is known but has no pair -> ``branch:target-unpaired``;
  - no ref function contains the target -> ``branch:target-unknown``.
- **IAT slot** -- the same import name on both sides -> ``iat:verified``;
  a different name -> ``iat:violation``; one side unresolved ->
  ``iat:unverifiable``.
- **absolute data operand** -- both sides declaring a global of proven extent
  makes ``datasig`` compare the whole object (pointer words one level deep, by
  content); otherwise the accepted access window compares the bytes the
  instruction actually accesses. Equal -> ``data:verified``; a proven unequal
  ``bytes``/``string`` content of equal kind and size -> ``data:violation``;
  unproven or unresolved nested references, a kind/size asymmetry, an
  open/capped extent, a target absent from an image, an unreadable target, or
  an address reference with no access width and no declared extent ->
  ``data:unverifiable``.
- **undecodable body** -- a ref body that is missing or cannot be decoded
  yields ``body:undecodable``: the pair is kept and counted, never silently
  verified. This reason is part of the :class:`Closure` contract in addition to
  the branch/IAT/data reasons above.

A violation removes the pair; an unverifiable reference keeps it and is counted
per reason. The fixed point only removes pairs, so no verdict can *become* a
violation after the first round; what a removal exposes is a new unverifiable
target (the caller of a removed pair). ``cascade`` counts the pairs whose
verdict changed in an iteration after the first -- removed in round two or
later, or verified -> unverifiable -- while pairs that failed on the first pass
are reported through ``dropped`` alone.

Only level-1 pairs are accepted: a shape or order pair cannot verify a callee.
Every pair is evaluated separately rather than one per exact class, because the
class key masks external branch targets: two members of one class can call
different functions, so their verdicts are genuinely different.

``kept`` is the **closure-kept** set, and that is what ``coverage_lower``
measures: an ``unverifiable`` reference keeps its pair (ruling 3 is one such
reason). ``unverifiable`` records the survivors that are not fully verified, so
a caller can also form the strict reading (only pairs with no unverifiable
reference) without re-running the closure.

The target is x86-32 only, matching ``funcmatch``.
"""

from __future__ import annotations

import bisect
import sys
from dataclasses import dataclass, field
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from funcmatch import datasig, disasm, masks  # noqa: E402
from funcmatch.errors import DecodeError  # noqa: E402
from funcover.pairing import Pair  # noqa: E402

LEVEL_ONE = "exact"
#: One level of pointer indirection: a table's entries are compared by the
#: content of their targets, while a deeper pointer becomes an address-free
#: ``depth:truncated`` marker. Deeper recursion follows every relocated word
#: of an aggregate and is unbounded in practice on large modules.
DATA_DEPTH = 1
_BRANCH_PREFIXES = ("j", "loop")


@dataclass(frozen=True)
class Closure:
    """The surviving level-1 pairs and why the others went.

    ``kept`` holds the ref addresses that survived, sorted; ``dropped`` maps a
    removed ref address to its first violation reason; ``histogram`` counts
    every reference verdict of the final round by reason, including one
    ``body:undecodable`` for a pair whose body is missing or cannot be decoded;
    ``cascade`` is the number of pairs whose verdict changed after the first
    iteration; ``cascade_dropped`` holds the subset of ``dropped`` removed
    after the first iteration, so the report can split first-pass removals
    from cascade removals.

    ``unverifiable`` maps every surviving ref address that carries at least one
    unverifiable reference to its sorted reasons; a pair absent from it is
    fully verified (a pair with no reference at all is vacuously verified).
    The per-kind views are derived by the report over the code pairs, so a
    padding pair the closure kept cannot leak into a coverage-adjacent count.
    """

    kept: tuple[int, ...]
    dropped: dict[int, str]
    histogram: dict[str, int]
    cascade: int
    cascade_dropped: dict[int, str] = field(default_factory=dict)
    unverifiable: dict[int, tuple[str, ...]] = field(default_factory=dict)


@dataclass(frozen=True)
class _BranchRef:
    """One branch whose target is outside the pair's own body.

    ``counterpart_class`` is ``None`` when the counterpart's target resolves to
    no our function (or that function has no class); a resolved counterpart of
    a different class is a violation.
    """

    target_start: int | None
    target_class: str | None
    counterpart_class: str | None


@dataclass(frozen=True)
class _IatRef:
    """One absolute operand that resolves to an IAT slot on either side."""

    ref_name: str | None
    our_name: str | None


@dataclass(frozen=True)
class _DataRef:
    """One absolute data operand, compared by extent or access window."""

    readable: bool
    same: bool


@dataclass(frozen=True)
class _BodyRef:
    """A missing or undecodable ref body: nothing in it can be verified."""


class _Functions:
    """Address-range lookup over one side's function table.

    Function dumps may contain overlapping chunks, so the lookup keeps a
    prefix maximum of the ends and walks back only while an earlier range can
    still contain the address.
    """

    def __init__(self, funcs):
        ordered = sorted(funcs, key=lambda func: func.addr)
        self.starts = [func.addr for func in ordered]
        self.ends = [func.addr + max(0, func.size) for func in ordered]
        self.start_set = set(self.starts)
        prefix: list[int] = []
        best = 0
        for end in self.ends:
            best = max(best, end)
            prefix.append(best)
        self._prefix_end = prefix

    def containing(self, addr: int) -> int | None:
        position = bisect.bisect_right(self.starts, addr) - 1
        if position < 0 or self._prefix_end[position] <= addr:
            return None
        while position >= 0 and self._prefix_end[position] > addr:
            if addr < self.ends[position]:
                return self.starts[position]
            position -= 1
        return None


@dataclass
class _Side:
    """Everything one image contributes to a closure pass."""

    image: object
    funcs: _Functions
    relocs: dict[int, int]
    imports: dict[int, str]
    classes: dict[int, str]
    globals: dict[int, object]
    pointer_proof: frozenset[int]
    memo: dict
    bodies: dict[int, bytes]
    pair_key: object
    decoded: dict[int, tuple | None] = field(default_factory=dict)
    signatures: dict[int, object] = field(default_factory=dict)

    def instructions(self, addr: int) -> tuple | None:
        """Decode a body once.

        ``None`` means the body is missing or cannot be decoded, so no
        reference in it can be verified; an empty tuple is a zero-length body
        and carries no references at all.
        """
        if addr in self.decoded:
            return self.decoded[addr]
        body = self.bodies.get(addr)
        if body is None:
            decoded = None
        elif not body:
            decoded = ()
        else:
            try:
                decoded = tuple(disasm.decode_body(body, addr))
            except DecodeError:
                decoded = None
        self.decoded[addr] = decoded
        return decoded

    def signature(self, addr: int):
        """Sign a data object once per run; the evidence is run-constant."""
        cached = self.signatures.get(addr)
        if cached is not None:
            return cached
        cached = datasig.signature(
            self.image,
            addr,
            globals_by_addr=self.globals,
            pair_key=self.pair_key,
            pointer_proof=self.pointer_proof,
            depth=DATA_DEPTH,
            memo=self.memo,
        )
        self.signatures[addr] = cached
        return cached


def _side(
    image,
    funcs,
    relocs,
    imports,
    classes,
    globals_,
    bodies,
    func_key: dict[int, int],
) -> _Side:
    """Build one side's context and its side-local canonical ``pair_key``.

    ``func_key`` maps this side's function address to the *ref* address of its
    pair, so a pointer word on either side resolves to the same logical
    ``pair:<ref addr>`` token; without that, every table of function pointers
    would compare unequal only because the two images store different VAs.
    """
    index = _Functions(funcs)
    relocations = dict(relocs or {})

    def pair_key(addr: int) -> str | None:
        if addr in index.start_set and addr in func_key:
            return f"pair:{func_key[addr]}"
        return None

    return _Side(
        image=image,
        funcs=index,
        relocs=relocations,
        imports=dict(imports or {}),
        classes=dict(classes or {}),
        globals=dict(globals_ or {}),
        # A relocation slot is the proof that the stored dword is a pointer;
        # ``datasig`` then compares the pointed-to content, not the address.
        pointer_proof=frozenset(relocations),
        memo={},
        bodies=dict(bodies or {}),
        pair_key=pair_key,
    )


def _is_branch(mnemonic: str) -> bool:
    """True for instructions whose immediate operand is a code target."""
    lowered = mnemonic.lower()
    return lowered == "call" or lowered.startswith(_BRANCH_PREFIXES)


def _absolute_memory(insn: disasm.Insn, operand: disasm.Operand) -> bool:
    """True for a memory operand with neither base nor index register."""
    return masks._is_absolute_memory(masks._memory_form(insn, operand))


def _value_offset(operand: disasm.Operand) -> int:
    if operand.kind == "imm":
        return operand.imm_offset
    return operand.disp_offset


def _imm_target(operand: disasm.Operand | None) -> int | None:
    if operand is None or operand.kind != "imm":
        return None
    if operand.imm_size not in (1, 2, 4):
        return None
    return operand.value


def _branch_record(
    target: int,
    our_target: int | None,
    ref_side: _Side,
    our_side: _Side,
) -> _BranchRef:
    """Resolve a branch target to its ref class and the counterpart's class."""
    target_start = ref_side.funcs.containing(target)
    target_class = (
        ref_side.classes.get(target_start)
        if target_start is not None
        else None
    )
    counterpart_class = None
    if our_target is not None:
        our_start = our_side.funcs.containing(our_target)
        if our_start is not None:
            counterpart_class = our_side.classes.get(our_start)
    return _BranchRef(
        target_start=target_start,
        target_class=target_class,
        counterpart_class=counterpart_class,
    )


def _data_record(
    ref_target: int,
    our_target: int | None,
    size: int,
    ref_side: _Side,
    our_side: _Side,
) -> _DataRef:
    """Compare the data an operand names, by the strongest rule available.

    A declared global on both sides has a proven extent, so ``datasig``
    compares the whole object (``pointer_proof`` follows a relocated word one
    level, letting a table compare its entries by content instead of by
    address). When either target has no declared extent, the object boundary is
    unknown and the inferred extents of the two images differ, which would turn
    an equal scalar into a false violation; the rule is then the accepted
    access window -- compare the bytes the instruction actually accesses
    (``size``). An address reference with no access width (a relocation-proven
    immediate) and no declared extent is unverifiable. A target outside every
    section, or an empty read, is missing evidence, never an equal object. An
    unequal declared object is a violation only when both signatures are proven
    and their kinds and sizes agree; an unresolved or unproven nested
    reference, or two images classifying the extent differently, is
    unverifiable.
    """
    if our_target is None:
        return _DataRef(False, False)
    if not datasig._mapped(ref_side.image, ref_target):
        return _DataRef(False, False)
    if not datasig._mapped(our_side.image, our_target):
        return _DataRef(False, False)

    ref_global = ref_side.globals.get(ref_target)
    our_global = our_side.globals.get(our_target)
    declared = (
        ref_global is not None
        and ref_global.size > 0
        and our_global is not None
        and our_global.size > 0
    )
    if not declared:
        if size <= 0:
            return _DataRef(False, False)
        try:
            ref_raw, _ = datasig._read(
                ref_side.image, ref_target, ref_target + size
            )
            our_raw, _ = datasig._read(
                our_side.image, our_target, our_target + size
            )
        except (OSError, ValueError, IndexError, KeyError):
            return _DataRef(False, False)
        if len(ref_raw) != size or len(our_raw) != size:
            return _DataRef(False, False)
        return _DataRef(True, ref_raw == our_raw)

    try:
        ref_sig = ref_side.signature(ref_target)
        our_sig = our_side.signature(our_target)
    except (OSError, ValueError, IndexError, KeyError):
        # A read the signature engine cannot perform is an abstention.
        return _DataRef(False, False)
    if ref_sig.kind == "empty" or our_sig.kind == "empty":
        return _DataRef(False, False)
    if datasig.same_content(ref_sig, our_sig):
        return _DataRef(True, True)
    # Equal content is equal evidence at any depth. Unequal content is only a
    # *proven* difference when the compared tree is proven: an unresolved or
    # unproven nested reference, or two images classifying the extent
    # differently, leaves equality unestablished. This mirrors
    # ``funcmatch.cli._data_compare``'s ``differs``/``unproven`` split.
    if ref_sig.nested_unresolved or our_sig.nested_unresolved:
        return _DataRef(False, False)
    if ref_sig.nested_unproven or our_sig.nested_unproven:
        return _DataRef(False, False)
    if ref_sig.kind != our_sig.kind or ref_sig.size != our_sig.size:
        return _DataRef(False, False)
    if ref_sig.kind in ("bytes", "string"):
        return _DataRef(True, False)
    # An open/capped extent cannot prove that its content differs.
    return _DataRef(False, False)


def _address_record(
    ref_target: int | None,
    our_target: int | None,
    ref_side: _Side,
    our_side: _Side,
    *,
    code_targets: bool,
    size: int = 0,
) -> _BranchRef | _IatRef | _DataRef:
    """Resolve an address-bearing operand into IAT, code or data evidence."""
    if ref_target is None:
        return _DataRef(False, False)
    ref_name = ref_side.imports.get(ref_target)
    our_name = (
        our_side.imports.get(our_target) if our_target is not None else None
    )
    if ref_name is not None or our_name is not None:
        return _IatRef(ref_name, our_name)
    if code_targets and ref_side.funcs.containing(ref_target) is not None:
        # A relocation-proven immediate that names a function is a code
        # reference that is not a direct branch (``push offset f``).
        return _branch_record(ref_target, our_target, ref_side, our_side)
    return _data_record(ref_target, our_target, size, ref_side, our_side)


def _operand_record(
    pair: Pair,
    ref_insn: disasm.Insn,
    ref_operand: disasm.Operand,
    our_insn: disasm.Insn | None,
    our_operand: disasm.Operand | None,
    ref_side: _Side,
    our_side: _Side,
):
    """Classify one ref operand; ``None`` means no changeable address.

    A branch that stays inside the pair's own body is already part of the exact
    key as a relative offset, so it is not a reference. An ``imm32`` is only an
    address with relocation evidence; an absolute ``[disp32]`` is one by
    construction.
    """
    if (
        ref_operand.kind == "imm"
        and ref_operand.imm_size in (1, 2, 4)
        and _is_branch(ref_insn.mnemonic)
    ):
        target = ref_operand.value
        if target is None:
            return None
        if pair.ref_addr <= target < pair.ref_addr + pair.size:
            return None
        return _branch_record(
            target, _imm_target(our_operand), ref_side, our_side
        )

    ref_loc = ref_insn.addr + _value_offset(ref_operand)
    our_loc = (
        None
        if our_insn is None or our_operand is None
        else our_insn.addr + _value_offset(our_operand)
    )

    if ref_operand.kind == "imm" and ref_operand.imm_size == 4:
        # A plain imm32 is not an address without a relocation on one side.
        if ref_loc not in ref_side.relocs and (
            our_loc is None or our_loc not in our_side.relocs
        ):
            return None
        ref_target = ref_side.relocs.get(ref_loc, ref_operand.value)
        our_target = _imm_target(our_operand)
        if our_target is not None and our_loc is not None:
            our_target = our_side.relocs.get(our_loc, our_target)
        return _address_record(
            ref_target, our_target, ref_side, our_side,
            code_targets=True, size=0,
        )

    if (
        ref_operand.kind == "mem"
        and ref_operand.disp_size == 4
        and _absolute_memory(ref_insn, ref_operand)
    ):
        ref_target = ref_side.relocs.get(ref_loc, ref_operand.value)
        our_target = None
        size = 0
        if (
            our_insn is not None
            and our_operand is not None
            and our_operand.kind == "mem"
            and our_operand.disp_size == 4
            and _absolute_memory(our_insn, our_operand)
        ):
            our_target = our_side.relocs.get(our_loc, our_operand.value)
            if our_operand.size == ref_operand.size:
                size = ref_operand.size
        # A memory read is data even when its address is a function: an IAT
        # slot is the one code-adjacent form and is resolved first.
        return _address_record(
            ref_target, our_target, ref_side, our_side,
            code_targets=False, size=size,
        )

    return None


def _references(pair: Pair, ref_side: _Side, our_side: _Side):
    """Every address-bearing reference of one pair's representative.

    A missing or undecodable ref body yields a single :class:`_BodyRef`, so the
    pair is kept as unverifiable and the reason is visible in the histogram.
    An empty tuple is a zero-length body (or a body with no address-bearing
    operand).

    Instructions are aligned by index as long as their sizes agree. A size
    disagreement means the two bodies are not structurally equal, so the tail
    is not aligned and its references stay unverifiable.
    """
    ref_insns = ref_side.instructions(pair.ref_addr)
    if ref_insns is None:
        return (_BodyRef(),)
    if not ref_insns:
        return ()
    our_insns = our_side.instructions(pair.our_addr) or ()
    records = []
    broken = False
    for index, ref_insn in enumerate(ref_insns):
        our_insn = None
        if (
            not broken
            and index < len(our_insns)
            and our_insns[index].size == ref_insn.size
        ):
            our_insn = our_insns[index]
        else:
            broken = True
        for ref_operand in ref_insn.operands:
            our_operand = None
            if (
                our_insn is not None
                and ref_operand.index < len(our_insn.operands)
            ):
                candidate = our_insn.operands[ref_operand.index]
                if candidate.kind == ref_operand.kind:
                    our_operand = candidate
            record = _operand_record(
                pair,
                ref_insn,
                ref_operand,
                our_insn,
                our_operand,
                ref_side,
                our_side,
            )
            if record is not None:
                records.append(record)
    return tuple(records)


def _classify(record, pair_by_func: dict[int, Pair]) -> str:
    """The reason string for one reference under the current survivor set."""
    if isinstance(record, _BodyRef):
        return "body:undecodable"
    if isinstance(record, _BranchRef):
        if record.target_start is None:
            return "branch:target-unknown"
        if record.target_start not in pair_by_func:
            return "branch:target-unpaired"
        if record.counterpart_class is None:
            # The paired target is known, but the counterpart's branch points
            # at no our function (or a function without a class): there is no
            # class to compare, so this is missing evidence, not a difference.
            return "branch:target-unknown"
        if record.target_class is None:
            return "branch:target-unknown"
        if record.counterpart_class == record.target_class:
            return "branch:verified"
        # A resolved counterpart target of a different class is a proven
        # disagreement.
        return "branch:violation"
    if isinstance(record, _IatRef):
        if record.ref_name is None or record.our_name is None:
            return "iat:unverifiable"
        if masks._same_import(record.ref_name, record.our_name):
            return "iat:verified"
        return "iat:violation"
    if not record.readable:
        return "data:unverifiable"
    return "data:verified" if record.same else "data:violation"


def _verdict(reason: str) -> str:
    """Collapse a reason to ``verified``/``unverifiable``/``violation``."""
    if reason.endswith(":violation"):
        return "violation"
    if reason.endswith(":verified"):
        return "verified"
    return "unverifiable"


def close_pairs(
    pairs,
    ref_funcs,
    our_funcs,
    ref_image,
    our_image,
    ref_bodies,
    our_bodies,
    ref_relocs,
    our_relocs,
    ref_imports,
    our_imports,
    ref_globals,
    our_globals,
    ref_class_of: dict[int, str],
    our_class_of: dict[int, str],
) -> Closure:
    """Run the class-level target closure over level-1 pairs only.

    ``pairs`` must all be ``level == "exact"``; ``*_class_of`` maps a function
    address to its body class. The fixed point removes every pair with a
    ``violation`` reference; ``unverifiable`` references never remove a pair.
    """
    pair_list = list(pairs)
    for pair in pair_list:
        if pair.level != LEVEL_ONE:
            raise ValueError(
                "close_pairs accepts level-1 (exact) pairs only; "
                f"got {pair.level!r} at ref 0x{pair.ref_addr:X}"
            )

    ref_side = _side(
        ref_image,
        ref_funcs,
        ref_relocs,
        ref_imports,
        ref_class_of,
        ref_globals,
        ref_bodies,
        {pair.ref_addr: pair.ref_addr for pair in pair_list},
    )
    our_side = _side(
        our_image,
        our_funcs,
        our_relocs,
        our_imports,
        our_class_of,
        our_globals,
        our_bodies,
        {pair.our_addr: pair.ref_addr for pair in pair_list},
    )

    records = [
        _references(pair, ref_side, our_side) for pair in pair_list
    ]

    surviving = list(range(len(pair_list)))
    verdicts: dict[int, str] = {}
    histogram: dict[str, int] = {}
    dropped: dict[int, str] = {}
    cascade_dropped: dict[int, str] = {}
    cascade = 0
    round_number = 0
    final_statuses: dict[int, tuple[str, ...]] = {}

    while True:
        round_number += 1
        pair_by_func = {
            pair_list[index].ref_addr: pair_list[index] for index in surviving
        }
        counts: dict[str, int] = {}
        next_verdicts: dict[int, str] = {}
        violations: dict[int, str] = {}
        statuses_by_index: dict[int, tuple[str, ...]] = {}

        for index in surviving:
            references = records[index]
            statuses = [
                _classify(record, pair_by_func)
                for record in references
            ]
            statuses_by_index[index] = tuple(statuses)
            for reason in statuses:
                counts[reason] = counts.get(reason, 0) + 1
            violation = next(
                (
                    reason
                    for reason in statuses
                    if _verdict(reason) == "violation"
                ),
                None,
            )
            if violation is not None:
                violations[index] = violation
                continue
            if any(_verdict(reason) == "unverifiable" for reason in statuses):
                next_verdicts[index] = "unverifiable"
            else:
                next_verdicts[index] = "verified"

        if round_number > 1:
            for index, verdict in next_verdicts.items():
                if verdicts.get(index) != verdict:
                    cascade += 1
            for index in violations:
                if verdicts.get(index) is not None:
                    cascade += 1

        histogram = counts
        verdicts = next_verdicts
        if not violations:
            final_statuses = statuses_by_index
            break
        for index, reason in violations.items():
            ref_addr = pair_list[index].ref_addr
            dropped[ref_addr] = reason
            if round_number > 1:
                cascade_dropped[ref_addr] = reason
        surviving = [
            index for index in surviving if index not in violations
        ]

    unverifiable = {
        pair_list[index].ref_addr: tuple(sorted({
            reason for reason in final_statuses[index]
            if _verdict(reason) == "unverifiable"
        }))
        for index in surviving
        if verdicts.get(index) == "unverifiable"
    }

    kept = tuple(sorted(pair_list[index].ref_addr for index in surviving))
    return Closure(kept=kept, dropped=dropped, histogram=histogram,
                   cascade=cascade, cascade_dropped=cascade_dropped,
                   unverifiable=unverifiable)
