import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from funcmatch import disasm, masks


def _insns(code, base):
    return disasm.decode_body(bytes.fromhex(code), base)


def _image(text=b"\x90\x90\x90\x90"):
    import compare
    data = bytearray(0x200 + len(text))
    data[0x200:] = text
    return compare.Image(
        path=Path("x.dll"), data=bytes(data),
        sections=[compare.Section(".text", 0x1000, len(text), 0x200, len(text))],
        image_base=0x10000000, ts_offset=0, checksum_offset=0,
        debug_dir=(0, 0), export_dir=(0, 0),
    )


def test_relocation_coverage_validates_targets():
    image = _image()
    assert masks.relocation_coverage(image, {0x1001: 0x10001002}) == "full"
    assert masks.relocation_coverage(image, {0x1001: 0x20000000}) == "none"
    assert masks.relocation_coverage(
        image, {0x1001: 0x10001002, 0x1002: 0x20000000}
    ) == "partial"
    assert masks.relocation_coverage(image, {}) == "none"


def test_call_target_paired_is_verified():
    ref = _insns("e805000000", 0x10001000)   # -> 0x1000100A
    our = _insns("e805000000", 0x20002000)   # -> 0x2000200A
    build = masks.build_masks(
        ref, our,
        ref_relocs={}, our_relocs={}, ref_imports={}, our_imports={},
        ref_base=0x10000000, our_base=0x20000000,
        ref_func_starts={0x1000100A}, our_func_starts={0x2000200A},
        our_to_ref={0x2000200A: 0x1000100A},
    )
    assert len(build.masks) == 1
    assert build.masks[0].kind == "call"
    assert build.masks[0].confidence == "verified"
    assert build.problems == ()


def test_call_target_unpaired_is_uncertain():
    ref = _insns("e805000000", 0x10001000)
    our = _insns("e805000000", 0x20002000)
    build = masks.build_masks(
        ref, our,
        ref_relocs={}, our_relocs={}, ref_imports={}, our_imports={},
        ref_base=0x10000000, our_base=0x20000000,
        ref_func_starts={0x1000100A}, our_func_starts={0x2000200A},
        our_to_ref={},
    )
    assert build.masks[0].confidence == "uncertain"


def test_mask_offset_uses_body_address_after_a_skipped_range():
    ref_code = b"\x00" * 4 + bytes.fromhex("e805000000")
    our_code = b"\x00" * 4 + bytes.fromhex("e805000000")
    ref = disasm.decode_body(ref_code, 0x10001000, [(0x10001000, 0x10001004)])
    our = disasm.decode_body(our_code, 0x20002000, [(0x20002000, 0x20002004)])
    build = masks.build_masks(
        ref, our,
        ref_relocs={}, our_relocs={}, ref_imports={}, our_imports={},
        ref_base=0x10000000, our_base=0x20000000,
        ref_func_starts={0x1000100E}, our_func_starts={0x2000200E},
        our_to_ref={0x2000200E: 0x1000100E},
        ref_body_addr=0x10001000, our_body_addr=0x20002000,
        ref_body_size=len(ref_code), our_body_size=len(our_code),
    )
    assert len(build.masks) == 1
    assert build.masks[0].ref_off == 5
    assert build.masks[0].our_off == 5


def test_interior_local_branch_is_verified():
    # A jump to the same function-relative offset is the same local target
    # even though it is not a function start (a switch arm, a shared tail).
    ref = _insns("e9fbffffff", 0x10001000)   # jmp 0x10001000 (self)
    our = _insns("e9fbffffff", 0x20002000)   # jmp 0x20002000 (self)
    build = masks.build_masks(
        ref, our,
        ref_relocs={}, our_relocs={}, ref_imports={}, our_imports={},
        ref_base=0x10000000, our_base=0x20000000,
        ref_func_starts=set(), our_func_starts=set(), our_to_ref={},
    )
    assert len(build.masks) == 1
    assert build.masks[0].kind == "jmp"
    assert build.masks[0].confidence == "verified"
    assert "local target" in build.masks[0].evidence
    assert build.problems == ()


def test_relocation_to_a_local_interior_target_is_verified():
    # SEH handler pointers and other self-references are stored through a
    # relocation and land inside the same function at the same offset.
    code = "a100100000" + "90" * 0x1A
    ref = _insns(code, 0x10001000)
    our = _insns(code, 0x20002000)
    build = masks.build_masks(
        ref, our,
        ref_relocs={0x10001001: 0x10001018},
        our_relocs={0x20002001: 0x20002018},
        ref_imports={}, our_imports={},
        ref_base=0x10000000, our_base=0x20000000,
        ref_func_starts=set(), our_func_starts=set(), our_to_ref={},
    )
    assert len(build.masks) == 1
    assert build.masks[0].confidence == "verified"
    assert "local target off 0x18" in build.masks[0].evidence
    assert build.problems == ()


def test_relocation_to_a_different_local_offset_is_uncertain():
    code = "a100100000" + "90" * 0x1A
    ref = _insns(code, 0x10001000)
    our = _insns(code, 0x20002000)
    build = masks.build_masks(
        ref, our,
        ref_relocs={0x10001001: 0x10001018},
        our_relocs={0x20002001: 0x20002010},
        ref_imports={}, our_imports={},
        ref_base=0x10000000, our_base=0x20000000,
        ref_func_starts=set(), our_func_starts=set(), our_to_ref={},
    )
    assert build.masks == ()
    assert build.problems[0].kind == "data-uncertain"
    assert build.problems[0].proven is False


