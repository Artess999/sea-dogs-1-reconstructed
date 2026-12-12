"""Tests for the recovered-original vs 2019-patch diagnostic comparison.

Every test builds real PE32 images in ``tmp_path`` and lets the comparison run
capstone over their code bytes; nothing is mocked except the module list that
``main`` iterates over.
"""

import struct
import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import dmc_patch_diff  # noqa: E402
from funcmatch import disasm  # noqa: E402

CODE_RVA = 0x1000
HEADER_SIZE = 0x400
IMAGE_BASE = 0x00400000
PATCH_BASE = 0x10000000


def _align(value: int, alignment: int) -> int:
    return (value + alignment - 1) // alignment * alignment


def _make_pe(path: Path, base: int, code: bytes) -> None:
    """Write a minimal PE32 image with one executable ``.text`` section."""
    size = len(code)
    data = bytearray(CODE_RVA + size)
    data[0:2] = b"MZ"
    struct.pack_into("<I", data, 0x3C, 0x40)
    data[0x40:0x44] = b"PE\0\0"
    coff = 0x44
    struct.pack_into("<HHIIIHH", data, coff, 0x14C, 1, 0, 0, 0, 224, 0x0102)
    optional = coff + 20
    struct.pack_into("<H", data, optional, 0x10B)
    struct.pack_into("<I", data, optional + 28, base)
    struct.pack_into("<I", data, optional + 32, 0x1000)  # SectionAlignment
    struct.pack_into("<I", data, optional + 36, 0x200)  # FileAlignment
    struct.pack_into("<I", data, optional + 56, _align(CODE_RVA + size, 0x1000))
    struct.pack_into("<I", data, optional + 60, HEADER_SIZE)
    struct.pack_into("<H", data, optional + 68, 3)  # IMAGE_SUBSYSTEM_WINDOWS_CUI
    struct.pack_into("<I", data, optional + 92, 16)  # NumberOfRvaAndSizes
    section = optional + 224
    data[section:section + 5] = b".text"
    struct.pack_into(
        "<IIII", data, section + 8, size, CODE_RVA, size, CODE_RVA
    )
    struct.pack_into("<I", data, section + 36, 0x60000020)  # code|execute|read
    data[CODE_RVA:CODE_RVA + size] = code
    path.write_bytes(bytes(data))


def _pair(tmp_path: Path, recovered: bytes, patch: bytes):
    recovered_path = tmp_path / "recovered.exe"
    patch_path = tmp_path / "patch.exe"
    _make_pe(recovered_path, IMAGE_BASE, recovered)
    _make_pe(patch_path, PATCH_BASE, patch)
    return recovered_path, patch_path


def _compare(tmp_path: Path, recovered: bytes, patch: bytes) -> dict:
    recovered_path, patch_path = _pair(tmp_path, recovered, patch)
    return dmc_patch_diff.compare_modules(
        recovered_path,
        patch_path,
        recovered_base=IMAGE_BASE,
        patch_base=PATCH_BASE,
    )


def test_absolute_address_operands_are_masked(tmp_path) -> None:
    # mov eax, 0x401000  vs  mov eax, 0x10001000
    recovered = bytes.fromhex("b8 00 10 40 00")
    patch = bytes.fromhex("b8 00 10 00 10")
    result = _compare(tmp_path, recovered, patch)

    assert result["matched"] == 0
    assert result["masked"] == 1
    assert result["differing"] == 0
    assert result["missing"] == 0
    assert result["total"] == 1
    assert result["first_differences"] == []
    assert result["relocation_entries"] == {"recovered": 0, "patch": 0}
    assert result["relocation_warnings"] == []


def test_absolute_memory_operand_is_masked(tmp_path) -> None:
    # mov eax, dword ptr [0x401000]  vs  ... [0x10001000]
    recovered = bytes.fromhex("a1 00 10 40 00")
    patch = bytes.fromhex("a1 00 10 00 10")
    result = _compare(tmp_path, recovered, patch)

    assert result["masked"] == 1
    assert result["differing"] == 0
    assert result["total"] == 1


def test_real_opcode_difference_is_reported(tmp_path) -> None:
    # mov eax, 0x10  vs  add eax, 0x10: same length, different opcode.
    recovered = bytes.fromhex("b8 10 00 00 00")
    patch = bytes.fromhex("05 10 00 00 00")
    result = _compare(tmp_path, recovered, patch)

    assert result["differing"] == 1
    assert result["masked"] == 0
    entry = result["first_differences"][0]
    assert entry["rva"] == CODE_RVA
    assert entry["recovered_bytes"] == "b8 10 00 00 00"
    assert entry["patch_bytes"] == "05 10 00 00 00"
    assert "mov" in entry["recovered_text"]
    assert "add" in entry["patch_text"]
    assert entry["interpretation"] == "isolated"
    assert result["address_onesided_count"] == 0
    assert len(result["candidate_differences"]) == 1


