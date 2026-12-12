"""Row assembly and the order block for ``funcover``.

One :class:`ModuleResult` is every column of ``reports/funcover.*`` for one
module. The row is assembled here from the pairing and the closure; the
Markdown renderer and the two report writers live in the same module so the
console and ``reports/funcover.md`` cannot drift apart.

**Denominator.** Every coverage figure is a percentage of
``keys.denominator`` = ``sum(ref procedure sizes) - 0xCC padding - jump
tables`` (the design's single definition). Bytes of ref ``.text`` outside every
procedure are not part of it: ``unassigned`` prints them separately so the
arithmetic of ``ref_text_bytes`` is visible, and they never enter a coverage
column. Padding and jump-table procedures are also dropped from the pair list
before any figure is computed -- their bodies can pair (``0xCC`` matches
``0xCC``), and counting them would let a coverage numerator reach past a
denominator that already subtracted them.

**Order block.** ``pairs_in_order`` aligns the paired functions by a
byte-weighted LCS over their body-key sequence (``sequence.weighted_key_lcs``),
ref address order against our address order. A class contributes the smallest
ref size among its pairs, so duplicate classes can never over-credit the chain
and a shape class whose members differ in length is weighted by its lightest
member. Pairs without a key carry no body-class evidence and are never in
order. ``order_bytes`` is the paired bytes and pair count outside that chain;
``order_loss`` is those bytes as a percentage of the denominator;
``coverage_partial_in_order`` is ``coverage_partial`` restricted to the chain.

``coverage_partial_in_order - text_score`` is the masking/shift/header
contribution and is deliberately not clamped: a reordered block can still feed
``score``'s block aligner, so a negative cell is a real reading and the report
explains it rather than rounding it away.

**Levels.** ``coverage`` and ``coverage_lower`` count level-1 (``exact``) pairs
only; ``coverage_partial`` adds the level-2 pairs at their block-LCS size. The
per-level counts are the level-2 source columns (``name_pairs``, ``shape_pairs``,
``order_pairs``) plus the level-1 count. ``exact_functions`` and ``exact_pairs``
are the same number: the pairing is one-to-one, so the function count behind
``coverage`` is the level-1 pair count. ``lower_functions`` is the surviving
subset that ``coverage_lower`` measures, so ``exact_functions >=
lower_functions`` holds by construction.

**Class counts.** ``unique_ref_bodies`` is the number of distinct ref body
classes the pair list records. ``unique_our_bodies`` is the number of distinct
our-side bodies those pairs identify: every level-1 pair's our body has the
pair's key, and a level-2 pair's our body is counted once because the pair list
records only the ref-side class. It is therefore an upper bound on the distinct
our bodies, never a lower one.

**Masking.** ``mask_uncertain`` is a per-module property of the 2019 targets
(``ENGINE`` has no ``.reloc``, the other three do). A 2019 module without
relocations cannot be normalized reliably, so its three headline coverage cells
are ``None`` and the writers print ``MASK-UNCERTAIN``. A 2007 module without
relocations is a broken input, never a silent zero: ``SetupError``.
"""

from __future__ import annotations

import bisect
import csv
import io
import math
import sys
from collections import Counter
from dataclasses import dataclass
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from funcmatch.errors import SetupError  # noqa: E402
from funcover import keys, sequence  # noqa: E402
from funcover.closure import Closure  # noqa: E402

#: The pairing levels ``Pair`` may carry, in strength order.
LEVELS = ("exact", "name-fp-size", "shape", "order")

MASK_UNCERTAIN = "MASK-UNCERTAIN"

#: ``pairing``'s block size; the decomposition must reproduce its block LCS.
CHUNK = 16

#: Reference-kind prefixes the closure reasons use.
UNVERIFIABLE_KINDS = ("branch", "iat", "data", "body")

#: Rows per table in the ``--match`` diagnostic expansion (with a count of
#: the rows left out, so the section stays readable on large modules).
DIAGNOSTIC_ROWS = 20


@dataclass(frozen=True)
class PairRecord:
    """One pair as the MD pair map shows it.

    ``body_class`` is the pair's ``Pair.key`` (the exact key, else the shape
    key, else ``""``); ``level`` is the pairing source, so a level-2 record is
    tagged ``name-fp-size``/``shape``/``order`` by construction.
    """

    ref_addr: int
    our_addr: int
    size: int
    our_size: int
    body_class: str
    level: str
    matched_bytes: int
    in_order: bool


@dataclass(frozen=True)
class UnmatchedRecord:
    """A ref function with no pair at any level, for the MD unmatched list."""

    ref_addr: int
    size: int
    body_class: str


@dataclass(frozen=True)
class ExactClassRecord:
    """One level-1 body class, for the ``--match exact`` expansion.

    ``ref_count``/``our_count`` are the class sizes on each side and ``paired``
    is their ``min``. ``shortfall_bytes`` is the ref bytes left out because the
    our side has fewer members: ``(ref_count - paired) * ref_size``.
    """

    body_class: str
    ref_count: int
    our_count: int
    paired: int
    bytes_covered: int
    shortfall_bytes: int


@dataclass(frozen=True)
class ScoreSplit:
    """The exact decomposition of ``coverage_partial_in_order - score``.

    ``pair_bytes`` is ``|P|``: the ref bytes of the pairs the order LCS keeps
    (all bytes of a level-1 pair, the matched block bytes of a level-2 pair).
    ``score_bytes`` is ``|S|``: every ref byte inside a code procedure whose
    *our* byte at the same ``.text`` section offset is equal -- the positional
    bytes ``score`` sees. ``intersection`` is ``|P n S|``; ``pair_only`` is
    ``|P \\ S|`` split by cause (``block`` level-2 pairs, ``mask`` level-1 pairs
    at the same section offset whose raw bytes differ, ``shift`` level-1 pairs
    at a different section offset, ``unknown`` the residual); ``score_only`` is
    ``|S \\ P|`` split into ``score_only_in_pairs`` and
    ``score_only_outside_pairs``.

    ``same_offset_score`` is ``100 * |S| / denominator``. The identity
    ``coverage_partial_in_order - same_offset_score == (|P| - |S|)/N`` is
    exact. The committed ``.text`` score is *block-aligned* (``compare.py``
    falls back to its 16-byte block matcher), so the published-score form needs
    the score's own credit: ``partial - .text score == (|P|-|S|)/N -
    (text_score - same_offset_score)``. ``section_matched_bytes``,
    ``section_same_offset_bytes`` and ``section_bytes`` are the committed
    score's numerator, its positional part and its denominator, and make that
    credit's block-alignment share explicit.
    """

    pair_bytes: int
    score_bytes: int
    intersection: int
    pair_only: int
    score_only: int
    pair_only_block: int
    pair_only_mask: int
    pair_only_shift: int
    pair_only_unknown: int
    score_only_in_pairs: int
    score_only_outside_pairs: int
    denominator: int
    same_offset_score: float
    section_matched_bytes: int | None = None
    section_same_offset_bytes: int | None = None
    section_bytes: int | None = None

    @property
    def section_same_offset_score(self) -> float | None:
        """The positional score over the whole ``.text`` section."""
        if not self.section_bytes:
            return None
        return 100.0 * (self.section_same_offset_bytes or 0) / self.section_bytes

    @property
    def block_align_credit(self) -> float | None:
        """The pp the committed score's block matcher adds over positional equality."""
        if not self.section_bytes or self.section_matched_bytes is None:
            return None
        positional = self.section_same_offset_bytes or 0
        return 100.0 * (self.section_matched_bytes - positional) / self.section_bytes


