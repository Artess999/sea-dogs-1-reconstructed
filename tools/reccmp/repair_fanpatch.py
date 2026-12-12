#!/usr/bin/env python3
"""Repair a 2019 fan-patch module image so reccmp's PE reader accepts it.

The four 2019 fan-patch DLLs have a legal but degenerate import table: every
IMAGE_IMPORT_DESCRIPTOR has OriginalFirstThunk (ILT) = 0, i.e. the IAT doubles
as the lookup table.  reccmp's PE reader follows the zero ILT and raises
InvalidVirtualAddressError at the image base.  SOUNDSERVICE additionally has a
non-linker export-table layout that makes the export reader walk off the table.

This tool rewrites only PE metadata, never code or compared data:

  * every import descriptor gets ILT := its own FirstThunk (5 bytes on
    SOUNDSERVICE), and
  * with --zero-exports, the export data-directory entry (RVA and size) is
    zeroed (4 bytes).  Use it only when the export reader fails: every function
    of these modules is annotated, so export auto-matching is not needed.

It then re-reads the result and verifies the patch, printing the sha256 and a
byte-level summary.  The repaired file must keep the original module name,
because reccmp --paths derives the target id from the file stem.

Usage:
    python tools/reccmp/repair_fanpatch.py <input.dll> [output.dll] [--zero-exports]

Without an output path the input is repaired in place (not recommended; keep
the pristine image under ref/).
"""

import argparse
import hashlib
import os
import struct
import sys

try:
    import pefile
except ImportError:  # pragma: no cover
    sys.exit("pefile is required: python -m pip install pefile")


def sha256(path):
    h = hashlib.sha256()
    with open(path, "rb") as fh:
        for chunk in iter(lambda: fh.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("input")
    ap.add_argument("output", nargs="?")
    ap.add_argument(
        "--zero-exports",
        action="store_true",
        help="also zero the export data-directory entry (needed for SOUNDSERVICE)",
    )
    args = ap.parse_args(argv)

    src = args.input
    dst = args.output or src
    if not os.path.isfile(src):
        sys.exit("input not found: %s" % src)

    with open(src, "rb") as fh:
        data = bytearray(fh.read())

    pe = pefile.PE(data=bytes(data), fast_load=True)
    if pe.OPTIONAL_HEADER.Magic != 0x10B:
        sys.exit("not a PE32 image: %s" % src)

    changed = []  # (file offset, old bytes, new bytes, label)

    # --- import descriptors: ILT := FirstThunk -------------------------------
    imp = pe.OPTIONAL_HEADER.DATA_DIRECTORY[1]  # IMAGE_DIRECTORY_ENTRY_IMPORT
    if imp.VirtualAddress == 0:
        sys.exit("no import directory")
    desc_off = pe.get_offset_from_rva(imp.VirtualAddress)
    n = 0
    patched = 0
    while True:
        off = desc_off + n * 20
        oft, _timestamp, _chain, _name, ft = struct.unpack_from("<IIIII", data, off)
        if oft == 0 and _timestamp == 0 and _chain == 0 and _name == 0 and ft == 0:
            break  # null terminator
        if oft != ft:
            old = struct.pack("<I", oft)
            new = struct.pack("<I", ft)
            data[off : off + 4] = new
            changed.append((off, old, new, "ILT[%d] := FirstThunk 0x%x" % (n, ft)))
            patched += 1
        n += 1
        if n > 64:
            sys.exit("import descriptor walk did not terminate")

    # --- export directory (optional) ----------------------------------------
    if args.zero_exports:
        exp = pe.OPTIONAL_HEADER.DATA_DIRECTORY[0]
        if exp.VirtualAddress or exp.Size:
            base = exp.get_field_absolute_offset("VirtualAddress")
            size_off = exp.get_field_absolute_offset("Size")
            for off, value, label in (
                (base, exp.VirtualAddress, "export VirtualAddress"),
                (size_off, exp.Size, "export Size"),
            ):
                old = struct.pack("<I", value)
                new = b"\x00\x00\x00\x00"
                data[off : off + 4] = new
                changed.append((off, old, new, "%s := 0 (was 0x%x)" % (label, value)))

    if not changed:
        print("%s: nothing to repair" % src)
        return 0

    if dst == src:
        print("warning: repairing in place - keep a pristine copy under ref/")
    with open(dst, "wb") as fh:
        fh.write(data)

    # --- verify -------------------------------------------------------------
    check = pefile.PE(dst, fast_load=True)
    desc_off = check.get_offset_from_rva(imp.VirtualAddress)
    n = 0
    while True:
        off = desc_off + n * 20
        oft, ts, chain, name_rva, ft = struct.unpack_from("<IIIII", data, off)
        if oft == 0 and ts == 0 and chain == 0 and name_rva == 0 and ft == 0:
            break
        if oft != ft:
            sys.exit("verification failed: descriptor %d still has ILT != FirstThunk" % n)
        n += 1
    if args.zero_exports:
        e = check.OPTIONAL_HEADER.DATA_DIRECTORY[0]
        if e.VirtualAddress or e.Size:
            sys.exit("verification failed: export directory is not zeroed")

    print("repaired %s -> %s" % (src, dst))
    print("  import descriptors: %d walked, %d patched" % (n, patched))
    if args.zero_exports:
        print("  export directory zeroed")
    for off, old, new, label in changed:
        print("  0x%06x  %s  (%s)" % (off, old.hex(), label))
    print("  bytes written: %d" % sum(len(new) for _o, _old, new, _l in changed))
    print("  sections: " + ", ".join(
        "%s va=0x%x vsize=0x%x" % (s.Name.rstrip(b"\x00").decode("latin1"), s.VirtualAddress, s.Misc_VirtualSize)
        for s in check.sections
    ))
    print("  sha256 %s" % sha256(dst))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
