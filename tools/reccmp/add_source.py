#!/usr/bin/env python3
"""Attach the recompiled function's C++ source to reccmp report rows.

The HTML report already carries the source reference for each annotated
instruction ("(DIALOG.cpp:1445)") but not the source text.  This tool collects
those references from a report JSON, resolves the file under ``k3_source``,
extracts the function body and stores it on the entity as ``source``.  The
normal report writer then serialises it into the HTML, and the Copy button can
paste the diff plus the current C++ implementation.

Usage (from the repository root, with .venv-reccmp installed):

    python tools/reccmp/add_source.py
    python tools/reccmp/add_source.py DIALOG LOCATION
    python tools/reccmp/add_source.py --dry-run
    python tools/reccmp/add_source.py --reports reports/reccmp

Run it after regenerating reports with reccmp or ``update_html.py``.
"""

from __future__ import annotations

import argparse
import json
import re
import sys
from collections import defaultdict
from pathlib import Path

from reccmp.report import (
    ReccmpReportDeserializeError,
    deserialize_reccmp_report,
    serialize_reccmp_report,
)
from reccmp.report.version1 import get_udiff_for_entity
from reccmp.types import EntityType
from reccmp.utils import write_html_report

try:
    from pydemumble import demangle as demangle_msvc
except ImportError:  # the tool normally runs with .venv-reccmp
    demangle_msvc = None

ROOT = Path(__file__).resolve().parents[2]
SOURCE_ROOT = ROOT / "sd1_source"
VARIANTS_DIR = ROOT / "tools" / "recon" / "header_variants"
VARIANTS_JSON = VARIANTS_DIR / "variants.json"
DEFAULT_REPORTS = ROOT / "reports" / "reccmp"

SOURCE_SUFFIXES = {
    ".c",
    ".cc",
    ".cpp",
    ".cxx",
    ".h",
    ".hh",
    ".hpp",
    ".hxx",
    ".inl",
}
SOURCE_REF_RE = re.compile(r"\(([^():]+):(\d+)(?:, pinned)?\)")
SOURCE_NAME_RE = re.compile(
    r"([A-Za-z0-9_][A-Za-z0-9_.\-]*\.(?:c|cc|cpp|cxx|h|hh|hpp|hxx|inl))\b",
    re.IGNORECASE,
)
CLASS_RE = re.compile(r"\b(?:class|struct)\s+(\w+)")
MAX_MODULE_FILES = 400


def normalize(name: str) -> str:
    return re.sub(r"[^a-z0-9]", "", name.lower())


def build_source_index() -> dict[str, list[Path]]:
    """All project source files by lower-case basename, without toolchain/build copies."""
    index: dict[str, list[Path]] = defaultdict(list)
    for path in SOURCE_ROOT.rglob("*"):
        if not path.is_file() or path.suffix.lower() not in SOURCE_SUFFIXES:
            continue
        if "TOOLCHAIN" in path.parts or "BUILD" in path.parts:
            continue
        index[path.name.lower()].append(path)

    # Header variants are kept outside k3_source and swapped in by the build.
    for path in VARIANTS_DIR.rglob("*"):
        if path.is_file() and path.suffix.lower() in SOURCE_SUFFIXES:
            index[path.name.lower()].append(path)
    return index


def load_header_variants() -> dict[str, dict[str, Path]]:
    """module -> canonical header basename -> the variant actually compiled."""
    if not VARIANTS_JSON.exists():
        return {}

    data = json.loads(VARIANTS_JSON.read_text(encoding="utf-8"))
    variants: dict[str, dict[str, Path]] = {}
    for header in data.get("headers", []):
        canonical = Path(header.get("canonical", "")).name.lower()
        for module, variant_key in header.get("modules", {}).items():
            variant_name = header.get("variants", {}).get(variant_key)
            if not variant_name:
                continue
            path = VARIANTS_DIR / variant_name
            if path.exists():
                variants.setdefault(module.lower(), {})[canonical] = path
    return variants


