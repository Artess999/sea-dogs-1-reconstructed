"""Compare ref and our function/object order for Phase B layout work.

The ref side comes from an offline IDA dump (``tools/rea-dump``):
``procedures.json`` for addresses/sizes/names and ``asm/<addr>.asm`` for the
source-file references that identify a translation unit. The our side comes
from the linker ``.map`` of the same module built with ``-Map``.

The tool reports:
  * matched functions and the ref-minus-our address delta;
  * runs of constant delta (layout blocks that are already aligned);
  * the first divergence and the byte shift between runs;
  * the order of translation units on both sides;
  * unmatched functions, which are reported as unknown, never as absent.

usage:
  python tools/recon/order.py --module TOUCH
  python tools/recon/order.py --module TOUCH --ours .
  python tools/recon/order.py --module TOUCH --map path/to/TOUCH.map
"""

from __future__ import annotations

import argparse
import csv
import hashlib
import json
import re
import sys
from dataclasses import dataclass, field
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))



ROOT = Path(__file__).resolve().parents[2]
DEFAULT_OURS = ROOT

import sd1_paths  # noqa: E402

_SOURCE_RE = re.compile(r'"([^"\r\n]*\.(?:cpp|cc|cxx|c|hpp|h|inl))"', re.IGNORECASE)
_MAP_BASE_RE = re.compile(r"Preferred load address is ([0-9a-fA-F]+)")
_MAP_SYMBOL_RE = re.compile(
    r"^\s+([0-9a-fA-F]{4}):([0-9a-fA-F]{8})\s+(\S+)\s+([0-9a-fA-F]{8})\s?(.*)$"
)
_CODE_CLASS = 0x20
_EXEC_CLASS = 0x20000000


@dataclass(frozen=True)
class RefFunc:
    addr: int
    size: int
    name: str
    files: frozenset[str] = field(default_factory=frozenset)
    fingerprint: str = ""
    names: tuple[str, ...] = ()


@dataclass(frozen=True)
class OurFunc:
    addr: int
    size: int
    names: tuple[str, ...]
    unit: str
    fingerprint: str = ""


@dataclass(frozen=True)
class Pair:
    ref: RefFunc
    our: OurFunc
    by: str = "name"


@dataclass(frozen=True)
class Run:
    delta: int
    pairs: tuple[Pair, ...]

    @property
    def count(self) -> int:
        return len(self.pairs)

    @property
    def start_our(self) -> int:
        return min(p.our.addr for p in self.pairs)

    @property
    def end_our(self) -> int:
        return max(p.our.addr + p.our.size for p in self.pairs)

    @property
    def start_ref(self) -> int:
        return min(p.ref.addr for p in self.pairs)

    @property
    def end_ref(self) -> int:
        return max(p.ref.addr + p.ref.size for p in self.pairs)
@dataclass(frozen=True)
class UnitBlock:
    unit: str
    start: int
    end: int


def _stem(path: str) -> str:
    name = re.split(r"[\\/]", path)[-1]
    return name.rsplit(".", 1)[0].lower()


_ASM_LINE = re.compile(r"^0x[0-9a-fA-F]+:\s+([a-zA-Z][a-zA-Z0-9_]*)")


def _hash_mnemonics(mnemonics: list[str]) -> str:
    if not mnemonics:
        return ""
    return hashlib.sha1(" ".join(mnemonics).encode("ascii", "ignore")).hexdigest()[:16]


def asm_fingerprint(text: str) -> str:
    """Fingerprint an IDA assembly listing by its mnemonic sequence."""
    data_directives = {
        "db", "dw", "dd", "dq", "dt", "align", "assume", "public",
        "extrn", "proc", "endp", "segment", "ends", "org",
    }
    mnemonics = []
    for line in text.splitlines():
        match = _ASM_LINE.match(line.strip())
        if match and match.group(1).lower() not in data_directives:
            mnemonics.append(match.group(1).lower())
    return _hash_mnemonics(mnemonics)


def bytes_fingerprint(data: bytes, addr: int) -> str:
    """Fingerprint our function bytes by the capstone mnemonic sequence."""
    from capstone import CS_ARCH_X86, CS_MODE_32, Cs

    md = Cs(CS_ARCH_X86, CS_MODE_32)
    return _hash_mnemonics([ins.mnemonic for ins in md.disasm(data, addr)])


