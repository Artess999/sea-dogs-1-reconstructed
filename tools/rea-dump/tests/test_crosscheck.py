from dumpkit.crosscheck import crosscheck
from dumpkit.raw import Insn, RawFunction

META = {"binary": "x.dll", "sha256": "b" * 64,
        "externals": [0x10010000], "thunks": []}


def f(addr):
    return RawFunction(addr, 1, f"sub_{addr:X}", [Insn(addr, "ret")], "x")


def failed(addr):
    return RawFunction(addr, 1, f"sub_{addr:X}", [Insn(addr, "ret")], None)


def sections(*entries):
    return [
        {"name": name, "start": start, "end": end, "exec": exec_flag}
        for name, start, end, exec_flag in entries
    ]


def test_ida_only_is_information_and_still_ok():
    doc = crosscheck({**META, "provider": "ida"}, [f(0x10001000), f(0x10002000)],
                     {**META, "provider": "ghidra"}, [f(0x10001000)])
    assert [x["address"] for x in doc["ida_only"]] == ["0x10002000"]
    assert doc["ghidra_only"] == []
    assert doc["ok"] is True


def test_ghidra_only_fails():
    doc = crosscheck({**META, "provider": "ida"}, [f(0x10001000)],
                     {**META, "provider": "ghidra"},
                     [f(0x10001000), f(0x10003000)])
    assert [x["address"] for x in doc["ghidra_only"]] == ["0x10003000"]
    assert doc["ok"] is False


def test_external_is_not_a_body_function():
    doc = crosscheck({**META, "provider": "ida"}, [f(0x10001000)],
                     {**META, "provider": "ghidra", "externals": [0x10010000]},
                     [f(0x10001000), f(0x10010000)])
    assert doc["ghidra_only"] == []
    assert doc["ok"] is True


def test_ghidra_thunk_is_not_a_body_function():
    doc = crosscheck({**META, "provider": "ida"}, [f(0x10001000)],
                     {**META, "provider": "ghidra", "thunks": [0x10002000]},
                     [f(0x10001000), f(0x10002000)])
    assert doc["ghidra_only"] == []
    assert doc["ok"] is True


def test_ghidra_start_inside_ida_body_is_not_a_miss():
    ida_fns = [RawFunction(0x10001000, 0x20, "sub_10001000",
                           [Insn(0x10001000, "ret")], "x")]
    ghidra_fns = [RawFunction(0x10001010, 9, "FUN_10001010",
                              [Insn(0x10001010, "ret")], "x")]
    doc = crosscheck({**META, "provider": "ida"}, ida_fns,
                     {**META, "provider": "ghidra"}, ghidra_fns)
    assert doc["ghidra_only"] == []
    assert doc["ok"] is True


def test_ghidra_body_outside_exec_sections_is_ignored():
    # Ghidra analyses data sections too; a "function" it invents in .rdata or
    # .rsrc is not a game-code body that IDA missed.
    ghidra_meta = {
        **META,
        "provider": "ghidra",
        "sections": [
            {"name": ".text", "start": 0x10000000, "end": 0x10010000,
             "exec": True},
            {"name": ".rdata", "start": 0x10010000, "end": 0x10020000,
             "exec": False},
        ],
    }
    ida_meta = {
        **META,
        "provider": "ida",
        "sections": [
            {"name": ".text", "start": 0x10000000, "end": 0x10010000,
             "exec": True},
        ],
    }
    doc = crosscheck(
        ida_meta,
        [f(0x10001000)],
        ghidra_meta,
        [f(0x10001000), f(0x10015000)],
    )
    assert doc["ghidra_only"] == []
    assert doc["ok"] is True


def test_ida_body_outside_exec_sections_is_ignored():
    ida_meta = {
        **META,
        "provider": "ida",
        "sections": [
            {"name": ".text", "start": 0x10000000, "end": 0x10010000,
             "exec": True},
            {"name": ".start", "start": 0x10010000, "end": 0x10020000,
             "exec": False},
        ],
    }
    ghidra_meta = {
        **META,
        "provider": "ghidra",
        "sections": [
            {"name": ".text", "start": 0x10000000, "end": 0x10010000,
             "exec": True},
        ],
    }
    doc = crosscheck(
        ida_meta,
        [f(0x10001000), f(0x10011000)],
        ghidra_meta,
        [f(0x10001000)],
    )
    assert doc["ida"]["procedures"] == 1
    assert doc["ida_only"] == []
    assert doc["ok"] is True