def choose_source_path(candidates: list[Path], module: str) -> Path | None:
    """Pick the copy under the module's own directory when basenames repeat."""
    wanted = normalize(module)

    def score(path: Path) -> tuple[int, int, int]:
        try:
            rel = path.relative_to(SOURCE_ROOT)
        except ValueError:
            rel = Path("header_variants") / path.relative_to(VARIANTS_DIR)
        parts = [normalize(part) for part in rel.parts]
        own_dir = 1 if parts and parts[0] == wanted else 0
        contains = sum(1 for part in parts if wanted and wanted in part)
        cpp = 1 if path.suffix.lower() in {".c", ".cc", ".cpp", ".cxx"} else 0
        return (own_dir, contains, cpp - len(rel.parts) / 1000.0)

    return max(candidates, key=score) if candidates else None


def resolve_source_path(
    filename: str,
    module: str,
    index: dict[str, list[Path]],
    variants: dict[str, dict[str, Path]],
    path_cache: dict[tuple[str, str], Path | None],
) -> Path | None:
    """The compiled variant of a canonical header wins over the canonical file."""
    key = (filename.lower(), module.lower())
    if key in path_cache:
        return path_cache[key]

    variant = variants.get(module.lower(), {}).get(filename.lower())
    if variant is not None:
        path_cache[key] = variant
        return variant

    path_cache[key] = choose_source_path(index.get(filename.lower(), []), module)
    return path_cache[key]


def read_source(path: Path) -> str | None:
    try:
        raw = path.read_bytes()
    except OSError:
        return None

    if raw.startswith((b"\xff\xfe", b"\xfe\xff")):
        return raw.decode("utf-16", errors="replace")
    if raw.startswith(b"\xef\xbb\xbf"):
        return raw.decode("utf-8-sig", errors="replace")
    try:
        return raw.decode("utf-8")
    except UnicodeDecodeError:
        return raw.decode("cp1251", errors="replace")


def parse_source_refs(line: str) -> list[tuple[str, int]]:
    refs = []
    for match in SOURCE_REF_RE.finditer(line):
        name, number = match.group(1), int(match.group(2))
        if Path(name).suffix.lower() in SOURCE_SUFFIXES:
            refs.append((name, number))
    return refs


def collect_refs(diff) -> list[tuple[str, int]]:
    """Source references from the recompiled side of each diff hunk, in order."""
    refs: list[tuple[str, int]] = []
    for _slug, subgroups in diff or []:
        for subgroup in subgroups:
            for _addr, line, _recomp_addr in subgroup.get("both", []):
                refs.extend(parse_source_refs(line))
            for _addr, line in subgroup.get("recomp", []):
                refs.extend(parse_source_refs(line))
    return refs


def source_names_from_diff(diff) -> list[str]:
    """Source file names mentioned by the diff, e.g. an Assert string path."""
    names: list[str] = []
    seen = set()
    for _slug, subgroups in diff or []:
        for subgroup in subgroups:
            lines = []
            lines.extend(entry[1] for entry in subgroup.get("both", []))
            lines.extend(entry[1] for entry in subgroup.get("orig", []))
            lines.extend(entry[1] for entry in subgroup.get("recomp", []))
            for line in lines:
                for match in SOURCE_NAME_RE.finditer(line):
                    name = Path(match.group(1)).name
                    if name.lower() not in seen:
                        seen.add(name.lower())
                        names.append(name)
    return names


def short_name(name: str) -> str:
    """The part used to spot the definition line (e.g. ScrollButton::Fill -> Fill)."""
    name = search_name(name)
    short = name.rsplit("::", 1)[-1].strip()
    # Report rows name overloads with their argument list, e.g.
    # "COMPILER::ProcessEvent(char *, class MESSAGE *)".  The definition line
    # holds only the identifier, so drop the signature before matching.
    if short.startswith("operator()"):
        return short
    return short.split("(", 1)[0].strip()


