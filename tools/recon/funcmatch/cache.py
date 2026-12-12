"""Level-1 gate cache: reuse pairing and rows when the inputs are unchanged.

The expensive part of a module gate is pairing and per-pair evaluation
(minutes to about an hour on the largest modules).  Both are a function of a
small, enumerable set of inputs: the gate's own code, the verdict policy, the
requested reference set, both images, both dumps, the 2019 witness patch and
the manual ``accepted.json`` allow-list.  :func:`cache_key` digests exactly
that set, and :func:`lookup` returns a stored document only when its key equals
the current one.  The derived columns are still recomputed on a hit (about 25 s
on DX8RENDER against ~55 min for the full gate), so a report is never copied
from the cache verbatim.

Design rules (see ``docs/reconstruction.md``):

- A missing, unreadable, malformed or mismatched cache is a *miss*, never an
  error: the gate runs in full and rewrites the entry.
- ``tool_code`` hashes the package sources, so editing the gate cannot reuse a
  stale verdict even when ``TOOL_VERSION`` was not bumped.
- ``dump_digest`` hashes the dump metadata by content and the ``asm`` /
  ``pseudocode`` trees by a (name, size, mtime) inventory: hashing every derived
  file cost 26 s per module, while a re-dump still invalidates the entry.
- The full list of what the key covers — including the linker map, the
  ``.obj`` set, the boundary marker, Ghidra's ``procedures.json`` and the 2019
  patch dump — is ``cli._gate_inputs``, and
  ``test_funcmatch_cli.test_gate_inputs_cover_every_external_input`` proves that
  changing any one of them changes the key. A new verdict-affecting input must
  be added in both places.
- Entries are written atomically (temporary file plus ``os.replace``): a worker
  killed mid-write leaves no half cache behind.
"""

from __future__ import annotations

import hashlib
import json
import os
import sys
import tempfile
from pathlib import Path

import capstone
import pefile

from . import config

#: Cache document schema. Bump when the stored shape changes; the key carries
#: it too, so an old entry is a miss rather than a parse error. Version 4 adds
#: the per-row witness evidence (version 3 added map/objects/marker/Ghidra and
#: the 2019 patch dump to the key).
SCHEMA = 4

#: Every ``config`` value that can change a verdict. A test asserts this list
#: matches the module, so a new knob cannot silently join the policy.
POLICY_FIELDS = (
    "AMBIGUITY_MARGIN",
    "PSEUDO_SIMILARITY",
    "MAX_DATA_DEPTH",
    "MAX_DATA_WINDOW",
    "MAX_JUMP_TABLE",
    "ACCESS_WINDOW",
    "STATIC_WITNESS",
)

_tool_code: str | None = None


def tool_code_digest() -> str:
    """Digest of the gate's own sources and of the decoder versions.

    The package is walked with ``rglob`` (a future sub-package must not slip
    out of the key); next to it only the top-level modules of ``tools/recon``
    are hashed, which covers ``compare``/``order``/``our_extents`` without
    making a test edit invalidate every cache. The decoder versions matter
    because capstone produces the instruction shapes the verdict compares.
    """
    global _tool_code
    if _tool_code is not None:
        return _tool_code
    package = Path(__file__).resolve().parent
    entries: list[str] = []
    seen: set[Path] = set()
    sources = list(package.rglob("*.py"))
    sources += sorted(package.parent.glob("*.py"))
    for path in sorted(sources):
        if "__pycache__" in path.parts or path in seen:
            continue
        seen.add(path)
        entries.append(f"{path.name}\0{hashlib.sha256(path.read_bytes()).hexdigest()}")
    versions = [sys.version, getattr(capstone, "__version__", "capstone?")]
    try:
        versions.append(".".join(str(part) for part in capstone.cs_version()))
    except Exception:  # noqa: BLE001 - older capstone without cs_version
        versions.append("cs?")
    try:
        versions.append(pefile.__version__)
    except AttributeError:  # pragma: no cover - older pefile
        versions.append("pefile?")
    payload = "\n".join(sorted(entries)) + "\n" + "\n".join(versions)
    _tool_code = hashlib.sha256(payload.encode("utf-8")).hexdigest()
    return _tool_code


def policy_payload() -> dict[str, object]:
    """The verdict-affecting configuration values."""
    return {name: getattr(config, name) for name in POLICY_FIELDS}


def file_digest(path: Path) -> str:
    """sha256 of a file, used for the images and the witness patch."""
    return _stream_sha256(path).hex()


def _stream_sha256(path: Path) -> bytes:
    digest = hashlib.sha256()
    with Path(path).open("rb") as handle:
        for chunk in iter(lambda: handle.read(1 << 20), b""):
            digest.update(chunk)
    return digest.digest()


#: Dump metadata the gate reads. Their content is hashed: these files carry the
#: analysis itself (extents, data ranges, file/line hints, globals, xrefs).
DUMP_METADATA = (
    "manifest.json",
    "procedures.json",
    "coverage.json",
    "crosscheck.json",
    "globals.json",
    "lines.json",
    "overview.json",
    "survey.json",
    "vtables.json",
    "xrefs.json",
)

