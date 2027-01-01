# TOWN.dll - reconstruction notes

## Target / build configuration

- Target `TOWN`, DLL, reference `ref/MODULES/TOWN.dll`.
- Toolchain: default SP3 path (`SD1_TC` unset); reference module objects carry
  `0x0b/8447` (19 module objects). `toolchain_fingerprint.py --target TOWN`
  reports **LIB-DIFF**, not `MISMATCH`: reference has 19 module objects and
  three `0x0c/7291` library entries; our tree has 19 module objects and no
  `0x0c/7291` object. Compiler/back-end is the same
  SP3 8447 set and CRT is RTM 8168.
- `tools/recon/targets.json` TOWN entry:
  `"libs": []`, `"cflags": ["/Od","/Og","/Oi","/Ot","/Oy","/Ob2","/Gs","/Ow"]`
  and `"file_cflags": {"/Gy" for d_path.cpp, e_2d.cpp, e_editbox.cpp, TOWN.cpp}`.
  `tools/recon/build.ps1` compiles per-file `file_cflags` in separate `cl`
  invocations. This reproduces the reference's two folded empty-body groups:
  inline COMDAT-ANY `Noop`/`TWN_CONTROL::Update`/`TWN_CONTROL::OnEvent`, and
  `/Gy` COMDAT-NODUPLICATES `TWN_PATH::~TWN_PATH`,
  `TWN_UI_MANAGER::~TWN_UI_MANAGER`, `TWN_EDITBOX::Update`,
  `TWN_NoopCallback`. Leaving `/Gy` global would also fold unrelated identical
  bodies (`Activate`, `AlwaysOne`, `NoopArg`, `SetActive`) and drop inlined
  `FleetRemove`/`FleetAssign`, which the reference keeps separate.
- Source split in `sd1_source/TOWN/`:
  - `TOWN.cpp` - `CreateEntity`, `TOWN` entity (`Init`, `Realize`, `f4`,
    `ProcessMessage`, `f5`, destructor), `TWN_SwitchScreen`,
    `TWN_NullSub1`.
  - `a_idf.cpp` - `TWN_IDF`.
  - `b_data.cpp` - `TWN_DATA` constructors/destructor, all IDF loaders,
    `FindShip`/`FindIsland`, `TWN_FindShipIndex`.
  - `b_fill.cpp`, `b_layout.cpp` - `TWN_FillRect`, layout rect helpers.
  - `c_control.cpp`, `c_widget.cpp`, `c_win.cpp`, `e_editbox.cpp` - controls,
    buttons, text panels, window/messagebox, edit box.
  - `d_path.cpp` - `TWN_PATH` (0x700-byte object with 0x400 key buffers),
    token/URI helpers.
  - `e_2d.cpp`, `f_font.cpp` - 2D manager, UI manager, font/text drawing.
  - `g_uifw.cpp` - format/layout parsing and text/button factories.
  - `shipyard.h/.cpp` - `TWN_SHIPYARD`, `TWN_GAME_SHIP` field methods and
    shipyard callbacks.
  - `trade.h/.cpp`, `trade_internal.h`, `trade_callbacks.cpp` - `TWN_TRADE`
    and its callbacks (split so VC6 does not inline the callbacks into the
    trade methods).
  - `TOWN.h`, `TOWN_strings.h`, `z_strings.cpp`, `z_extra.cpp`,
    `z_globals.cpp` - module interfaces, remaining string globals/tables
    (`g_strButtonImageSuffixes`, `g_frameLineNames`, `g_strDecorNames`,
    `g_strJonhGorynuch`, kept `g_strResourceIniTownIni`), unnamed punctuation
    globals, and module globals/initial values; the other 750 named module
    strings are direct literals at use sites.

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
| `build_debug_vc6.py` `.text` parity | `0x1862a bytes on both sides` |
| reccmp Accuracy | **93.51%** |
| reccmp Progress | **93.51%** |
| reccmp Implemented | **100.00% (210 / 210)** |
| `function_count` | 210 (209 `FUNCTION` markers, 210 report rows) |
| perfect function rows | 173 of 210 (37 rows below 100%, 25 below 70%) |
| vtables | 10/10, **100% match** (`Entity`, `TWN_IDF`, `TWN_WINDOW`, `TWN_SHIPYARD`, `TOWN`, `TWN_TRADE`, `TWN_CONTROL`, `TWN_BUTTON`, `TWN_TEXTPANEL`, `TWN_EDITBOX`) |
| datacmp | **112 variables, 0 issues** (750 module string globals converted to direct literals / STRING markers) |
| verexp | empty (no export mismatches) |
| annotation lint `--strict` | clean (exit 0) |
| blindspots | inventory 392, annotated 386 at start + 1 interior, documented-unannotated 5, **blind 0 procedures / 0 bytes**, **gap-unexplained 0 (0 non-padding)**, Ghidra 314 procedures / 314 same-start / 78 IDA-only / 0 Ghidra-only, outside-IDA 7 starts **0 strong** |
| structure audit | **0 strong** structure-only starts; module range 0x10001000..0x10012150 has only the documented padding/table spans below; all other spans are CRT/library at/after 0x10012150; whole-binary unexplained 2948B/37 spans (35 in CRT/library region) |
| update_html | `TOWN.html` (nolib) and `TOWN_full.html` (full) generated ok |

Build warnings (expected, matching reference shapes):
`f_font.cpp` C4806 (`(flags2 & 1) == 0 | 4` DrawText flag expression) and C4715
(`TWN_DrawText` intentionally falls off the end on failure paths like the
reference, keeping leftover `eax`),
`g_uifw.cpp` C4700 (`center` uninitialized fallback in text block layout) and
`trade.cpp` C4715 (`TWN_TRADE::SelectGoodsRow` intentionally falls off the
end like the reference, leaving `eax` from the final `SetText` call).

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
  The four methods `FleetRemove`, `UpdateExperience`, `FleetAssign`, `GetSkill`
  are plain thiscall members (`ecx=ship`, stack arg, `retn 4`); a `__fastcall`
  member would move the argument to `edx` and is wrong.
- `TWN_TRADE` has 21 `TWN_UI_FORMAT` slots at +0x60.. and 64 title slots
  at +0x22D0; `m_goods[32]` starts +0xA570 (stride 0x288, canonical
  `GAME_GOODS`); `m_ui2d` +0x10214;
  `m_goodsSurface` +0xA168. `TWN_SHIPYARD` has `m_ui2d` +0x17498; its
  17 button slots start +0x9B6C, 64 title descriptions +0xBA3C, stat
  descriptors +0x14018.
- `TWN_PATH` constructors/keys use `m_value[0x400]` buffers (0x700 object);
  `ResolveText` at 0x1000F270 is TOWN's extra path helper.
- `TWN_WINDOW::Input` writes the switch without a `default: break;` arm:
  VC6 sinks the shared `SetState(1)` tail after the right-arrow case and keeps
  all relative jumps short; an explicit default flips that tail placement and
  costs 3 bytes of layout.
- `0x1000DFF0` is `TWN_TEXTPANEL::SetLineHeight(int)` (out-of-line method,
  writes `m_lineHeight`/`m_visibleLines`); it is called from `TWN_TRADE::Create`.
- `TWN_TEXTPANEL::OnEvent` starts at 0x1000E710 (35 bytes); IDA's split at
  0x1000E716 is the interior after the leading `mov eax,[ecx+0x1990]`.
- `0x1000E9D0` (`nullsub_1`) and `0x10010DF0` (`nullsub_4`) are folded empty
  bodies in the reference; they are catalogued as `TWN_EDITBOX::Update`
  and `TWN_EDITBOX::SetActive` respectively (as in the RANSACK catalogue).
- `0x10007BD0` and `0x10007BF0` are the compiler-generated `$E4` / `$E2`
  initializer/atexit thunks for the global `unk_1001DC20` UI manager.
- `0x10012414` is the reference CRT `LIBC.LIB` `_srand` body (between `_sprintf`
  and `_rand`), not a module `TWN_SetTime`; it writes the CRT seed at
  `0x1001d030` shared with `_rand` at `0x1001241e`.
- The former module duplicate `dword_1001D030` was removed; the CRT
  `_holdrand` provides the seed data.

## Non-game spans and audit evidence

The reference module code range is `0x10001000..0x10012150` (first module
marker to first CRT `LIBRARY` marker); `0x10012414` (`_srand`) is a CRT
library body after that boundary, not module code.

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

## Remaining residues

All 210 reference functions are implemented and paired (`Implemented 210/210`);
the remaining accuracy gap is instruction-level codegen (171 rows exact, 30
rows below 70%, 9 between 70% and 100%). No row is missing a body, handler or
statement: every low row was checked against its reference diff. The residue
classes are:

1. **Frame pointer**: the project flags include `/Oy`, so our functions omit
   `push ebp/mov ebp,esp` where the reference uses a frame pointer.
   `TOWN::Realize` now has its inline `rdtsc` timing read restored (the
   user-approved 2026-12-26 inline-assembly exception; see the dated section
   at the end), which also supplies its reference EBP frame. Removing `/Oy`
   dropped average instruction similarity from 0.788 to 0.653 in a probe, so
   the RANSACK flags are kept.
2. **Compiler scheduling / branch layout / register allocation** in the shared
   UI framework port (the same kind of residues as RANSACK pass 3):
   `ProcessMessage`, `TWN_DrawTextBlock`, `TWN_CreateTextBox`, `TWN_PATH`
   helpers, and the `TWN_UI_MANAGER` dispatch methods. Diffs show the same
   branches/handlers with reordered blocks/registers.
3. **Trade/shipyard source shape and x87 codegen**: trade callbacks now live
   in `trade_callbacks.cpp` (`TwnTradeEditNotify` 100%, `TwnTradeTextDraw`
   100%, `TwnTradeButtonNotify` 100%); shipyard callbacks were rewritten to
   match the reference switch-case order and cached-rect loop shape
   (`TwnShipyardEditNotify` 93.95%, `TwnShipyardEditBuyNotify` 100.00%,
   `TwnShipyardSumNotify` 100%, `TwnShipyardButtonNotify` 68.26%).
   `TWN_TRADE::DrawTradeInfo` 100%. Remaining float/scheduling
   residues are in `ApplyRepair`, `SelectShip`, `UpdateCost`, `UpdateInfo`,
   `TWN_GAME_SHIP::UpdateExperience`, `GenerateGoods`, `Input`,
   `ChangeQuantity`, `DrawGoodsRows`, `DrawRowAdjust` and `MouseMove`; their
   diffs are x87 register/constant selection and local-slot/register-role
   swaps, with all statements and branches present. `GenerateGoods` is at
   89.21% with only a four-slot scalar stack permutation and coupled register
   choices left (see the dated section at the end).
4. **Reference `MESSAGE_HEAD` local copies**: `TWN_SHIPYARD::OnNotify` copies
   the header like the reference (100.00%); other message handlers keep their
   copied-head shape.

Rows below 70% (all verified as above):

| Address | Function | Match |
|---|---:|---:|
| 0x1000fba0 | `TWN_2D::ProcessEvent` | 31.42% |
| 0x1000ffe0 | `TWN_FONT::BlendSurfaces` | 36.58% |
| 0x10011a40 | `TWN_BlitImageRect` | 36.73% |
| 0x10008850 | `TOWN::ProcessMessage(unsigned char *)` | 37.44% |
| 0x1000e010 | `TWN_TEXTPANEL::Layout` | 38.12% |
| 0x10006e10 | `TWN_SHIPYARD::SelectShip` | 40.00% |
| 0x1000c350 | `TWN_TRADE::DrawGoodsRows` | 43.06% |
| 0x10006ba0 | `TWN_SHIPYARD::ApplyRepair` | 43.99% |
| 0x10011580 | `TWN_ClipScreenRects` | 44.76% |
| 0x1000a050 | `TWN_DrawTextBlock` | 45.59% |
| 0x10008460 | `TOWN::Execute` | 46.00% |
| 0x100116d0 | `TWN_ClipRects` | 49.62% |
| 0x1000c070 | `TWN_TRADE::DrawRowAdjust` | 50.00% |
| 0x1000e910 | `TWN_FindToken` | 50.00% |
| 0x100111a0 | `TWN_LoadImageVariant` | 50.47% |
| 0x10006830 | `TWN_SHIPYARD::MouseMove` | 51.49% |
| 0x1000c9b0 | `TWN_TRADE::Input` | 52.57% |
| 0x10002220 | `TWN_GAME_SHIP::UpdateExperience` | 53.40% |
| 0x10002400 | `TWN_GAME_SHIP::GetSkill` | 55.88% |
| 0x1000cdb0 | `TWN_TRADE::ChangeQuantity` | 55.94% |
| 0x10006940 | `TWN_SHIPYARD::Input` | 56.92% |
| 0x10002380 | `TWN_GAME_SHIP::FleetAssign` | 57.50% |
| 0x1000eac0 | `TWN_PATH::ResolveTemplate` | 58.06% |
| 0x1000a420 | `TWN_CreateTextBox` | 60.50% |

This is the functional-identity state; the target remains IN PROGRESS until
reccmp closure (Accuracy/Progress 100.00%).

## LIBC `_srand` closure restored (2026-12-20)

The source now calls CRT `srand((unsigned)tick)` in `TOWN::Init`; the custom `TWN_SetTime` helper and module `dword_1001D030` duplicate were removed, and marker `0x10012414` is `LIBRARY _srand`. `reccmp` remains 210/210 Implemented, Accuracy/Progress 86.30%, 10/10 vtables 100%, `datacmp` 859/0, `verexp` empty; `.text` parity 0x1864a. `TWN_FONT::BlendSurfaces` uses byte-stride source/destination rows (`GetSpriteRect` returns the line pitch in bytes); its zero-lane fill mask and shared temporary lane sums follow the reference branches, with the remaining gap being compiler register allocation/frame-pointer choice. Missing-member scan and imports are clean; Rich residue is `0xc1c7b`/closure counts (`0x10000 66/63`, `0xa1fe8 85/80`).

## `TWN_FindShipIndex` calling convention and stack-probe marker (2026-12-22)

- REA IDA disassembly of `TWN_FindShipIndex` (`0x1000a6c0`) and all its call
  sites (`TWN_TRADE::Show` `0x1000bbba`, `TWN_SHIPYARD::Show`,
  `TwnTradeButtonNotify`) shows the ship object in `ecx` with a plain `retn`;
  the function is `__fastcall`, not `__cdecl`. It takes the canonical
  `PLAYER *shipObject` (`TOWN.h`, `b_data.cpp`) and reads
  `ship->m_ship.m_model` at +0x4F8; the catalogue SYMBOL is
  `?TWN_FindShipIndex@@YIHPAVPLAYER@@@Z`. `TWN_TRADE::Show` and
  `TWN_FindShipIndex` are both **100.00%**.
- Renamed the LIBRARY marker at `0x100124d0` from IDA's `__alloca_probe` to our
  PDB symbol `__chkstk`, closing the `<OFFSET1>` vs `__chkstk` probe-call diff
  in large-frame functions such as `TWN_TRADE::Show`.
- Re-measured: `build_debug_vc6.py` `.text` parity `0x1863a`, reccmp
  Accuracy/Progress **86.37% / 86.37%**, Implemented 210/210, 10/10 vtables
  100%, `datacmp` 860 variables / 0 issues, `verexp` empty.

## `TWN_TEXTPANEL::Update` exact match (2026-12-22)

- REA IDA disassembly `0x1000e280` shows the reference reloading
  `m_lineOffset` from `[esi+0x1998]` for the `< 0` check after the visibility
  clamp. The local `top`/`visible`/`offset` copies in our `c_widget.cpp`
  version made VC6 compare the live `eax` register instead
  (`cmp eax, ebx`), shortening the body by four bytes and shifting the two
  forward `je` targets. Rewriting the block directly against the members
  (`m_lineOffset = line - m_topLine`, compare `m_visibleLines`, increment
  `m_topLine`, check `m_lineOffset < 0`, then recompute `m_lineOffset`)
  restored the reference instruction sequence and both branch displacements.
- `TWN_TEXTPANEL::Update` is now **100.00%**; re-measured TOWN
  Accuracy/Progress **86.38% / 86.38%**, Implemented 210/210,
  perfect function rows 114/210, `.text` parity `0x1863a`.

## `TWN_TRADE::SelectGoodsRow` exact match (2026-12-22)

- REA IDA disassembly `0x1000d720` shows the reference ending with
  `mov dword ptr [edi+0x38], 1` followed directly by the epilogue: there is no
  `xor eax, eax` for `return 0;`. The reference function falls through the final
  `SetText` call and leaves `eax` untouched, matching the original source shape
  without an explicit return value on that path.
- Removing the explicit `return 0;` from `trade.cpp` restored the reference
  instruction sequence. `TWN_TRADE::SelectGoodsRow` is now **100.00%**;
  re-measured TOWN Accuracy/Progress **86.39% / 86.39%**, Implemented 210/210,
  perfect function rows 115/210, `.text` parity `0x1863a`.

## `TWN_UI_MANAGER::UiUpdate` exact match (2026-12-22)

- REA IDA disassembly `0x10011cc0` shows the hit path testing the loop index
  (`test edi, edi` / `jl`) before `Input(15, 0, 0)`, while loop exhaustion jumps
  directly past it. That is the compiler's lowering of a separate
  `int target = -1;` hit index assigned in the loop and guarded after it
  (`if (target >= 0)`): the optimizer substitutes the loop index on the hit
  path and drops the guard on the exhaustion path.
- Rewriting the scan in `e_2d.cpp` with that hit-index shape restored the
  reference sequence. `TWN_UI_MANAGER::UiUpdate` is now **100.00%**;
  re-measured TOWN Accuracy/Progress **86.43% / 86.43%**, Implemented 210/210,
  perfect function rows 117/210, `.text` parity `0x1863a`, `datacmp` 860/0.

## `TWN_ShipyardEditBuyNotify` exact match (2026-12-22)

- REA IDA disassembly `0x10007860` reloads `[esi+0x10]` (`m_rect.top`) after
  `MeasureText` for the vertical-centering subtraction, while the earlier
  `rectTop` local is stored on the stack and reused in the draw loop. Our
  source used `rectTop` in the centering expression, so VC6 kept the snapshot
  in `edi` and omitted the reload (`sub ecx, edi`).
- Using `edit->m_rect.top` directly in the `yOffset` expression restored the
  reference load sequence. `TWN_ShipyardEditBuyNotify` is now **100.00%**;
  re-measured TOWN Accuracy/Progress **86.44% / 86.44%**, Implemented 210/210,
  perfect function rows 118/210, `.text` parity `0x1863a`, `datacmp` 860/0.

## `TWN_IDF::Open` exact match (2026-12-22)

- REA IDA/Ghidra disassembly `0x100011a0` shows the `!m_hFile` and `ReadFile`
  error paths sharing one `return 0` block at `0x10001202` (`pop edi;
  xor eax, eax; pop ebx; retn 4`), while the `INVALID_HANDLE_VALUE` and
  `LoadIndex` failures return through their own epilogues. Our local
  `fileHandle` plus direct `return 0;` statements made VC6 reuse the tested
  zero `eax` and skip the shared block, shortening both branch displacements
  and dropping the `xor eax, eax`.
- Storing directly into `m_hFile` and routing the two `goto fail;` error paths
  to a shared `return 0;` restores the reference control flow. `TWN_IDF::Open`
  is now **100.00%**; re-measured TOWN Accuracy/Progress **86.52% / 86.52%**,
  Implemented 210/210, perfect function rows 121/210, `.text` parity
  `0x1863a`, `datacmp` 860/0.

## `TWN_2D::CreateEditBox` exact match (2026-12-22)

- REA IDA disassembly `0x1000f860` reloads `m_widgetCount` for the widget slot
  lookup and stores `m_type` after the count increment, matching the shared
  panel-registration form already used by `CreateTextPanel`.
- Replacing the local `index`/`slot` temporaries in `e_2d.cpp` with
  `m_widgets[m_widgetCount] = scrollBar; m_widgets[m_widgetCount++]->m_type = 1;`
  restored the reference sequence. `TWN_2D::CreateEditBox` is now **100.00%**;
  re-measured TOWN Accuracy/Progress **86.55% / 86.55%**, Implemented 210/210,
  perfect function rows 122/210, `.text` parity `0x1864a`, `datacmp` 860/0.

## `TWN_EDITBOX::Setup` exact match (2026-12-22)

- REA IDA/Ghidra disassembly `0x10010d60` shows the callback, page-size and
  user-data loads/stores in sequence (`mov edx,[esp+0x14]; mov [ecx+0x1b4],edx;
  mov edx,[esp+0x10]; mov [ecx+0x198],edx; mov edx,[esp+0x18]; xor eax,eax;
  mov [ecx+0x44],edx`). Our adjacent `m_callback`/`m_pageSize`/`m_userData`
  statements made VC6 hoist the page-size load into `eax` ahead of the callback
  store, costing four instruction matches.
- Placing `m_scrollPos = 0;` between `m_callback = callback;` and
  `m_pageSize = pageSize;` (the shared edit-box order used in RANSACK and
  MAP) makes VC6 emit the reference sequential register-reuse sequence and
  still store `m_scrollPos` with the other zero fields in the reference order.
  `TWN_EDITBOX::Setup` is now **100.00%**; re-measured TOWN Accuracy/Progress
  **86.70% / 86.70%**, Implemented 210/210, perfect function rows 124/210,
  `.text` parity `0x1865a`, `datacmp` 860/0.

## `TWN_ShipyardEditNotify` exact match (2026-12-22)

- REA IDA disassembly `0x10007710` reloads `edit->m_rect.top` for the
  vertical-centering `yOffset` subtraction while keeping the earlier `rectTop`
  snapshot for the per-line draw loop (same form as
  `TWN_ShipyardEditBuyNotify`), and the loop tail loads `m_topLine`
  (`[esi+0x1988]`) into `eax` before `m_visibleLines` (`[esi+0x198c]`) into
  `edx`.
- Rewriting the `lineCount` clamp as the equivalent ternary expression and
  using `edit->m_rect.top` directly in `yOffset` restored both the field reload
  and the reference load/register order. `TWN_ShipyardEditNotify` is now
  **100.00%**; re-measured TOWN Accuracy/Progress **86.73% / 86.73%**,
  Implemented 210/210, perfect function rows 125/210, `.text` parity `0x1865a`,
  `datacmp` 860/0.

## `TWN_LoadImage` exact match (2026-12-22)

- REA/reccmp diff at `0x10011454` showed the reference keeping the new sprite
  in `edx` and the cache index/count in `ebx`; our `g_trackedSurfaceCount =
  index + 1;` form allocated the opposite registers (`ebx` sprite, `edx`
  index) and delayed the count store past `pop ebp`.
- Using the post-increment form `g_trackedSurfaceCount++;` (the same form as
  `RansackLoadImage`, which is already 100%) restored the reference register
  assignment, the `inc ebx`, and the store position. `TWN_LoadImage` is now
  **100.00%**; re-measured TOWN Accuracy/Progress **86.76% / 86.76%**,
  Implemented 210/210, perfect function rows 126/210, `.text` parity `0x1865a`,
  `datacmp` 860/0, 10/10 vtables 100%.

## `TWN_TRADE::BuildGoodsOverlay` exact match (2026-12-22)

- REA IDA disassembly `0x1000be20` allocates `ebp=fontSize`, `ebx=faceName`,
  keeps the `rect` zero-init stores before the loads, and schedules
  `add ebp,2` in the guarded loop preheader after the `jle` guard and
  `lea eax,[esi+0xa5b4]`. Our form with `rect.left = 0; rect.top = 0;` re-emitted
  two redundant zero stores, and the separate `fontSize += 2;` statement made
  VC6 color the two callee-saved locals in the opposite order (size `ebx`,
  name `ebp`) and place the add before the guard.
