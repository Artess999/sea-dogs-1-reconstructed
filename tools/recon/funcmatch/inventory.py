"""Target registry, ref/our images, IDA inventory and the fresh-dump guard.

The ref side comes from the IDA dump (``ref/rea/ida``); the our side comes
from the IDA dump of the our build (``ref/rea-ours/ida``). The dump is a local
cache, so it can outlive the binary it was made from: ``validate_our_dump``
compares the recorded sha256 with the current build before anything is read.
"""

from __future__ import annotations

import hashlib
import json
import sys
from dataclasses import dataclass, replace
from pathlib import Path

import pefile

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import compare  # noqa: E402
import dmc_original  # noqa: E402
import order  # noqa: E402
import our_extents  # noqa: E402

from .errors import SetupError, StaleDumpError  # noqa: E402

DEFAULT_OURS = Path(r"D:\work\k3\drive_v2")

#: The two reference sets: the recovered originals and the 2019 fan-patch.
REF_SETS = ("recovered", "patch2019")

#: Metadata-patched analysis copies of the recovered originals.
_RECOVERED_DIR = "dmc-original"

_ENGINE = "engine"
_SEA_OPERATOR = "sea_operator"
_NET = "net"

#: Case-insensitive lookup of a 2019 module's verified load base.
_RECOVERED_BASES = {
    module.casefold(): base for module, (_, base) in dmc_original.REFERENCE.items()
}

#: The four modules for which the 2019 fan-patch is a distinct reference. Every
#: other module keeps its normal (2007) ``ref`` even under ``patch2019``.
PATCH2019_MODULES = frozenset(_RECOVERED_BASES)


def validate_ref_set(ref_set: str) -> None:
    """Raise :class:`SetupError` unless *ref_set* is a known reference set."""
    if ref_set not in REF_SETS:
        raise SetupError(
            f"unknown ref set {ref_set!r}; expected one of {', '.join(REF_SETS)}"
        )


def is_patch2019_witness(module: str, ref_set: str) -> bool:
    """True only for a 2019 target explicitly measured against the fan-patch."""
    return ref_set == "patch2019" and module.casefold() in PATCH2019_MODULES


#: Raw read/parse failures that must become a module setup error.
_READ_ERRORS = (OSError, ValueError, KeyError, TypeError, pefile.PEFormatError)


@dataclass(frozen=True)
class Target:
    name: str
    ref_path: Path
    our_path: Path
    map_path: Path | None
    ref_dump: Path
    our_dump: Path
    base_override: int | None = None
    ref_set: str = "recovered"


@dataclass(frozen=True)
class Inventory:
    target: Target
    ref_image: compare.Image
    our_image: compare.Image
    ref: list[order.RefFunc]
    our: list[order.OurFunc]
    ref_body: dict[int, bytes]
    our_body: dict[int, bytes]
    our_evidenced: frozenset[int] = frozenset()
    witness: tuple[int, ...] = ()


def _existing_child(directory: Path, name: str) -> Path | None:
    """Case-insensitive child lookup, or ``None`` when the directory is absent."""
    if not directory.is_dir():
        return None
    direct = directory / name
    if direct.exists():
        return direct
    wanted = name.lower()
    for child in directory.iterdir():
        if child.name.lower() == wanted:
            return child
    return None


def _ref_binary(module: str, ref_root: Path) -> Path:
    if module.lower() == _ENGINE:
        return _existing_child(ref_root, "ENGINE.exe") or ref_root / "ENGINE.exe"
    return _existing_child(ref_root / "Modules", f"{module}.dll") or (
        ref_root / "Modules" / f"{module}.dll"
    )


def _recovered_base(module: str) -> int | None:
    """The verified load base for a recovered 2019 module, else ``None``."""
    return _RECOVERED_BASES.get(module.casefold())


def _recovered_path(module: str, ref_root: Path) -> Path:
    root = Path(ref_root) / _RECOVERED_DIR
    if module.lower() == _ENGINE:
        return root / "ENGINE.exe"
    return root / "Modules" / f"{module}.dll"


def _recovered_binary(module: str, ref_root: Path) -> Path:
    """Resolve a recovered image; a missing one is a setup error."""
    expected = _recovered_path(module, ref_root)
    found = _existing_child(expected.parent, expected.name)
    if found is None or not found.is_file():
        raise SetupError(
            f"recovered ref: no image for {module} under {expected.parent}"
        )
    return found


