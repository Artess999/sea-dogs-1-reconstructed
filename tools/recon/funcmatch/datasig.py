"""Address-free data content signatures and jump tables.

A ``DataSig`` describes the *content* of an object, not where it lives. Bytes
are hashed directly; a four-byte word is treated as a pointer only where the
caller proved it (a relocation, an xref, a vtable slot) and is then replaced
by a logical pair key, so two builds that store different absolute addresses
but reference equal objects compare equal.

A reference is always ``(logical object, interior offset)``. ``string + 5`` is
therefore a different reference from ``string`` even when the bytes happen to
look the same. Reference order is the pointer-slot order, so an array that
holds the same targets in different slots is not equal. Recursion is capped at
depth three and at 4096 bytes for an object whose boundary is unknown; a cycle
stops at an address-free ``cycle:<back-distance>`` marker and the depth cap at
``depth:truncated``. The ``kind`` field carries an ``:open``/``:cap`` suffix
when the extent could not be proven, so the caller can treat the signature as
uncertain.

The target is x86-32 only.
"""

from __future__ import annotations

import bisect
import hashlib
import json
import struct
import sys
from dataclasses import dataclass
from pathlib import Path
from typing import AbstractSet, Callable

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import compare  # noqa: E402

from .errors import SetupError  # noqa: E402

MAX_DATA_WINDOW = 4096
DEFAULT_DEPTH = 3

# A raw byte run and a replaced pointer word are tagged differently so the
# digest cannot depend on how the stream happens to be segmented.
_RUN = b"R"
_POINTER = b"P"


@dataclass(frozen=True)
class Global:
    """One named object from the IDA/Ghidra ``globals.json``."""

    addr: int
    size: int
    name: str
    kind: str


@dataclass(frozen=True)
class DataRef:
    """A logical reference to another object at an interior byte offset."""

    key: str
    offset: int


@dataclass(frozen=True)
class DataSig:
    """Content signature of one data object.

    ``kind`` is ``"string"``, ``"bytes"`` or ``"empty"``; the ``bytes`` form
    gains ``:open`` or ``:cap`` when the object boundary was not proven.

    ``nested_unproven`` records that at least one pointer reachable from this
    object resolved to an unproven extent, an unresolved address, a cycle or a
    depth-truncated subtree. ``nested_unresolved`` marks the subset where the
    target could not be resolved at all (unmapped pointer or depth truncation);
    it is checked before equality because an unresolved word is kept as raw
    bytes, not as a shared address-free marker. ``tree_proven`` is true only
    when this object's own extent is proven and every nested reference is
    proven, so the whole tree can support an ``EXACT`` verdict.
    """

    kind: str
    size: int
    digest: str
    refs: tuple[DataRef, ...]
    nested_unproven: bool = False
    nested_unresolved: bool = False
    tree_proven: bool = False


@dataclass(frozen=True)
class _Object:
    """Where an object starts and ends, as far as the evidence proves it."""

    start: int
    end: int
    proven: bool
    offset: int
    kind_hint: str
    capped: bool


def _address(value: object) -> int:
    if isinstance(value, int):
        return value
    return int(str(value), 16)


def load_globals(dump_dir: Path) -> dict[int, Global]:
    """Read ``globals.json`` from a dump directory, keyed by address.

    The published document wraps the list in ``{"globals": [...]}``; a bare
    list is accepted too so the same loader serves the coverage task.
    """
    path = Path(dump_dir) / "globals.json"
    try:
        document = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as exc:
        raise SetupError(f"globals: cannot read {path}: {exc}") from exc

    if isinstance(document, dict):
        items = document.get("globals")
    elif isinstance(document, list):
        items = document
    else:
        items = None
    if not isinstance(items, list):
        raise SetupError(f"globals: {path} has no globals list")

    result: dict[int, Global] = {}
    for item in items:
        if not isinstance(item, dict) or "address" not in item:
            continue
        try:
            addr = _address(item["address"])
            size = int(item.get("size", 0))
        except (TypeError, ValueError):
            continue
        result[addr] = Global(
            addr=addr,
            size=max(0, size),
            name=str(item.get("name") or ""),
            kind=str(item.get("kind") or ""),
        )
    return result


