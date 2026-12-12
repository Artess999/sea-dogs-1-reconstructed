"""Нормализованное сравнение PE-файлов и метрика совпадения.

score = доля совпавших байт по всем секциям после нормализации метаданных.
"""

from __future__ import annotations

import argparse
import csv
import json
import struct
from dataclasses import dataclass, field
from difflib import SequenceMatcher
from pathlib import Path

import pefile

from symbols import Symbol, find_symbol, load_maps

DEBUG_ENTRY = 28
CODEVIEW = 2
RSDS = b"RSDS"


@dataclass
class Section:
    name: str
    va: int
    vsize: int
    raw_off: int
    raw_size: int


@dataclass
class Image:
    path: Path
    data: bytes
    sections: list[Section]
    image_base: int
    ts_offset: int
    checksum_offset: int
    debug_dir: tuple[int, int]
    export_dir: tuple[int, int]
    pe: object | None = None
    pdb: tuple[str, ...] = field(default_factory=tuple)


@dataclass
class Rules:
    ignore: dict

    @classmethod
    def load(cls, path: Path) -> "Rules":
        return cls(json.loads(path.read_text(encoding="utf-8"))["ignore"])

    def on(self, key: str) -> bool:
        return bool(self.ignore.get(key))


@dataclass
class ModuleReport:
    module: str
    verdict: str
    score: float
    text_pct: float
    rdata_pct: float
    data_pct: float
    ref_size: int
    our_size: int
    first_diff: int | None
    diff_bytes: int
    diff_ranges: list[tuple[int, int]]
    pdb_ref: str
    pdb_our: str
    pdb_match: bool
    # Заголовок PE (COFF + optional + таблица секций) в score не входит, но
    # сравнивается отдельно: header_diff — число различающихся байт после
    # нормализации TimeDateStamp/CheckSum. Rich header — отдельный статус.
    header_diff: int = 0
    header_len_diff: int = 0
    # Имена полей PE-заголовка, в которых есть различающиеся байты: гейт
    # сверяет их с accepted.json, чтобы допуск был привязан к конкретному полю,
    # а не к «любому одному байту заголовка».
    header_diff_fields: list[str] = field(default_factory=list)
    rich: str = ""
    symbols_untouched: int = 0
    symbols_touched: int = 0
    annotations: list[str] = field(default_factory=list)
    text_va: int = 0
    text_raw_off: int = 0
    missing: bool = False
    extra: bool = False

    def row(self) -> dict:
        compared = not (self.missing or self.extra)
        return {
            "module": self.module,
            "verdict": self.verdict,
            "score": round(self.score, 4) if compared else "",
            "text_pct": round(self.text_pct, 4) if compared else "",
            "rdata_pct": round(self.rdata_pct, 4) if compared else "",
            "data_pct": round(self.data_pct, 4) if compared else "",
            "ref_size": self.ref_size,
            "our_size": self.our_size,
            "first_diff": "" if self.first_diff is None else f"0x{self.first_diff:x}",
            "diff_bytes": self.diff_bytes,
            "header_diff": self.header_diff,
            "header_len_diff": self.header_len_diff,
            "header_fields": ";".join(self.header_diff_fields),
            "rich": self.rich,
            "pdb_match": int(self.pdb_match),
            "symbols_untouched": self.symbols_untouched,
            "symbols_touched": self.symbols_touched,
        }


