"""Shared pseudocode normalization for the ``SEMANTIC`` verdict.

The gate treats decompiler output as evidence for ``SEMANTIC`` only, never for
``EXACT``. Two functions are normalized-identical when their token sequences
are equal after the canonical form below is applied; the function is shared so
the gate and future tools compare pseudocode the same way.

The canonical form, in order:

* scan the text once, dropping comments and blank lines without looking inside
  string or character literals, and drop lines that only declare locals/types;
* map decompiler-generated identifiers (``vN``, ``aN``, ``var_*``, ``arg_*``)
  to one placeholder per storage class;
* map stack slots and register aliases to a storage class, dropping the slot
  number;
* map helper names (``sub_*``, ``nullsub_*``, ``j_*``) to ``FUNC``;
* map hexadecimal addresses (``0x...``) to ``ADDR``;
* collapse a parenthesized C type in operand position to ``CAST``, so
  equivalent cast spellings compare equal while a parenthesized expression
  stays an expression;
* tokenize, so whitespace and the spelling of casts do not matter to the token
  sequence.

The normalization is deliberately conservative: a line whose text does not
look like a local/type declaration is kept, a parenthesized group is a cast
only when every token is type-like and an operand follows, and every token that
is not one of the classes above (struct and field names, operators, keywords,
literals) survives. That can keep two bodies unequal, but it never hides a
difference.
"""

from __future__ import annotations

import re

# Strings and characters are single tokens so that punctuation or identifiers
# inside a literal are not rewritten. The address alternative must precede a
# plain number so ``0x1000`` is lexed as one token.
_TOKEN_RE = re.compile(
    r"""
      "(?:\\.|[^"\\])*"
    | '(?:\\.|[^'\\])*'
    | 0[xX][0-9A-Fa-f]+
    | [A-Za-z_][A-Za-z0-9_]*
    | \d+
    | [^\sA-Za-z0-9_]
    """,
    re.VERBOSE,
)

_NUMBER_RE = re.compile(r"^(?:0[xX][0-9A-Fa-f]+|\d+)$")
_ADDRESS_RE = re.compile(r"^0[xX][0-9A-Fa-f]+$")
_HELPER_RE = re.compile(r"^(?:j_|sub_|nullsub_)[0-9A-Za-z_]+$")
_LOCAL_RE = re.compile(r"^(?:v\d+|var_[A-Za-z0-9_]+)$", re.IGNORECASE)
_ARGUMENT_RE = re.compile(r"^(?:a\d+|arg_[A-Za-z0-9_]+)$", re.IGNORECASE)

# A declaration line contains only type/declarator characters. Angle brackets
# and scopes are excluded on purpose: keeping a declaration is harmless, while
# dropping a statement is not.
_DECLARATION_CHARS_RE = re.compile(r"^[A-Za-z0-9_\s,*\[\];]+$")

# Lines starting with these words are statements, not declarations, even when
# their character set would otherwise match (``return v1;``).
_STATEMENT_WORDS = frozenset(
    {
        "return",
        "if",
        "else",
        "while",
        "for",
        "do",
        "switch",
        "case",
        "default",
        "break",
        "continue",
        "goto",
        "sizeof",
        "new",
        "delete",
        "throw",
        "catch",
        "try",
    }
)

_REGISTERS = frozenset(
    {
        "eax",
        "ebx",
        "ecx",
        "edx",
        "esi",
        "edi",
        "ax",
        "bx",
        "cx",
        "dx",
        "si",
        "di",
        "al",
        "ah",
        "bl",
        "bh",
        "cl",
        "ch",
        "dl",
        "dh",
    }
)
_STACK_REGISTERS = frozenset({"esp", "ebp", "sp", "bp"})

_WORD_RE = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")