def trim_padding(data: bytes, start: int, size: int) -> int:
    """Return the function length without trailing MSVC 0xCC padding."""
    end = min(len(data), start + size)
    if end <= start:
        return 0
    length = end - start
    while length > 1 and data[start + length - 1] == 0xCC:
        length -= 1
    return length


def parse_source_refs(text: str) -> set[str]:
    """Return source-file stems referenced by quoted strings in IDA assembly."""
    return {_stem(m.group(1)) for m in _SOURCE_RE.finditer(text)}


def _load_aliases(dump_dir: Path) -> dict[int, tuple[str, ...]]:
    """Return ``address -> Ghidra names`` from a dump's crosscheck, if any."""
    try:
        document = json.loads(
            (Path(dump_dir) / "crosscheck.json").read_text(encoding="utf-8")
        )
    except (OSError, json.JSONDecodeError):
        return {}
    aliases: dict[int, list[str]] = {}
    for entry in document.get("name_aliases", []):
        try:
            address = int(str(entry["address"]), 16)
        except (KeyError, TypeError, ValueError):
            continue
        name = entry.get("ghidra")
        if name:
            aliases.setdefault(address, []).append(str(name))
    return {
        address: tuple(dict.fromkeys(names))
        for address, names in aliases.items()
    }


def ref_functions(dump_dir: Path) -> list[RefFunc]:
    data = json.loads((dump_dir / "procedures.json").read_text(encoding="utf-8"))
    aliases = _load_aliases(dump_dir)
    asm_dir = dump_dir / "asm"
    funcs: list[RefFunc] = []
    for item in data:
        addr = int(str(item["addr"]), 16) if not isinstance(item["addr"], int) else item["addr"]
        size = int(str(item["size"]), 16) if not isinstance(item["size"], int) else item["size"]
        name = str(item.get("name") or f"sub_{addr:X}")
        files: set[str] = set()
        fingerprint = ""
        asm = asm_dir / f"{addr:X}.asm"
        text = None
        if asm.exists():
            text = asm.read_text(encoding="utf-8", errors="replace")
            fingerprint = asm_fingerprint(text)
        if "files" in item:
            files = {
                _stem(str(path)) for path in (item.get("files") or [])
            }
        elif text is not None:
            files = parse_source_refs(text)
        funcs.append(
            RefFunc(
                addr,
                size,
                name,
                frozenset(files),
                fingerprint,
                aliases.get(addr, ()),
            )
        )
    funcs.sort(key=lambda f: f.addr)
    return funcs


def our_functions_from_map(map_text: str, code_ranges: list[tuple[int, int]]) -> list[OurFunc]:
    """Parse Publics by Value into unique code addresses with inferred sizes."""
    base = None
    match = _MAP_BASE_RE.search(map_text)
    if match:
        base = int(match.group(1), 16)
    if base is None:
        raise ValueError("map has no 'Preferred load address'")

    in_publics = False
    groups: dict[int, dict] = {}
    for line in map_text.splitlines():
        if "Publics by Value" in line:
            in_publics = True
            continue
        if not in_publics:
            continue
        if line.strip().startswith("entry point at"):
            break
        match = _MAP_SYMBOL_RE.match(line)
        if not match:
            continue
        absolute = int(match.group(4), 16)
        if absolute == 0:
            continue
        if not _in_ranges(absolute, code_ranges):
            continue
        name = match.group(3)
        rest = match.group(5).strip().split()
        unit = rest[-1] if rest else "?"
        if unit.startswith("<") or unit.lower().endswith(".dll"):
            continue
        group = groups.setdefault(absolute, {"names": [], "unit": unit})
        group["names"].append(name)
        if group["unit"] in ("?", "") and unit not in ("?", ""):
            group["unit"] = unit

    addresses = sorted(groups)
    funcs: list[OurFunc] = []
    for index, addr in enumerate(addresses):
        end = addresses[index + 1] if index + 1 < len(addresses) else _range_end(addr, code_ranges)
        group = groups[addr]
        funcs.append(
            OurFunc(
                addr=addr,
                size=max(0, end - addr),
                names=tuple(group["names"]),
                unit=group["unit"],
            )
        )
    return funcs