def _section_for(image: compare.Image, addr: int) -> compare.Section | None:
    """The declared section holding ``addr``, or ``None``.

    Only the image's own PE mapping is accepted. An address that does not map
    exactly is not guessed into a rebased section; the caller gets no object.
    """
    rva = addr - image.image_base
    for section in image.sections:
        span = max(section.vsize, section.raw_size)
        if section.va <= rva < section.va + span:
            return section
    return None


def _section_bounds(
    image: compare.Image, addr: int
) -> tuple[int, int] | None:
    """Absolute ``(start, end)`` of the section holding ``addr``, or ``None``."""
    section = _section_for(image, addr)
    if section is None:
        return None
    start = image.image_base + section.va
    return start, start + max(section.vsize, section.raw_size)


def _locate(
    image: compare.Image,
    addr: int,
    globals_by_addr: dict[int, Global],
    index: tuple[int, ...],
    max_window: int = MAX_DATA_WINDOW,
) -> _Object:
    """Resolve the object that contains ``addr``.

    An exact global gives its declared extent. An address inside a global is
    the same object with an interior offset. Anything else runs to the next
    global or the section end, capped at :data:`MAX_DATA_WINDOW`; only the
    next global proves the boundary.
    """
    exact = globals_by_addr.get(addr)
    if exact is not None and exact.size > 0:
        start, end = addr, addr + exact.size
        offset, hint, proven, capped = 0, exact.kind, True, False
    else:
        position = bisect.bisect_right(index, addr) - 1
        enclosing = (
            globals_by_addr[index[position]] if position >= 0 else None
        )
        if (
            enclosing is not None
            and enclosing.size > 0
            and enclosing.addr < addr < enclosing.addr + enclosing.size
        ):
            start, end = enclosing.addr, enclosing.addr + enclosing.size
            offset = addr - start
            hint, proven, capped = enclosing.kind, True, False
        else:
            start = addr
            offset = 0
            hint = ""
            bounds = _section_bounds(image, addr)
            section_end = bounds[1] if bounds is not None else None
            position = bisect.bisect_right(index, addr)
            next_global = index[position] if position < len(index) else None
            ends = [
                value
                for value in (section_end, next_global)
                if value is not None
            ]
            end = min(ends) if ends else addr + max_window
            capped = end - addr > max_window
            if capped:
                end = addr + max_window
            proven = next_global is not None and next_global == end and not capped

    bounds = _section_bounds(image, start)
    if bounds is not None and end > bounds[1]:
        end = bounds[1]
        proven = False
    return _Object(start, end, proven, offset, hint, capped)


def _read(image: compare.Image, start: int, end: int) -> tuple[bytes, bool]:
    """Read ``[start, end)`` from the image, reporting truncation.

    The read is clamped to the declaring section. A virtual tail
    (``vsize > raw_size``) is zero-filled by the loader, so those bytes are
    materialized as zeros rather than treated as missing. Bytes beyond the
    section's virtual end are truncated.
    """
    section = _section_for(image, start)
    size = max(0, end - start)
    if section is None:
        return b"", size > 0
    section_start = image.image_base + section.va
    offset = section.raw_off + (start - section_start)
    raw_end = min(len(image.data), section.raw_off + section.raw_size)
    raw = b""
    if offset < 0:
        return b"", True
    if offset < raw_end:
        raw = image.data[offset:min(offset + size, raw_end)]
    covered_end = section_start + max(section.vsize, section.raw_size)
    wanted_end = min(start + size, covered_end)
    if start + len(raw) < wanted_end:
        raw += b"\x00" * (wanted_end - start - len(raw))
    return raw, start + size > covered_end


def _string_length(raw: bytes, hint: str) -> int | None:
    """Length including the terminator when ``raw`` starts a string."""
    terminator = raw.find(b"\x00")
    if terminator < 0:
        return None
    if hint == "string":
        return terminator + 1
    if hint:
        return None
    prefix = raw[:terminator]
    if prefix and all(
        0x20 <= byte < 0x7F or byte in (0x09, 0x0A, 0x0D) for byte in prefix
    ):
        return terminator + 1
    return None


