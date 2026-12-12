import json
import sys
from pathlib import Path
from types import SimpleNamespace

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import pytest

import compare
from funcmatch import disasm, inventory, witness
from funcmatch.errors import SetupError

PATCH_BASE = 0x10000000
REF_ADDR = 0x40001000

#: A patch body is 0x1000 bytes into the image and maps the whole [0x1000,
#: 0x5000) range, so 0x10003000/0x10004000 are mapped patch VAs.
TEXT_VA = 0x1000
TEXT_SIZE = 0x4000


def _image(
    code=b"", *, code_va=TEXT_VA, base=PATCH_BASE, reloc_rvas=(), imports=()
):
    data = bytearray(0x200 + TEXT_SIZE)
    if code:
        start = 0x200 + (code_va - TEXT_VA)
        data[start:start + len(code)] = code
    image = compare.Image(
        path=Path("patch.dll"),
        data=bytes(data),
        sections=[
            compare.Section(".text", TEXT_VA, TEXT_SIZE, 0x200, TEXT_SIZE)
        ],
        image_base=base,
        ts_offset=0,
        checksum_offset=0,
        debug_dir=(0, 0),
        export_dir=(0, 0),
    )
    if reloc_rvas or imports:
        image.pe = SimpleNamespace(
            DIRECTORY_ENTRY_BASERELOC=[
                SimpleNamespace(
                    entries=[
                        SimpleNamespace(type=3, rva=rva) for rva in reloc_rvas
                    ]
                )
            ],
            DIRECTORY_ENTRY_IMPORT=[
                SimpleNamespace(dll=b"KERNEL32.dll", imports=list(imports))
            ],
        )
    return image


def _image_with_slot(code, value):
    """An image whose dword at patch VA 0x10003000 is *value*."""
    image = _image(code)
    slot = 0x200 + (0x3000 - TEXT_VA)
    data = bytearray(image.data)
    data[slot:slot + 4] = value.to_bytes(4, "little")
    image.data = bytes(data)
    return image


def _import(address, name=b"Sleep"):
    return SimpleNamespace(address=address, name=name, ordinal=None)


def _mov_abs(target):
    """mov eax, dword ptr [target]"""
    return b"\xa1" + target.to_bytes(4, "little")


def _call_abs(target):
    """call dword ptr [target]"""
    return b"\xff\x15" + target.to_bytes(4, "little")


def _push_imm(value):
    return b"\x68" + value.to_bytes(4, "little")


def _insns(code, addr=REF_ADDR):
    return disasm.decode_body(code, addr)


def _witness(image, bodies, module="ENGINE"):
    return witness.Witness.build(module, image, bodies)


def _ask(w, ref_code, off, *, ref_addr=REF_ADDR):
    return w.operand(ref_addr, ref_code, _insns(ref_code, ref_addr), off)


# ---------------------------------------------------------------------------
# Identity: body_key / masked_hash


def test_body_key_ignores_values_but_not_shapes():
    left = _insns(_mov_abs(0x40004000))
    right = disasm.decode_body(_mov_abs(0x10003000), 0x10001000)
    assert witness.body_key(left) == witness.body_key(right)

    other = _insns(b"\xff\x15" + (0x40004000).to_bytes(4, "little"))
    assert witness.body_key(left) != witness.body_key(other)


def test_masked_hash_zeroes_immediate_and_displacement_fields():
    left = _insns(_mov_abs(0x40004000))
    right = disasm.decode_body(_mov_abs(0x10003000), 0x10001000)
    assert witness.masked_hash(_mov_abs(0x40004000), left, REF_ADDR) == (
        witness.masked_hash(_mov_abs(0x10003000), right, 0x10001000)
    )
    # A byte outside every value field is body content and must not be masked.
    nop_body = _mov_abs(0x10003000) + b"\x90"
    xchg_body = _mov_abs(0x10003000) + b"\x91"
    assert witness.masked_hash(
        xchg_body, _insns(xchg_body, 0x10001000), 0x10001000
    ) != witness.masked_hash(
        nop_body, _insns(nop_body, 0x10001000), 0x10001000
    )


