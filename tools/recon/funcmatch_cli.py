"""Launcher for the function-level acceptance gate.

The package is named ``funcmatch`` and a sibling ``funcmatch.py`` module would
shadow it, so the executable entry point lives in this separate file:

    python tools/recon/funcmatch_cli.py --module touch --out reports/functions
"""

from __future__ import annotations

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from funcmatch.cli import main  # noqa: E402


if __name__ == "__main__":
    raise SystemExit(main())
