# ENGINE.exe - reconstruction record (in progress, checkpoint 3)

Status: **IN PROGRESS** (2026-12-19, pass 1 partial). Three checkpoints:
`0a11ed4` (toolchain/dump/catalogue/IDF), `8263c9a` (small closed classes),
this checkpoint (tooling ICF fix verified, all module strings + small global
objects annotated, 28/549 bodies). **28 of 549 module bodies** are
implemented/matched at row level; 521 remain provisional debt. Not a
completed first pass.

## Toolchain and build configuration

- Target `ENGINE`, EXE, reference `ref/ENGINE.exe`, base `0x400000`, entry
  `0x427a3e` (`start`, CRT `WinMainCRTStartup`).
- `toolchain_fingerprint.py --target ENGINE`: reference Rich has 10 entries:
  `0x00000000` product 0 x5, `0x00010000` product 1 x119, `0x000606b8`
  product 6 build 1720 x1, `0x000a1fe8` product 10 build 8168 x96,
  `0x000b1fe8` product 11 build 8168 x44, `0x000c1c7b` product 12 build 7291
  x6, `0x000e1c83` product 14 build 7299 x25, `0x00131f62` product 19 build
  8034 x11, `0x001d227e` product 29 build 8830 x1, `0x00252233` product 37
  build 8755 x5. Module objects `0x0b/8168` x44 (41 module TUs + 3 C++ CRT
  objects): **RTM back end**, build with `SD1_TC=rtm`. Our partial analysis
  build is RTM and `LIB-DIFF`, `ours-only: -`.
- HEAD `c5e939f`/`e1cbe34` now carries ENGINE `ldflags: ["/OPT:NOICF"]`
  and lets analysis link keep it (no forced `/OPT:ICF`). Rebuilt and
  verified:
  - `build.ps1 -Target ENGINE` + `build_debug_vc6.py --target ENGINE
    --skip-build`: **`.text 0x4fe2 bytes on both sides`** (accepted and
    analysis equal);
  - duplicate reference bodies are preserved in our PDB: both
    `0x401d80`/`0x411980` (`xor eax,eax; ret 4`) and the separate `ret`
    stubs exist; the ICF tooling issue is resolved.
- ENGINE cflags/libs unchanged from `8effbb2`/`c5e939f`: cflags
  `["/Ob2","/GX"]`, libs
  `["comctl32.lib","ddraw.lib","dsound.lib","winmm.lib"]`. `/Ob2` is
  required for scalar deleting destructors to inline destructor bodies as
  in the reference; `/GX` for the reference C++ EH runtime; DirectX/WINMM
  for direct imports. `tools/recon/targets.json` is not modified/committed
  by this checkpoint.

## Dump and inventory

- `dump.py --provider both --only ENGINE --force`: `ida: procedures=944
  pseudocode_failed=4 recognized=148 crosscheck=ok`, `ghidra:
  procedures=653 pseudocode_failed=0 recognized=0 crosscheck=ok`,
  `crosscheck: ok=True same_start=572 ida_only=372 ghidra_only=0
  unclassified=0`.
- `ref_inventory.py --target ENGINE`: **1021 bodies, 0 module, 992 library,
  29 unknown; export 0x0**. No export directory on an EXE makes the
  export-reachability classifier classify module bodies as library; this is
  an artifact. By IDA addresses/layout the module code range is
  `0x401000..0x4267df`: **549 IDA procedures** (147779 B of bodies; range
  `0x257e0` = 153568 B). `0x4267e0` starts import thunks/CRT
  (`DirectDrawEnumerateA`, `DirectDrawCreateClipper`,
  `DirectSoundCreate`, `??3`, `__fpmath`, EH runtime, LIBC). `0x4267c0`
  (18 B wrapper calling `sub_422A30`) is still module code.
- `blindspots --module ENGINE`: 944 IDA procedures, 944 annotated at start,
  **blind 0**, `gap-unexplained: 17 (7 with non-padding bytes)`; Ghidra 649
  procedures / 572 same-start / 372 IDA-only / 0 Ghidra-only.