def _recovered_dump_root(ref_root: Path) -> Path:
    return Path(ref_root) / "rea-dmc" / "ida"


def _our_binary(module: str, ours_root: Path) -> Path:
    if module.lower() == _ENGINE:
        return _existing_child(ours_root / "ENGINE", "ENGINE.exe") or (
            ours_root / "ENGINE" / "ENGINE.exe"
        )
    return _existing_child(ours_root / "ENGINE" / "modules", f"{module}.dll") or (
        ours_root / "ENGINE" / "modules" / f"{module}.dll"
    )


def _map_path(module: str, ours_root: Path) -> Path | None:
    """Find the module map, allowing the Debug build of SEA_OPERATOR."""
    key = module.lower()
    if key == _SEA_OPERATOR:
        projects = [_existing_child(ours_root, "Sea_operator")]
        config = "Debug"
    elif key == _NET:
        projects = [_existing_child(ours_root, "NET")]
        config = "Release"
    else:
        projects = (
            [child for child in ours_root.iterdir() if child.is_dir()]
            if ours_root.is_dir()
            else []
        )
        config = "Release"

    matches: list[Path] = []
    for project in projects:
        if project is None:
            continue
        config_dir = _existing_child(project, config)
        if config_dir is None or not config_dir.is_dir():
            continue
        matches.extend(
            path for path in config_dir.glob("*.map") if path.stem.lower() == key
        )
    if not matches:
        return None
    return sorted(matches, key=lambda path: (len(path.parts), str(path)))[0]


def _dump_dir(module: str, root: Path, label: str) -> Path:
    found = _existing_child(root, module)
    if found is None or not found.is_dir():
        raise SetupError(f"{label}: no dump for {module} under {root}")
    return found


def resolve_target(
    module: str,
    *,
    ref_root: Path = Path("ref"),
    ours_root: Path = DEFAULT_OURS,
    ref_dump_root: Path = Path("ref/rea/ida"),
    our_dump_root: Path = Path("ref/rea-ours/ida"),
    ref_set: str = "recovered",
) -> Target:
    """Resolve the binaries, optional map and dump directories for a module.

    The four 2019 modules are accepted against the recovered originals under
    ``<ref_root>/dmc-original`` with their IDA dumps in
    ``<ref_root>/rea-dmc/ida``. Their true load base differs from the PE
    header's preferred base, so it is carried as ``base_override``. The 2019
    fan-patch remains reachable only through ``ref_set="patch2019"``.
    """
    validate_ref_set(ref_set)

    base = _recovered_base(module)
    recovered = ref_set == "recovered" and base is not None
    if recovered:
        ref_path = _recovered_binary(module, ref_root)
        ref_dump = _dump_dir(
            module, _recovered_dump_root(ref_root), "recovered ref"
        )
    else:
        ref_path = _ref_binary(module, ref_root)
        ref_dump = _dump_dir(module, ref_dump_root, "ref")

    return Target(
        name=module,
        ref_path=ref_path,
        our_path=_our_binary(module, ours_root),
        map_path=_map_path(module, ours_root),
        ref_dump=ref_dump,
        our_dump=_dump_dir(module, our_dump_root, "our"),
        base_override=base if recovered else None,
        ref_set=ref_set,
    )


def _read_json(path: Path, label: str) -> object:
    try:
        return json.loads(path.read_text(encoding="utf-8"))
    except (OSError, ValueError) as exc:
        raise SetupError(f"{label}: cannot read {path}: {exc}") from exc


