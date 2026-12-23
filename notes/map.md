# MAP.dll - reconstruction notes (first pass)

## Encounter popup fix (2026-12-23)

Encounter popups were triggered by `CMainMap::SetMessages` (which blitted the
scroll/text onto `m_canvasSurface` through `EditMessagesCallback`), but were
immediately erased every frame by `CMainMap::Realize`. The source accessed
`m_messageVisible` (+0x40, which stays 0) where the reference accesses
`m_messageOpen` (+0x64): `Realize` therefore kept calling `DrawIslandsFlags()`
and redrawing the ship, covering the popup before the canvas was presented.
Fixed the six wrong-field reads/writes in `10_cmainmap3.cpp` (`Realize`,
`WaitForTime`) and `Init` in `10_cmainmap2.cpp`, matching reference offsets
`0x10004350`, `0x10004630` and `0x10001d30`.

Also matched reference `CMainMap::Init` for the seven popup buttons (`lb_Ok`,
`lb_Yes`, `lb_No`, `lb_Yes1`, `lb_No1`, `lb_Continue`, `lb_Sail2Island`): they
are created with surface `-1` (not `m_backgroundSurface`), so
`MapCreateButton` leaves their state surfaces transparent and only captions are
drawn over the scroll (fixes the opaque black button boxes seen once the popup
became visible).

Verified live against the original `backup/MODULES` build with the Highrock sea
save: Enter -> Enter -> click top of map -> encounter popup appears with the
original text and transparent buttons; clicking `Пропустить` closes it and
sailing continues to the next encounter. `build_debug_vc6.py` `.text` parity
`0x192da bytes on both sides`; reccmp `--nolib` Accuracy **80.83%**, Progress
**80.02%**, Implemented **197 / 199**; `datacmp` 0 issues; `verexp` empty.

## Sea-map open fix (2026-12-22)

Selecting `Карта` in the sea command bar now opens `CMainMap` without the
`Destructor DST<10000` error box. Two functional bugs were fixed:

- `MAP_PATH` language (`$`) expansion in `2_path.cpp` wrote the result through
  `dest` while `dest == src`, so `GetKey` cleared every value to empty. The
  helper now expands into a local 0x400-byte buffer and copies it back;
  `MAP_PATH::GetKey` rows improved 47.83% -> 80.40% and 56.54% -> 81.69%.
- `CMainMap::LoadIslands` parsed `map_cell = "%d,%d,%d"` into two discarded
  locals instead of `island->mapCell`, `island->flagX`, `island->flagY`; the
  island flags were therefore drawn at (0,0) and clipped. The parsed values now
  populate `flagX`/`flagY` (matching reference `0x10003504..0x10003535`), and
  the live map screen matches the original layout and flags.

Verified live against `backup/MODULES` from the Highrock sea save: Enter opens
the command bar, Enter on `Карта` loads the map screen with the same islands,
flags, panel labels and date as the original. Reccmp `--nolib` at that
checkpoint: Accuracy **80.47%**, Progress **79.66%**, Implemented **197 / 199**
(`CMainMap::LoadIslands` 45.68%, `MAP_PATH::GetKey` 80.40/81.69%).

## Target / build configuration

- Target `MAP`, DLL, reference `ref/MODULES/MAP.dll`.
- Toolchain: VS6 SP3 default back end; reference module objects carry
  `0x0b/8447`, CRT objects `0x0a/8168`/`0x0b/8168`; fingerprint verdict
  `LIB-DIFF` (missing MASM product `0xc1c7b` only). C++ EH/try-catch present.
- Local working-tree cflags in `tools/recon/targets.json` (uncommitted machine
  configuration, must not be committed):
  `["/Od","/Og","/Oi","/Ot","/Oy","/Ob2","/Gs","/Ow"]`.
  No `/Gy`, no `/GF`, no `/GX`. Removing `/GX` keeps the reference's non-COMDAT
  bodies and EH frames; `/GX` builds drop trivial try/catch and score lower.
- Link flags are the build script defaults (`/OPT:REF`, `/OPT:ICF`); no target
  ldflags override is used.
- Build warning kept intentionally: `9_mapentity.cpp(189): warning C4530`
  (C++ exception handler used without unwind semantics) on `MAP::Init`; this is
  the expected consequence of the reference-matching no-`/GX` configuration.
  Existing C4101/C4244 warnings are also non-errors.
- Source split / layout decisions for matching the reference call and inline
  shape:
  - `8b_worlddata.cpp`: `WorldData` loaders/helpers, keeping `IDF::IDF` and
    `IDF::FindField` out of line instead of `/Ob2`-inline from loaders.
  - `1a_control_ctor.cpp`: `CButton::CButton` and `CEdit::CEdit`, keeping
    `CControl::CControl` out of line.
