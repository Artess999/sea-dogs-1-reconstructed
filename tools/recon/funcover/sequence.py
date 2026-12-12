"""Byte-weighted LCS over body-key sequences.

``funcover`` measures coverage in reference bytes, so the order block aligns
the two class sequences by the weight of the classes it matches, not by the
number of functions: a 400-byte body must count a hundred times a 4-byte
thunk. The ``weighted_key_lcs`` below is the maximum-weight chain of equal-key
matches, which is exactly the weighted LCS: the caller supplies both sequences
in the order it wants them read (address order for the report), and the
returned pairs are non-crossing.

A plain ``O(n*m)`` table is not affordable on a module such as ``net`` (thousands
of functions on each side), and almost every pair of entries has different
keys. The chain is therefore solved with a Fenwick tree over the our-side
position: matching pairs are enumerated per key, each candidate takes the best
chain that ends before it, and the cost is ``O(P log m)`` where ``P`` is the
number of entry pairs that share a key -- sparse in practice.

Ties are deterministic: among the maximum-weight chains, the one whose last
match has the lower our-side position wins, and each predecessor is chosen the
same way. With duplicate classes that means the earliest ref and our copies are
paired first, which is the order-preserving assignment the report uses inside a
class.
"""

from __future__ import annotations

from collections.abc import Mapping, Sequence


def _class_weight(weight: Mapping[str, int], key: str) -> int:
    """The class weight, at least 1 so a class is never matched for free."""
    value = weight.get(key)
    return value if value and value > 0 else 1


def weighted_key_lcs(
    ref_seq: Sequence[tuple[int, str]],
    our_seq: Sequence[tuple[int, str]],
    weight: Mapping[str, int],
) -> list[tuple[int, int]]:
    """Return the maximum-weight common key subsequence as address pairs.

    ``ref_seq``/``our_seq`` are ``(address, key)`` entries in the order the
    caller wants to compare (address order); the result preserves that order
    and is non-crossing. ``weight`` maps a key to its byte weight; a key that
    is missing or zero weighs 1. Only equal keys can pair, so a sequence whose
    keys never appear on the other side contributes nothing.
    """
    n, m = len(ref_seq), len(our_seq)
    if not n or not m:
        return []

    positions: dict[str, list[int]] = {}
    for j, (_, key) in enumerate(our_seq):
        positions.setdefault(key, []).append(j)

    matches: list[tuple[int, int, int]] = []
    for i, (_, key) in enumerate(ref_seq):
        columns = positions.get(key)
        if not columns:
            continue
        w = _class_weight(weight, key)
        for j in columns:
            matches.append((i, j, w))
    if not matches:
        return []

    # Fenwick prefix maxima over the our-side position. Each entry keeps the
    # best chain value ending at some column in its range and the match index
    # that produced it; an equal value with a lower column wins.
    tree_value = [0] * (m + 1)
    tree_index = [-1] * (m + 1)
    value = [0] * len(matches)
    previous = [-1] * len(matches)

    total = len(matches)
    start = 0
    while start < total:
        # All matches for one ref index, computed before any of them is
        # inserted, so a ref entry can never chain to itself.
        stop = start
        row = matches[start][0]
        while stop < total and matches[stop][0] == row:
            stop += 1

        for k in range(start, stop):
            j = matches[k][1]
            best_value = 0
            best_index = -1
            node = j  # positions 0..j-1
            while node > 0:
                node_value = tree_value[node]
                node_index = tree_index[node]
                if node_value > best_value or (
                    node_value == best_value
                    and node_index >= 0
                    and (
                        best_index < 0
                        or matches[node_index][1] < matches[best_index][1]
                    )
                ):
                    best_value = node_value
                    best_index = node_index
                node -= node & -node
            value[k] = best_value + matches[k][2]
            previous[k] = best_index

        for k in range(start, stop):
            j = matches[k][1]
            k_value = value[k]
            node = j + 1
            while node <= m:
                stored = tree_index[node]
                if k_value > tree_value[node] or (
                    k_value == tree_value[node]
                    and (stored < 0 or j < matches[stored][1])
                ):
                    tree_value[node] = k_value
                    tree_index[node] = k
                node += node & -node
        start = stop

    best = -1
    for k in range(total):
        if best < 0 or value[k] > value[best] or (
            value[k] == value[best] and matches[k][1] < matches[best][1]
        ):
            best = k

    pairs: list[tuple[int, int]] = []
    k = best
    while k >= 0:
        i, j, _ = matches[k]
        pairs.append((ref_seq[i][0], our_seq[j][0]))
        k = previous[k]
    pairs.reverse()
    return pairs
