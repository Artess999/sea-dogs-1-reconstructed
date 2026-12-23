# MENU - first-pass reconstruction

Status: **IN PROGRESS** (2026-12-19, first pass). All module bodies are
implemented and matched (`Implemented == function_count`, **241/241**),
module data is annotated (`datacmp`: **819 variables, 0 issues**),
`verexp` is empty, all **14/14 vtables are 100%**, and the missed-method
audit has blind 0 / gap-unexplained 0 / 0 strong structure-only starts.
`reccmp --nolib` reports Accuracy **86.54%**, Progress **86.54%**:
**141 of 241** function rows are exact (100.00%); the remaining 100 rows
are open codegen/source-form residues (49 rows below 70%), listed below.

## Numbers (final analysis build)

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **86.87%**, Progress **86.87%**, Implemented **100.00% (241 / 241)**; function_count 241 |
| exact function rows | **148 / 241** at 100.00%; 14 / 14 vtables at 100.00% |
| `reccmp-datacmp --all --verbose` | **819 variables, 0 issues**, all MATCH |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **14 tables, 100% match**: `CreditsWindow`, `MenuIdf`, `KeyControlsWindow`, `LoadGameWindow`, `MainMenuWindow`, `MenuEntity`, `Entity`, `MessageBoxWindow`, `OptionsWindow`, `SaveGameWindow`, `MenuControl`, `MenuButton`, `MenuTextPanel`, `MenuEditBox` |
| `build_debug_vc6.py --target MENU` | `.text` **0x18f62** bytes on both sides (accepted == analysis); ref `.text` virtual size 0x18eea / raw 0x19000 |
| sections | ref `.text` 0x18eea/0x19000, `.rdata` 0xe2d/0x1000, `.data` 0x28518/0x3000, `.reloc` 0x1be8/0x2000; ours accepted `.text` 0x18fb2/0x19000, `.rdata` 0xdcd/0x1000, `.data` 0x281f8/0x3000, `.reloc` 0x1868/0x2000 |
| toolchain | VS6 **SP3** per fingerprint: ref module objects `0x0b/8447` x23 (C2 12.00.8447); RTM `VC98\LIB` CRT `0x0a/8168`; verdict **LIB-DIFF** (ref-only `0xc1c7b` product 12 build 7291 x3; count diffs `0x10000` 72/70, `0xa1fe8` 84/79, `0xb20ff` 23/29; our 29 TUs including data TUs) |
| target row | `targets.json` MENU cflags `["/Od","/Og","/Oi","/Ot","/Oy","/Ob2","/Gs","/Ow"]` with per-file `/Gy` on `path_2d.cpp` and `ui_controls.cpp` (folds the out-of-line empty stubs into the reference `0x1000eef0` group), libs/ldflags empty. Global `/Gy` is wrong: it also folds inline COMDAT-ANY stubs and collapses unrelated virtuals. |
| catalogue | **241 FUNCTION**, **178 LIBRARY**, **14 VTABLE**, **820 GLOBAL** + **1 STRING** markers; `annotations_lint.py --strict` exit 0; `ref_inventory.py --check-catalogue` exit 0 (see inventory quirk below) |
| audit | `blindspots`: blind **0** procedures / 0 bytes, gap-unexplained **0 (0 non-padding)**, documented-unannotated 6, Ghidra 327 same_start / 98 IDA-only / 0 Ghidra-only, structure 1503 starts / 422 IDA reached / 415 confirmed / 11 outside-IDA (**0 strong**) |
| structure_audit | unexplained 535 B / 44 spans; class totals padding 434 B/31, data 31 B/1, code 27 B/1, unclassified 43 B/11; module code range 0x10001000..0x10012a49 has only padding plus four 1-3 byte switch-table tail spans (documented below); code 27 B is CRT `0x10019939` (`__seh_longjmp_unwind@4`), data 31 B is CRT `0x10016131`; no code span inside module range |

## Source layout

`sd1_source/MENU/` (30 TUs; own code prefix reaches 0x10012a4c):

