from dumpkit.vtables import globals_document, group_vtable_runs


def test_group_requires_two_consecutive_code_slots():
    code = {0x10001000, 0x10001010, 0x10001020}
    slots = [
        (0x10030000, 0x10001000),
        (0x10030004, 0x10001010),
        (0x10030008, 0x10001020),
        (0x1003000C, 0x10030000),
    ]
    runs = group_vtable_runs(slots, code)
    assert len(runs) == 1
    assert [e["address"] for e in runs[0]["entries"]] == [
        "0x10001000",
        "0x10001010",
        "0x10001020",
    ]


def test_group_rejects_a_single_slot():
    assert group_vtable_runs(
        [(0x10030000, 0x10001000)], {0x10001000}
    ) == []


def test_group_does_not_merge_across_a_gap():
    code = {0x10001000, 0x10001010}
    slots = [
        (0x10030000, 0x10001000),
        (0x10030008, 0x10001010),
    ]
    assert group_vtable_runs(slots, code) == []


def test_globals_document_keeps_provider_metadata():
    meta = {
        "binary": "m.dll",
        "sha256": "a" * 64,
        "provider": "ida",
        "globals": [
            {"address": "0x10030000", "size": 4, "name": "g_x", "kind": "data"}
        ],
    }
    document = globals_document(meta)
    assert document["provider"] == "ida"
    assert document["globals"][0]["name"] == "g_x"


def test_vtable_name_replaces_ida_auto_names():
    from dumpkit.vtables import vtable_name

    assert vtable_name("off_1000B170", 0x1000B170) == (
        "vtbl_1000B170", "")
    assert vtable_name("dword_1000B170", 0x1000B170) == (
        "vtbl_1000B170", "")
    assert vtable_name("", 0x1000B170) == ("vtbl_1000B170", "")


def test_vtable_name_extracts_rtti_class():
    from dumpkit.vtables import vtable_name

    name, klass = vtable_name("??_7WdmShip@@6B@", 0x1000B170)
    assert name == "??_7WdmShip@@6B@"
    assert klass == "WdmShip"
    assert vtable_name("MyTable", 0x1000B170) == ("MyTable", "")


def test_pointer_section_scope():
    from dumpkit.sections import is_pointer_section

    assert is_pointer_section(".rdata")
    assert is_pointer_section(".data")
    assert is_pointer_section(".data1")
    assert not is_pointer_section(".rsrc")
    assert not is_pointer_section(".reloc")
    assert not is_pointer_section(".idata")
