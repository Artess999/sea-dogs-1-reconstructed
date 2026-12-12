import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from funcmatch import disasm, masks, verdict
from funcmatch import pseudonorm


def _build(ref_code, our_code, *, masks_=(), problems=()):
    ref = disasm.decode_body(bytes.fromhex(ref_code), 0x10001000)
    our = disasm.decode_body(bytes.fromhex(our_code), 0x20002000)
    return masks.MaskBuild(tuple(masks_), tuple(problems)), ref, our


def test_equal_bytes_no_masks_is_exact():
    code = "8b0d00100000"
    build, ref, our = _build(code, code)
    result = verdict.verdict_for(
        ref_addr=0x10001000, our_addr=0x20002000,
        ref_body=bytes.fromhex(code), our_body=bytes.fromhex(code),
        ref_insns=ref, our_insns=our, mask_build=build, pseudo_equal=None,
    )
    assert result.status == "EXACT"
    assert result.uncertain == ()


def test_verified_masks_allow_exact():
    m = masks.Mask(1, 1, 4, "data", masks.Target("data", 0x1000, digest="x"),
                   masks.Target("data", 0x2000, digest="x"), "verified", "data")
    build, ref, our = _build("a100100000", "a100200000", masks_=[m])
    result = verdict.verdict_for(
        ref_addr=0x10001000, our_addr=0x20002000,
        ref_body=bytes.fromhex("a100100000"), our_body=bytes.fromhex("a100200000"),
        ref_insns=ref, our_insns=our, mask_build=build, pseudo_equal=None,
    )
    assert result.status == "EXACT"


def test_uncertain_mask_is_diff_and_points_at_the_operand():
    m = masks.Mask(1, 1, 4, "call", masks.Target("function", 0x1000),
                   masks.Target("function", 0x2000), "uncertain", "call")
    build, ref, our = _build("e805000000", "e805000000", masks_=[m])
    result = verdict.verdict_for(
        ref_addr=0x10001000, our_addr=0x20002000,
        ref_body=bytes.fromhex("e805000000"), our_body=bytes.fromhex("e805000000"),
        ref_insns=ref, our_insns=our, mask_build=build, pseudo_equal=None,
    )
    assert result.status == "DIFF"
    assert result.first_diff_off == 1
    assert result.note.startswith("mask-uncertain")
    assert result.uncertain == (1,)


def test_one_sided_relocation_problem_is_diff():
    problem = masks.MaskProblem(1, None, "reloc-one-sided", "ref has a reloc")
    build, ref, our = _build("a100100000", "a100100000", problems=[problem])
    result = verdict.verdict_for(
        ref_addr=0x10001000, our_addr=0x20002000,
        ref_body=bytes.fromhex("a100100000"), our_body=bytes.fromhex("a100100000"),
        ref_insns=ref, our_insns=our, mask_build=build, pseudo_equal=None,
    )
    assert result.status == "DIFF"
    assert result.note.startswith("reloc-one-sided")


def test_size_mismatch_is_diff():
    build, ref, our = _build("90", "9090")
    result = verdict.verdict_for(
        ref_addr=0x10001000, our_addr=0x20002000,
        ref_body=b"\x90", our_body=b"\x90\x90",
        ref_insns=ref, our_insns=our, mask_build=build, pseudo_equal=None,
    )
    assert result.status == "DIFF"
    assert result.first_diff_kind == "size"


def test_byte_difference_with_equal_pseudo_is_semantic():
    code = "8b0d00100000"
    build, ref, our = _build(code, "8b0d00200000")
    result = verdict.verdict_for(
        ref_addr=0x10001000, our_addr=0x20002000,
        ref_body=bytes.fromhex(code), our_body=bytes.fromhex("8b0d00200000"),
        ref_insns=ref, our_insns=our, mask_build=build, pseudo_equal=True,
    )
    assert result.status == "SEMANTIC"


def test_byte_difference_without_pseudo_is_diff():
    code = "8b0d00100000"
    build, ref, our = _build(code, "8b0d00200000")
    result = verdict.verdict_for(
        ref_addr=0x10001000, our_addr=0x20002000,
        ref_body=bytes.fromhex(code), our_body=bytes.fromhex("8b0d00200000"),
        ref_insns=ref, our_insns=our, mask_build=build, pseudo_equal=None,
    )
    assert result.status == "DIFF"
    assert result.note.startswith("pseudo-unavailable")