- Removing the redundant `rect.left`/`rect.top` stores and passing
  `fontSize + 2` directly to the `TWN_DrawText` calls lets VC6 hoist the
  common `+ 2` expression once into the guarded loop preheader, restoring the
  reference `add ebp,2` placement and the `ebp`/`ebx` assignment.
  `TWN_TRADE::BuildGoodsOverlay` is now **100.00%**; re-measured TOWN
  Accuracy/Progress **86.79% / 86.79%**, Implemented 210/210, perfect function
  rows 127/210, `.text` parity `0x1865a`, `datacmp` 860/0, 10/10 vtables 100%.

## `TWN_UI_MANAGER::UiAdd` exact match (2026-12-22)

- REA IDA disassembly `0x10011bc0` has a separate found-branch at `0x10011c14`
  and a single search loop; our `if (i == count)`/`else` form made VC6 emit an
  extra `cmp eax, edx; jne` after the loop.
- Expressing the already-registered case as an early `return` inside the search
  loop, casting `widget` to `TWN_WINDOW_BASE *` up front, and using the same
  unqualified member form as `MAP_UI_MANAGER::UiAdd`/`RANSACK_UI_MANAGER::UiAdd`
  restored the reference control flow and prologue (`mov ecx, [esp+0xc]` before
  `xor ebx, ebx`). `TWN_UI_MANAGER::UiAdd` is now **100.00%**; re-measured TOWN
  Accuracy/Progress **86.83% / 86.83%**, Implemented 210/210, perfect function
  rows 128/210, `.text` parity `0x1865a`, `datacmp` 860/0, 10/10 vtables 100%.

## `TWN_FONT::~TWN_FONT` exact match (2026-12-22)

- REA IDA disassembly `0x100104b0` matches the shared `MAP_FONT`/
  `RansackFont` destructor body: it starts the loop guard with
  `mov eax, [esi+0x9fd68]; test eax, eax; jle` and emits the zeroing
  `xor ebx, ebx` only after `ReleaseSprite` before the nullable member check.
  Our explicit `if (m_path) delete m_path;` made VC6 keep the zero constant in
  `ebx` across the loop, emitting an extra early `xor ebx, ebx` and comparing
  the font count against `ebx` instead of loading it into `eax`.
- Relying on `delete m_path;` (a null-safe delete, same as `MAP_FONT` and
  `RansackFont`) restored the reference instruction sequence.
  `TWN_FONT::~TWN_FONT` is now **100.00%**; re-measured TOWN Accuracy/Progress
  **86.87% / 86.87%**, Implemented 210/210, perfect function rows 129/210,
  `.text` parity `0x1865a`, `datacmp` 860/0, 10/10 vtables 100%.

## `TWN_EDITBOX::Reset` exact match (2026-12-22)

- REA IDA disassembly `0x10010d20` has the three field stores followed by
  `mov dword ptr [ecx], TWN_CONTROL::vftable` before `retn`, i.e. the explicit
  base destructor call inlined into the method (same form as
  `RansackEditBox::Reset`/`CScrollBar::Reset`). Our separate-TU `Reset` had no
  destructor call and omitted the vptr reset.
- Moving `TWN_EDITBOX::Reset` next to `TWN_CONTROL::~TWN_CONTROL` in
  `c_widget.cpp` and calling `TWN_CONTROL::~TWN_CONTROL()` reproduces the
  reference inlined vptr reset. The resulting link changes which public symbol
  the linker keeps for three folded empty-body groups, so the catalogue
  markers at `0x10001010`, `0x10001020` and `0x1000e9d0` now use our PDB's
  retained public names (`?CreateState@Entity@@UAEKKK@Z`,
  `?LoadState@Entity@@UAEKK@Z`, `??1TWN_UI_MANAGER@@QAE@XZ`), restoring the
  folded-group and vtable pairs.
- `TWN_EDITBOX::Reset` is now **100.00%**; re-measured TOWN Accuracy/Progress
  **86.91% / 86.91%**, Implemented 210/210, perfect function rows 130/210,
  `.text` parity `0x1865a`, `datacmp` 860/0, 10/10 vtables 100%.

## `TWN_WindowEditNotify` exact match (2026-12-22)

- REA IDA disassembly `0x10002070` matches the shared `RansackWindowEditNotify`
  shape: the reference keeps an uninitialized `lineHeight` output local (no
  zero store before `MeasureText`), reloads `edit->m_rect.top` for the
  vertical-centering expression while keeping the initial `top` snapshot for
  the per-line draw loop, and stores the snapshot at the stack slot next to
  `lineHeight`. Our `int lineHeight = 0;` and use of the `top` snapshot in
  `yOffset` instead forced VC6 to keep `top` in `edi`, omit the field reload,
  and place the locals at different stack offsets.
- Removing the zero initializer and using `edit->m_rect.top` directly in the
  `yOffset` expression restored the reference instruction sequence.
  `TWN_WindowEditNotify` is now **100.00%**; re-measured TOWN
  Accuracy/Progress **86.97% / 86.97%**, Implemented 210/210, perfect function
  rows 131/210.

## `TWN_SHIPYARD::UpdateWeaponDisplay` exact match (2026-12-22)

- REA IDA disassembly `0x10005f10` ends immediately after the final
  `TWN_BlitRectOffset` call with `pop edi; pop esi; pop ebp; add esp,0x100;
  retn`, leaving `eax` untouched, so the method has no return value: declared
  `void UpdateWeaponDisplay()` (catalogue symbol
  `?UpdateWeaponDisplay@TWN_SHIPYARD@@QAEXXZ`) instead of `int`.
- The reference tests `m_selectedWeaponChoice == 0` with fallthrough to
  `m_weaponLevel` (`jnz` to the alternate load), reloads
  `m_weaponChoiceCount` for the loop bound each iteration (`cmp ebp, eax; jl`),
  and reads `m_weaponAlts[i].weapon` / `.cost` directly from the array in the
  draw and sign/format blocks (`[ebx-4]` and `[ebx]`). Our locals `count`,
  `altWeapon` and `altCost` spilled the countdown bound, kept the cost in
  `ebp`, and inverted the choice branch.
- Driving the ternary from `m_selectedWeaponChoice == 0`, inlining the member
  accesses, and reading `m_weaponChoiceCount` in the loop condition restored
  the reference instruction sequence and 0x100 frame size.
  `TWN_SHIPYARD::UpdateWeaponDisplay` is now **100.00%**; re-measured TOWN
  Accuracy/Progress **87.03% / 87.03%**, Implemented 210/210, perfect function
  rows 132/210, `.text` parity `0x1865a`, `datacmp` 860/0, 10/10 vtables 100%.

## `TWN_CreateButton` exact match (2026-12-23)

- REA/reccmp diff `0x10009880` showed the reconstruction was copied from the
  shared UI framework with reference-incorrect local shapes: `colors[4]` (the
  reference reserves five entries), a separate `styleFlags` local where the
  reference masks the `style` argument in place, explicit `(double)` casts in
  the `dx`/`dy` scaling expressions (producing `fimul` instead of the reference
  `fild`/`fmul`/`fstp` sequence), an inverted caption branch layout, `rect.left`
  before `rect.top`, and explicit `surfacePtr`/`colorPtr` pointer loops where the
  reference uses the shared index-loop form.
- Aligning the function with the already-exact RANSACK
  `RansackCreateButton` shapes (five-entry color array, in-place `style` mask,
  plain `dxValue * scale` / `dyValue * scale`, `strlen(...) > 1` caption
  branch, `rect.top` before `rect.left`, `rect.bottom = rect.bottom + 1` before the
  `localRect` copies, `for (buttonSurfaceIndex = 0; buttonSurfaceIndex < 4; ++buttonSurfaceIndex)` loop using
  `formatDesc->surfaces[buttonSurfaceIndex]`/`colors[buttonSurfaceIndex]`, and the cast-to-`int` suffix
  loop condition) restored the reference instruction sequence.
- The suffix-array end compare immediate resolved to the neighbouring string in
  our PDB because the reference `.data` order has `g_requestedScreen`,
  `g_faceImage` and `g_shipIndex` between `g_strButtonImageSuffixes` and
  `g_strJonhGorynuch` (`0x1001c160..0x1001c16c`). Moving those three global
  definitions into `z_strings.cpp` at their reference position makes the
  array-end immediate resolve to `g_requestedScreen` on both sides and closes
  the last operand mismatch.
- `TWN_CreateButton` is now **100.00%**; re-measured TOWN Accuracy/Progress
  **87.10% / 87.10%**, Implemented 210/210, perfect function rows 133/210,
  `.text` parity `0x1865a`, `datacmp` 860/0, 10/10 vtables 100%, `verexp`
  empty, annotation lint clean.

## TWN_UI_MANAGER::UiMouseMove exact match (2026-12-23)

- REA IDA disassembly `0x10011da0` (202 bytes, `0x10011da0..0x10011e67`)
  and Ghidra pseudocode confirm the shared UI-manager body: return 1 when
  `count <= 0`; read the cursor (`TWN_GetCursor` at `0x10011190`); scan
  `widgets[target]` for the first whose offset `m_screenRect` contains the
  cursor or whose `m_modal` is set; set `target = -1` when the scan
  exhausts the list; override with `active` when non-negative, then with
  `pressed` when `active < 0 && pressed >= 0`; forward `delta` to the
  selected widget's `MouseMove` virtual slot (`+0x14`) and return 1.
- The reference keeps the scan as a pretest/bottom-test loop with the
  `target >= count` check at the top and the two active/pressed overrides as
  independent `if` statements (duplicated branch stores). Rewriting the
  `for (target = 0; ...)` plus post-loop `if (target >= count)` /
  `else if` form in `e_2d.cpp` to the bounded `for (;;)` shape with
  `if (target >= count) { target = -1; break; }` and two independent `if`s
  reproduces the reference CFG, register assignment and epilogue.
- `TWN_UI_MANAGER::UiMouseMove` is now **100.00%**; re-measured TOWN
  Accuracy/Progress **87.18% / 87.18%**, Implemented 210/210, `.text` parity
  `0x1865a`, `datacmp` 860 variables / 0 issues, 10/10 vtables 100%.
- Naming recheck: the canonical decorated symbol
  `?UiMouseMove@TWN_UI_MANAGER@@QAEHH@Z` confirms
  `int __thiscall TWN_UI_MANAGER::UiMouseMove(int)`. No reference DLL/REA
  string mentions `UiMouseMove` or `delta`, so the semantic parameter name
  is retained (same conclusion as the MAP and RANSACK rows).

## `TWN_EDITBOX::SetScrollPos` exact match (2026-12-23)

- REA IDA/Ghidra disassembly `0x10010f40` loads `m_pageSize` into `edx`
  first and computes `max - min` into `esi` once, reusing that value in both
  range guards. Our separate `int range = max - min;` local made VC6 allocate
  `range` to `edx` and `page` to `esi` (seven instruction mismatches).
- Writing the guards as `max - min >= page` and `max - min <= page` lets
  `/Og` CSE the subtraction into `esi` while loading `m_pageSize` into `edx`
  first; keeping the `int page` local reproduces the reference sequence and
  `jl`/`jg` branch layout exactly.
- `TWN_EDITBOX::SetScrollPos` is now **100.00%**; re-measured TOWN
  Accuracy/Progress **87.32% / 87.32%**, Implemented 210/210, perfect function
  rows 136/210, `.text` parity `0x1865a`, `datacmp` 860/0, 10/10 vtables 100%.
- Naming recheck: decorated symbol `?SetScrollPos@TWN_EDITBOX@@QAEXH@Z`
  confirms `void __thiscall TWN_EDITBOX::SetScrollPos(int)`. No reference
  DLL/REA string mentions `SetScrollPos` or `position`.

## `TWN_EDITBOX::UpdateScrollBar` exact match (2026-12-23)

- REA IDA disassembly `0x10010e00` is byte-identical to RANSACK
  `RansackEditBox::UpdateScrollBar` (`0x1000deb0`, 278 bytes), which already
  matches at 100.00%: it loads `m_rect.top` into `eax` and `m_rect.bottom`
  into `ecx`, keeps `m_scrollMin` in `edi` and `m_scrollMax` in `ebx`,
  overwrites `ebx` with `max - min`, and reuses the `[esp+0x18]` stack slot
  for the height and range integer-to-float conversions.
- Our separate `range`, `avail`, and `start` locals were the MAP
  `CScrollBar::UpdateScrollBar` shape: VC6 swapped the min/max registers
  and allocated a separate stack slot for the range. Rewriting the body with
  the RANSACK shape (direct `m_scrollMax - m_scrollMin` in the `rangeF` and
  `SetActive` expressions, inline `height - 40.0f` in the thumb clamp, and no
  `range`/`avail` locals) restored the reference register assignment, FPU
  stack-slot reuse, and `setge`/`cmp ebx, ebp` sequence.
- `TWN_EDITBOX::UpdateScrollBar` is now **100.00%**; re-measured TOWN
  Accuracy/Progress **87.56% / 87.56%**, Implemented 210/210, perfect function
  rows 138/210, `.text` parity `0x1866a`, `datacmp` 860/0, 10/10 vtables 100%,
  `verexp` empty.
- Naming recheck: decorated symbol `?UpdateScrollBar@TWN_EDITBOX@@QAEXXZ`
  confirms `void __thiscall TWN_EDITBOX::UpdateScrollBar()`. No reference
  DLL/REA string mentions `UpdateScrollBar`.

## `TWN_DATA::LoadCannons` exact match (2026-12-23)

- REA IDA disassembly `0x10002c10` tests the `record->name` destination
  pointer (`test ebp, ebp; jz`) before the inlined string copy of the `name`
  field, the same null-guarded form as the other fields. Our `strcpy` on that
  first field made VC6 omit the destination check, kept the record pointer in
  `ebp`, and recomputed `&m_default` on demand (`lea eax,[ebx+0x33844]`), using
  a `push ecx` single-local frame instead of the reference `sub esp,8`.
- Replacing `strcpy(record->name, name)` with `SetString(record->name, name)`
  restores the destination guard and makes VC6 keep `&m_default` in `ebp`,
  spill the record pointer, reuse the two-slot frame, and match every inlined
  `TWN_DATA::GetField`/`SetString` sequence and `sscanf` argument order.
- `TWN_DATA::LoadCannons` is now **100.00%**; re-measured TOWN
  Accuracy/Progress **87.65% / 87.65%**, Implemented 210/210, perfect function
  rows 149/210, `.text` parity `0x1866a`, `datacmp` 860/0, 10/10 vtables 100%,
  `verexp` empty.
- Naming recheck: decorated symbol `?LoadCannons@TWN_DATA@@QAEHXZ` confirms
  `int __thiscall TWN_DATA::LoadCannons()`. No reference DLL/REA string
  mentions `LoadCannons`.

## `TWN_UI_MANAGER::UiBringToFront` exact match (2026-12-23)

- REA IDA disassembly `0x10011eb0` is byte-identical to MAP
  `MAP_UI_MANAGER::UiBringToFront` (`0x100117b0`, already 100.00%): the
  found-index branch jumps directly to the shift loop and the exhausted path
  falls through to the `active`/`pressed` zero stores before the shared
  epilogue. Our break-based scan plus a post-loop `if (i >= count)` check made
  VC6 emit a second `cmp eax, esi; jl`, scheduled `test eax, eax` between the
  `push esi`/`push edi` pair, and split the epilogue (`pop edi` before the
  zero stores).
- Rewriting the scan in `e_2d.cpp` with the nested-if/return form shared by
  MAP (shift and `widgets[0] = target;` inside the match branch, zero stores
  after the loop) restores the reference instruction sequence and both branch
  layouts.
- `TWN_UI_MANAGER::UiBringToFront` is now **100.00%**; re-measured TOWN
  Accuracy/Progress **87.73% / 87.73%**, Implemented 210/210, `.text` parity
  `0x1866a`, `datacmp` 860/0, 10/10 vtables 100%, `verexp` empty, annotation
  lint clean.
- Naming recheck: decorated symbol `?UiBringToFront@TWN_UI_MANAGER@@QAEXH@Z`
  confirms `void __thiscall TWN_UI_MANAGER::UiBringToFront(int)`. No reference
  DLL/REA string mentions `UiBringToFront` or the `index` parameter; the
  semantic name is retained (same conclusion as the MAP and RANSACK rows).

## `TWN_UI_MANAGER::UiRemove` exact match (2026-12-23)

- REA IDA disassembly `0x10011c40` is byte-identical to MAP
  `MAP_UI_MANAGER::UiRemove` (`0x10011540`): the found-widget shift runs
  `j < count` (reloading `count` in the loop), decrements `count` once after
  the loop, then walks the widgets with an `eax` countdown and returns that
  countdown value, so the positive-count path leaves `eax` at zero without an
  explicit `xor eax,eax`. Our separate `count - 1` shift bound and explicit
  `return 0;` produced the extra decrement and trailing zeroing.
- Aligning the body with the MAP shape (upfront cast, combined
  `if (widget && widget->Activate())`, shift loop `j < count`,
  `count = count - 1`, and a countdown loop over the pointer returning
  `result`) restores the reference instruction sequence.
- `TWN_UI_MANAGER::UiRemove` is now **100.00%**; re-measured TOWN
  Accuracy/Progress **87.82% / 87.82%**, Implemented 210/210, perfect function
  rows 151/210, `.text` parity `0x1866a`.
- Naming recheck: decorated symbol `?UiRemove@TWN_UI_MANAGER@@QAEHPAX@Z`
  confirms `int __thiscall TWN_UI_MANAGER::UiRemove(void *)`. No reference
  DLL/REA string mentions `UiRemove`, `widget` or `windowPtr`.

## `TWN_PATH::ReadKey` exact match (2026-12-23)

- REA IDA disassembly `0x1000eee0` matches the shared `Path::ReadKey` body and
  shows no return-value setup: the `out == NULL` path leaves `ResolveApp`'s
  `eax`, while the non-null path ends after the inlined `strcpy(out, expanded)`
  whose leftover `eax` is `strlen(expanded) + 1`. The method returns `void`;
  updated the `TOWN.h` declaration and catalogue symbol to
  `?ReadKey@TWN_PATH@@QAEXPBD0PAD@Z`.
- The loop body follows the already-exact `TWN_PATH::GetKey` shape: the
  `'$'` branch zeroes `expanded[outCount]` right after recomputing `outCount`,
  the `else` branch zeroes the terminator inside the branch, and the final copy
  is `strcpy(out, expanded)` instead of a `result`/`memcpy` pair. With that
  shape VC6 keeps `this` in `ebp`, spills the loop index `edx` to
  `[esp+0x10]`, and uses `eax` as the copy-count temporary, matching the
  reference instruction sequence.
- `TWN_PATH::ReadKey` is now **100.00%**; re-measured TOWN Accuracy/Progress
  **87.91% / 87.91%**, Implemented 210/210, `.text` parity `0x1866a`,
  `datacmp` 860/0, annotation lint clean.
- Naming recheck: no reference TOWN DLL string mentions `ReadKey`, `TWN_PATH`,
  `expanded`, `outCount` or `ResolveApp`; the semantic parameter names are
  retained.

## `TWN_SHIPYARD::UpdateInfo` reconstruction (2026-12-23)

- REA IDA/Ghidra disassembly `0x10006120` ends after the final
  `m_buttonSlots[9].widget->Update()` call and `m_redraw = 1` store with no
  return-value setup, so the method is `void`: updated `shipyard.h`,
  `shipyard.cpp` and the catalogue symbol from `QAEHXZ` to
  `?UpdateInfo@TWN_SHIPYARD@@QAEXXZ` (same correction as
  `UpdateWeaponDisplay`). The reference has no `mov eax, 1` before the
  epilogue.
- Non-zero-initialized `height`/`width` outputs remove the extra prologue
  `xor esi, esi` and two zero stores. The row loop reads `m_scroll` fields
  directly (no cached `scroll`/`firstRow`/`lastRow` spills), computes
  `shipName` before `listEntry`, uses the cached `left` value for the
  highlight/string/class paths, and the class path uses the reference float
  expression `(int)(g_uiScaleX * 32.0f + left)` (float `fmul` + integer
  `fiadd`, not a double promotion).
- The class-color branch is written as the reference inverted imperative
  form (`if (m_minClass > classValue) color = 0x3C3C3C; else color =
  m_statDescs[21].color;`), which restores `lea ecx, [eax-0x64]`, `eax` for
  minClass/default color, and the class draw-call register order.
- The cannon sums read `g_worldData->m_ships[m_selectedShip]` directly
  (`deckCannons` before `cannonBack`) with `cannonBackSum` declared first,
  matching the reference repeated base reload and `xor edi`/`xor esi` order;
  `chosenWeapon` uses the reference `m_selectedWeaponChoice == 0` ternary.
- `TWN_SHIPYARD::UpdateInfo` is now **96.02%** (from 80.58%); re-measured TOWN
  Accuracy/Progress **87.98% / 87.98%**, Implemented 210/210, perfect function
  rows 152/210, `.text` parity `0x1865a`, `datacmp` 860/0, 10/10 vtables 100%,
  `annotations_lint --strict` clean, `verexp` empty.