def search_name(name: str) -> str:
    """A readable ``Class::Method`` name for a raw or MSVC-decorated row name."""
    if not name.startswith("?"):
        return name
    if demangle_msvc is None:
        return name

    try:
        demangled = demangle_msvc(name)
    except Exception:  # pydemumble raises on malformed input
        return name
    if not demangled or demangled == name:
        return name

    # "private: void __thiscall SEA::WaveXZ(float)" -> "SEA::WaveXZ".
    head = demangled.split("(", 1)[0].strip()
    operator_at = head.rfind("operator")
    if operator_at >= 0:
        return head[operator_at:].strip()
    parts = head.split()
    return parts[-1] if parts else name


def owner_name(name: str) -> str:
    """The class part of ``Class::Method``, or "" for a free function."""
    name = search_name(name)
    if "::" not in name:
        return ""
    return short_name(name.rsplit("::", 1)[0])


TYPE_WORDS = {
    "void",
    "bool",
    "char",
    "short",
    "int",
    "long",
    "float",
    "double",
    "signed",
    "unsigned",
    "wchar_t",
    "dword",
    "byte",
    "word",
}
TYPE_QUALIFIERS = {
    "const",
    "volatile",
    "class",
    "struct",
    "enum",
    "union",
    "typename",
    "register",
    "inline",
    "static",
    "virtual",
    "explicit",
}
IDENTIFIER_RE = re.compile(r"[A-Za-z_]\w*")
TOKEN_RE = re.compile(r"[A-Za-z_]\w*|::|\*|&|<>|\.\.\.|\S")


def signature_param_list(name: str) -> str | None:
    """The text between the parameter parentheses of ``name``, if any."""
    text = name.strip()
    if not text.endswith(")"):
        return None

    # An operator()'s first parentheses are part of the name, not the params.
    offset = 0
    if "operator()" in text:
        offset = text.find("operator()") + len("operator()")

    start = text.find("(", offset)
    if start < 0:
        return None

    depth = 0
    for index in range(start, len(text)):
        char = text[index]
        if char == "(":
            depth += 1
        elif char == ")":
            depth -= 1
            if depth == 0:
                return text[start + 1 : index]
    return None


def split_signature_params(params: str) -> list[str]:
    """Split a parameter list on top-level commas."""
    parts: list[str] = []
    current: list[str] = []
    depth = 0
    angle = 0
    for char in params:
        if char in "([":
            depth += 1
        elif char in ")]":
            depth -= 1
        elif char == "<":
            angle += 1
        elif char == ">":
            angle = max(0, angle - 1)
        elif char == "," and depth == 0 and angle == 0:
            parts.append("".join(current))
            current = []
            continue
        current.append(char)
    if current:
        parts.append("".join(current))
    return [part.strip() for part in parts if part.strip()]


def canonical_param_type(param: str) -> str:
    """Reduce one parameter to its type, ignoring qualifiers and names.

    The report names the overload as the PDB sees it: "char const *" or
    "bool &".  The definition adds the qualifier spelling and parameter name:
    "const char * pString, bool & bNew".  Both become "char*" / "bool&".
    """
    param = param.split("=", 1)[0]
    tokens = [
        token for token in TOKEN_RE.findall(param) if token not in TYPE_QUALIFIERS
    ]
    if not tokens:
        return ""

    # Drop a trailing parameter name: the last identifier is the name when the
    # token before it is a pointer/reference or another type token.  It stays
    # when it is a keyword or part of a qualified type ("std::string").
    last = tokens[-1]
    if (
        len(tokens) > 1
        and IDENTIFIER_RE.fullmatch(last)
        and last not in TYPE_WORDS
        and tokens[-2] != "::"
        and (tokens[-2] in ("*", "&", ">") or IDENTIFIER_RE.fullmatch(tokens[-2]))
    ):
        tokens.pop()

    return "".join(tokens)