@dataclass(frozen=True)
class ModuleResult:
    """The funcover columns for one module.

    All coverage figures are percentages of ``denominator``; the ``*_bytes``
    fields are the underlying byte counts so the arithmetic stays checkable.
    ``closure`` is the :class:`~funcover.closure.Closure` behind
    ``coverage_lower`` (``None`` on a hand-built row), and ``mask_uncertain``
    marks a 2019 module whose relocations are absent.
    """

    module: str
    ref_text_bytes: int
    our_text_bytes: int
    denominator: int
    padding: int
    jump_tables: int
    unassigned: int
    coverage: float | None
    coverage_full_text: float | None
    coverage_lower: float | None
    coverage_partial: float | None
    coverage_partial_in_order: float | None
    text_score: float
    padding_score_share: float
    order_loss: float
    out_of_order_pairs: int
    out_of_order_bytes: int
    diff_unpaired_bytes: int
    diff_unpaired_share: float
    exact_functions: int
    lower_functions: int
    masked_internal_pairs: int
    unique_ref_bodies: int
    unique_our_bodies: int
    exact_pairs: int
    name_pairs: int
    shape_pairs: int
    order_pairs: int
    closure: Closure | None
    mask_uncertain: bool
    #: ``denominator - coverage_bytes``. It sits last with a default so a row
    #: can be hand-built for the writers without repeating the derived figure;
    #: :func:`assemble` always supplies it.
    unmatched_bytes: int = 0
    #: The pair map and unmatched list the MD deliverable needs; a hand-built
    #: row may leave them empty.
    pairs: tuple[PairRecord, ...] = ()
    unmatched: tuple[UnmatchedRecord, ...] = ()
    #: The level-1 class expansion behind ``--match exact``.
    exact_classes: tuple[ExactClassRecord, ...] = ()
    #: The gate's DIFF block-LCS estimate, bytes and percent of denominator.
    level2_estimate_bytes: int = 0
    level2_estimate: float | None = None
    #: The strict lower bound: closure-kept pairs with no unverifiable
    #: reference of any kind. ``lower_strict_drop_*`` is the cost of the
    #: unverifiable-is-not-a-violation rule; ruling 3 is its branch kind.
    coverage_lower_strict: float | None = None
    lower_strict_drop_pairs: int = 0
    lower_strict_drop_bytes: int = 0
    lower_unverifiable_pairs: int = 0
    lower_unverifiable_branch: int = 0
    lower_unverifiable_iat: int = 0
    lower_unverifiable_data: int = 0
    lower_unverifiable_body: int = 0
    lower_exclusive_branch: int = 0
    lower_exclusive_iat: int = 0
    lower_exclusive_data: int = 0
    lower_exclusive_body: int = 0
    #: ``coverage_partial_in_order - text_score`` in pp.
    partial_in_order_delta: float = 0.0
    #: ``text_score - same_offset_score``: the score's block-align/domain credit.
    score_alignment_gap: float = 0.0
    #: The exact partial-vs-score decomposition behind that delta.
    score_split: ScoreSplit | None = None


def _pct(part: float, whole: float) -> float:
    """``part`` as a percentage of ``whole``; an empty denominator is 0."""
    return 100.0 * part / whole if whole else 0.0


def mask_uncertain(module: str, ref_relocs, is_2019: bool) -> bool:
    """Whether the module's relocations are absent in a 2019-only way.

    ``LOCATION``, ``XINTERFACE`` and ``SOUNDSERVICE`` carry a ``.reloc``;
    ``ENGINE.exe`` does not, and a 2019 module without relocations gets
    ``MASK-UNCERTAIN``. A 2007 module without them is a hard error: its
    normalization would silently keep image-specific addresses.
    """
    if ref_relocs:
        return False
    if is_2019:
        return True
    raise SetupError(
        f"{module}: the reference image has no .reloc entries; "
        "a 2007 module cannot be normalized without them"
    )


def _class_weights(pairs) -> dict[str, int]:
    """The byte weight of each body class: the lightest ref size in it.

    Equal bodies are interchangeable, so a class is one weight; taking the
    minimum means a duplicate or a mixed-length shape class can never make the
    chain claim more bytes than its pairs hold.
    """
    weights: dict[str, int] = {}
    for pair in pairs:
        if not pair.key:
            continue
        size = max(0, pair.size)
        if pair.key not in weights or size < weights[pair.key]:
            weights[pair.key] = size
    return weights


def pairs_in_order(pairs) -> set[int]:
    """Ref addresses on the byte-weighted key LCS of the pair list.

    ``pairs`` are read as two address-ordered ``(address, key)`` sequences and
    aligned by ``sequence.weighted_key_lcs``; the matched columns are the
    pairs in ref order. A pair with no key is excluded, because without a body
    class nothing places it in the sequence.
    """
    keyed = [pair for pair in pairs if pair.key]
    if not keyed:
        return set()
    ref_seq = [
        (pair.ref_addr, pair.key)
        for pair in sorted(keyed, key=lambda pair: pair.ref_addr)
    ]
    our_seq = [
        (pair.our_addr, pair.key)
        for pair in sorted(keyed, key=lambda pair: pair.our_addr)
    ]
    matched = sequence.weighted_key_lcs(ref_seq, our_seq, _class_weights(keyed))
    return {ref_addr for ref_addr, _our_addr in matched}


def order_bytes(pairs, in_order) -> tuple[int, int]:
    """Paired ref bytes and pair count outside ``in_order``."""
    outside = [pair for pair in pairs if pair.ref_addr not in in_order]
    return sum(pair.size for pair in outside), len(outside)


def _figures(
    coverage_bytes: int,
    lower_bytes: int,
    partial_bytes: int,
    denominator: int,
    uncertain: bool,
) -> tuple[float | None, float | None, float | None]:
    """The three headline coverage cells, blanked for ``MASK-UNCERTAIN``."""
    if uncertain:
        return None, None, None
    return (
        _pct(coverage_bytes, denominator),
        _pct(lower_bytes, denominator),
        _pct(partial_bytes, denominator),
    )


def _class_counts(pairs) -> tuple[int, int]:
    """Distinct ref classes and distinct our bodies the pair list identifies."""
    ref_classes = {pair.key for pair in pairs if pair.key}
    # A level-1 pair's our body has the pair key by construction; a level-2
    # pair's our body class is not recorded, so it counts once.
    our_bodies = {
        pair.key for pair in pairs if pair.key and pair.level == "exact"
    }
    our_bodies_count = len(our_bodies) + sum(
        1 for pair in pairs if pair.level != "exact"
    )
    return len(ref_classes), our_bodies_count


def code_pairs(pairs, excluded: keys.Excluded) -> list:
    """Pairs whose ref function is not a non-code procedure.

    Padding and jump-table procedures are already out of the denominator, so
    they cannot be in a numerator, the order block or the pair map either.
    """
    excluded_addrs = set(excluded.padding_addrs) | set(excluded.jump_table_addrs)
    return [
        pair
        for pair in sorted(pairs, key=lambda pair: pair.ref_addr)
        if pair.ref_addr not in excluded_addrs
    ]


def _text_section(image):
    for section in image.sections:
        if section.name.casefold() == ".text":
            return section
    raise SetupError(f"{getattr(image, 'path', 'image')}: no .text section")


def _matched_offsets(a: bytes, b: bytes, count: int) -> list[int]:
    """Ref-body offsets of the block LCS bytes ``pairing`` counts.

    Reproduces ``pairing.block_lcs_bytes`` position by position: an identical
    body is all bytes, a body that fits in one block is compared byte for byte,
    otherwise only full equal 16-byte blocks count. The result is truncated to
    ``count`` (the pair's ``matched_bytes``), so ``|P|`` equals the
    ``coverage_partial_in_order`` numerator exactly.
    """
    if not a or not b or count <= 0:
        return []
    span = min(len(a), len(b))
    if a == b:
        return list(range(span))[:count]
    if len(a) <= CHUNK and len(b) <= CHUNK:
        positions = [index for index in range(span) if a[index] == b[index]]
    else:
        blocks_a = [a[i:i + CHUNK] for i in range(0, len(a), CHUNK)]
        blocks_b = [b[i:i + CHUNK] for i in range(0, len(b), CHUNK)]
        positions = []
        # ``SequenceMatcher`` is what ``pairing.block_lcs_bytes`` uses, so the
        # decomposition cannot drift from the column it explains.
        from difflib import SequenceMatcher

        for tag, i1, i2, _j1, _j2 in SequenceMatcher(
            None, blocks_a, blocks_b, autojunk=False
        ).get_opcodes():
            if tag != "equal":
                continue
            for index in range(i1, i2):
                start = index * CHUNK
                positions.extend(range(start, min(start + CHUNK, len(a))))
    return positions[:count]


