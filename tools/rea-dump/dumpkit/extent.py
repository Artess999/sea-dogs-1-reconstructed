"""Decide whether a compiler extent may shrink a dumped function body.

The compiler's ``S_GPROC32`` record is the arbiter for our side of a module:
its ``len`` is the exact code length *plus* trailing alignment padding, so it
can only make a function shorter, never longer.  Compilers pad between
functions (MSVC uses ``0xCC``, GCC ``0x90``), and IDA sometimes decodes that
padding as instructions and keeps it inside the previous function; ref dumps
trim it in ~99.9% of cases, so a body that keeps it loses its pair.

The rule is deliberately narrow.  It removes bytes only when every condition
holds, and any doubt leaves the body as IDA found it.
"""

from __future__ import annotations

#: Bytes compilers use to align the next function.
PADDING_BYTES = (0xCC, 0x90)

#: Longest tail a compiler record may remove: MSVC aligns functions to 16 bytes,
#: so a real alignment gap is at most 15 bytes. The bound is what keeps a bogus
#: record (a name-join that grabbed a much longer neighbour) from truncating a
#: body: such a record would need a tail longer than 15 bytes to do damage.
MAX_TRIM = 15


def extent_trim_allowed(
    fn_start: int,
    fn_end: int,
    new_end: int,
    item_head: int,
    tail: bytes,
) -> tuple[bool, str]:
    """Return ``(allowed, reason)`` for shrinking ``[fn_start, fn_end)``.

    ``new_end`` comes from the compiler record, ``item_head`` is IDA's item
    boundary at that address and ``tail`` are the bytes that would be removed.
    The record is authoritative for our side - it says where the code ends - so
    a tail that is alignment padding is removed even when IDA decoded it as
    ``int3`` instructions: ref dumps trim the same bytes, and a body that keeps
    them loses its pair. Everything else leaves the body as IDA found it.
    """
    if new_end <= fn_start:
        return False, "extent does not end after the function start"
    if new_end >= fn_end:
        return False, "extent does not shrink the function"
    if item_head != new_end:
        return False, "new end is not an item boundary"
    if not tail:
        return False, "nothing to remove"
    if len(tail) > MAX_TRIM:
        return False, "tail is longer than an alignment gap"
    if any(byte not in PADDING_BYTES for byte in tail):
        return False, "tail is not alignment padding"
    return True, ""