def _canonical_key(key: str) -> str:
    """Collapse ``ref:<addr>`` and ``pair:<ref_addr>`` to one logical key."""
    for prefix in ("ref:", "pair:"):
        if key.startswith(prefix):
            return "addr:" + key[len(prefix):]
    return key


def _content_key(sig: DataSig) -> str:
    """Address-free identity of a whole signature, for nested data pointers.

    Reference order is significant: it is the pointer-slot order, so two
    arrays that hold the same targets in different slots are not equal.
    """
    parts = [sig.kind, str(sig.size), sig.digest]
    for ref in sig.refs:
        parts.append(f"{_canonical_key(ref.key)}@{ref.offset}")
    return hashlib.sha256("|".join(parts).encode("utf-8")).hexdigest()


def _update_run(digest, run: bytes) -> None:
    digest.update(_RUN)
    digest.update(struct.pack("<I", len(run)))
    digest.update(run)


def _mapped(image: compare.Image, addr: int) -> bool:
    """True when ``addr`` is inside a declared section, virtual tail included."""
    return _section_bounds(image, addr) is not None


@dataclass(frozen=True)
class _Signed:
    """One signature plus whether it depends on the current visit path.

    A signature with a ``cycle:<back-distance>`` marker is path-dependent: the
    same object reached through a different ancestor chain produces a different
    marker. Such a signature must never be reused from a memo. Everything else
    (including ``depth:truncated``, which depends only on the depth counter) is
    safe to cache.
    """

    sig: DataSig
    tainted: bool


def _pointer_ref(
    image: compare.Image,
    value: int,
    *,
    globals_by_addr: dict[int, Global],
    index: tuple[int, ...],
    pair_key: Callable[[int], str | None],
    pointer_proof: AbstractSet[int],
    depth: int,
    visited: tuple[int, ...],
    max_window: int = MAX_DATA_WINDOW,
    memo: dict | None = None,
) -> tuple[DataRef | None, bool, bool, bool]:
    """Resolve a proven pointer word; ``(None, False, False, False)`` keeps bytes.

    Every non-null proven pointer resolves to a stable, address-free ref:
    ``pair_key`` for a known target, ``cycle:<back-distance>`` for an
    ancestor, ``depth:truncated`` at the recursion cap. Only a raw null word
    stays literal bytes. An **unmapped** target is also kept as its raw four
    bytes (returned as ``None``) and marked unresolved: two different unmapped
    addresses must not collapse to one shared marker.

    The second result is true when the ref (or its subtree) carries a cycle
    marker and therefore depends on the visit path. The third is true when the
    ref is not fully proven (cycle, truncation, unmapped target, or an unproven
    nested extent). The fourth is true when the target could not be resolved at
    all; it is checked before equality.
    """
    if value == 0:
        return None, False, False, False
    key = pair_key(value)
    if key is not None:
        return DataRef(key, 0), False, False, False
    if not _mapped(image, value):
        return None, False, True, True

    target = _locate(image, value, globals_by_addr, index, max_window)
    if target.start in visited:
        back = len(visited) - 1 - visited.index(target.start)
        return DataRef(f"cycle:{back}", value - target.start), True, True, False
    if depth <= 0:
        return DataRef("depth:truncated", value - target.start), False, True, True

    nested = _sign_object(
        image,
        target,
        globals_by_addr=globals_by_addr,
        index=index,
        pair_key=pair_key,
        pointer_proof=pointer_proof,
        depth=depth - 1,
        visited=visited + (target.start,),
        max_window=max_window,
        memo=memo,
    )
    return (
        DataRef("data:" + _content_key(nested.sig), value - target.start),
        nested.tainted,
        not nested.sig.tree_proven,
        nested.sig.nested_unresolved,
    )