def our_functions_from_all_symbols(
    map_text: str, code_ranges: list[tuple[int, int]]
) -> list[OurFunc]:
    """Function symbols from **both** map sections, with inferred sizes.

    ``Publics by Value`` alone misses static and COMDAT functions (532 of the
    1,564 in the our-side dump for battle_interface). The map lists them under
    ``Static symbols`` with the same layout; the function flag is ``f`` in the
    token after the absolute address. Data symbols carry no flag and are not
    functions.
    """
    base = None
    match = _MAP_BASE_RE.search(map_text)
    if match:
        base = int(match.group(1), 16)
    if base is None:
        raise ValueError("map has no 'Preferred load address'")

    groups: dict[int, dict] = {}
    boundaries: set[int] = set()
    for line in map_text.splitlines():
        match = _MAP_SYMBOL_RE.match(line)
        if not match:
            continue
        absolute = int(match.group(4), 16)
        if absolute == 0 or not _in_ranges(absolute, code_ranges):
            continue
        boundaries.add(absolute)
        rest = match.group(5).strip().split()
        if not rest or rest[0].lower() != "f":
            continue
        unit = rest[-1] if len(rest) > 1 else "?"
        if unit.startswith("<") or unit.lower().endswith(".dll"):
            continue
        group = groups.setdefault(absolute, {"names": [], "unit": unit})
        group["names"].append(match.group(3))
        if group["unit"] in ("?", "") and unit not in ("?", ""):
            group["unit"] = unit

    addresses = sorted(groups)
    ordered_boundaries = sorted(boundaries)
    position_of = {addr: index for index, addr in enumerate(ordered_boundaries)}
    funcs: list[OurFunc] = []
    for addr in addresses:
        position = position_of[addr] + 1
        end = (
            ordered_boundaries[position]
            if position < len(ordered_boundaries)
            else _range_end(addr, code_ranges)
        )
        group = groups[addr]
        funcs.append(
            OurFunc(
                addr=addr,
                size=max(0, end - addr),
                names=tuple(group["names"]),
                unit=group["unit"],
            )
        )
    return funcs


def our_functions_all(map_path: Path, dll_path: Path) -> list[OurFunc]:
    """``our_functions`` over both map sections (publics and statics)."""
    import pefile

    data = dll_path.read_bytes()
    pe = pefile.PE(str(dll_path), fast_load=True)
    image_base = pe.OPTIONAL_HEADER.ImageBase
    sections: list[tuple[int, int, int, int]] = []
    for section in pe.sections:
        flags = section.Characteristics
        if flags & (_CODE_CLASS | _EXEC_CLASS):
            start = image_base + section.VirtualAddress
            end = start + max(section.Misc_VirtualSize, section.SizeOfRawData)
            sections.append((start, end, section.PointerToRawData, section.SizeOfRawData))
    pe.close()
    if not sections:
        raise ValueError(f"no code sections in {dll_path}")

    funcs = our_functions_from_all_symbols(
        map_path.read_text(encoding="latin-1", errors="replace"),
        [(start, end) for start, end, _, _ in sections],
    )
    result: list[OurFunc] = []
    for func in funcs:
        located = next((s for s in sections if s[0] <= func.addr < s[1]), None)
        if located is None:
            result.append(func)
            continue
        start, _, raw, raw_size = located
        offset = raw + (func.addr - start)
        available = min(func.size, max(0, raw_size - (func.addr - start)))
        length = trim_padding(data, offset, available)
        body = data[offset:offset + length]
        result.append(
            OurFunc(
                addr=func.addr,
                size=length or func.size,
                names=func.names,
                unit=func.unit,
                fingerprint=bytes_fingerprint(body, func.addr),
            )
        )
    return result


def _in_ranges(value: int, ranges: list[tuple[int, int]]) -> bool:
    return any(start <= value < end for start, end in ranges)


def _range_end(value: int, ranges: list[tuple[int, int]]) -> int:
    for start, end in ranges:
        if start <= value < end:
            return end
    return value


def our_functions(map_path: Path, dll_path: Path) -> list[OurFunc]:
    import pefile

    data = dll_path.read_bytes()
    pe = pefile.PE(str(dll_path), fast_load=True)
    image_base = pe.OPTIONAL_HEADER.ImageBase
    sections: list[tuple[int, int, int, int]] = []
    for section in pe.sections:
        flags = section.Characteristics
        if flags & (_CODE_CLASS | _EXEC_CLASS):
            start = image_base + section.VirtualAddress
            end = start + max(section.Misc_VirtualSize, section.SizeOfRawData)
            sections.append((start, end, section.PointerToRawData, section.SizeOfRawData))
    pe.close()
    if not sections:
        raise ValueError(f"no code sections in {dll_path}")

    funcs = our_functions_from_map(
        map_path.read_text(encoding="latin-1", errors="replace"),
        [(start, end) for start, end, _, _ in sections],
    )

    result: list[OurFunc] = []
    for func in funcs:
        located = next((s for s in sections if s[0] <= func.addr < s[1]), None)
        if located is None:
            result.append(func)
            continue
        start, _, raw, raw_size = located
        offset = raw + (func.addr - start)
        available = min(func.size, max(0, raw_size - (func.addr - start)))
        length = trim_padding(data, offset, available)
        body = data[offset:offset + length]
        result.append(
            OurFunc(
                addr=func.addr,
                size=length or func.size,
                names=func.names,
                unit=func.unit,
                fingerprint=bytes_fingerprint(body, func.addr),
            )
        )
    return result


