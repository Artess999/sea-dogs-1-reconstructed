from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import provenance  # noqa: E402


def test_engine_program_is_ignored(tmp_path: Path) -> None:
    (tmp_path / "engine" / "program" / "quests").mkdir(parents=True)
    (tmp_path / "engine" / "program" / "quests" / "q.c").write_text("x", encoding="cp1251")
    (tmp_path / "engine" / "sources").mkdir(parents=True)
    (tmp_path / "engine" / "sources" / "core.cpp").write_text("x", encoding="cp1251")
    names = [str(rel).replace("\\", "/") for _, rel in provenance.walk(tmp_path)]
    assert names == ["engine/sources/core.cpp"]
