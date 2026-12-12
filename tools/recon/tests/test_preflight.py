"""Tests for the fail-closed build-root preflight."""

import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import compare
from funcmatch import preflight
from funcmatch.errors import SetupError

ROOT = r"d:\work\k3\drive_v2"
REPO = r"d:\sea-dogs-3-dmc-reconstructed\k3_source"


def _image(data, *, base=0x10000000):
    return compare.Image(
        path=Path("image.dll"),
        data=data,
        sections=[compare.Section(".rdata", 0x1000, len(data), 0, len(data))],
        image_base=base,
        ts_offset=0,
        checksum_offset=0,
        debug_dir=(0, 0),
        export_dir=(0, 0),
    )


def _strings(*literals):
    return b"\x00".join(item.encode("latin-1") for item in literals) + b"\x00"


def test_equal_literals_pass():
    a = _image(_strings(ROOT + r"\touch\a.cpp", ROOT + r"\common_h\b.h"))
    b = _image(_strings(ROOT + r"\touch\a.cpp", ROOT + r"\common_h\b.h"))
    preflight.check_images(a, b, "touch")


def test_a_longer_build_root_is_refused_with_both_lengths():
    ref = _image(_strings(ROOT + r"\touch\a.cpp"))
    our = _image(_strings(REPO + r"\touch\a.cpp"))
    ref_lit = ROOT + r"\touch\a.cpp"
    our_lit = REPO + r"\touch\a.cpp"
    with pytest.raises(SetupError) as caught:
        preflight.check_images(ref, our, "touch")
    text = str(caught.value)
    assert "build root drift" in text
    assert ROOT in text
    assert f"length {len(our_lit)}" in text
    assert f"length {len(ref_lit)}" in text


def test_a_different_logical_path_is_refused():
    ref = _image(_strings(ROOT + r"\touch\a.cpp"))
    our = _image(_strings(ROOT + r"\touch\b.cpp"))
    with pytest.raises(SetupError) as caught:
        preflight.check_images(ref, our, "touch")
    assert "no ref counterpart" in str(caught.value)


def test_a_ref_only_literal_is_not_drift():
    # The accepted baseline lacks one assert literal the original ref has
    # (battle_interface LogAndAction.h); that predates the build.
    ref = _image(
        _strings(ROOT + r"\touch\a.cpp", ROOT + r"\touch\LogAndAction.h")
    )
    our = _image(_strings(ROOT + r"\touch\a.cpp"))
    preflight.check_images(ref, our, "touch")


def test_case_difference_in_the_path_is_not_drift():
    ref = _image(_strings(r"d:\Work\K3\Drive_v2\touch\a.cpp"))
    our = _image(_strings(ROOT + r"\touch\a.cpp"))
    preflight.check_images(ref, our, "touch")


def test_relative_literals_are_not_build_root_candidates():
    image = _image(_strings(r".\sea\ibattle.cpp", r"image\..\..\x.h"))
    assert preflight.extract_file_literals(image) == []


@pytest.mark.parametrize(
    "module", ["battle_interface"]
)
def test_the_real_battle_interface_pair_passes(module):
    repo = Path(__file__).resolve().parents[3]
    ref = repo / "ref" / "Modules" / f"{module}.dll"
    ours = Path(ROOT) / "ENGINE" / "modules" / f"{module}.dll"
    if not ref.is_file() or not ours.is_file():
        pytest.skip("real pair unavailable")
    preflight.check_images(
        compare.load_image(ref), compare.load_image(ours), module
    )