def canonical_signature(name: str) -> tuple[str, ...] | None:
    """Canonical parameter types of a name that carries a signature."""
    if name.startswith("?") and demangle_msvc is not None:
        try:
            name = demangle_msvc(name)
        except Exception:
            pass
    params = signature_param_list(name)
    if params is None:
        return None
    return tuple(canonical_param_type(part) for part in split_signature_params(params))


def definition_signature(lines: list[str], start: int) -> tuple[str, ...] | None:
    """Canonical parameter types of the definition beginning at ``start``."""
    chunk: list[str] = []
    for line in lines[start : start + 40]:
        chunk.append(line)
        if "{" in line or ";" in line:
            break
    text = "\n".join(chunk)
    end = len(text)
    for separator in ("{", ";"):
        position = text.find(separator)
        if position >= 0:
            end = min(end, position)
    return canonical_signature(text[:end])


def module_source_files(
    module: str,
    cache: dict[str, list[Path]],
    variants: dict[str, dict[str, Path]],
) -> list[Path]:
    """Files under ``k3_source/<Module>``, with the module's header variants first."""
    key = normalize(module)
    if key in cache:
        return cache[key]

    files: list[Path] = list(variants.get(module.lower(), {}).values())

    for directory in SOURCE_ROOT.iterdir():
        if not directory.is_dir() or normalize(directory.name) != key:
            continue
        for path in directory.rglob("*"):
            if not path.is_file() or path.suffix.lower() not in SOURCE_SUFFIXES:
                continue
            if "BUILD" in path.parts:
                continue
            files.append(path)

    # Shared headers are the last resort for inline definitions.  Keep the
    # variant files above ahead of their canonical originals.
    common_h = SOURCE_ROOT / "Common_h"
    if common_h.is_dir():
        for path in common_h.rglob("*"):
            if path.is_file() and path.suffix.lower() in SOURCE_SUFFIXES:
                files.append(path)

    cpp = {".c", ".cc", ".cpp", ".cxx"}
    variant_paths = set(variants.get(module.lower(), {}).values())

    def rank(path: Path) -> tuple[int, int, int, str]:
        try:
            rel = path.relative_to(SOURCE_ROOT)
        except ValueError:
            rel = Path("header_variants") / path.relative_to(VARIANTS_DIR)
        variant = 0 if path in variant_paths else 1
        return (
            variant,
            len(rel.parts),
            path.suffix.lower() not in cpp,
            str(path).lower(),
        )

    files.sort(key=rank)
    cache[key] = files[:MAX_MODULE_FILES]
    return cache[key]


def nearest_class(lines: list[str], index: int, window: int = 2000) -> str | None:
    for pos in range(index, max(-1, index - window), -1):
        match = CLASS_RE.search(lines[pos])
        if match:
            return match.group(1)
    return None