- `0_strings.cpp` / `MENU_strings.h` - all **698** reference module string arrays extracted from the reference `.data` bytes (654 IDA string labels + 44 `asc_` literals; generated exact bytes).
- `0_globals.cpp` / `0_constants.cpp` - shared module globals, 24 float constants from `.rdata`, `.sav`/`s` literal blocks, `word_1001CE7C`.
- `MENU.h` + `window_base.cpp` - engine API/API2D/sound/dispatch interfaces, `MenuWindowBase` (10-slot screen base), `MenuScreenBase` shared prefix for KeyControls/MainMenu, module data declarations.
- `MENU_ui.h` + `ui_control_base.cpp` / `ui_controls.cpp` - `MenuControl`, `MenuButton`, `MenuTextPanel`, `MenuEditBox` and `sub_1000EE30`.
- `MENU_path.h` / `MENU_2d.h` + `path_2d.cpp` - `MenuPath` (13 methods, 0x700-byte path/INI resolver) and `Menu2D` (ctor/dtor, widget creation, event dispatch); `menu_rect.cpp` isolates `sub_10005FA0` so `/Ob2` does not inline it.
- `MENU_font.h` + `font_text.cpp` - `MenuFont` (0x9FD6C bytes, 196-entry stride 3340 glyph table), `BlendSurfaces`, `ClipBlit`, `GetFont`, `MeasureText`, `MenuDrawText`.
- `MENU_helpers.h` + `ui_helpers.cpp` - 2D/rect/blit helpers (`sub_10011850..sub_10012490`), token/path helpers (`sub_10011970`, `sub_10011CA0`, `sub_10011E50`, `sub_10011D00`), and `sub_10012320` TGA screenshot writer; `data_helpers.cpp` holds the 18-byte TGA header `unk_1001CF88`.
- `MENU_helpers.h` + `ui_manager.cpp` - `MenuUiManager` (ctor/dtor, Add/Remove/Update/MouseMove/Notify/BringToFront/Dispatch), isolated from `ui_helpers.cpp` so `/Ob2` does not inline `sub_10011960`; forms mirror the reference `RANSACK_UI_MANAGER` structure.
- `MENU_menu.h` + `menu_ui.cpp` / `data_menu_ui.cpp` - UI layout parsers/drawers `sub_10005F00..sub_10007EF0`, icon/surface record tables `dword_1001F324`/`dword_1001F354`, `dbl_1001A248`, `MenuButtonSuffixes`.
- `MENU_idf.h` + `menu_idf.cpp` - `MenuIdf` binary IDF reader (Open/Close/LoadIndex/LoadRecord/GetField).
- `MENU_world.h` + `world.cpp` - `MenuWorld` (0x33884 bytes) world data loaders for ships/cannons/nations/officers/items/skills/islands + `FindIsland`/`CheckAll`.
- Screens: `w_credits.h`/`window_credits.cpp` (`CreditsWindow`, including `MenuKeyTable::GetLineAt`), `w_controls.h`/`window_controls.cpp` (`KeyControlsWindow`), `w_loadgame.h`/`window_loadgame.cpp`, `w_mainmenu.h`/`window_mainmenu.cpp`, `w_messagebox.h`/`window_messagebox.cpp`, `w_options.h`/`window_options.cpp`, `w_savegame.h`/`window_savegame.cpp`, `w_entity.h`/`entity.cpp` (main `MenuEntity` + `CreateEntity`), plus per-cluster data TUs `data_*.cpp` / `data_options.cpp` / `data_savegame.cpp` / `data_entity.cpp`.
- Note: `MenuWindowBase` default slots `AlwaysOne`/`NoopArg`/`Noop`/`Activate`/`OnNotify` are defined once and inherited; `MenuScreenBase::MouseMove` is the shared 0x100024a0 body of KeyControls/MainMenu. `MenuControl::Update`/`OnEvent` are inline empty (folded to the same empty stub as `MenuWindowBase::Noop` at `0x10001080`), while `MenuEditBox::Update`/`MenuEmptyCallback` are `/Gy` COMDAT-NODUPLICATES empties folded at `0x1000eef0` (marker uses the surviving PDB name `?MenuEmptyCallback@@YIXPAX@Z`); `MenuEditBox::SetActive` (`0x10011610`) and `MenuWindowBase::NoopArg` (`0x10001070`) stay distinct.

## Inventory / catalogue note

`ref_inventory.py --target MENU` reports 425 bodies / **1 module** / 355 library / 69 unknown because IDA gives all module C++ bodies `sub_xxxx` names and the contiguous library-run fill marks the module prefix above the export as library; the reachability walk only sees the export. The TRUE module prefix is **0x10001000..0x10012a4c** (72 KB own code, 240 real IDA bodies + real `MenuTextPanel::OnEvent` start 0x1000ec30, which IDA split at 0x1000ec36 after a jump table). All 241 bodies are FUNCTION-marked and matched; 178 CRT bodies >=0x10012a50 are LIBRARY-marked. `--check-catalogue` exits 0 and reports the expected non-module extras (module markers seen as library/unknown). Data artifacts documented as UNCOVERED in the catalogue and not marked FUNCTION: `0x100043ac`, `0x100053a8`, `0x100086e8`, `0x1000b924`, `0x1000e2a4`, `0x1000ebfc`, `0x1000ec36` (plus table-tail addresses listed in audit).

## Audit evidence (actual `structure_audit --module MENU` JSON)

Non-padding spans inside module code range 0x10001000..0x10012a49:

| span | size | class | actual bytes in ref | evidence |
|---|---:|---|---|---|
| `0x100086e3` | 1 | unclassified | `10` | last byte of the 0x100085ff pointer in MessageBoxWindow::Input jump table 0x100086d4..0x100086e7; case map at 0x100086e8 |
| `0x1000b921` | 3 | unclassified | `b8 00 10` | tail of the last pointer in SaveGameWindow::Input jump table 0x1000b904..0x1000b923; case map at 0x1000b924 |
| `0x1000e29f` | 1 | unclassified | `10` | last byte of jump-table pointer in MenuButton::Process table 0x1000e290..0x1000e2a3; case map at 0x1000e2a4 |
| `0x1000ebeb` | 1 | unclassified | `10` | last byte of jump-table pointer in MenuTextPanel::HandleKey table 0x1000ebdc..0x1000ebf7; case map at 0x1000ebfc |