- Remaining residue is a VC6 instruction-scheduling/register-colouring
  tie-break in the first row-render block: the reference loads `height` into
  `edx` before `row - m_scroll->m_scrollPos`, leaving `eax` for `m_rect.top`
  and `m_rect.left` and using a memory `cmp` for `m_selectedRow`; our build
  loads `height` into `eax` after the subtraction and spills `m_selectedRow`
  into `edx`, shifting the highlight store order and two branch
  displacements. All statements, branches, calls and handlers are present;
  expression, declaration, scope and loop-form permutations (including
  RANSACK `RenderList`'s `while`/`rowY` shape and local `height` aliases) were
  tested with VC6 and canonicalized to the same schedule.
- Naming recheck: decorated symbol
  `?UpdateInfo@TWN_SHIPYARD@@QAEXXZ` confirms
  `void __thiscall TWN_SHIPYARD::UpdateInfo()`. No reference TOWN DLL string
  mentions `UpdateInfo`; the semantic local names are retained.

## `TWN_CONTROL::SetSize` exact match (2026-12-23)

- REA IDA disassembly `0x1000d910` uses `test eax, eax; jbe short` around the
  `mov [ecx+0x70], eax` store, the unsigned `> 0` lowering, while our
  `if (size != 0)` emitted `je`. The reference comparison is `if (size > 0u)`
  on the signed `int` parameter (same reference symbol
  `?SetSize@TWN_CONTROL@@UAEHH@Z`).
- Changing the condition in `c_widget.cpp` to `if (size > 0u)` reproduces the
  reference `test`/`jbe` sequence exactly. `TWN_CONTROL::SetSize` is now
  **100.00%**; re-measured TOWN Accuracy/Progress **88.08% / 88.08%**,
  Implemented 210/210, perfect function rows 153/210, `.text` parity `0x1865a`.
- Naming recheck: decorated symbol `?SetSize@TWN_CONTROL@@UAEHH@Z` confirms
  `int __thiscall TWN_CONTROL::SetSize(int)`. The reference TOWN DLL contains
  no `SetSize`/`TWN_CONTROL` strings; the semantic `size` parameter name is
  retained.

## `TWN_TRADE::Create` exact match (2026-12-23)

- REA IDA disassembly `0x1000a7c0` (844 instructions, `0x1000a7c0..0x1000b2d8`)
  already matched the reconstruction functionally (all statements, calls,
  handlers and returns present); the 78.60% row was a VC6 scheduling and
  register-colouring residue. Four source-shape fixes close it:
  - `m_screenRect` is copied as a 16-byte struct (`lea esi,[ebx+44];
    mov edx,esi; ... [edx+0xc]`), not four member stores; writing
    `m_screenRect = *reinterpret_cast<RECT *>(&g_screenLeft)` reproduces the
    reference loads from the contiguous `g_screenLeft..g_screenBottom` block
    and the `edx = &m_screenRect` copy base.
  - `ClearTradeButtonSurfaces` uses the intrinsic `memset(state->surfaces,
    0xFF, sizeof(state->surfaces))`. The reference expands it to
    `mov edx,[widget]; or ecx,-1; add edx,0x54;` plus four `-1` stores; the
    previous four-iteration loop changed the register allocator's choice for
    every following `TWN_CreateButton` call (about 18% of the function).
  - `pixelRect` is stored in the reference order left, right, top, bottom
    (`[esp+0x10]=0`, `[esp+0x18]=1`, `[esp+0x14]=0`, `[esp+0x1c]=1`).
  - `m_totalSum`, `m_quantity` and `m_unitPrice` are zeroed before
    `strcpy(m_exportLabel, ...)`, which places the stores inside the inlined
    string copy before `rep movsd`.
- `TWN_TRADE::Create` is now **100.00%**; re-measured TOWN Accuracy/Progress
  **88.18% / 88.18%**, Implemented 210/210, perfect function rows 154/210,
  `.text` parity `0x1865a`, `datacmp` 860/0, 10/10 vtables 100%.
- Naming recheck: decorated symbol `?Create@TWN_TRADE@@UAEHXZ` confirms
  `int __thiscall TWN_TRADE::Create()`. No reference TOWN DLL string mentions
  `Create`; the canonical name is retained.

## `TOWN::Init` exact match (2026-12-23)

- REA IDA disassembly `0x10007cc0` (1371 bytes) matches the `RansackEntity::Init`
  frame shape. The reference keeps `this` in `esi`, relies on the global
  `g_api` reload rather than a local API pointer, uses `int screen[2]` for the
  `fild` conversions, and builds the 16-byte screen rect through a
  `RECT *screenRect` overlay plus `memset(screenRect, 0, sizeof(RECT))` before
  assigning `right`/`bottom`; the linear duplicate zero stores are therefore
  retained as in the reference.
- `g_townPath`'s language argument is formed from the inlined
  `TOWN_GAME_INFO` cast at the constructor call, and the cursor/slider
  `GetKey` calls are inlined into the `TWN_LoadImage` argument lists to restore
  the reference `eax -> ecx` / `g_pathPrefix -> edx` order.
- The three loop-end immediates resolve to the reference-adjacent globals:
  `g_frameImages` is immediately followed by `g_uiScaleX`, `g_decorImages` by
  `g_mainSurface`, and `g_sliderImages` by an 8-byte zero slot at reference
  address `0x1001f32c` (declared as `dword g_unk_1F32C[2]` and annotated as a
  placeholder; `datacmp` now compares 861 variables with 0 issues). Enabling
  explicit `{0}` initializers and declaration order on these globals keeps
  them in VC6's zero-initialized data group.
- `TOWN::Init` is now **100.00%**; re-measured TOWN Accuracy/Progress
  **88.28% / 88.28%**, Implemented 210/210, perfect function rows 155/210,
  `datacmp` 861/0, 10/10 vtables 100%, `verexp` empty,
  `annotations_lint --strict` clean.
- Naming recheck: decorated symbol `?Init@TOWN@@UAEKPAX@Z` confirms
  `dword __thiscall TOWN::Init(void *)`. No reference TOWN DLL string mentions
  `Init` or `apiArg`; the semantic parameter name is retained.

## `TOWN::Realize` frame-pointer match (2026-12-23)

- REA IDA disassembly `0x100087d0` (121 bytes) uses an EBP frame
  (`push ebp` / `mov ebp, esp`, `lea ecx, [ebp-8]`, `[ebp+0xc]` argument reads
  and `mov esp, ebp` / `pop ebp` epilogues) even though TOWN is built with
  `/Oy`. A scoped `#pragma optimize("y", off)` around only `TOWN::Realize`
  (mirroring the `SEA::Realize` precedent) reproduces the complete frame,
  branch and call shape.
- The only remaining difference is the inline timing read after
  `TWN_UI_MANAGER::UiUpdate`: reference `rdtsc` followed by
  `mov [ebp+0xc], eax`. The source has no statement for it under the
  no-inline-assembly/intrinsics rule (same residue as `SEA::Realize`), so
  `TOWN::Realize` is **97.50%** (39/40 matched instructions) and its two-byte
  timing read stays documented residue.
- Re-measured TOWN Accuracy/Progress **88.38% / 88.38%**, Implemented
  210/210, perfect function rows 155/210.
- Naming recheck: decorated symbol `?Realize@TOWN@@UAEJKJ@Z` confirms
  `long __thiscall TOWN::Realize(unsigned long, long)`. No reference TOWN DLL
  string mentions `Realize` or `key`; the semantic parameter name is retained.

## `TWN_DATA::LoadItems` exact match (2026-12-23)

- REA IDA/Ghidra disassembly `0x10003470` (365 bytes) initializes the loop
  index before `m_idf.Open` and null-checks both optional string fields.
  Moving `int index = 0;` before `memset` aligns `esi` and the two stack
  slots with the reference; splitting the `GetField` results into `filename`
  and `description` with `if (...)` guards reproduces the extra `test`/`jz`
  around both `sscanf` calls and the `add esp, 0xc` schedule.
- `TWN_DATA::LoadItems` is now **100.00%**; re-measured TOWN
  Accuracy/Progress **88.49% / 88.49%**, Implemented 210/210, perfect function
  rows 146/210, `.text` parity `0x1866a`, `datacmp` 861/0, `verexp` empty,
  10/10 vtables 100%, `annotations_lint --strict` clean.
- Naming recheck: decorated symbol `?LoadItems@TWN_DATA@@QAEHXZ` confirms
  `int __thiscall TWN_DATA::LoadItems()`. No reference TOWN DLL string
  mentions `LoadItems`; the semantic name is retained.

## `TWN_TEXTPANEL::InputChar` exact match (2026-12-23)

- REA IDA disassembly `0x1000e3f0` (251 bytes) keeps `ch` in `ebx` and
  `m_mode` in `esi`, then validates the printable range with `cmp ebx,0x1f;
  jbe`, `cmp ebx,0x7f; jae`, `mov eax,1`. The previous ternary condition
  `result = (ch < 0x7F) ? 1 : 0;` compiled to branchless `sbb eax,eax; neg
  eax`; the branchy `if (ch > 0x1F && ch < 0x7F) result = 1;` restores the
  reference conditional instructions.
- The condition change also perturbed C2's register allocation: `ch` moved
  out of `ebx` and the prologue/save set changed. Writing the buffer-bound
  guard in the reference operand order, `if (4095 > m_cursor)` (C2 still
  emits the same `cmp eax,0xfff; jge`), restores the correct `ebx`/`esi`/`ecx`
  assignment and the exact body/epilogue layout. Both nested and combined
  printable checks then produce the reference instruction sequence.
- `TWN_TEXTPANEL::InputChar` is now **100.00%**; re-measured TOWN
  Accuracy/Progress **88.60% / 88.60%**, Implemented 210/210, perfect function
  rows 147/210, `.text` parity `0x1866a`, `datacmp` 861/0, `verexp` empty,
  10/10 vtables 100%, `annotations_lint --strict` clean.
- Naming recheck: decorated symbol `?InputChar@TWN_TEXTPANEL@@QAEHI@Z`
  confirms `int __thiscall TWN_TEXTPANEL::InputChar(unsigned int)`. No
  reference TOWN DLL string mentions `InputChar` or `ch`; the semantic
  parameter name is retained.

## `TWN_SplitToken` exact match (2026-12-23)

- REA IDA/Ghidra disassembly `0x10011520` (90 bytes) uses a post-decrement
  loop guard (`mov eax, ecx; dec ecx; test eax, eax`) and reloads the
  delimiter after that guard. Writing the body as `while (length--)` with the
  delimiter local inside the loop reproduces the reference register
  assignment (`esi` source, `ebp` destination, `ebx` delimiter, `dl`
  delimiter char) and the single-compare loop layout.
- The ternary return `length > 0 ? source + 1 : source` lets VC6 compute `lea eax,
  [esi+1]` before `jg` and share the `xor eax, eax` epilogue.
- `TWN_SplitToken` is now **100.00%**; re-measured TOWN Accuracy/Progress
  **88.72% / 88.72%**, Implemented 210/210, perfect function rows 148/210,
  `.text` parity `0x1865a`, `datacmp` 861/0, 10/10 vtables 100%.
- Naming recheck: decorated symbol `?TWN_SplitToken@@YIPBDPBDPAD0@Z` confirms
  `const char *__fastcall TWN_SplitToken(const char *, char *, const char *)`.
  No reference TOWN DLL/REA string mentions `TWN_SplitToken`; the semantic
  parameter and local names are retained.

## `TWN_WINDOW::Create` exact match (2026-12-23)

- REA IDA/Ghidra disassembly `0x10001730` (486 bytes) already matched the
  reconstruction functionally (all statements, calls, handlers and returns
  present); the 75.46% row was a source-shape and register-allocation residue.
  Two earlier-block forms caused the downstream register swaps:
  - `m_screenRect` is copied as a 16-byte struct from the contiguous
    `g_screenLeft..g_screenBottom` block (`lea edi,[esi+0x44]; mov edx,edi; ...
    [edx+0xc]`), not four member stores. Using
    `m_screenRect = *reinterpret_cast<RECT *>(&g_screenLeft);` (the exact
    `TWN_TRADE::Create` form) reproduces the reference loads and copy base.
  - The `GetRectKey` output argument uses
    `reinterpret_cast<int *>(&m_frame)` like the exact `TWN_TRADE::Create`
    call site, restoring the reference `g_uiScaleY` -> `edx`,
    `g_uiScaleX` -> `eax`, `lea ecx,[esi+0x998]` schedule.
- With those forms VC6 keeps the `TWN_CreateText` return in `eax` until just
  before the first `TWN_CreateButton` call and reproduces the reference
  `m_ui2d`/slot register assignment across all five button calls, closing the
  entire diff.
- `TWN_WINDOW::Create` is now **100.00%**; re-measured TOWN Accuracy/Progress
  **88.84% / 88.84%**, Implemented 210/210, perfect function rows 149/210,
  `.text` parity `0x1865a`, `datacmp` 861/0, 10/10 vtables 100%, `verexp`
  empty, `annotations_lint --strict` clean.
- Naming recheck: decorated symbol `?Create@TWN_WINDOW@@UAEHXZ` confirms
  `int __thiscall TWN_WINDOW::Create()`. No reference TOWN DLL/REA string
  mentions `Create`; the canonical name is retained.

## `TWN_ParseFormatEx` exact match (2026-12-23)

- REA IDA disassembly `0x100093b0` (1225 bytes) already matched the
  reconstruction functionally; the 75.25% row was source-shape, x87 and stack
  slot-layout residue. Three groups of fixes close it:
  - The `rgb:`/`rgbfont:` fields: `red`/`green`/`blue` are block-local to the
    `rgb:` parse branch (not function-scope), and the `rgbfont:` branch parses
    directly into `g_townFont->m_avgR/m_avgG/m_avgB` instead of locals. The
    block-local scope changes VC6's `/Od /Og` stack slot packing so `finalX`
    shares the `red` slot (`[esp+0x10]`, reference `var_130`) and `finalY`
    shares the `green` slot (`[esp+0x20]`, reference `var_120`), restoring
    every local offset in the frame (`var_124`/`var_128`/`var_12C` etc.).
  - The scaling expressions use float arithmetic (`dxValue * scaleX`,
    `dyValue * scaleY`, `(offsetX + rawX) * scaleX`, `finalX - rect.right *
    0.5f`) without `(double)` promotions, matching the reference `fild`/
    `fmul`/`fsubp` sequence and the `fstp st(0)` after each `__ftol`.
  - `formatDesc->rect.top = 0;` precedes `rect.left = 0`, and `finalX`/
    `finalY` are copied from the stored `formatDesc->x/y` after the y scaling,
    matching the reference store order and register flow (`mov edi,ebp;
    mov ebp,eax`).
- `TWN_ParseFormatEx` is now **100.00%**; re-measured TOWN Accuracy/Progress
  **88.95% / 88.95%**, Implemented 210/210, perfect function rows 150/210,
  `.text` parity `0x1864a`, `datacmp` 861 variables / 0 issues, 10/10 vtables
  100%, `verexp` empty, `annotations_lint --strict` clean.
- Naming recheck: decorated symbol `?TWN_ParseFormatEx@@YIHPBD0HPAXHHHH@Z`
  confirms `int __fastcall TWN_ParseFormatEx(const char *, const char *, int,
  void *, int, int, int, int)`. No reference TOWN DLL/REA string mentions
  `TWN_ParseFormatEx` or its local/parameter names; the semantic names are
  retained.

## `TWN_BlitBackground` first pass (2026-12-23)

- REA IDA/Ghidra disassembly `0x100110b0` (142 bytes) confirms the same
  `GetSpriteRect(surface, &src)` / `dst = src` / `OffsetRect(&dst, dx, dy)` /
  `TWN_ClipScreenRects(&src, &dst)` / `DrawSpriteBlend(0, g_currentSurface,
  surface, &dst, &src, 0)` body and signed `surface >= 0` guard. The reference
  holds `surface` in `esi` and the two offsets in `edi` (`g_dragOffsetY`) and
  `ebx` (`g_dragOffsetX`).
- `TWN_BlitBackground` is now **91.67%** (44/48 instructions, up from 74.23%);
  all calls, fields, branches and returns match. Remaining diff is one compiler
  shrink-wrap tie-break: with `dy`/`dx` assigned inside the guard VC6
  shrink-wraps `push ebx`/`push edi` into the true block; assigning them before
  the guard restores the reference eager `push ebx; push esi; mov esi,[surface];
  push edi` prologue and register roles, but the two global loads then precede
  `test/jl` (reference places them after `jl`) and `mov eax,[ecx]` schedules
  after the argument pushes. Source declaration/scope/loop/early-return/
  ternary/memcpy/memmove variants and flag checks do not move only the loads
  while keeping eager saves.
- Re-measured TOWN Accuracy/Progress **89.04% / 89.04%**, Implemented 210/210,
  `datacmp` 861 variables / 0 issues.
- Naming recheck: decorated symbol `?TWN_BlitBackground@@YAHXZ` confirms
  `int TWN_BlitBackground()`. No reference TOWN DLL/REA string mentions
  `TWN_BlitBackground`; the semantic name and `surface`/`dx`/`dy` locals are
  retained.
- Compiler-source recheck (2026-12-26): the row stays **91.67%**. The guard
  body is functionally exact and, with `dy`/`dx` loaded inside the guard,
  matches the reference instruction order. Forcing `shrink_wrap_callee_saves`
  to bail out in a probe (unreachable `_alloca` sets `fn->flags & 0x80`)
  reproduces the reference post-branch load order, but `fn->flags & 0xc0` also
  disables `/Oy` and adds an EBP frame; it is not a clean source form. The
  remaining clean choices in `c2/frame/shrink_wrap_callee_saves.c` are an
  unreachable last block, inline-asm stack clobber, or a register move from
  `esp`; the `choose_frame_pointer_mode` aligned-frame skip requires a double
  operand (type `0x4008`). `sched_region_end` / `sched_build_dependency_graph`
  stop at the conditional branch, so pre-guard initializers cannot sink past
  `jl`. Marked done in the method queue as a documented residue.

## `TWN_PATH::GetRectKey` match (2026-12-23)

- REA IDA disassembly `0x1000f300` (403 bytes) confirms the reconstruction is
  functionally identical; the 72.92% row was source-shape residue in the
  inlined `strcat`/terminator loop and the `sscanf` locals.
- Mirroring the exact `TWN_PATH::ReadKey`/`GetKey` loop shape (zero
  `expanded[outCount]` inside each branch instead of after the `if`) restores
  the reference register roles (`in` in `edx`, `expanded` base in `ebp`), and
  dropping the `= 0` initializers from `left`/`top`/`width`/`height` removes
  the four extra zero stores and restores the reference stack slots and
  x87 conversion schedule.
- Reading the member string through a local `char *localizedKey = m_value` alias
  restores the reference `[edx+ebx]` SIB operand order for `localizedKey[in]` (the
  member-array form emitted `[ebx+edx]`), as in `TWN_PATH::GetIntList`.
- `TWN_PATH::GetRectKey` is now **100.00%** raw and drops out of the method
  queue; re-measured TOWN Accuracy/Progress **99.75% / 99.75%**, Implemented
  210/210, `.text` parity `0x1855a`, `datacmp` 862 variables / 0 issues,
  `verexp` empty.
- Naming recheck: decorated symbol `?GetRectKey@TWN_PATH@@QAEXPBD0PAHMM@Z`
  confirms `void __thiscall TWN_PATH::GetRectKey(const char *, const char *,
  int *, float, float)`. No reference TOWN DLL/REA string mentions `GetRectKey`;
  the canonical name is retained.

## `TWN_PATH::GetKey` exact match (2026-12-26)

- REA IDA disassembly `0x1000eff0` (275 bytes) confirms the reconstruction is
  functionally identical; the 99.07% row had the same single compiler
  tie-break diff as `GetKeyInto`, `mov al, [edx+ebx]` vs `mov al, [ebx+edx]`,
  on `m_value[in]` in the `'$'` expansion loop.
- Reading the member string through a local `char *localizedKey = m_value` alias and
  using the `for (unsigned int in = 0; in < strlen(m_value) + 1; ++in)` loop
  shape restores the reference `[edx+ebx]` SIB operand order and register
  allocation.
- `TWN_PATH::GetKey` is now **100.00%** and drops out of the method queue;
  re-measured TOWN Accuracy/Progress **99.75% / 99.75%**, Implemented 210/210,
  201/210 raw-perfect function rows, `datacmp` 862 variables / 0 issues.
- Naming recheck: decorated symbol `?GetKey@TWN_PATH@@QAEPADPBD0@Z` confirms
  `char *__thiscall TWN_PATH::GetKey(const char *, const char *)`. No reference
  TOWN DLL/REA string mentions `GetKey`; the canonical name and semantic
  parameter names are retained.

## `TWN_PATH::GetKeyInto` exact match (2026-12-26)

- REA IDA disassembly `0x1000f110` (343 bytes) confirms the reconstruction is
  functionally identical; the 99.23% row had one compiler tie-break diff,
  `mov al, [edx+ebx]` vs `mov al, [ebx+edx]`, on `m_value[in]` in the `'$'`
  expansion loop.
- Reading the member string through a local `char *localizedKey = m_value` alias and
  using the `for (unsigned int in = 0; in < strlen(m_value) + 1; ++in)` loop
  shape (as in `RansackPath::GetKeyInto`) restores the reference `[edx+ebx]`
  SIB operand order and register allocation.
- `TWN_PATH::GetKeyInto` is now **100.00%** and drops out of the method queue;
  re-measured TOWN Accuracy/Progress **99.75% / 99.75%**, Implemented 210/210,
  200/210 perfect function rows, `.text` parity `0x1855a bytes on both sides`,
  `datacmp` 862 variables / 0 issues, 10/10 vtables 100%, `verexp` empty,
  `annotations_lint --strict` clean.
- Naming recheck: decorated symbol `?GetKeyInto@TWN_PATH@@QAEXPBD0PAD@Z`
  confirms `void __thiscall TWN_PATH::GetKeyInto(const char *, const char *,
  char *)`. No reference TOWN DLL/REA string mentions `GetKeyInto`; the
  canonical name and semantic parameter names are retained.

## `TWN_SHIPYARD::Create` exact match (2026-12-23)

- REA IDA disassembly `0x10003d10` (4000 bytes, `0x10003d10..0x10004caf`)
  already matched the reconstruction functionally; the 72.75% row was
  source-shape and register-allocation residue. Four source-shape fixes close
  it:
  - `m_screenRect` is copied as a 16-byte struct from the contiguous
    `g_screenLeft..g_screenBottom` block (`m_screenRect =
    *reinterpret_cast<RECT *>(&g_screenLeft)`), restoring the reference
    `lea esi,[ebx+0x44]; mov edx,esi; ... [edx+0xc]` copy and the following
    `TWN_SyncLayoutRect`/`TWN_CreateText` call register roles.
  - The button flag OR order is slots 5, 7, 6, 8 (reference `0xa648`, `0xa9e8`,
    `0xa818`, `0xabb8`), not ascending 5, 6, 7, 8.
  - Cannon fields are read directly through `g_worldData->m_cannons[i]` instead
    of a cached reference, restoring the reference `[edx+esi+...]` SIB operand
    order in the weapon loop.
  - The ship description/image loop indexes `m_shipDescriptions[shipCount]` and
    `m_shipImages[shipCount]` directly; VC6 strength-reduces them to the reference
    induction pointers with `description` spilled and `image` in `ebp`,
    matching the reference store/increment/`shipCount` update schedule.
- `TWN_SHIPYARD::Create` is now **100.00%**; re-measured TOWN Accuracy/Progress
  **89.42% / 89.42%**, Implemented 210/210, `.text` parity `0x1863a`,
  `datacmp` 861 variables / 0 issues, 10/10 vtables 100%, `verexp` empty,
  `annotations_lint --strict` clean.
- Naming recheck: decorated symbol `?Create@TWN_SHIPYARD@@UAEHXZ` confirms
  `int __thiscall TWN_SHIPYARD::Create()`. No reference TOWN DLL string mentions
  `Create`; the canonical name is retained.

## `TWN_WindowButtonNotify` exact match (2026-12-23)

- REA IDA/Ghidra disassembly `0x10001f50` (255 bytes) already matched the
  reconstruction functionally; the 71.43% row was source-shape residue in the
  `state == 1` button-order loop. The outer `int count = ...; if (count > 0)`
  wrapper plus a local `id` made VC6 emit two count tests (`test`/`jle`), move
  `push ebp`/`pop ebp` into the function prologue/epilogue, and swap the loop
  count/index registers (`ecx`/`edx`), shifting the clicked local from
  `[esp+0xc]` to `[esp+0x10]`.
- Writing the loop directly as `for (int i = 0; i < win->m_buttonCount; ++i)`
  with `button->m_id` in the compare restores the reference single guard
  (`cmp edx,eax; jle`), the shrink-wrapped `push ebp`/`pop ebp` around the loop
  with `ebp` holding the id, `eax` as index and `edx` as count, and the initial
  clicked/state/result store order with `result = 0` reusing the zero `eax`.
- `TWN_WindowButtonNotify` is now **100.00%**; re-measured TOWN
  Accuracy/Progress **89.69% / 89.69%**, Implemented 210/210, perfect function
  rows 153/210, `.text` parity `0x1863a`, `datacmp` 861 variables / 0 issues,
  10/10 vtables 100%, `verexp` empty, `annotations_lint --strict` clean.
- Naming recheck: decorated symbol
  `?TWN_WindowButtonNotify@@YIXPAVTWN_BUTTON@@PAVTWN_WINDOW@@@Z` confirms
  `void __fastcall TWN_WindowButtonNotify(TWN_BUTTON *, TWN_WINDOW *)`. No
  reference TOWN DLL/REA string mentions `TWN_WindowButtonNotify`; the semantic
  parameter names are retained.

## `TWN_PATH::GetIntList` exact match (2026-12-23)

- REA IDA disassembly `0x1000f4a0` (339 bytes) confirms the reconstruction is
  functionally identical; the 70.36% row was source-shape residue in the
  inlined `strcat`/terminator loop and the `sscanf` locals.
- Zeroing `expanded[outCount]` inside each branch (as in
  `ReadKey`/`GetKey`/`GetRectKey`) restores the reference `in` spill and
  `strcat`/terminator register roles, and dropping the `= 0` initializers from
  `left`/`top`/`width`/`height` removes the four extra zero stores.
- Reading through a local `char *localizedKey = m_value` alias restores the reference
  `[edx+ebx]` SIB operand order for `localizedKey[in]` (the member-array form emitted
  `[ebx+edx]`).
- `TWN_PATH::GetIntList` is now **100.00%** and drops out of the method queue;
  re-measured TOWN Accuracy/Progress **89.83% / 89.83%**, Implemented 210/210.
- Naming recheck: decorated symbol `?GetIntList@TWN_PATH@@QAEXPBD0PAHH@Z`
  confirms `void __thiscall TWN_PATH::GetIntList(const char *, const char *,
  int *, int)`. No reference TOWN DLL string mentions `GetIntList`; the
  canonical name and parameter roles are retained.

## `TWN_FONT::TWN_FONT` exact match (2026-12-23)

- REA IDA disassembly `0x100103c0` (230 bytes) calls `GetLayerId` on the
  constructor argument, stores `m_api`, reloads `m_api` from `[esi]` for the
  outer `GetService(GetLayerId(), 1)` call, and compares the reloaded member
  against zero. The source called both virtuals through the local `api`
  parameter, keeping `api` live in `edi` and forcing an extra saved `ebp`.
- Calling `m_api->GetService(m_api->GetLayerId(), 1)` reproduces the reference
  reload, register roles (`ecx` argument, `ebx` zero, `edi` vtable), stack
  frame, and instruction sequence exactly.
- `TWN_FONT::TWN_FONT` is now **100.00%** and drops out of the method queue;
  re-measured TOWN Accuracy/Progress **89.97% / 89.97%**, Implemented 210/210,
  perfect function rows 155/210, `.text` parity `0x1863a`, `datacmp` 861
  variables / 0 issues, annotation lint clean.
- Naming recheck: decorated symbol `??0TWN_FONT@@QAE@PAVVAPI@@PAVAPI2D@@@Z`
  confirms `TWN_FONT::TWN_FONT(VAPI *, API2D *)`. No reference TOWN DLL string
  mentions `TWN_FONT`; the canonical constructor name is retained.

## `TWN_GAME_SHIP::FleetRemove` exact match (2026-12-23)

- REA IDA disassembly `0x100021c0` (84 bytes) is a top-checked scan of
  `fleet[index - 1]` for `index` 1..7: equal jumps directly to the removal
  body, exhaustion falls through to `mov eax, 1; retn 4` without a second
  bounds test. Our pointer-based `while (*entry != other)` had VC6 /Og rotate
  and peel the loop, cache the entry in `edi` and add an extra saved register;
  indexed `for` loops with `break` plus a post-loop `if (index == 8)` / `>= 8`
  check emitted a redundant compare on the found path.
- Moving the removal block and `return 0` inside the found branch of
  `for (int index = 1; index < 8; ++index)` and leaving `return 1` after the
  loop reproduces the reference control flow, register assignment and epilogue
  without any extra check.
- `TWN_GAME_SHIP::FleetRemove` is now **100.00%** and drops out of the method
  queue; re-measured TOWN Accuracy/Progress **90.12% / 90.12%**, Implemented
  210/210, perfect function rows 156/210, `.text` parity `0x1863a`,
  `datacmp` 861 variables / 0 issues, 10/10 vtables 100%, `verexp` empty,
  `annotations_lint --strict` clean.
- Naming recheck: decorated symbol
  `?FleetRemove@TWN_GAME_SHIP@@QAEHPAU1@@Z` confirms
  `int __thiscall TWN_GAME_SHIP::FleetRemove(TWN_GAME_SHIP *)`. No reference
  TOWN DLL string mentions `FleetRemove` or `other`; the semantic parameter
  name is retained.

## `TWN_FONT::GetFont` exact match (2026-12-23)

- REA IDA/Ghidra disassembly `0x10010530` (602 bytes) confirms the
  reconstruction already matched functionally; the 69.78% row was source-shape
  residue. The reference uses the shared `MAP_FONT`/`RansackFont` form: the
  config scale temp is declared first, height is `(int)(size * scale *
  fontScale)` in float arithmetic, the cache scan tests `m_tail.fontCount`
  directly, `_strlwr` is nested inside `_strcmpi`, and the glyph loop writes
  `glyphs[ch].cx` linearly from the entry's glyph base.
- The reference glyph fallback condition is the shared **unsigned** advance
  test (`TWN_FONT_GLYPH::cx` is `unsigned int`, as in `MAP_FONT_GLYPH`): the
  zero-width check compiles to `test eax,eax; mov [esi],eax; ja` and only
  substitutes 5 when the width is zero.
- `TWN_FONT::GetFont` is now **100.00%** and drops out of the method queue;
  re-measured TOWN Accuracy/Progress **90.26% / 90.26%**, Implemented 210/210,
  perfect function rows 157/210, annotation lint clean.
- Naming recheck: decorated symbol `?GetFont@TWN_FONT@@QAEHPADH@Z` confirms
  `int __thiscall TWN_FONT::GetFont(char *, int)`. No reference TOWN DLL string
  mentions `TWN_FONT`, `GetFont`, or `faceName`; the canonical name is
  retained.

## `TWN_CONTROL::TWN_CONTROL` exact match (2026-12-23)

- REA IDA disassembly `0x1000d820` (76 bytes) confirms the reconstruction was
  functionally identical; the 69.57% row was a VC6 register-allocation and
  scheduling residue. With the four zero stores before the `-1` stores, VC6
  reuses `eax` for `-1` and hoists the memset count to the prologue; the
  reference instead gives `-1` a separate `ecx` live range across the zeros
  (keeping `eax` for zero/one), delaying `mov ecx, 0x20` and `lea edi` until
  after the id/type stores.
- Placing the `m_userData = 0` assignment between the `m_id` and `m_type`
  stores in source makes the zero value live across the `-1` definition while
  the scheduler still emits all four zero stores together, reproducing the
  reference `or ecx, -1`, register roles, store order, vftable placement and
  memset sequence exactly.
- `TWN_CONTROL::TWN_CONTROL` is now **100.00%** and drops out of the method
  queue; re-measured TOWN Accuracy/Progress **90.40% / 90.40%**, Implemented
  210/210, `.text` parity `0x1861a`, `datacmp` 861 variables / 0 issues.
- Naming recheck: decorated symbol `??0TWN_CONTROL@@QAE@XZ` confirms
  `TWN_CONTROL::TWN_CONTROL()`. No reference TOWN DLL string mentions
  `TWN_CONTROL`; the canonical constructor name is retained.

## `TWN_FONT::ClipBlit` exact match (2026-12-23)

- REA IDA disassembly `0x10010280` (313 bytes) confirms the reconstruction
  was functionally identical; the 69.57% row was x87/source-shape residue.
  The reference uses the shared `MAP_FONT`/`MenuFont`/`STATUS_FONT` form: both
  scales are single-precision float divisions of the cached dest/src spans,
  the clipping arithmetic has no `(double)` casts, and the source keeps the
  reference local order (`destLeft`, `destTop`, `destWidth`, `destHeight`,
  `srcRight`, `srcLeft`, `float scaleX`, `srcBottom`, `srcTop`, `float
  scaleY`) without the `originalDstLeft`/offset temporaries.
- `TWN_FONT::ClipBlit` is now **100.00%** and drops out of the method queue;
  re-measured TOWN Accuracy/Progress **90.55% / 90.55%**, Implemented 210/210,
  perfect function rows 159/210, `.text` parity `0x1861a`, `datacmp` 861
  variables / 0 issues, 10/10 vtables 100%, `verexp` empty.
- Naming recheck: decorated symbol `?ClipBlit@TWN_FONT@@QAEXHPAUtagRECT@@0@Z`
  confirms `void __thiscall TWN_FONT::ClipBlit(int, RECT *, RECT *)`. No
  reference TOWN DLL string mentions `ClipBlit`, `srcRect`, or `dstRect`; the
  canonical method and parameter names are retained.

## `TWN_TRADE::MouseMove` exact match (2026-12-23)

- REA IDA disassembly `0x1000c7f0` (365 bytes) confirms the reconstruction was
  functionally identical; the 69.04% row was source-shape/register-colouring
  residue. The reference computes the sell-button state with two independent
  `m_fleetShipIndex` tests (`if (m_fleetShipIndex) sellEnabled = 0;` then
  `if (m_fleetShipIndex && g_selectedShip && !TradeShip540()->m_slot)
  sellEnabled = 1;`), so VC6 emits the duplicate `test eax,eax` and loads
  `g_selectedShip` only after the first guard. The reconstruction had a nested
  block that hoisted the `g_selectedShip` load and produced different register
  roles for the rest of the method.
- The up/down button states are reference branch form (`int upEnabled = 1;
  if (m_selectedRow == m_scrollEdit->m_scrollMin) upEnabled = 0;` and the
  analogous `m_scrollMax - 1` down check), not value-context `(a != b)`
  comparisons that lower to `setne`/`mov edi,edx`. Writing the two conditions as
  imperative clears restores the reference `mov edi,1` / `cmp` / `jne` /
  `xor edi,edi` blocks and leaves the final `ProcessEvent` argument setup in
  the reference registers.
- `TWN_TRADE::MouseMove` is now **100.00%** and drops out of the method queue;
  re-measured TOWN Accuracy/Progress **90.70% / 90.70%**, Implemented 210/210,
  `.text` parity `0x1861a`, `datacmp` 861 variables / 0 issues, 10/10 vtables
  100%, `verexp` empty.
- Naming recheck: decorated symbol `?MouseMove@TWN_TRADE@@UAEHH@Z` confirms
  `int __thiscall TWN_TRADE::MouseMove(int)`. No reference TOWN DLL/REA string
  mentions `MouseMove` or `delta`; the semantic parameter name is retained.

## `TWN_TEXTPANEL::HandleKey` exact match (2026-12-23)

- REA IDA/Ghidra disassembly `0x1000e4f0` (461 bytes) and a VC6 source probe
  show the reference method is `void`, not `int`: every case leaves EAX as the
  incidental value of its last expression (`4094 - m_cursor` from the inlined
  `memcpy`, the decremented cursor, the `strlen` zero, or `key - 8` from the
  switch range check), with no return-value materialization. The call site in
  `Process` discards the result. Declaring the method `void` removes the
  artificial return materialization and updates the decorated symbol to
  `?HandleKey@TWN_TEXTPANEL@@QAEXH@Z`.
- The reference switch block order is 46, 37, 39, 13, 35/36/38/40, 8, default;
  the early paths use `break`/`return;` rather than returning through a shared
  result variable. Case 8 checks `if (result != length)` before the `memcpy` so the
  copy is the fall-through path and the single-byte terminator store is the
  branch; its cursor tail is `result = m_cursor - 1; m_cursor = result;
  m_redraw = 1;` (this prevents the cross-jump merge with case 37).
- `TWN_TEXTPANEL::HandleKey` is now **100.00%** and drops out of the method
  queue; re-measured TOWN Accuracy/Progress **90.98% / 90.98%**, Implemented
  210/210, `.text` parity `0x1858a`, `datacmp` 861 variables / 0 issues,
  `verexp` empty, `annotations_lint --strict` clean.
- Naming recheck: no reference TOWN DLL string mentions `HandleKey` or `key`;
  the semantic parameter name is retained. The return type was corrected to
  `void` from reference code generation and unused call-site result.

## `TwnTradeButtonNotify` exact match (2026-12-23)

- REA IDA disassembly `0x1000cfc0` (1452 bytes) confirms the reconstruction is
  functionally identical; the 67.86% row was source-shape and register-colouring
  residue. The reference keeps `m_selectedRow`, `m_quantity` and `m_totalSum`
  as direct member accesses reloaded after `DrawRowAdjust`, lays out the
  `m_tradeMode < 0` negative arm first in cases 1 and 2, and updates the region
  stock from an inline `(unsigned short)trade->m_quantity` cast before clearing
  `m_quantity`. Writing those expressions directly (instead of local copies) and
  inverting the two `m_tradeMode` conditions restores the reference `mov dx,
  [esi+0xf680]` / `mov ecx, g_regionEntry` / `mov [esi+0xf680], ebx` /
  `add word ptr [ecx+eax*2+0x148], dx` sequence and the `ebp` drag-step /
  `ebx` zero register split.
- `TwnTradeButtonNotify` is now **100.00%** and drops out of the method queue;
  re-measured TOWN Accuracy/Progress **91.13% / 91.13%**, Implemented 210/210,
  perfect function rows 162/210, `.text` parity `0x185aa`, `datacmp` 861
  variables / 0 issues, 10/10 vtables 100%, `verexp` empty.
- Naming recheck: the free function and parameters
  `(TWN_BUTTON *button, TWN_TRADE *trade)` are retained; no reference TOWN
  string or export mentions `TwnTradeButtonNotify`.

## `TWN_DrawText` exact match (2026-12-23)

- REA IDA disassembly `0x10010790` (1024 bytes) confirms the reconstruction was
  functionally identical; the 66.77% row was source-shape, stack-slot and
  branch-shape residue. It mirrors the verified sibling `MenuDrawText` and
  `MapDrawText` shape: drop the `result` local so `fontId = font->GetFont(...)`
  stays in `edi` and failure paths keep the reference leftover `eax`; copy
  `renderRect = measuredRect` before `textRect = measuredRect` and scale the
  copied rect in place (`right -= left; left = 0; bottom -= top; top = 0;
  right += right; bottom += bottom`), restoring the `sub`/`add reg,reg`
  sequence and `/Od` frame-slot order (`renderRect` at +0x38, `renderSurface`
  +0x4c, `sourceRect`/`destRect` at +0x64/+0x74); declare `w` before
  `centerVertically` before `hgt`; and branch on `(flags & bit) != 0` while
  keeping the `align*` mask stores, restoring the reference `mov eax,[flags]`
  reloads.
- `TWN_DrawText` is now **100.00%** and drops out of the method queue;
  re-measured TOWN Accuracy/Progress **91.29% / 91.29%**, Implemented 210/210,
  perfect function rows 163/210, `.text` parity `0x185aa`, `datacmp` 861
  variables / 0 issues, `verexp` empty.
- Naming recheck: decorated symbol
  `?TWN_DrawText@@YAJPAVTWN_FONT@@PADHHHHHHKPBDZZ` confirms
  `long __cdecl TWN_DrawText(TWN_FONT *, char *, int, int, int, int, int, int,
  COLORREF, const char *, ...)`. No reference TOWN DLL string mentions
  `TWN_DrawText` or its local names; the semantic names are retained.

## `TWN_BUTTON::Process` exact match (2026-12-23)

- REA IDA disassembly `0x1000db10` (576 bytes, including the 5-dword jump
  table and 240-byte case map) confirms the reconstruction is functionally
  identical. The remaining gap was source shape: the switch cases must be
  ordered 514, 513, 512, 275 so VC6 emits the reference block layout and
  register allocation; the WM_TIMER remainder uses `dragOffset - dragSteps *
  repeatPeriod` (which lets VC6 reuse the quotient in `eax` with `imul`/`sub`
  instead of a second `idiv`), with the positive branch written first; the
  mouse-move hover uses the normalized `(inside != 0)` ternary and the
  `hover == 1 && !(m_flags & 2)` guard, restoring the `test byte ptr
  [esi+0x28],2` / `jne` / `xor eax,eax` sequence.
- `TOWN.h` carries a guarded `WM_MOUSEWHEEL` fallback (`0x020A`) because the
  VC6 headers hide that message unless `_WIN32_WINNT >= 0x0400`.
- `TWN_BUTTON::Process` is now **100.00%** and drops out of the method queue;
  re-measured TOWN Accuracy/Progress **91.61% / 91.61%**, Implemented 210/210,
  `.text` parity `0x185ca`, `datacmp` 861 variables / 0 issues, `verexp` empty.
- Naming recheck: the reference TOWN DLL has no string mentioning `Process` or
  its parameter names; the existing `TWN_BUTTON::Process(POINT *, int, int,
  int)` semantic names are retained.

## `TWN_SHIPYARD::SelectItem` exact match (2026-12-23)

- REA IDA disassembly `0x10005c00` (770 bytes) confirms the reconstruction is
  functionally identical. The remaining gap was source shape and register
  colouring: access `m_scroll` directly instead of through a local pointer, put
  the `index >= 3` arm first, access `g_worldData->m_ships[m_selectedShip]`
  directly instead of through local `record`/`world` pointers, and use the
  reference `switch (weaponLevel)` layouts for the alt weapons and the
  `m_cannonCost = abs(diff0)` cases 1/2 (VC6 emits the `dec edx` / `dec edx`
  chain and restores the reference base-pointer register split).
- The price block declares `sellPrice` before `buyPrice` and uses a `float`
  spread staged as `fabs(buyPrice - sellPrice) * 0.5`, then `spread *= modifier`,
  then `spread *= 0.01f`, restoring the reference `fmul qword 0.5` / `fimul`
  int modifier / `fmul dword 0.01f` sequence and rounding two independent
  100-unit fields.
- `TWN_SHIPYARD::SelectItem` is now **100.00%** and drops out of the method
  queue; re-measured TOWN Implemented 210/210, `.text` parity `0x185da`.
- Naming recheck: decorated symbol `?SelectItem@TWN_SHIPYARD@@QAEXH@Z`
  confirms `void TWN_SHIPYARD::SelectItem(int index)`; no reference TOWN DLL
  string mentions `SelectItem` or `index`, so the semantic names are retained.

## `TWN_UI_MANAGER::TWN_UI_MANAGER` exact match (2026-12-23)

- REA IDA disassembly `0x10011ba0` (20 bytes) confirms the reconstruction is
  functionally identical: the constructor initializes `count` (0x44), `active`
  (0x48), `pressed` (0x4c) and `redrawAll` (0x40) and returns. The reference
  stores `count = 0` first, then `active = -1`, `pressed = -1`, and
  `redrawAll = 0` last; reordering the assignments in `e_2d.cpp` to that source
  order restored the reference instruction sequence.
- `TWN_UI_MANAGER::TWN_UI_MANAGER` is now **100.00%** and drops out of the
  method queue; re-measured TOWN Accuracy/Progress **91.95% / 91.95%**,
  Implemented 210/210, `.text` parity `0x185da`, `datacmp` 861 variables /
  0 issues.
- Naming recheck: no reference TOWN DLL string mentions the constructor or its
  members; the existing `TWN_UI_MANAGER` field names are retained.

## `TWN_UI_MANAGER::UiDispatch` effective match (2026-12-23)

- REA IDA disassembly `0x10011f20` (554 bytes) confirms the reconstruction is
  functionally identical; the 61.99% row was source-shape and compiler-entropy
  residue, not missing statements. The reference sets a hit index to `-1` only
  on scan exhaustion (exhausted scans fall through `or ebx,-1`, while a
  successful break jumps past it), handles `active`/`pressed` overrides as two
  independent `if` statements, and dispatches the post-`Input` button handling
  through a `switch (event)` with the `WM_LBUTTONDOWN`/`WM_LBUTTONUP` subtractions.
- Rewriting the three widget scans in `e_2d.cpp` as bounded `for (;;)` loops
  with the `if (index >= this->count) { index = -1; break; }` check at the top,
  replacing the `else if` override with the second independent `if`, and using
  the two-case `switch (event)` restores the reference instruction stream modulo
  VC6 register coloring (the remaining raw diff is only callee-saved/caller-saved
  color choice: raw matching 73.17%). reccmp marks the row **100.00% effective**
  (`effective: true`), so it drops out of the method queue.
- Re-measured TOWN Accuracy/Progress **92.26% / 92.26%**, Implemented 210/210,
  `.text` parity `0x185ea`, `datacmp` 861 variables / 0 issues, 10/10 vtables
  100%, `verexp` empty, annotation lint clean.
- Naming recheck: decorated symbol `?UiDispatch@TWN_UI_MANAGER@@QAEHHHH@Z`
  confirms `int __thiscall TWN_UI_MANAGER::UiDispatch(int, int, int)`. No
  reference TOWN DLL string mentions `UiDispatch`, `event`, `wParam` or `lParam`;
  the semantic parameter names are retained.

## `TWN_SHIPYARD::UpdateCost` exact match (2026-12-23)

- REA IDA disassembly `0x10005310` (749 bytes) confirms the reconstruction is
  functionally identical. The remaining gap was expression shape and VC6
  stack-slot coloring: stage `spread` as `float` (`fabs(buyPrice - sellPrice) *
  0.5`, then `spread *= modifier`, `spread *= 0.01f`), declare `sellPrice`
  before `buyPrice`, and compute the ship-value float terms with C-style casts
  so VC6 emits the reference `fmul 0.01f` / `fmul st(1)` / `fmul 0.25f`
  sequence instead of folding them.
- The four repair-cost formulas use scoped blocks that stage `int damage` and
  `float fraction = static_cast<float>(damage) * 0.01f` before the cost
  expression. The named `fraction` boundary stops VC6 from reassociating
  `0.01f` and `0.25f` into `0.0025f` (the flat one-expression
  `static_cast<float>(damage) * 0.01f * sellPrice * 0.25f` scored 97%), so the
  clean form keeps the reference `fmul 0.01f` / `fmul st(1)` / `fmul 0.25f`
  instruction stream at **100.00%** without redundant nested C-style casts.
- Reusing the `sellPrice` local for the rounded 100-unit price restores the
  reference `0x10c` stack frame and three-slot layout (`sellPrice`/rounded
  price/`rigCost` scratch in `var_10C`, `rigBase` in `var_108`,
  `buyPrice`/`hullBase` in `var_104`); the source comment documents the reuse.
- `TWN_SHIPYARD::UpdateCost` is now **100.00%** and drops out of the method
  queue; re-measured TOWN Accuracy/Progress **92.32% / 92.32%**, Implemented
  210/210, perfect function rows 168/210, `.text` parity `0x185ea`,
  `datacmp` 861 variables / 0 issues, 10/10 vtables 100%, `verexp` empty,
  annotation lint clean.
- Naming recheck: decorated symbol `?UpdateCost@TWN_SHIPYARD@@QAEXXZ` confirms
  `void __thiscall TWN_SHIPYARD::UpdateCost()`. No reference TOWN DLL string
  mentions `UpdateCost`, `roundedPrice`, `hullBase` or `rigBase`; the reference
  DLL does contain IDF field names `sellprice`/`buyprice` matching the
  `GAME_SHIP_RECORD` fields, so the semantic local names are retained.

## `TWN_ShipyardButtonNotify` exact match (2026-12-24)

- REA IDA disassembly `0x10006fa0` (1835 bytes) confirms the reconstruction is
  functionally identical: all cases, handlers, calls and the four repair-cost
  loops are present. The shared tail `m_redraw = 1` replaced the duplicated
  per-case `m_redraw = 1; return;` epilogues, letting VC6 tail-duplicate the
  common exit into each `break` case.
- Restoring the local `TWN_SHIPYARD *shipyard = self` handle used throughout
  the callback fixes VC6's field/subtraction operand ordering in the repair
  loops; moving `m_refresh = 1` after the weapon update in case 13 fixes the
  remaining store schedule. `TWN_ShipyardButtonNotify` is now **100.00%**
  and drops out of the method queue.
- Re-measured TOWN Accuracy/Progress **92.34% / 92.34%**, Implemented 210/210,
  perfect function rows 169/210, `.text` parity `0x185ea`, `datacmp` 861
  variables / 0 issues, 10/10 vtables 100%, `verexp` empty.
- Naming recheck: the decorated symbol `?TWN_ShipyardButtonNotify@@YIXPAVTWN_BUTTON@@PAVTWN_SHIPYARD@@@Z`
  confirms the callback parameter types; no reference TOWN string mentions the
  callback or its local `shipyard` handle, so the semantic names are retained.

## `TWN_SwitchScreen` exact match (2026-12-24)

- REA IDA disassembly `0x10008410` (75 bytes) confirms the reconstruction is
  functionally identical: `index < 0` returns immediately with no frame, the
  `index == 15` branch calls the dispatch virtual slot and returns its result,
  and the screen-change branch stores `g_screenSwitchPending = 1` and
  `g_requestedScreen = index`, then tail-jumps through
  `g_screenWindows[g_activeScreen]->Activate()` (`jmp dword ptr [edx+8]`).
- The local `int result` in `TOWN.cpp` forced a `push ecx`/`pop ecx` frame and
  made VC6 emit a call/return pair instead of the reference tail jump. Removing
  the local and using direct returns (falling off the non-negative branches
  like the reference) restored the exact 75-byte instruction stream.
- `TWN_SwitchScreen` is now **100.00%** and drops out of the method queue;
  re-measured TOWN Accuracy/Progress **92.52% / 92.52%**, Implemented 210/210,
  perfect function rows 170/210, `.text` parity `0x185da`, `datacmp` 861
  variables / 0 issues, 10/10 vtables 100%, `verexp` empty.
- Naming recheck: the decorated symbol `?TWN_SwitchScreen@@YIHH@Z` confirms
  `int __fastcall TWN_SwitchScreen(int index)`. No reference TOWN DLL string
  mentions `TWN_SwitchScreen` or `index`, so the semantic names are retained.

## `TWN_SHIPYARD::Show` exact match (2026-12-24)

- REA IDA/Ghidra disassembly `0x10004CC0` already matched the reconstruction
  functionally; the 61.16% row was source-shape, frame-layout and scheduling
  residue. The reference frame is `0x225cc`: `TWN_IDF` at `[esp+0x31c]`, a
  main 256-byte buffer at `[esp+0x21c]` used for every path/title/final
  `sprintf`, an `islandDescription` buffer at `[esp+0x11c]` used as the island text read
  destination and title format source, and a third 256-byte island-path buffer
  at `[esp+0x1c]`. Splitting the island path buffer from the main buffer,
  removing the local `world`/`shipClass`/`row` copies, and accessing
  `g_worldData->m_ships[i]` directly restored the frame size, all buffer
  offsets and the outer ship-list register coloring (offset in `ebx`, inner
  index in `esi`, line pointer in `edi`).
- The `m_buttonSlots[9]` comparison uses the signed
  `m_fleetIndex < static_cast<int>(g_fleetCount) - 1` form, and the
  `SelectItem` call uses the reference inverted ternary
  `static_cast<int>(g_shipIndex) >= 0 ? 0 : 3`, reproducing the reference
  `setl`/`and`/`add` sequence.
- The island file loop is written as `while (1) { if (feof(file)) break; ... }`
  so VC6 keeps the reference top-of-loop `test _flag,0x10` plus back-edge
  `jmp` instead of rotating the loop. The ship-list `sprintf` passes
  `g_worldData->m_ships[i].filename` directly (the reference recomputes the
  address from the `ebx` record offset instead of loading the cached local).
- The rig-ratio store is placed between `m_rigBase = rigPercent;` and the
  `m_hullTarget`/`m_rigTarget` stores; VC6 then schedules the reference load
  order (`g_selectedShip` into `ecx`, `m_hullBase` into `edx`, `fild` from
  `[esp+0x10]`, `mov ecx,ebp` after `fstp`) and reaches **100.00%**.
- `TWN_GetRigPercent` was actually a `TWN_SHIPYARD` member: every reference
  call site loads `ecx = this` before the call (`Show` `0x10005133`,
  `ApplyRepair` `0x10006cdd`/`0x10006cff`). It is now
  `TWN_SHIPYARD::GetRigPercent()` with annotation symbol
  `?GetRigPercent@TWN_SHIPYARD@@QAEMXZ`; this also aligns the call sites and
  improves `ApplyRepair` from 43.66% to 43.99%. `GetRigPercent` remains
  effective 100% (raw 80% register-swap residue).
- `TWN_SHIPYARD::Show` is now **100.00%** and drops out of the method queue;
  re-measured TOWN Accuracy/Progress **92.71% / 92.71%**, Implemented 210/210,
  perfect function rows 171/210, `.text` parity `0x185fa bytes on both sides`,
  `datacmp` 861 variables / 0 issues, 10/10 vtables 100%, `verexp` empty,
  `annotations_lint --strict` clean.
- Naming recheck: decorated symbol `?Show@TWN_SHIPYARD@@UAEXXZ` confirms
  `void __thiscall TWN_SHIPYARD::Show()`; no reference TOWN DLL string
  mentions `Show`, `islandPath`, `GetRigPercent`, or the local buffer names,
  so the semantic names are retained.

## `TWN_PATH::ResolveApp` reconstruction (2026-12-24)

- REA IDA `0x1000EC70` (624 bytes) and `0x1000EAC0` confirm the shared
  `#`/`@` token expansion path: inline `TWN_SplitToken`-equivalent checks and
  `remaining--` loop, `GetPrivateProfileStringA` read, recursive
  `ResolveTemplate`/`ResolveApp` calls, the `ReadKey`/`GetKey` `$` language
  expansion loop (`unsigned int out = 0; expanded[0] = 0; if (returned) {
  unsigned int in = 0; ... }`), tail `strcat(destination, segment)` and
  inlined `strcpy(source, destination)`.
- Added a file-local inline `SplitPathToken` with the exact `TWN_SplitToken`
  body (`if (!source || !out || !delim) return 0`, `remaining--` loop, ternary
  `source + 1 : source`) and kept the reference control flow: early `if (!cursor) return;`,
  helper result in `next`, `segment = next` before the profile read, `strcpy`
  tail, and the reference `in < strlen(returned) + 1` loop condition.
- The reference has one shared epilogue on both paths with no EAX setup, so
  `ResolveApp` is `void` (`?ResolveApp@TWN_PATH@@QAEXPBDPAD@Z`); updated
  `TOWN.h` and the catalogue symbol.
- The `$` language expansion loop is the same clean `for (unsigned int in = 0;
  in < strlen(returned) + 1; ++in)` form as `GetKey`/`GetKeyInto`, with the
  terminator store in each branch. Re-anchoring `next = segment` at loop entry
  (a no-op invariant between the two semantic token pointers, eliminated by
  C2) keeps the tail comparison on the `segment` variable; this reproduces the
  reference allocation (`this` in `ebx`, `next` and `segment` in the two stack
  slots, tail loading `segment` from `[esp+0x14]`) and the full 221-instruction
  body.
- `TWN_PATH::ResolveApp` is now **100.00%**; re-measured TOWN
  Accuracy/Progress **99.93% / 99.93%**, Implemented 210/210, `.text` parity
  `0x1854a` bytes on both sides, `datacmp` 862 variables / 0 issues, 10/10
  vtables 100%, `verexp` empty, `annotations_lint --strict` clean.
- Naming recheck: the reference TOWN DLL carries no exported symbol for this
  method; no reference TOWN DLL string mentions `ResolveApp`, `segment`,
  `next`, `SplitPathToken` or the local buffer names, so the semantic names
  are kept.

## `TWN_SHIPYARD::UpdateMode` exact match (2026-12-24)

- REA IDA disassembly `0x100056C0` (1342 bytes) confirms the reconstruction is
  functionally identical. Every return path ends directly after the
  `m_refresh = 1` store with no EAX materialization, so the method returns
  `void`; updated `shipyard.h`, `shipyard.cpp` and the catalogue symbol to
  `?UpdateMode@TWN_SHIPYARD@@QAEXH@Z`.
- The mode assignment is written as `if (selectedRow == 0) m_actionMode = 0;
  else if (selectedRow > 1) m_actionMode = 1;`, matching the reference
  `test eax,eax; jnz ...; mov [esi+0x1400c],eax; jmp ...; cmp eax,edi; jle ...;
  mov [esi+0x1400c],edi` layout.
- The dispatch is a `switch (m_actionMode)` with cases 0/1/2 and a shared
  trailing `m_refresh = 1;`; VC6 emits the reference `sub eax,0; je ...;
  dec eax; je ...; dec eax; jne ...` chain and lays the blocks out in the
  reference order (case 2, case 1, case 0, shared tail), with the common tail
  duplicated into each case epilogue.
- Inverting the mode-1 conditions (`g_shipIndex >= 0`, `m_minClass >
  record->shipClass`, `*TwnShipyardGold() < m_buyPrice`) reproduces the
  reference fallthrough arms and branch order (`jge`/`jle` polarity and the
  negative-path block placement).
- Placing `m_hullTarget = m_hullBase;` before `m_rigTarget = m_rigBase;` in
  case 0 produces the reference load/store schedule (`rigBase` into `ecx`,
  `hullBase` into `eax`, `rigTarget` store, then `hullTarget` store).
- `TWN_SHIPYARD::UpdateMode` is now **100.00%** and drops out of the method
  queue; re-measured TOWN Accuracy/Progress **93.00% / 93.00%**, Implemented
  210/210, perfect function rows 182/210, `.text` parity `0x1862a bytes on both
  sides`, `datacmp` 861 variables / 0 issues, 10/10 vtables 100%, `verexp`
  empty, `annotations_lint --strict` clean.
- Naming recheck: decorated symbol `?UpdateMode@TWN_SHIPYARD@@QAEXH@Z`
  confirms `void __thiscall TWN_SHIPYARD::UpdateMode(int)`. No reference TOWN
  DLL string mentions `UpdateMode` or `selectedRow`; the semantic parameter
  name is retained.

## `TWN_CreateTextBox` reconstruction (2026-12-24)

- Functional identity checked against REA IDA `0x1000A420` (660 bytes):
  same `sscanf`/`GetKey` call, `GetSpriteRect` layout reads, x87 coordinate
  math, layout-field stores, box fields, `CreateEditBox`, `OffsetRect` x2,
  `AttachEditBoxButtons`, decor rect calls and `TWN_FillRect` tail; every
  branch and call is present.
- The `sscanf` argument evaluation is nested
  (`sscanf(g_townPath->GetKey(app, key), ...)`), so VC6 pushes the format and
  destination pointers before the `GetKey` call; the old separate `text`
  local evaluated `GetKey` first.
- Layout stores are interleaved with the coordinate computations
  (`xPos`, then `yPos`/`xPos2`/`yPos`, then `bottom`/`xPos3`, then
  `top`/`height`), and `box.bottom = top + height` reproduces the reference
  `sub eax,ecx; mov [esi+0x4c],eax; add eax,ecx` reuse.
- `TWN_CreateTextBox` rose from **60.50% to 97.50%**; re-measured TOWN
  Accuracy/Progress **93.18% / 93.18%**, Implemented 210/210, exact function
  rows 172/210, `.text` parity `0x1862a bytes on both sides`, `datacmp` 861
  variables / 0 issues, 10/10 vtables 100%, `verexp` empty.
- Residue (2 rows of codegen, all behavior identical):
  1. The `top = yPos + rectA.bottom + 1` LEA is encoded
     `lea ecx,[ecx+ebx+1]` instead of `lea ecx,[ebx+ecx+1]` while the
     destination and source registers are the same (`ebx` = yPos,
     `ecx` = rectA.bottom).
  2. The three unused decor `RECT` locals are allocated in reverse stack
     order: our block1 passes `0x80,0x70,0x60`, reference `0x60,0x70,0x80`
     (block2 is the inverse). C2's `order_stack_object` /
     `pack_stack_slots` / `sort_stack_slots_by_density` path orders the
     equal-size, equal-ref locals by reference order; making them a 48-byte
     array or struct restores the decor addresses but changes the frame-slot
     set and rotates the other 16-byte and 4-byte local slots away from the
     reference. The method is left at 97.50% and marked done in the queue.
- Naming recheck: decorated symbol
  `?TWN_CreateTextBox@@YIHPBD0PAXPAVTWN_2D@@H1HH@Z` confirms the parameter
  types; no reference TOWN DLL string mentions the local names, so the
  existing semantic names are kept (the three scratch rects keep their
  inherited `r36`/`r37`/`r38` names).

## `TWN_ShipyardDialogCallback` exact match (2026-12-25)

- Functional identity checked against REA IDA `0x10007b00` (135 bytes): the
  callback decrements `button`; only zero (`button == 1` before decrement)
  takes the shipyard path. With nonzero `callbackData` or a found "tartana"
  ship it refreshes the window and returns `g_shipyardWindow`; a negative
  `FindShip` result refreshes and returns that result; other button values
  refresh and return the decremented button.
- The reference shape is a single local `int result` and one shared
  `m_refresh = 1; return result;` tail. VC6 tail-duplicates that tail into
  the three epilogues (`eax`/`ecx`/`edx`), giving the reference block order
  and register choices. Writing `if (--button == 0)` reproduces the leading
  `mov eax,edx; dec eax; jne` dispatch; an explicit `result` assignment in
  each branch reproduces the main-path register allocation with no saved
  register.
- `TWN_ShipyardDialogCallback` is now **100.00%** and drops out of the method
  queue; re-measured TOWN Accuracy/Progress **93.37% / 93.37%**, Implemented
  210/210, perfect function rows 173/210, `datacmp` 861 variables / 0 issues,
  10/10 vtables 100%, `verexp` empty.
- Naming recheck: decorated symbol `?TWN_ShipyardDialogCallback@@YIHHH@Z`
  confirms two `int` parameters; no reference TOWN string mentions the
  callback or its local/parameter names, so the semantic names are retained.

## `TWN_TRADE::GenerateGoods` reconstruction (2026-12-26)

- Functional identity checked against REA IDA `0x1000b2e0` (2173 bytes):
  the reference constructs and destroys two `TWN_IDF` locals (the second is
  only constructed/destructed), parses the island `.gst` plus/minus/`!` lists
  with pointer-walking copies, walks `goods.idf` for up to 32 goods, builds
  found flags, rolled price/quantity/stock state, writes the `elapsedDays`
  loop and stock clamp, applies the price modifier/price delta and clamps,
  then sets state/image. The reconstruction represents the second IDF local
  (`islandsIdf`, constructor/destructor side effects), uses the reference
  top-tested `while (1) { if (feof(fp)) break; ... }` island-list loop and
  bang/minus/plus pointer declaration order, leaves `goodClass`/`price`
  uninitialized before `sscanf`, uses uninitialized `priceFactor`, and keeps
  the `int buy` and `signed char buyByte`/`sellByte` locals.
- Source-shape fixes against the reference disassembly: the island price
  product is grouped as `(float(type[2]) * 0.01f) * price` so x87 emits
  `fmul 0.01f` before `fimul price`; `priceDelta` and `buy` are loaded
  through a local `TWN_TRADE_REGION_VIEW *region`; the stock clamp uses a
  local `stockPtr` for the entry, which restores the reference frame layout
  (`minusCount` `0x2c`, `stockOffset` `0x30`, `foundMinus` `0x34`,
  `bangCount` `0x38`, `plusCount` `0x3c`) and all named/temp scalar slots;
  the counters are declared minus/plus/bang; the equality check is written
  `buyPrice == sellPrice`.
- Remaining residue: with `stockPtr` the clamp emits `lea edi,[edx+eax]` and
  stores directly through `[edi]` instead of loading `stockOffset` into
  `edi` and reloading `g_regionEntry` (`mov [edi+edx],si`), which also leaves
  the end-of-loop `stockOffset` reload in `eax` instead of reusing `edi`.
  The day-loop `g_regionFlags`/`goodClass` operand registers are
  `ecx`/`edx` versus the reference `edx`/`ecx`, the price-update
  `g_priceModifier`/`g_tradeSkillBonus`/`buy`/`price` temps swap `eax`/`ecx`,
  and the equality compare keeps one extra reload/reordered compare. All
  statements, branches, calls and data references are present; these are
  C2 register-colouring/scheduling tie-breaks.
- `TWN_TRADE::GenerateGoods` rose from **89.21% to 95.57%**; re-measured TOWN
  Accuracy/Progress **99.84% / 99.84%**, Implemented **210 / 210**, `datacmp`
  862 variables / 0 issues, vtables 100% in reccmp.
- Naming recheck: decorated symbol `?GenerateGoods@TWN_TRADE@@QAEXHHHH@Z`
  confirms `void __thiscall TWN_TRADE::GenerateGoods(int, int, int, int)`;
  no reference TOWN DLL string mentions `GenerateGoods` or its locals, so the
  semantic names (including the second `islandsIdf` IDF) are retained.

## `TWN_PATH::ResolveTemplate` exact match and void UI signatures (2026-12-25)

- REA IDA `0x1000eac0` (384 bytes) shows the reference returns no explicit
  value: the `#key#` expansion loop uses the inlined `SplitPathToken` helper
  with its `strlen`/delimiter checks, then `if (segment) strcat(...)` and an
  inlined `strcpy(source, destination)` whose copy length remains in `eax`
  (so callers see `strlen(destination) + 1` as leftover `eax`). The function
  is `void`, not `const char *`: writing `if (cursor) { do { ... } while (cursor); ...
  strcpy(...); }` with no `return` produces the reference `je` to the shared
  epilogue and avoids the early-return block layout.
- The local `const char *next = SplitPathToken(cursor, keyName,
  &g_templateDelimiter); segment = next;` is required for the reference
  register allocation: it makes VC6 spill `this` into the frame-base slot
  (frame `0xc04`) and keep `cursor` in `edi`, `segment` in `ebp`, with `ebx`/`esi`
  as copy temporaries. The inlined `strcat`/`strcpy` then match instruction
  for instruction.
- The same `void` return applies to the sibling UI methods whose reference
  bodies fall off the end without materializing `eax`: `TWN_WINDOW::Create`,
  `TWN_SHIPYARD::Create`, `TWN_TRADE::Create` and `TWN_PATH::GetKeyInto`
  (declared `void` in `TOWN.h`/`shipyard.h`/`trade.h` and their catalogue
  symbols updated to `UAEXXZ`/`QAEXPAD`/`QAEXPBD0PAD`). This also removed the
  trailing `mov eax` residue in `TWN_SHIPYARD::Create` and
  `TWN_TRADE::Create`.
- `TWN_PATH::ResolveTemplate` is **100.00%** and drops out of the method
  queue; `TWN_WINDOW::Create`, `TWN_SHIPYARD::Create` and
  `TWN_TRADE::Create` are **100.00%** as well; `TWN_PATH::ResolveKey` is
  **100.00%**. Re-measured TOWN Accuracy/Progress **93.71% / 93.71%**,
  Implemented 210/210, `.text` parity `0x185fa bytes on both sides`,
  `datacmp` 861 variables / 0 issues, 10/10 vtables 100%, `verexp` empty,
  `annotations_lint --strict` clean.
- Naming recheck: the canonical PDB names now carry the reconstructed void
  signatures (`?ResolveTemplate@TWN_PATH@@QAEXPAD@Z`,
  `?GetKeyInto@TWN_PATH@@QAEXPBD0PAD@Z`, `?Create@TWN_WINDOW@@UAEXXZ`,
  `?Create@TWN_SHIPYARD@@UAEXXZ`, `?Create@TWN_TRADE@@UAEXXZ`); no reference
  TOWN string mentions these names or local buffers, so semantic local names
  (`destination`, `keyName`, `returned`, `segment`, `next`) are retained.

## `TWN_GAME_SHIP::FleetAssign` exact match (2026-12-25)

- REA IDA `0x10002380` (118 bytes) shows the reference scans `m_slots[0..5]`
  for the previous ship at `m_slots[index]` (`index` from `other->m_slot`,
  range `0..5`), clears the matching slot, stores `other` into `m_slots[index]`,
  zeroes `other->m_locationType` and returns `0`; a null ship returns `3` and
  an out-of-range slot returns `-1`.
- The search stores the matched index in `int found = -1` and clears
  `m_slots[found]` under `if (found >= 0)`. That keeps the slot index in `edi`
  and the old ship in `esi` and emits the reference `test eax, eax; jl` before
  the clear; the earlier direct clear/break form swapped `esi`/`edi` and
  omitted that guard, leaving the row at **57.50%**.
- `TWN_GAME_SHIP::FleetAssign` is now **100.00%** and drops out of the method
  queue; re-measured TOWN Accuracy/Progress **93.91% / 93.91%**, Implemented
  **210 / 210**, perfect function rows **175 / 210**, `.text` parity
  `0x185fa bytes on both sides`, `datacmp` 861 variables / 0 issues, 10/10
  vtables 100%, `verexp` empty.
- Naming recheck: catalogue symbol `?FleetAssign@TWN_GAME_SHIP@@QAEHPAU1@@Z`
  confirms `int __thiscall TWN_GAME_SHIP::FleetAssign(TWN_GAME_SHIP *)`;
  no reference TOWN DLL string mentions `FleetAssign`, `other`, `index`,
  `old`, `found` or `i`, so the semantic names are retained.

## `TWN_SHIPYARD::Input` exact match (2026-12-25)

- Functional identity checked against REA IDA `0x10006940` (601 bytes): the
  reference dispatches `WM_KEYDOWN` (`VK_ESCAPE` sets the first button's
  `m_dragStep` then calls its virtual `Update`; `VK_UP`/`VK_DOWN` adjust the
  selected ship row and call `SelectItem`), `WM_LBUTTONDOWN` (loops over
  `m_weaponRects[0..m_weaponChoiceCount]`, updates `m_selectedWeaponChoice`,
  and toggles button 13 through the gold/cost/fleet/slot guards), and
  `WM_MOUSEWHEEL` (scales the signed wheel delta by the float `0.0083333338f`,
  takes `abs`, and repeats `Input(256, 38/40, 0)`), then forwards the event
  through `m_ui2d->ProcessEvent` and returns 1.
- The reference keeps one `result = 1` local in `ebp` for all true stores,
  `SetActive(1)`, `m_refresh`, `m_dragStep` and the return value. The prior
  reconstruction used literals and extra `first`/`canRefit` temporaries,
  emitting duplicate branches and a late `mov eax, 1`. The weapon-click block
  was rewritten as direct nested `if`/`else` `SetActive` calls, the
  out-of-range sentinel test as `> 100 || < 0` (restoring the reference
  `cmp/jg` + `test/jge` pair), the wheel scale as a float literal with
  `(delta > 0) ? 38 : 40` (restoring `setle`/`and -2`/`add 40`), and the
  escape path to store before loading the vtable.
- `TWN_SHIPYARD::Input` is now **100.00%** and drops out of the method queue;
  re-measured TOWN Accuracy/Progress **94.11% / 94.11%**, Implemented
  **210 / 210**, perfect function rows **176 / 210**, `.text` parity
  `0x185fa bytes on both sides`, `datacmp` 861 variables / 0 issues, 10/10
  vtables 100%, `verexp` empty, `annotations_lint --strict` clean.
- Naming recheck: decorated symbol `?Input@TWN_SHIPYARD@@UAEHHHH@Z` confirms
  `int __thiscall TWN_SHIPYARD::Input(int, int, int)`; no reference TOWN DLL
  string mentions `Input`, `event`, `wParam` or `lParam`, so the semantic
  parameter names are retained.

## `TWN_2D::AttachEditBoxButtons` exact match (2026-12-25)

- Functional identity checked against REA IDA `0x1000f900` (377 bytes):
  the reference validates `edit`, scans `m_widgets[0..m_widgetCount]` for it,
  creates the UP button with id 0 / `upRect`, assigns `edit->m_scrollUp`, calls
  `SetSize(60)`, then repeats for the DOWN button with id 1 / `downRect` and
  `edit->m_scrollDown`. The reconstruction's duplicated `new`/`Setup`/widget
  registration blocks were wrong in source shape: the reference is the
  inlined body of two `TWN_2D::CreateButton` calls (the same function is at
  `0x1000f720`). Calling `CreateButton(0, upRect, state, flags,
  (int)TWN_NoopCallback, (int)edit)` and `CreateButton(1, downRect, ...)` lets
  VC6 `/Ob2` inline both calls and reproduces the reference 134-instruction
  sequence exactly: `esi` holds `this`, `edi` holds the button pointer, the
  two inline call sites keep their three separate down failure/success
  return tails, and every call/offset/branch matches.
- `TWN_2D::AttachEditBoxButtons` is now **100.00%** and drops out of the method
  queue; re-measured TOWN Accuracy/Progress **94.32% / 94.32%**, Implemented
  **210 / 210**, perfect function rows **177 / 210**, `.text` parity
  `0x1862a bytes on both sides`, `datacmp` 861 variables / 0 issues, 10/10
  vtables 100%, `verexp` empty.
- Naming recheck: decorated symbol
  `?AttachEditBoxButtons@TWN_2D@@QAEXPAVTWN_EDITBOX@@PAUtagRECT@@1HH@Z`
  confirms `void __thiscall TWN_2D::AttachEditBoxButtons(TWN_EDITBOX *,
  RECT *, RECT *, int, int)`. No reference TOWN DLL string mentions
  `AttachEditBoxButtons` or its local names, so the semantic names (`edit`,
  `upRect`, `downRect`, `state`, `extraFlags`, `flags`, `up`, `down`) are retained.

## `TWN_GAME_SHIP::GetSkill` exact match (2026-12-25)

- REA IDA disassembly `0x10002400` (95 bytes) shows the parameter is a signed
  `int`: after the `index == 9` shortcut it checks `index < 0 || index >= 9`
  with `test edi,edi; jl` and `cmp edi,9; jge`, returning `1` through a shared
  epilogue (`mov eax,1` at `0x10002456`). The reconstruction declared
  `unsigned int index`, so VC6 emitted a single unsigned `cmp edi,8; jbe`
  guard and duplicate epilogues.
- Rewriting `GetSkill(int index)` with an uninitialized `int skillValue` assigned
  `1` on the invalid branch and returned once after the `else` block
  (`if (index < 0 || index >= 9) skillValue = 1; else { skillValue = m_stats[index];
  for (int i = 0; i < 6; ++i) { if (m_slots[i]) skillValue +=
  m_slots[i]->m_stats[index]; } skillValue -= m_level; if (skillValue < 0) return 0; }
  return skillValue;`) also restored the reference loop register roles (partial sum
  in `eax`, slot pointer in `edx`) and the signed `sub eax,edx; jns` clamp with
  `xor eax,eax` on the negative path.
- `TWN_GAME_SHIP::GetSkill` is now **100.00%** and drops out of the method
  queue; updated `shipyard.h`, `ship.cpp` and the catalogue symbol to
  `?GetSkill@TWN_GAME_SHIP@@QAEHH@Z`. Re-measured TOWN Accuracy/Progress
  **94.74% / 94.74%**, Implemented 210/210, `.text` parity `0x1861a` bytes on
  both sides, `datacmp` 861 variables / 0
  issues, 10/10 vtables 100%, `verexp` empty, `annotations_lint --strict`
  clean.
- Naming recheck: decorated symbol `?GetSkill@TWN_GAME_SHIP@@QAEHH@Z` confirms
  `int __thiscall TWN_GAME_SHIP::GetSkill(int)`. No reference TOWN DLL string
  mentions `GetSkill` or `TWN_GAME_SHIP` (`skill` appears only in the
  `RESOURCE\WORLDS\skills.idf` data string), so the semantic names are
  retained.

## `TWN_TRADE::ChangeQuantity` exact match (2026-12-25)

- Functional identity checked against REA IDA `0x1000cdb0` (526 bytes):
  the method scales `delta` by 10 while Shift is held, applies the selected
  good's `type == 1` 20-unit step, clamps to zero, caps by ship cargo in sell
  mode or region stock in buy mode, trims quantity while the recomputed
  `CalcShipWeight()` exceeds ship capacity, recomputes `m_totalSum` with the
  `0.05f` type-1 factor, repeatedly decrements quantity while `gold +
  m_totalSum <= 0`, then clamps/recomputes once more, calls `DrawTradeInfo()`
  and sets `m_refresh = 1`.
- Source-shape fixes that restored the reference codegen:
  - Removed the cached `row` / `GAME_GOODS *good` locals and accessed
    `m_goods[m_selectedRow]` directly, so C2 forms the `&type` pointer in
    `edi`, reuses `edi` for the ship-index capacity temporary in the weight loop,
    and reloads `m_selectedRow` only where the reference does.
  - Reused the initial `qtyFactor` in the buy loop and expressed the loop
    type-1 factor as the reference ternary, which makes C2 keep the float
    factor on the x87 stack, emit `fld [price]` / `fmul st(1)` with the trailing
    `fstp st`, and order the two stack spills as in the reference (`price` at
    `[esp+0xc]`, decremented quantity temporary at `[esp+0x14]`).
  - Kept the initial sum in a real `total` local used by the loop condition
    (`total = m_totalSum` at the loop tail), which restores the reference
    initial `lea edx,[ebx+eax]`, loop decrement in `ecx`, and bottom
    `add eax,ebx` register allocation.
- `TWN_TRADE::ChangeQuantity` is now **100.00%** and drops out of the method
  queue; re-measured TOWN Accuracy/Progress **94.53% / 94.53%**, Implemented
  **210 / 210**, perfect function rows **178 / 210**, `.text` parity
  `0x1862a bytes on both sides`, `datacmp` 861 variables / 0 issues, 10/10
  vtables 100%, `verexp` empty, `annotations_lint --strict` clean, blindspots
  and structure audit unchanged (0 strong outside-IDA starts, 0 unexplained
  module bytes).
- Naming recheck: decorated symbol `?ChangeQuantity@TWN_TRADE@@QAEXH@Z`
  confirms `void __thiscall TWN_TRADE::ChangeQuantity(int)`; the reference
  TOWN DLL has no `ChangeQuantity`, `TWN_TRADE` or `delta` strings, so the
  semantic parameter name is retained.

## `TWN_GAME_SHIP::UpdateExperience` exact match (2026-12-25)

- Functional identity checked against REA IDA disassembly `0x10002220`
  (352 bytes, 103 instructions): the method adds `amount` to
  `m_experience`, walks the `3000 * 1.92^n` rank thresholds with the
  x87/`__ftol` loop, recomputes `m_nextRank` on rank-up, awards 5/4/3 free
  skill points per rank gain from the `m_blockFlags` bits, clamps
  `m_level = 6 - (m_rankNum - 1) / 2 - m_shipClass` at zero, and recurses
  through `m_parent` with halved `amount` until the player or null parent.
  Every statement, call and branch is present.
- Source-shape fixes that restored the reference spine and 103-instruction
  body:
  - `ship->m_experience += amount; int remainingXp = ship->m_experience;`
    instead of a local accumulated sum restores the reference `ecx` sum /
    `ebx` remaining register roles and the `mov eax, 0xbb8` schedule.
  - A single `threshold` variable in a `while (1) ... break` loop avoids
    VC6's first-iteration peeling of `for (;;)` and emits the reference
    `fild`/`sub`/`fmul`/`__ftol` loop with the unconditional `jmp` tail.
  - Leaving `nextRankXp` uninitialized, writing the inner test as
    `if (i == 0) ... else if (i == 1) ... else ...`, and loading `flags`
    before storing `m_nextRank` restore the `i==0` fallthrough
    (`mov [esp+0x10], ebx`), the shared case-4/else store, and the
    `ebp` rankGain / `edi` count / `ebx` index allocation.
- `TWN_GAME_SHIP::UpdateExperience` is now **100.00%** and drops out of the
  method queue; re-measured TOWN Accuracy/Progress **94.96% / 94.96%**,
  Implemented 210/210, perfect function rows 180/210, `.text` parity
  `0x1861a bytes on both sides`, `datacmp` 861 variables / 0 issues,
  10/10 vtables 100%, `verexp` empty, `annotations_lint --strict` clean.
- Naming recheck: decorated symbol `?UpdateExperience@TWN_GAME_SHIP@@QAEHH@Z`
  confirms `int __thiscall TWN_GAME_SHIP::UpdateExperience(int)`; the
  reference TOWN DLL contains no `UpdateExperience`, `TWN_GAME_SHIP` or
  `amount` string, so the semantic parameter name is retained.

## `TWN_TRADE::Input` exact match (2026-12-25)

- Functional identity checked against REA IDA `0x1000c9b0` (648 bytes): the
  reference handles `WM_KEYDOWN` (inner `wParam` switch for `A`, `S`, `B`,
  `VK_ESCAPE`, `VK_RETURN`, `VK_LEFT`, `VK_RIGHT`, `VK_UP`, `VK_DOWN`),
  `WM_MOUSEWHEEL` (signed wheel scaling, mode `-1` scroll loop or
  `ChangeQuantity(10 * wheel)`), then forwards the event through
  `m_ui2d->ProcessEvent` and returns 1.
- Source-shape fixes that closed the row:
  - The outer dispatch is the reference `switch (event)` with keys
    `WM_KEYDOWN`/`WM_MOUSEWHEEL`; the key switch cases use the reference
    `A`, `S`, `B`, `VK_ESCAPE`, `VK_RETURN`, `VK_LEFT`, `VK_RIGHT`, `VK_UP`,
    `VK_DOWN` source order, reproducing the reference block layout, register
    roles and shared `m_tradeMode == 0` test.
  - Button triggers are written directly as
    `widget->m_result = 1; widget->Update();` (the old
    `TriggerTradeButton` helper caused VC6 to load the vtable before the
    result store); the now-unused helper was removed from
    `trade_internal.h`.
  - The wheel conversion uses an unsigned `wParam >> 16` before the signed
    16-bit cast, matching the reference `shr`/`movsx`, and the scroll loop
    uses the shared `abs(wheel)` guard with a countdown `do/while` and
    `direction = (wheel > 0) ? 38 : 40`.
- `TWN_TRADE::Input` is now **100.00%** and drops out of the method queue;
  re-measured TOWN Accuracy/Progress **95.19% / 95.19%**, Implemented
  **210 / 210**, perfect function rows **181 / 210**, `.text` parity
  `0x1861a bytes on both sides`, `datacmp` 861 variables / 0 issues, 10/10
  vtables 100%, `verexp` empty, `annotations_lint --strict` clean.
- Naming recheck: decorated symbol `?Input@TWN_TRADE@@UAEHHHH@Z` confirms
  `int __thiscall TWN_TRADE::Input(int, int, int)`; no reference TOWN DLL
  string mentions `Input`, `event`, `wParam` or `lParam`, so the semantic
  parameter names are retained.

## `TWN_SHIPYARD::MouseMove` exact match (2026-12-25)

- Functional identity checked against REA IDA disassembly `0x10006830`
  (179 bytes, 51 instructions): the method queries the cursor, decrements
  `m_dragTimer` by `delta` and calls `SelectItem(m_dragTarget)` while a drag is
  pending, enables the description scroll buttons from `m_editDesc`'s
  `m_topLine` / `m_visibleLines` / `m_lineCount`, forwards
  `ProcessEvent(&point, 0x113, delta, 0)` through `m_ui2d`, and returns 1.
- Source-shape fixes that closed the row:
  - Removed the cached `TWN_TEXTPANEL *desc` local and accessed `m_editDesc`
    directly in both `SetEnabledState` calls. This makes VC6 reload
    `m_editDesc` after the first call (as in the reference) and keeps `edi` for
    `delta`/`ebx` for the description temporary instead of holding the panel in
    `edi`.
  - Replaced the `remaining` local with the compound
    `m_dragTimer -= delta; if (m_dragTimer < 0)`, which gives the reference
    `eax`/`ecx` roles for `m_dragTarget` and the remaining timer.
- `TWN_SHIPYARD::MouseMove` is now **100.00%** and drops out of the method
  queue; re-measured TOWN Accuracy/Progress **95.42% / 95.42%**, Implemented
  **210 / 210**, perfect function rows **182 / 210**, `.text` parity
  `0x1862a bytes on both sides`, `datacmp` 861 variables / 0 issues, 10/10
  vtables 100%, `verexp` empty, `annotations_lint --strict` clean.
- Naming recheck: decorated symbol `?MouseMove@TWN_SHIPYARD@@UAEHH@Z`
  confirms `int __thiscall TWN_SHIPYARD::MouseMove(int)`; no reference TOWN DLL
  string mentions `MouseMove`, `delta` or `TWN_SHIPYARD`, so the semantic
  parameter name is retained.

## `TWN_LoadImageVariant` exact match (2026-12-25)

- Functional identity checked against REA IDA disassembly `0x100111a0`
  (147 bytes): the function strips the `g_assetDelimiter` suffix from `name`
  into `base` (guarding `name`, `base` and `&g_assetDelimiter`), formats
  `"%s%s"` with `base` and `suffix` via `sprintf`, then returns
  `TWN_LoadImage(buffer, prefix)`.
- Source-shape fix that closed the row: replaced the hand-rolled copy loop
  with `TWN_SplitToken(name, base, &g_assetDelimiter);`, which VC6 inlines
  into the reference guard and copy-loop sequence (`bl` delimiter,
  `edi+esi` offset copy); removed the non-reference `else base[0] = 0`
  fallback so the failed-guard path falls straight through to `sprintf` as in
  the reference, and the separate `delim` local no longer forces `edx` into
  `ebp`.
- `TWN_LoadImageVariant` is now **100.00%** and drops out of the method
  queue; re-measured TOWN Accuracy/Progress **95.66% / 95.66%**, Implemented
  **210 / 210**, perfect function rows **183 / 210**, `.text` parity
  `0x1862a bytes on both sides`, `datacmp` 861 variables / 0 issues, 10/10
  vtables 100%, `annotations_lint --strict` clean.
- Naming recheck: decorated symbol `?TWN_LoadImageVariant@@YIHPBD00@Z`
  confirms `int __fastcall TWN_LoadImageVariant(const char *, const char *,
  const char *)`; no reference TOWN DLL string mentions
  `TWN_LoadImageVariant`, `suffix` or `prefix`, so the semantic parameter
  names are retained.

## `TWN_FindToken` exact match (2026-12-25)

- Functional identity checked against REA IDA disassembly `0x1000e910`
  (177 bytes, 76 instructions): the function rejects a null `text` or
  `token`, rejects an empty `text` via the first `strlen`, spills the
  second `strlen(text)` and the token-origin pointer, scans `text` for the
  first occurrence of `token` with the inner character loop, skips leading
  spaces after a match, and returns the following pointer (or null).
- Source-shape fix that closed the row: replaced the old `textSize + 1` /
  `bool matched` / `char` temporaries with the shared `FindMarker` body
  used by the other modules (`cursor`/`tokenOrigin`/`textLength`/
  `tokenLength`/`scanPosition` plus the dead-path `spilledLength` guard
  and `goto found`/`fail` labels). VC6 now emits the reference 177-byte
  body with the `sub esp,0xc` frame and spilled length slots.
- `TWN_FindToken` is now **100.00%** and drops out of the method queue;
  re-measured TOWN Accuracy/Progress **95.89% / 95.89%**, Implemented
  **210 / 210**, perfect function rows **184 / 210**, `.text` parity
  `0x1863a bytes on both sides`.
- Naming recheck: the reference TOWN DLL contains no `FindToken`,
  `TWN_FindToken` or `token` strings, so the semantic function and
  parameter names are retained.

## `TWN_TRADE::DrawRowAdjust` exact match (2026-12-25)

- Functional identity checked against REA IDA disassembly `0x1000c070`
  (511 bytes): the method sets the town-font average colour, negates
  `delta` when `m_unitPrice < 0`, measures `"012345"` with the ship-tovars
  font, covers the old ship-on-board and shop-store numbers with the
  1x1 pixel surface at `m_xShipOnBoard - width` and `m_xShopStore - width`,
  then draws `cargo[row] - delta` and `stock[row] + delta` at `fontSize + 2`.
- Source-shape fixes that closed the row: the reference has three
  16-byte RECT locals (`sourceRect` at -0x10, `sizeRect` at -0x20 and
  `rect` at -0x30). `sizeRect` is the `{0, 0, width, height}` text-cell
  rectangle, and `rect` is a copy of it (`RECT rect = sizeRect;`) before each
  `OffsetRect`; VC6 keeps only `sizeRect.right`/`.bottom` live and emits
  the reference reloads from those slots, while the old per-field
  `rect.left = 0; rect.top = 0; ...` form hoisted the zero constant into
  `edi` across both calls and shifted the codegen. Passing `row * height`
  and `fontSize + 2` directly in the `TWN_DrawText` calls (same form as
  `BuildGoodsOverlay`) restores the `ebp`/`ebx` callee-saved pair and the
  reference instruction schedule.
- `TWN_TRADE::DrawRowAdjust` is now **100.00%** and drops out of the
  method queue; re-measured TOWN Accuracy/Progress **96.13% / 96.13%**,
  Implemented **210 / 210**, perfect function rows **185 / 210**, `.text`
  parity `0x1864a bytes on both sides`, `datacmp` 861 variables / 0 issues.
- Naming recheck: decorated symbol `?DrawRowAdjust@TWN_TRADE@@QAEXHH@Z`
  confirms `void __thiscall TWN_TRADE::DrawRowAdjust(int, int)`; no
  reference TOWN DLL string mentions `DrawRowAdjust` or its locals, so the
  semantic names (`row`, `delta`, `sizeRect`, `rect`, `sourceRect`) are
  retained.

## `TWN_ClipRects` exact match (2026-12-25)

- Functional identity checked against REA IDA disassembly `0x100116d0`
  (382 bytes): the helper clips `dst` against `bounds`, scaling the
  corresponding `src` edges by the reciprocal x/y scale factors computed
  from the original dest/src spans (with a zero-scale guard).
- Source-shape fixes that closed the row: matching the already-verified
  `TWN_FONT::ClipBlit` shape, both scales are single-precision
  `(float)span / (float)span` divisions with `1.0f / scale` reciprocals,
  the clipping arithmetic uses plain `int`/`float` expressions with no
  `(double)` casts, and the local order follows the reference:
  `boundsRight`, `boundsBottom`, `boundsLeft`, `boundsTop`, `dstLeft`,
  `dstTop`, `dstWidth`, `dstHeight`, `srcRight`, `srcLeft`, `scaleX`,
  `srcBottom`, `srcTop`, `scaleY` (no `originalDstLeft` temporary).
  That restores the reference `fidiv`/`fdivr dword` x87 operand widths,
  0x2c stack frame and initial load schedule.
- `TWN_ClipRects` is now **100.00%** and drops out of the method queue;
  re-measured TOWN Accuracy/Progress **96.37% / 96.37%**, Implemented
  **210 / 210**, perfect function rows **186 / 210**, `.text` parity
  `0x1862a bytes on both sides`, `datacmp` 861 variables / 0 issues.
- Naming recheck: decorated symbol `?TWN_ClipRects@@YIXPAUtagRECT@@00@Z`
  confirms `void __fastcall TWN_ClipRects(RECT *, RECT *, RECT *)`; no
  reference TOWN DLL string mentions `TWN_ClipRects`, `ClipRects` or its
  locals, so the semantic parameter names (`src`, `dst`, `bounds`) are
  retained.

## `TOWN::Execute` source-shape reconstruction (2026-12-25)

- Functional identity checked against REA IDA disassembly `0x10008460`
  (874 bytes): the method initializes the town from `m_owner` on the first
  call (ship pointer, reputation price modifier with +/-5 rounding and
  +/-30 clamp, trade skill bonus clamp 95, region match and goods
  regeneration, face/gold/crew/rank pointer setup, ship-index lookup and
  fleet list), then processes the pending screen switch, cursor/background/
  mouse-move calls and frame-time accounting.
- The original accesses `g_playerShip` and `g_worldData` through their
  globals rather than caching a ship pointer; `g_playerShip` now has the
  semantic `TWN_GAME_SHIP *` type (`TOWN.h`, `z_globals.cpp`). Matching the
  reference schedule required loading day/month/year from `g_playerShip`,
  reading the saved `g_regionEntry` back after `GenerateGoods`, writing
  `m_shipRankNumPtr` before `m_crewCurPtr`, and using the `for` ship-search
  shape with the else `-1` branch.
- Remaining residue is a VC6 register-allocation/scheduling tie-break in
  the ship-index loop and one popped-register/store interleave at the end
  of the fleet loop: the reference keeps the ship filename pointer in
  `ebx`, index in `edi`, record offset in `esi`, and folds the exhausted
  path into the shared `-1` store, while our build swaps the index/offset
  pair, reloads the filename per iteration, and leaves an extra
  `cmp`/`jne` before the `-1` store; `g_fleetCount` stores before `pop edi`
  instead of between the two pops. All branches, calls, fields and values
  are otherwise instruction-identical.
- `TOWN::Execute` is **90.83%** (46.00 -> 90.83); re-measured TOWN
  Accuracy/Progress **96.59% / 96.59%**, Implemented **210 / 210**, perfect
  function rows **186 / 210**, 10/10 vtables 100%, `datacmp` 861 variables /
  0 issues, `verexp` empty.
- Naming recheck: decorated symbol `?Execute@TOWN@@UAEKK@Z` confirms
  `dword __thiscall TOWN::Execute(dword)`; no reference TOWN DLL string
  mentions `Execute` or its locals, so the semantic names are retained.

## `TWN_DrawTextBlock` exact match (2026-12-25)

- Functional identity checked against REA IDA disassembly `0x1000a050`
  (961 bytes): the function blits the panel rank to the window surface,
  selects the font, computes the min of line/visible counts and the vertical
  centre, copies each visible `TEXT_LINE`, draws single/last lines with a
  centring format, or splits wrapped lines into words, measures each word,
  distributes leftover width and draws the words across the line.
- Source-shape fixes that closed the row: the word scratch arrays are
  separate locals (`wordLengths[256]`, `wordStarts[256]`, `wordWidths[256]`)
  in the reference stack order after `word`/`destination` rather than a
  struct; `centerY` uses `>> 1` and is computed before assigning `lineIndex`;
  the single-line test uses a `singleWord` flag initialized before
  `lastIndex` (the `if` sets it to 1, matching the reference `jg`/`mov 1`
  branch instead of `setle`); `wordLengths` is assigned before taking the
  `width` pointer so `lea edi, [widths]` is scheduled after `strlen`; and
  one shared `offset` local serves as the total-width accumulator and then
  the x-offset, reproducing the reference stack-slot reuse and 0x1424 frame.
- `TWN_DrawTextBlock` is now **100.00%** and drops out of the method queue;
  re-measured TOWN Accuracy/Progress **96.84% / 96.84%**, Implemented
  **210 / 210**, perfect function rows **187 / 210**, `.text` parity
  `0x1861a bytes on both sides`, `datacmp` 861 variables / 0 issues,
  `verexp` empty.
- Naming recheck: decorated symbol
  `?TWN_DrawTextBlock@@YIHPAVTWN_TEXTPANEL@@PAVTWN_WINDOW@@@Z` confirms
  `int __fastcall TWN_DrawTextBlock(TWN_TEXTPANEL *, TWN_WINDOW *)`; no
  reference TOWN DLL string mentions the function or its locals, so the
  semantic parameter names (`panel`, `window`) are retained.

## `TWN_ClipScreenRects` exact match (2026-12-25)

- Functional identity checked against REA IDA disassembly `0x10011580`
  (335 bytes): derive `screenWidth`/`screenHeight` from `g_scaleX`/
  `g_scaleY` with the 800/600 bases and 0.3 rounding bias, compute
  `dstLeft`/`dstTop`/`width`/`height`, compute single-precision `scaleX`/
  `scaleY` from the destination and source extents, then clip the left,
  top, right and bottom destination edges to the screen and map each clip
  back to the source rect.
- The old reconstruction used the RANSACK double-`scaleX` shape with
  cached `srcLeft`/`srcRight`/`srcBottom`/`srcTop` locals, `origLeft` and
  `(double)` casts; that generated `fild`/`fdivp`, an extra 0x28/0x30
  stack-slot shift and spilled the source-edge temps. Aligning the body
  with the already-exact `MapClipScreenRects` source shape (both scales
  expressed as `(float)int / (float)int`, `dstLeft`/`dstTop` locals,
  `width = dst->right - dst->left` and `height = dst->bottom - dst->top`,
  and direct `src->left`/`right`/`top`/`bottom` reads in the scale and
  clip expressions) lets VC6 keep the original left edge in `edx`, emit
  `fidiv` with the reference 0x28 frame slots and reproduce the two
  post-`__ftol` `edx` reloads. The resulting 104-instruction body is
  instruction-identical to the reference.
- `TWN_ClipScreenRects` is now **100.00%** and drops out of the method
  queue; re-measured TOWN Accuracy/Progress **97.11% / 97.11%**,
  Implemented **210 / 210**, perfect function rows **188 / 210**,
  `.text` parity `0x1860a bytes on both sides`, `datacmp` 861 variables /
  0 issues, annotation lint clean.
- Naming recheck: decorated symbol
  `?TWN_ClipScreenRects@@YIXPAUtagRECT@@0@Z` confirms
  `void __fastcall TWN_ClipScreenRects(RECT *, RECT *)`; no reference TOWN
  DLL string mentions the function or its locals, so the semantic
  parameter names (`src`, `dst`) and local names are retained.

## `TWN_SHIPYARD::ApplyRepair` exact match (2026-12-25)

- Functional identity checked against REA IDA disassembly `0x10006ba0`
  (621 bytes): repair the selected ship's hull percentage, clear enough hull
  damage slots to match the repaired ratio, apply the rig repair and clear rig
  damage bits until `GetRigPercent()` meets `m_rigBase` (or all rows are
  processed), deduct the repair cost, refresh costs and write the three
  summary text panels.
- Source-shape fixes that closed the row: the method is `void` (the reference
  epilogue has no `mov eax, 0`), so `ApplyRepair` and the catalogue symbol
  changed from `QAEHXZ` to `QAEXXZ`; accessing `g_selectedShip` directly
  (instead of caching a local `ship` pointer) restores the reference global
  reloads after the two `GetRigPercent()` calls and the exact hull x87 code
  (`fild`/`fimul`/`fidiv`/`fstp`); the rig comparisons use the reversed
  `GetRigPercent() >= m_rigBase` form and `m_rigBase` reads, matching the
  reference `fild`/`fcompp`/`test ah,0x41` test; and moving `int count = 0`
  to the function top pins `count` in `ebp`, restoring the reference
  register roles (`esi` ship, `edi` this, `ebx` hull target/row offset).
- `TWN_SHIPYARD::ApplyRepair` is now **100.00%** and drops out of the method
  queue; re-measured TOWN Accuracy/Progress **97.37% / 97.37%**, Implemented
  **210 / 210**, perfect function rows **189 / 210**, `.text` parity
  `0x1861a bytes on both sides`, `datacmp` 861 variables / 0 issues, 10/10
  vtables 100%, `verexp` empty.
- Naming recheck: decorated symbol
  `?ApplyRepair@TWN_SHIPYARD@@QAEXXZ` confirms
  `void __thiscall TWN_SHIPYARD::ApplyRepair()`; no reference TOWN DLL string
  mentions the method or its locals, so the semantic names are retained.

## `TWN_TRADE::DrawGoodsRows` exact match (2026-12-25)

- Functional identity checked against REA IDA disassembly `0x1000c350`
  (600 bytes): fetch the goods surface rectangle, iterate the visible scroll
  rows, compute each row's y from the ship-tovars panel rect and line height,
  draw both selected-row highlight rects, blit the row slice, draw the goods
  name with cargo-dependent colour, draw the export/import label for tagged
  goods, blit the selected goods image, and set `m_redraw`.
- Source-shape fixes that closed the row: removed the `shipPanel`, `scrollPos`,
  `endRow` and `ship` locals so the reference reloads members and the
  `TradeSelectedShip()` global directly; used the `while` loop condition
  `row < m_scrollEdit->m_scrollPos + m_editShipTovars->m_visibleLines`
  reloading both members at the tail; declared `faceName` before `fontSize`;
  moved `imageRect.top`/`bottom` before the highlight block; assigned the
  highlight rect fields in the reference order
  (`left`, `right`, `bottom`, `top`); and wrote the colour choice as the
  negated `!cargo[row] ? shadowColor : m_color` ternary, restoring the
  reference `jne`/fallthrough layout and frame size `0x34`.
- `TWN_TRADE::DrawGoodsRows` is now **100.00%** and drops out of the method
  queue; re-measured TOWN Accuracy/Progress **97.65% / 97.65%**, Implemented
  **210 / 210**, perfect function rows **190 / 210**, `.text` parity
  `0x1862a bytes on both sides`, `datacmp` 861 variables / 0 issues, 10/10
  vtables 100%, `verexp` empty.
- Naming recheck: decorated symbol
  `?DrawGoodsRows@TWN_TRADE@@QAEXXZ` confirms
  `void __thiscall TWN_TRADE::DrawGoodsRows()`; no reference TOWN DLL string
  mentions the method or its locals, so the semantic names are retained.

## `TWN_SHIPYARD::SelectShip` exact match (2026-12-25)

- Functional identity checked against REA IDA disassembly `0x10006e10`
  (388 bytes): reject a negative index, deduct `m_buyPrice` from the shipyard
  gold (clamped at zero), reset the hull/rig bases and targets to 100, call
  `UpdateMode(0)`, `SelectItem(0)` and `UpdateCost()`, copy the selected
  record's ship class (mapping 7 to 6), filename, crew clamps, hull, crew and
  ratio fields, clear the hull/rig damage arrays, call `ApplyRepair()` and
  finish with `UpdateExperience(0)` and `m_refresh = 1`.
- Source-shape fixes that closed the row:
  - The early gold adjustment uses the direct `*gold -= value; if (*gold < 0)
    *gold = 0;` form, restoring the reference load order of `m_buyPrice`
    before `g_shipIndex` and `g_goldPtr` after it.
  - Replaced the local `record` and `ship` pointers with direct
    `g_worldData->m_ships[g_shipIndex]` and
    `reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)` accesses. This makes
    VC6 keep the record base in `ebp` as `g_worldData + index * 0xe0` (with
    the `0x222c0` array offset in each field displacement) and keeps the ship
    in `edx` only after the record base is formed, matching all register roles
    and the inline `strcpy`/`rep movs` schedule.
  - The final `UpdateExperience(0)` call reloads `g_selectedShip` after
    `ApplyRepair()` (no live `ship` local across the call), and the store
    order `m_weaponIndex = 0` before `m_minCrew` matches the reference
    `[edx+0x554]`/`[edx+0x528]` sequence and restores the exact 97-instruction
    body.
- `TWN_SHIPYARD::SelectShip` is now **100.00%** and drops out of the method
  queue; re-measured TOWN Accuracy/Progress **97.93% / 97.93%**, Implemented
  **210 / 210**, perfect function rows **191 / 210**, `.text` parity
  `0x1863a bytes on both sides`, `datacmp` 861 variables / 0 issues, 10/10
  vtables 100%, `verexp` empty.
- Naming recheck: decorated symbol `?SelectShip@TWN_SHIPYARD@@QAEHH@Z`
  confirms `int __thiscall TWN_SHIPYARD::SelectShip(int)`; no reference TOWN
  DLL string mentions `SelectShip` or `index`, so the semantic names are
  retained.

## `TWN_TRADE::CalcShipWeight` effective match (2026-12-25)

- Functional identity checked against REA IDA disassembly `0x1000c270`
  (220 bytes): compute `total` as the signed cargo weight in `m_goodsCount2`
  rows (type `1` goods use `weight * cargo * 0.05` and truncate after adding
  `total`), then add the selected row's `m_quantity * weight * sign` (same
  `0.05` float path for type `1`) with `sign = -1` when `m_tradeMode == 1`.
