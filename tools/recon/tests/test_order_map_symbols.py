"""Tests for the map symbol parser that covers publics and static symbols."""

from __future__ import annotations

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from order import our_functions_from_all_symbols, our_functions_from_map

MAP = """\
Preferred load address is 00400000

  Address         Publics by Value              Rva+Base     Lib:Object

 0001:00000000       _public_a                   00401000 f   a.obj
 0001:00000010       _public_b                   00401010 f   a.obj
 0001:00000020       _data_public                00403000     a.obj

entry point at        0001:00000000

  Address         Static symbols                Rva+Base     Lib:Object

 0001:00000030       _static_c                   00401030 f   a.obj
 0001:00000050       ___strchr_alias             00401050     LIBCMT:strchr.obj
"""
RANGES = [(0x401000, 0x402000)]


def test_all_symbols_includes_statics_and_skips_data():
    funcs = our_functions_from_all_symbols(MAP, RANGES)
    assert [func.addr for func in funcs] == [0x401000, 0x401010, 0x401030]
    assert [func.size for func in funcs] == [0x10, 0x20, 0x20]


def test_all_symbols_ends_a_function_at_the_next_symbol_of_any_kind():
    funcs = our_functions_from_all_symbols(MAP, RANGES)
    last = funcs[-1]
    assert last.addr == 0x401030
    assert last.size == 0x20


def test_publics_only_parser_still_ignores_the_static_section():
    funcs = our_functions_from_map(MAP, RANGES)
    assert [func.addr for func in funcs] == [0x401000, 0x401010]
