"""Level-1 exact classes and the level-2 name/shape/order pairs.

Level 1 groups both sides by the exact body key and pairs
``min(|ref class|, |our class|)`` members, earliest address to earliest
address. The class exists before any pairing, so coverage must not depend on
where it sits in either section. A single weighted LCS over both whole
*sequences* would be order-sensitive: two crossed classes can lose the lighter
one to the heavier, and those bytes would move from ``coverage`` (which is
defined as order-free) into the order block. A class holds one key, so the
weighted LCS degenerates to the address-order zip used here; ``sequence``'s
weighted LCS is what the report uses across classes.

Level 2 runs only on the leftovers, strongest source first:

1. ``name-fp-size`` -- the same mangled name (exact 100, case-insensitive 90,
   IDA's ``_N`` duplicate suffix stripped 90), else the same non-empty
   assembly fingerprint (95), else exactly equal size (50). Names and
   fingerprints are resolved across all refs strongest-first so an exact name
   never loses its counterpart to a weaker candidate; equal size alone is
   interchangeable, so it is filled per ref in address order. ``order_pairs``
   breaks a tie between equally strong candidates and the lower our-side
   address breaks the rest -- the pairing never requires monotonic addresses.
   Functions that carry neither a name nor a fingerprint are left to the
   ``order`` fallback: bare size equality is not identity evidence.
2. ``shape`` -- classes with the same value-free shape key; members are paired
   inside the class in address order.
3. ``order`` -- ``order_pairs`` as the last fallback, never as a primary source
   (``order.align_functions`` is order-preserving by construction).

A level-1 pair contributes its full size; a level-2 pair contributes
``block_lcs_bytes`` -- the block alignment ``compare`` uses for a section,
applied inside one function -- so level 2 can never over-credit a divergent
body.
"""

from __future__ import annotations

import sys
from dataclasses import dataclass
from difflib import SequenceMatcher
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import order  # noqa: E402

CHUNK = 16


@dataclass(frozen=True)
class Pair:
    """One ref function and its our-side counterpart.

    ``size`` is the ref function size (the byte weight the pair contributes to
    an order or unmatched figure); ``matched_bytes`` is what the pair actually
    matches: the full size for a level-1 pair, the block-LCS length for level 2.
    ``key`` is the body class that justified the pair (the exact key where the
    side has one, else the shape key, else ``""``); it is informational.
    """

    ref_addr: int
    our_addr: int
    size: int
    level: str
    key: str
    matched_bytes: int


def block_lcs_bytes(a: bytes, b: bytes, chunk: int = CHUNK) -> int:
    """Matched bytes of ``a``/``b`` at ``chunk``-byte block granularity.

    The blocks are aligned with ``difflib`` (the ``compare._block_align``
    idea applied inside one function), so an inserted or shifted instruction
    costs one block, not the rest of the body. A body that fits in a single
    block has no blocks to align and is counted byte for byte, exactly as
    ``score`` counts an equal-length section: otherwise every small function
    would score 0 or 16 for a one-byte difference.
    """
    if not a or not b:
        return 0
    chunk = max(1, chunk)
    limit = min(len(a), len(b))
    if a == b:
        return limit
    if len(a) <= chunk and len(b) <= chunk:
        return min(sum(1 for x, y in zip(a, b) if x == y), limit)
    blocks_a = [a[i:i + chunk] for i in range(0, len(a), chunk)]
    blocks_b = [b[i:i + chunk] for i in range(0, len(b), chunk)]
    matched = 0
    for tag, i1, i2, _j1, _j2 in SequenceMatcher(
        None, blocks_a, blocks_b, autojunk=False
    ).get_opcodes():
        if tag == "equal":
            matched += sum(len(blocks_a[i]) for i in range(i1, i2))
    return min(matched, limit)


def _names(func) -> tuple[str, ...]:
    """Mangled names of a func, canonical name first, deduped.

    ``RefFunc`` carries both the map ``name`` and the dump ``names``; the map
    name is the canonical spelling, so it must be returned even when ``names``
    holds aliases for the same function. ``OurFunc`` has ``names`` only, so
    the same function serves both sides without a special case.
    """
    candidates = (getattr(func, "name", ""), *(getattr(func, "names", None) or ()))
    seen: list[str] = []
    for candidate in candidates:
        if not candidate:
            continue
        text = str(candidate)
        if text not in seen:
            seen.append(text)
    return tuple(seen)