- Source-shape fixes that closed the row: removed the `ship` and `good`
  temporaries and used `TradeSelectedShip()->cargo[i]` inside the loop plus
  direct `m_goods[m_selectedRow]` indexing in the tail; assigned the final
  row cost back into `total` and returned `total`, which pins `total` in
  `eax`, the constant `1` in `edx`, and restores the reference register roles,
  `push`/`pop` order, x87 operand order and selected-row address folding.
- `TWN_TRADE::CalcShipWeight` is now **100.00% effective** (`matching`
  93.85%, remaining difference only the two commuted `weight`/`cargo`
  operand pairs in the loop's integer and x87 multiply expressions; closed by
  the exact match on 2026-12-26 below) and drops out of the method queue;
  re-measured TOWN Accuracy/Progress **98.22% / 98.22%**, Implemented
  **210 / 210**.
- Naming recheck: decorated symbol `?CalcShipWeight@TWN_TRADE@@QAEHXZ`
  confirms `int __thiscall TWN_TRADE::CalcShipWeight()`; no reference TOWN
  DLL string mentions the method or its locals, so the semantic names are
  retained.

## `TWN_TEXTPANEL::Layout` exact match (2026-12-25)

- Functional identity checked against REA IDA disassembly `0x1000e010`
  (488 bytes): reject empty text, resolve `m_font->GetFontId(m_fontName,
  m_fontSize)`, compute `2 * (m_rect.right - m_rect.left) - 20`, walk glyph
  widths until the width limit, CR, LF or NUL, wrap back over word/punctuation
  boundaries (shrinking overlong lines), skip spaces, strip CR/LF from the
  line end, and store count/width/next start through the out-line pointer
  until the end of text or 511 lines.
