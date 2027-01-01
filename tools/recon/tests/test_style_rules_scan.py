"""Tests for tools/recon/style_rules_scan.py."""

from __future__ import annotations

import json
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "tools" / "recon"))

import style_rules_scan as scanmod  # noqa: E402


def make_tree(tmp_path: Path, files: dict[str, str]) -> Path:
    for rel, text in files.items():
        path = tmp_path / "sd1_source" / rel
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, encoding="utf-8", newline="\n")
    return tmp_path


def collect(tmp_path: Path, files: dict[str, str], rules: list[int], modules: list[str] | None = None):
    make_tree(tmp_path, files)
    return scanmod.scan(tmp_path, modules=modules, rules=rules)


def lines_of(findings, rule: int, **kwargs):
    result = []
    for f in findings:
        if f.rule != rule:
            continue
        if any(getattr(f, key) != value for key, value in kwargs.items()):
            continue
        result.append(f)
    return result


def test_rule1_raw_pointer_arithmetic_positive_and_negative(tmp_path):
    text = (
        "int f(char *p, int *arr, int i)\n"
        "{\n"
        "    *(int *)(p + 4) = 1;\n"
        "    char *q = (char *)p + 8;\n"
        "    int ok = arr[i];\n"
        "    return ok;\n"
        "}\n"
    )
    findings = collect(tmp_path, {"TEST/a.cpp": text}, [1])
    assert any(f.category == "raw_pointer_deref_offset" and f.line == 3 for f in findings)
    assert any(f.category == "byte_pointer_arithmetic" and f.line == 4 for f in findings)
    assert not any(f.line == 5 for f in findings)
    assert all(f.status == scanmod.CANDIDATE for f in findings)


def test_rule2_dummy_volatile_void_and_do_while(tmp_path):
    text = (
        "void f(int x)\n"
        "{\n"
        "    volatile int v = 0;\n"
        "    int dummy;\n"
        "    (void)x;\n"
        "    do { x++; } while (0);\n"
        "}\n"
        "void clean(int x) { x++; }\n"
    )
    findings = collect(tmp_path, {"TEST/a.cpp": text}, [2])
    cats = {(f.category, f.line) for f in findings}
    assert ("volatile_qualifier", 3) in cats
    assert ("dummy_name", 4) in cats
    assert ("void_discard", 5) in cats
    assert ("do_while_zero", 6) in cats
    assert all(f.line <= 6 for f in findings)


def test_rule3_stacked_c_casts_and_cpp_casts(tmp_path):
    text = (
        "#define IDF_FIELD_COUNT 32\n"
        "void f(unsigned char x, int a, int b)\n"
        "{\n"
        "    u16 y = (u16)(s32)(u8)x;\n"
        "    int z = (int)x;\n"
        "    int w = (int)(IDF_FIELD_COUNT);\n"
        "    int nested = static_cast<int>(static_cast<unsigned>(x));\n"
        "    int sibling = static_cast<int>(a) + static_cast<int>(b);\n"
        "}\n"
    )
    findings = collect(tmp_path, {"TEST/a.cpp": text}, [3])
    c_casts = [f for f in findings if f.category == "stacked_c_cast"]
    cpp = [f for f in findings if f.category == "stacked_cpp_cast"]
    assert [f.line for f in c_casts] == [4]
    assert [f.line for f in cpp] == [7]
    assert not any(f.line in (5, 6, 8) for f in findings)


def test_rule4_inline_asm_intrinsics_and_approved_exception(tmp_path):
    files = {
        "TEST/a.cpp": (
            "void f()\n"
            "{\n"
            "    __asm { int 3 }\n"
            "    int x = _rotl(1, 2);\n"
            "    __int64 big = 0;\n"
            "}\n"
        ),
        "CORE/a_action.cpp": (
            "int CORE_ACTION::LoadAction(int x)\n"
            "{\n"
            "    __asm { nop }\n"
            "    return x;\n"
            "}\n"
            "int other(int x)\n"
            "{\n"
            "    __asm { nop }\n"
            "    return x;\n"
            "}\n"
        ),
    }
    make_tree(tmp_path, files)
    findings = scanmod.scan(tmp_path, rules=[4])
    test_findings = [f for f in findings if f.module == "TEST"]
    assert {f.category for f in test_findings} == {"inline_asm", "intrinsic"}
    assert all(f.status == scanmod.CANDIDATE for f in test_findings)
    assert not any("__int64" in f.snippet for f in findings)
    approved = [f for f in findings if f.status == scanmod.APPROVED_EXCEPTION]
    candidates = [f for f in findings if f.module == "CORE" and f.status == scanmod.CANDIDATE]
    assert len(approved) == 1 and approved[0].line == 3
    assert len(candidates) == 1 and candidates[0].line == 8


