#!/usr/bin/env python3
"""Static lint for reccmp annotation files.

reccmp parses ``reccmp/annotations/<Module>.cpp``; the files are not compiled.
Three annotation mistakes are silent at parse time and only show up as rows that
differ in a label rather than in code:

* A VTABLE marker whose class is written as ``class A::B {};``.  The parser
  builds the vtable name from the declaration scope and drops the ``A::B``
  qualifier, so ``class MODEL::RenderTuner {};`` registers as ``RenderTuner``
  and can never match the PDB name ``MODEL::RenderTuner::`vftable'``.  Keep the
  qualifier with a namespace block instead::

      namespace MODEL {
      // VTABLE: LOCATION 0x10056dd8
      class RenderTuner {};
      }

* Two markers of different types on one address (e.g. ``LIBRARY`` and
  ``VTABLE``).  One of them silently wins; the loser disappears.  Removing the
  wrong marker is the fix.

* A note placed between a FUNCTION/LIBRARY/... marker and the symbol-name
  line.  reccmp reads the name from the line immediately after the marker, so
  an inserted dated note leaves the marker nameless and the row disappears.
  Notes belong after the name line (or before the marker).

* A marker whose address is not in the section its type implies: a
  FUNCTION/LIBRARY/... marker on .data/.rdata, or a VTABLE marker in an
  executable section.  The recovered inventory contains such entries.

Usage::

    python tools/reccmp/annotations_lint.py                 # all files
    python tools/reccmp/annotations_lint.py --staged        # staged files only
    python tools/reccmp/annotations_lint.py --strict        # warnings fail too
    python tools/reccmp/annotations_lint.py --refs ref/Modules

Exit code is 1 on errors (and on warnings with ``--strict``).  The checks that
need a reference binary are skipped when ``--refs`` does not exist.
"""

from __future__ import annotations

import argparse
import glob
import io
import os
import re
import subprocess
import sys

MARKER = re.compile(
    r"^\s*//\s*(FUNCTION|STUB|LIBRARY|SYNTHETIC|TEMPLATE|VTABLE|GLOBAL|STRING|LINE)"
    r":\s*(\w+)\s+(0x[0-9a-fA-F]+)"
)
CLASS_DECL = re.compile(r"^\s*(?:class|struct)\s+([A-Za-z_]\w*(?:::[A-Za-z_]\w*)+)\s*(?::|\{)")
NOTE_DATE = re.compile(r"\(20\d\d-\d\d-\d\d\)")

CODE_TYPES = {"FUNCTION", "STUB", "LIBRARY", "SYNTHETIC", "TEMPLATE"}
IMAGE_SCN_MEM_EXECUTE = 0x20000000


class Issue:
    __slots__ = ("level", "path", "line", "message")

    def __init__(self, level: str, path: str, line: int, message: str):
        self.level = level
        self.path = path
        self.line = line
        self.message = message

    def __str__(self) -> str:
        return f"{self.path}:{self.line}: {self.level}: {self.message}"


def repo_root() -> str:
    return os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))


def staged_annotations(root: str) -> list[str]:
    proc = subprocess.run(
        ["git", "diff", "--cached", "--name-only", "--diff-filter=ACM"],
        cwd=root,
        capture_output=True,
        text=True,
    )
    if proc.returncode != 0:
        raise SystemExit("git diff --cached failed: " + (proc.stderr or "").strip())
    out = []
    for name in proc.stdout.splitlines():
        name = name.strip().replace("\\", "/")
        if name.startswith("reccmp/annotations/") and name.lower().endswith(".cpp"):
            out.append(os.path.join(root, name))
    return out


def read_lines(path: str) -> list[str]:
    # reccmp parses annotations as UTF-8; Cyrillic comments must decode.
    return io.open(path, encoding="utf-8", errors="replace").read().splitlines()


class SectionIndex:
    """Address -> executable flag for the reference modules (lazy, cached)."""

    def __init__(self, refs: str | None):
        self.refs = refs
        self._modules: dict[str, object | None] = {}

    def _pe(self, module: str):
        if module in self._modules:
            return self._modules[module]
        result = None
        if self.refs and os.path.isdir(self.refs):
            for name in os.listdir(self.refs):
                stem, _ = os.path.splitext(name)
                if stem.lower() == module.lower():
                    try:
                        import pefile

                        result = pefile.PE(os.path.join(self.refs, name), fast_load=True)
                    except Exception:
                        result = None
                    break
        self._modules[module] = result
        return result

    def executable(self, module: str, addr: int):
        pe = self._pe(module)
        if pe is None:
            return None
        base = pe.OPTIONAL_HEADER.ImageBase
        for section in pe.sections:
            start = base + section.VirtualAddress
            size = max(section.Misc_VirtualSize, section.SizeOfRawData)
            if start <= addr < start + size:
                return bool(section.Characteristics & IMAGE_SCN_MEM_EXECUTE)
        return None