def match_exact(ref: list[RefFunc], ours: list[OurFunc]) -> list[Pair]:
    """Match by mangled name, preferring exact case, then case-insensitive."""
    by_name: dict[str, list[OurFunc]] = {}
    by_lower: dict[str, list[OurFunc]] = {}
    for func in ours:
        for name in func.names:
            by_name.setdefault(name, []).append(func)
            by_lower.setdefault(name.lower(), []).append(func)

    candidates: list[Pair] = []
    used: set[int] = set()
    for func in ref:
        options = []
        for candidate in (func.name, *func.names):
            options = by_name.get(candidate) or by_lower.get(
                candidate.lower()
            )
            if options:
                break
        if not options:
            continue
        for option in options:
            if option.addr not in used:
                candidates.append(Pair(func, option))
                used.add(option.addr)
                break

    candidates.sort(key=lambda p: (p.ref.addr, p.our.addr))
    monotonic: list[Pair] = []
    last_our = -1
    for pair in candidates:
        if pair.our.addr > last_our:
            monotonic.append(pair)
            last_our = pair.our.addr
    return monotonic


def align_by_size(
    ref: list[RefFunc], ours: list[OurFunc], tolerance: int = 0
) -> list[Pair]:
    """Order-preserving alignment of unmatched functions by equal size."""
    n, m = len(ref), len(ours)
    if not n or not m:
        return []
    score = [[0] * (m + 1) for _ in range(n + 1)]
    for i in range(1, n + 1):
        for j in range(1, m + 1):
            best = max(score[i - 1][j], score[i][j - 1])
            if abs(ref[i - 1].size - ours[j - 1].size) <= tolerance:
                best = max(best, score[i - 1][j - 1] + 1)
            score[i][j] = best

    pairs: list[Pair] = []
    i, j = n, m
    while i > 0 and j > 0:
        if (
            abs(ref[i - 1].size - ours[j - 1].size) <= tolerance
            and score[i][j] == score[i - 1][j - 1] + 1
        ):
            pairs.append(Pair(ref[i - 1], ours[j - 1], by="size"))
            i -= 1
            j -= 1
        elif score[i - 1][j] >= score[i][j - 1]:
            i -= 1
        else:
            j -= 1
    pairs.reverse()
    return pairs


def _base_name(name: str) -> str:
    """Drop IDA's duplicate suffix (``_memcpy_0`` -> ``_memcpy``)."""
    return re.sub(r"_\d+$", "", name).lower()


def align_functions(ref: list[RefFunc], ours: list[OurFunc], tolerance: int = 0) -> list[Pair]:
    """Order-preserving global alignment.

    A pair is eligible when the names match (exact or after stripping IDA's
    duplicate suffix) or the sizes are equal (or within ``tolerance``). The
    score prefers names over size, which keeps duplicate CRT symbols such as
    ``_memcpy`` / ``_memcpy_0`` on their positional counterparts instead of
    producing a false shift.
    """
    n, m = len(ref), len(ours)
    if not n or not m:
        return []

    scores = [[0] * (m + 1) for _ in range(n + 1)]
    for i in range(1, n + 1):
        rf = ref[i - 1]
        for j in range(1, m + 1):
            of = ours[j - 1]
            best = max(scores[i - 1][j], scores[i][j - 1])
            bonus = _pair_score(rf, of, tolerance)
            if bonus:
                best = max(best, scores[i - 1][j - 1] + bonus)
            scores[i][j] = best

    pairs: list[Pair] = []
    i, j = n, m
    while i > 0 and j > 0:
        bonus = _pair_score(ref[i - 1], ours[j - 1], tolerance)
        if bonus and scores[i][j] == scores[i - 1][j - 1] + bonus:
            if any(
                _names_match(name, ours[j - 1])
                for name in _ref_names(ref[i - 1])
            ):
                by = "name"
            elif _same_fingerprint(ref[i - 1], ours[j - 1]):
                by = "fingerprint"
            else:
                by = "size"
            pairs.append(Pair(ref[i - 1], ours[j - 1], by=by))
            i -= 1
            j -= 1
        elif scores[i - 1][j] >= scores[i][j - 1]:
            i -= 1
        else:
            j -= 1
    pairs.reverse()
    return pairs