def validate_our_dump(target: Target) -> None:
    """Fail unless our dump was made by the same analyser from the same binary."""
    ref_manifest = _read_json(target.ref_dump / "manifest.json", "ref manifest")
    our_manifest = _read_json(target.our_dump / "manifest.json", "our manifest")
    if not isinstance(ref_manifest, dict) or not isinstance(our_manifest, dict):
        raise SetupError("manifest.json must contain an object")

    if ref_manifest.get("tool_version") != our_manifest.get("tool_version"):
        raise SetupError(
            "dump tool_version mismatch: "
            f"ref={ref_manifest.get('tool_version')!r} "
            f"our={our_manifest.get('tool_version')!r}"
        )
    ref_analyser = ref_manifest.get("analyser") or {}
    our_analyser = our_manifest.get("analyser") or {}
    if ref_analyser.get("version") != our_analyser.get("version"):
        raise SetupError(
            "dump analyser version mismatch: "
            f"ref={ref_analyser.get('version')!r} "
            f"our={our_analyser.get('version')!r}"
        )

    try:
        payload = target.our_path.read_bytes()
    except OSError as exc:
        raise SetupError(f"cannot read our binary {target.our_path}: {exc}") from exc
    digest = hashlib.sha256(payload).hexdigest()
    if our_manifest.get("sha256") != digest:
        raise StaleDumpError(
            f"our dump is stale for {target.our_path}: "
            f"manifest={our_manifest.get('sha256')!r} binary={digest}"
        )

    ref_expected = ref_manifest.get("sha256")
    if ref_expected is not None:
        try:
            ref_payload = target.ref_path.read_bytes()
        except OSError as exc:
            raise SetupError(
                f"cannot read ref binary {target.ref_path}: {exc}"
            ) from exc
        ref_digest = hashlib.sha256(ref_payload).hexdigest()
        if ref_expected != ref_digest:
            raise SetupError(
                f"ref dump does not match {target.ref_path}: "
                f"manifest={ref_expected!r} binary={ref_digest}"
            )


def _address(value: object) -> int:
    if isinstance(value, int):
        return value
    return int(str(value), 16)


def _procedures(path: Path, label: str) -> list[dict]:
    document = _read_json(path, label)
    if not isinstance(document, list):
        raise SetupError(f"{label}: {path} must contain a list")
    return [item for item in document if isinstance(item, dict)]


def _procedure_addresses(path: Path, label: str) -> list[int]:
    return [_address(item["addr"]) for item in _procedures(path, label) if "addr" in item]


def witness_functions(target: Target) -> tuple[int, ...]:
    """Addresses Ghidra found that IDA's authoritative inventory does not cover.

    Ghidra often splits a tail chunk or a shared arm inside an IDA function.
    Such an interior address is already inside a body the authoritative
    inventory accounts for, so it is not a coverage gap; only a Ghidra start
    outside every IDA body is a genuine missing-body witness.
    """
    ida_entries = _procedures(
        target.ref_dump / "procedures.json", "ref IDA procedures"
    )
    ida_starts = {
        _address(item["addr"]) for item in ida_entries if "addr" in item
    }
    ida_ranges = sorted(
        (
            _address(item["addr"]),
            _address(item["addr"]) + _address(item.get("size", 0)),
        )
        for item in ida_entries
        if "addr" in item
    )
    ghidra_root = target.ref_dump.parent.parent / "ghidra"
    ghidra_dir = _existing_child(ghidra_root, target.name)
    if ghidra_dir is None or not ghidra_dir.is_dir():
        return ()
    path = ghidra_dir / "procedures.json"
    if not path.is_file():
        return ()
    ghidra = _procedure_addresses(path, "ref Ghidra procedures")

    def covered(address: int) -> bool:
        for start, end in ida_ranges:
            if start > address:
                break
            if start <= address < end:
                return True
        return False

    return tuple(
        sorted(
            address
            for address in set(ghidra) - ida_starts
            if not covered(address)
        )
    )


def load_pseudocode(dump_dir: Path, addr: int) -> str | None:
    """Return the decompiler text, or ``None`` on a recorded failure."""
    functions = Path(dump_dir) / "pseudocode" / "functions"
    source = functions / f"{addr:X}.c"
    if not source.is_file():
        return None
    try:
        return source.read_text(encoding="utf-8", errors="replace")
    except OSError as exc:
        raise SetupError(f"pseudocode: cannot read {source}: {exc}") from exc


def load_ref_image(target: Target) -> compare.Image:
    image = compare.load_image(target.ref_path)
    if target.base_override is None:
        return image
    return replace(image, image_base=target.base_override)


def load_our_image(target: Target) -> compare.Image:
    return compare.load_image(target.our_path)


def _ref_boundary_marker(target: Target) -> Path:
    """Marker written next to a ref dump whose boundaries were repaired."""
    return target.ref_dump / 'boundary-corrections.txt'


