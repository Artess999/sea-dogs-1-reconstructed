"""Tests for the attributes.h line-site scanner."""

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import attributes_sites  # noqa: E402


def test_scan_push_site_with_imm32_line():
    text = b"\x90\x68\x3c\x00\x00\x00\x68\x00\x10\x00\x10"
    hits = attributes_sites.scan_push_sites(
        text, 0x10001000, {0x10001000}
    )
    assert hits == [(0x10001001, 0x3C)]


def test_scan_push_site_with_imm8_line():
    text = b"\x6a\x8d\x68\x00\x10\x00\x10"
    hits = attributes_sites.scan_push_sites(
        text, 0x10001000, {0x10001000}
    )
    assert hits == [(0x10001000, 0x8D)]


def test_scan_ignores_another_file_and_large_line():
    text = (
        b"\x68\x3c\x00\x00\x00\x68\x04\x20\x00\x10"
        b"\x68\x00\x00\x02\x00\x68\x00\x10\x00\x10"
    )
    hits = attributes_sites.scan_push_sites(
        text, 0x10001000, {0x10001000}
    )
    assert hits == []


def test_unique_lines_keeps_first_order():
    sites = [
        attributes_sites.Site("Blot", 0x10002000, 0x10002010, 60),
        attributes_sites.Site("Blot", 0x10001000, 0x10001010, 455),
        attributes_sites.Site("Blot", 0x10001000, 0x10001020, 60),
    ]
    assert attributes_sites.unique_lines(sites) == [60, 455]