# ---------------------------------------------------------------------------
# Address-bearing proof


def test_absolute_memory_operand_yields_address_evidence():
    patch_body = _mov_abs(0x10003000)
    w = _witness(_image(patch_body), [(0x10001000, patch_body)])
    ref_body = _mov_abs(0x40004000)

    result = _ask(w, ref_body, 1)

    assert result is not None
    assert result.kind == "address"
    assert result.name == ""
    assert result.patch_func == 0x10001000
    assert result.patch_va == 0x10003000
    assert result.patch_reloc is False
    assert result.evidence == "witness-abs rva 0x3000"


def test_relocated_immediate_yields_address_evidence():
    patch_body = _push_imm(0x10003000)
    # The HIGHLOW entry is at the immediate bytes (file RVA 0x1001).
    w = _witness(
        _image(patch_body, reloc_rvas=(0x1001,)),
        [(0x10001000, patch_body)],
    )
    ref_body = _push_imm(0x40004000)

    result = _ask(w, ref_body, 1)

    assert result is not None
    assert result.kind == "address"
    assert result.patch_va == 0x10003000
    assert result.patch_reloc is True
    assert result.evidence == "witness-reloc rva 0x1001"


def test_iat_operand_names_the_import():
    patch_body = _call_abs(0x10004000)
    w = _witness(
        _image(patch_body, imports=[_import(0x10004000)]),
        [(0x10001000, patch_body)],
    )
    ref_body = _call_abs(0x40004000)

    result = _ask(w, ref_body, 2)

    assert result is not None
    assert result.kind == "iat"
    assert result.name == "KERNEL32.dll!Sleep"
    assert result.patch_va == 0x10004000
    assert result.evidence == "witness-iat KERNEL32.dll!Sleep"


def test_relocated_iat_operand_reports_both_labels():
    patch_body = _push_imm(0x10004000)
    w = _witness(
        _image(
            patch_body,
            reloc_rvas=(0x1001,),
            imports=[_import(0x10004000)],
        ),
        [(0x10001000, patch_body)],
    )
    result = _ask(w, _push_imm(0x40004000), 1)

    assert result is not None
    assert result.kind == "iat"
    assert result.name == "KERNEL32.dll!Sleep"
    assert result.patch_reloc is True
    assert result.evidence == (
        "witness-reloc rva 0x1001; witness-iat KERNEL32.dll!Sleep"
    )


def test_import_name_keeps_the_patch_spelling():
    # The witness reports the patch's own spelling; the case-insensitive DLL
    # comparison against our import is the W2 wiring, not this layer.
    patch_body = _call_abs(0x10004000)
    image = _image(patch_body, imports=[_import(0x10004000)])
    image.pe.DIRECTORY_ENTRY_IMPORT[0].dll = b"kernel32.dll"
    w = _witness(image, [(0x10001000, patch_body)])

    result = _ask(w, _call_abs(0x40004000), 2)
    assert result is not None
    assert result.name == "kernel32.dll!Sleep"


def test_plain_constant_is_not_an_address():
    patch_body = _push_imm(0x12345678)
    w = _witness(_image(patch_body), [(0x10001000, patch_body)])
    assert _ask(w, _push_imm(0x11111111), 1) is None


def test_unrelocated_immediate_in_a_mapped_section_is_not_proved():
    # A bare imm32 that happens to fall inside the image is still a constant:
    # only a relocation or an absolute memory form proves it is an address.
    patch_body = _push_imm(0x10003000)
    w = _witness(_image(patch_body), [(0x10001000, patch_body)])
    assert _ask(w, _push_imm(0x40004000), 1) is None


def test_absolute_memory_operand_outside_the_image_is_not_proved():
    patch_body = _mov_abs(0x90003000)
    w = _witness(_image(patch_body), [(0x10001000, patch_body)])
    assert _ask(w, _mov_abs(0x40004000), 1) is None


# ---------------------------------------------------------------------------
# Abstention paths