def _load_our_functions(target: Target) -> tuple[list[order.OurFunc], set[int]]:
    """Our functions with their sizes, and the addresses whose size came from an
    object record (a rejected extent keeps the dump size and is not listed)."""
    procedures = _procedures(target.our_dump / "procedures.json", "our procedures")
    enriched: dict[int, order.OurFunc] = {}
    extents: dict[int, tuple[int, str]] = {}
    if target.map_path is not None:
        for func in order.our_functions(target.map_path, target.our_path):
            enriched[func.addr] = func
        try:
            extents, _counters = our_extents.extents(
                target.map_path, target.map_path.parent, target.our_path
            )
        except (OSError, ValueError):
            extents = {}

    dump_starts = sorted(
        _address(item["addr"]) for item in procedures if "addr" in item
    )
    next_start = {
        addr: dump_starts[index + 1]
        for index, addr in enumerate(dump_starts)
        if index + 1 < len(dump_starts)
    }
    # Sizes from the object record change the body-set keys and can permute
    # duplicate classes; that is only safe where the ref dump was repaired to
    # the same boundaries. Elsewhere the dump size stays the verdict input and
    # the extent is not reused as ref-repair evidence either: `applied` is empty
    # without the marker, so both re-extensions are off for those modules.
    apply_sizes = _ref_boundary_marker(target).exists()
    applied: dict[int, int] = {}
    result: list[order.OurFunc] = []
    for item in procedures:
        if "addr" not in item:
            continue
        addr = _address(item["addr"])
        size = _address(item.get("size", 0))
        name = str(item.get("name") or f"sub_{addr:X}")
        mapped = enriched.get(addr)
        extent = extents.get(addr)
        if extent is not None and apply_sizes:
            limit = next_start.get(addr)
            fits = limit is None or addr + extent[0] <= limit
            # An IDA split (touch: Execute 285 with 7/8-byte fragments inside)
            # legitimately runs past the next dump start; a name-join error
            # (XINTERFACE: 3 -> 1805) does not and is rejected by the ratio.
            plausible = extent[0] <= size * 2 + 32
            if fits or plausible:
                size = extent[0]
                applied[addr] = size
        if mapped is None:
            result.append(order.OurFunc(addr, size, (name,), ""))
        else:
            result.append(
                order.OurFunc(
                    addr,
                    size,
                    mapped.names or (name,),
                    mapped.unit,
                    mapped.fingerprint,
                )
            )
    # The compiler's extent is authoritative, but only for the functions whose
    # record was actually applied above: an "our" procedure that starts strictly
    # inside such a function is an IDA fragment (the epilogue split off), not a
    # function of its own. When the parent's record was rejected, its fragments
    # are the only cover left, and dropping them would leave the code uncovered
    # (rigging: SAIL::Execute, 2,814 bytes). A function with its own record is
    # never a fragment. Only modules whose ref dump was boundary-repaired may
    # drop anything: elsewhere the ref side still lists its own fragments and
    # dropping ours alone breaks the pairing.
    if apply_sizes:
        own_starts = set(extents)
        applied_ranges = list(applied.items())
        result = [
            func
            for func in result
            if func.addr in own_starts
            or not any(
                start < func.addr < start + size
                for start, size in applied_ranges
            )
        ]
    result.sort(key=lambda func: func.addr)
    # Only the addresses whose size was actually replaced by the record: a
    # refused extent keeps the dump size, and both readers of this set (the
    # ref extension and the pair extension) use it as proof that the size is
    # compiler-derived.
    return result, set(applied)


def _bodies(
    image: compare.Image, funcs: list[order.RefFunc] | list[order.OurFunc]
) -> dict[int, bytes]:
    bodies: dict[int, bytes] = {}
    for func in funcs:
        rva = func.addr - image.image_base
        section = next(
            (
                candidate
                for candidate in image.sections
                if candidate.va
                <= rva
                < candidate.va + max(candidate.vsize, candidate.raw_size)
            ),
            None,
        )
        offset = compare._rva_to_offset(image, rva)
        if offset is None or section is None:
            raise SetupError(
                f"0x{func.addr:08X} is not mapped in {image.path}"
            )
        end = offset + func.size
        raw_end = section.raw_off + section.raw_size
        if end > len(image.data) or end > raw_end:
            raise SetupError(
                f"0x{func.addr:08X} body is short in {image.path}: "
                f"need {func.size} bytes at 0x{offset:X} "
                f"(section raw end 0x{raw_end:X})"
            )
        bodies[func.addr] = image.data[offset:end]
    return bodies