def inactive_xbox_lines(lines: list[str]) -> set[int]:
    """Line indexes inside an inactive ``_XBOX`` preprocessor branch.

    The sources keep an XBOX stub of some functions next to the Windows body.
    Both have the same name, so the name search must not pick the stub.  Only
    ``_XBOX`` is evaluated (it is undefined for this build); other conditionals
    are left alone, and an ambiguous pair then yields no source instead of a
    guessed one.
    """
    inactive: set[int] = set()
    stack: list[tuple[str, bool | None]] = []
    in_block_comment = False

    def masked() -> bool:
        return any(kind == "xbox" and condition is False for kind, condition in stack)

    for index, line in enumerate(lines):
        if masked():
            inactive.add(index)

        # Read the directive outside comments and strings.
        code: list[str] = []
        i = 0
        in_string: str | None = None
        while i < len(line):
            ch = line[i]
            nxt = line[i + 1] if i + 1 < len(line) else ""
            if in_block_comment:
                if ch == "*" and nxt == "/":
                    in_block_comment = False
                    i += 2
                    continue
                i += 1
                continue
            if in_string is not None:
                if ch == "\\":
                    i += 2
                    continue
                if ch == in_string:
                    in_string = None
                i += 1
                continue
            if ch == "/" and nxt == "/":
                break
            if ch == "/" and nxt == "*":
                in_block_comment = True
                i += 2
                continue
            if ch in ('"', "'"):
                in_string = ch
                i += 1
                continue
            code.append(ch)
            i += 1

        match = re.match(r"\s*#\s*(\w+)\b(.*)", "".join(code))
        if match is None:
            continue

        directive, rest = match.group(1), match.group(2).strip()
        if directive in ("ifdef", "ifndef"):
            if rest == "_XBOX":
                stack.append(("xbox", directive == "ifndef"))
            else:
                stack.append(("other", None))
        elif directive == "if":
            defined = re.search(r"(!\s*)?defined\s*\(?\s*_XBOX\b", rest)
            if defined is not None:
                stack.append(("xbox", defined.group(1) is not None))
            elif re.search(r"\b_XBOX\b", rest):
                stack.append(("xbox", False))
            else:
                stack.append(("other", None))
        elif directive == "else" and stack:
            kind, condition = stack[-1]
            if kind == "xbox":
                stack[-1] = ("xbox", not condition)
        elif directive == "elif" and stack and stack[-1][0] == "xbox":
            # The XBOX-specific branches all reduce to the same known value.
            stack[-1] = ("xbox", False)
        elif directive == "endif" and stack:
            stack.pop()

    return inactive


def starts_definition(lines: list[str], index: int, limit: int = 40) -> bool:
    """True when the statement at ``index`` opens a body rather than ending.

    A call such as ``return Initialize();  // comment`` looks like a definition
    to the name search until its semicolon is found.  Strip comments and walk
    to the first top-level ``{`` or ``;``: a definition reaches the brace, a
    declaration or call reaches the semicolon first.
    """
    in_block_comment = False

    for line in lines[index : index + limit]:
        i = 0
        in_string: str | None = None
        while i < len(line):
            ch = line[i]
            nxt = line[i + 1] if i + 1 < len(line) else ""
            if in_block_comment:
                if ch == "*" and nxt == "/":
                    in_block_comment = False
                    i += 2
                    continue
                i += 1
                continue
            if in_string is not None:
                if ch == "\\":
                    i += 2
                    continue
                if ch == in_string:
                    in_string = None
                i += 1
                continue
            if ch == "/" and nxt == "/":
                break
            if ch == "/" and nxt == "*":
                in_block_comment = True
                i += 2
                continue
            if ch in ('"', "'"):
                in_string = ch
                i += 1
                continue
            if ch == "{":
                return True
            if ch == ";":
                return False
            i += 1

    return False


