"""Deterministic ref/our function pairing with equivalence classes.

Pairing is the foundation of the gate: a wrong pair makes every later verdict
meaningless. Candidates are ranked by evidence, strongest first:

======  ============================================================
score   evidence
======  ============================================================
105     byte-equal masked body (``normalized_body_key``)
100     exact symbol name (``order.match_exact``)
95      an ``order.py`` anchor supplied by the caller
90      equal normalized mnemonic fingerprint
70      same translation-unit stem and size
50      same size
40      normalized pseudocode similarity above :data:`PSEUDO_SIMILARITY`
======  ============================================================

A byte-equal masked body is the strongest cross-address evidence, because a
module can carry several identical funclets or thunks and neither names nor
position says which one is which. It is computed with the masking the verdict
itself applies (:func:`normalized_body_key`), so an ``EXACT`` pair can never
disagree with it: the verdict only has to prove the masked targets. The class
is evaluated before the name and anchor passes; duplicates are never
``AMBIGUOUS`` (they are one consequence), and the weaker evidence only orders
them: caller anchor, exact name, address. Every class below stays an unchanged
fallback.

The assignment is deterministic and one-to-one. A ref function whose
equal-top candidates have different ``equivalence_key`` values is
``AMBIGUOUS`` and consumes neither candidate: choosing one would be a guess.
Identical bodies, on the other hand, are not ambiguous. They form an
equivalence class (a *body set*) whose verdict is invariant, and every member
is reported with ``pair_by="body-set"``. This is the user-confirmed policy
from the design: ``AMBIGUOUS`` is reserved for candidate sets with different
consequences, never for repeated identical bodies.

Bodies are the preferred fingerprint source. ``OurFunc.fingerprint`` is
copied from the map-enriched function while the body may come from the dump,
so a supplied body wins over the stored fingerprint; the stored value is only
a fallback when no body is available.

Pseudocode similarity is the weakest evidence, so it is only evaluated for a
ref function with no stronger candidate still available. Every stronger score
outranks it, which makes the pruning assignment-equivalent to comparing every
pair of decompiled bodies and avoids that quadratic cost.

The size-50 tier is capped for the same reason: CRT/thunk-heavy modules can
hold thousands of functions with one size, so materialising the whole class for
every ref is quadratic. A ref that already has a stronger (score >= 70)
candidate never gets the size tier at all. Otherwise at most
:data:`SIZE_CANDIDATE_CAP` same-size candidates are materialised, preferring the
same translation unit and the nearest position in ref order.
"""

from __future__ import annotations

import bisect
import hashlib
import re
import sys
from collections.abc import Iterable
from dataclasses import dataclass
from difflib import SequenceMatcher
from pathlib import Path
from typing import Callable

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import order  # noqa: E402

from . import disasm, masks  # noqa: E402
from .errors import DecodeError  # noqa: E402

#: Minimum token similarity for the weakest (score 40) pairing evidence.
PSEUDO_SIMILARITY = 0.85

#: Score of a byte-equal masked body. It is deliberately above the name class
#: (100): identical funclets/thunks are common and their names, where they
#: exist at all, are positional guesses.
EXACT_BODY_SCORE = 105

#: Score band within one evidence class that still counts as a tie. Scores are
#: currently fixed per evidence class, so the band only matters once a class
#: reports graded scores (for example calibrated pseudocode evidence).
AMBIGUITY_MARGIN = 5

#: No candidate below this score is eligible for assignment.
MIN_SCORE = 40

#: Maximum number of size-50 candidates materialised per ref function. The
#: size class can be huge (CRT/thunks), so the tier must stay O(refs * cap).
SIZE_CANDIDATE_CAP = 8


@dataclass(frozen=True)
class Candidate:
    """One possible counterpart for a ref function and the evidence for it."""

    our_addr: int
    score: int
    by: str
    evidence: str


