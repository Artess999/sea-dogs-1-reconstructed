# ENGINE.exe - reconstruction record (first pass complete)

Status: **IN PROGRESS** (functional first pass complete, accuracy closure pending).
All callable reference module bodies have a recompiled counterpart; remaining
row differences are compiler tie-breaks and implementation-detail residues.

## Toolchain and build configuration

- Target `ENGINE`, EXE, reference `ref/ENGINE.exe`, base `0x400000`, entry
  `0x427a3e` (`start`, CRT `WinMainCRTStartup`).
- `toolchain_fingerprint.py --target ENGINE`: reference module objects are
  RTM `0x0b/8168` (41 module TUs + 3 C++ CRT objects), so build with
  `SD1_TC=rtm`. Our build is RTM and `LIB-DIFF` with no ours-only entries.
- `tools/recon/targets.json` ENGINE row: cflags `["/Ob2","/GX"]`, libs
  `["comctl32.lib","ddraw.lib","dsound.lib","winmm.lib"]`, ldflags
  `["/OPT:NOICF"]`. The NOICF choice preserves the reference's separate
  duplicate bodies (for example `0x401d80` and `0x411980`, both
  `xor eax,eax; ret 4`).
- Source layout: existing `ENGINE.h`, `a_idf.cpp`, `b_small_classes.cpp`,
  `d_strings.cpp`, `ENGINE_strings.h`, plus reconstructed groups
  `g01_*`..`g12_*` and `g01_globals.cpp`. The old `z_entry.cpp` placeholder
  (`WinMain`, standalone `g_engineIdf`/`g_apiObject`) is removed; real
  `WinMain`/`EngineWndProc`/`SERVER`/`ENGINE_CONTEXT` and the real global
  objects are linked. `g01_globals.cpp` holds the global objects in the
  reference initializer order; `g07_bsp.cpp`, `g01_trace.cpp`,
  `g02_error.cpp`, `g03_texture_mem.cpp` keep out-of-line bodies that the
  reference emits separately.

## Reference inventory and catalogue

- `ref_inventory.py --target ENGINE`: 1021 bodies / 0 module / 992 library /
  29 unknown because an EXE has no export root. By IDA layout the module
  range is `0x401000..0x4267df` with 944 IDA procedures; the 549-row first
  procedure list used for the original scaffold contained 12 data/artifact
  entries, leaving 537 callable IDA bodies. Three hidden vtable-target bodies
  (`0x401810`, `0x4025b0`, `0x402710`) are added as real `FUNCTION` markers,
  so the catalogue has **540 FUNCTION markers**.
- `annotations/ENGINE.cpp` documents the 12 data/artifact rows (not
  `FUNCTION` markers): `0x401808`, `0x401814`, `0x402048`, `0x402360`,
  `0x402570`, `0x4026d8`, `0x402715`, `0x4083cc`, `0x40eb74`, `0x4135ac`,
  `0x41eac0`, `0x421bf0` (switch/index tables, alignment, tail fragments).
- **529 GLOBAL markers** cover all module data: the original 350 module
  strings/char arrays, the global engine objects (`g_server`,
  `g_engineContext`, `g_sound`, `g_log`, `g_apiBaseCon`, `g_dataTable`,
  `g_renderCache`, `g_fontManager`, `g_iniName`, `g_geometryCache`,
  `g_mciVideo`, `g_layerList`, `lpContext`, trace globals and the remaining
  module scalars/arrays/GUIDs/constants). The reference addresses for the
  primary globals are in the group manifests; aliases were unified
  (`g_clipScaleB` at `0x711f70` is the single storage written by
  `SetGlobal711F70`; `g_alphaRamp` owns `0x44d710` and points at
  `g_gammaRamp`).
- **12 VTABLE markers**: `ENGINE_API_OBJECT`, `ENGINE_BASE`,
  `ENGINE_FONT_MANAGER`, `ENGINE_IDF`, `ENGINE_SOUND_API`,
  `ENGINE_CORE_API`, `ENGINE_2D_API`, `API_BASE_CON`, `IEngineApi`,
  `IRenderApi`, `ICoreApi`, `ISoundApi`.
- Coverage-gap evidence from `ref/rea/ida/ENGINE/coverage.json`: 17 gap rows
  start in padding, body-split tails, or switch/pointer tables; all 17 start
  addresses are documented in the catalogue. No unannotated game body
  remains.

## Implemented bodies and data

- All 540 marked bodies are implemented (100% `Implemented`): engine entry
  and WndProc, `SERVER`/`ENGINE_SERVER`, `ENGINE_CONTEXT` render/texture/
  sound/font/GDI paths, `CSOUND`/`ENGINE_MCI_VIDEO`, `LAYER`/geometry/BSP,
  light cache, skinning, math, and the complete `API_BASE_CON`/`IEngineApi`/
  `IRenderApi`/`ICoreApi`/`ISoundApi` interface implementations.
- The 12 documented data artifacts are implemented inside their enclosing
  bodies or emitted as data/switch tables; they are not separate functions.
- Data comparison (`reccmp-datacmp --all --verbose`): **529 variables,
  0 issues**. `g_lastGamma` initializes to 1 and `g_creditsEncoded` carries
  the reference's 37 encoded bytes.