def test_different_body_size_has_no_counterpart():
    patch_body = _mov_abs(0x10003000) + b"\x90"
    w = _witness(_image(patch_body), [(0x10001000, patch_body)])
    assert _ask(w, _mov_abs(0x40004000), 1) is None


def test_different_instruction_shape_has_no_counterpart():
    patch_body = _call_abs(0x10003000)
    w = _witness(_image(patch_body), [(0x10001000, patch_body)])
    assert _ask(w, _mov_abs(0x40004000), 1) is None


def test_non_operand_byte_difference_has_no_counterpart():
    # Same sizes and shapes, but a byte outside imm/disp differs: not
    # masked-identical, so the patch may not speak for this body.
    ref_body = _mov_abs(0x40004000) + b"\x90"
    patch_body = _mov_abs(0x10003000) + b"\x91"
    w = _witness(_image(patch_body), [(0x10001000, patch_body)])
    assert _ask(w, ref_body, 1) is None


def test_offset_must_hold_a_four_byte_operand():
    patch_body = _mov_abs(0x10003000)
    w = _witness(_image(patch_body), [(0x10001000, patch_body)])
    ref_body = _mov_abs(0x40004000)

    assert _ask(w, ref_body, 0) is None      # opcode, not a value field
    assert _ask(w, ref_body, 99) is None     # outside the body


def test_matching_candidates_that_disagree_abstain():
    first = _mov_abs(0x10003000)
    second = _mov_abs(0x10003100)
    w = _witness(
        _image(first),
        [(0x10001000, first), (0x10002000, second)],
    )
    assert _ask(w, _mov_abs(0x40004000), 1) is None


def test_matching_candidates_that_agree_return_one_result():
    body = _mov_abs(0x10003000)
    w = _witness(
        _image(body),
        [(0x10001000, body), (0x10002000, body)],
    )
    result = _ask(w, _mov_abs(0x40004000), 1)

    assert result is not None
    assert result.patch_func == 0x10001000   # deterministic, lowest address
    assert result.patch_va == 0x10003000


def test_same_import_through_two_slots_agrees():
    first = _call_abs(0x10004000)
    second = _call_abs(0x10004100)
    w = _witness(
        _image(
            first,
            imports=[_import(0x10004000), _import(0x10004100)],
        ),
        [(0x10001000, first), (0x10002000, second)],
    )
    result = _ask(w, _call_abs(0x40004000), 2)

    assert result is not None
    assert result.kind == "iat"
    assert result.name == "KERNEL32.dll!Sleep"


def test_undecodable_patch_body_is_skipped_not_fatal():
    w = _witness(_image(), [(0x10001000, b"\xff\xff")])
    assert w.indexed == 0
    assert w.skipped == 1


# ---------------------------------------------------------------------------
# The patch is a witness, never a content source


def test_patch_content_bytes_never_influence_the_result():
    patch_body = _mov_abs(0x10003000)
    ref_body = _mov_abs(0x40004000)

    first = _image_with_slot(patch_body, 0x11223344)
    second = _image_with_slot(patch_body, 0xAABBCCDD)

    one = _ask(_witness(first, [(0x10001000, patch_body)]), ref_body, 1)
    two = _ask(_witness(second, [(0x10001000, patch_body)]), ref_body, 1)

    assert one is not None and two is not None
    assert one == two
    assert one.kind == "address"
    assert one.evidence.startswith("witness-")
    # The recovered operand differs from the patch operand, which is exactly
    # what identity allows; the result names the patch address and no content.
    assert ref_body != patch_body
    assert one.patch_va == 0x10003000


# ---------------------------------------------------------------------------
# Reading the patch value at a witness target (W5)


def test_read_dword_returns_the_patch_file_value():
    image = _image_with_slot(_mov_abs(0x10003000), 0x11223344)

    assert witness.read_dword(image, 0x10003000) == 0x11223344
    # The witness method is the same read, used by the comparison path.
    w = _witness(image, [])
    assert w.dword(0x10003000) == 0x11223344