@dataclass(frozen=True)
class Pairing:
    """The complete, deterministic result of pairing one module.

    ``pairs``, ``by`` and ``score`` are keyed by ref address. ``candidates``
    holds every candidate considered for a ref, strongest first. ``ambiguous``
    lists ref functions that were not assigned because their equal-top
    candidates lead to different results. ``extras`` lists our functions with
    no ref counterpart. ``body_sets`` lists groups of ref addresses whose
    assigned pairs share one equivalence key.
    """

    pairs: dict[int, int]
    by: dict[int, str]
    score: dict[int, int]
    candidates: dict[int, tuple[Candidate, ...]]
    ambiguous: tuple[int, ...] = ()
    extras: tuple[int, ...] = ()
    body_sets: tuple[tuple[int, ...], ...] = ()


_COMMENT_RE = re.compile(r"//[^\r\n]*")
_FUNC_RE = re.compile(r"\b(?:j_|sub_|nullsub_)[0-9A-Fa-f]+\b")
_ADDR_RE = re.compile(r"0x[0-9A-Fa-f]+")
_TOKEN_RE = re.compile(r"[A-Za-z_][A-Za-z0-9_]*|\d+|[^\sA-Za-z0-9_]")

_RANK = {
    "exact-body": -1,
    "name": 0,
    "anchor": 1,
    "fingerprint": 2,
    "unit-size": 3,
    "size": 4,
    "pseudo": 5,
}


def _is_branch(mnemonic: str) -> bool:
    """True for instructions whose immediate operand is a code target."""
    lowered = mnemonic.lower()
    return lowered == "call" or lowered.startswith(("j", "loop"))


def _zero(data: bytearray, offset: int, width: int = 4) -> None:
    """Zero an address-bearing range that starts inside the body."""
    start = max(0, offset)
    end = min(len(data), offset + width)
    if start < end:
        data[start:end] = b"\x00" * (end - start)


def normalized_body_key(
    body: bytes,
    base: int,
    relocs: Iterable[int] = (),
) -> str:
    """Return the address-normalized body key the verdict's masking implies.

    The rule is the one the verdict uses for its body sets
    (``funcmatch.cli._normalized_body``, and equivalently
    ``funcover.keys.exact_key``): every relocation slot inside the body, every
    branch immediate and every absolute ``[disp32]`` memory operand of width 4
    is zeroed before hashing, with each side's own evidence. Two bodies with
    one key are therefore byte-equal under the masking the verdict applies,
    and the verdict's remaining question is whether their targets prove out.
    A body capstone cannot decode is keyed by its raw bytes, so it can only
    meet the identical body. An empty body has no key: it is never evidence.

    ``relocs`` are absolute relocation locations; they are the one piece of
    masking evidence a body alone cannot carry, so the caller passes its
    image's table. Omitting them only makes the key stricter.
    """
    if not body:
        return ""
    data = bytearray(body)
    locations = sorted(relocs)
    start = bisect.bisect_left(locations, base)
    end = bisect.bisect_left(locations, base + len(body))
    for location in locations[start:end]:
        _zero(data, location - base)
    try:
        insns = disasm.decode_body(body, base)
    except DecodeError:
        return "raw:" + hashlib.sha1(bytes(data)).hexdigest()
    for insn in insns:
        for operand in insn.operands:
            if (
                operand.kind == "imm"
                and operand.imm_size in (1, 2, 4)
                and _is_branch(insn.mnemonic)
            ):
                _zero(
                    data,
                    insn.addr + operand.imm_offset - base,
                    operand.imm_size,
                )
            elif (
                operand.kind == "mem"
                and operand.disp_size == 4
                and masks._is_absolute_memory(
                    masks._memory_form(insn, operand)
                )
            ):
                _zero(data, insn.addr + operand.disp_offset - base)
    return "norm:" + hashlib.sha1(bytes(data)).hexdigest()


def _exact_body_keys(
    funcs: list[order.RefFunc] | list[order.OurFunc],
    bodies: dict[int, bytes],
    relocs: Iterable[int],
) -> dict[int, str]:
    """Key every function that has a body; a bodyless function gets no key."""
    locations = sorted(relocs)
    keys: dict[int, str] = {}
    for func in funcs:
        body = bodies.get(func.addr)
        if body is None:
            continue
        key = normalized_body_key(body, func.addr, locations)
        if key:
            keys[func.addr] = key
    return keys


