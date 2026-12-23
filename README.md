# Sea Dogs 1 reconstruction

A source reconstruction of the shipped **Sea Dogs 1** binaries: 104 DLL modules
in `ref/MODULES/` and `ref/ENGINE.exe`. The tree builds with Visual C++ 6 and is
measured function by function with [reccmp](https://github.com/isledecomp/reccmp).

The goal is reccmp closure per target, not byte identity.

## Current state

The live per-target table is `reports/reccmp/index.html`; the project ledger is
computed by `python tools\recon\project_totals.py` from the 105 canonical
`--nolib` reports. As of 2026-12-23:

| measure | value |
|---|---|
| targets | 105 (104 DLLs + `ENGINE.exe`) |
| closed | 35 (34 at 100.00% + `PLAYER`, closed structurally) |
| in progress | 70 (first pass done, open residues) |
| project Accuracy / Progress | 93.50% / 93.50% |

Per-target evidence and residue notes live in `notes/<target>.md`; `plan.md`
records the current phase and rules.

## Requirements

- Windows 10/11 with PowerShell and `cmd.exe`.
- Git and Python 3.10+ (64-bit) on `PATH`.
- Visual C++ 6.0 SP3 toolchain, RTM `VC98\LIB` + RTM compiler for three targets,
  and DirectX 8.1b headers/libs (below).
- Optional: `clang-format` for the pre-commit formatter.

## Setup

### 1. Clone

```powershell
git clone https://github.com/Artess999/sea-dogs-1-reconstructed.git
cd sea-dogs-1-reconstructed
git config core.hooksPath .githooks
```

### 2. Install the toolchain

Download these three sources:

| Download | What to take |
|---|---|
| [zach2good/vc6-sp3-toolchain](https://github.com/zach2good/vc6-sp3-toolchain) | Complete SP3 compiler, headers, RC and tools (`vc6-sp3/`) |
| [VS6 Enterprise CD1](https://archive.org/details/en_vs6_ent) (`en_vs6_ent_cd1.iso`, md5 `fe437c83c55cc98a58a87c04f8b1a82d`) | RTM `VC98\LIB` and RTM compiler (`VC98\BIN\{c1.dll,c1xx.dll,c2.dll,cl.exe}`) |
| [DirectX 8.1b SDK](https://archive.org/details/dx81b_sdk) (`DX81b_SDK.exe`, md5 `0ef4637b05b77ae8f75d58e17f0e7d6d`) | `include/` and `lib/` for `DX81SDK/` (`ddraw.h`, `d3d.h`, `ddraw.lib`, `dsound.lib`) |

The SP3 repo covers the normal build; only the RTM runtime libraries/compiler
(for `ENGINE`, `NAVIGATOR`, `RANSACK`) and DirectX 8.1b legacy headers/libs are
taken separately.

Expected layout:

```text
sd1_source/TOOLCHAIN/
├─ setenv.cmd                # tracked; sets PATH/INCLUDE/LIB
├─ vc6-sp3/                  # clone of zach2good/vc6-sp3-toolchain
├─ VC98/
│  ├─ BIN_RTM/               # RTM c1.dll, c1xx.dll, c2.dll, cl.exe (SD1_TC=rtm)
│  └─ LIB/                   # RTM VC98\LIB from Enterprise CD1
├─ DX81SDK/
│  ├─ include/               # DirectX 8.1 headers
│  └─ lib/                   # DirectX 8.1 import libs
```

```powershell
New-Item -ItemType Directory -Force sd1_source\TOOLCHAIN | Out-Null
git clone https://github.com/zach2good/vc6-sp3-toolchain sd1_source\TOOLCHAIN\vc6-sp3
python sd1_source\TOOLCHAIN\vc6-sp3\tools\verify.py --all

# Enterprise CD1:
#   VC98\BIN\{c1.dll,c1xx.dll,c2.dll,cl.exe} -> sd1_source\TOOLCHAIN\VC98\BIN_RTM\
#   VC98\LIB                                  -> sd1_source\TOOLCHAIN\VC98\LIB\

# DirectX 8.1b SDK:
#   include\ -> sd1_source\TOOLCHAIN\DX81SDK\include\
#   lib\     -> sd1_source\TOOLCHAIN\DX81SDK\lib\
```

`setenv.cmd` is tracked; `build.ps1` calls it automatically. Set `SD1_TC=rtm`
only for `ENGINE`, `NAVIGATOR` and `RANSACK`, unset it otherwise:

```powershell
$env:SD1_TC = 'rtm'          # ENGINE, NAVIGATOR, RANSACK
Remove-Item Env:\SD1_TC      # back to SP3
```

Verify the toolchain:

```powershell
python tools\recon\toolchain_fingerprint.py --all
```

`COMPILER-MATCH`/`LIB-DIFF` is expected; `MISMATCH` means the wrong toolchain.
`MESSAGE_TERMINAL` is the only target using `/GX` instead of `/GX-`.

## Build and measure

Run from the repository root. `<T>` is the exact DLL stem (`TOUCH`, `sea`,
`SHIP`, `animals`) or `ENGINE` for the EXE.

```powershell
# build the accepted + analysis outputs of one target
.\tools\recon\build.ps1 -Target TOUCH

# build all accepted targets into the game-ready overlay
.\tools\recon\build_all.ps1

# analysis build + .text parity check
python tools\reccmp\build_debug_vc6.py --target TOUCH

# measure it
.\.venv-reccmp\Scripts\reccmp-reccmp.exe --target TOUCH --nolib `
    --json reports\reccmp\TOUCH.json --html reports\reccmp\TOUCH.html

# refresh the report set and index.html
.\.venv-reccmp\Scripts\python.exe tools\reccmp\update_html.py TOUCH
```

Additional acceptance checks: `reccmp-datacmp --target <T> --all --verbose`,
`reccmp-verexp --target <T>`, `reccmp-vtable --target <T>`, plus the
missed-method audit (`tools\recon\blindspots.py` and
`tools\recon\structure_audit.py`). `reccmp` reports are generated, never
hand-edited; the pre-commit hook refreshes touched targets' reports.

## Repository layout

- `sd1_source/<T>/` — reconstructed game C++ per target; `COMMON_H/` is the v1
  engine contract.
- `reccmp/annotations/<T>.cpp` — not compiled; function/library/vtable/symbol
  catalogue for each target.
- `notes/<T>.md` — per-target evidence and residue notes.
- `tools/` — build, measurement, audit and helper tooling.
- `ref/` — reference binaries and offline dumps (local, not committed).

## Documents

- `AGENTS.md` — working rules, build loop, matching style guide, commit
  conventions.
- `plan.md` — the goal of record, rules, queue, decisions, residues.
- `docs/INDEX.md` — the documentation map and the current ledger.
- `docs/TOOLS.md` — which tool decides what.
- `docs/unmarked-debt.md` - markers without a recompiled counterpart.

`ref/`, `sd1_source/TOOLCHAIN/` and build outputs are local and not committed.