def _names_match(ref_name: str, our: OurFunc) -> bool:
    wanted = {ref_name.lower(), _base_name(ref_name)}
    for name in our.names:
        if name.lower() in wanted or _base_name(name) in wanted:
            return True
    return False


def _ref_names(ref: RefFunc) -> tuple[str, ...]:
    """Return the canonical name followed by every alias."""
    return (ref.name, *ref.names)


def _pair_score(ref: RefFunc, our: OurFunc, tolerance: int) -> int:
    if any(_names_match(name, our) for name in _ref_names(ref)):
        exact = {name.lower() for name in _ref_names(ref)}
        if exact & {name.lower() for name in our.names}:
            return 100
        return 90
    if _same_fingerprint(ref, our):
        return 95
    if ref.size == our.size:
        return 50
    if tolerance and abs(ref.size - our.size) <= tolerance:
        return 40
    return 0


def _same_fingerprint(ref: RefFunc, our: OurFunc) -> bool:
    return bool(ref.fingerprint) and ref.fingerprint == our.fingerprint


def order_symbols(
    ref_funcs: list[RefFunc],
    our_funcs: list[OurFunc],
    pairs: list[Pair],
) -> list[OurFunc]:
    """Return all our functions in ref order, with a stable fallback.

    Monotonic pairs provide most anchors. Functions outside the monotonic
    alignment are paired greedily by name or mnemonic fingerprint (never by
    size alone, to avoid CRT aliases); symbols with no reliable counterpart
    keep their current relative position.
    """
    matched_our = {pair.our.addr for pair in pairs}
    matched_ref = {pair.ref.addr for pair in pairs}
    target: dict[int, int] = {pair.our.addr: pair.ref.addr for pair in pairs}

    unmatched_our = [func for func in our_funcs if func.addr not in matched_our]
    unmatched_ref = [func for func in ref_funcs if func.addr not in matched_ref]

    candidates = []
    for our in unmatched_our:
        for ref in unmatched_ref:
            score = _pair_score(ref, our, 0)
            if score < 90:  # names or fingerprints only
                continue
            candidates.append(
                (score, abs(ref.size - our.size), ref.addr, our.addr, ref, our)
            )
    candidates.sort(key=lambda item: (-item[0], item[1], item[2], item[3]))

    assigned_our: set[int] = set()
    assigned_ref: set[int] = set()
    for _, _, _, _, ref, our in candidates:
        if our.addr in assigned_our or ref.addr in assigned_ref:
            continue
        target[our.addr] = ref.addr
        assigned_our.add(our.addr)
        assigned_ref.add(ref.addr)

    # IDA leaves many inline bodies as sub_*; when exactly one such ref and
    # one unmatched our function share a size, use it as a last anchor.
    for our in unmatched_our:
        if our.addr in assigned_our:
            continue
        same_size_ref = [
            ref
            for ref in unmatched_ref
            if ref.addr not in assigned_ref
            and ref.size == our.size
            and ref.name.startswith("sub_")
        ]
        same_size_our = [
            other
            for other in unmatched_our
            if other.addr not in assigned_our and other.size == our.size
        ]
        if len(same_size_ref) != 1 or len(same_size_our) != 1:
            continue
        target[our.addr] = same_size_ref[0].addr
        assigned_our.add(our.addr)
        assigned_ref.add(same_size_ref[0].addr)

    return sorted(
        our_funcs, key=lambda func: (target.get(func.addr, func.addr), func.addr)
    )


def write_order_file(result: dict, path: Path) -> tuple[Path, int]:
    """Write a complete ``/ORDER:@file`` list in ref order.

    All map names at one address are emitted together, so the linker places
    every alias/COMDAT at the same target position.
    """
    ordered = order_symbols(result["ref"], result["our"], result["pairs"])
    lines: list[str] = []
    seen: set[str] = set()
    for func in ordered:
        for name in func.names:
            if name in seen:
                continue
            seen.add(name)
            lines.append(name)
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text("\n".join(lines) + "\n", encoding="ascii")
    return path, len(lines)