Other non-padding/module-range spans are `padding` (8 spans listed by JSON: 0x1000488a 2B, 0x100086d1 3B, 0x10009fc2 2B, 0x1000be52 2B, 0x1000ebdd 3B, plus other padding spans) or outside module range: data `0x10016131` 31B (7/7 dwords pointer-table-like, CRT region), code `0x10019939` 27B (`__seh_longjmp_unwind@4`, CRT region, already LIBRARY-marked), and CRT-region unclassified spans 0x10015f1c, 0x10015f50, 0x100160a4, 0x10017d8c, 0x10017f14, 0x10017fbf, 0x10019874. All 11 `structure_only_weak` starts are documented in the catalogue UNCOVERED comments: module switch-table entries 0x1000438c, 0x10005394, 0x100086d4, 0x1000b904, 0x1000e290, 0x1000ebe0/3/7/eb, plus CRT 0x100147b1 and 0x10018658; `structure_only_strong` is 0.

## Open residues / review notes

All 241 module bodies are implemented from their pseudocode+asm, including every branch, string, call and field found in the reference; no body is a stub or placeholder. Accuracy is 86.20% because 49 rows below 70% still differ in source form/codegen (local ordering, switch/loop shape, x87/float expression ordering, inline vs call, frame-pointer choice). These are open residues for review, not claimed irreducible.

Pass 2 source-form fixes that raised rows without changing behavior: split `MenuUiManager` into `ui_manager.cpp` and mirrored `RANSACK_UI_MANAGER` (Remove 46.6 -> 81.19, Update 83 -> 96.47, MouseMove 53.75 -> 85.00, Dispatch 30.88 -> 61.99, BringToFront 82.61, ctor 100); `MenuIdf::GetField` single-exit loop 41.82 -> 100; `sub_10011970` calling `sub_10011CA0` 51.43 -> 100; `KeyControlsWindow::RestoreDefaults` direct table global 55.32 -> 100; LoadGame/SaveGame `Input` converted to `switch (event)` with one shared buffer (LoadGame 26.23 -> 58.08, SaveGame 44.02 -> 60.30); LoadGameButtonNotify (26.20 -> 66.67) and LoadGameEditFilesNotify (35.07 -> 46.31) use two top-level buffers and `memcpy(Buffer + strlen(Buffer), aSavExt, 5)` to reproduce the reference inline `.sav` append; swapped float multiplication operand order throughout sources to match x87 load order (RestoreDefaults to 100, RenderItem 48.70 -> 51.95, BuildControls 63.50 -> 65.23, sub_10011D00 66.03 -> 69.86, etc.); `sub_1000EE30` nested single-exit form 42.21 -> 62.58; `sub_10011CA0` `while (count--)` form 45.36 -> 56.57. Pass 1 already fixed all screen destructors + `Menu2D::~Menu2D` to 100.

