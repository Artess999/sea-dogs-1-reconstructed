"""Read-only scanner for the AGENTS.md matching-decompilation style rules (1-8).

The scanner is deterministic, uses only the Python standard library, and never
writes to the repository except for the optional ``--json`` report.  It reads
``sd1_source/`` (excluding ``BUILD`` and ``TOOLCHAIN``), groups findings by
module and rule, and classifies each finding as one of:

* ``candidate`` - needs manual review (the only status ``--fail-on`` counts);
* ``likely_exempt`` - heuristic exemption documented in the scanner (layout
  placeholders, local scratch arrays, approved
  constant forms, cleanup gotos, etc.);
* ``approved_exception`` - an explicit user-approved exception from AGENTS.md
  (currently the rule-4 inline-asm allowlist).

The scanner is a helper, not an acceptance gate: every non-candidate finding is
still emitted with ``--include-exempt`` so documented exemptions stay
transparent.

Usage::

    python tools/recon/style_rules_scan.py
    python tools/recon/style_rules_scan.py --module TOUCH --module SHIP --rule 4
    python tools/recon/style_rules_scan.py --all --format json --json report.json
    python tools/recon/style_rules_scan.py --module CORE --fail-on candidate

Exit code is non-zero only when ``--fail-on candidate`` is passed and at least
one ``candidate`` finding exists (2 for invalid CLI/module/root usage).
"""

from __future__ import annotations

import argparse
import bisect
import json
import re
import sys
from collections import Counter, defaultdict
from dataclasses import dataclass, field
from pathlib import Path
from typing import Iterable

try:
    from sd1_paths import ROOT as DEFAULT_ROOT
except ImportError:  # pragma: no cover - direct script execution fallback
    DEFAULT_ROOT = Path(__file__).resolve().parents[2]

SOURCE_DIR = "sd1_source"
SOURCE_EXTS = {".c", ".cc", ".cpp", ".cxx", ".h", ".hh", ".hpp", ".hxx", ".inl"}
SKIP_PARTS = {"BUILD", "TOOLCHAIN"}

CANDIDATE = "candidate"
LIKELY_EXEMPT = "likely_exempt"
APPROVED_EXCEPTION = "approved_exception"

RULE_NAMES = {
    1: "raw pointer arithmetic",
    2: "dummy variables / artificial volatility",
    3: "cast chains",
    4: "inline assembly / intrinsics",
    5: "goto / labels",
    6: "semantic names",
    7: "array byte-walking / byte offsets",
    8: "magic numbers / capacity constants",
}

CONTROL_KEYWORDS = {
    "if",
    "else",
    "for",
    "while",
    "do",
    "switch",
    "case",
    "default",
    "return",
    "goto",
    "break",
    "continue",
    "sizeof",
    "new",
    "delete",
    "throw",
    "try",
    "catch",
    "class",
    "struct",
    "union",
    "enum",
    "namespace",
    "using",
    "typedef",
    "template",
    "typename",
}

DECL_SKIP_KEYWORDS = CONTROL_KEYWORDS | {
    "public",
    "private",
    "protected",
    "signals",
    "slots",
    "operator",
}

TYPE_KEYWORDS = {
    "auto",
    "bool",
    "char",
    "const",
    "double",
    "enum",
    "extern",
    "float",
    "inline",
    "int",
    "long",
    "mutable",
    "register",
    "short",
    "signed",
    "static",
    "struct",
    "typename",
    "union",
    "unsigned",
    "void",
    "volatile",
    "class",
    "const",
    "__int8",
    "__int16",
    "__int32",
    "__int64",
    "wchar_t",
}

TYPE_ALIASES = {
    "byte",
    "word",
    "dword",
    "s8",
    "u8",
    "s16",
    "u16",
    "s32",
    "u32",
    "s64",
    "u64",
    "int8",
    "uint8",
    "int16",
    "uint16",
    "int32",
    "uint32",
    "int64",
    "uint64",
    "size_t",
    "ssize_t",
    "ptrdiff_t",
    "intptr_t",
    "uintptr_t",
    "BOOL",
    "BOOLEAN",
    "BYTE",
    "CHAR",
    "UCHAR",
    "SHORT",
    "USHORT",
    "WORD",
    "DWORD",
    "INT",
    "UINT",
    "LONG",
    "ULONG",
    "LONGLONG",
    "ULONGLONG",
    "FLOAT",
    "DOUBLE",
    "HRESULT",
    "LPSTR",
    "LPCSTR",
    "LPWSTR",
    "LPCWSTR",
    "LPVOID",
    "LPCVOID",
    "LPBYTE",
    "LPDWORD",
    "HANDLE",
    "HWND",
    "HDC",
    "HINSTANCE",
    "HMODULE",
    "HKEY",
    "RECT",
    "RECT_F",
    "POINT",
    "POINT_F",
    "CVECTOR",
    "VECTOR",
    "COLORREF",
    "WPARAM",
    "LPARAM",
    "LRESULT",
    "GUID",
    "REFGUID",
    "REFIID",
}

TYPE_LIKE_RE = re.compile(r"^(?:[A-Z][A-Za-z0-9_]*|_*[a-z0-9_]+_t|u?int(?:8|16|32|64)_t|u?int(?:8|16|32|64))$")

INTRINSIC_RE = re.compile(
    r"\b(?:"
    r"_rotl|_rotr|_rotl8|_rotr8|_rotl16|_rotr16|_rotl64|_rotr64|"
    r"__rdtsc|__rdtscp|__cpuid|__emit|__nop|"
    r"_ReadWriteBarrier|_ReadBarrier|_WriteBarrier|_ReadWriteBarrier|"
    r"_ReturnAddress|_AddressOfReturnAddress|"
    r"_byteswap_ushort|_byteswap_ulong|_byteswap_uint64|"
    r"_BitScanForward|_BitScanReverse|_BitScanForward64|_BitScanReverse64|"
    r"_Interlocked\w+|_mm_\w+|_mm256_\w+|_m_\w+"
    r")\b"
)

INLINE_ASM_RE = re.compile(r"\b(?:__asm|_asm)\b|\basm\s*\(|\b__declspec\s*\(\s*naked\s*\)")

# AGENTS.md rule 4 approved inline-assembly exceptions, keyed by path below
# sd1_source/ and method/function short name.  Keep in sync with AGENTS.md.
APPROVED_ASM: dict[str, dict[str, str]] = {
    "CORE/a_action.cpp": {"LoadAction": "CORE_ACTION::LoadAction"},
    "TOWN/f_font.cpp": {"BlendSurfaces": "TWN_FONT::BlendSurfaces"},
    "MENU/font_text.cpp": {"BlendSurfaces": "MenuFont::BlendSurfaces"},
    "MENU/ui_helpers.cpp": {"SaveSurfaceAsTga": "SaveSurfaceAsTga"},
    "INTRODUCTION/g_font.cpp": {"BlendSurfaces": "INTRO_FONT::BlendSurfaces"},
    "STATUS/u_font.cpp": {"BlendSurfaces": "STATUS_FONT::BlendSurfaces"},
    "RANSACK/f_font.cpp": {"BlendSurfaces": "RansackFont::BlendSurfaces"},
    "MAP/4_font.cpp": {"BlendSurfaces": "MAP_FONT::BlendSurfaces"},
    "INTRODUCTION_NEW/g_font.cpp": {"BlendSurfaces": "INTRO_FONT::BlendSurfaces"},
    "VideoCamera/d_avi.cpp": {"Frame": "VIDEO_AVI::Frame"},
    "ENGINE/g06_api2.cpp": {"SaveScreenTga": "ENGINE_2D_API::SaveScreenTga"},
    "ENGINE/g03_texture.cpp": {"TakeScreenshot": "TakeScreenshot"},
    "MENU/entity.cpp": {"Realize": "MenuEntity::Realize"},
    "RANSACK/i_entity.cpp": {"Realize": "RansackEntity::Realize"},
    "TOWN/TOWN.cpp": {"Realize": "TOWN::Realize"},
    "sea/SEA.cpp": {"Realize": "SEA::Realize"},
    "ENGINE/g09_layer.cpp": {"ExecuteNormal": "LAYER::ExecuteNormal"},
    "ENGINE/g02_server.cpp": {"Realize_Layers": "SERVER::Realize_Layers"},
    "VideoCamera/b_camera.cpp": {"Execute": "VideoCamera::Execute"},
    "ENGINE/g05_geom.cpp": {"LoadFile": "GEOMETRY::LoadFile"},
    "ENGINE/g11_skin.cpp": {"RenderGeometry": "ENGINE::RenderGeometry"},
    "ENGINE/g12_math.cpp": {"DrawMesh": "ENGINE_3D_RENDERER::DrawMesh"},
    "ENGINE/g10_light.cpp": {"ApplySpecular": "ENGINE_LIGHT_ITEM::ApplySpecular"},
    "ENGINE/g04_render.cpp": {"BlendRawSprite": "ENGINE::BlendRawSprite"},
    "WaterTrail/c_points.cpp": {"BuildStrip": "WaterTrail::BuildStrip"},
}

CLEANUP_LABEL_RE = re.compile(
    r"^(?:.*_)?(?:fail\w*|error\w*|err\w*|cleanup\w*|exit\w*|done|finish\w*|finished|"
    r"out|end|found|abort\w*|ret\w*|return\w*|bail\w*|cleanup_label)$",
    re.IGNORECASE,
)

CLEANUP_CALL_WORDS = {
    "return",
    "free",
    "delete",
    "CloseHandle",
    "Release",
    "ReleaseDC",
    "Destroy",
    "DestroyWindow",
    "Unload",
    "Close",
    "fclose",
    "delete[]",
    "Cleanup",
    "Free",
}

PLACEHOLDER_NAME_RE = re.compile(
    r"(?i)^(?:tmp\d*|temp\d*|tmp\d*_\w+|temp\d*_\w+|var\d*|foo\d*|bar\d*|baz\d*|qux\d*|"
    r"dummy\d*|xxx\d*|yyy\d*|zzz\d*|abc\d*|test\d+|placeholder\d*)$"
)
NUMBERED_NAME_RE = re.compile(r"^[A-Za-z]{1,4}\d+$")
UNK_NAME_RE = re.compile(r"(?:^|_)unk(?:_|\d|[A-Z0-9]|$)")
LAYOUT_PLACEHOLDER_NAME_RE = re.compile(r"(?i)(?:^|_)(?:unk|pad|padding)(?:_|\d|$)")
CONVENTIONAL_COORDINATE_NAMES = {"x", "y", "z"}
CONVENTIONAL_LOOP_NAMES = {"i", "j", "k"}
DUMMY_NAME_RE = re.compile(
    r"(?i)^(?:dummy\w*|unused\w*|unused_\w*|discard\w*|ignored?|ignored\d+|junk\w*|garbage\w*|throwaway\w*)$"
)

CAPACITY_TOKENS = {
    "CAPACITY",
    "CAPACITIES",
    "COUNT",
    "COUNTS",
    "SIZE",
    "SIZES",
    "LENGTH",
    "LENGTHS",
    "LEN",
    "SLOTS",
    "BYTES",
    "CHARS",
    "WIDTH",
    "HEIGHT",
    "TEXT",
    "NAME",
    "NAMES",
    "PATH",
    "PATHS",
    "LIMIT",
    "MAX",
    "MIN",
    "DEPTH",
    "ROWS",
    "COLS",
    "COLUMNS",
    "RECORDS",
    "POINTS",
    "VERTICES",
    "STATES",
    "FRAMES",
    "FILES",
    "ENTRIES",
    "ITEMS",
    "KEYS",
    "LINES",
    "BUFFERS",
    "BUFFER",
    "DIMENSION",
    "RESOLUTION",
}
CORE_CAPACITY_TOKENS = {
    "CAPACITY",
    "CAPACITIES",
    "COUNT",
    "COUNTS",
    "SIZE",
    "SIZES",
    "LENGTH",
    "LENGTHS",
    "LEN",
    "SLOTS",
    "BYTES",
    "CHARS",
    "WIDTH",
    "HEIGHT",
    "TEXT",
    "NAME",
    "NAMES",
    "PATH",
    "PATHS",
}
HEX_EXEMPT_TOKENS = {
    "MASK",
    "MASKS",
    "FLAG",
    "FLAGS",
    "BIT",
    "BITS",
    "PROTOCOL",
    "FORMAT",
    "FORMATS",
    "MAGIC",
    "TAG",
    "TAGS",
    "OFFSET",
    "OFFSETS",
    "ADDRESS",
    "ADDRESSES",
    "STRIDE",
    "STRIDES",
    "ALIGN",
    "ALIGNMENT",
    "VERSION",
    "SIGNATURE",
    "CHECKSUM",
    "HASH",
    "COLOR",
    "COLOUR",
    "ALPHA",
    "MODE",
    "MODES",
    "API",
    "GUID",
    "FOURCC",
    "EVENT",
    "EVENTS",
    "COMMAND",
    "COMMANDS",
    "CMD",
    "MESSAGE",
    "MESSAGES",
    "MSG",
    "ERROR",
    "ERRORS",
    "STATUS",
    "D3D",
    "DDRAW",
    "DSOUND",
    "WM",
    "VK",
    "TYPE",
    "TYPES",
    "KIND",
    "CODE",
    "CODES",
    "OPCODE",
    "OPCODES",
}
API_PREFIX_RE = re.compile(
    r"^(?:WM_|VK_|D3D|DD[A-Z0-9_]*_|DSOUND_|DIRECT|IDC_|IDD_|IDI_|SWP_|MB_|HKEY_|ERROR_|"
    r"CS_|WS_|BS_|ES_|SS_|OFN_|CF_|MK_|SND_|CLSCTX_|COINIT_)"
)