def _sign_object(
    image: compare.Image,
    obj: _Object,
    *,
    globals_by_addr: dict[int, Global],
    index: tuple[int, ...],
    pair_key: Callable[[int], str | None],
    pointer_proof: AbstractSet[int],
    depth: int,
    visited: tuple[int, ...],
    max_window: int = MAX_DATA_WINDOW,
    memo: dict | None = None,
) -> _Signed:
    key = None
    if memo is not None:
        key = (
            obj.start,
            obj.end,
            obj.offset,
            obj.proven,
            obj.capped,
            obj.kind_hint,
            depth,
        )
        cached = memo.get(key)
        if cached is not None:
            return _Signed(cached, False)

    raw, truncated = _read(image, obj.start, obj.end)
    if not raw:
        result = DataSig(
            "empty", 0, hashlib.sha256(b"").hexdigest(), (),
            nested_unproven=False, tree_proven=False,
        )
        if memo is not None and key is not None:
            memo[key] = result
        return _Signed(result, False)

    string_length = _string_length(raw, obj.kind_hint)
    if string_length is not None:
        content = raw[:string_length]
        result = DataSig(
            "string",
            string_length,
            hashlib.sha256(content).hexdigest(),
            (),
            nested_unproven=False,
            tree_proven=True,
        )
        if memo is not None and key is not None:
            memo[key] = result
        return _Signed(result, False)

    proven = obj.proven and not truncated
    if proven:
        kind = "bytes"
    elif obj.capped and not truncated:
        kind = "bytes:cap"
    else:
        kind = "bytes:open"

    digest = hashlib.sha256()
    refs: list[DataRef] = []
    tainted = False
    nested_unproven = False
    nested_unresolved = False
    run_start = 0
    position = 0
    size = len(raw)
    while position + 4 <= size:
        word_addr = obj.start + position
        if word_addr in pointer_proof:
            value = struct.unpack_from("<I", raw, position)[0]
            ref, child_tainted, child_unproven, child_unresolved = _pointer_ref(
                image,
                value,
                globals_by_addr=globals_by_addr,
                index=index,
                pair_key=pair_key,
                pointer_proof=pointer_proof,
                depth=depth,
                visited=visited,
                max_window=max_window,
                memo=memo,
            )
            tainted = tainted or child_tainted
            nested_unproven = nested_unproven or child_unproven
            nested_unresolved = nested_unresolved or child_unresolved
            if ref is not None:
                if run_start < position:
                    _update_run(digest, raw[run_start:position])
                digest.update(_POINTER)
                digest.update(struct.pack("<I", position))
                refs.append(ref)
                position += 4
                run_start = position
                continue
        position += 4

    if run_start < size:
        _update_run(digest, raw[run_start:size])

    result = DataSig(
        kind,
        size,
        digest.hexdigest(),
        tuple(refs),
        nested_unproven=nested_unproven,
        nested_unresolved=nested_unresolved,
        tree_proven=(
            kind == "bytes" and not nested_unproven and not nested_unresolved
        ),
    )
    # Only a signature whose subtree has no cycle marker is reusable: a cycle
    # marker embeds the distance to the current ancestor chain.  (Keying the
    # memo by the whole visit path was measured and rejected: the SEH scope
    # table reaches ~0.5M distinct path/object pairs, so nothing is reused and
    # the memo only grows.)
    if memo is not None and key is not None and not tainted:
        memo[key] = result
    return _Signed(result, tainted)