def load_inventory(target: Target) -> Inventory:
    """Validate the our dump and read both inventories with their bodies.

    Every input read or parse failure is normalized to :class:`SetupError`, so
    the CLI can treat a missing/corrupt dump or binary as a setup problem
    (exit 2, or ``UNAVAILABLE`` in ``--all``) instead of a traceback.
    """
    validate_our_dump(target)

    try:
        ref_image = load_ref_image(target)
        our_image = load_our_image(target)
    except SetupError:
        raise
    except (OSError, ValueError, pefile.PEFormatError) as exc:
        raise SetupError(
            f"cannot read image: {target.ref_path} / {target.our_path}: {exc}"
        ) from exc

    try:
        ref = order.ref_functions(target.ref_dump)
    except SetupError:
        raise
    except _READ_ERRORS as exc:
        raise SetupError(
            f"ref procedures: cannot read {target.ref_dump}: {exc}"
        ) from exc

    try:
        our, evidenced = _load_our_functions(target)
    except SetupError:
        raise
    except _READ_ERRORS as exc:
        raise SetupError(
            f"our procedures: cannot read {target.our_dump}: {exc}"
        ) from exc

    try:
        witness = witness_functions(target)
    except SetupError:
        raise
    except _READ_ERRORS as exc:
        raise SetupError(
            f"witness procedures: cannot read {target.ref_dump}: {exc}"
        ) from exc

    ref_body = _bodies(ref_image, ref)
    our_body = _bodies(our_image, our)
    ref, ref_body = _extend_ref_from_our(
        ref, ref_body, our, our_body, ref_image, evidenced
    )

    return Inventory(
        target=target,
        ref_image=ref_image,
        our_image=our_image,
        ref=ref,
        our=our,
        ref_body=ref_body,
        our_body=our_body,
        our_evidenced=frozenset(evidenced),
        witness=witness,
    )


def _image_bytes(image: compare.Image, addr: int, size: int) -> bytes | None:
    """Raw bytes at ``addr`` from the image, within the declaring section."""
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
    raw_end = section.raw_off + section.raw_size
    if end > len(image.data) or end > raw_end:
        return None
    return image.data[offset:end]


def _extend_ref_from_our(
    ref: list[order.RefFunc],
    ref_body: dict[int, bytes],
    our: list[order.OurFunc],
    our_body: dict[int, bytes],
    ref_image: compare.Image,
    evidenced: set[int],
) -> tuple[list[order.RefFunc], dict[int, bytes]]:
    """Lengthen a ref function when our **object record** proves it is longer.

    Fail-closed conditions, all required:

    - the our-side size comes from the compiler's object record (``evidenced``),
      never from a dump fallback;
    - the same start address in both images;
    - our body extends the ref body byte for byte;
    - the ref image really contains those extra bytes inside the declaring
      section's raw data;
    - the new end does not reach the next ref function's start.
    """
    by_addr = {func.addr: func for func in our}
    starts = sorted(func.addr for func in ref)
    position_of = {addr: index for index, addr in enumerate(starts)}
    bodies = dict(ref_body)
    adjusted: list[order.RefFunc] = []
    for func in ref:
        other = by_addr.get(func.addr)
        next_start = starts[position_of[func.addr] + 1] if position_of[func.addr] + 1 < len(starts) else None
        if (
            other is not None
            and other.addr in evidenced
            and other.size > func.size
            and (next_start is None or func.addr + other.size <= next_start)
        ):
            current = bodies.get(func.addr, b'')
            larger = our_body.get(func.addr, b'')
            if larger[: len(current)] == current and len(larger) > len(current):
                extra = _image_bytes(
                    ref_image, func.addr + len(current), len(larger) - len(current)
                )
                if extra is not None and extra == larger[len(current):]:
                    func = replace(func, size=other.size)
                    bodies[func.addr] = larger
        adjusted.append(func)
    return adjusted, bodies
