"""Section classification for pointer scans.

The spec limits data-pointer and vtable evidence to initialized data
(``.rdata``/``.data``); ``.idata``/``.rsrc``/``.reloc`` dwords are not
function pointers and must not be promoted to functions.
"""

from __future__ import annotations


def is_pointer_section(name: str) -> bool:
    """True for ``.rdata`` or a ``.data``/``.data1`` section."""
    normalized = (name or "").lower()
    return normalized.startswith(".rdata") or normalized.startswith(".data")
