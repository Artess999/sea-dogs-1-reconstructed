"""Report-level derived statuses: accepted-order and blocked-by-callee.

These labels never replace a gate verdict.  They answer a narrower question for
a ``DIFF`` row: are all differing bytes address-bearing operands, and does the
pair map prove every one of those targets?  If yes the row is ``accepted-order``
(the acceptance model is functional identity, so a moved address is not a
difference).  If the only unproven target is a callee whose own gate row is
``DIFF``/``AMBIGUOUS`` the row is ``blocked-by-callee``; it closes by itself
when that callee becomes ``EXACT``.

The caller supplies one :class:`TargetProof` per differing address-bearing
operand and whether any differing byte lies outside those operands.  The report
prints the result in its own column and counts it separately, so a derived
``accepted-order`` is never added to the EXACT total.
"""

from __future__ import annotations

from dataclasses import dataclass

__all__ = [
    "ACCEPTED_ORDER",
    "BLOCKED_BY_CALLEE",
    "EXACT_MATCHED",
    "EXACT_SEH",
    "UNVERIFIED_SEH",
    "DERIVED_STATUSES",
    "TargetProof",
    "classify_difference",
    "seh_status",
]

ACCEPTED_ORDER = "accepted-order"
BLOCKED_BY_CALLEE = "blocked-by-callee"
UNVERIFIED_SEH = "UNVERIFIED-SEH"
#: The SEH scope-table proof's positive outcome.  It is deliberately distinct
#: from the gate's ``EXACT``: it is counted only in the derived column.
EXACT_SEH = "EXACT-SEH"
#: A body-set class accepted through a full-cover matching (``matched.solve``).
#: Also derived-only: the gate verdict stays ``AMBIGUOUS``.
EXACT_MATCHED = "EXACT-matched"

DERIVED_STATUSES = (
    ACCEPTED_ORDER,
    BLOCKED_BY_CALLEE,
    UNVERIFIED_SEH,
    EXACT_SEH,
    EXACT_MATCHED,
)


@dataclass(frozen=True)
class TargetProof:
    """One differing address-bearing operand and what the pair map says.

    ``callee_status`` is the gate status of the ref function the target starts
    (``""`` when the target is not a callee, has no pair, or starts inside a
    function).  ``blocked-by-callee`` needs it to be ``DIFF``/``AMBIGUOUS``.
    """

    kind: str
    proven: bool
    reason: str = ""
    callee_status: str = ""


def classify_difference(
    *,
    status: str,
    uncovered: bool,
    proofs: tuple[TargetProof, ...],
) -> tuple[str, str] | None:
    """Return ``(derived status, reason)`` for one gate row, or ``None``.

    ``uncovered`` means at least one differing byte is not an address-bearing
    operand; such a row has a real byte/constant/body difference and gets no
    derived status.  Only rows the gate left ``DIFF`` are eligible; an
    ``AMBIGUOUS`` row has no single pair to reason about.
    """
    if status != "DIFF" or uncovered or not proofs:
        return None
    if all(proof.proven for proof in proofs):
        return (
            ACCEPTED_ORDER,
            f"{len(proofs)} address-bearing target(s) proven",
        )
    unproven = [proof for proof in proofs if not proof.proven]
    if all(
        proof.kind == "branch"
        and proof.callee_status in ("DIFF", "AMBIGUOUS")
        for proof in unproven
    ):
        names = ", ".join(
            proof.reason or proof.kind for proof in unproven
        )
        return (BLOCKED_BY_CALLEE, f"unproven callee: {names}")
    return None


def seh_status(*, exact: bool, reason: str) -> tuple[str, str]:
    """Map an SEH scope-table proof onto the derived status vocabulary."""
    return (EXACT_SEH if exact else UNVERIFIED_SEH, reason)