#: Derived text directories: hashed as an inventory, not per file content.
DUMP_DERIVED = ("asm", "pseudocode")


def dump_digest(dump_dir: Path) -> str:
    """Digest of a dump directory.

    The metadata files are hashed by content, so a re-analysis that changed an
    extent or a data range invalidates the entry even at the same size. The
    ``asm`` and ``pseudocode`` directories hold thousands of small files (26 s
    per module in a measured run) and are pure derivatives of that analysis, so
    for them a per-file inventory (name, size, mtime) stands in: a re-dump
    rewrites thousands of them and a rename is caught. An in-place edit of one
    derived text file that keeps both its size and the timestamp tick is not
    detected; no tool in this repository writes dumps that way.
    """
    root = Path(dump_dir)
    if not root.is_dir():
        return ""
    digest = hashlib.sha256()
    for name in DUMP_METADATA:
        path = root / name
        if path.is_file():
            digest.update(f"{name}\0".encode())
            digest.update(_stream_sha256(path))
    for name in DUMP_DERIVED:
        directory = root / name
        if not directory.is_dir():
            continue
        digest.update(f"{name}\0".encode())
        for path in sorted(directory.rglob("*")):
            if not path.is_file():
                continue
            stat = path.stat()
            relative = path.relative_to(directory).as_posix()
            digest.update(
                f"{relative}\0{stat.st_size}\0{stat.st_mtime_ns}\n".encode()
            )
    return digest.hexdigest()


def objects_digest(directory: Path | None) -> str:
    """Digest of the ``*.obj`` files the link produced, or an empty string.

    ``our_extents`` reads these objects for the compiler's exact function
    extents, and rejecting our-side fragments inside a ref extent depends on
    them, so a rebuilt object set changes verdicts without changing the DLL.
    A missing directory, no objects or an unreadable object yield ``""``: the
    gate itself tolerates that (``inventory`` falls back to dump extents), so
    the key must not turn it into a setup failure.
    """
    if directory is None:
        return ""
    root = Path(directory)
    if not root.is_dir():
        return ""
    try:
        files = [path for path in sorted(root.glob("*.obj")) if path.is_file()]
        if not files:
            return ""
        digest = hashlib.sha256()
        for path in files:
            digest.update(f"{path.name}\0".encode())
            digest.update(_stream_sha256(path))
    except OSError:
        return ""
    return digest.hexdigest()


def cache_key(
    *,
    module: str,
    tool_version: str,
    ref_set: str,
    ref_image: str,
    our_image: str,
    ref_dump: str,
    our_dump: str,
    patch_sha: str = "",
    accepted_sha: str = "",
    map_sha: str = "",
    objects: str = "",
    marker: str = "",
    ghidra: str = "",
    patch_dump: str = "",
) -> str:
    """Canonical digest of everything a module gate's verdicts depend on."""
    payload = {
        "schema": SCHEMA,
        "module": module,
        "tool_version": tool_version,
        "tool_code": tool_code_digest(),
        "policy": policy_payload(),
        "ref_set": ref_set,
        "ref_image": ref_image,
        "our_image": our_image,
        "ref_dump": ref_dump,
        "our_dump": our_dump,
        "map": map_sha,
        "objects": objects,
        "marker": marker,
        "ghidra": ghidra,
        "patch": patch_sha,
        "patch_dump": patch_dump,
        "accepted": accepted_sha,
    }
    canonical = json.dumps(payload, sort_keys=True, separators=(",", ":"))
    return hashlib.sha256(canonical.encode("utf-8")).hexdigest()


def lookup(path: Path, key: str) -> dict | None:
    """Return the stored document when it belongs to *key*, else ``None``.

    Every failure mode (missing file, bad JSON, wrong schema, other key) is a
    miss: the caller runs the full gate.
    """
    try:
        document = json.loads(Path(path).read_text(encoding="utf-8"))
    except (OSError, ValueError):
        return None
    if not isinstance(document, dict):
        return None
    if document.get("schema") != SCHEMA:
        return None
    if document.get("cache_key_v2") != key:
        return None
    rows = document.get("rows")
    if not isinstance(rows, list):
        return None
    if any(not isinstance(item, dict) for item in rows):
        return None
    if not isinstance(document.get("pairing"), dict):
        return None
    return document


def write_atomic(path: Path, document: dict) -> Path:
    """Write the cache document through a temporary file and ``os.replace``."""
    target = Path(path)
    target.parent.mkdir(parents=True, exist_ok=True)
    handle = tempfile.NamedTemporaryFile(
        "w",
        encoding="utf-8",
        delete=False,
        dir=str(target.parent),
        prefix=f".{target.name}.",
        suffix=".tmp",
    )
    try:
        with handle:
            json.dump(document, handle, indent=2, sort_keys=True)
            handle.write("\n")
        os.replace(handle.name, target)
    except BaseException:
        try:
            os.unlink(handle.name)
        except OSError:
            pass
        raise
    return target
