"""Tests for the shared SD1 path/target resolver."""

from __future__ import annotations

import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import sd1_paths  # noqa: E402


def test_target_lookup_is_case_insensitive():
    assert sd1_paths.target_name("touch") == "TOUCH"
    assert sd1_paths.target_name("ENGINE") == "ENGINE"
    with pytest.raises(KeyError):
        sd1_paths.target_name("not-a-target")


def test_filename_and_paths_follow_build_layout():
    filename = sd1_paths.target_filename("TOUCH")
    assert filename.lower() == "touch.dll"
    assert sd1_paths.accepted_image("touch") == (
        sd1_paths.BUILD_ROOT / "TOUCH" / "accepted" / filename
    )
    assert sd1_paths.analysis_image("touch") == (
        sd1_paths.BUILD_ROOT / "TOUCH" / "analysis" / filename
    )
    assert sd1_paths.analysis_pdb("touch") == (
        sd1_paths.BUILD_ROOT / "TOUCH" / "analysis" / "TOUCH.pdb"
    )


def test_reference_image_uses_sd1_reference_tree():
    assert sd1_paths.reference_image("ENGINE") == sd1_paths.REF_ROOT / "ENGINE.exe"
    assert sd1_paths.reference_image("TOUCH") == (
        sd1_paths.REF_ROOT / "MODULES" / sd1_paths.target_filename("TOUCH")
    )
    assert len(sd1_paths.all_targets()) == 105
