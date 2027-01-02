# TOOLS_SHIPEDITOR - first pass record

Status: **CLOSED** (2027-01-01). `reccmp --nolib` reads Accuracy
**100.00%**, Progress **100.00%**, Implemented **53/53**. All 53 function rows
and all 5 vtables are raw exact at 100.00%; `datacmp` **16 variables / 0
issues**; `verexp` empty; PE missed-method audit clean in the module code
range. The final `SHIP_EDITOR::BuildUI` residue was closed by restoring the
reference parameter order of `CreateEditControl` and
`CreateBackgroundControl` (geometry before text/style), which changes VC6's
`mov edx`/float-push schedule in the callers while leaving both callee bodies
ABI- and instruction-identical. Original-engine bugs recorded: #310-#313,
#457-#461 (behavior preserved).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented **100.00% (53 / 53)** |
| exact rows | **53 / 53** function rows at 1.0; **5 / 5** vtables at 100.00%; 0 open rows |
| `reccmp-datacmp --all --verbose` | **16 variables, 0 issues** (16 `GLOBAL` variables; 310 module string literals are `STRING` markers) |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **5 tables, 100%**: `Entity` `0x1000f0d0`, `IDF` `0x1000f0fc`, `GAME_DATE` `0x1000f104`, `PLAYER` `0x1000f108`, `SHIP_EDITOR` `0x1000f12c` |
| `.text` | ref PE virtual size **`0xd29c`**, accepted/analysis **`0xd26a`**; analysis parity `.text 0xd26a bytes on both sides` (`build_debug_vc6.py --target TOOLS_SHIPEDITOR`) |
| `.rdata` | ref **`0xb99`**, accepted **`0xb99`** (analysis **`0xba9`** from the debug-directory shift) |
| `.data` | ref virtual **`0x393f8`**, ours **`0x391b8`**; the 16 remaining `GLOBAL` variables match by name (`datacmp` 0 issues), the 310 module string literals are direct literals catalogued as `STRING` markers, and the remainder is CRT/library data closure |
| `.reloc` | ref **`0x1148`**, ours **`0xfdc`** |
| toolchain | VS6 **SP3** (`C2` 12.00.8447, module objects `0x0b/8447` x6) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich **`LIB-DIFF`** (ref 8 entries / ours 7, ref-only `0x0c1c7b` product 12 build 7291 x2; count diffs `0x10000` 54/53, `0xa1fe8` 91/86, `0x131f62` 5/3; `0x0b/8447` x6 match on both) |
| target row | `tools/recon/targets.json`: minimal one-line cflags change from `[]` to `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` |
| structure audit | module range `0x10001000..0x10005170` (first module `FUNCTION` through the last module body before the first `LIBRARY` marker): no unexplained span starts in the range (all 52 spans start at `0x10005429` or above, CRT/library); `structure_only_strong: 0`; the only outside-IDA structure starts are two weak starts `0x10007f13`, `0x1000af28` (0 strong) |
| `blindspots` | 321 procedures, 321 annotated at start / 0 interior-only; documented-unannotated 0; blind 0 procedures / 0 bytes; `gap-unexplained: 2 (0 with non-padding bytes)`; Ghidra 222 procedures / 220 same-start / 101 IDA-only / 0 Ghidra-only; structure 1117 starts, 254 IDA starts reached, 256 confirmed, 2 outside-IDA (0 strong); span classes padding 3687B/28s, data 86B/3s, code 2024B/4s, unclassified 732B/17s (all outside module range) |
| catalogue | `ref_inventory --check-catalogue`: exit 0, no missing module body; annotation has **53 FUNCTION**, **268 LIBRARY**, **16 GLOBAL**, **310 STRING**, **5 VTABLE** markers; the check lists the module bodies inventory classified `unknown`/`library` for review, accepted as marked |

## Inventory and catalogue

`python tools\recon\ref_inventory.py --target TOOLS_SHIPEDITOR` reports **323**
bodies: **1 module**, **284 library**, **38 unknown**; export at `0x10003570`
is `?CreateEntity@@YAPAVEntity@@PAD@Z`. IDA/Ghidra dumps miss the module
vtables and most module-prefix bodies, so all 53 module bodies
(`0x10001000..0x10005020`) are catalogued as `FUNCTION`; the first `LIBRARY`
marker is at `0x10005170`, which ends the module code range. The four compiler
static-init helpers at `0x10003590/0x100035b0/0x100035c0/0x100035e0` are
catalogued without `SYMBOL` using the annotation names `$E4/$E2/$E9/$E7`
(the current report renders them as `$CRT_CPP_Initializer(1)`..`(4)`).