def test_in_exec_ghidra_only_body_still_fails():
    # The executable-section filter must not mask a real Ghidra body: a miss
    # whose start is inside an executable section is still a failure.
    ida_meta = {
        **META,
        "provider": "ida",
        "sections": sections((".text", 0x10000000, 0x10010000, True)),
    }
    ghidra_meta = {
        **META,
        "provider": "ghidra",
        "sections": sections((".text", 0x10000000, 0x10010000, True)),
    }
    doc = crosscheck(
        ida_meta,
        [f(0x10001000)],
        ghidra_meta,
        [f(0x10001000), f(0x10003000)],
    )
    assert [x["address"] for x in doc["ghidra_only"]] == ["0x10003000"]
    assert doc["ghidra_only"]
    assert doc["ok"] is False


def test_pseudocode_failed_counts_only_filtered_bodies():
    # procedures are counted over the executable-filtered sets; failures must
    # cover the same sets so the file is internally consistent.
    secs = sections(
        (".text", 0x10000000, 0x10010000, True),
        (".rdata", 0x10010000, 0x10020000, False),
    )
    ida_meta = {**META, "provider": "ida", "sections": secs}
    ghidra_meta = {**META, "provider": "ghidra", "sections": secs}
    ida_fns = [f(0x10001000), failed(0x10015000)]
    ghidra_fns = [f(0x10001000), failed(0x10015000)]
    doc = crosscheck(ida_meta, ida_fns, ghidra_meta, ghidra_fns)
    assert doc["ida"]["procedures"] == 1
    assert doc["ida"]["pseudocode_failed"] == 0
    assert doc["ghidra"]["procedures"] == 1
    assert doc["ghidra"]["pseudocode_failed"] == 0


def test_pseudocode_failed_counts_an_in_exec_failure():
    secs = sections((".text", 0x10000000, 0x10010000, True))
    ida_meta = {**META, "provider": "ida", "sections": secs}
    ghidra_meta = {**META, "provider": "ghidra", "sections": secs}
    doc = crosscheck(
        ida_meta,
        [f(0x10001000), failed(0x10002000)],
        ghidra_meta,
        [f(0x10001000), failed(0x10002000)],
    )
    assert doc["ida"]["pseudocode_failed"] == 1
    assert doc["ghidra"]["pseudocode_failed"] == 1


def test_rebuild_module_tolerates_missing_overview(tmp_path):
    # A tree without overview.json must fall back to "no sections" instead of
    # raising before crosscheck's documented fallback can run.
    from rebuild_crosscheck import rebuild_module

    for provider in ("ida", "ghidra"):
        module = tmp_path / provider
        module.mkdir()
        (module / "manifest.json").write_text(
            '{"binary": "x.dll", "sha256": "' + "b" * 64 + '"}',
            encoding="utf-8",
        )
        (module / "survey.json").write_text(
            '{"externals": [], "thunks": []}', encoding="utf-8"
        )
        (module / "procedures.json").write_text("[]", encoding="utf-8")

    doc = rebuild_module(tmp_path / "ida", tmp_path / "ghidra")

    assert doc["ok"] is True
    assert doc["ghidra_only"] == []
    assert (tmp_path / "ida" / "crosscheck.json").is_file()
    assert (tmp_path / "ghidra" / "crosscheck.json").is_file()


def test_crosscheck_without_sections_keeps_every_ghidra_body():
    doc = crosscheck({**META, "provider": "ida"}, [f(0x10001000)],
                     {**META, "provider": "ghidra"},
                     [f(0x10001000), f(0x10003000)])
    assert [x["address"] for x in doc["ghidra_only"]] == ["0x10003000"]


def test_crosscheck_records_a_ghidra_alias():
    ida = [RawFunction(0x10001000, 4, "sub_10001000",
                       [Insn(0x10001000, "ret")], "x")]
    ghidra = [RawFunction(0x10001000, 4, "Touch::IsSinked",
                          [Insn(0x10001000, "ret")], "x")]
    result = crosscheck({**META, "provider": "ida"}, ida,
                        {**META, "provider": "ghidra"}, ghidra)
    assert result["name_aliases"] == [
        {"address": "0x10001000", "ida": "sub_10001000",
         "ghidra": "Touch::IsSinked"}
    ]