def test_interior_branch_with_different_offset_is_uncertain():
    ref = _insns("e9fbffffff", 0x10001000)   # jmp 0x10001000
    our = _insns("e9fcffffff", 0x20002000)   # jmp 0x20002001 (inside, off 1)
    build = masks.build_masks(
        ref, our,
        ref_relocs={}, our_relocs={}, ref_imports={}, our_imports={},
        ref_base=0x10000000, our_base=0x20000000,
        ref_func_starts=set(), our_func_starts=set(), our_to_ref={},
    )
    assert build.masks[0].confidence == "uncertain"


def test_relocation_on_one_side_is_a_problem_not_a_mask():
    ref = _insns("a100100000", 0x10001000)   # mov eax, [0x1000]
    our = _insns("a100200000", 0x20002000)   # mov eax, [0x2000]
    build = masks.build_masks(
        ref, our,
        ref_relocs={0x10001001: 0x10001000}, our_relocs={},
        ref_imports={}, our_imports={},
        ref_base=0x10000000, our_base=0x20000000,
        ref_func_starts=set(), our_func_starts=set(), our_to_ref={},
    )
    assert build.masks == ()
    assert build.problems[0].kind == "reloc-one-sided"


def test_iat_same_import_is_verified():
    ref = _insns("ff1500100000", 0x10001000)  # call [0x1000]
    our = _insns("ff1500200000", 0x20002000)  # call [0x2000]
    build = masks.build_masks(
        ref, our,
        ref_relocs={}, our_relocs={},
        ref_imports={0x1000: "KERNEL32.dll!Sleep"},
        our_imports={0x2000: "KERNEL32.dll!Sleep"},
        ref_base=0x10000000, our_base=0x20000000,
        ref_func_starts=set(), our_func_starts=set(), our_to_ref={},
    )
    assert build.masks[0].kind == "iat"
    assert build.masks[0].confidence == "verified"


def test_iat_different_import_is_a_problem():
    ref = _insns("ff1500100000", 0x10001000)
    our = _insns("ff1500200000", 0x20002000)
    build = masks.build_masks(
        ref, our,
        ref_relocs={}, our_relocs={},
        ref_imports={0x1000: "KERNEL32.dll!Sleep"},
        our_imports={0x2000: "USER32.dll!MessageBoxA"},
        ref_base=0x10000000, our_base=0x20000000,
        ref_func_starts=set(), our_func_starts=set(), our_to_ref={},
    )
    assert build.problems[0].kind == "iat-mismatch"


def test_plain_immediate_is_not_masked():
    ref = _insns("6800100000", 0x10001000)
    our = _insns("6820100000", 0x20002000)
    build = masks.build_masks(
        ref, our,
        ref_relocs={}, our_relocs={}, ref_imports={}, our_imports={},
        ref_base=0x10000000, our_base=0x20000000,
        ref_func_starts=set(), our_func_starts=set(), our_to_ref={},
    )
    assert build.masks == ()
    assert build.problems == ()


def test_relocations_reads_higlow_entries_and_warns():
    from types import SimpleNamespace
    image = _image((0x10001002).to_bytes(4, "little") + b"\x00" * 4)
    image.pe = SimpleNamespace(DIRECTORY_ENTRY_BASERELOC=[
        SimpleNamespace(entries=[
            SimpleNamespace(type=3, rva=0x1000),
            SimpleNamespace(type=0, rva=0x1004),
            SimpleNamespace(type=5, rva=0x1002),
        ])
    ])
    warned = len(masks.RELOCATION_WARNINGS)
    assert masks.relocations(image) == {0x10001000: 0x10001002}
    assert len(masks.RELOCATION_WARNINGS) == warned + 1


def test_imports_maps_names_and_ordinals():
    from types import SimpleNamespace
    image = _image()
    image.pe = SimpleNamespace(DIRECTORY_ENTRY_IMPORT=[
        SimpleNamespace(dll=b"KERNEL32.dll", imports=[
            SimpleNamespace(address=0x10001010, name=b"Sleep", ordinal=None),
            SimpleNamespace(address=0x10001014, name=None, ordinal=7),
        ])
    ])
    assert masks.imports(image) == {
        0x10001010: "KERNEL32.dll!Sleep",
        0x10001014: "KERNEL32.dll!#7",
    }


def _named_image(base, entries):
    from dataclasses import replace
    from types import SimpleNamespace
    image = _image()
    image.pe = SimpleNamespace(DIRECTORY_ENTRY_IMPORT=[
        SimpleNamespace(dll=b"USER32.dll", imports=[
            SimpleNamespace(address=base + rva, name=name, ordinal=None)
            for rva, name in entries
        ])
    ])
    return replace(image, image_base=base)


def test_ref_imports_prefers_the_image_table():
    ref = _named_image(0x10000000, [(0x1010, b"Sleep")])
    companion = _named_image(0x20000000, [(0x2010, b"Beep")])
    assert masks.ref_imports(ref, companion) == {0x10001010: "USER32.dll!Sleep"}


