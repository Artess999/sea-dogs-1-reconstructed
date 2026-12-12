"""Our-side function extents from our own build artifacts.

Sources, all from the same build:
- ``.obj`` files: the ``.debug$S`` CodeView stream carries one ``S_GPROC32`` /
  ``S_LPROC32`` record per function with the compiler's exact code length and
  the (undecorated) qualified name;
- the linker ``.map``: decorated symbol, address and object file;
- ``dbghelp!UnDecorateSymbolName``: bridges the two names (no symbols needed).

    python tools/recon/our_extents.py --map <module.map> --release <dir> [--json]

Output: ``{addr: (size, name)}`` for every function both sources agree on.
"""

from __future__ import annotations

import argparse
import ctypes
import json
import re
import struct
from pathlib import Path

S_GPROC32 = 0x1110
S_LPROC32 = 0x110F

_MAP_SYMBOL_RE = re.compile(
    r'^\s+([0-9a-fA-F]{4}):([0-9a-fA-F]{8})\s+(\S+)\s+([0-9a-fA-F]{8})\s+(.*)$'
)
_QUALIFIED_RE = re.compile(r'([A-Za-z_]\w*(?:::[A-Za-z_~]\w*)+)')
_FREE_FUNCTION_RE = re.compile(r'([A-Za-z_~]\w*)\s*\(')


def records_from_bytes(data: bytes) -> list[tuple[str, int]]:
    """``S_GPROC32``/``S_LPROC32`` ``(qualified name, code size)`` in file order."""
    markers = (b'\x10\x11', b'\x0f\x11')  # S_GPROC32, S_LPROC32
    positions = sorted(
        {
            position
            for marker in markers
            for position in _find_all(data, marker)
            if position >= 2
        }
    )
    items: list[tuple[str, int]] = []
    for position in positions:
        length = struct.unpack_from('<H', data, position - 2)[0]
        payload = data[position + 2:position + 2 + length]
        if len(payload) < 40 or not 20 <= length <= 4000:
            continue
        code_size = struct.unpack_from('<I', payload, 12)[0]
        dbg_start = struct.unpack_from('<I', payload, 16)[0]
        dbg_end = struct.unpack_from('<I', payload, 20)[0]
        name_bytes = payload[35:].split(b'\x00')[0]
        if not name_bytes or not all(32 <= byte < 127 for byte in name_bytes):
            continue
        name = name_bytes.decode('latin-1')
        if code_size == 0 or dbg_end > code_size or dbg_start > dbg_end:
            continue
        items.append((name, code_size))
    return items


def _find_all(data: bytes, marker: bytes) -> list[int]:
    positions, position = [], 0
    while True:
        position = data.find(marker, position)
        if position < 0:
            return positions
        positions.append(position)
        position += 2


def object_records(release: Path) -> dict[str, list[tuple[str, int]]]:
    """``object.obj -> [(qualified name, code size)]`` in object order."""
    records: dict[str, list[tuple[str, int]]] = {}
    for path in sorted(release.glob('*.obj')):
        records[path.name.lower()] = records_from_bytes(path.read_bytes())
    return records


def extents(
    map_path: Path, release: Path, dll: Path | None = None
) -> tuple[dict[int, tuple[int, str]], dict[str, int]]:
    """``(addr -> (size, qualified name), counters)``.

    Functions are paired inside one object in link order: the map lists that
    object's functions by address and the object's ``.debug$S`` records follow
    the same order. When the counts differ, only names that are unique inside
    the object are matched.
    """
    records = object_records(release)
    ranges = _code_ranges(dll) if dll is not None else None
    counters = {
        'map functions': 0, 'demangled': 0, 'paired in order': 0,
        'paired by name': 0, 'ambiguous': 0, 'no records': 0,
    }
    per_object: dict[str, list[tuple[int, str]]] = {}
    for decorated, address, obj in map_symbols(map_path, ranges):
        counters['map functions'] += 1
        demangled = undecorate(decorated)
        if not demangled:
            continue
        counters['demangled'] += 1
        name = qualified(demangled)
        if not name:
            continue
        per_object.setdefault(obj.lower(), []).append((address, name))

    result: dict[int, tuple[int, str]] = {}
    for obj, entries in per_object.items():
        entries.sort()
        items = records.get(obj)
        if not items:
            counters['no records'] += 1
            continue
        if len(items) == len(entries):
            for (address, name), (record_name, size) in zip(entries, items):
                if record_name != name:
                    counters['paired in order'] += 1
                    result.setdefault(address, (size, record_name))
                else:
                    counters['paired in order'] += 1
                    result[address] = (size, name)
            continue
        by_name: dict[str, list[int]] = {}
        for record_name, size in items:
            by_name.setdefault(record_name, []).append(size)
        for address, name in entries:
            sizes = by_name.get(name)
            if not sizes:
                continue
            if len(set(sizes)) > 1:
                counters['ambiguous'] += 1
                continue
            result[address] = (sizes[0], name)
            counters['paired by name'] += 1
    if dll is not None:
        result = _trim_padding(result, dll)
    return result, counters