def test_demonstrated_target_mismatch_with_equal_pseudo_is_semantic():
    # The sizes and streams agree and the decompiler output is identical; only
    # a proven relocation target differs. That is SEMANTIC, not DIFF.
    problem = masks.MaskProblem(
        1, 1, "reloc-target",
        "targets do not resolve: 0x1000 vs 0x2000", True,
    )
    code = "a100100000"
    build, ref, our = _build(code, code, problems=[problem])
    result = verdict.verdict_for(
        ref_addr=0x10001000, our_addr=0x20002000,
        ref_body=bytes.fromhex(code), our_body=bytes.fromhex(code),
        ref_insns=ref, our_insns=our, mask_build=build, pseudo_equal=True,
    )
    assert result.status == "SEMANTIC"
    assert result.first_diff_kind == "target"
    assert result.note.startswith("pseudo-equal: reloc-target")


def test_unproven_reloc_target_with_equal_pseudo_stays_diff():
    # A bare "targets do not resolve" problem is missing evidence, not a
    # demonstrated mismatch: it must never be upgraded to SEMANTIC.
    problem = masks.MaskProblem(
        1, 1, "reloc-target", "targets do not resolve: 0x1000 vs 0x2000"
    )
    code = "a100100000"
    build, ref, our = _build(code, code, problems=[problem])
    result = verdict.verdict_for(
        ref_addr=0x10001000, our_addr=0x20002000,
        ref_body=bytes.fromhex(code), our_body=bytes.fromhex(code),
        ref_insns=ref, our_insns=our, mask_build=build, pseudo_equal=True,
    )
    assert result.status == "DIFF"
    assert result.note.startswith("reloc-target")


def test_semantic_branch_reports_uncertain_masks():
    problem = masks.MaskProblem(
        6, 6, "reloc-target", "function targets do not pair", True
    )
    uncertain = masks.Mask(1, 1, 4, "call", masks.Target("function", 0x1000),
                           masks.Target("function", 0x2000), "uncertain", "call")
    code = "e800000000a100100000"
    build, ref, our = _build(code, code, masks_=[uncertain], problems=[problem])
    result = verdict.verdict_for(
        ref_addr=0x10001000, our_addr=0x20002000,
        ref_body=bytes.fromhex(code), our_body=bytes.fromhex(code),
        ref_insns=ref, our_insns=our, mask_build=build, pseudo_equal=True,
    )
    assert result.status == "SEMANTIC"
    assert result.uncertain == (1,)


def test_one_sided_relocation_with_equal_pseudo_stays_diff():
    # Missing evidence is not a proven difference: the design requires DIFF.
    problem = masks.MaskProblem(1, None, "reloc-one-sided", "ref has a reloc")
    code = "a100100000"
    build, ref, our = _build(code, code, problems=[problem])
    result = verdict.verdict_for(
        ref_addr=0x10001000, our_addr=0x20002000,
        ref_body=bytes.fromhex(code), our_body=bytes.fromhex(code),
        ref_insns=ref, our_insns=our, mask_build=build, pseudo_equal=True,
    )
    assert result.status == "DIFF"
    assert result.note.startswith("reloc-one-sided")


def test_uncertain_mask_with_equal_pseudo_stays_diff():
    m = masks.Mask(1, 1, 4, "call", masks.Target("function", 0x1000),
                   masks.Target("function", 0x2000), "uncertain", "call")
    code = "e805000000"
    build, ref, our = _build(code, code, masks_=[m])
    result = verdict.verdict_for(
        ref_addr=0x10001000, our_addr=0x20002000,
        ref_body=bytes.fromhex(code), our_body=bytes.fromhex(code),
        ref_insns=ref, our_insns=our, mask_build=build, pseudo_equal=True,
    )
    assert result.status == "DIFF"
    assert result.note.startswith("mask-uncertain")


def test_shape_mismatch_with_equal_pseudo_is_semantic():
    build, ref, our = _build("b80010000090", "b800100000cc")
    result = verdict.verdict_for(
        ref_addr=0x10001000, our_addr=0x20002000,
        ref_body=bytes.fromhex("b80010000090"),
        our_body=bytes.fromhex("b800100000cc"),
        ref_insns=ref, our_insns=our, mask_build=build, pseudo_equal=True,
    )
    assert result.status == "SEMANTIC"
    assert result.first_diff_kind == "shape"
    assert result.note.startswith("pseudo-equal: shape")