def find_definition_in_file(
    path: Path,
    name: str,
    text_cache: dict[Path, list[str] | None],
    definition_cache: dict[tuple[Path, str], int | None],
) -> int | None:
    key = (path, name)
    if key in definition_cache:
        return definition_cache[key]

    if path not in text_cache:
        text = read_source(path)
        text_cache[path] = text.splitlines() if text is not None else None
    lines = text_cache[path]
    if not lines:
        definition_cache[key] = None
        return None

    short = short_name(name)
    owner = owner_name(name)
    if not short:
        definition_cache[key] = None
        return None

    pattern = re.compile(r"(?<![\w.>])" + re.escape(short) + r"\s*\(")
    qualified = (
        re.compile(
            r"\b"
            + re.escape(owner)
            + r"\s*::\s*"
            + re.escape(short)
            + r"\s*\("
        )
        if owner
        else None
    )

    candidates: list[int] = []
    inactive = inactive_xbox_lines(lines)

    for index, line in enumerate(lines):
        if index in inactive:
            continue
        stripped = line.lstrip()
        if stripped.startswith(("#", "//", "*", "/*")):
            continue
        if not pattern.search(line):
            continue

        is_qualified = bool(qualified and qualified.search(line))
        if owner and not is_qualified:
            other = re.search(
                r"(\w+)\s*::\s*" + re.escape(short) + r"\s*\(", line
            )
            if other and normalize(other.group(1)) != normalize(owner):
                continue
            enclosing = nearest_class(lines, index)
            if enclosing is not None and normalize(enclosing) != normalize(owner):
                continue

        # A declaration or a call without a body is of no use here.
        if not starts_definition(lines, index):
            continue

        candidates.append(index + 1)

    if not candidates:
        definition_cache[key] = None
        return None

    # An overloaded name in the report carries its parameter types.  Use them
    # to choose the matching definition instead of the first Convert() found.
    wanted = canonical_signature(name)
    if wanted is not None and len(candidates) > 1:
        exact = [
            start
            for start in candidates
            if definition_signature(lines, start - 1) == wanted
        ]
        if exact:
            definition_cache[key] = exact[0]
            return exact[0]

        same_count = [
            start
            for start in candidates
            if (signature := definition_signature(lines, start - 1)) is not None
            and len(signature) == len(wanted)
        ]
        if len(same_count) == 1:
            definition_cache[key] = same_count[0]
            return same_count[0]

        # Several overloads and no type-level winner: a wrong body is worse
        # than none.
        definition_cache[key] = None
        return None

    definition_cache[key] = candidates[0]
    return candidates[0]


def find_source_by_name(
    name: str,
    diff,
    module: str,
    index: dict[str, list[Path]],
    text_cache: dict[Path, list[str] | None],
    path_cache: dict[tuple[str, str], Path | None],
    module_cache: dict[str, list[Path]],
    definition_cache: dict[tuple[Path, str], int | None],
    variants: dict[str, dict[str, Path]],
) -> str | None:
    paths: list[Path] = []
    seen: set[Path] = set()

    def add(path: Path | None):
        if path is not None and path not in seen:
            seen.add(path)
            paths.append(path)

    for filename in source_names_from_diff(diff):
        add(resolve_source_path(filename, module, index, variants, path_cache))

    # An inline definition can live in another module's header (e.g.
    # GAMEUTILS calls AIFlowGraph::Load, defined in Sea_ai/AIFlowGraph.h).
    owner = owner_name(name)
    if owner:
        for suffix in SOURCE_SUFFIXES:
            for path in index.get(f"{owner.lower()}{suffix}", []):
                add(path)

    for path in module_source_files(module, module_cache, variants):
        add(path)

    for path in paths:
        start = find_definition_in_file(path, name, text_cache, definition_cache)
        if start is None:
            continue
        source = extract_source(path, [(path.name, start)], name, text_cache)
        if source:
            return source

    return None


def find_closing_brace(lines: list[str], start: int) -> int | None:
    """One-based line of the brace that closes the definition, if any."""
    depth = 0
    saw_open = False
    in_block_comment = False

    for index in range(start - 1, len(lines)):
        line = lines[index]
        i = 0
        in_string: str | None = None
        while i < len(line):
            ch = line[i]
            nxt = line[i + 1] if i + 1 < len(line) else ""
            if in_block_comment:
                if ch == "*" and nxt == "/":
                    in_block_comment = False
                    i += 2
                    continue
                i += 1
                continue
            if in_string is not None:
                if ch == "\\":
                    i += 2
                    continue
                if ch == in_string:
                    in_string = None
                i += 1
                continue
            if ch == "/" and nxt == "/":
                break
            if ch == "/" and nxt == "*":
                in_block_comment = True
                i += 2
                continue
            if ch in ('"', "'"):
                in_string = ch
                i += 1
                continue
            if ch == "{":
                depth += 1
                saw_open = True
            elif ch == "}":
                depth -= 1
                if saw_open and depth == 0:
                    return index + 1
            i += 1

    return None


