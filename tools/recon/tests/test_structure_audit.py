"""Tests for the neutral structural witness's pointer-built starts.

The tests use a tiny in-memory section model instead of a real PE file so each
seed rule can be exercised in isolation:

* a code-like pointer stored in `.data` becomes a start;
* the same pointer is not promoted when a walked body already covers it;
* an immediate or memory displacement built in code becomes a start;
* direct call/jmp targets stay `flow`, never `imm`;
* non-code-like data (terminal bytes, jump thunks) is rejected;
* repeated runs are deterministic.
"""

from __future__ import annotations

import sys
from collections import Counter, deque
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from capstone import CS_ARCH_X86, CS_MODE_32, Cs  # noqa: E402

import structure_audit  # noqa: E402

TEXT_START = 0x400000
TEXT_SIZE = 0x1000
DATA_START = 0x401000
DATA_SIZE = 0x100

PROLOGUE = bytes.fromhex("55 8B EC 83 EC 10 C3")  # push ebp; mov ebp,esp; sub; ret
RET_ONLY = b"\xC3"
JMP_THUNK = bytes.fromhex("E9 00 00 00 00")


class FakeSection:
    def __init__(self, name: str, start: int, data: bytes, executable: bool = False):
        self.name = name
        self.start = start
        self.size = len(data)
        self.end = start + len(data)
        self.raw = data
        self.executable = executable

    def contains(self, addr: int) -> bool:
        return self.start <= addr < self.end

    def read(self, addr: int, size: int) -> bytes:
        if not self.contains(addr) or size <= 0:
            return b""
        offset = addr - self.start
        chunk = self.raw[offset : offset + size]
        if len(chunk) < size:
            chunk += b"\x00" * (size - len(chunk))
        return chunk


def make_auditor(text: bytes, data: bytes = b"\x00" * DATA_SIZE):
    """Build a StructureAuditor with just the state a walk/seed needs."""
    text = text.ljust(TEXT_SIZE, b"\xCC")
    data = data.ljust(DATA_SIZE, b"\x00")
    auditor = structure_audit.StructureAuditor.__new__(
        structure_audit.StructureAuditor
    )
    auditor.module = "test"
    auditor.binary = "test.exe"
    auditor.base = TEXT_START
    auditor.sections = [
        FakeSection(".text", TEXT_START, text, executable=True),
        FakeSection(".rdata", DATA_START, b""),
        FakeSection(".data", DATA_START + 0x100, data),
    ]
    auditor.exec_sections = [auditor.sections[0]]
    auditor.rdata_sections = []
    auditor.text_start = TEXT_START
    auditor.text_end = TEXT_START + TEXT_SIZE
    auditor.state = bytearray(TEXT_SIZE)
    auditor.instruction_starts = set()
    auditor.starts = set()
    auditor.start_sources = {}
    auditor.body_sizes = {}
    auditor.body_ends = set()
    auditor.references = set()
    auditor.seed_counts = Counter()
    auditor.pending = deque()
    auditor.md = Cs(CS_ARCH_X86, CS_MODE_32)
    auditor.md.detail = True
    return auditor


def put(text: bytearray, offset: int, blob: bytes) -> None:
    text[offset : offset + len(blob)] = blob


def pointer(value: int) -> bytes:
    return value.to_bytes(4, "little")


def drain(auditor) -> None:
    while auditor.pending:
        address, source = auditor.pending.popleft()
        auditor.walk(address, source)


def test_data_pointer_into_gap_becomes_data_start():
    text = bytearray(TEXT_SIZE)
    put(text, 0x100, PROLOGUE)
    auditor = make_auditor(text, pointer(TEXT_START + 0x100))

    auditor.seed_data_pointers()
    drain(auditor)

    assert TEXT_START + 0x100 in auditor.starts
    assert auditor.start_sources[TEXT_START + 0x100] == "data"
    assert auditor.seed_counts["data"] == 1


def test_data_pointer_into_covered_body_is_not_promoted():
    text = bytearray(TEXT_SIZE)
    put(text, 0x100, PROLOGUE)
    auditor = make_auditor(text, pointer(TEXT_START + 0x100))

    auditor.walk(TEXT_START + 0x100, "flow")
    auditor.seed_data_pointers()
    drain(auditor)

    assert auditor.start_sources[TEXT_START + 0x100] == "flow"
    assert auditor.seed_counts["data"] == 0