- `structure_audit.py --module ENGINE`: `structure_only_strong` empty;
  2823 starts, 750 IDA starts reached, 743 confirmed, 0 outside-IDA strong;
  12796 unexplained bytes / 163 spans; span classes: padding 102 B / 21,
  data 3409 B / 71, code 1968 B / 12, unclassified 7317 B / 59. The module
  range is **not clean yet**; full per-span documentation is pending the
  remaining bodies (same structural baseline as checkpoint 2).

## Catalogue and data

`reccmp/annotations/ENGINE.cpp` (UTF-8, generated markers):
- **549 FUNCTION markers** in address order; 28 use actual PDB symbols, 521
  are provisional `sub_XXXXXX` debt markers (`function_count` 549).
- **395 LIBRARY markers** for all IDA procedures `>= 0x4267e0`; entry
  `0x427a3e` labelled `_WinMainCRTStartup`; `--nolib` excludes them.
- **356 GLOBAL markers** now compare successfully:
  - **350 module string arrays** (`d_strings.cpp` + `ENGINE_strings.h`),
    reconstructed byte-for-byte from `ref/ENGINE.exe` at their IDA global
    addresses (module assertion strings `0x431240..0x431cf4` and module data
    strings `0x434080..0x4379b0`, in reference address order). All 350 are
    `GLOBAL` char arrays with exact sizes/null termination; the remaining 37
    IDA string globals are CRT/library strings (`0x431e18..`, `0x432030..`,
    `0x433758..`, etc.) or the library `sqrt` literal and are deliberately
    not claimed as module data.
  - **6 global object markers** for the currently reconstructed objects
    (`g_fontManager` 0x711f78, `g_engineIdf` 0x77e54c, `g_apiObject`
    0x7c761c, `g_iniName` 0x7c8d30, `g_geometryCache` 0x7c9388,
    `g_mciVideo` 0x9a3c70).
- `reccmp-datacmp --target ENGINE --all --verbose`: **356 variables, 0
  issues**.
- **4 VTABLE markers**: `ENGINE_API_OBJECT` 0x4311f0 **54.55%**,
  `ENGINE_BASE` 0x43121c **44.44%** (both partial because the reference
  vtable reuses one address for several identical zero stubs while our
  NOICF build keeps the separately declared virtual methods at distinct
  addresses), `ENGINE_FONT_MANAGER` 0x431340 **100%**, `ENGINE_IDF`
  0x4313c0 **100%**. Eight remaining reference vtables are not catalogued
  yet.
- `annotations_lint.py --strict`: clean. `update_html.py ENGINE`: wrote
  `ENGINE.html`, `ENGINE_full.html`, refreshed `index.html`.
- `verexp`: empty (no exports, exit 0).

## Implemented bodies (28 / 549)

- `ENGINE_IDF` (`ENGINE.h`, `a_idf.cpp`): constructor `0x411370` 100%,
  scalar deleting destructor `0x4113c0` 100%, destructor `0x411440` 100%,
  `Open` `0x4114b0` **94.44%**, `LoadIndex` `0x411580` 100%, `LoadRecord`
  `0x411650` 100%, vtable `0x4313c0` 100%. Layout 0x222c0: header 12 B,
  `m_fields[32]` (132 B each), cache at `+0x1094..+0x2219f`, file/name/
  offset/key fields.
- `ENGINE_BASE` / `ENGINE_API_OBJECT` (`b_small_classes.cpp`): object at
  `SERVER+0x498F4` (base vtable 0x43121c 9 slots, derived vtable 0x4311f0
  11 slots): constructor `0x401000` 100%, derived scalar dtor `0x401050`
  100%, dtor body `0x401070` 100%, base `InitBase` `0x401080` 100%, base
  `Notify2` `0x401090` 100%, base scalar dtor `0x4010a0` 100%, derived
  `InitBase` `0x4010c0` 100%, `SetParams` `0x4010d0` 100%, `SetValue`
  `0x401120` 100%, `Notify1` `0x401140` 100%, zero stub `0x401d80` 100%,
  zero stub `0x411980` 100%, base `Notify5` `0x4119c0` 100%. Object layout:
  `m_84[0x40]` zeroed, `m_104[3]` zeroed, `m_140[6]` floats zeroed,
  `m_18=1`, `m_10=-1`; derived adds `SetValue`/`SetParams` at vtable slots
  9/10.