TOKEN_RE = re.compile(
    r"""
    (?P<block_comment>/\*[\s\S]*?(?:\*/|$))
  | (?P<line_comment>//[^\n]*)
  | (?P<string>"(?:\\[\s\S]|[^"\\])*")
  | (?P<char>'(?:\\[\s\S]|[^'\\])*')
  | (?P<ident>[A-Za-z_$][A-Za-z0-9_$]*)
  | (?P<number>0[xX][0-9A-Fa-f]+[uUlL]*|\d+(?:\.\d*)?(?:[eE][+-]?\d+)?[fFlLuU]*|\.\d+(?:[eE][+-]?\d+)?[fFlL]*)
  | (?P<op><<=|>>=|->\*|\.\.\.|::|->|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\||\+=|-=|\*=|/=|%=|&=|\|=|\^=|\.\*|[{}()\[\];,.:?~!%^&*+\-/=<>|\\\#])
    """,
    re.VERBOSE,
)


@dataclass(frozen=True, slots=True)
class Token:
    kind: str
    value: str
    start: int
    end: int
    line: int


@dataclass(frozen=True, slots=True)
class Finding:
    rule: int
    module: str
    path: str
    line: int
    snippet: str
    status: str
    reason: str
    category: str

    def as_dict(self) -> dict:
        return {
            "rule": self.rule,
            "module": self.module,
            "path": self.path,
            "line": self.line,
            "snippet": self.snippet,
            "status": self.status,
            "reason": self.reason,
            "category": self.category,
        }


@dataclass(frozen=True, slots=True)
class Define:
    name: str
    value: str
    module: str
    path: str
    line: int
    function_like: bool


@dataclass(frozen=True, slots=True)
class CastInfo:
    open_idx: int
    close_idx: int
    type_text: str
    has_star: bool
    is_byte_pointer: bool


@dataclass(frozen=True, slots=True)
class FunctionSpan:
    start: int
    end: int
    name: str


@dataclass(frozen=True, slots=True)
class ArrayDecl:
    index: int
    name: str
    type_text: str
    dims_text: str
    extents: tuple[int, ...]
    numeric_dims: tuple[str, ...]
    line: int
    status: str
    reason: str
    category: str
    is_extern: bool
    is_static: bool
    is_typedef: bool
    in_function: bool
    initializer_tokens: tuple[Token, ...]


@dataclass
class SourceFile:
    path: Path
    rel_path: str
    source_rel: str
    module: str
    text: str
    lines: list[str]
    masked: str
    tokens: list[Token]
    preproc_lines: set[int]
    line_starts: list[int]
    pairs: dict[int, int]
    parens: dict[int, int]
    brackets: dict[int, int]
    braces: dict[int, int]
    spans: list[FunctionSpan] | None = None
    casts: dict[int, CastInfo] | None = None
    declared: list[tuple[int, str, bool]] | None = None
    arrays: list[ArrayDecl] | None = None
    defines: list[Define] = field(default_factory=list)

    def line_of(self, pos: int) -> int:
        return bisect.bisect_right(self.line_starts, pos)

    def snippet(self, line: int, limit: int = 200) -> str:
        if line < 1 or line > len(self.lines):
            return ""
        text = re.sub(r"\s+", " ", self.lines[line - 1].strip())
        if len(text) > limit:
            text = text[: limit - 3] + "..."
        return text

    def is_preproc_line(self, line: int) -> bool:
        return line in self.preproc_lines


@dataclass
class Context:
    root: Path
    source_root: Path
    all_files: list[SourceFile]
    selected: list[SourceFile]
    modules: list[str]
    type_names: set[str]
    defines: list[Define]
    token_counts: Counter
    array_extents: dict[str, set[int]]
    define_name_counts: Counter
    duplicate_defines_by_path: dict[str, list[tuple[Define, list[Define]]]]


def _blank_chars(chars: list[str], start: int, end: int) -> None:
    for k in range(start, end):
        if chars[k] != "\n":
            chars[k] = " "


def _preproc_lines(text: str) -> set[int]:
    result: set[int] = set()
    in_directive = False
    for lineno, line in enumerate(text.splitlines(), 1):
        stripped = line.lstrip()
        if in_directive or stripped.startswith("#"):
            result.add(lineno)
            in_directive = line.rstrip().endswith("\\")
        else:
            in_directive = False
    return result


def _parse_defines(
    commentless: str, original_lines: list[str], module: str, rel_path: str
) -> list[Define]:
    defines: list[Define] = []
    lines = commentless.splitlines()
    i = 0
    while i < len(lines):
        start_line = i + 1
        logical = lines[i]
        while logical.rstrip().endswith("\\") and i + 1 < len(lines):
            logical = logical.rstrip()[:-1] + " " + lines[i + 1].lstrip()
            i += 1
        stripped = logical.lstrip()
        if stripped.startswith("#"):
            m = re.match(r"^\s*#\s*define\s+([A-Za-z_]\w*)", logical)
            if m:
                name = m.group(1)
                rest = logical[m.end() :]
                function_like = rest.startswith("(")
                value = rest.strip()
                if function_like:
                    # Skip the parameter list for the stored value.
                    depth = 0
                    end = None
                    for idx, ch in enumerate(rest):
                        if ch == "(":
                            depth += 1
                        elif ch == ")":
                            depth -= 1
                            if depth == 0:
                                end = idx + 1
                                break
                    value = rest[end:].strip() if end is not None else rest.strip()
                if value:
                    defines.append(
                        Define(
                            name=name,
                            value=re.sub(r"\s+", " ", value).strip(),
                            module=module,
                            path=rel_path,
                            line=start_line,
                            function_like=function_like,
                        )
                    )
        i += 1
    return defines


def _build_pairs(tokens: list[Token]) -> tuple[dict[int, int], dict[int, int], dict[int, int], dict[int, int]]:
    pairs: dict[int, int] = {}
    parens: dict[int, int] = {}
    brackets: dict[int, int] = {}
    braces: dict[int, int] = {}
    stacks: dict[str, list[int]] = {"(": [], "[": [], "{": []}
    closers = {")": "(", "]": "[", "}": "{"}
    for idx, tok in enumerate(tokens):
        value = tok.value
        if value in stacks:
            stacks[value].append(idx)
        elif value in closers:
            opener = closers[value]
            stack = stacks[opener]
            if stack:
                open_idx = stack.pop()
                pairs[open_idx] = idx
                pairs[idx] = open_idx
                if opener == "(":
                    parens[open_idx] = idx
                    parens[idx] = open_idx
                elif opener == "[":
                    brackets[open_idx] = idx
                    brackets[idx] = open_idx
                else:
                    braces[open_idx] = idx
                    braces[idx] = open_idx
    return pairs, parens, brackets, braces


def _line_starts(text: str) -> list[int]:
    starts = [0]
    for m in re.finditer("\n", text):
        starts.append(m.end())
    return starts


def load_source_file(path: Path, root: Path) -> SourceFile:
    text = path.read_text(encoding="utf-8", errors="replace")
    lines = text.splitlines()
    starts = _line_starts(text)
    masked_chars = list(text)
    commentless_chars = list(text)
    tokens: list[Token] = []
    for m in TOKEN_RE.finditer(text):
        kind = m.lastgroup or ""
        start, end = m.span()
        if kind in ("block_comment", "line_comment"):
            _blank_chars(masked_chars, start, end)
            _blank_chars(commentless_chars, start, end)
            continue
        line = bisect.bisect_right(starts, start)
        if kind == "ident":
            tokens.append(Token("ident", m.group(0), start, end, line))
            continue
        if kind == "number":
            tokens.append(Token("number", m.group(0), start, end, line))
            continue
        if kind in ("string", "char"):
            tokens.append(Token(kind, m.group(0), start, end, line))
            _blank_chars(masked_chars, start, end)
            continue
        if kind == "op":
            tokens.append(Token("op", m.group(0), start, end, line))
            continue
    masked = "".join(masked_chars)
    commentless = "".join(commentless_chars)
    rel_path = path.relative_to(root).as_posix()
    source_rel = path.relative_to(root / SOURCE_DIR).as_posix()
    module = source_rel.split("/", 1)[0] if "/" in source_rel else "_ROOT"
    pairs, parens, brackets, braces = _build_pairs(tokens)
    defines = _parse_defines(commentless, lines, module, rel_path)
    return SourceFile(
        path=path,
        rel_path=rel_path,
        source_rel=source_rel,
        module=module,
        text=text,
        lines=lines,
        masked=masked,
        tokens=tokens,
        preproc_lines=_preproc_lines(text),
        line_starts=starts,
        pairs=pairs,
        parens=parens,
        brackets=brackets,
        braces=braces,
        defines=defines,
    )


def discover_source_files(root: Path) -> list[Path]:
    source_root = root / SOURCE_DIR
    if not source_root.is_dir():
        return []
    files: list[Path] = []
    for path in source_root.rglob("*"):
        if not path.is_file():
            continue
        if path.suffix.lower() not in SOURCE_EXTS:
            continue
        rel_parts = path.relative_to(source_root).parts
        if any(part in SKIP_PARTS for part in rel_parts):
            continue
        files.append(path)
    files.sort(key=lambda p: p.relative_to(root).as_posix())
    return files


def collect_type_names(files: Iterable[SourceFile]) -> set[str]:
    names = set(TYPE_KEYWORDS) | set(TYPE_ALIASES)
    decl_re = re.compile(r"\b(?:struct|class|union|enum)\s+([A-Za-z_]\w*)")
    typedef_re = re.compile(r"\btypedef\b([^;]*);")
    for sf in files:
        for m in decl_re.finditer(sf.masked):
            names.add(m.group(1))
        for m in typedef_re.finditer(sf.masked):
            idents = re.findall(r"[A-Za-z_]\w*", m.group(1))
            if idents:
                names.add(idents[-1])
    return names


def is_type_like_ident(name: str, type_names: set[str]) -> bool:
    if name in type_names or name in TYPE_KEYWORDS or name in TYPE_ALIASES:
        return True
    if name in CONTROL_KEYWORDS:
        return False
    if name.endswith("_t") and len(name) > 2:
        return True
    if re.match(r"^(?:I[A-Z][a-z]|LP[A-Z]|D3D|DDRAW|DD[A-Z]|DSOUND)[A-Za-z0-9_]*$", name):
        return True
    return False


def _cast_content(sf: SourceFile, open_idx: int, type_names: set[str]) -> CastInfo | None:
    close_idx = sf.parens.get(open_idx)
    if close_idx is None or close_idx <= open_idx + 1:
        return None
    inner = sf.tokens[open_idx + 1 : close_idx]
    disallowed = {"+", "-", "/", "%", "=", "!", "?", ";", "{", "}", "[", "]", ".", "->", "(", ")"}
    idents: list[str] = []
    has_star = False
    for tok in inner:
        if tok.kind in ("number", "string", "char"):
            return None
        if tok.kind == "ident":
            idents.append(tok.value)
            continue
        if tok.kind != "op" or tok.value in disallowed:
            return None
        if tok.value not in ("*", "&", "::", "<", ">", ","):
            return None
        if tok.value == "*":
            has_star = True
    if not idents:
        return None
    qualifiers_only = {"const", "volatile", "signed", "unsigned"}
    if not any(x not in qualifiers_only for x in idents):
        return None
    for ident in idents:
        if ident in TYPE_KEYWORDS:
            continue
        if not is_type_like_ident(ident, type_names):
            return None
    type_text = " ".join(t.value for t in inner)
    lower = type_text.lower()
    is_byte_pointer = has_star and bool(
        re.search(r"\b(?:char|byte|void|u8|s8|int8_t|unsigned\s+char|signed\s+char)\b", lower)
    )
    return CastInfo(open_idx, close_idx, type_text, has_star, is_byte_pointer)


def get_casts(sf: SourceFile, type_names: set[str]) -> dict[int, CastInfo]:
    if sf.casts is None:
        casts: dict[int, CastInfo] = {}
        for idx, tok in enumerate(sf.tokens):
            if tok.value == "(":
                info = _cast_content(sf, idx, type_names)
                if info is not None:
                    casts[idx] = info
        sf.casts = casts
    return sf.casts