Pass 3 form fixes: `switch(event)`/direct-member form in `MainMenuWindow::Input` 44.03 -> 76.13; `switch` forms for `SaveGameMessageNotify` 43.24 -> 87.18 and `LoadGameDeleteConfirm` 42.11 -> 58.82; clicked-before-state declaration order in `LoadGameButtonNotify` 66.67 -> 75.84 and `OptionsButtonNotify` 46.53 -> 50.51; `HIWORD` sign-extension in LoadGame/SaveGame Input (58.08 -> 58.32, 60.30 -> 60.52). Save screen fix (2026-12-21): `SaveGameWindow::Show` calls `RefreshFileList()` at reference 0x1000b0ee before setting `m_refresh`; the missing call left the save list empty and blocked saving (95.65 -> 100.00). `MenuUiManager::Update` 96.47 -> 100.00 (2026-12-22): the reference guards the hit-branch virtual `Input` call with `if (i >= 0)`, producing the `test edi,edi; jl` guard and aligning the body size and branch displacements. `MenuEntity::~MenuEntity` 94.32 -> 98.88 (2026-12-22): the reference `delete g_menuPath` calls the empty `MenuPath` destructor folded by linker ICF into `MenuEditBox::Update` (0x1000eef0); `entity.cpp` now holds the global in a local pointer and calls `MenuEmptyCallback(menuPath)` before `operator delete`, matching the reference instruction stream. Residue: our build cannot fold that call target, so the sole remaining difference is `call MenuEmptyCallback` vs `call MenuEditBox::Update` (88 / 89 instructions). `LoadImageUncached` 94.29 -> 100.00 (2026-12-22): early-return `if (!strlen(path)) return -1;` matches the reference `jnz` to `LoadSprite` with the `-1` return placed before the call. `MenuEditBox::Setup` 94.29 -> 100.00 (2026-12-22): restoring the sibling edit-box statement order (`m_callback`, `m_scrollPos = 0`, `m_pageSize`, `m_userData`) makes VC6 emit load/store pairs for the callback/page/user arguments instead of hoisting the page-size load. `CreditsWindowButtonNotify` 93.67 -> 100.00 (2026-12-22): the reference body returns without setting `eax`, so its callback return type is `void` (`?CreditsWindowButtonNotify@@YIX...`), not `int`; declaring it `void` removes the artificial `xor eax,eax`/result handling and matches the reference exactly. `SaveGameFileTextNotify` 93.81 -> 100.00 (2026-12-22): its two remaining mismatches were caused by a `(double)` cast and a local copy of `m_rect.top` in `topOffset`; the reference uses `m_rect.top` directly with the single-precision multiply by `g_half`, which also restores VC6's entry-bound register allocation. `LoadImageCached` 93.02 -> 100.00 (2026-12-22): the reference has no outer `g_trackedSurfaceCount > 0` guard ahead of the cache loop, and its cache-miss path indexes through `g_trackedSurfaceCount` directly rather than a local `index`, which lets VC6 CSE the count into `ebx` and keeps the sprite result in `edx`. `KeyControlsWindow::Create` 91.73 -> 100.00 (2026-12-22): the overlay RECT stores are emitted left/right/top/bottom, and the title scan is a `while (i < 0x40)` loop with `break` (the `do`/`while` form made VC6 peel the first iteration and duplicate the body, assigning `i` to `ebx`; `while` restores `i` in `edi` and `title` in `ebx`). `MenuIdf::LoadRecord` 91.53 -> 100.00 (2026-12-22): remove the redundant `count > 0` guard around the cache scan (the reference emits one count test) and index `m_cache[m_cacheNext]` directly instead of through a `slot` local, so VC6 reloads `m_cacheNext` for the field-count, copy and cache-key stores. `MenuUiManager::Add` 91.53 -> 100.00 (2026-12-22): mirror `RANSACK_UI_MANAGER::UiAdd` by handling the found-widget path inside the loop with an early `return`; VC6 then branches directly from the match test to the match shift loop instead of emitting a separate `i == count` test, and schedules `xor ebx, ebx`/`push edi` in the reference order.

49 rows below 70% as reported by `reports/reccmp/MENU.json`:

| address | row | % |
|---|---|---:|
| `0x100024e0` | KeyControlsWindow::SelectItem | 21.34 |
| `0x10002c50` | KeyControlsWindow::Input | 24.76 |
| `0x10005f00` | sub_10005F00 | 28.26 |
| `0x100103c0` | Menu2D::ProcessEvent | 31.42 |
| `0x10010800` | MenuFont::BlendSurfaces | 34.93 |
| `0x100100c0` | Menu2D::AttachEditBoxButtons | 36.36 |
| `0x10009fe0` | OptionsCheckNotify | 38.42 |
| `0x1000e520` | MenuTextPanel::Layout | 39.69 |
| `0x1000bc50` | SaveGameButtonNotify | 42.53 |
| `0x100049e0` | LoadGameEditTextNotify | 42.64 |
| `0x100060f0` | sub_100060F0 | 42.86 |
| `0x1000bf70` | SaveGameFilesNotify | 45.57 |
| `0x100048a0` | LoadGameEditFilesNotify | 46.31 |
| `0x10012320` | sub_10012320 | 46.33 |
| `0x1000bff0` | SaveGameDescNotify | 47.91 |
| `0x100039a0` | LoadGameWindow::RefreshFiles | 48.42 |
| `0x100057c0` | $CRT_CPP_Initializer(2) | 50.00 |
| `0x1000a250` | OptionsSliderNotify | 50.12 |
| `0x10009ca0` | OptionsButtonNotify | 50.51 |
| `0x10011e50` | sub_10011E50 | 50.76 |
| `0x100053d0` | MainMenuButtonNotify | 51.30 |
| `0x10001500` | CreditsWindow::MouseMove | 51.34 |
| `0x100028d0` | KeyControlsWindow::RenderItem | 51.95 |
| `0x10009b40` | OptionsWindow::MouseMove | 53.52 |
| `0x1000b250` | SaveGameWindow::DeleteSelectedFile | 54.17 |
| `0x1000f1a0` | MenuPath::ResolveApp | 55.16 |
| `0x10001670` | CreditsWindow::Input | 55.38 |
| `0x10005050` | MainMenuWindow::Show | 56.18 |
| `0x10007ef0` | sub_10007EF0 | 56.50 |
| `0x10011ca0` | sub_10011CA0 | 56.57 |
| `0x10003ef0` | LoadGameWindow::Input | 58.32 |
| `0x10004cf0` | LoadGameDeleteConfirm | 58.82 |
| `0x10008a20` | MessageBoxButtonNotify | 59.67 |
| `0x1000efe0` | MenuPath::ResolveTemplate | 59.86 |
| `0x1000b350` | SaveGameWindow::Input | 60.52 |
| `0x10012820` | MenuUiManager::Dispatch | 61.99 |
| `0x1000ee30` | sub_1000EE30 | 62.58 |
| `0x10010d50` | MenuFont::GetFont | 62.80 |
| `0x10008540` | MessageBoxWindow::Input | 63.04 |
| `0x100043d0` | LoadGameWindow::RenderFiles | 63.59 |
| `0x1000b950` | SaveGameWindow::RenderFileList | 63.59 |
| `0x1000ac90` | SaveGameWindow::RefreshFileList | 65.02 |
| `0x10002050` | KeyControlsWindow::BuildControls | 65.23 |
| `0x1000df10` | MenuButton::Setup | 66.67 |
| `0x10010fb0` | MenuDrawText | 66.77 |
| `0x1000ea10` | MenuTextPanel::HandleKey | 68.51 |
| `0x10004b20` | LoadGameEditFileNameNotify | 69.38 |
| `0x10010aa0` | MenuFont::ClipBlit | 69.57 |
| `0x10003360` | sub_10003360 | 69.60 |
| `0x10011d00` | sub_10011D00 | 69.86 |