class _PairRanges:
    """Address-range lookup over a pair list (overlaps allowed)."""

    def __init__(self, pairs):
        ordered = sorted(
            (
                (pair.ref_addr, pair.ref_addr + max(0, pair.size), pair)
                for pair in pairs
            ),
            key=lambda item: item[0],
        )
        self.starts = [item[0] for item in ordered]
        self.ends = [item[1] for item in ordered]
        self.values = [item[2] for item in ordered]
        prefix: list[int] = []
        best = 0
        for end in self.ends:
            best = max(best, end)
            prefix.append(best)
        self._prefix_end = prefix

    def containing(self, addr: int):
        position = bisect.bisect_right(self.starts, addr) - 1
        if position < 0 or self._prefix_end[position] <= addr:
            return None
        while position >= 0 and self._prefix_end[position] > addr:
            if addr < self.ends[position]:
                return self.values[position]
            position -= 1
        return None


def _unverifiable_counts(unverifiable) -> tuple[dict[str, int], dict[str, int]]:
    """Overlapping and exclusive per-kind counts of a reason map.

    ``kinds`` counts a pair once per kind it touches. ``exclusive`` counts a
    pair under its only kind -- any number of reasons within that kind -- so
    the two views cannot be confused.
    """
    kinds: dict[str, int] = {}
    exclusive: dict[str, int] = {}
    for reasons in unverifiable.values():
        present = {reason.split(":", 1)[0] for reason in reasons}
        for kind in present:
            kinds[kind] = kinds.get(kind, 0) + 1
        if len(present) == 1:
            kind = next(iter(present))
            exclusive[kind] = exclusive.get(kind, 0) + 1
    return kinds, exclusive


def score_split(
    pairs,
    in_order,
    ref_image,
    our_image,
    funcs,
    excluded: keys.Excluded,
    ref_bodies,
    our_bodies,
    *,
    section_matched_bytes: int | None = None,
    section_same_offset_bytes: int | None = None,
    section_bytes: int | None = None,
) -> ScoreSplit:
    """Classify the denominator bytes into ``P`` and ``S`` and split them.

    ``P`` is every ref byte of a pair in ``in_order`` (a level-1 pair's whole
    size, a level-2 pair's matched block bytes). ``S`` is every ref byte inside
    a code procedure whose our-side byte at the same ``.text`` section offset is
    equal. ``in_order`` is the report's key-LCS set and ``ref_bodies`` /
    ``our_bodies`` are the body maps ``pairing`` used, so ``|P|`` is exactly
    the row's ``coverage_partial_in_order`` numerator.

    The optional ``section_*`` terms are ``compare.py``'s matched bytes, its
    positional component and its section size; they let the writer quantify the
    part of ``text_score - same_offset_score`` that is block-alignment credit
    rather than domain/dilution.
    """
    in_order = set(in_order)
    kept = [pair for pair in pairs if pair.ref_addr in in_order]

    # P and S are multisets: the denominator sums procedure sizes and
    # coverage_partial_in_order sums pair sizes, so an overlapping dump chunk
    # is counted on both sides. The multiset difference is what makes the
    # identity exact on such a dump.
    pair_counts: Counter = Counter()
    owner: dict[int, object] = {}
    for pair in kept:
        if pair.level == "exact":
            for addr in range(pair.ref_addr, pair.ref_addr + max(0, pair.size)):
                pair_counts[addr] += 1
                owner.setdefault(addr, pair)
        else:
            ref_body = ref_bodies.get(pair.ref_addr, b"")
            our_body = our_bodies.get(pair.our_addr, b"")
            for offset in _matched_offsets(
                ref_body, our_body, pair.matched_bytes
            ):
                addr = pair.ref_addr + offset
                pair_counts[addr] += 1
                owner.setdefault(addr, pair)
    pair_bytes = sum(pair_counts.values())
    if pair_bytes != sum(pair.matched_bytes for pair in kept):
        raise SetupError(
            "score decomposition: |P| does not equal the in-order pair bytes"
        )

    ref_section = _text_section(ref_image)
    our_section = _text_section(our_image)
    excluded_addrs = set(excluded.padding_addrs) | set(excluded.jump_table_addrs)
    ref_data = ref_image.data
    our_data = our_image.data
    score_counts: Counter = Counter()
    for func in funcs:
        if func.addr in excluded_addrs or func.size <= 0:
            continue
        rva = func.addr - ref_image.image_base
        ref_rel = rva - ref_section.va
        our_rel = rva - our_section.va
        low = max(0, -ref_rel, -our_rel)
        high = min(
            func.size,
            ref_section.raw_size - ref_rel,
            our_section.raw_size - our_rel,
        )
        if high <= low:
            continue
        ref_offset = ref_section.raw_off + ref_rel
        our_offset = our_section.raw_off + our_rel
        for index in range(low, high):
            left = ref_offset + index
            right = our_offset + index
            if (
                left < len(ref_data)
                and right < len(our_data)
                and ref_data[left] == our_data[right]
            ):
                score_counts[func.addr + index] += 1

    pair_only = sum(
        max(0, count - score_counts.get(addr, 0))
        for addr, count in pair_counts.items()
    )
    score_only = sum(
        max(0, count - pair_counts.get(addr, 0))
        for addr, count in score_counts.items()
    )
    intersection = pair_bytes - pair_only
    block = mask = shift = 0
    for addr, count in pair_counts.items():
        surplus = count - score_counts.get(addr, 0)
        if surplus <= 0:
            continue
        pair = owner[addr]
        if pair.level != "exact":
            block += surplus
        elif (
            pair.our_addr - our_image.image_base
            == pair.ref_addr - ref_image.image_base
        ):
            # Same section offset: the raw difference is a masked address.
            mask += surplus
        else:
            shift += surplus
    unknown = pair_only - block - mask - shift

    ranges = _PairRanges(pairs)
    in_order_level2 = {
        pair.ref_addr for pair in kept if pair.level != "exact"
    }
    score_only_in_pairs = score_only_outside_pairs = 0
    for addr, count in score_counts.items():
        surplus = count - pair_counts.get(addr, 0)
        if surplus <= 0:
            continue
        pair = ranges.containing(addr)
        if pair is None:
            score_only_outside_pairs += surplus
        elif pair.level != "exact" and pair.ref_addr in in_order_level2:
            # A level-2 pair's unmatched block is not a matched pair byte.
            score_only_outside_pairs += surplus
        else:
            score_only_in_pairs += surplus

    denominator = keys.denominator(funcs, excluded)
    return ScoreSplit(
        pair_bytes=pair_bytes,
        score_bytes=sum(score_counts.values()),
        intersection=intersection,
        pair_only=pair_only,
        score_only=score_only,
        pair_only_block=block,
        pair_only_mask=mask,
        pair_only_shift=shift,
        pair_only_unknown=unknown,
        score_only_in_pairs=score_only_in_pairs,
        score_only_outside_pairs=score_only_outside_pairs,
        denominator=denominator,
        same_offset_score=_pct(sum(score_counts.values()), denominator),
        section_matched_bytes=section_matched_bytes,
        section_same_offset_bytes=section_same_offset_bytes,
        section_bytes=section_bytes,
    )


