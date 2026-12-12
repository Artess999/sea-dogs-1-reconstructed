"""Diagnostic comparison of the recovered DMC originals with the 2019 fan patch.

The recovered images in ``ref/dmc-original`` are the acceptance reference for
ENGINE, LOCATION, XINTERFACE and SOUNDSERVICE.  The 2019 fan-patch files are a
separate rebuild and are used here only as a differential witness: this tool
counts instruction pairs that are identical, equal after masking absolute
addresses, and genuinely different, and writes a Markdown report.

Decoding and the address-field model come from ``funcmatch``: ``disasm`` is the
capstone-backed decoder and ``masks.relocations`` supplies the base-relocation
field locations.  Instruction streams are paired by RVA, not by index, so a
divergence is reported and the streams resynchronize at the next common
address instead of silently truncating the comparison.
"""

from __future__ import annotations

import argparse
import datetime
import hashlib
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import compare  # noqa: E402

from funcmatch import disasm, masks  # noqa: E402
from funcmatch.errors import DecodeError, SetupError  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
REPORT = ROOT / "reports" / "dmc-original-vs-patch2019.md"

_IMAGE_SCN_MEM_EXECUTE = 0x20000000
_MAX_DIFFERENCES = 20

_INTERPRETATION = {
    "address-data": (
        "address payload: every differing byte is an absolute-address field, "
        "so the difference is a base/section-layout artifact"
    ),
    # One-sided address artifacts are never rendered through
    # ``_difference_table`` (they are counted and listed by RVA only), so they
    # deliberately have no entry here.
    "equivalent-encoding": (
        "equivalent encoding: `sub r, imm` and `add r, -imm` compute the same "
        "register value, so this is a rebuild encoding difference"
    ),
    "stream-desync": (
        "stream desync: the next instruction does not align; the region is a "
        "one-sided block (layout artifact or candidate patch change)"
    ),
    "isolated": (
        "isolated: the streams realign at the next instruction; candidate real "
        "patch change"
    ),
}

#: The four recovered originals and their 2019 counterparts.  The load bases
#: are read from each PE header by ``main``; they are not duplicated here.
MODULES = (
    {
        "module": "ENGINE",
        "recovered": ROOT / "ref" / "dmc-original" / "ENGINE.exe",
        "patch": ROOT / "ref" / "ENGINE.EXE",
    },
    {
        "module": "LOCATION",
        "recovered": ROOT / "ref" / "dmc-original" / "Modules" / "LOCATION.dll",
        "patch": ROOT / "ref" / "Modules" / "LOCATION.DLL",
    },
    {
        "module": "SOUNDSERVICE",
        "recovered": ROOT / "ref" / "dmc-original" / "Modules" / "SOUNDSERVICE.dll",
        "patch": ROOT / "ref" / "Modules" / "SOUNDSERVICE.DLL",
    },
    {
        "module": "XINTERFACE",
        "recovered": ROOT / "ref" / "dmc-original" / "Modules" / "XINTERFACE.dll",
        "patch": ROOT / "ref" / "Modules" / "XINTERFACE.dll",
    },
)


