"""Analysers that drive IDA and Ghidra to emit the shared raw format.

Each analyser is a standalone CLI script (see :mod:`analysers.ida_dump`) that
writes ``raw/meta.json`` and ``raw/functions.jsonl`` via
:func:`dumpkit.raw.write_raw`.
"""