- Source-level cleanup completed after the worker slices:
  - `ENGINE_ERROR_STRING::Clear`/`Append` live in `g02_error.cpp` and are
    called by `ChangeMode` through the shared trace-buffer pair.
  - `SERVER::AppendTrace` (`g01_trace.cpp`), `GetFreeVideoMemory`
    (`g03_texture_mem.cpp`) and `BspBuildNode::~BspBuildNode` (`g07_bsp.cpp`)
    are emitted as separate bodies.
  - Six empty static initializers (`g_emptyInit1..6`) produce the six
    reference `ret` startup thunks at `0x4030f0..0x4066b0`.
  - `g_711F70` and `g_clipScaleB` were unified into the single float
    `g_clipScaleB`; `SetGlobal711F70` copies the raw dword bits into it.

## Measured state (current local build, `SD1_TC=rtm`, `/OPT:NOICF`)

| Check | Result |
|---|---|
| `reccmp --nolib` | Accuracy **77.48%**, Progress **77.48%**, Implemented **100.00% (540 / 540)**, `function_count` 540 |
| exact function rows | 248 of 552 report rows at 100%; remaining rows are schedule/register/control-flow residues |
| vtables | 12 found, 6 at 100%: `ENGINE_FONT_MANAGER`, `ENGINE_IDF`, `ENGINE_SOUND_API`, `ENGINE_CORE_API`, `ENGINE_2D_API`, `API_BASE_CON`; partial: `ENGINE_API_OBJECT` 54.55%, `ENGINE_BASE` 44.44%, `IEngineApi` 15.79%, `IRenderApi` 18.75%, `ICoreApi` 22.22%, `ISoundApi` 7.14% |
| datacmp | **529 variables, 0 issues** |
| verexp | empty (no exports, exit 0) |
| `.text` parity | `.text 0x2bbba bytes on both sides` (accepted == analysis) |
| annotations lint | clean (`--strict`, exit 0) |
| blindspots | 944 procedures, 932 annotated at start, 3 interior, 9 documented-unannotated, **blind 0**, **gap-unexplained 0 (0 non-padding)** |
| structure audit | 2823 starts, 750 IDA starts reached, 743 confirmed, 0 outside-IDA (0 strong); 12796 unexplained bytes / 163 spans; module range has 52 spans: padding 5, data 32, code 1, unclassified 14 |
| update_html | wrote `ENGINE.html`, `ENGINE_full.html`, refreshed `index.html` |

## Residues and open work

- **Function accuracy 77.48%**: every body has a recompiled counterpart and
  no statement/handler is missing, but VC6 scheduling, register allocation,
  and factored helper layout differ on many rows. Lowest rows to revisit
  first (functional review, not missing-body debt): `0x4191a0`
  `ENGINE::ClipPolygon` (3.70%), `0x403db0` `EngineGeometry::LoadGeometry`
  (4.47%), `0x40ecd0` `ENGINE_CACHE::LoadFile` (4.77%), `0x4251f0`
  `ENGINE_CONTEXT::BindTexture` (6.28%), `0x41d5a0`
  `ENGINE_G12_RENDERER::DrawMesh` (10.93%), `0x414500` `LAYER::AddEvent`
  (14.46%), `0x414cc0` `LAYER::UpdateCamera` (14.48%), `0x422240`
  `SERVER::Execute` (C++ EH layout/timing approximations), `0x417040`
  `__CIpow` call path, and factored helper layout. These are compiler/idiom
  closure items, not unimplemented bodies.
- **Vtable residues (6 of 12)**: the reference folded identical inline
  default virtual stubs across interface classes into shared addresses
  (`0x411980`, `0x4119c0`, `0x4119d0`..`0x411c10`, etc.) while keeping some
  duplicate out-of-line bodies separate (`0x401d80` vs `0x411980`). Our
  `/OPT:NOICF` build emits the default methods at distinct addresses, so
  slots that point to a shared reference address cannot all map to one
  recompiled symbol. Closing these requires an ICF/NOICF decision for the
  ENGINE link configuration (do not change `tools/recon/targets.json` from
  this pass).
- **Structure audit documentation**: within the module range
  `0x401000..0x4267e0` the 15 code/unclassified spans are all accounted for
  and none is a missing game body:
  - `0x40d650` (40 B, code) = annotated `ENGINE_FONT_MANAGER::~ENGINE_FONT_MANAGER`;
  - `0x40e230` (46 B) = annotated `ENGINE_RENDER_CACHE::~ENGINE_RENDER_CACHE`;
  - `0x40ec80` (66 B) = annotated `ENGINE_CACHE::~ENGINE_CACHE`;
  - `0x417f00` (21 B) = annotated `ENGINE_MCI_VIDEO::~ENGINE_MCI_VIDEO`;
  - `0x422c80` (17 B) = annotated `CSOUND::~CSOUND`;
  - `0x41656a` (2 B), `0x416e63` (2 B), `0x416e6e` (1 B), `0x41726a` (5 B),
    `0x41786c` (3 B) = IDA/walker split fragments inside adjacent annotated
    bodies;
  - `0x41e290` (1 B), `0x41e292` (1 B), `0x41e294` (6 B) = CRT static-init/
    atexit thunk bytes in the `0x41e220..` startup lump;
  - `0x41e518` (19 B) = alignment/tail between `CleanupTraceBuffer` and
    `SERVER::SERVER` in the same startup lump;
  - `0x41e760` (61 B) = `SERVER::~SERVER` (implemented in `g01_server.cpp`
    / PDB; IDA lumped it into `0x41e320..0x41e79d`).
  The remaining 37 spans in the module range are padding/data (switch tables,
  jump tables, alignment), and all 111 spans above `0x4267e0` are CRT/library
  code or data. The structural walker reports `structure_only_strong` empty.
- **No CP1251/DMC constraint**: reference code/`.rdata` contains no Cyrillic;
  sources are ASCII/UTF-8.