def test_ref_imports_rebases_the_companion_table():
    ref = _image()  # a packed recovered image: no import directory
    companion = _named_image(0x20000000, [(0x2010, b"Sleep"), (0x2014, b"Beep")])
    assert masks.ref_imports(ref, companion) == {
        0x10002010: "USER32.dll!Sleep",
        0x10002014: "USER32.dll!Beep",
    }


def test_ref_imports_without_a_companion_names_nothing():
    assert masks.ref_imports(_image(), None) == {}


def test_iat_operand_matches_across_dll_case():
    ref = _insns("ff2500100010", 0x10002000)   # jmp dword ptr [0x10001000]
    our = _insns("ff2500200020", 0x20003000)   # jmp dword ptr [0x20002000]
    build = masks.build_masks(
        ref, our,
        ref_relocs={}, our_relocs={},
        ref_imports={0x10001000: "kernel32.dll!Sleep"},
        our_imports={0x20002000: "KERNEL32.dll!Sleep"},
        ref_base=0x10000000, our_base=0x20000000,
        ref_func_starts=set(), our_func_starts=set(), our_to_ref={},
    )
    assert [mask.kind for mask in build.masks] == ["iat"]
    assert build.masks[0].confidence == "verified"
    assert build.problems == ()


def test_relocation_function_pair_is_verified():
    ref = _insns("a100100000", 0x10001000)
    our = _insns("a100200000", 0x20002000)
    build = masks.build_masks(
        ref, our,
        ref_relocs={0x10001001: 0x1000100A},
        our_relocs={0x20002001: 0x2000200A},
        ref_imports={}, our_imports={},
        ref_base=0x10000000, our_base=0x20000000,
        ref_func_starts={0x1000100A}, our_func_starts={0x2000200A},
        our_to_ref={0x2000200A: 0x1000100A},
    )
    assert len(build.masks) == 1
    assert (build.masks[0].ref_off, build.masks[0].our_off) == (1, 1)
    assert build.masks[0].kind == "reloc"
    assert build.masks[0].confidence == "verified"
    assert build.problems == ()


def test_relocation_target_mismatch_is_a_problem():
    ref = _insns("a100100000", 0x10001000)
    our = _insns("a100200000", 0x20002000)
    build = masks.build_masks(
        ref, our,
        ref_relocs={0x10001001: 0x1000100A},
        our_relocs={0x20002001: 0x2000200A},
        ref_imports={}, our_imports={},
        ref_base=0x10000000, our_base=0x20000000,
        ref_func_starts={0x1000100A}, our_func_starts={0x2000200A},
        our_to_ref={0x2000200A: 0x1000100B},
    )
    assert build.masks == ()
    assert build.problems[0].kind == "reloc-target"


def test_data_reference_needs_a_content_match():
    ref = _insns("a100100000", 0x10001000)
    our = _insns("a100200000", 0x20002000)
    calls = []

    def same(left, right):
        calls.append((left, right))
        return "same", "digest"

    build = masks.build_masks(
        ref, our,
        ref_relocs={}, our_relocs={}, ref_imports={}, our_imports={},
        ref_base=0x10000000, our_base=0x20000000,
        ref_func_starts=set(), our_func_starts=set(), our_to_ref={},
        data_compare=same,
        ref_ranges=[(0x1000, 0x1004)], our_ranges=[(0x2000, 0x2004)],
    )
    assert calls == [(0x1000, 0x2000)]
    assert build.masks[0].kind == "data"
    assert build.masks[0].confidence == "verified"
    assert build.masks[0].ref_target.digest == "digest"


def test_unproven_data_content_is_not_a_demonstrated_mismatch():
    ref = _insns("a100100000", 0x10001000)
    our = _insns("a100200000", 0x20002000)
    build = masks.build_masks(
        ref, our,
        ref_relocs={}, our_relocs={}, ref_imports={}, our_imports={},
        ref_base=0x10000000, our_base=0x20000000,
        ref_func_starts=set(), our_func_starts=set(), our_to_ref={},
        data_compare=lambda left, right: ("unproven", "bytes:cap vs bytes:cap"),
        ref_ranges=[(0x1000, 0x1004)], our_ranges=[(0x2000, 0x2004)],
    )
    assert build.masks == ()
    assert build.problems[0].kind == "data-uncertain"
    assert build.problems[0].proven is False


def test_proven_data_difference_is_a_demonstrated_mismatch():
    ref = _insns("a100100000", 0x10001000)
    our = _insns("a100200000", 0x20002000)
    build = masks.build_masks(
        ref, our,
        ref_relocs={}, our_relocs={}, ref_imports={}, our_imports={},
        ref_base=0x10000000, our_base=0x20000000,
        ref_func_starts=set(), our_func_starts=set(), our_to_ref={},
        data_compare=lambda left, right: ("differs", ""),
        ref_ranges=[(0x1000, 0x1004)], our_ranges=[(0x2000, 0x2004)],
    )
    assert build.masks == ()
    assert build.problems[0].kind == "data-mismatch"
    assert build.problems[0].proven is True


