"""Pin the symbol-artifact selection rule in binequiv.

The audit used to choose a PDB/map by directory order and name; DX8RENDER's
analysis map was 0x94 bytes ahead of the accepted image, so 145 rows were
compared at the wrong RVA.  Selection now validates a candidate against the
accepted bytes: its function entries must start on a plausible instruction and
end on a terminator at the recorded RVA.  These tests use a synthetic `.text`
and synthetic `.map` files, so they need no game binaries, network or cvdump.
"""

import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))

import binequiv  # noqa: E402
from symbols import Symbol  # noqa: E402

# 10 functions, 0x20 bytes apart: 17-byte body then 0xCC padding.
BODY = bytes.fromhex("558bec83ec108b45088945fc8b45fcc9c3")
PADDING = b"\xcc" * (0x20 - len(BODY))
CODE = (BODY + PADDING) * 10
TEXT_VA = 0x1000
IMAGE_BASE = 0x10000000


def make_image(code: bytes = CODE) -> binequiv.Image:
    section = binequiv.Section(
        name=".text",
        va=TEXT_VA,
        vsize=len(code),
        raw_size=len(code),
        raw_off=0,
        data=code,
    )
    return binequiv.Image(
        path=Path("synthetic.dll"),
        data=code,
        image_base=IMAGE_BASE,
        sections=[section],
        reloc=[],
        iat=[],
        sha256="",
        size=len(code),
    )


def write_map(path: Path, starts: list[int], names: list[str] | None = None) -> Path:
    """Write a minimal VC .map with function symbols at absolute RVAs."""
    names = names or [f"func{index}" for index in range(len(starts))]
    lines = [
        " Start         Length     Name                   Class",
        " 0001:00000000H 00000000H .text                   CODE",
        "",
        f"Preferred load address is {IMAGE_BASE:08x}",
        "",
        "  Address         Publics by Value",
        "",
    ]
    for index, rva in enumerate(starts):
        section_offset = rva - TEXT_VA
        lines.append(
            f" 0001:{section_offset:08x}       {names[index]}   "
            f"{IMAGE_BASE + rva:08x} f   a.obj"
        )
    lines += ["", " entry point at 0001:00000000H", ""]
    path.write_text("\n".join(lines), encoding="latin-1")
    return path


def synthetic_sources(tmp_path: Path):
    correct = write_map(tmp_path / "accepted.map", [TEXT_VA + i * 0x20 for i in range(10)])
    shifted = write_map(tmp_path / "analysis.map", [TEXT_VA + 1 + i * 0x20 for i in range(10)])
    return correct, shifted


def test_correct_extents_score_one_and_shifted_score_zero():
    image = make_image()
    correct = [(TEXT_VA + i * 0x20, 0x20) for i in range(10)]
    shifted = [(TEXT_VA + 1 + i * 0x20, 0x20) for i in range(10)]
    assert binequiv._score_function_items(image, correct) == (1.0, 10)
    assert binequiv._score_function_items(image, shifted)[0] == 0.0


def test_truncated_extent_is_not_a_function(monkeypatch):
    image = make_image()
    assert binequiv._valid_function_extent(image, TEXT_VA, len(BODY))
    # Ends after `pop ebp`, not on ret.
    assert not binequiv._valid_function_extent(image, TEXT_VA, len(BODY) - 1)


def test_misaligned_start_is_rejected():
    image = make_image(bytes.fromhex("0000c3"))
    # `00 00` decodes as `add byte ptr [eax], al`, the classic mid-instruction
    # decode of a shifted map.
    assert not binequiv._plausible_function_start(
        binequiv.disassemble(image, TEXT_VA, 2)[0]
    )


def test_accepts_the_valid_map_and_rejects_the_shifted_one(tmp_path, monkeypatch):
    correct, shifted = synthetic_sources(tmp_path)
    sources = [
        binequiv.SymbolSource(label="accepted", map=correct),
        binequiv.SymbolSource(label="analysis", map=shifted),
    ]
    monkeypatch.setattr(binequiv, "_enumerate_symbol_sources", lambda module: sources)

    selection = binequiv.select_symbol_source("SYNTH", make_image(), binequiv.Catalogue())

    assert selection.mode == "map"
    assert selection.map_label == "accepted"
    assert selection.score == 1.0
    assert selection.margin is not None and selection.margin > 0.8
    assert next(
        candidate["map_score"]
        for candidate in selection.candidates
        if candidate["label"] == "analysis"
    ) < 0.5
    assert len(selection.functions) == 10
    # Map extent is 0x20 to the next symbol; trailing 0xCC is trimmed.
    assert {function.size for function in selection.functions} == {len(BODY)}


def test_tie_prefers_accepted_artifact(tmp_path, monkeypatch):
    correct, _shifted = synthetic_sources(tmp_path)
    accepted = write_map(tmp_path / "accepted2.map", [TEXT_VA + i * 0x20 for i in range(10)])
    sources = [
        binequiv.SymbolSource(label="accepted", map=accepted),
        binequiv.SymbolSource(label="analysis", map=correct),
    ]
    monkeypatch.setattr(binequiv, "_enumerate_symbol_sources", lambda module: sources)

    selection = binequiv.select_symbol_source("SYNTH", make_image(), binequiv.Catalogue())

    assert selection.map_label == "accepted"
    assert selection.margin == 0.0