def _sha256(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open("rb") as handle:
        for block in iter(lambda: handle.read(1024 * 1024), b""):
            digest.update(block)
    return digest.hexdigest()


def _header_base(path: Path) -> int:
    """Read the image base carried by the PE header itself.

    The recovered analysis copies are normalised with their verified load
    bases, so the header is the single source of truth; no base is hardcoded
    in the module registry.
    """
    return compare.load_image(path).image_base


def _executable_sections(image: compare.Image) -> list[compare.Section]:
    sections = [
        section
        for raw, section in zip(image.pe.sections, image.sections)
        if raw.Characteristics & _IMAGE_SCN_MEM_EXECUTE
    ]
    if not sections:
        raise SetupError(f"{image.path}: no executable section")
    return sections


def _image_span(image: compare.Image, base: int) -> tuple[int, int]:
    """``[base, base + SizeOfImage)`` from the PE optional header."""
    return base, base + image.pe.OPTIONAL_HEADER.SizeOfImage


def _decode_section(
    image: compare.Image, section: compare.Section, base: int
) -> tuple[list[disasm.Insn], list[list[int]], int]:
    """Decode one section, skipping undecodable bytes one at a time.

    ``decode_body`` stops at the first byte it cannot decode; the prefix is
    decoded again, the offending byte is recorded as a gap and the sweep
    resumes on the next byte.  Nothing is dropped silently.
    """
    data = image.data[section.raw_off:section.raw_off + section.raw_size]
    start = base + section.va
    insns: list[disasm.Insn] = []
    gaps: list[list[int]] = []
    skipped = 0
    cursor = 0

    while cursor < len(data):
        chunk = data[cursor:]
        try:
            insns.extend(disasm.decode_body(chunk, start + cursor))
        except DecodeError as error:
            offset = error.args[0] if error.args else 0
            if offset > 0:
                insns.extend(disasm.decode_body(chunk[:offset], start + cursor))
            gap_start = start + cursor + offset
            if gaps and gaps[-1][1] == gap_start:
                gaps[-1][1] = gap_start + 1
            else:
                gaps.append([gap_start, gap_start + 1])
            skipped += 1
            cursor += offset + 1
            continue
        break

    return insns, gaps, skipped


def _bytes_in_range(image: compare.Image, start: int, end: int) -> bytes:
    """Bytes at RVAs ``[start, end)``, zero-filled where no section is backed."""
    out = bytearray()
    position = start
    for section in image.sections:
        section_end = section.va + max(section.vsize, section.raw_size)
        low = max(start, section.va)
        high = min(end, section_end)
        if high <= low:
            continue
        if low > position:
            out.extend(b"\x00" * (low - position))
        offset = section.raw_off + (low - section.va)
        out.extend(image.data[offset:offset + (high - low)])
        position = high
    if position < end:
        out.extend(b"\x00" * (end - position))
    return bytes(out)


def _hex(data: bytes) -> str:
    return " ".join(f"{byte:02x}" for byte in data)


def _text(insn: disasm.Insn) -> str:
    return f"{insn.mnemonic} {insn.op_str}".strip()


def _is_relative_branch(mnemonic: str) -> bool:
    """True for instructions whose immediate operand is a relative target.

    A different relative target is a real difference even when the target is
    inside the image; only base-relocated absolute fields may be masked.
    """
    return (
        mnemonic == "call"
        or mnemonic.startswith("j")
        or mnemonic.startswith("loop")
    )


def _payload_rvas(
    insn: disasm.Insn,
    insn_rva: int,
    span: tuple[int, int],
    reloc_rvas: set[int],
) -> set[int]:
    """RVAs of bytes that hold absolute-address payload on one side.

    A field qualifies when a 4-byte immediate/displacement operand points into
    **that image's** span, or when the byte lies inside a 4-byte HIGHLOW
    relocation field of **that same image**.  Relative branch immediates are
    excluded.
    """
    low, high = span
    result: set[int] = set()

    for operand in insn.operands:
        if operand.kind == "imm":
            width = operand.imm_size
            position = operand.imm_offset
            if _is_relative_branch(insn.mnemonic):
                continue
        elif operand.kind == "mem":
            width = operand.disp_size
            position = operand.disp_offset
        else:
            continue
        if width != 4 or operand.value is None:
            continue
        if low <= operand.value < high:
            start = insn_rva + position
            result.update(range(start, start + width))

    for position in range(len(insn.bytes)):
        rva = insn_rva + position
        if _relocation_covers(rva, reloc_rvas):
            result.add(rva)

    return result


def _relocation_covers(rva: int, reloc_rvas: set[int]) -> bool:
    """True when ``rva`` lies inside a 4-byte HIGHLOW relocation field."""
    return any((rva - delta) in reloc_rvas for delta in range(4))


def _differing_offsets(left: bytes, right: bytes) -> list[int]:
    width = max(len(left), len(right))
    return [
        index
        for index in range(width)
        if (left[index] if index < len(left) else None)
        != (right[index] if index < len(right) else None)
    ]


def _classify(
    left: disasm.Insn,
    right: disasm.Insn,
    left_rva: int,
    *,
    recovered_span: tuple[int, int],
    patch_span: tuple[int, int],
    recovered_relocs: set[int],
    patch_relocs: set[int],
) -> tuple[str, str]:
    """Return ``(count_kind, interpretation)`` for one aligned pair.

    ``count_kind`` is ``matched``, ``masked`` or ``differing``.  The
    interpretation is filled for differing pairs only.

    Evidence is kept per side: the recovered instruction is masked only by
    recovered evidence (its operand inside the recovered span, or a recovered
    relocation at the field), and the patch instruction only by patch evidence.
    Unioning evidence would let the patch hide a real recovered-side difference.

    A pair whose differing bytes are address payload on **every** side that has
    the byte is ``masked`` (when shape and size agree) or ``address-data``.
    A pair proved address payload on only one side is ``address-data-onesided``:
    it is a comparison artifact (data decoded as code, or a one-sided
    relocation/base reference), never a candidate real change.
    """
    if left.bytes == right.bytes:
        return "matched", ""

    left_payload = _payload_rvas(
        left, left_rva, recovered_span, recovered_relocs
    )
    right_payload = _payload_rvas(
        right, left_rva, patch_span, patch_relocs
    )

    differing = _differing_offsets(left.bytes, right.bytes)
    left_length = len(left.bytes)
    right_length = len(right.bytes)

    strict = bool(differing) and all(
        (index >= left_length or (left_rva + index) in left_payload)
        and (index >= right_length or (left_rva + index) in right_payload)
        for index in differing
    )
    if (
        strict
        and left_length == right_length
        and disasm.instruction_shape(left) == disasm.instruction_shape(right)
    ):
        return "masked", ""
    if strict:
        return "differing", "address-data"

    one_sided = bool(differing) and all(
        (index < left_length and (left_rva + index) in left_payload)
        or (index < right_length and (left_rva + index) in right_payload)
        or _relocation_covers(left_rva + index, recovered_relocs)
        or _relocation_covers(left_rva + index, patch_relocs)
        for index in differing
    )
    if one_sided:
        return "differing", "address-data-onesided"
    return "differing", ""


def _resyncs_after(
    left: list[tuple[int, disasm.Insn]],
    right: list[tuple[int, disasm.Insn]],
    left_index: int,
    right_index: int,
) -> bool:
    """True when the next merge step is one-sided (the streams desynced)."""
    left_next = left_index + 1
    right_next = right_index + 1
    if left_next >= len(left) or right_next >= len(right):
        return (left_next < len(left)) != (right_next < len(right))
    return left[left_next][0] != right[right_next][0]


def _isolated(kinds: list[str], index: int, radius: int = 4) -> bool:
    """True when a differing pair sits in an otherwise matching run.

    A single difference inside a long matched run is a candidate real change;
    a difference surrounded by other differences is part of a desynchronized
    or data-decoded region.  At least three quarters of the surrounding pairs
    must be matched/masked.
    """
    window = kinds[max(0, index - radius):index] + kinds[
        index + 1:index + 1 + radius
    ]
    if not window:
        return True
    non_differing = sum(1 for kind in window if kind != "differing")
    return non_differing * 4 >= len(window) * 3


def _signed(value: int | None) -> int | None:
    if value is None:
        return None
    if value > 0x7FFFFFFF:
        return value - 0x100000000
    return value


def _is_negated_add(left: disasm.Insn, right: disasm.Insn) -> bool:
    """True for ``sub r, imm`` against ``add r, -imm`` (same register)."""
    if left.mnemonic == "sub" and right.mnemonic == "add":
        subtract, add = left, right
    elif left.mnemonic == "add" and right.mnemonic == "sub":
        subtract, add = right, left
    else:
        return False
    if len(subtract.operands) != 2 or len(add.operands) != 2:
        return False
    if subtract.operands[1].kind != "imm" or add.operands[1].kind != "imm":
        return False
    subtract_parts = [part.strip() for part in subtract.op_str.split(",")]
    add_parts = [part.strip() for part in add.op_str.split(",")]
    if (
        len(subtract_parts) != 2
        or len(add_parts) != 2
        or subtract_parts[0] != add_parts[0]
    ):
        return False
    subtract_value = _signed(subtract.operands[1].value)
    add_value = _signed(add.operands[1].value)
    if subtract_value is None or add_value is None:
        return False
    return subtract_value == -add_value


def _difference(
    rva: int, left: disasm.Insn, right: disasm.Insn, interpretation: str
) -> dict:
    return {
        "rva": rva,
        "recovered_bytes": _hex(left.bytes),
        "patch_bytes": _hex(right.bytes),
        "recovered_text": _text(left),
        "patch_text": _text(right),
        "recovered_size": len(left.bytes),
        "patch_size": len(right.bytes),
        "interpretation": interpretation,
    }


def compare_modules(
    recovered_pe: Path,
    patch_pe: Path,
    *,
    recovered_base: int,
    patch_base: int,
) -> dict:
    """Compare the executable code of one recovered original and its patch.

    See the module docstring for the method.  ``recovered_base`` and
    ``patch_base`` are the load bases used to resolve absolute operands; the
    PE header bases are reported separately.
    """
    recovered = compare.load_image(recovered_pe)
    patch = compare.load_image(patch_pe)

    recovered_code = _executable_sections(recovered)
    patch_code = _executable_sections(patch)

    recovered_insns: list[disasm.Insn] = []
    recovered_gaps: list[list[int]] = []
    recovered_skipped = 0
    for section in recovered_code:
        insns, gaps, skipped = _decode_section(recovered, section, recovered_base)
        recovered_insns.extend(insns)
        recovered_gaps.extend(gaps)
        recovered_skipped += skipped

    patch_insns: list[disasm.Insn] = []
    patch_gaps: list[list[int]] = []
    patch_skipped = 0
    for section in patch_code:
        insns, gaps, skipped = _decode_section(patch, section, patch_base)
        patch_insns.extend(insns)
        patch_gaps.extend(gaps)
        patch_skipped += skipped

    recovered_gaps = [
        [start - recovered_base, end - recovered_base]
        for start, end in recovered_gaps
    ]
    patch_gaps = [
        [start - patch_base, end - patch_base] for start, end in patch_gaps
    ]

    recovered_start = min(section.va for section in recovered_code)
    recovered_end = max(
        section.va + section.raw_size for section in recovered_code
    )
    patch_start = min(section.va for section in patch_code)
    patch_end = max(section.va + section.raw_size for section in patch_code)
    overlap_start = max(recovered_start, patch_start)
    overlap_end = min(recovered_end, patch_end)
    if overlap_end <= overlap_start:
        raise SetupError(
            f"{recovered_pe} and {patch_pe}: executable sections do not overlap"
        )

    def rva_pairs(insns: list[disasm.Insn], base: int):
        pairs = sorted(
            (insn.addr - base, insn) for insn in insns
        )
        return [
            (rva, insn)
            for rva, insn in pairs
            if overlap_start <= rva < overlap_end
        ]

    left = rva_pairs(recovered_insns, recovered_base)
    right = rva_pairs(patch_insns, patch_base)

    recovered_span = _image_span(recovered, recovered_base)
    patch_span = _image_span(patch, patch_base)
    masks.reset_relocation_warnings()
    recovered_relocs = masks.relocations(recovered)
    patch_relocs = masks.relocations(patch)
    relocation_warnings = list(masks.RELOCATION_WARNINGS)
    recovered_reloc_rvas = {
        location - recovered.image_base for location in recovered_relocs
    }
    patch_reloc_rvas = {
        location - patch.image_base for location in patch_relocs
    }

    matched = masked = differing = missing = 0
    kinds: list[str] = []
    differing_pairs: list[dict] = []

    i = j = 0
    while i < len(left) and j < len(right):
        left_rva, left_insn = left[i]
        right_rva, right_insn = right[j]
        if left_rva != right_rva:
            missing += 1
            if left_rva < right_rva:
                i += 1
            else:
                j += 1
            continue

        kind, interpretation = _classify(
            left_insn,
            right_insn,
            left_rva,
            recovered_span=recovered_span,
            patch_span=patch_span,
            recovered_relocs=recovered_reloc_rvas,
            patch_relocs=patch_reloc_rvas,
        )
        kinds.append(kind)
        if kind == "matched":
            matched += 1
        elif kind == "masked":
            masked += 1
        else:
            differing += 1
            differing_pairs.append(
                {
                    "kind_index": len(kinds) - 1,
                    "rva": left_rva,
                    "left": left_insn,
                    "right": right_insn,
                    "classification": interpretation,
                    "desync": _resyncs_after(left, right, i, j),
                }
            )
        i += 1
        j += 1

    # One stream can end before the other inside the overlap (a shorter
    # decoded body, or undecodable/one-sided bytes at the tail).  Those
    # remaining instruction slots are one-sided too.
    missing += (len(left) - i) + (len(right) - j)

    first_differences: list[dict] = []
    address_artifacts: list[dict] = []
    address_artifact_count = 0
    address_onesided_artifacts: list[dict] = []
    address_onesided_count = 0
    equivalent_encodings: list[dict] = []
    equivalent_encoding_count = 0
    candidate_differences: list[dict] = []
    for pair in differing_pairs:
        classification = pair["classification"]
        if classification == "address-data":
            interpretation = "address-data"
        elif classification == "address-data-onesided":
            interpretation = "address-data-onesided"
        elif _is_negated_add(pair["left"], pair["right"]):
            interpretation = "equivalent-encoding"
        elif pair["desync"] or not _isolated(kinds, pair["kind_index"]):
            interpretation = "stream-desync"
        else:
            interpretation = "isolated"
        entry = _difference(
            pair["rva"], pair["left"], pair["right"], interpretation
        )
        if interpretation == "address-data":
            address_artifact_count += 1
            if len(address_artifacts) < 5:
                address_artifacts.append(entry)
            continue
        if interpretation == "address-data-onesided":
            address_onesided_count += 1
            if len(address_onesided_artifacts) < 5:
                address_onesided_artifacts.append(entry)
            continue
        if interpretation == "equivalent-encoding":
            equivalent_encoding_count += 1
            if len(equivalent_encodings) < 5:
                equivalent_encodings.append(entry)
            continue
        if len(first_differences) < _MAX_DIFFERENCES:
            first_differences.append(entry)
        if (
            interpretation == "isolated"
            and len(candidate_differences) < _MAX_DIFFERENCES
        ):
            candidate_differences.append(entry)

    total = matched + masked + differing
    overlap_size = overlap_end - overlap_start
    recovered_overlap = _bytes_in_range(
        recovered, overlap_start, overlap_end
    )
    patch_overlap = _bytes_in_range(patch, overlap_start, overlap_end)
    byte_identity = (
        sum(1 for a, b in zip(recovered_overlap, patch_overlap) if a == b)
        / overlap_size
        if overlap_size
        else 0.0
    )

    return {
        "module": recovered_pe.stem,
        "recovered": str(recovered_pe),
        "patch": str(patch_pe),
        "recovered_sha256": _sha256(recovered_pe),
        "patch_sha256": _sha256(patch_pe),
        "recovered_base": recovered_base,
        "patch_base": patch_base,
        "recovered_header_base": recovered.image_base,
        "patch_header_base": patch.image_base,
        "recovered_code": {
            "rva": recovered_start,
            "size": recovered_end - recovered_start,
            "virtual_size": sum(
                section.vsize for section in recovered_code
            ),
            "sections": [section.name for section in recovered_code],
        },
        "patch_code": {
            "rva": patch_start,
            "size": patch_end - patch_start,
            "virtual_size": sum(section.vsize for section in patch_code),
            "sections": [section.name for section in patch_code],
        },
        "overlap": {"rva": overlap_start, "size": overlap_size},
        "matched": matched,
        "masked": masked,
        "differing": differing,
        "missing": missing,
        "total": total,
        "identity": matched / total if total else 0.0,
        "equal_after_masking": (matched + masked) / total if total else 0.0,
        "byte_identity": byte_identity,
        "first_differences": first_differences,
        "address_artifacts": address_artifacts,
        "address_artifact_count": address_artifact_count,
        "address_onesided_artifacts": address_onesided_artifacts,
        "address_onesided_count": address_onesided_count,
        "equivalent_encodings": equivalent_encodings,
        "equivalent_encoding_count": equivalent_encoding_count,
        "candidate_differences": candidate_differences,
        "gaps": {
            "recovered": recovered_gaps,
            "patch": patch_gaps,
        },
        "relocation_entries": {
            "recovered": len(recovered_relocs),
            "patch": len(patch_relocs),
        },
        "relocation_warnings": relocation_warnings,
        "skipped_bytes": {
            "recovered": recovered_skipped,
            "patch": patch_skipped,
        },
    }


def _display_path(path: str) -> str:
    value = Path(path)
    try:
        return value.resolve().relative_to(ROOT).as_posix()
    except ValueError:
        return value.as_posix()


def _percent(value: float) -> str:
    return f"{100.0 * value:.2f}%"


def _escape(text: str) -> str:
    return text.replace("|", "\\|")


def _difference_table(entries: list[dict]) -> list[str]:
    lines = [
        "| RVA | Recovered bytes | Patch bytes | Recovered | Patch | Interpretation |",
        "| --- | --- | --- | --- | --- | --- |",
    ]
    for entry in entries:
        lines.append(
            "| `0x{rva:06X}` | `{recovered_bytes}` | `{patch_bytes}` | "
            "`{recovered_text}` | `{patch_text}` | {interpretation} |".format(
                rva=entry["rva"],
                recovered_bytes=_escape(entry["recovered_bytes"]),
                patch_bytes=_escape(entry["patch_bytes"]),
                recovered_text=_escape(entry["recovered_text"]),
                patch_text=_escape(entry["patch_text"]),
                interpretation=_INTERPRETATION[entry["interpretation"]],
            )
        )
    return lines


def render_report(results: list[dict], *, generated: datetime.date | None = None) -> str:
    """Render the Markdown report for the compared modules."""
    generated = generated or datetime.date.today()
    lines: list[str] = []
    lines.append(
        "# DMC recovered originals vs 2019 fan patch — diagnostic comparison"
    )
    lines.append("")
    lines.append(
        "> **Diagnostic witness only. This is not acceptance.** The recovered "
        "originals in `ref/dmc-original/` are the acceptance reference for "
        "ENGINE, LOCATION, XINTERFACE and SOUNDSERVICE. The 2019 fan-patch "
        "files (`ref/ENGINE.EXE`, `ref/Modules/*.DLL`) are a separate rebuild "
        "and appear here only as a differential witness. The patch is never "
        "the reference; no count in this report is an acceptance verdict."
    )
    lines.append("")
    lines.append(f"Generated: {generated.isoformat()}")
    lines.append("")

    lines.append("## What was compared")
    lines.append("")
    lines.append(
        "Both images are decoded with the `funcmatch.disasm` capstone-backed "
        "x86-32 decoder. For the recovered image, the executable `.sforce3` "
        "section at RVA `0x1000` is used (the analysis copies mark only that "
        "section executable). For the patch, every `IMAGE_SCN_MEM_EXECUTE` "
        "section is used. Instructions are paired by RVA; when the streams "
        "diverge the tool records a `missing` slot and realigns at the next "
        "RVA present in both streams rather than truncating the comparison."
    )
    lines.append("")
    lines.append("### Masking rules")
    lines.append("")
    lines.append(
        "- A 4-byte immediate or displacement operand is masked when its value "
        "lies inside **that image's own** VA span "
        "(`base .. base + OPTIONAL_HEADER.SizeOfImage`)."
    )
    lines.append(
        "- A byte is masked when its RVA lies inside a 4-byte HIGHLOW relocation "
        "field of **that same image**. Evidence is never borrowed from the other "
        "side: a relocation present on one side only does not mask the pair."
    )
    lines.append(
        "- Relocation tables are small, and the recovered entries sit in data "
        "sections outside the compared code overlap; per-module entry counts are "
        "listed below. The 2019 patch supplies the usable in-code table, applied "
        "only to patch bytes."
    )
    lines.append(
        "- Relative direct `call`/`jmp`/`jcc`/`loop` immediates are **not** "
        "masked: a different target RVA is a real difference. The same target "
        "RVA under a different load base encodes identically and counts as "
        "`matched`."
    )
    lines.append(
        "- Undecodable bytes are never skipped silently; every byte range is "
        "listed under the module's gaps."
    )
    lines.append("")
    lines.append("### Counting")
    lines.append("")
    lines.append(
        "- `matched`: byte-identical instruction pairs.\n"
        "- `masked`: equal shape and size, with every differing byte masked as "
        "absolute-address payload.\n"
        "- `differing`: everything else (opcode, register, non-address "
        "constant, relative target, or data decoded as an instruction).\n"
        "- `missing`: an instruction slot present on one side only, inside the "
        "overlap; the streams realign at the next common RVA.\n"
        "- `total = matched + masked + differing`, so `identity = matched / "
        "total`. `equal_after_masking = (matched + masked) / total`. Byte "
        "identity is the share of identical code bytes over the same overlap.\n"
        "- Three kinds of `differing` pair are not source differences: "
        "`address-data` (both sides prove the differing bytes are an absolute "
        "address), `address-data-onesided` (only one side proves it — the other "
        "side's value is outside its span and has no relocation), and "
        "`equivalent-encoding` (`sub r, N` against `add r, -N`). They are "
        "counted in `differing`, excluded from the first-difference and "
        "candidate tables, and reported separately."
    )
    lines.append("")

    lines.append("## Inputs")
    lines.append("")
    lines.append("| Module | Recovered | SHA-256 | Patch | SHA-256 |")
    lines.append("| --- | --- | --- | --- | --- |")
    for result in results:
        lines.append(
            "| {module} | `{recovered}` | `{recovered_sha}` | `{patch}` | "
            "`{patch_sha}` |".format(
                module=_escape(result["module"]),
                recovered=_display_path(result["recovered"]),
                recovered_sha=result["recovered_sha256"],
                patch=_display_path(result["patch"]),
                patch_sha=result["patch_sha256"],
            )
        )
    lines.append("")

    lines.append("## Summary")
    lines.append("")
    lines.append(
        "| Module | Recovered base | Patch base | Code (recovered) | "
        "Code (patch) | Overlap | Matched | Masked | Differing | Missing | "
        "Identity | Equal after masking | Byte identity |"
    )
    lines.append(
        "| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | "
        "--- | --- |"
    )
    for result in results:
        lines.append(
            "| {module} | `0x{recovered_base:08X}` | `0x{patch_base:08X}` | "
            "`0x{recovered_rva:04X}`/`0x{recovered_size:X}` | "
            "`0x{patch_rva:04X}`/`0x{patch_size:X}` | "
            "`0x{overlap_rva:04X}`/`0x{overlap_size:X}` | {matched} | "
            "{masked} | {differing} | {missing} | {identity} | "
            "{equal_after_masking} | {byte_identity} |".format(
                module=_escape(result["module"]),
                recovered_base=result["recovered_base"],
                patch_base=result["patch_base"],
                recovered_rva=result["recovered_code"]["rva"],
                recovered_size=result["recovered_code"]["size"],
                patch_rva=result["patch_code"]["rva"],
                patch_size=result["patch_code"]["size"],
                overlap_rva=result["overlap"]["rva"],
                overlap_size=result["overlap"]["size"],
                matched=result["matched"],
                masked=result["masked"],
                differing=result["differing"],
                missing=result["missing"],
                identity=_percent(result["identity"]),
                equal_after_masking=_percent(result["equal_after_masking"]),
                byte_identity=_percent(result["byte_identity"]),
            )
        )
    lines.append("")
    lines.append(
        "Identity is `matched / total`; equal after masking is "
        "`(matched + masked) / total`; byte identity is over the overlap. "
        "`missing` is outside `total`; see the counting rules above."
    )
    lines.append("")

    lines.append("## Differing-pair breakdown")
    lines.append("")
    lines.append(
        "| Module | Differing | Address-data (both sides) | "
        "Address-data (one side) | Equivalent encoding | Other differing |"
    )
    lines.append("| --- | --- | --- | --- | --- | --- |")
    for result in results:
        two_sided = result["address_artifact_count"]
        one_sided = result["address_onesided_count"]
        equivalent = result["equivalent_encoding_count"]
        other = result["differing"] - two_sided - one_sided - equivalent
        lines.append(
            "| {module} | {differing} | {two_sided} | {one_sided} | "
            "{equivalent} | {other} |".format(
                module=_escape(result["module"]),
                differing=result["differing"],
                two_sided=two_sided,
                one_sided=one_sided,
                equivalent=equivalent,
                other=other,
            )
        )
    lines.append("")
    lines.append(
        "The four counts add up to `differing`; only the last column contains "
        "candidates and stream-desync rows. One-sided address data is excluded "
        "because only one image proves the bytes are an address (patch "
        "relocation/base evidence, or a recovered value outside the compared "
        "span)."
    )
    lines.append("")

    for result in results:
        lines.append(
            "## {module}: `{recovered}` vs `{patch}`".format(
                module=result["module"],
                recovered=_display_path(result["recovered"]),
                patch=_display_path(result["patch"]),
            )
        )
        lines.append("")
        lines.append(
            "- Recovered code: {sections} RVA `0x{rva:04X}`, "
            "`0x{size:X}` raw bytes (`0x{virtual:X}` virtual); header base "
            "`0x{header:08X}`.".format(
                sections=", ".join(
                    f"`{name}`" for name in result["recovered_code"]["sections"]
                ),
                rva=result["recovered_code"]["rva"],
                size=result["recovered_code"]["size"],
                virtual=result["recovered_code"]["virtual_size"],
                header=result["recovered_header_base"],
            )
        )
        lines.append(
            "- Patch code: {sections} RVA `0x{rva:04X}`, `0x{size:X}` raw "
            "bytes (`0x{virtual:X}` virtual); header base `0x{header:08X}`.".format(
                sections=", ".join(
                    f"`{name}`" for name in result["patch_code"]["sections"]
                ),
                rva=result["patch_code"]["rva"],
                size=result["patch_code"]["size"],
                virtual=result["patch_code"]["virtual_size"],
                header=result["patch_header_base"],
            )
        )
        lines.append(
            "- Overlap: RVA `0x{rva:04X}`, `0x{size:X}` bytes.".format(
                rva=result["overlap"]["rva"], size=result["overlap"]["size"]
            )
        )
        lines.append(
            "- Account: {matched} + {masked} + {differing} = {total}; "
            "identity {identity}, equal after masking {equal}.".format(
                matched=result["matched"],
                masked=result["masked"],
                differing=result["differing"],
                total=result["total"],
                identity=_percent(result["identity"]),
                equal=_percent(result["equal_after_masking"]),
            )
        )
        lines.append(
            "- Undecodable bytes: recovered {recovered_skipped} byte(s) in "
            "{recovered_gaps} gap(s); patch {patch_skipped} byte(s) in "
            "{patch_gaps} gap(s).".format(
                recovered_skipped=result["skipped_bytes"]["recovered"],
                recovered_gaps=len(result["gaps"]["recovered"]),
                patch_skipped=result["skipped_bytes"]["patch"],
                patch_gaps=len(result["gaps"]["patch"]),
            )
        )
        for side in ("recovered", "patch"):
            gaps = result["gaps"][side]
            if gaps:
                shown = ", ".join(
                    f"`0x{start:06X}..0x{end:06X}`" for start, end in gaps[:8]
                )
                if len(gaps) > 8:
                    shown += f", … ({len(gaps) - 8} more)"
                lines.append(f"  - {side} gaps: {shown}")
        lines.append(
            "- Relocation entries: recovered {recovered}, patch {patch}.".format(
                recovered=result["relocation_entries"]["recovered"],
                patch=result["relocation_entries"]["patch"],
            )
        )
        warnings = result["relocation_warnings"]
        if warnings:
            lines.append(
                "- Relocation parser warnings ({count}):".format(
                    count=len(warnings)
                )
            )
            for warning in warnings[:10]:
                lines.append(f"  - {_escape(warning)}")
            if len(warnings) > 10:
                lines.append(f"  - … ({len(warnings) - 10} more)")
        else:
            lines.append("- Relocation parser warnings: none.")
        lines.append("")
        lines.append(
            "### First genuinely differing pairs "
            "(may mix `isolated` and `stream-desync` rows)"
        )
        lines.append("")
        if result["first_differences"]:
            lines.extend(_difference_table(result["first_differences"]))
            lines.append("")
            lines.append(
                "These are the first {shown} genuinely differing pairs of "
                "{total} (address-data, one-sided-address and equivalent-encoding "
                "artifacts excluded); the list is bounded. `stream-desync` rows "
                "are one-sided blocks that realign later; `isolated` rows are "
                "the candidate real changes.".format(
                    shown=len(result["first_differences"]),
                    total=result["differing"]
                    - result["address_artifact_count"]
                    - result["address_onesided_count"]
                    - result["equivalent_encoding_count"],
                )
            )
        else:
            lines.append(
                "No non-artifact differing instruction pairs in the overlap."
            )
        if result["address_artifacts"]:
            shown = ", ".join(
                f"`0x{entry['rva']:06X}`"
                for entry in result["address_artifacts"]
            )
            lines.append("")
            lines.append(
                "In addition, {count} differing pairs are address-data "
                "artifacts: both sides prove the differing bytes are an "
                "absolute address (usually a jump table or another data range "
                "of the code section). First RVAs: {shown}.".format(
                    count=result["address_artifact_count"], shown=shown
                )
            )
        if result["address_onesided_artifacts"]:
            shown = ", ".join(
                f"`0x{entry['rva']:06X}`"
                for entry in result["address_onesided_artifacts"]
            )
            count = result["address_onesided_count"]
            if count == 1:
                lead = "Another differing pair is a one-sided-address artifact"
            else:
                lead = (
                    f"Another {count} differing pairs are "
                    "one-sided-address artifacts"
                )
            lines.append("")
            lines.append(
                "{lead}: only one image proves the differing bytes are an "
                "address (patch relocation/base evidence, or a recovered value "
                "outside the compared span), so they are not masked and are not "
                "candidates. First RVAs: {shown}.".format(
                    lead=lead, shown=shown
                )
            )
        if result["equivalent_encodings"]:
            shown = ", ".join(
                f"`0x{entry['rva']:06X}`"
                for entry in result["equivalent_encodings"]
            )
            count = result["equivalent_encoding_count"]
            if count == 1:
                lead = "Another differing pair is an equivalent encoding"
            else:
                lead = f"Another {count} differing pairs are equivalent encodings"
            lines.append("")
            lines.append(
                "{lead} (`sub r, N` against `add r, -N`, the same register "
                "value): a rebuild encoding difference, not a source change. "
                "First RVAs: {shown}.".format(lead=lead, shown=shown)
            )
        lines.append("")

    lines.append("## Candidate real patch changes — documented, not adopted")
    lines.append("")
    lines.append(
        "The rows below are isolated differences: the two streams realign at "
        "the next instruction and at least three quarters of the surrounding "
        "instruction pairs are matched/masked. They are candidates for the fan "
        "patch's own source changes, or for artifacts of the recovered dump, "
        "and they need manual review. A different relative call target can also "
        "mean that the callee moved without changing semantics: repeated "
        "targets with one constant delta are one layout observation, not many "
        "independent edits, and `int3` against an epilogue instruction is "
        "usually a function-boundary difference. Masking evidence is kept per "
        "side, so a pair proved an address on only one side is reported as a "
        "one-sided-address artifact instead of a candidate. They are documented "
        "here only. The recovered originals remain the reference; the 2019 "
        "patch is never the reference and nothing here is an acceptance claim."
    )
    lines.append("")
    any_candidates = False
    for result in results:
        if not result["candidate_differences"]:
            continue
        any_candidates = True
        lines.append(f"### {result['module']}")
        lines.append("")
        lines.extend(_difference_table(result["candidate_differences"]))
        lines.append("")
    if not any_candidates:
        lines.append(
            "No isolated candidate changes were found; every differing pair is "
            "an address-data, one-sided-address or stream-desync artifact of the "
            "comparison."
        )
        lines.append("")

    lines.append("---")
    lines.append("")
    lines.append(
        "**End of diagnostic witness.** Acceptance remains the function-level "
        "gate against the recovered originals; the 2019 patch does not "
        "participate in any acceptance verdict."
    )
    lines.append("")
    return "\n".join(lines)


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(
        description=(
            "Diagnostic comparison of the recovered DMC originals with the "
            "2019 fan patch. This never produces an acceptance verdict."
        )
    )
    parser.add_argument(
        "--out",
        type=Path,
        default=REPORT,
        help=f"report path (default: {REPORT})",
    )
    args = parser.parse_args(argv)

    results: list[dict] = []
    for entry in MODULES:
        recovered = Path(entry["recovered"])
        patch = Path(entry["patch"])
        if not recovered.is_file() or not patch.is_file():
            print(
                f"skip {entry['module']}: missing "
                f"{recovered if not recovered.is_file() else patch}",
                file=sys.stderr,
            )
            continue
        results.append(
            {
                **compare_modules(
                    recovered,
                    patch,
                    recovered_base=_header_base(recovered),
                    patch_base=_header_base(patch),
                ),
                "module": entry["module"],
            }
        )

    if not results:
        print("no module inputs found", file=sys.stderr)
        return 1

    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text(render_report(results), encoding="utf-8")

    for result in results:
        print(
            f"{result['module']:<14} matched={result['matched']:<7} "
            f"masked={result['masked']:<6} differing={result['differing']:<5} "
            f"missing={result['missing']:<6} "
            f"identity={_percent(result['identity'])}"
        )
    print(f"wrote {args.out}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
