"""``EXACT-matched``: a joint fixed point over identical-body classes.

A body-set class groups ref functions whose normalized bodies are equal.  The
gate cannot say *which* member owns which body, so it demotes the whole class
to ``AMBIGUOUS``.  A class can still be accepted when a bipartite matching
covers **every** ref member and every chosen cell's engine verdict is
``EXACT``: the bodies are then assigned one-to-one and each assignment is
proven by the engine itself.

The classes are not independent.  An ``EXACT`` cell proves its body and its
address-bearing operands, and a *function-target* operand is proven only when
the target ref is paired with the exact our address the mask names.  If that
target is a demoted body-set row, its pair comes from another class's matching.
A cell therefore has a set of target pairs it needs, and the classes must be
solved to a fixed point:

1. start from the pairs the report already accepts (published ``EXACT`` rows
   and identity targets - no pairing needed);
2. a cell is eligible when its engine verdict is ``EXACT`` and every target
   pair it names is accepted;
3. a class that admits a full-cover matching becomes ``EXACT-matched`` and its
   pairs join the accepted set;
4. repeat until no class matches in a round.

A cell whose only function-target proof is a pair no matching ever supplies is
a G1 cell and stays ineligible, so a class that needs one cannot match.

Nothing here changes a gate verdict.  The result is a report-level status,
separate from ``EXACT`` and never added to the 873.
"""

from __future__ import annotations

from dataclasses import dataclass, field

from .derived import EXACT_MATCHED

__all__ = [
    "EXACT_MATCHED",
    "BodyClass",
    "Cell",
    "ClassMatch",
    "Solution",
    "allowed_partners",
    "caller_choice_dependence",
    "maximum_matching",
    "solve",
    "summary_line",
]


@dataclass(frozen=True)
class Cell:
    """One ``(ref member, candidate our)`` pair and what proves it.

    ``targets`` holds ``(ref, our)`` for every verified function-target mask of
    the cell.  Identity targets (``ref == our``) are omitted by the caller:
    they need no pairing and are always accepted.
    """

    member: int
    our: int
    exact: bool
    targets: tuple[tuple[int, int], ...] = ()


@dataclass(frozen=True)
class BodyClass:
    """Every cell of one body-set class.

    ``members`` are the class's ref addresses; ``cells`` has one entry for
    every member x candidate.  ``own`` is the published ``(ref, our)`` pair
    map, used only to prefer the existing assignment when a matching is not
    unique.
    """

    key: str
    members: tuple[int, ...]
    cells: tuple[Cell, ...]
    own: tuple[tuple[int, int], ...] = ()

    def own_map(self) -> dict[int, int]:
        return dict(self.own)


@dataclass(frozen=True)
class ClassMatch:
    """One class's accepted assignment and the round that proved it."""

    key: str
    pairs: tuple[tuple[int, int], ...]
    round: int


@dataclass
class Solution:
    """The fixed point.

    ``matched`` is the union of every class assignment (ref -> our).
    ``choice_ambiguous`` maps a member whose allowed partner set has more than
    one element to that set: the matching is not unique there, so a caller
    that names one of those partners is choice-dependent (see
    :func:`caller_choice_dependence`).  ``rounds`` counts the passes over the
    still-unmatched classes.
    """

    matched: dict[int, int] = field(default_factory=dict)
    classes: list[ClassMatch] = field(default_factory=list)
    choice_ambiguous: dict[int, frozenset[int]] = field(default_factory=dict)
    unresolved: list[str] = field(default_factory=list)
    rounds: int = 0

    @property
    def matched_rows(self) -> int:
        return len(self.matched)


def maximum_matching(
    members: tuple[int, ...],
    edges: dict[int, tuple[int, ...]],
    *,
    prefer: dict[int, int] | None = None,
) -> dict[int, int] | None:
    """A matching that covers every member, or ``None``.

    ``edges`` maps a member to its candidate our addresses (already filtered to
    eligible ``EXACT`` cells).  Candidate order is the published pair first,
    then the lower address, so a non-unique maximum matching resolves the same
    way on every run.  Kuhn's augmenting-path algorithm: class sizes here are
    small (<= 140) and the EXACT subgraph is sparse.
    """
    prefer = prefer or {}
    order: dict[int, tuple[int, ...]] = {}
    for member in members:
        choices = edges.get(member, ())
        chosen = prefer.get(member)
        order[member] = tuple(
            sorted(choices, key=lambda our: (our != chosen, our))
        )

    owner: dict[int, int] = {}
    assignment: dict[int, int] = {}

    def augment(member: int, seen: set[int]) -> bool:
        for our in order.get(member, ()):
            if our in seen:
                continue
            seen.add(our)
            holder = owner.get(our)
            if holder is None or augment(holder, seen):
                owner[our] = member
                assignment[member] = our
                return True
        return False

    for member in members:
        if not augment(member, set()):
            return None
    return assignment