def test_indexed_memory_is_not_a_data_reference():
    ref = _insns("8b8500100000", 0x10001000)   # mov eax, [ebp+0x1000]
    our = _insns("8b8500200000", 0x20002000)   # mov eax, [ebp+0x2000]
    build = masks.build_masks(
        ref, our,
        ref_relocs={}, our_relocs={}, ref_imports={}, our_imports={},
        ref_base=0x10000000, our_base=0x20000000,
        ref_func_starts=set(), our_func_starts=set(), our_to_ref={},
        data_compare=lambda left, right: ("same", "digest"),
        ref_ranges=[(0x1000, 0x1004)], our_ranges=[(0x2000, 0x2004)],
    )
    assert build.masks == ()
    assert build.problems == ()


def _jump_table_build(callback=None):
    ref = _insns("ff248500100010", 0x10001000)   # jmp [eax*4 + 0x10001000]
    our = _insns("ff248500100020", 0x20002000)   # jmp [eax*4 + 0x20001000]
    kwargs = {} if callback is None else {"jump_table_compare": callback}
    return masks.build_masks(
        ref, our,
        ref_relocs={}, our_relocs={}, ref_imports={}, our_imports={},
        ref_base=0x10000000, our_base=0x20000000,
        ref_func_starts=set(), our_func_starts=set(), our_to_ref={},
        **kwargs,
    )


def test_jump_table_equal_entries_are_verified():
    calls = []

    def compare(ref_va, our_va):
        calls.append((ref_va, our_va))
        return True, "jump table 2 entries"

    build = _jump_table_build(compare)
    assert calls == [(0x10001000, 0x20001000)]
    assert len(build.masks) == 1
    assert build.masks[0].kind == "jump-table"
    assert build.masks[0].confidence == "verified"
    assert build.masks[0].evidence == "jump table 2 entries"
    assert build.problems == ()


def test_jump_table_mismatch_is_a_problem():
    build = _jump_table_build(
        lambda ref_va, our_va: (False, "mismatch: entries differ")
    )
    assert build.masks == ()
    assert build.problems[0].kind == "jump-table-mismatch"
    assert build.problems[0].proven is True
    assert "entries differ" in build.problems[0].note


def test_jump_table_incomplete_is_uncertain():
    build = _jump_table_build(
        lambda ref_va, our_va: (False, "incomplete: extent unproven")
    )
    assert len(build.masks) == 1
    assert build.masks[0].kind == "jump-table"
    assert build.masks[0].confidence == "uncertain"
    assert build.masks[0].evidence == "incomplete: extent unproven"


def test_indexed_array_small_displacement_is_not_a_jump_table():
    # `[edi*4 + 4]` is ordinary array indexing; a displacement below the image
    # base is clearly not a table address.
    calls = []
    ref = _insns("8d048d04000000", 0x10001000)   # lea eax, [ecx*4 + 4]
    our = _insns("8d048d04000000", 0x20002000)
    build = masks.build_masks(
        ref, our,
        ref_relocs={}, our_relocs={}, ref_imports={}, our_imports={},
        ref_base=0x10000000, our_base=0x20000000,
        ref_func_starts=set(), our_func_starts=set(), our_to_ref={},
        jump_table_compare=lambda a, b: calls.append((a, b)) or (True, "x"),
    )
    assert build.masks == ()
    assert build.problems == ()
    assert calls == []


def test_mapped_unclassified_table_without_a_callback_is_uncertain():
    # A mapped base may be a real table even when no data range classifies it;
    # silently skipping it could produce a false EXACT.
    build = _jump_table_build()
    assert len(build.masks) == 1
    assert build.masks[0].kind == "jump-table"
    assert build.masks[0].confidence == "uncertain"
    assert build.problems == ()


def test_callback_not_a_table_is_left_to_the_byte_comparison():
    calls = []

    def compare(ref_va, our_va):
        calls.append((ref_va, our_va))
        return False, "not-a-table: first entry is not a code target"

    build = _jump_table_build(compare)
    assert calls == [(0x10001000, 0x20001000)]
    assert build.masks == ()
    assert build.problems == ()


def test_iat_branch_requires_an_address_bearing_operand():
    # [eax + ecx*4 + 0x1000] has a displacement but is not address-bearing.
    ref = _insns("8b848800100000", 0x10001000)
    our = _insns("8b848800200000", 0x20002000)
    build = masks.build_masks(
        ref, our,
        ref_relocs={}, our_relocs={},
        ref_imports={0x1000: "KERNEL32.dll!Sleep"},
        our_imports={0x2000: "KERNEL32.dll!Sleep"},
        ref_base=0x10000000, our_base=0x20000000,
        ref_func_starts=set(), our_func_starts=set(), our_to_ref={},
    )
    assert build.masks == ()
    assert build.problems == ()


# ---------------------------------------------------------------------------
# The 2019 witness supplies the missing address-bearing evidence


class _Proof:
    """A stand-in for ``witness.WitnessOperand``."""

    def __init__(
        self,
        kind="address",
        name="",
        evidence="witness-reloc rva 0x1001",
        patch_va=0x90000000,
    ):
        self.kind = kind
        self.name = name
        self.evidence = evidence
        self.patch_va = patch_va


class _StubWitness:
    """A witness stub that returns one proof and records the queries."""

    def __init__(self, proof):
        self.proof = proof
        self.calls = []

    def operand(self, ref_addr, ref_body, ref_insns, off):
        self.calls.append((ref_addr, off))
        return self.proof