def extract_source(
    path: Path,
    refs: list[tuple[str, int]],
    name: str,
    text_cache: dict[Path, list[str] | None],
) -> str | None:
    if path not in text_cache:
        text = read_source(path)
        text_cache[path] = text.splitlines() if text is not None else None

    lines = text_cache[path]
    if not lines:
        return None

    min_line = max(1, min(line for _file, line in refs))
    max_line = min(len(lines), max(line for _file, line in refs))
    if min_line > max_line:
        return None

    short = short_name(name)
    start = min_line

    # The first annotated instruction is normally on the definition line.  If
    # it is inside the body, look back for the signature.
    earlier = [
        index + 1
        for index in range(max(0, min_line - 61), min_line)
        if short and short in lines[index] and "(" in lines[index]
    ]
    if earlier:
        start = earlier[-1]
    elif short:
        for index in range(min_line - 1, min(len(lines), min_line + 5)):
            if short in lines[index] and "(" in lines[index]:
                start = index + 1
                break

    end = find_closing_brace(lines, start)
    if end is None:
        end = max_line
    end = max(end, max_line)
    end = min(end, len(lines))
    if end < start:
        return None

    selected = lines[start - 1 : end]
    selected_text = "\n".join(selected)
    if short and short not in selected_text:
        return None

    owner = owner_name(name)
    if owner and f"{owner}::{short}" not in selected_text:
        # A definition of a different class with the same method name is not
        # this function (common with inlined helpers from another file).
        other = re.search(
            r"(\w+)\s*::\s*" + re.escape(short) + r"\s*\(", selected_text
        )
        if other and normalize(other.group(1)) != normalize(owner):
            return None

        # An inline definition has no Class:: prefix; require the enclosing
        # class to be the owner instead.
        enclosing = nearest_class(lines, start - 1)
        if enclosing is not None and normalize(enclosing) != normalize(owner):
            return None

    header = f"// {path.relative_to(ROOT).as_posix()}:{start}-{end}"
    body = "\n".join(line.rstrip() for line in selected)
    return f"{header}\n{body}"


def add_sources_to_report(
    report,
    index: dict[str, list[Path]],
    text_cache: dict[Path, list[str] | None],
    path_cache: dict[tuple[str, str], Path | None],
    module_cache: dict[str, list[Path]],
    definition_cache: dict[tuple[Path, str], int | None],
    variants: dict[str, dict[str, Path]],
) -> int:
    """Set entity.source for functions whose diff names a project source file."""
    module = Path(report.filename).stem
    added = 0

    for entity in report.entities.values():
        # Rebuild from scratch so a later, more precise run can drop a stale
        # snippet as well as replace a wrong one.
        entity.source = None
        # Data/vtable rows, compiler-generated thunks, stubs and library code
        # have no reconstructed C++ body to show (and a name search there is
        # more likely to pick the wrong overload).
        if entity.type != EntityType.FUNCTION or entity.is_stub or entity.is_library:
            continue

        diff = entity.udiff or get_udiff_for_entity(entity)
        if not diff:
            continue

        refs = collect_refs(diff)
        source = None
        if refs:
            by_file: dict[str, list[tuple[str, int]]] = defaultdict(list)
            for filename, line in refs:
                by_file[filename].append((filename, line))

            # The first referenced file usually holds the definition; try it
            # first, then the file with the most references.
            candidates = sorted(
                by_file,
                key=lambda name: (-len(by_file[name]), refs.index(by_file[name][0])),
            )
            first_file = refs[0][0]
            if first_file in candidates:
                candidates.remove(first_file)
                candidates.insert(0, first_file)

            for filename in candidates:
                path = resolve_source_path(
                    filename, module, index, variants, path_cache
                )
                if path is None:
                    continue
                source = extract_source(
                    path, by_file[filename], entity.name, text_cache
                )
                if source:
                    break

        if not source:
            source = find_source_by_name(
                entity.name,
                diff,
                module,
                index,
                text_cache,
                path_cache,
                module_cache,
                definition_cache,
                variants,
            )

        if source:
            entity.source = source
            added += 1

    return added