def assert_score_split(
    split: ScoreSplit, partial_in_order: float, text_score: float
) -> None:
    """Assert the decomposition identities; a failure stops the run.

    The first identity is the plan's ``(|P|-|S|)/N`` form against the
    same-offset score (which is the only score ``S`` can be compared with,
    because it is positional). The second is the published ``.text`` score
    form: the committed score adds its own block-alignment credit
    ``text_score - same_offset_score``, so it cannot equal ``|S|/N``. Both are
    asserted exactly; the credit is printed, never absorbed.
    """
    if split.intersection + split.pair_only != split.pair_bytes:
        raise SetupError("score decomposition: |P n S| + |P \\ S| != |P|")
    if split.intersection + split.score_only != split.score_bytes:
        raise SetupError("score decomposition: |P n S| + |S \\ P| != |S|")
    if (
        split.pair_only_block
        + split.pair_only_mask
        + split.pair_only_shift
        + split.pair_only_unknown
        != split.pair_only
    ):
        raise SetupError("score decomposition: the P\\S categories do not sum")
    if (
        split.score_only_in_pairs + split.score_only_outside_pairs
        != split.score_only
    ):
        raise SetupError("score decomposition: the S\\P categories do not sum")
    pair_only_pp = _pct(split.pair_only - split.score_only, split.denominator)
    if not math.isclose(
        partial_in_order - split.same_offset_score,
        pair_only_pp,
        abs_tol=1e-9,
    ):
        raise SetupError(
            "score decomposition identity failed: "
            f"{partial_in_order} - {split.same_offset_score} != {pair_only_pp}"
        )
    if not math.isclose(
        partial_in_order - text_score,
        pair_only_pp - (text_score - split.same_offset_score),
        abs_tol=1e-9,
    ):
        raise SetupError(
            "published-score decomposition identity failed: "
            f"{partial_in_order} - {text_score} != {pair_only_pp} - "
            f"({text_score} - {split.same_offset_score})"
        )
    if split.section_bytes:
        measured = 100.0 * (split.section_matched_bytes or 0) / split.section_bytes
        if abs(measured - text_score) > 0.00005:
            raise SetupError(
                "score decomposition: the measured section score "
                f"{measured} does not reproduce the committed .text score "
                f"{text_score}"
            )


def assert_lower_bound(
    coverage_lower_strict: float | None,
    coverage_lower: float | None,
    coverage: float | None,
) -> None:
    """Assert ``coverage_lower_strict <= coverage_lower <= coverage``.

    The strict pairs are a subset of the closure-kept pairs, so this can only
    fail when hand-built or future inputs disagree. A failure stops the run
    instead of publishing an impossible ordering.
    """
    if coverage_lower is None or coverage_lower_strict is None:
        return
    if coverage_lower_strict > coverage_lower:
        raise SetupError(
            "coverage_lower_strict "
            f"{coverage_lower_strict:.4f} > coverage_lower "
            f"{coverage_lower:.4f}"
        )
    if coverage is not None and (
        coverage_lower > coverage or coverage_lower_strict > coverage
    ):
        raise SetupError(
            "the lower bounds exceed coverage: "
            f"strict {coverage_lower_strict:.4f}, lower "
            f"{coverage_lower:.4f}, coverage {coverage:.4f}"
        )