def test_different_relative_call_target_is_a_real_difference(tmp_path) -> None:
    # Both calls target an RVA inside the image, but different ones:
    # 0x1010 vs 0x1020.  The encoded rel32 is not an absolute address.
    recovered = bytes.fromhex("e8 0b 00 00 00")
    patch = bytes.fromhex("e8 1b 00 00 00")
    result = _compare(tmp_path, recovered, patch)

    assert result["differing"] == 1
    assert result["masked"] == 0


def test_same_relative_call_target_is_matched(tmp_path) -> None:
    recovered = bytes.fromhex("e8 0b 00 00 00")
    patch = bytes.fromhex("e8 0b 00 00 00")
    result = _compare(tmp_path, recovered, patch)

    assert result["matched"] == 1
    assert result["masked"] == 0
    assert result["differing"] == 0


def test_identity_arithmetic(tmp_path) -> None:
    recovered = bytes.fromhex(
        "b8 00 10 40 00"  # mov eax, 0x401000      -> masked
        "6a 01"  # push 1                         -> matched
        "31 c0"  # xor eax, eax                   -> differing
        "c3"  # ret                               -> matched
    )
    patch = bytes.fromhex(
        "b8 00 10 00 10"  # mov eax, 0x10001000
        "6a 01"
        "31 c9"  # xor ecx, ecx
        "c3"
    )
    result = _compare(tmp_path, recovered, patch)

    assert result["masked"] == 1
    assert result["matched"] == 2
    assert result["differing"] == 1
    assert result["missing"] == 0
    assert result["total"] == 4
    assert result["matched"] + result["masked"] + result["differing"] == result["total"]
    assert result["identity"] == pytest.approx(0.5)


def test_stream_desync_is_counted_and_resynchronized(tmp_path) -> None:
    # Different first-instruction sizes; the streams realign at the ret.
    recovered = bytes.fromhex("b8 00 10 40 00") + b"\x90" * 11 + b"\xc3"
    patch = bytes.fromhex("6a 01") + b"\x90" * 14 + b"\xc3"
    result = _compare(tmp_path, recovered, patch)

    assert result["differing"] == 1
    assert result["missing"] >= 1
    # The ret at 0x1010 is still compared: the comparison did not truncate.
    assert result["matched"] >= 2
    assert result["first_differences"][0]["interpretation"] == "stream-desync"


def test_undecodable_bytes_are_reported_as_gaps(tmp_path) -> None:
    # 62 c0 is BOUND with a register operand: capstone rejects it.
    recovered = bytes.fromhex("90 62 c0 c3")
    patch = bytes.fromhex("90 90 90 c3")
    result = _compare(tmp_path, recovered, patch)

    assert result["gaps"]["recovered"] == [[0x1001, 0x1003]]
    assert result["skipped_bytes"]["recovered"] == 2
    assert result["gaps"]["patch"] == []
    assert result["missing"] == 2
    assert result["matched"] == 2


def test_equivalent_sub_add_encoding_is_not_a_candidate(tmp_path) -> None:
    # sub esp, 0x10  vs  add esp, -0x10: same stack adjustment.
    recovered = bytes.fromhex("81 ec 10 00 00 00")
    patch = bytes.fromhex("81 c4 f0 ff ff ff")
    result = _compare(tmp_path, recovered, patch)

    assert result["differing"] == 1
    assert result["first_differences"] == []
    assert result["candidate_differences"] == []
    assert result["equivalent_encoding_count"] == 1


def test_one_sided_span_evidence_is_not_a_mask(tmp_path) -> None:
    # The recovered value is in the recovered span, but the patch value is not
    # in the patch span.  Evidence is per side, so this is a real difference.
    recovered = bytes.fromhex("b8 00 10 40 00")  # mov eax, 0x401000
    patch = bytes.fromhex("b8 00 00 00 30")  # mov eax, 0x30000000
    result = _compare(tmp_path, recovered, patch)

    assert result["differing"] == 1
    assert result["masked"] == 0


def test_one_sided_payload_is_labelled_and_excluded(tmp_path) -> None:
    # Only the recovered side proves an address (its value is inside the
    # recovered span); the patch value is outside the patch span.  The pair is
    # still `differing`, but it is an address-data-onesided artifact: excluded
    # from both the first-difference and the candidate tables.
    recovered = bytes.fromhex("b8 00 10 40 00")  # mov eax, 0x401000
    patch = bytes.fromhex("b8 00 00 00 30")  # mov eax, 0x30000000
    result = _compare(tmp_path, recovered, patch)

    assert result["differing"] == 1
    assert result["masked"] == 0
    assert result["address_onesided_count"] == 1
    assert result["address_artifact_count"] == 0
    assert result["first_differences"] == []
    assert result["candidate_differences"] == []


