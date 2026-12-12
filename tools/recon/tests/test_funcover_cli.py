# tools/recon/tests/test_funcover_cli.py
import sys
from pathlib import Path
from types import SimpleNamespace

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import funcover_cli
from funcmatch.errors import SetupError
from funcover import closure, keys, pairing, report
import compare


def row(**over):
    base = dict(
        module="M", ref_text_bytes=100, our_text_bytes=100, denominator=100,
        padding=10, jump_tables=0, unassigned=0, coverage=40.0,
        coverage_full_text=40.0, coverage_lower=39.0, coverage_partial=80.0,
        coverage_partial_in_order=78.0, text_score=38.0,
        padding_score_share=0.27, order_loss=30.0, out_of_order_pairs=3,
        out_of_order_bytes=30, diff_unpaired_bytes=12, diff_unpaired_share=12.0,
        exact_functions=10, lower_functions=9,
        masked_internal_pairs=1, unique_ref_bodies=5, unique_our_bodies=5,
        exact_pairs=10, name_pairs=3, shape_pairs=2, order_pairs=1,
        closure=None, mask_uncertain=False)
    base.update(over)
    return report.ModuleResult(**base)


def test_csv_round_trip(tmp_path):
    report.write_reports([row()], tmp_path)
    text = (tmp_path / "funcover.csv").read_text(encoding="utf-8")
    assert "coverage_partial_in_order" in text and "M," in text


def test_mask_uncertain_row_prints_blank_headline(tmp_path):
    result = row(module="ENGINE", coverage=None, coverage_lower=None,
                 coverage_partial=None, mask_uncertain=True)
    report.write_reports([result], tmp_path)
    md = (tmp_path / "funcover.md").read_text(encoding="utf-8")
    assert "MASK-UNCERTAIN" in md


def test_md_states_the_subtractions_and_the_divergence(tmp_path):
    report.write_reports([row()], tmp_path)
    md = (tmp_path / "funcover.md").read_text(encoding="utf-8")
    assert "0xCC" in md and "internal-branch" in md


def test_cli_rejects_an_unknown_match_mode():
    with pytest.raises(SystemExit):
        funcover_cli.main(["--module", "sea", "--match", "nope"])


def test_phase_timings_are_reported(tmp_path):
    timings = {"keys": 0.1, "pairing": 0.2, "closure": 0.05, "order": 0.01,
               "report": 0.02}
    report.write_reports([row()], tmp_path, timings={"M": timings})
    md = (tmp_path / "funcover.md").read_text(encoding="utf-8")
    assert "pairing" in md and "0.2" in md


def test_stale_dump_propagates_and_writes_nothing(tmp_path, monkeypatch):
    def boom(*_a, **_k):
        raise SetupError("stale")
    monkeypatch.setattr(funcover_cli, "load_inventory", boom)
    with pytest.raises(SetupError):
        funcover_cli.run_module("sea", out_dir=tmp_path)
    assert not (tmp_path / "funcover.csv").exists()


# --- error paths, masking and the report deliverables ---


def test_main_stale_dump_exits_2_without_files(tmp_path, monkeypatch):
    def boom(*_a, **_k):
        raise SetupError("stale")
    monkeypatch.setattr(funcover_cli, "load_inventory", boom)
    code = funcover_cli.main(
        ["--module", "sea", "--out-dir", str(tmp_path)]
    )
    assert code == 2
    assert not (tmp_path / "funcover.csv").exists()
    assert not (tmp_path / "funcover.md").exists()


def test_main_empty_reloc_2007_exits_2_without_files(tmp_path, monkeypatch):
    def boom(*_a, **_k):
        # A 2007 module with no .reloc must be a hard setup error.
        funcover_cli.report.mask_uncertain("sea", {}, False)

    monkeypatch.setattr(funcover_cli, "run_module", boom)
    code = funcover_cli.main(
        ["--module", "sea", "--out-dir", str(tmp_path)]
    )
    assert code == 2
    assert not (tmp_path / "funcover.csv").exists()
    assert not (tmp_path / "funcover.md").exists()