def test_shape_offset_uses_body_address_after_a_skipped_range():
    # A skipped inline data range moves the instruction addresses; the
    # divergence offset must be insn.addr - body_addr, not a sum of sizes.
    ref_code = b"\x90" + b"\x00" * 4 + bytes.fromhex("b800100000") + bytes.fromhex("b800200000")
    our_code = b"\x90" + b"\x00" * 4 + bytes.fromhex("b800100000") + bytes.fromhex("31c0") + b"\x90" * 3
    ref = disasm.decode_body(ref_code, 0x10001000, [(0x10001001, 0x10001005)])
    our = disasm.decode_body(our_code, 0x20002000, [(0x20002001, 0x20002005)])
    build = masks.MaskBuild((), ())
    result = verdict.verdict_for(
        ref_addr=0x10001000, our_addr=0x20002000,
        ref_body=ref_code, our_body=our_code,
        ref_insns=ref, our_insns=our, mask_build=build, pseudo_equal=None,
    )
    assert result.status == "DIFF"
    assert result.first_diff_kind == "shape"
    assert result.first_diff_off == 10
    assert result.first_diff_ref == 0x1000100A


def test_memcmp_still_works_after_skipped_range():
    # Sanity: the same skipped-range decode still aligns the common prefix.
    code = b"\x90" + b"\x00" * 4 + bytes.fromhex("b800100000")
    insns = disasm.decode_body(code, 0x10001000, [(0x10001001, 0x10001005)])
    assert [insn.addr for insn in insns] == [0x10001000, 0x10001005]


def test_boundary_mismatch_is_diff():
    build, ref, our = _build("90", "90")
    result = verdict.verdict_for(
        ref_addr=0x10001000, our_addr=0x20002000,
        ref_body=b"\x90", our_body=b"\x90",
        ref_insns=ref, our_insns=our, mask_build=build, pseudo_equal=None,
        boundary="boundary-merge",
    )
    assert result.status == "DIFF"
    assert result.note.startswith("boundary-merge")


def test_pseudocode_normalization_ignores_renumbering_and_addresses():
    ref = "int f() { v1 = sub_10001000(0x10002000); return v1; }"
    our = "int f() { v7 = FUNC(ADDR); return v7; }"
    assert verdict.pseudo_equal(ref, our)


def test_pseudocode_normalization_keeps_operations():
    assert not verdict.pseudo_equal("v1 = a + b;", "v1 = a - b;")


def test_shape_mismatch_reports_the_first_bad_instruction():
    build, ref, our = _build("b80010000090", "b800100000cc")
    result = verdict.verdict_for(
        ref_addr=0x10001000, our_addr=0x20002000,
        ref_body=bytes.fromhex("b80010000090"), our_body=bytes.fromhex("b800100000cc"),
        ref_insns=ref, our_insns=our, mask_build=build, pseudo_equal=None,
    )
    assert result.status == "DIFF"
    assert result.first_diff_kind == "shape"
    assert result.first_diff_off == 5
    assert result.first_diff_ref == 0x10001005
    assert result.first_diff_our == 0x20002005


def test_byte_difference_reports_the_first_absolute_address():
    code = "8b0d00100000"
    build, ref, our = _build(code, "8b0d00200000")
    result = verdict.verdict_for(
        ref_addr=0x10001000, our_addr=0x20002000,
        ref_body=bytes.fromhex(code), our_body=bytes.fromhex("8b0d00200000"),
        ref_insns=ref, our_insns=our, mask_build=build, pseudo_equal=False,
    )
    assert result.status == "DIFF"
    assert result.first_diff_kind == "byte"
    assert result.first_diff_off == 3
    assert result.first_diff_ref == 0x10001003
    assert result.first_diff_our == 0x20002003
    assert result.masks == ()


def test_every_uncertain_mask_offset_is_listed():
    m1 = masks.Mask(1, 1, 4, "call", masks.Target("function", 0x1000),
                    masks.Target("function", 0x2000), "uncertain", "first")
    m2 = masks.Mask(6, 6, 4, "call", masks.Target("function", 0x1010),
                    masks.Target("function", 0x2010), "uncertain", "second")
    code = "e800000000e800000000"
    build, ref, our = _build(code, code, masks_=[m1, m2])
    result = verdict.verdict_for(
        ref_addr=0x10001000, our_addr=0x20002000,
        ref_body=bytes.fromhex(code), our_body=bytes.fromhex(code),
        ref_insns=ref, our_insns=our, mask_build=build, pseudo_equal=None,
    )
    assert result.status == "DIFF"
    assert result.uncertain == (1, 6)
    assert result.note.startswith("mask-uncertain")
    assert result.masks == (m1, m2)


def test_normalize_drops_comments_and_local_declarations():
    text = (
        "// header\n"
        "int f()\n"
        "{\n"
        "  unsigned int v1; // eax\n"
        "  char buf[16];\n"
        "  return v1;\n"
        "}\n"
    )
    tokens = pseudonorm.normalize_pseudocode(text)
    assert "v1" not in tokens
    assert "unsigned" not in tokens
    assert "buf" not in tokens
    assert tokens.count("VAR") == 1
    assert "return" in tokens