def test_one_sided_relocation_is_not_a_mask() -> None:
    # mov dword ptr [0x20000000], eax  vs  ... [0x30000000].
    # Neither value is in its image span.  A relocation at the left field only
    # is left-side evidence and must not mask the pair.
    left = disasm.decode_body(
        bytes.fromhex("a3 00 00 00 20"), IMAGE_BASE + CODE_RVA
    )[0]
    right = disasm.decode_body(
        bytes.fromhex("a3 00 00 00 30"), IMAGE_BASE + CODE_RVA
    )[0]
    spans = {
        "recovered_span": (IMAGE_BASE, IMAGE_BASE + 0x2000),
        "patch_span": (PATCH_BASE, PATCH_BASE + 0x2000),
    }
    one_sided = dmc_patch_diff._classify(
        left,
        right,
        CODE_RVA,
        recovered_relocs={CODE_RVA + 1},
        patch_relocs=set(),
        **spans,
    )
    assert one_sided == ("differing", "address-data-onesided")

    both_sides = dmc_patch_diff._classify(
        left,
        right,
        CODE_RVA,
        recovered_relocs={CODE_RVA + 1},
        patch_relocs={CODE_RVA + 1},
        **spans,
    )
    assert both_sides[0] == "masked"


def test_tail_missing_counts_remaining_slots(tmp_path) -> None:
    # The recovered stream ends after two NOPs because the last two bytes are
    # undecodable; the patch still has two NOP slots inside the overlap.
    recovered = bytes.fromhex("90 90 62 c0")
    patch = bytes.fromhex("90 90 90 90")
    result = _compare(tmp_path, recovered, patch)

    assert result["matched"] == 2
    assert result["missing"] == 2
    assert result["gaps"]["recovered"] == [[0x1002, 0x1004]]


def test_first_differences_are_bounded(tmp_path) -> None:
    recovered = b"".join(
        b"\xb8" + struct.pack("<I", 0x10 + index) for index in range(30)
    )
    patch = b"".join(
        b"\x05" + struct.pack("<I", 0x10 + index) for index in range(30)
    )
    result = _compare(tmp_path, recovered, patch)

    assert result["differing"] == 30
    assert len(result["first_differences"]) == 20


def test_main_writes_report(tmp_path, monkeypatch) -> None:
    recovered_path, patch_path = _pair(
        tmp_path,
        bytes.fromhex("b8 00 10 40 00 6a 01 31 c0 c3"),
        bytes.fromhex("b8 00 10 00 10 6a 01 31 c9 c3"),
    )
    out = tmp_path / "report.md"
    monkeypatch.setattr(
        dmc_patch_diff,
        "MODULES",
        [
            {
                "module": "TESTMOD",
                "recovered": recovered_path,
                "patch": patch_path,
            }
        ],
    )

    assert dmc_patch_diff.main(["--out", str(out)]) == 0

    text = out.read_text(encoding="utf-8")
    assert "diagnostic witness" in text.lower()
    assert "not acceptance" in text.lower()
    assert "TESTMOD" in text
    assert "| Module |" in text
    assert "Matched" in text
    assert "0x401000" in text or "401000" in text or "31 c0" in text
    assert "50.00%" in text


def test_interpretation_table_has_no_unreachable_one_sided_entry() -> None:
    # One-sided-address artifacts are counted and listed by RVA only; they are
    # never rendered through _difference_table, so an interpretation entry for
    # them would be dead.
    assert "address-data-onesided" not in dmc_patch_diff._INTERPRETATION
    assert "stream-desync" in dmc_patch_diff._INTERPRETATION
    assert "isolated" in dmc_patch_diff._INTERPRETATION


def test_first_difference_heading_names_the_mixed_row_kinds(tmp_path) -> None:
    result = _compare(
        tmp_path,
        bytes.fromhex("b8 10 00 00 00"),
        bytes.fromhex("05 10 00 00 00"),
    )
    result["module"] = "TESTMOD"
    text = dmc_patch_diff.render_report([result])
    heading = next(
        line for line in text.splitlines() if line.startswith("### First ")
    )
    assert "isolated" in heading
    assert "stream-desync" in heading
    assert "mix" in heading


def test_single_one_sided_artifact_uses_singular_wording(tmp_path) -> None:
    result = _compare(
        tmp_path,
        bytes.fromhex("b8 00 10 40 00"),  # mov eax, 0x401000 (in span)
        bytes.fromhex("b8 00 00 00 30"),  # mov eax, 0x30000000 (outside)
    )
    result["module"] = "TESTMOD"
    assert result["address_onesided_count"] == 1
    text = dmc_patch_diff.render_report([result])
    assert "Another differing pair is a one-sided-address artifact" in text
    assert "Another 1 differing pairs" not in text


def test_main_reads_bases_from_pe_headers(tmp_path, monkeypatch) -> None:
    recovered_path = tmp_path / "recovered.exe"
    patch_path = tmp_path / "patch.exe"
    _make_pe(
        recovered_path, 0x20000000, bytes.fromhex("b8 00 10 00 20")
    )
    _make_pe(patch_path, 0x30000000, bytes.fromhex("b8 00 10 00 30"))
    out = tmp_path / "report.md"
    monkeypatch.setattr(
        dmc_patch_diff,
        "MODULES",
        [
            {
                "module": "HEADERTEST",
                "recovered": recovered_path,
                "patch": patch_path,
            }
        ],
    )

    assert dmc_patch_diff.main(["--out", str(out)]) == 0

    text = out.read_text(encoding="utf-8")
    assert "HEADERTEST" in text
    assert "`0x20000000`" in text
    assert "`0x30000000`" in text