### Function map

| ref address | body | catalogue symbol | row |
|---|---|---|---:|
| 0x10001000 | folded Entity `ret 4` stub | `?f2@Entity@@UAEKK@Z` | 100 |
| 0x10001010 | folded Entity `Init` stub | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x10001020 | folded Entity `ret 8` stub | `?Realize@Entity@@UAEJKJ@Z` | 100 |
| 0x10001030 | folded Entity `ProcessMessage` stub | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x10001040 | `SetWidgetContext` | `?SetWidgetContext@@YIXPAVVAPI@@K@Z` | 100 |
| 0x10001050 | `CreateEditControl` | `?CreateEditControl@@YIHHMMMMPBDH@Z` | 100 |
| 0x10001170 | `CreateBackgroundControl` | `?CreateBackgroundControl@@YIHHMMMMH@Z` | 100 |
| 0x10001260 | `CreateSpinControl` | `?CreateSpinControl@@YIHPAKHHHHMMMMH@Z` | 100 |
| 0x10001380 | `CreateMenuControl` | `?CreateMenuControl@@YIHPAKHMMMMH@Z` | 100 |
| 0x10001470 | `CreateListControl` | `?CreateListControl@@YIHPAKHMMMMPBDH@Z` | 100 |
| 0x100015a0 | `IDF` ctor | `??0IDF@@QAE@XZ` | 100 |
| 0x100015f0 | `IDF` scalar deleting dtor | `??_GIDF@@UAEPAXI@Z` | 100 |
| 0x10001670 | `IDF` destructor body | `??1IDF@@UAE@XZ` | 100 |
| 0x100016e0 | `IDF::Open` | `?Open@IDF@@UAEHPBD@Z` | 100 |
| 0x100017b0 | `IDF::Close` | `?Close@IDF@@QAEXXZ` | 100 |
| 0x10001810 | `IDF::LoadIndex` | `?LoadIndex@IDF@@QAEHXZ` | 100 |
| 0x100018e0 | `IDF::LoadRecord` (32-entry cache) | `?LoadRecord@IDF@@QAEHH@Z` | 100 |
| 0x10001ac0 | `IDF::FindField` | `?FindField@IDF@@QAEPBDHPBD@Z` | 100 |
| 0x10001b30 | `GAME_DATE` ctor | `??0GAME_DATE@@QAE@XZ` | 100 |
| 0x10001bc0 | `GAME_DATE` scalar deleting dtor | `??_GGAME_DATE@@UAEPAXI@Z` | 100 |
| 0x10001be0 | `PLAYER` ctor | `??0PLAYER@@QAE@XZ` | 100 |
| 0x10001ca0 | `PLAYER` scalar deleting dtor | `??_EPLAYER@@UAEPAXI@Z` | 100 |
| 0x10001cd0 | `PLAYER::SetTables` | `?SetTables@PLAYER@@QAEXPAX0@Z` | 100 |
| 0x10001cf0 | `PLAYER::GetGoodsCount` | `?GetGoodsCount@PLAYER@@QAEHPBD@Z` | 100 |
| 0x10001d60 | `PLAYER::AddGoodsCount` | `?AddGoodsCount@PLAYER@@QAEHPBDH@Z` | 100 |
| 0x10001df0 | `WORLD_DATA` ctor | `??0WORLD_DATA@@QAE@XZ` | 100 |
| 0x10001e30 | `WORLD_DATA` dtor | `??1WORLD_DATA@@QAE@XZ` | 100 |
| 0x10001e40 | `WORLD_DATA::LoadShips` | `?LoadShips@WORLD_DATA@@QAEHXZ` | 100 |
| 0x100025a0 | `WORLD_DATA::LoadCannons` | `?LoadCannons@WORLD_DATA@@QAEHXZ` | 100 |
| 0x10002900 | `WORLD_DATA::LoadNations` | `?LoadNations@WORLD_DATA@@QAEHXZ` | 100 |
| 0x10002a80 | `WORLD_DATA::LoadOfficers` | `?LoadOfficers@WORLD_DATA@@QAEHXZ` | 100 |
| 0x10002e00 | `WORLD_DATA::LoadItems` | `?LoadItems@WORLD_DATA@@QAEHXZ` | 100 |
| 0x10002f70 | `WORLD_DATA::LoadSkills` | `?LoadSkills@WORLD_DATA@@QAEHXZ` | 100 |
| 0x100031b0 | `WORLD_DATA::LoadIslands` | `?LoadIslands@WORLD_DATA@@QAEHXZ` | 100 |
| 0x100034e0 | `WORLD_DATA::CheckAll` | `?CheckAll@WORLD_DATA@@QAEXXZ` | 100 |
| 0x10003570 | export `CreateEntity` | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10003590 | compiler static initializer | `$E4` (report `$CRT_CPP_Initializer(1)`) | 100 |
| 0x100035b0 | compiler atexit helper | `$E2` (report `$CRT_CPP_Initializer(2)`) | 100 |
| 0x100035c0 | compiler static initializer | `$E9` (report `$CRT_CPP_Initializer(3)`) | 100 |
| 0x100035e0 | compiler static initializer | `$E7` (report `$CRT_CPP_Initializer(4)`) | 100 |
| 0x10003600 | collapsed Entity scalar deleting dtor | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x10003620 | `SHIP_EDITOR::LoadNameTables` | `?LoadNameTables@SHIP_EDITOR@@QAEHXZ` | 100 |
| 0x10003760 | `SHIP_EDITOR::Init` | `?Init@SHIP_EDITOR@@UAEHPAX@Z` | 100 |
| 0x10003800 | `SHIP_EDITOR::LoadGoods` | `?LoadGoods@SHIP_EDITOR@@QAEXXZ` | 100 |
| 0x10003960 | `SHIP_EDITOR::Execute` | `?Execute@SHIP_EDITOR@@UAEJK@Z` | 100 |
| 0x10003a40 | `SHIP_EDITOR::ProcessMessage(unsigned long, unsigned long, unsigned long)` | `?ProcessMessage@SHIP_EDITOR@@UAEJKKK@Z` | 100 |
| 0x10003a80 | `SHIP_EDITOR::Realize` | `?Realize@SHIP_EDITOR@@UAEJKJ@Z` | 100 |
| 0x10003a90 | `SHIP_EDITOR::BuildUI` | `?BuildUI@SHIP_EDITOR@@QAEHXZ` | 100 |
| 0x10004260 | `SHIP_EDITOR::OnControlChanged` | `?OnControlChanged@SHIP_EDITOR@@QAEXKKK@Z` | 100 |
| 0x100046b0 | `SHIP_EDITOR::UpdateFromControls` | `?UpdateFromControls@SHIP_EDITOR@@QAEXXZ` | 100 |
| 0x10004ad0 | `SHIP_EDITOR::SaveShip` | `?SaveShip@SHIP_EDITOR@@QAEXXZ` | 100 |
| 0x10004c40 | `SHIP_EDITOR::LoadShip` | `?LoadShip@SHIP_EDITOR@@QAEXPBD@Z` | 100 |
| 0x10005020 | `SHIP_EDITOR::ProcessMessage(unsigned char *)` | `?ProcessMessage@SHIP_EDITOR@@UAEJPAE@Z` | 100 |