def test_rule5_goto_cleanup_and_non_cleanup(tmp_path):
    text = (
        "int f(int x)\n"
        "{\n"
        "    if (x) goto fail;\n"
        "    x++;\n"
        "    goto mid;\n"
        "mid:\n"
        "    x++;\n"
        "    return x;\n"
        "fail:\n"
        "    x = 0;\n"
        "    return x;\n"
        "}\n"
    )
    findings = collect(tmp_path, {"TEST/a.cpp": text}, [5])
    fail_goto = [f for f in findings if f.line == 3 and "goto" in f.snippet][0]
    mid_goto = [f for f in findings if f.line == 5 and "goto" in f.snippet][0]
    fail_label = [f for f in findings if f.line == 9][0]
    mid_label = [f for f in findings if f.line == 6][0]
    assert fail_goto.status == scanmod.LIKELY_EXEMPT
    assert fail_label.status == scanmod.LIKELY_EXEMPT
    assert mid_goto.status == scanmod.CANDIDATE
    assert mid_label.status == scanmod.CANDIDATE


def test_rule6_semantic_names_and_unk_placeholder(tmp_path):
    text = (
        "void f()\n"
        "{\n"
        "    int temp;\n"
        "    int var1;\n"
        "    int q;\n"
        "    dword unk_14;\n"
        "    int playerCount = 0;\n"
        "    for (int i = 0; i < 3; ++i) playerCount += i;\n"
        "}\n"
    )
    findings = collect(tmp_path, {"TEST/a.cpp": text}, [6])
    categories_by_line = {(f.line, f.category, f.status) for f in findings}
    assert (3, "placeholder_name", scanmod.CANDIDATE) in categories_by_line
    assert (4, "placeholder_name", scanmod.CANDIDATE) in categories_by_line
    assert (5, "single_letter_name", scanmod.CANDIDATE) in categories_by_line
    assert (6, "allowed_unk_placeholder", scanmod.LIKELY_EXEMPT) in categories_by_line
    assert not any(f.line == 7 for f in findings)
    assert any(f.line == 8 and f.category == "loop_single_letter_name" for f in findings)
    assert not any(f.category == "allowed_unk_placeholder" and f.status == scanmod.CANDIDATE for f in findings)


def test_rule7_array_byte_walking_and_offsets(tmp_path):
    text = (
        "void f(char *p, int *arr, int i, int byteOffset)\n"
        "{\n"
        "    char *base = p;\n"
        "    base = base + i * 0x20;\n"
        "    p += 4;\n"
        "    int v = *(arr + byteOffset);\n"
        "    char *q = (char *)arr + byteOffset;\n"
        "    int w = arr[i * 4];\n"
        "    int ok = arr[i];\n"
        "    int math = i + 2;\n"
        "}\n"
    )
    findings = collect(tmp_path, {"TEST/a.cpp": text}, [7])
    line_categories = {(f.line, f.category) for f in findings}
    assert any(line == 4 and cat == "indexed_numeric_stride" for line, cat in line_categories)
    assert any(line == 5 and cat == "pointer_increment_literal" for line, cat in line_categories)
    assert any(line == 6 and cat == "deref_offset_arithmetic" for line, cat in line_categories)
    assert any(line == 7 and cat == "byte_array_arithmetic" for line, cat in line_categories)
    assert any(line == 8 and cat == "array_numeric_stride" for line, cat in line_categories)
    assert not any(f.line in (9, 10) for f in findings)