def _fingerprint(func) -> str:
    return str(getattr(func, "fingerprint", "") or "")


def _identity(func) -> bool:
    """True when the func carries a name or a fingerprint to pair on."""
    return bool(_names(func)) or bool(_fingerprint(func))


def _order_map(ref_funcs, our_funcs) -> dict[int, int]:
    """``order.align_functions`` as ref -> our, for real dataclass funcs only.

    ``order.align_functions`` reads ``RefFunc.name``/``.names`` and
    ``OurFunc.names``/``.fingerprint``. Bare objects (the tests' namespaces)
    cannot be aligned, and returning ``{}`` for them is the documented "no order
    information" answer; a missing field inside ``align_functions`` itself is a
    real bug and must not be swallowed here.
    """
    if not all(hasattr(func, "name") and hasattr(func, "names")
               for func in ref_funcs):
        return {}
    if not all(hasattr(func, "names") and hasattr(func, "fingerprint")
               for func in our_funcs):
        return {}
    aligned = order.align_functions(list(ref_funcs), list(our_funcs))
    return {pair.ref.addr: pair.our.addr for pair in aligned}


def _body(bodies, addr) -> bytes:
    return bodies.get(addr, b"")


def _matched(ref_addr, our_addr, size, ref_bodies, our_bodies) -> int:
    """The block-LCS bytes of a level-2 pair, never more than the ref size."""
    return min(
        block_lcs_bytes(_body(ref_bodies, ref_addr), _body(our_bodies, our_addr)),
        size,
    )


def _level_one(ref_funcs, our_funcs, ref_keys, our_keys):
    """Pair every shared exact-key class, ``min`` members, in address order."""
    sizes = {func.addr: func.size for func in ref_funcs}
    ref_classes: dict[str, list[int]] = {}
    for func in ref_funcs:
        key = ref_keys.get(func.addr)
        if key is not None:
            ref_classes.setdefault(key, []).append(func.addr)
    our_classes: dict[str, list[int]] = {}
    for func in our_funcs:
        key = our_keys.get(func.addr)
        if key is not None:
            our_classes.setdefault(key, []).append(func.addr)

    pairs: list[Pair] = []
    for key, ref_addrs in ref_classes.items():
        our_addrs = our_classes.get(key)
        if not our_addrs:
            continue
        count = min(len(ref_addrs), len(our_addrs))
        for ref_addr, our_addr in zip(ref_addrs[:count], our_addrs[:count]):
            size = sizes[ref_addr]
            pairs.append(Pair(ref_addr, our_addr, size, "exact", key, size))
    return pairs