def get_spans(sf: SourceFile) -> list[FunctionSpan]:
    if sf.spans is not None:
        return sf.spans
    spans: list[FunctionSpan] = []
    toks = sf.tokens
    pairs = sf.pairs
    for brace_idx, tok in enumerate(toks):
        if tok.value != "{":
            continue
        close = sf.braces.get(brace_idx)
        if close is None:
            continue
        name = _infer_function_name(toks, brace_idx, pairs)
        if name:
            spans.append(FunctionSpan(brace_idx, close, name))
    sf.spans = spans
    return spans


def _infer_function_name(toks: list[Token], brace_idx: int, pairs: dict[int, int]) -> str | None:
    k = brace_idx - 1
    steps = 0
    while k >= 0 and steps < 260:
        value = toks[k].value
        if value in (";", "{", "}"):
            return None
        if value == ")":
            op = pairs.get(k)
            if op is None:
                return None
            # Skip a constructor initializer member call such as `: m_x(1)`.
            if op >= 2 and toks[op - 2].value in (":", ","):
                k = op - 2
                steps += 1
                continue
            if op - 1 >= 0 and toks[op - 1].kind == "ident" and toks[op - 1].value not in CONTROL_KEYWORDS:
                parts = [toks[op - 1].value]
                p = op - 2
                while p >= 1 and toks[p].value == "::" and toks[p - 1].kind == "ident":
                    parts.append(toks[p - 1].value)
                    p -= 2
                return "::".join(reversed(parts))
            k = op - 1 if op is not None else k - 1
            steps += 1
            continue
        k -= 1
        steps += 1
    return None


def enclosing_function(sf: SourceFile, token_idx: int) -> str | None:
    spans = get_spans(sf)
    best: FunctionSpan | None = None
    for span in spans:
        if span.start < token_idx < span.end:
            if best is None or span.start > best.start:
                best = span
    return best.name if best else None


def _in_for_header(sf: SourceFile, token_idx: int) -> bool:
    toks = sf.tokens
    depth = 0
    k = token_idx - 1
    steps = 0
    while k >= 0 and steps < 120:
        value = toks[k].value
        if value == ")":
            depth += 1
        elif value == "(":
            if depth == 0:
                return k > 0 and toks[k - 1].value == "for"
            depth -= 1
        elif value in (";", "{", "}") and depth == 0:
            return False
        k -= 1
        steps += 1
    return False


def _statement_prefix_has_type(sf: SourceFile, end_idx: int, type_names: set[str]) -> bool:
    toks = sf.tokens
    k = end_idx
    steps = 0
    while k >= 0 and steps < 120:
        value = toks[k].value
        if value in (";", "{", "}", "(", ")"):
            break
        if value in ("=", "?", ":", "+", "-", "/", "%", "!", "|", "^", "."):
            return False
        k -= 1
        steps += 1
    for tok in toks[k + 1 : end_idx + 1]:
        if tok.kind == "ident" and (
            tok.value in TYPE_KEYWORDS or tok.value in TYPE_ALIASES or is_type_like_ident(tok.value, type_names)
        ):
            return True
    return False


def _is_function_decl_name(sf: SourceFile, idx: int) -> bool:
    toks = sf.tokens
    if idx + 1 >= len(toks) or toks[idx + 1].value != "(":
        return False
    close = sf.parens.get(idx + 1)
    if close is None:
        return False
    after = toks[close + 1].value if close + 1 < len(toks) else ""
    return after in ("{", ";", "const", ":")


def _is_decl_name_at(sf: SourceFile, i: int, type_names: set[str]) -> bool:
    toks = sf.tokens
    tok = toks[i]
    if tok.kind != "ident" or tok.value in DECL_SKIP_KEYWORDS:
        return False
    if i + 1 >= len(toks):
        return False
    nxt = toks[i + 1].value
    if nxt not in ("=", ";", ",", "[", ")", ":", "("):
        return False
    if nxt == "(":
        close = sf.parens.get(i + 1)
        if close is None:
            return False
        after = toks[close + 1].value if close + 1 < len(toks) else ""
        if after not in ("{", ";", "const", ":"):
            return False
    if i == 0:
        return False
    prev = toks[i - 1]
    if prev.value in ("*", "&", "&&", ">", "::"):
        if prev.value in ("*", "&", "&&"):
            before = toks[i - 2] if i >= 2 else None
            if before is None:
                return False
            if before.kind == "ident":
                if before.value in CONTROL_KEYWORDS or before.value in ("return", "case"):
                    return False
                if not (
                    before.value in TYPE_KEYWORDS
                    or before.value in TYPE_ALIASES
                    or is_type_like_ident(before.value, type_names)
                    or before.value in ("const", "volatile", "struct", "class", "enum", "union")
                ):
                    return False
            elif before.value not in ("*", "&", ">", "::"):
                return False
        return True
    if prev.kind == "ident":
        if prev.value in CONTROL_KEYWORDS or prev.value in ("public", "private", "protected"):
            return False
        return True
    if prev.value == ",":
        return _statement_prefix_has_type(sf, i - 2, type_names)
    return False


def get_declared_names(sf: SourceFile, type_names: set[str]) -> list[tuple[int, str, bool]]:
    if sf.declared is None:
        found: list[tuple[int, str, bool]] = []
        for i in range(len(sf.tokens)):
            if _is_decl_name_at(sf, i, type_names):
                found.append((i, sf.tokens[i].value, _in_for_header(sf, i)))
        sf.declared = found
    return sf.declared


def _iter_statement_segments(sf: SourceFile) -> Iterable[list[tuple[int, Token]]]:
    segment: list[tuple[int, Token]] = []
    for i, tok in enumerate(sf.tokens):
        if sf.is_preproc_line(tok.line):
            continue
        if tok.value in (";", "{", "}"):
            if segment:
                yield segment
                segment = []
        else:
            segment.append((i, tok))
    if segment:
        yield segment


def _parse_int_literal(value: str) -> int | None:
    raw = value.strip()
    raw = re.sub(r"[uUlL]+$", "", raw)
    try:
        if raw.lower().startswith("0x"):
            return int(raw, 16)
        if re.fullmatch(r"\d+", raw):
            return int(raw, 10)
    except ValueError:
        return None
    return None


def _c_string_byte_length(raw: str) -> int:
    if len(raw) < 2:
        return 0
    body = raw[1:-1]
    total = 0
    i = 0
    while i < len(body):
        ch = body[i]
        if ch != "\\":
            total += 1
            i += 1
            continue
        i += 1
        if i >= len(body):
            break
        esc = body[i]
        if esc == "\n":
            i += 1
            continue
        if esc in ("n", "t", "r", "a", "b", "f", "v", "\\", "'", '"', "?", "0"):
            total += 1
            i += 1
            continue
        if esc == "x":
            i += 1
            digits = 0
            while i < len(body) and body[i] in "0123456789abcdefABCDEF" and digits < 2:
                i += 1
                digits += 1
            total += 1
            continue
        if esc in "01234567":
            digits = 0
            while i < len(body) and body[i] in "01234567" and digits < 3:
                i += 1
                digits += 1
            total += 1
            continue
        total += 1
        i += 1
    return total


def _slice_text(sf: SourceFile, toks: list[Token]) -> str:
    if not toks:
        return ""
    start = toks[0].start
    end = toks[-1].end
    return sf.masked[start:end]


def _find_array_decls(sf: SourceFile, type_names: set[str]) -> list[ArrayDecl]:
    toks = sf.tokens
    spans = get_spans(sf)
    results: list[ArrayDecl] = []
    for segment in _iter_statement_segments(sf):
        if not segment:
            continue
        # Strip access labels such as `public:`.
        seg_start = 0
        while seg_start + 1 < len(segment) and segment[seg_start][1].value in (
            "public",
            "private",
            "protected",
            "signals",
            "slots",
        ) and segment[seg_start + 1][1].value == ":":
            seg_start += 2
        segment = segment[seg_start:]
        if not segment:
            continue
        values = [tok.value for _, tok in segment]
        if any(v == "#" for v in values):
            continue
        if values[0] in DECL_SKIP_KEYWORDS and values[0] != "typedef":
            continue
        # Function parameters / function pointers / call expressions have a
        # top-level paren; skip them for fixed array declarations.
        bracket_depth = 0
        has_top_paren = False
        for v in values:
            if v == "[":
                bracket_depth += 1
            elif v == "]":
                bracket_depth = max(0, bracket_depth - 1)
            elif v == "(" and bracket_depth == 0:
                has_top_paren = True
                break
        if has_top_paren:
            continue
        is_extern = "extern" in values
        is_static = "static" in values
        is_typedef = values[0] == "typedef"
        # Split off the initializer at the first top-level `=`.
        decl_part: list[tuple[int, Token]] = []
        initializer: list[Token] = []
        bracket_depth = 0
        seen_eq = False
        for item in segment:
            v = item[1].value
            if v == "[":
                bracket_depth += 1
            elif v == "]":
                bracket_depth = max(0, bracket_depth - 1)
            if v == "=" and bracket_depth == 0 and not seen_eq:
                seen_eq = True
                continue
            if seen_eq:
                initializer.append(item[1])
            else:
                decl_part.append(item)
        if not decl_part:
            continue
        # Split comma-separated declarators at bracket/angle depth zero.
        declarators: list[list[tuple[int, Token]]] = []
        current: list[tuple[int, Token]] = []
        bracket_depth = 0
        for item in decl_part:
            v = item[1].value
            if v == "[":
                bracket_depth += 1
            elif v == "]":
                bracket_depth = max(0, bracket_depth - 1)
            if v == "," and bracket_depth == 0:
                declarators.append(current)
                current = []
            else:
                current.append(item)
        if current:
            declarators.append(current)
        type_tokens: list[Token] = []
        for d_idx, decl in enumerate(declarators):
            if not decl:
                continue
            first_bracket = None
            for pos, (_, tok) in enumerate(decl):
                if tok.value == "[":
                    first_bracket = pos
                    break
            if first_bracket is None or first_bracket == 0:
                continue
            name_tok = decl[first_bracket - 1][1]
            if name_tok.kind != "ident" or name_tok.value in DECL_SKIP_KEYWORDS:
                continue
            # Everything after the name must be bracket groups (or qualifiers
            # before the name are fine).
            pos = first_bracket
            groups: list[list[Token]] = []
            ok = True
            while pos < len(decl):
                _, tok = decl[pos]
                if tok.value != "[":
                    ok = False
                    break
                depth = 0
                content: list[Token] = []
                pos += 1
                while pos < len(decl):
                    _, inner = decl[pos]
                    if inner.value == "[":
                        depth += 1
                    elif inner.value == "]":
                        if depth == 0:
                            pos += 1
                            break
                        depth -= 1
                    content.append(inner)
                    pos += 1
                else:
                    ok = False
                    break
                groups.append(content)
            if not ok or not groups:
                continue
            # Validate declaration prefix for the first declarator.
            if d_idx == 0:
                prefix = [tok for _, tok in decl[: first_bracket - 1]]
                if not prefix:
                    continue
                if not any(
                    tok.value in TYPE_KEYWORDS or is_type_like_ident(tok.value, type_names)
                    for tok in prefix
                    if tok.kind == "ident"
                ):
                    continue
                # Require the name to look like a declarator name preceded by a
                # type/qualifier/pointer, not content of an expression.
                prev_tok = decl[first_bracket - 2][1] if first_bracket >= 2 else None
                if prev_tok is not None and prev_tok.value in ("=", "+", "-", "/", "%", "?", "!", "|", "^", "."):
                    continue
                type_tokens = prefix
            type_text = " ".join(t.value for t in type_tokens)
            dims_text = "".join("[" + " ".join(t.value for t in g) + "]" for g in groups)
            numeric_dims: list[str] = []
            extents: list[int] = []
            for group in groups:
                numbers = [t.value for t in group if t.kind == "number"]
                if numbers:
                    numeric_dims.append(" ".join(t.value for t in group))
                    if len(group) == 1 and group[0].kind == "number":
                        parsed = _parse_int_literal(group[0].value)
                        if parsed is not None:
                            extents.append(parsed)
            if not numeric_dims:
                continue
            name = name_tok.value
            token_idx = decl[first_bracket - 1][0]
            line = name_tok.line
            in_function = any(span.start < token_idx < span.end for span in spans)
            status, reason, category = _classify_array_decl(
                sf,
                name,
                type_text,
                numeric_dims,
                extents,
                initializer,
                is_extern,
                is_static,
                is_typedef,
                in_function,
            )
            results.append(
                ArrayDecl(
                    index=token_idx,
                    name=name,
                    type_text=type_text,
                    dims_text=dims_text,
                    extents=tuple(extents),
                    numeric_dims=tuple(numeric_dims),
                    line=line,
                    status=status,
                    reason=reason,
                    category=category,
                    is_extern=is_extern,
                    is_static=is_static,
                    is_typedef=is_typedef,
                    in_function=in_function,
                    initializer_tokens=tuple(initializer),
                )
            )
    return results


