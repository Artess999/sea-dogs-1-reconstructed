# Sea Dogs 1 source

Reconstructed VC6 C++ source of **Sea Dogs 1**: 104 DLL modules and
`ENGINE.exe`. The reconstruction phase is complete; the project is now in
**develop** — improving, fixing and extending the engine.

The tree builds with Visual C++ 6 and stages a playable overlay into
`sd1_source/BUILD/game/`.

## Requirements

- Windows 10/11 with PowerShell 7 (`pwsh`) and `cmd.exe`.
- Git and Python 3.10+ (64-bit) on `PATH`.
- Visual C++ 6.0 SP3 toolchain, RTM `VC98\LIB` + RTM compiler for three targets,
  and DirectX 8.1b headers/libs (below).
- Optional: `clang-format` and `clang-tidy` (Visual Studio LLVM) and
  `ast-grep` (or `npx`) for the pre-commit formatter, C++ linting and
  structural source checks.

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
  setenv.cmd                # tracked; sets PATH/INCLUDE/LIB
  vc6-sp3/                  # clone of zach2good/vc6-sp3-toolchain
  VC98/
    BIN_RTM/                # RTM c1.dll, c1xx.dll, c2.dll, cl.exe (SD1_TC=rtm)
    LIB/                    # RTM VC98\LIB from Enterprise CD1
  DX81SDK/
    include/                # DirectX 8.1 headers
    lib/                    # DirectX 8.1 import libs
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


## Build

Run from the repository root. `<T>` is the exact DLL stem (`TOUCH`, `sea`,
`SHIP`, `animals`) or `ENGINE` for the EXE.

```powershell
# build one target and stage it into the game overlay
.\tools\recon\build.ps1 -Target TOUCH

# build all targets into the game-ready overlay
.\tools\recon\build_all.ps1

# build selected targets
.\tools\recon\build_all.ps1 -Target TOUCH,SHIP
```

Accepted outputs are staged into `sd1_source/BUILD/game/` (`ENGINE.exe` and
`MODULES/*.dll`). Use PowerShell 7 (`pwsh`) and keep builds serial: VC6 is slow
and linking depends on file ordering. See `AGENTS.md` for workflow and style
rules.

## Lint and editor support

The pre-commit hook formats staged C/C++ with `clang-format`, then runs
`clang-tidy` and `ast-grep` on the staged `sd1_source/` files. `clang-tidy`
uses `.clang-tidy` and the target table for VC6 defines and include paths:

```powershell
# lint one target (or comma-separated targets / all)
python tools\recon\clang_tidy.py --target TOUCH

# lint only staged files with warnings treated as errors
python tools\recon\clang_tidy.py --staged --warnings-as-errors

# apply suggested fixes in place (review the diff; included headers may change)
python tools\recon\clang_tidy.py --target TOUCH --fix

# write sd1_source/BUILD/compile_commands.json for clang-tidy/clangd
python tools\recon\clang_tidy.py --compile-commands
```

ast-grep rules live in `tools/ast-grep/`:

```powershell
ast-grep test --config sgconfig.yml
ast-grep scan --config sgconfig.yml
python tools\recon\ast_grep_check.py --staged
```

## Repository layout

- `sd1_source/<T>/` — reconstructed game C++ per target; `COMMON_H/` is the v1
  engine contract.
- `tools/recon/` — build scripts, target table and pre-commit formatter.
- `docs/` — conventions and historical reconstruction records.
- `test/unit/`, `test/integration/`, `test/behavior/` — native VC6 unit, widget integration and behavior-preservation tests.
- `notes/`, `reviews/` — historical per-target and review evidence.
- `ref/` — optional local reference binaries (not committed).

## Documents

- `AGENTS.md` — goal, rules, decisions, build loop, style guide, commit
  conventions.
- `docs/INDEX.md` — the documentation map.
- `docs/TOOLS.md` — what each active tool does.
- `docs/original-engine-bugs.md` — known original-engine defects and fixes.

`ref/`, `sd1_source/TOOLCHAIN/` and build outputs are local and not committed.