def test_normalize_maps_storage_classes_and_register_aliases():
    assert pseudonorm.normalize_pseudocode("v1 = a2;") == [
        "VAR", "=", "ARG", ";",
    ]
    assert pseudonorm.normalize_pseudocode("var_8 = arg_4;") == [
        "VAR", "=", "ARG", ";",
    ]
    assert pseudonorm.normalize_pseudocode("*(ebp - 8) = eax;") == [
        "*", "(", "STACK", ")", "=", "REG", ";",
    ]


def test_normalize_maps_helper_names_and_addresses():
    assert pseudonorm.normalize_pseudocode("nullsub_1(0x401000);") == [
        "FUNC", "(", "ADDR", ")", ";",
    ]
    assert pseudonorm.normalize_pseudocode("j_10001000();") == [
        "FUNC", "(", ")", ";",
    ]


def test_mask_problem_reports_target_kind():
    problem = masks.MaskProblem(1, None, "reloc-one-sided", "ref has a reloc")
    build, ref, our = _build("a100100000", "a100100000", problems=[problem])
    result = verdict.verdict_for(
        ref_addr=0x10001000, our_addr=0x20002000,
        ref_body=bytes.fromhex("a100100000"), our_body=bytes.fromhex("a100100000"),
        ref_insns=ref, our_insns=our, mask_build=build, pseudo_equal=None,
    )
    assert result.first_diff_kind == "target"
    assert result.note.startswith("reloc-one-sided")


def test_comment_markers_inside_literals_are_not_comments():
    assert not pseudonorm.pseudo_equal('f("http://a")', 'f("http://b")')
    assert not pseudonorm.pseudo_equal("f('/*')", "f('/')")
    assert pseudonorm.pseudo_equal(
        'f("/*x*/"); // /* this is a line comment\ng();',
        'f("/*x*/");\ng();',
    )


def test_cast_spellings_normalize_equal():
    assert pseudonorm.pseudo_equal("v1 = (int)a1;", "v1 = (_DWORD)a1;")
    assert pseudonorm.pseudo_equal(
        "v1 = (char *)a1;", "v1 = (PCHAR)a1;"
    )
    assert pseudonorm.pseudo_equal(
        "v1 = (const DWORD *)a1;", "v1 = (const UINT32 *)a1;"
    )
    assert pseudonorm.normalize_pseudocode("v1 = (unsigned long)a1;") == [
        "VAR", "=", "CAST", "ARG", ";",
    ]
    assert pseudonorm.normalize_pseudocode("v1 = (int)(DWORD)a1;") == [
        "VAR", "=", "CAST", "CAST", "ARG", ";",
    ]


def test_parenthesized_expression_is_not_a_cast():
    assert pseudonorm.normalize_pseudocode("v1 = (a1 + a2);") == [
        "VAR", "=", "(", "ARG", "+", "ARG", ")", ";",
    ]
    assert pseudonorm.normalize_pseudocode("v1 = (a1);") == [
        "VAR", "=", "(", "ARG", ")", ";",
    ]
    assert pseudonorm.normalize_pseudocode("v1 = (NULL) + a1;") == [
        "VAR", "=", "(", "NULL", ")", "+", "ARG", ";",
    ]


def test_misaligned_verified_mask_is_diff():
    m = masks.Mask(1, 2, 4, "data", masks.Target("data", 0x1000),
                   masks.Target("data", 0x2000), "verified", "data")
    code = "a100100000"
    build, ref, our = _build(code, code, masks_=[m])
    result = verdict.verdict_for(
        ref_addr=0x10001000, our_addr=0x20002000,
        ref_body=bytes.fromhex(code), our_body=bytes.fromhex(code),
        ref_insns=ref, our_insns=our, mask_build=build, pseudo_equal=None,
    )
    assert result.status == "DIFF"
    assert result.first_diff_kind == "target"
    assert result.note.startswith("mask-misaligned")


def test_unknown_mask_confidence_is_diff():
    m = masks.Mask(1, 1, 4, "data", masks.Target("data", 0x1000),
                   masks.Target("data", 0x2000), "provisional", "data")
    code = "a100100000"
    build, ref, our = _build(code, code, masks_=[m])
    result = verdict.verdict_for(
        ref_addr=0x10001000, our_addr=0x20002000,
        ref_body=bytes.fromhex(code), our_body=bytes.fromhex(code),
        ref_insns=ref, our_insns=our, mask_build=build, pseudo_equal=None,
    )
    assert result.status == "DIFF"
    assert result.first_diff_kind == "target"
    assert result.note.startswith("mask-confidence")