def _classify_array_decl(
    sf: SourceFile,
    name: str,
    type_text: str,
    numeric_dims: list[str],
    extents: list[int],
    initializer: list[Token],
    is_extern: bool,
    is_static: bool,
    is_typedef: bool,
    in_function: bool,
) -> tuple[str, str, str]:
    lower_name = name.lower()
    lower_type = type_text.lower()
    if re.search(r"(?:^|_)(?:unk|pad|padding)(?:_|\d|$)", lower_name):
        return (
            LIKELY_EXEMPT,
            "unk_*/pad_* layout placeholder array; keep the reference layout",
            "layout_placeholder_array",
        )
    # String literal initializer matched to an explicit byte-count extent:
    # prefer an inferred array bound (char name[] = "..."; / extern char name[];).
    if not is_typedef and initializer and all(t.kind == "string" for t in initializer):
        if re.search(r"\b(?:char|byte|u8|s8|int8_t)\b", lower_type) and len(extents) == 1 and len(numeric_dims) == 1:
            total_bytes = sum(_c_string_byte_length(t.value) for t in initializer) + 1
            if extents[0] == total_bytes:
                return (
                    CANDIDATE,
                    "explicit string literal extent duplicates literal byte length + NUL; use inferred [] (char name[] = \"...\"; / extern char name[];)",
                    "explicit_string_literal_extent",
                )
    if in_function and not is_extern and not is_static and not is_typedef:
        return (
            LIKELY_EXEMPT,
            "non-static local array (scratch buffer heuristic); review if it is a domain capacity",
            "local_scratch_array",
        )
    geom_pat = re.compile(
        r"d3d|ddraw|guid|palette|rect|point|vector|matrix|vertex|vertices|face|faces|mesh|quad|"
        r"triangle|frame|header|format|protocol|codec|charset|coord|sprite|node|index|light",
        re.IGNORECASE,
    )
    if geom_pat.search(name) or geom_pat.search(type_text):
        return (
            LIKELY_EXEMPT,
            "geometry/format/API or fixed-layout array (rule 7 KEEP heuristic); review manually",
            "geometry_format_api_array",
        )
    if is_typedef:
        return (
            CANDIDATE,
            "array shape hidden behind a typedef; prefer explicit typed array and capacity constant",
            "array_typedef",
        )
    hex_note = ""
    if any(re.search(r"0[xX][0-9A-Fa-f]+", dim) for dim in numeric_dims):
        hex_note = "; hex extent should be a decimal capacity constant"
    if is_extern:
        return (
            CANDIDATE,
            "extern fixed array uses a numeric literal extent; name the capacity constant and audit the definition" + hex_note,
            "literal_array_extent",
        )
    return (
        CANDIDATE,
        "fixed array extent is a numeric literal; use a named UPPER_SNAKE capacity constant (decimal)" + hex_note,
        "literal_array_extent",
    )


def get_array_decls(sf: SourceFile, type_names: set[str]) -> list[ArrayDecl]:
    if sf.arrays is None:
        sf.arrays = _find_array_decls(sf, type_names)
    return sf.arrays


def _add(
    out: list[Finding],
    sf: SourceFile,
    rule: int,
    line: int,
    status: str,
    reason: str,
    category: str,
) -> None:
    out.append(
        Finding(
            rule=rule,
            module=sf.module,
            path=sf.rel_path,
            line=line,
            snippet=sf.snippet(line),
            status=status,
            reason=reason,
            category=category,
        )
    )


def _add_token(out: list[Finding], sf: SourceFile, rule: int, tok: Token, status: str, reason: str, category: str) -> None:
    _add(out, sf, rule, tok.line, status, reason, category)


def scan_rule1(sf: SourceFile, ctx: Context, out: list[Finding]) -> None:
    toks = sf.tokens
    n = len(toks)
    casts = get_casts(sf, ctx.type_names)
    operand_end_values = {")", "]", "++", "--"}
    for i, tok in enumerate(toks):
        if tok.value == "*" and i + 1 < n and toks[i + 1].value == "(":
            open_idx = i + 1
            info = casts.get(open_idx)
            if info is None or not info.has_star:
                continue
            prev = toks[i - 1] if i > 0 else None
            if prev is not None and (
                prev.kind in ("number", "string", "char")
                or (prev.kind == "ident" and prev.value not in CONTROL_KEYWORDS)
                or prev.value in operand_end_values
            ):
                continue
            j = info.close_idx + 1
            if j < n and toks[j].value == "(":
                expr_close = sf.parens.get(j)
                if expr_close is not None and expr_close > j + 1:
                    inner = toks[j + 1 : expr_close]
                    has_offset = any(t.value in ("+", "-") for t in inner)
                    if has_offset:
                        _add_token(
                            out,
                            sf,
                            1,
                            tok,
                            CANDIDATE,
                            "pointer-cast dereference of an offset expression `*(T*)(ptr +/- N)`; define a named struct/field",
                            "raw_pointer_deref_offset",
                        )
                    else:
                        _add_token(
                            out,
                            sf,
                            1,
                            tok,
                            CANDIDATE,
                            "raw pointer-cast dereference `*(T*)(expr)`; use a proper struct/field",
                            "raw_pointer_cast_deref",
                        )
            elif j < n and toks[j].kind == "ident":
                _add_token(
                    out,
                    sf,
                    1,
                    tok,
                    CANDIDATE,
                    "raw pointer-cast dereference `*(T*)ptr`; use a proper struct/field",
                    "raw_pointer_cast_deref",
                )
    # Byte/char/void pointer casts followed by pointer arithmetic.
    for open_idx, info in casts.items():
        if not info.has_star:
            continue
        j = info.close_idx + 1
        if j >= n:
            continue
        if j < n and toks[j].value == "(":
            expr_close = sf.parens.get(j)
            if expr_close is not None and expr_close > j + 1:
                inner = toks[j + 1 : expr_close]
                if any(t.value in ("+", "-") for t in inner):
                    category = "byte_pointer_cast_offset" if info.is_byte_pointer else "pointer_cast_arithmetic"
                    _add_token(
                        out,
                        sf,
                        1,
                        toks[open_idx],
                        CANDIDATE,
                        (
                            "byte/char pointer cast wraps an offset expression `(char*)(ptr +/- N)`"
                            if info.is_byte_pointer
                            else "pointer cast wraps an arithmetic expression `(T*)(ptr +/- N)`"
                        ),
                        category,
                    )
            continue
        depth = 0
        k = j
        steps = 0
        while k < n and steps < 100:
            v = toks[k].value
            if v in ("(", "[", "{"):
                depth += 1
            elif v in (")", "]", "}"):
                if depth == 0:
                    break
                depth -= 1
            elif v in (";", ",") and depth == 0:
                break
            elif v in ("+", "-") and depth == 0:
                if info.is_byte_pointer:
                    _add_token(
                        out,
                        sf,
                        1,
                        toks[open_idx],
                        CANDIDATE,
                        "arithmetic on a char/byte pointer cast `(char*)p +/- offset`; use typed indexing or a struct field",
                        "byte_pointer_arithmetic",
                    )
                else:
                    _add_token(
                        out,
                        sf,
                        1,
                        toks[open_idx],
                        CANDIDATE,
                        "pointer cast followed by pointer arithmetic `(T*)p +/- offset`; use a proper typed object",
                        "pointer_cast_arithmetic",
                    )
                break
            k += 1
            steps += 1
def scan_rule2(sf: SourceFile, ctx: Context, out: list[Finding]) -> None:
    toks = sf.tokens
    masked = sf.masked
    for m in re.finditer(r"\bvolatile\b", masked):
        line = sf.line_of(m.start())
        _add(
            out,
            sf,
            2,
            line,
            CANDIDATE,
            "volatile qualifier; verify it is not artificial volatility",
            "volatile_qualifier",
        )
    for m in re.finditer(r"\(\s*void\s*\)\s*(?=[A-Za-z_(!~])", masked):
        line = sf.line_of(m.start())
        _add(
            out,
            sf,
            2,
            line,
            CANDIDATE,
            "expression discarded with `(void)`; verify this is not an artificial unused-variable construct",
            "void_discard",
        )
    # do { ... } while (0) blocks.
    for i, tok in enumerate(toks):
        if tok.value != "do":
            continue
        j = i + 1
        if j >= len(toks):
            continue
        if toks[j].value == "{":
            close = sf.braces.get(j)
            if close is None:
                continue
            j = close + 1
        else:
            while j < len(toks) and toks[j].value != ";":
                j += 1
            if j >= len(toks):
                continue
            j += 1
        if (
            j + 3 < len(toks)
            and toks[j].value == "while"
            and toks[j + 1].value == "("
            and toks[j + 2].value == "0"
            and toks[j + 3].value == ")"
        ):
            _add_token(
                out,
                sf,
                2,
                tok,
                CANDIDATE,
                "`do { ... } while (0)` block; verify it is a macro/scope idiom, not register-shaping",
                "do_while_zero",
            )
    for idx, name, _ in get_declared_names(sf, ctx.type_names):
        if DUMMY_NAME_RE.match(name):
            _add_token(
                out,
                sf,
                2,
                sf.tokens[idx],
                CANDIDATE,
                f"dummy/unused-like identifier `{name}`; verify it is not an artificial placeholder",
                "dummy_name",
            )


def scan_rule3(sf: SourceFile, ctx: Context, out: list[Finding]) -> None:
    casts = get_casts(sf, ctx.type_names)
    toks = sf.tokens
    cast_closes = {info.close_idx for info in casts.values()}
    reported: set[int] = set()
    for open_idx in sorted(casts):
        if open_idx - 1 in cast_closes:
            continue
        chain: list[CastInfo] = [casts[open_idx]]
        cur = casts[open_idx]
        while True:
            nxt = cur.close_idx + 1
            if nxt in casts:
                cur = casts[nxt]
                chain.append(cur)
            else:
                break
        if len(chain) >= 2:
            if chain[0].open_idx in reported:
                continue
            reported.add(chain[0].open_idx)
            types = "".join(f"({c.type_text})" for c in chain)
            _add_token(
                out,
                sf,
                3,
                toks[chain[0].open_idx],
                CANDIDATE,
                f"stacked C-style casts `{types}`; use the right field/type or a single cast",
                "stacked_c_cast",
            )
    # Stacked C++ casts (static_cast / reinterpret_cast ...).  Only an
    # immediately nested cast expression counts, not two sibling casts.
    cpp_re = re.compile(
        r"\b(?:static|reinterpret|const|dynamic)_cast\s*<[^<>;{}]*>\s*\(\s*(?:static|reinterpret|const|dynamic)_cast\b"
    )
    for m in cpp_re.finditer(sf.masked):
        line = sf.line_of(m.start())
        _add(
            out,
            sf,
            3,
            line,
            CANDIDATE,
            "nested C++ cast expression; collapse to a single semantic cast",
            "stacked_cpp_cast",
        )


def scan_rule4(sf: SourceFile, ctx: Context, out: list[Finding]) -> None:
    toks = sf.tokens
    approved = APPROVED_ASM.get(sf.source_rel, {})
    for i, tok in enumerate(toks):
        if tok.value in ("__asm", "_asm") or (tok.value == "asm" and i + 1 < len(toks) and toks[i + 1].value == "("):
            func_name = enclosing_function(sf, i)
            short = func_name.split("::")[-1] if func_name else None
            if short and short in approved:
                _add_token(
                    out,
                    sf,
                    4,
                    tok,
                    APPROVED_EXCEPTION,
                    f"AGENTS rule 4 approved exception: {approved[short]} (`{func_name}`)",
                    "approved_inline_asm",
                )
            else:
                _add_token(
                    out,
                    sf,
                    4,
                    tok,
                    CANDIDATE,
                    "inline assembly without an AGENTS.md rule 4 approval in this function",
                    "inline_asm",
                )
        elif tok.value == "__declspec":
            pass
    for m in INLINE_ASM_RE.finditer(sf.masked):
        # __asm / _asm / asm( / naked already handled token-wise except naked.
        text = m.group(0)
        if "naked" in text:
            line = sf.line_of(m.start())
            _add(
                out,
                sf,
                4,
                line,
                CANDIDATE,
                "__declspec(naked) declares an assembly-level function; requires an explicit rule 4 approval",
                "inline_asm",
            )
    for m in INTRINSIC_RE.finditer(sf.masked):
        line = sf.line_of(m.start())
        word = m.group(0)
        _add(
            out,
            sf,
            4,
            line,
            CANDIDATE,
            f"compiler intrinsic `{word}`; requires an explicit rule 4 approval",
            "intrinsic",
        )
    for m in re.finditer(r"#\s*pragma\s+intrinsic", sf.masked):
        line = sf.line_of(m.start())
        _add(
            out,
            sf,
            4,
            line,
            CANDIDATE,
            "#pragma intrinsic; verify it is not hiding an unapproved intrinsic",
            "intrinsic_pragma",
        )


