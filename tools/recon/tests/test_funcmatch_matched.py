"""Tests for the joint ``EXACT-matched`` fixed point (Task 17)."""

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from funcmatch import matched


def _class(key, members, cells, own=()):
    return matched.BodyClass(
        key=key,
        members=tuple(members),
        cells=tuple(
            matched.Cell(member=member, our=our, exact=exact, targets=targets)
            for member, our, exact, targets in cells
        ),
        own=tuple(own),
    )


def test_two_classes_reach_a_fixed_point_through_each_other():
    # B proves itself; A's only EXACT cell names B's pair.  Solving the
    # classes one at a time in the wrong order must still yield both: the
    # fixed point re-runs the pending class after B accepts its pair.
    cls_a = _class(
        "A",
        (0xA0,),
        [(0xA0, 0xA00, True, ((0xB0, 0xB00),))],
    )
    cls_b = _class("B", (0xB0,), [(0xB0, 0xB00, True, ())])
    solution = matched.solve([cls_a, cls_b], {})
    assert solution.matched == {0xA0: 0xA00, 0xB0: 0xB00}
    assert solution.rounds == 2
    assert solution.unresolved == []
    by_key = {match.key: match for match in solution.classes}
    assert by_key["B"].round == 1
    assert by_key["A"].round == 2


def test_breaking_the_dependency_leaves_both_classes_unmatched():
    # Same shape, but B's only cell is not EXACT: B cannot accept its pair,
    # so A's cell never becomes eligible and neither class matches.
    cls_a = _class(
        "A",
        (0xA0,),
        [(0xA0, 0xA00, True, ((0xB0, 0xB00),))],
    )
    cls_b = _class("B", (0xB0,), [(0xB0, 0xB00, False, ())])
    solution = matched.solve([cls_a, cls_b], {})
    assert solution.matched == {}
    assert solution.unresolved == ["A", "B"]


def test_class_internal_dependency_is_solved_inside_the_class():
    # Each member's only EXACT cell names the other member's cell.  The
    # assignment being built licenses itself, so the class matches.
    cls = _class(
        "C",
        (0xC0, 0xC1),
        [
            (0xC0, 0xC10, True, ((0xC1, 0xC11),)),
            (0xC1, 0xC11, True, ((0xC0, 0xC10),)),
        ],
    )
    solution = matched.solve([cls], {})
    assert solution.matched == {0xC0: 0xC10, 0xC1: 0xC11}


def test_one_member_without_an_exact_cell_blocks_full_cover():
    # The brief's rule is "cover every ref member", not "every computed-EXACT
    # member": a member that has no EXACT candidate keeps the class out.
    cls = _class(
        "D",
        (0xD0, 0xD1),
        [
            (0xD0, 0xD10, True, ()),
            (0xD1, 0xD10, False, ()),
        ],
    )
    assert matched.maximum_matching((0xD0,), {0xD0: (0xD10,)}) is not None
    solution = matched.solve([cls], {})
    assert solution.matched == {}
    assert solution.unresolved == ["D"]


def test_over_subscribed_class_cannot_cover_every_member():
    members = (0x1, 0x2, 0x3)
    edges = {0x1: (0xA,), 0x2: (0xA,), 0x3: (0xB,)}
    assert matched.maximum_matching(members, edges) is None


def test_published_pair_is_preferred_when_the_matching_is_not_unique():
    members = (0x1, 0x2)
    edges = {0x1: (0xA, 0xB), 0x2: (0xA, 0xB)}
    chosen = matched.maximum_matching(
        members, edges, prefer={0x1: 0xB, 0x2: 0xA}
    )
    assert chosen == {0x1: 0xB, 0x2: 0xA}


def test_multiple_maximum_matchings_are_reported_and_flip_a_caller():
    cls = _class(
        "E",
        (0xE0, 0xE1),
        [
            (0xE0, 0xE00, True, ()),
            (0xE0, 0xE01, True, ()),
            (0xE1, 0xE00, True, ()),
            (0xE1, 0xE01, True, ()),
        ],
        own=((0xE0, 0xE00), (0xE1, 0xE01)),
    )
    solution = matched.solve([cls], {})
    assert solution.matched == {0xE0: 0xE00, 0xE1: 0xE01}
    assert solution.choice_ambiguous[0xE0] == frozenset({0xE00, 0xE01})
    # A caller whose whole proof is "0xE0 is paired with 0xE00" loses that
    # proof under the other maximum matching; a caller with a second,
    # unambiguous mask keeps its proof.
    dependent = matched.caller_choice_dependence(
        {0x99: ((0xE0, 0xE00),), 0x9A: ((0xE0, 0xE00), (0x77, 0x78))},
        solution.choice_ambiguous,
    )
    assert set(dependent) == {0x99}


def test_summary_line_names_the_four_counts():
    assert (
        matched.summary_line(
            873, matched=16, self_confirmed=11, circular=11
        )
        == "EXACT 873 | EXACT-matched 16 | EXACT-self-confirmed 11 | "
        "EXACT-circular 11"
    )
