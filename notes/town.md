# TOWN.dll - reconstruction notes (first pass)

## Target / build configuration

- Target `TOWN`, DLL, reference `ref/MODULES/TOWN.dll`.
- Toolchain: default SP3 path (`SD1_TC` unset); reference module objects carry
  `0x0b/8447` (19 module objects). `toolchain_fingerprint.py --target TOWN`
  reports **LIB-DIFF**, not `MISMATCH`: reference has 19 module objects and
  three `0x0c/7291` library entries; our tree has 18 module objects and no
  `0x0c/7291` object (source split difference). Compiler/back-end is the same
  SP3 8447 set and CRT is RTM 8168.
- `tools/recon/targets.json` TOWN entry needed during reconstruction:
  `"libs": []`, `"cflags": ["/Od","/Og","/Oi","/Ot","/Oy","/Ob2","/Gs","/Ow"]`.
  `targets.json` is not committed by this target; the lead should apply the
  TOWN cflags entry.
- Source split in `sd1_source/TOWN/`:
  - `TOWN.cpp` - `CreateEntity`, `TOWN` entity (`Init`, `Realize`, `f4`,
    `ProcessMessage`, `f5`, destructor), `TWN_SwitchScreen`, `TWN_SetTime`,
    `TWN_NullSub1`.
  - `a_idf.cpp` - `TWN_IDF`.
  - `b_data.cpp` - `TWN_DATA` constructors/destructor, all IDF loaders,
    `FindShip`/`FindNation`, `TWN_FindShipIndex`.
  - `b_fill.cpp`, `b_layout.cpp` - `TWN_FillRect`, layout rect helpers.
  - `c_control.cpp`, `c_widget.cpp`, `c_win.cpp`, `e_editbox.cpp` - controls,
    buttons, text panels, window/messagebox, edit box.
  - `d_path.cpp` - `TWN_PATH` (0x700-byte object with 0x400 key buffers),
    token/URI helpers.
  - `e_2d.cpp`, `f_font.cpp` - 2D manager, UI manager, font/text drawing.
  - `g_uifw.cpp` - format/layout parsing and text/button factories.
  - `shipyard.h/.cpp` - `TWN_SHIPYARD`, `TWN_GAME_SHIP` field methods and
    shipyard callbacks.
  - `trade.h/.cpp` - `TWN_TRADE` and trade callbacks.
  - `TOWN.h`, `TOWN_strings.h`, `z_strings.cpp`, `z_extra.cpp`,
    `z_globals.cpp` - module interfaces, all 720 named reference strings,
    unnamed punctuation/format strings, and all module globals/initial values.

## Measured state (final analysis build, default SP3 toolchain)

Commands run from repository root:

```powershell
.\tools\recon\build.ps1 -Target TOWN
.\.venv-reccmp\Scripts\python.exe tools\reccmp\build_debug_vc6.py --target TOWN
.\.venv-reccmp\Scripts\reccmp-reccmp.exe --target TOWN --nolib `
    --json reports\reccmp\TOWN.json --html reports\reccmp\TOWN.html