def load_image(path: Path) -> Image:
    data = path.read_bytes()
    pe = pefile.PE(data=data, fast_load=False)
    sections = [
        Section(
            s.Name.rstrip(b"\x00").decode("latin-1"),
            s.VirtualAddress,
            s.Misc_VirtualSize,
            s.PointerToRawData,
            s.SizeOfRawData,
        )
        for s in pe.sections
    ]
    debug = pe.OPTIONAL_HEADER.DATA_DIRECTORY[
        pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_DEBUG"]
    ]
    export = pe.OPTIONAL_HEADER.DATA_DIRECTORY[
        pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_EXPORT"]
    ]
    image = Image(
        path=path,
        data=data,
        sections=sections,
        image_base=pe.OPTIONAL_HEADER.ImageBase,
        ts_offset=pe.DOS_HEADER.e_lfanew + 8,
        checksum_offset=pe.DOS_HEADER.e_lfanew + 24 + 64,
        debug_dir=(debug.VirtualAddress, debug.Size),
        export_dir=(export.VirtualAddress, export.Size),
        pe=pe,
    )
    image.pdb = _pdb_paths(image)
    return image


def _rva_to_offset(image: Image, rva: int) -> int | None:
    for section in image.sections:
        if section.va <= rva < section.va + max(section.vsize, section.raw_size):
            return section.raw_off + (rva - section.va)
    return None