def test_nothing_below_threshold_is_selected(tmp_path, monkeypatch):
    _correct, shifted = synthetic_sources(tmp_path)
    sources = [binequiv.SymbolSource(label="analysis", map=shifted)]
    monkeypatch.setattr(binequiv, "_enumerate_symbol_sources", lambda module: sources)

    selection = binequiv.select_symbol_source("SYNTH", make_image(), binequiv.Catalogue())

    assert selection.mode == "none"
    assert selection.functions == []
    assert "no symbol artifact validated" in selection.note


def test_rebase_translates_names_and_keeps_pdb_sizes(monkeypatch):
    image = make_image()
    text = image.section(".text")

    # PDB entries are section-relative; the companion map resolves them to
    # decorated names, and the accepted map places those names 0x80 higher.
    pdb_functions = [
        binequiv.Function(0x00, len(BODY), "FuncA", 1),
        binequiv.Function(0x20, len(BODY), "FuncB", 1),
    ]
    monkeypatch.setattr(
        binequiv, "load_pdb_functions", lambda module, pdb: pdb_functions
    )

    accepted = [
        Symbol(TEXT_VA + 0x80, "?FuncA@@YAXXZ", "a.obj", 1, "f"),
        Symbol(TEXT_VA + 0xA0, "?FuncB@@YAXXZ", "a.obj", 1, "f"),
    ]
    source = binequiv.SymbolSource(
        label="analysis", pdb=Path("analysis.pdb"), map=Path("companion.map")
    )
    companion = {
        TEXT_VA: "?FuncA@@YAXXZ",
        TEXT_VA + 0x20: "?FuncB@@YAXXZ",
    }
    monkeypatch.setattr(binequiv, "_load_map", lambda path: [
        Symbol(rva, name, "a.obj", 1, "f") for rva, name in companion.items()
    ])

    placed, stats = binequiv._rebase_pdb_functions(
        "SYNTH", source, accepted, text, image
    )

    assert [function.rva for function in placed] == [0x80, 0xA0]
    assert [function.size for function in placed] == [len(BODY), len(BODY)]
    assert [function.name for function in placed] == ["FuncA", "FuncB"]
    assert stats["companion_named"] == 2
    assert stats["unique_targets"] == 2
    assert stats["validated"] == 2
    assert stats["extent_failures"] == []


def test_rebase_drops_a_function_absent_from_the_accepted_map(monkeypatch):
    image = make_image()
    text = image.section(".text")
    pdb_functions = [
        binequiv.Function(0x00, len(BODY), "FuncA", 1),
        binequiv.Function(0x20, len(BODY), "FuncB", 1),
    ]
    monkeypatch.setattr(
        binequiv, "load_pdb_functions", lambda module, pdb: pdb_functions
    )
    monkeypatch.setattr(binequiv, "_load_map", lambda path: [
        Symbol(TEXT_VA, "?FuncA@@YAXXZ", "a.obj", 1, "f"),
        Symbol(TEXT_VA + 0x20, "?FuncB@@YAXXZ", "a.obj", 1, "f"),
    ])
    accepted = [Symbol(TEXT_VA, "?FuncA@@YAXXZ", "a.obj", 1, "f")]
    source = binequiv.SymbolSource(
        label="analysis", pdb=Path("analysis.pdb"), map=Path("companion.map")
    )

    placed, stats = binequiv._rebase_pdb_functions(
        "SYNTH", source, accepted, text, image
    )

    assert [function.name for function in placed] == ["FuncA"]
    assert stats["companion_named"] == 2
    assert stats["dropped_no_map_entry"] == 1
    assert stats["unique_targets"] == 1
    assert stats["validated"] == 1


def test_rebase_reports_a_non_function_target_and_drops_an_alias(monkeypatch):
    image = make_image()
    text = image.section(".text")
    pdb_functions = [
        binequiv.Function(0x00, len(BODY), "FuncA", 1),
        binequiv.Function(0x20, len(BODY), "FuncB", 1),
    ]
    monkeypatch.setattr(
        binequiv, "load_pdb_functions", lambda module, pdb: pdb_functions
    )
    monkeypatch.setattr(binequiv, "_load_map", lambda path: [
        Symbol(TEXT_VA, "?FuncA@@YAXXZ", "a.obj", 1, "f"),
        Symbol(TEXT_VA + 0x20, "?FuncB@@YAXXZ", "a.obj", 1, "f"),
    ])
    # FuncA's accepted entry is not function-flagged; FuncB aliases its target.
    accepted = [
        Symbol(TEXT_VA, "?FuncA@@YAXXZ", "a.obj", 1, ""),
        Symbol(TEXT_VA, "?FuncB@@YAXXZ", "a.obj", 1, "f"),
    ]
    source = binequiv.SymbolSource(
        label="analysis", pdb=Path("analysis.pdb"), map=Path("companion.map")
    )

    placed, stats = binequiv._rebase_pdb_functions(
        "SYNTH", source, accepted, text, image
    )

    assert [function.name for function in placed] == ["FuncA"]
    assert stats["duplicate_targets"] == 1
    assert stats["unique_targets"] == 1
    assert stats["validated"] == 1
    assert stats["non_function_targets"] == [
        {
            "pdb_name": "FuncA",
            "map_name": "?FuncA@@YAXXZ",
            "rva": TEXT_VA,
            "size": len(BODY),
            "validated": True,
        }
    ]