def _witness_build(
    code_ref="a100100000",
    code_our="a100200000",
    *,
    proof=None,
    ref_reloc=None,
    our_reloc=None,
    ref_imports=None,
    our_imports=None,
    data_compare=None,
    table_compare=None,
    ref_ranges=(),
    our_ranges=(),
):
    ref = _insns(code_ref, 0x10001000)
    our = _insns(code_our, 0x20002000)
    return masks.build_masks(
        ref,
        our,
        ref_relocs={} if ref_reloc is None else {0x10001001: ref_reloc},
        our_relocs={} if our_reloc is None else {0x20002001: our_reloc},
        ref_imports=ref_imports or {},
        our_imports=our_imports or {},
        ref_base=0x10000000,
        our_base=0x20000000,
        ref_func_starts=set(),
        our_func_starts=set(),
        our_to_ref={},
        data_compare=None,
        ref_ranges=ref_ranges,
        our_ranges=our_ranges,
        witness=_StubWitness(proof) if proof is not None else None,
        ref_body=bytes.fromhex(code_ref),
        witness_data_compare=data_compare,
        witness_table_compare=table_compare,
    )


def test_witness_resolves_a_one_sided_relocation_to_a_data_mask():
    calls = []

    def data_compare(ref_value, our_value, access_size, patch_va):
        calls.append((ref_value, our_value))
        return "same", "digest extent 4"

    build = _witness_build(
        proof=_Proof(kind="address"),
        ref_reloc=0x1000,
        data_compare=data_compare,
    )

    assert calls == [(0x1000, 0x2000)]
    assert len(build.masks) == 1
    mask = build.masks[0]
    assert mask.kind == "data"
    assert mask.confidence == "verified"
    assert mask.origin == "witness"
    assert "witness-reloc" in mask.evidence
    assert mask.ref_target.addr == 0x1000
    assert mask.our_target.addr == 0x2000
    assert build.problems == ()


def test_witness_names_the_import_and_ignores_dll_case():
    build = _witness_build(
        proof=_Proof(
            kind="iat",
            name="KERNEL32.dll!Sleep",
            evidence="witness-iat KERNEL32.dll!Sleep",
        ),
        ref_reloc=0x1000,
        ref_imports={0x1000: "kernel32.dll!Sleep"},
        our_imports={0x2000: "KERNEL32.dll!Sleep"},
    )

    assert len(build.masks) == 1
    mask = build.masks[0]
    assert mask.kind == "iat"
    assert mask.confidence == "verified"
    assert mask.origin == "witness"
    assert mask.ref_target.name == "kernel32.dll!Sleep"
    assert mask.our_target.name == "KERNEL32.dll!Sleep"
    assert "iat KERNEL32.dll!Sleep" in mask.evidence
    assert build.problems == ()


def test_witness_iat_name_mismatch_is_a_proven_problem():
    build = _witness_build(
        proof=_Proof(kind="iat", name="KERNEL32.dll!Sleep"),
        ref_reloc=0x1000,
        ref_imports={0x1000: "KERNEL32.dll!Sleep"},
        our_imports={0x2000: "USER32.dll!MessageBoxA"},
    )

    assert build.masks == ()
    assert build.problems[0].kind == "iat-mismatch"
    assert build.problems[0].proven is True
    assert "USER32.dll!MessageBoxA" in build.problems[0].note


def test_witness_iat_verifies_when_the_ref_has_no_import_table():
    # ENGINE's recovered dump has no import table, so the recovered side
    # cannot name the slot. W2's proof is the patch name against our table;
    # a missing ref name is not a disagreement.
    build = _witness_build(
        proof=_Proof(kind="iat", name="KERNEL32.dll!Sleep"),
        ref_reloc=0x1000,
        our_imports={0x2000: "KERNEL32.dll!Sleep"},
    )

    assert len(build.masks) == 1
    assert build.masks[0].kind == "iat"
    assert build.masks[0].confidence == "verified"
    assert build.masks[0].origin == "witness"
    assert build.masks[0].ref_target.name == ""
    assert build.problems == ()


def test_witness_iat_with_a_different_ref_name_is_a_proven_problem():
    # When the recovered import table does exist and names a different entry,
    # masking the operand would hide a real reference difference.
    build = _witness_build(
        proof=_Proof(kind="iat", name="KERNEL32.dll!Sleep"),
        ref_reloc=0x1000,
        ref_imports={0x1000: "USER32.dll!MessageBoxA"},
        our_imports={0x2000: "KERNEL32.dll!Sleep"},
    )

    assert build.masks == ()
    assert build.problems[0].kind == "iat-mismatch"
    assert build.problems[0].proven is True
    assert "USER32.dll!MessageBoxA" in build.problems[0].note


def test_witness_data_content_difference_is_a_proven_problem():
    build = _witness_build(
        proof=_Proof(kind="address"),
        ref_reloc=0x1000,
        data_compare=lambda ref_value, our_value, _access, _patch: ("differs", ""),
    )

    assert build.masks == ()
    assert build.problems[0].kind == "data-mismatch"
    assert build.problems[0].proven is True


def test_witness_unproven_data_content_stays_uncertain():
    build = _witness_build(
        proof=_Proof(kind="address"),
        ref_reloc=0x1000,
        data_compare=lambda ref_value, our_value, _access, _patch: (
            "unproven",
            "no known our-side extent",
        ),
    )

    assert build.masks == ()
    assert build.problems[0].kind == "data-uncertain"
    assert build.problems[0].proven is False


