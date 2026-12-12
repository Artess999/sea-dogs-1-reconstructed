"""Orchestration, gate CLI and acceptance entry point for ``funcmatch``.

One module run loads both inventories, pairs the functions, evaluates every ref
function with the mask/verdict engine, checks ``.text`` coverage and writes the
module reports plus a local JSON cache. ``main`` adds the module and all-module
CLI, while ``all_targets`` discovers the ref module set deterministically.

The gate is additive: nothing here changes ``compare.py``, ``gate.py`` or the
byte-level acceptance flow.
"""

from __future__ import annotations

import argparse
import bisect
import hashlib
import json
import struct
import sys
from collections.abc import Callable, Iterable
from dataclasses import dataclass, field, replace
from pathlib import Path

import pefile

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import compare  # noqa: E402
import order  # noqa: E402

from . import (  # noqa: E402
    cache,
    config,
    coverage,
    datasig,
    derived,
    disasm,
    inventory,
    masks,
    matched,
    pairing,
    preflight,
    pseudonorm,
    report,
    seh,
    verdict,
    witness,
)
from .errors import DecodeError, SetupError  # noqa: E402
from .inventory import (  # noqa: E402
    DEFAULT_OURS,
    Target,
    is_patch2019_witness,
    load_inventory,
    load_pseudocode,
    resolve_target,
)

__all__ = ["all_targets", "main", "run_module"]

#: Bumped when the cached schema or the analysis changes semantics.
#: ``funcmatch/4`` adds the 2019 witness masks and their cache block;
#: ``funcmatch/5`` adds the W3 witness table rule; ``funcmatch/6`` adds the
#: access-window (W) data rule and its evidence labels; ``funcmatch/7`` adds
#: the W5 staticness witness (``static-witness``/``static-mismatch``);
#: ``funcmatch/8`` names the ref IAT slots of the packed recovered 2019
#: modules from their unpacked counterpart.
TOOL_VERSION = "funcmatch/8"

_ACCEPTED_PATH = Path(__file__).resolve().parent / "accepted.json"

#: ``none`` is stronger evidence of a missing relocation table than ``full``.
_RELOC_RANK = {"none": 0, "partial": 1, "full": 2}

_EXECUTE = 0x20000000

#: Input failures that mean "this module cannot be analysed", not a crash.
_MODULE_ERRORS = (
    SetupError,
    OSError,
    json.JSONDecodeError,
    pefile.PEFormatError,
)

#: Explicit module registry: the canonical spelling for the modules whose ref
#: binary is not a plain ``<name>.dll`` (or whose build configuration differs).
_REGISTRY = {
    "engine": "ENGINE",
    "net": "net",
    "sea_operator": "SEA_OPERATOR",
}


@dataclass(frozen=True)
class _Context:
    """Everything one module's per-function evaluation needs, loaded once."""

    inventory: inventory.Inventory
    ref_relocs: dict[int, int]
    our_relocs: dict[int, int]
    ref_imports: dict[int, str]
    our_imports: dict[int, str]
    ref_globals: dict[int, datasig.Global]
    our_globals: dict[int, datasig.Global]
    ref_ranges: tuple[tuple[int, int], ...]
    our_ranges: tuple[tuple[int, int], ...]
    ref_jump_ranges: tuple[tuple[int, int], ...]
    our_jump_ranges: tuple[tuple[int, int], ...]
    ref_starts: frozenset[int]
    our_starts: frozenset[int]
    our_to_ref: dict[int, int]
    ref_pseudo: dict[int, str]
    our_pseudo: dict[int, str]
    ref_pointer_proof: frozenset[int]
    our_pointer_proof: frozenset[int]
    ref_signature_cache: dict[int, datasig.DataSig] = field(
        default_factory=dict
    )
    our_signature_cache: dict[int, datasig.DataSig] = field(
        default_factory=dict
    )
    ref_signature_memo: dict = field(default_factory=dict)
    our_signature_memo: dict = field(default_factory=dict)
    #: Per-run outcome cache keyed by the compared object pair.  A module that
    #: re-verdicts N bodies against N candidates compares the same data objects
    #: up to N times; the signature caches make a repeat cheap, this makes it
    #: free.  Keyed by the *object* addresses the mask names, not by the
    #: functions, so two different function pairs that touch one object share
    #: the answer.
    data_compare_cache: dict[tuple[int, int], tuple[str, str]] = field(
        default_factory=dict
    )
    #: The 2019 patch witness for the four 2019 targets, else ``None``. It is
    #: evidence only: every comparison it enables is still ref-vs-our.
    witness: witness.Witness | None = None
    witness_ref_cache: dict = field(default_factory=dict)
    witness_our_cache: dict = field(default_factory=dict)
    witness_ref_memo: dict = field(default_factory=dict)
    witness_our_memo: dict = field(default_factory=dict)


# ---------------------------------------------------------------------------
# accepted.json


def _address_value(value: object) -> int | None:
    """Parse an address from JSON; ``bool`` is not an address."""
    if isinstance(value, bool):
        return None
    if isinstance(value, int):
        return value
    if isinstance(value, str):
        try:
            return int(value, 16)
        except ValueError:
            return None
    return None


_EXTRA_KINDS = frozenset({"extra-toolchain", "extra-icf"})
_COMDAT_KINDS = frozenset({"identical-comdat"})


def _validate_accepted(modules: dict) -> None:
    """Reject an accepted entry that cannot be used as evidence.

    A symbol-only entry is not resolved by this tool (there is no symbol table
    at gate time), so it is rejected loudly rather than silently ignored. Every
    extra/COMDAT must carry an allowed kind and a non-empty reason.
    """
    for module, entry in modules.items():
        if not isinstance(entry, dict):
            raise SetupError(f"accepted: module {module!r} must be an object")
        for item in entry.get("extras", ()) or ():
            if not isinstance(item, dict):
                if isinstance(item, str) and _address_value(item) is None:
                    raise SetupError(
                        f"accepted: {module}: extra symbol {item!r} is not "
                        "resolved; use a numeric address with kind and reason"
                    )
                raise SetupError(
                    f"accepted: {module}: extra {item!r} must be an object "
                    "with addr, kind and reason"
                )
            if _address_value(item.get("addr", item.get("address"))) is None:
                raise SetupError(f"accepted: {module}: extra has no address")
            if item.get("kind") not in _EXTRA_KINDS:
                raise SetupError(
                    f"accepted: {module}: extra kind {item.get('kind')!r} "
                    f"must be one of {sorted(_EXTRA_KINDS)}"
                )
            if not str(item.get("reason") or "").strip():
                raise SetupError(f"accepted: {module}: extra has no reason")

        for item in entry.get(
            "identical-comdat", entry.get("identical_comdat", ())
        ) or ():
            if not isinstance(item, dict):
                raise SetupError(
                    f"accepted: {module}: identical-comdat entry must be an "
                    "object with ref, our, kind and reason"
                )
            if _address_value(item.get("ref")) is None or _address_value(
                item.get("our")
            ) is None:
                raise SetupError(
                    f"accepted: {module}: identical-comdat needs ref and our"
                )
            if item.get("kind", "identical-comdat") not in _COMDAT_KINDS:
                raise SetupError(
                    f"accepted: {module}: identical-comdat kind "
                    f"{item.get('kind')!r} is invalid"
                )
            if not str(item.get("reason") or "").strip():
                raise SetupError(
                    f"accepted: {module}: identical-comdat has no reason"
                )