def _body_fingerprint(body: bytes, addr: int) -> str:
    """Fingerprint a function body by its mnemonic sequence.

    Capstone stops at the first undecodable byte, so a body that decodes to
    nothing falls back to a content hash. Two identical bodies must never be
    invisible to the fingerprint evidence.
    """
    if not body:
        return ""
    key = order.bytes_fingerprint(body, addr)
    if key:
        return key
    return hashlib.sha1(body).hexdigest()[:16]


def _fingerprints(
    funcs: list[order.RefFunc] | list[order.OurFunc],
    bodies: dict[int, bytes],
) -> dict[int, str]:
    """Prefer a body-derived fingerprint, falling back to the stored one."""
    result: dict[int, str] = {}
    for func in funcs:
        body = bodies.get(func.addr)
        key = _body_fingerprint(body, func.addr) if body is not None else ""
        result[func.addr] = key or func.fingerprint
    return result


def _normalized_pseudo(text: str) -> list[str]:
    """Tokenize pseudocode after removing the noise that changes per build."""
    text = _COMMENT_RE.sub(" ", text)
    text = _FUNC_RE.sub(" <func> ", text)
    text = _ADDR_RE.sub(" <addr> ", text)
    return _TOKEN_RE.findall(text.lower())


def _similarity(
    left: list[str],
    right: list[str],
    threshold: float = PSEUDO_SIMILARITY,
) -> float:
    """Token similarity, with a cheap upper bound to skip hopeless pairs."""
    if not left or not right:
        return 0.0
    upper = 2 * min(len(left), len(right)) / (len(left) + len(right))
    if upper < threshold:
        return 0.0
    return SequenceMatcher(None, left, right, autojunk=False).ratio()


def _index(entries: Iterable[tuple[object, int]]) -> dict[object, list[int]]:
    result: dict[object, list[int]] = {}
    for key, addr in entries:
        result.setdefault(key, []).append(addr)
    for addrs in result.values():
        addrs.sort()
    return result


def _better(
    existing: tuple[int, str, str] | None,
    score: int,
    by: str,
    evidence: str,
) -> tuple[int, str, str]:
    """Keep the strongest evidence for one (ref, our) candidate."""
    if existing is None:
        return (score, by, evidence)
    if score > existing[0]:
        return (score, by, evidence)
    if score == existing[0] and _RANK[by] < _RANK[existing[1]]:
        return (score, by, evidence)
    return existing


def _sorted_candidates(
    ref: order.RefFunc,
    found: dict[int, tuple[int, str, str]],
    our_by_addr: dict[int, order.OurFunc],
) -> tuple[Candidate, ...]:
    return tuple(
        sorted(
            (
                Candidate(our_addr, score, by, evidence)
                for our_addr, (score, by, evidence) in found.items()
            ),
            key=lambda candidate: (
                -candidate.score,
                abs(ref.size - our_by_addr[candidate.our_addr].size),
                candidate.our_addr,
            ),
        )
    )