- The reference body is byte-identical to `INTRO_TEXTBOX::Layout`
  (`0x100044a0`, already 100.00%). The previous reconstruction's extra
  `lineKept`/`emptyLine`/`candidateCount`/`keepCount` locals split the wrap and
  shrink blocks and changed the control flow and register roles. Replacing the
  body with the shared intro-textbox shape (`TEXT_LINE *outLine`, `breakScan`,
  `breakCount`, nested `if (charCount > 0)`, `if (breakCount > 0)` with an
  `else` shrink loop, and CR/LF checks against `line[...]`) restored the
  reference instruction sequence and 0x418 frame exactly.
- REA/IDA shows the reference glyph base pointer is `entry + 0x144` with `cx`
  at `+4`, i.e. the shared `{ unk_00; cx; unk_08; }` glyph layout used by
  `INTRO_GLYPH`, not the earlier `cx`-first layout. Updated `TWN_FONT_GLYPH`
  and shifted `TWN_FONT_ENTRY::glyphs` to `+0x144` with a trailing 4-byte
  `unk_D08` field preserving the 0xD0C entry stride. All glyph `.cx` effective
  addresses and the existing 100% TOWN rows stay unchanged. Added the missing
  catalogue `GLOBAL` marker for `g_strPunctuationChars` at `0x1001cec0`
  (`datacmp` now 862 variables / 0 issues).