def assemble(
    module: str,
    ref_text_bytes: int,
    our_text_bytes: int,
    text_score: float,
    pairs,
    closure: Closure,
    excluded: keys.Excluded,
    ref_funcs,
    matched_internal,
    mask_uncertain: bool,
    padding_matched_bytes: int,
    *,
    in_order: set[int] | None = None,
    ref_classes: dict[int, str] | None = None,
    our_classes: dict[int, str] | None = None,
    our_funcs=None,
    score_text_bytes: int | None = None,
    unassigned: int | None = None,
    level2_estimate_bytes: int = 0,
    score_decomposition: ScoreSplit | None = None,
) -> ModuleResult:
    """Build one module's row; see the module docstring for each column.

    ``pairs`` is the full pairing (level 1 and level 2), ``closure`` the
    level-1 target closure behind ``coverage_lower`` and ``ref_funcs`` the ref
    procedure table. ``matched_internal`` is
    ``pairing.internal_branch_only_pairs``' tuple (the pairs the gate would
    call EXACT but the stricter exact key splits), and
    ``padding_matched_bytes`` is how many non-code ref bytes happen to match
    at the same offsets (the ``score`` contribution ``padding_score_share``).

    ``in_order`` is the byte-weighted key-LCS result the caller already
    measured; omitted, it is computed here over the same code pairs (the
    tests' path). ``ref_classes``/``our_classes`` supply the class columns of
    the unmatched list and the ``--match exact`` class expansion;
    ``our_funcs`` supplies the our-side size column of the ``--match shape``
    expansion. ``score_text_bytes`` is ``max(vsize, raw_size)`` of ref
    ``.text``, the denominator ``compare.py`` scores; omitted,
    ``ref_text_bytes`` is used. ``unassigned`` is the CLI's measured union of
    ``.text`` ranges outside every procedure; omitted, it falls back to
    ``ref_text_bytes - sum(procedure sizes)`` for hand-built test rows.
    ``level2_estimate_bytes`` is the gate's DIFF block-LCS estimate the CLI
    reads when ``reports/functions/<module>.csv`` exists.
    """
    funcs = list(ref_funcs)
    pair_list = code_pairs(pairs, excluded)

    counts = Counter(pair.level for pair in pair_list)
    unknown = set(counts) - set(LEVELS)
    if unknown:
        raise ValueError(f"unknown pairing level(s): {sorted(unknown)}")

    exact = [pair for pair in pair_list if pair.level == "exact"]
    coverage_bytes = sum(pair.size for pair in exact)
    partial_bytes = sum(pair.matched_bytes for pair in pair_list)

    kept = set(closure.kept)
    lower = [pair for pair in exact if pair.ref_addr in kept]
    lower_bytes = sum(pair.size for pair in lower)
    unverifiable = dict(closure.unverifiable)
    unverifiable_lower = {
        pair.ref_addr: unverifiable[pair.ref_addr]
        for pair in lower
        if pair.ref_addr in unverifiable
    }
    strict = [pair for pair in lower if pair.ref_addr not in unverifiable_lower]
    strict_bytes = sum(pair.size for pair in strict)
    # Recompute over the code pairs: a closure can keep a padding pair, and its
    # kinds must not enter a coverage-adjacent column.
    kinds, exclusive = _unverifiable_counts(unverifiable_lower)

    denominator = keys.denominator(funcs, excluded)

    if in_order is None:
        in_order = pairs_in_order(pair_list)
    else:
        in_order = set(in_order)
    out_of_order_bytes, out_of_order_pairs = order_bytes(pair_list, in_order)
    in_order_partial_bytes = sum(
        pair.matched_bytes for pair in pair_list if pair.ref_addr in in_order
    )

    excluded_addrs = set(excluded.padding_addrs) | set(excluded.jump_table_addrs)
    paired_ref = {pair.ref_addr for pair in pair_list}
    diff_unpaired_bytes = sum(
        func.size
        for func in funcs
        if func.addr not in paired_ref and func.addr not in excluded_addrs
    )
    unassigned = (
        ref_text_bytes - sum(func.size for func in funcs)
        if unassigned is None
        else unassigned
    )

    classes = dict(ref_classes or {})
    our_class_map = dict(our_classes or {})
    our_sizes = {
        func.addr: func.size for func in (our_funcs or ())
    }
    pair_records = tuple(
        PairRecord(
            pair.ref_addr,
            pair.our_addr,
            pair.size,
            our_sizes.get(pair.our_addr, 0),
            pair.key,
            pair.level,
            pair.matched_bytes,
            pair.ref_addr in in_order,
        )
        for pair in pair_list
    )
    unmatched_records = tuple(
        UnmatchedRecord(
            func.addr,
            func.size,
            classes.get(func.addr, ""),
        )
        for func in funcs
        if func.addr not in paired_ref and func.addr not in excluded_addrs
    )

    # Level-1 classes: ref/our member counts come from the callers' key maps,
    # so a duplicate class shows how many ref bodies the min() left uncovered.
    ref_class_counts = Counter(
        key for addr, key in classes.items() if addr not in excluded_addrs
    )
    our_class_counts = Counter(our_class_map.values())
    exact_groups: dict[str, list] = {}
    for pair in exact:
        exact_groups.setdefault(pair.key, []).append(pair)
    exact_class_records = tuple(
        ExactClassRecord(
            key,
            ref_class_counts.get(key, len(group)),
            our_class_counts.get(key, len(group)),
            len(group),
            sum(pair.size for pair in group),
            max(0, ref_class_counts.get(key, len(group)) - len(group))
            * group[0].size,
        )
        for key, group in exact_groups.items()
    )

    coverage, coverage_lower, coverage_partial = _figures(
        coverage_bytes, lower_bytes, partial_bytes, denominator, mask_uncertain
    )
    coverage_lower_strict = (
        None if mask_uncertain else _pct(strict_bytes, denominator)
    )
    assert_lower_bound(coverage_lower_strict, coverage_lower, coverage)
    in_order_pct = _pct(in_order_partial_bytes, denominator)
    if score_decomposition is not None:
        if score_decomposition.denominator != denominator:
            raise SetupError(
                "score decomposition denominator does not match the row's"
            )
        if score_decomposition.pair_bytes != in_order_partial_bytes:
            raise SetupError(
                "score decomposition |P| does not match the "
                "coverage_partial_in_order numerator"
            )
        assert_score_split(score_decomposition, in_order_pct, text_score)
    unique_ref_bodies, unique_our_bodies = _class_counts(pair_list)
    score_bytes = ref_text_bytes if score_text_bytes is None else score_text_bytes

    return ModuleResult(
        module=module,
        ref_text_bytes=ref_text_bytes,
        our_text_bytes=our_text_bytes,
        denominator=denominator,
        padding=excluded.padding,
        jump_tables=excluded.jump_tables,
        unassigned=unassigned,
        coverage=coverage,
        coverage_full_text=_pct(coverage_bytes, ref_text_bytes),
        coverage_lower=coverage_lower,
        coverage_partial=coverage_partial,
        coverage_partial_in_order=in_order_pct,
        text_score=text_score,
        padding_score_share=_pct(padding_matched_bytes, score_bytes),
        order_loss=_pct(out_of_order_bytes, denominator),
        out_of_order_pairs=out_of_order_pairs,
        out_of_order_bytes=out_of_order_bytes,
        unmatched_bytes=denominator - coverage_bytes,
        diff_unpaired_bytes=diff_unpaired_bytes,
        diff_unpaired_share=_pct(diff_unpaired_bytes, denominator),
        exact_functions=len(exact),
        lower_functions=len(lower),
        masked_internal_pairs=len(tuple(matched_internal)),
        unique_ref_bodies=unique_ref_bodies,
        unique_our_bodies=unique_our_bodies,
        exact_pairs=counts.get("exact", 0),
        name_pairs=counts.get("name-fp-size", 0),
        shape_pairs=counts.get("shape", 0),
        order_pairs=counts.get("order", 0),
        closure=closure,
        mask_uncertain=mask_uncertain,
        pairs=pair_records,
        unmatched=unmatched_records,
        exact_classes=exact_class_records,
        level2_estimate_bytes=level2_estimate_bytes,
        level2_estimate=_pct(level2_estimate_bytes, denominator),
        coverage_lower_strict=coverage_lower_strict,
        lower_strict_drop_pairs=len(lower) - len(strict),
        lower_strict_drop_bytes=lower_bytes - strict_bytes,
        lower_unverifiable_pairs=len(unverifiable_lower),
        lower_unverifiable_branch=kinds.get("branch", 0),
        lower_unverifiable_iat=kinds.get("iat", 0),
        lower_unverifiable_data=kinds.get("data", 0),
        lower_unverifiable_body=kinds.get("body", 0),
        lower_exclusive_branch=exclusive.get("branch", 0),
        lower_exclusive_iat=exclusive.get("iat", 0),
        lower_exclusive_data=exclusive.get("data", 0),
        lower_exclusive_body=exclusive.get("body", 0),
        partial_in_order_delta=in_order_pct - text_score,
        score_alignment_gap=(
            text_score - score_decomposition.same_offset_score
            if score_decomposition is not None
            else 0.0
        ),
        score_split=score_decomposition,
    )


# ---------------------------------------------------------------------------
# Reports


#: CSV columns, in the order the design lists them.
CSV_COLUMNS = (
    "module",
    "ref_text_bytes",
    "our_text_bytes",
    "denominator",
    "padding",
    "jump_tables",
    "unassigned",
    "coverage",
    "coverage_full_text",
    "coverage_lower",
    "coverage_lower_strict",
    "coverage_partial",
    "level2_estimate_bytes",
    "level2_estimate",
    "coverage_partial_in_order",
    "partial_in_order_delta",
    "text_score",
    "score_same_offset",
    "score_alignment_gap",
    "padding_score_share",
    "order_loss",
    "out_of_order_pairs",
    "out_of_order_bytes",
    "unmatched_bytes",
    "diff_unpaired_bytes",
    "diff_unpaired_share",
    "exact_functions",
    "lower_functions",
    "lower_strict_drop_pairs",
    "lower_strict_drop_bytes",
    "lower_unverifiable_pairs",
    "lower_unverifiable_branch",
    "lower_unverifiable_iat",
    "lower_unverifiable_data",
    "lower_unverifiable_body",
    "lower_exclusive_branch",
    "lower_exclusive_iat",
    "lower_exclusive_data",
    "lower_exclusive_body",
    "masked_internal_pairs",
    "unique_ref_bodies",
    "unique_our_bodies",
    "exact_pairs",
    "name_pairs",
    "shape_pairs",
    "order_pairs",
    "partial_in_order_bytes",
    "score_same_offset_bytes",
    "pair_and_score_bytes",
    "pair_only_bytes",
    "score_only_bytes",
    "pair_only_block",
    "pair_only_mask",
    "pair_only_shift",
    "pair_only_unknown",
    "score_only_in_pairs",
    "score_only_outside_pairs",
    "mask_uncertain",
)

#: CSV columns that live on the :class:`ScoreSplit`, not on the row.
SPLIT_COLUMNS = {
    "partial_in_order_bytes": "pair_bytes",
    "score_same_offset_bytes": "score_bytes",
    "pair_and_score_bytes": "intersection",
    "pair_only_bytes": "pair_only",
    "score_only_bytes": "score_only",
    "pair_only_block": "pair_only_block",
    "pair_only_mask": "pair_only_mask",
    "pair_only_shift": "pair_only_shift",
    "pair_only_unknown": "pair_only_unknown",
    "score_only_in_pairs": "score_only_in_pairs",
    "score_only_outside_pairs": "score_only_outside_pairs",
    "score_same_offset": "same_offset_score",
}

#: The phase names the CLI times, in display order.
PHASES = ("keys", "pairing", "closure", "order", "report")


def _csv_value(value: object) -> str:
    """One CSV cell; ``None`` is an empty cell, not the string ``"None"``."""
    return "" if value is None else str(value)


def _num(value: float | None, digits: int = 2) -> str:
    """A Markdown number cell; a blank headline cell stays blank."""
    return "" if value is None else f"{value:.{digits}f}"