def test_rule8_arrays_sizeof_memory_loop_offsets(tmp_path):
    text = (
        "extern int extVals[16];\n"
        "int globalVals[8];\n"
        "const char g_exact[6] = \"hello\";\n"
        "byte unk_14[16];\n"
        "struct S { int field[4]; };\n"
        "int namedCount[ARRAY_COUNT];\n"
        "int values[16];\n"
        "void f(char *buf, char *dst, int i)\n"
        "{\n"
        "    char scratch[32];\n"
        "    int n = sizeof(values) / sizeof(values[0]);\n"
        "    memset(buf, 0, 256);\n"
        "    memcpy(dst, buf, 0x40);\n"
        "    malloc(64);\n"
        "    memset(buf, 0, sizeof(buf));\n"
        "    for (i = 0; i < 16; ++i) values[i] = 0;\n"
        "    for (i = 0; i < 17; ++i) values[i] = 0;\n"
        "    buf = buf + 0x10;\n"
        "}\n"
    )
    findings = collect(tmp_path, {"TEST/a.cpp": text}, [8])
    # (a) fixed arrays
    by_line = {}
    for f in findings:
        by_line.setdefault(f.line, []).append(f)
    assert any(f.status == scanmod.CANDIDATE and f.category == "literal_array_extent" for f in by_line[1])
    assert any(f.status == scanmod.CANDIDATE and f.category == "literal_array_extent" for f in by_line[2])
    assert any(f.status == scanmod.CANDIDATE and f.category == "explicit_string_literal_extent" for f in by_line[3])
    assert any(f.status == scanmod.LIKELY_EXEMPT and f.category == "layout_placeholder_array" for f in by_line[4])
    assert any(f.status == scanmod.CANDIDATE and f.category == "literal_array_extent" for f in by_line[5])
    assert by_line.get(6) is None  # named extent, not a numeric literal
    assert any(f.status == scanmod.LIKELY_EXEMPT and f.category == "local_scratch_array" for f in by_line[10])
    # (b) sizeof(array)/sizeof(element)
    assert any(f.category == "sizeof_array_division" and f.line == 11 for f in findings)
    # (c) literal memory / alloc sizes
    assert {(f.line, f.category) for f in findings if f.category in ("literal_memory_size", "literal_alloc_size")} >= {
        (12, "literal_memory_size"),
        (13, "literal_memory_size"),
        (14, "literal_alloc_size"),
    }
    assert not any(f.line == 15 and f.category in ("literal_memory_size", "literal_alloc_size") for f in findings)
    # (g) loop bound matching declared array extent and hex offset
    assert any(f.category == "literal_loop_bound_array_extent" and f.line == 16 for f in findings)
    assert not any(f.category == "literal_loop_bound_array_extent" and f.line == 17 for f in findings)
    assert any(f.category == "literal_offset_or_stride" and f.line == 18 for f in findings)


def test_rule8_inferred_string_literal_extents(tmp_path):
    text = (
        "extern char g_externInferred[];\n"
        "char g_inferred[] = \"hello\";\n"
        "const char g_constInferred[] = \"hello\";\n"
        "char g_explicit[6] = \"hello\";\n"
        "char g_capacity[8] = \"hello\";\n"
        "extern const char g_externExplicit[6];\n"
        "void f()\n"
        "{\n"
        "    char localInferred[] = \"x\";\n"
        "    char localExplicit[2] = \"x\";\n"
        "}\n"
    )
    findings = collect(tmp_path, {"TEST/a.cpp": text}, [8])
    by_line = {}
    for f in findings:
        by_line.setdefault(f.line, []).append(f)
    for line in (1, 2, 3, 9):
        assert not any(f.category == "explicit_string_literal_extent" for f in by_line.get(line, []))
    assert any(
        f.status == scanmod.CANDIDATE and f.category == "explicit_string_literal_extent"
        for f in by_line[4]
    )
    assert any(
        f.status == scanmod.CANDIDATE and f.category == "literal_array_extent"
        for f in by_line[5]
    )
    assert any(
        f.status == scanmod.CANDIDATE and f.category == "literal_array_extent"
        for f in by_line[6]
    )
    assert any(
        f.status == scanmod.CANDIDATE and f.category == "explicit_string_literal_extent"
        for f in by_line[10]
    )