### Catalogue quirks

- The current catalogue uses the actual PDB/folded names:
  `0x100015f0 ??_GIDF@@UAEPAXI@Z`, `0x10001bc0 ??_GGAME_DATE@@UAEPAXI@Z`,
  `0x10001ca0 ??_EPLAYER@@UAEPAXI@Z`, `0x10003600 ??_GEntity@@UAEPAXI@Z`.
  Using the wrong `??_G`/`??_E` name for the ICF-folded bodies makes reccmp
  miss the row even though the address is right.
- `0x100053e0` is marked `__chkstk` (our PDB name for the reference
  `__alloca_probe`), `0x100057ad` is `_fopen`, and `0x1000578d` is `__fsopen`;
  those names make the `LoadGoods`/`SaveShip`/`LoadShip` call symbols compare
  equal.

- The helper names in the catalogue follow our PDB:
  `CreateEditControl` is `?CreateEditControl@@YIHHMMMMPBDH@Z` and
  `CreateBackgroundControl` is `?CreateBackgroundControl@@YIHHMMMMH@Z`.
  The reference DLL has no PDB names for these internal functions; the
  decorated names must match our compiled declarations so reccmp pairs the
  rows by symbol.

## Source and data layout

The module is split into six translation units matching the reference Rich
`0x0b/8447` module-object count: `a_data.cpp` (all static data in reference
address order), `b_idf.cpp` (`IDF`), `c_world.cpp`
(`WORLD_DATA` loaders), `d_state.cpp` (`GAME_DATE`/`PLAYER` and
BSS globals), `e_widgets.cpp` (widget-control helpers), and `f_main.cpp`
(export, `SHIP_EDITOR` methods and `ProcessMessage`). Headers are
`TOOLS_SHIPEDITOR.h` and the generated `TOOLS_SHIPEDITOR_strings.h`.