def _cell(value: object) -> str:
    """One Markdown table cell, with pipes escaped and newlines flattened."""
    text = " ".join(str(value).splitlines())
    return text.replace("|", "\\|")


def _mask_marker(result: ModuleResult) -> str:
    return MASK_UNCERTAIN if result.mask_uncertain else ""


def _addr(value: int) -> str:
    return f"0x{value:08X}"


def render_table(results: list[ModuleResult] | tuple[ModuleResult, ...]) -> str:
    """The console/Markdown table, one row per module in caller order."""
    header = (
        "| module | ref .text | our .text | denominator | padding | jump "
        "tables | unassigned | coverage | coverage_full_text | coverage_lower "
        "| coverage_lower_strict | coverage_partial | level2 estimate "
        "(bytes/%) | coverage_partial_in_order | in-order - score | "
        ".text score | padding share | order_loss "
        "| unmatched bytes | diff unpaired (bytes/share) | out-of-order "
        "(pairs/bytes) | mask |"
    )
    rule = "| " + " | ".join(["---"] * 22) + " |"
    lines = [header, rule]
    for result in results:
        lines.append(
            "| {module} | {ref} | {our} | {denominator} | {padding} | "
            "{jump} | {unassigned} | {coverage} | {full} | {lower} | "
            "{strict} | {partial} | {estimate}/{estimate_pct} | {in_order} | "
            "{delta} | {score} | "
            "{padding_share} | {order} | "
            "{unmatched} | {diff_bytes}/{diff_share} | {out_pairs}/{out_bytes} "
            "| {mask} |".format(
                module=_cell(result.module),
                ref=result.ref_text_bytes,
                our=result.our_text_bytes,
                denominator=result.denominator,
                padding=result.padding,
                jump=result.jump_tables,
                unassigned=result.unassigned,
                coverage=_num(result.coverage),
                full=_num(result.coverage_full_text),
                lower=_num(result.coverage_lower),
                strict=_num(result.coverage_lower_strict),
                partial=_num(result.coverage_partial),
                estimate=result.level2_estimate_bytes,
                estimate_pct=_num(result.level2_estimate),
                in_order=_num(result.coverage_partial_in_order),
                delta=_num(result.partial_in_order_delta),
                score=_num(result.text_score),
                padding_share=_num(result.padding_score_share),
                order=_num(result.order_loss),
                unmatched=result.unmatched_bytes,
                diff_bytes=result.diff_unpaired_bytes,
                diff_share=_num(result.diff_unpaired_share),
                out_pairs=result.out_of_order_pairs,
                out_bytes=result.out_of_order_bytes,
                mask=_mask_marker(result),
            )
        )
    return "\n".join(lines)


def render_timings(timings: dict[str, dict[str, float]]) -> str:
    """The per-phase timing table, one row per module in caller order."""
    header = "| module | " + " | ".join(PHASES) + " | total |"
    rule = "| " + " | ".join(["---"] * (len(PHASES) + 2)) + " |"
    lines = [header, rule]
    for module, phases in timings.items():
        values = [phases.get(phase, 0.0) for phase in PHASES]
        total = sum(values)
        lines.append(
            "| {module} | {phases} | {total:.3f} |".format(
                module=_cell(module),
                phases=" | ".join(f"{value:.3f}" for value in values),
                total=total,
            )
        )
    return "\n".join(lines)


def _class_prefix(key: str) -> str:
    """A readable class identity: the key prefix, elided when long."""
    return key[:32] + ("..." if len(key) > 32 else "")


def _ratio(part: int, whole: int) -> str:
    """``part`` as a percentage of ``whole`` for the level-2 ratio column."""
    return f"{100.0 * part / whole:.2f}%" if whole else "0.00%"


def _exact_expansion(result: ModuleResult) -> list[str]:
    """The ``--match exact`` section: largest level-1 classes.

    Duplicate/thunk classes inflate ``coverage`` via
    ``min(|ref class|, |our class|)``; this table shows the ref and our member
    counts, the paired minimum, the bytes counted and the ref bytes the
    minimum leaves out.
    """
    lines = [
        "#### Diagnostic expansion: exact classes (`--match exact`)",
        "",
        "Level-1 body classes with the most ref members first (then bytes "
        "covered); `ref`/`our` are class sizes, `pairs` is `min`, and "
        "`min shortfall` is the ref bytes the our-side class size leaves "
        "uncovered.",
        "",
    ]
    records = sorted(
        result.exact_classes,
        key=lambda item: (
            -item.ref_count, -item.bytes_covered, item.body_class
        ),
    )
    if not records:
        lines.extend(["None.", ""])
        return lines
    lines.extend([
        "| class | ref | our | pairs | bytes covered | min shortfall |",
        "| --- | --- | --- | --- | --- | --- |",
    ])
    for item in records[:DIAGNOSTIC_ROWS]:
        lines.append(
            f"| {_cell(_class_prefix(item.body_class))} | {item.ref_count} | "
            f"{item.our_count} | {item.paired} | {item.bytes_covered} | "
            f"{item.shortfall_bytes} |"
        )
    hidden = len(records) - DIAGNOSTIC_ROWS
    if hidden > 0:
        lines.append(f"| ... {hidden} more exact classes | | | | | |")
    lines.append("")
    return lines


def _level2_expansion(result: ModuleResult) -> list[str]:
    """The ``--match shape`` section: level-2 pairs by source and ratio."""
    lines = [
        "#### Diagnostic expansion: level-2 pairs (`--match shape`)",
        "",
        "Level-2 pairs by source, sorted by matched bytes. `ratio` is "
        "`matched_bytes / ref size`; the source is the pairing evidence, not "
        "a claim that the bodies are identical.",
        "",
    ]
    for source in ("shape", "name-fp-size", "order"):
        group = sorted(
            (pair for pair in result.pairs if pair.level == source),
            key=lambda pair: (-pair.matched_bytes, pair.ref_addr),
        )
        lines.extend([f"##### {source}", ""])
        if not group:
            lines.extend(["None.", ""])
            continue
        lines.extend([
            "| ref_addr | our_addr | ref size | our size | matched bytes | ratio |",
            "| --- | --- | --- | --- | --- | --- |",
        ])
        for pair in group[:DIAGNOSTIC_ROWS]:
            lines.append(
                f"| {_addr(pair.ref_addr)} | {_addr(pair.our_addr)} | "
                f"{pair.size} | {pair.our_size} | {pair.matched_bytes} | "
                f"{_ratio(pair.matched_bytes, pair.size)} |"
            )
        hidden = len(group) - DIAGNOSTIC_ROWS
        if hidden > 0:
            lines.append(f"| ... {hidden} more {source} pairs | | | | | |")
        lines.append("")
    return lines


def _diagnostics(result: ModuleResult, match: str) -> list[str]:
    """The per-module section selected by ``--match``.

    ``exact`` expands level-1 classes; ``shape`` expands every level-2 pair
    by source with its matched ratio. The two sections are deliberately
    different content, and neither feeds a headline cell.
    """
    if match == "shape":
        return _level2_expansion(result)
    return _exact_expansion(result)