def test_immediate_into_gap_becomes_imm_start():
    text = bytearray(TEXT_SIZE)
    # push 0x400400; ret
    put(text, 0x000, bytes.fromhex("68 00 04 40 00 C3"))
    put(text, 0x400, PROLOGUE)
    auditor = make_auditor(text)

    auditor.walk(TEXT_START, "flow")
    drain(auditor)

    assert TEXT_START + 0x400 in auditor.starts
    assert auditor.start_sources[TEXT_START + 0x400] == "imm"
    assert auditor.seed_counts["imm"] == 1


def test_memory_displacement_into_gap_becomes_imm_start():
    text = bytearray(TEXT_SIZE)
    # mov eax, dword ptr [0x400400]; ret
    put(text, 0x000, bytes.fromhex("A1 00 04 40 00 C3"))
    put(text, 0x400, PROLOGUE)
    auditor = make_auditor(text)

    auditor.walk(TEXT_START, "flow")
    drain(auditor)

    assert auditor.start_sources[TEXT_START + 0x400] == "imm"
    assert auditor.seed_counts["imm"] == 1


def test_direct_call_target_stays_flow():
    text = bytearray(TEXT_SIZE)
    # call 0x400600; ret
    put(text, 0x000, bytes.fromhex("E8 FB 05 00 00 C3"))
    put(text, 0x600, PROLOGUE)
    auditor = make_auditor(text)

    auditor.walk(TEXT_START, "flow")
    drain(auditor)

    assert auditor.start_sources[TEXT_START + 0x600] == "flow"
    assert auditor.seed_counts["imm"] == 0


def test_non_code_like_data_value_is_rejected():
    text = bytearray(TEXT_SIZE)
    put(text, 0x300, RET_ONLY)
    put(text, 0x340, JMP_THUNK)
    auditor = make_auditor(
        text,
        pointer(TEXT_START + 0x300) + pointer(TEXT_START + 0x340),
    )

    auditor.seed_data_pointers()
    drain(auditor)

    assert TEXT_START + 0x300 not in auditor.starts
    assert TEXT_START + 0x340 not in auditor.starts
    assert auditor.seed_counts["data"] == 0


def test_pointer_table_callback_without_prologue_is_accepted():
    text = bytearray(TEXT_SIZE)
    # mov eax, dword ptr [esp + 4]; ret 4 - no MSVC prologue, but valid body
    put(text, 0x380, bytes.fromhex("8B 44 24 04 C2 04 00"))
    table = pointer(TEXT_START + 0x380) * 9
    auditor = make_auditor(text, table)

    auditor.seed_data_pointers()
    drain(auditor)

    assert TEXT_START + 0x380 in auditor.starts
    assert auditor.start_sources[TEXT_START + 0x380] == "data"


def test_pointer_table_zero_fill_target_is_rejected():
    # A zero-filled .text gap must not decode as a four-instruction body.
    text = bytearray(b"\x00" * TEXT_SIZE)
    table = pointer(TEXT_START + 0x380) * 9
    auditor = make_auditor(text, table)

    auditor.seed_data_pointers()
    drain(auditor)

    assert TEXT_START + 0x380 not in auditor.starts
    assert auditor.seed_counts["data"] == 0


def test_repeated_runs_are_deterministic():
    text = bytearray(TEXT_SIZE)
    put(text, 0x100, PROLOGUE)
    put(text, 0x200, PROLOGUE)
    put(text, 0x000, bytes.fromhex("68 00 02 40 00 C3"))
    data = pointer(TEXT_START + 0x100) + pointer(TEXT_START + 0x200)

    def collect() -> tuple:
        auditor = make_auditor(text, data)
        auditor.enqueue(TEXT_START, "entry")
        drain(auditor)
        auditor.seed_data_pointers()
        drain(auditor)
        return (
            sorted(auditor.starts),
            sorted(auditor.start_sources.items()),
            sorted(auditor.seed_counts.items()),
            sorted(auditor.body_sizes.items()),
        )

    assert collect() == collect()