def test_rule8_hex_capacity_convention_and_define_hygiene(tmp_path):
    text = (
        "#define FOO_CAPACITY 0x40\n"
        "#define FOO_MASK 0xFF\n"
        "#define FOO_DECIMAL_COUNT 64\n"
        "#define foo_alias 4\n"
        "#define DUP_VALUE 1\n"
        "#define DUP_VALUE 2\n"
        "#define UNUSED_CAPACITY 16\n"
        "enum { BAR_SIZE = 0x100, BAZ_MASK = 0xFF, GOOD_COUNT = 32 };\n"
        "static const int QUX_COUNT = 0x20;\n"
        "static const int OK_COUNT = 32;\n"
        "int f()\n"
        "{\n"
        "    return FOO_CAPACITY + FOO_MASK + FOO_DECIMAL_COUNT + foo_alias + DUP_VALUE +\n"
        "           BAR_SIZE + BAZ_MASK + GOOD_COUNT + QUX_COUNT + OK_COUNT;\n"
        "}\n"
    )
    findings = collect(tmp_path, {"TEST/a.cpp": text}, [8])
    hex_candidates = [f for f in findings if f.category == "hex_capacity_constant"]
    assert {(f.line, f.status) for f in hex_candidates} >= {
        (1, scanmod.CANDIDATE),
        (8, scanmod.CANDIDATE),
        (9, scanmod.CANDIDATE),
    }
    # FOO_MASK, BAZ_MASK are exempt as masks/flags; decimal constants are clean.
    exempt_lines = {f.line for f in findings if f.category == "hex_constant_exempt"}
    assert 2 in exempt_lines and 8 in exempt_lines
    assert not any(f.line in (3, 4, 10) and f.category == "hex_capacity_constant" for f in findings)
    assert any(f.category == "define_not_upper_snake" and f.line == 4 for f in findings)
    assert any(f.category == "duplicate_define" and f.line in (5, 6) for f in findings)
    assert any(f.category == "unused_define" and f.line == 7 for f in findings)


def test_line_numbers_stable_across_comments_and_strings(tmp_path):
    text = (
        "// __asm (int)(int)x *(int*)(p + 4)\n"
        "/*\n"
        "   (char *)p + 4\n"
        "   __asm goto fail;\n"
        "*/\n"
        "const char *s = \"__asm (int)(int)x *(int*)(p + 4)\";\n"
        "void f(char *p)\n"
        "{\n"
        "    *(int *)(p + 4) = 1;\n"
        "    goto fail;\n"
        "fail:\n"
        "    return;\n"
        "}\n"
    )
    findings = collect(tmp_path, {"TEST/a.cpp": text}, [1, 3, 4, 5])
    assert any(f.rule == 1 and f.line == 9 for f in findings)
    assert any(f.rule == 5 and f.line == 10 for f in findings)
    assert not any(f.line in (1, 2, 3, 4, 5, 6) for f in findings)
    assert not any(f.rule in (3, 4) for f in findings)


def test_rule6_coordinate_loop_counter_and_layout_filters(tmp_path):
    text = (
        "void f()\n"
        "{\n"
        "    float x;\n"
        "    float y;\n"
        "    float z;\n"
        "    int i;\n"
        "    int j;\n"
        "    int k;\n"
        "    int e;\n"
        "    char pad0[4];\n"
        "    int ship1;\n"
        "}\n"
    )
    findings = collect(tmp_path, {"TEST/a.cpp": text}, [6])
    by_line = {}
    for f in findings:
        by_line.setdefault(f.line, []).append((f.category, f.status))
    for line in (3, 4, 5):
        assert ("conventional_coordinate_name", scanmod.LIKELY_EXEMPT) in by_line[line]
    for line in (6, 7, 8):
        assert ("loop_single_letter_name", scanmod.LIKELY_EXEMPT) in by_line[line]
    assert ("single_letter_name", scanmod.CANDIDATE) in by_line[9]
    assert ("allowed_layout_placeholder", scanmod.LIKELY_EXEMPT) in by_line[10]
    assert not any(cat == "numbered_name" for cat, _ in by_line[10])
    assert ("numbered_name", scanmod.CANDIDATE) in by_line[11]