def _build_candidates(
    ref_funcs: list[order.RefFunc],
    our_by_addr: dict[int, order.OurFunc],
    anchors: dict[int, int],
    ref_keys: dict[int, str],
    by_name: dict[str, list[int]],
    by_lower: dict[str, list[int]],
    by_fingerprint: dict[str, list[int]],
    by_unit_size: dict[tuple[str, int], list[int]],
) -> dict[int, tuple[Candidate, ...]]:
    """Generate every strong (score >= 70) candidate for each ref function.

    The size-50 tier is deliberately not built here; :func:`_size_candidates`
    adds it only for refs without stronger evidence and caps the class size.
    """
    result: dict[int, tuple[Candidate, ...]] = {}
    for ref in ref_funcs:
        found: dict[int, tuple[int, str, str]] = {}

        def add(our_addr: int, score: int, by: str, evidence: str) -> None:
            if our_addr not in our_by_addr:
                return
            found[our_addr] = _better(found.get(our_addr), score, by, evidence)

        names = (ref.name, *ref.names)
        for name in names:
            for our_addr in by_name.get(name, ()):
                add(our_addr, 100, "name", f"name {name}")
        for name in names:
            for our_addr in by_lower.get(name.lower(), ()):
                add(our_addr, 100, "name", f"name {name} (case-insensitive)")

        anchor = anchors.get(ref.addr)
        if anchor is not None:
            add(
                anchor,
                95,
                "anchor",
                f"anchor 0x{ref.addr:X}=0x{anchor:X}",
            )

        key = ref_keys.get(ref.addr, "")
        if key:
            for our_addr in by_fingerprint.get(key, ()):
                add(our_addr, 90, "fingerprint", f"fingerprint {key}")

        for file_stem in sorted(ref.files):
            stem = order.unit_stem(file_stem)
            if not stem or stem == "?":
                continue
            for our_addr in by_unit_size.get((stem, ref.size), ()):
                add(
                    our_addr,
                    70,
                    "unit-size",
                    f"unit {stem} + size 0x{ref.size:X}",
                )

        result[ref.addr] = _sorted_candidates(ref, found, our_by_addr)
    return result


def _nearest(addrs: list[int], target: int, limit: int) -> list[int]:
    """Return up to ``limit`` sorted entries closest to ``target`` by index.

    ``addrs`` is sorted. The walk is O(limit), which is what keeps the size
    tier linear: the caller never has to sort or scan the whole size class.
    """
    if not addrs or limit <= 0:
        return []
    target = max(0, min(target, len(addrs) - 1))
    result = [addrs[target]]
    left, right = target - 1, target + 1
    while len(result) < limit and (left >= 0 or right < len(addrs)):
        if left < 0:
            result.append(addrs[right])
            right += 1
        elif right >= len(addrs):
            result.append(addrs[left])
            left -= 1
        elif (target - left) <= (right - target):
            result.append(addrs[left])
            left -= 1
        else:
            result.append(addrs[right])
            right += 1
    return result


def _size_candidates(
    ref_funcs: list[order.RefFunc],
    our_funcs: list[order.OurFunc],
    candidates_by_ref: dict[int, tuple[Candidate, ...]],
    used_ref: set[int],
    used_our: set[int],
    ambiguous: set[int],
    cap: int = SIZE_CANDIDATE_CAP,
) -> list[tuple[int, Candidate]]:
    """Build the capped size-50 tier for refs without stronger evidence.

    A ref with any score >= 70 candidate gets no size tier. Every other ref
    gets at most ``cap`` same-size candidates: same-unit candidates first, then
    the entries nearest to its position in ref order. The selection is
    deterministic and does not depend on the size of the class.
    """
    if cap <= 0:
        return []

    unused_by_size: dict[int, list[int]] = {}
    unused_by_unit_size: dict[tuple[str, int], list[int]] = {}
    for func in our_funcs:
        if func.addr in used_our:
            continue
        unused_by_size.setdefault(func.size, []).append(func.addr)
        stem = order.unit_stem(func.unit)
        if stem not in ("", "?"):
            unused_by_unit_size.setdefault((stem, func.size), []).append(func.addr)

    # Only refs that actually need the size tier define the ref-order
    # positions; refs already paired by stronger evidence must not stretch the
    # window away from the unused candidates.
    refs_by_size: dict[int, list[int]] = {}
    ref_rank: dict[int, int] = {}
    for ref in sorted(ref_funcs, key=lambda func: func.addr):
        if ref.addr in used_ref or ref.addr in ambiguous:
            continue
        if any(
            candidate.score >= 70
            for candidate in candidates_by_ref.get(ref.addr, ())
        ):
            continue
        if not unused_by_size.get(ref.size):
            continue
        class_list = refs_by_size.setdefault(ref.size, [])
        ref_rank[ref.addr] = len(class_list)
        class_list.append(ref.addr)

    entries: list[tuple[int, Candidate]] = []
    for ref in sorted(ref_funcs, key=lambda func: func.addr):
        if ref.addr not in ref_rank:
            continue
        pool = unused_by_size[ref.size]

        selected: list[int] = []
        seen: set[int] = set()

        # Same translation unit is the strongest weak evidence. A same-unit
        # candidate would normally have produced a 70 candidate, so this list
        # is usually empty; the cap bounds the work either way.
        for file_stem in sorted(ref.files):
            stem = order.unit_stem(file_stem)
            if not stem or stem == "?":
                continue
            for our_addr in unused_by_unit_size.get((stem, ref.size), ()):
                if our_addr in seen:
                    continue
                seen.add(our_addr)
                selected.append(our_addr)
                if len(selected) >= cap:
                    break
            if len(selected) >= cap:
                break

        if len(selected) < cap:
            span = max(len(refs_by_size[ref.size]) - 1, 1)
            target = ref_rank[ref.addr] * (len(pool) - 1) // span
            for our_addr in _nearest(pool, target, cap + len(selected)):
                if our_addr in seen:
                    continue
                seen.add(our_addr)
                selected.append(our_addr)
                if len(selected) >= cap:
                    break

        selected.sort()
        candidates = tuple(
            Candidate(our_addr, 50, "size", f"size 0x{ref.size:X}")
            for our_addr in selected
        )
        if not candidates:
            continue
        candidates_by_ref[ref.addr] = candidates
        entries.extend((ref.addr, candidate) for candidate in candidates)

    return entries


