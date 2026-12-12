"""Fail-closed build-root check on the ``__FILE__`` path literals.

An assert or an ``_FL`` (``__FILE__, __LINE__``) push embeds the *spelling* of
the translation unit's path.  The one canonical build root is
``d:\\work\\k3\\drive_v2``; a build from the repository checkout embeds a longer
prefix and every literal (and the addresses that point at it) moves.  The
gate and ``funcover`` must not start on such an image: the verdicts would be
noise.

The check reads the absolute source-path strings from both images, treats the
part after the build root as the logical path, and requires every our-side
literal to have a ref-side literal with the same logical path and the same
length.  A ref-side literal with no our-side counterpart is a source-level
difference that predates the build (it is reported, not refused).
"""

from __future__ import annotations

import re
from dataclasses import dataclass
from pathlib import Path

from .errors import SetupError

__all__ = [
    "CANONICAL_BUILD_ROOT",
    "Literal",
    "build_root_drift_error",
    "check_images",
    "compare_literals",
    "extract_file_literals",
    "logical_path",
]

#: The single build root; see ``docs/reconstruction.md``.
CANONICAL_BUILD_ROOT = Path(r"d:\work\k3\drive_v2")

#: An absolute Windows path ending in a C/C++ source or resource extension.
_PATH = re.compile(
    rb"[A-Za-z]:[\\/][^\x00\r\n]{0,240}\."
    rb"(?:cpp|cc|cxx|hpp|hxx|inl|rc|h|c)"
    rb"(?![A-Za-z0-9_])",
    re.IGNORECASE,
)


@dataclass(frozen=True)
class Literal:
    """One ``__FILE__`` literal and its logical path under a build root."""

    text: str
    logical: str

    @property
    def length(self) -> int:
        return len(self.text)


def _read_sections(image) -> list[bytes]:
    return [
        image.data[
            section.raw_off:
            section.raw_off + min(section.raw_size, max(section.vsize, section.raw_size))
        ]
        for section in image.sections
        if section.raw_size
    ]


def extract_file_literals(image) -> list[Literal]:
    """All absolute ``__FILE__`` literals in *image*, in image order."""
    found: list[Literal] = []
    for buffer in _read_sections(image):
        for match in _PATH.finditer(buffer):
            text = match.group().decode("latin-1")
            found.append(Literal(text, logical_path(text)))
    return found


def _normalise(value: str) -> str:
    return value.replace("/", "\\")


def logical_path(text: str, root: Path | str = CANONICAL_BUILD_ROOT) -> str:
    """The literal's path after *root*.

    A literal that does not sit under the root keeps its whole spelling: that
    is the drift the comparison must see, not a path silently stripped from
    whatever prefix happens to precede it.
    """
    normal = _normalise(text)
    prefix = _normalise(str(root)).rstrip("\\") + "\\"
    if normal[: len(prefix)].casefold() == prefix.casefold():
        return normal[len(prefix):]
    return normal


def _key(literal: Literal) -> tuple[str, int]:
    # Windows paths are case-insensitive: the ref and our builds may spell the
    # same directory with a different case (d:\Work\K3\Drive_v2).
    return (literal.logical.casefold(), literal.length)


def compare_literals(
    ref: list[Literal], our: list[Literal]
) -> tuple[list[tuple[Literal, Literal]], list[Literal], list[Literal]]:
    """Pair our literals with ref literals by (logical path, length).

    Returns ``(matched, our_only, ref_only)``.  ``our_only`` is the failure set:
    an our-side literal the ref build does not contain at the same logical path
    and length.  ``ref_only`` is informational (a source difference that is
    present in the reference and absent from both builds).
    """
    remaining = list(ref)
    matched: list[tuple[Literal, Literal]] = []
    our_only: list[Literal] = []
    for literal in our:
        key = _key(literal)
        for index, candidate in enumerate(remaining):
            if _key(candidate) == key:
                matched.append((literal, candidate))
                del remaining[index]
                break
        else:
            our_only.append(literal)
    return matched, our_only, remaining


def check_images(ref_image, our_image, module: str) -> None:
    """Raise ``SetupError`` when *our_image* drifted from the build root."""
    error = build_root_drift_error(
        module,
        extract_file_literals(our_image),
        extract_file_literals(ref_image),
    )
    if error is not None:
        raise error


def build_root_drift_error(
    module: str,
    our: list[Literal],
    ref: list[Literal],
    *,
    root: Path | str = CANONICAL_BUILD_ROOT,
) -> SetupError | None:
    """Return the ``SetupError`` describing drift, or ``None`` when it passes."""
    matched, our_only, ref_only = compare_literals(ref, our)
    if not our_only:
        return None

    lines = [f"{module}: build root drift: build from {root}"]
    for literal in our_only:
        text = _normalise(literal.text)
        if literal.logical == text:
            note = "does not sit under the build root"
        else:
            note = f"logical {literal.logical!r} has no ref counterpart"
        lines.append(f"  our {text!r} (length {literal.length}; {note})")
    # Pair the failures with the closest ref literal for a readable length diff.
    for literal in our_only:
        candidate = min(
            ref_only or ref,
            key=lambda item: abs(item.length - literal.length),
            default=None,
        )
        if candidate is not None:
            lines.append(
                f"  ref {candidate.text!r} (length {candidate.length})"
            )
    if ref_only:
        lines.append(
            "  ref-only literals (pre-existing source difference, not drift): "
            + ", ".join(repr(item.text) for item in ref_only)
        )
    return SetupError("\n".join(lines))