def test_rule8_noise_filters_rand_layout_alias_and_extent_one(tmp_path):
    text = (
        "#define foo_alias 4\n"
        "#define g_optionWidth g_optionSettings.windowWidth\n"
        "void f()\n"
        "{\n"
        "    float v = (float)(rand() - 0x3FFF) * scale;\n"
        "    int n = value + 0x15;\n"
        "    char text[1];\n"
        "    int count = 0;\n"
        "    if (count < 1) count = text[0];\n"
        "}\n"
        "struct S { char pad_14[0xB4 - 0x14]; };\n"
        "int g_values[2];\n"
        "void g() { for (int i = 0; i < 2; ++i) g_values[i] = 0; }\n"
    )
    findings = collect(tmp_path, {"TEST/a.cpp": text}, [8])
    cats = {(f.line, f.category, f.status) for f in findings}
    assert (1, "define_not_upper_snake", scanmod.CANDIDATE) in cats
    assert (2, "define_alias_not_constant", scanmod.LIKELY_EXEMPT) in cats
    assert not any(line == 2 and cat == "define_not_upper_snake" for line, cat, _ in cats)
    assert (5, "random_scaling_offset", scanmod.LIKELY_EXEMPT) in cats
    assert not any(line == 5 and cat == "literal_offset_or_stride" for line, cat, _ in cats)
    assert (6, "literal_offset_or_stride", scanmod.CANDIDATE) in cats
    assert (9, "literal_loop_bound_extent_one", scanmod.LIKELY_EXEMPT) in cats
    assert not any(line == 9 and cat == "literal_loop_bound_array_extent" for line, cat, _ in cats)
    assert (11, "layout_placeholder_offset", scanmod.LIKELY_EXEMPT) in cats
    assert (11, "layout_placeholder_array", scanmod.LIKELY_EXEMPT) in cats
    assert not any(line == 11 and cat == "literal_offset_or_stride" for line, cat, _ in cats)
    assert (13, "literal_loop_bound_array_extent", scanmod.CANDIDATE) in cats


def test_rule8_layout_placeholder_offset_only_declarations(tmp_path):
    text = (
        "byte pad_14[0xB4 - 0x14];\n"
        "byte pad_15[0x20];\n"
        "void f()\n"
        "{\n"
        "    int z = pad_15[0xB4 - 0x14];\n"
        "}\n"
    )
    findings = collect(tmp_path, {"TEST/a.cpp": text}, [8])
    by_line = {}
    for f in findings:
        by_line.setdefault(f.line, []).append((f.category, f.status))
    assert ("layout_placeholder_offset", scanmod.LIKELY_EXEMPT) in by_line[1]
    assert ("literal_offset_or_stride", scanmod.CANDIDATE) in by_line[5]
    assert not any(
        cat == "layout_placeholder_offset" for cat, _ in by_line[5]
    )


def test_rule8_define_alias_requires_simple_member_access(tmp_path):
    text = (
        "#define m4 \"->\"\n"
        "#define m8 p->q + 1\n"
        "#define g_optionWidth g_optionSettings.windowWidth\n"
        "#define g_bspHit (CollisionQueryWorkspaceView()->m_bspHitTriangleIndex)\n"
        "#define g_plain other\n"
    )
    findings = collect(tmp_path, {"TEST/a.cpp": text}, [8])
    cats = {(f.line, f.category, f.status) for f in findings}
    for line in (1, 2, 5):
        assert (line, "define_not_upper_snake", scanmod.CANDIDATE) in cats
        assert not any(l == line and c == "define_alias_not_constant" for l, c, _ in cats)
    for line in (3, 4):
        assert (line, "define_alias_not_constant", scanmod.LIKELY_EXEMPT) in cats
        assert not any(l == line and c == "define_not_upper_snake" for l, c, _ in cats)


def test_rule8_rand_centering_only_minus(tmp_path):
    text = (
        "void f()\n"
        "{\n"
        "    float a = (float)(rand() - 0x3FFF);\n"
        "    float b = (float)(rand() + 0x3FFF);\n"
        "}\n"
    )
    findings = collect(tmp_path, {"TEST/a.cpp": text}, [8])
    by_line = {}
    for f in findings:
        by_line.setdefault(f.line, []).append((f.category, f.status))
    assert ("random_scaling_offset", scanmod.LIKELY_EXEMPT) in by_line[3]
    assert ("literal_offset_or_stride", scanmod.CANDIDATE) in by_line[4]
    assert not any(cat == "random_scaling_offset" for cat, _ in by_line[4])


