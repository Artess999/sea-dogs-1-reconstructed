import json
import os
import subprocess
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[3]
BIN = ROOT / "ref" / "Modules" / "SCRIPT_LIBRIARY.dll"
SCRIPT = Path(__file__).resolve().parents[1] / "analysers" / "ida_dump.py"

pytestmark = pytest.mark.skipif(
    os.environ.get("REA_DUMP_INTEGRATION") != "1" or not BIN.exists(),
    reason="set REA_DUMP_INTEGRATION=1 with ref/ present",
)


def test_ida_dump_script_libriary(tmp_path):
    raw = tmp_path / "raw"
    before = {p.name for p in BIN.parent.iterdir()}
    subprocess.run([sys.executable, str(SCRIPT), str(BIN), str(raw)], check=True)
    # The analyser must analyse a private temp copy: idalib never writes or
    # deletes next to the original (ref/ is a read-only cache).
    assert {p.name for p in BIN.parent.iterdir()} == before
    meta = json.loads((raw / "meta.json").read_text(encoding="utf-8"))
    fns = [json.loads(line) for line in
           (raw / "functions.jsonl").read_text(encoding="utf-8").splitlines()]
    assert meta["provider"] == "ida"
    assert meta["image_base"] == 0x10000000
    assert len(fns) >= 184
    assert any(f["addr"] == 0x100012B0 for f in fns)
    assert all(f["pseudocode"] for f in fns)
    text = "\n".join(i["comment"] or "" for f in fns for i in f["insns"])
    # The brief's sentinel "vano_files.cpp" is not present in this reference
    # set.  The real source-file string in SCRIPT_LIBRIARY.dll is
    # ".\script_libriary_test.cpp"; assert its filename so IDA's backslash
    # rendering is tolerated.
    assert "script_libriary_test.cpp" in text
    # Task 10: IDA decoded these four bodies but never recorded them as
    # functions; they must now be recognised via xref / short-code.
    addrs = {f["addr"] for f in fns}
    assert {0x100011E0, 0x100020F9, 0x10002144, 0x100053A7} <= addrs
    sources = {entry["source"] for entry in meta["recognized"]}
    assert {"xref", "short-code"} <= sources
    # data_ranges must describe the post-recognition database: no recognised
    # function start may fall inside a data range, else a candidate that was
    # data and add_func failed would still be listed as data, hiding a real
    # function as an explained ("data") gap.
    ranges = [tuple(r) for r in meta["data_ranges"]]
    for f in fns:
        assert not any(lo <= f["addr"] < hi for lo, hi in ranges)

    # The inline "VC20XC00" string and an alignment blob must stay data, never
    # become gap-island functions.
    assert 0x10001FB4 not in addrs
    assert 0x10005067 not in addrs
    assert any(lo <= 0x10001FB4 < hi for lo, hi in ranges)
    assert any(lo <= 0x10005067 < hi for lo, hi in ranges)

    assert any(f.get("callees") for f in fns)
    assert any(f.get("callers") for f in fns)
    assert any(
        "script_libriary_test.cpp" in item["value"]
        for f in fns for item in f.get("strings", [])
    )
    assert isinstance(meta.get("vtables"), list)
    assert all(len(run["entries"]) >= 2 for run in meta["vtables"])
    assert meta.get("globals")


