"""The 2019 fan-patch as an operand witness (evidence only, never a reference).

W1 of ``docs/dmc2019-witness.md``: the recovered image stays the reference and
the verdict still compares recovered bytes with our bytes. The 2019 patch
answers one question the recovered image cannot: *is this operand an address,
and what does it name?* It does so only where the patch body is
**masked-identical** to the recovered body, so the same body-relative operand
offset carries the same field on both sides.

The witness contributes metadata, never bytes:

* the verdict relation (ref bytes = our bytes outside verified masks) is
  untouched; no patch body is ever compared with anything;
* identity is "same decoded size, same instruction sizes and shapes, equal body
  bytes after zeroing every ``imm``/``disp`` field" - the patch's *content* is
  not evidence (the rejected ``M`` tier, row 10 of the design doc);
* several patch bodies that match a ref body must agree on the operand
  kind/name/target; any disagreement is an abstention, no candidate is
  preferred;
* address-bearing proof is either a HIGHLOW relocation at the operand bytes or
  an absolute memory operand (``[abs]``, ``call/jmp [abs]``) whose value lands
  in a mapped patch section. A bare ``imm32`` is a constant unless the patch
  relocates it.

The target is x86-32 only; there is no RIP-relative addressing.
"""

from __future__ import annotations

import hashlib
import json
import struct
import sys
from dataclasses import dataclass
from pathlib import Path
from typing import Iterable

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import compare  # noqa: E402

from . import disasm, inventory, masks  # noqa: E402
from .errors import DecodeError, SetupError  # noqa: E402

__all__ = [
    "Witness",
    "WitnessOperand",
    "body_key",
    "in_executable_section",
    "masked_hash",
    "read_dword",
]

#: ``IMAGE_SCN_MEM_EXECUTE``: a PE section the loader may execute.
_EXECUTE = 0x20000000


def in_executable_section(image: compare.Image | None, va: int) -> bool:
    """True when absolute *va* lies in an executable section of *image*.

    The staticness witness applies to data only: a target in code holds
    instruction bytes (or code-embedded tables), not a data initializer, and
    its bytes are already compared as code. PE characteristics are used when
    the image carries headers; a synthetic image without them falls back to
    the section name, so a ``.text`` target is code and anything else is data.
    """
    if image is None or va < image.image_base:
        return False
    rva = va - image.image_base
    sections = getattr(getattr(image, "pe", None), "sections", None)
    if not sections:
        for section in image.sections:
            end = section.va + max(section.vsize, section.raw_size)
            if section.va <= rva < end:
                return section.name == ".text"
        return False
    for section in sections:
        start = int(getattr(section, "VirtualAddress", 0))
        size = max(
            int(getattr(section, "Misc_VirtualSize", 0) or 0),
            int(getattr(section, "SizeOfRawData", 0) or 0),
        )
        if start <= rva < start + max(size, 1):
            characteristics = int(
                getattr(section, "Characteristics", 0) or 0
            )
            return bool(characteristics & _EXECUTE)
    return False

#: The width of the operand fields the witness can speak about.
WIDTH = 4

#: ``body_key``: (decoded size, instruction sizes, (mnemonic, operand kinds)).
BodyKey = tuple[int, tuple[int, ...], tuple[tuple[str, tuple[str, ...]], ...]]


def read_dword(image: compare.Image | None, va: int) -> int | None:
    """The little-endian dword stored at absolute *va* in *image*, or ``None``.

    ``None`` means the address is outside the mapped, file-backed image (below
    the image base, an unmapped RVA, or fewer than four bytes left in the file
    view). The caller must abstain on ``None``; the witness never guesses a
    value.
    """
    if image is None or va < image.image_base:
        return None
    offset = compare._rva_to_offset(image, va - image.image_base)
    if offset is None or offset + WIDTH > len(image.data):
        return None
    return struct.unpack_from("<I", image.data, offset)[0]


