from dumpkit.coverage import (
    body_intervals,
    classify_gaps,
    coverage_document,
    executable_ranges,
    find_gaps,
)
from dumpkit.raw import RawFunction


def test_find_gaps_returns_uncovered_range():
    assert find_gaps([(0x1000, 0x1200)], [(0x1000, 0x1100)]) == [(0x1100, 0x1200)]


def test_find_gaps_merges_overlapping_bodies():
    assert find_gaps([(0x1000, 0x1200)], [(0x1000, 0x1050), (0x1040, 0x1200)]) == []


def test_classify_gaps_ignores_cc_and_zero_padding():
    data = bytes([0xCC] * 0x40 + [0x00] * 0x20)
    result = classify_gaps(data, 0x1000, [(0x1000, 0x1060)])
    assert result == [{"start": "0x1000", "end": "0x1060", "status": "padding"}]


def test_classify_gaps_flags_unknown_code():
    data = bytes([0x55, 0x8B, 0xEC] + [0xCC] * 0x10)
    result = classify_gaps(data, 0x1000, [(0x1000, 0x1013)])
    assert result[0]["status"] == "unexplained"


def test_classify_gaps_accepts_data_ranges():
    data = bytes([0x56, 0x43, 0x32, 0x30] + [0xCC] * 4)
    result = classify_gaps(data, 0x1000, [(0x1000, 0x1004)], [(0x1000, 0x1004)])
    assert result[0]["status"] == "data"


def test_classify_gaps_allows_one_leading_code_byte_before_data():
    data = bytes([0x56] + [0x43, 0x32, 0x30] + [0xCC] * 4)
    result = classify_gaps(data, 0x1000, [(0x1000, 0x1005)], [(0x1001, 0x1005)])
    assert result[0]["status"] == "data"


def test_classify_gaps_still_flags_partial_data():
    data = bytes([0x55, 0x8B, 0xEC] + [0x43, 0x32, 0x30] + [0xCC] * 4)
    result = classify_gaps(data, 0x1000, [(0x1000, 0x1007)], [(0x1003, 0x1007)])
    assert result[0]["status"] == "unexplained"


def test_executable_ranges_selects_exec_sections():
    meta = {
        "sections": [
            {"name": ".text", "start": 0x1000, "end": 0x1200, "exec": True},
            {"name": ".rdata", "start": 0x2000, "end": 0x2100, "exec": False},
        ]
    }
    assert executable_ranges(meta) == [(0x1000, 0x1200)]


def test_body_intervals_uses_addr_plus_size():
    fns = [
        RawFunction(0x1100, 0x20, "sub_1100", []),
        RawFunction(0x1000, 0x10, "sub_1000", []),
    ]
    assert body_intervals(fns) == [(0x1000, 0x1010), (0x1100, 0x1120)]


def test_coverage_document_shape():
    meta = {
        "provider": "ida",
        "binary": "SCRIPT_LIBRIARY.dll",
        "sha256": "a" * 64,
        "sections": [
            {"name": ".text", "start": 0x1000, "end": 0x1200, "exec": True}
        ],
    }
    data = bytes([0xCC] * 0x100 + [0x55, 0x8B, 0xEC] + [0xCC] * 0x10)
    before = classify_gaps(data, 0x1000, [(0x1000, 0x1010)])
    after = classify_gaps(data, 0x1000, [(0x1100, 0x1103)])
    recognized = [{"address": "0x1000", "source": "vtable"}]

    document = coverage_document(meta, before, after, recognized)

    assert document["version"] == 1
    assert document["provider"] == "ida"
    assert document["binary"] == "SCRIPT_LIBRIARY.dll"
    assert document["sha256"] == "a" * 64
    assert document["text_ranges"] == [["0x1000", "0x1200"]]
    assert document["before"] == {
        "gaps": before,
        "gap_count": 1,
        "unexplained": [],
    }
    assert document["after"] == {
        "gaps": after,
        "gap_count": 1,
        "unexplained": ["0x1100"],
    }
    assert document["vtable_targets"] == []
    assert document["recognized"] == recognized
    assert document["recovered"] == []


def test_gap_enrichment_adds_bytes_and_neighbours():
    from dumpkit.assemble import enrich_gaps

    gaps = [{"start": "0x10001010", "end": "0x10001014",
             "status": "unexplained"}]
    enriched = enrich_gaps(
        gaps,
        b"\x00" * 0x1010 + b"\xde\xad\xbe\xef",
        image_base=0x10000000,
        intervals=[(0x10001000, 0x10001010), (0x10001014, 0x10001020)],
    )
    assert enriched[0]["bytes"] == "deadbeef"
    assert enriched[0]["nearest_before"] == "0x10001000"
    assert enriched[0]["nearest_after"] == "0x10001014"


def test_classify_gaps_uses_the_pe_offset_mapping():
    from dumpkit.coverage import classify_gaps

    # VA 0x10001000 maps to file offset 0x200, not 0x1000.
    data = b"\x90" * 0x200 + b"\xde\xad\xbe\xef" + b"\x00" * 0x20
    gaps = [(0x10001000, 0x10001004)]
    result = classify_gaps(
        data, 0x10000000, gaps, offset_of=lambda va: 0x200
    )
    assert result[0]["status"] == "unexplained"


def test_enrich_gaps_uses_the_pe_offset_mapping():
    from dumpkit.assemble import enrich_gaps

    data = b"\x90" * 0x200 + b"\xde\xad\xbe\xef"
    gaps = [{"start": "0x10001000", "end": "0x10001004",
             "status": "unexplained"}]
    result = enrich_gaps(
        gaps, data, 0x10000000, [(0x10001004, 0x10001010)],
        offset_of=lambda va: 0x200,
    )
    assert result[0]["bytes"] == "deadbeef"


def test_classify_gaps_treats_lea_nop_as_padding():
    from dumpkit.coverage import classify_gaps

    data = b"\x8d\x49\x00"
    result = classify_gaps(data, 0, [(0, 3)])
    assert result[0]["status"] == "padding"


def test_classify_gaps_treats_long_lea_nop_as_padding():
    from dumpkit.coverage import classify_gaps

    data = b"\x8d\xa4\x24\x00\x00\x00\x00"
    result = classify_gaps(data, 0, [(0, 7)])
    assert result[0]["status"] == "padding"


def test_classify_gaps_treats_four_byte_lea_nop_as_padding():
    from dumpkit.coverage import classify_gaps

    data = b"\x8d\x64\x24\x00"
    result = classify_gaps(data, 0, [(0, 4)])
    assert result[0]["status"] == "padding"


def test_classify_gaps_treats_mov_edi_edi_nop_as_padding():
    from dumpkit.coverage import classify_gaps

    data = b"\x8b\xff"
    result = classify_gaps(data, 0, [(0, 2)])
    assert result[0]["status"] == "padding"


def test_classify_gaps_accepts_mixed_msvc_alignment_nops():
    from dumpkit.coverage import classify_gaps

    # 7-byte ``lea esp,[esp+0]`` followed by 4-byte ``lea esp,[esp]``.
    data = b"\x8d\xa4\x24\x00\x00\x00\x00\x8d\x64\x24\x00"
    result = classify_gaps(data, 0, [(0, 11)])
    assert result[0]["status"] == "padding"