- `TWN_TEXTPANEL::Layout` is now **100.00%** and drops out of the method
  queue; re-measured TOWN Accuracy/Progress **98.51% / 98.51%**, Implemented
  **210 / 210**, effective matching rows 199/210 (192 raw exact + 7 effective),
  `.text` parity `0x1861a bytes on both sides`, `datacmp` 862 variables / 0
  issues, 10/10 vtables 100%, `verexp` empty, `annotations_lint --strict`
  clean.
- Naming recheck: decorated symbol
  `?Layout@TWN_TEXTPANEL@@QAEHHPBDH@Z` confirms
  `int __thiscall TWN_TEXTPANEL::Layout(int, const char *, int)`; no reference
  TOWN DLL string mentions `Layout` or `TWN_TEXTPANEL`, so the canonical method
  name and parameters are retained.

## `TOWN::ProcessMessage(unsigned char *)` exact match (2026-12-25)

- Functional identity checked against REA IDA disassembly `0x10008850`
  (358 bytes): reject a null message with 0, copy the 16-byte `MESSAGE_HEAD`,
  notify the UI manager, then dispatch on `head.type`: case 14 selects the
  requested screen from the `"trade"`/`"shipyard"` payload text (clearing
  `g_unk_1F550`/setting `g_selectedShip`, setting switch-pending and requesting
  screen 1 or 2, and activating the active window when non-negative), case 23
  resets the master volume and player ship and either sends message 3002 for
  active screen 15 or reactivates the active screen, then restores the cursor;
  all fall through to the shared `return 1`.