def _top_available(
    candidates: tuple[Candidate, ...],
    used_our: set[int],
    ambiguity_margin: int = AMBIGUITY_MARGIN,
) -> tuple[Candidate, ...]:
    """Return the top candidates that are still unassigned.

    With the default positive margin, candidates within the score band and
    from the same evidence class count as top. A zero margin keeps the strict
    equal-score definition.
    """
    available = [
        candidate
        for candidate in candidates
        if candidate.our_addr not in used_our
    ]
    if not available:
        return ()
    top = available[0]
    if ambiguity_margin <= 0:
        return tuple(
            candidate for candidate in available if candidate.score == top.score
        )
    floor = top.score - ambiguity_margin
    return tuple(
        candidate
        for candidate in available
        if candidate.score >= floor and candidate.by == top.by
    )


def _assign(
    ref_addr: int,
    our_addr: int,
    score: int,
    by: str,
    pairs: dict[int, int],
    by_ref: dict[int, str],
    scores: dict[int, int],
    used_ref: set[int],
    used_our: set[int],
) -> None:
    pairs[ref_addr] = our_addr
    by_ref[ref_addr] = by
    scores[ref_addr] = score
    used_ref.add(ref_addr)
    used_our.add(our_addr)


def _greedy(
    entries: list[tuple[int, Candidate]],
    candidates_by_ref: dict[int, tuple[Candidate, ...]],
    ref_by_addr: dict[int, order.RefFunc],
    our_by_addr: dict[int, order.OurFunc],
    key_for: Callable[[int, int], str],
    pairs: dict[int, int],
    by_ref: dict[int, str],
    scores: dict[int, int],
    used_ref: set[int],
    used_our: set[int],
    ambiguous: set[int],
    ambiguity_margin: int = AMBIGUITY_MARGIN,
) -> None:
    """Assign candidates from strongest to weakest, deterministically.

    ``entries`` must contain every still-relevant candidate; sorting the whole
    list is what makes the order reproducible.
    """
    entries.sort(
        key=lambda entry: (
            -entry[1].score,
            abs(ref_by_addr[entry[0]].size - our_by_addr[entry[1].our_addr].size),
            entry[0],
            entry[1].our_addr,
        )
    )
    for ref_addr, candidate in entries:
        if candidate.score < MIN_SCORE:
            continue
        if ref_addr in used_ref or ref_addr in ambiguous:
            continue
        if candidate.our_addr in used_our:
            continue

        top = _top_available(
            candidates_by_ref[ref_addr], used_our, ambiguity_margin
        )
        if top and top[0].score > candidate.score:
            continue
        if len(top) >= 2 and len({key_for(ref_addr, item.our_addr) for item in top}) > 1:
            ambiguous.add(ref_addr)
            continue

        _assign(
            ref_addr,
            candidate.our_addr,
            candidate.score,
            candidate.by,
            pairs,
            by_ref,
            scores,
            used_ref,
            used_our,
        )


