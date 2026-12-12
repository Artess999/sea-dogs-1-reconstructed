"""Thin CLI shim for the dump index.

Usage::

    python tools/rea-dump/index.py build
    python tools/rea-dump/index.py find --module touch --file touch.cpp
"""

from __future__ import annotations

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from dumpkit.index import main  # noqa: E402

if __name__ == "__main__":
    raise SystemExit(main())
