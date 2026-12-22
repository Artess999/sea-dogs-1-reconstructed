"""Ref function extents from layout, not from IDA's code ends.

IDA's function ends where its code model ends; the compiler's function
*contribution* also contains inline data (jump tables, EH scope tables, string
literals). For byte identity we compare the contribution, so the end is derived
from the layout:

    end = next function start - trailing padding (0xCC / 0x90)

The tool reports every ref function whose derived end is past IDA's end, the
number of extra bytes, and what those bytes look like (pointers into the image,
a string, or undecodable data). It never edits the dump.

    python tools/recon/ref_extents.py --module battle_interface [--json out.json]
"""

from __future__ import annotations

import argparse
import json
import sys
from collections import Counter
from dataclasses import dataclass
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import binequiv as be  # noqa: E402
import sd1_paths  # noqa: E402

PADDING = (0xCC, 0x90)


@dataclass(frozen=True)
class Extent:
    start: int
    ida_end: int
    contribution_end: int
    tail_kind: str

    @property
    def extra(self) -> int:
        return self.contribution_end - self.ida_end


def _image_bytes(image, start: int, end: int) -> bytes:
    rva = start - image.image_base
    offset = None
    for section in image.sections:
        if section.va <= rva < section.va + max(section.vsize, section.raw_size):
            offset = section.raw_off + (rva - section.va)
            break
    if offset is None or offset < 0 or offset + (end - start) > len(image.data):
        return b''
    return image.data[offset:offset + (end - start)]


def _tail_kind(image, start: int, data: bytes) -> str:
    if not data:
        return 'empty'
    if all(byte in PADDING for byte in data):
        return 'padding'
    in_image = 0
    words = 0
    for index in range(0, len(data) - 3, 4):
        value = int.from_bytes(data[index:index + 4], 'little')
        words += 1
        if _mapped(image, value):
            in_image += 1
    if words and in_image * 3 >= words * 2:
        return 'pointers'
    printable = sum(1 for byte in data if 32 <= byte < 127 or byte in (0, 9, 10))
    if printable * 4 >= len(data) * 3:
        return 'string'
    return 'other'


def _mapped(image, value: int) -> bool:
    rva = value - image.image_base
    return any(
        section.va <= rva < section.va + max(section.vsize, section.raw_size)
        for section in image.sections
    )


def extents(module: str) -> tuple[list[Extent], Counter]:
    target = sd1_paths.target_name(module)
    dump_dir = sd1_paths.REF_ROOT / "rea" / "ida" / target
    dump = json.loads((dump_dir / "procedures.json").read_text(encoding="utf-8"))
    image = be.Image.load(sd1_paths.reference_image(target))
    starts = sorted(int(item['addr'], 16) for item in dump)
    sizes = {int(item['addr'], 16): int(item['size']) for item in dump}
    kinds: Counter = Counter()
    result: list[Extent] = []
    for index, start in enumerate(starts):
        next_start = starts[index + 1] if index + 1 < len(starts) else start + sizes[start]
        end = next_start
        chunk = _image_bytes(image, start, next_start)
        while end > start and chunk and chunk[end - start - 1] in PADDING:
            end -= 1
        ida_end = start + sizes[start]
        if end < ida_end:
            end = ida_end
        tail = _image_bytes(image, ida_end, end)
        kind = _tail_kind(image, ida_end, tail) if end > ida_end else 'none'
        kinds[kind] += 1
        result.append(Extent(start, ida_end, end, kind))
    return result, kinds


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--module', required=True)
    parser.add_argument('--json', type=Path, default=None)
    args = parser.parse_args(argv)
    entries, kinds = extents(args.module)
    extra_rows = [entry for entry in entries if entry.start + entry.extra > entry.start]
    extra_rows = [entry for entry in entries if entry.contribution_end > entry.ida_end]
    total = sum(entry.extra for entry in extra_rows)
    print(f'{args.module}: {len(entries)} ref functions; contribution end > IDA end: '
          f'{len(extra_rows)} rows, {total} extra bytes')
    print('tail kinds:', dict(kinds))
    for entry in sorted(extra_rows, key=lambda item: -item.extra)[:15]:
        print(f'  0x{entry.start:08X} ida {entry.ida_end - entry.start:>5} '
              f'contribution {entry.contribution_end - entry.start:>5} '
              f'(+{entry.extra:>4}) tail {entry.tail_kind}')
    if args.json is not None:
        args.json.write_text(
            json.dumps(
                {
                    f'0x{e.start:08X}': {
                        'ida_size': e.ida_end - e.start,
                        'contribution_size': e.contribution_end - e.start,
                        'extra': e.extra,
                        'tail': e.tail_kind,
                    }
                    for e in entries
                },
                indent=1,
            ),
            encoding='utf-8',
        )
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