def test_witness_without_an_s_comparator_cannot_verify_data():
    build = _witness_build(
        proof=_Proof(kind="address"),
        ref_reloc=0x1000,
        data_compare=None,
    )

    assert build.masks == ()
    assert build.problems[0].kind == "data-uncertain"
    assert build.problems[0].proven is False


def test_witness_abstention_keeps_the_reloc_one_sided_problem():
    build = _witness_build(proof=None, ref_reloc=0x1000)

    assert build.masks == ()
    assert build.problems[0].kind == "reloc-one-sided"


def test_witness_resolves_a_bare_immediate():
    # No relocation on either side: only the witness knows this push imm32 is
    # an address. The strict S comparator proves the content equal.
    build = _witness_build(
        code_ref="6800100000",
        code_our="6820100000",
        proof=_Proof(kind="address", evidence="witness-abs rva 0x1000"),
        data_compare=lambda ref_value, our_value, _access, _patch: ("same", "digest extent 4"),
    )

    assert len(build.masks) == 1
    assert build.masks[0].kind == "data"
    assert build.masks[0].origin == "witness"
    assert "witness-abs" in build.masks[0].evidence
    assert build.problems == ()


def test_witness_resolves_a_one_sided_data_range():
    # ENGINE's shape: the our-side globals know the target, the recovered
    # globals do not, so the absolute memory reference is one-sided.
    build = _witness_build(
        proof=_Proof(kind="address", evidence="witness-abs rva 0x45031C"),
        our_ranges=[(0x2000, 0x2004)],
        data_compare=lambda ref_value, our_value, _access, _patch: ("same", "digest extent 4"),
    )

    assert len(build.masks) == 1
    assert build.masks[0].kind == "data"
    assert build.masks[0].origin == "witness"
    assert build.problems == ()


def test_witness_is_not_consulted_when_the_operand_bytes_agree():
    witness = _StubWitness(_Proof(kind="address"))
    ref = _insns("a100100000", 0x10001000)
    our = _insns("a100100000", 0x20002000)
    build = masks.build_masks(
        ref,
        our,
        ref_relocs={},
        our_relocs={},
        ref_imports={},
        our_imports={},
        ref_base=0x10000000,
        our_base=0x20000000,
        ref_func_starts=set(),
        our_func_starts=set(),
        our_to_ref={},
        witness=witness,
        ref_body=bytes.fromhex("a100100000"),
    )

    assert build.masks == ()
    assert build.problems == ()
    assert witness.calls == []


def test_witness_data_compares_ref_and_our_never_the_patch_value():
    calls = []

    def data_compare(ref_value, our_value, access_size, patch_va):
        calls.append((ref_value, our_value))
        return "same", "digest extent 4"

    build = _witness_build(
        proof=_Proof(kind="address", patch_va=0xDEADBEEF),
        ref_reloc=0x1000,
        data_compare=data_compare,
    )

    # The patch's own address is not a comparison input.
    assert calls == [(0x1000, 0x2000)]
    assert build.masks[0].ref_target.addr == 0x1000
    assert build.masks[0].our_target.addr == 0x2000
    assert build.masks[0].ref_target.digest == "digest extent 4"


def test_access_window_rule_is_enabled_by_the_amendment():
    from funcmatch import config

    assert config.ACCESS_WINDOW is True


def test_witness_access_window_verifies_at_the_operand_width():
    calls = []

    def data_compare(ref_value, our_value, access_size, patch_va):
        calls.append((ref_value, our_value, access_size))
        return "same-window", f"{access_size}B"

    build = _witness_build(
        code_ref="668b0d00100000",
        code_our="668b0d00200000",
        proof=_Proof(kind="address", evidence="witness-abs rva 0x1000"),
        data_compare=data_compare,
    )

    # The comparator receives the access width (mov cx -> 2 bytes), not the
    # 4-byte encoded displacement width.
    assert calls == [(0x1000, 0x2000, 2)]
    assert len(build.masks) == 1
    mask = build.masks[0]
    assert mask.kind == "data"
    assert mask.label == "data-window"
    assert mask.confidence == "verified"
    assert mask.origin == "witness"
    assert mask.evidence == "witness-abs rva 0x1000; data-window 2B"
    assert build.problems == ()


def test_witness_access_window_difference_is_a_proven_problem():
    build = _witness_build(
        code_ref="668b0d00100000",
        code_our="668b0d00200000",
        proof=_Proof(kind="address"),
        data_compare=lambda ref_value, our_value, _access, _patch: (
            "window-differs",
            "2B",
        ),
    )

    assert build.masks == ()
    assert build.problems[0].kind == "data-mismatch"
    assert build.problems[0].proven is True
    assert "data-window 2B differs" in build.problems[0].note