def _method_note(match: str) -> list[str]:
    """The method note: subtractions, divergence, level sources, masking."""
    return [
        "## Method",
        "",
        "- **Denominator.** Ref procedure sizes minus `0xCC` padding procedures "
        "and jump tables. Ref `.text` bytes outside every procedure "
        "(`unassigned`) are excluded from the denominator and from every "
        "coverage column; `denominator + padding + jump_tables + unassigned = "
        "max(VirtualSize, raw_size)`, while `ref_text_bytes` is the VirtualSize "
        "alone.",
        "- **`body:undecodable`.** A ref body that capstone cannot decode is "
        "kept by the closure and counted as unverifiable (`body:undecodable`), "
        "never silently verified and never dropped.",
        "- **Cascade.** `cascade` counts pairs whose verdict changed after the "
        "first closure pass (removed, or verified -> unverifiable). The module "
        "block splits removed pairs into first-pass and cascade removals; the "
        "first-pass drops are not caused by an earlier removal.",
        "- **Class counts.** `unique_ref_bodies` is exact; "
        "`unique_our_bodies` is an upper bound (the pair list records the "
        "ref-side class only, so a level-2 pair's our body counts once).",
        "- **`diff_unpaired`.** Ref bytes in functions with no pair at any "
        "level, relative to the denominator: the part level 2 cannot reach and "
        "the reason `coverage_partial` can fall below the `.text` score.",
        "- **Level-2 estimate.** The `level2 estimate` column sums the gate's "
        "16-byte block match (`compare._block_align`) over its `DIFF` pairs "
        "(read from `reports/functions/<module>.csv` when present) as a "
        "percentage of the same denominator; it is the independent estimate "
        "next to the tool's own `coverage_partial`.",
        "- **Normalization divergence.** A relocation slot and an absolute "
        "`[disp32]` of width 4 are masked, and a branch leaving the body has "
        "its immediate masked. A branch inside the body keeps its encoded "
        "width and carries the relative offset, whereas `funcmatch` masks "
        "every branch immediate; `masked_internal_pairs` is the number of "
        "pairs that internal-branch rule splits (the gate would call them "
        "EXACT).",
        "- **Level 2 sources.** `name-fp-size` first, then `shape`, with "
        "`order` only as a tie-break and last fallback: `order.align_functions` "
        "is order-preserving, which is exactly the signal this metric looks "
        "past. The `--match` flag changes only which source is expanded in "
        "this diagnostic text, never a headline cell.",
        f"- **Diagnostic expansion.** `--match {match}`; `coverage`, "
        "`coverage_lower` and `coverage_partial` are unaffected by the flag.",
        "- **MASK-UNCERTAIN.** A 2019 module whose reference image has no "
        "`.reloc` table cannot be normalized reliably, so its three headline "
        "coverage cells are blank and the row is marked `MASK-UNCERTAIN`. A "
        "2007 module without `.reloc` is a setup error.",
        "- **`padding_score_share`.** The numerator is the non-code ref bytes "
        "that match at the same offset, and the denominator is the same raw "
        "`.text` size `compare.py` scores (`max(VirtualSize, raw_size)`), "
        "including the VirtualSize-to-raw tail.",
        "- **Lower bound: closure-kept vs strict.** `coverage_lower` is "
        "**closure-kept**, not a lower bound relative to the gate: a pair with "
        "an `unverifiable` reference (including ruling 3's `branch:target-"
        "unknown`) stays in it. `coverage_lower_strict` keeps only pairs whose "
        "every reference is `verified`; `lower_strict_drop_pairs` / `_bytes` "
        "and the per-kind table are the cost of the unverifiable-is-not-a-"
        "violation rule. Ruling 3 is that rule's branch kind, not the whole "
        "cost.",
        "- **`coverage_partial_in_order - .text score`.** The per-module "
        "decomposition classifies every denominator byte as `P` (in-order pair "
        "bytes) and `S` (our byte equal at the same `.text` section offset). "
        "`partial - same_offset_score = (|P| - |S|)/N` is asserted exactly. "
        "The committed `.text` score is the `compare.py` section score, which "
        "falls back to 16-byte block alignment, so it is not `|S|/N`; the "
        "measured credit `text_score - same_offset_score` is printed and the "
        "published form `partial - .text score = (|P|-|S|)/N - credit` is "
        "asserted. The `P\\S` residual `unknown` is printed, never folded into "
        "`block`, `mask` or `shift`; a non-zero residual prints a WARNING and "
        "is a measurement, not an assertion.",
        "- **Why `P\\S` is not order.** `block` is level-2, `mask` is a "
        "level-1 pair at the same offset whose raw bytes differ (masked "
        "relocations/absolute operands/branch immediates) and `shift` is a "
        "level-1 pair at another offset. `order_loss` is the separate "
        "out-of-LCS block; `partial - score` is never read as order.",
        "",
    ]


def _lower_bound_lines(result: ModuleResult) -> list[str]:
    """The qualified lower bound: closure-kept vs strict, and the strict drop."""
    if result.coverage_lower is None:
        return []
    drop_pp = _pct(result.lower_strict_drop_bytes, result.denominator)
    lines = [
        "#### Lower-bound qualification",
        "",
        "`coverage_lower` is **closure-kept**: a pair with an `unverifiable` "
        "reference stays in it. `coverage_lower_strict` keeps only pairs whose "
        "every reference is `verified` (no `unverifiable` of any kind). The "
        "difference is the strict drop: the cost of the "
        "unverifiable-is-not-a-violation rule. Ruling 3 (a counterpart target "
        "that resolves to no our-side function is `branch:target-unknown`, "
        "unverifiable, pair kept) is that rule's branch kind, not its whole "
        "cost.",
        "",
        "| quantity | value |",
        "| --- | --- |",
        f"| `coverage_lower` (closure-kept) | "
        f"{_num(result.coverage_lower)} pp |",
        f"| `coverage_lower_strict` | "
        f"{_num(result.coverage_lower_strict)} pp |",
        f"| strict drop (unverifiable-is-not-a-violation rule; ruling 3 is "
        f"its branch kind) | "
        f"{result.lower_strict_drop_pairs} pairs / "
        f"{result.lower_strict_drop_bytes} B / {_num(drop_pp)} pp |",
        f"| pairs with at least one unverifiable | "
        f"{result.lower_unverifiable_pairs} |",
        "",
        "| kind | pairs (overlapping) | pairs (exclusive) |",
        "| --- | --- | --- |",
    ]
    for kind in UNVERIFIABLE_KINDS:
        lines.append(
            f"| {kind} | {getattr(result, f'lower_unverifiable_{kind}')} | "
            f"{getattr(result, f'lower_exclusive_{kind}')} |"
        )
    lines.extend([
        "",
        "`overlapping` counts a pair once per kind it touches; `exclusive` "
        "counts a pair under its only kind (any number of reasons within it).",
        "",
    ])
    return lines


