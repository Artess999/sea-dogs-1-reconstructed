import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from funcmatch import derived


def _proof(kind="branch", proven=True, callee_status="", reason=""):
    return derived.TargetProof(
        kind=kind, proven=proven, reason=reason, callee_status=callee_status
    )


def test_every_target_proven_is_accepted_order():
    result = derived.classify_difference(
        status="DIFF",
        uncovered=False,
        proofs=(_proof(), _proof("data"), _proof("iat")),
    )
    assert result is not None
    assert result[0] == derived.ACCEPTED_ORDER
    assert "3 address-bearing" in result[1]


def test_uncovered_byte_difference_gets_no_status():
    assert (
        derived.classify_difference(
            status="DIFF",
            uncovered=True,
            proofs=(_proof(),),
        )
        is None
    )


def test_non_diff_rows_are_not_classified():
    for status in ("EXACT", "SEMANTIC", "AMBIGUOUS"):
        assert (
            derived.classify_difference(
                status=status, uncovered=False, proofs=(_proof(),)
            )
            is None
        )


def test_a_diFF_callee_makes_the_row_blocked_by_callee():
    result = derived.classify_difference(
        status="DIFF",
        uncovered=False,
        proofs=(
            _proof(),
            _proof("branch", proven=False, callee_status="DIFF", reason="call 0x1"),
        ),
    )
    assert result is not None
    assert result[0] == derived.BLOCKED_BY_CALLEE
    assert "call 0x1" in result[1]


def test_an_unpaired_callee_is_not_blocked_by_callee():
    assert (
        derived.classify_difference(
            status="DIFF",
            uncovered=False,
            proofs=(
                _proof("branch", proven=False, callee_status="", reason="unpaired"),
            ),
        )
        is None
    )


def test_an_unproven_data_target_gets_no_status():
    assert (
        derived.classify_difference(
            status="DIFF",
            uncovered=False,
            proofs=(_proof("data", proven=False, callee_status="DIFF"),),
        )
        is None
    )


def test_an_ambiguous_callee_also_blocks():
    result = derived.classify_difference(
        status="DIFF",
        uncovered=False,
        proofs=(
            _proof(),
            _proof(
                "branch", proven=False, callee_status="AMBIGUOUS", reason="jmp 0x2"
            ),
        ),
    )
    assert result is not None
    assert result[0] == derived.BLOCKED_BY_CALLEE


def test_seh_status_uses_a_distinct_label():
    assert derived.seh_status(exact=True, reason="ok") == (
        derived.EXACT_SEH,
        "ok",
    )
    assert derived.seh_status(exact=False, reason="no")[0] == (
        derived.UNVERIFIED_SEH
    )
    assert derived.EXACT_SEH != "EXACT"
