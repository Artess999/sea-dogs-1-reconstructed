#!/usr/bin/env python3
"""Per-module toolchain fingerprint from the PE Rich header.

The reference modules were built with some Visual C++ 6 build.  The Rich header
records every tool and library object that went into the image (tool build and
product id in one dword).  Comparing the reference set with our build answers
three questions before any source work starts:

* are the **compiler** ids the same (the instruction sequences will match)?
* do only the **library** ids differ (CRT/SDK builds; `LIBRARY` rows are
  excluded by `--nolib`, so this is usually harmless)?
* is the wrong compiler installed (`MISMATCH`; install the matching VC6 build
  from archive.org before editing sources)?

Usage:

    python tools/recon/toolchain_fingerprint.py --target TOUCH
    python tools/recon/toolchain_fingerprint.py --target CORE --ours path/to/x.dll
    python tools/recon/toolchain_fingerprint.py --all
    python tools/recon/toolchain_fingerprint.py --self-test
"""

from __future__ import annotations

import argparse
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
REF = ROOT / "ref"
BUILD = ROOT / "sd1_source" / "BUILD"

#: Rich product ids from the verified comp.id table (richprint):
#:   0x0a/0x0b = VS98 (6.0) C/C++ compiler objects
#:   0x30/0x31 = VS6 SP5 Processor Pack C/C++ compiler objects
#:   0x0e = MASM 6.13, 0x13 = LNK 5.12 library objects, 0x04 = link.exe,
#:   0x01 = unmarked objects.
#: A product can appear with two builds when the reference links an older
#: library object; compare the dominant build per product.
COMPILER_PRODUCTS = {10, 11, 48, 49}
#: link.exe is not codegen but belongs to the same toolchain.
LINK_PRODUCT = 4


def read_rich(data: bytes) -> list[tuple[int, int]]:
    """Return ``(compid, count)`` pairs from a PE Rich header, or ``[]``.

    ``Rich`` is a four-byte string that also occurs in ordinary data (three
    reference modules carry it twice more in their payload), so every
    occurrence is tried and only a header whose keyed ``DanS`` marker is found
    is accepted.
    """
    at = data.find(b"Rich")
    while at >= 0:
        pairs = _rich_at(data, at)
        if pairs:
            return pairs
        at = data.find(b"Rich", at + 1)
    return []


def _rich_at(data: bytes, rich: int) -> list[tuple[int, int]]:
    if rich + 8 > len(data):
        return []
    key = struct.unpack_from("<I", data, rich + 4)[0]
    start = None
    at = rich - 4
    while at >= 0:
        if struct.unpack_from("<I", data, at)[0] ^ key == 0x536E6144:  # DanS
            start = at
            break
        at -= 4
    if start is None:
        return []
    pairs: list[tuple[int, int]] = []
    at = start + 16
    while at + 8 <= rich:
        compid = struct.unpack_from("<I", data, at)[0] ^ key
        count = struct.unpack_from("<I", data, at + 4)[0] ^ key
        pairs.append((compid, count))
        at += 8
    return pairs


def ids(pairs: list[tuple[int, int]]) -> set[int]:
    return {compid for compid, _ in pairs}


def compiler_ids(pairs: list[tuple[int, int]]) -> set[int]:
    """Dominant compiler comp.id per compiler product (C and C++)."""
    dominant: dict[int, tuple[int, int]] = {}
    for compid, count in pairs:
        product = compid >> 16
        if product not in COMPILER_PRODUCTS:
            continue
        if product not in dominant or count > dominant[product][1]:
            dominant[product] = (compid, count)
    return {compid for compid, _ in dominant.values()}


def compiler_builds(pairs: list[tuple[int, int]]) -> dict[int, set[int]]:
    """Every compiler comp.id per compiler product.

    A product can legitimately carry two builds in one image: the module's own
    objects (the compiler that ran) and ``VC98\\LIB`` objects that were built
    earlier (e.g. product ``0x0b`` build 8447 in 30 reference modules). Both
    must be visible to the verdict, which is why it does not pick a winner.
    """
    out: dict[int, set[int]] = {}
    for compid, _ in pairs:
        product = compid >> 16
        if product in COMPILER_PRODUCTS:
            out.setdefault(product, set()).add(compid)
    return out


def compiler_summary(pairs: list[tuple[int, int]]) -> str:
    """Compiler products with every build seen, e.g. ``0x0b/8168+8447``."""
    builds = compiler_builds(pairs)
    if not builds:
        return "-"
    parts = []
    for product in sorted(builds):
        versions = "+".join(
            str(compid & 0xFFFF) for compid in sorted(builds[product])
        )
        parts.append(f"0x{product:02x}/{versions}")
    return ", ".join(parts)