def _label_findings(sf: SourceFile, ctx: Context, out: list[Finding]) -> None:
    toks = sf.tokens
    n = len(toks)
    labels: list[tuple[int, str]] = []
    for i, tok in enumerate(toks):
        if tok.kind != "ident" or i + 1 >= n or toks[i + 1].value != ":":
            continue
        if tok.value in DECL_SKIP_KEYWORDS or tok.value in ("case", "default", "public", "private", "protected"):
            continue
        prev = toks[i - 1].value if i > 0 else ""
        if prev not in ("", ";", "{", "}", ":"):
            continue
        # Exclude `::` token (already one token) and bitfields/ternaries.
        labels.append((i, tok.value))
    label_map: dict[str, list[int]] = defaultdict(list)
    for idx, name in labels:
        label_map[name].append(idx)
    spans = get_spans(sf)
    def _span_for(pos: int) -> FunctionSpan | None:
        best = None
        for span in spans:
            if span.start < pos < span.end:
                if best is None or span.start > best.start:
                    best = span
        return best
    def _cleanup_block(label_idx: int, name: str, span: FunctionSpan | None) -> bool:
        if not CLEANUP_LABEL_RE.match(name):
            return False
        return _cleanup_block_body(label_idx, span, {label_idx})
    def _cleanup_block_body(label_idx: int, span: FunctionSpan | None, visited: set[int]) -> bool:
        end = span.end if span else min(n, label_idx + 80)
        stop = min(end, label_idx + 160)
        block = toks[label_idx + 2 : stop]
        if any(t.value in CLEANUP_CALL_WORDS or t.value in ("free", "delete", "CloseHandle") for t in block):
            return True
        # Follow goto chains (`fail: count = 0; goto check;`).
        for k, t in enumerate(block[:-1]):
            if t.value == "goto" and block[k + 1].kind == "ident":
                target = block[k + 1].value
                for idx2, name2 in labels:
                    if name2 == target and idx2 not in visited:
                        if _cleanup_block_body(idx2, _span_for(idx2), visited | {idx2}):
                            return True
        return False
    def _label_status(label_idx: int, name: str) -> tuple[str, str, str]:
        span = _span_for(label_idx)
        if _cleanup_block(label_idx, name, span):
            return (
                LIKELY_EXEMPT,
                f"cleanup/error-exit label `{name}:` whose block contains cleanup/return statements",
                "label_cleanup",
            )
        return (CANDIDATE, f"general label `{name}:`; verify it is not goto spaghetti", "label_general")
    for i, tok in enumerate(toks):
        if tok.value != "goto" or i + 1 >= n or toks[i + 1].kind != "ident":
            continue
        target = toks[i + 1].value
        candidates = label_map.get(target, [])
        span = _span_for(i)
        same = [idx for idx in candidates if span is None or (span.start < idx < span.end)]
        target_idx = min(same, key=lambda x: (abs(x - i), x)) if same else None
        if target_idx is None:
            _add_token(
                out,
                sf,
                5,
                tok,
                CANDIDATE,
                f"goto `{target}` has no resolved local label; verify control flow",
                "goto_unresolved",
            )
            continue
        forward = target_idx > i
        span_label = _span_for(target_idx)
        cleanup = forward and _cleanup_block(target_idx, target, span_label)
        if cleanup:
            _add_token(
                out,
                sf,
                5,
                tok,
                LIKELY_EXEMPT,
                f"forward cleanup/error-exit goto `{target}` (standard C cleanup pattern)",
                "goto_cleanup",
            )
        else:
            _add_token(
                out,
                sf,
                5,
                tok,
                CANDIDATE,
                f"goto `{target}` does not match the standard forward cleanup/error-exit pattern",
                "goto_non_cleanup",
            )
    for idx, name in labels:
        status, reason, category = _label_status(idx, name)
        _add_token(out, sf, 5, toks[idx], status, reason, category)


def scan_rule5(sf: SourceFile, ctx: Context, out: list[Finding]) -> None:
    _label_findings(sf, ctx, out)


def scan_rule6(sf: SourceFile, ctx: Context, out: list[Finding]) -> None:
    toks = sf.tokens
    for idx, name, in_for in get_declared_names(sf, ctx.type_names):
        tok = toks[idx]
        if UNK_NAME_RE.search(name):
            _add_token(
                out,
                sf,
                6,
                tok,
                LIKELY_EXEMPT,
                "`unk_*` placeholder is allowed by AGENTS rule 6",
                "allowed_unk_placeholder",
            )
            continue
        layout_name = bool(LAYOUT_PLACEHOLDER_NAME_RE.search(name))
        layout_function_name = layout_name and _is_function_decl_name(sf, idx)
        if PLACEHOLDER_NAME_RE.match(name):
            if layout_name and not layout_function_name:
                _add_token(
                    out,
                    sf,
                    6,
                    tok,
                    LIKELY_EXEMPT,
                    "`unk_*`/`pad_*` layout placeholder is allowed by AGENTS rule 6 and the layout KEEP rule",
                    "allowed_layout_placeholder",
                )
            elif layout_function_name:
                _add_token(
                    out,
                    sf,
                    6,
                    tok,
                    CANDIDATE,
                    f"placeholder/accessor function name `{name}`; rename to a semantic domain name",
                    "placeholder_name",
                )
            else:
                _add_token(
                    out,
                    sf,
                    6,
                    tok,
                    CANDIDATE,
                    f"placeholder/non-semantic name `{name}`; rename to a semantic domain name",
                    "placeholder_name",
                )
            continue
        if NUMBERED_NAME_RE.match(name) and not UNK_NAME_RE.search(name):
            if layout_name and not layout_function_name:
                _add_token(
                    out,
                    sf,
                    6,
                    tok,
                    LIKELY_EXEMPT,
                    "`unk_*`/`pad_*` layout placeholder is allowed by AGENTS rule 6 and the layout KEEP rule",
                    "allowed_layout_placeholder",
                )
            elif layout_function_name:
                _add_token(
                    out,
                    sf,
                    6,
                    tok,
                    CANDIDATE,
                    f"placeholder/accessor function name `{name}`; rename to a semantic domain name",
                    "placeholder_name",
                )
            else:
                _add_token(
                    out,
                    sf,
                    6,
                    tok,
                    CANDIDATE,
                    f"numbered short name `{name}`; use a semantic name",
                    "numbered_name",
                )
            continue
        if len(name) == 1 and name.isalpha():
            if in_for or name in CONVENTIONAL_LOOP_NAMES:
                _add_token(
                    out,
                    sf,
                    6,
                    tok,
                    LIKELY_EXEMPT,
                    f"single-letter loop/index counter `{name}`; conventional short counter/index name (docs/style-rules-audit.md §4 exception; note in the module report)",
                    "loop_single_letter_name",
                )
            elif name in CONVENTIONAL_COORDINATE_NAMES:
                _add_token(
                    out,
                    sf,
                    6,
                    tok,
                    LIKELY_EXEMPT,
                    f"conventional coordinate name `{name}`; docs/style-rules-audit.md §4 exception for short coordinate/math variables (note in the module report)",
                    "conventional_coordinate_name",
                )
            else:
                _add_token(
                    out,
                    sf,
                    6,
                    tok,
                    CANDIDATE,
                    f"single-letter identifier `{name}`; use a semantic domain name unless it is an idiomatic coordinate",
                    "single_letter_name",
                )
    # Class/struct/enum names and enum members with placeholder names.
    for i, tok in enumerate(toks):
        if tok.value in ("class", "struct", "union", "enum") and i + 1 < len(toks) and toks[i + 1].kind == "ident":
            name = toks[i + 1].value
            if UNK_NAME_RE.search(name):
                _add_token(out, sf, 6, toks[i + 1], LIKELY_EXEMPT, "`unk_*` type placeholder is allowed", "allowed_unk_placeholder")
            elif PLACEHOLDER_NAME_RE.match(name) or NUMBERED_NAME_RE.match(name) or (len(name) == 1 and name.isalpha()):
                if LAYOUT_PLACEHOLDER_NAME_RE.search(name):
                    _add_token(out, sf, 6, toks[i + 1], LIKELY_EXEMPT, "`unk_*`/`pad_*` layout type placeholder is allowed", "allowed_layout_placeholder")
                else:
                    _add_token(
                        out,
                        sf,
                        6,
                        toks[i + 1],
                        CANDIDATE,
                        f"non-semantic type name `{name}`",
                        "placeholder_type_name",
                    )
        if tok.value == "enum":
            # Find the enum body and inspect enumerator names.
            j = i + 1
            if j < len(toks) and toks[j].kind == "ident":
                j += 1
            while j < len(toks) and toks[j].value not in ("{", ";"):
                j += 1
            if j < len(toks) and toks[j].value == "{":
                close = sf.braces.get(j)
                if close is not None:
                    depth = 0
                    expect_name = True
                    for k in range(j + 1, close):
                        v = toks[k].value
                        if v in ("(", "[", "{"):
                            depth += 1
                        elif v in (")", "]", "}"):
                            depth = max(0, depth - 1)
                        elif v == "," and depth == 0:
                            expect_name = True
                        elif expect_name and depth == 0 and toks[k].kind == "ident":
                            name = v
                            if UNK_NAME_RE.search(name):
                                _add_token(out, sf, 6, toks[k], LIKELY_EXEMPT, "`unk_*` placeholder is allowed", "allowed_unk_placeholder")
                            elif PLACEHOLDER_NAME_RE.match(name) or NUMBERED_NAME_RE.match(name) or (len(name) == 1 and name.isalpha()):
                                if LAYOUT_PLACEHOLDER_NAME_RE.search(name):
                                    _add_token(out, sf, 6, toks[k], LIKELY_EXEMPT, "`unk_*`/`pad_*` layout enum placeholder is allowed", "allowed_layout_placeholder")
                                else:
                                    _add_token(out, sf, 6, toks[k], CANDIDATE, f"non-semantic enum member `{name}`", "placeholder_enum_name")
                            expect_name = False


def _pointer_like_names(sf: SourceFile, toks: list[Token]) -> set[str]:
    names: set[str] = set()
    for i, tok in enumerate(toks):
        if tok.kind != "ident":
            continue
        # *name declarator
        if i > 0 and toks[i - 1].value in ("*", "&") and i + 1 < len(toks) and toks[i + 1].value in (
            "=",
            ";",
            ",",
            ")",
            "[",
        ):
            names.add(tok.value)
    return names