@dataclass(frozen=True)
class WitnessOperand:
    """What the patch proves about one recovered-side operand.

    ``kind`` is ``"address"`` (the operand is an address) or ``"iat"`` (the
    operand is an IAT slot and ``name`` is ``dll!name`` as the patch spells
    it). ``"data"`` and ``"table"`` are reserved for the later
    data-classification tiers of the design doc; this layer does not produce
    them.

    ``patch_va`` is the value the patch stores at the same body-relative
    operand offset (the address being named), and ``patch_func`` is the patch
    function it was read from. ``evidence`` is the audit label.

    ``patch_va`` is set for every produced kind (``address`` and ``iat``): it
    is the patch-side target of the same field. :meth:`Witness.dword` reads
    that target's file value so the caller can tell a compile-time static
    value (``recovered == patch``) from a runtime-mutated one.
    """

    kind: str
    name: str = ""
    patch_func: int = 0
    patch_va: int = 0
    patch_reloc: bool = False
    evidence: str = ""


@dataclass(frozen=True)
class _PatchBody:
    """One decoded, indexed patch function body."""

    addr: int
    body: bytes
    insns: tuple[disasm.Insn, ...]
    key: BodyKey
    digest: str


def body_key(insns: Iterable[disasm.Insn]) -> BodyKey:
    """Return the value-free shape of a decoded body.

    ``size`` is the total decoded byte count. Two bodies with the same key
    have the same instruction boundaries and operand forms, so a body-relative
    operand offset addresses the same field in both. Values are excluded; the
    masked hash is what makes the identity complete.
    """
    items = tuple(insns)
    return (
        sum(insn.size for insn in items),
        tuple(insn.size for insn in items),
        tuple(
            (insn.mnemonic, tuple(operand.kind for operand in insn.operands))
            for insn in items
        ),
    )


def _value_span(operand: disasm.Operand) -> tuple[int, int] | None:
    """Return the (offset, width) of the operand's value bytes."""
    if operand.kind == "imm":
        return operand.imm_offset, operand.imm_size
    if operand.kind == "mem":
        return operand.disp_offset, operand.disp_size
    return None


def _zero(data: bytearray, start: int, size: int) -> None:
    """Zero ``[start, start+size)`` when it lies inside *data*."""
    if size <= 0 or start < 0 or start + size > len(data):
        return
    data[start:start + size] = b"\x00" * size


def masked_hash(
    body: bytes, insns: Iterable[disasm.Insn], base: int | None = None
) -> str:
    """SHA-256 of *body* with every ``imm``/``disp`` field set to zero.

    ``base`` is the address of ``body[0]``; it defaults to the first
    instruction's address, which is correct only for a gapless body. A caller
    that decoded with skipped data ranges (inline jump tables) must pass the
    real body address so the instruction fields are located correctly. A field
    span that falls outside the body is ignored rather than throwing: the
    resulting digest simply fails to match any indexed body (abstention).
    """
    data = bytearray(body)
    items = tuple(insns)
    if base is None:
        base = items[0].addr if items else 0
    for insn in items:
        offset = insn.addr - base
        for operand in insn.operands:
            span = _value_span(operand)
            if span is None:
                continue
            _zero(data, offset + span[0], span[1])
    return hashlib.sha256(bytes(data)).hexdigest()


def _locate(
    insns: Iterable[disasm.Insn], body_addr: int, off: int
) -> tuple[disasm.Insn, disasm.Operand] | None:
    """Find the four-byte operand whose value starts at body offset *off*."""
    for insn in insns:
        for operand in insn.operands:
            span = _value_span(operand)
            if span is None or span[1] != WIDTH:
                continue
            if insn.addr - body_addr + span[0] == off:
                return insn, operand
    return None


def _signature(
    kind: str, name: str, target: int
) -> tuple[str, str, int]:
    """The identity candidates must agree on (an import name is its slot)."""
    if kind == "iat":
        return kind, name, 0
    return kind, "", target


def _read_manifest(dump: Path) -> dict:
    path = dump / "manifest.json"
    try:
        document = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, ValueError) as exc:
        raise SetupError(f"patch manifest: cannot read {path}: {exc}") from exc
    if not isinstance(document, dict):
        raise SetupError(f"patch manifest: {path} must contain an object")
    return document


def _sha256(path: Path) -> str:
    try:
        payload = path.read_bytes()
    except OSError as exc:
        raise SetupError(f"cannot read patch binary {path}: {exc}") from exc
    return hashlib.sha256(payload).hexdigest()