def process_report(
    json_path: Path,
    html_path: Path,
    index: dict[str, list[Path]],
    text_cache: dict[Path, list[str] | None],
    path_cache: dict[tuple[str, str], Path | None],
    module_cache: dict[str, list[Path]],
    definition_cache: dict[tuple[Path, str], int | None],
    variants: dict[str, dict[str, Path]],
    *,
    write_json: bool,
) -> tuple[int, int]:
    report = deserialize_reccmp_report(json_path.read_text(encoding="utf-8"))
    added = add_sources_to_report(
        report,
        index,
        text_cache,
        path_cache,
        module_cache,
        definition_cache,
        variants,
    )

    if write_json:
        json_path.write_text(
            serialize_reccmp_report(report, diff_included=True),
            encoding="utf-8",
            newline="",
        )
    write_html_report(str(html_path), report)
    return added, len(report.entities)


def make_source_context() -> tuple:
    """Caches shared by many reports in one run."""
    return (build_source_index(), {}, {}, {}, {}, load_header_variants())


def add_source_to_files(
    json_path: Path,
    html_path: Path,
    context: tuple,
    *,
    write_json: bool = True,
) -> tuple[int, int]:
    (
        index,
        text_cache,
        path_cache,
        module_cache,
        definition_cache,
        variants,
    ) = context
    return process_report(
        json_path,
        html_path,
        index,
        text_cache,
        path_cache,
        module_cache,
        definition_cache,
        variants,
        write_json=write_json,
    )


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument(
        "targets", nargs="*", help="only reports whose name starts with these targets"
    )
    parser.add_argument(
        "--reports", type=Path, default=DEFAULT_REPORTS, help="report directory"
    )
    parser.add_argument("--dry-run", action="store_true", help="measure only")
    args = parser.parse_args(argv)

    if not args.reports.is_dir():
        parser.error(f"report directory not found: {args.reports}")

    index = build_source_index()
    text_cache: dict[Path, list[str] | None] = {}
    path_cache: dict[tuple[str, str], Path | None] = {}
    module_cache: dict[str, list[Path]] = {}
    definition_cache: dict[tuple[Path, str], int | None] = {}
    variants = load_header_variants()
    wanted = [target.lower() for target in args.targets]

    json_files = sorted(args.reports.glob("*.json"))
    if wanted:
        json_files = [
            path
            for path in json_files
            if any(path.stem.lower().startswith(target) for target in wanted)
        ]

    missing_html = []
    total_added = 0
    for json_path in json_files:
        html_path = json_path.with_suffix(".html")
        if not html_path.exists():
            missing_html.append(html_path.name)
            continue
        if args.dry_run:
            try:
                report = deserialize_reccmp_report(
                    json_path.read_text(encoding="utf-8")
                )
            except ReccmpReportDeserializeError:
                # The directory also holds non-report JSON (binequiv, totals).
                continue
            added = add_sources_to_report(
                report,
                index,
                text_cache,
                path_cache,
                module_cache,
                definition_cache,
                variants,
            )
            total = len(report.entities)
            print(f"would add {added:4d}/{total:4d}  {json_path.name}")
            total_added += added
            continue

        try:
            added, total = process_report(
                json_path,
                html_path,
                index,
                text_cache,
                path_cache,
                module_cache,
                definition_cache,
                variants,
                write_json=True,
            )
        except ReccmpReportDeserializeError:
            continue
        total_added += added
        print(f"added {added:4d}/{total:4d}  {json_path.name}")

    if missing_html:
        print(f"\nskipped {len(missing_html)} JSON files without HTML", file=sys.stderr)
        for name in missing_html[:10]:
            print(f"  {name}", file=sys.stderr)

    print(f"\n{'would add' if args.dry_run else 'added'} source to {total_added} rows")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