def _decomposition_lines(result: ModuleResult) -> list[str]:
    """The exact partial-vs-score split and the score's own credit."""
    split = result.score_split
    if split is None or split.denominator <= 0:
        return []
    delta = result.text_score - split.same_offset_score
    pair_only_pp = _pct(split.pair_only - split.score_only, split.denominator)
    lines = [
        "#### Partial-vs-score decomposition",
        "",
        "Every ref byte inside a code procedure (the denominator) is classified "
        "as `P` (belongs to an in-order pair: all bytes of a level-1 pair, the "
        "matched block bytes of a level-2 pair) and `S` (the our-side byte at "
        "the same `.text` section offset is equal, which is the positional "
        "part `score` sees).",
        "",
        "| quantity | bytes | pp of denominator |",
        "| --- | --- | --- |",
        f"| P: in-order pair bytes | {split.pair_bytes} | "
        f"{_num(_pct(split.pair_bytes, split.denominator))} |",
        f"| S: same-offset score bytes | {split.score_bytes} | "
        f"{_num(split.same_offset_score)} |",
        f"| P and S | {split.intersection} | "
        f"{_num(_pct(split.intersection, split.denominator))} |",
        f"| P minus S | {split.pair_only} | "
        f"{_num(_pct(split.pair_only, split.denominator))} |",
        f"| - block (level-2 pairs) | {split.pair_only_block} | "
        f"{_num(_pct(split.pair_only_block, split.denominator))} |",
        f"| - mask (level-1, same offset, raw bytes differ) | "
        f"{split.pair_only_mask} | "
        f"{_num(_pct(split.pair_only_mask, split.denominator))} |",
        f"| - shift (level-1, different offset) | "
        f"{split.pair_only_shift} | "
        f"{_num(_pct(split.pair_only_shift, split.denominator))} |",
        f"| - unknown (printed residual) | {split.pair_only_unknown} | "
        f"{_num(_pct(split.pair_only_unknown, split.denominator))} |",
        f"| S minus P | {split.score_only} | "
        f"{_num(_pct(split.score_only, split.denominator))} |",
        f"| - inside pairs | {split.score_only_in_pairs} | "
        f"{_num(_pct(split.score_only_in_pairs, split.denominator))} |",
        f"| - outside pairs | {split.score_only_outside_pairs} | "
        f"{_num(_pct(split.score_only_outside_pairs, split.denominator))} |",
        "",
    ]
    if split.pair_only_unknown:
        lines.extend([
            f"**WARNING: unknown residual {split.pair_only_unknown} bytes** "
            f"({_num(_pct(split.pair_only_unknown, split.denominator))} pp): "
            "`P minus S` holds bytes the block/mask/shift rules cannot explain.",
            "",
        ])
    lines.extend([
        f"`coverage_partial_in_order - same_offset_score` = "
        f"`(|P| - |S|)/N` = **{_num(pair_only_pp)} pp** (asserted exactly).",
        f"The committed `.text` score is block-aligned, so "
        f"`text_score - same_offset_score` = **{_num(delta)} pp** is the "
        f"score's own credit; therefore "
        f"`coverage_partial_in_order - .text score` = "
        f"`(|P| - |S|)/N - {_num(delta)}` = **"
        f"{_num(pair_only_pp - delta)} pp**, the row's `in-order - score`.",
        "`unknown` is a printed residual, not an asserted zero; a non-zero "
        "value raises the WARNING above and stays visible. It is 0 on the "
        "three baseline modules.",
    ])
    credit = split.block_align_credit
    if credit is not None:
        lines.append(
            f"The credit splits into block alignment "
            f"**{_num(credit)} pp** "
            f"({split.section_matched_bytes} matched of "
            f"{split.section_bytes} section bytes) and the domain/dilution "
            f"term **{_num(delta - credit)} pp** "
            f"(`section_same_offset_score` "
            f"{_num(split.section_same_offset_score)} vs "
            f"`same_offset_score` {_num(split.same_offset_score)})."
        )
    lines.append("")
    return lines


def _unmatched_lines(result: ModuleResult) -> list[str]:
    """The unmatched list: ref functions with no pair at any level."""
    lines = [
        "#### Unmatched functions (no pair at any level)",
        "",
    ]
    if not result.unmatched:
        lines.extend(["None.", ""])
        return lines
    lines.extend([
        "| ref_addr | size | class |",
        "| --- | --- | --- |",
    ])
    for item in sorted(
        result.unmatched, key=lambda record: (-record.size, record.ref_addr)
    ):
        lines.append(
            f"| {_addr(item.ref_addr)} | {item.size} | "
            f"{_cell(item.body_class)} |"
        )
    lines.append("")
    return lines


def _pair_map_lines(result: ModuleResult) -> list[str]:
    """The full pair map, with every level-2 source named explicitly."""
    lines = [
        "#### Pair map",
        "",
    ]
    if not result.pairs:
        lines.extend(["None.", ""])
        return lines
    lines.extend([
        "| ref_addr | our_addr | size | class | level | source | in-LCS |",
        "| --- | --- | --- | --- | --- | --- | --- |",
    ])
    for pair in result.pairs:
        source = "" if pair.level == "exact" else pair.level
        lines.append(
            f"| {_addr(pair.ref_addr)} | {_addr(pair.our_addr)} | "
            f"{pair.size} | {_cell(pair.body_class)} | {pair.level} | "
            f"{source} | {'yes' if pair.in_order else 'no'} |"
        )
    lines.append("")
    return lines


def _module_notes(result: ModuleResult, match: str) -> list[str]:
    """Closure, source counts, unmatched list and pair map for one module."""
    lines = [f"### {_cell(result.module)}", ""]
    lines.append(
        "| level | pairs |\n| --- | --- |\n"
        f"| exact | {result.exact_pairs} |\n"
        f"| name-fp-size | {result.name_pairs} |\n"
        f"| shape | {result.shape_pairs} |\n"
        f"| order | {result.order_pairs} |"
    )
    lines.append("")
    lines.extend(_lower_bound_lines(result))
    lines.extend(_decomposition_lines(result))
    lines.extend(_diagnostics(result, match))
    lines.extend(_unmatched_lines(result))
    lines.extend(_pair_map_lines(result))
    closure = result.closure
    if closure is None:
        lines.extend(["No closure detail (row assembled without one).", ""])
        return lines
    reasons = ", ".join(
        f"{reason} {count}" for reason, count in sorted(closure.histogram.items())
    )
    dropped_by_reason = Counter(closure.dropped.values())
    dropped_detail = ", ".join(
        f"{reason} {count}" for reason, count in sorted(dropped_by_reason.items())
    )
    cascade_dropped = len(getattr(closure, "cascade_dropped", {}))
    first_pass_dropped = len(closure.dropped) - cascade_dropped
    lines.extend(
        [
            f"- masked internal-branch pairs: {result.masked_internal_pairs}",
            f"- kept pairs: {len(closure.kept)}",
            f"- dropped pairs by reason: {dropped_detail or 'none'} "
            f"({len(closure.dropped)} total)",
            f"- first-pass drops: {first_pass_dropped}; cascade drops: "
            f"{cascade_dropped}; cascade verdict changes: {closure.cascade}",
            f"- survivors' reference verdicts: {reasons or 'none'}",
            "",
        ]
    )
    return lines


def _markdown(
    results: list[ModuleResult] | tuple[ModuleResult, ...],
    timings: dict[str, dict[str, float]] | None,
    match: str,
) -> str:
    lines = [
        "# Function-body coverage (`funcover`)",
        "",
        "> Diagnostic measurement only; `score`, `gate.py`, `accepted.json` and "
        "the reports they own are untouched.",
        "",
        render_table(results),
        "",
    ]
    lines.extend(_method_note(match))
    lines.extend(["## Module diagnostics", ""])
    for result in results:
        lines.extend(_module_notes(result, match))
    if timings:
        lines.extend(["## Phase timings", "", render_timings(timings), ""])
    return "\n".join(lines)


def write_reports(
    results: list[ModuleResult] | tuple[ModuleResult, ...],
    out_dir: Path,
    *,
    timings: dict[str, dict[str, float]] | None = None,
    match: str = "exact",
) -> tuple[Path, Path]:
    """Write ``funcover.csv`` and ``funcover.md``; return both paths.

    ``timings`` is the per-module phase table the CLI measured (it is printed
    in the Markdown report when supplied) and ``match`` names the pairing
    source whose diagnostic counts are expanded. Neither input changes a
    headline coverage cell.
    """
    out_dir = Path(out_dir)
    out_dir.mkdir(parents=True, exist_ok=True)

    buffer = io.StringIO()
    writer = csv.writer(buffer, lineterminator="\n")
    writer.writerow(CSV_COLUMNS)
    for result in results:
        row = []
        for column in CSV_COLUMNS:
            if column == "mask_uncertain":
                row.append(_mask_marker(result))
            elif column in SPLIT_COLUMNS:
                split = result.score_split
                row.append(
                    ""
                    if split is None
                    else _csv_value(getattr(split, SPLIT_COLUMNS[column]))
                )
            else:
                row.append(_csv_value(getattr(result, column)))
        writer.writerow(row)
    csv_path = out_dir / "funcover.csv"
    csv_path.write_text(buffer.getvalue(), encoding="utf-8", newline="")

    md_path = out_dir / "funcover.md"
    md_path.write_text(
        _markdown(results, timings, match), encoding="utf-8", newline=""
    )
    return csv_path, md_path