- `a_data.cpp` retains the non-string initialized module globals
  (`g_eventOwner = -1`, `g_months[12]` pointer table); the 310 module string
  literals are direct literals at use sites / in reference table order and are
  catalogued as `STRING` markers. BSS globals are `g_widgetApi`, `g_api`,
  `g_extraApi`, `g_world`, `g_shipEditorState`, `g_goods`, `g_items`,
  `g_emptyText1/2`.
- Key layouts in `TOOLS_SHIPEDITOR.h`:
  - `IDF` (0x222C0 bytes): header `+0x004/+0x008/+0x00C`,
    field count `+0x010`, 32 x 132-byte fields at `+0x014`, cache control at
    `+0x1094/+0x1098/+0x109C`, cache ids `+0x10A0`, 32 cached blocks at
    `+0x1120`, file handle `+0x221A0`, filename `+0x221AC`, offsets/keys at
    `+0x222B0/+0x222B4`, last field index `+0x222BC`.
  - `WORLD_DATA` (0x33888 bytes): embedded `IDF` at
    `+0x00000`, `m_ships[64]` (0xE0 stride) at `+0x222C0`, `m_shipCount` at
    `+0x25AC0`, `m_cannons[32]` at `+0x25B28`, `m_nations[5]` at
    `+0x270AC`, `m_islands[48]` at `+0x275EC`, `m_officers[16]` at
    `+0x2AB38`, `m_items[128]` at `+0x2BCBC`, `m_skills[32]` at `+0x31EC0`.
  - `PLAYER : Entity` (0xA60 bytes): `m_body` at `+0x178`
    (`m_1CC` player skill, 128 item counts at `+0x1D4`), skills block at
    `+0x4B0` (`m_4BC` soldier, `m_4C0` cannoneer, `m_4C4` sailor, derived
    floats `m_4C8/m_4CC/m_4D0`), state data at `+0x4D4` (profile/ship
    names, `m_518` hit points, `m_51C` hull, `m_524/m_528` crew bounds,
    `m_554` weapon type, 128 counts at `+0x560`, `m_7C0` class), and table
    pointers `m_A58` (goods names) / `m_A5C` (item names) at `+0xA58/+0xA5C`.
  - `GAME_DATE` (0x5C bytes): three 6-dword blocks at `+0x04/+0x1C/
    +0x34`, float 1.0 at `+0x4C`, `-1` at `+0x50`.
  - `SHIP_EDITOR : Entity` (0x28E18 bytes): API/context and widget handles
    at `+0x004..+0x0E8` (list, edit and 16 spin handles, menu), current ship
    name `m_currentShipName[0x100]` at `+0x0EC`, selected world ship at
    `+0x1EC`, `m_nationCount` at `+0x1F0`, `m_nations[16][0x40]` at
    `+0x1FC`, `m_goods[256]` (0x288 stride) at `+0x5FC`, `m_goodsCount` at
    `+0x28DFC`, and padding through `+0x28E17`.
  - `SHIP_EDITOR_MESSAGE_CURSOR` is the `dword * words` / `char * text`
    payload cursor used for the 0x38D/0x396 `MESSAGE` payload.
- `IDF::Open` uses a standard error-exit `goto fail` so the null
  handle and failed `ReadFile` share the reference's tail-merged return block.
  `GetGoodsCount`/`AddGoodsCount` match 100 with the reference `index`/`offset`
  loop split, direct `m_A58 + offset` expression, signed count fields and
  signed-range clamps. `UpdateFromControls` matches 100 with the reference
  x87 order `pow(1.5, skill + 21.7154) - 10000.0` (base/exponent order is
  significant; the reversed form changes the result and the FPU stack order).
  `LoadNameTables` caches `idf.m_recordCount` in a local before each loop;
  `SaveShip`/`LoadShip` use the reference `strcmpi != 0` and do/while lookup
  shapes.