def test_timing_only_writes_nothing_and_prints_no_row(
    tmp_path, monkeypatch, capsys
):
    phases = {"keys": 0.1, "pairing": 0.2, "closure": 0.05,
              "order": 0.01, "report": 0.02}
    monkeypatch.setattr(
        funcover_cli, "run_module", lambda *_a, **_k: (row(), phases)
    )
    code = funcover_cli.main(
        ["--module", "M", "--timing-only", "--out-dir", str(tmp_path)]
    )
    out = capsys.readouterr().out
    assert code == 0
    assert "coverage_partial_in_order" not in out
    assert "pairing" in out and "0.200" in out
    assert not list(tmp_path.iterdir())


def test_mask_uncertain_blanks_only_headline_cells():
    funcs = [SimpleNamespace(addr=0x1000, size=10)]
    pairs = [pairing.Pair(0x1000, 0x2000, 10, "exact", "k", 10)]
    result = report.assemble(
        "ENGINE", 10, 10, 7.0, pairs,
        closure.Closure((0x1000,), {}, {}, 0),
        keys.Excluded(0, 0, (), ()), funcs, (), True, 0)
    assert (result.coverage, result.coverage_lower,
            result.coverage_partial) == (None, None, None)
    assert result.coverage_full_text == 100.0
    assert result.coverage_partial_in_order == 100.0
    assert result.text_score == 7.0
    assert result.padding_score_share == 0.0
    assert result.order_loss == 0.0
    assert result.unmatched_bytes == 0
    assert result.diff_unpaired_bytes == 0
    assert result.exact_functions == result.lower_functions == 1


def test_padding_share_uses_the_score_section_size():
    funcs = [SimpleNamespace(addr=0x1000, size=10)]
    result = report.assemble(
        "M", 10, 10, 0.0, [], closure.Closure((), {}, {}, 0),
        keys.Excluded(0, 0, (), ()), funcs, (), False, 10,
        score_text_bytes=20)
    assert result.padding_score_share == 50.0


def test_csv_mask_uncertain_carries_the_marker(tmp_path):
    report.write_reports([row(mask_uncertain=True)], tmp_path)
    text = (tmp_path / "funcover.csv").read_text(encoding="utf-8")
    assert "MASK-UNCERTAIN" in text


def test_md_pair_map_unmatched_and_match_expansion(tmp_path):
    funcs = [SimpleNamespace(addr=0x1000, size=10),
             SimpleNamespace(addr=0x1010, size=4),
             SimpleNamespace(addr=0x2000, size=4)]
    pairs = [pairing.Pair(0x1000, 0x3000, 10, "exact", "norm:a", 10),
             pairing.Pair(0x1010, 0x3010, 4, "shape", "shape:k", 2)]
    result = report.assemble(
        "M", 18, 18, 0.0, pairs,
        closure.Closure((0x1000,), {}, {}, 0),
        keys.Excluded(0, 0, (), ()), funcs, (), False, 0,
        in_order={0x1000}, ref_classes={0x1000: "norm:a",
                                        0x1010: "shape:k",
                                        0x2000: "norm:b"})
    report.write_reports([result], tmp_path, match="shape")
    md = (tmp_path / "funcover.md").read_text(encoding="utf-8")
    assert "Unmatched functions" in md
    assert "0x00002000" in md and "norm:b" in md
    assert "Pair map" in md and "0x00003000" in md
    assert "in-LCS" in md and "shape" in md
    assert "masked internal-branch pairs" in md
    assert "Diagnostic expansion: level-2 pairs" in md


def test_match_shape_lists_every_source_and_caps_rows(tmp_path):
    pairs = [
        pairing.Pair(0x1000 + i * 0x10, 0x5000 + i * 0x10, 4,
                     "shape", f"shape:{i}", 2)
        for i in range(21)
    ]
    pairs.append(pairing.Pair(0x2000, 0x6000, 4, "name-fp-size", "norm:n", 3))
    pairs.append(pairing.Pair(0x2010, 0x6010, 4, "order", "", 4))
    funcs = [SimpleNamespace(addr=0x1000 + i * 0x10, size=4)
             for i in range(21)]
    funcs += [SimpleNamespace(addr=0x2000, size=4),
              SimpleNamespace(addr=0x2010, size=4)]
    result = report.assemble(
        "M", 0x100, 0x100, 0.0, pairs, closure.Closure((), {}, {}, 0),
        keys.Excluded(0, 0, (), ()), funcs, (), False, 0)
    report.write_reports([result], tmp_path, match="shape")
    md = (tmp_path / "funcover.md").read_text(encoding="utf-8")
    assert "##### name-fp-size" in md
    assert "##### order" in md
    assert "... 1 more shape pairs" in md