def signature(
    image: compare.Image,
    addr: int,
    *,
    globals_by_addr: dict[int, Global],
    pair_key: Callable[[int], str | None],
    pointer_proof: AbstractSet[int] = frozenset(),
    depth: int = DEFAULT_DEPTH,
    max_window: int = MAX_DATA_WINDOW,
    memo: dict | None = None,
) -> DataSig:
    """Return the address-free content signature of the object at ``addr``.

    ``pointer_proof`` names the addresses that the caller proved to hold a
    pointer. An unproven word stays a literal four-byte value even when its
    value happens to land in a mapped section. ``max_window`` caps an object
    whose boundary is not proven; the caller passes the calibrated value.

    ``memo`` is an optional per-image, per-run dictionary that reuses nested
    object signatures by ``(start, end, offset, proof state, depth)``. Nested
    pointer chains are otherwise recomputed for every relocation target, which
    dominates large modules. This is a bounded-work optimization, not a formal
    budget: a signature whose subtree contains a ``cycle:<back-distance>``
    marker is never cached because that marker depends on the current visit
    path. Every cached value was computed by the same address-free rule, and an
    object whose extent is not proven still carries ``bytes:open``/``bytes:cap``
    and stays uncertain.
    """
    index = tuple(sorted(globals_by_addr))
    obj = _locate(image, addr, globals_by_addr, index, max_window)
    signed = _sign_object(
        image,
        obj,
        globals_by_addr=globals_by_addr,
        index=index,
        pair_key=pair_key,
        pointer_proof=pointer_proof,
        depth=depth,
        visited=(obj.start,),
        max_window=max_window,
        memo=memo,
    )
    sig = signed.sig
    if obj.offset:
        refs = sig.refs + (DataRef("self", obj.offset),)
        # Preserve the proof state: an interior offset is the same object, so
        # a nested unproven ref must stay unproven at the interior root too.
        sig = DataSig(
            sig.kind,
            sig.size,
            sig.digest,
            refs,
            nested_unproven=sig.nested_unproven,
            nested_unresolved=sig.nested_unresolved,
            tree_proven=sig.tree_proven,
        )
    return sig


def _canonical_refs(refs: tuple[DataRef, ...]) -> tuple[tuple[str, int], ...]:
    """Canonical refs in slot order; order carries the pointer-slot layout."""
    return tuple((_canonical_key(ref.key), ref.offset) for ref in refs)


def same_content(ref_sig: DataSig, our_sig: DataSig) -> bool:
    """True when two signatures describe equal content, wherever they live."""
    return (
        ref_sig.kind == our_sig.kind
        and ref_sig.size == our_sig.size
        and ref_sig.digest == our_sig.digest
        and _canonical_refs(ref_sig.refs) == _canonical_refs(our_sig.refs)
    )


def jump_table(
    image: compare.Image,
    table_addr: int,
    *,
    max_entries: int,
    function_starts: set[int],
    pair_key: Callable[[int], str | None],
    data_ranges: list[tuple[int, int]] = (),
    target_key: Callable[[int], str | None] | None = None,
) -> tuple[list[str], bool]:
    """Read a jump table into logical pair keys.

    Entries are read while ``target_key`` (when supplied) resolves the word to
    a logical target, or while the word is a known function start through
    ``pair_key``. ``target_key`` lets the caller resolve an interior switch arm
    to its paired function and offset; returning ``None`` stops the scan, so an
    unprovable entry makes the table incomplete instead of being guessed.
    An entry without a logical key is reported as ``unpaired:<index>``: the
    marker names the slot, never the address, so two bases cannot differ only
    because an unresolved address differs. ``complete`` is true only when the
    scan stops on a non-entry word *and* that scanned end is the end of a
    caller-provided data range. Stopping at ``max_entries`` or at a section end
    proves nothing: a section end is not an object boundary.
    """
    if max_entries <= 0:
        return [], False

    section = _section_for(image, table_addr)
    if section is None:
        return [], False
    section_start = image.image_base + section.va
    raw_limit = min(len(image.data), section.raw_off + section.raw_size)

    entries: list[str] = []
    position = table_addr
    stopped_on_non_entry = False
    while len(entries) < max_entries:
        offset = section.raw_off + (position - section_start)
        if offset < 0 or offset + 4 > raw_limit:
            break
        value = struct.unpack_from("<I", image.data, offset)[0]
        if target_key is not None:
            key = target_key(value)
            if key is None:
                stopped_on_non_entry = True
                break
        else:
            if value not in function_starts:
                stopped_on_non_entry = True
                break
            key = pair_key(value)
            if key is None:
                key = f"unpaired:{len(entries)}"
        entries.append(key)
        position += 4

    complete = stopped_on_non_entry and any(
        position == end for _start, end in data_ranges
    )
    return entries, complete