- `PLAYER::GetGoodsCount`/`AddGoodsCount` preserve the reference dead
  empty-name guard `if (!(m_goodsNames[itemIndex])) return 0;`
  (`d_state.cpp:72,93`). Because `m_goodsNames[itemIndex]` decays to the row
  address, the test is always false and never checks the first byte of the
  name; the reference asm also tests the computed address
  (`ref/rea/ida/TOOLS_SHIPEDITOR/asm/10001CF0.asm` `0x10001d08..0x10001d12`
  `lea/add/test/jz`, and `10001D60.asm`). Both rows are 100%. This is an
  original reference-shape defect preserved verbatim (review B13-12; bug-log
  #310 covers only the wrong-array clamp in `AddGoodsCount`); source is
  unchanged because `ref` is the oracle.

### Closed after the first pass

- `GAME_DATE::GAME_DATE` closed 79.01 -> 100 by using the
  `GAME_DATE` source order: the six `m_1C` assignments interleaved in
  ascending index order `0,1,0,1,1,0`, `m_4C = 1.0f` before the day constants,
  `m_04[5]`/`m_50` at the end of the calendar block, and `m_54`/`m_58` last.
  This keeps the `memset` zero live in `eax` while `1`/`-1` use `ecx`, matching
  the reference store schedule and pop placement.
- `SHIP_EDITOR::ProcessMessage` closed 68.54 -> 100: the payload cursor is
  initialised with the union aggregate `{ &message->reserved }` and the first
  arm reads `*cursor.words++` then `*cursor.words` instead of indexing
  `cursor.words[1]` and doing `cursor.words += 1`. VC6 then keeps `message` in
  `eax`/`edx` and materialises the cursor in `edi` (`lea edi,[eax+0x10]`,
  reads `[edi]`/`[edi+4]`, `add edi,4`, later `add edi,8` for the list text and
  `add edi,0xc` in the delete arm), matching the reference instruction schedule.
- `SHIP_EDITOR::BuildUI` closed 96.10 -> 100: the IDF failure-path layout is
  exact via `static inline int LoadNationsInto(SHIP_EDITOR * self)` (two
  returns reproduce the duplicated destructor around `0x10003ac9..0x10003b6c`).
  The remaining ~19 `mov edx,<text|style>` / `push imm` scheduler swaps closed
  by restoring the reference declaration order
  `CreateEditControl(int id, float x, float y, float w, float h, const char * text, int flags)`
  and
  `CreateBackgroundControl(int id, float x, float y, float w, float h, int style)`
  with the matching call argument order in `BuildUI`. `__fastcall` still gives
  `id` to `ecx`, `text`/`style` to `edx`, and the float geometry to the same
  stack homes, so the callee bodies are unchanged and remain 100.00%; only the
  call-site IL/schedule and the two decorated names change.

## Residue

None. All 53 function rows and 5 vtables are 100.00%; remaining target
differences are CRT/link closure diagnostics outside acceptance. The final
`SHIP_EDITOR::BuildUI` closure is recorded under "Closed after the first pass":
the IDF failure-path layout came from the inline `LoadNationsInto` helper, and
the repeated call-setup swaps closed by restoring the reference parameter order
of `CreateEditControl`/`CreateBackgroundControl` (geometry before text/style).

## Parser boundary audit (2026-12-26)

The independent boundary audit (`docs/parser-boundary-audit-2026-12-26.md`; full per-project report `reports/reccmp/parser-boundary-audit-2026-12-26.md`) confirms **2** repaired function boundary/instruction-set row(s) in this target; all now match the independent oracle (`ok`, or adjudicated `eh_outside_limit` warning only).

- EH funclets: 2

Changed rows: `0x1000a93e` ___crtGetStringTypeA, `0x1000ceee` ___crtLCMapStringA.

Canonical `--nolib` and `_full` reports were regenerated after the parser boundary fix.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `b_idf.cpp`, `e_widgets.cpp`, `f_main.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Style-rule audit (TOOLS_SHIPEDITOR)

- Tree state: branch `main`, HEAD `ff3f1c47`; style-audit edits unstaged, index untouched.
- Scanner before (`%TEMP%\opencode\style-audit-before-m2.json`): candidate=22, likely_exempt=34, approved_exception=0 (r6 20, r8 2).
- Scanner after (`%TEMP%\opencode\style-audit-after-m2.json`): candidate=0, likely_exempt=35, approved_exception=0.
- Triaged: 22 fixed (r6 20, r8 2), 0 retained candidate exceptions.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1 raw pointer | 0 | 0 | - | - |
| 2 dummy/volatile | 0 | 0 | - | - |
| 3 cast chains | 0 | 0 | - | - |
| 4 asm/intrinsics | 0 | 0 | - | - |
| 5 goto | 0 | 0 | - | - |
| 6 names | 20 | 20 | fixed 20: `w`/`h` -> `width`/`height` in the five `Create*Control` declarations and definitions, body coalescing updated; `x`/`y` origin coordinates remain documented `likely_exempt` | `TOOLS_SHIPEDITOR.h:118-124`; `e_widgets.cpp:10,41,69-70,100,128,20,24,51,55,80,84,110,114,139,143` (final); all 53 rows stay 100.00% |
| 7 byte-walking | 0 | 0 | - | - |
| 8 magic/capacity | 2 | 2 | fixed 2: `SHIP_EDITOR_GOOD::m_name[0x27C]` -> `SHIPEDITOR_GOOD_NAME_CAPACITY 636` (decimal, 0x288 struct stride preserved); `m_padD8[0x0C]` -> `m_pad_D8[0x0C]` layout placeholder (12-byte padding before `m_menu`, scanner `likely_exempt` `layout_placeholder_array`, reference layout preserved) | `TOOLS_SHIPEDITOR.h:24-25,51,95,104`; `notes/tools_shipeditor.md` layout notes |

- Retained exceptions: none.
- New constants: `SHIPEDITOR_GOOD_NAME_CAPACITY 636` (`TOOLS_SHIPEDITOR.h:25`, decimal).
- Renames: `Create*Control` parameters `w`/`h` -> `width`/`height`; layout padding field `m_padD8` -> `m_pad_D8`.
- Original-engine bug references: existing #310-#313 and review entries #457-#461 preserved; no new original-engine bug identified by this style-only batch. GOG patches: none.
- Cross-module checks: `TOOLS_SHIPEDITOR.h`/`TOOLS_SHIPEDITOR_strings.h` are included only by TOOLS_SHIPEDITOR sources; only TOOLS_SHIPEDITOR rebuilt.
- Mandatory checks:
  - `build.ps1 -Target TOOLS_SHIPEDITOR`: accepted+analysis OK (`pwsh 7`).
  - `build_debug_vc6.py --target TOOLS_SHIPEDITOR --skip-build`: `.text 0xd26a` on both sides.
  - reccmp --nolib: 53/53 implemented, Accuracy/Progress 100.00%, all report rows equal baseline (0 matching/diff/recomp differences).
  - datacmp: 16 variables, 0 issues; verexp: empty; reccmp-vtable: 5/5 100%; annotations lint: clean; git diff --check: clean; pytest: 177 passed; EOL: C/C++ CRLF, notes LF.
- Open questions/residues: none.

## Original bug fixes (2027-01-02)

- #310: Clamp `m_ship.m_goods[itemIndex]` instead of `m_profile.m_items[itemIndex]` after adding goods count.
- #311: Bounded edit-text copy into m_shipName/model, bounded path formatting in SaveShip/LoadShip, and bounded m_currentShipName copy; overlong paths abort save/load instead of overflowing.
- #312: ReadShip blocks via zero-filling ReadFileBlock helper and check fread results; short stock/truncated files leave deterministic zeroed tail without stale data.
- #457: Apply the same IDF handle/offset lifecycle, filename, negative-index, cache m_currentRecord and FindField load fixes as TOOLS_TACTIC IDF.
- #458: Cap goods/items table loops at PLAYER_GOODS_CAPACITY and bounded-copy names into 32-byte rows.
- #459: Check FindField results for filename/type/weight before formatting/scanf; default missing numeric fields and bound icon paths.
- #460: Range-check shipTypeSpin value against g_world.m_shipCount and initialize textBuffer so out-of-range weapon indices send a defined empty string; guard world ship indexing in UpdateFromControls.
- #461: Bound ProcessMessage list-activate path formatting; skip DeleteFileA when the formatted path would truncate.
- `WORLD_DATA` loaders bounded, records zeroed, fractional `firerange` and full `map_cell` parsed (#62/#65/#313/#345).