# C type spellings that can appear in a cast. Membership is case-insensitive;
# ``_ENGINE_TYPE_RE`` additionally accepts typedefs whose spelling follows the
# engine/Windows convention (``C_ATOM``, ``DWORD``, ``PCHAR``).
_CAST_TAG_WORDS = frozenset({"struct", "union", "enum", "class", "typename"})
_CAST_QUALIFIERS = frozenset({"const", "volatile", "restrict"})
_CAST_TYPE_WORDS = frozenset(
    {
        "void",
        "char",
        "short",
        "int",
        "long",
        "float",
        "double",
        "signed",
        "unsigned",
        "bool",
        "wchar_t",
        "char16_t",
        "char32_t",
        "size_t",
        "ssize_t",
        "ptrdiff_t",
        "intptr_t",
        "uintptr_t",
        "boolean",
        "byte",
        "word",
        "dword",
        "qword",
        "uint",
        "ulong",
        "ushort",
        "uchar",
        "wchar",
        "tchar",
        "lpstr",
        "lpcstr",
        "lpwstr",
        "lpcwstr",
        "lpvoid",
        "lpcvoid",
        "pstr",
        "pcstr",
        "pvoid",
        "handle",
        "hmodule",
        "hwnd",
        "hdc",
        "hinstance",
        "hresult",
        "ulong_ptr",
        "long_ptr",
        "dword_ptr",
        "wparam",
        "lparam",
        "lresult",
        "farproc",
        "proc",
        "atom",
        "_byte",
        "_word",
        "_dword",
        "_qword",
        "_oword",
        "_unknown",
        "uint8",
        "uint16",
        "uint32",
        "uint64",
        "int8",
        "int16",
        "int32",
        "int64",
        "float32",
        "float64",
    }
)
_CAST_TYPE_PATTERN = re.compile(
    r"^(?:u?int(?:8|16|32|64)(?:_t)?|__int(?:8|16|32|64)|u?intptr_t)$",
    re.IGNORECASE,
)
_CAST_TYPEDEF_RE = re.compile(r"^[A-Za-z_][A-Za-z0-9_]*_t$")
_ENGINE_TYPE_RE = re.compile(r"^[A-Z][A-Za-z0-9_]*$")


def _scan_lines(text: str) -> list[str]:
    """Split ``text`` into lines, removing comments outside literals.

    Comments, strings and character literals are recognised in one pass, so a
    ``//`` or ``/*`` inside a literal is literal text, and a ``/*`` inside a
    line comment does not start a block comment. Newlines inside block comments
    are preserved as line breaks.
    """
    lines: list[str] = []
    current: list[str] = []
    index = 0
    length = len(text)
    while index < length:
        char = text[index]
        following = text[index + 1] if index + 1 < length else ""
        if char == "/" and following == "/":
            index += 2
            while index < length and text[index] not in "\r\n":
                index += 1
            continue
        if char == "/" and following == "*":
            index += 2
            while index < length:
                if (
                    text[index] == "*"
                    and index + 1 < length
                    and text[index + 1] == "/"
                ):
                    index += 2
                    break
                if text[index] == "\n":
                    lines.append("".join(current))
                    current = []
                index += 1
            continue
        if char in ('"', "'"):
            quote = char
            current.append(char)
            index += 1
            while index < length:
                inner = text[index]
                if inner == "\\" and index + 1 < length:
                    current.append(inner)
                    current.append(text[index + 1])
                    index += 2
                    continue
                if inner == quote:
                    current.append(inner)
                    index += 1
                    break
                if inner in "\r\n":
                    break
                current.append(inner)
                index += 1
            continue
        if char in "\r\n":
            if char == "\r" and following == "\n":
                index += 1
            lines.append("".join(current))
            current = []
            index += 1
            continue
        current.append(char)
        index += 1
    lines.append("".join(current))
    return lines


def _is_declaration(line: str) -> bool:
    """True for a line that only declares locals or types.

    The check is syntactic and deliberately narrow: it accepts a single
    ``type declarator;`` shape made of words, pointer stars, commas and array
    brackets. Anything with an initializer, call, block or operator stays.
    """
    stripped = line.strip()
    if not stripped.endswith(";") or not _DECLARATION_CHARS_RE.match(stripped):
        return False
    words = _WORD_RE.findall(stripped)
    if not words:
        return False
    if words[0].lower() == "typedef":
        return len(words) >= 2
    if words[0].lower() in _STATEMENT_WORDS:
        return False
    # ``type name`` (plus optional pointer/array decoration) is the minimum.
    return len(words) >= 2


def _storage(token: str) -> str | None:
    lowered = token.lower()
    if lowered in _STACK_REGISTERS:
        return "STACK"
    if lowered in _REGISTERS:
        return "REG"
    return None


def _is_type_word(token: str) -> bool:
    lowered = token.lower()
    if lowered in _CAST_TYPE_WORDS:
        return True
    if _CAST_TYPE_PATTERN.match(token):
        return True
    if _CAST_TYPEDEF_RE.match(token):
        return True
    return bool(_ENGINE_TYPE_RE.match(token))


