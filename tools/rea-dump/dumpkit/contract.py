"""Write the published contract files from raw analyser output."""

from __future__ import annotations

import json
import re
from pathlib import Path

from .raw import RawFunction

PSEUDO_NOTICE = "// pseudocode: provider-specific; not original source"

_SOURCE_RE = re.compile(
    r'"([^"\r\n]*\.(?:cpp|cc|cxx|c|hpp|h|inl))"', re.IGNORECASE
)
_NUMBER_RE = re.compile(
    r"(?<![A-Za-z0-9_])(0x[0-9a-fA-F]+|[0-9a-fA-F]+h|\d+)(?![A-Za-z0-9_])"
)


def _source_stem(path: str) -> str:
    """Return the lower-case basename without extension."""
    name = re.split(r"[\\/]", path)[-1]
    return name.rsplit(".", 1)[0].lower()


def source_stems_from_text(text: str) -> list[str]:
    """Return the sorted source stems referenced by quoted paths in *text*."""
    return sorted(
        {
            _source_stem(match.group(1))
            for match in _SOURCE_RE.finditer(text or "")
        }
    )


def source_stems(fn: RawFunction) -> list[str]:
    """Return the sorted source stems referenced by quoted paths in *fn*."""
    return source_stems_from_text(
        "\n".join(insn.comment for insn in fn.insns if insn.comment)
    )


def _parse_line(text: str) -> int | None:
    """Return the last numeric operand in *text* as a line hint, or ``None``."""
    matches = _NUMBER_RE.findall(text or "")
    if not matches:
        return None
    value = matches[-1]
    try:
        if value.lower().startswith("0x"):
            number = int(value, 16)
        elif value.lower().endswith("h"):
            number = int(value[:-1], 16)
        else:
            number = int(value, 10)
    except ValueError:
        return None
    if 1 <= number <= 0xFFFF:
        return number
    return None


def assert_line_hints(fn: RawFunction) -> list[dict]:
    """Best-effort ``file``/``line`` pairs from ``Assert``/``_FL`` sequences.

    The listing puts a source path in a comment and the line number in the
    next one or two instructions (``push 7Eh`` or ``mov [...], 0ADh``). This
    is navigation, not authority: an unrecognised pattern yields no hint.
    """
    hints: list[dict] = []
    for index, insn in enumerate(fn.insns):
        if not insn.comment or not _SOURCE_RE.search(insn.comment):
            continue
        for following in fn.insns[index + 1:index + 3]:
            if following.comment and _SOURCE_RE.search(following.comment):
                break
            if (following.text or "").strip().lower().startswith("call"):
                break
            line = _parse_line(following.text)
            if line is not None:
                hints.append(
                    {
                        "file": insn.comment,
                        "line": line,
                        "address": hex_addr(following.ea),
                    }
                )
                break
    return hints


def lines_document(
    fns: list[RawFunction], *, binary: str, sha256: str, provider: str
) -> dict:
    """Collect every assert-line hint into one module document."""
    hints: list[dict] = []
    for fn in sorted(fns, key=lambda item: item.addr):
        for hint in assert_line_hints(fn):
            hints.append({"function": hex_addr(fn.addr), **hint})
    return {
        "version": 1,
        "binary": binary,
        "sha256": sha256,
        "provider": provider,
        "hints": hints,
    }


def hex_addr(ea: int) -> str:
    """Lowercase ``0x`` hex address used in JSON and assembly line prefixes."""
    return f"0x{ea:x}"


def asm_filename(ea: int) -> str:
    """Uppercase hex filename without ``0x``, as ``order.py`` opens it."""
    return f"{ea:X}.asm"


def pseudo_filename(ea: int) -> str:
    """Uppercase hex filename without ``0x``."""
    return f"{ea:X}.c"


def _header(fn: RawFunction, analyser: str) -> list[str]:
    return [
        f"// provider: {analyser}",
        f"// name: {fn.name}",
        f"// address: 0x{fn.addr:X}",
        f"// size: {fn.size}",
    ]


def asm_text(fn: RawFunction, provider: str, analyser: str) -> str:
    """Render one function as the published ``asm/<ADDR>.asm`` text.

    ``provider`` is the provider id (``ida``/``ghidra``); the header also
    records the human-readable ``analyser`` name. A blank line separates the
    header from the instruction listing.
    """
    lines = [*_header(fn, analyser), ""]
    for insn in fn.insns:
        line = f"{hex_addr(insn.ea)}: {insn.text}"
        if insn.comment:
            line += f" ; {insn.comment}"
        lines.append(line)
    return "\n".join(lines) + "\n\n"


def pseudo_text(fn: RawFunction, provider: str, analyser: str) -> str:
    """Render one function as the published ``pseudocode/functions/*.c`` text."""
    lines = [
        f"// rea-dump {provider}",
        f"// name: {fn.name}",
        f"// address: 0x{fn.addr:X}",
        f"// size: {fn.size}",
        f"// provider: {analyser}",
        PSEUDO_NOTICE,
        "",
    ]
    body = fn.pseudocode or ""
    text = "\n".join(lines) + "\n" + body
    if body and not text.endswith("\n"):
        text += "\n"
    return text


def procedures_document(fns: list[RawFunction]) -> list[dict]:
    """Build ``procedures.json``: body functions sorted by address.

    ``files`` is added only when the listing references a source path, so the
    legacy three-key shape remains for functions without one.
    """
    document: list[dict] = []
    for fn in sorted(fns, key=lambda item: item.addr):
        entry = {"addr": hex_addr(fn.addr), "size": fn.size, "name": fn.name}
        files = source_stems(fn)
        if files:
            entry["files"] = files
        document.append(entry)
    return document


def xrefs_document(
    fns: list[RawFunction], *, binary: str, sha256: str, provider: str
) -> dict:
    """Build ``xrefs.json``: callers, callees, strings and data references."""
    functions: list[dict] = []
    for fn in sorted(fns, key=lambda item: item.addr):
        strings = sorted(
            {
                (int(item["address"]), str(item["value"]))
                for item in fn.strings
            }
        )
        functions.append(
            {
                "address": hex_addr(fn.addr),
                "callers": [
                    hex_addr(address) for address in sorted(set(fn.callers))
                ],
                "callees": [
                    hex_addr(address) for address in sorted(set(fn.callees))
                ],
                "strings": [
                    {"address": hex_addr(address), "value": value}
                    for address, value in strings
                ],
                "data": [
                    hex_addr(address) for address in sorted(set(fn.data_refs))
                ],
            }
        )
    return {
        "version": 1,
        "binary": binary,
        "sha256": sha256,
        "provider": provider,
        "functions": functions,
    }


def write_json(path: Path, value) -> None:
    """Write UTF-8 JSON without BOM or ``\\u`` escaping."""
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("w", encoding="utf-8", newline="\n") as handle:
        json.dump(value, handle, ensure_ascii=False, indent=2)
        handle.write("\n")