def test_module_block_reports_drop_reasons_and_cascade_split(tmp_path):
    closed = closure.Closure(
        (), {0x10: "branch:violation", 0x20: "branch:violation",
             0x30: "data:violation"},
        {"branch:verified": 5}, 3, {0x30: "data:violation"})
    report.write_reports([row(closure=closed)], tmp_path)
    md = (tmp_path / "funcover.md").read_text(encoding="utf-8")
    assert "branch:violation 2, data:violation 1 (3 total)" in md
    assert "first-pass drops: 2; cascade drops: 1; cascade verdict changes: 3" in md
    assert "survivors' reference verdicts: branch:verified 5" in md


def test_match_modes_expand_different_content(tmp_path):
    ref = [SimpleNamespace(addr=0x1000, size=8),
           SimpleNamespace(addr=0x1010, size=8),
           SimpleNamespace(addr=0x1020, size=4)]
    our = [SimpleNamespace(addr=0x3000, size=8),
           SimpleNamespace(addr=0x3020, size=4)]
    pairs = [pairing.Pair(0x1000, 0x3000, 8, "exact", "norm:dup-class", 8),
             pairing.Pair(0x1020, 0x3020, 4, "shape", "shape:pair", 2)]
    result = report.assemble(
        "M", 20, 12, 0.0, pairs,
        closure.Closure((0x1000,), {}, {}, 0),
        keys.Excluded(0, 0, (), ()), ref, (), False, 0,
        ref_classes={0x1000: "norm:dup-class",
                     0x1010: "norm:dup-class",
                     0x1020: "shape:pair"},
        our_classes={0x3000: "norm:dup-class",
                     0x3020: "shape:pair"},
        our_funcs=our)
    exact_dir = tmp_path / "exact"
    shape_dir = tmp_path / "shape"
    report.write_reports([result], exact_dir, match="exact")
    report.write_reports([result], shape_dir, match="shape")
    exact = (exact_dir / "funcover.md").read_text(encoding="utf-8")
    shape = (shape_dir / "funcover.md").read_text(encoding="utf-8")

    # (a) exact mode expands the level-1 duplicate class.
    assert "Diagnostic expansion: exact classes" in exact
    assert "norm:dup-class" in exact
    assert "| 2 | 1 | 1 | 8 | 8 |" in exact
    # (b) shape mode expands the level-2 pair with its matched ratio.
    assert "Diagnostic expansion: level-2 pairs" in shape
    assert "0x00001020" in shape and "50.00%" in shape
    assert "shape" in shape
    # (c) neither mode carries the other mode's marker section.
    assert "Diagnostic expansion: level-2 pairs" not in exact
    assert "Diagnostic expansion: exact classes" not in shape
    assert "50.00%" not in exact


# --- gap ranges and the padding/share arithmetic ---


def F(addr, size):
    return SimpleNamespace(addr=addr, size=size)


def text_image(text, base=0x10000000):
    data = bytearray(0x200 + len(text))
    data[0x200:] = text
    return compare.Image(
        path=Path("x.dll"), data=bytes(data),
        sections=[compare.Section(".text", 0x1000, len(text), 0x200, len(text))],
        image_base=base, ts_offset=0, checksum_offset=0,
        debug_dir=(0, 0), export_dir=(0, 0),
    )


def overlapping_gap_setup():
    """Two overlapping procedures leave one real 0xC0-byte gap."""
    text = bytearray(b"\x90" * 0x100)
    text[0x30:] = b"\xaa" * (0x100 - 0x30)
    funcs = [F(0x10001000, 0x20), F(0x10001010, 0x30)]
    return text, funcs


def test_gap_ranges_are_absolute_and_merge_overlaps():
    text, funcs = overlapping_gap_setup()
    image = text_image(text)
    section = funcover_cli._text_section(image)
    assert funcover_cli._gap_ranges(funcs, image, section) == [
        (0x10001040, 0x10001100)
    ]
    assert funcover_cli._unassigned_bytes(funcs, image, section) == 0xC0
    result = report.assemble(
        "M", 0x100, 0x100, 0.0, [], closure.Closure((), {}, {}, 0),
        keys.Excluded(0, 0, (), ()), funcs, (), False, 0,
        unassigned=funcover_cli._unassigned_bytes(funcs, image, section))
    assert result.unassigned == 0xC0