def scan_rule7(sf: SourceFile, ctx: Context, out: list[Finding]) -> None:
    masked = sf.masked
    pointer_names = _pointer_like_names(sf, sf.tokens)
    # 1. base + index * stride
    stride_re = re.compile(
        r"\b([A-Za-z_]\w*(?:\s*(?:->|\.)\s*[A-Za-z_]\w*)*)\s*([+-])\s*([A-Za-z_]\w*)\s*\*\s*(0x[0-9A-Fa-f]+|\d+)\b"
    )
    for m in stride_re.finditer(masked):
        base = m.group(1)
        stride = m.group(4)
        parsed = _parse_int_literal(stride)
        if parsed is None or parsed == 0:
            continue
        base_last = re.split(r"->|\.", base)[-1].strip()
        is_hex = stride.lower().startswith("0x")
        base_looks_ptr = base_last in pointer_names or bool(
            re.search(
                r"(?i)(?:ptr|pointer|buffer|buf|data|array|arr|base|src|dst|grid|pixel|face|vert|byte|raw|char|list|table|offset|pos|packet)",
                base_last,
            )
        )
        if not is_hex and not base_looks_ptr:
            continue
        _add(
            out,
            sf,
            7,
            sf.line_of(m.start()),
            CANDIDATE,
            f"indexed numeric stride `{base} {m.group(2)} {m.group(3)} * {stride}`; use typed indexing or a named element/stride constant",
            "indexed_numeric_stride",
        )
    # 2. array[index * numeric stride]
    array_stride_re = re.compile(r"\[\s*([A-Za-z_]\w*)\s*\*\s*(0x[0-9A-Fa-f]+|\d+)\s*\]")
    for m in array_stride_re.finditer(masked):
        parsed = _parse_int_literal(m.group(2))
        if parsed is None or parsed in (0, 1):
            continue
        _add(
            out,
            sf,
            7,
            sf.line_of(m.start()),
            CANDIDATE,
            f"array index uses a numeric element stride `[{m.group(1)} * {m.group(2)}]`",
            "array_numeric_stride",
        )
    # 3. pointer += constant
    ptr_inc_re = re.compile(
        r"\b([A-Za-z_]\w*(?:\s*(?:->|\.)\s*[A-Za-z_]\w*)*)\s*\+=\s*(0x[0-9A-Fa-f]+|\d+)\b"
    )
    for m in ptr_inc_re.finditer(masked):
        base = m.group(1)
        base_last = re.split(r"->|\.", base)[-1].strip()
        parsed = _parse_int_literal(m.group(2))
        if parsed is None or parsed == 0:
            continue
        if base_last in pointer_names or bool(
            re.search(r"(?i)(?:ptr|pointer|buffer|buf|data|array|arr|base|src|dst|grid|pixel|byte|raw|cursor)", base_last)
        ) or m.group(2).lower().startswith("0x"):
            _add(
                out,
                sf,
                7,
                sf.line_of(m.start()),
                CANDIDATE,
                f"pointer-like variable incremented by numeric literal `{base} += {m.group(2)}`",
                "pointer_increment_literal",
            )
    # 4. *(arr + byteOffset) or *(arr + literal) (unary dereference only).
    deref_offset_re = re.compile(r"\*\s*\(\s*([A-Za-z_][\w.>\-]*)\s*\+\s*([A-Za-z_]\w*|0x[0-9A-Fa-f]+|\d+)\s*\)")
    tok_starts = [t.start for t in sf.tokens]
    operand_end = {")", "]", "++", "--"}
    for m in deref_offset_re.finditer(masked):
        star_pos = m.start()
        ti = bisect.bisect_left(tok_starts, star_pos)
        if ti >= len(sf.tokens) or sf.tokens[ti].value != "*":
            continue
        if ti > 0:
            prev = sf.tokens[ti - 1]
            if (
                prev.kind in ("number", "string", "char")
                or (prev.kind == "ident" and prev.value not in CONTROL_KEYWORDS)
                or prev.value in operand_end
            ):
                continue
        base, offset = m.group(1), m.group(2)
        base_last = re.split(r"->|\.", base)[-1]
        parsed = _parse_int_literal(offset) if not re.match(r"[A-Za-z_]", offset) else None
        offset_named = bool(re.search(r"(?i)(?:byte|offset|stride|size|index|pos)", offset))
        if offset_named or parsed is not None or base_last in pointer_names or base_last in ctx.array_extents:
            _add(
                out,
                sf,
                7,
                sf.line_of(m.start()),
                CANDIDATE,
                f"pointer/array dereference with additive offset `*({base} + {offset})`; use `arr[index]` or a typed field",
                "deref_offset_arithmetic",
            )
    # 5. char/byte pointer cast followed by arithmetic (array byte walk).
    casts = get_casts(sf, ctx.type_names)
    toks = sf.tokens
    for open_idx, info in casts.items():
        if not info.has_star or not info.is_byte_pointer:
            continue
        j = info.close_idx + 1
        if j >= len(toks):
            continue
        if toks[j].value == "(":
            close2 = sf.parens.get(j)
            if close2 is not None and any(t.value in ("+", "-") for t in toks[j + 1 : close2]):
                _add_token(
                    out,
                    sf,
                    7,
                    toks[open_idx],
                    CANDIDATE,
                    "byte/char pointer cast with byte offset (array byte-walking); use typed array indexing",
                    "byte_array_arithmetic",
                )
            continue
        depth = 0
        k = j
        steps = 0
        while k < len(toks) and steps < 90:
            v = toks[k].value
            if v in ("(", "[", "{"):
                depth += 1
            elif v in (")", "]", "}"):
                if depth == 0:
                    break
                depth -= 1
            elif v in (";", ",") and depth == 0:
                break
            elif v in ("+", "-") and depth == 0:
                _add_token(
                    out,
                    sf,
                    7,
                    toks[open_idx],
                    CANDIDATE,
                    "byte/char pointer cast followed by arithmetic (array byte-walk); use typed indexing",
                    "byte_array_arithmetic",
                )
                break
            k += 1
            steps += 1
    # 6. arr + byteOffset / arr + [byte-named offset]
    array_offset_re = re.compile(r"\b([A-Za-z_]\w*)\s*\+\s*(byte[A-Za-z0-9_]*|Byte[A-Za-z0-9_]*|[A-Za-z_]*Offset|[A-Za-z_]*Stride)\b")
    for m in array_offset_re.finditer(masked):
        base = m.group(1)
        if base in ctx.array_extents or base in pointer_names or base.lower().endswith(("ptr", "buffer", "data", "arr")):
            _add(
                out,
                sf,
                7,
                sf.line_of(m.start()),
                CANDIDATE,
                f"array/pointer byte-offset arithmetic `{base} + {m.group(2)}`",
                "array_byte_offset_arithmetic",
            )


def _memory_call_args(sf: SourceFile, open_idx: int) -> list[list[Token]] | None:
    close = sf.parens.get(open_idx)
    if close is None:
        return None
    args: list[list[Token]] = []
    cur: list[Token] = []
    depth = 0
    for tok in sf.tokens[open_idx + 1 : close]:
        v = tok.value
        if v in ("(", "[", "{"):
            depth += 1
        elif v in (")", "]", "}"):
            depth -= 1
        if v == "," and depth == 0:
            args.append(cur)
            cur = []
        else:
            cur.append(tok)
    args.append(cur)
    return args


def _pure_number_arg(arg: list[Token]) -> int | None:
    toks = [t for t in arg]
    while len(toks) >= 3 and toks[0].value == "(" and toks[-1].value == ")" and True:
        # strip one pair of outer parentheses
        depth = 0
        ok = True
        for t in toks[:-1]:
            if t.value == "(":
                depth += 1
            elif t.value == ")":
                depth -= 1
                if depth == 0:
                    ok = False
                    break
        if not ok:
            break
        toks = toks[1:-1]
    if len(toks) == 1 and toks[0].kind == "number":
        return _parse_int_literal(toks[0].value)
    return None


def _capacity_tokens(name: str) -> set[str]:
    return {part for part in re.sub(r"^_+", "", name).upper().split("_") if part}


def _is_capacity_like(name: str) -> bool:
    return bool(_capacity_tokens(name) & CAPACITY_TOKENS)


def _looks_like_ascii_tag(value: int | None) -> bool:
    if value is None or value < 0x20202020 or value > 0x7E7E7E7E:
        return False
    data = value.to_bytes(4, "big")
    return all(0x20 <= b <= 0x7E for b in data)


def _classify_hex_capacity(name: str, value_text: str, value_int: int | None) -> tuple[str, str, str] | None:
    if not re.search(r"\b0[xX][0-9A-Fa-f]+\b", value_text):
        return None
    tokens = _capacity_tokens(name)
    if not _is_capacity_like(name):
        if API_PREFIX_RE.match(name) or (tokens & HEX_EXEMPT_TOKENS):
            return (
                LIKELY_EXEMPT,
                "hex is appropriate for mask/flag/protocol/format/API/offset constant by name",
                "hex_constant_exempt",
            )
        return None
    core = tokens & CORE_CAPACITY_TOKENS
    exempt = tokens & HEX_EXEMPT_TOKENS
    if API_PREFIX_RE.match(name) and not core:
        return (
            LIKELY_EXEMPT,
            "hex is appropriate for an API/protocol/flag constant",
            "hex_constant_exempt",
        )
    if exempt and not core:
        return (
            LIKELY_EXEMPT,
            "hex is appropriate for mask/flag/protocol/format/API/offset constant by name",
            "hex_constant_exempt",
        )
    if re.search(r"[|&^~]|<<|>>", value_text):
        return (
            LIKELY_EXEMPT,
            "hex bitwise/mask expression; verify it is a flag/mask rather than a capacity",
            "hex_constant_exempt",
        )
    if _looks_like_ascii_tag(value_int):
        return (
            LIKELY_EXEMPT,
            "hex value is a fourcc/ASCII tag (format/protocol literal)",
            "hex_constant_exempt",
        )
    return (
        CANDIDATE,
        "capacity/count/size constant is written in hex; AGENTS rule 8 requires decimal for capacity/count constants and array extents (hex stays for masks/flags/protocol/API/format/offsets)",
        "hex_capacity_constant",
    )


def _hex_value_int(text: str) -> int | None:
    m = re.search(r"\b0[xX]([0-9A-Fa-f]+)\b", text)
    if not m:
        return None
    try:
        return int(m.group(1), 16)
    except ValueError:
        return None


def _scan_enum_blocks(sf: SourceFile):
    toks = sf.tokens
    for i, tok in enumerate(toks):
        if tok.value != "enum":
            continue
        j = i + 1
        if j < len(toks) and toks[j].kind == "ident":
            j += 1
        while j < len(toks) and toks[j].value not in ("{", ";"):
            j += 1
        if j >= len(toks) or toks[j].value != "{":
            continue
        close = sf.braces.get(j)
        if close is None:
            continue
        cur: list[Token] = []
        depth = 0
        entries: list[tuple[Token, list[Token]]] = []
        for k in range(j + 1, close):
            t = toks[k]
            v = t.value
            if v in ("(", "[", "{"):
                depth += 1
            elif v in (")", "]", "}"):
                depth -= 1
            if v == "," and depth == 0:
                if cur:
                    entries.append(_parse_enumerator(cur))
                cur = []
            else:
                cur.append(t)
        if cur:
            entries.append(_parse_enumerator(cur))
        yield entries


def _parse_enumerator(tokens: list[Token]) -> tuple[Token, list[Token]]:
    if not tokens:
        return Token("ident", "", 0, 0, 0), []
    name_tok = tokens[0]
    eq = None
    for idx, tok in enumerate(tokens):
        if tok.value == "=":
            eq = idx
            break
    if eq is None:
        return name_tok, []
    return name_tok, tokens[eq + 1 :]


def _token_index_at(sf: SourceFile, pos: int) -> int:
    lo, hi = 0, len(sf.tokens)
    while lo < hi:
        mid = (lo + hi) // 2
        if sf.tokens[mid].start < pos:
            lo = mid + 1
        else:
            hi = mid
    return lo


def _is_rand_centering_offset(sf: SourceFile, op_pos: int) -> bool:
    ti = _token_index_at(sf, op_pos)
    if ti <= 0 or ti >= len(sf.tokens):
        return False
    op = sf.tokens[ti]
    if op.value != "-" or op.start != op_pos:
        return False
    prev = ti - 1
    if sf.tokens[prev].value != ")":
        return False
    open_idx = sf.parens.get(prev)
    if open_idx is None or open_idx <= 0:
        return False
    callee = sf.tokens[open_idx - 1]
    return callee.kind == "ident" and callee.value == "rand"


def _is_layout_placeholder_array_bound(sf: SourceFile, pos: int, decl_name_indices: set[int]) -> bool:
    ti = _token_index_at(sf, pos)
    if ti >= len(sf.tokens):
        ti = len(sf.tokens) - 1
    depth = 0
    k = ti
    while k >= 0:
        value = sf.tokens[k].value
        if value == "]":
            depth += 1
        elif value == "[":
            if depth == 0:
                close = sf.brackets.get(k)
                if close is None or sf.tokens[close].start < pos:
                    return False
                if k <= 0 or (k - 1) not in decl_name_indices:
                    return False
                name_tok = sf.tokens[k - 1]
                return name_tok.kind == "ident" and bool(LAYOUT_PLACEHOLDER_NAME_RE.search(name_tok.value))
            depth -= 1
        elif value in (";", "{", "}") and depth == 0:
            return False
        k -= 1
    return False


def _define_value_is_alias(value: str) -> bool:
    tokens: list[tuple[str, str]] = []
    pos = 0
    for m in TOKEN_RE.finditer(value):
        if value[pos : m.start()].strip():
            return False
        kind = m.lastgroup or ""
        if kind in ("block_comment", "line_comment"):
            return False
        tokens.append((kind, m.group(0)))
        pos = m.end()
    if value[pos:].strip() or not tokens:
        return False
    while len(tokens) >= 2 and tokens[0][1] == "(" and tokens[-1][1] == ")":
        depth = 0
        wraps_all = True
        for idx, (_, text) in enumerate(tokens):
            if text == "(":
                depth += 1
            elif text == ")":
                depth -= 1
                if depth == 0 and idx != len(tokens) - 1:
                    wraps_all = False
                    break
        if not wraps_all or depth != 0:
            break
        tokens = tokens[1:-1]
    if not tokens or tokens[0][0] != "ident":
        return False
    i = 1
    if i + 1 < len(tokens) and tokens[i][1] == "(" and tokens[i + 1][1] == ")":
        i += 2
    saw_member = False
    while i < len(tokens):
        if tokens[i][1] not in (".", "->"):
            return False
        i += 1
        if i >= len(tokens) or tokens[i][0] != "ident":
            return False
        i += 1
        if i + 1 < len(tokens) and tokens[i][1] == "(" and tokens[i + 1][1] == ")":
            i += 2
        saw_member = True
    return saw_member