def _debug_entries(image: Image) -> list[tuple[int, int, int, int]]:
    """(offset записи, timestamp, type, pointer_to_raw_data)."""
    rva, size = image.debug_dir
    if not rva or not size:
        return []
    start = _rva_to_offset(image, rva)
    if start is None:
        return []
    entries = []
    for i in range(size // DEBUG_ENTRY):
        off = start + i * DEBUG_ENTRY
        stamp = struct.unpack_from("<I", image.data, off + 4)[0]
        typ = struct.unpack_from("<I", image.data, off + 12)[0]
        ptr = struct.unpack_from("<I", image.data, off + 24)[0]
        entries.append((off, stamp, typ, ptr))
    return entries

def _pdb_paths(image: Image) -> tuple[str, ...]:
    result = []
    for _off, _stamp, typ, ptr in _debug_entries(image):
        if typ != CODEVIEW or not ptr:
            continue
        if image.data[ptr:ptr + 4] != RSDS:
            continue
        end = image.data.find(b"\x00", ptr + 24)
        if end < 0:
            continue
        result.append(image.data[ptr + 24:end].decode("latin-1"))
    return tuple(result)


RICH_SIG = b"Rich"
DANS = 0x536E6144  # 'DanS' — начало Rich-заголовка после расшифровки


def _header_span(image: Image) -> tuple[int, int]:
    """(e_lfanew, конец таблицы секций) — границы PE-заголовка."""
    pe = image.data
    e = struct.unpack_from("<I", pe, 0x3C)[0]
    nsec = struct.unpack_from("<H", pe, e + 6)[0]
    opt = struct.unpack_from("<H", pe, e + 20)[0]
    return e, e + 24 + opt + nsec * 40


def header_bytes(image: Image) -> bytes:
    """Содержимое PE-заголовка без TimeDateStamp и CheckSum.

    Начинается с e_lfanew, поэтому размер Rich-заголовка (и связанный с ним
    сдвиг DOS-stub) на результат не влияет.
    """
    start, end = _header_span(image)
    header = bytearray(image.data[start:end])
    if len(header) >= 12:
        header[8:12] = b"\x00" * 4          # IMAGE_FILE_HEADER.TimeDateStamp
    checksum = 24 + 64                      # OptionalHeader.CheckSum
    if len(header) >= checksum + 4:
        header[checksum:checksum + 4] = b"\x00" * 4
    return bytes(header)


# Поля optional header: (смещение от начала optional header, размер, имя).
_OPTIONAL_PE32 = (
    (0, 2, "Magic"),
    (2, 1, "MajorLinkerVersion"),
    (3, 1, "MinorLinkerVersion"),
    (4, 4, "SizeOfCode"),
    (8, 4, "SizeOfInitializedData"),
    (12, 4, "SizeOfUninitializedData"),
    (16, 4, "AddressOfEntryPoint"),
    (20, 4, "BaseOfCode"),
    (24, 4, "BaseOfData"),
    (28, 4, "ImageBase"),
    (32, 4, "SectionAlignment"),
    (36, 4, "FileAlignment"),
    (40, 2, "MajorOperatingSystemVersion"),
    (42, 2, "MinorOperatingSystemVersion"),
    (44, 2, "MajorImageVersion"),
    (46, 2, "MinorImageVersion"),
    (48, 2, "MajorSubsystemVersion"),
    (50, 2, "MinorSubsystemVersion"),
    (52, 4, "Win32VersionValue"),
    (56, 4, "SizeOfImage"),
    (60, 4, "SizeOfHeaders"),
    (64, 4, "CheckSum"),
    (68, 2, "Subsystem"),
    (70, 2, "DllCharacteristics"),
    (72, 4, "SizeOfStackReserve"),
    (76, 4, "SizeOfStackCommit"),
    (80, 4, "SizeOfHeapReserve"),
    (84, 4, "SizeOfHeapCommit"),
    (88, 4, "LoaderFlags"),
    (92, 4, "NumberOfRvaAndSizes"),
)

_OPTIONAL_PE32PLUS = (
    (0, 2, "Magic"),
    (2, 1, "MajorLinkerVersion"),
    (3, 1, "MinorLinkerVersion"),
    (4, 4, "SizeOfCode"),
    (8, 4, "SizeOfInitializedData"),
    (12, 4, "SizeOfUninitializedData"),
    (16, 4, "AddressOfEntryPoint"),
    (20, 4, "BaseOfCode"),
    (24, 8, "ImageBase"),
    (32, 4, "SectionAlignment"),
    (36, 4, "FileAlignment"),
    (40, 2, "MajorOperatingSystemVersion"),
    (42, 2, "MinorOperatingSystemVersion"),
    (44, 2, "MajorImageVersion"),
    (46, 2, "MinorImageVersion"),
    (48, 2, "MajorSubsystemVersion"),
    (50, 2, "MinorSubsystemVersion"),
    (52, 4, "Win32VersionValue"),
    (56, 4, "SizeOfImage"),
    (60, 4, "SizeOfHeaders"),
    (64, 4, "CheckSum"),
    (68, 2, "Subsystem"),
    (70, 2, "DllCharacteristics"),
    (72, 8, "SizeOfStackReserve"),
    (80, 8, "SizeOfStackCommit"),
    (88, 8, "SizeOfHeapReserve"),
    (96, 8, "SizeOfHeapCommit"),
    (104, 4, "LoaderFlags"),
    (108, 4, "NumberOfRvaAndSizes"),
)

_DATA_DIRECTORIES = (
    "Export", "Import", "Resource", "Exception", "Certificate",
    "BaseRelocation", "Debug", "Architecture", "GlobalPtr", "TLS",
    "LoadConfig", "BoundImport", "IAT", "DelayImport", "CLR", "Reserved",
)

_SECTION_FIELDS = (
    (8, 4, "VirtualSize"),
    (12, 4, "VirtualAddress"),
    (16, 4, "SizeOfRawData"),
    (20, 4, "PointerToRawData"),
    (24, 4, "PointerToRelocations"),
    (28, 4, "PointerToLinenumbers"),
    (32, 2, "NumberOfRelocations"),
    (34, 2, "NumberOfLinenumbers"),
    (36, 4, "Characteristics"),
)


def _header_labels(ref: Image) -> dict[int, str]:
    """Карта «смещение байта от e_lfanew -> имя поля PE-заголовка»."""
    data = ref.data
    e = struct.unpack_from("<I", data, 0x3C)[0]
    nsec = struct.unpack_from("<H", data, e + 6)[0]
    opt_size = struct.unpack_from("<H", data, e + 20)[0]
    labels: dict[int, str] = {}

    def put(offset: int, size: int, name: str) -> None:
        for i in range(size):
            labels.setdefault(offset + i, name)

    put(0, 4, "Signature")
    for offset, size, name in (
        (4, 2, "Machine"),
        (6, 2, "NumberOfSections"),
        (8, 4, "TimeDateStamp"),
        (12, 4, "PointerToSymbolTable"),
        (16, 4, "NumberOfSymbols"),
        (20, 2, "SizeOfOptionalHeader"),
        (22, 2, "Characteristics"),
    ):
        put(offset, size, "FileHeader." + name)

    opt = 24
    dd_offset = 0
    if opt_size >= 2:
        magic = struct.unpack_from("<H", data, e + opt)[0]
        plus = magic == 0x20B
        for offset, size, name in (_OPTIONAL_PE32PLUS if plus else _OPTIONAL_PE32):
            put(opt + offset, size, "OptionalHeader." + name)
        dd_offset = opt + (112 if plus else 96)
        count = min(16, max(0, (opt_size - (dd_offset - opt)) // 8))
        for i in range(count):
            name = _DATA_DIRECTORIES[i]
            put(dd_offset + i * 8, 4, f"DataDirectory.{name}.VirtualAddress")
            put(dd_offset + i * 8 + 4, 4, f"DataDirectory.{name}.Size")

    section_offset = opt + opt_size
    for i in range(nsec):
        base = section_offset + i * 40
        name = ref.sections[i].name if i < len(ref.sections) else f"#{i}"
        put(base, 8, f"Section[{i}].Name")
        prefix = f"{name}." if name else f"Section[{i}]."
        for offset, size, field in _SECTION_FIELDS:
            put(base + offset, size, prefix + field)
    return labels


def header_diff_fields(ref: Image, ours: Image) -> list[str]:
    """Имена полей PE-заголовка, где есть различающиеся байты.

    Границы и нормализация те же, что у header_bytes(): TimeDateStamp и
    CheckSum не считаются. Имена берутся из ref, поэтому у модуля с другой
    таблицей секций поле всё равно называется осмысленно.
    """
    a = header_bytes(ref)
    b = header_bytes(ours)
    labels = _header_labels(ref)
    fields: list[str] = []
    for i in range(max(len(a), len(b))):
        left = a[i] if i < len(a) else None
        right = b[i] if i < len(b) else None
        if left == right:
            continue
        name = labels.get(i, f"Header+0x{i:x}")
        if name not in fields:
            fields.append(name)
    return fields


def rich_words(data: bytes) -> tuple[int, ...] | None:
    """Расшифрованный Rich-заголовок (XOR ключом после 'Rich'), без ключа.

    Ключ зависит от DOS-stub, поэтому сравнивать нужно именно расшифрованные
    слова: они содержат отпечаток тулчейна (id инструмента, счётчик).
    """
    marker = data.find(RICH_SIG, 0, 0x400)
    if marker < 0:
        return None
    key = struct.unpack_from("<I", data, marker + 4)[0]
    words: list[int] = []
    offset = marker - 4
    while offset >= 0x40:
        word = struct.unpack_from("<I", data, offset)[0] ^ key
        words.append(word)
        if word == DANS:
            return tuple(reversed(words))
        offset -= 4
    return None


def normalize(image: Image, rules: Rules) -> bytearray:
    data = bytearray(image.data)
    if rules.on("coff_timestamp"):
        data[image.ts_offset:image.ts_offset + 4] = b"\x00" * 4
    if rules.on("checksum"):
        data[image.checksum_offset:image.checksum_offset + 4] = b"\x00" * 4
    if rules.on("export_timestamp"):
        rva, size = image.export_dir
        off = _rva_to_offset(image, rva) if rva and size else None
        if off is not None:
            data[off + 4:off + 8] = b"\x00" * 4
    if rules.on("import_hints") and image.pe is not None:
        for entry in getattr(image.pe, "DIRECTORY_ENTRY_IMPORT", []):
            for imp in entry.imports:
                if not imp.name or not imp.address:
                    continue
                slot = _rva_to_offset(image, imp.address - image.image_base)
                if slot is None:
                    continue
                value = struct.unpack_from("<I", image.data, slot)[0]
                if value & 0x80000000:
                    continue
                off = _rva_to_offset(image, value - image.image_base if value >= image.image_base else value)
                if off is not None:
                    data[off:off + 2] = b"\x00" * 2
    for off, _stamp, typ, ptr in _debug_entries(image):
        if rules.on("debug_timestamp"):
            data[off + 4:off + 8] = b"\x00" * 4
        if rules.on("debug_guid_age") and typ == CODEVIEW and ptr and data[ptr:ptr + 4] == RSDS:
            data[ptr + 4:ptr + 24] = b"\x00" * 20
    return data


def _section_bytes(data: bytes, section: Section) -> bytes:
    end = section.raw_off + section.raw_size
    return data[section.raw_off:end]


def _common_prefix(a: bytes, b: bytes) -> int:
    limit = min(len(a), len(b))
    i = 0
    while i < limit and a[i] == b[i]:
        i += 1
    return i


def _common_suffix(a: bytes, b: bytes) -> int:
    limit = min(len(a), len(b))
    i = 0
    while i < limit and a[len(a) - 1 - i] == b[len(b) - 1 - i]:
        i += 1
    return i


CHUNK = 16


def _block_align(a: bytes, b: bytes) -> tuple[int, list[tuple[int, int]]]:
    """Блочное выравнивание для секций разного размера."""
    ba = [a[i:i + CHUNK] for i in range(0, len(a), CHUNK)]
    bb = [b[i:i + CHUNK] for i in range(0, len(b), CHUNK)]
    matcher = SequenceMatcher(None, ba, bb, autojunk=False)
    matched = 0
    gaps: list[tuple[int, int]] = []
    for tag, i1, i2, _j1, _j2 in matcher.get_opcodes():
        if tag == "equal":
            # Последний блок секции может быть короче CHUNK: засчитываем
            # реальную длину, иначе score завышается до 15 байт.
            matched += sum(
                min(CHUNK, len(a) - i * CHUNK) for i in range(i1, i2)
            )
        else:
            gaps.append((i1 * CHUNK, min(i2 * CHUNK, len(a))))
    return min(matched, min(len(a), len(b))), [g for g in gaps if g[1] > g[0]]


def _section_compare(a: bytes, b: bytes) -> tuple[int, list[tuple[int, int]]]:
    """Совпадение секции и диапазоны расхождений в координатах a."""
    if len(a) == len(b):
        same = sum(1 for x, y in zip(a, b) if x == y)
        if same * 100 >= 90 * len(a) or len(a) > 8 * 1024 * 1024:
            return same, _diff_ranges(a, b, 0)
    if a == b:
        return len(a), []
    return _block_align(a, b)


def _diff_ranges(a: bytes, b: bytes, base: int, limit: int = 64) -> list[tuple[int, int]]:
    if len(a) != len(b):
        if max(len(a), len(b)) > 8 * 1024 * 1024:
            prefix = _common_prefix(a, b)
            suffix = min(_common_suffix(a, b), min(len(a), len(b)) - prefix)
            end = max(len(a), len(b)) - suffix
            return [] if end <= prefix else [(base + prefix, base + end)]
        gaps = _block_align(a, b)[1]
        return [(base + start, base + end) for start, end in gaps[:limit]]
    ranges: list[tuple[int, int]] = []
    start = None
    for i, (x, y) in enumerate(zip(a, b)):
        if x != y:
            if start is None:
                start = i
        elif start is not None:
            ranges.append((base + start, base + i))
            start = None
            if len(ranges) >= limit:
                return ranges
    if start is not None:
        ranges.append((base + start, base + len(a)))
    return ranges


def compare_images(ref: Image, ours: Image, rules: Rules) -> ModuleReport:
    ref_norm = normalize(ref, rules)
    our_norm = normalize(ours, rules)
    ref_by_name = {s.name: s for s in ref.sections}
    our_by_name = {s.name: s for s in ours.sections}

    matched = total = diff_bytes = 0
    per_section: dict[str, float] = {}
    ranges: list[tuple[int, int]] = []
    for name in sorted(set(ref_by_name) | set(our_by_name)):
        a = _section_bytes(bytes(ref_norm), ref_by_name[name]) if name in ref_by_name else b""
        b = _section_bytes(bytes(our_norm), our_by_name[name]) if name in our_by_name else b""
        size = max(len(a), len(b))
        if not size:
            per_section[name] = 100.0
            continue
        section_matched, section_gaps = _section_compare(a, b)
        matched += section_matched
        total += size
        diff_bytes += size - section_matched
        per_section[name] = 100.0 * section_matched / size
        if name == ".text":
            section = ref_by_name.get(name) or our_by_name[name]
            ranges = [(section.raw_off + start, section.raw_off + end) for start, end in section_gaps[:64]]

    score = 100.0 * matched / total if total else 100.0
    ref_header = header_bytes(ref)
    our_header = header_bytes(ours)
    if len(ref_header) == len(our_header):
        header_diff = sum(1 for x, y in zip(ref_header, our_header) if x != y)
        header_len_diff = 0
    else:
        header_diff = max(len(ref_header), len(our_header))
        header_len_diff = len(our_header) - len(ref_header)
    rich_ref = rich_words(ref.data)
    rich_our = rich_words(ours.data)
    if rich_ref is None or rich_our is None:
        rich = "none" if rich_ref is None and rich_our is None else "unparsed"
    else:
        rich = "ok" if rich_ref == rich_our else "diff"
    pdb_ref = ref.pdb[0] if ref.pdb else ""
    pdb_our = ours.pdb[0] if ours.pdb else ""
    text = ref_by_name.get(".text")
    return ModuleReport(
        module=ref.path.stem,
        verdict="exact" if score == 100.0 else "differs",
        score=score,
        text_pct=per_section.get(".text", 100.0),
        rdata_pct=per_section.get(".rdata", 100.0),
        data_pct=per_section.get(".data", 100.0),
        ref_size=len(ref.data),
        our_size=len(ours.data),
        first_diff=ranges[0][0] if ranges else None,
        diff_bytes=diff_bytes,
        diff_ranges=ranges,
        pdb_ref=pdb_ref,
        pdb_our=pdb_our,
        pdb_match=pdb_ref == pdb_our,
        header_diff=header_diff,
        header_len_diff=header_len_diff,
        header_diff_fields=header_diff_fields(ref, ours),
        rich=rich,
        text_va=text.va if text else 0,
        text_raw_off=text.raw_off if text else 0,
    )


def annotate(report: ModuleReport, syms: list[Symbol]) -> None:
    if not syms or not report.diff_ranges:
        return
    hit: set[int] = set()
    for start, end in report.diff_ranges:
        rva = report.text_va + (start - report.text_raw_off)
        symbol = find_symbol(syms, rva)
        if symbol is None:
            continue
        hit.add(symbol.rva)
        report.annotations.append(f"0x{rva:06x} {symbol.name} (+0x{rva - symbol.rva:x})")
    report.symbols_touched = len(hit)
    report.symbols_untouched = max(0, len(syms) - len(hit))


def _targets(
    ref_root: Path, our_root: Path, only: str | None
) -> list[tuple[str, Path | None, Path | None]]:
    """Все цели из ref и ours: (имя, ref-путь, наш путь).

    Цель, которая есть в ref, но не собрана, возвращается с our_path=None:
    verify.ps1 обязан её увидеть, а не молча пропустить.
    """
    refs: dict[str, Path] = {}
    for path in sorted((ref_root / "Modules").glob("*.dll")):
        refs[path.stem.lower()] = path
    engine = ref_root / "ENGINE.exe"
    if engine.exists():
        refs["engine"] = engine

    ours: dict[str, Path] = {}
    our_modules = our_root / "ENGINE" / "modules"
    if not our_modules.is_dir():
        our_modules = our_root / "Modules"
    for path in sorted(our_modules.glob("*.dll")):
        ours[path.stem.lower()] = path
    our_engine = our_root / "ENGINE" / "ENGINE.exe"
    if not our_engine.exists():
        our_engine = our_root / "ENGINE.exe"
    if our_engine.exists():
        ours["engine"] = our_engine

    result: list[tuple[str, Path | None, Path | None]] = []
    for key, ref_path in refs.items():
        if only and key != only.lower():
            continue
        result.append((ref_path.stem, ref_path, ours.get(key)))
    for key, our_path in ours.items():
        if key in refs or (only and key != only.lower()):
            continue
        result.append((our_path.stem, None, our_path))
    return result


def _placeholder(name: str, verdict: str, path: Path | None) -> ModuleReport:
    size = path.stat().st_size if path is not None and path.exists() else 0
    return ModuleReport(
        module=name,
        verdict=verdict,
        score=0.0,
        text_pct=0.0,
        rdata_pct=0.0,
        data_pct=0.0,
        ref_size=size if verdict == "missing" else 0,
        our_size=size if verdict == "extra" else 0,
        first_diff=None,
        diff_bytes=0,
        diff_ranges=[],
        pdb_ref="",
        pdb_our="",
        pdb_match=verdict == "extra",
        missing=verdict == "missing",
        extra=verdict == "extra",
    )


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--ref", type=Path, default=Path("ref"))
    parser.add_argument("--ours", type=Path, required=True)
    parser.add_argument("--rules", type=Path, default=Path("tools/recon/rules.json"))
    parser.add_argument("--out", type=Path, default=None)
    parser.add_argument("--module", default=None)
    parser.add_argument("--verbose", action="store_true")
    args = parser.parse_args()

    rules = Rules.load(args.rules)
    maps = load_maps(args.ours)
    rows = []
    reports = []
    for name, ref_path, our_path in _targets(args.ref, args.ours, args.module):
        if our_path is None:
            report = _placeholder(name, "missing", ref_path)
        elif ref_path is None:
            report = _placeholder(name, "extra", our_path)
        else:
            report = compare_images(load_image(ref_path), load_image(our_path), rules)
            report.module = name
            annotate(report, maps.get(name.lower(), []))
        reports.append(report)
        rows.append(report.row())

    if args.out:
        args.out.parent.mkdir(parents=True, exist_ok=True)
        if not rows:
            raise SystemExit("no targets found: check --ref/--ours and --module")
        with args.out.open("w", newline="", encoding="utf-8") as handle:
            writer = csv.DictWriter(handle, fieldnames=list(rows[0].keys()))
            writer.writeheader()
            writer.writerows(rows)

    for report in sorted(reports, key=lambda r: (r.score, r.module)):
        if report.missing:
            print(f"{report.module:22} not_built  (present in ref, missing in build)")
            continue
        if report.extra:
            print(f"{report.module:22} extra      (not present in ref)")
            continue
        print(
            f"{report.module:22} {report.score:8.3f}  text={report.text_pct:7.3f} "
            f"diff={report.diff_bytes:7d}B size={report.our_size}/{report.ref_size}"
            + (f" hdr={report.header_diff}" if report.header_diff else "")
            + (f" rich={report.rich}" if report.rich == "diff" else "")
            + (f" pdb={'ok' if report.pdb_match else 'DIFF'}" if report.pdb_ref or report.pdb_our else "")
        )
        if args.verbose:
            for start, end in report.diff_ranges[:16]:
                print(f"    .text 0x{start:06x}..0x{end:06x} ({end - start} B)")
            for line in report.annotations[:16]:
                print(f"      {line}")
            if report.pdb_ref != report.pdb_our:
                print(f"    pdb ref: {report.pdb_ref}")
                print(f"    pdb our: {report.pdb_our}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