- Shared definitions: `IDF` lives in `COMMON_H/idf_reader.h` (shared with
    `FANTOMS`); `CControl`/`CButton`/`CEdit` live in `COMMON_H/ui_controls.h`
    (shared with `STATUS`, with `UI_FONT_TYPE` selecting the module font
    wrapper); `CScrollBar` remains MAP-local on the shared base.
  - `7a_uifw_fill.cpp`: `MapFillRect` kept in its own TU so
    `MapLoadLayoutRect`, `MapCreateText`, `MapCreateButton`, and
    `MapCreateTextBox` call it out of line as in the reference.
  - `10_cmainmap4a_gogogo.cpp`: `CMainMap::GoGoGo` kept out of line from
    `ProcessMessage(DWORD,...)` instead of being inlined into it.
  - `WorldData` uses composition (`IDF m_idf` at offset 0) and an explicit
    out-of-line `~WorldData` to match the reference destructor thunk.
  - Simple virtual stubs in `CMainMap`/controls are inline in `MAP.h` so
    linker ICF reproduces shared reference stubs; `ProcessMessage` overloads
    are ordered `LPBYTE` then `DWORD` for vtable slot order.
  - `MAP_PLAYER` layout includes the missing `pad_51C[4]`; `m_55790`/`m_55794`
    are `int m_55790[2]`.
  - `MAP_PATH` has an explicit out-of-line empty destructor (call sites now
    match the reference's folded empty-destructor call shape).
  - `StartNewSector` uses the reference nested try/catch: inner
    `api_core == NULL` path logs `aCmainmapStartn_0`, outer path logs
    `aVoidCmainmapSt`; `MapSailAndEvent` uses inline `(int)x`/`(int)z` casts
    at the reference call sites (repeated `__ftol`), and
    `AttachEditBoxButtons` calls `SetSize(60)` unconditionally as the reference
    does (including on allocation/Setup-failure paths).
  - `CMainMap::EditCallback` / `CMainMap::EditMessagesCallback` contain the reference-shaped
    inlined edit-panel drawing loop rather than a shared out-of-line helper.

## Measured state (final analysis build)

Commands run from repository root:

```powershell
.\tools\recon\build.ps1 -Target MAP
python tools\reccmp\build_debug_vc6.py --target MAP
.\.venv-reccmp\Scripts\reccmp-reccmp.exe --target MAP --nolib ``
    --json reports\reccmp\MAP.json --html reports\reccmp\MAP.html
.\.venv-reccmp\Scripts\reccmp-datacmp.exe --target MAP --all --verbose
.\.venv-reccmp\Scripts\reccmp-verexp.exe --target MAP
.\.venv-reccmp\Scripts\reccmp-vtable.exe --target MAP
python tools\reccmp\annotations_lint.py --strict
python tools\recon\ref_inventory.py --target MAP --check-catalogue reccmp\annotations\MAP.cpp
python tools\recon\blindspots.py --module MAP
python tools\recon\structure_audit.py --module MAP
.\.venv-reccmp\Scripts\python.exe tools\reccmp\update_html.py MAP
```

Results:

| Check | Result |
|---|---|
| `build_debug_vc6.py` `.text` parity | `0x1903a bytes on both sides` (reference `.text` VSIZE `0x1912a`) |
| reccmp Accuracy | **77.95%** |
| reccmp Progress | **77.95%** |
| reccmp Implemented | **100.00% (199 / 199)** |
| `function_count` | 199 (198 FUNCTION markers + automatically paired DLL entry point `0x100128dc`) |
| catalogue markers | 198 FUNCTION, 216 LIBRARY, 8 VTABLE, 667 GLOBAL + 1 STRING |
| perfect function rows | 69 of 199; 130 rows below 100%, 72 below 70% |
| vtables | 8/8, **100% match** (`Entity`, `IDF`, `CMainMap`, `MAP`, `CControl`, `CButton`, `CEdit`, `CScrollBar`) |
| datacmp | **667 variables, 0 issues** (includes BSS markers `g_uiManager` at `0x10020778`, `g_worldData` at `0x10020810`) |
| verexp | empty (no export mismatches) |
| annotation lint `--strict` | clean |
| ref_inventory | 567 bodies: 180 module, 220 library, 167 unknown; all 180 module bodies marked; expected non-module review list only |
| blindspots | inventory 466, annotated 413 at start + 1 interior, documented-unannotated 52, **blind 0 procedures / 0 bytes**, **gap-unexplained 0 (0 non-padding)**, Ghidra 462 procedures / 361 same_start / 105 IDA-only / 0 Ghidra-only |
| structure audit | 1595 starts, 463 IDA starts reached, 424 confirmed, 7 outside-IDA (0 strong), 4026 unexplained bytes / 39 spans; classes: padding 3909B/28s, data 62B/2s, code 27B/1s, unclassified 28B/8s |

## Audit / non-body addresses in the module range

Module range is `0x10001000..0x10011a50` (first module FUNCTION marker through
the first LIBRARY marker in the catalogue). The only non-padding structure-audit
spans there are two artifacts inside already-marked game bodies:

| Address | Bytes / evidence |
|---|---|
| `0x1000d80e..0x1000d80f` | 2-byte `unclassified` span; these are the first two bytes (`89 56`) of the valid instruction `mov [esi+0x48], edx` (`89 56 48`) at `0x1000d80e` inside marked `CButton::Process` (`0x1000d5f0`). Structure-audit walker boundary artifact; real code is implemented in that body. |
| `0x1000e1b7` | 1-byte `unclassified` span; byte `0x10`, the high byte of jump-table pointer `0x1000dff4` (entry at `0x1000e1b4..0x1000e1b7`) in `CEdit::HandleKey`'s table `0x1000e1a0..0x1000e1bb`. Table data, not code. |

Other documented non-body addresses:

| Address | Evidence |
|---|---|
| `0x10007951..0x10007953` | 3-byte NOP padding (`8d 49 00`) before the `CMainMap::ProcessMessage(LPBYTE)` switch table. |
| `0x10007954..0x10007973` | 8-dword jump table (`0x10006ad7, 0x10006cf6, 0x10006d1f, 0x10006d36, 0x10006d5b, 0x10006d72, 0x10006d9b, 0x10006dcb`) for `CMainMap::ProcessMessage(LPBYTE)`; weak structure-only candidate at `0x10007954`. |
| `0x10008eb8..0x10008ecf` | 6-dword jump table (`0x10008e18, 0x10008da1, 0x10008df1, 0x10008db9, 0x10008d86, 0x10008e53`); weak candidates `0x10008eb8`, `0x10008ed0` (case map at `0x10008ed0`). |
| `0x1000d830..0x1000d843` | 5-dword jump table (`0x1000d797, 0x1000d712, 0x1000d67d, 0x1000d623, 0x1000d828`) for `CButton::Process` (`0x1000d5f0`); weak candidate at `0x1000d830`. |
| `0x1000d844..0x1000d93f` | 252-byte switch case map for `CButton::Process`; IDA split as `sub_1000D844`; documented as `UNCOVERED` in catalogue. |
| `0x1000e19d..0x1000e19f` | 3-byte NOP padding (`8d 49 00`) before `CEdit::HandleKey` table. |
| `0x1000e1a0..0x1000e1bb` | 7-dword jump table for `CEdit::HandleKey` (`0x1000e10c, 0x1000e0d1, 0x1000e0f2, 0x1000e065, 0x1000e092, 0x1000dff4, 0x1000e18d`); weak candidate at `0x1000e1a0`. |
| `0x1000e1bc..0x1000e1ef` | 52-byte switch case map for `CEdit::HandleKey`; `0x1000e1f6` is an interior IDA split of marked `CEdit::OnEvent` (`0x1000e1f0`). |
| `0x10019e20..0x1001a120` | 49 MSVC6 compiler-generated exception-handler funclets (10 bytes each, addresses listed in catalogue audit comment); compiler data, not game bodies. |
| `0x10019e1a` and other `coverage.before` gaps | Alignment padding before functions in the module/CRT range (`0x10001093`, `0x10009adb`, `0x1000d34c`, `0x1000d830`, `0x1000e19d`, `0x10019e1a`); documented in catalogue `UNCOVERED` notes. |

Outside the module range (`>= 0x10011a50`) the structure audit's remaining spans
are CRT/library alignment padding, pointer/switch tables, or CRT helper code:
`0x1001506f` is a pointer table following `__output` (`0x1001494e`), `0x10018118`
is a pointer table following `___strgtold12` (`0x10017c77`), and the only
`code`-class span `0x1001825d` (27 bytes) is library `__seh_longjmp_unwind@4`
(marked `LIBRARY`). The seven outside-IDA weak candidates are the four switch
tables above plus `0x1001506f`, `0x10018118`; none is strong and none is game
code.

## Remaining residues

All 199 function rows are implemented and paired (`Implemented` 199/199); no
reference body, handler, or named call is missing. Call-set review and the
low-row diffs show only compiler tie-breaks / source-shape residues: branch
layout, register allocation, stack-frame local layout, x87 float temporaries,
inline/outlining choices, tail-call merging of identical call sequences, and
folded empty-body symbol naming. Key groups:

- `MAP::`scalar deleting destructor`` (17.72%): separate `??1MAP` wrapper and
  out-of-line cleanup calls vs reference's single body with inlined stores and
  folded nullsub; all cleanup calls are present.
- `MAP_PLAYER_TIME::TimeUpdate` (22.54%), `MAP_PLAYER::PlayerUpdate` (26.32%),
  `MAP_PLAYER::GetSkill` (68.57%): loop/register/struct-offset shape; logic and
  counts match. `TimeUpdate` uses structured `updateState` flag + `break` (no
  `goto`/labels); the compiled bytes still match the previous 22.54% row.
- `MAP_2D::~MAP_2D` (23.33%): our compiler emits `call CControl::~CControl`;
  reference inlines the empty base destructor/vptr store. Same destructor chain.
- `MAP_FONT::BlendSurfaces` (26.32%): x87 blend temporaries and EBP/stack frame
  placement.
- `LoadPatterns` (28.69%), `LoadIslands` (43.65%): loop and branch shape plus
  the explicit `MAP_PATH::~MAP_PATH` call whose PDB name differs from the
  reference's ICF-folded `CScrollBar::Update` stub (call count matches).
- `ShowIslandCell` (31.01%): `MessageBoxA` reaches through a loaded pointer in
  both builds; branch/register layout differs. `ShowCell` (34.76%) and
  `GetShipType` (35.76%) are same-shape branch/loop residues.
- `MAP_2D::ProcessEvent` (31.42%), `CMainMap::ProcessPattern` (32.34%),
  `UpdateIslandsLayer` (33.48%), `DrawIslandsFlags` (37.40%), `DrawAnchors`
  (38.05%), `DrawIslands` (41.79%): all handlers/paths present; remaining diff
  is switch/branch tree order and register/stack allocation.
- `CEdit::HandleKey` (37.12%) / `CEdit::Layout` (40.21%): switch/word-wrap and
  local-stack shape.
- `OpenIsland` (39.07%), `Execute` (40.07%), `ProcessMessage(LPBYTE)` (41.15%),
  `ProcessMessage(DWORD,...)` (59.86%), `StartNewSector` (44.78%): try/catch
  local copies, branch order and register shape; `StartNewSector` now has the
  nested catch strings and call count; `ProcessMessage` calls `GoGoGo`
  out-of-line after the source split. Only an extra `__ftol`/register-shape
  residue remains (and in `WaitForTime`, the compiler merges identical
  `SetMessages`/`DrawAnchors` branches; the reference keeps separate copies).
- `MAP_2D::AttachEditBoxButtons` (42.74%): matches reference call semantics
  (unconditional `SetSize`, including failure paths); our compiler shares two
  virtual call sites whereas the reference tail-duplicates four sites. The row
  is lower than the guarded variant but the source matches the reference's
  observable calls and null-failure behavior.
- `MapSailAndEvent` (51.09%): inline `(int)x`/`(int)z` casts now produce the
  reference repeated `__ftol` sites; remaining diff is branch/register layout
  and tail-merged `g_soundApi->PlaySoundByName` call blocks.
- `WaitForTime` (57.78%), `LoadMessages` (73.96%), `LoadSprites` (92.77%):
  destructor-call naming and compiler branch/tail merging; all calls present.
- `MAP_2D::~MAP_2D` / `$CRT_CPP_Initializer(2)` (50.00%): the CRT initializer
  jumps to our `MAP_UI_MANAGER::~MAP_UI_MANAGER` symbol while the reference's
  folded one-byte `ret` survivor is annotated `CScrollBar::Update`; both
  bodies are empty.
- `__DllMainCRTStartup@12` (97.26%): automatic entry point row; two
  `__pRawDllMain` operand-name mismatches only.
- Other sub-75 rows (see table) are verified logic-equivalent register/stack/
  scheduler residues; no row is missing a body, a handler, or a named call.
  `WorldData` loaders: `LoadShips` 97.08%, `LoadCannons` 98.06%,
  `LoadNations` 100%, `LoadOfficers` 97.80%, `LoadItems` 82.26%,
  `LoadSkills` 97.62%, `LoadIslands` 98.99%, `LoadAll` 100%; `WorldData`
  ctor/dtor 100%; `CButton`/`CEdit` ctors 100%; `CMainMap` ctor 74.70%,
  dtor 69.33%.

<details>
<summary>All 123 function rows below 100% matching (final report)</summary>

| Matching | Address | Function |
|---:|---|---|
| 17.72% | 0x10009ae0 | MAP::`scalar deleting destructor' |
| 22.54% | 0x1000b970 | MAP_PLAYER_TIME::TimeUpdate |
| 23.33% | 0x1000ef30 | MAP_2D::~MAP_2D |
| 26.32% | 0x1000f870 | MAP_FONT::BlendSurfaces |
| 28.26% | 0x1000ba90 | MAP_PLAYER::PlayerUpdate |
| 28.69% | 0x10002ba0 | CMainMap::LoadPatterns |
| 31.01% | 0x100039b0 | CMainMap::ShowIslandCell |
| 31.42% | 0x1000f430 | MAP_2D::ProcessEvent |
| 32.34% | 0x100050d0 | CMainMap::ProcessPattern |
| 33.48% | 0x10002a00 | CMainMap::UpdateIslandsLayer |
| 34.41% | 0x10010950 | MapBlitBackground |
| 34.69% | 0x10011340 | MapBlitRectAt |
| 34.76% | 0x10003bf0 | CMainMap::ShowCell |
| 35.76% | 0x10004e60 | CMainMap::GetShipType(int, long, long) |
| 37.12% | 0x1000dfd0 | CEdit::HandleKey |
| 37.40% | 0x10008390 | CMainMap::DrawIslandsFlags |
| 38.05% | 0x100081f0 | CMainMap::DrawAnchors |
| 39.07% | 0x10006420 | CMainMap::OpenIsland(char *, int) |
| 40.07% | 0x100067f0 | CMainMap::Execute |
| 40.21% | 0x1000dae0 | CEdit::Layout |
| 41.15% | 0x10007980 | CMainMap::ProcessMessage(unsigned char *) |
| 41.79% | 0x10007ff0 | CMainMap::DrawIslands |
| 42.35% | 0x10009bc0 | MAP::Init |
| 42.74% | 0x1000f190 | MAP_2D::AttachEditBoxButtons |
| 43.65% | 0x100033b0 | CMainMap::LoadIslands |
| 43.70% | 0x1000a420 | MAP::ProcessMessage |
| 43.82% | 0x10008d30 | CMainMap::ProcessButtonYes |
| 44.78% | 0x100048b0 | CMainMap::StartNewSector |
| 47.06% | 0x10007b80 | CMainMap::GoGoGo |
| 47.30% | 0x10009480 | CMainMap::EditMessagesCallback |
| 47.54% | 0x10009270 | CMainMap::EditCallback |
| 47.76% | 0x10005360 | CMainMap::isEnemy |
| 47.83% | 0x1000e8f0 | MAP_PATH::GetKey(char const *, char const *, char *) |
| 49.61% | 0x1000a290 | MAP::Realize |
| 49.89% | 0x1000e680 | MAP_PATH::ResolveApp |
| 50.00% | 0x10009b80 | $CRT_CPP_Initializer(2) |
| 50.00% | 0x10010c70 | MapFindToken |
| 50.47% | 0x100109f0 | MapLoadImageVariant |
| 50.51% | 0x10008580 | CMainMap::SetMessages |
| 50.60% | 0x1000ee90 | MAP_2D::MAP_2D |
| 51.09% | 0x10005640 | CMainMap::MapSailAndEvent |
| 51.74% | 0x1000b700 | MapCreateTextBox |
| 52.50% | 0x10008fe0 | CMainMap::ButtonCallback |
| 55.52% | 0x10005480 | CMainMap::GetWar |
| 56.54% | 0x1000ea00 | MAP_PATH::GetKey(char const *, char const *) |
| 57.41% | 0x10008a50 | CMainMap::SetReputationMessage |
| 57.78% | 0x10004630 | CMainMap::WaitForTime |
| 57.97% | 0x10010de0 | MapClipScreenRects |
| 58.56% | 0x1000abb0 | MapCreateText |
| 58.82% | 0x10004350 | CMainMap::Realize |
| 59.86% | 0x10007cc0 | CMainMap::ProcessMessage(unsigned long, unsigned long, unsigned long) |
| 60.73% | 0x10003e40 | CMainMap::Start |
| 60.97% | 0x1000e4d0 | MAP_PATH::ResolveTemplate |
| 61.99% | 0x10011820 | MAP_UI_MANAGER::UiDispatch |
| 62.33% | 0x1000ed50 | MAP_PATH::GetPointKey |
| 62.50% | 0x100114a0 | MAP_UI_MANAGER::MAP_UI_MANAGER |
| 63.37% | 0x1000ebe0 | MAP_PATH::GetRectKey |
| 65.06% | 0x10004d40 | CMainMap::GetNationFromLayer |
| 65.35% | 0x10010f30 | MapClipRects |
| 65.47% | 0x100065c0 | CMainMap::OpenIsland(long, long) |
| 65.51% | 0x10010020 | MapDrawText |
| 65.79% | 0x100098b0 | CMainMap::Sail2Island |
| 66.44% | 0x1000d5f0 | CButton::Process |
| 66.67% | 0x1000d4d0 | CButton::Setup |
| 66.67% | 0x10010af0 | MapCreateSurface |
| 67.35% | 0x10008c40 | CMainMap::TryBunt |
| 68.57% | 0x1000bb20 | MAP_PLAYER::GetSkill |
| 68.92% | 0x1000fc50 | MAP_FONT::MAP_FONT |
| 69.33% | 0x10001b60 | CMainMap::~CMainMap |
| 69.57% | 0x1000d300 | CControl::CControl |
| 69.57% | 0x1000fb10 | MAP_FONT::ClipBlit |
| 69.78% | 0x1000fdc0 | MAP_FONT::GetFont |
| 70.02% | 0x10001d30 | CMainMap::Init |
| 70.52% | 0x1000a570 | MapLayoutPositions |
| 72.00% | 0x1000a4f0 | MAP::f5 |
| 72.66% | 0x10001700 | CMainMap::SaveAllFiles |
| 73.96% | 0x10002f90 | CMainMap::LoadMessages |
| 74.32% | 0x10009710 | CMainMap::EditAnchorCallback |
| 74.70% | 0x100015e0 | CMainMap::CMainMap |
| 75.00% | 0x100108d0 | MapRegisterApi2D |
| 75.48% | 0x1000af30 | MapCreateButton |
| 75.61% | 0x100106a0 | CScrollBar::UpdateScrollBar |
| 75.93% | 0x1000efb0 | MAP_2D::CreateButton |
| 76.00% | 0x10010d80 | MapSplitToken |
| 76.11% | 0x10008b50 | CMainMap::TryBuntInSea |
| 76.19% | 0x1000ded0 | CEdit::InputChar |
| 77.12% | 0x10005230 | CMainMap::CalculateOurEnemyHP |
| 77.85% | 0x1000a7a0 | MapParseFormat |
| 78.85% | 0x10001c30 | CMainMap::LoadFlags |
| 80.00% | 0x1000a3a0 | MAP::f4 |
| 80.00% | 0x1000d400 | CControl::SetSize |
| 80.00% | 0x10010a90 | MapReleaseSurfaces |
| 80.75% | 0x10004f80 | CMainMap::GetShipType(int, long) |
| 81.19% | 0x10011540 | MAP_UI_MANAGER::UiRemove |
| 81.48% | 0x1000a140 | MapFillRect |
| 82.26% | 0x1000cb90 | WorldData::LoadItems |
| 82.61% | 0x100117b0 | MAP_UI_MANAGER::UiBringToFront |
| 84.21% | 0x100107e0 | CScrollBar::SetScrollPos |
| 85.00% | 0x100116a0 | MAP_UI_MANAGER::UiMouseMove |
| 87.50% | 0x10010b20 | MapLoadImage |
| 89.13% | 0x1000fd40 | MAP_FONT::~MAP_FONT |
| 89.36% | 0x10008f00 | CMainMap::PressExit |
| 90.91% | 0x100105b0 | CScrollBar::Reset |
| 91.53% | 0x100114c0 | MAP_UI_MANAGER::UiAdd |
| 92.31% | 0x10010920 | MapFileExists |
| 92.77% | 0x10003240 | CMainMap::LoadSprites |
| 92.86% | 0x1000a1a0 | MapLoadLayoutRect |
| 94.29% | 0x100105f0 | CScrollBar::Setup |
| 94.34% | 0x1000f0f0 | MAP_2D::CreateEditBox |
| 94.44% | 0x10001190 | IDF::Open |
| 94.44% | 0x100112e0 | MapBlitRect |
| 94.64% | 0x1000f050 | MAP_2D::CreateTextPanel |
| 95.65% | 0x100042c0 | CMainMap::Stop |
| 95.65% | 0x100111d0 | MapBlitImageRaw |
| 95.74% | 0x100110b0 | MapBlit |
| 95.92% | 0x10011140 | MapBlitImage |
| 96.08% | 0x10011250 | MapBlitClipped |
| 96.30% | 0x100113c0 | MapBlitScaled |
| 96.47% | 0x100099f0 | CMainMap::EditIslandCallback |
| 96.47% | 0x100115c0 | MAP_UI_MANAGER::UiUpdate |
| 96.67% | 0x10011460 | MapBlitRects |
| 97.25% | 0x1000dd60 | CEdit::Update |
| 97.26% | 0x100128dc | __DllMainCRTStartup@12 |
| 97.56% | 0x10006770 | CMainMap::CalculateCrewSalary |
| 97.92% | 0x10004550 | CMainMap::CheckCell |
| 98.88% | 0x1000dcd0 | CEdit::SetText(char *) |
| 98.99% | 0x1000d970 | CEdit::Setup |

</details>

## Doubts / notes for integration

- `tools/recon/targets.json` MAP cflags are a local working-tree edit (needed
  for this measured build) and are intentionally not staged/committed. The
  target cannot be rebuilt with the same scores from a clean clone unless that
  cflags row is applied by the integration owner.
- First-pass functional identity is complete per the acceptance rules
  (`Implemented` 199/199, datacmp 0, vtables 100%, verexp empty, blindspots and
  structure audit documented). Accuracy is 77.95%, not 100%; MAP remains
  IN PROGRESS until reccmp closure. No `plan.md` / `docs/INDEX.md` edits were
  made by this target pass.
- `AttachEditBoxButtons` intentionally reproduces the reference's unconditional
  `SetSize(60)` calls on failure paths (which would fault on null in the
  reference too); this is a source-fidelity choice, not a safety fix.
- `MAP_PATH::~MAP_PATH` and `MAP_UI_MANAGER::~MAP_UI_MANAGER` are empty
  out-of-line bodies; actual linker/PDB survivor names for folded `ret` stubs
  can differ by object order. The calls and behavior match; only the symbol
  name row is residual.
- The `WorldData` BSS global markers `g_uiManager`/`g_worldData` were added at
  reference addresses `0x10020778`/`0x10020810` to resolve CRT initializer
  references; datacmp matches both (667 variables, 0 issues). 


Naming recheck in `CMainMap::ProcessButtonYes` (2026-12-21): `m_repairCost`
was a naming-audit error. `mapparam.ini` messages 6 and 32 (`Mapparammessage6`
and `MapMessageWeekMoney`) are the monthly/weekly crew payment ("time to pay
the crew ... %d gold") and `CalculateCrewSalary()` (formerly `UpdatePlayerHP()`)
supplies that payment sum, so the field is now `m_crewSalary` and the local is
`salary`. The `gold` local
matches `g_player->m_gold` (STATUS/TOWN `t_gold`/`s_gold*` strings confirm
the currency is gold).

## MAP_PLAYER::GetGoods functional identity and naming recheck (2026-12-22)

REA IDA/Ghidra at `0x1000BA20` (`0x1000BA20..0x1000BA80`, 97 bytes) confirms
the complete body: if `m_goodsNames` (`+0xA58`) is non-null, walk the 128
entries as `esi = offset` (`+0x20` per entry, up to `0x1000`) and `edi = index`,
check the computed entry pointer for null again, compare with
`__strcmpi(name, entry)`, bounds-check `index` (`< 0 || >= 0x80`), and return
`m_goods[index]` (`this+0x560`); all failure paths return 0. The previous
`char (*m_goodsNames)[0x20]` field type and `const char *entry` local lowered to
`mov ecx,[ebx+0xA58]; mov eax,esi; add eax,ecx` without the reference's
address test. Making `m_goodsNames` a byte pointer and using the direct
`m_goodsNames + offset` expression in both places (the same fix as
`CORE_PLAYER::GetGoods`) lets C2 CSE the address into EAX and preserve the
`test`, and the row is now 100.00%. Naming recheck: the canonical decorated
symbol `?GetGoods@MAP_PLAYER@@QAEHPBD@Z` confirms `int __thiscall
MAP_PLAYER::GetGoods(const char *)`; no reference DLL/trace string mentions
`GetGoods`, so the semantic parameter name `name` and exact signature are
kept.

## MAP_PATH::GetText functional identity and naming recheck (2026-12-22)

REA IDA/Ghidra at `0x1000EB20` (`0x1000EB20..0x1000EBA5`, 133 bytes) confirms
the complete body: if `text` is non-null, call `ResolveTemplate(text)`, copy
`text` into `m_value` (`+0x100`), clear `text[0]`, then walk `m_value[readPos]`
converting the `\n` two-byte sequence to newline and copying the remaining
bytes to `text[writePos++]` until `readPos < strlen(m_value)`, finally
terminating `text[writePos]`. Moving the post-write increment into each branch
and declaring `writePos` before `readPos` reproduces the reference's two branch
increments and initial register/instruction schedule; the row is now 100.00%
and `datacmp` remains 0 issues. Naming recheck: the canonical decorated symbol
`?GetText@MAP_PATH@@QAEXPAD@Z` confirms `void __thiscall MAP_PATH::GetText(char *)`;
no reference DLL/trace string mentions this method (`GetTextExtentPoint32A` is
the unrelated GDI import), so the semantic parameter name `text` is kept.

## MAP_UI_MANAGER::UiMouseMove functional identity and naming recheck (2026-12-22)

REA IDA/Ghidra at `0x100116A0` (`0x100116A0..0x1001176A`, 202 bytes) confirms
the complete body: return 1 when `count <= 0`; call `MapGetCursor(&pt)`; scan
`widgets[target]` (`target` starts at 0) computing its offset screen rect and
stopping on `PtInRect(&rc, pt) || m_modal`; if the scan reaches `count`, set
`target = -1`; then `if (active >= 0) target = active; if (active < 0 &&
pressed >= 0) target = pressed; if (target >= 0)
widgets[target]->Execute(delta); return 1;`. The reference shares the
loop-exhaustion/zero-count path into `or edi, -1` and pushes `ebp/esi/edi`
together after the early return; a `for` with a post-loop `if (target ==
count)` kept an extra compare and pushed `ebp/esi` inside the loop preheader.
Writing the scan as a bounded `for (;;)` with the `target >= count` check and
`target = -1; break;` at the top of the body, plus two independent `if`s for
`active`/`pressed`, reproduces the reference CFG, register assignment and
instruction sequence without `goto`; the row is now 100.00% and `datacmp`
remains 0 issues (682 variables). Naming recheck: the canonical decorated
symbol `?UiMouseMove@MAP_UI_MANAGER@@QAEHH@Z` confirms `int __thiscall
MAP_UI_MANAGER::UiMouseMove(int)`; no reference DLL/trace string mentions
`UiMouseMove`, and the parameter `delta` matches the caller's mouse-move delta
passed to `Execute`, so the semantic name is kept.

## CMainMap::LoadAnchors functional identity and naming recheck (2026-12-22)

REA/reccmp at `0x100037E0` (`0x100037E0..0x10003950`) confirms the complete body
matches instruction-for-instruction (100.00%, empty diff): construct
`MAP_PATH`, read the anchor count, loop `n < m_anchorCount` formatting the key,
reading the anchor value, parsing the island and splitting the quoted position,
then delete the path; the catch blocks log `g_logLoadAnchors` and rethrow. The
earlier 99.00% row was only the `delete path` call naming the ICF-folded empty
stub: the current analysis PDB exposes the public
`?Update@CScrollBar@@UAEXXZ` at that folded stub, so the annotation now matches
and both call operands resolve identically. Naming recheck: the reference string
`g_logLoadAnchors` is `"void CMainMap::LoadAnchors()"` and the canonical
decorated symbol `?LoadAnchors@CMainMap@@QAEXXZ` confirms
`void __thiscall CMainMap::LoadAnchors(void)`; no parameter list or name change
is needed.

## MAP_PATH::GetRectKey functional identity and naming recheck (2026-12-22)

REA IDA at `0x1000EBE0` (`0x1000EBE0..0x1000ED4C`, 367 bytes) confirms the
complete body: the inlined `GetKey(app, key)` loads `m_value` (`+0x100`) via
`GetPrivateProfileStringA(app, key, g_empty2, out, 0x400, m_path)`, calls
`ResolveTemplate(out)` and `ResolveApp(app, out)`, then the inlined
`ExpandLanguage` expands `m_language` (`+0x600`) into a local `0x400` buffer
and copies it back with `strcpy`, followed by `sscanf("%d,%d,%d,%d", ...)` and
the four float-scaled `(int)` stores. Making `ExpandLanguage` `static __inline`
keeps the reference's full inline at all callers (the body is at the VC6
auto-inline size threshold when out of line), and the `g_empty2` marker at
`0x10055A48` resolves the `lpDefault` operand; `GetRectKey` is now 100.00%
(exact 367-byte body match) and `GetKey(char const *, char const *)` /
`GetPointKey` also reach 100.00%. `datacmp` remains 0 issues (683 variables).
Naming recheck: the canonical decorated symbol
`?GetRectKey@MAP_PATH@@QAEXPBD0PAHMM@Z` confirms `void __thiscall
MAP_PATH::GetRectKey(const char *, const char *, int *, float, float)`; no
reference string mentions `GetRectKey` or `ExpandLanguage`, so the semantic
parameter names are kept.

## MAP_PATH::GetKey(char const *, char const *, char *) functional identity and naming recheck (2026-12-22)

REA IDA at `0x1000E8F0` (`0x1000E8F0..0x1000E9F4`, 260 bytes) confirms the
complete body: `GetPrivateProfileStringA(app, key, byte_10055A44, out, 0x400,
m_path)` into the caller buffer, `ResolveTemplate(out)`, `ResolveApp(app, out)`,
then the inlined `ExpandLanguage` loop expanding `$` from `m_language` (`+0x600`)
into a local `0x400` buffer and copying it back with `strcpy`. The only
remaining diff was the `lpDefault` operand at `0x1000e917`: the reference pushes
`0x10055A44`, our build pushed `g_empty1`, and the catalogue had no marker at
that address, so reccmp reported `<OFFSET1>`. Adding `GLOBAL: MAP 0x10055A44`
for `g_empty1` (the 4-byte zero buffer immediately before `g_empty2` at
`0x10055A48`) resolves the operand and the row is now 100.00%; `datacmp` remains
0 issues (684 variables). Naming recheck: the canonical decorated symbol
`?GetKey@MAP_PATH@@QAEXPBD0PAD@Z` confirms `void __thiscall
MAP_PATH::GetKey(const char *, const char *, char *)`; no reference string
mentions `GetKey`, so the parameter names are kept.

## MAP::Realize functional identity and naming recheck (2026-12-23)

REA IDA at `0x1000A3A0` (`0x1000A3A0..0x1000A412`, 114 bytes) confirms the
complete body: `MapGetCursor(&pt)`, then when `g_player` is non-null
`g_uiManager.UiUpdate()`, `MapBlitImage(-2, g_screenSurface, 0, 0, 0)`, and
`MapBlitImage(-2, g_cursorTex[g_cursorIndex], g_cursorOffsetX + pt.x,
g_cursorOffsetY + pt.y, 1)`; return 1. The source already matched the
instruction stream; the 83.33% score came from five unmarked data operands
(`<OFFSET#>`): adding `GLOBAL` markers for `g_cursorTex` (`0x100207D0`),
`g_cursorOffsetX` (`0x10054094`), `g_cursorOffsetY` (`0x10054098`),
`g_cursorIndex` (`0x10055544`) and `g_screenSurface` (`0x100555F4`) resolves
them and the row is now 100.00%. Datacmp also showed the reference's
`g_screenSurface` is an uninitialized (zero) BSS word while the source
initialized it to -1; changed it to 0 (reference `MAP::Init` still assigns -1
at runtime), and `datacmp` is 0 issues (689 variables). Naming recheck: the
canonical decorated symbol `?Realize@MAP@@UAEJKJ@Z` confirms
`long __thiscall MAP::Realize(dword, long)`; no reference string mentions this
method under another name, so the semantic name and placeholder parameters are
kept (matching plan decision 12 for Entity slot 4).