def _pseudo_candidates(
    ref: order.RefFunc,
    our_funcs: list[order.OurFunc],
    our_tokens: dict[int, list[str]],
    used_our: set[int],
    our_by_addr: dict[int, order.OurFunc],
    ref_tokens: list[str],
    pseudo_similarity: float = PSEUDO_SIMILARITY,
) -> tuple[Candidate, ...]:
    found: list[Candidate] = []
    for our in our_funcs:
        if our.addr in used_our:
            continue
        tokens = our_tokens.get(our.addr)
        if not tokens:
            continue
        score = _similarity(ref_tokens, tokens, pseudo_similarity)
        if score < pseudo_similarity:
            continue
        found.append(
            Candidate(
                our.addr,
                40,
                "pseudo",
                f"pseudo {score:.2f}",
            )
        )
    found.sort(
        key=lambda candidate: (
            abs(ref.size - our_by_addr[candidate.our_addr].size),
            candidate.our_addr,
        )
    )
    return tuple(found)


def _default_key(
    ref_body: dict[int, bytes],
    our_body: dict[int, bytes],
) -> Callable[[int, int], str]:
    """Use identical bytes as the equivalence key when the caller omits one."""

    def key(ref_addr: int, our_addr: int) -> str:
        ref_bytes = ref_body.get(ref_addr)
        our_bytes = our_body.get(our_addr)
        if ref_bytes is not None and our_bytes is not None and ref_bytes == our_bytes:
            return "body:" + hashlib.sha1(ref_bytes).hexdigest()
        # No shared body: keep the pair out of every body set.
        return f"pair:{ref_addr:X}:{our_addr:X}"

    return key