Remaining evidence notes for the hard low rows:
- `sub_10012320` (46.33): reference uses an explicit EBP frame (`push ebp; mov ebp,esp; sub esp,28h`; locals at `[ebp-...]`) even though the target has `/Oy`; our compiled function uses ESP-relative locals and differs in frame-register setup throughout. Source body/locals and buffer logic match the reference RECT/TGA loop; frame choice is a compiler/flag residue here.
- `MenuTextPanel::Layout` (39.69), `Menu2D::ProcessEvent` (31.42), `MenuFont::BlendSurfaces` (34.93), `Menu2D::AttachEditBoxButtons` (36.36): loop/local ordering, x87 RECT temporaries, and compiler scheduling; RANSACK siblings (`Ransack2D::ProcessEvent` 31.42, `RansackFont::BlendSurfaces` 32.13, `Ransack2D::AttachEditBoxButtons` 42.74) show the same residue class from the same source shapes.
- `KeyControlsWindow::SelectItem` (21.34), `KeyControlsWindow::Input` (24.76), `OptionsCheckNotify` (38.42): reference guard order/return value (computed entry keyIndex before group/item bounds), per-case tail layout and local register roles differ from our clean source; behavior (including bounds guards and drawn state) matches the reference.
- `LoadGameButtonNotify`/`SaveGameButtonNotify`/notify functions: remaining mismatches are register-role (argument/pointer in ebx/ebp/esi), stack-slot ordering and duplicated tail scheduling; all callbacks, strings and field stores are present.
- `MenuButton::Setup` (66.67): only statement/store order of the four field assignments differs; all fields assigned exactly as reference args.
- Float operand-order residues reduced by swapping constant products; remaining float-heavy rows (`sub_10011D00` 69.86, `SaveGameDescNotify` 47.91, `LoadGameEditFileNameNotify` 69.38) differ mainly in local stack-slot ordering/register allocation and remaining expression order.

Warnings kept from reference-shaped code: `menu_ui.cpp` uninitialized `center` fallback (reference has same uninitialized fallback), unreferenced `valueX/valueY` locals; `ui_helpers.cpp` C4551 for the reference non-null function-address test `if (sub_10012490)`; `font_text.cpp` C4806 mirrors the reference DrawText flag expression; `window_credits.cpp` C4244 double->float assignments match type conversions in the reference. Notes/caveats: (1) `MenuEditBox::Reset` now inlines the explicit `MenuControl::~MenuControl()` call to write base vptr `off_1001A2E4`; `Menu2D::CreateEditBox` lives in `path_2d_widgets.cpp` so `/Ob2` keeps its call to Reset out-of-line. (2) `0x10012f2d` is the CRT `LIBC.LIB` `_srand` body (10 B); the earlier `sub_10012F2D` source helper and module `dword_1001CFD0` duplicate were removed, and `MenuEntity::Init` now calls CRT `srand(GetTickCount())`. (3) Options settings overlays: `dword_1001EDF8` is one 0xE4-byte struct matching reference block 0x1001EDF8..0x1001EEDB; individual shared symbols from `0_globals.cpp` overlay that block in source (macros in `window_options.cpp`), datacmp uses the single struct marker for the block and still reports 0 issues/818 variables. (4) `MenuButtonSuffixes` (4x20 bytes) matches reference 0x1001B760 including `-nor/-hi/-down/-dis`; IDA string `aNor` is a subset and is not separately annotated to avoid duplicate reference address.

## LIBC `_srand` closure restored (2026-12-20)

