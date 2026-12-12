"""Acceptance gate for assembled module dump trees.

Thin CLI shim: delegates to :func:`dumpkit.verify.main`.

Usage::

    python tools/rea-dump/verify.py --module SCRIPT_LIBRIARY
    python tools/rea-dump/verify.py --all-exact --require-both
"""

from __future__ import annotations

import sys
from pathlib import Path

# The script runs from ``tools/rea-dump``; make ``dumpkit`` importable.
sys.path.insert(0, str(Path(__file__).resolve().parent))

from dumpkit.verify import main  # noqa: E402

if __name__ == "__main__":
    raise SystemExit(main())
