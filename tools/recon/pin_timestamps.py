"""Write one fixed value into both PE timestamp fields.

``link`` stamps the COFF header and the export directory with wall-clock time,
so two raw rebuilds of identical sources differ in exactly those two 4-byte
fields (``docs/build-reproducibility.md``). Writing the same value into both
makes the image comparable with an older build byte for byte.

    python tools/recon/pin_timestamps.py <image> <hex-stamp>

The script is fail-closed: it refuses an image whose two stamps already differ
(that means something other than the link clock changed the file).
"""

from __future__ import annotations

import hashlib
import struct
import sys
from pathlib import Path


def _u32(data: bytes, offset: int) -> int:
    return struct.unpack_from('<I', data, offset)[0]


def timestamp_offsets(data: bytes) -> tuple[int, int]:
    """``(coff_header, export_directory)`` file offsets of the two stamps."""
    pe = _u32(data, 0x3C)
    if data[pe:pe + 4] != b'PE\x00\x00':
        raise SystemExit('not a PE image')
    coff = pe + 8
    optional = pe + 24
    magic = struct.unpack_from('<H', data, optional)[0]
    if magic not in (0x10B, 0x20B):
        raise SystemExit(f'unknown optional-header magic 0x{magic:04X}')
    data_dirs = optional + (96 if magic == 0x10B else 112)
    export_rva = _u32(data, data_dirs)
    if not export_rva:
        raise SystemExit('image has no export directory')
    sections = struct.unpack_from('<H', data, pe + 6)[0]
    entry_size = struct.unpack_from('<H', data, pe + 20)[0]
    table = optional + entry_size
    for index in range(sections):
        entry = table + index * 40
        virtual_size, virtual_addr, raw_size, raw_addr = struct.unpack_from(
            '<IIII', data, entry + 8
        )
        if virtual_addr <= export_rva < virtual_addr + max(virtual_size, raw_size):
            export = raw_addr + (export_rva - virtual_addr) + 4
            return coff, export
    raise SystemExit('export directory is not inside any section')


def main(argv: list[str]) -> int:
    if len(argv) != 3:
        raise SystemExit('usage: pin_timestamps.py <image> <hex-stamp>')
    path = Path(argv[1])
    stamp = int(argv[2], 16)
    if not 0 <= stamp <= 0xFFFFFFFF:
        raise SystemExit('stamp must fit in 32 bits')
    data = bytearray(path.read_bytes())
    coff, export = timestamp_offsets(data)
    before = (_u32(data, coff), _u32(data, export))
    if before[0] != before[1]:
        raise SystemExit(
            f'refusing: the two stamps already differ ({before[0]:#010x}, '
            f'{before[1]:#010x}); the difference is not the link clock'
        )
    struct.pack_into('<I', data, coff, stamp)
    struct.pack_into('<I', data, export, stamp)
    path.write_bytes(bytes(data))
    print(
        f'{path}: coff 0x{coff:06X} export 0x{export:06X} '
        f'{before[0]:#010x} -> {stamp:#010x} '
        f'sha256 {hashlib.sha256(bytes(data)).hexdigest()}'
    )
    return 0


if __name__ == '__main__':
    raise SystemExit(main(sys.argv))