def _name_pairs(
    ref_left, our_left, order_pairs, ref_keys, ref_shapes, ref_bodies, our_bodies
):
    """Strongest-first name/fingerprint assignment, then equal size per ref."""
    by_name: dict[str, list[int]] = {}
    by_lower: dict[str, list[int]] = {}
    by_base: dict[str, list[int]] = {}
    by_fingerprint: dict[str, list[int]] = {}
    by_size: dict[int, list[int]] = {}
    our_by_addr = {}
    for func in our_left:
        our_by_addr[func.addr] = func
        if not _identity(func):
            continue
        for name in _names(func):
            by_name.setdefault(name, []).append(func.addr)
            by_lower.setdefault(name.lower(), []).append(func.addr)
            by_base.setdefault(order._base_name(name), []).append(func.addr)
        fingerprint = _fingerprint(func)
        if fingerprint:
            by_fingerprint.setdefault(fingerprint, []).append(func.addr)
        by_size.setdefault(func.size, []).append(func.addr)

    # Equal size is only a candidate between identifiable funcs; the bucket
    # above already holds the identifiable our side, so the ref side is gated
    # the same way before it is used.
    ranked: list[tuple[int, int, int, int]] = []
    for ref in ref_left:
        if not _identity(ref):
            continue
        scores: dict[int, int] = {}
        for name in _names(ref):
            for addr in by_name.get(name, ()):
                scores[addr] = max(scores.get(addr, 0), 100)
            for addr in by_lower.get(name.lower(), ()):
                scores[addr] = max(scores.get(addr, 0), 90)
            for addr in by_base.get(order._base_name(name), ()):
                scores[addr] = max(scores.get(addr, 0), 90)
        fingerprint = _fingerprint(ref)
        if fingerprint:
            for addr in by_fingerprint.get(fingerprint, ()):
                scores[addr] = max(scores.get(addr, 0), 95)
        wanted = order_pairs.get(ref.addr)
        for addr, score in scores.items():
            ranked.append(
                (-score, 0 if addr == wanted else 1, ref.addr, addr)
            )
    ranked.sort()

    sizes = {func.addr: func.size for func in ref_left}
    taken_ref: set[int] = set()
    taken_our: set[int] = set()
    pairs: list[Pair] = []
    for neg_score, _order, ref_addr, our_addr in ranked:
        if ref_addr in taken_ref or our_addr in taken_our:
            continue
        taken_ref.add(ref_addr)
        taken_our.add(our_addr)
        size = sizes[ref_addr]
        pairs.append(
            Pair(
                ref_addr,
                our_addr,
                size,
                "name-fp-size",
                _key_of(ref_addr, ref_keys, ref_shapes),
                _matched(ref_addr, our_addr, size, ref_bodies, our_bodies),
            )
        )

    # Exactly equal size, one-to-one, ref order. The order map chooses inside
    # the size bucket (a tie between equally strong candidates); the lower our
    # address breaks everything else. No monotonic requirement anywhere.
    for ref in ref_left:
        if ref.addr in taken_ref or not _identity(ref):
            continue
        bucket = by_size.get(ref.size)
        if not bucket:
            continue
        chosen = None
        wanted = order_pairs.get(ref.addr)
        if wanted is not None and wanted not in taken_our:
            candidate = our_by_addr.get(wanted)
            if (
                candidate is not None
                and candidate.size == ref.size
                and _identity(candidate)
            ):
                chosen = wanted
        if chosen is None:
            while bucket and (bucket[0] in taken_our):
                bucket.pop(0)
            if bucket:
                chosen = bucket[0]
        if chosen is None:
            continue
        taken_ref.add(ref.addr)
        taken_our.add(chosen)
        pairs.append(
            Pair(
                ref.addr,
                chosen,
                ref.size,
                "name-fp-size",
                _key_of(ref.addr, ref_keys, ref_shapes),
                _matched(ref.addr, chosen, ref.size, ref_bodies, our_bodies),
            )
        )
    return pairs


def _shape_pairs(ref_left, our_left, ref_shapes, our_shapes, ref_bodies, our_bodies):
    """Pair shape classes, members in address order, weighted by ref bytes."""
    ref_classes: dict[str, list[int]] = {}
    for func in ref_left:
        key = ref_shapes.get(func.addr)
        if key is not None:
            ref_classes.setdefault(key, []).append(func.addr)
    our_classes: dict[str, list[int]] = {}
    for func in our_left:
        key = our_shapes.get(func.addr)
        if key is not None:
            our_classes.setdefault(key, []).append(func.addr)

    sizes = {func.addr: func.size for func in ref_left}
    pairs: list[Pair] = []
    for key, ref_addrs in ref_classes.items():
        our_addrs = our_classes.get(key)
        if not our_addrs:
            continue
        count = min(len(ref_addrs), len(our_addrs))
        for ref_addr, our_addr in zip(ref_addrs[:count], our_addrs[:count]):
            size = sizes[ref_addr]
            pairs.append(
                Pair(
                    ref_addr,
                    our_addr,
                    size,
                    "shape",
                    key,
                    _matched(ref_addr, our_addr, size, ref_bodies, our_bodies),
                )
            )
    return pairs


def _key_of(addr, ref_keys, ref_shapes) -> str:
    """The body class that justifies a level-2 pair, for diagnostics."""
    return ref_keys.get(addr) or ref_shapes.get(addr) or ""