`0x10012f2d` is now the linked CRT `_srand` body (marker `LIBRARY ... SYMBOL _srand`); the custom `sub_10012F2D` helper and module `dword_1001CFD0` seed duplicate were removed from `entity.cpp`/`data_entity.cpp`. Folded markers refreshed (`0x10001080` -> `?Noop@MenuWindowBase@@UAEXXZ`, `0x10005760` -> `?Execute@Entity@@UAEKK@Z`). Verified: `reccmp` 241/241 Implemented, Accuracy/Progress 85.72%, 14/14 vtables 100%, `datacmp` 818/0, `verexp` empty, `.text` parity `0x18fb2`. Remaining Rich diff is `0xc1c7b`/closure counts (`0x10000 72/70`, `0xa1fe8 84/80`, `0xb20ff 23/30`).

`MenuEntity::Execute` 91.01 -> 100.00 (2026-12-22): the frame-timing tail uses direct `g_secondAccumulator += delta`, `++g_frameCounter`, and a `>= 1000` test rather than a cached `frames` local or `underLimit` boolean; VC6 then emits the reference load/cmp/store schedule (`mov eax, [acc]; mov edx, [counter]; add; inc; cmp; stores; jl`).

`MenuEditBox::Reset` 90.91 -> 100.00 (2026-12-22): the reference body ends with `mov dword ptr [ecx], offset off_1001A2E4` (MenuControl vftable), i.e. an inlined explicit base-destructor call. Moving `Reset` from `ui_controls.cpp` to `path_2d.cpp` next to `MenuControl::~MenuControl()`, and moving `Menu2D::CreateEditBox` to `path_2d_widgets.cpp`, reproduces the inline vptr reset while keeping the CreateEditBox call out-of-line. Re-measured Accuracy/Progress **86.43%**, 241/241 implemented, 140/241 exact function rows, `.text` parity `0x18fc2`, datacmp 819/0, 14/14 vtables, `verexp` empty.

`CreditsWindow::Create` 88.85 -> 99.61 (2026-12-22): the title scan is a `while (i < 0x40)` loop (the `do`/`while` form made VC6 peel and rotate the body, swapping `i`/`title` registers); each `((ENGINE_CONFIG *)g_gameInfo)->language` use is loaded separately for `sprintf` and the `MenuPath` constructor; the content RECT computes `right` and stores `m_totalHeight` before the zero/`bottom` stores; and the second 512-line pass uses a separate `drawIndex` counter so VC6 evaluates `m_lines[i].y` before `m_defaultDy` in both accumulation loops. Residue: `delete creditsPath` calls the empty `MenuPath` destructor helper at `0x1000eef0`, which the reference folded to `MenuEditBox::Update`; our link cannot ICF-fold `MenuEmptyCallback` into that non-COMDAT body, leaving one instruction (`call MenuEditBox::Update` vs `call MenuEmptyCallback`).

`ParseTextFormat` 88.60 -> 92.63 (2026-12-23): remove the `(double)` casts from the int-to-float scalings (`dxValue`/`dyValue` and the `offsetX + rawX`/`offsetY + rawY` products) so VC6 emits the reference `fld scale; fild value; fmul st(1); __ftol; fstp st(0)` form instead of `fimul`/`fxch+fmulp`; assign `formatDesc->x`/`y` directly and derive `finalX`/`finalY` from those fields (removing the intermediate `scaledX`/`scaledY` locals restores the reference register/instruction order); read `formatDesc->flags` directly; and compute the font-size denominator through a local float (`denom = g_uiScaleX; denom += g_fontSizeAdjust;`) to make VC6 emit `fld g_uiScaleX; fadd g_fontSizeAdjust` in the reference operand order (with the globals in place, the one-line expression canonicalizes to the reverse load order). Residue: the remaining 26 instruction lines are frame-slot offsets only: `red`/`green` vs `yToken`/`xToken` share their stack slots with the final-coordinate spill temporaries in the reference (`red`+finalX in slot `0x10`, `green`+finalY in `0x20`) while our equal-density slot packing assigns those temporaries to the token slots (`0x10`/`0x14`); every instruction, register, operand, branch, string and data reference otherwise matches, including the finalY spill-form instruction itself. Tested clean source-shape variants (declarations, casts, operand/statement permutations, literals, RGB macro) either compile byte-identically or change the instruction stream without moving only the slot assignment; this is the same VC6 `pack_stack_slots`/`sort_stack_slots_by_density` slot-packing residue family as `ParseTextFormatSlot`'s earlier font-size add order.

`ParseControlEntry` 88.67 -> 100.00 (2026-12-23): the scaling expressions use single-precision arithmetic (no `(double)` casts) so VC6 emits the reference `fild`/`fmul st(1)`/`fstp` sequence; the font-size denominator accumulates with `float denom = g_uiScaleX; denom += g_fontSizeAdjust;` so the x87 load order is `fld g_uiScaleX; fadd g_fontSizeAdjust`; the tail computes `controlFormat->x`/`y` before copying them to `finalX`/`finalY`, keeping the reference register roles and stack stores; and `red`/`green`/`blue` are declared inside the `rgb:` block, which restores the reference stack-slot coloring (they share slots with `finalX`/`finalY`). Re-measured Accuracy/Progress **86.52%**, 241/241 implemented, 141/241 exact function rows, `.text` parity `0x18fb2`, datacmp 819/0, 14/14 vtables, `verexp` empty.