- `ENGINE_FONT_MANAGER` (`b_small_classes.cpp`): ctor `0x40d590` 100%,
  scalar dtor `0x40d610` 100%, dtor `0x40d650` 100%, vtable `0x431340`
  100%. Layout: 256 font pointers at `+4`, six colour records at `+0x40c`
  stride 0x20 (`m_a=0.99999f`, `m_b=0.5f`, `m_rgb=0x00ffffff`,
  `m_alpha=0xff000000`), scale 1.0/1.0 at `+0x14f4/+0x14f8`.
- `ENGINE_CACHE` (`b_small_classes.cpp`): ctor `0x40ec50` 100%, dtor
  `0x40ec80` 100%; 0x1000 records stride 0x13c, used flag at +0, dataA at
  +4, dataB at +0x14.
- `ENGINE_INI_NAME` (`b_small_classes.cpp`): ctor `0x410b40` 100%
  (strcpy engine.ini name), empty dtor `0x410b70` 100%. Its `0x410b80`
  parse and `0x411070` save methods are not implemented yet.
- `ENGINE_MCI_VIDEO` (`b_small_classes.cpp`): ctor `0x417ef0` 100%, dtor
  `0x417f00` 100% (`mciSendCommandA(MCI_CLOSE, 2, &m_unk_004)`). `SetWnd
  0x417f20` is in source but dropped until referenced by real WndProc.
- `ENGINE_IDF::Open` **94.44%** residue: same calls/fields/returns; only
  branch/epilogue layout of the two `CreateFileA` failure checks differs
  (reference shares a later `pop edi; xor eax,eax; pop ebx; ret 4` for the
  second failure; our compiler drops the redundant `xor` because EAX is
  already zero on that path). Tried local/direct member, separate/combined
  `if`, `/Ob2`; retained cleanest form. Branch/rematerialization tie-break.

## Measured state (current local build, `SD1_TC=rtm`, `/OPT:NOICF`)

| Check | Result |
|---|---|
| `reccmp --nolib` | Accuracy **99.80%**, Progress **5.09%**, Implemented **5.10% (28 / 549)**, `function_count` 549 |
| exact function rows | **27 of 28** raw 100%; `ENGINE_IDF::Open` 94.44% |
| vtables | 4 catalogued: 2 at 100%, 2 partial (API_OBJECT 54.55%, BASE 44.44%) |
| datacmp | **356 variables, 0 issues** (350 module strings + 6 global objects) |
| verexp | empty (exit 0) |
| `.text` parity | `.text 0x4fe2 bytes on both sides` |
| annotations lint | clean (`--strict`, exit 0) |
| blindspots | 944 procedures, 944 annotated, **blind 0**, `gap-unexplained: 17 (7 with non-padding bytes)` |
| structure audit | `structure_only_strong` empty; 12796 unexplained bytes / 163 spans; not clean yet |
| update_html | wrote `ENGINE.html`, `ENGINE_full.html`, index refreshed |

## Still placeholder / not final

`z_entry.cpp` still has the unmarked placeholder `WinMain` returning 0 and
standalone globals `g_engineIdf` / `g_apiObject` / `g_fontManager` /
`g_geometryCache` / `g_iniName` / `g_mciVideo` so the partial bodies link
while SERVER is pending. Reference constructors in the
`0x41e320..0x41e79d` static-init blob and the real SERVER object at
`0x77dd28` (IDF at `+0x824 = 0x77e54c`) are not reconstructed yet.
`ENGINE_FONT_MANAGER`/`ENGINE_CACHE`/`ENGINE_MCI_VIDEO` methods beyond
ctor/dtor, `ENGINE_INI_NAME` parse/save, and all 521 remaining module bodies
are open. Real `WinMain 0x417b20`, `WndProc 0x417c80`, `SERVER::Execute
0x422240`, SERVER ctor/dtor `0x41e530..0x41e760`, all `ENGINE` context
(`lpContext=0x906390`) render/sprite/input/texture/font/ini/cache methods,
LAYER/GEOMETRY/TEXTURE methods and the 8 remaining vtables remain. Data
beyond the 350 module strings and 6 globals (large BSS objects/arrays and
vtables) still needs typing/annotation; structure audit still has
code/unclassified spans to resolve/document.