def delta_runs(pairs: list[Pair]) -> list[Run]:
    ordered = sorted(pairs, key=lambda p: p.our.addr)
    runs: list[list[Pair]] = []
    for pair in ordered:
        if runs and (pair.ref.addr - pair.our.addr) == (
            runs[-1][0].ref.addr - runs[-1][0].our.addr
        ):
            runs[-1].append(pair)
        else:
            runs.append([pair])
    return [Run(r[0].ref.addr - r[0].our.addr, tuple(r)) for r in runs]


def unit_blocks(funcs: list[OurFunc]) -> list[UnitBlock]:
    blocks: list[UnitBlock] = []
    for func in sorted(funcs, key=lambda f: f.addr):
        end = func.addr + func.size
        if blocks and blocks[-1].unit == func.unit:
            blocks[-1] = UnitBlock(blocks[-1].unit, blocks[-1].start, end)
        else:
            blocks.append(UnitBlock(func.unit, func.addr, end))
    return blocks


def ref_unit_blocks(
    ref_funcs: list[RefFunc], pairs: list[Pair], unit_lookup: dict[str, str]
) -> list[UnitBlock]:
    """Attribute ref functions to units: matched unit first, then asm files."""
    by_ref = {p.ref.addr: p.our.unit for p in pairs}
    blocks: list[UnitBlock] = []
    for func in sorted(ref_funcs, key=lambda f: f.addr):
        unit = by_ref.get(func.addr)
        if unit is None:
            for stem in sorted(func.files):
                if stem in unit_lookup:
                    unit = unit_lookup[stem]
                    break
        if unit is None:
            unit = "?"
        end = func.addr + func.size
        if blocks and blocks[-1].unit == unit:
            blocks[-1] = UnitBlock(unit, blocks[-1].start, end)
        else:
            blocks.append(UnitBlock(unit, func.addr, end))
    return blocks


def unit_stem(unit: str) -> str:
    return unit.split(":")[-1].rsplit(".", 1)[0].lower()


def lcs_pairs(left: list[str], right: list[str]) -> list[tuple[int, int]]:
    """Longest common subsequence of unit names, as index pairs."""
    n, m = len(left), len(right)
    score = [[0] * (m + 1) for _ in range(n + 1)]
    for i in range(1, n + 1):
        for j in range(1, m + 1):
            if left[i - 1] == right[j - 1]:
                score[i][j] = score[i - 1][j - 1] + 1
            else:
                score[i][j] = max(score[i - 1][j], score[i][j - 1])
    pairs: list[tuple[int, int]] = []
    i, j = n, m
    while i > 0 and j > 0:
        if left[i - 1] == right[j - 1]:
            pairs.append((i - 1, j - 1))
            i -= 1
            j -= 1
        elif score[i - 1][j] >= score[i][j - 1]:
            i -= 1
        else:
            j -= 1
    pairs.reverse()
    return pairs


def _load_map_for(module: str, ours: Path) -> Path:
    try:
        target = sd1_paths.target_name(module)
    except KeyError:
        target = module
    if (ours / "sd1_source").is_dir():
        stem = Path(sd1_paths.target_filename(target)).stem
        for directory in (sd1_paths.analysis_dir(target), sd1_paths.accepted_dir(target)):
            candidate = directory / f"{stem}.map"
            if candidate.is_file():
                return candidate
    matches = [
        p
        for pattern in ("*/analysis/*.map", "*/accepted/*.map", "sd1_source/BUILD/*/*/*.map")
        for p in ours.glob(pattern)
        if p.stem.lower() == module.lower()
    ]
    if not matches:
        raise FileNotFoundError(f"no .map for {module} under {ours}")
    return sorted(matches, key=lambda p: len(p.parts))[0]


def _dll_for(module: str, ours: Path) -> Path:
    try:
        target = sd1_paths.target_name(module)
    except KeyError:
        target = module
    if (ours / "sd1_source").is_dir():
        for candidate in (sd1_paths.analysis_image(target), sd1_paths.accepted_image(target)):
            if candidate.is_file():
                return candidate
    matches = [
        p
        for pattern in ("*/analysis/*.dll", "*/accepted/*.dll", "sd1_source/BUILD/*/*/*.dll")
        for p in ours.glob(pattern)
        if p.stem.lower() == module.lower()
    ]
    if not matches:
        raise FileNotFoundError(f"no dll for {module} under {ours}")
    return matches[0]