def pair_functions(
    ref: list[order.RefFunc],
    our: list[order.OurFunc],
    *,
    anchors: dict[int, int] | None = None,
    ref_body: dict[int, bytes] | None = None,
    our_body: dict[int, bytes] | None = None,
    ref_relocs: Iterable[int] | None = None,
    our_relocs: Iterable[int] | None = None,
    ref_pseudo: dict[int, str] | None = None,
    our_pseudo: dict[int, str] | None = None,
    equivalence_key: Callable[[int, int], str] | None = None,
    pseudo_similarity: float = PSEUDO_SIMILARITY,
    ambiguity_margin: int = AMBIGUITY_MARGIN,
) -> Pairing:
    """Pair ref and our functions one-to-one with deterministic evidence.

    ``anchors`` maps ref addresses to our addresses (an ``order.py`` result).
    Bodies are preferred over stored fingerprints.
    ``ref_relocs``/``our_relocs`` are the image relocation locations (absolute
    VAs): they complete the masking :func:`normalized_body_key` shares with the
    verdict. A pair whose masked bodies are equal is assigned first, with
    ``by="exact-body"``, above every name-based class.
    ``equivalence_key`` decides whether two pairs belong to the same body set;
    it defaults to identical bytes. ``pseudo_similarity`` and
    ``ambiguity_margin`` are the calibration knobs exposed for Task 10; the
    defaults reproduce the documented policy.
    """
    ref_body = ref_body or {}
    our_body = our_body or {}
    anchors = anchors or {}
    ref_pseudo = ref_pseudo or {}
    our_pseudo = our_pseudo or {}
    ref_relocs = ref_relocs or ()
    our_relocs = our_relocs or ()

    ref_by_addr = {func.addr: func for func in ref}
    our_by_addr = {func.addr: func for func in our}
    our_sorted = sorted(our, key=lambda func: func.addr)

    ref_keys = _fingerprints(ref, ref_body)
    our_keys = _fingerprints(our, our_body)

    by_name = _index(
        (name, func.addr) for func in our for name in func.names
    )
    by_lower = _index(
        (name.lower(), func.addr) for func in our for name in func.names
    )
    by_fingerprint = _index(
        (key, addr) for addr, key in our_keys.items() if key
    )
    by_unit_size = _index(
        ((order.unit_stem(func.unit), func.size), func.addr)
        for func in our
        if order.unit_stem(func.unit) not in ("", "?")
    )

    candidates_by_ref = _build_candidates(
        ref,
        our_by_addr,
        anchors,
        ref_keys,
        by_name,
        by_lower,
        by_fingerprint,
        by_unit_size,
    )

    pairs: dict[int, int] = {}
    by_ref: dict[int, str] = {}
    scores: dict[int, int] = {}
    used_ref: set[int] = set()
    used_our: set[int] = set()
    ambiguous: set[int] = set()

    # Strongest evidence first. A same-address pair with byte-identical bodies
    # is the same function regardless of its name: ref IDA names can be aliases
    # (on the exact `touch` build the two 829-byte CRT bodies are `_memcpy` /
    # `_memcpy_0` on the ref side but `_memmove` / `_memcpy` in the map). The
    # name pass below would otherwise swap them.
    for ref_func in ref:
        our_func = our_by_addr.get(ref_func.addr)
        if our_func is None or ref_func.addr in used_ref or our_func.addr in used_our:
            continue
        our_bytes = our_body.get(our_func.addr)
        ref_bytes = ref_body.get(ref_func.addr)
        if (
            our_bytes is not None
            and ref_bytes is not None
            and ref_func.size == our_func.size
            and ref_bytes == our_bytes
        ):
            _assign(
                ref_func.addr,
                our_func.addr,
                100,
                "body",
                pairs,
                by_ref,
                scores,
                used_ref,
                used_our,
            )

    # A byte-equal masked body outranks every name/order class. Identical
    # funclets, thunks and COMDAT copies are common, and neither the symbol
    # name nor the emission position says which one is which; a positional
    # anchor otherwise pairs them crossed. The body proves the equivalence
    # class, so duplicates are not an ambiguity; the weaker evidence only
    # orders the class: the caller's anchor, then an exact name, then the
    # lowest address.
    exact_ref_keys = _exact_body_keys(ref, ref_body, ref_relocs)
    exact_our_keys = _exact_body_keys(our, our_body, our_relocs)
    our_by_exact = _index(
        (key, addr) for addr, key in exact_our_keys.items()
    )
    for ref_func in sorted(ref, key=lambda func: func.addr):
        if ref_func.addr in used_ref:
            continue
        key = exact_ref_keys.get(ref_func.addr)
        if not key:
            continue
        members = [
            addr for addr in our_by_exact.get(key, ()) if addr not in used_our
        ]
        if not members:
            continue
        anchor = anchors.get(ref_func.addr)
        names = {ref_func.name, *ref_func.names}
        preference = [
            anchor,
            *[
                addr
                for addr in members
                if names.intersection(our_by_addr[addr].names)
            ],
            *members,
        ]
        our_addr = next(
            candidate
            for candidate in preference
            if candidate in members
        )
        _assign(
            ref_func.addr,
            our_addr,
            EXACT_BODY_SCORE,
            "exact-body",
            pairs,
            by_ref,
            scores,
            used_ref,
            used_our,
        )

    # Exact names from order.match_exact, then the caller's order anchors.
    # match_exact only emits a monotonic subsequence, so the greedy pass below
    # can still pair name matches it dropped.
    for pair in order.match_exact(ref, our):
        if pair.ref.addr in used_ref or pair.our.addr in used_our:
            continue
        _assign(
            pair.ref.addr,
            pair.our.addr,
            100,
            "name",
            pairs,
            by_ref,
            scores,
            used_ref,
            used_our,
        )

    for ref_addr in sorted(anchors):
        our_addr = anchors[ref_addr]
        if ref_addr not in ref_by_addr or our_addr not in our_by_addr:
            continue
        if ref_addr in used_ref or our_addr in used_our:
            continue
        _assign(
            ref_addr,
            our_addr,
            95,
            "anchor",
            pairs,
            by_ref,
            scores,
            used_ref,
            used_our,
        )

    base_key = equivalence_key or _default_key(ref_body, our_body)
    key_cache: dict[tuple[int, int], str] = {}

    def key_for(ref_addr: int, our_addr: int) -> str:
        cache_key = (ref_addr, our_addr)
        if cache_key not in key_cache:
            key_cache[cache_key] = base_key(ref_addr, our_addr)
        return key_cache[cache_key]

    _greedy(
        [
            (ref_addr, candidate)
            for ref_addr, candidates in candidates_by_ref.items()
            for candidate in candidates
        ],
        candidates_by_ref,
        ref_by_addr,
        our_by_addr,
        key_for,
        pairs,
        by_ref,
        scores,
        used_ref,
        used_our,
        ambiguous,
        ambiguity_margin,
    )

    # Size evidence is only for refs that had nothing stronger, and the class
    # is capped so a large same-size cluster cannot make this phase quadratic.
    size_entries = _size_candidates(
        ref,
        our_sorted,
        candidates_by_ref,
        used_ref,
        used_our,
        ambiguous,
    )
    _greedy(
        size_entries,
        candidates_by_ref,
        ref_by_addr,
        our_by_addr,
        key_for,
        pairs,
        by_ref,
        scores,
        used_ref,
        used_our,
        ambiguous,
        ambiguity_margin,
    )

    # Weakest evidence last: normalized pseudocode similarity. Only refs with
    # no available strong candidate can possibly need it.
    our_tokens = {
        addr: _normalized_pseudo(text)
        for addr, text in our_pseudo.items()
        if text
    }
    pseudo_entries: list[tuple[int, Candidate]] = []
    for ref_func in sorted(ref, key=lambda func: func.addr):
        if ref_func.addr in used_ref or ref_func.addr in ambiguous:
            continue
        if _top_available(
            candidates_by_ref.get(ref_func.addr, ()),
            used_our,
            ambiguity_margin,
        ):
            continue
        text = ref_pseudo.get(ref_func.addr)
        if not text:
            continue
        tokens = _normalized_pseudo(text)
        if not tokens:
            continue
        extra = _pseudo_candidates(
            ref_func,
            our_sorted,
            our_tokens,
            used_our,
            our_by_addr,
            tokens,
            pseudo_similarity,
        )
        if not extra:
            continue
        candidates_by_ref[ref_func.addr] = tuple(
            sorted(
                (*candidates_by_ref.get(ref_func.addr, ()), *extra),
                key=lambda candidate: (
                    -candidate.score,
                    abs(
                        ref_func.size
                        - our_by_addr[candidate.our_addr].size
                    ),
                    candidate.our_addr,
                ),
            )
        )
        pseudo_entries.extend((ref_func.addr, candidate) for candidate in extra)

    _greedy(
        pseudo_entries,
        candidates_by_ref,
        ref_by_addr,
        our_by_addr,
        key_for,
        pairs,
        by_ref,
        scores,
        used_ref,
        used_our,
        ambiguous,
        ambiguity_margin,
    )

    groups: dict[str, list[int]] = {}
    for ref_addr in sorted(pairs):
        groups.setdefault(key_for(ref_addr, pairs[ref_addr]), []).append(ref_addr)

    body_sets: list[tuple[int, ...]] = []
    for members in sorted(groups.values(), key=lambda group: group[0]):
        if len(members) < 2:
            continue
        body_sets.append(tuple(sorted(members)))
        for ref_addr in members:
            by_ref[ref_addr] = "body-set"

    return Pairing(
        pairs={ref_addr: pairs[ref_addr] for ref_addr in sorted(pairs)},
        by={ref_addr: by_ref[ref_addr] for ref_addr in sorted(by_ref)},
        score={ref_addr: scores[ref_addr] for ref_addr in sorted(scores)},
        candidates={
            ref_addr: candidates_by_ref[ref_addr]
            for ref_addr in sorted(candidates_by_ref)
            if candidates_by_ref[ref_addr]
        },
        ambiguous=tuple(sorted(ambiguous)),
        extras=tuple(
            sorted(func.addr for func in our if func.addr not in used_our)
        ),
        body_sets=tuple(body_sets),
    )
