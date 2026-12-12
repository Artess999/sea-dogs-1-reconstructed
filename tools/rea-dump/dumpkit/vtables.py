"""Group dword slots into vtables and shape the globals document.

A vtable is a run of at least two consecutive 4-byte slots whose values are
function starts. The grouping is pure so it can be tested without IDA; the
analyser supplies the dwords and the function-start set.
"""

from __future__ import annotations

from .contract import hex_addr

#: IDA auto-names for data items; they carry no vtable semantics.
_AUTO_DATA_PREFIXES = (
    "off_",
    "dword_",
    "unk_",
    "byte_",
    "word_",
    "qword_",
    "flt_",
    "dbl_",
    "asc_",
    "stru_",
)


def vtable_name(raw: str | None, address: int) -> tuple[str, str]:
    """Return ``(name, class)`` for a vtable at *address*.

    An IDA auto-name (``off_*``/``dword_*``/...) is replaced by
    ``vtbl_<hex>``; an MSVC RTTI name ``??_7Class@@6B@`` yields the class.
    """
    raw = (raw or "").strip()
    if not raw or raw.lower().startswith(_AUTO_DATA_PREFIXES):
        return f"vtbl_{address:X}", ""
    if raw.startswith("??_7"):
        return raw, raw[4:].split("@@", 1)[0]
    return raw, ""


def group_vtable_runs(
    slots: list[tuple[int, int]], code: set[int]
) -> list[dict]:
    """Return vtable runs from ``(address, value)`` dwords.

    Only consecutive 4-byte slots whose values are in *code* belong to a run;
    a run shorter than two entries is a function-pointer singleton, not a
    vtable, and is dropped.
    """
    ordered = sorted(slots)
    runs: list[list[tuple[int, int]]] = []
    current: list[tuple[int, int]] = []

    for address, value in ordered:
        is_code = value in code
        consecutive = (
            current and address == current[-1][0] + 4
        )
        if is_code and consecutive:
            current.append((address, value))
            continue
        if len(current) >= 2:
            runs.append(current)
        current = [(address, value)] if is_code else []

    if len(current) >= 2:
        runs.append(current)

    return [
        {
            "address": hex_addr(run[0][0]),
            "entries": [
                {"slot": slot, "address": hex_addr(value)}
                for slot, (_, value) in enumerate(run)
            ],
        }
        for run in runs
    ]


def globals_document(meta: dict) -> dict:
    """Return the published ``globals.json`` document for one provider."""
    return {
        "version": 1,
        "binary": meta["binary"],
        "sha256": meta["sha256"],
        "provider": meta["provider"],
        "globals": list(meta.get("globals") or []),
    }
