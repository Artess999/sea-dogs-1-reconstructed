"""Raw analyser output: the intermediate format both providers write.

A raw directory holds ``meta.json`` (analyser/binary metadata) and
``functions.jsonl`` (one :class:`RawFunction` per line). Addresses are ints
here; the output contract converts them to strings.
"""

from __future__ import annotations

import json
from dataclasses import asdict, dataclass, field
from pathlib import Path
from typing import Iterable


@dataclass
class Insn:
    ea: int
    text: str
    comment: str | None = None


@dataclass
class RawFunction:
    addr: int
    size: int
    name: str
    insns: list[Insn]
    pseudocode: str | None = None
    error: str | None = None
    callers: list[int] = field(default_factory=list)
    callees: list[int] = field(default_factory=list)
    strings: list[dict] = field(default_factory=list)
    data_refs: list[int] = field(default_factory=list)


def write_raw(raw_dir: Path, meta: dict, functions: Iterable[RawFunction]) -> None:
    """Write ``meta.json`` and ``functions.jsonl`` under *raw_dir*."""
    raw_dir = Path(raw_dir)
    raw_dir.mkdir(parents=True, exist_ok=True)

    meta_path = raw_dir / "meta.json"
    with meta_path.open("w", encoding="utf-8", newline="\n") as handle:
        json.dump(meta, handle, ensure_ascii=False, indent=2)
        handle.write("\n")

    functions_path = raw_dir / "functions.jsonl"
    with functions_path.open("w", encoding="utf-8", newline="\n") as handle:
        for fn in functions:
            handle.write(json.dumps(asdict(fn), ensure_ascii=False) + "\n")


def read_raw(raw_dir: Path) -> tuple[dict, list[RawFunction]]:
    """Read back a directory written by :func:`write_raw`."""
    raw_dir = Path(raw_dir)
    meta = json.loads((raw_dir / "meta.json").read_text(encoding="utf-8"))

    functions: list[RawFunction] = []
    with (raw_dir / "functions.jsonl").open(encoding="utf-8") as handle:
        for line in handle:
            line = line.strip()
            if not line:
                continue
            record = json.loads(line)
            insns = [
                Insn(
                    ea=insn["ea"],
                    text=insn["text"],
                    comment=insn.get("comment"),
                )
                for insn in record.get("insns", [])
            ]
            functions.append(
                RawFunction(
                    addr=record["addr"],
                    size=record["size"],
                    name=record["name"],
                    insns=insns,
                    pseudocode=record.get("pseudocode"),
                    error=record.get("error"),
                    callers=list(record.get("callers") or []),
                    callees=list(record.get("callees") or []),
                    strings=list(record.get("strings") or []),
                    data_refs=list(record.get("data_refs") or []),
                )
            )
    return meta, functions