`MessageBoxWindow::OpenDialog` 87.37 -> 100.00 (2026-12-23): the reference reloads each slot's widget from `m_slots[n].m_widget` after the `SetActive(1)` virtual call, so each button branch addresses the member directly in the `SetActive` and `OffsetPosition` statements (including a fresh load for `m_rect.top`) instead of caching a `MenuButton *button` local across the two calls. Re-measured Accuracy/Progress **86.64%**, 241/241 implemented, datacmp 819/0, 14/14 vtables, `verexp` empty.

`SaveGameMessageNotify` 87.18 -> 100.00 (2026-12-23): the reference body is the simple nested-switch form with `break` in every branch and one shared trailing `g_saveGameWindow->m_refresh = 1;`; VC6 clones that trailing store/return into three per-branch tails (eax shared by the outer default and delete, ecx for save, edx for the inner default). The earlier explicit `refresh = 1; return;` inside `case 1` produced only two tails and cut off the inner-default path. Re-measured Accuracy/Progress **86.70%**, 241/241 implemented, 144/241 exact function rows, `.text` parity `0x18fa2`, datacmp 819/0, 14/14 vtables, `verexp` empty.

`LoadGameWindow::Create` 86.86 -> 100.00 (2026-12-23): mirror the SaveGameWindow::Create source shape - declare the shared `char Buffer[256]` at the top of the function and scan the 64 title slots with `while (i < 0x40) { ... break; ++i; ++title; }` instead of the late buffer + `do/while` (which made VC6 peel/duplicate the loop body and swapped the `i`/`title` register roles). Enable per-file `/Gy` on `path_2d.cpp` and `ui_controls.cpp` in `targets.json` so the reference COMDAT-NODUPLICATES empty stubs (`MenuEmptyCallback` and `MenuEditBox::Update`) fold at `0x1000eef0`; re-point the catalogue SYMBOL at that address to the surviving PDB name `?MenuEmptyCallback@@YIXPAX@Z`. Re-measured Accuracy/Progress **86.81%**, 241/241 implemented, **147/241** exact function rows, 14/14 vtables 100%, datacmp 819/0, verhexp empty, `.text` parity `0x18f62`. Also raised CreditsWindow::Create 99.61 -> 100.00, KeyControlsWindow::BuildControls 65.23 -> 65.66, KeyControlsWindow::SaveControls 75.28 -> 76.40, MenuEntity::~MenuEntity 98.88 -> 100.00 and Menu2D::AttachEditBoxButtons 45.16 -> 56.45.

`KeyControlsWindow::Update` 86.18 -> 100.00 (2026-12-23): iterate with a group pointer (`MENU_KEY_GROUP *group = &m_groups[0]; for (int g = 0; g < 6; ++g, ++group)`) so VC6 keeps `edi = m_groups` and `ebx = 6` as in the reference; load `float bottom = group->rect.bottom;` before the expression so VC6 emits the reference x87 order `fild [edi+0x10]; fld g_uiScaleY; fmul g_groupSpacing; faddp; fiadd y` (an integer or `(double)` cast form folds the bottom add into `fiadd` with the product scheduled first); and move `m_redraw = 0;` outside `if (m_redraw)` so the skip branch lands on the store (`je 0x11`) as in the reference. Re-measured Accuracy/Progress **86.87%**, 241/241 implemented, **148/241** exact function rows, 14/14 vtables 100%, datacmp 819/0, `verexp` empty, `.text` parity `0x18f62`.

`SaveGameWindow::SaveSelectedFile` 86.06 -> 100.00 (2026-12-23): the reference does not cache the target record pointer at entry; the `description` field is addressed directly inside the `if (file)` block (`m_files[m_count - 1].description`), so VC6 emits the index computation only on the file-open success path alongside the inlined `strlen`. Re-measured Accuracy/Progress **86.92%**, 241/241 implemented, 149/241 exact function rows, 14/14 vtables 100%, datacmp 819/0, `verexp` empty, `.text` parity `0x18f52`.

`CreateLayoutButton` 85.47 -> 100.00 (2026-12-23): mirror the verified RANSACK/TOWN sibling source shape: reorder locals (strings then `COLORREF colors[5]`, rects, `count`/`i` and trailing `formatBlock` assigned after the null check) so the frame and register roles match (`ebx`=formatBlock, `ebp`=layout); reserve five color entries because the reference frame keeps an unreferenced fifth slot at `0x64`; declare the font-scale denominator in a local float to emit `fld g_uiScaleX; fadd g_fontSizeAdjust`; use a signed pointer comparison for the suffix loop; invert the caption-length branch so the wide `"A%sA"` path is fall-through; mask the `style` parameter in place; drop the `(double)` casts in the dx/dy scalings; increment `rc.bottom` before copying `localRect`; and run the four-state loop as an indexed `for (count = 0; count < 4; ++count)` so VC6 emits both pointer induction variables. Move the `g_pendingScreen` definition after `MenuButtonSuffixes` in `data_menu_ui.cpp` to reproduce the reference data adjacency (`MenuButtonSuffixes + 0x50` resolves to `g_pendingScreen`). Re-measured Accuracy/Progress **87.18%**, 241/241 implemented, **152/241** exact function rows, 14/14 vtables 100%, datacmp 820 variables / 0 issues, `verexp` empty, `.text` parity `0x18f62`.

