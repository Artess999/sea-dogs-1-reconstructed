from dumpkit.contract import (
    asm_filename, asm_text, assert_line_hints, hex_addr, lines_document,
    procedures_document, pseudo_filename, pseudo_text, source_stems, write_json,
)
from dumpkit.raw import Insn, RawFunction, read_raw, write_raw


def fn(addr=0x100012B0, name=None):
    return RawFunction(
        addr=addr, size=99, name=name or f"sub_{addr:X}",
        insns=[
            Insn(addr, "push ebp"),
            Insn(addr + 1, "mov eax, offset aVanoFilesCpp", '"vano_files.cpp"'),
            Insn(addr + 5, "mov byte ptr [eax], 'Я'", '"Ваня"'),
        ],
        pseudocode="int sub_100012B0() { return 1; }",
    )


def test_filenames_are_uppercase_hex():
    assert hex_addr(0x100012B0) == "0x100012b0"
    assert asm_filename(0x100012B0) == "100012B0.asm"
    assert pseudo_filename(0x100012B0) == "100012B0.c"


def test_asm_text_lines_and_comments():
    text = asm_text(fn(), provider="ida", analyser="IDA 9.3 (idalib)")
    assert text.startswith("// provider: IDA 9.3 (idalib)\n")
    assert "0x100012b0: push ebp\n" in text
    assert '0x100012b1: mov eax, offset aVanoFilesCpp ; "vano_files.cpp"' in text
    assert "\n\n0x100012b0: push ebp" in text


def test_asm_text_keeps_non_ascii_string_comment():
    text = asm_text(fn(), provider="ida", analyser="IDA 9.3 (idalib)")
    assert '; "Ваня"' in text


def test_pseudo_header_and_body():
    text = pseudo_text(fn(name="CalcBattleExp"), provider="ida",
                       analyser="IDA 9.3 (idalib)")
    assert text.startswith("// rea-dump ida\n")
    assert "// name: CalcBattleExp\n" in text
    assert "// address: 0x100012B0\n" in text
    assert "// pseudocode: provider-specific; not original source\n" in text
    assert "int sub_100012B0() { return 1; }" in text


def test_procedures_are_sorted_and_sized():
    docs = procedures_document([fn(0x10002000), fn(0x10001000)])
    assert [d["addr"] for d in docs] == ["0x10001000", "0x10002000"]
    assert docs[0] == {
        "addr": "0x10001000",
        "size": 99,
        "name": "sub_10001000",
        "files": ["vano_files"],
    }


def test_procedures_document_derives_source_stems():
    function = RawFunction(
        0x10001000, 8, "sub_10001000",
        [
            Insn(0x10001000, "push offset aTouchCpp", '".\\\\touch.cpp"'),
            Insn(0x10001005, "ret"),
        ],
    )
    assert source_stems(function) == ["touch"]
    doc = procedures_document([function])
    assert doc[0]["files"] == ["touch"]
    assert "files" not in procedures_document([
        RawFunction(0x10001000, 1, "sub_10001000", [Insn(0x10001000, "ret")])
    ])[0]


def test_assert_line_hint_push_form():
    function = RawFunction(
        0x10001620, 8, "sub_10001620",
        [
            Insn(0x10001646, "push offset aTouchCpp", '".\\\\touch.cpp"'),
            Insn(0x1000164b, "push 7Eh"),
        ],
    )
    assert assert_line_hints(function) == [
        {
            "file": '".\\\\touch.cpp"',
            "line": 126,
            "address": "0x1000164b",
        }
    ]


def test_assert_line_hint_mov_form():
    function = RawFunction(
        0x10003350, 8, "sub_10003350",
        [
            Insn(
                0x10003388,
                "mov [esp+0BCh+var_60], offset aTouchCpp",
                '".\\\\touch.cpp"',
            ),
            Insn(0x10003390, "mov [esp+0BCh+var_60], 0ADh"),
        ],
    )
    assert assert_line_hints(function)[0]["line"] == 173


def test_assert_line_hint_ignores_unrelated_immediate():
    function = RawFunction(
        0x10001000, 4, "sub_10001000",
        [
            Insn(0x10001000, "mov eax, 1"),
            Insn(0x10001002, "ret"),
        ],
    )
    assert assert_line_hints(function) == []


def test_lines_document_collects_hints():
    function = RawFunction(
        0x10001620, 8, "sub_10001620",
        [
            Insn(0x10001646, "push offset aTouchCpp", '".\\\\touch.cpp"'),
            Insn(0x1000164b, "push 7Eh"),
        ],
    )
    document = lines_document(
        [function], binary="m.dll", sha256="a" * 64, provider="ida"
    )
    assert document["hints"][0]["line"] == 126
    assert document["hints"][0]["address"] == "0x1000164b"


def test_write_json_is_utf8_without_escapes(tmp_path):
    path = tmp_path / "x.json"
    write_json(path, {"name": "Ваня"})
    raw = path.read_bytes()
    assert "Ваня".encode("utf-8") in raw
    assert b"\\u" not in raw


def test_raw_round_trip(tmp_path):
    original = RawFunction(
        addr=0x100012B0, size=6, name="sub_100012B0",
        insns=[
            Insn(0x100012B0, "mov eax, offset aVanoFilesCpp",
                 '"vano_files.cpp"'),
        ],
        pseudocode="// Ваня\nreturn 1;",
    )
    meta = {"binary": "SCRIPT_LIBRIARY.dll", "provider": "ida"}

    write_raw(tmp_path, meta, [original])
    got_meta, got_fns = read_raw(tmp_path)

    assert got_meta == meta
    assert len(got_fns) == 1
    got = got_fns[0]
    assert (got.addr, got.size, got.name) == (
        original.addr, original.size, original.name,
    )
    assert got.insns == original.insns
    assert got.insns[0].comment == '"vano_files.cpp"'
    assert got.pseudocode == original.pseudocode
    assert got.error == original.error
    assert got == original