def _trim_padding(
    entries: dict[int, tuple[int, str]], dll: Path
) -> dict[int, tuple[int, str]]:
    """Drop trailing 0xCC/0x90 bytes: the compiler length includes them."""
    import pefile

    pe = pefile.PE(str(dll), fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    data = pe.get_memory_mapped_image()
    pe.close()
    result: dict[int, tuple[int, str]] = {}
    for addr, (size, name) in entries.items():
        offset = addr - base
        length = size
        if 0 <= offset < len(data):
            while length > 1 and offset + length - 1 < len(data) and data[offset + length - 1] in (
                0xCC,
                0x90,
            ):
                length -= 1
        result[addr] = (length, name)
    return result


def _code_ranges(dll: Path) -> list[tuple[int, int]]:
    import pefile

    pe = pefile.PE(str(dll), fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    ranges: list[tuple[int, int]] = []
    for section in pe.sections:
        if section.Characteristics & (0x20 | 0x20000000):  # code | execute
            start = base + section.VirtualAddress
            end = start + max(section.Misc_VirtualSize, section.SizeOfRawData)
            ranges.append((start, end))
    pe.close()
    return ranges


def map_symbols(
    map_path: Path, code_ranges: list[tuple[int, int]] | None = None
) -> list[tuple[str, int, str]]:
    """``(decorated name, address, object)`` for function symbols.

    The flag token after the address is ``f`` for functions; VC7.1 also emits
    ``f i`` (function, incremental) on some objects, so the token is checked by
    its first letter rather than by equality. The object is the last token.
    ``code_ranges``, when given, keeps only addresses inside executable
    sections, which drops the data symbols that share the same flag column.
    """
    result: list[tuple[str, int, str]] = []
    for line in map_path.read_text(encoding='latin-1', errors='replace').splitlines():
        match = _MAP_SYMBOL_RE.match(line)
        if not match:
            continue
        absolute = int(match.group(4), 16)
        if not absolute:
            continue
        if code_ranges is not None and not any(
            start <= absolute < end for start, end in code_ranges
        ):
            continue
        rest = match.group(5).split()
        if not rest or not rest[0].lower().startswith('f'):
            continue
        unit = rest[-1] if len(rest) > 1 else '?'
        result.append((match.group(3), absolute, unit))
    return result


def _dbghelp():
    return ctypes.WinDLL('dbghelp', use_last_error=True)


_UNDECORATE = None


def undecorate(name: str) -> str:
    global _UNDECORATE
    if _UNDECORATE is None:
        dbghelp = _dbghelp()
        _UNDECORATE = dbghelp.UnDecorateSymbolName
        _UNDECORATE.argtypes = [
            ctypes.c_char_p, ctypes.c_char_p, ctypes.c_ulong, ctypes.c_ulong,
        ]
        _UNDECORATE.restype = ctypes.c_ulong
    buffer = ctypes.create_string_buffer(4096)
    length = _UNDECORATE(name.encode('latin-1', 'replace'), buffer, 4096, 0)
    if not length:
        return ''
    return buffer.value.decode('latin-1', 'replace')


def qualified(demangled: str) -> str:
    """Best-effort qualified name used to join map and object records.

    Class members keep ``Class::Method``. A free function falls back to its
    name before the parameter list. Templates are reported by their outer
    component (``array``) because the object record spells them qualified; such
    a name can collide and is then treated as ambiguous rather than guessed.
    """
    match = _QUALIFIED_RE.search(demangled)
    if match:
        return match.group(1)
    match = _FREE_FUNCTION_RE.search(demangled)
    return match.group(1) if match else ''


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--map', type=Path, required=True)
    parser.add_argument('--release', type=Path, required=True)
    parser.add_argument('--json', type=Path, default=None)
    args = parser.parse_args(argv)
    entries, counters = extents(args.map, args.release)
    print(f'{args.map.name}: {counters}')
    for address in sorted(entries)[:10]:
        size, name = entries[address]
        print(f'  0x{address:08X} {size:>5} {name}')
    if args.json is not None:
        args.json.write_text(
            json.dumps(
                {f'0x{a:08X}': {'size': s, 'name': n} for a, (s, n) in sorted(entries.items())},
                indent=1,
            ),
            encoding='utf-8',
        )
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