def verdict(ref_pairs: list[tuple[int, int]], ours_pairs: list[tuple[int, int]]) -> str:
    if not ref_pairs or not ours_pairs:
        return "NO-RICH"
    ref_c = compiler_builds(ref_pairs)
    our_c = compiler_builds(ours_pairs)
    # A product matches when at least one of its builds is shared: the reference
    # may link a library object from an older build alongside its own code.
    for product, ref_ids in ref_c.items():
        if not (ref_ids & our_c.get(product, set())):
            return "MISMATCH"
    ref_only = ids(ref_pairs) - ids(ours_pairs)
    if ref_only:
        return "LIB-DIFF"
    # Only a shortfall counts: an object we link and the reference does not is
    # not evidence of a wrong toolchain, exactly like an extra library key.
    if any(a > b for _, a, b in count_diff_pairs(ref_pairs, ours_pairs)):
        return "COUNT-DIFF"
    return "COMPILER-MATCH"


def ref_path(target: str) -> Path:
    if target.upper() == "ENGINE":
        return REF / "ENGINE.exe"
    direct = REF / "MODULES" / f"{target}.dll"
    if direct.exists():
        return direct
    for path in (REF / "MODULES").glob("*.dll"):
        if path.stem.lower() == target.lower():
            return path
    raise SystemExit(f"reference target not found: {target}")


def ours_path(target: str) -> Path:
    for ext in (".dll", ".exe"):
        path = BUILD / target / "analysis" / f"{target}{ext}"
        if path.exists():
            return path
    return BUILD / target / "analysis" / f"{target}.dll"


def show(label: str, pairs: list[tuple[int, int]]) -> None:
    print(f"{label}: {len(pairs)} entries")
    for compid, count in sorted(pairs):
        print(f"  {compid:#010x}  product {compid >> 16:>3}  build {compid & 0xFFFF:>5}  x{count}")


def split_ids(
    ref_pairs: list[tuple[int, int]], ours_pairs: list[tuple[int, int]]
) -> tuple[list[int], list[int]]:
    ref_ids, our_ids = ids(ref_pairs), ids(ours_pairs)
    return sorted(ref_ids - our_ids), sorted(our_ids - ref_ids)


def count_diff_pairs(
    ref_pairs: list[tuple[int, int]], ours_pairs: list[tuple[int, int]]
) -> list[tuple[int, int, int]]:
    """``(compid, ref_count, ours_count)`` for keys linked a different number of
    times.

    The key set alone hides a real difference: a module that defines its own
    `DllMain` replaces the CRT's C object with its own, so every key is still
    present while one C object and one unmarked object are missing.
    """
    ref_counts = {compid: count for compid, count in ref_pairs}
    our_counts = {compid: count for compid, count in ours_pairs}
    out = []
    for compid in sorted(set(ref_counts) | set(our_counts)):
        a = ref_counts.get(compid, 0)
        b = our_counts.get(compid, 0)
        if a != b:
            out.append((compid, a, b))
    return out


def count_diffs(
    ref_pairs: list[tuple[int, int]], ours_pairs: list[tuple[int, int]]
) -> list[str]:
    return [f"{compid:#07x} {a}/{b}" for compid, a, b in count_diff_pairs(ref_pairs, ours_pairs)]


def check(target: str, ours: Path) -> str:
    ref = read_rich(ref_path(target).read_bytes())
    mine = read_rich(ours.read_bytes()) if ours.exists() else []
    show(f"ref {target}", ref)
    show(f"ours {ours}", mine)
    ref_only, ours_only = split_ids(ref, mine)
    print("ref-only: " + (", ".join(hex(x) for x in ref_only) or "-"))
    print("ours-only: " + (", ".join(hex(x) for x in ours_only) or "-"))
    diffs = count_diffs(ref, mine)
    print("count diffs (ref/ours): " + (", ".join(diffs) or "-"))
    result = verdict(ref, mine)
    print(f"verdict: {result}")
    return result


