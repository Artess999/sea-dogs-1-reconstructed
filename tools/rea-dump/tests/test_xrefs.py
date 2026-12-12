from dumpkit.contract import xrefs_document
from dumpkit.raw import Insn, RawFunction


def test_xrefs_document_lists_callers_callees_and_strings():
    fn = RawFunction(
        0x10001000,
        16,
        "sub_10001000",
        [Insn(0x10001000, "ret")],
        callers=[0x10002000],
        callees=[0x10003000],
        strings=[{"address": 0x10030000, "value": "Assert failed"}],
        data_refs=[0x10030010],
    )
    doc = xrefs_document(
        [fn], binary="m.dll", sha256="a" * 64, provider="ida"
    )
    entry = doc["functions"][0]
    assert entry["callers"] == ["0x10002000"]
    assert entry["strings"][0]["value"] == "Assert failed"
    assert entry["data"] == ["0x10030010"]


def test_xrefs_document_keeps_functions_without_refs():
    fn = RawFunction(0x10001000, 1, "sub_10001000", [Insn(0x10001000, "ret")])
    doc = xrefs_document(
        [fn], binary="m.dll", sha256="a" * 64, provider="ida"
    )
    assert doc["functions"][0]["callers"] == []