def _body_bytes(image: compare.Image, addr: int, size: int) -> bytes | None:
    """The mapped body bytes, or ``None`` when the function is not readable.

    A missing or partially captured body only removes a counterpart; it must
    not abort the witness, so this returns ``None`` where the inventory raises.
    """
    if size <= 0:
        return None
    rva = addr - image.image_base
    offset = compare._rva_to_offset(image, rva)
    if offset is None:
        return None
    section = next(
        (
            candidate
            for candidate in image.sections
            if candidate.va
            <= rva
            < candidate.va + max(candidate.vsize, candidate.raw_size)
        ),
        None,
    )
    if section is None:
        return None
    end = offset + size
    if end > len(image.data) or end > section.raw_off + section.raw_size:
        return None
    return image.data[offset:end]


class Witness:
    """An indexed 2019 patch image, queried one recovered operand at a time."""

    def __init__(self, module: str, patch_sha256: str = "") -> None:
        self.module = module
        self.patch_sha256 = patch_sha256
        #: Patch bodies that entered the index.
        self.indexed = 0
        #: Patch bodies that could not be read or decoded (no counterpart).
        self.skipped = 0
        self._image: compare.Image | None = None
        self._relocs: dict[int, int] = {}
        self._imports: dict[int, str] = {}
        self._index: dict[BodyKey, dict[str, tuple[_PatchBody, ...]]] = {}

    # -- construction -------------------------------------------------------

    @classmethod
    def build(
        cls,
        module: str,
        image: compare.Image,
        bodies: Iterable[tuple[int, bytes]],
        *,
        patch_sha256: str = "",
        skipped: int = 0,
    ) -> "Witness":
        """Index already-loaded ``(address, body)`` patch functions.

        The relocations and the import table are read from *image* with the
        same helpers the mask engine uses. Bodies that do not decode are
        counted in :attr:`skipped` and simply have no counterpart.
        """
        witness = cls(module, patch_sha256)
        witness._image = image
        witness._relocs = masks.relocations(image)
        witness._imports = masks.imports(image)
        witness.skipped = skipped

        pending: dict[BodyKey, dict[str, list[_PatchBody]]] = {}
        for addr, body in bodies:
            try:
                insns = tuple(disasm.decode_body(body, addr))
            except DecodeError:
                witness.skipped += 1
                continue
            if not insns:
                witness.skipped += 1
                continue
            key = body_key(insns)
            digest = masked_hash(body, insns, addr)
            entry = _PatchBody(addr, bytes(body), insns, key, digest)
            pending.setdefault(key, {}).setdefault(digest, []).append(entry)
            witness.indexed += 1

        witness._index = {
            key: {
                digest: tuple(entries)
                for digest, entries in by_digest.items()
            }
            for key, by_digest in pending.items()
        }
        return witness

    @classmethod
    def load(
        cls,
        module: str,
        *,
        ref_root: Path = Path("ref"),
        ours_root: Path = inventory.DEFAULT_OURS,
        ref_dump_root: Path = Path("ref/rea/ida"),
        our_dump_root: Path = Path("ref/rea-ours/ida"),
    ) -> "Witness":
        """Resolve and index the 2019 patch for one of the four 2019 modules.

        The patch dump must describe the current patch binary: its manifest
        ``sha256`` is compared with the binary's digest exactly like
        :func:`inventory.validate_our_dump` checks our dump. A mismatch, a
        missing manifest or a non-2019 module is a :class:`SetupError`; a
        broken function body only skips that counterpart.
        """
        if module.casefold() not in inventory.PATCH2019_MODULES:
            raise SetupError(
                f"witness: {module} is not a 2019 fan-patch target"
            )
        target = inventory.resolve_target(
            module,
            ref_root=ref_root,
            ours_root=ours_root,
            ref_dump_root=ref_dump_root,
            our_dump_root=our_dump_root,
            ref_set="patch2019",
        )

        manifest = _read_manifest(target.ref_dump)
        digest = _sha256(target.ref_path)
        expected = manifest.get("sha256")
        if not isinstance(expected, str) or expected.casefold() != digest:
            raise SetupError(
                f"patch dump is stale for {target.ref_path}: "
                f"manifest={expected!r} binary={digest}"
            )

        image = inventory.load_ref_image(target)
        procedures = inventory._procedures(
            target.ref_dump / "procedures.json", "patch procedures"
        )

        bodies: list[tuple[int, bytes]] = []
        skipped = 0
        for item in procedures:
            if "addr" not in item:
                continue
            try:
                addr = inventory._address(item["addr"])
                size = inventory._address(item.get("size", 0))
            except (TypeError, ValueError):
                skipped += 1
                continue
            body = _body_bytes(image, addr, size)
            if body is None:
                skipped += 1
                continue
            bodies.append((addr, body))

        return cls.build(
            module, image, bodies, patch_sha256=digest, skipped=skipped
        )

    # -- evidence -----------------------------------------------------------

    def dword(self, va: int) -> int | None:
        """The patch's file dword at absolute *va*; ``None`` when unmapped.

        W5 uses this only to classify staticness: the value returned is never
        compared with our build as a reference. A caller must abstain (not
        guess) when it is ``None``.
        """
        return read_dword(self._image, va)

    def executable(self, va: int) -> bool:
        """True when *va* is inside an executable patch section."""
        return in_executable_section(self._image, va)

    def _proof(
        self, insn: disasm.Insn, operand: disasm.Operand
    ) -> tuple[str, str, int, bool, int] | None:
        """Prove that a patch operand is address-bearing.

        Returns ``(kind, name, target, relocated, value_location)`` or
        ``None``. The value location is the instruction VA of the four operand
        bytes.
        """
        image = self._image
        if image is None:
            return None
        span = _value_span(operand)
        if span is None or span[1] != WIDTH:
            return None
        location = insn.addr + span[0]

        stored = self._relocs.get(location)
        if stored is not None:
            name = self._imports.get(stored, "")
            kind = "iat" if name else "address"
            return kind, name, stored, True, location

        # Without a relocation only an absolute memory operand proves the
        # address: its displacement is an absolute 32-bit VA in flat mode.
        # A bare imm32 (including `push`) is a constant the patch resolves to
        # nothing; using one would be a guess, not evidence.
        if operand.kind != "mem":
            return None
        form = masks._memory_form(insn, operand)
        if not masks._is_absolute_memory(form):
            return None
        target = operand.value
        if target is None:
            return None
        name = self._imports.get(target, "")
        if name:
            return "iat", name, target, False, location
        if not masks._mapped(image, target):
            return None
        return "address", "", target, False, location

    def operand(
        self,
        ref_addr: int,
        ref_body: bytes,
        ref_insns: Iterable[disasm.Insn],
        off: int,
    ) -> WitnessOperand | None:
        """Witness the recovered operand whose four value bytes start at *off*.

        ``off`` is body-relative, as in :class:`masks.Mask`. ``None`` is the
        abstention answer: no masked-identical counterpart, no four-byte
        operand at that offset, no address-bearing proof, or matching patch
        bodies that disagree.
        """
        insns = tuple(ref_insns)
        if not insns or not ref_body:
            return None
        if off < 0 or off + WIDTH > len(ref_body):
            return None
        if _locate(insns, ref_addr, off) is None:
            return None

        key = body_key(insns)
        by_digest = self._index.get(key)
        if not by_digest:
            return None
        digest = masked_hash(ref_body, insns, ref_addr)
        candidates = by_digest.get(digest)
        if not candidates:
            return None

        proofs: list[tuple[_PatchBody, tuple[str, str, int, bool, int]]] = []
        for candidate in candidates:
            if len(candidate.body) != len(ref_body):
                return None
            located = _locate(candidate.insns, candidate.addr, off)
            if located is None:
                return None
            insn, operand = located
            proof = self._proof(insn, operand)
            if proof is None:
                return None
            proofs.append((candidate, proof))

        signatures = {
            _signature(proof[0], proof[1], proof[2]) for _, proof in proofs
        }
        if len(signatures) != 1:
            return None

        # Deterministic choice: prefer a relocation-bearing candidate, then
        # the lowest patch address. All candidates agree on the signature.
        chosen, proof = min(
            proofs,
            key=lambda item: (not item[1][3], item[0].addr),
        )
        kind, name, target, relocated, location = proof
        image = self._image
        if image is None:
            return None
        if relocated:
            evidence = f"witness-reloc rva 0x{location - image.image_base:X}"
            if name:
                evidence += f"; witness-iat {name}"
        elif name:
            evidence = f"witness-iat {name}"
        else:
            evidence = f"witness-abs rva 0x{target - image.image_base:X}"

        return WitnessOperand(
            kind=kind,
            name=name,
            patch_func=chosen.addr,
            patch_va=target,
            patch_reloc=relocated,
            evidence=evidence,
        )
