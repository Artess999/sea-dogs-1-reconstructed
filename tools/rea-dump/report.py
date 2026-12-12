"""Thin CLI shim for the offline dump status report.

Usage::

    python tools/rea-dump/report.py --out reports/dump.md
    python tools/rea-dump/report.py --check
"""

from __future__ import annotations

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from dumpkit.report import main  # noqa: E402

if __name__ == "__main__":
    raise SystemExit(main())