def _dump_for(module: str, ref_root: Path) -> Path:
    direct = ref_root / module
    if direct.is_dir():
        return direct
    for child in ref_root.iterdir():
        if child.is_dir() and child.name.lower() == module.lower():
            return child
    raise FileNotFoundError(f"no dump for {module} under {ref_root}")


def analyse(module: str, dump_dir: Path, our_funcs: list[OurFunc]) -> dict:
    ref_funcs = ref_functions(dump_dir)
    pairs = align_functions(ref_funcs, our_funcs)
    runs = delta_runs(pairs)
    stable = [r for r in runs if r.count >= 2]
    isolated = [r for r in runs if r.count == 1]
    our_blocks = unit_blocks(our_funcs)
    unit_lookup: dict[str, str] = {}
    for func in our_funcs:
        unit_lookup.setdefault(unit_stem(func.unit), func.unit)
    ref_blocks = ref_unit_blocks(ref_funcs, pairs, unit_lookup)
    ref_bytes = sum(f.size for f in ref_funcs)
    matched_ref_bytes = sum(p.ref.size for p in pairs)
    return {
        "module": module,
        "ref": ref_funcs,
        "our": our_funcs,
        "pairs": pairs,
        "runs": runs,
        "stable": stable,
        "isolated": isolated,
        "our_blocks": our_blocks,
        "ref_blocks": ref_blocks,
        "coverage": (matched_ref_bytes / ref_bytes) if ref_bytes else 0.0,
    }