def all_targets() -> int:
    rows = []
    for path in sorted((REF / "MODULES").glob("*.dll")):
        target = path.stem
        ref_pairs = read_rich(path.read_bytes())
        mine = ours_path(target)
        if not mine.exists():
            rows.append(
                (target, "no-build", compiler_summary(ref_pairs), str(len(ref_pairs)), "", "", "", "")
            )
            continue
        our_pairs = read_rich(mine.read_bytes())
        ref_only, ours_only = split_ids(ref_pairs, our_pairs)
        rows.append(
            (
                target,
                verdict(ref_pairs, our_pairs),
                compiler_summary(ref_pairs),
                str(len(ref_pairs)),
                str(len(our_pairs)),
                ", ".join(hex(x) for x in ref_only) or "-",
                ", ".join(hex(x) for x in ours_only) or "-",
                ", ".join(count_diffs(ref_pairs, our_pairs)) or "-",
            )
        )
    engine = REF / "ENGINE.exe"
    if engine.exists():
        ref_pairs = read_rich(engine.read_bytes())
        mine = ours_path("ENGINE")
        if mine.exists():
            our_pairs = read_rich(mine.read_bytes())
            ref_only, ours_only = split_ids(ref_pairs, our_pairs)
            rows.append(
                (
                    "ENGINE",
                    verdict(ref_pairs, our_pairs),
                    compiler_summary(ref_pairs),
                    str(len(ref_pairs)),
                    str(len(our_pairs)),
                    ", ".join(hex(x) for x in ref_only) or "-",
                    ", ".join(hex(x) for x in ours_only) or "-",
                    ", ".join(count_diffs(ref_pairs, our_pairs)) or "-",
                )
            )
        else:
            rows.append(
                ("ENGINE", "no-build", compiler_summary(ref_pairs), str(len(ref_pairs)), "", "", "", "")
            )

    out = ROOT / "reports" / "toolchain.md"
    out.parent.mkdir(parents=True, exist_ok=True)
    lines = [
        "# Toolchain fingerprint (Rich header)",
        "",
        "Local toolchain: VS6 SP3 command line (c2 12.00.8447, c1/c1xx 12.00.8472)",
        "+ RTM VC98\\LIB, link 6.00.8447, /ML. `SD1_TC=rtm` selects the RTM",
        "triplet for ENGINE/NAVIGATOR/RANSACK.",
        "",
        "Verdicts: `COMPILER-MATCH` (dominant compiler products 0x0a/0x0b, or 0x30/0x31 for",
        "the Processor Pack, identical), `LIB-DIFF` (some library/build-step ids differ),",
        "`MISMATCH` (a dominant compiler id is missing).",
        "`ref compiler` is every compiler build per compiler product in the reference",
        "(`0x0a`/`0x0b` = VS98 C/C++, `0x30`/`0x31` = Processor Pack). `entries` is the",
        "number of distinct comp.id keys; `ref-only`/`ours-only` list the keys that are not",
        "shared, `count diffs` the keys linked a different number of times (the CRT object a",
        "custom `DllMain` replaces shows up here, not above). `COUNT-DIFF` means the same",
        "keys with different object counts. `no-build` means the analysis build does not",
        "exist yet, so only the reference side is measured.",
        "",
        "| target | verdict | ref compiler | ref entries | ours entries | ref-only | ours-only | count diffs (ref/ours) |",
        "|---|---|---|---:|---:|---|---|---|",
    ]
    for target, result, comp, ref_n, our_n, ref_only, ours_only, counts in rows:
        lines.append(
            f"| `{target}` | {result} | {comp} | {ref_n} | {our_n} | {ref_only} | {ours_only} | {counts} |"
        )
    out.write_text("\n".join(lines) + "\n", encoding="utf-8")
    print(f"wrote {out}")
    return 0


def self_test() -> int:
    key = 0x12345678
    body = struct.pack("<II", 0x536E6144 ^ key, 0 ^ key) + struct.pack(
        "<II", 0 ^ key, 0 ^ key
    )
    pairs = [(0x000C1C7B, 1), (0x000A1FE8, 72), (0x000E1C83, 18), (0x00041FFF, 1)]
    body += b"".join(struct.pack("<II", c ^ key, n ^ key) for c, n in pairs)
    data = b"\x00" * 64 + body + b"Rich" + struct.pack("<I", key)
    got = read_rich(data)
    assert got == pairs, (got, pairs)
    assert compiler_ids(got) == {0x000A1FE8}
    assert verdict(got, got) == "COMPILER-MATCH"
    assert verdict(got, [(0x000B1FE8, 1)]) == "MISMATCH"
    assert verdict(got, got + [(0x000C1C7C, 1)]) == "COMPILER-MATCH"
    print("self-test ok")
    return 0


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--target", help="reference target name")
    parser.add_argument("--ours", type=Path, help="our analysis binary (default: BUILD/<T>/analysis)")
    parser.add_argument("--all", action="store_true", help="write reports/toolchain.md")
    parser.add_argument("--self-test", action="store_true")
    args = parser.parse_args(argv)

    if args.self_test:
        return self_test()
    if args.all:
        return all_targets()
    if not args.target:
        parser.error("--target or --all or --self-test is required")
    ours = args.ours or ours_path(args.target)
    return 0 if check(args.target, ours) != "MISMATCH" else 1


if __name__ == "__main__":
    sys.exit(main())