def scan_rule8(sf: SourceFile, ctx: Context, out: list[Finding]) -> None:
    masked = sf.masked
    toks = sf.tokens
    # (a) fixed-array declarations with numeric literal extents.
    array_decls = get_array_decls(sf, ctx.type_names)
    for decl in array_decls:
        _add(out, sf, 8, decl.line, decl.status, decl.reason, decl.category)
    array_decl_name_indices = {decl.index for decl in array_decls}
    # (b) sizeof(array) / sizeof(element) leftovers.
    div_re = re.compile(
        r"\bsizeof\s*\([^;{}()]*\)\s*/\s*sizeof\s*\([^;{}()]*\)"
    )
    for m in div_re.finditer(masked):
        _add(
            out,
            sf,
            8,
            sf.line_of(m.start()),
            CANDIDATE,
            "`sizeof(array) / sizeof(element)` extent expression; name the capacity constant (reserve for generic unknown-extent helpers)",
            "sizeof_array_division",
        )
    # (c) literal sizes in memset/memcpy/memmove and allocation calls.
    for i, tok in enumerate(toks):
        if tok.kind != "ident":
            continue
        if tok.value in ("memset", "memcpy", "memmove", "_memset", "_memcpy", "ZeroMemory", "CopyMemory", "FillMemory"):
            if i + 1 >= len(toks) or toks[i + 1].value != "(":
                continue
            args = _memory_call_args(sf, i + 1)
            if not args:
                continue
            idx = 1 if tok.value in ("ZeroMemory", "CopyMemory", "FillMemory") else 2
            if idx >= len(args):
                continue
            value = _pure_number_arg(args[idx])
            if value is not None:
                if value == 0:
                    _add_token(
                        out,
                        sf,
                        8,
                        tok,
                        LIKELY_EXEMPT,
                        "zero-length memory operation; verify original-engine bug witness (e.g. docs/original-engine-bugs.md #24)",
                        "literal_memory_size_zero",
                    )
                else:
                    _add_token(
                        out,
                        sf,
                        8,
                        tok,
                        CANDIDATE,
                        f"memory operation uses numeric literal size {args[idx][0].value if args[idx] else value}; use sizeof(x) or a named capacity constant",
                        "literal_memory_size",
                    )
        elif tok.value in ("malloc", "alloca"):
            if i + 1 >= len(toks) or toks[i + 1].value != "(":
                continue
            args = _memory_call_args(sf, i + 1)
            if args:
                value = _pure_number_arg(args[0])
                if value is not None:
                    _add_token(
                        out,
                        sf,
                        8,
                        tok,
                        CANDIDATE,
                        f"allocation uses numeric literal size {value}; use sizeof(x) or a named capacity constant",
                        "literal_alloc_size",
                    )
        elif tok.value == "realloc":
            if i + 1 >= len(toks) or toks[i + 1].value != "(":
                continue
            args = _memory_call_args(sf, i + 1)
            if len(args) >= 2:
                value = _pure_number_arg(args[1])
                if value is not None:
                    _add_token(
                        out,
                        sf,
                        8,
                        tok,
                        CANDIDATE,
                        f"realloc uses numeric literal size {value}; use sizeof(x) or a named capacity constant",
                        "literal_alloc_size",
                    )
        elif tok.value == "calloc":
            if i + 1 >= len(toks) or toks[i + 1].value != "(":
                continue
            args = _memory_call_args(sf, i + 1)
            for arg in args[:2]:
                value = _pure_number_arg(arg)
                if value is not None:
                    _add_token(
                        out,
                        sf,
                        8,
                        tok,
                        CANDIDATE,
                        f"calloc uses numeric literal count/size {value}; use a named capacity constant",
                        "literal_alloc_size",
                    )
                    break
        elif tok.value == "new":
            j = i + 1
            # Skip type tokens/qualifiers until `[`.
            k = j
            while k < len(toks) and toks[k].value not in ("[", ";", "(", "="):
                k += 1
            if k < len(toks) and toks[k].value == "[":
                close = sf.brackets.get(k)
                if close == k + 2 and toks[k + 1].kind == "number":
                    _add_token(
                        out,
                        sf,
                        8,
                        tok,
                        CANDIDATE,
                        f"array new uses numeric literal size `{toks[k + 1].value}`; use sizeof(x)/capacity constant",
                        "literal_alloc_size",
                    )
    # (d) constant hygiene: UPPER_SNAKE, duplicate/unused defines, hex capacity constants.
    defines = [d for d in sf.defines if not d.function_like and d.value]
    # defines for this file are in sf.defines; filter function-like for constant rules.
    for d in defines:
        if d.name.endswith("_H_") or d.name.endswith("_H") or d.name.endswith("_HPP_"):
            continue
        if not re.fullmatch(r"_*[A-Z][A-Z0-9_]*", d.name):
            if _define_value_is_alias(d.value):
                _add(
                    out,
                    sf,
                    8,
                    d.line,
                    LIKELY_EXEMPT,
                    f"#define `{d.name}` is a variable/accessor alias, not a numeric capacity constant",
                    "define_alias_not_constant",
                )
            else:
                _add(
                    out,
                    sf,
                    8,
                    d.line,
                    CANDIDATE,
                    f"#define constant `{d.name}` is not UPPER_SNAKE_CASE",
                    "define_not_upper_snake",
                )
        # Hex capacity/count/size constant convention.
        value_note = re.sub(r'"(?:\\.|[^"\\])*"', " ", d.value)
        classification = _classify_hex_capacity(d.name, value_note, _hex_value_int(value_note))
        if classification is not None:
            status, reason, category = classification
            _add(out, sf, 8, d.line, status, reason, category)
    # Duplicate object-like defines inside the same module.
    for it, items in ctx.duplicate_defines_by_path.get(sf.rel_path, []):
        others = ", ".join(f"{x.path}:{x.line}" for x in items if x is not it)
        _add(
            out,
            sf,
            8,
            it.line,
            CANDIDATE,
            f"duplicate #define `{it.name}` with differing values in module {sf.module} (also {others})",
            "duplicate_define",
        )
    # Unused object-like defines (conservative token usage count).
    for d in defines:
        if d.name.endswith(("_H_", "_H", "_HPP_")):
            continue
        if not re.fullmatch(r"[A-Z_][A-Z0-9_]*", d.name):
            continue
        total_uses = ctx.token_counts.get(d.name, 0)
        if total_uses <= ctx.define_name_counts.get(d.name, 0):
            if d.module == "COMMON_H":
                _add(
                    out,
                    sf,
                    8,
                    d.line,
                    LIKELY_EXEMPT,
                    f"unused #define `{d.name}` in COMMON_H; shared v1 contract constant, verify before removing",
                    "unused_define_common_h",
                )
            else:
                _add(
                    out,
                    sf,
                    8,
                    d.line,
                    CANDIDATE,
                    f"#define `{d.name}` is not referenced by any scanned source token; verify and remove if dead",
                    "unused_define",
                )
    # Enum members and static const definitions with hex capacity values.
    for entries in _scan_enum_blocks(sf):
        for name_tok, expr_tokens in entries:
            if not name_tok.value or not expr_tokens:
                continue
            expr_text = " ".join(t.value for t in expr_tokens)
            classification = _classify_hex_capacity(name_tok.value, expr_text, _hex_value_int(expr_text))
            if classification is not None:
                status, reason, category = classification
                if category == "hex_capacity_constant":
                    reason = "enum " + reason
                _add_token(out, sf, 8, name_tok, status, reason, category)
    # static/global const integral definitions (e.g. `static const int NAME = 0x40;`).
    for i, tok in enumerate(toks):
        if tok.value != "const":
            continue
        # Avoid matching `const` inside a type list already handled; find `= ...;`.
        j = i + 1
        depth = 0
        eq = None
        semi = None
        while j < len(toks) and j < i + 80:
            v = toks[j].value
            if v in ("(", "["):
                depth += 1
            elif v in (")", "]"):
                depth = max(0, depth - 1)
            elif v == "=" and depth == 0 and eq is None:
                eq = j
            elif v == ";" and depth == 0:
                semi = j
                break
            elif v in ("{", "}") and depth == 0:
                break
            j += 1
        if eq is None or semi is None or eq == i + 1:
            continue
        name_tok = toks[eq - 1]
        if name_tok.kind != "ident" or name_tok.value in DECL_SKIP_KEYWORDS:
            continue
        # Skip pointer constants.
        if any(t.value == "*" for t in toks[i + 1 : eq]):
            continue
        expr_tokens = toks[eq + 1 : semi]
        expr_text = " ".join(t.value for t in expr_tokens)
        classification = _classify_hex_capacity(name_tok.value, expr_text, _hex_value_int(expr_text))
        if classification is not None:
            status, reason, category = classification
            if category == "hex_capacity_constant":
                reason = "const " + reason
            _add_token(out, sf, 8, name_tok, status, reason, category)
    # (g) literal offsets/strides and literal bounds matching declared array extents.
    hex_offset_re = re.compile(r"[+-]\s*(0x[0-9A-Fa-f]+)\b")
    for m in hex_offset_re.finditer(masked):
        line = sf.line_of(m.start())
        # Skip preprocessor lines.
        if sf.is_preproc_line(line):
            continue
        if _is_rand_centering_offset(sf, m.start()):
            _add(
                out,
                sf,
                8,
                line,
                LIKELY_EXEMPT,
                f"hex literal `{m.group(0).strip()}` centers a rand() range for scaling; not a memory stride/offset",
                "random_scaling_offset",
            )
            continue
        if _is_layout_placeholder_array_bound(sf, m.start(), array_decl_name_indices):
            _add(
                out,
                sf,
                8,
                line,
                LIKELY_EXEMPT,
                "hex subtraction inside a unk_*/pad_* layout placeholder array extent; preserved layout offset",
                "layout_placeholder_offset",
            )
            continue
        _add(
            out,
            sf,
            8,
            line,
            CANDIDATE,
            f"numeric hex literal in offset/arithmetic `{m.group(0).strip()}`; verify not a magic offset/stride (hex stays appropriate for format/API/masks)",
            "literal_offset_or_stride",
        )
    hex_index_re = re.compile(r"\[\s*(0x[0-9A-Fa-f]+)\s*\]")
    tok_starts = [t.start for t in sf.tokens]
    for m in hex_index_re.finditer(masked):
        line = sf.line_of(m.start())
        if sf.is_preproc_line(line):
            continue
        # Skip fixed-array declaration dimensions (handled under rule 8a).
        bracket_pos = m.start()
        ti = bisect.bisect_left(tok_starts, bracket_pos)
        if ti < len(sf.tokens) and sf.tokens[ti].value == "[" and ti > 0:
            prev_idx = ti - 1
            if sf.tokens[prev_idx].kind == "ident" and _is_decl_name_at(sf, prev_idx, ctx.type_names):
                continue
        _add(
            out,
            sf,
            8,
            line,
            CANDIDATE,
            f"hex literal array index `[{m.group(1)}]`; use typed indexing or a named constant unless it is a format/layout spec",
            "literal_offset_or_stride",
        )
    literal_stride_re = re.compile(r"\[\s*[A-Za-z_]\w*\s*\*\s*(0x[0-9A-Fa-f]+|\d+)\s*\]")
    for m in literal_stride_re.finditer(masked):
        parsed = _parse_int_literal(m.group(1))
        if parsed is None or parsed in (0, 1):
            continue
        line = sf.line_of(m.start())
        if sf.is_preproc_line(line):
            continue
        _add(
            out,
            sf,
            8,
            line,
            CANDIDATE,
            f"numeric literal stride `{m.group(1)}` in array indexing; use typed indexing or a named element/stride constant",
            "literal_offset_or_stride",
        )
    # Literal loop/clamp bounds matching a declared array extent.
    _scan_literal_bounds(sf, ctx, out)


def _extract_bound_counts(cond: list[Token]) -> list[int]:
    counts: list[int] = []
    n = len(cond)
    for i in range(1, n - 1):
        op = cond[i].value
        if op not in ("<", "<=", ">", ">="):
            continue
        left = cond[i - 1]
        right = cond[i + 1]
        # Skip if the neighboring token continues an expression (e.g. i + 1 < N).
        if left.kind == "number" and right.kind == "ident":
            num_tok, side = left, "left"
        elif left.kind == "ident" and right.kind == "number":
            num_tok, side = right, "right"
        else:
            continue
        value = _parse_int_literal(num_tok.value)
        if value is None or value <= 0:
            continue
        # Normalize to an array extent count.
        if side == "right" and op in ("<", ">"):
            count = value
        elif side == "left" and op in (">", "<"):
            count = value
        elif op in ("<=", ">="):
            count = value + 1
        else:
            continue
        if count > 0:
            counts.append(count)
    return counts


