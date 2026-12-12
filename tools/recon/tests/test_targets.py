"""Тесты обнаружения целей: missing и extra не должны теряться."""

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from compare import _targets  # noqa: E402


def _touch(path: Path) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(b"")


def test_missing_and_extra_targets_are_listed(tmp_path):
    ref = tmp_path / "ref"
    ours = tmp_path / "ours"
    _touch(ref / "Modules" / "alpha.dll")
    _touch(ref / "Modules" / "beta.dll")
    _touch(ref / "ENGINE.exe")
    _touch(ours / "ENGINE" / "modules" / "alpha.dll")
    _touch(ours / "ENGINE" / "modules" / "gamma.dll")
    _touch(ours / "ENGINE" / "ENGINE.exe")

    targets = {name: (ref_path, our_path) for name, ref_path, our_path in _targets(ref, ours, None)}

    assert targets["alpha"] == (ref / "Modules" / "alpha.dll", ours / "ENGINE" / "modules" / "alpha.dll")
    assert targets["beta"][1] is None, "цель из ref без сборки обязана быть в списке"
    assert targets["gamma"][0] is None, "лишняя цель обязана быть в списке"
    assert targets["ENGINE"][1] is not None


def test_module_filter_keeps_missing_target(tmp_path):
    ref = tmp_path / "ref"
    ours = tmp_path / "ours"
    _touch(ref / "Modules" / "beta.dll")
    _touch(ours / "ENGINE" / "modules" / "alpha.dll")

    assert [name for name, _ref, _our in _targets(ref, ours, "beta")] == ["beta"]