def test_rule6_layout_placeholder_excludes_function_accessor(tmp_path):
    text = (
        "inline int &Unk90160(int x)\n"
        "{\n"
        "    return x;\n"
        "}\n"
    )
    findings = collect(tmp_path, {"TEST/a.cpp": text}, [6])
    cats = {(f.category, f.status, f.line) for f in findings}
    assert ("placeholder_name", scanmod.CANDIDATE, 1) in cats
    assert not any(cat == "allowed_layout_placeholder" for cat, _, _ in cats)


def test_cli_json_module_rule_include_exempt_and_fail_on(tmp_path, capsys):
    make_tree(
        tmp_path,
        {
            "ALPHA/a.cpp": "void f() { __asm { nop } int x = (int)(int)1; }\n",
            "BETA/b.cpp": "int f(int a) { return a + 1; }\n",
        },
    )
    report_path = tmp_path / "out" / "report.json"
    rc = scanmod.main(
        [
            "--root",
            str(tmp_path),
            "--module",
            "alpha",
            "--rule",
            "4",
            "--format",
            "json",
            "--json",
            str(report_path),
            "--include-exempt",
        ]
    )
    assert rc == 0
    stdout_data = json.loads(capsys.readouterr().out)
    file_data = json.loads(report_path.read_text(encoding="utf-8"))
    assert stdout_data == file_data
    assert set(file_data["summary"]["modules_scanned"]) == {"ALPHA"}
    assert file_data["rules"] == [4]
    assert file_data["summary"]["by_rule"]["4"]["total"] >= 1
    for item in file_data["findings"]:
        assert {"rule", "module", "path", "line", "snippet", "status", "reason"} <= set(item)
        assert item["module"] == "ALPHA"

    # Default hides exempt findings, but counts them in the summary.
    rc = scanmod.main(
        [
            "--root",
            str(tmp_path),
            "--module",
            "ALPHA",
            "--rule",
            "2",
            "--format",
            "json",
        ]
    )
    assert rc == 0
    data = json.loads(capsys.readouterr().out)
    assert data["findings"] == []
    assert data["summary"]["findings_total"] == 0

    # Candidate + --fail-on candidate -> exit 1; clean module -> 0.
    rc = scanmod.main(
        ["--root", str(tmp_path), "--module", "ALPHA", "--rule", "4", "--fail-on", "candidate"]
    )
    assert rc == 1
    capsys.readouterr()
    rc = scanmod.main(
        ["--root", str(tmp_path), "--module", "BETA", "--rule", "4", "--fail-on", "candidate"]
    )
    assert rc == 0
    capsys.readouterr()


def test_cli_rule_selection_and_deterministic_order(tmp_path, capsys):
    make_tree(
        tmp_path,
        {
            "BETA/b.cpp": "void f(char *p) { *(int *)(p + 4) = 1; }\n",
            "ALPHA/a.cpp": "void f(char *p) { int x = (int)(int)1; }\n",
        },
    )
    rc = scanmod.main(["--root", str(tmp_path), "--format", "json", "--rule", "1", "--rule", "3"])
    assert rc == 0
    data1 = json.loads(capsys.readouterr().out)
    assert data1["rules"] == [1, 3]
    keys = [(f["module"], f["path"], f["line"], f["rule"]) for f in data1["findings"]]
    assert keys == sorted(keys)
    rc = scanmod.main(["--root", str(tmp_path), "--format", "json", "--rule", "1", "--rule", "3"])
    assert rc == 0
    data2 = json.loads(capsys.readouterr().out)
    assert data1 == data2
    assert [f["module"] for f in data1["findings"]].count("ALPHA") >= 1
    assert [f["module"] for f in data1["findings"]].count("BETA") >= 1
    assert any(f["rule"] == 1 for f in data1["findings"])
    assert all(f["rule"] in (1, 3) for f in data1["findings"])


def test_cli_invalid_module_and_rule_return_2(tmp_path, capsys):
    make_tree(tmp_path, {"ALPHA/a.cpp": "void f() {}\n"})
    assert scanmod.main(["--root", str(tmp_path), "--module", "NOPE"]) == 2
    capsys.readouterr()
    assert scanmod.main(["--root", str(tmp_path), "--rule", "9"]) == 2
    capsys.readouterr()
