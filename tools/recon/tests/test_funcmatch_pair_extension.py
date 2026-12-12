"""Tests for the pair-based ref extension (masked tail comparison)."""

from __future__ import annotations

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import compare  # noqa: E402
from funcmatch import inventory as inventory_module  # noqa: E402
from funcmatch.cli import _extend_ref_by_pairs  # noqa: E402
from order import OurFunc, RefFunc  # noqa: E402

BASE = 0x10000000
REF_VA = 0x1000
OUR_VA = 0x2000
REF_ADDR = BASE + REF_VA
OUR_ADDR = BASE + OUR_VA
RAW_OFF = 0x400


def _image(prefix_size: int, code: bytes) -> compare.Image:
    data = b'\x00' * RAW_OFF + b'\x00' * prefix_size + code + b'\x00' * 0x100
    return compare.Image(
        path=Path('synthetic.dll'),
        data=data,
        sections=[compare.Section('.text', 0, 0x4000, RAW_OFF, 0x4000)],
        image_base=BASE,
        ts_offset=0,
        checksum_offset=0,
        debug_dir=(0, 0),
        export_dir=(0, 0),
    )


def _world(ref_tail: bytes, our_tail: bytes, evidenced: bool = True):
    ref_code = b'\x90' * 0x10 + ref_tail
    our_code = b'\x90' * 0x10 + our_tail
    ref_image = _image(REF_VA, ref_code)
    our_image = _image(OUR_VA, our_code)
    inv = inventory_module.Inventory(
        target=None,
        ref_image=ref_image,
        our_image=our_image,
        ref=[RefFunc(addr=REF_ADDR, size=0x10, name='ref')],
        our=[OurFunc(addr=OUR_ADDR, size=0x10 + len(our_tail), names=('our',), unit='u.obj')],
        ref_body={REF_ADDR: ref_code[:0x10]},
        our_body={OUR_ADDR: our_code},
        our_evidenced=frozenset({OUR_ADDR}) if evidenced else frozenset(),
    )
    return inv


def test_masked_tail_allows_different_address_operands():
    inv = _world(b'\xE8\x00\x00\x00\x00', b'\xE8\x11\x11\x11\x11')
    ref, bodies = _extend_ref_by_pairs(
        inv, {REF_ADDR: OUR_ADDR}, {REF_ADDR + 0x11}, {OUR_ADDR + 0x11}
    )
    assert ref[0].size == 0x15
    assert bodies[REF_ADDR] == b'\x90' * 0x10 + b'\xE8\x00\x00\x00\x00'


def test_unmasked_difference_blocks_the_extension():
    inv = _world(b'\xE8\x00\x00\x00\x00', b'\xE8\x11\x11\x11\x11')
    ref, _ = _extend_ref_by_pairs(inv, {REF_ADDR: OUR_ADDR}, set(), set())
    assert ref[0].size == 0x10


def test_missing_object_evidence_blocks_the_extension():
    inv = _world(b'\x90\x90', b'\x90\x90', evidenced=False)
    ref, _ = _extend_ref_by_pairs(inv, {REF_ADDR: OUR_ADDR}, set(), set())
    assert ref[0].size == 0x10