def _scan_literal_bounds(sf: SourceFile, ctx: Context, out: list[Finding]) -> None:
    toks = sf.tokens
    n = len(toks)
    for i, tok in enumerate(toks):
        if tok.value not in ("for", "while", "if"):
            continue
        if i + 1 >= n or toks[i + 1].value != "(":
            continue
        close = sf.parens.get(i + 1)
        if close is None or close <= i + 2:
            continue
        cond = toks[i + 2 : close]
        if tok.value == "for":
            semis = [idx for idx, t in enumerate(cond) if t.value == ";"]
            if len(semis) >= 2:
                cond = cond[semis[0] + 1 : semis[1]]
        bound_counts = _extract_bound_counts(cond)
        if not bound_counts:
            continue
        body_start = close + 1
        body_end = body_start
        if body_start < n and toks[body_start].value == "{":
            body_end = sf.braces.get(body_start, body_start)
        else:
            j = body_start
            depth = 0
            while j < n and j < body_start + 120:
                v = toks[j].value
                if v in ("(", "[", "{"):
                    depth += 1
                elif v in (")", "]", "}"):
                    if depth == 0:
                        break
                    depth -= 1
                if v == ";" and depth == 0:
                    body_end = j
                    break
                j += 1
            else:
                body_end = min(n, body_start + 120)
        body = toks[body_start : body_end + 1]
        indexed: set[str] = set()
        for k, t in enumerate(body[:-1]):
            if t.kind == "ident" and body[k + 1].value == "[":
                indexed.add(t.value)
        if not indexed:
            continue
        matched: dict[int, list[str]] = {}
        for count in bound_counts:
            arrays = sorted(arr for arr in indexed if count in ctx.array_extents.get(arr, set()))
            if arrays:
                matched.setdefault(count, arrays)
        if matched:
            for count, arrays in sorted(matched.items()):
                if count == 1:
                    _add_token(
                        out,
                        sf,
                        8,
                        tok,
                        LIKELY_EXEMPT,
                        f"literal bound matches a single-element array extent of {', '.join(arrays)}; verify flexible-tail/format layout, not a capacity",
                        "literal_loop_bound_extent_one",
                    )
                else:
                    _add_token(
                        out,
                        sf,
                        8,
                        tok,
                        CANDIDATE,
                        f"literal loop/clamp bound matches declared array extent {count} of {', '.join(arrays)}; use the named capacity constant",
                        "literal_loop_bound_array_extent",
                    )
                break


# The per-rule dispatcher keeps rule functions small and testable.
RULE_SCANNERS = {
    1: scan_rule1,
    2: scan_rule2,
    3: scan_rule3,
    4: scan_rule4,
    5: scan_rule5,
    6: scan_rule6,
    7: scan_rule7,
    8: scan_rule8,
}


def build_context(root: Path, modules: list[str] | None = None) -> Context:
    root = root.resolve()
    source_root = root / SOURCE_DIR
    paths = discover_source_files(root)
    all_files = [load_source_file(path, root) for path in paths]
    discovered = sorted({sf.module for sf in all_files})
    if modules:
        lookup = {m.lower(): m for m in discovered}
        chosen: set[str] = set()
        for requested in modules:
            canonical = lookup.get(requested.lower())
            if canonical is None:
                raise KeyError(f"unknown module {requested!r}")
            chosen.add(canonical)
        selected = [sf for sf in all_files if sf.module in chosen]
    else:
        selected = list(all_files)
    type_names = collect_type_names(all_files)
    defines = [d for sf in all_files for d in sf.defines]
    token_counts: Counter = Counter()
    for sf in all_files:
        for tok in sf.tokens:
            if tok.kind == "ident":
                token_counts[tok.value] += 1
    array_extents: dict[str, set[int]] = defaultdict(set)
    for sf in all_files:
        for decl in get_array_decls(sf, type_names):
            for extent in decl.extents:
                if extent > 0:
                    array_extents[decl.name].add(extent)
    define_name_counts: Counter = Counter()
    defines_by_module_name: dict[tuple[str, str], list[Define]] = defaultdict(list)
    for d in defines:
        if d.function_like or not d.value:
            continue
        define_name_counts[d.name] += 1
        defines_by_module_name[(d.module, d.name)].append(d)
    duplicate_defines_by_path: dict[str, list[tuple[Define, list[Define]]]] = defaultdict(list)
    for (module, name), items in defines_by_module_name.items():
        if len(items) < 2:
            continue
        values = {re.sub(r"\s+", " ", it.value) for it in items}
        if len(values) > 1:
            for it in items:
                duplicate_defines_by_path[it.path].append((it, items))
    return Context(
        root=root,
        source_root=source_root,
        all_files=all_files,
        selected=selected,
        modules=discovered,
        type_names=type_names,
        defines=defines,
        token_counts=token_counts,
        array_extents=dict(array_extents),
        define_name_counts=define_name_counts,
        duplicate_defines_by_path=dict(duplicate_defines_by_path),
    )


def scan(
    root: Path = DEFAULT_ROOT,
    modules: list[str] | None = None,
    rules: list[int] | None = None,
) -> list[Finding]:
    ctx = build_context(root, modules)
    selected_rules = sorted(set(rules)) if rules else list(range(1, 9))
    findings: list[Finding] = []
    for sf in ctx.selected:
        for rule in selected_rules:
            RULE_SCANNERS[rule](sf, ctx, findings)
    # Deduplicate exact duplicates and sort deterministically.
    unique: dict[tuple, Finding] = {}
    for f in findings:
        key = (f.rule, f.module, f.path, f.line, f.status, f.category, f.reason, f.snippet)
        unique.setdefault(key, f)
    return sorted(
        unique.values(),
        key=lambda f: (f.module, f.path, f.line, f.rule, f.category, f.status, f.reason, f.snippet),
    )


def make_report(
    findings: list[Finding],
    ctx: Context,
    rules: list[int],
    include_exempt: bool,
) -> dict:
    by_rule: dict[str, dict] = {}
    for rule in rules:
        subset = [f for f in findings if f.rule == rule]
        by_rule[str(rule)] = {
            "name": RULE_NAMES[rule],
            "candidate": sum(1 for f in subset if f.status == CANDIDATE),
            "likely_exempt": sum(1 for f in subset if f.status == LIKELY_EXEMPT),
            "approved_exception": sum(1 for f in subset if f.status == APPROVED_EXCEPTION),
            "total": len(subset),
        }
    by_module: dict[str, dict] = {}
    for module in ctx.modules:
        subset = [f for f in findings if f.module == module]
        if not subset:
            continue
        by_module[module] = {
            "candidate": sum(1 for f in subset if f.status == CANDIDATE),
            "likely_exempt": sum(1 for f in subset if f.status == LIKELY_EXEMPT),
            "approved_exception": sum(1 for f in subset if f.status == APPROVED_EXCEPTION),
            "total": len(subset),
        }
    shown = findings if include_exempt else [f for f in findings if f.status == CANDIDATE]
    return {
        "tool": "style_rules_scan",
        "source_root": SOURCE_DIR,
        "rules": rules,
        "rule_names": {str(r): RULE_NAMES[r] for r in rules},
        "summary": {
            "files_scanned": len(ctx.selected),
            "modules_scanned": sorted({sf.module for sf in ctx.selected}),
            "findings_total": len(findings),
            "candidate": sum(1 for f in findings if f.status == CANDIDATE),
            "likely_exempt": sum(1 for f in findings if f.status == LIKELY_EXEMPT),
            "approved_exception": sum(1 for f in findings if f.status == APPROVED_EXCEPTION),
            "findings_shown": len(shown),
            "include_exempt": include_exempt,
            "by_rule": by_rule,
            "by_module": by_module,
        },
        "findings": [f.as_dict() for f in shown],
    }


def format_text(report: dict) -> str:
    summary = report["summary"]
    lines: list[str] = []
    lines.append("SD1 style rules scan (AGENTS.md matching rules 1-8)")
    lines.append(
        f"source: {report['source_root']}  files: {summary['files_scanned']}  "
        f"modules: {len(summary['modules_scanned'])}  rules: {', '.join(str(r) for r in report['rules'])}"
    )
    lines.append(
        f"status: candidate={summary['candidate']} likely_exempt={summary['likely_exempt']} "
        f"approved_exception={summary['approved_exception']} total={summary['findings_total']} "
        f"shown={summary['findings_shown']}"
    )
    if not summary["include_exempt"]:
        lines.append("note: exempt findings are counted in the summary; use --include-exempt to list them")
    lines.append("")
    lines.append("Summary by rule:")
    for rule in report["rules"]:
        info = summary["by_rule"][str(rule)]
        lines.append(
            f"  rule {rule} ({info['name']}): candidate={info['candidate']} "
            f"likely_exempt={info['likely_exempt']} approved_exception={info['approved_exception']} "
            f"total={info['total']}"
        )
    lines.append("")
    lines.append("Summary by module (modules with findings):")
    if summary["by_module"]:
        for module in sorted(summary["by_module"]):
            info = summary["by_module"][module]
            lines.append(
                f"  {module}: candidate={info['candidate']} likely_exempt={info['likely_exempt']} "
                f"approved_exception={info['approved_exception']} total={info['total']}"
            )
    else:
        lines.append("  (none)")
    lines.append("")
    lines.append("Findings:")
    if not report["findings"]:
        lines.append("  (none)")
    for item in report["findings"]:
        lines.append(
            f"  [rule {item['rule']}] {item['path']}:{item['line']} {item['status']} "
            f"{item['category']}: {item['reason']}"
        )
        if item["snippet"]:
            lines.append(f"    {item['snippet']}")
    lines.append("")
    return "\n".join(lines)


def _flatten_args(values: list[list[str]] | None) -> list[str]:
    if not values:
        return []
    result: list[str] = []
    for group in values:
        for item in group:
            result.extend(part.strip() for part in item.split(",") if part.strip())
    return result


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Deterministic read-only scanner for AGENTS.md matching style rules 1-8."
    )
    parser.add_argument(
        "--module",
        action="append",
        nargs="+",
        metavar="T",
        help="module directory under sd1_source (repeatable, comma-separated accepted); default all modules",
    )
    parser.add_argument("--all", action="store_true", help="scan all modules (default)")
    parser.add_argument(
        "--rule",
        action="append",
        nargs="+",
        metavar="1..8",
        help="rule number(s) to run (repeatable); default all rules 1-8",
    )
    parser.add_argument("--json", dest="json_path", type=Path, default=None, help="write JSON report to this path")
    parser.add_argument("--format", choices=("text", "json"), default="text", help="stdout format")
    parser.add_argument(
        "--include-exempt",
        action="store_true",
        help="also list likely_exempt and approved_exception findings",
    )
    parser.add_argument(
        "--fail-on",
        choices=("candidate",),
        default=None,
        help="exit 1 if candidate findings exist",
    )
    parser.add_argument(
        "--root",
        type=Path,
        default=None,
        help="repository root (default: two levels above this file)",
    )
    args = parser.parse_args(argv)

    root = (args.root or DEFAULT_ROOT).resolve()
    if not (root / SOURCE_DIR).is_dir():
        print(f"style_rules_scan: source directory not found: {root / SOURCE_DIR}", file=sys.stderr)
        return 2
    modules: list[str] | None = None
    if not args.all:
        requested_modules = _flatten_args(args.module)
        if requested_modules:
            modules = requested_modules
    raw_rules = _flatten_args(args.rule)
    rules: list[int] = []
    if raw_rules:
        for raw in raw_rules:
            try:
                rule = int(raw)
            except ValueError:
                print(f"style_rules_scan: invalid rule {raw!r} (expected 1..8)", file=sys.stderr)
                return 2
            if rule < 1 or rule > 8:
                print(f"style_rules_scan: invalid rule {rule} (expected 1..8)", file=sys.stderr)
                return 2
            if rule not in rules:
                rules.append(rule)
        rules.sort()
    else:
        rules = list(range(1, 9))
    try:
        ctx = build_context(root, modules)
    except KeyError as exc:
        print(f"style_rules_scan: {exc}", file=sys.stderr)
        return 2
    findings: list[Finding] = []
    for sf in ctx.selected:
        for rule in rules:
            RULE_SCANNERS[rule](sf, ctx, findings)
    unique: dict[tuple, Finding] = {}
    for f in findings:
        key = (f.rule, f.module, f.path, f.line, f.status, f.category, f.reason, f.snippet)
        unique.setdefault(key, f)
    findings = sorted(
        unique.values(),
        key=lambda f: (f.module, f.path, f.line, f.rule, f.category, f.status, f.reason, f.snippet),
    )
    report = make_report(findings, ctx, rules, args.include_exempt)
    if args.json_path is not None:
        args.json_path.parent.mkdir(parents=True, exist_ok=True)
        args.json_path.write_text(
            json.dumps(report, ensure_ascii=False, indent=2) + "\n",
            encoding="utf-8",
            newline="\n",
        )
    if args.format == "json":
        print(json.dumps(report, ensure_ascii=False, indent=2))
    else:
        print(format_text(report), end="")
    if args.fail_on == "candidate" and report["summary"]["candidate"] > 0:
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