def _is_cast_type(tokens: list[str]) -> bool:
    """True when every token belongs to a parenthesized C type sequence."""
    saw_type = False
    wants_tag = False
    for token in tokens:
        if wants_tag:
            if not _WORD_RE.fullmatch(token):
                return False
            saw_type = True
            wants_tag = False
            continue
        lowered = token.lower()
        if lowered in _CAST_TAG_WORDS:
            wants_tag = True
            continue
        if lowered in _CAST_QUALIFIERS or token in ("*", "&"):
            continue
        if _is_type_word(token):
            saw_type = True
            continue
        return False
    return saw_type and not wants_tag


def _starts_operand(token: str) -> bool:
    """True for a token that can begin the operand following a cast.

    Ambiguous binary/unary operators are excluded, so ``(NAME) + x`` stays a
    parenthesized expression rather than becoming a cast of ``+x``.
    """
    if token in ("(", "!", "~", "sizeof"):
        return True
    if token[0] in ('"', "'"):
        return True
    if _NUMBER_RE.match(token):
        return True
    return bool(_WORD_RE.fullmatch(token))


def _in_operand_position(
    raw_tokens: list[str], index: int, previous_output: str | None = None
) -> bool:
    """True when a ``(`` at ``index`` can begin a cast, not a call/group."""
    if previous_output == "CAST":
        # A cast consumes an operand, so another cast may follow it.
        return True
    if index == 0:
        return True
    previous = raw_tokens[index - 1]
    lowered = previous.lower()
    if lowered == "sizeof":
        return False
    if previous[0] in ('"', "'") or _NUMBER_RE.match(previous):
        return False
    if previous in (")", "]"):
        return False
    if _WORD_RE.fullmatch(previous):
        return lowered in _STATEMENT_WORDS
    return True


def _cast_end(
    raw_tokens: list[str], index: int, previous_output: str | None = None
) -> int | None:
    """Index after a cast at ``index``, or ``None`` when it is not a cast."""
    depth = 0
    close = -1
    for position in range(index, len(raw_tokens)):
        token = raw_tokens[position]
        if token == "(":
            depth += 1
        elif token == ")":
            depth -= 1
            if depth == 0:
                close = position
                break
    if close < 0 or close + 1 >= len(raw_tokens):
        return None
    if not _is_cast_type(raw_tokens[index + 1 : close]):
        return None
    if not _in_operand_position(raw_tokens, index, previous_output):
        return None
    if not _starts_operand(raw_tokens[close + 1]):
        return None
    return close + 1


def _normalize_identifiers(raw_tokens: list[str]) -> list[str]:
    result: list[str] = []
    index = 0
    while index < len(raw_tokens):
        token = raw_tokens[index]
        if token == "(":
            cast_end = _cast_end(
                raw_tokens, index, result[-1] if result else None
            )
            if cast_end is not None:
                result.append("CAST")
                index = cast_end
                continue

        storage = _storage(token)
        if storage is not None:
            result.append(storage)
            # A stack slot is a storage class, not an offset: ``[ebp-8]`` and
            # ``[esp+0x10]`` become the same slot.
            if (
                storage == "STACK"
                and index + 2 < len(raw_tokens)
                and raw_tokens[index + 1] in ("+", "-")
                and _NUMBER_RE.match(raw_tokens[index + 2])
            ):
                index += 3
                continue
            index += 1
            continue

        if _ADDRESS_RE.match(token):
            result.append("ADDR")
        elif _HELPER_RE.match(token):
            result.append("FUNC")
        elif _LOCAL_RE.match(token):
            result.append("VAR")
        elif _ARGUMENT_RE.match(token):
            result.append("ARG")
        else:
            result.append(token)
        index += 1
    return result


def normalize_pseudocode(text: str) -> list[str]:
    """Return the canonical token sequence for one decompiler body."""
    raw_tokens: list[str] = []
    for line in _scan_lines(text):
        if not line.strip() or _is_declaration(line):
            continue
        raw_tokens.extend(_TOKEN_RE.findall(line))
    return _normalize_identifiers(raw_tokens)


def pseudo_equal(ref_text: str, our_text: str) -> bool:
    """True when two pseudocode bodies have the same canonical token sequence."""
    return normalize_pseudocode(ref_text) == normalize_pseudocode(our_text)