def test_read_dword_abstains_outside_the_image():
    image = _image()

    assert witness.read_dword(image, 0x0FFFFFFF) is None   # below the base
    assert witness.read_dword(image, 0x10005000) is None   # past the section
    assert witness.read_dword(image, 0x10004FFE) is None   # crosses the end
    assert witness.read_dword(None, 0x10003000) is None


def test_read_dword_is_not_a_reference_for_our_bytes():
    # Two patch images with different file values at the same slot must both be
    # readable and distinct: the value is the patch's own, not a shared truth.
    one = _image_with_slot(_mov_abs(0x10003000), 0x11111111)
    two = _image_with_slot(_mov_abs(0x10003000), 0x22222222)

    assert witness.read_dword(one, 0x10003000) == 0x11111111
    assert witness.read_dword(two, 0x10003000) == 0x22222222


def test_executable_section_follows_the_pe_characteristics():
    image = _image()
    image.sections[0].name = ".data"
    image.pe = SimpleNamespace(
        sections=[
            SimpleNamespace(
                VirtualAddress=0x1000,
                Misc_VirtualSize=TEXT_SIZE,
                SizeOfRawData=TEXT_SIZE,
                Characteristics=0x60000020,   # code | execute | read
            ),
            SimpleNamespace(
                VirtualAddress=0x5000,
                Misc_VirtualSize=0x1000,
                SizeOfRawData=0x1000,
                Characteristics=0x40000040,   # initialized data | read
            ),
        ]
    )

    assert witness.in_executable_section(image, 0x10003000) is True
    assert witness.in_executable_section(image, 0x10005000) is False
    assert witness.in_executable_section(image, 0x0FFFFFFF) is False


def test_executable_section_falls_back_to_the_section_name():
    code = _image()
    data = _image()
    data.sections[0].name = ".data"

    assert witness.in_executable_section(code, 0x10003000) is True
    assert witness.in_executable_section(data, 0x10003000) is False
    assert witness.in_executable_section(None, 0x10003000) is False


# ---------------------------------------------------------------------------
# Loading and the patch-dump guard


def test_load_rejects_a_non_2019_module():
    with pytest.raises(SetupError):
        witness.Witness.load("DIALOG")


def _load_target(tmp_path, digest):
    binary = tmp_path / "ENGINE.exe"
    binary.write_bytes(b"patch binary")
    dump = tmp_path / "dump"
    dump.mkdir()
    (dump / "manifest.json").write_text(
        json.dumps({"sha256": digest}), encoding="utf-8"
    )
    return inventory.Target(
        "ENGINE",
        binary,
        tmp_path / "ours.exe",
        None,
        dump,
        tmp_path / "ourdump",
        ref_set="patch2019",
    )


def test_load_rejects_a_stale_patch_dump(monkeypatch, tmp_path):
    target = _load_target(tmp_path, "deadbeef")
    monkeypatch.setattr(
        witness.inventory, "resolve_target", lambda *args, **kwargs: target
    )
    monkeypatch.setattr(
        witness.inventory,
        "load_ref_image",
        lambda t: pytest.fail("a stale patch dump must not be read"),
    )
    with pytest.raises(SetupError):
        witness.Witness.load("ENGINE")


def test_load_indexes_the_patch_and_validates_its_sha(monkeypatch, tmp_path):
    import hashlib

    patch_body = _mov_abs(0x10003000)
    binary = tmp_path / "ENGINE.exe"
    binary.write_bytes(b"patch binary")
    digest = hashlib.sha256(b"patch binary").hexdigest()
    target = _load_target(tmp_path, digest)
    (target.ref_dump / "procedures.json").write_text(
        json.dumps([{"addr": "0x10001000", "size": len(patch_body)}]),
        encoding="utf-8",
    )
    image = _image(patch_body)
    monkeypatch.setattr(
        witness.inventory, "resolve_target", lambda *args, **kwargs: target
    )
    monkeypatch.setattr(witness.inventory, "load_ref_image", lambda t: image)

    w = witness.Witness.load("ENGINE")

    assert w.module == "ENGINE"
    assert w.patch_sha256 == digest
    assert w.indexed == 1
    assert w.skipped == 0
    assert _ask(w, _mov_abs(0x40004000), 1) is not None