.\.venv-reccmp\Scripts\reccmp-datacmp.exe --target TOWN --all --verbose
.\.venv-reccmp\Scripts\reccmp-verexp.exe --target TOWN
.\.venv-reccmp\Scripts\reccmp-vtable.exe --target TOWN
python tools\reccmp\annotations_lint.py --strict
python tools\recon\blindspots.py --module TOWN
python tools\recon\structure_audit.py --module TOWN
.\.venv-reccmp\Scripts\python.exe tools\reccmp\update_html.py TOWN
```

Results:

| Check | Result |
|---|---|
| `build_debug_vc6.py` `.text` parity | `0x1891a bytes on both sides` |
| reccmp Accuracy | **83.12%** |
| reccmp Progress | **83.12%** |
| reccmp Implemented | **100.00% (211 / 211)** |
| `function_count` | 211 (210 `FUNCTION` markers + automatically paired DLL entry point) |
| perfect function rows | 103 of 211 (108 rows below 100%) |
| vtables | 10/10, **100% match** (`Entity`, `TWN_IDF`, `TWN_WINDOW`, `TWN_SHIPYARD`, `TOWN`, `TWN_TRADE`, `TWN_CONTROL`, `TWN_BUTTON`, `TWN_TEXTPANEL`, `TWN_EDITBOX`) |
| datacmp | **860 variables, 0 issues** |
| verexp | empty (no export mismatches) |
| annotation lint `--strict` | clean (exit 0) |
| blindspots | inventory 392, annotated 386 at start + 1 interior, documented-unannotated 5, **blind 0 procedures / 0 bytes**, **gap-unexplained 0 (0 non-padding)**, Ghidra 314 procedures / 314 same-start / 78 IDA-only / 0 Ghidra-only, outside-IDA 7 starts **0 strong** |
| structure audit | **0 strong** structure-only starts; module range 0x10001000..0x10012150 has only the documented padding/table spans below; all other spans are CRT/library at/after 0x10012150; whole-binary unexplained 2948B/37 spans (35 in CRT/library region) |
| update_html | `TOWN.html` (nolib) and `TOWN_full.html` (full) generated ok |

Build warnings (expected, matching reference shapes):
`f_font.cpp(399) C4806` (`(flags2 & 1) == 0 | 4` DrawText flag expression) and
`g_uifw.cpp(33) C4700` (`center` uninitialized fallback in text block layout).

## Layout and reconstruction notes

- Object sizes verified with the VC6 compiler: `TWN_IDF 0x222C0`,
  `TWN_DATA 0x33884`, `TWN_FONT 0x9FD6C`, `TWN_PATH 0x700`,
  `TWN_WINDOW 0x9B4`, `TWN_2D 0x838`, `TWN_UI_MANAGER 0x50`,
  `TWN_CONTROL 0x17C`, `TWN_BUTTON 0x198`, `TWN_TEXTPANEL 0x39D4`,
  `TWN_EDITBOX 0x1BC`, `TWN_TRADE 0x10218`, `TWN_SHIPYARD 0x177C8`,
  `TWN_GAME_SHIP 0xA5C`, `TWN_REGION_ENTRY 0x314`.
- `TWN_DATA` contains `TWN_IDF m_idf` at offset 0 and has a non-virtual
  destructor (`jmp TWN_IDF::~TWN_IDF`); `TWN_IDF` keeps its virtual deleting
  destructor + `Open` vtable.
- `TWN_GAME_SHIP` needs `pad_3D4` between `items[128]` and `field_3D8` so
  `field_3D8` is at +0x3D8, `islandName` +0x468, `filename` +0x4F8,
  `field_83C` +0x83C, `field_860` +0x860 and `field_A40` +0xA40.
  The four methods `FleetRemove`, `UpdateCrew`, `FleetAssign`, `TWN_ShipCalc`
  are plain thiscall members (`ecx=ship`, stack arg, `retn 4`); a `__fastcall`
  member would move the argument to `edx` and is wrong.
- `TWN_TRADE` has 21 `TWN_UI_FORMAT` slots at +0x60.. and 64 title slots
  at +0x22D0; `m_goods[32]` starts +0xA570 (stride 0x288); `m_2d` +0x10214;
  `m_goodsSurface` +0xA168. `TWN_SHIPYARD` has `m_2d` +0x17498; its
  17 button slots start +0x9B6C, 64 title descriptions +0xBA3C, stat
  descriptors +0x14018.
- `TWN_PATH` constructors/keys use `m_value[0x400]` buffers (0x700 object);
  `ResolveText` at 0x1000F270 is TOWN's extra path helper.
- `0x1000DFF0` is `TWN_TEXTPANEL::SetLineHeight(int)` (out-of-line method,
  writes `m_lineHeight`/`m_visibleLines`); it is called from `TWN_TRADE::Create`.
- `TWN_TEXTPANEL::OnEvent` starts at 0x1000E710 (35 bytes); IDA's split at
  0x1000E716 is the interior after the leading `mov eax,[ecx+0x1990]`.
- `0x1000E9D0` (`nullsub_1`) and `0x10010DF0` (`nullsub_4`) are folded empty
  bodies in the reference; they are catalogued as `TWN_EDITBOX::GetCallback`
  and `TWN_EDITBOX::SetActive` respectively (as in the RANSACK catalogue).
- `0x10007BD0` and `0x10007BF0` are the compiler-generated `$E4` / `$E2`
  initializer/atexit thunks for the global `unk_1001DC20` UI manager.
- `TWN_SetTime` (0x10012414) is a module body that lands inside the reference
  CRT address range between `_sprintf` and `_rand`; it is catalogued at its
  own address as `?TWN_SetTime@@YAHH@Z`.
- The reference `dword_1001D030` has static initial value 1 (not 0); datacmp
  initially flagged this and it is fixed in `z_globals.cpp`.

## Non-game spans and audit evidence

The reference module code range is `0x10001000..0x10012150` (first module
marker to first CRT `LIBRARY` marker); `TWN_SetTime` at 0x10012414 is the lone
module body after that boundary.

| Address | Byte evidence / reason |
|---|---|
| `0x10001c01` | 3-byte `8d 49 00` NOP alignment after `TWN_WINDOW::Input`. |
| `0x10001c04..0x10001c17` | 5-dword switch jump table for `TWN_WINDOW::Input` (`0x10001bdc` is the last pointer); `0x10001c17` is its trailing `0x10` high byte, structure-audit `unclassified` only because it cannot begin an instruction. |
| `0x10001c18` | 40-byte switch case map for `TWN_WINDOW::Input`; IDA split as `sub_10001C18`, table data. |
| `0x1000cc38` | Gap after `TWN_TRADE::Input`; contains the `TWN_TRADE::ResetTradeMode` body at 0x1000ccb0 (marked) and the switch case map at 0x1000cc60. |
| `0x1000cc60` | 80-byte switch case map for `TWN_TRADE::Input`; table data. |
| `0x1000dd50..0x1000dd63` | 5-dword switch jump table for `TWN_BUTTON::Process`; `0x1000dd63` is the trailing `0x10` high byte of the last pointer, table data (structure-audit `unclassified` only because it cannot begin an instruction). |
| `0x1000dd64` | 252-byte switch case map for `TWN_BUTTON::Process`; table data. |
| `0x1000e6bd` | 3-byte alignment padding after `TWN_TEXTPANEL::HandleKey`. |
| `0x1000e6c0..0x1000e6db` | 7-dword pointer table for `TWN_TEXTPANEL::HandleKey`/`Process`. |
| `0x1000e6dc` | 58-byte switch case map for `TWN_TEXTPANEL::Process` (IDA span extends through the first 6 bytes of OnEvent). |
| `0x1000e716` | Interior IDA split (`sub_1000E716`) of `TWN_TEXTPANEL::OnEvent` whose real start 0x1000e710 is marked `FUNCTION`. |
| `0x100125ad` | CRT/library alignment padding before 0x100125b0, outside the module range. |

`structure_audit.py --module TOWN` reports in the module range only:
`0x10001c01` (3B padding), `0x10001c17` (1B trailing table high byte),
`0x1000dd63` (1B trailing table high byte), `0x1000e6bd` (3B padding).
The whole-binary `code` span is `0x10018ef1` (27B, in the CRT/library region),
not module code. `structure_only_strong: []`; outside-IDA weak starts are
`0x10001c04`, `0x1000cc38`, `0x1000d56c`, `0x1000dd50`, `0x1000e6c0`,
`0x10014f92`, `0x10017848` (switch/pointer-table starts and CRT-region
starts, none strong).

## Inventory and catalogue

`ref_inventory.py --target TOWN` reports 392 bodies: 182 module, 180 library,
30 unknown. The catalogue marks all 210 game/unknown bodies (including
`0x1000e710` and the two folded empty bodies) and 177 CRT `LIBRARY` bodies;
`DllEntryPoint` is left for reccmp's automatic entry-point pairing and
documented `UNCOVERED`. The five documented-unannotated inventory bodies are
the four switch-table blocks and the `0x1000e716` interior split above.
`--check-catalogue` reports no missing module body.

## Remaining residues (first pass)

All 211 reference functions are implemented and paired (`Implemented 211/211`);
the remaining accuracy gap is instruction-level codegen (103 rows exact, 56
rows below 70%, 52 between 70% and 100%). No row is missing a body, handler or
statement: every low row was checked against its reference diff. The residue
classes are:

1. **Frame pointer / omitted hardware `rdtsc`**: the project flags include
   `/Oy`, so our functions omit `push ebp/mov ebp,esp` where the reference uses
   a frame pointer; `TOWN::f4` also omits the non-behavioural inline `rdtsc`
   (style forbids intrinsics; same treatment as SEA). Removing `/Oy` dropped
   average instruction similarity from 0.788 to 0.653 in a probe, so the
   RANSACK flags are kept.
2. **Compiler scheduling / branch layout / register allocation** in the shared
   UI framework port (the same kind of residues as RANSACK pass 3):
   `TOWN::Realize`, `ProcessMessage`, `TWN_SwitchScreen`, `TWN_DrawTextBlock`,
   `TWN_CreateTextBox`, `TWN_2D::ProcessEvent`, `TWN_FONT::BlendSurfaces`,
   `TWN_TEXTPANEL::Layout`, `TWN_PATH` helpers, and the `TWN_UI_MANAGER`
   dispatch methods. Diffs show the same branches/handlers with reordered
   blocks/registers.
3. **Helper inlining / float transcription in the new trade and shipyard
   code**: `TwnTradeEditNotify` expands the complete `SelectGoodsRow` body
   (reference calls 0x1000D720); `TwnTradeButtonNotify` expands
   `ResetTradeMode`/`DrawRowAdjust`/`ChangeQuantity`/sound helpers;
   `TWN_TRADE::CalcShipWeight` uses double casts transcribed from IDA where
   the reference uses single-precision x87 sequences (behaviorally identical
   for the integer/fixed-point ranges); shipyard callbacks similarly inline
   small accessors. No missing branches or handlers.
4. **Folded empty destructor thunk**: `$E2` at 0x10007BF0 jumps to the
   reference's shared `nullsub_1`; our no-`/Gy` build jumps to the separate
   empty `TWN_UI_MANAGER::~TWN_UI_MANAGER` symbol (same `ret` body), hence
   50.00% on that 10-byte row. A `/Gy` probe folded the empties and reduced
   `.text` (0x186fa vs 0x1857a), but broke vtable/function pairing because
   ICF retained different public names; `/Gy` is therefore not used.
5. **Reference `MESSAGE_HEAD` local copies**: `TWN_SHIPYARD::OnNotify` was
   changed to copy the header like the reference (raising it from 46.67% to
   100.00%); other message handlers keep their copied-head shape.

Rows below 70% (all verified as above):

| Address | Function | Match |
|---|---:|---:|
| 0x10001f50 | `TWN_WindowButtonNotify` | 60.44% |
| 0x10002220 | `TWN_GAME_SHIP::UpdateCrew` | 51.46% |
| 0x10002380 | `TWN_GAME_SHIP::FleetAssign` | 57.50% |
| 0x10002400 | `TWN_GAME_SHIP::TWN_ShipCalc` | 55.88% |
| 0x10004cc0 | `TWN_SHIPYARD::Show` | 60.23% |
| 0x10005270 | `TWN_GetRigPercent` | 60.00% |
| 0x10005310 | `TWN_SHIPYARD::UpdateCost` | 58.71% |
| 0x100056c0 | `TWN_SHIPYARD::UpdateMode` | 60.78% |
| 0x10005c00 | `TWN_SHIPYARD::SelectItem` | 64.27% |
| 0x10006830 | `TWN_SHIPYARD::MouseMove` | 51.49% |
| 0x10006940 | `TWN_SHIPYARD::Input` | 56.92% |
| 0x10006ba0 | `TWN_SHIPYARD::ApplyRepair` | 42.14% |
| 0x10006e10 | `TWN_SHIPYARD::SelectShip` | 40.00% |
| 0x10006fa0 | `TWN_ShipyardButtonNotify` | 33.77% |
| 0x10007710 | `TWN_ShipyardEditNotify` | 46.30% |
| 0x10007860 | `TWN_ShipyardEditBuyNotify` | 37.11% |
| 0x10007a00 | `TWN_ShipyardSumNotify` | 37.21% |
| 0x10007b00 | `TWN_ShipyardDialogCallback` | 60.32% |
| 0x10007bf0 | `$E2` (`$CRT_CPP_Initializer(2)`) | 50.00% |
| 0x10008410 | `TWN_SwitchScreen` | 56.60% |
| 0x10008460 | `TOWN::Realize` | 46.00% |
| 0x10008850 | `TOWN::ProcessMessage` | 37.44% |
| 0x1000a050 | `TWN_DrawTextBlock` | 45.26% |
| 0x1000a420 | `TWN_CreateTextBox` | 60.50% |
| 0x1000b2e0 | `TWN_TRADE::GenerateGoods` | 60.55% |
| 0x1000be20 | `TWN_TRADE::BuildGoodsOverlay` | 43.15% |
| 0x1000c070 | `TWN_TRADE::DrawRowAdjust` | 44.95% |
| 0x1000c270 | `TWN_TRADE::CalcShipWeight` | 14.93% |
| 0x1000c350 | `TWN_TRADE::DrawGoodsRows` | 42.94% |
| 0x1000c7f0 | `TWN_TRADE::MouseMove` | 69.04% |
| 0x1000c9b0 | `TWN_TRADE::Input` | 45.01% |
| 0x1000cdb0 | `TWN_TRADE::ChangeQuantity` | 53.85% |
| 0x1000cfc0 | `TwnTradeButtonNotify` | 10.36% |
| 0x1000d5c0 | `TwnTradeTextDraw` | 44.76% |
| 0x1000d7d0 | `TwnTradeEditNotify` | 24.72% |
| 0x1000d820 | `TWN_CONTROL::TWN_CONTROL` | 69.57% |
| 0x1000d9d0 | `TWN_BUTTON::Setup` | 66.67% |
| 0x1000db10 | `TWN_BUTTON::Process` | 66.44% |
| 0x1000e010 | `TWN_TEXTPANEL::Layout` | 38.12% |
| 0x1000e4f0 | `TWN_TEXTPANEL::HandleKey` | 68.51% |
| 0x1000e910 | `TWN_FindToken` | 50.00% |
| 0x1000eac0 | `TWN_PATH::ResolveTemplate` | 58.06% |
| 0x1000ec70 | `TWN_PATH::ResolveApp` | 59.91% |
| 0x1000f4a0 | `TWN_PATH::GetIntList` | 69.57% |
| 0x1000f900 | `TWN_2D::AttachEditBoxButtons` | 42.74% |
| 0x1000fba0 | `TWN_2D::ProcessEvent` | 31.42% |
| 0x1000ffe0 | `TWN_FONT::BlendSurfaces` | 32.06% |
| 0x10010280 | `TWN_FONT::ClipBlit` | 69.57% |
| 0x10010530 | `TWN_FONT::GetFont` | 69.78% |
| 0x10010790 | `TWN_DrawText` | 66.77% |
| 0x100111a0 | `TWN_LoadImageVariant` | 50.47% |
| 0x10011580 | `TWN_ClipScreenRects` | 44.76% |
| 0x100116d0 | `TWN_ClipRects` | 49.62% |
| 0x10011a40 | `TWN_BlitImageRect` | 36.73% |
| 0x10011ba0 | `TWN_UI_MANAGER::TWN_UI_MANAGER` | 62.50% |
| 0x10011f20 | `TWN_UI_MANAGER::UiDispatch` | 61.99% |

This is a first-pass functional-identity state; the target remains IN
PROGRESS until reccmp closure (Accuracy/Progress 100.00%).
