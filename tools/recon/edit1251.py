"""Safe read/write helpers for windows-1251 engine sources.

The engine sources are cp1251. Editors and tools that default to UTF-8 can
silently corrupt Cyrillic literals, so use this module (or an explicit
encoding='cp1251') for any file that contains non-ASCII bytes.

CLI:
    edit1251.py check PATH...
    edit1251.py read PATH [--out OUT]
    edit1251.py write PATH TEXTFILE
    edit1251.py replace PATH OLDFILE NEWFILE

`write`/`replace` read their text arguments as UTF-8, encode strictly to
cp1251, and refuse BOM/U+FFFD. `replace` requires exactly one match.
"""

from __future__ import annotations

import argparse
import sys
from pathlib import Path

ENCODING = "cp1251"
BOM = b"\xef\xbb\xbf"
REPLACEMENT = "\ufffd"
REPLACEMENT_BYTES = b"\xef\xbf\xbd"
CYRILLIC = range(0x0400, 0x0500)


def read_text(path: Path) -> str:
    return path.read_bytes().decode(ENCODING)


def validate(data: bytes) -> list[str]:
    problems: list[str] = []
    if data.startswith(BOM):
        problems.append("UTF-8 BOM")
    if REPLACEMENT_BYTES in data:
        problems.append("U+FFFD replacement character")
    try:
        text = data.decode(ENCODING)
    except UnicodeDecodeError as exc:
        problems.append(f"not cp1251: {exc}")
        return problems
    if REPLACEMENT in text:
        problems.append("U+FFFD replacement character")
    # A file that is valid UTF-8 and contains Cyrillic was almost certainly
    # re-encoded by an editor.
    try:
        utf8_text = data.decode("utf-8")
    except UnicodeDecodeError:
        pass
    else:
        if any(ord(ch) in CYRILLIC for ch in utf8_text):
            problems.append("UTF-8 Cyrillic (must be cp1251)")
    return problems


def write_text(path: Path, text: str) -> None:
    if REPLACEMENT in text:
        raise ValueError(f"{path}: refusing to write U+FFFD")
    data = text.encode(ENCODING)
    problems = validate(data)
    if problems:
        raise ValueError(f"{path}: {'; '.join(problems)}")
    path.write_bytes(data)


def _check(paths: list[Path]) -> int:
    failed = False
    for path in paths:
        problems = validate(path.read_bytes())
        if problems:
            failed = True
            print(f"FAIL {path}: {'; '.join(problems)}")
        else:
            print(f"OK   {path}")
    return 1 if failed else 0


def _read(path: Path, out: Path | None) -> int:
    text = read_text(path)
    if out:
        out.write_text(text, encoding="utf-8")
    else:
        sys.stdout.reconfigure(encoding="utf-8")
        print(text, end="")
    return 0


def _write(path: Path, textfile: Path) -> int:
    write_text(path, textfile.read_text(encoding="utf-8"))
    return 0


def _replace(path: Path, oldfile: Path, newfile: Path) -> int:
    text = read_text(path)
    old = oldfile.read_text(encoding="utf-8")
    new = newfile.read_text(encoding="utf-8")
    count = text.count(old)
    if count != 1:
        print(f"{path}: expected exactly one match, found {count}", file=sys.stderr)
        return 2
    write_text(path, text.replace(old, new, 1))
    return 0


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest="command", required=True)

    p_check = sub.add_parser("check")
    p_check.add_argument("paths", nargs="+", type=Path)

    p_read = sub.add_parser("read")
    p_read.add_argument("path", type=Path)
    p_read.add_argument("--out", type=Path, default=None)

    p_write = sub.add_parser("write")
    p_write.add_argument("path", type=Path)
    p_write.add_argument("textfile", type=Path)

    p_replace = sub.add_parser("replace")
    p_replace.add_argument("path", type=Path)
    p_replace.add_argument("oldfile", type=Path)
    p_replace.add_argument("newfile", type=Path)

    args = parser.parse_args(argv)
    if args.command == "check":
        return _check(args.paths)
    if args.command == "read":
        return _read(args.path, args.out)
    if args.command == "write":
        return _write(args.path, args.textfile)
    if args.command == "replace":
        return _replace(args.path, args.oldfile, args.newfile)
    return 2


if __name__ == "__main__":
    raise SystemExit(main())