def test_matching_non_code_range_contributes_to_padding_share():
    text, funcs = overlapping_gap_setup()
    ref = text_image(text)
    our = text_image(bytes(text))
    matched = funcover_cli._padding_matched_bytes(
        ref, our, funcs, keys.Excluded(0, 0, (), ()))
    assert matched == 0xC0
    result = report.assemble(
        "M", 0x100, 0x100, 0.0, [], closure.Closure((), {}, {}, 0),
        keys.Excluded(0, 0, (), ()), funcs, (), False, matched,
        unassigned=0xC0, score_text_bytes=0x100)
    assert result.padding_score_share == 75.0


def test_differing_non_code_range_adds_no_padding_share():
    text, funcs = overlapping_gap_setup()
    ref = text_image(text)
    changed = bytearray(text)
    changed[0x30:] = b"\xbb" * (0x100 - 0x30)
    our = text_image(bytes(changed))
    matched = funcover_cli._padding_matched_bytes(
        ref, our, funcs, keys.Excluded(0, 0, (), ()))
    assert matched == 0
    result = report.assemble(
        "M", 0x100, 0x100, 0.0, [], closure.Closure((), {}, {}, 0),
        keys.Excluded(0, 0, (), ()), funcs, (), False, matched,
        unassigned=0xC0, score_text_bytes=0x100)
    assert result.padding_score_share == 0.0


# --- Task 7: the published score's own terms and the new columns ---


def test_text_score_terms_use_the_section_comparison():
    # Half the section is identical at the same offset, half is a replaced
    # block; the committed score's block aligner credits the identical block.
    ref = text_image(bytes(range(32)))
    our = text_image(bytes(range(16)) + bytes(range(100, 116)))
    matched, same, size = funcover_cli._text_score_terms(ref, our)
    assert (matched, same, size) == (16, 16, 32)


def test_csv_has_the_lower_bound_and_decomposition_columns(tmp_path):
    report.write_reports([row()], tmp_path)
    header = (tmp_path / "funcover.csv").read_text(encoding="utf-8").splitlines()[0]
    for name in (
        "coverage_lower_strict", "lower_strict_drop_pairs",
        "lower_strict_drop_bytes", "lower_unverifiable_pairs",
        "lower_exclusive_data", "partial_in_order_delta",
        "partial_in_order_bytes", "score_same_offset_bytes",
        "pair_only_bytes", "score_only_bytes", "pair_only_mask",
        "pair_only_shift", "pair_only_block", "pair_only_unknown",
        "score_only_in_pairs", "score_only_outside_pairs",
        "score_same_offset", "score_alignment_gap",
    ):
        assert name in header


def test_md_prints_the_score_decomposition_and_the_unknown_residual(tmp_path):
    split = report.ScoreSplit(
        pair_bytes=24, score_bytes=8, intersection=8, pair_only=16,
        score_only=0, pair_only_block=0, pair_only_mask=8,
        pair_only_shift=8, pair_only_unknown=0,
        score_only_in_pairs=0, score_only_outside_pairs=0,
        denominator=24, same_offset_score=100.0 * 8 / 24)
    report.write_reports([row(score_split=split)], tmp_path)
    md = (tmp_path / "funcover.md").read_text(encoding="utf-8")
    assert "Partial-vs-score decomposition" in md
    assert "|P|" in md and "|S|" in md and "unknown" in md
    assert "coverage_lower_strict" in md or "closure-kept" in md
    assert "WARNING: unknown residual" not in md


def test_md_warns_when_the_unknown_residual_is_nonzero(tmp_path):
    split = report.ScoreSplit(
        pair_bytes=24, score_bytes=8, intersection=8, pair_only=16,
        score_only=0, pair_only_block=0, pair_only_mask=8,
        pair_only_shift=8, pair_only_unknown=12,
        score_only_in_pairs=0, score_only_outside_pairs=0,
        denominator=24, same_offset_score=100.0 * 8 / 24)
    report.write_reports([row(score_split=split)], tmp_path)
    md = (tmp_path / "funcover.md").read_text(encoding="utf-8")
    assert "WARNING: unknown residual 12 bytes" in md
    assert "printed residual, not an asserted zero" in md