def _edges(
    cls: BodyClass, accepted: set[tuple[int, int]]
) -> dict[int, tuple[int, ...]]:
    """Eligible EXACT edges: verdict EXACT and every named target accepted."""
    edges: dict[int, list[int]] = {member: [] for member in cls.members}
    for cell in cls.cells:
        if not cell.exact:
            continue
        if any(target not in accepted for target in cell.targets):
            continue
        edges.setdefault(cell.member, []).append(cell.our)
    return {member: tuple(values) for member, values in edges.items()}


def allowed_partners(
    cls: BodyClass, accepted: set[tuple[int, int]]
) -> dict[int, frozenset[int]]:
    """For each member, the candidates that occur in *some* full matching.

    An edge is allowed when forcing it still leaves a matching that covers
    every member.  Only these can flip a caller, so only they matter.
    """
    edges = _edges(cls, accepted)
    if maximum_matching(cls.members, edges, prefer=cls.own_map()) is None:
        return {}
    result: dict[int, frozenset[int]] = {}
    for member in cls.members:
        allowed = []
        for our in edges.get(member, ()):
            forced = dict(edges)
            forced[member] = (our,)
            for other in cls.members:
                if other == member:
                    continue
                forced[other] = tuple(
                    value for value in edges.get(other, ()) if value != our
                )
            if (
                maximum_matching(
                    cls.members, forced, prefer=cls.own_map()
                )
                is not None
            ):
                allowed.append(our)
        result[member] = frozenset(allowed)
    return result


def _solve_class(
    cls: BodyClass, accepted: set[tuple[int, int]]
) -> dict[int, int] | None:
    """One class's internal fixed point under ``accepted``.

    The class's own matching licenses its own members: a cell that names a
    class-internal pair is judged against the assignment being built.  The
    search starts from the optimistic set (every target pair the class names)
    and re-solves with the strict licensing of the previous assignment until
    the assignment repeats.  The result is therefore self-consistent: every
    chosen cell's target pairs are exactly the pairs the matching supplies (or
    pairs accepted from outside).
    """
    members = set(cls.members)
    optimistic = set(accepted)
    for cell in cls.cells:
        for target in cell.targets:
            if target[0] in members:
                optimistic.add(target)
    assumed: dict[int, int] | None = None
    licensed = optimistic
    for _ in range(len(cls.members) + 2):
        found = maximum_matching(
            cls.members, _edges(cls, licensed), prefer=cls.own_map()
        )
        if found is None:
            return None
        if found == assumed:
            return found
        assumed = found
        licensed = set(accepted) | set(found.items())
    return None


def solve(
    classes: list[BodyClass], accepted: set[tuple[int, int]]
) -> Solution:
    """Jointly solve every class to a fixed point.

    ``accepted`` is the pair set the report already licenses (published
    ``EXACT`` rows).  It is not mutated: the result carries ``matched``.
    """
    solution = Solution()
    licensed = set(accepted)
    pending = list(classes)
    while pending:
        solution.rounds += 1
        progress = False
        remaining: list[BodyClass] = []
        for cls in pending:
            pairs = _solve_class(cls, licensed)
            if pairs is None:
                remaining.append(cls)
                continue
            for ref, our in pairs.items():
                solution.matched[ref] = our
                licensed.add((ref, our))
            solution.classes.append(
                ClassMatch(cls.key, tuple(sorted(pairs.items())),
                           solution.rounds)
            )
            progress = True
        pending = remaining
        if not progress:
            break
    solution.unresolved = [cls.key for cls in pending]
    matched_keys = {match.key for match in solution.classes}
    for cls in classes:
        if cls.key not in matched_keys:
            continue
        allowed = allowed_partners(cls, licensed)
        for member, partners in allowed.items():
            if len(partners) > 1:
                solution.choice_ambiguous[member] = partners
    return solution


def caller_choice_dependence(
    masks_by_row: dict[int, tuple[tuple[int, int], ...]],
    ambiguous: dict[int, frozenset[int]],
) -> dict[int, tuple[tuple[int, int], ...]]:
    """Rows whose proof a different maximum matching could take away.

    A caller's verified function-target mask names ``(target_ref,
    target_our)``.  If the target's allowed partner set has another element,
    some maximum matching pairs it elsewhere and the mask is no longer proven.
    A row is returned only when **every** function-target mask it has is such a
    choice-dependent mask, so the row cannot be justified without picking one
    matching.  Rows with an independent proof are not returned.
    """
    dependent: dict[int, tuple[tuple[int, int], ...]] = {}
    for row, masks in masks_by_row.items():
        if not masks:
            continue
        risky = tuple(
            mask
            for mask in masks
            if mask[0] in ambiguous and len(ambiguous[mask[0]]) > 1
        )
        if risky and len(risky) == len(masks):
            dependent[row] = risky
    return dependent


def summary_line(
    exact: int,
    *,
    matched: int,
    self_confirmed: int,
    circular: int,
) -> str:
    """The one-line summary the module report must print."""
    return (
        f"EXACT {exact} | EXACT-matched {matched} | "
        f"EXACT-self-confirmed {self_confirmed} | "
        f"EXACT-circular {circular}"
    )