def _load_accepted(path: Path | None = None) -> dict:
    """Read ``accepted.json`` and return its ``modules`` object."""
    accepted_path = Path(path) if path is not None else _ACCEPTED_PATH
    try:
        document = json.loads(accepted_path.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as exc:
        raise SetupError(
            f"accepted: cannot read {accepted_path}: {exc}"
        ) from exc
    if not isinstance(document, dict):
        raise SetupError(f"accepted: {accepted_path} must contain an object")
    modules = document.get("modules", {})
    if not isinstance(modules, dict):
        raise SetupError(f"accepted: {accepted_path} modules must be an object")
    _validate_accepted(modules)
    return modules


def _module_entry(modules: dict, module: str) -> dict:
    for name, entry in modules.items():
        if str(name).lower() == module.lower():
            return entry if isinstance(entry, dict) else {}
    return {}


def _accepted_for(
    module: str, modules: dict
) -> tuple[set[int], dict[int, int]]:
    """Return the accepted extras and documented ref->our COMDAT pairs."""
    entry = _module_entry(modules, module)

    extras: set[int] = set()
    for item in entry.get("extras", ()) or ():
        if isinstance(item, dict):
            address = _address_value(item.get("addr", item.get("address")))
        else:
            address = _address_value(item)
        if address is not None:
            extras.add(address)

    comdat: dict[int, int] = {}
    documented = entry.get(
        "identical-comdat", entry.get("identical_comdat", ())
    )
    for item in documented or ():
        if isinstance(item, dict):
            ref_address = _address_value(item.get("ref"))
            our_address = _address_value(item.get("our"))
        elif isinstance(item, (list, tuple)) and len(item) >= 2:
            ref_address = _address_value(item[0])
            our_address = _address_value(item[1])
        else:
            continue
        if ref_address is not None and our_address is not None:
            comdat[ref_address] = our_address
    return extras, comdat


# ---------------------------------------------------------------------------
# Module discovery


def _canonical_name(stem: str) -> str:
    return _REGISTRY.get(stem.lower(), stem)


def _existing_child(directory: Path, name: str) -> Path:
    """Return the case-insensitive child, or the expected path if absent."""
    direct = Path(directory) / name
    if direct.exists():
        return direct
    if Path(directory).is_dir():
        wanted = name.lower()
        for child in Path(directory).iterdir():
            if child.name.lower() == wanted:
                return child
    return direct


def _fallback_target(
    name: str,
    *,
    ref_root: Path,
    ours_root: Path,
    ref_dump_root: Path,
    our_dump_root: Path,
    ref_set: str = "recovered",
) -> Target:
    """A conventional target for a module whose dumps are not ready.

    ``resolve_target`` refuses to return a target without both dump
    directories. ``--all`` still has to name that module and its failure, so
    this builds the conventional paths; ``load_inventory`` then reports the
    real ``SetupError`` and the module is recorded as ``UNAVAILABLE``.
    """
    base = inventory._recovered_base(name)
    recovered = ref_set == "recovered" and base is not None
    if recovered:
        ref_path = inventory._recovered_path(name, Path(ref_root))
        ref_dump = _existing_child(
            inventory._recovered_dump_root(Path(ref_root)), name
        )
    elif name.lower() == "engine":
        ref_path = Path(ref_root) / "ENGINE.exe"
        ref_dump = _existing_child(ref_dump_root, name)
    else:
        ref_path = Path(ref_root) / "Modules" / f"{name}.dll"
        ref_dump = _existing_child(ref_dump_root, name)

    if name.lower() == "engine":
        our_path = Path(ours_root) / "ENGINE" / "ENGINE.exe"
    else:
        our_path = Path(ours_root) / "ENGINE" / "modules" / f"{name}.dll"
    return Target(
        name=name,
        ref_path=ref_path,
        our_path=our_path,
        map_path=inventory._map_path(name, Path(ours_root)),
        ref_dump=ref_dump,
        our_dump=_existing_child(our_dump_root, name),
        base_override=base if recovered else None,
        ref_set=ref_set,
    )


def all_targets(
    *,
    ref_root: Path = Path("ref"),
    ours_root: Path = DEFAULT_OURS,
    ref_dump_root: Path = Path("ref/rea/ida"),
    our_dump_root: Path = Path("ref/rea-ours/ida"),
    ref_set: str = "recovered",
) -> list[Target]:
    """Return the ref module set, resolved and deterministically sorted.

    ``ref/Modules/*.dll`` and ``ref/ENGINE.exe`` are discovered; the explicit
    registry fixes the spelling for ``ENGINE``, ``net`` and ``SEA_OPERATOR``
    so their non-standard paths (an ``.exe`` and the Debug map) resolve. Every
    discovered module yields a target: when a dump is missing,
    :func:`_fallback_target` supplies the conventional paths so ``--all`` can
    report the module as ``UNAVAILABLE`` instead of dropping it. Each module is
    resolved through ``resolve_target`` with the requested reference set, so
    the four 2019 modules appear once with the recovered originals by default.
    """
    inventory.validate_ref_set(ref_set)

    names: dict[str, str] = {}
    modules_dir = Path(ref_root) / "Modules"
    if modules_dir.is_dir():
        for child in modules_dir.iterdir():
            if child.is_file() and child.suffix.lower() == ".dll":
                names[child.stem.lower()] = child.stem

    root = Path(ref_root)
    if root.is_dir():
        for child in root.iterdir():
            if child.is_file() and child.name.lower() == "engine.exe":
                names.setdefault("engine", "ENGINE")
                break

    targets: list[Target] = []
    for stem in sorted(names.values(), key=str.casefold):
        name = _canonical_name(stem)
        try:
            target = resolve_target(
                name,
                ref_root=ref_root,
                ours_root=ours_root,
                ref_dump_root=ref_dump_root,
                our_dump_root=our_dump_root,
                ref_set=ref_set,
            )
        except SetupError:
            target = _fallback_target(
                name,
                ref_root=ref_root,
                ours_root=ours_root,
                ref_dump_root=ref_dump_root,
                our_dump_root=our_dump_root,
                ref_set=ref_set,
            )
        targets.append(target)
    targets.sort(key=lambda target: (target.name.casefold(), target.name))
    return targets


# ---------------------------------------------------------------------------
# Pairing equivalence


def _is_branch(mnemonic: str) -> bool:
    """True for instructions whose immediate operand is a code target."""
    lowered = mnemonic.lower()
    return (
        lowered == "call"
        or lowered.startswith("j")
        or lowered.startswith("loop")
    )


def _absolute_memory(insn: disasm.Insn, operand: disasm.Operand) -> bool:
    """True for a memory operand with neither base nor index register."""
    parts = disasm.instruction_shape(insn).split("|")
    position = operand.index + 1
    if position >= len(parts):
        return False
    form = parts[position]
    return form.startswith("mem:") and "b0i0" in form


def _zero(data: bytearray, offset: int, width: int = 4) -> None:
    start = max(0, offset)
    end = min(len(data), offset + width)
    if start < end:
        data[start:end] = b"\x00" * (end - start)


def _normalized_body(
    body: bytes,
    base: int,
    relocs: Iterable[int],
    insns: list[disasm.Insn],
) -> bytes:
    """A body with every address-bearing operand range neutralized.

    Both sides are normalized with their own evidence, so the hashes can only
    meet when the instruction forms and all non-address bytes match.
    """
    data = bytearray(body)
    for location in relocs:
        _zero(data, location - base)
    for insn in insns:
        for operand in insn.operands:
            if (
                operand.kind == "imm"
                and operand.imm_size in (1, 2, 4)
                and _is_branch(insn.mnemonic)
            ):
                _zero(
                    data,
                    insn.addr + operand.imm_offset - base,
                    operand.imm_size,
                )
            elif operand.kind == "mem" and operand.disp_size == 4:
                if _absolute_memory(insn, operand):
                    _zero(data, insn.addr + operand.disp_offset - base)
    return bytes(data)


def _equivalence_key(
    inv: inventory.Inventory,
    ref_relocs: dict[int, int],
    our_relocs: dict[int, int],
) -> Callable[[int, int], str]:
    """Build the masked/address-normalized key used for body sets."""
    cache: dict[tuple[int, int], str] = {}
    ref_locations = sorted(ref_relocs)
    our_locations = sorted(our_relocs)

    def locations_within(
        locations: list[int], base: int, size: int
    ) -> list[int]:
        start = bisect.bisect_left(locations, base)
        end = bisect.bisect_left(locations, base + size)
        return locations[start:end]

    def unique(ref_addr: int, our_addr: int) -> str:
        return f"pair:{ref_addr:X}:{our_addr:X}"

    def key(ref_addr: int, our_addr: int) -> str:
        pair = (ref_addr, our_addr)
        cached = cache.get(pair)
        if cached is not None:
            return cached

        ref_body = inv.ref_body.get(ref_addr)
        our_body = inv.our_body.get(our_addr)
        if ref_body is None or our_body is None:
            result = unique(ref_addr, our_addr)
        else:
            try:
                ref_insns = disasm.decode_body(ref_body, ref_addr)
                our_insns = disasm.decode_body(our_body, our_addr)
            except DecodeError:
                result = (
                    "body:" + hashlib.sha1(ref_body).hexdigest()
                    if ref_body == our_body
                    else unique(ref_addr, our_addr)
                )
            else:
                if (
                    disasm.pair_instructions(ref_insns, our_insns).first_mismatch
                    is not None
                ):
                    result = unique(ref_addr, our_addr)
                else:
                    ref_norm = _normalized_body(
                        ref_body,
                        ref_addr,
                        locations_within(
                            ref_locations, ref_addr, len(ref_body)
                        ),
                        ref_insns,
                    )
                    our_norm = _normalized_body(
                        our_body,
                        our_addr,
                        locations_within(
                            our_locations, our_addr, len(our_body)
                        ),
                        our_insns,
                    )
                    if ref_norm == our_norm:
                        result = (
                            "norm:" + hashlib.sha1(ref_norm).hexdigest()
                        )
                    else:
                        result = unique(ref_addr, our_addr)

        cache[pair] = result
        return result

    return key


def _pseudocode(dump_dir: Path, funcs: Iterable) -> dict[int, str]:
    """Load only the functions whose decompiler output is present."""
    result: dict[int, str] = {}
    for func in funcs:
        text = load_pseudocode(dump_dir, func.addr)
        if text:
            result[func.addr] = text
    return result


def _global_ranges(
    globals_by_addr: dict[int, datasig.Global],
) -> tuple[tuple[int, int], ...]:
    return tuple(
        sorted(
            {
                (obj.addr, obj.addr + obj.size)
                for obj in globals_by_addr.values()
                if obj.size > 0
            }
        )
    )


def _merged_ranges(
    ranges: Iterable[tuple[int, int]],
) -> tuple[tuple[int, int], ...]:
    """Sorted, disjoint intervals; touching and overlapping runs are joined."""
    merged: list[tuple[int, int]] = []
    for start, end in sorted(
        (start, end) for start, end in ranges if end > start
    ):
        if merged and start <= merged[-1][1]:
            merged[-1] = (merged[-1][0], max(merged[-1][1], end))
        else:
            merged.append((start, end))
    return tuple(merged)


def _all_data_ranges(
    globals_by_addr: dict[int, datasig.Global],
) -> tuple[tuple[int, int], ...]:
    """Proven data extents in every section, for jump-table containment.

    ``coverage.load_data_ranges`` deliberately clips to executable sections,
    which is correct for ``.text`` coverage but cannot prove a switch table in
    ``.rdata``/``.data``. Jump-table proof uses these merged all-section
    extents instead; the ``complete`` rule itself is unchanged.
    """
    return _merged_ranges(_global_ranges(globals_by_addr))


def _logical_key_ref(context: _Context, value: int) -> str | None:
    return f"ref:{value:X}" if value in context.ref_starts else None


def _logical_key_our(context: _Context, value: int) -> str | None:
    ref_addr = context.our_to_ref.get(value)
    return None if ref_addr is None else f"pair:{ref_addr:X}"


def _data_compare(
    context: _Context, ref_addr: int, our_addr: int
) -> tuple[str, str]:
    """Compare two data objects by address-free content signature.

    Returns ``(status, detail)`` with ``status`` one of:

    - ``same`` - the content is equal. This includes the design's exception:
      an unproven window (``bytes:open``/``bytes:cap``) whose two sides have
      the same length and content counts as equal, at any depth;
    - ``differs`` - the content differs and the whole compared tree is proven;
    - ``unproven`` - the trees are not equal and at least one nested ref, cycle
      or boundary is unproven; content equality is not established;
    - ``unresolved`` - at least one target is not a mapped object.

    ``masks`` must not treat ``unproven``/``unresolved`` as a demonstrated
    target mismatch.

    This is the direct rule: it never sees a witness patch target, because a
    direct mask was never witness-proven. W5's staticness witness therefore
    lives in :func:`_witness_data_compare`, which receives the mask's patch VA;
    this rule is unchanged.

    The outcome is cached per run by ``(ref_addr, our_addr)``.  Both sides'
    signatures are already cached by address, so a repeat was cheap but not
    free; under the N² candidate enumeration of a body-set class the same
    object pair is reached from many function pairs, and the cache also keeps
    the *decision* (which is a pure function of the two signatures) stable.
    """
    cache_key = (ref_addr, our_addr)
    cached = context.data_compare_cache.get(cache_key)
    if cached is not None:
        return cached

    ref_sig = context.ref_signature_cache.get(ref_addr)
    if ref_sig is None:
        ref_sig = datasig.signature(
            context.inventory.ref_image,
            ref_addr,
            globals_by_addr=context.ref_globals,
            pair_key=lambda value: _logical_key_ref(context, value),
            pointer_proof=context.ref_pointer_proof,
            depth=config.MAX_DATA_DEPTH,
            max_window=config.MAX_DATA_WINDOW,
            memo=context.ref_signature_memo,
        )
        context.ref_signature_cache[ref_addr] = ref_sig

    our_sig = context.our_signature_cache.get(our_addr)
    if our_sig is None:
        our_sig = datasig.signature(
            context.inventory.our_image,
            our_addr,
            globals_by_addr=context.our_globals,
            pair_key=lambda value: _logical_key_our(context, value),
            pointer_proof=context.our_pointer_proof,
            depth=config.MAX_DATA_DEPTH,
            max_window=config.MAX_DATA_WINDOW,
            memo=context.our_signature_memo,
        )
        context.our_signature_cache[our_addr] = our_sig

    if ref_sig.kind == "empty" or our_sig.kind == "empty":
        result = ("unresolved", "")
    # Equal content is equal evidence, including the design's same-length,
    # same-content unproven-window exception at any depth. An unmapped pointer
    # word is kept as raw bytes, so two different values cannot collapse here.
    elif datasig.same_content(ref_sig, our_sig):
        result = ("same", ref_sig.digest[:16])
    # An unequal tree with an unresolved nested pointer is unproven, not a
    # demonstrated difference.
    elif ref_sig.nested_unresolved or our_sig.nested_unresolved:
        result = ("unproven", "nested pointer unresolved")
    elif ref_sig.nested_unproven or our_sig.nested_unproven:
        result = ("unproven", "nested ref unproven")
    # Different proven extents (or a string/bytes classification mismatch) are
    # metadata asymmetry, not proof that the content differs.
    elif ref_sig.kind != our_sig.kind or ref_sig.size != our_sig.size:
        result = (
            "unproven",
            f"{ref_sig.kind}/{ref_sig.size} vs {our_sig.kind}/{our_sig.size}",
        )
    elif ref_sig.kind in ("bytes", "string"):
        result = ("differs", "")
    else:
        # An unproven window cannot prove that its content differs.
        result = ("unproven", f"unproven {ref_sig.kind} content differs")
    context.data_compare_cache[cache_key] = result
    return result


def _witness_extent(
    context: _Context, our_addr: int
) -> tuple[int, str] | None:
    """The our-side dump's known object extent at *our_addr*, or ``None``.

    The strict ``S`` rule of ``docs/dmc2019-witness.md`` 1.3 uses the our-side
    dump as the extent authority: the recovered image's own globals are
    sparse, so a witness-proven data operand can still be compared over the
    extent our build declares.
    """
    exact = context.our_globals.get(our_addr)
    if exact is None or exact.size <= 0:
        return None
    return exact.size, exact.kind


def _witness_data_compare(
    context: _Context,
    ref_addr: int,
    our_addr: int,
    access_size: int,
    patch_va: int = 0,
) -> tuple[str, str]:
    """Compare a witness-proven data operand: strict ``S``, staticness, window.

    The strict ``S`` comparison runs first and is authoritative:

    * ``differs`` - a proven unequal full extent always stays ``differs``; the
      staticness witness must never narrow or override it;
    * ``same`` - the object is equal. The static witness may only *relabel* the
      mask (``same-static``) when the target dword is also static, never turn it
      into a difference;
    * ``unproven`` - the staticness witness may answer. If the recovered dword
      at *ref_addr* equals the patch's file dword at *patch_va*, the recovered
      value is compile-time static and our dword must reproduce it (see
      :func:`_witness_static_compare`): equal -> ``same-static``, unequal ->
      ``static-differs``. Otherwise the window below applies.

    The patch target is a classifier only; the compared values are always
    recovered vs our.

    This rule is deliberately narrower than :func:`_data_compare`: its
    same-length unproven-window exception for the object's own extent is not
    the "full known extent" the witness rule requires.

    When the extent comparison cannot be proven, the static witness abstains
    and the accepted 2019 access-window amendment (:data:`config.ACCESS_WINDOW`)
    is on, fall back to the bytes the instruction actually accesses at the
    target: ``access_size`` bytes on each side. A zero/negative ``access_size``
    means the window is not offered (a table-like target whose entries did not
    pair); an unknown positive width is missing evidence. Equal bytes return
    ``same-window``; unequal bytes return ``window-differs``. An unmapped side
    returns ``unproven`` and never a match. The window proves the accessed
    value only and never reads patch content.
    """
    status, detail = _witness_extent_compare(context, ref_addr, our_addr)
    if status == "differs":
        # A proven unequal full extent is decisive. The static dword only
        # answers when the extent cannot, so it must not pre-empt this.
        return status, detail
    static = _witness_static_compare(
        context, ref_addr, our_addr, access_size, patch_va
    )
    if status == "same":
        # The extent is equal; a static dword may relabel the evidence but a
        # (pointer-driven) differing dword must not override proven equality.
        if static is not None and static[0] == "same-static":
            return static
        return status, detail
    if static is not None:
        return static
    if not config.ACCESS_WINDOW or access_size <= 0:
        return status, detail
    return _access_window_compare(context, ref_addr, our_addr, access_size)


#: The access widths that fit entirely inside the dword the staticness witness
#: proves. A wider access is left to the extent/window rules: one static dword
#: would not prove the bytes beyond it.
_STATIC_WIDTHS = (1, 2, 4)


def _witness_static_compare(
    context: _Context,
    ref_addr: int,
    our_addr: int,
    access_size: int,
    patch_va: int,
) -> tuple[str, str] | None:
    """W5: prove the target value static (``recovered == patch``) and compare.

    ``patch_va`` is the patch-side target of the same operand field, carried by
    the witness proof through the mask. When the recovered dword equals the
    patch's *file* dword there, the recovered value is the compile-time
    initializer rather than runtime-mutated state, so our build must reproduce
    it: an equal our-side dword is ``same-static``; an unequal one is
    ``static-differs``, a proven data gap. The caller runs the strict extent
    comparison first, so this helper answers only where that extent is equal
    (relabel) or unproven; it never overrides a proven unequal full extent.
    Unequal dwords prove a difference at any width; equal dwords verify only an
    access of up to four bytes.

    ``None`` is an abstention: no witness, no patch target (a table-like run
    whose entries did not pair), an executable target (code bytes are not a
    data initializer and are already compared as code), an address-valued
    dword (a pointer moves with the layout; the data-pointer rule compares its
    object), an unreadable patch/recovered/our dword, ``recovered != patch``
    (a runtime value the existing rules must judge), an unknown width, or a
    wider access. The patch dword is never compared with ours and never
    supplies a compared byte.
    """
    if not config.STATIC_WITNESS or patch_va <= 0 or context.witness is None:
        return None
    if access_size <= 0:
        return None
    # Data only: a code target holds instruction bytes (or code-embedded
    # tables), not a data initializer. The statement is true only where the
    # field names a data object.
    if (
        context.witness.executable(patch_va)
        or witness.in_executable_section(
            context.inventory.ref_image, ref_addr
        )
        or witness.in_executable_section(
            context.inventory.our_image, our_addr
        )
    ):
        return None
    patch_value = context.witness.dword(patch_va)
    if patch_value is None:
        return None
    ref_value = _first_word(context.inventory.ref_image, ref_addr)
    if ref_value is None or ref_value != patch_value:
        return None
    our_value = _first_word(context.inventory.our_image, our_addr)
    if our_value is None:
        return None
    if our_value != ref_value:
        # An in-image address is a pointer, not a scalar initializer: its file
        # value moves with the layout, and the existing data-pointer rule
        # compares what it names. Deferring keeps a layout shift from being
        # recorded as a missing static initializer.
        if masks._mapped(
            context.inventory.ref_image, ref_value
        ) or masks._mapped(context.inventory.our_image, our_value):
            return None
        return (
            "static-differs",
            f"ref=patch 0x{ref_value:08X} our 0x{our_value:08X}",
        )
    if access_size not in _STATIC_WIDTHS:
        # The recovered value is static, but the instruction reads more than
        # the proved dword; leave it to the extent/window rules.
        return None
    return "same-static", f"0x{ref_value:08X}"


#: The operand widths the x86 forms in this toolchain access. ``operand.size``
#: is capstone's access width, not the encoded field width.
_ACCESS_WIDTHS = (1, 2, 4, 8, 10, 16)


def _read_access_bytes(image, addr: int, width: int) -> bytes | None:
    """Read *width* bytes at an absolute VA, or ``None`` when not mapped."""
    offset = compare._rva_to_offset(image, addr - image.image_base)
    if offset is None or width <= 0 or offset + width > len(image.data):
        return None
    return image.data[offset:offset + width]


def _access_window_compare(
    context: _Context, ref_addr: int, our_addr: int, access_size: int
) -> tuple[str, str]:
    """Rule ``W``: compare the bytes the instruction accesses at the target.

    Both sides must be mapped for the full width. Unknown widths (anything
    outside ``_ACCESS_WIDTHS``) are missing evidence, never an assumed 4 bytes.
    The comparison reads only the recovered and our images.
    """
    if access_size not in _ACCESS_WIDTHS:
        return "unproven", "access width unknown"
    ref_bytes = _read_access_bytes(
        context.inventory.ref_image, ref_addr, access_size
    )
    our_bytes = _read_access_bytes(
        context.inventory.our_image, our_addr, access_size
    )
    if ref_bytes is None or our_bytes is None:
        return "unproven", "access window unmapped"
    if ref_bytes == our_bytes:
        return "same-window", f"{access_size}B"
    return "window-differs", f"{access_size}B"


def _witness_extent_compare(
    context: _Context, ref_addr: int, our_addr: int
) -> tuple[str, str]:
    """The strict ``S`` comparison over the our-side dump's known extent.

    The our-side dump is the extent authority: the recovered image's own
    globals are sparse, so a witness-proven data operand can still be compared
    over the extent our build declares. ``same`` requires that extent to be
    proven on both sides; ``unproven`` is any state where it cannot be.
    """
    known = _witness_extent(context, our_addr)
    if known is None:
        return "unproven", "no known our-side extent"
    extent, hint = known
    ref_global = context.ref_globals.get(ref_addr)
    if ref_global is not None and ref_global.size > 0 and (
        ref_global.size != extent
    ):
        return (
            "unproven",
            f"extent mismatch ref {ref_global.size} vs our {extent}",
        )

    key = (ref_addr, extent, hint)
    ref_sig = context.witness_ref_cache.get(key)
    if ref_sig is None:
        # A synthetic global gives the recovered read exactly the our-side
        # extent without changing datasig's object-location rules.
        globals_map = dict(context.ref_globals)
        globals_map[ref_addr] = datasig.Global(ref_addr, extent, "", hint)
        ref_sig = datasig.signature(
            context.inventory.ref_image,
            ref_addr,
            globals_by_addr=globals_map,
            pair_key=lambda value: _logical_key_ref(context, value),
            pointer_proof=context.ref_pointer_proof,
            depth=config.MAX_DATA_DEPTH,
            max_window=config.MAX_DATA_WINDOW,
            memo=context.witness_ref_memo,
        )
        context.witness_ref_cache[key] = ref_sig

    our_sig = context.witness_our_cache.get(key)
    if our_sig is None:
        our_sig = datasig.signature(
            context.inventory.our_image,
            our_addr,
            globals_by_addr=context.our_globals,
            pair_key=lambda value: _logical_key_our(context, value),
            pointer_proof=context.our_pointer_proof,
            depth=config.MAX_DATA_DEPTH,
            max_window=config.MAX_DATA_WINDOW,
            memo=context.witness_our_memo,
        )
        context.witness_our_cache[key] = our_sig

    # The top-level extent must be proven; a nested pointer that is equal is
    # still the design's data-pointer class of S, not an access-window guess.
    if ref_sig.kind not in ("bytes", "string") or our_sig.kind not in (
        "bytes",
        "string",
    ):
        return "unproven", "full extent unproven"
    if datasig.same_content(ref_sig, our_sig):
        return "same", f"{ref_sig.digest[:16]} extent {extent}"
    if ref_sig.nested_unresolved or our_sig.nested_unresolved:
        return "unproven", "nested pointer unresolved"
    if ref_sig.nested_unproven or our_sig.nested_unproven:
        return "unproven", "nested ref unproven"
    if ref_sig.kind != our_sig.kind or ref_sig.size != our_sig.size:
        return (
            "unproven",
            f"{ref_sig.kind}/{ref_sig.size} vs {our_sig.kind}/{our_sig.size}",
        )
    return "differs", ""


def _jump_key_ref(value: int) -> str:
    return f"ref:{value:X}"


def _jump_key_our(context: _Context, value: int) -> str | None:
    mapped = context.our_to_ref.get(value)
    return None if mapped is None else f"ref:{mapped:X}"


def _function_ranges(funcs: Iterable) -> tuple[tuple[int, int], ...]:
    return tuple(sorted((func.addr, func.addr + func.size) for func in funcs))


def _ref_target_key(context: _Context):
    """Resolve a ref code address to a logical target (start or interior)."""
    starts = context.ref_starts
    ranges = _function_ranges(context.inventory.ref)

    def key(value: int) -> str | None:
        if value in starts:
            return f"ref:{value:X}"
        for start, end in ranges:
            if start > value:
                break
            if start <= value < end:
                return f"local:{start:X}:{value - start:X}"
        return None

    return key


def _our_target_key(context: _Context):
    """Resolve an our code address through the pairing, interior offsets too."""
    starts = context.our_starts
    ranges = _function_ranges(context.inventory.our)

    def key(value: int) -> str | None:
        if value in starts:
            ref_addr = context.our_to_ref.get(value)
            return None if ref_addr is None else f"ref:{ref_addr:X}"
        for start, end in ranges:
            if start > value:
                break
            if start <= value < end:
                ref_addr = context.our_to_ref.get(start)
                if ref_addr is None:
                    return None
                return f"local:{ref_addr:X}:{value - start:X}"
        return None

    return key


def _in_ranges(value: int, ranges) -> bool:
    return any(start <= value < end for start, end in ranges)


def _first_word(image, addr: int) -> int | None:
    """Read the first 4-byte word at an absolute VA, or ``None`` if unmapped."""
    offset = compare._rva_to_offset(image, addr - image.image_base)
    if offset is None or offset + 4 > len(image.data):
        return None
    return struct.unpack_from("<I", image.data, offset)[0]


def _jump_table_compare(
    context: _Context, ref_table: int, our_table: int
) -> tuple[bool, str]:
    """Compare two indexed table bases by logical entry lists.

    A base that no classified data range covers has no provable extent; it is
    reported incomplete without scanning, which keeps the row uncertain and
    avoids an unbounded table walk for ordinary array indexing.

    An indexed operand whose first word is not a code target on either side is
    an ordinary data array, not a switch table: it is reported
    ``not-a-table`` and left to the byte comparison instead of producing a
    false uncertain mask.
    """
    if not _in_ranges(ref_table, context.ref_jump_ranges) or not _in_ranges(
        our_table, context.our_jump_ranges
    ):
        return False, "incomplete: table base unclassified"

    ref_first = _first_word(context.inventory.ref_image, ref_table)
    our_first = _first_word(context.inventory.our_image, our_table)
    if ref_first is None or our_first is None:
        return False, "incomplete: table base unmapped"
    ref_key = _ref_target_key(context)(ref_first)
    our_key = _our_target_key(context)(our_first)
    if ref_key is None and our_key is None:
        return False, "not-a-table: first entry is not a code target"

    ref_entries, ref_complete = datasig.jump_table(
        context.inventory.ref_image,
        ref_table,
        max_entries=config.MAX_JUMP_TABLE,
        function_starts=context.ref_starts,
        pair_key=_jump_key_ref,
        data_ranges=list(context.ref_jump_ranges),
        target_key=_ref_target_key(context),
    )
    our_entries, our_complete = datasig.jump_table(
        context.inventory.our_image,
        our_table,
        max_entries=config.MAX_JUMP_TABLE,
        function_starts=context.our_starts,
        pair_key=lambda value: _jump_key_our(context, value),
        data_ranges=list(context.our_jump_ranges),
        target_key=_our_target_key(context),
    )

    if not ref_complete or not our_complete:
        side = "ref" if not ref_complete else "our"
        return (
            False,
            f"incomplete: {side} extent unproven "
            f"(ref entries={len(ref_entries)}, our entries={len(our_entries)})",
        )
    if ref_entries == our_entries:
        return True, f"entries={len(ref_entries)}"

    limit = min(len(ref_entries), len(our_entries))
    first = next(
        (
            index
            for index in range(limit)
            if ref_entries[index] != our_entries[index]
        ),
        limit,
    )
    ref_value = ref_entries[first] if first < len(ref_entries) else "<end>"
    our_value = our_entries[first] if first < len(our_entries) else "<end>"
    return False, f"mismatch: entry {first} {ref_value} vs {our_value}"


def _witness_table_compare(
    context: _Context, ref_table: int, our_table: int
) -> tuple[bool, str]:
    """W3: prove a witness-identified data pointer table entry by entry.

    The recovered operand points at a run of in-image dwords and the witness
    proves the patch operand at the same body offset is address-bearing. The
    table is proven when every compared entry is an in-image code address on
    both sides and entry *i*'s logical target (function start or interior
    offset) is the same through the existing pairing map. The scan stops at the
    first word that is not a code address; both sides must stop together and
    after at least two entries, so a one-sided end, a single word, a
    disagreement or the entry cap is an abstention, never a mask.

    Only the recovered and our images are read. The patch contributes the
    address-bearing proof, not the entries.
    """
    ref_key = _ref_target_key(context)
    our_key = _our_target_key(context)
    ref_image = context.inventory.ref_image
    our_image = context.inventory.our_image
    limit = config.MAX_JUMP_TABLE

    count = 0
    while count < limit:
        ref_word = _first_word(ref_image, ref_table + 4 * count)
        our_word = _first_word(our_image, our_table + 4 * count)
        if ref_word is None or our_word is None:
            return False, f"ambiguous: entry {count} is not mapped"
        ref_target = ref_key(ref_word)
        our_target = our_key(our_word)
        if ref_target is None or our_target is None:
            if ref_target is not None or our_target is not None:
                return False, f"ambiguous: entry {count} ends one side only"
            if count < 2:
                return False, "not-a-table: fewer than two paired entries"
            return True, f"table entries={count} paired"
        if ref_target != our_target:
            return (
                False,
                f"mismatch: entry {count} {ref_target} vs {our_target}",
            )
        count += 1
    return False, f"ambiguous: table exceeds {limit} entries"


# ---------------------------------------------------------------------------
# Rows


def _witness_name(mask: masks.Mask) -> str:
    """The import/data name a witness mask carries, if any."""
    for target in (mask.our_target, mask.ref_target):
        if target is not None and target.name:
            return target.name
    return ""


def _witness_label(mask: masks.Mask) -> str:
    """The report label for a witness mask's evidence class."""
    return mask.label or mask.kind


def _witness_summary(
    items: Iterable[masks.Mask],
    problems: Iterable[masks.MaskProblem] = (),
) -> str:
    """Machine-readable witness count, e.g. ``data-window:1`` or
    ``iat:1;data-sig:1``.

    ``data-sig`` (full proven extent), ``data-window`` (accessed-width bytes),
    ``data-table`` (W3 entries) and ``static-witness`` (W5 static value) are
    distinct labels, so a window-proven row can never be read as a full-extent
    one. A labelled witness problem contributes its own count; only
    ``static-mismatch`` is labelled today, so an ordinary problem adds nothing.
    """
    counts: dict[str, int] = {}
    for mask in items:
        label = _witness_label(mask)
        counts[label] = counts.get(label, 0) + 1
    for problem in problems:
        if problem.label:
            counts[problem.label] = counts.get(problem.label, 0) + 1
    return ";".join(f"{label}:{counts[label]}" for label in sorted(counts))


def _witness_line(mask: masks.Mask) -> str:
    """One human-readable witness-mask entry for the module report."""
    name = _witness_name(mask)
    label = f"0x{mask.ref_off:X} {_witness_label(mask)}"
    if name:
        label += f" {name}"
    return f"{label} ({mask.evidence})"


def _witness_problem_line(problem: masks.MaskProblem) -> str:
    """One human-readable evidence line for a labelled witness problem."""
    offset = (
        f"0x{problem.ref_off:X}" if problem.ref_off is not None else "-"
    )
    return f"{offset} {problem.label} ({problem.note})"


def _witness_detail(mask: masks.Mask) -> dict:
    return {
        "off": mask.ref_off,
        "kind": mask.kind,
        "label": _witness_label(mask),
        "name": _witness_name(mask),
        "evidence": mask.evidence,
        "patch_va": mask.patch_va,
    }


def _row_detail(row: report.FunctionRow) -> dict:
    return {
        "ref_addr": row.ref_addr,
        "ref_name": row.ref_name,
        "ref_size": row.ref_size,
        "our_addr": row.our_addr,
        "our_name": row.our_name,
        "our_size": row.our_size,
        "status": row.status,
        "pair_by": row.pair_by,
        "pair_score": row.pair_score,
        "first_diff_ref": row.first_diff_ref,
        "first_diff_off": row.first_diff_off,
        "first_diff_our": row.first_diff_our,
        "first_diff_kind": row.first_diff_kind,
        "masks": row.masks,
        "witness": row.witness,
        "witness_evidence": list(row.witness_evidence),
        "uncertain": list(row.uncertain),
        "note": row.note,
        "derived": row.derived,
        "derived_note": row.derived_note,
    }


def _target_detail(target: masks.Target | None) -> dict | None:
    if target is None:
        return None
    return {
        "kind": target.kind,
        "addr": target.addr,
        "name": target.name,
        "pair_addr": target.pair_addr,
        "digest": target.digest,
    }


def _mask_detail(mask: masks.Mask) -> dict:
    return {
        "ref_off": mask.ref_off,
        "our_off": mask.our_off,
        "width": mask.width,
        "kind": mask.kind,
        "label": _witness_label(mask),
        "confidence": mask.confidence,
        "origin": mask.origin,
        "evidence": mask.evidence,
        "patch_va": mask.patch_va,
        "ref_target": _target_detail(mask.ref_target),
        "our_target": _target_detail(mask.our_target),
    }


def _problem_detail(problem: masks.MaskProblem) -> dict:
    return {
        "ref_off": problem.ref_off,
        "our_off": problem.our_off,
        "kind": problem.kind,
        "note": problem.note,
        "proven": problem.proven,
        "label": problem.label,
    }


def _detail(row: report.FunctionRow, **extra: object) -> dict:
    result = _row_detail(row)
    result.setdefault("witness_masks", [])
    result.update(extra)
    return result


def _our_name(func: order.OurFunc) -> str:
    return func.names[0] if func.names else ""


def _body_problem(ref_body: bytes | None, our_body: bytes | None) -> str | None:
    """Explain a missing or zero-length body; ``None`` when both are usable."""
    problems: list[str] = []
    if ref_body is None:
        problems.append("ref body is missing")
    elif len(ref_body) == 0:
        problems.append("ref body is empty")
    if our_body is None:
        problems.append("our body is missing")
    elif len(our_body) == 0:
        problems.append("our body is empty")
    return "; ".join(problems) if problems else None


def _invalid_body(
    ref_func: order.RefFunc,
    our_func: order.OurFunc,
    by: str,
    score: int,
    note: str,
) -> tuple[report.FunctionRow, dict]:
    """A DIFF row for a pair whose body cannot be a real function body."""
    row = report.FunctionRow(
        ref_addr=ref_func.addr,
        ref_name=ref_func.name,
        ref_size=ref_func.size,
        our_addr=our_func.addr,
        our_name=_our_name(our_func),
        our_size=our_func.size,
        status="DIFF",
        pair_by=by,
        pair_score=score,
        first_diff_ref=ref_func.addr,
        first_diff_off=0,
        first_diff_our=our_func.addr,
        first_diff_kind="body",
        masks=0,
        uncertain=(),
        note=note,
    )
    return row, _detail(
        row, masks_detail=[], problems=[], pseudo_equal=None, boundary=None
    )


def _decode_failure(
    ref_func: order.RefFunc,
    our_func: order.OurFunc,
    by: str,
    score: int,
    side: str,
    exc: DecodeError,
) -> tuple[report.FunctionRow, dict]:
    offset = exc.args[0] if exc.args and isinstance(exc.args[0], int) else None
    ref_diff = None if offset is None else ref_func.addr + offset
    our_diff = None if offset is None else our_func.addr + offset
    note = f"{side} body cannot be decoded"
    if offset is not None:
        note += f" at offset 0x{offset:X}"
    row = report.FunctionRow(
        ref_addr=ref_func.addr,
        ref_name=ref_func.name,
        ref_size=ref_func.size,
        our_addr=our_func.addr,
        our_name=_our_name(our_func),
        our_size=our_func.size,
        status="DIFF",
        pair_by=by,
        pair_score=score,
        first_diff_ref=ref_diff,
        first_diff_off=offset,
        first_diff_our=our_diff,
        first_diff_kind="decode",
        masks=0,
        uncertain=(),
        note=note,
    )
    return row, _detail(
        row, masks_detail=[], problems=[], pseudo_equal=None, boundary=None
    )


def _ranges_within(
    ranges: Iterable[tuple[int, int]], start: int, size: int
) -> list[tuple[int, int]]:
    """Clip data intervals to one function body (absolute addresses)."""
    end = start + size
    clipped: list[tuple[int, int]] = []
    for range_start, range_end in ranges:
        left = max(range_start, start)
        right = min(range_end, end)
        if right > left:
            clipped.append((left, right))
    return clipped


def _evaluate_pair(
    context: _Context,
    ref_func: order.RefFunc,
    our_func: order.OurFunc,
    by: str,
    score: int,
) -> tuple[report.FunctionRow, dict]:
    ref_body = context.inventory.ref_body.get(ref_func.addr)
    our_body = context.inventory.our_body.get(our_func.addr)
    body_problem = _body_problem(ref_body, our_body)
    if body_problem is not None:
        return _invalid_body(ref_func, our_func, by, score, body_problem)
    assert ref_body is not None and our_body is not None
    ref_size = len(ref_body)
    our_size = len(our_body)

    boundary: str | None = None
    if ref_size < our_size:
        boundary = (
            f"boundary-merge: ref 0x{ref_func.addr:08X}+0x{ref_size:X} "
            f"inside our 0x{our_func.addr:08X}+0x{our_size:X}"
        )
    elif ref_size > our_size:
        boundary = (
            f"boundary-split: our 0x{our_func.addr:08X}+0x{our_size:X} "
            f"inside ref 0x{ref_func.addr:08X}+0x{ref_size:X}"
        )

    if boundary is not None:
        build = masks.MaskBuild((), ())
        pseudo: bool | None = None
        result = verdict.verdict_for(
            ref_addr=ref_func.addr,
            our_addr=our_func.addr,
            ref_body=ref_body,
            our_body=our_body,
            ref_insns=[],
            our_insns=[],
            mask_build=build,
            pseudo_equal=pseudo,
            boundary=boundary,
        )
    else:
        try:
            ref_insns = disasm.decode_body(
                ref_body,
                ref_func.addr,
                _ranges_within(
                    context.ref_jump_ranges, ref_func.addr, ref_size
                ),
            )
        except DecodeError as exc:
            return _decode_failure(ref_func, our_func, by, score, "ref", exc)
        try:
            our_insns = disasm.decode_body(
                our_body,
                our_func.addr,
                _ranges_within(
                    context.our_jump_ranges, our_func.addr, our_size
                ),
            )
        except DecodeError as exc:
            return _decode_failure(ref_func, our_func, by, score, "our", exc)

        # The witness index is built from gapless patch bodies, so a ref body
        # whose mask decode skipped an inline data range needs a gapless
        # decode for identity. Pairing still uses ``ref_insns``.
        witness_ref_insns = ref_insns
        if context.witness is not None and _ranges_within(
            context.ref_jump_ranges, ref_func.addr, ref_size
        ):
            try:
                witness_ref_insns = disasm.decode_body(
                    ref_body, ref_func.addr
                )
            except DecodeError:
                witness_ref_insns = ref_insns

        def witness_compare(ref_addr, our_addr, access_size, patch_va):
            return _witness_data_compare(
                context, ref_addr, our_addr, access_size, patch_va
            )

        build = masks.build_masks(
            ref_insns,
            our_insns,
            ref_relocs=context.ref_relocs,
            our_relocs=context.our_relocs,
            ref_imports=context.ref_imports,
            our_imports=context.our_imports,
            ref_base=context.inventory.ref_image.image_base,
            our_base=context.inventory.our_image.image_base,
            ref_func_starts=context.ref_starts,
            our_func_starts=context.our_starts,
            our_to_ref=context.our_to_ref,
            data_compare=lambda ref_addr, our_addr: _data_compare(
                context, ref_addr, our_addr
            ),
            ref_ranges=context.ref_ranges,
            our_ranges=context.our_ranges,
            ref_body_addr=ref_func.addr,
            our_body_addr=our_func.addr,
            ref_body_size=ref_size,
            our_body_size=our_size,
            jump_table_compare=lambda ref_table, our_table: _jump_table_compare(
                context, ref_table, our_table
            ),
            witness=context.witness,
            ref_body=ref_body,
            witness_ref_insns=witness_ref_insns,
            witness_data_compare=witness_compare,
            witness_table_compare=lambda ref_table, our_table: (
                _witness_table_compare(context, ref_table, our_table)
            ),
        )
        ref_text = context.ref_pseudo.get(ref_func.addr)
        our_text = context.our_pseudo.get(our_func.addr)
        pseudo = (
            None
            if ref_text is None or our_text is None
            else pseudonorm.pseudo_equal(ref_text, our_text)
        )
        result = verdict.verdict_for(
            ref_addr=ref_func.addr,
            our_addr=our_func.addr,
            ref_body=ref_body,
            our_body=our_body,
            ref_insns=ref_insns,
            our_insns=our_insns,
            mask_build=build,
            pseudo_equal=pseudo,
        )

    row = report.FunctionRow(
        ref_addr=ref_func.addr,
        ref_name=ref_func.name,
        ref_size=ref_func.size,
        our_addr=our_func.addr,
        our_name=_our_name(our_func),
        our_size=our_func.size,
        status=result.status,
        pair_by=by,
        pair_score=score,
        first_diff_ref=result.first_diff_ref,
        first_diff_off=result.first_diff_off,
        first_diff_our=result.first_diff_our,
        first_diff_kind=result.first_diff_kind,
        masks=len(result.masks),
        witness=_witness_summary(
            (mask for mask in result.masks if mask.origin == "witness"),
            (
                problem
                for problem in build.problems
                if problem.label
            ),
        ),
        witness_evidence=tuple(
            [
                _witness_line(mask)
                for mask in result.masks
                if mask.origin == "witness"
            ]
            + [
                _witness_problem_line(problem)
                for problem in build.problems
                if problem.label
            ]
        ),
        uncertain=result.uncertain,
        note=result.note,
    )
    return row, _detail(
        row,
        masks_detail=[_mask_detail(mask) for mask in result.masks],
        witness_masks=[
            _witness_detail(mask)
            for mask in result.masks
            if mask.origin == "witness"
        ],
        problems=[_problem_detail(problem) for problem in build.problems],
        pseudo_equal=pseudo,
        boundary=boundary,
    )


def _unpaired(ref_func: order.RefFunc) -> tuple[report.FunctionRow, dict]:
    row = report.FunctionRow(
        ref_addr=ref_func.addr,
        ref_name=ref_func.name,
        ref_size=ref_func.size,
        our_addr=None,
        our_name="",
        our_size=None,
        status="DIFF",
        pair_by="",
        pair_score=0,
        first_diff_ref=None,
        first_diff_off=None,
        first_diff_our=None,
        first_diff_kind="unpaired",
        masks=0,
        uncertain=(),
        note="no single counterpart",
    )
    return row, _detail(
        row, masks_detail=[], problems=[], pseudo_equal=None, boundary=None
    )


def _ambiguous(
    ref_func: order.RefFunc, found: pairing.Pairing
) -> tuple[report.FunctionRow, dict]:
    candidates = found.candidates.get(ref_func.addr, ())
    note = "candidates " + ", ".join(
        f"0x{candidate.our_addr:08X}" for candidate in candidates
    )
    if not candidates:
        note = "no single counterpart"
    row = report.FunctionRow(
        ref_addr=ref_func.addr,
        ref_name=ref_func.name,
        ref_size=ref_func.size,
        our_addr=None,
        our_name="",
        our_size=None,
        status="AMBIGUOUS",
        pair_by="",
        pair_score=0,
        first_diff_ref=None,
        first_diff_off=None,
        first_diff_our=None,
        first_diff_kind="ambiguous",
        masks=0,
        uncertain=(),
        note=note,
    )
    return row, _detail(
        row, masks_detail=[], problems=[], pseudo_equal=None, boundary=None
    )


# ---------------------------------------------------------------------------
# Coverage and relocation evidence


def _has_executable(image) -> bool:
    """True when the PE marks a section executable, or a ``.text`` exists."""
    raw_sections = getattr(getattr(image, "pe", None), "sections", None)
    if raw_sections:
        if any(
            int(getattr(section, "Characteristics", 0)) & _EXECUTE
            for section in raw_sections
        ):
            return True
    return any(section.name == ".text" for section in image.sections)


def _reloc_coverage(ref: str, our: str) -> str:
    return min((ref, our), key=lambda value: _RELOC_RANK.get(value, 3))


def _closed(
    rows: tuple[report.FunctionRow, ...] | list[report.FunctionRow],
    uncertain: int,
    gaps: list[coverage.CoverageGap],
    extras: tuple[int, ...],
    accepted_extras: set[int],
    ref_count: int,
) -> bool:
    """The module is closed only with real, fully accepted work."""
    return (
        ref_count > 0
        and bool(rows)
        and all(row.status == "EXACT" for row in rows)
        and uncertain == 0
        and not gaps
        and all(address in accepted_extras for address in extras)
    )


# ---------------------------------------------------------------------------
# Module run


def _image_info(image) -> dict:
    return {
        "path": str(image.path),
        "sha256": hashlib.sha256(image.data).hexdigest(),
        "image_base": image.image_base,
    }


def _write_cache(
    target: Target,
    context: _Context,
    result: report.ModuleResult,
    details: dict[int, dict],
    found: pairing.Pairing,
    pairs: dict[int, int],
    accepted_extras: set[int],
    ref_coverage: str,
    our_coverage: str,
    out_dir: Path,
    cache_key_v2: str,
) -> Path:
    cache_dir = Path(out_dir) / ".cache"
    cache_dir.mkdir(parents=True, exist_ok=True)
    ref_info = _image_info(context.inventory.ref_image)
    our_info = _image_info(context.inventory.our_image)
    patch = context.witness
    patch_sha = "" if patch is None else patch.patch_sha256
    witness_masks: list[dict] = []
    for ref_addr in sorted(details):
        for item in details[ref_addr].get("witness_masks", ()):
            witness_masks.append({"row": ref_addr, **item})
    document = {
        "schema": cache.SCHEMA,
        "module": target.name,
        "tool_version": TOOL_VERSION,
        # Level-1 reuse key: computed once at the start of the run, so the rows
        # stored here always belong to the inputs the key names.
        "cache_key_v2": cache_key_v2,
        # The older key is kept so a reader of an older cache can still tell
        # which inputs it was written for.
        "cache_key": "|".join(
            (
                TOOL_VERSION,
                ref_info["sha256"],
                our_info["sha256"],
                patch_sha,
            )
        ),
        "ref_set": target.ref_set,
        "ref": ref_info,
        "our": our_info,
        "map": None if target.map_path is None else str(target.map_path),
        "ref_reloc_coverage": ref_coverage,
        "our_reloc_coverage": our_coverage,
        "reloc_coverage": result.reloc_coverage,
        "relocation_warnings": list(masks.RELOCATION_WARNINGS),
        "witness": {
            "patch_sha256": patch_sha,
            "identical_bodies": 0 if patch is None else patch.indexed,
            "masks": witness_masks,
        },
        "closed": result.closed,
        "ref_count": result.ref_count,
        "rows": [_row_detail(row) for row in result.rows],
        "extras": list(result.extras),
        "accepted_extras": sorted(accepted_extras),
        "coverage_gaps": [
            {
                "addr": gap.addr,
                "size": gap.size,
                "kind": gap.kind,
                "note": gap.note,
            }
            for gap in result.coverage_gaps
        ],
        "pairing": {
            "pairs": [
                {
                    "ref": ref_addr,
                    "our": our_addr,
                    "by": found.by.get(ref_addr, ""),
                    "score": found.score.get(ref_addr, 0),
                }
                for ref_addr, our_addr in sorted(pairs.items())
            ],
            "body_sets": [list(group) for group in found.body_sets],
            "ambiguous": list(found.ambiguous),
        },
        "functions": {
            f"0x{address:08X}": detail
            for address, detail in sorted(details.items())
        },
    }
    path = cache_dir / f"{target.name}.json"
    cache.write_atomic(path, document)
    return path


def _apply_body_set_policy(
    rows: list[report.FunctionRow],
    details: dict[int, dict],
    body_sets: tuple[tuple[int, ...], ...],
) -> list[report.FunctionRow]:
    """Demote mixed-verdict body-set classes to ``AMBIGUOUS``.

    A body-set groups normalized-equal bodies. That key ignores resolved call
    and data targets, so a class can contain pairs whose verdicts differ. The
    design reserves ``AMBIGUOUS`` for exactly that case: the assignment inside
    the class is arbitrary and the verdict is not invariant. Such members keep
    their pair but are reported ``AMBIGUOUS`` with the class members in the
    note; they are no longer labelled ``body-set``.
    """
    by_ref = {row.ref_addr: row for row in rows}
    for group in body_sets:
        members = [by_ref[address] for address in group if address in by_ref]
        if len({row.status for row in members}) <= 1:
            continue
        listing = ", ".join(f"0x{address:08X}" for address in group)
        for address in group:
            row = by_ref.get(address)
            if row is None:
                continue
            note = f"class mixed: {listing}; computed {row.status}"
            updated = replace(
                row,
                status="AMBIGUOUS",
                pair_by="body-mixed",
                first_diff_ref=None,
                first_diff_off=None,
                first_diff_our=None,
                first_diff_kind="ambiguous",
                note=note,
            )
            by_ref[address] = updated
            detail = details.get(address)
            if detail is not None:
                detail.update(
                    {
                        "status": "AMBIGUOUS",
                        "pair_by": "body-mixed",
                        "first_diff_ref": None,
                        "first_diff_off": None,
                        "first_diff_our": None,
                        "first_diff_kind": "ambiguous",
                        "note": note,
                    }
                )
    return [by_ref[row.ref_addr] for row in rows]


def _read_at(image: compare.Image, addr: int, size: int) -> bytes | None:
    """Bytes at ``addr`` inside the declaring section's raw data."""
    rva = addr - image.image_base
    section = next(
        (
            candidate
            for candidate in image.sections
            if candidate.va <= rva < candidate.va + max(candidate.vsize, candidate.raw_size)
        ),
        None,
    )
    if section is None:
        return None
    offset = compare._rva_to_offset(image, rva)
    if offset is None:
        return None
    end = offset + size
    if end > len(image.data) or end > section.raw_off + section.raw_size:
        return None
    return image.data[offset:end]


def _mask_addresses(buffer: bytearray, start: int, relocations) -> None:
    """Zero the four bytes of every relocation operand inside ``buffer``."""
    for value in relocations:
        index = value - start
        if 0 <= index < len(buffer):
            for offset in range(index, min(index + 4, len(buffer))):
                buffer[offset] = 0


def _extend_ref_by_pairs(
    inv,
    pairs: dict[int, int],
    ref_relocs,
    our_relocs,
) -> tuple[list[order.RefFunc], dict[int, bytes]]:
    """Lengthen a ref body by our object extent when the masked tails agree.

    This is the general form of the same-VA rule: the pair supplies the two
    addresses, the our-side size must come from the compiler record, the extra
    ref bytes must equal the our tail after address operands are zeroed, and the
    new end may not reach the next ref function's start. Fail closed otherwise.
    """
    ref_by = {func.addr: func for func in inv.ref}
    our_by = {func.addr: func for func in inv.our}
    starts = sorted(ref_by)
    next_of = {
        addr: starts[index + 1] for index, addr in enumerate(starts) if index + 1 < len(starts)
    }
    bodies = dict(inv.ref_body)
    changed = False
    for ref_addr, our_addr in pairs.items():
        ref = ref_by.get(ref_addr)
        our = our_by.get(our_addr)
        if ref is None or our is None:
            continue
        if our_addr not in inv.our_evidenced or our.size <= ref.size:
            continue
        end = ref.addr + our.size
        next_start = next_of.get(ref.addr)
        if next_start is not None and end > next_start:
            continue
        ref_tail = _read_at(inv.ref_image, ref.addr + ref.size, our.size - ref.size)
        our_tail = _read_at(inv.our_image, our.addr + ref.size, our.size - ref.size)
        if ref_tail is None or our_tail is None:
            continue
        ref_masked = bytearray(ref_tail)
        our_masked = bytearray(our_tail)
        _mask_addresses(ref_masked, ref.addr + ref.size, ref_relocs)
        _mask_addresses(our_masked, our.addr + ref.size, our_relocs)
        if ref_masked != our_masked:
            continue
        body = _read_at(inv.ref_image, ref.addr, our.size)
        if body is None:
            continue
        bodies[ref.addr] = body
        ref_by[ref.addr] = replace(ref, size=our.size)
        changed = True
    if not changed:
        return inv.ref, inv.ref_body
    return [ref_by[addr] for addr in starts], bodies


def _witness_for_target(
    target: Target,
    *,
    ref_root: Path = Path("ref"),
    ours_root: Path = DEFAULT_OURS,
    ref_dump_root: Path = Path("ref/rea/ida"),
    our_dump_root: Path = Path("ref/rea-ours/ida"),
) -> witness.Witness | None:
    """Load the 2019 witness for a recovered 2019 target, else ``None``.

    A ``patch2019`` run is measuring the fan-patch itself; loading it again as
    a witness would let the patch vouch for itself, so that path always
    returns ``None``. 2007 modules have no 2019 counterpart.
    """
    if target.ref_set != "recovered":
        return None
    if target.name.casefold() not in inventory.PATCH2019_MODULES:
        return None
    return witness.Witness.load(
        target.name,
        ref_root=ref_root,
        ours_root=ours_root,
        ref_dump_root=ref_dump_root,
        our_dump_root=our_dump_root,
    )


def _companion_image(
    target: Target,
    *,
    ref_root: Path = Path("ref"),
    ours_root: Path = DEFAULT_OURS,
    ref_dump_root: Path = Path("ref/rea/ida"),
    our_dump_root: Path = Path("ref/rea-ours/ida"),
) -> compare.Image | None:
    """The unpacked 2019 copy of a packed recovered 2019 module, or ``None``.

    Only the recovered originals are packed, and only the four 2019 modules
    have an unpacked counterpart.  A ``patch2019`` run is measuring that
    counterpart, so it has no companion of its own.
    """
    if target.ref_set != "recovered":
        return None
    if target.name.casefold() not in inventory.PATCH2019_MODULES:
        return None
    try:
        other = inventory.resolve_target(
            target.name,
            ref_root=ref_root,
            ours_root=ours_root,
            ref_dump_root=ref_dump_root,
            our_dump_root=our_dump_root,
            ref_set="patch2019",
        )
    except SetupError:
        return None
    path = Path(other.ref_path)
    if not path.is_file() or path == Path(target.ref_path):
        return None
    try:
        return compare.load_image(path)
    except (OSError, pefile.PEFormatError):
        return None


def _operand_width(operand: disasm.Operand) -> int:
    """Encoded width of an address-bearing operand field."""
    if operand.kind == "imm":
        return operand.imm_size
    if operand.kind == "mem":
        return operand.disp_size
    return 0


def _operand_value_offset(operand: disasm.Operand) -> int:
    return operand.imm_offset if operand.kind == "imm" else operand.disp_offset


def _section_buffer(image, va: int) -> tuple[bytes, int] | None:
    """The section bytes containing *va* and the section-relative offset."""
    rva = va - image.image_base
    for section in image.sections:
        if section.va <= rva < section.va + section.vsize:
            buffer = image.data[
                section.raw_off:
                section.raw_off + min(section.raw_size, section.vsize)
            ]
            return buffer, rva - section.va
    return None


def _function_extents(
    bodies: dict[int, bytes],
) -> tuple[tuple[int, int], ...]:
    return tuple(
        sorted((addr, addr + len(body)) for addr, body in bodies.items())
    )


def _derive_rows(
    context: _Context, rows: list[report.FunctionRow]
) -> list[report.FunctionRow]:
    """Fill the report-level derived status of every eligible row.

    The gate verdicts are untouched.  This pass only adds evidence the pair
    map can prove and labels the SEH thunks whose scope table resolves.  It
    runs after the body-set policy so ``blocked-by-callee`` sees final verdicts.
    """
    status_by_ref = {row.ref_addr: row.status for row in rows}
    # ``context.our_to_ref`` is keyed by our address; ``resolve_code`` and the
    # SEH proof look a *ref* address up and expect the our-side pair, so the
    # map must be rebuilt in the ref->our direction (the old comprehension kept
    # the our key and every branch therefore failed to resolve).
    ref_to_our = {
        ref_addr: our_addr
        for our_addr, ref_addr in context.our_to_ref.items()
    }
    ref_extents = _function_extents(context.inventory.ref_body)
    our_extents = _function_extents(context.inventory.our_body)
    ref_index = seh.function_index(ref_extents)
    our_index = seh.function_index(our_extents)
    key_cache: dict[tuple[str, int], str] = {}

    def body_key(side: str, addr: int) -> str:
        cache_key = (side, addr)
        cached = key_cache.get(cache_key)
        if cached is not None:
            return cached
        if side == "ref":
            body = context.inventory.ref_body.get(addr)
            relocs = context.ref_relocs
        else:
            body = context.inventory.our_body.get(addr)
            relocs = context.our_relocs
        value = (
            ""
            if body is None
            else pairing.normalized_body_key(body, addr, relocs)
        )
        key_cache[cache_key] = value
        return value

    def prove_operand(
        left: disasm.Insn,
        right: disasm.Insn,
        ref_value: int,
        our_value: int,
    ) -> derived.TargetProof:
        ref_import = context.ref_imports.get(ref_value)
        our_import = context.our_imports.get(our_value)
        if ref_import is not None or our_import is not None:
            proven = ref_import is not None and ref_import == our_import
            return derived.TargetProof(
                "iat",
                proven,
                f"import {ref_import!r} vs {our_import!r}",
            )

        if _is_branch(left.mnemonic):
            proven, reason = seh.resolve_code(
                ref_value, our_value, ref_to_our, ref_index, our_index
            )
            if not proven:
                ref_function = seh.containing_function(ref_index, ref_value)
                our_function = seh.containing_function(our_index, our_value)
                if (
                    ref_function is not None
                    and our_function is not None
                    and ref_function[0] == ref_value
                    and our_function[0] == our_value
                    and body_key("ref", ref_value)
                    and body_key("ref", ref_value) == body_key("our", our_value)
                ):
                    proven, reason = True, "same masked body key"
            ref_function = seh.containing_function(ref_index, ref_value)
            callee_status = (
                ""
                if ref_function is None
                else status_by_ref.get(ref_function[0], "")
            )
            return derived.TargetProof(
                "branch", proven, reason, callee_status
            )

        proven, evidence = _jump_table_compare(
            context, ref_value, our_value
        )
        if proven:
            return derived.TargetProof(
                "table", True, f"table {evidence}"
            )

        comparison, detail = _data_compare(context, ref_value, our_value)
        if comparison in ("same", "same-window"):
            return derived.TargetProof(
                "data", True, f"data {comparison} {detail}".strip()
            )
        return derived.TargetProof(
            "data", False, f"data {comparison}: {detail}"
        )

    derived_rows: list[report.FunctionRow] = []
    for row in rows:
        if row.our_addr is None:
            derived_rows.append(row)
            continue
        ref_body = context.inventory.ref_body.get(row.ref_addr)
        our_body = context.inventory.our_body.get(row.our_addr)
        if ref_body is None or our_body is None:
            derived_rows.append(row)
            continue

        try:
            ref_insns = disasm.decode_body(
                ref_body,
                row.ref_addr,
                _ranges_within(
                    context.ref_jump_ranges, row.ref_addr, len(ref_body)
                ),
            )
            our_insns = disasm.decode_body(
                our_body,
                row.our_addr,
                _ranges_within(
                    context.our_jump_ranges, row.our_addr, len(our_body)
                ),
            )
        except DecodeError:
            derived_rows.append(row)
            continue

        ref_thunk = seh.thunk_fields(ref_insns)
        our_thunk = seh.thunk_fields(our_insns)
        if (
            row.status in ("DIFF", "AMBIGUOUS")
            and ref_thunk is not None
            and our_thunk is not None
        ):
            ref_window = _section_buffer(
                context.inventory.ref_image, ref_thunk[0]
            )
            our_window = _section_buffer(
                context.inventory.our_image, our_thunk[0]
            )
            if ref_window is None or our_window is None:
                status, note = derived.seh_status(
                    exact=False, reason="scope table unmapped"
                )
            else:
                ref_buffer, ref_start = ref_window
                our_buffer, our_start = our_window
                ref_boundary = seh.table_boundary(ref_buffer, ref_start)
                our_boundary = seh.table_boundary(our_buffer, our_start)
                proof = seh.prove_seh_pair(
                    ref_body=ref_body,
                    our_body=our_body,
                    ref_addr=row.ref_addr,
                    our_addr=row.our_addr,
                    ref_insns=ref_insns,
                    our_insns=our_insns,
                    ref_table=ref_buffer[ref_start:ref_boundary.end],
                    our_table=our_buffer[our_start:our_boundary.end],
                    ref_boundary=ref_boundary,
                    our_boundary=our_boundary,
                    pair=ref_to_our,
                    ref_functions=ref_extents,
                    our_functions=our_extents,
                )
                status, note = derived.seh_status(
                    exact=proof.exact, reason=proof.reason
                )
            derived_rows.append(
                replace(row, derived=status, derived_note=note)
            )
            continue

        if row.status != "DIFF" or len(ref_body) != len(our_body):
            derived_rows.append(row)
            continue
        aligned = disasm.pair_instructions(ref_insns, our_insns)
        if aligned.first_mismatch is not None:
            derived_rows.append(row)
            continue

        operand_ranges: list[tuple[int, int]] = []
        proofs: list[derived.TargetProof] = []
        for left, right in aligned.pairs:
            for ref_operand, our_operand in zip(
                left.operands, right.operands
            ):
                if ref_operand.kind != our_operand.kind:
                    continue
                if (
                    _operand_width(ref_operand) != 4
                    or _operand_width(our_operand) != 4
                ):
                    continue
                ref_location = left.addr + _operand_value_offset(ref_operand)
                our_location = (
                    right.addr + _operand_value_offset(our_operand)
                )
                ref_off = ref_location - row.ref_addr
                if ref_off < 0 or ref_off + 4 > len(ref_body):
                    continue
                address_bearing = (
                    (
                        ref_operand.kind == "imm"
                        and _is_branch(left.mnemonic)
                    )
                    or (
                        ref_operand.kind == "mem"
                        and ref_operand.disp_size == 4
                        and _absolute_memory(left, ref_operand)
                    )
                    or ref_location in context.ref_relocs
                    or our_location in context.our_relocs
                )
                if not address_bearing:
                    continue
                operand_ranges.append((ref_off, 4))
                if ref_operand.kind == "imm" and _is_branch(left.mnemonic):
                    # A rel32 branch stores the displacement, not the target:
                    # the decoder already resolved it to the absolute address.
                    ref_value = ref_operand.value
                    our_value = our_operand.value
                    if ref_value is None or our_value is None:
                        continue
                else:
                    ref_value = struct.unpack_from("<I", ref_body, ref_off)[0]
                    our_value = struct.unpack_from("<I", our_body, ref_off)[0]
                if ref_value == our_value:
                    continue
                proofs.append(
                    prove_operand(left, right, ref_value, our_value)
                )

        uncovered = False
        for offset in range(len(ref_body)):
            if ref_body[offset] == our_body[offset]:
                continue
            if not any(
                start <= offset < start + width
                for start, width in operand_ranges
            ):
                uncovered = True
                break
        result = derived.classify_difference(
            status=row.status,
            uncovered=uncovered,
            proofs=tuple(proofs),
        )
        if result is None:
            derived_rows.append(row)
        else:
            derived_rows.append(
                replace(row, derived=result[0], derived_note=result[1])
            )
    return derived_rows


#: A body-set class larger than this is not enumerated for ``EXACT-matched``.
#: The 140-member SEH thunk class costs ~150 s for one cold scope-table
#: signature, so its N² candidate matrix is not runnable inside a gate/report
#: pass; it is reported as skipped instead of silently treated as unmatched.
MATCHED_MAX_CLASS = 60


def _function_targets(detail: dict) -> tuple[tuple[int, int], ...]:
    """Verified function-target ``(ref, our)`` operands of one pair.

    Identity targets are omitted: the mask needs no pairing for ``ref == our``.
    """
    out = []
    for mask in detail.get("masks_detail") or []:
        if mask.get("confidence") != "verified":
            continue
        target = mask.get("ref_target") or {}
        if target.get("kind") != "function":
            continue
        ref = int(target["addr"])
        our = int((mask.get("our_target") or {}).get("addr", 0))
        if ref != our:
            out.append((ref, our))
    return tuple(out)


def _apply_matched(
    context: _Context,
    rows: list[report.FunctionRow],
    body_sets: tuple[tuple[int, ...], ...],
    *,
    max_members: int = MATCHED_MAX_CLASS,
) -> tuple[list[report.FunctionRow], dict]:
    """Assign the report-level ``EXACT-matched`` status to accepted classes.

    A class is enumerated only when it contains a demoted ``class mixed`` row
    and has at most ``max_members`` refs.  Every member is re-verdicted against
    every candidate with :func:`_evaluate_pair` (the gate's own path); the
    classes are then solved jointly by :func:`matched.solve`.  Matched rows keep
    their gate status and pair: only the derived column changes, and a row that
    already carries a stronger derived proof (``EXACT-SEH``) is left alone.
    """
    status = {row.ref_addr: row.status for row in rows}
    pair_of = {
        ref: our for our, ref in context.our_to_ref.items() if ref in status
    }
    ref_by_addr = {func.addr: func for func in context.inventory.ref}
    our_by_addr = {func.addr: func for func in context.inventory.our}
    mixed = {
        row.ref_addr for row in rows if "class mixed" in (row.note or "")
    }
    accepted = {
        (row.ref_addr, row.our_addr)
        for row in rows
        if row.our_addr is not None and row.status != "AMBIGUOUS"
    }
    classes: list[matched.BodyClass] = []
    class_key: dict[int, str] = {}
    skipped: list[tuple[str, int]] = []
    for group in body_sets:
        members = tuple(addr for addr in group if addr in status)
        if not members or not any(addr in mixed for addr in members):
            continue
        key = f"0x{group[0]:08X}"
        if len(members) > max_members:
            skipped.append((key, len(members)))
            continue
        own = tuple(
            (addr, pair_of[addr]) for addr in members if addr in pair_of
        )
        candidates = sorted({our for _ref, our in own})
        cells = []
        for member in members:
            class_key[member] = key
            ref_func = ref_by_addr.get(member)
            for our in candidates:
                our_func = our_by_addr.get(our)
                if ref_func is None or our_func is None:
                    continue
                cell_row, detail = _evaluate_pair(
                    context, ref_func, our_func, "probe", 0
                )
                cells.append(
                    matched.Cell(
                        member=member,
                        our=our,
                        exact=cell_row.status == "EXACT",
                        targets=_function_targets(detail),
                    )
                )
        classes.append(
            matched.BodyClass(
                key=key, members=members, cells=tuple(cells), own=own
            )
        )
    solution = matched.solve(classes, accepted)
    if not solution.matched:
        return rows, {
            "solution": solution,
            "skipped": skipped,
            "classes": classes,
        }
    updated = []
    for row in rows:
        our = solution.matched.get(row.ref_addr)
        if our is None or row.derived:
            updated.append(row)
            continue
        updated.append(
            replace(
                row,
                derived=matched.EXACT_MATCHED,
                derived_note=(
                    f"full-cover body-set matching 0x{our:08X} in class "
                    f"{class_key[row.ref_addr]}"
                ),
            )
        )
    return updated, {
        "solution": solution,
        "skipped": skipped,
        "classes": classes,
    }


def _proof_counts(
    rows: list[report.FunctionRow],
    details: dict[int, dict],
    body_sets: tuple[tuple[int, ...], ...],
    raw_by: dict[int, str],
) -> tuple[int, int]:
    """``(EXACT-self-confirmed, EXACT-circular)`` counts for the summary line.

    Both are counted over the published ``EXACT`` rows only, using the same
    definitions as ``docs/battle_interface-g1-audit.md``:

    * a **G1** dependency is a verified function-target mask whose target row
      is published ``AMBIGUOUS``;
    * a **cluster** dependency is one whose target's *raw* pair is a
      ``body-set`` pair inside a class of two or more refs.  The published
      ``pair_by`` of a demoted row is ``body-mixed``, so the raw pairing map is
      the authority here.

    ``self-confirmed`` is a row whose *every* function-target proof is G1
    (11 rows); ``circular`` one whose every proof is a cluster proof, whatever
    the target's published status (21 rows - the Task 15 set, of which the 11
    are the subset with an AMBIGUOUS target).
    """
    status = {row.ref_addr: row.status for row in rows}
    group_size: dict[int, int] = {}
    for group in body_sets:
        for addr in group:
            group_size[addr] = len(group)
    self_confirmed = 0
    circular = 0
    for row in rows:
        if row.status != "EXACT":
            continue
        targets = _function_targets(details.get(row.ref_addr) or {})
        if not targets:
            continue
        g1 = [
            target for target in targets
            if status.get(target[0]) == "AMBIGUOUS"
        ]
        cluster = [
            target for target in targets
            if group_size.get(target[0], 0) >= 2
            and raw_by.get(target[0]) == "body-set"
        ]
        if len(g1) == len(targets):
            self_confirmed += 1
        if len(cluster) == len(targets):
            circular += 1
    return self_confirmed, circular


def _build_context(
    inv,
    target: Target,
    pairs: dict[int, int],
    *,
    ref_relocs,
    our_relocs,
    ref_imports,
    our_imports,
    ref_globals,
    our_globals,
    ref_pseudo,
    our_pseudo,
    witness,
) -> _Context:
    """Assemble the per-module context shared by the gate and the replay."""
    our_to_ref: dict[int, int] = {}
    for ref_addr in sorted(pairs):
        our_to_ref.setdefault(pairs[ref_addr], ref_addr)

    ref_data_ranges = coverage.load_data_ranges(target.ref_dump, inv.ref_image)
    our_data_ranges = coverage.load_data_ranges(target.our_dump, inv.our_image)
    ref_jump_ranges = _merged_ranges(
        (*_all_data_ranges(ref_globals), *ref_data_ranges)
    )
    our_jump_ranges = _merged_ranges(
        (*_all_data_ranges(our_globals), *our_data_ranges)
    )

    return _Context(
        inventory=inv,
        ref_relocs=ref_relocs,
        our_relocs=our_relocs,
        ref_imports=ref_imports,
        our_imports=our_imports,
        ref_globals=ref_globals,
        our_globals=our_globals,
        ref_ranges=_global_ranges(ref_globals),
        our_ranges=_global_ranges(our_globals),
        ref_jump_ranges=ref_jump_ranges,
        our_jump_ranges=our_jump_ranges,
        ref_starts=frozenset(inv.ref_body),
        our_starts=frozenset(inv.our_body),
        our_to_ref=our_to_ref,
        ref_pseudo=ref_pseudo,
        our_pseudo=our_pseudo,
        ref_pointer_proof=frozenset(ref_relocs),
        our_pointer_proof=frozenset(our_relocs),
        witness=witness,
    )


def _row_from_cache(entry: dict) -> report.FunctionRow:
    """Rebuild one report row from the module cache (verdicts are unchanged)."""
    uncertain = tuple(entry.get("uncertain") or ())
    return report.FunctionRow(
        ref_addr=int(entry["ref_addr"]),
        ref_name=str(entry.get("ref_name") or ""),
        ref_size=int(entry.get("ref_size") or 0),
        our_addr=None if entry.get("our_addr") is None else int(entry["our_addr"]),
        our_name=str(entry.get("our_name") or ""),
        our_size=None if entry.get("our_size") is None else int(entry["our_size"]),
        status=str(entry.get("status") or ""),
        pair_by=str(entry.get("pair_by") or ""),
        pair_score=int(entry.get("pair_score") or 0),
        first_diff_ref=entry.get("first_diff_ref"),
        first_diff_off=entry.get("first_diff_off"),
        first_diff_our=entry.get("first_diff_our"),
        first_diff_kind=str(entry.get("first_diff_kind") or ""),
        masks=int(entry.get("masks") or 0),
        uncertain=uncertain,
        note=str(entry.get("note") or ""),
        witness=str(entry.get("witness") or ""),
        witness_evidence=tuple(entry.get("witness_evidence") or ()),
        derived=str(entry.get("derived") or ""),
        derived_note=str(entry.get("derived_note") or ""),
    )


def recompute_derived(
    target: Target,
    *,
    out_dir: Path,
    cache_path: Path | None = None,
    document: dict | None = None,
    ref_root: Path = Path("ref"),
    ours_root: Path = DEFAULT_OURS,
    ref_dump_root: Path = Path("ref/rea/ida"),
    our_dump_root: Path = Path("ref/rea-ours/ida"),
) -> report.ModuleResult:
    """Re-run only the derived pass on a published module cache.

    No pairing and no gate verdict changes: the rows, the pair map and the
    statuses come from the cache the gate wrote, and this function calls the
    same :func:`_derive_rows` the gate's report path calls.  It exists so the
    derived columns can be recomputed after a code fix without paying for a
    second function-level gate run.

    When the cache records a 2019 witness, the witness is loaded again: its
    masks are part of the report, so recomputing without it would publish a
    report whose evidence block differs from the full run.
    """
    cache_file = (
        Path(cache_path)
        if cache_path is not None
        else Path(out_dir) / ".cache" / f"{target.name}.json"
    )
    if document is None:
        try:
            document = json.loads(cache_file.read_text(encoding="utf-8"))
        except (OSError, json.JSONDecodeError) as exc:
            raise SetupError(
                f"{target.name}: cannot read cache {cache_file}: {exc}"
            ) from exc
    if not isinstance(document, dict):
        raise SetupError(f"{target.name}: cache {cache_file} must contain an object")
    if document.get("tool_version") != TOOL_VERSION:
        raise SetupError(
            f"{target.name}: cache {cache_file} was written by "
            f"{document.get('tool_version')!r}, expected {TOOL_VERSION!r}"
        )

    inv = load_inventory(target)
    preflight.check_images(inv.ref_image, inv.our_image, target.name)

    raw_pairs = (document.get("pairing") or {}).get("pairs") or []
    pairs = {int(item["ref"]): int(item["our"]) for item in raw_pairs}
    rows = [_row_from_cache(item) for item in document.get("rows") or []]

    ref_globals = datasig.load_globals(target.ref_dump)
    our_globals = datasig.load_globals(target.our_dump)
    witness_layer = None
    if (document.get("witness") or {}).get("patch_sha256"):
        witness_layer = _witness_for_target(
            target,
            ref_root=ref_root,
            ours_root=ours_root,
            ref_dump_root=ref_dump_root,
            our_dump_root=our_dump_root,
        )
    context = _build_context(
        inv,
        target,
        pairs,
        ref_relocs=masks.relocations(inv.ref_image),
        our_relocs=masks.relocations(inv.our_image),
        ref_imports=masks.ref_imports(
            inv.ref_image,
            _companion_image(
                target,
                ref_root=ref_root,
                ours_root=ours_root,
                ref_dump_root=ref_dump_root,
                our_dump_root=our_dump_root,
            ),
        ),
        our_imports=masks.imports(inv.our_image),
        ref_globals=ref_globals,
        our_globals=our_globals,
        ref_pseudo={},
        our_pseudo={},
        witness=witness_layer,
    )
    rows = _derive_rows(context, rows)
    body_sets = tuple(
        tuple(int(addr) for addr in group)
        for group in (document.get("pairing") or {}).get("body_sets") or ()
    )
    raw_by = {
        int(item["ref"]): str(item.get("by") or "")
        for item in (document.get("pairing") or {}).get("pairs") or []
    }
    rows, _matched_info = _apply_matched(context, rows, body_sets)
    details = {
        int(addr, 16): detail
        for addr, detail in (document.get("functions") or {}).items()
        if isinstance(detail, dict)
    }

    gaps = tuple(
        report.CoverageGap(
            int(item["addr"]),
            int(item.get("size") or 0),
            str(item.get("kind") or ""),
            str(item.get("note") or ""),
        )
        for item in document.get("coverage_gaps") or []
    )
    result = report.ModuleResult(
        module=target.name,
        rows=tuple(rows),
        extras=tuple(int(value) for value in document.get("extras") or ()),
        coverage_gaps=gaps,
        ref_count=int(document.get("ref_count") or 0),
        closed=bool(document.get("closed")),
        reloc_coverage=str(document.get("reloc_coverage") or "full"),
        ref_set=str(document.get("ref_set") or "recovered"),
        witness_patch=str(
            (document.get("witness") or {}).get("patch_sha256") or ""
        ),
        proof_counts=_proof_counts(rows, details, body_sets, raw_by),
    )
    report.write_module_csv(result, Path(out_dir))
    report.write_module_md(result, Path(out_dir))
    return result


def _child_ci(parent: Path, name: str) -> Path | None:
    """Child directory by name, ignoring case (the build trees differ in case)."""
    exact = Path(parent) / name
    if exact.exists():
        return exact
    if not Path(parent).is_dir():
        return None
    wanted = name.casefold()
    for child in Path(parent).iterdir():
        if child.name.casefold() == wanted:
            return child
    return None


def _gate_inputs(
    target: Target,
    *,
    ref_root: Path,
    ours_root: Path,
    ref_dump_root: Path,
    our_dump_root: Path,
) -> dict:
    """Every external input a module's verdicts depend on.

    This is the cache-key contract: a new input that can change a verdict must
    be added here *and* to the key test table in ``test_funcmatch_cache.py``.
    The list beyond the obvious images and dumps:

    - ``map`` and ``objects``: the linker map and the ``.obj`` files give the
      our-side names and the compiler's exact extents; a rebuilt object set
      changes verdicts without changing the DLL.
    - ``marker``: ``boundary-corrections.txt`` switches ref boundary repair and
      our-side fragment rejection for that module.
    - ``ghidra``: ``procedures.json`` from the Ghidra dump feeds coverage gaps
      and the ``closed`` verdict.
    - ``patch_sha``/``patch_dump``: the 2019 witness binary and its dump.
    """

    def digest(path: Path | None) -> str:
        if path is None:
            return ""
        return cache.file_digest(path) if Path(path).is_file() else ""

    patch_sha = ""
    patch_dump = ""
    if target.ref_set == "recovered" and (
        target.name.casefold() in inventory.PATCH2019_MODULES
    ):
        patch = inventory.resolve_target(
            target.name,
            ref_root=ref_root,
            ours_root=ours_root,
            ref_dump_root=ref_dump_root,
            our_dump_root=our_dump_root,
            ref_set="patch2019",
        )
        patch_sha = digest(patch.ref_path)
        patch_dump = cache.dump_digest(patch.ref_dump)

    ghidra_dir = _child_ci(target.ref_dump.parent.parent / "ghidra", target.name)
    ghidra = None if ghidra_dir is None else ghidra_dir / "procedures.json"
    map_path = target.map_path
    return {
        "module": target.name,
        "tool_version": TOOL_VERSION,
        "ref_set": target.ref_set,
        "ref_image": digest(target.ref_path),
        "our_image": digest(target.our_path),
        "ref_dump": cache.dump_digest(target.ref_dump),
        "our_dump": cache.dump_digest(target.our_dump),
        "map_sha": digest(map_path),
        "objects": cache.objects_digest(
            None if map_path is None else Path(map_path).parent
        ),
        "marker": digest(target.ref_dump / "boundary-corrections.txt"),
        "ghidra": digest(ghidra),
        "patch_sha": patch_sha,
        "patch_dump": patch_dump,
        "accepted_sha": digest(_ACCEPTED_PATH),
    }


def _cache_key_for(target: Target, inputs: dict) -> str:
    """Level-1 cache key for one module (see :mod:`funcmatch.cache`)."""
    return cache.cache_key(**inputs)


def run_module(
    target: Target,
    *,
    out_dir: Path,
    ref_root: Path = Path("ref"),
    ours_root: Path = DEFAULT_OURS,
    ref_dump_root: Path = Path("ref/rea/ida"),
    our_dump_root: Path = Path("ref/rea-ours/ida"),
    reuse: bool = True,
) -> report.ModuleResult:
    """Analyse one module, write its reports/cache and return its result.

    With ``reuse`` a module whose cache key still matches (see
    :func:`_gate_inputs` for the full list of inputs) skips pairing and
    evaluation: the stored rows are re-derived and reported. The hit is
    announced on stderr; ``--no-reuse`` forces the full path.
    """
    masks.reset_relocation_warnings()
    inputs = _gate_inputs(
        target,
        ref_root=ref_root,
        ours_root=ours_root,
        ref_dump_root=ref_dump_root,
        our_dump_root=our_dump_root,
    )
    cache_path = Path(out_dir) / ".cache" / f"{target.name}.json"
    key = _cache_key_for(target, inputs)
    if reuse:
        document = cache.lookup(cache_path, key)
        if document is not None:
            print(
                f"{target.name}: cache hit (inputs unchanged; derived recomputed)",
                file=sys.stderr,
                flush=True,
            )
            return recompute_derived(
                target,
                out_dir=Path(out_dir),
                document=document,
                ref_root=ref_root,
                ours_root=ours_root,
                ref_dump_root=ref_dump_root,
                our_dump_root=our_dump_root,
            )

    inv = load_inventory(target)

    # Fail closed on build-root drift before any verdict work: a build from
    # another root embeds a different __FILE__ spelling and its diffs are noise.
    preflight.check_images(inv.ref_image, inv.our_image, target.name)

    # Both sides need globals metadata for address-free data comparison; a
    # missing file is a setup error, not a silently weaker gate.
    ref_globals = datasig.load_globals(target.ref_dump)
    our_globals = datasig.load_globals(target.our_dump)

    # Evidence only: the witness proves operands, never supplies bytes. It is
    # loaded for the four 2019 targets under the recovered reference; a
    # patch2019 run never loads it.
    witness_layer = _witness_for_target(
        target,
        ref_root=ref_root,
        ours_root=ours_root,
        ref_dump_root=ref_dump_root,
        our_dump_root=our_dump_root,
    )

    if not _has_executable(inv.ref_image):
        raise SetupError(
            f"ref image has no executable section: {target.ref_path}"
        )
    if not _has_executable(inv.our_image):
        raise SetupError(
            f"our image has no executable section: {target.our_path}"
        )

    ref_relocs = masks.relocations(inv.ref_image)
    our_relocs = masks.relocations(inv.our_image)
    ref_imports = masks.ref_imports(
        inv.ref_image,
        _companion_image(
            target,
            ref_root=ref_root,
            ours_root=ours_root,
            ref_dump_root=ref_dump_root,
            our_dump_root=our_dump_root,
        ),
    )
    our_imports = masks.imports(inv.our_image)

    ref_pseudo = _pseudocode(target.ref_dump, inv.ref)
    our_pseudo = _pseudocode(target.our_dump, inv.our)

    anchors = {
        pair.ref.addr: pair.our.addr
        for pair in order.analyse(target.name, target.ref_dump, inv.our)["pairs"]
    }
    found = pairing.pair_functions(
        inv.ref,
        inv.our,
        anchors=anchors,
        ref_body=inv.ref_body,
        our_body=inv.our_body,
        ref_relocs=ref_relocs,
        our_relocs=our_relocs,
        ref_pseudo=ref_pseudo,
        our_pseudo=our_pseudo,
        equivalence_key=_equivalence_key(inv, ref_relocs, our_relocs),
        pseudo_similarity=config.PSEUDO_SIMILARITY,
        ambiguity_margin=config.AMBIGUITY_MARGIN,
    )

    ref_by_addr = {func.addr: func for func in inv.ref}
    our_by_addr = {func.addr: func for func in inv.our}

    pairs = {
        ref_addr: our_addr
        for ref_addr, our_addr in found.pairs.items()
        if our_addr in our_by_addr
    }
    by = {ref_addr: found.by.get(ref_addr, "") for ref_addr in pairs}
    score = {ref_addr: found.score.get(ref_addr, 0) for ref_addr in pairs}

    accepted_extras, documented = _accepted_for(
        target.name, _load_accepted()
    )
    for ref_addr, our_addr in sorted(documented.items()):
        if ref_addr not in ref_by_addr or our_addr not in our_by_addr:
            continue
        if ref_addr in pairs:
            continue
        pairs[ref_addr] = our_addr
        by[ref_addr] = "identical-comdat"
        score[ref_addr] = 100

    ref, ref_body = _extend_ref_by_pairs(inv, pairs, ref_relocs, our_relocs)
    if ref_body is not inv.ref_body:
        inv = replace(inv, ref=ref, ref_body=ref_body)
        ref_by_addr = {func.addr: func for func in inv.ref}

    context = _build_context(
        inv,
        target,
        pairs,
        ref_relocs=ref_relocs,
        our_relocs=our_relocs,
        ref_imports=ref_imports,
        our_imports=our_imports,
        ref_globals=ref_globals,
        our_globals=our_globals,
        ref_pseudo=ref_pseudo,
        our_pseudo=our_pseudo,
        witness=witness_layer,
    )

    ref_data_ranges = coverage.load_data_ranges(
        target.ref_dump, inv.ref_image
    )
    our_data_ranges = coverage.load_data_ranges(
        target.our_dump, inv.our_image
    )

    rows: list[report.FunctionRow] = []
    details: dict[int, dict] = {}
    for ref_func in inv.ref:
        our_addr = pairs.get(ref_func.addr)
        if our_addr is not None:
            row, detail = _evaluate_pair(
                context,
                ref_func,
                our_by_addr[our_addr],
                by.get(ref_func.addr, ""),
                score.get(ref_func.addr, 0),
            )
        elif ref_func.addr in found.ambiguous:
            row, detail = _ambiguous(ref_func, found)
        else:
            row, detail = _unpaired(ref_func)
        rows.append(row)
        details[ref_func.addr] = detail

    rows = _apply_body_set_policy(rows, details, found.body_sets)
    rows = _derive_rows(context, rows)
    rows, matched_info = _apply_matched(context, rows, found.body_sets)
    for item in rows:
        detail = details.get(item.ref_addr)
        if detail is not None:
            detail["derived"] = item.derived
            detail["derived_note"] = item.derived_note

    paired_our = set(pairs.values())
    extras = tuple(
        sorted(func.addr for func in inv.our if func.addr not in paired_our)
    )

    ref_gaps = coverage.text_gaps(inv.ref_image, inv.ref, ref_data_ranges)
    our_gaps = coverage.text_gaps(inv.our_image, inv.our, our_data_ranges)
    gap_list = list(ref_gaps) + list(our_gaps)
    gap_list.extend(
        coverage.CoverageGap(address, 0, "witness", "Ghidra-only body")
        for address in inv.witness
    )
    # Both sides share an image base in these builds, so the same unaccounted
    # run is often reported by both. The row has no side column, so one entry
    # per distinct gap is the honest representation.
    unique_gaps = {
        (gap.addr, gap.size, gap.kind, gap.note): gap for gap in gap_list
    }
    gap_list = sorted(
        unique_gaps.values(),
        key=lambda gap: (gap.addr, gap.size, gap.kind, gap.note),
    )

    ref_coverage = masks.relocation_coverage(inv.ref_image, ref_relocs)
    our_coverage = masks.relocation_coverage(inv.our_image, our_relocs)
    reloc_coverage = _reloc_coverage(ref_coverage, our_coverage)

    uncertain = sum(len(row.uncertain) for row in rows)
    closed = _closed(
        rows,
        uncertain,
        gap_list,
        extras,
        accepted_extras,
        len(inv.ref),
    )

    result = report.ModuleResult(
        module=target.name,
        rows=tuple(rows),
        extras=extras,
        coverage_gaps=tuple(gap_list),
        ref_count=len(inv.ref),
        closed=closed,
        reloc_coverage=reloc_coverage,
        ref_set=target.ref_set,
        witness_patch=(
            "" if witness_layer is None else witness_layer.patch_sha256
        ),
        proof_counts=_proof_counts(rows, details, found.body_sets, by),
    )

    report.write_module_csv(result, Path(out_dir))
    report.write_module_md(result, Path(out_dir))
    _write_cache_best_effort(
        target,
        context,
        result,
        details,
        found,
        pairs,
        accepted_extras,
        ref_coverage,
        our_coverage,
        Path(out_dir),
        key,
    )
    return result


def _write_cache_best_effort(target: Target, *args, **kwargs) -> None:
    """Write the module cache; its failure must not fail a finished gate.

    A read-only or full volume, or an antivirus lock on ``os.replace``, turns
    the cache off, not the verdict: the CSV/MD are already written.
    """
    try:
        _write_cache(target, *args, **kwargs)
    except OSError as exc:
        print(
            f"{target.name}: cache not written ({exc}); the gate result stands",
            file=sys.stderr,
            flush=True,
        )


# ---------------------------------------------------------------------------
# CLI


def _parse_address(text: str) -> int | None:
    value = text.strip()
    if not value:
        return None
    try:
        address = int(value, 16)
    except ValueError:
        return None
    return address if address >= 0 else None


def _parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(
        description="Function-level acceptance gate for the reconstruction."
    )
    parser.add_argument("--module", help="analyse one module")
    parser.add_argument(
        "--all", action="store_true", help="analyse every ref module"
    )
    parser.add_argument("--ours", type=Path, default=DEFAULT_OURS)
    parser.add_argument("--ref", type=Path, default=Path("ref"))
    parser.add_argument(
        "--ref-set",
        choices=inventory.REF_SETS,
        default="recovered",
        help=(
            "reference binaries: recovered originals (default, acceptance) "
            "or the 2019 fan-patch (diagnostic witness only)"
        ),
    )
    parser.add_argument(
        "--out", type=Path, default=Path("reports/functions")
    )
    parser.add_argument(
        "--gate",
        action="store_true",
        help="gate mode (the default; accepted for compatibility)",
    )
    parser.add_argument(
        "--show",
        nargs="?",
        const="",
        default=None,
        metavar="ADDR",
        help="print one function's row, masks and first divergence",
    )
    parser.add_argument(
        "--strict",
        action="store_true",
        help="accepted for symmetry; a stale dump is always a hard error",
    )
    parser.add_argument(
        "--jobs",
        type=int,
        default=1,
        help=(
            "worker processes for --all: modules are independent, so they gate "
            "in parallel (one module still runs on one process). Use about 6 "
            "on a 16-thread machine; memory is not the limit, CPU cache is"
        ),
    )
    parser.add_argument(
        "--from-cache",
        action="store_true",
        help=(
            "recompute only the derived columns from the module cache "
            "(verdicts and pairing are not re-run)"
        ),
    )
    parser.add_argument(
        "--no-reuse",
        action="store_true",
        help=(
            "force a full gate even when the module cache key still matches "
            "(same gate code and decoder versions, policy, reference set, "
            "images, dumps, linker map and *.obj, boundary marker, Ghidra "
            "procedures, 2019 patch binary and dump, accepted.json; see "
            "cli._gate_inputs)"
        ),
    )
    return parser


def _counts(result: report.ModuleResult) -> dict[str, int]:
    counts = {status: 0 for status in report.STATUSES}
    for row in result.rows:
        counts[row.status] = counts.get(row.status, 0) + 1
    return counts


def _print_result(result: report.ModuleResult) -> None:
    counts = _counts(result)
    reference = (
        " ref_set=patch2019 (diagnostic witness; not acceptance)"
        if is_patch2019_witness(result.module, result.ref_set)
        else ""
    )
    # A witness-assisted run says so; a patch2019 run never loads the witness,
    # so the two labels cannot appear together.
    witness_label = (
        f" witness=on (patch {result.witness_patch})"
        if result.witness_patch
        else ""
    )
    print(
        f"{result.module}: ref={result.ref_count} "
        f"EXACT={counts['EXACT']} SEMANTIC={counts['SEMANTIC']} "
        f"DIFF={counts['DIFF']} AMBIGUOUS={counts['AMBIGUOUS']} "
        f"gaps={len(result.coverage_gaps)} extras={len(result.extras)} "
        f"closed={'yes' if result.closed else 'no'}"
        f"{reference}{witness_label}"
    )
    if result.proof_counts is not None:
        self_confirmed, circular = result.proof_counts
        print(
            "  "
            + matched.summary_line(
                counts["EXACT"],
                matched=sum(
                    1 for row in result.rows
                    if row.derived == matched.EXACT_MATCHED
                ),
                self_confirmed=self_confirmed,
                circular=circular,
            )
        )


def _target_line(target: dict | None) -> str:
    if target is None:
        return "none"
    detail = f"{target['kind']} 0x{target['addr']:08X}"
    if target.get("name"):
        detail += f" {target['name']}"
    if target.get("pair_addr") is not None:
        detail += f" -> 0x{target['pair_addr']:08X}"
    if target.get("digest"):
        detail += f" digest {target['digest']}"
    return detail


def _print_detail(detail: dict) -> None:
    print(
        f"ref 0x{detail['ref_addr']:08X} {detail['ref_name']} "
        f"size=0x{detail['ref_size']:X}"
    )
    if detail.get("our_addr") is None:
        print("our -")
    else:
        print(
            f"our 0x{detail['our_addr']:08X} {detail.get('our_name', '')} "
            f"size=0x{detail.get('our_size') or 0:X}"
        )
    print(
        f"status {detail['status']} pair_by={detail.get('pair_by', '')} "
        f"score={detail.get('pair_score', 0)}"
    )
    print("masks:")
    entries = detail.get("masks_detail")
    if not isinstance(entries, list):
        entries = []
    if entries:
        for index, mask in enumerate(entries):
            origin = mask.get("origin", "direct")
            source = "" if origin == "direct" else f" origin {origin}"
            print(
                f"  [{index}] ref_off 0x{mask['ref_off']:X} "
                f"our_off 0x{mask['our_off']:X} width {mask['width']} "
                f"kind {mask['kind']} confidence {mask['confidence']}"
                f"{source}"
            )
            print(f"      evidence: {mask['evidence']}")
            print(f"      ref: {_target_line(mask.get('ref_target'))}")
            print(f"      our: {_target_line(mask.get('our_target'))}")
    else:
        print(f"  none (count {detail.get('masks', 0)})")
    problems = detail.get("problems") or []
    if problems:
        print("problems:")
        for problem in problems:
            ref_off = problem.get("ref_off")
            our_off = problem.get("our_off")
            where = ""
            if ref_off is not None:
                where += f" ref_off 0x{ref_off:X}"
            if our_off is not None:
                where += f" our_off 0x{our_off:X}"
            print(f"  {problem['kind']}:{where} {problem['note']}")
    if detail.get("uncertain"):
        print(
            "uncertain masks: "
            + ", ".join(f"0x{offset:X}" for offset in detail["uncertain"])
        )
    first_ref = detail.get("first_diff_ref")
    first_our = detail.get("first_diff_our")
    first_off = detail.get("first_diff_off")
    print(
        "first divergence: "
        f"kind={detail.get('first_diff_kind') or '-'} "
        f"ref={('0x%08X' % first_ref) if first_ref is not None else '-'} "
        f"off={('0x%X' % first_off) if first_off is not None else '-'} "
        f"our={('0x%08X' % first_our) if first_our is not None else '-'} "
        f"note={detail.get('note') or '-'}"
    )


def _show(result: report.ModuleResult, out_dir: Path, address: int) -> bool:
    # ``--show`` bypasses ``_print_result``, so the reference-set label has to
    # be printed here: a witness lookup must never look like an acceptance one.
    print(f"reference set: {result.ref_set}")
    if is_patch2019_witness(result.module, result.ref_set):
        print(
            "diagnostic witness: patch2019 is not acceptance; the recovered "
            "originals in ref/dmc-original remain the reference"
        )
    cache_path = Path(out_dir) / ".cache" / f"{result.module}.json"
    if not cache_path.is_file():
        print(
            f"{result.module}: no cache at {cache_path}; run --module first",
            file=sys.stderr,
        )
        return False
    try:
        document = json.loads(cache_path.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as exc:
        print(
            f"{result.module}: cannot read cache {cache_path}: {exc}",
            file=sys.stderr,
        )
        return False

    version = document.get("tool_version") if isinstance(document, dict) else None
    if version != TOOL_VERSION:
        print(
            f"{result.module}: stale cache {cache_path} "
            f"(tool_version={version!r}, expected {TOOL_VERSION!r}); "
            "run --module again",
            file=sys.stderr,
        )
        return False

    functions = document.get("functions")
    if not isinstance(functions, dict):
        print(
            f"{result.module}: cache {cache_path} has no functions object",
            file=sys.stderr,
        )
        return False

    detail = functions.get(f"0x{address:08X}")
    if detail is None:
        for entry in functions.values():
            if (
                isinstance(entry, dict)
                and (
                    entry.get("ref_addr") == address
                    or entry.get("our_addr") == address
                )
            ):
                detail = entry
                break
    if detail is None:
        print(
            f"{result.module}: no function at 0x{address:08X}",
            file=sys.stderr,
        )
        return False

    patch_sha = result.witness_patch
    if not patch_sha:
        block = document.get("witness")
        if isinstance(block, dict):
            patch_sha = str(block.get("patch_sha256") or "")
    if patch_sha:
        print(f"witness=on (patch {patch_sha})")

    _print_detail(detail)
    return True


def _summary_from_csvs(out_dir: Path, *, patch2019_note: bool) -> Path | None:
    """Rewrite the all-module summary from the per-module CSV files.

    A single-module run writes only its own CSV and MD, so its summary row has
    to be generated from those files rather than edited by hand.  Every other
    module contributes the numbers its committed CSV and MD already record;
    a module with no CSV yet is simply absent.  Returns ``None`` when there is
    nothing to summarise.
    """
    paths = sorted(
        Path(out_dir).glob("*.csv"), key=lambda path: path.stem.casefold()
    )
    if not paths:
        return None
    results = [report.read_module(path) for path in paths]
    summary_path = Path(out_dir).parent / "functions.md"
    report.write_summary(
        results, summary_path, patch2019_note=patch2019_note
    )
    return summary_path


def _run_one(args: argparse.Namespace, out_dir: Path, show_address: int | None) -> int:
    try:
        target = resolve_target(
            args.module,
            ref_root=Path(args.ref),
            ours_root=Path(args.ours),
            ref_set=args.ref_set,
        )
        if args.from_cache:
            result = recompute_derived(
                target,
                out_dir=out_dir,
                ref_root=Path(args.ref),
                ours_root=Path(args.ours),
            )
        else:
            result = run_module(
                target,
                out_dir=out_dir,
                ref_root=Path(args.ref),
                ours_root=Path(args.ours),
                reuse=not getattr(args, "no_reuse", False),
            )
    except _MODULE_ERRORS as exc:
        print(f"{args.module}: {exc}", file=sys.stderr)
        return 2

    if args.from_cache:
        counts = {}
        for row in result.rows:
            if row.derived:
                counts[row.derived] = counts.get(row.derived, 0) + 1
        summary = "; ".join(
            f"{status} {counts.get(status, 0)}"
            for status in derived.DERIVED_STATUSES
        )
        print(f"{result.module}: derived {summary}")
        if result.proof_counts is not None:
            self_confirmed, circular = result.proof_counts
            exact = sum(1 for row in result.rows if row.status == "EXACT")
            print(
                "  "
                + matched.summary_line(
                    exact,
                    matched=counts.get(matched.EXACT_MATCHED, 0),
                    self_confirmed=self_confirmed,
                    circular=circular,
                )
            )
        _summary_from_csvs(
            out_dir, patch2019_note=args.ref_set == "patch2019"
        )
        return 0

    if show_address is not None:
        if not _show(result, out_dir, show_address):
            return 2
    else:
        _print_result(result)
    # The module CSV and MD are on disk now; regenerate the summary row from
    # them so a single-module run never leaves a hand-maintained table.
    _summary_from_csvs(out_dir, patch2019_note=args.ref_set == "patch2019")
    return 0 if result.closed else 1


def _one_line(result: report.ModuleResult) -> str:
    """Compact progress line for a finished module."""
    counts = _counts(result)
    return (
        f"ref={result.ref_count} EXACT={counts['EXACT']} "
        f"DIFF={counts['DIFF']} AMBIGUOUS={counts['AMBIGUOUS']}"
    )


def _gate_target(
    target: Target,
    out_dir: Path,
    ref_root: Path,
    ours_root: Path,
    reuse: bool = True,
) -> report.ModuleResult:
    """Gate one module and write its CSV/MD; always returns a result.

    Module-level so a ``ProcessPoolExecutor`` worker can be pickled. A setup
    failure becomes the ``UNAVAILABLE`` result the sequential path records.
    """
    try:
        return run_module(
            target,
            out_dir=out_dir,
            ref_root=ref_root,
            ours_root=ours_root,
            reuse=reuse,
        )
    except _MODULE_ERRORS as exc:
        unavailable = report.ModuleResult(
            target.name, (), (), (), 0, False, unavailable=str(exc),
            ref_set=target.ref_set,
        )
        report.write_module_csv(unavailable, Path(out_dir))
        report.write_module_md(unavailable, Path(out_dir))
        return unavailable


def _run_all_parallel(
    targets: list[Target],
    out_dir: Path,
    args: argparse.Namespace,
    jobs: int,
) -> list[report.ModuleResult]:
    """Gate every module in a process pool, keeping the target order.

    Sizing, from the machine this gate runs on (2026-11-17): 127.8 GB RAM,
    ~97 GB free; one module worker holds a dump and an image, tens to a few
    hundred MB, never gigabytes. So RAM is not the limit: with 16 logical
    threads (i5-14400F, 6 P-cores + 4 E-cores) use about 6 workers. Past ~8 the
    workers contend for cache and clock and the gain stops being linear. Each
    worker is a process, not a thread: the gate is CPU-bound Python, and a
    module must keep its own DataSig memo (see docs/reconstruction.md).
    """
    import concurrent.futures

    by_module: dict[str, report.ModuleResult] = {}
    total = len(targets)
    pool = concurrent.futures.ProcessPoolExecutor(max_workers=jobs)
    try:
        futures = {
            pool.submit(
                _gate_target,
                target,
                Path(out_dir),
                Path(args.ref),
                Path(args.ours),
                not getattr(args, "no_reuse", False),
            ): target
            for target in targets
        }
        for done in concurrent.futures.as_completed(futures):
            target = futures[done]
            try:
                result = done.result()
            except Exception as exc:  # noqa: BLE001 - a worker bug, not a verdict
                raise SetupError(
                    f"{target.name}: gate worker failed: {exc!r}"
                ) from exc
            by_module[result.module] = result
            print(
                f"[{len(by_module)}/{total}] {result.module}: "
                f"{'UNAVAILABLE' if result.unavailable else _one_line(result)}",
                file=sys.stderr,
                flush=True,
            )
    except concurrent.futures.process.BrokenProcessPool as exc:
        # A dead worker invalidates every later result; do not report a table
        # of UNAVAILABLE modules over published CSVs.
        _stop_pool(pool)
        raise SetupError(f"worker pool broke: {exc}") from exc
    except KeyboardInterrupt:
        # The first Ctrl+C must stop the run, not wait for hour-long modules.
        _stop_pool(pool)
        raise
    except BaseException:
        _stop_pool(pool)
        raise
    else:
        pool.shutdown()
    return [by_module[target.name] for target in targets if target.name in by_module]


def _stop_pool(pool) -> None:
    """Abort the pool: drop queued modules and terminate the workers.

    ``shutdown(cancel_futures=True)`` only drops work that was never handed to
    a worker, and a module already running would finish minutes later and write
    its CSV after the run was aborted. An abort therefore terminates the worker
    processes; nothing they were writing is kept.
    """
    try:
        pool.shutdown(wait=False, cancel_futures=True)
    except Exception:  # noqa: BLE001 - an already broken pool
        pass
    processes = getattr(pool, "_processes", None) or {}
    for process in list(processes.values()):
        try:
            process.terminate()
        except Exception:  # noqa: BLE001 - already gone
            pass


def _run_all(args: argparse.Namespace, out_dir: Path) -> int:
    try:
        targets = all_targets(
            ref_root=Path(args.ref),
            ours_root=Path(args.ours),
            ref_set=args.ref_set,
        )
    except _MODULE_ERRORS as exc:
        print(str(exc), file=sys.stderr)
        return 2

    if not targets:
        print("no ref targets discovered", file=sys.stderr)
        return 2

    jobs = max(1, int(getattr(args, "jobs", 1)))
    reuse = not getattr(args, "no_reuse", False)
    if jobs > 1 and len(targets) > 1:
        try:
            results = _run_all_parallel(targets, out_dir, args, jobs)
        except _MODULE_ERRORS as exc:
            print(str(exc), file=sys.stderr)
            return 2
    else:
        results = [
            _gate_target(target, Path(out_dir), Path(args.ref), Path(args.ours), reuse)
            for target in targets
        ]

    summary_path = Path(out_dir).parent / "functions.md"
    report.write_summary(
        results,
        summary_path,
        patch2019_note=args.ref_set == "patch2019",
    )
    for result in results:
        if result.unavailable:
            print(f"{result.module}: UNAVAILABLE: {result.unavailable}")
        else:
            _print_result(result)
    print(summary_path)
    return (
        0
        if all(result.closed and not result.unavailable for result in results)
        else 1
    )


def main(argv: list[str] | None = None) -> int:
    """Run the gate; returns the process exit code."""
    args = _parser().parse_args(argv)
    out_dir = Path(args.out)

    if args.jobs < 1:
        print("--jobs must be at least 1", file=sys.stderr)
        return 2
    if args.jobs > 1 and args.module:
        print(
            f"--jobs {args.jobs}: one module runs on one process",
            file=sys.stderr,
        )
    if args.from_cache and getattr(args, "no_reuse", False):
        print(
            "--from-cache and --no-reuse are mutually exclusive",
            file=sys.stderr,
        )
        return 2
    if args.from_cache:
        print(
            "--from-cache reuses the cached verdicts without a cache-key "
            "check; use a plain run for acceptance",
            file=sys.stderr,
        )
    if args.module and args.all:
        print("--module and --all are mutually exclusive", file=sys.stderr)
        return 2
    if not args.module and not args.all:
        print("either --module or --all is required", file=sys.stderr)
        return 2
    if args.from_cache and not args.module:
        print("--from-cache requires --module", file=sys.stderr)
        return 2
    if args.from_cache and args.show is not None:
        print("--from-cache and --show are mutually exclusive", file=sys.stderr)
        return 2

    show_address: int | None = None
    if args.show is not None:
        if not args.module:
            print("--show requires --module", file=sys.stderr)
            return 2
        show_address = _parse_address(args.show)
        if show_address is None:
            print("--show requires an address, e.g. --show 0x10001000", file=sys.stderr)
            return 2

    if args.all:
        return _run_all(args, out_dir)
    return _run_one(args, out_dir, show_address)
