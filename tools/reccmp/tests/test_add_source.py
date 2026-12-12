"""Tests for source extraction in tools/reccmp/add_source.py."""

from __future__ import annotations

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import add_source  # noqa: E402


def test_short_name_strips_signature() -> None:
    assert (
        add_source.short_name("COMPILER::ProcessEvent(char *, class MESSAGE *)")
        == "ProcessEvent"
    )
    assert add_source.short_name("STRING_CODEC::Convert") == "Convert"
    assert add_source.short_name("COMPILER::operator()") == "operator()"


def test_canonical_signature_ignores_qualifiers_and_names() -> None:
    assert add_source.canonical_signature(
        "STRING_CODEC::Convert(char const *, bool &)"
    ) == ("char*", "bool&")
    assert add_source.canonical_signature(
        "dword Convert(const char * pString, bool & bNew)"
    ) == ("char*", "bool&")
    assert add_source.canonical_signature(
        "X::f(unsigned int, std::string const &)"
    ) == ("unsignedint", "std::string&")


def test_mangled_name_is_demangled() -> None:
    assert (
        add_source.search_name("?Load@AIFlowGraph@@QAE_NPAVINIFILE@@@Z")
        == "AIFlowGraph::Load"
    )
    assert (
        add_source.search_name("?SSE_WaveXZ@SEA@@AAEXPAPAUSeaVertex@1@@Z")
        == "SEA::SSE_WaveXZ"
    )


def test_overload_selected_by_parameter_types(tmp_path: Path) -> None:
    header = tmp_path / "string_codec.h"
    header.write_text(
        "\n".join(
            [
                "class STRING_CODEC",
                "{",
                "\tdword Convert(const char * pString, long iLen)",
                "\t{",
                "\t\treturn 0;",
                "\t}",
                "",
                "\tdword Convert(const char * pString)",
                "\t{",
                "\t\treturn 0;",
                "\t}",
                "",
                "\tdword Convert(const char * pString, bool & bNew)",
                "\t{",
                "\t\treturn 0;",
                "\t}",
                "};",
            ]
        ),
        encoding="utf-8",
    )

    start = add_source.find_definition_in_file(
        header,
        "STRING_CODEC::Convert(char const *, bool &)",
        {},
        {},
    )

    assert start == 13


def test_call_with_trailing_comment_is_not_a_definition(tmp_path: Path) -> None:
    source = tmp_path / "Core.cpp"
    source.write_text(
        "\n".join(
            [
                "bool CORE::Run()",
                "{",
                "\tif(!Initialized) return Initialize(); // initialization at start",
                "\treturn true;",
                "}",
                "",
                "bool CORE::Initialize()",
                "{",
                "\treturn true;",
                "}",
            ]
        ),
        encoding="utf-8",
    )

    start = add_source.find_definition_in_file(
        source, "CORE::Initialize", {}, {}
    )

    assert start == 7


def test_inactive_xbox_stub_is_ignored(tmp_path: Path) -> None:
    source = tmp_path / "modules_table.cpp"
    source.write_text(
        "\n".join(
            [
                "#ifdef _XBOX",
                "void MODULES_TABLE::Load_ModulesTable(){};",
                "#else",
                "void MODULES_TABLE::Load_ModulesTable()",
                "{",
                "\treturn;",
                "}",
                "#endif",
            ]
        ),
        encoding="utf-8",
    )

    start = add_source.find_definition_in_file(
        source, "MODULES_TABLE::Load_ModulesTable", {}, {}
    )

    assert start == 4
