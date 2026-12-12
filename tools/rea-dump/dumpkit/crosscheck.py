"""Directional cross-check between the IDA and Ghidra inventories.

The two analysers disagree in one direction that matters: a *body function*
Ghidra proves and IDA misses is a hole in the authoritative inventory and must
fail the module.  The reverse is expected information — IDA's analysis is
deeper on MSVC binaries (SEH, vtables, jump tables) — and never fails.

Addresses are compared as integer starts, except that a Ghidra start falling
*inside* an IDA body is an over-split (an interior label), not a function IDA
missed: IDA already covers those bytes, and it refuses to split a real body.
Ghidra ``externals`` (imports and other entries with no body) and thunks are
not body functions and are ignored. A body in a non-executable section
(``.start`` loader, ``.brick``/``.rsrc`` data) is not game code either and is
ignored by both sides.
"""

from __future__ import annotations

from .contract import hex_addr
from .raw import RawFunction


def _covered_by_ida(address: int, ida_fns: list[RawFunction]) -> bool:
    """True when *address* lies inside any IDA function body interval."""
    return any(fn.addr <= address < fn.addr + fn.size for fn in ida_fns)


def _pseudocode_failed(
    fns: list[RawFunction],
    allowed: set[int],
) -> int:
    """Count failures over the same body set as the procedure count.

    *allowed* holds the executable-filtered body starts (Ghidra's also has
    externals and thunks removed), so ``pseudocode_failed`` and
    ``procedures`` describe the same inventory.
    """
    return sum(
        1 for fn in fns if fn.addr in allowed and fn.pseudocode is None
    )


def _is_auto_name(name: str) -> bool:
    """True for an analyser-generated name, not a recovered symbol."""
    return not name or name.startswith(("FUN_", "thunk_FUN_", "EXTERNAL_"))


def _failure_entry(address: int, size: int | None = None) -> dict:
    """A Ghidra-body difference that fails the cross-check."""
    entry = {"address": hex_addr(address), "reason": "unclassified"}
    if size is not None:
        entry["size"] = size
    return entry


def _in_exec(meta: dict, address: int) -> bool:
    """True when *address* is inside one of the provider's executable sections.

    Ghidra analyses every mapped section, so it can invent a "function" in
    ``.rdata``/``.rsrc``/``.start`` (the data of a recovered image, or a jump
    table that looks like code). Such a body is not a game-code function IDA
    missed. When the metadata carries no section list the check is a no-op, so
    callers that only have inventories keep the old behaviour.
    """
    ranges = [
        (section["start"], section["end"])
        for section in meta.get("sections") or []
        if section.get("exec")
    ]
    if not ranges:
        return True
    return any(start <= address < end for start, end in ranges)


def crosscheck(
    ida_meta: dict,
    ida_fns: list[RawFunction],
    ghidra_meta: dict,
    ghidra_fns: list[RawFunction],
) -> dict:
    """Build ``crosscheck.json`` from both providers' raw inventories.

    ``same_start`` is the number of shared body-function starts.  ``ida_only``
    is informational.  Every Ghidra body function IDA lacks lands in
    ``ghidra_only`` *and* ``unclassified``; either one being non-empty makes
    ``ok`` false.  ``procedures`` and ``pseudocode_failed`` are both counted
    over the executable-filtered body sets (Ghidra additionally excludes
    externals and thunks), so the two figures describe the same inventory.
    """
    ida_starts = {
        fn.addr for fn in ida_fns if _in_exec(ida_meta, fn.addr)
    }
    ghidra_starts = {
        fn.addr for fn in ghidra_fns if _in_exec(ghidra_meta, fn.addr)
    }
    ghidra_size = {fn.addr: fn.size for fn in ghidra_fns}
    ida_name = {fn.addr: fn.name for fn in ida_fns}
    ghidra_name = {fn.addr: fn.name for fn in ghidra_fns}
    externals = {int(address) for address in ghidra_meta.get("externals", [])}
    thunks = {int(address) for address in ghidra_meta.get("thunks", [])}

    ghidra_body = ghidra_starts - externals - thunks
    same_start = ida_starts & ghidra_body
    ida_only = sorted(ida_starts - ghidra_body)
    ghidra_only = sorted(
        address for address in ghidra_body
        if not _covered_by_ida(address, ida_fns)
    )

    ghidra_only_entries = [
        _failure_entry(address, ghidra_size.get(address)) for address in ghidra_only
    ]
    unclassified = [
        _failure_entry(address, ghidra_size.get(address)) for address in ghidra_only
    ]
    name_aliases = [
        {
            "address": hex_addr(address),
            "ida": ida_name[address],
            "ghidra": ghidra_name[address],
        }
        for address in sorted(same_start)
        if ida_name.get(address, "").lower().startswith("sub_")
        and not _is_auto_name(ghidra_name.get(address, ""))
    ]

    return {
        "version": 1,
        "binary": ida_meta["binary"],
        "sha256": ida_meta["sha256"],
        "ida": {
            "procedures": len(ida_starts),
            "pseudocode_failed": _pseudocode_failed(ida_fns, ida_starts),
        },
        "ghidra": {
            "procedures": len(ghidra_body),
            "externals": len(ghidra_meta.get("externals", [])),
            "pseudocode_failed": _pseudocode_failed(ghidra_fns, ghidra_body),
        },
        "same_start": len(same_start),
        "ida_only": [
            {"address": hex_addr(address), "reason": "ida-analysis"}
            for address in ida_only
        ],
        "ghidra_only": ghidra_only_entries,
        "unclassified": unclassified,
        "name_aliases": name_aliases,
        "ok": not ghidra_only_entries and not unclassified,
    }
