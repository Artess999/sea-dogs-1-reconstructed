"""Read a PE .text section as (bytes, rva) without assuming raw offset 0x1000."""
from pathlib import Path

import pefile


def text_image(path: str | Path) -> tuple[bytes, int]:
    pe = pefile.PE(str(path), fast_load=True)
    for section in pe.sections:
        if section.Name.rstrip(b"\0") == b".text":
            return pe.get_data(section.VirtualAddress, section.Misc_VirtualSize), section.VirtualAddress
    raise ValueError(f"no .text section in {path}")