def lint_file(path: str, sections: SectionIndex) -> list[Issue]:
    issues: list[Issue] = []
    raw = open(path, "rb").read()
    try:
        raw.decode("utf-8")
    except UnicodeDecodeError as exc:
        line = raw[: exc.start].count(b"\n") + 1
        issues.append(
            Issue(
                "error",
                path,
                line,
                "annotation file is not valid UTF-8; reccmp rejects it and "
                "reports a single row. Re-encode the file as UTF-8 (engine "
                "sources stay cp1251).",
            )
        )
    lines = read_lines(path)
    by_address: dict[int, list[tuple[str, int]]] = {}

    for index, line in enumerate(lines):
        match = MARKER.match(line)
        if not match:
            continue
        kind, module, address_text = match.group(1), match.group(2), match.group(3)
        address = int(address_text, 16)
        by_address.setdefault(address, []).append((kind, index + 1))

        if kind == "VTABLE":
            for probe in range(index + 1, min(index + 4, len(lines))):
                text = lines[probe].strip()
                if not text or text.startswith("//"):
                    continue
                decl = CLASS_DECL.match(text)
                if decl:
                    issues.append(
                        Issue(
                            "error",
                            path,
                            index + 1,
                            f"VTABLE class {decl.group(1)!r} has a namespace qualifier; "
                            "the parser drops it. Wrap the marker and class in "
                            "`namespace X { ... }` so the name matches the PDB.",
                        )
                    )
                break

        if kind in CODE_TYPES:
            following = lines[index + 1].strip() if index + 1 < len(lines) else ""
            if NOTE_DATE.search(following):
                issues.append(
                    Issue(
                        "error",
                        path,
                        index + 1,
                        "a dated note sits between the marker and its symbol name; "
                        "reccmp needs the name on the next line. Move the note "
                        "after the name (or before the marker).",
                    )
                )

        is_exec = sections.executable(module, address)
        if is_exec is None:
            continue
        if kind in CODE_TYPES and not is_exec:
            issues.append(
                Issue(
                    "warning",
                    path,
                    index + 1,
                    f"{kind} marker at {address_text} is not in an executable section; "
                    "the recovered inventory often puts functions on data.",
                )
            )
        elif kind == "VTABLE" and is_exec:
            issues.append(
                Issue(
                    "warning",
                    path,
                    index + 1,
                    f"VTABLE marker at {address_text} is inside an executable section.",
                )
            )

    for address, markers in sorted(by_address.items()):
        if len(markers) < 2:
            continue
        kinds = {kind for kind, _ in markers}
        where = ", ".join(f"{kind} line {line}" for kind, line in markers)
        if len(kinds) > 1:
            issues.append(
                Issue(
                    "error",
                    path,
                    markers[0][1],
                    f"markers of different types on 0x{address:x} ({where}); "
                    "one silently wins - remove the wrong one.",
                )
            )
        else:
            issues.append(
                Issue(
                    "warning",
                    path,
                    markers[0][1],
                    f"duplicate {markers[0][0]} markers on 0x{address:x} ({where}).",
                )
            )

    return issues


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("files", nargs="*", help="annotation files (default: all)")
    parser.add_argument("--staged", action="store_true", help="lint staged files only")
    parser.add_argument("--strict", action="store_true", help="warnings fail too")
    parser.add_argument(
        "--refs",
        default=None,
        help="reference modules directory (default: <root>/ref/Modules)",
    )
    args = parser.parse_args()

    root = repo_root()
    if args.files:
        files = [os.path.abspath(f) for f in args.files]
    elif args.staged:
        files = staged_annotations(root)
        if not files:
            return 0
    else:
        files = sorted(glob.glob(os.path.join(root, "reccmp", "annotations", "*.cpp")))

    refs = args.refs if args.refs is not None else os.path.join(root, "ref", "Modules")
    sections = SectionIndex(refs)

    issues: list[Issue] = []
    for path in files:
        issues.extend(lint_file(path, sections))

    errors = [i for i in issues if i.level == "error"]
    warnings = [i for i in issues if i.level == "warning"]
    for issue in issues:
        print(issue)

    if issues:
        print(
            f"\nannotations_lint: {len(errors)} error(s), {len(warnings)} warning(s) "
            f"in {len(files)} file(s).",
            file=sys.stderr,
        )
    if errors or (args.strict and warnings):
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