def test_witness_access_window_is_not_used_without_a_witness():
    # The direct data rule must never fall back to the access width: the
    # window is scoped to operands the witness proved address-bearing.
    builds = []
    calls = []

    def witness_compare(ref_value, our_value, access_size, patch_va):
        calls.append((ref_value, our_value, access_size))
        return "same-window", "2B"

    ref = _insns("668b0d00100000", 0x10001000)
    our = _insns("668b0d00200000", 0x20002000)
    builds.append(
        masks.build_masks(
            ref,
            our,
            ref_relocs={},
            our_relocs={},
            ref_imports={},
            our_imports={},
            ref_base=0x10000000,
            our_base=0x20000000,
            ref_func_starts=set(),
            our_func_starts=set(),
            our_to_ref={},
            data_compare=None,
            witness=None,
            witness_data_compare=witness_compare,
        )
    )

    assert calls == []
    assert builds[0].masks == ()
    assert builds[0].problems == ()


def test_witness_access_window_never_reads_the_patch_value():
    calls = []

    def data_compare(ref_value, our_value, access_size, patch_va):
        calls.append((ref_value, our_value, access_size))
        return "same-window", "4B"

    build = _witness_build(
        proof=_Proof(kind="address", patch_va=0xDEADBEEF),
        ref_reloc=0x1000,
        data_compare=data_compare,
    )

    assert calls == [(0x1000, 0x2000, 4)]
    assert build.masks[0].label == "data-window"
    assert "data-window 4B" in build.masks[0].evidence


# ---------------------------------------------------------------------------
# W3: the witness identifies a data pointer table and the entries pair


def _push_build(**kwargs):
    """A bare ``push imm32`` pair with no relocation on either side."""
    return _witness_build(
        code_ref="6800100000",
        code_our="6800200000",
        **kwargs,
    )


def test_witness_table_entries_pair_to_a_verified_data_mask():
    calls = []

    def table_compare(ref_table, our_table):
        calls.append((ref_table, our_table))
        return True, "table entries=3 paired"

    build = _push_build(
        proof=_Proof(kind="address", evidence="witness-reloc rva 0x1001"),
        table_compare=table_compare,
        # The strict S rule has no extent here; only the table proof can
        # verify the operand, which is the point of W3.
        data_compare=lambda ref_value, our_value, _access, _patch: (
            "unproven",
            "no known our-side extent",
        ),
    )

    assert calls == [(0x1000, 0x2000)]
    assert len(build.masks) == 1
    mask = build.masks[0]
    assert mask.kind == "data"
    assert mask.confidence == "verified"
    assert mask.origin == "witness"
    assert mask.evidence == "witness-reloc rva 0x1001; table entries=3 paired"
    assert mask.ref_target.addr == 0x1000
    assert mask.our_target.addr == 0x2000
    assert build.problems == ()


def test_witness_table_mismatch_keeps_the_access_window_off():
    # A table-like run whose entries did not pair must not be retried as raw
    # data: its first word is an address, so a window comparison could verify
    # or "mismatch" it for the wrong reason. The comparator gets width 0.
    calls = []

    def data_compare(ref_value, our_value, access_size, patch_va):
        calls.append(access_size)
        if access_size == 0:
            return "unproven", "no known our-side extent"
        return "same-window", f"{access_size}B"

    build = _push_build(
        proof=_Proof(kind="address"),
        table_compare=lambda ref_table, our_table: (
            False,
            "mismatch: entry 1 ref:0x10001000 vs ref:0x10001010",
        ),
        data_compare=data_compare,
    )

    assert calls == [0]
    assert build.masks == ()
    assert build.problems[0].kind == "data-uncertain"
    assert build.problems[0].proven is False


def test_witness_not_a_table_still_uses_the_access_window():
    calls = []

    def data_compare(ref_value, our_value, access_size, patch_va):
        calls.append(access_size)
        return "same-window", f"{access_size}B"

    build = _push_build(
        proof=_Proof(kind="address"),
        table_compare=lambda ref_table, our_table: (
            False,
            "not-a-table: fewer than two paired entries",
        ),
        data_compare=data_compare,
    )

    assert calls == [4]
    assert len(build.masks) == 1
    assert build.masks[0].label == "data-window"
    assert build.problems == ()


def test_witness_table_entry_mismatch_abstains():
    build = _push_build(
        proof=_Proof(kind="address"),
        table_compare=lambda ref_table, our_table: (
            False,
            "mismatch: entry 1 ref:0x10001000 vs ref:0x10001010",
        ),
        data_compare=lambda ref_value, our_value, _access, _patch: (
            "unproven",
            "no known our-side extent",
        ),
    )

    # No table mask; the row keeps the W2 diagnosis and cannot become EXACT.
    assert build.masks == ()
    assert build.problems[0].kind == "data-uncertain"
    assert build.problems[0].proven is False
    assert "witness-reloc" in build.problems[0].note


def test_witness_table_without_a_pairable_entry_abstains():
    calls = []

    def table_compare(ref_table, our_table):
        calls.append((ref_table, our_table))
        return False, "not-a-table: fewer than two paired entries"

    build = _push_build(
        proof=_Proof(kind="address"),
        table_compare=table_compare,
        data_compare=None,
    )

    assert calls == [(0x1000, 0x2000)]
    assert build.masks == ()
    assert build.problems[0].kind == "data-uncertain"


def test_witness_table_is_not_consulted_without_an_address_proof():
    calls = []

    def table_compare(ref_table, our_table):
        calls.append((ref_table, our_table))
        return True, "table entries=2 paired"

    build = _witness_build(
        ref_reloc=0x1000,
        table_compare=table_compare,
    )

    assert calls == []
    assert build.masks == ()
    assert build.problems[0].kind == "reloc-one-sided"