def write_outputs(result: dict, out_dir: Path) -> tuple[Path, Path]:
    out_dir.mkdir(parents=True, exist_ok=True)
    module = result["module"]
    csv_path = out_dir / f"{module}.csv"
    md_path = out_dir / f"{module}.md"

    with csv_path.open("w", encoding="utf-8", newline="") as handle:
        writer = csv.writer(handle)
        writer.writerow(
            [
                "our_addr",
                "our_name",
                "our_unit",
                "our_size",
                "ref_addr",
                "ref_name",
                "ref_size",
                "delta",
                "by",
                "ref_files",
            ]
        )
        for pair in result["pairs"]:
            writer.writerow(
                [
                    f"0x{pair.our.addr:08X}",
                    "|".join(pair.our.names),
                    pair.our.unit,
                    f"0x{pair.our.size:X}",
                    f"0x{pair.ref.addr:08X}",
                    pair.ref.name,
                    f"0x{pair.ref.size:X}",
                    f"0x{pair.ref.addr - pair.our.addr:X}",
                    pair.by,
                    "|".join(sorted(pair.ref.files)),
                ]
            )

    runs = result["runs"]
    stable = result["stable"]
    isolated = result["isolated"]
    pairs = result["pairs"]
    ref_funcs = result["ref"]
    our_funcs = result["our"]
    matched_ref = {p.ref.addr for p in pairs}
    matched_our = {p.our.addr for p in pairs}
    unmatched_ref = [f for f in ref_funcs if f.addr not in matched_ref]
    unmatched_our = [f for f in our_funcs if f.addr not in matched_our]

    lines: list[str] = []
    lines.append(f"# Layout order: {module}")
    lines.append("")
    lines.append(f"- ref functions: {len(ref_funcs)}")
    lines.append(f"- our functions: {len(our_funcs)}")
    lines.append(f"- matched pairs: {len(pairs)} (stable runs: {len(stable)})")
    lines.append(f"- ref bytes covered by matches: {result['coverage'] * 100:.1f}%")
    lines.append(f"- unmatched ref: {len(unmatched_ref)}")
    lines.append(f"- unmatched our: {len(unmatched_our)}")
    lines.append("")

    if stable:
        lines.append("## Stable shift runs")
        lines.append("")
        lines.append("| # | delta | functions | our range | ref range | shift vs previous |")
        lines.append("|---:|---:|---:|---|---|---:|")
        previous = None
        for index, run in enumerate(stable, 1):
            change = "" if previous is None else f"{run.delta - previous:+#x}"
            lines.append(
                f"| {index} | {run.delta:+#x} | {run.count} | "
                f"0x{run.start_our:08X}..0x{run.end_our:08X} | "
                f"0x{run.start_ref:08X}..0x{run.end_ref:08X} | {change} |"
            )
            previous = run.delta
        lines.append("")
        if len(stable) > 1 and stable[1].delta != stable[0].delta:
            first = stable[1]
            lines.append(
                f"First divergence: after 0x{stable[0].end_our:08X} "
                f"(shift {first.delta - stable[0].delta:+#x} B into ref)."
            )
        else:
            lines.append("No stable layout shift: isolated matches only.")
        lines.append("")

        if isolated:
            lines.append("## Isolated matches (possible aliases, not a layout shift)")
            lines.append("")
            for run in isolated[:25]:
                pair = run.pairs[0]
                lines.append(
                    f"- our 0x{pair.our.addr:08X} {pair.our.names[0]} -> "
                    f"ref 0x{pair.ref.addr:08X} {pair.ref.name} "
                    f"(delta {run.delta:+#x}, {pair.by})"
                )
            if len(isolated) > 25:
                lines.append(f"- ... {len(isolated) - 25} more")
            lines.append("")

        lines.append("## Unit order")
        lines.append("")
        ref_units = [b for b in result["ref_blocks"] if b.unit != "?"]
        our_units = result["our_blocks"]
        common = lcs_pairs([b.unit for b in ref_units], [b.unit for b in our_units])
        aligned_ref = {i for i, _ in common}
        aligned_our = {j for _, j in common}
        lines.append(
            f"Aligned units: {len(common)} of {len(ref_units)} ref / {len(our_units)} our."
        )
        lines.append("")
        moved = [
            ("ref", b) for index, b in enumerate(ref_units) if index not in aligned_ref
        ] + [
            ("our", b) for index, b in enumerate(our_units) if index not in aligned_our
        ]
        if moved:
            lines.append("| side | unit | range |")
            lines.append("|---|---|---|")
            for side, block in moved[:40]:
                lines.append(
                    f"| {side} | {block.unit} | 0x{block.start:08X}..0x{block.end:08X} |"
                )
            if len(moved) > 40:
                lines.append(f"| ... | {len(moved) - 40} more | |")
            lines.append("")
        else:
            lines.append("All attributed units are in the same order.")
            lines.append("")

    if unmatched_ref:
        lines.append("## Unmatched ref functions (unknown, not absent)")
        lines.append("")
        for func in unmatched_ref[:25]:
            files = ",".join(sorted(func.files)) or "-"
            lines.append(f"- 0x{func.addr:08X} {func.name} size=0x{func.size:X} files={files}")
        if len(unmatched_ref) > 25:
            lines.append(f"- ... {len(unmatched_ref) - 25} more")
        lines.append("")

    md_path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    return csv_path, md_path


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--module", required=True)
    parser.add_argument("--dump", type=Path, default=None)
    parser.add_argument("--ours", type=Path, default=DEFAULT_OURS)
    parser.add_argument("--map", type=Path, default=None)
    parser.add_argument("--dll", type=Path, default=None)
    parser.add_argument("--ref-root", type=Path, default=ROOT / "ref" / "rea" / "ida")
    parser.add_argument("--out-dir", type=Path, default=ROOT / "reports" / "layout")
    parser.add_argument(
        "--emit-order",
        type=Path,
        default=None,
        help="write a complete /ORDER:@file list in ref order",
    )
    args = parser.parse_args(argv)

    dump_dir = args.dump or _dump_for(args.module, args.ref_root)
    map_path = args.map or _load_map_for(args.module, args.ours)
    dll_path = args.dll or _dll_for(args.module, args.ours)
    ours = our_functions(map_path, dll_path)
    result = analyse(args.module, dump_dir, ours)
    csv_path, md_path = write_outputs(result, args.out_dir)
    if args.emit_order:
        order_path, count = write_order_file(result, args.emit_order)
        print(f"  order: {order_path} ({count} symbols)")

    stable = result["stable"]
    print(f"{args.module}: ref={len(result['ref'])} our={len(result['our'])} "
          f"matched={len(result['pairs'])} stable_runs={len(stable)} "
          f"coverage={result['coverage'] * 100:.1f}%")
    if stable:
        print(f"  first delta: {stable[0].delta:+#x} at our 0x{stable[0].start_our:08X}")
        if len(stable) > 1 and stable[1].delta != stable[0].delta:
            print(f"  divergence: 0x{stable[0].end_our:08X} "
                  f"shift {stable[1].delta - stable[0].delta:+#x} B")
    if result["isolated"]:
        print(f"  isolated matches (possible aliases): {len(result['isolated'])}")
    print(f"  {csv_path}")
    print(f"  {md_path}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
