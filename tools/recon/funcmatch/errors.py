"""Exceptions shared by the function-level acceptance tools."""

from __future__ import annotations


class SetupError(Exception):
    """The analysis inputs are missing, stale or inconsistent."""


class StaleDumpError(SetupError):
    """Our-side dump does not describe the current our binary."""


class DecodeError(Exception):
    """A function body could not be decoded (used by the disassembler)."""