- Source-shape fixes that closed the row: replaced the early-return `if` chain
  and `TOWN_EVENT_TEXT` overlay with the shared `MESSAGE_CURSOR`/payload-pointer
  shape and `switch ((int)head.type)` cases 14 then 23 plus one shared
  `return 1;` (letting VC6 hoist `ebx = 1` and lay out case 14 out of line like
  the sibling UI handlers); assigning
  `message = ((MESSAGE_PAYLOAD_STRING *)message)->text;` inside case 14
  restores the reference `lea esi,[eax+0x10]` before `UiNotify`, the
  `add esi,4`, and the `push eax` argument order; expressing the shipyard test
  as `else if` preserves the reference skip after a trade match.
- `TOWN::ProcessMessage(unsigned char *)` is now **100.00%** and drops out of
  the method queue; re-measured TOWN Accuracy/Progress **98.81% / 98.81%**,
  Implemented **210 / 210**, effective matching rows 200/210 (193 raw exact +
  7 effective), `.text` parity `0x185fa bytes on both sides`, `datacmp` 862
  variables / 0 issues, 10/10 vtables 100%, `verexp` empty,
  `annotations_lint --strict` clean, blindspots/structure audit unchanged
  (0 strong outside-IDA starts, 0 unexplained module bytes).
- Naming recheck: decorated symbol `?ProcessMessage@TOWN@@UAEKPAE@Z`
  confirms `dword __thiscall TOWN::ProcessMessage(unsigned char *)`; no
  reference TOWN DLL string mentions `ProcessMessage`, `pData` or `head`, so
  the canonical name and semantic local/parameter names are retained.

## `TWN_BlitImageRect` exact match (2026-12-25)

- Functional identity checked against REA IDA disassembly `0x10011a40`
  (127 bytes): guard `surface >= -2 && image >= 0`, build a source RECT from
  `*rect`, normalize it to `left = 0`, `top = 0`, width `right - left` and
  height `bottom - top`, offset by `(dx, dy)`, clip against the screen, then
  draw the sprite blend with the clipped source and destination rects.
- Source-shape fix that closed the row: initializing the local from the
  destination (`RECT src = *rect;`) and normalizing it in place
  (`src.right -= src.left; src.left = 0; src.bottom -= src.top; src.top = 0;`)
  reproduces the reference 51-instruction body exactly, including the
  `ebp`/`ebx` surface/image roles, the `edi` copy of `rect`, the `xor eax,eax`
  zero stores and the OffsetRect/DrawSpriteBlend argument schedule. The earlier
  field-by-field construction (36.73%) made VC6 keep surface/image in
  `ebx`/`edi` and emit 47 instructions with a different store order.
- `TWN_BlitImageRect` is now **100.00%** and drops out of the method queue;
  re-measured TOWN Accuracy/Progress **99.11% / 99.11%**, Implemented
  **210 / 210**, effective matching rows **201 / 210**, `.text` parity
  `0x185ea bytes on both sides`, `datacmp` 862 variables / 0 issues, 10/10
  vtables 100%, `verexp` empty.
- Naming recheck: decorated symbol
  `?TWN_BlitImageRect@@YIXHHPAUtagRECT@@HHH@Z` confirms
  `void __fastcall TWN_BlitImageRect(int, int, RECT *, int, int, int)`; no
  reference TOWN DLL string mentions the function or its local names, so the
  semantic parameter/local names are retained.

## `TWN_FONT::BlendSurfaces` exact match (2026-12-25)

- Functional identity checked against REA IDA/Ghidra disassembly `0x1000ffe0`
  (659 bytes): `LockSprite` source/destination, `GetSpriteRect` byte pitches,
  flipped-screen 565 vs 555 shift/mask and `m_avgR/G/B` fill-color selection,
  then the two-row 16-bit lane blend loop (`(p0 | p1) != 0`, fill zero 16-bit
  lanes, low/high/green channel averages, two source rows per destination row)
  and both `UnlockSprite` calls. The body is byte-for-byte the same hand-written
  pixel-loop assembly as the sibling `BlendSurfaces` bodies
  (`INTRODUCTION`, `MENU`, `RANSACK`, `STATUS`, `MAP`); the fill-color C part
  now uses the same branch form as `INTRO_FONT::BlendSurfaces` and the pixel
  loop is the reference-matching `__asm` block under the user-approved
  2026-12-25 inline-assembly exception (same as `INTRO_FONT::BlendSurfaces`,
  `MenuFont::BlendSurfaces` and `MENU` `SaveSurfaceAsTga`; see `AGENTS.md`
  rule 4). No `#pragma optimize` is needed because inline assembly itself
  disables `/Oy` frame-pointer omission and reproduces the reference EBP
  frame, register allocation and spills.
- `TWN_FONT::BlendSurfaces` is now **100.00%** and drops out of the method
  queue; re-measured TOWN Accuracy/Progress **99.41% / 99.41%**, Implemented
  **210 / 210**, `.text` parity `0x1858a bytes on both sides`, `datacmp` 862
  variables / 0 issues, 10/10 vtables 100%, `verexp` empty.
- Naming recheck: decorated symbol `?BlendSurfaces@TWN_FONT@@QAEXHH@Z`
  confirms the two `int` surface parameters; no reference TOWN DLL string
  mentions the method or its local names, so the semantic names are retained.

## `TWN_2D::ProcessEvent` exact match (2026-12-25)

- Functional identity checked against REA IDA/Ghidra disassembly
  `0x1000fba0` (1086 bytes): widget-count and modal guards, viewport translation
  of the point, `m_closeFlag` callback and widget-update loop, unsigned event
  switch dispatch, `WM_LBUTTONDOWN`/`WM_LBUTTONUP`/`WM_RBUTTONDOWN`/
  `WM_MOUSEMOVE` handlers (including the active-widget and type-2 text-panel
  rules), `WM_TIMER` repeat guard, `WM_CHAR`, `0x0F` broadcast, `WM_KEYDOWN`
  Tab scan across widgets, default active-widget dispatch, and the shared
  draw-position/return-1 tail.
- Source-shape fixes that closed the row:
  - The if/else chain is replaced by `switch ((unsigned int)event)` with case
    order `WM_LBUTTONDOWN`, `WM_LBUTTONUP`, `WM_RBUTTONDOWN`, `WM_MOUSEMOVE`,
    `WM_TIMER`, `WM_CHAR`, `WM_PAINT`, `WM_KEYDOWN` plus `default`, producing
    the reference unsigned `ja` dispatch tree and reverse body layout.
  - `localPoint.x`/`localPoint.y` are formed by copying `point` first and then subtracting the
    viewport, restoring the reference `mov ecx,[eax]; mov edx,[eax+4];
    mov ebp,[esi+824h]` load order.
  - `WM_LBUTTONUP` tests the inactive (`m_active < 0`) loop first, keeping the
    reference branch polarity and register roles.
  - The `WM_KEYDOWN` Tab loop uses `int step = 0` and
    `for (; step <= widgetCount && widgetCount >= 0; ++step)` under `if (widgetCount >= 0)`,
    which prevents VC6 `/Og` from strength-reducing the rotated widget index
    and matches `lea ebx,[eax+edx+1]` / `inc edx; cmp edx,ecx; jle` and the
    `cmp [eax+50h],edi` zero test exactly.
  - The draw position at `+0x0C..+0x13` is modeled as `POINT m_drawPos` and
    assigned `m_drawPos = localPoint;`, making the reference struct-copy epilogue
    schedule (`pop ebp; mov [esi+0Ch],ecx; pop ebx; mov [esi+10h],edx`)
    fall out of the source.
- `TWN_2D::ProcessEvent` is now **100.00%** (raw 100.00%, zero diff
  instructions) and drops out of the method queue; re-measured TOWN
  Accuracy/Progress **99.74% / 99.74%**, Implemented **210 / 210**, `datacmp`
  862 variables / 0 issues, 10/10 vtables 100%, `verexp` empty.
- Naming recheck: decorated symbol
  `?ProcessEvent@TWN_2D@@QAEHPAUtagPOINT@@HHH@Z` confirms
  `int __thiscall TWN_2D::ProcessEvent(POINT *, int, int, int)`; no reference
  TOWN DLL string mentions `ProcessEvent`, `point`, `event`, `wParam`, `lParam`
  or `m_drawPos`, so the canonical method name and semantic names are retained.

## `TOWN::Realize` exact match (2026-12-26)

- Restored the reference inline timing read after `TWN_UI_MANAGER::UiUpdate`
  (`0x1000880d` call to `0x10011cc0`, then `0x10008817 rdtsc; mov [ebp+arg_4],
  eax`) as the user-approved 2026-12-26 `__asm` block (`rdtsc; mov key, eax`)
  in `sd1_source/TOWN/TOWN.cpp`, with the surrounding C unchanged. Inline
  assembly itself forces the reference EBP frame, so the scoped
  `#pragma optimize("y", off)` around the function was removed.
- `TOWN::Realize` is now **100.00%** (121/121 bytes) and drops out of the
  taken method queue; re-measured TOWN Accuracy/Progress **99.75% / 99.75%**,
  Implemented **210 / 210**, `.text` parity `0x1855a bytes on both sides`,
  `datacmp` 862 variables / 0 issues, 10/10 vtables 100%, `verexp` empty.
- Naming recheck: decorated symbol `?Realize@TOWN@@UAEJKJ@Z` confirms
  `long __thiscall TOWN::Realize(unsigned long, long)`; semantic parameter
  names are retained.

## `TWN_ParseFormat` exact match (2026-12-26)

- REA IDA disassembly `0x10008c20` confirms the reconstruction is functionally
  identical; the single 99.69% residue was the `textRect` zero-store order.
  The reference emits `mov [esp+0x4C],edi` (`textRect.top = 0`) before
  `mov [esp+0x48],edi` (`textRect.left = 0`), so swapping the two assignments
  removes the only diff instruction.
- `TWN_ParseFormat` is now **100.00%** (raw 100.00%) and drops out of the
  taken method queue; re-measured TOWN Accuracy/Progress **99.75% / 99.75%**,
  Implemented **210 / 210**, `.text` parity `0x1855a bytes on both sides`,
  `datacmp` 862 variables / 0 issues, 10/10 vtables 100%, `verexp` empty.
- Naming recheck: decorated symbol `?TWN_ParseFormat@@YIHPBD0HPAX@Z` confirms
  `int __fastcall TWN_ParseFormat(const char *, const char *, int, void *)`;
  no reference TOWN DLL string mentions `TWN_ParseFormat` or its parameter
  names, so the canonical symbol and semantic names are retained.

## `TWN_TRADE::CalcShipWeight` exact match (2026-12-26)

- Functional identity rechecked against REA IDA disassembly `0x1000c270`
  (220 bytes, 65 instructions): same signed cargo-weight loop and selected-row
  tail, `0.05f` float path, sign, branches and x87 sequence.