`LoadLayoutRect` 85.31 -> 100.00 (2026-12-23): the reference body is instruction-for-instruction identical to the verified void TOWN/MAP/RANSACK `*LoadLayoutRect` siblings (same sscanf/scaling tail and `jz` to the shared epilogue), so it returns no value; declare `LoadLayoutRect` void (drop the `int result` return path and call `FillScaledRect` as a plain statement) and mirror the sibling source shape (`if (!strlen(text)) return;` with `bottom`/`right`/`top`/`left`/`type` declared after the guard). Remove the `(double)` casts from the coordinate scalings so VC6 emits `fild; fmul g_uiScaleX/Y`; update the header and catalogue SYMBOL name to `?LoadLayoutRect@@YIXPBD0HHHHPAUtagRECT@@@Z`. Re-measured Accuracy/Progress **87.24%**, 241/241 implemented, **153/241** exact function rows, 14/14 vtables 100%, datacmp 820 variables / 0 issues, `verexp` empty, `.text` parity `0x18f62`.

`MenuPath::GetPoint` 85.22 -> 100.00 (2026-12-23): the reference uses a `for (unsigned int in = 0; in < strlen(value) + 1; ++in)` loop (VC6 emits the `strlen(value) != -1` entry guard as `inc ecx; jz` and the unsigned `jb` tail) rather than a do/while with a separate `strlen` test, and the zero terminator store appears at the end of both the `$` and `else` branches so VC6 duplicates the store and allocates the spill slot to `in` across the inline `strcat` instead of `this`. Re-measured Accuracy/Progress **87.30%**, 241/241 implemented, **154/241** exact function rows, 14/14 vtables 100%, datacmp 820 variables / 0 issues, `verexp` empty, `.text` parity `0x18f62`.

`MenuUiManager::MouseMove` 85.00 -> 100.00 (2026-12-23): mirror the verified MAP/RANSACK/TOWN `UiMouseMove` source shape: the hit scan is `int target = 0; for (;;) { if (target >= count) { target = -1; break; } ... if (hit) break; ++target; }` so the loop-exhaustion path falls into `target = -1` while a hit breaks past it, and the selection uses two independent statements (`if (active >= 0) target = active; if (active < 0 && pressed >= 0) target = pressed;`) rather than else-if, which makes VC6 duplicate the `mov edi, eax` tail and emit the reference `jl`/`jge` pair while hoisting the `ebp`/`esi`/`edi` saves to the prologue after the early `count <= 0` return. Re-measured Accuracy/Progress **87.36%**, 241/241 implemented, **155/241** exact function rows, 14/14 vtables 100%, datacmp 820 variables / 0 issues, `verexp` empty, `.text` parity `0x18f62`.

`OptionsWindow::Create` 84.58 -> 97.65 (2026-12-23): functional identity checked against the REA dump `ref/rea/ida/MENU/asm/10008E00.asm` (same calls, fields, strings, branches and loop bounds). Source-shape fixes: order the `m_toggle` stores 0,1,4,2,3; access the three slider widgets directly instead of caching `MenuButton *` locals and split the gamma expression through `float gammaValue` so VC6 emits the reference `fmul width; ...; fmul g_gammaPositionScale` order; change the title scan to `while (index < 0x40)`; remove the redundant `if (m_deviceCount > 0)` guard and inline the `VAPI_SEND_MESSAGE_OF(...43...)` call into `strcpy` so the device loop keeps the reference pointer/slot scheduling. Residue: remaining 42 diff lines are only register/stack-slot assignment and instruction scheduling (language-loop `selected` vs slot-base pointer slot, slider width/OffsetRect/DrawImageAt operand order, `OptionsSlotView` 16-byte copy scheduling and the branch-1 store register); no missing instruction, call, string or branch. Re-measured Accuracy/Progress **87.54%**, 241/241 implemented, datacmp 820 variables / 0 issues, `.text` parity `0x18f22`.

`MenuPath::GetInt` 84.68 -> 100.00 (2026-12-23): use the verified `MenuPath::GetPoint` source shape for the `$` expansion loop: a `for (unsigned int in = 0; in < strlen(value) + 1; ++in)` loop (VC6 emits `inc ecx; jz` instead of `cmp ecx, -1`) and the zero terminator store at the end of both the `$` and `else` branches, which lets VC6 duplicate the store and keep `this` in `ebp` instead of spilling it. Re-measured Accuracy/Progress **87.49%**, 241/241 implemented, **157/241** exact function rows, 14/14 vtables 100%, datacmp 820 variables / 0 issues, `verexp` empty, `.text` parity `0x18f62`.