def test_witness_table_kind_is_resolved_only_by_the_table_proof():
    # A witness that claims ``table`` must prove it entry by entry; a failed
    # proof is an abstention, not a reason to fall back to content.
    build = _push_build(
        proof=_Proof(kind="table", evidence="witness-table rva 0x1000"),
        table_compare=lambda ref_table, our_table: (
            False,
            "mismatch: entry 0 ref:0x10001000 vs ref:0x10001010",
        ),
        data_compare=lambda ref_value, our_value, _access, _patch: ("same", "digest extent 4"),
    )

    assert build.masks == ()
    assert build.problems == ()


def test_witness_table_kind_without_a_comparator_abstains():
    build = _push_build(
        proof=_Proof(kind="table"),
        data_compare=lambda ref_value, our_value, _access, _patch: ("same", "digest extent 4"),
    )

    assert build.masks == ()
    assert build.problems == ()


def test_witness_iat_proof_never_uses_the_table_rule():
    calls = []

    def table_compare(ref_table, our_table):
        calls.append((ref_table, our_table))
        return True, "table entries=2 paired"

    build = _witness_build(
        proof=_Proof(kind="iat", name="KERNEL32.dll!Sleep"),
        ref_reloc=0x1000,
        ref_imports={0x1000: "KERNEL32.dll!Sleep"},
        our_imports={0x2000: "KERNEL32.dll!Sleep"},
        table_compare=table_compare,
    )

    assert calls == []
    assert build.masks[0].kind == "iat"
    assert build.problems == ()


def test_equal_unresolved_relocation_values_still_need_content_proof():
    # Same stored address in two images is not proof that the target content is
    # equal; without a comparator it stays uncertain.
    ref = _insns("a100100000", 0x10001000)
    our = _insns("a100200000", 0x20002000)
    build = masks.build_masks(
        ref, our,
        ref_relocs={0x10001001: 0x12345678},
        our_relocs={0x20002001: 0x12345678},
        ref_imports={}, our_imports={},
        ref_base=0x10000000, our_base=0x20000000,
        ref_func_starts=set(), our_func_starts=set(), our_to_ref={},
    )
    assert build.masks == ()
    assert build.problems[0].kind == "data-uncertain"
    assert build.problems[0].proven is False


# ---------------------------------------------------------------------------
# W5: the witness patch target classifies staticness


def test_witness_mask_records_the_patch_target_and_passes_it_to_the_comparator():
    calls = []

    def data_compare(ref_value, our_value, access_size, patch_va):
        calls.append((ref_value, our_value, access_size, patch_va))
        return "same-static", "0x11111111"

    build = _witness_build(
        proof=_Proof(kind="address", patch_va=0x90003000),
        ref_reloc=0x1000,
        data_compare=data_compare,
    )

    # The patch target is the mask's audit metadata and a classifier input; it
    # is never a compared value.
    assert calls == [(0x1000, 0x2000, 4, 0x90003000)]
    mask = build.masks[0]
    assert mask.label == "static-witness"
    assert mask.patch_va == 0x90003000
    assert mask.confidence == "verified"
    assert mask.evidence == (
        "witness-reloc rva 0x1001; data static ref=patch 0x11111111"
    )
    assert build.problems == ()


def test_witness_static_mismatch_is_a_proven_labelled_problem():
    build = _witness_build(
        proof=_Proof(kind="address", patch_va=0x90003000),
        ref_reloc=0x1000,
        data_compare=lambda ref_value, our_value, _access, _patch: (
            "static-differs",
            "ref=patch 0x11111111 our 0x22222222",
        ),
    )

    assert build.masks == ()
    problem = build.problems[0]
    assert problem.kind == "data-mismatch"
    assert problem.proven is True
    assert problem.label == "static-mismatch"
    assert problem.ref_off == 1
    assert "data static mismatch" in problem.note
    assert "0x11111111" in problem.note and "0x22222222" in problem.note


def test_witness_static_target_is_not_offered_after_a_table_refusal():
    # A table-like run whose entries did not pair is compared only over its
    # strict extent: the first-address dword must not be "verified" as a static
    # scalar while the entry proof is refusing.
    calls = []

    def data_compare(ref_value, our_value, access_size, patch_va):
        calls.append(patch_va)
        return "unproven", "no known our-side extent"

    build = _push_build(
        proof=_Proof(kind="address", patch_va=0x90003000),
        table_compare=lambda ref_table, our_table: (
            False,
            "mismatch: entry 1 ref:0x1000 vs ref:0x2000",
        ),
        data_compare=data_compare,
    )

    assert calls == [0]
    assert build.masks == ()
    assert build.problems[0].kind == "data-uncertain"


def test_witness_without_a_patch_target_passes_zero():
    calls = []

    def data_compare(ref_value, our_value, access_size, patch_va):
        calls.append(patch_va)
        return "same", "digest extent 4"

    build = _witness_build(
        proof=_Proof(kind="address", patch_va=0),
        ref_reloc=0x1000,
        data_compare=data_compare,
    )

    assert calls == [0]
    assert build.masks[0].label == "data-sig"
    assert build.masks[0].patch_va == 0