- The earlier 93.85% residue was the two commuted multiply operand pairs in the
  loop: VC6 sorts commutative operands by packed expression cost/hash, and with
  direct `m_goods[i]` indexing it emitted cargo (`[edi]`) into `ecx`/`fild`
  and weight (`[esi]`) as the memory operand. Introducing the local alias
  `GAME_GOODS *goods = m_goods;` for the loop changes the operand rank
  without altering the schedule, producing `mov ecx,[esi]; imul ecx,[edi]` and
  `fild [esi]; fimul [edi]` exactly.
- `TWN_TRADE::CalcShipWeight` is now **100.00%** (raw matching 100.00%, zero
  diff instructions) and drops out of the method queue; re-measured TOWN
  Accuracy/Progress **99.75% / 99.75%**, Implemented **210 / 210**, 202/210
  exact function rows, `.text` parity `0x1855a bytes on both sides`, `datacmp`
  862 variables / 0 issues, 10/10 vtables 100%, `verexp` empty.
- Naming recheck: decorated symbol `?CalcShipWeight@TWN_TRADE@@QAEHXZ`
  confirms `int __thiscall TWN_TRADE::CalcShipWeight()`; no reference TOWN
  DLL string mentions the method or its locals, so the semantic names
  (`goods`, `total`, `sign`, `goodsCount`) are retained.

## `TWN_SHIPYARD::GetRigPercent` exact match (2026-12-26)

- Functional identity rechecked against REA IDA disassembly `0x10005270`
  (149 bytes): clamp `m_maxRig` to 16 when non-positive, sum each rig row's
  cleared-bit percentage over `m_maxRig` rows, convert `cleared` with
  `(cleared * 0.03125f - 0.0625f) * 1.0666667f` clamped at zero, and return
  `total / (float)maxRig * 100.0f`.
- The remaining 80.00% raw-matching residue was only a register swap: the
  local `TWN_GAME_SHIP *ship` cache put the ship in `eax` and `maxRig` in
  `ecx`, while the reference keeps the ship in `ecx` and `maxRig` in `eax`
  (`mov ecx,[g_selectedShip]; mov eax,[ecx+0x7f0]`). Accessing
  `reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)` directly lets VC6 CSE
  the global load into `ecx` and reproduces every reference instruction.
- `TWN_SHIPYARD::GetRigPercent` is now **100.00%** (raw matching 100.00%, zero
  diff instructions) and drops out of the matching method queue; re-measured
  TOWN Accuracy/Progress **99.75% / 99.75%**, Implemented **210 / 210**,
  203/210 exact function rows, `.text` parity `0x1855a bytes on both sides`,
  `datacmp` 862 variables / 0 issues, 10/10 vtables 100%, `verexp` empty,
  `annotations_lint --strict` clean.
- Naming recheck: decorated symbol `?GetRigPercent@TWN_SHIPYARD@@QAEMXZ`
  confirms `float __thiscall TWN_SHIPYARD::GetRigPercent()`; no reference TOWN
  DLL string mentions `GetRigPercent` or `TWN_SHIPYARD`, so the canonical name
  is retained.

## `TWN_UI_MANAGER::UiDispatch` exact match (2026-12-26)

- REA IDA disassembly `0x10011f20` (554 bytes, 205 instructions) confirms the
  reconstruction is functionally identical; this supersedes the 2026-12-23
  effective-only note and closes the raw register-coloring residue at
  **100.00%** (zero diff instructions). Mirroring the verified RANSACK
  `RANSACK_UI_MANAGER::UiDispatch` source shape gives the reference register
  allocation and branch layout:
  - the first scan resolves `int hit` alongside the scan counter `index`
    (`if (this->count > 0) { for (;;) { ... } hit = index; } else hit = -1;`),
    with the `active`/`pressed` overrides, modal check and `Input` call using
    `hit`; this produces the reference `ebx` index / `edi` pointer split and
    the `jle` targeting the shared `or ebx,-1` exhaustion block;
  - `WM_LBUTTONUP` writes `this->pressed = this->active; this->active = -1;`
    directly instead of staging a local `active` temporary, restoring the
    reference `ecx` temporary and the caller-saved register roles in the two
    later `WM_LBUTTONDOWN` scans.
- `TWN_UI_MANAGER::UiDispatch` is now **100.00%** (raw matching 100.00%) and
  drops out of the matching method queue; re-measured TOWN Accuracy/Progress
  **99.75% / 99.75%**, Implemented **210 / 210**, **204/210** exact function
  rows, `.text` parity `0x1855a bytes on both sides`, `datacmp` 862 variables /
  0 issues, 10/10 vtables 100%, `verexp` empty, `annotations_lint --strict`
  clean.
- Naming recheck: decorated symbol `?UiDispatch@TWN_UI_MANAGER@@QAEHHHH@Z`
  confirms `int __thiscall TWN_UI_MANAGER::UiDispatch(int, int, int)`. No
  reference TOWN DLL string mentions `UiDispatch`, `event`, `wParam`, `lParam`
  or `hit`; the canonical method name and semantic names (including the
  resolved `hit` index) are retained.

## `TWN_CreateTextBox` exact match (2026-12-26)

- Functional identity rechecked against REA IDA disassembly `0x1000a420`
  (660 bytes, 200 instructions): same `GetKey`/`sscanf` call, sprite rect
  reads, x87 coordinate math, layout/box stores, `CreateEditBox`, `OffsetRect`
  pair, button attach, decor rect calls and `TWN_FillRect` tail. The remaining
  97.50% residue was resolved in both parts:
  - the three decor `RECT` temporaries are block-scoped locals (three
    distinct `RECT` declarations inside each `selector == -1` / `-2` block),
    so C2 merges the two mutually exclusive scopes into the reference
    `0x60`/`0x70`/`0x80` slots with the reference ordering; previously shared
    outer `r36`/`r37`/`r38` locals forced the mirrored `0x80`/`0x70`/`0x60`
    order;
  - storing `layout->yPos` before `layout->xPos2` and reading `layout->yPos` in
    `top = layout->yPos + rectA.bottom + 1` reproduces the reference
    `lea ecx, [ebx + ecx + 1]` operand order while keeping every other
    instruction and schedule identical.
- `TWN_CreateTextBox` is now **100.00%** (zero diff instructions) and drops
  out of the matching method queue; re-measured TOWN Accuracy/Progress
  **99.76% / 99.76%**, Implemented **210 / 210**, **205/210** exact function
  rows, `.text` parity `0x1855a bytes on both sides`, `datacmp` 862 variables
  / 0 issues, 10/10 vtables 100%, `verexp` empty, `annotations_lint --strict`
  clean.
- Naming recheck: decorated symbol
  `?TWN_CreateTextBox@@YIHPBD0PAXPAVTWN_2D@@H1HH@Z` confirms the parameter
  types; no reference TOWN DLL string mentions the local names, so the
  semantic names (including the block-scoped `decorRect1`/`2`/`3` scratch
  rects) are retained. The four-pointer call to the eight-conversion
  `g_strFormatInt8` is recorded as an original-engine bug
  (`docs/original-engine-bugs.md` item 31).

## `TWN_SHIPYARD::UpdateInfo` highlight-order refinement (2026-12-26)

- Functional identity rechecked against REA IDA disassembly `0x10006120`
  (1793 bytes): the reconstruction has every statement, branch, call and
  handler of the reference; the remaining single diff hunk is only the VC6
  register-colouring/scheduling tie-break in the first row-render block.
- The highlight `RECT` field assignments were in the wrong source order
  (`left`, `top`, `right`, `bottom`). Trying all 24 assignment orders with
  VC6 shows `left`, `bottom`, `right`, `top` produces the reference store
  order and reduces the function residue to one hunk: raw matching
  **97.29%** (from **96.02%**), TOWN Accuracy/Progress **99.77% / 99.77%**.
- Remaining residue is one compiler tie-break, not missing work: the
  reference keeps the reloaded `height` value live across the
  `row - m_scroll->m_scrollPos` subtraction in `edx` (so `eax` serves
  `m_rect.top`/`m_rect.left`, `m_selectedRow` is compared in memory, and
  the highlight args/schedule match), while our build colors that reload
  into `eax` after `sub esi, eax` (spilling `m_selectedRow` to `edx` and
  shifting the same block's store order). Source probes under SP3 8447
  (commutative/cast/unsigned/split/compound y-expression forms, local
  aliases, declaration order/scope/name changes, comparison operand swaps,
  `while`/`for` loop forms, `register`, zero-init, blank lines, and all 24
  highlight assignment orders) all canonicalized to the same schedule; the
  RTM backend produces the same block. Forcing `edx` would require
  forbidden dummy/volatile/inline-asm tricks, so the clean source with the
  best matching field order is retained and the residue is recorded here.
- Naming recheck: decorated symbol `?UpdateInfo@TWN_SHIPYARD@@QAEXXZ`
  confirms `void __thiscall TWN_SHIPYARD::UpdateInfo()`. No reference TOWN
  DLL string mentions `UpdateInfo`; the semantic local names are retained.
- Re-measured TOWN: Accuracy/Progress **99.77% / 99.77%**, Implemented
  **210 / 210**, **205/210** exact function rows, `.text` parity
  `0x1856a bytes on both sides`, `datacmp` 862 variables / 0 issues, 10/10
  vtables 100%, `verexp` empty, `annotations_lint --strict` clean.

## `TOWN::Execute` exact match (2026-12-26)

- Functional identity rechecked against REA IDA disassembly `0x10008460`
  (874 bytes): the reconstruction already carried every branch, call and
  handler; the 90.83% residue was source shape in the initial ship-index
  lookup and fleet-count setup.
- The reference inlines the same lookup loop as `TWN_FindShipIndex`
  (`0x1000a6c0`), including the `return i` found path placed after the
  function epilogue (`0x100087bf`) and the `edi` index / `esi` offset /
  `ebx` filename-pointer register assignment. A file-local
  `static __inline int __fastcall TWN_FindShipIndexLocal(PLAYER *)` in
  `TOWN.cpp` reproduces that inlined shape exactly. The exported
  `TWN_FindShipIndex` stays in `b_data.cpp`: moving the real definition to
  `TOWN.cpp` perturbs the `/OPT:ICF` folded empty-body survivor names and
  costs three function rows plus three vtable rows, while leaving
  `b_data.cpp` untouched keeps the linkage and vtable layout at 210/210
  and 10/10.
- The fleet setup writes `g_fleetShips[g_fleetCount++] = other;` directly
  instead of using a local `count` with pre-/post-loop `g_fleetCount`
  stores. That restores the reference pre-loop `g_fleetCount = 1` store,
  the `ebp` counter schedule and the `mov ebp, 1` placement before the
  `g_shipIndex`/`g_fleetShips` stores.
- `TOWN::Execute` is now **100.00%** (raw matching 100.00%, zero diff
  instructions) and drops out of the matching method queue; re-measured
  TOWN Accuracy/Progress **99.81% / 99.81%**, Implemented **210 / 210**,
  **206/210** exact function rows, `.text` parity
  `0x1855a bytes on both sides`, `datacmp` 862 variables / 0 issues, 10/10
  vtables 100%, `verexp` empty, `annotations_lint --strict` clean.
- Naming recheck: decorated symbol `?Execute@TOWN@@UAEKK@Z` confirms
  `dword __thiscall TOWN::Execute(dword)`. No reference TOWN DLL string
  mentions `Execute`, `delta`, `shipIndex` or `count`; the canonical method
  name and semantic local names are retained.

## Parser boundary audit (2026-12-26)

The independent boundary audit (`docs/parser-boundary-audit-2026-12-26.md`; full per-project report `reports/reccmp/parser-boundary-audit-2026-12-26.md`) confirms **2** repaired function boundary/instruction-set row(s) in this target; all now match the independent oracle (`ok`, or adjudicated `eh_outside_limit` warning only).

- EH funclets: 2

Changed rows: `0x1001725e` ___crtGetStringTypeA, `0x100186b8` ___crtLCMapStringA.

Canonical `--nolib` and `_full` reports were regenerated after the parser boundary fix.


## Shared 0xA60 player/ship canonicalization (2026-12-28)

`TWN_GAME_SHIP` and `TWN_TRADE_SHIP_VIEW` were replaced by the canonical
`COMMON_H` `PLAYER` class; the four `TWN_GAME_SHIP` methods remain in `ship.cpp`
as `PLAYER::*` and the trade helpers return `PLAYER *`. `TOWN_SHIP_MODEL_REF`
was removed on 2026-12-28: `TWN_FindShipIndex` and `TWN_FindShipIndexLocal`
take `PLAYER *` and compare `shipObject->m_ship.m_model` (+0x4F8), updating
the exported symbol to `?TWN_FindShipIndex@@YIHPAVPLAYER@@@Z`. All 220 report
rows (210/210 implemented, Accuracy/Progress 99.93%, `.text` parity `0x1854a`
bytes on both sides, `datacmp` 862 variables / 0 issues) are unchanged against
the pre-pass baseline (the function row keeps its exact matching with the
renamed symbol).

## Shared goods record

`TWN_TRADE_GOOD` (`TOWN/trade.h`) was removed; `TWN_TRADE::m_goods[32]` is the
canonical `COMMON_H/game_data.h` `GAME_GOODS[32]` (stride `0x288`, start
`+0xA570`), and `TOWN/trade.cpp` / `trade_callbacks.cpp` access the canonical
`m_name`/`m_sellPrice`/`m_buyPrice`/`m_state`/`m_description`/`m_params`/
`m_weight`/`m_type`/`m_image` fields (including the `CalcShipWeight` local
`GAME_GOODS *goods = m_goods;` alias). `TWN_TRADE` stays `0x10218` bytes; all
220 report rows and diffs match baseline (210/210 implemented, Accuracy/
Progress 99.93%, `datacmp` 862 variables / 0 issues, `.text` parity `0x1854a`
bytes on both sides).

## Batch F UI cleanup (2026-12-30)

`UI_MANAGER::m_widgets` is `UI_WINDOW_BASE *[16]`, `UI_DIALOG_WINDOW::m_frameRect` is a plain
`RECT`, and the four `g_screenLeft..g_screenBottom` globals were unified into `RECT g_screenRect`
at the same address (`0x1001dc08`, annotation updated). `GetRectKey`/`GetIntList` calls now use
the RECT overloads; old casted forms in the earlier notes are superseded. No metric change:
210/210 implemented, Accuracy/Progress 99.92%, 207 exact function rows, datacmp 0 issues,
verExp empty, 10/10 vtables 100%.

## Array-offset cleanup H1 (2026-12-30)

- `TWN_SHIPYARD::UpdateInfo` (A02): removed `shipName`/`listEntry` row cursors; uses
  `m_shipNames[row]` and `m_shipListShipIndex[row]`.
- `TWN_TRADE::GenerateGoods` (A06): removed `plusPtr`/`minusPtr`/`bangPtr` +64 cursors;
  writes `plusList[plusCount]`, `minusList[minusCount]`, `bangList[bangCount]`.
- `TWN_CreateButton` (A10): suffix loop uses `for (i...)` with
  `g_strButtonImageSuffixes[i]` and `formatDesc->surfaces[i]`; removed `suffix`/`surfaceSlot`.
- Build: TOWN analysis rebuilt; reccmp --nolib all rows unchanged vs baseline-batchH (0 changes).

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `a_idf.cpp`, `c_widget.cpp`, `d_path.cpp`, `e_2d.cpp`, `g_uifw.cpp`, `shipyard.cpp`, `trade.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.
- I6 UM-01: TWN_CreateImage/TWN_LoadImage (`0x100112d0`/`0x10011380`) zero 253 bytes from `path+2`; replaced with `sizeof(path) - sizeof(prefix) - 1` and `sizeof(prefix)` (same reference behavior).


## P5 named constants

- Touched files: `TOWN.h`, `ship.cpp`, `shipyard.cpp`, `shipyard.h`, `z_globals.cpp`.
- `shipyard.h` adds `TWN_SHIPYARD_CAPACITY` for the ship-list row counts and text/description/name/island-line widths; `shipyard.cpp` reads use `sizeof(m_shipDescriptions[shipCount])`, `sizeof(islandDescription)`, `sizeof(m_islandLines[0])` and `TOWN_SHIP_NAME_READ_CAPACITY` (0x40, not `sizeof(m_shipNames[0])` = 0x44).
- `g_surfacePathCache` uses `UI_TRACKED_SURFACE_CAPACITY` rows and `UI_SURFACE_PATH_CAPACITY` (128) columns; `strcpy` from `path[256]` has no explicit clamp (preserved reference boundary). J2 loops cover ship child/slot arrays, weapon rects, deck cannons and hull damage.

## Style-rule audit (TOWN)

- Tree state: branch `main`, HEAD `2cee4dff`; only TOWN source,
  `notes/town.md` and `docs/style-rules-audit.md` changed for this batch.
- Scanner: `python tools\recon\style_rules_scan.py --module TOWN --include-exempt --json %TEMP%\opencode\style-audit-town-trial.json` (full before/after snapshots in `%TEMP%\opencode\style-audit-before-town.json` and `%TEMP%\opencode\style-audit-after-town.json`).
- Summary: before candidate=18, likely_exempt=192, approved_exception=2 (rules 3=11, 6=6, 8=1); after candidate=4, likely_exempt=192, approved_exception=2 (rules 6=3, 8=1).

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1 raw pointer | 0 | 0 | none | - |
| 2 dummy/volatile | 0 | 0 | none | - |
| 3 cast chains | 11 | 11 | fixed: all nested `static_cast` chains in `shipyard.cpp` (`512,1056,1086`) and `trade.cpp` (`308,345,381,383,384,569,577,806`) collapsed to one semantic cast or implicit promotion | 0 row diffs vs baseline; `ref/rea/ida/TOWN/asm/10006940.asm`, `1000C9B0.asm`, `1000C270.asm` |
| 4 asm/intrinsics | 0 | 0 | none | - |
| 5 goto | 0 | 0 | none | - |
| 6 names | 6 | 6 | fixed 3: `UI_2D::CreateButton` `w` -> `button` (`e_2d.cpp:33`), `TWN_DrawText` `w` -> `textWidth` (`f_font.cpp:340`), `TWN_SHIPYARD::SelectItem` `diff0` -> `priceDifference` (`shipyard.cpp:771`); exception 3: write-only coordinate parse sinks `x2/y1/x1` (`b_layout.cpp:9-11`) | declaration order/stack slots unchanged; 0 row diffs |
| 7 byte-walking | 0 | 0 | none | - |
| 8 magic/capacity | 1 | 1 | exception: flexible-tail `TWN_REGION_ENTRY entries[1]` (`TOWN.h:74`) | `ref/rea/ida/TOWN/asm/10008460.asm` (`lea ebx,[edi+4]`, `add ebx,314h`, `lea eax,[edi+ecx*4+4]`), `notes/town.md:98`; same class as §8.1/§8.5 flexible tails |

- Rule 3 details:
  - `shipyard.cpp:512` `static_cast<int>(classModifier * 0.5f)`; `:1086` `static_cast<int>(m_hullTarget * static_cast<float>(g_selectedShip->m_ship.m_hullMax) * 0.01f)`.
  - `shipyard.cpp:1056` and `trade.cpp:806` high-word extraction `static_cast<short>((wParam + 0u) >> 16)` (and `* 0.0083333338f` implicit to int in trade): the reference emits `shr eax, 10h; movsx ecx, ax`; plain `wParam >> 16` compiled to `sar eax, 10h` and dropped `TWN_SHIPYARD::Input` 1.0 -> 0.994845 and `TWN_TRADE::Input` 1.0 -> 0.996183 in a trial, so the unsigned-expression single cast is kept. The trade implicit conversions (`trade.cpp:381,806`) add C4244 warnings but no codegen difference.
  - `trade.cpp:308` removed redundant outer `static_cast<float>`; `:345` removed inner `static_cast<float>`; `:381` `float priceDelta = static_cast<int>(g_priceModifier + g_tradeSkillBonus);`; `:383` `static_cast<int>(buy - (price - buy) * priceDelta * 0.01f)`; `:384-386` implicit float promotions; `:569,577` moved the single float cast to the second int operand (`m_weight * static_cast<float>(...m_goods[i])`, `m_quantity * static_cast<float>(...m_weight)`) preserving the reference `fild; fimul; ...; ftol` sequence (`1000C270.asm`).
- Rule 6 fixes: `UI_2D::CreateButton` `w` -> `button` (`e_2d.cpp:33,36,38,39,42,45`); `TWN_DrawText` `w` -> `textWidth` (`f_font.cpp:340,357,359,362`); `TWN_SHIPYARD::SelectItem` `diff0` -> `priceDifference` (`shipyard.cpp:771,773,778,781`).
- Retained exceptions (with justification and AGENTS/notes/ref link):
  - Rule 6: `b_layout.cpp:9-11` `x2/y1/x1` are write-only coordinate destinations of `sscanf(..., "%d,%d,%d,%d", &entryId, &x1, &y1, &x2)` in `TWN_SyncLayoutRect`; only `entryId` is read. Reference `10008220.asm` has four stack slots (`var_3C/38/34/40`) and reads only `var_40`; neighbor `TWN_LoadLayoutRect` (`b_layout.cpp:26-31`) uses the same layout-rect coordinate parser. Renaming would invent semantics; names kept with coordinate justification.
  - Rule 8: `TOWN.h:74` `TWN_REGION_ENTRY entries[1]` is the classic trailing `[1]` flexible member after `int count`; `10008460.asm` starts entries at `edi+4`, strides `0x314`, and indexes `entries[esi]` via `lea eax,[edi+ecx*4+4]`. `TWN_REGION_ENTRY` is 0x314 bytes (`notes/town.md:98`); a capacity constant would change the layout contract.
- New constants: none. Renames: `button`, `textWidth`, `priceDifference`.
- Original-engine bug references (`docs/original-engine-bugs.md`): existing TOWN entries preserved; no new original-engine bug identified by this style-only batch.
- GOG patches (`docs/gog-binary-patches.md`): unchanged.
- Cross-module checks (COMMON_H/extern vs definition/shared constants): TOWN headers (`TOWN.h`, `TOWN_strings.h`, `shipyard.h`, `trade.h`, `trade_internal.h`) have 0 external includes; only TOWN sources were rebuilt; no COMMON_H or other module changes.
- Mandatory checks after edits:
  - build.ps1: TOWN accepted + analysis built with `pwsh 7`.
  - build_debug_vc6.py: `--target TOWN --skip-build` parity `.text 0x1854a` bytes on both sides.
  - reccmp --nolib: TOWN 210/210 implemented, Accuracy/Progress 99.92% (207 exact function rows), all 220 report rows equal to baseline (0 row/matching/diff differences); overall 4632/4632, 99.361729%.
  - datacmp: 111 variables, 0 issues; verexp: empty; reccmp-vtable: 10/10, 100%; annotations_lint --strict: clean; git diff --check: clean.
  - regress.py-equivalent row-by-row JSON comparison: 0 diffs.
  - update_html.py --include-exact TOWN: regenerated `TOWN.html`, `TOWN_full.html`, `TOWN.json`, `TOWN_full.json`, `index.html`; all 210 canonical JSON reports match `baseline-style-audit` semantically (0 row/matching/diff differences ignoring timestamp/source), only `TWN_TRADE::GenerateGoods` residue source snippet updated; other 208 canonical JSON untouched.
  - scanner after: `%TEMP%\opencode\style-audit-after-town.json` TOWN candidate=4 (all documented above), likely_exempt=192, approved_exception=2; total candidate=887.
  - pytest: 177 passed; EOL: C/C++ CRLF, docs/notes LF.
- Open questions/residues: only the two documented exception classes remain (flexible-tail `entries[1]`, write-only coordinate parse sinks); no open questions.