def pair_functions(
    ref_funcs,
    our_funcs,
    ref_keys,
    our_keys,
    ref_shapes,
    our_shapes,
    ref_bodies,
    our_bodies,
    order_pairs: dict[int, int] | None = None,
) -> list[Pair]:
    """Pair both function tables: exact classes, then name, shape and order.

    ``ref_keys``/``our_keys`` are ``address -> exact body key``,
    ``ref_shapes``/``our_shapes`` are ``address -> shape key`` and the bodies
    are ``address -> bytes``; a missing entry means the side has no key for
    that function. ``order_pairs`` is ``order.align_functions``' ref -> our map;
    when omitted, the leftovers after level 1 are aligned among themselves
    (never the full tables) and the supplied map costs no alignment at all. It
    is used only to break a level-2 tie and as the last fallback. The result is
    sorted by ref address.
    """
    ref_list = sorted(ref_funcs, key=lambda func: func.addr)
    our_list = sorted(our_funcs, key=lambda func: func.addr)

    pairs = _level_one(ref_list, our_list, ref_keys, our_keys)
    taken_ref = {pair.ref_addr for pair in pairs}
    taken_our = {pair.our_addr for pair in pairs}
    ref_left = [func for func in ref_list if func.addr not in taken_ref]
    our_left = [func for func in our_list if func.addr not in taken_our]
    if not ref_left or not our_left:
        pairs.sort(key=lambda pair: pair.ref_addr)
        return pairs

    if order_pairs is None:
        # Only the leftovers need an order opinion: level 1 already consumed
        # most functions, and aligning the full tables costs ~13M DP cells on
        # `net` (26.6 s) for pairs that can never be consulted. The caller's
        # map, when supplied, is used as given and costs nothing here.
        order_pairs = _order_map(ref_left, our_left)

    named = _name_pairs(
        ref_left,
        our_left,
        order_pairs,
        ref_keys,
        ref_shapes,
        ref_bodies,
        our_bodies,
    )
    pairs += named
    taken_ref |= {pair.ref_addr for pair in named}
    taken_our |= {pair.our_addr for pair in named}
    ref_left = [func for func in ref_left if func.addr not in taken_ref]
    our_left = [func for func in our_left if func.addr not in taken_our]
    if not ref_left or not our_left:
        pairs.sort(key=lambda pair: pair.ref_addr)
        return pairs

    shaped = _shape_pairs(
        ref_left, our_left, ref_shapes, our_shapes, ref_bodies, our_bodies
    )
    pairs += shaped
    taken_ref |= {pair.ref_addr for pair in shaped}
    taken_our |= {pair.our_addr for pair in shaped}
    ref_left = [func for func in ref_left if func.addr not in taken_ref]
    our_left = [func for func in our_left if func.addr not in taken_our]

    for func in ref_left:
        our_addr = order_pairs.get(func.addr)
        if our_addr is None or our_addr in taken_our:
            continue
        taken_our.add(our_addr)
        pairs.append(
            Pair(
                func.addr,
                our_addr,
                func.size,
                "order",
                _key_of(func.addr, ref_keys, ref_shapes),
                _matched(func.addr, our_addr, func.size, ref_bodies, our_bodies),
            )
        )

    pairs.sort(key=lambda pair: pair.ref_addr)
    return pairs


def internal_branch_only_pairs(
    pairs: list[Pair],
    ref_legacy: dict[int, str],
    our_legacy: dict[int, str],
) -> tuple[int, ...]:
    """Ref addresses whose pair the legacy (every-branch-masked) key accepts.

    A level-1 pair is an exact-key match by definition. Every other pair that
    shares a ``legacy_key`` differs only in internal branch immediates: the
    legacy key masks them, the exact key keeps the relative offset, so the gate
    would call the bodies EXACT and ``funcover`` must not. A pair with no
    legacy key on either side is unknown, not a divergence.
    """
    diverged: list[int] = []
    for pair in pairs:
        if pair.level == "exact":
            continue
        ref_key = ref_legacy.get(pair.ref_addr)
        our_key = our_legacy.get(pair.our_addr)
        if ref_key is None or our_key is None:
            continue
        if ref_key == our_key:
            diverged.append(pair.ref_addr)
    return tuple(sorted(diverged))