def test_ida_dump_sea_operator_spans(tmp_path):
    # SEA_OPERATOR (Debug) is the module that exposed the 59,581-byte
    # ``sub_10005DF0`` span when IDA's tail chunks were not split.  Assert the
    # inventory has no absurd span and no overlapping function intervals.
    sea = ROOT / "ref" / "Modules" / "SEA_OPERATOR.dll"
    raw = tmp_path / "raw"
    subprocess.run([sys.executable, str(SCRIPT), str(sea), str(raw)], check=True)
    meta = json.loads((raw / "meta.json").read_text(encoding="utf-8"))
    fns = [json.loads(line) for line in
           (raw / "functions.jsonl").read_text(encoding="utf-8").splitlines()]

    assert len(fns) >= 847
    assert all(f["size"] <= 20000 for f in fns)

    spans = sorted((f["addr"], f["addr"] + f["size"]) for f in fns)
    for (_, prev_end), (addr, _) in zip(spans, spans[1:]):
        assert addr >= prev_end

    # Only the known x87 CRT helpers fail to decompile (informational).
    failed = sum(1 for f in fns if not f["pseudocode"])
    assert failed <= 10

    # Task 11: the three switch jump tables whose trailing case-index table
    # IDA left undecorated must be covered by data_ranges (entry array + index
    # table as one gap), and no recognised function start may sit inside a
    # data range.
    ranges = [tuple(r) for r in meta["data_ranges"]]
    for switch in (0x100145ED, 0x1001E08F, 0x10022148):
        assert any(lo <= switch < hi for lo, hi in ranges)
    for f in fns:
        assert not any(lo <= f["addr"] < hi for lo, hi in ranges)


def test_ida_dump_ballsplash_gap_islands(tmp_path):
    # BallSplash exposed code islands IDA decoded but left as gaps.  The four
    # boundary starts must be recognised as "gap-island" functions with their
    # exact body sizes, and the non-boundary fragments IDA used to promote
    # (inside a previous epilogue / mid-instruction) must be gone.
    bs = ROOT / "ref" / "Modules" / "BallSplash.dll"
    raw = tmp_path / "raw"
    subprocess.run([sys.executable, str(SCRIPT), str(bs), str(raw)], check=True)
    meta = json.loads((raw / "meta.json").read_text(encoding="utf-8"))
    fns = [json.loads(line) for line in
           (raw / "functions.jsonl").read_text(encoding="utf-8").splitlines()]

    addrs = {f["addr"] for f in fns}
    sizes = {f["addr"]: f["size"] for f in fns}
    assert {0x10001F40, 0x10001F63, 0x10002340, 0x100025F0} <= addrs
    # 0x10001F59 and 0x1000216C are not instruction-boundary starts (inside the
    # previous function's epilogue, and mid-instruction respectively).
    assert 0x10001F59 not in addrs
    assert 0x1000216C not in addrs
    # The real bodies end at their ret: 0x10001F40 -> ret 4 at 0x10001F60,
    # 0x10001F63 -> ret 4 at 0x1000218E.
    assert sizes[0x10001F40] == 0x23
    assert sizes[0x10001F63] == 0x22E
    # 0x10002340 and 0x100025F0 are the two misclassified-code islands; their
    # `add_func` bodies merge the conditional tail-call target (0x1000237C is
    # inside 0x10002340), so pin the merged sizes rather than the split bodies.
    assert sizes[0x10002340] == 0x25C
    assert sizes[0x100025F0] == 0xDE
    assert 0x1000237C not in addrs
    assert all(f["size"] <= 20000 for f in fns)

    ranges = [tuple(r) for r in meta["data_ranges"]]
    for f in fns:
        assert not any(lo <= f["addr"] < hi for lo, hi in ranges)

    sources = {entry["source"] for entry in meta["recognized"]}
    assert "gap-island" in sources


    starts = {f["addr"] for f in fns}
    for entry in meta["recognized"]:
        assert int(entry["address"], 16) in starts


def test_ida_recognises_a_cross_provider_data_island(tmp_path):
    sound = ROOT / "ref" / "Modules" / "SOUNDSERVICE.DLL"
    raw = tmp_path / "raw"
    hints = tmp_path / "hints.txt"
    hints.write_text("0x10002250 24\n", encoding="utf-8")
    subprocess.run(
        [sys.executable, str(SCRIPT), str(sound), str(raw), "--also", str(hints)],
        check=True,
    )
    fns = [
        json.loads(line)
        for line in (raw / "functions.jsonl").read_text(encoding="utf-8").splitlines()
    ]
    assert 0x10002250 in {f["addr"] for f in fns}
