# RANSACK.dll — reconstruction notes (pass 4)

## Target / build configuration

- Target `RANSACK`, DLL, reference `ref/MODULES/RANSACK.dll`.
- Toolchain: `SD1_TC=rtm` (reference module objects carry `0x0b/8168`; RTM `c1/c2`).
- `tools/recon/targets.json` RANSACK cflags (unchanged from pass 2):
  `["/Od","/Og","/Oi","/Ot","/Oy","/Ob2","/Gs","/Ow"]`.
  This keeps reference's non-COMDAT distinct bodies and uses `/Ob2` inline
  policy as in the reference. No `/Gy`, `/GF`.
- Source split for matching reference call/inline shape:
  - `c_control.cpp`: `RansackControl::RansackControl` and `RansackGetCursor`.
  - `b_fill.cpp`: `RansackFillRect` (out-of-line from `RansackLoadLayoutRect`).
  - `e_editbox.cpp`: `RansackEditBox` methods (out-of-line from
    `Ransack2D::CreateEditBox`).
  - `k_select.cpp`: `RansackTransfer::SelectItem` (out-of-line from
    `RansackTransferListNotify` and `Input`).
  - `c_widget.cpp`: `Ransack2D::~Ransack2D` shares the TU with
    `RansackControl::~RansackControl` so the trivial control destructor is
    inlined exactly as in the reference.
  - `i_entity.cpp`: defines `RansackFindShipIndex` in the same TU as
    `RansackEntity::Execute`, so VC6 `/Ob2` inlines both ship scans into
    `Execute`; other TUs keep out-of-line calls to the helper.

## Measured state (final analysis build, `SD1_TC=rtm`)

Commands run from repository root:

```powershell
$env:SD1_TC='rtm'
.\tools\recon\build.ps1 -Target RANSACK
.\.venv-reccmp\Scripts\python.exe tools\reccmp\build_debug_vc6.py --target RANSACK
.\.venv-reccmp\Scripts\reccmp-reccmp.exe --target RANSACK --nolib `
    --json reports\reccmp\RANSACK.json --html reports\reccmp\RANSACK.html
.\.venv-reccmp\Scripts\reccmp-datacmp.exe --target RANSACK --all --verbose
.\.venv-reccmp\Scripts\reccmp-verexp.exe --target RANSACK
.\.venv-reccmp\Scripts\reccmp-vtable.exe --target RANSACK
python tools\reccmp\annotations_lint.py --strict
python tools\recon\blindspots.py --module RANSACK
python tools\recon\structure_audit.py --module RANSACK
.\.venv-reccmp\Scripts\python.exe tools\reccmp\update_html.py RANSACK
```

Results:

| Check | Result |
|---|---|
| `build_debug_vc6.py` `.text` parity | `0x1553a bytes on both sides` |
| reccmp Accuracy | **99.873787%** (reported 99.87%) |
| reccmp Progress | **99.873787%** (reported 99.87%) |
| reccmp Implemented | **100.00% (196 / 196)** |
| `function_count` | 196 (195 FUNCTION markers + automatically paired DLL entry point) |
| perfect function rows | 194 of 196 |
| vtables | 10/10, **100% match** (`IDF`, `RansackWindow`, `Entity`, `RansackEntity`, `RansackShipExchange`, `RansackTransfer`, `RansackControl`, `RansackButton`, `RansackTextPanel`, `RansackEditBox`) |
| datacmp | **102 variables, 0 issues** (annotation has 102 `GLOBAL` + 609 `STRING` markers; 609 module string globals converted to direct literals / STRING markers; `g_strMain` stays a GLOBAL for the `g_strLeft` array-end compare and `g_strJonhGorynuch` stays a mutable buffer) |
| verexp | empty (no export mismatches; `nolib ok`, `full ok`) |
| annotation lint `--strict` | clean |
| blindspots | inventory 378, annotated 371 at start + 1 interior, documented-unannotated 6, **blind 0 procedures / 0 bytes**, **gap-unexplained 0**, Ghidra 300 same_start / 0 Ghidra-only |
| structure audit | **0 strong** structure-only starts; module range has only alignment padding plus two 1-byte trailing table bytes documented below |

The reference folds the empty-body group (`RansackPath::~RansackPath`,
`RANSACK_UI_MANAGER::~RANSACK_UI_MANAGER`, `RansackEditBox::Update`,
`RansackNoopCallback`) into `nullsub_1` at `0x1000a7a0`; `file_cflags` compiles
`d_path.cpp`, `e_2d.cpp`, `e_editbox.cpp` and `k_trans.cpp` with `/Gy` to
reproduce that COMDAT-NODUPLICATES fold without folding unrelated bodies. The
catalogue uses the resulting PDB survivors (`0x10001680` `?Noop@...`,
`0x10002180` `?Realize@Entity@@UAEJKJ@Z`, `0x1000a7a0`
`??1RansackPath@@QAE@XZ`). `RansackEntity::~RansackEntity` now closes at
**100.00%** because `RansackPath` has a declared out-of-line destructor, matching
the reference delete-expression call to the folded empty body.

Build warnings: `g_uifw.cpp(34/47) C4700 local 'centerX'/'centerY' used
uninitialized` (the reference function also has the uninitialized fallback;
kept to match and documented), `f_font.cpp(370) C4806` (mirrors reference's
`((flags2 & 1) == 0) | 4` DrawText flag expression), `f_font.cpp(400) C4715`
(`RansackDrawText` intentionally falls off the end on failure paths like the
reference), `d_path.cpp(213) C4715` (`RansackPath::ResolveApp` returns 0 only
on the early no-token path and leaves EAX from the inlined tail `strcpy` on the
normal path, matching the reference epilogue), and `k_select.cpp(17) C4715`
(`RansackTransfer::SelectItem` has an early return of `m_selectionLocked` and
the unlocked path falls through to the `SetText` call result, matching the
reference's single epilogue). `RansackWindowEditNotify` has no explicit return
and is wrapped in `#pragma warning(push/disable 4716/pop)` so VC6 reproduces the
reference EAX-leftover epilogue while keeping its `int` decorated symbol; the
pragma changes no codegen. None is an error or a functional divergence.

## Pass 3 changes (rebuilt source shapes and cleanup)

- `RansackTextPanel::Setup`: reordered field assignments to the reference
  store order and removed the redundant `m_measuredHeight = 0` before
  `RansackMeasureText` (the call writes it). **100%** (pass 2: 80.81%).
- `RansackTransfer::SelectItem`: kept the item index in `m_selectedIndex`,
  formed the item pointer from `m_items[m_selectedIndex]` across `RenderList`,
  and used the indexed item for the description string. **100%** (pass 2:
  21.98%).
- `RansackPath::RansackPath`: removed the stale `word_10019B10` data marker so
  the `"\\"` string literal pairs with the reference string constant. **100%**
  (pass 2: 98.86%).
- `RansackTransfer::Render`: removed the unnecessary local `fontSize` to free
  EBP. **61.59%** (pass 2: 35.47%).
- `RansackTransfer::Show`: inlined the global/overlay accesses and removed the
  extra local aliases. **97.40%** (pass 2: 60.94%).
- `RansackTransfer::UpdateRow`: removed the `panel` local alias and accesses
  `m_editShipTovars` directly. **60.14%** (pass 2: 41.01%).
- `RansackShipExchangeButtonNotify`: changed to a `void` callback, reordered
  the switch cases, and fixed the `RANSACK_GAME_SHIP` layout field (`unk_1C4`)
  used by ship exchange stats. **51.40%** (pass 2: 21.21%).
- `RansackShipExchange::SwapShips`: inlined the globals and reference order.
  **66.54%** (pass 2: 35.03%).
- `RansackWindow::Input`: structured switch rewrite with direct slot accesses.
  **85.07%** (pass 2: 60.87%).
- `RansackTransfer::MouseMove`: reference-shaped enabled-state conditionals;
  **100%** (pass 2: 67.33%).
- `RansackTransfer::Update` / `AdjustItem` / `RenderList`: restored the best
  source shapes after operand-order experiments; **82.82%** / **78.02%** /
  **52.76%** (pass 2: 46.62% / 68.64% / 52.76%).
- `RansackSplitToken`: rewrote the token scan with the reference `strlen` /
  remaining-count loop, `while (remaining--)` and ternary result selection;
  **100%** (pass 3: 76.00%, pass 2: 45.36%).
- `RansackFindToken`: replaced every `goto`/`LABEL_*` with structured loops
  while keeping the reference match behaviour; **50.00%** (pass 2: 42.21%).
- `RansackEditBox::UpdateScrollBar`: restored single-precision float
  arithmetic (`height`, `range`, `page`, scroll range), matching the reference
  x87 dword operations. **82.93%** (pass 2: 73.05%).
- `RansackCreateTextBox`: corrected `offset` and position arithmetic from
  double to float, matching the reference dword x87 sequence. The row later
  closed to **99.50%** (see the final section).
- `RANSACK_GAME_SHIP` gained the missing `unk_1C4` field, fixing the 4-byte
  shift for `m_stats`, `m_block7C4`, `m_block7EC`, `m_1C8`, and `m_prizeShip`;
  this fixed `RansackShipExchange::Show` and improved swap/notify code.
- Added an inline `RansackWindowBase()` constructor and removed duplicate
  base-field initialization from derived constructors; this fixed the derived
  vtable-store placement.
- Return types corrected to `void` where the reference leaves no return
  materialization and callers ignore/do not use a valid result: `RansackBlit*`,
  `RansackReadFile`, `RansackPath::ResolveKey`, `RansackLoadLayoutRect`,
  `RansackShipExchangeButtonNotify`, `RansackWindowBase/Window/ShipExchange/
  Transfer::Show`, `SetActive` virtuals, `RansackButton::SetState/
  SetEnabledState`, various `RansackEditBox` scroll methods,
  `RansackTextPanel::SetText(char *)`, `RansackTextPanel::SetText(int)`,
  `RansackWindow::OpenDialog`, `RansackTransfer::AdjustItem`, and
  `RansackTransferButtonNotify`. Catalogue symbol names were updated to the
  resulting PDB decorated names.
- `RansackTextPanel::SetText(char *)` / `SetText(int)` are now **100%**: both
  are `void` overloads with no explicit return materialization in the
  reference. `OpenDialog` and `AdjustItem` are also `void`; `SelectItem` keeps
  its `int` early return and falls through after the `SetText(char *)` call
  (C4715 warning, matching the reference epilogue).
- Uses the shared `COMMON_H` `SOUND_API` / `VAPI` / `SERVICE` interfaces and
  the `VAPI_SEND_MESSAGE_OF` / `VAPI_SEND_COMMAND_OF` dispatch macros; the
  former module-local interface views and event cast helper are gone. Vtable
  rows stayed 100%. Touched C-style pointer casts were converted to
  `reinterpret_cast` where appropriate.
- Fixed annotation global array declarations (removed whitespace before `[]`)
  so reccmp resolves the reference global offsets correctly; datacmp now sees
  712 variables with 0 issues.
- Additional rows brought to **100.00%** in pass 3:
  `RansackWindow::OpenDialog`, `RansackCreateImage`, `RansackFileExists`,
  `RansackLoadLayoutRect`, `RansackSyncLayoutRect`,
  `RansackShipExchangeSwapCallback`, `RansackScaleRect`,
  `RansackFindShipIndex`, `RansackWorld::FindShip`, `RansackWorld::LoadSkills`,
  `RansackWorld::LoadIslands`, `RansackBlit/BlitImage/BlitRect/
  BlitRectOffset/BlitScaled/BlitRects`, `RansackReadFile`,
  `RansackTextPanel::Process`, `RansackPath::ResolveKey`, `Ransack2D::Reset`,
  `Ransack2D::SetModal`, `RansackShipExchange::Input`,
  `RansackShipExchange::Show`, `RansackShipExchange::UpdateShipDisplay`,
  `RansackWindow::~RansackWindow`, `RansackTransfer::~RansackTransfer`,
  `RansackWindow/RansackShipExchange/RansackTransfer` constructors,
  `RansackTextPanel::Setup`, `RansackTransfer::MouseMove`.
  `Ransack2D::CreateEditBox` and `Ransack2D::CreateTextPanel` close at
  100.00% by registering the widget through the reference
  `m_widgets[m_widgetCount++]` expression.
  `RansackEditBox::Setup` (94.29) remained near 100. `RansackTransfer::Show`
  later closed at 100.00% by restoring its local `IDF` object, matching the
  first-loop `itemCount` guard and loop operand/cast order, and naming the
  reference stack-probe library row `__chkstk` (our PDB name).
- Style: no `LABEL_*` names remain in module source; `RansackFindToken`
  (`d_path.cpp`) keeps the reference search `goto fail`/`goto found` and the
  dead-path `spilledLength` local, and `FindMarker` uses the same
  `fail`/`found` search idiom. These are not yet listed in
  `docs/style-rules-audit.md` §8.18 (open style-audit item, B07-F10). Legacy
  callback slots still take `int` function addresses as in surrounding module
  code.

## Inventory classification note

`ref_inventory.py` currently reports **374 bodies** as `module=1, library=347,
unknown=26` because the exported `CreateEntity` vtable `0x10017164` lies
inside IDA's merged vtable range at `0x10017140`; only `CreateEntity` gets the
`module` class (four switch-table pseudo-bodies are filtered by the current
inventory rules). The real module code range is:
- `0x10001000 .. 0x1000f180`: 196 inventory bodies (all game code; the first
  CRT body is `??3@YAXPAX@Z` at `0x1000f180`).
- `0x1000f180 ..`: 178 CRT/library procedures (all marked `LIBRARY` in the
  catalogue with their reference names; the DLL entry point `0x1000f9bd` is
  deliberately left as an automatic reccmp pair and documented in the
  catalogue as `UNCOVERED`).
All 196 module-range inventory bodies are either marked `FUNCTION` or
documented as non-bodies below.

## Non-body / artefact addresses in the module range

| Address | Evidence |
|---|---|
| `0x10001ba1` | 3-byte NOP/alignment padding (`8d 49 00`) after `RansackWindow::Input`; followed by its jump table. |
| `0x10001ba4..0x10001bb7` | 20-byte jump table (5 dwords: `0x10001b49, 0x10001a50, 0x10001a83, 0x10001acf, 0x10001b7c`) for `RansackWindow::Input` (`0x10001a10`). |
| `0x10001bb7` | 1-byte `0x00` trailing high byte of the fifth jump-table pointer (`0x10001b7c`); structure audit calls this 1-byte span `unclassified` only because it cannot begin an instruction. It is table data. |
| `0x10001bb8` | 40-byte switch case map for `RansackWindow::Input`; IDA split it as `sub_10001BB8`, not a game body. |
| `0x10009d8b` | alignment gap before `RansackTransfer::Input` switch table; `0x10009d8c` table. |
| `0x10009da4` | switch case-map bytes for `RansackTransfer::Input` (`0x10009c20`). |
| `0x1000adf0` | jump table for `RansackButton::Process` (`0x1000abb0`). |
| `0x1000ae04` | switch case-map block for `RansackButton::Process`; IDA split as `sub_1000AE04`. |
| `0x1000b80d` | 3-byte alignment `8d 49 00` before `RansackTextPanel::HandleKey` pointer table. |
| `0x1000b810..0x1000b82b` | 7-dword pointer table for `RansackTextPanel::HandleKey` (`0x1000b640`); `0x1000b82b` is the trailing `0x10` high byte of pointer `0x100010b7fd`, hence the second 1-byte `unclassified` audit span; table data, not code. |
| `0x1000b82c` | case-map bytes for `RansackTextPanel::HandleKey`. |
| `0x1000b866` | interior IDA split (`sub_1000B866`); the real `RansackTextPanel::OnEvent` starts at `0x1000b860` (marked `FUNCTION` at that start; 9 bytes before the IDA body). |
| `0x10002fa2` | tail `return 1` epilogue of `RansackEntity::f5` (`0x10002f80`, reference `jz` target). |
| `0x10001043`, `0x100016cd`, `0x100022eb`, `0x1000460f`, `0x1000815b`, `0x1000a90c`, `0x1000f54f` | `0x90` alignment padding immediately before the next procedure (`0x10001050`, `0x100016d0`, `0x100022f0`, `0x10004610`, `0x10008160`, `0x1000a910`, `0x1000f550`). |

`structure_audit.py --module RANSACK` reports:
- module-range spans: `0x10001ba1` (3 bytes, padding), `0x10001bb7` (1 byte,
  unclassified table high byte), `0x1000a39d` (3 bytes, padding),
  `0x1000b80d` (3 bytes, padding), `0x1000b82b` (1 byte, unclassified table
  high byte).
- `structure_only_strong: []`; weak/outside-IDA candidates are only the four
  switch-table starts plus two CRT-region starts (`0x100116fe`, `0x100142eb`),
  none strong.
- Whole-binary residue (`unexplained_bytes 3044`, `unclassified 40B/9s`) is
  almost entirely CRT fallthrough/padding spans after the module range; the
  single `code` span is `0x10015835` in the CRT/library region, not module code.

## Remaining residues (current report)

All 196 reccmp rows are implemented and paired; `Implemented` is 196/196.
The remaining Accuracy gap is instruction-level codegen in function bodies.
194 rows are exact 100.00%; the remaining 2 rows below 100% raw matching are
listed below (sorted worst first). No row is missing a body; checked differences
are register allocation, stack-frame/temporary layout, block layout, or
instruction scheduling. Remaining causes:

- `RansackPath::ResolveApp` 83.60% (83.5955%): token expansion and recursive
  app substitution match the reference inline split, expansion loop, tail copy
  and both `@` markers; only the VC6 copy-equivalence/register-coloring residue
  remains (reference keeps `this` in `ebx` and spills `next`/`segment`; our
  build propagates `segment = next`, spills `this` and keeps `next` in `ebx`).
- `RansackBlitBackground` 91.67%: verified source-shape/register residue.

<details>
<summary>All 2 rows below 100% matching (current report)</summary>

| Matching | Address | Function |
|---:|---|---|
| 83.60% | 0x1000bdb0 | RansackPath::ResolveApp |
| 91.67% | 0x1000e160 | RansackBlitBackground |
</details>

## `RansackLoadImageVariant` exact match (2026-12-25)

- Functional identity checked against REA IDA disassembly `0x1000e250`
  (147 bytes): the function strips the `g_assetDelimiter` suffix from `name`
  into `base` (guarding `name`, `base` and `&g_assetDelimiter`), formats
  `"%s%s"` with `base` and `suffix` via `sprintf`, then returns
  `RansackLoadImage(buffer, prefix)`.
- Source-shape fix that closed the row: replaced the hand-rolled copy loop
  with `RansackSplitToken(name, base, &g_assetDelimiter);`, which VC6 inlines
  into the reference guard and copy-loop sequence (`bl` delimiter, `edi+esi`
  offset copy); removed the non-reference `else base[0] = 0` fallback and the
  redundant local delimiter, so the failed-guard path falls straight through
  to `sprintf` as in the reference.
- `RansackLoadImageVariant` is now **100.00%** and drops out of the method
  queue; `.text` parity `0x1562a bytes on both sides`.
- Naming recheck: decorated symbol `?RansackLoadImageVariant@@YIHPBD00@Z`
  confirms `int __fastcall RansackLoadImageVariant(const char *,
  const char *, const char *)`; no reference RANSACK DLL string mentions
  `RansackLoadImageVariant`, `suffix` or `prefix`, so the semantic parameter
  names are retained.

## RansackShipExchange::SwapShips closure (2026-12-26)

REA IDA at `0x10007800` (957 bytes), with the Ghidra pseudocode cross-check, and
the reconstructed source are functionally identical and now match
instruction-for-instruction at **100.00%**: compute the transferable
crew counts (own count capped to the target's maximum crew, overflow added to
the target's count), swap `m_shipExtras`, `m_ship`, the profile node handles
(with `GetEntity(oldTargetId)` retained as `targetObject`), and `m_rig`; fix up
both ships' component chains with two `BuildChainList` passes (own components
set `m_owner = g_ownShip`, then target components set `m_owner = g_targetShip`);
send the `0x7EB`/`0x7EC` navigator and ammo messages; restore both `m_crewCur`
values, update `g_ownShipIndex`/`g_targetShipIndex`, send the two
`camera_follow` messages (`0x7EA`, the second with the current object's model
id), the `0x669` node messages, and the `0x06`/`0x0E` squad-control message;
compute `6 - (rank - 1) / 2`, clamp to at least 1, subtract the own ship class,
store the block level and clamp it to zero, mark `m_refresh = 1` and return the
result. The missing second (target ship) chain fixup and the ordering of the
camera messages after the crew/index updates were corrected; the row closed at
**100.00%**.

Source-shape details that match the reference instruction stream:

- The first chain check uses the Yoda comparison `if (ids && 0 < count)`, which
  makes VC6 compare the count directly in memory (`cmp [esp+0x10], edi; jle`)
  instead of loading it into ECX first.
- Local node temporaries (`ownNode`, `targetNode`, `cameraNode`,
  `currentObjectNode`, `ownShipNode`, `targetShipNode`) reproduce the reference
  register/stack shape for the second chain pass, the camera messages, and the
  two `0x669` messages.

The remaining first-block and second-`GetEntity` register-role residue closed
through source shape, without changing flags or adding any artificial code.
The working node swap keeps both old node handles in locals, with the own-node
store first:

```cpp
int oldOwnNode = static_cast<PLAYER *>(g_ownShip)->m_profile.m_nodeHandle;
int oldTargetNode = static_cast<PLAYER *>(g_targetShip)->m_profile.m_nodeHandle;
static_cast<PLAYER *>(g_ownShip)->m_profile.m_nodeHandle = oldTargetNode;
static_cast<PLAYER *>(g_targetShip)->m_profile.m_nodeHandle = oldOwnNode;

int oldTargetId = static_cast<PLAYER *>(g_ownShip)->m_profile.m_nodeHandle;
SHIP *targetObject = reinterpret_cast<SHIP *>(m_host->GetEntity(oldTargetId));
int oldOwnId = static_cast<PLAYER *>(g_targetShip)->m_profile.m_nodeHandle;
m_host->GetEntity(oldOwnId);
```

This shape makes VC6 assign `g_targetShip`/`g_ownShip` to EDX/EAX in the first
block (matching the reference), emit `mov eax, esi; push eax` for the first
`GetEntity` argument, and schedule the second `GetEntity` target-pointer reload
into EDX before the prior call result is spilled. The resulting body is
instruction-identical across the whole 957-byte function, including the
`0x350` frame and all control flow.

Naming recheck: the canonical decorated symbol
`?SwapShips@RansackShipExchange@@QAEHXZ` confirms `int __thiscall ()`. No
reference DLL string contains `SwapShips` or its local names, so the semantic
local names are retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK --skip-build`
reports `.text 0x1551a bytes on both sides`; reccmp reports
`RansackShipExchange::SwapShips (0x10007800) is 100.00% similar to the original`,
Accuracy **99.74%**, Progress **99.74%**, Implemented **196 / 196**, perfect
rows 191 of 196, datacmp 711 variables / 0 issues, vtables 10/10 100%, verexp
empty.

## RansackTransferEditNotify functional identity and naming recheck (2026-12-22)

REA IDA at `0x1000A3D0` (336 bytes) and the reconstructed source are functionally
identical: mark `transfer->m_redraw = 1`, blit the panel rect from the
background, measure the `"ABCD"` line height, compute the vertically centred
offset, and draw each visible line from `m_topLine` through
`m_topLine + m_visibleLines` with `strncpy`/termination and the `"%s"` format.
The loop returns the `yOffset` value only when the initial visible-range test
fails; after any iteration it returns `m_topLine + m_visibleLines`. The row is
now **100.00%** (was 87.04%).

The remaining differences were source-shape details:

- `lineHeight` is left uninitialized before `RansackMeasureText`; the call
  writes through `outHeight`, and the reference has no zero store.
- The `yOffset` subtraction reloads `panel->m_rect.top` directly instead of
  using the `top` local; `top` stays spilled at `[esp+0x18]` for the per-line
  `y` coordinate, matching the reference frame slots (`lineHeight` at
  `[esp+0x14]`, `yOffset` at `[esp+0x10]`).
- A local `RansackTextPanel *panel = edit;` alias (the same shape as
  `RansackShipExchangeEditNotify`) makes the loop-tail sum load `m_topLine`
  into EAX and `m_visibleLines` into EDX, as in the reference; without the
  alias the compiler emitted the two loads swapped and the row stayed at
  98.15%.

Naming recheck: the canonical decorated symbol
`?RansackTransferEditNotify@@YIHPAVRansackTextPanel@@PAVRansackTransfer@@@Z`
confirms `int __fastcall (RansackTextPanel *, RansackTransfer *)`. No
reference DLL string contains `RansackTransferEditNotify` or its parameter
names, so the parameter names are semantic; the first parameter is named
`edit` to match the local alias and sibling callback naming.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK` reports
`.text 0x1563a bytes on both sides`; reccmp reports
`RansackTransferEditNotify (0x1000a3d0) is 100.00% similar to the original`,
Accuracy **88.89%**, Progress **88.89%**, Implemented **196 / 196**.

## RansackWindowEditNotify closure and naming recheck (2026-12-24)

REA IDA at `0x10002010` (330 bytes) and the reconstructed source are
functionally identical: mark `win->m_redraw = 1`, blit the edit panel rect from
the window background, measure the `"ABCD"` line height, compute the vertically
centred offset, and draw each visible line from `m_topLine` through
`m_topLine + m_visibleLines` with `strncpy`/termination and the `"%s"` format.
EAX is left untouched at the shared epilogue: the initial visible-range skip
returns `yOffset`, and the loop path returns `m_topLine + m_visibleLines` from
the loop-condition add. The row is now **100.00%** (was 98.10%).

The last diff was the `yOffset` register/schedule tie: the reference loads
`edit->m_rect.top` into EDX before `imul eax,[esi+0x1980]`; our result-local or
early-`return yOffset` shapes made c2 load it into EAX after the subtract. The
reference codegen matches the `TOWN.dll` sibling `TWN_WindowEditNotify` body
shape exactly: uninitialized `lineHeight`, direct `edit->m_rect.top` reload, and
a `for` loop with no explicit return. Because the canonical symbol returns
`int`, the function body is wrapped in `#pragma warning(push/disable 4716/pop)`
to suppress VC6's error for the missing return without changing codegen; all
instructions now match.

Naming recheck: the canonical decorated symbol
`?RansackWindowEditNotify@@YIHPAVRansackTextPanel@@PAVRansackWindow@@@Z`
confirms `int __fastcall (RansackTextPanel *, RansackWindow *)`. No reference
DLL string contains `RansackWindowEditNotify` or its parameter names; `edit`
and `win` are semantic names matching the sibling callbacks.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK` reports
`.text 0x1560a bytes on both sides`; reccmp reports
`RansackWindowEditNotify (0x10002010) is 100.00% similar to the original`,
Accuracy **92.42%**, Progress **92.42%**, Implemented **196 / 196**, 158 perfect
function rows, datacmp 710 variables / 0 issues, vtables 10/10 100%, verexp
empty.

## RansackCreateButton functional identity and naming recheck (2026-12-22)

REA IDA at `0x10003E40` (1999 bytes) and the reconstructed source are
functionally identical: reject a null slot, save `caption2` when bit `0x80000`
is set, clear the 0x1D0-byte descriptor, load the layout from the path table,
and parse `font`, `file` (four `-nor`/`-hi`/`-down`/`-dis` TGA surfaces),
`type`, `txt1`, `txt`, `dx`, `dy`, `run`, and the four `rgb*` colours;
measure the caption, add the icon padding, create/blit the four state
surfaces, draw caption and type icon, create the `Ransack2D` button, copy
the four surfaces/colours into its state, and clear the font average.

The row reached 100.00% (was 85.47%) by restoring the reference source shape:

- `RansackButtonSuffixes` is defined in `0_globals.cpp` immediately before
  `g_requestedScreen`, so the end-of-array pointer matches the reference
  `g_requestedScreen` symbol; comparing the two pointers as signed integers
  reproduces the reference `jl`.
- `colors` reserves five `COLORREF` entries, matching the 20-byte reference
  stack slot (and the 0x480 frame); only states 0..3 are initialised/used.
- The style mask is applied to the parameter (`style &= 0xFFF7FFFF`) rather
  than a local `styleFlags`, and `dx`/`dy` scale as `dxValue * float` without
  a double cast, reproducing the reference `fild`/`fmul st(1)` sequence.
- The caption branch is `strlen(caption) > 1` (reference `cmp ecx,1; jbe`),
  `rect.top` is stored before `rect.left`, and the layout-rect update starts with
  `rect.bottom = rect.bottom + 1` before copying `localRect` and finishing with
  `localRect.bottom = rect.bottom`.
- The four-state surface loop uses indexed `formatDesc->surfaces[buttonSurfaceIndex]` /
  `colors[buttonSurfaceIndex]` for `buttonSurfaceIndex = 0..3`; the image-suffix loop increments
  `surfaceSlot` before advancing `suffix`, matching the reference pointer
  register and loop order.

Naming recheck: the canonical decorated symbol
`?RansackCreateButton@@YIHPBD0HHHHHHPAXPAVRansack2D@@@Z` confirms
`int __fastcall (const char *, const char *, int, int, int, int, int, int, void *, Ransack2D *)`.
No reference DLL string contains `RansackCreateButton` or its parameter names;
the semantic names are retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK` reports
`.text 0x1563a bytes on both sides`; reccmp reports
`RansackCreateButton (0x10003e40) is 100.00% similar to the original`,
Accuracy **89.02%**, Progress **89.02%**, Implemented **196 / 196**, datacmp
0 issues.

## RANSACK_UI_MANAGER::UiMouseMove functional identity and naming recheck (2026-12-22)

REA IDA at `0x1000EDD0` (202 bytes) and the reconstructed source are
functionally identical: return 1 when the widget count is non-positive; read
the cursor (`RansackGetCursor`); scan widgets for the first whose offset
screen rect contains the cursor or whose `m_modal` is set; use `-1` when the
scan exhausts the list; override the hit with `active` when non-negative or
`pressed` when non-negative; forward `delta` to the selected widget's
`MouseMove` virtual slot (`+0x14`) and return 1. The row is now **100.00%**
(was 85.00%).

The remaining differences were source-shape details:

- The scan loop is the reference pretest/bottom-test shape: `target` starts at
  0, a `for (;;)` body first checks `target >= this->count` and sets
  `target = -1` then breaks on exhaustion, and the hit path breaks without that
  store. This removes the extra post-loop `cmp edi,[ebx+44]; jl` check and
  makes the compiler place the `ebp/esi/edi` saves together after the early
  `count <= 0` return and keep `arg_0` at `[esp+0x2c]`, matching the
  reference frame and epilogue.
- The active/pressed override is written as two independent conditions
  (`if (active >= 0) target = active; if (active < 0 && pressed >= 0)
  target = pressed;`). That produces the reference duplicated branch stores
  (`mov edi,eax; jge` in the active arm and `mov edi,eax` in the pressed arm)
  instead of a single shared tail store.
- The `m_modal` test still reloads `this->widgets[target]` through the walking
  `esi` pointer, matching the reference `mov edx,[esi]` sequence.

Naming recheck: the canonical decorated symbol
`?UiMouseMove@RANSACK_UI_MANAGER@@QAEHH@Z` confirms
`int __thiscall (int)`. No reference DLL string contains `UiMouseMove` or
`delta`, so the parameter name is semantic and retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK` reports
`.text 0x1563a bytes on both sides`; reccmp reports
`RANSACK_UI_MANAGER::UiMouseMove (0x1000edd0) is 100.00% similar to the original`,
Accuracy **89.10%**, Progress **89.10%**, Implemented **196 / 196**, datacmp
712 variables / 0 issues.

## RansackWindow::Input functional identity and naming recheck (2026-12-22)

REA IDA at `0x10001A10` (401 bytes) and the reconstructed source are
functionally identical: read the cursor (`RansackGetCursor`); for `event ==
0x100` switch on `wParam`: `27` sets `m_result = 1` and calls `Update` on the
cancel/yes slots when `m_dialogFlags` has bit 8/2, `37` clears the current
button's state, decrements `m_currentButton` with wrap to `m_buttonCount - 1`,
and sets the new current button's state, `39` clears and sets those states
while incrementing `m_currentButton` with wrap to `0`, and `13` sets
`m_result = 1` and calls `Update` on the current button when its index is
non-negative; then forward `ProcessEvent(&point, event, wParam, lParam)` and
return 1. The row is now **100.00%** (was 84.85%).

The only remaining difference was switch block layout: an explicit
`default: break;` added an extra jump reference to the switch join label, so
VC6 kept the case-37 `SetState(1)` tail before case 39 and made case 39 jump
back to it. Removing the redundant default lets the compiler keep the shared
`SetState(1)` tail after case 39, matching the reference block layout and all
branch offsets.

Naming recheck: the canonical decorated symbol
`?Input@RansackWindow@@UAEHHHH@Z` confirms
`int __thiscall (int, int, int)` at the slot-6 virtual. No reference DLL
string contains `RansackWindow` or `Input`, so the semantic `event`, `wParam`,
`lParam` names are retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK` reports
`.text 0x1563a bytes on both sides`; reccmp reports
`RansackWindow::Input (0x10001a10) is 100.00% similar to the original`,
Accuracy **89.17%**, Progress **89.17%**, Implemented **196 / 196**, datacmp
712 variables / 0 issues.

## RansackEditBox::SetScrollPos functional identity and naming recheck (2026-12-22)

REA IDA at `0x1000DFF0` (126 bytes) and the reconstructed source are
functionally identical: save the old scroll position and minimum; store the
new position and clamp it into `[min, max]`; when `max - min >= pageSize`
clamp it to `max - pageSize`; when `max - min <= pageSize` set it to `min`;
mark `m_dirty = 1` if the final position differs from the old value; and call
`UpdateScrollBar`. The row is now **100.00%** (was 84.21%).

The remaining difference was a range/page register swap:
the reference loads `m_pageSize` into `EDX` before forming `max - min` in
`ESI`, while our source kept an explicit `int range` local, which the compiler
colored to `EDX` and `page` to `ESI`. Relying on the repeated expression
`max - min` in both comparisons lets the optimizer compute the range once in
`ESI` while keeping `page` in `EDX`, reproducing the reference instruction
sequence and all register assignments.

Naming recheck: the canonical decorated symbol
`?SetScrollPos@RansackEditBox@@QAEXH@Z` confirms
`void __thiscall (int)`. No reference DLL string or UTF-16 signature contains
`SetScrollPos`, `position` or `RansackEditBox`, so the semantic `position`
parameter name is retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK` reports
`.text 0x1563a bytes on both sides`; reccmp reports
`RansackEditBox::SetScrollPos (0x1000dff0) is 100.00% similar to the original`,
Accuracy **89.25%**, Progress **89.25%**, Implemented **196 / 196**, datacmp
712 variables / 0 issues.

## RansackCreateText functional identity and naming recheck (2026-12-22)

REA IDA at `0x100035F0` (887 bytes) and the reconstructed source are
functionally identical: look up the layout key and return 0 when it is empty;
parse `font` (with the scale-factor fallback), `type`, `shadow`, `dx`, `dy`,
`rgb` and `rgb1` tokens into the text panel parameters and BGR colours; run
`RansackLayoutPositions` and `OffsetRect` on the rectangle; when `type >= 0`
draw the type-image fill rectangle; blit the shadow when enabled; create the
text panel through `Ransack2D::CreateTextPanel`; and store the shadow and text
colours in the returned panel state. The row is now **100.00%** (was 83.33%).

The remaining differences were two source-shape details:

- `rect.right` and `rect.bottom` used explicit `(double)` casts in our source, which
  compiled to `fimul` / `fxch` + `fmulp`; the reference uses single-precision
  multiplication (`fld scale; fild value; fmul st(1); call __ftol; fstp st(0)`).
  Removing the casts from `(LONG)(dxValue * scale)` and
  `(LONG)(dyValue * scale)` reproduces the reference x87 sequence.
- The reference frame (`0x250`) keeps the block-1 `red/green/blue` temporaries
  scoped to the `rgb` block and the block-2 temporaries scoped to the `rgb1`
  block. With `/Og /Oy` stack packing, those block-scoped symbols reproduce the
  exact reference slots: block-1 `blue` shares the `color` slot, block-2 `blue`
  reuses the block-1 `red` slot, and block-2 `red` gets the separate slot at
  `[esp+0x38]`. Moving both `int red, green, blue;` declarations into their
  respective `if` blocks reproduces the complete reference stack layout.

Naming recheck: the canonical decorated symbol
`?RansackCreateText@@YIHPBD0HHHHPAVRansack2D@@@Z` confirms
`int __fastcall (const char *, const char *, int, int, int, int, Ransack2D *)`.
No reference DLL string contains `RansackCreateText` or its parameter names;
the parameters match the call sites and `Ransack2D::CreateTextPanel`'s
`(tag, rect, font, fontName, fontSize, surface, callback, user)` order, so the
semantic `app, key, surface, tag, callback, owner, r2d` names are retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK` reports
`.text 0x1563a bytes on both sides`; reccmp reports
`RansackCreateText (0x100035f0) is 100.00% similar to the original`,
Accuracy **89.34%**, Progress **89.34%**, Implemented **196 / 196**, datacmp
712 variables / 0 issues.

## RansackEditBox::UpdateScrollBar functional identity and naming recheck (2026-12-23)

REA IDA at `0x1000DEB0` (278 bytes) and the reconstructed source are
functionally identical: take the rectangle height and scroll range, derive the
thumb size from `(height - 40) * pageSize / range` (using `1` when the range is
zero), clamp the thumb size to a minimum of `1` and a maximum of `height - 40`,
then compute the thumb position from the scroll offset over the remaining track
(`range - pageSize`, or `1`) and call `SetActive(range >= pageSize)`. The row
is now **100.00%** (was 82.93%).

The remaining differences were source-shape details:

- Compute `top` and `height` before the range/start declarations; this lets VC6
  emit the reference's `mov [esp+0x1c], eax` store between the height and range
  `fild` conversions.
- Do not keep an explicit `int range` local: using
  `(m_scrollMax - m_scrollMin)` directly in the `rangeF` conversion and in
  `SetActive(...)` makes the optimizer keep the minimum in `EDI` and the
  computed range in `EBX`, matching the reference register assignment (same
  repeated-expression form as `RansackEditBox::SetScrollPos`).
- Do not keep an explicit `float avail` local: inlining `height - 40.0f` in the
  clamp comparison and assignment makes the compiler spill that CSE temporary
  at `[esp+0x10]` while `rangeF` occupies `[esp+0x14]`, matching the reference
  stack slots.

Naming recheck: the canonical decorated symbol
`?UpdateScrollBar@RansackEditBox@@QAEXXZ` confirms `void __thiscall ()`. No
reference DLL string contains `UpdateScrollBar` or the local names, so the
semantic `top`, `height`, `start`, `rangeF`, `denom`, `page`, `pageF`, `thumb`,
`track`, `scrollRange` and `pos` names are retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK` reports
`.text 0x1563a bytes on both sides`; reccmp reports
`RansackEditBox::UpdateScrollBar (0x1000deb0) is 100.00% similar to the original`,
Accuracy **89.43%**, Progress **89.43%**, Implemented **196 / 196**, datacmp
712 variables / 0 issues.

## RansackTransfer::Update functional identity and naming recheck (2026-12-23)

REA IDA at `0x100090E0` (756 bytes) and the reconstructed source are functionally
identical: when `m_refresh` is set, blit the background, rebuild the list, update
the money text, sum the own-ship and target-ship item weights (type-1 items use
the 5% rate), update capacities, reset the 2D layer and set `m_redraw`/clear
`m_refresh`; when `m_showFoundFlag` is set with a target ship, format the money
line, transfer the target ship's money to the own ship and zero the target, scan
world items `1..127` whose target flag is set and own flag is clear, append each
to the message with the item/more-item format, terminate with `.`, open the
dialog and clear the flag; finally blit when `m_redraw` is set and return 1.
The row is now **100.00%** (was 82.82%).

The remaining differences were source-shape details:

- Use the sibling `Show` weight-loop shape (`m_type != 1` integer branch first,
  `m_weight * goods`, else `goods * (float)m_weight * 0.05f`) and a separate
  `enemyCount` local for the target loop; this matches the reference block layout,
  operand order and the `test ecx,ecx`/zero-register placement around the loops.
- Iterate the found-item scan as `for (int i = 1; i < 128; ++i)` with
  `m_profile.m_items[i]` and `g_worldData->m_items[i].name`, matching the
  reference running flags offset (`0x1d8..0x3d4`) and item-record offset
  (`0xc4` stride from base `0x2bcbc`).
- The separator and terminator appends are `strcat(Buffer, " ")` and
  `strcat(Buffer, ".")`, not two-byte copies: VC6 inlines these string-literal
  appends as `repne scasb` followed by `mov ax, word ptr [literal]` and
  `mov [edi - 1], ax`. The catalogue now marks `0x10019A8C`/`0x10019A90` as
  `STRING` `" "`/`"."`; the two global words remain in `0_globals.cpp` only as
  data-layout placeholders matching those reference bytes.
- Write the money transfer as
  `own->m_profile.m_items[0] += target->m_profile.m_items[0];` followed by
  `target->m_profile.m_items[0] = 0;`, which reproduces the reference `EDI` sum
  and stores and also settles the loop operand/register order.

Naming recheck: the canonical decorated symbol
`?Update@RansackTransfer@@UAEHXZ` confirms `int __thiscall ()` at slot 4. No
reference DLL string contains `RansackTransfer` or `Update`, and the function has
no parameters; the existing method name is retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK` reports
`.text 0x1563a bytes on both sides`; reccmp reports
`RansackTransfer::Update (0x100090e0) is 100.00% similar to the original`,
Accuracy **89.51%**, Progress **89.51%**, Implemented **196 / 196**, datacmp
710 variables / 0 issues, vtables 10/10 100%, verexp empty.

## RansackWorld::LoadCannons functional identity and naming recheck (2026-12-23)

REA IDA at `0x10005490` (856 bytes) and the reconstructed source are functionally
identical: open `RESOURCE\WORLDS\cannons.idf`, reset `m_cannonCount`, and for
each record read `name` (stop, close and return the count when absent), copy
the strings and parse `filename`, `firerange`, `damage`, `reloadtime`, `weight`,
`price` and the five `params` fields, then store the final `filename` value and
advance the count. The row is now **100.00%** (was 82.76%).

The difference was a single source-shape detail: `record->name` must be copied
through `SetString(record->name, name)` rather than raw `strcpy`. The reference
inlines `SetString` there, including the destination null check, which also
lets VC6 keep the record pointer in its stack slot and the `m_default` buffer in
`EBP` for the subsequent inlined `GetField` calls; with `strcpy` the register
roles swapped and the body lost 17 points.

Naming recheck: the canonical decorated symbol
`?LoadCannons@RansackWorld@@QAEHXZ` confirms `int __thiscall ()`. No reference
DLL string contains `LoadCannons` or `RansackWorld`, so the existing method name
is retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK --skip-build`
reports `.text 0x1563a bytes on both sides`; reccmp reports
`RansackWorld::LoadCannons (0x10005490) is 100.00% similar to the original`,
Accuracy **89.60%**, Progress **89.60%**, Implemented **196 / 196**.

## RANSACK_UI_MANAGER::UiBringToFront functional identity and naming recheck (2026-12-23)

REA IDA at `0x1000EEE0` (104 bytes) and the reconstructed source are functionally
identical: reject a negative index, an index at or past `count`, a modal
`widgets[0]`, or a widget whose `m_canBringToFront` is clear; scan `widgets`
for the target widget and, on a match, shift the preceding entries right by one
and put the target in `widgets[0]`; if the scan is exhausted, clear `active` and
`pressed`. The row is now **100.00%** (was 82.61%).

The remaining differences were source-shape details:

- The break-based scan plus a post-loop `if (i >= count)` check made VC6 emit
  a second `cmp eax, esi; jl`, schedule `test eax, eax` between the
  `push esi`/`push edi` pair, and split the epilogue (`pop edi` before the
  zero stores). Rewriting the scan with the nested match-branch form shared by
  MAP and TOWN (shift and `widgets[0] = target;` inside the match branch, zero
  stores after the loop) restores the reference direct shift-loop branch,
  prologue schedule, and both epilogues.

Naming recheck: the canonical decorated symbol
`?UiBringToFront@RANSACK_UI_MANAGER@@QAEXH@Z` confirms
`void __thiscall RANSACK_UI_MANAGER::UiBringToFront(int)`. No reference DLL
string contains `UiBringToFront` or the `index` parameter; the semantic name is
retained (same conclusion as the MAP and TOWN rows).

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK` reports
`.text 0x1563a bytes on both sides`; reccmp reports
`RANSACK_UI_MANAGER::UiBringToFront (0x1000eee0) is 100.00% similar to the original`,
Accuracy **89.69%**, Progress **89.69%**, Implemented **196 / 196**, datacmp
710 variables / 0 issues.

## RansackPath::GetKey functional identity and naming recheck (2026-12-23)

REA IDA at `0x1000C130` (275 bytes) and the reconstructed source are functionally
identical: load the key with `GetPrivateProfileStringA(app, key,
g_getKeyDefault, m_value, 0x1000, m_dir)`, run `ResolveTemplate(m_value)` and
`ResolveApp(app, m_value)`, expand each `$` from `m_value` into the local
`expanded` buffer by appending `m_language` (updating `out` with
`strlen(expanded)`) or copying the ordinary character and terminating the
string, copy `expanded` back to `m_value` with `strcpy`, and return `m_value`
(returning the null `m_value` early when it is null). The row is now
**100.00%** (was 82.08%).

The remaining differences were source-shape details:

- Writing the scan as `for (unsigned int in = 0; in < strlen(m_value) + 1;
  ++in)` produces the reference `dec ecx; mov [esp+0x10], edx; inc ecx; je`
  guard and the per-definition spill/restore of `in` around the inlined
  `strcat`, instead of the reconstructed `do`/`while` + explicit
  `strlen(m_value) != -1` guard (`cmp ecx, -1`).
- A local `char *localizedKey = m_value;` alias makes VC6 emit the reference
  `mov al, [edx+ebx]` SIB encoding for `localizedKey[in]`; using `m_value[in]`
  directly emitted the swapped `[ebx+edx]` encoding (same address, different
  SIB base/index order) and changed the inlined `strcpy` register choice.
- Keeping the null terminator store in both branches (`expanded[out] = 0;`
  after the `strlen` update in the `$` branch and after `expanded[out++] = ch`
  in the character branch) reproduces the reference duplicated `mov [esp+esi+0x14], al`
  / immediate-zero stores; a single shared trailing store was sunk after the
  loop comparison and also caused `this` to spill instead of `in`.

Naming recheck: the canonical decorated symbol
`?GetKey@RansackPath@@QAEPADPBD0@Z` confirms
`char *__thiscall (const char *, const char *)`. No reference DLL string
contains `GetKey` or its parameter names; the semantic `app`/`key` names are
retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK` reports
`.text 0x1564a bytes on both sides`; reccmp reports
`RansackPath::GetKey (0x1000c130) is 100.00% similar to the original`,
Accuracy **89.78%**, Progress **89.78%**, Implemented **196 / 196**, datacmp
710 variables / 0 issues.

## RansackEntity::Init functional identity and naming recheck (2026-12-23)

REA IDA at `0x10002410` (1381 bytes) and the reconstructed source are
functionally identical: store `api` into `g_api` and reject null; fetch the
dispatcher with `GetCoreInterface((dword)-1)` and reject null; fetch service 1
into `g_api2d`, register it with `RansackRegisterApi2D`, and set the watcher
`(1, m_id, 0)`; fetch service 3 into `g_soundApi`, set master volume to 1.0 and
play `"Main"`; initialize `m_flags`, `g_mainSurface` and `m_cursorImage`; read
the two screen dimensions, zero the `g_screenLeft` RECT overlay and set its
right/bottom edges, create the main surface and reject a negative result;
compute the UI scales, set the current surface and scale, and set the main
surface again; store the game config, format and check the ransack INI path,
construct the path with the game-info language, read the `PATH` key and load
the cursor image; construct the world and call `CheckAll`, construct the font
with `m_scale = g_uiScaleY`, allocate/construct the transfer, ship-exchange and
dialog windows, initialize the screen-window state, load the 32x8 frame images,
the 10x7 decor images, the shadow/white images, the scroll-up/down variants
and the three slider images, then install the cursor, seed `srand` with
`GetTickCount()` and return 1. The row is now **100.00%** (was 81.22%).

The remaining differences were source-shape and data-layout details:

- `screen` is `int screen[2]` (not `dword`), so the two scale conversions emit
  the reference `fild dword` instructions and the frame is `0x208` (was
  `0x210`).
- The screen rect is built through a `RECT *screenRect` overlay on
  `&g_screenLeft` with `memset(screenRect, 0, sizeof(RECT))` before assigning
  `right`/`bottom`, reproducing the reference linear zero stores.
- The created surface is kept in a local `dword surface`; the first
  `RansackSetCurrentSurface(surface)` reuses the register result while the
  second reloads `g_mainSurface`, as in the reference.
- The `ENGINE_CONFIG *` cast is inline at the `RansackPath` constructor call
  and `RansackPath::GetKey` is inline in the `RansackLoadImage` argument lists
  for the cursor and slider images, restoring the reference register order.
- Explicit `{0}` initializers and declaration order in `0_globals.cpp` put
  `g_frameImages` immediately before `g_uiScaleX`, `g_decorImages` before
  `g_mainSurface`, and `g_sliderImages` before `g_unk_1BE44`, so all three
  loop-end comparisons resolve to the reference symbols; `g_screenWindows[1]`
  is stored before `[0]` to match the reference load/store order.
- The catalogue row for `0x1000f46c` is named `_srand` (our PDB symbol and the
  same CRT routine TOWN already names `_srand`) instead of `sub_1000F46C`,
  closing the final `srand` call diff.

Naming recheck: the canonical decorated symbol
`?Init@RansackEntity@@UAEKPAX@Z` confirms
`dword __thiscall RansackEntity::Init(void *)`. No reference DLL string
contains `Init`; the semantic `api` parameter name is retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK` reports
`.text 0x1563a bytes on both sides`; reccmp reports
`RansackEntity::Init (0x10002410) is 100.00% similar to the original`,
Accuracy **89.88%**, Progress **89.88%**, Implemented **196 / 196**, datacmp
710 variables / 0 issues.

## RANSACK_UI_MANAGER::UiRemove functional identity and naming recheck (2026-12-23)

REA IDA at `0x1000ec70` (118 bytes) is byte-identical to the verified
MAP/TOWN `UiRemove` siblings: if `window` is non-null and `window->Activate()`
returns non-zero, scan `widgets[0..count)` for the matching pointer; on match
clear `active` and `pressed`, shift the tail with `for (j = i; j < count; ++j)
widgets[j] = widgets[j + 1]`, decrement `count` once and stop. Then load
`count` into `result`; if `result > 0`, mark `m_refresh` on every remaining
widget while counting `result` down to zero, and return `result` (0 when
non-empty, `count` otherwise). Mirroring the MAP/TOWN source shape (upfront
cast with combined `window && window->Activate()` guard, shift bound `j <
count`, `count = count - 1`, and a `do { widgets[i]->m_refresh = 1; ++i; }
while (--result)` countdown returning `result`) restores the reference
instruction sequence. The row is now **100.00%** (was 81.19%).

Naming recheck: decorated symbol `?UiRemove@RANSACK_UI_MANAGER@@QAEHPAX@Z`
confirms `int __thiscall RANSACK_UI_MANAGER::UiRemove(void *)`. No reference
DLL string contains `UiRemove`, `widget`, `windowPtr` or `RANSACK_UI_MANAGER`;
the semantic parameter name is retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK` reports
`.text 0x1563a bytes on both sides`; reccmp reports
`RANSACK_UI_MANAGER::UiRemove (0x1000ec70) is 100.00% similar to the
original`, Accuracy **89.97%**, Progress **89.97%**, Implemented **196 / 196**,
datacmp 710 variables / 0 issues.

## RansackControl::SetSize functional identity and naming recheck (2026-12-23)

REA IDA at `0x1000A9B0` (14 bytes) and the reconstructed source are
functionally identical: load `size`, store it to `m_repeatPeriod` only when it
is positive, and return `size` (`mov eax,[esp+4]; test eax,eax; jbe; mov
[ecx+0x70],eax; retn 4`). The row is now **100.00%** (was 80.00%).

The remaining difference was the branch condition: our `if (size != 0)` emitted
`je`, while the reference uses the unsigned `> 0` lowering (`test`/`jbe`) on
the signed `int` parameter. Changing it to `if (size > 0u)` reproduces the
reference `test`/`jbe` sequence exactly, the same source shape as the sibling
`TWN_CONTROL::SetSize`.

Naming recheck: the canonical decorated symbol
`?SetSize@RansackControl@@UAEHH@Z` confirms `int __thiscall (int)`. The
reference DLL contains no `SetSize`, `RansackControl` or `m_repeatPeriod`
strings; the semantic `size` parameter name is retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK` reports
`.text 0x1563a bytes on both sides`; reccmp reports
`RansackControl::SetSize (0x1000a9b0) is 100.00% similar to the original`,
Accuracy **90.08%**, Progress **90.08%**, Implemented **196 / 196**, datacmp
710 variables / 0 issues.

## RansackPath::ReadKey functional identity and naming recheck (2026-12-23)

REA IDA at `0x1000C020` (260 bytes) and the reconstructed source are
functionally identical: load the key with
`GetPrivateProfileStringA(app, key, g_readKeyDefault, out, 0x400, m_dir)`, run
`ResolveTemplate(out)` and `ResolveApp(app, out)`, expand each `$` from `out`
into the local `expanded` buffer by appending `m_language` (updating `outCount`
with `strlen(expanded)`) or copying the ordinary character, terminate the
string in both branches, copy `expanded` back to `out` with `strcpy`, and
return void. The reference leaves `ResolveApp`'s `eax` on the `out == NULL`
path and `strlen(expanded) + 1` after the inlined `strcpy` on the non-null
path, with no explicit return materialization. The row is now **100.00%** (was
79.60%).

The remaining differences were source-shape details already proven on the
`TWN_PATH::ReadKey`/`MenuPath::ReadKey` siblings:

- Change the declaration, definition and catalogue symbol to `void`
  (`?ReadKey@RansackPath@@QAEXPBD0PAD@Z`); callers ignore the result.
- Use the `strlen(out) + 1 != 0` guard with the `do`/`while` tail; the
  reference emits the same `dec ecx; mov [esp+0x10], edx; inc ecx; je` guard.
- Keep the terminator zero store inside both the `$` branch and the character
  branch (`expanded[outCount] = 0;` after the `strlen` update and after
  `expanded[outCount++] = ch;`), matching the reference duplicated branch
  stores instead of one shared store after the `if`/`else`.
- Use the inlined `strcpy(out, expanded)` final copy instead of
  `result = strlen(expanded) + 1; memcpy(out, expanded, result);`, matching
  the reference `repne scasb` + `rep movsd`/`rep movsb` copy with the leftover
  `eax` count.

Naming recheck: the canonical decorated symbol
`?ReadKey@RansackPath@@QAEXPBD0PAD@Z` confirms
`void __thiscall (const char *, const char *, char *)`. No reference RANSACK
DLL string contains `ReadKey`, `RansackPath`, `expanded`, `outCount` or
`ResolveApp`, so the semantic `app`/`key`/`out` names are retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK` reports
`.text 0x1563a bytes on both sides`; reccmp reports
`RansackPath::ReadKey (0x1000c020) is 100.00% similar to the original`,
Accuracy **90.18%**, Progress **90.18%**, Implemented **196 / 196**, datacmp
710 variables / 0 issues, vtables 10/10 100%, verexp empty.

## RansackTransfer::AdjustItem functional identity and naming recheck (2026-12-23)

REA IDA at `0x10009DC0` (939 bytes) and the reconstructed source are functionally
identical: scale `amount` by 20 for `m_type == 1` goods (else 1), apply the
Shift x10 multiplier when `GetAsyncKeyState(VK_SHIFT) < 0`, and loop while
`(double)count < fabs((double)amount)`. Each iteration transfers one unit in
the requested direction, recomputes the ship weight (with the `0.05f` factor
for `m_type == 1`), rolls the transfer back when it exceeds the capacity, then
updates the row/list, money, own weight/capacity and target weight/capacity
texts. The row is now **100.00%** (was 78.02%).

The remaining differences were source-shape details of the two pointer sets
and the weight-sum loops:

- Reuse the `amount` parameter as the signed delta (the reference keeps it in
  the argument slot) and write the positivity test as `0.0 < limit`.
- Initialize the ship pointers in target/own order so the reference assigns
  `ebx = g_targetShip`, `ebp = g_ownShip`, and use them in the transfer
  branches.
- Wrap the zero-count weight loops with the reference `if (itemCount > 0)`
  guard and use a local target pointer inside the final target-weight loop;
  this reproduces the reference loop preheader placement, the `ecx` scratch
  accumulator in the target loop, and the capacity report register order.
- Keep `m_weight * goods` on the own-ship loops and `goods * m_weight` on the
  target loops (with the matching float cast order) to reproduce the
  reference `mov ecx`/`imul` and `fild`/`fimul` operand order.

Naming recheck: the canonical decorated symbol
`?AdjustItem@RansackTransfer@@QAEXHH@Z` confirms
`void __thiscall (int, int)`. No reference RANSACK DLL string contains
`AdjustItem`, `amount` or `itemIndex`; the semantic parameter names are
retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK` reports
`.text 0x1563a bytes on both sides`; reccmp reports
`RansackTransfer::AdjustItem (0x10009dc0) is 100.00% similar to the
original`, Accuracy **90.29%**, Progress **90.29%**, Implemented **196 / 196**.

## RansackEntity::Realize functional identity and naming recheck (2026-12-23)

REA IDA at `0x10002DD0` (121 bytes) and the reconstructed source are
functionally identical: read the cursor (`RansackGetCursor`), return 0 when
`g_targetShip` is null, return 0 when `g_api->GetCameraSlotByIndex(viewIndex)`
succeeds, call `g_uiManager.UiUpdate()`, blit the main surface onto the screen
rect through `g_api2d->DrawSpriteBlend(0, (dword)-2, g_mainSurface,
(RECT *)&g_screenLeft, (RECT *)&g_screenLeft, 0)`, and return 1. The row is
now **97.50%** (was 77.33%).

The remaining differences were the frame pointer and an inline timing read:

- The reference keeps an EBP frame even though RANSACK is built with `/Oy`.
  Wrapping only this function in `#pragma optimize("y", off)` / `on` (the same
  precedent as `TOWN::Realize`, `MenuEntity::Realize` and `SEA::Realize`)
  reproduces the complete frame, branch and call shape.
- After `RANSACK_UI_MANAGER::UiUpdate`, the reference runs `rdtsc` followed by
  `mov [ebp+0xc], eax`. The source has no statement for it under the
  no-inline-assembly/intrinsics rule, so the 2-instruction profiling read is
  omitted and the row stays at 97.50% (all 39 other instructions match).

Naming recheck: the canonical decorated symbol
`?Realize@RansackEntity@@UAEJKJ@Z` confirms
`long __thiscall RansackEntity::Realize(dword, long)`. No reference RANSACK DLL
string contains `Realize`, `RansackEntity`, `delta` or `viewIndex`; the
semantic parameter names are retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK` reports
`.text 0x1563a bytes on both sides`; reccmp reports
`RansackEntity::Realize (0x10002dd0) is 97.50% similar to the original`,
Accuracy **90.39%**, Progress **90.39%**, Implemented **196 / 196**, datacmp
710 variables / 0 issues.

## RansackWorld::LoadItems functional identity and naming recheck (2026-12-23)

REA IDA at `0x10005CF0` (365 bytes) and the reconstructed source are
functionally identical: clear `m_items`, open `RESOURCE\WORLDS\items.idf`, reset
`m_itemCount`, and for each record read `name` (stop, close and return the count
when absent), copy it through `SetString`, then parse `filename` and
`description` with the inlined `GetField` default `"0"` fallback and `sscanf
("%s")` when the value is non-null, advancing the index and item count. The row
is now **100.00%** (was 76.52%).

The remaining differences were source-shape details matching the sibling
`MenuWorld::LoadItems` fix:

- Move `int index = 0;` above the `memset`/`Open` block so the reference keeps
  `index` in `ESI` from the start and colors it local 0, with the
  strength-reduced `m_items[index]` record pointer at local 1.
- Bind the two `GetField` results to `const char *filename` /
  `const char *description` and guard the `sscanf` calls with
  `if (filename)` / `if (description)`. The reference emits the inlined
  `GetField` null fallback followed by a second `test eax, eax`; calling
  `sscanf(GetField(...), ...)` directly omitted that guard and changed the
  stack-slot/register layout.
- Keep the indexed `&m_items[index]` record expression (no explicit pointer
  local) and the `++index; ++m_itemCount;` loop tail.

Naming recheck: the canonical decorated symbol
`?LoadItems@RansackWorld@@QAEHXZ` confirms
`int __thiscall RansackWorld::LoadItems()`. No reference RANSACK DLL string
(ASCII or UTF-16) contains `LoadItems` or `RansackWorld`, so the semantic method
name is retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK --skip-build`
reports `.text 0x1563a bytes on both sides`; reccmp reports
`RansackWorld::LoadItems (0x10005cf0) is 100.00% similar to the original`,
Accuracy **90.51%**, Progress **90.51%**, Implemented **196 / 196**, 144/196
exact function rows, vtables 10/10 100%, datacmp 710 variables / 0 issues,
`verexp` empty; `method_queue.py refresh` drops the row from the queue.

## RansackShipExchange::UpdateShipInfo functional identity and naming recheck (2026-12-23)

REA IDA at `0x10007100` (1344 bytes) and the reconstructed source are
functionally identical: resolve `RansackFindShipIndex(shipPtr)` (return it when
negative), compute the side text offset from `g_uiScaleX * 520.0f * side`, and
draw the ship name (`m_shipNames[shipIndex]`), class, hull, speed, turn, crew,
capacity, cannons and ship-name labels from the `m_statTexts` descriptors. It
then resolves the `#RanShipHP#` template, stores the rig ratio, formats the
hull/rig percentage and HP `sprintf` strings into the matching edit panels, and
loads the four repair key texts via `GetKeyInto`. The row is now **100.00%**
(was 76.26%).

The remaining differences were source-shape details:

- Parenthesize the offset as `(int)((g_uiScaleX * 520.0f) * side)`: VC6 uses
  `fld`/`fmul`/`fimul` with the integer `side` directly, whereas the unparenthesized
  product reassociated to `fild`/`fmul`/`fmul`.
- The reference calls for `m_statTexts[2]`, `[4]`, `[5]` and `[6]` pass the
  matching `m_statTexts[i].m_text` as a second (unused by the `%` format)
  variadic argument after the displayed value; these extra stack arguments
  also determine the reference's deferred `add esp` schedule for the following
  draw calls.
- Use float arithmetic for the rig ratio and the `%.0f%%`/`(%d/%d %s)`
  formatting: `m_curRig / m_maxRig`, `100.0f`, and `(int)(m_hullMax *
  m_hullRatio)` / `(int)(m_maxRig * m_rigRatio * 100.0f)` / `(int)(m_maxRig *
  100.0f)` replace the double casts and `100.0` literals.

Naming recheck: the canonical decorated symbol
`?UpdateShipInfo@RansackShipExchange@@QAEHPAXH@Z` confirms
`int __thiscall (void *, int)`. No reference RANSACK DLL string contains
`UpdateShipInfo`, `shipPtr` or `side`; the semantic parameter names are
retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK` reports
`.text 0x1564a bytes on both sides`; reccmp reports
`RansackShipExchange::UpdateShipInfo (0x10007100) is 100.00% similar to the
original`, Accuracy **90.64%**, Progress **90.64%**, Implemented **196 / 196**,
datacmp 710 variables / 0 issues, vtables 10/10 100%, `verexp` empty;
`method_queue.py refresh` drops the row from the queue.

## RansackWindow::Create functional identity and naming recheck (2026-12-23)

REA IDA at `0x100016D0` (486 bytes) and the reconstructed source are
functionally identical: allocate the `Ransack2D` (0x838 bytes), load the
`MessageBox`/`background` image, clear the window offsets, set the 2D viewport,
copy the `g_screenLeft..g_screenBottom` rect into `m_screenRect`, create the
screen and background surfaces, set the modal flag, read the `fon_rect` frame,
create the edit text control, then create the five message buttons
(Yes/Ok/No/Cancel/Retry) and reset `m_buttonCount`. The row is now **100.00%**
(was 75.46%).

The remaining differences were source-shape details:

- The reference copies `m_screenRect` as a 16-byte RECT struct from the
  contiguous `g_screenLeft..g_screenBottom` block (`lea edi,[esi+0x44];
  mov edx,edi; ... [edx+0xc]`), not four member stores. Writing
  `m_screenRect = *reinterpret_cast<RECT *>(&g_screenLeft)` reproduces the
  reference loads and the copy base; this single change closes the function and
  rearranges all following call-argument register allocations to match.

Naming recheck: the canonical decorated symbol
`?Create@RansackWindow@@UAEHXZ` confirms
`int __thiscall RansackWindow::Create()`. No reference RANSACK DLL method or
string names `RansackWindow` or `Create` (the only `Create` bytes belong to the
`CreateFileA` import), so the semantic method name is retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK` reports
`.text 0x1563a bytes on both sides`; reccmp reports
`RansackWindow::Create (0x100016d0) is 100.00% similar to the original`,
Accuracy **91.00%**, Progress **91.00%**, Implemented **196 / 196**,
148/196 exact function rows, vtables 10/10 100%, datacmp 710 variables /
0 issues, `verexp` empty; `method_queue.py refresh` drops the row from the
queue.

## RansackParseFormatEx functional identity and naming recheck (2026-12-23)

REA IDA at `0x10003970` (1225 bytes) and the reconstructed source are
functionally identical: reject a null output, clear the 0x174-byte format
descriptor and set its default colour, load the layout key (return 0 when
empty), parse `font` (including the scale-flag fallback), `txt` (measure and
set the rect), `dx`/`dy` scaling, the `xo`/`yo`/`xl`/`yl`/`xr`/`yr` alignment
tokens and flags, `rgb` colour, `rgbfont` font-average colour, then parse
`rawX`/`rawY`, scale and offset the stored x/y, apply the centring/right/bottom
adjustments to the final offsets, offset the rect, optionally draw the text,
and clear the font average. The row is now **100.00%** (was 75.25%).

The remaining differences were the same source-shape, x87 and stack-slot
details as the sibling `TWN_ParseFormatEx` fix:

- `red`/`green`/`blue` are block-local to the `rgb:` branch and the `rgbfont:`
  branch parses directly into `g_ransackFont->m_avgR/m_avgG/m_avgB`, matching
  the reference stack-slot packing and direct field stores.
- The scaling expressions use float arithmetic (`dxValue * scaleX`,
  `dyValue * scaleY`, `(offsetX + rawX) * scaleX`, `finalX -
  formatDesc->rect.right * 0.5f`) without `(double)` promotions, matching the
  reference `fild`/`fmul`/`fsubp` and `fstp st(0)` sequence.
- `formatDesc->rect.top = 0;` precedes `rect.left = 0;`, and `finalX`/`finalY`
  are copied from the stored `formatDesc->x/y`.

Naming recheck: the canonical decorated symbol
`?RansackParseFormatEx@@YIHPBD0HPAXHHHH@Z` confirms
`int __fastcall (const char *, const char *, int, void *, int, int, int, int)`.
No reference RANSACK DLL string contains `RansackParseFormatEx` or its
parameter/local names; the semantic names are retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK` reports
`.text 0x1562a bytes on both sides`; reccmp reports
`RansackParseFormatEx (0x10003970) is 100.00% similar to the original`,
Accuracy **91.13%**, Progress **91.13%**, Implemented **196 / 196**, datacmp
710 variables / 0 issues, vtables 10/10 100%, `verexp` empty;
`method_queue.py refresh` drops the row from the queue.

## RansackBlitBackground functional identity and naming recheck (2026-12-23)

REA IDA at `0x1000E160` (142 bytes) and the reconstructed source are
functionally identical: load `g_backgroundImage` into a local (esi), and when
it is non-negative load the two drag offsets, call
`GetSpriteRect(image, &src)`, copy `src` to `dst`, offset `dst` by
`g_backgroundOffsetX/Y`, clip the screen rects and call
`DrawSpriteBlend(0, g_currentSurface, image, &dst, &src, 0)`. The negative
path is a no-op that leaves eax untouched. The row is now **91.67%** (was
74.23%).

The function has no explicit return materialization on either path (the
successful path returns the `DrawSpriteBlend` eax, the rejected path returns
the stale eax) and callers ignore the result, so the signature was corrected
to `void __cdecl RansackBlitBackground()` (`?RansackBlitBackground@@YAXXZ`);
the catalogue symbol and `RANSACK_2d.h` declaration were updated.

Source-shape details:

- Keep a local `int image = (int)g_backgroundImage` across both virtual calls;
  using the global directly reloads it for `DrawSpriteBlend` and reorders the
  original vtable/argument setup.
- Declare and initialize `int dy = (int)g_backgroundOffsetY; int dx =
  (int)g_backgroundOffsetX;` **before** the `if`, in that order. This restores
  the reference 48-instruction length, entry `push ebx` / `push esi` /
  `push edi`, register roles (`ebx = dx`, `edi = dy`, `esi = image`) and the
  whole tail from `GetSpriteRect` to `ret`, matching the same source shape
  recorded for MENU `DrawDraggedImage`. Declaring/assigning the offsets inside
  the `if` makes VC6 shrink-wrap `push ebx`/`push edi` into the body and
  scores 83.33%.

Remaining residue (compiler codegen/ordering only, no missing statement,
branch or call): the reference has `mov edi,[g_backgroundOffsetY]` /
`mov ebx,[g_backgroundOffsetX]` after `test esi,esi; jl` and loads the vtable
(`mov eax,[ecx]`) before `push edx; push esi`; our build places the two
offset loads before `test`/`jl` (shortening the `jl` displacement by 12 bytes)
and loads the vtable after the two pushes. Compiler-source check of
`c2/frame/shrink_wrap_callee_saves.c` and `sched/sched_build_dependency_graph.c`
shows why the two requirements conflict in this toolchain: with offsets
computed inside the branch the callee-save sites are placed in the body
(shrink-wrapped pushes, 83.33%); moving the definitions before the branch puts
all saves at entry but also puts the loads in the entry block, and the
scheduler's branch barrier prevents sinking them after `jl`. No flag
(`/Og`, `/Gy`, `/Oi`, `/Ot`, `/Oy`, `/Ob2`, `/Gs`, `/Ow`, `/Oa`, CPU target)
changes this, and source-order/declaration permutations were checked; the
row remains a documented VC6 schedule/shape residue.

Rechecked with the real RTM passes (`c1/c2` 12.00.8168, both with the RTM cl
and the 12.00.8168 driver): the four sibling reference bodies
(`RansackBlitBackground`, `MapBlitBackground`, `DrawDraggedImage`,
`TWN_BlitBackground`) are instruction-identical 142-byte functions and all
four reconstruct at 91.67% (44/48 instructions). Emitting the offsets as body
loads from a local copy (the 83.33% form) makes the two pushes shrink-wrap
into the guarded block; emitting them in the entry block (91.67%) keeps the
prologue saves but leaves the loads before `test`/`jl`. Probes over optimization
levels/flags, CPU targets, declaration/initialization orders, loop/switch/early
return/goto forms, helper-inline forms, local `API2D*` aliases and both exact
C++/C front ends reproduce only those two shapes; no clean source form yields
entry callee saves with the loads in the guarded block.

Naming recheck: the canonical decorated symbol
`?RansackBlitBackground@@YAXXZ` confirms `void __cdecl RansackBlitBackground(void)`.
No reference RANSACK DLL string contains `RansackBlitBackground` or its local
names; the semantic names are retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK` reports
`.text 0x1561a bytes on both sides`; reccmp reports
`RansackBlitBackground (0x1000e160) is 91.67% similar to the original`,
Accuracy **91.22%**, Progress **91.22%**, Implemented **196 / 196**, 149/196
perfect function rows, datacmp 710 variables / 0 issues, vtables 10/10 100%,
`verexp` empty. `method_queue.py done RANSACK:0x1000e160` marks the residual
row complete for this pass.

## RansackLayoutPositions functional identity and naming recheck (2026-12-23)

REA IDA at `0x10002FB0` (554 bytes) and the reconstructed source are
functionally identical: read the `xo:`, `yo:`, `xl:`, `yl:`, `xr:` and `yr:`
tokens, split each with `,` and `sscanf("%d")` the integer coordinate, scale it
by the UI scale, then apply the centre or right/bottom edge offset and write
`xOut`/`yOut`. The row is now **100.00%** (was 74.01%).

Source-shape details required for the reference codegen:

- Keep the six coordinate expressions in single precision (`valueX *
  g_uiScaleX`, `valueY * g_uiScaleY`); explicit `(double)` casts emit a
  different x87 operand order.
- Use separate `centerX` and `centerY` locals; a single shared `center` lets
  VC6 propagate the first branch's value into the `y` register and drop the
  second `else` reload. Both centre locals are stack-coalesced into the same
  slot (`-264`) as in the reference.
- In the final else path assign `*xOut = x` before `*yOut = y` and `return
  (int)xOut`; that keeps `xOut` in `eax` and `yOut` in `ecx` with the
  reference load/store/pop schedule.

Naming recheck: the canonical decorated symbol
`?RansackLayoutPositions@@YIHPBDPAUtagRECT@@PAH2@Z` confirms
`int __fastcall (const char *, RECT *, int *, int *)`. No reference RANSACK
DLL string contains `RansackLayoutPositions` or the local names; the semantic
names `layout`, `rect`, `xOut`, `yOut`, `valueX`, `valueY`, `x`, `y`,
`centerX`, `centerY`, `Buffer`, `found` are retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK` reports
`.text 0x1561a bytes on both sides`; reccmp reports
`RansackLayoutPositions (0x10002fb0) is 100.00% similar to the original`,
Accuracy **91.35%**, Progress **91.35%**, Implemented **196 / 196**, 150/196
perfect function rows, datacmp 710 variables / 0 issues, vtables 10/10 100%,
`verexp` empty; `method_queue.py refresh` drops the row from the queue.

## RansackTransfer::Input functional identity and naming recheck (2026-12-23)

REA IDA at `0x10009C20` (130 instructions, 362 bytes) and the reconstructed
source are functionally identical: on key-down/wheel events, convert the wheel
delta to 1/120-step lines and synthesize up/down key presses; handle Escape
(screen 15), left/right (`AdjustItem`), and up/down selection with scroll follow
and `SelectItem`; then forward the original event to `m_ui2d->ProcessEvent`.
The row is now **100.00%** (was 72.73%).

Source-shape details required for the reference codegen:

- Shift the signed 16-bit wheel delta logically (`((unsigned)wParam) >> 16`)
  and keep the scaling in single precision (`wheel * 0.0083333338f`) so VC6
  emits `shr`/`fmul dword` rather than `sar`/`fmul qword`.
- Test `abs(steps) > 0` in the outer `if` and declare `count = abs(steps)`
  inside the block; this keeps `event` in `edi`, computes `abs` in `eax` and
  materializes `count` into `edi` after the guard. Use `steps > 0 ? 38 : 40`
  for the synthesized key (emits `setle`).
- Order the switch cases left/right/up/down (`37, 39, 38, 40`) so the block
  layout and `SelectItem` tail merge match the reference jump table.

Naming recheck: the canonical decorated symbol
`?Input@RansackTransfer@@UAEHHHH@Z` confirms
`int Input(int event, int wParam, int lParam)`. No reference RANSACK DLL
string contains `Input` or its parameter names; the semantic names `event`,
`wParam`, `lParam`, `wheel`, `steps`, `count`, `key` are retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK --skip-build`
reports `.text 0x1562a bytes on both sides`; reccmp reports
`RansackTransfer::Input (0x10009c20) is 100.00% similar to the original`,
Accuracy **91.49%**, Progress **91.49%**, Implemented **196 / 196**, 151/196
perfect function rows, datacmp 710 variables / 0 issues, vtables 10/10 100%,
`verexp` empty; `method_queue.py refresh` drops the row from the queue.

## RansackPath::GetRectKey functional identity and matching closure (2026-12-23, closed 2026-12-26)

REA IDA at `0x1000C3B0` (403 bytes) and the reconstructed source are
functionally identical: read the INI value, run `ResolveTemplate` and
`ResolveApp`, expand `$` placeholders with the language folder, parse four
ints with `sscanf("%d,%d,%d,%d")`, and scale `left`/`top` plus `left+width` /
`top+height` by `scaleX`/`scaleY`. The row is now **100.00% raw** (was 99.27%
raw, 72.20% earlier) and drops out of the method queue.

Source-shape details required for the reference codegen:

- Put `expanded[outCount] = 0` inside both the `$` and the normal branch (same
  shape as the 100% `ReadKey`/`GetKey` getters); a shared tail store emits a
  different branch layout.
- Use `if (strlen(m_value) + 1 != 0)` rather than comparing against `-1`, so
  VC6 emits `inc ecx; jz` as in the reference.
- Leave the four `sscanf` destination ints uninitialized (`int left, top,
  width, height;`); the reference has no zero stores before the call.
- Use the local alias `char *localizedKey = m_value;` and `char ch = localizedKey[in];` (the
  same shape as the 100% `GetKey`/`GetKeyInto`/`GetIntList` siblings). This
  makes VC6 emit the reference loop load `8a 04 1a` (`mov al, [edx+ebx]`,
  base `edx`, index `ebx`) instead of `8a 04 13` (`mov al, [ebx+edx]`, base
  `ebx`, index `edx`), closing the last byte of the function.

Naming recheck: the canonical decorated symbol
`?GetRectKey@RansackPath@@QAEXPBD0PAHMM@Z` confirms
`void GetRectKey(const char *app, const char *key, int *out, float scaleX,
float scaleY)`. No reference RANSACK DLL string contains `GetRectKey` or its
parameter names; the semantic names `app`, `key`, `out`, `scaleX`, `scaleY`,
`expanded`, `outCount`, `in`, `ch`, `localizedKey`, `left`, `top`, `width`, `height`
are retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK --skip-build`
reports `.text 0x1551a bytes on both sides`; reccmp reports
`RansackPath::GetRectKey (0x1000c3b0) is 100.00% similar to the original`,
Accuracy **99.71%**, Progress **99.71%**, Implemented **196 / 196**, 187/196
raw perfect function rows, datacmp 711 variables / 0 issues, vtables 10/10
100%, `verexp` empty; `method_queue.py refresh` drops the row from the queue.

## RansackPath::GetKeyInto functional identity and naming recheck (2026-12-23)

REA IDA at `0x1000C250` (343 bytes) and the reconstructed source are
functionally identical: read the INI value into `m_value` with
`GetPrivateProfileStringA(app, key, g_getKeyDefault, m_value, 0x1000, m_dir)`,
run `ResolveTemplate(m_value)` and `ResolveApp(app, m_value)`, expand each `$`
in `m_value` into the local `expanded` buffer by appending `m_language`
(updating `outCount` with `strlen(expanded)`) or copying the ordinary
character, terminate the expanded string in both branches, copy `expanded`
back to `m_value` with `strcpy`, then unescape literal `\n` sequences from
`m_value` into `source` and return `ResolveTemplate(source)`. The row is now
**100.00%** (was 71.04%).

The remaining differences were source-shape details matching the 100% `GetKey`
sibling:

- Replace the `do`/`while` plus `strlen(m_value) != (unsigned int)-1` guard
  with `for (unsigned int in = 0; in < strlen(m_value) + 1; ++in)`, which
  reproduces the reference `dec ecx; mov [esp+0x14], edx; inc ecx; je` guard
  and the per-iteration spill/reload of `in` around the inlined `strcat`.
- Use the local alias `char *localizedKey = m_value;` for `localizedKey[in]`, producing the
  reference `mov al, [edx+ebx]` SIB encoding and the matching inlined `strcpy`
  register choice (`eax` count instead of `edx`).
- Keep `expanded[outCount] = 0;` in both the `$` branch and the character
  branch; this reproduces the duplicated branch stores and lets the compiler
  keep `this` spilled as in the reference (rather than the shared tail store
  that also added a reload block).

Naming recheck: the canonical decorated symbol
`?GetKeyInto@RansackPath@@QAEPBDPBD0PAD@Z` confirms
`const char *__thiscall (const char *, const char *, char *)`. No reference
RANSACK DLL ASCII or UTF-16 string contains `GetKeyInto` or `RansackPath`; the
only `source` bytes are inside lowercase `resource\...` path literals. The
semantic `app`/`key`/`source` parameter names are retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK --skip-build`
reports `.text 0x1562a bytes on both sides`; reccmp reports
`RansackPath::GetKeyInto (0x1000c250) is 100.00% similar to the original`,
Accuracy **91.78%**, Progress **91.78%**, Implemented **196 / 196**, 152/196
raw perfect function rows, datacmp 710 variables / 0 issues, vtables 10/10
100%, `verexp` empty; `method_queue.py refresh` drops the row from the queue.

## RansackFont::RansackFont functional identity and naming recheck (2026-12-23)

REA IDA at `0x1000D470` (230 bytes) and the reconstructed source are
functionally identical: store the `VAPI *` parameter in `m_api`, obtain
`m_api2d` through `m_api->GetService(m_api->GetLayerId(), 1)`, reject a null
`m_api` or `m_api2d` with the `OutputDebugStringA` error, otherwise allocate
the `0x1300`-byte `RansackPath` with `g_strFontsIni`,
`g_strResourceIni` and `g_fontLanguage`, zero `m_tail.fontCount`, set
`m_scale = 1.0f`, create the 5x5 sprite surface, fetch its DC, select
`MM_TEXT`, store `unk_18 = 0x74`, `unk_1C = 0x45`, `unk_20 = 0x16` and clear
`m_hasAvg`, then return `this`. The row is now **100.00%** (was 70.27%).

The remaining difference was the receiver expression for the service lookup:
using the `api` parameter in `api->GetService(api->GetLayerId(), 1)` let VC6
keep `api` live in callee-saved `EDI` across the `GetLayerId` call, forcing an
extra `EBP` save and rotating the zero/vtable registers. Replacing both uses
with `m_api->...` matches the reference reloads of `m_api` (`mov ecx,[esi]`)
after the first call and restores the reference register allocation
(`ebx` zero, `edi` vtable, `ecx` API receiver, no `ebp` frame), closing every
instruction.

Naming recheck: the canonical decorated symbol
`??0RansackFont@@QAE@PAVVAPI@@PAVAPI2D@@@Z` confirms
`RansackFont::RansackFont(VAPI *, API2D *)` (`__thiscall`). No reference
RANSACK DLL string contains `RansackFont`, `api` or `api2d`; the semantic
parameter names are retained (the second `API2D *` parameter is unused by the
constructor body, as in the reference).

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK` reports
`.text 0x1562a bytes on both sides`; reccmp reports
`RansackFont::RansackFont (0x1000d470) is 100.00% similar to the original`,
Accuracy **91.93%**, Progress **91.93%**, Implemented **196 / 196**, 153/196
raw perfect function rows, datacmp 710 variables / 0 issues, vtables 10/10
100%, `verexp` empty; `method_queue.py refresh` drops the row from the queue.

## RansackFont::GetFont functional identity and naming recheck (2026-12-24)

REA IDA at `0x1000D5E0` (602 bytes) and the reconstructed source are
functionally identical: return -1 for a null `faceName`, copy the face name into
the temporary buffer, read the optional `%f,%d,%d,%s` font override from
`m_path->GetKey(info->language, faceName)` when `GetGameConfig()` returns a
config, compute `height = (int)(size * scale * fontScale)` in single precision,
scan `m_tail.fontCount` entries for a matching height and case-insensitive face
name, otherwise create the font with `CreateFontA`, copy the entry face name,
lowercase and compare it with `g_strBoldFontName` ("seadogs"), measure all 256
character widths through `GetTextExtentPoint32A` (substituting 5 only when the
measured width is zero), clear glyph widths 10/13, restore the old font and
increment `m_tail.fontCount`. The row is now **100.00%** (was 69.78%).

The remaining differences were source-shape details mirroring the verified
`MAP_FONT`/`TWN_FONT`/`MenuFont` siblings:

- swap the scale declarations so `float fontScale = 1.0f;` is followed by
  `float scale = m_scale;`, and use the single-precision height product
  `int height = (int)(size * scale * fontScale);` instead of the double-cast
  form;
- reload `m_tail.fontCount` directly in the scan guard and loop condition, and
  increment `m_tail.fontCount = m_tail.fontCount + 1;` at the end, removing the
  cached `count` local;
- nest `_strcmpi(_strlwr(entry->faceName), g_strBoldFontName)` instead of
  holding a `lower` local, restoring the reference argument-push order around
  the inlined `strcpy`;
- make `RANSACK_FONT_GLYPH::cx` `unsigned int` (as in `MAP_FONT_GLYPH` and
  `TWN_FONT_GLYPH`) and write each measured width directly through the
  contiguous `m_fonts[index].glyphs[ch].cx` layout for all 256 glyphs, so VC6
  emits the reference `test eax,eax; mov [esi],eax; ja` zero-width test and the
  linear `esi += 0xC` glyph loop instead of the split `ch < 251` branches.

Naming recheck: the canonical decorated symbol
`?GetFont@RansackFont@@QAEHPADH@Z` confirms
`int __thiscall RansackFont::GetFont(char *, int)`. No reference RANSACK DLL
ASCII or UTF-16 string contains `RansackFont`, `GetFont`, or `faceName`, so the
semantic names are retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK` reports
`.text 0x1560a bytes on both sides`; reccmp reports
`RansackFont::GetFont (0x1000d5e0) is 100.00% similar to the original`,
Accuracy **92.09%**, Progress **92.09%**, Implemented **196 / 196**, 154/196
raw perfect function rows, datacmp 710 variables / 0 issues, vtables 10/10
100%, `verexp` empty; `method_queue.py refresh` drops the row from the queue.

## RansackControl::RansackControl functional identity and naming recheck (2026-12-24)

REA IDA at `0x1000A8C0` (76 bytes) and the reconstructed source are functionally
identical: store zero to `m_dragAccum`, `m_flags`, `m_state` and `m_userData`;
store `-1` to `m_id` and `m_type`; store `1` to `m_enabled` and
`m_inputActive`; set the `RansackControl` vftable; store `80` to
`m_repeatPeriod` and `0xCEFFFF` to `m_color`; clear `m_title` with `rep stosd`;
and return `this`. The row is now **100.00%** (was 69.57%).

The remaining difference was VC6 register allocation and scheduling: with the
four zero stores before the `-1` stores, our build reused `eax` for `-1` and
hoisted `mov ecx, 0x20` and `lea edi, [edx+0xfc]` to the prologue. Moving
`m_userData = 0` between `m_id = -1` and `m_type = -1` in source keeps the zero
value live across the `-1` definition while the scheduler still emits all four
zero stores together, reproducing the reference `or ecx, -1`, register roles,
store order, vftable placement and memset sequence exactly. This is the same
source shape verified for the sibling `TWN_CONTROL::TWN_CONTROL` constructor.

Naming recheck: the canonical decorated symbol `??0RansackControl@@QAE@XZ`
confirms `RansackControl::RansackControl()` (`__thiscall`). No reference
RANSACK DLL string contains `RansackControl`, and the semantic field names are
retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK` reports
`.text 0x1560a bytes on both sides`; reccmp reports
`RansackControl::RansackControl (0x1000a8c0) is 100.00% similar to the
original`, Accuracy **92.24%**, Progress **92.24%**, Implemented **196 / 196**,
155/196 raw perfect function rows, datacmp 710 variables / 0 issues,
vtables 10/10 100%, `verexp` empty; `method_queue.py refresh` drops the row
from the queue.

## RansackFont::ClipBlit functional identity and naming recheck (2026-12-24)

REA IDA at `0x1000D330` (103 instructions, 313 bytes) and the reconstructed
source are functionally identical: reject a negative surface, fetch the sprite
bounds with `GetSpriteRect`, derive the destination rectangle left/top/width/
height and the source right/left/bottom/top, compute the single-precision
`scaleX`/`scaleY` ratios, then clip a negative destination left/top by moving
the source left/top and clip an overflowing right/bottom edge against the
sprite bounds while updating the source rectangle. The row is now **100.00%**
(was 69.57%).

The remaining differences were the source shape already proven by the 100%
sibling `TWN_FONT::ClipBlit`/`MAP_FONT::ClipBlit` rows:

- Use `float` for both ratios (`fild`/`fidiv` single-precision sequence instead
  of the double `fild`/`fild`/`fdivp` sequence) and single-precision
  expressions in all four clip branches, with no double casts.
- Drop the reconstructed extra `dstBottom`, `originalDstLeft`, `rightOffset`
  and `bottomOffset` locals; derive `destHeight` directly from
  `dstRect->bottom - dstRect->top` and write the right/bottom offsets inline
  as `(destLeft + destWidth - bounds.right)` /
  `(destTop + destHeight - bounds.bottom)`. Declaring `destLeft`, `destTop`,
  `destWidth`, `destHeight`, then `srcRight`, `srcLeft`, `scaleX`, `srcBottom`,
  `srcTop`, `scaleY` restores the reference stack slots, register allocation
  (`edx` keeps `destLeft`) and every branch instruction order.

Naming recheck: the canonical decorated symbol
`?ClipBlit@RansackFont@@QAEXHPAUtagRECT@@0@Z` confirms
`void __thiscall (int, RECT *, RECT *)`. No reference RANSACK DLL string
contains `ClipBlit`, `srcRect`, `dstRect` or the local names; the semantic
names are retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK` reports
`.text 0x1560a bytes on both sides`; reccmp reports
`RansackFont::ClipBlit (0x1000d330) is 100.00% similar to the original`,
Accuracy **92.40%**, Progress **92.40%**, Implemented **196 / 196**, datacmp
710 variables / 0 issues, vtables 10/10 100%, `verexp` empty;
`method_queue.py refresh` drops the row from the queue.

## RansackEntity::Init queue recheck (2026-12-24)

REA IDA `0x10002410` (`sub_10002410`, 1381 bytes) confirms the earlier
functional identity and naming recheck: the body initializes the API, 2D and
sound globals, screen rect/surface/scale, paths, world, font, window objects,
image tables and slider assets as documented in the 2026-12-23 section. The
canonical decorated symbol remains `?Init@RansackEntity@@UAEKPAX@Z`; no
reference RANSACK DLL string contains `Init`.

A fresh `SD1_TC=rtm` rebuild reports `.text 0x1560a bytes on both sides`,
`RansackEntity::Init (0x10002410) is 100.00% similar to the original`,
Accuracy **92.40%**, Progress **92.40%**, Implemented **196 / 196**, datacmp
710 variables / 0 issues, vtables 10/10 100%, `verexp` empty, and annotation
lint clean; `method_queue.py refresh` drops the row from the queue.

## RansackTransferShipDescNotify functional identity and naming recheck (2026-12-24)

REA IDA at `0x1000A520` (312 bytes) and the reconstructed source are functionally
identical: mark `transfer->m_redraw = 1`, blit the panel rect from the transfer
background surface, save `panel->m_rect.top`, measure the `"ABCD"` line height,
clamp the line count to the visible line count, compute the vertically centred
offset, and draw each visible line from `m_topLine` through
`m_topLine + m_visibleLines` with `strncpy`/termination and the `"%s"` format
(the ship description uses left alignment `x = m_rect.left` and flags `0, 1`).
The loop returns the `yOffset` value only when the initial visible-range test
fails; after any iteration it returns `m_topLine + m_visibleLines`. The row is
now **100.00%** (was 98.04%).

The only remaining difference was the loop-tail load order: the reference loads
`m_topLine` into EAX and `m_visibleLines` into EDX before `add eax, edx`, while
our build loaded the two same-base fields swapped. Introducing the local alias
`RansackTextPanel *edit = panel;` and addressing the panel through `edit`
throughout (the same source shape already proven on the 100% sibling
`RansackTransferEditNotify`) gives the alias local a distinct symbol id and
restores the reference operand/load order, closing every instruction and the
0x10C frame layout.

Naming recheck: the canonical decorated symbol
`?RansackTransferShipDescNotify@@YIHPAVRansackTextPanel@@PAVRansackTransfer@@@Z`
confirms `int __fastcall (RansackTextPanel *, RansackTransfer *)`. No reference
RANSACK DLL ASCII or UTF-16 string contains `RansackTransferShipDescNotify`,
`RansackTextPanel` or `RansackTransfer`, so the semantic `panel`/`transfer`
parameter names are retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK --skip-build`
reports `.text 0x1560a bytes on both sides`; reccmp reports
`RansackTransferShipDescNotify (0x1000a520) is 100.00% similar to the original`,
Accuracy **92.42%**, Progress **92.42%**, Implemented **196 / 196**, datacmp
710 variables / 0 issues, vtables 10/10 100%, `verexp` empty;
`method_queue.py refresh` drops the row from the queue.

## RansackPath::GetIntList functional identity and naming recheck (2026-12-24)

REA IDA at `0x1000C550` (339 bytes) and the reconstructed source are now
instruction-for-instruction identical: read the key into `m_value` with
`GetPrivateProfileStringA(app, key, g_getKeyDefault, m_value, 0x1000, m_dir)`,
run `ResolveTemplate(m_value)` and `ResolveApp(app, m_value)`, expand `$` in
`m_value` into the local `expanded` buffer by appending `m_language` and
updating `outCount` or copying the ordinary character with its terminator,
copy `expanded` back to `m_value`, parse
`sscanf(m_value, "%d,%d,%d,%d,%s", &left, &top, &width, &height, trailing)`
using the fourth stack argument as the `%s` destination, and write
`out[0] = left`, `out[1] = top`, `out[2] = width + left`,
`out[3] = height + top`. The row is now **100.00%** (was 69.57%).

The remaining differences were source-shape details already proven by the
100% sibling `RansackPath::GetKey`:

- Use the same expansion loop shape: `char *localizedKey = m_value;` and
  `for (unsigned int in = 0; in < strlen(m_value) + 1; ++in)` with
  `expanded[outCount] = 0` in both branches. This restores the reference
  `xor edx,edx` / stored `in` slot / `inc ecx; je` guard and the
  `[edx + ebx]` SIB encoding, and removes the extra `this` spill.
- Leave `left`, `top`, `width` and `height` uninitialized before `sscanf`
  (the reference has no zero stores) and pass `(char *)trailingDest` directly,
  so the compiler emits the reference argument-push sequence and post-call
  store order without extra temporaries or `add esp` placement.
- Keep the `m_value` null guard, whose `test ebx,ebx; je` jumps directly to
  the `sscanf` block, matching the reference branch layout.

Naming recheck: the canonical decorated symbol
`?GetIntList@RansackPath@@QAEXPBD0PAHH@Z` confirms
`void __thiscall RansackPath::GetIntList(const char *, const char *, int *, int)`.
No reference RANSACK DLL ASCII or UTF-16 string contains `GetIntList`,
`RansackPath` or the parameter names; the semantic `app`, `key`, `out` and
`trailingDest` names are retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK --skip-build`
reports `.text 0x1560a bytes on both sides`; reccmp reports
`RansackPath::GetIntList (0x1000c550) is 100.00% similar to the original`,
Accuracy **92.57%**, Progress **92.57%**, Implemented **196 / 196**, datacmp
710 variables / 0 issues, vtables 10/10 100%, `verexp` empty;
`method_queue.py refresh` drops the row from the queue.

## RansackTextPanel::HandleKey functional identity and naming recheck (2026-12-24)

REA IDA at `0x1000B640` (`sub_1000B640`, 461 bytes) and the reconstructed
source are functionally identical: on `VK_DELETE` clear a pending clear flag
and its first text byte, compute `strlen`, and when the cursor is before the
end shift the tail with `memcpy(..., 4094 - m_cursor)`; on `VK_BACK` clear the
pending flag/text/cursor, reject an empty text, and either terminate the last
byte or shift the tail left; clamp `m_cursor` at zero on `VK_LEFT` and at the
text length on `VK_RIGHT`; set `m_result = 1` on `VK_RETURN`; clear the flag
and redraw on `VK_END`/`VK_HOME`/`VK_UP`/`VK_DOWN` and the default arm. The row
is now **100.00%** (was 68.16%).

The reference body is byte-for-byte the same 461-byte shape as the verified
`TOWN` sibling `TWN_TEXTPANEL::HandleKey` (`0x1000E4F0`), and the previous
`int` declaration added explicit returns and reordered the switch arms. The
source now mirrors the TOWN void helper shape: declare `HandleKey` `void`
(the only call site discards the value and the reference performs no return
materialisation), order the arms `46, 37, 39, 13, 35/36/38/40, 8, default`,
use `break`-terminated arms with the shared default redraw, keep the
`result = m_cursor - 1; m_cursor = result;` backspace tail, and use the
`result != length` memcpy fall-through condition.

Naming recheck: the updated decorated symbol is
`?HandleKey@RansackTextPanel@@QAEXH@Z` (`void __thiscall (int)`) after the
return-type correction; the catalogue marker was updated to the same PDB
symbol. No reference RANSACK DLL ASCII or UTF-16 string contains `HandleKey`
or `RansackTextPanel`; `key` is a semantic parameter name and is retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK` reports
`.text 0x155fa bytes on both sides`; reccmp reports
`RansackTextPanel::HandleKey (0x1000b640) is 100.00% similar to the original`,
Accuracy **92.73%**, Progress **92.73%**, Implemented **196 / 196**, perfect
function rows **160 / 196**, datacmp 710 variables / 0 issues, vtables 10/10
100%, `verexp` empty, annotation lint clean; `method_queue.py refresh` drops
the row from the queue.

## RansackTransferShopDescNotify functional identity and exact match (2026-12-24; closed 2026-12-26)

REA IDA at `0x1000A660` (`sub_1000A660`, 311 bytes) and the reconstructed
source are functionally identical: set `transfer->m_redraw = 1`, blit the panel
rect from the transfer background surface, save `panel->m_rect.top`, measure
the `"ABCD"` line height, clamp the line count to the visible line count,
compute the vertically centred offset from the panel bottom and top, and draw
each visible line from `m_topLine` through `m_topLine + m_visibleLines` with
`strncpy`/termination and the `"%s"` format (right-aligned at
`m_rect.right`, flags `2, 1`). The loop returns `result` (initialised to
`m_topLine + visible`, then assigned the `RansackDrawText` result per drawn
line).

The former adjacent load-pair residue was resolved by writing the clamp as a
single minimum expression and reading `panel->m_visibleLines` directly for the
vertical bound: `int lines = panel->m_lineCount > panel->m_visibleLines ?
panel->m_visibleLines : panel->m_lineCount;`. VC6 emits both the early
`m_lineCount`/`m_visibleLines` pair and the loop-tail `m_topLine`/`m_visibleLines`
pair in the reference order, closing the row at **100.00%** (raw and effective).

Naming recheck: the canonical decorated symbol
`?RansackTransferShopDescNotify@@YIHPAVRansackTextPanel@@PAVRansackTransfer@@@Z`
confirms `int __fastcall (RansackTextPanel *, RansackTransfer *)`. No reference
RANSACK DLL ASCII or UTF-16 string contains `RansackTransferShopDescNotify`,
`RansackTextPanel` or `RansackTransfer`, so the semantic `panel`/`transfer`
parameter names are retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK` reports
`.text 0x1551a bytes on both sides`; reccmp reports
`RansackTransferShopDescNotify (0x1000a660) is 100.00% similar to the original`,
Accuracy **99.71%**, Progress **99.71%**, Implemented **196 / 196**, perfect
function rows **188 / 196**, datacmp 711 variables / 0 issues, vtables 10/10
100%, `verexp` empty; `method_queue.py refresh` drops the row from the queue.

## RansackDrawText functional identity and matching closure (2026-12-24)

REA IDA at `0x1000D840` (1024 bytes) and the reconstructed source are
functionally identical: format the varargs text, resolve the font id and
measure the text, create the text sprite and doubled scaled sprite, apply the
four alignment offsets, blend the text into the scaled surface with `DrawTextA`,
then blit and release both sprites. The row is now **100.00%** (was 66.77%).

The reference body is the same 1024-byte shape as the verified sibling
`TWN_DrawText` (`0x10010790`) and `MapDrawText`/`MenuDrawText`, so mirroring the
TWN source closed every instruction:

- Drop the separate `result` local so `fontId = font->GetFont(face, size)`
  stays in `edi` and failure paths keep the reference leftover `eax`; the
  function intentionally falls off the end on failure paths like the sibling.
- Copy `renderRect = measuredRect` before `textRect = measuredRect` and scale
  the copied rect in place (`right -= left; left = 0; bottom -= top; top = 0;
  right += right; bottom += bottom`), restoring the `/Od` frame-slot order
  (`renderRect` at `+0x38`, `renderSurface` at `+0x4c`,
  `sourceRect`/`destRect` at `+0x64`/`+0x74`) and the `sub`/`add reg,reg`
  sequence.
- Declare `w` before `centerVertically` before `hgt`, matching the reference
  stack slots.
- Branch on `(flags & bit) != 0` while still storing the same mask in the
  `align*`/`center*` locals, restoring the reference `mov eax,[flags]` reloads
  instead of VC6 caching `flags` in `ecx`.

Naming recheck: the canonical decorated symbol
`?RansackDrawText@@YAJPAVRansackFont@@PADHHHHHHKPBDZZ` confirms
`long __cdecl RansackDrawText(RansackFont *, char *, int, int, int, int, int,
int, COLORREF, const char *, ...)`. No reference RANSACK DLL ASCII or UTF-16
string contains `RansackDrawText`, `RansackFont` or any local parameter name,
so the semantic names are retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK` reports
`.text 0x155fa bytes on both sides`; reccmp reports
`RansackDrawText (0x1000d840) is 100.00% similar to the original`,
Accuracy **93.07%**, Progress **93.07%**, Implemented **196 / 196**, perfect
function rows **161 / 196**, datacmp 710 variables / 0 issues, vtables 10/10
100%, `verexp` empty; `method_queue.py refresh` drops the row from the queue.

## RansackButton::Process functional identity and matching closure (2026-12-24)

REA IDA at `0x1000ABB0` (576 bytes) and the reconstructed source are
functionally identical: reject a disabled control; dispatch `WM_TIMER`,
`WM_MOUSEMOVE`, `WM_LBUTTONDOWN` and `WM_LBUTTONUP`; on `WM_TIMER` compute the
drag quotient/remainder from `m_dragOffset`/`m_repeatPeriod`, special-case the
`-300` remainder as step 1, accumulate drag while the cursor is inside and
call `Update`; on `WM_MOUSEMOVE` derive the normalized hover state from
`PtInRect`/`m_dragging`, apply the style bit when entering state 1, call
`Update` on state changes and while dragging in states 1/2; on
`WM_LBUTTONDOWN` store the drag offsets, seed the `-300` accumulator and
offset, play the UI sound when available and recurse into message 512; on
`WM_LBUTTONUP` set `m_result` and update when inside while dragging, recurse
with message 512 and clear `m_dragging`. The row is now **100.00%** (was
66.28%).

The remaining differences were source-shape details:

- Case block order must follow the reference layout:
  `WM_LBUTTONUP` (case 514), `WM_LBUTTONDOWN` (513), `WM_MOUSEMOVE` (512),
  `WM_TIMER` (275). Reordering the switch cases aligns all four blocks and the
  jump table.
- `WM_TIMER` uses `m_dragOffset = dragOffset - dragSteps * repeatPeriod;`
  instead of `%`, reproducing the single `idiv` plus `imul`/`sub` remainder;
  the branch is written as `if (dragSteps > 0)` with the `m_dragStep = 0`
  else arm after the block so VC6 emits `jle` to the trailing zero store.
- `WM_MOUSEMOVE` normalizes the hover state with `(inside != 0)` in both arms
  of the `m_dragging` ternary (reference `setnz` + `inc`), and clears hover
  with `if (hover == 1) { if (!(m_flags & 2)) hover = 0; }` (reference
  `test byte ptr [esi+0x28], 2; jnz; xor eax, eax`), not a boolean assignment
  that VC6 folds into `shr`/`and`.

Naming recheck: the canonical decorated symbol
`?Process@RansackButton@@UAEHPAUtagPOINT@@HHH@Z` confirms
`int __thiscall RansackButton::Process(POINT *, int, int, int)`. No reference
RANSACK DLL ASCII or UTF-16 string contains `RansackButton`, `Process` or the
parameter names, so the existing semantic `cursorPoint`, `msg`, `wParam`, `lParam`
names are retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK` reports
`.text 0x1566a bytes on both sides`; reccmp reports
`RansackButton::Process (0x1000abb0) is 100.00% similar to the original`,
Accuracy **93.55%**, Progress **93.55%**, Implemented **196 / 196**, perfect
function rows **163 / 196**, datacmp 710 variables / 0 issues, vtables 10/10
100%, `verexp` empty; `method_queue.py refresh` drops the row from the queue.

## RansackTransfer::Create functional identity and signature correction (2026-12-24)

REA IDA at `0x10008160` (3202 bytes) and the reconstructed source are
functionally identical: it creates the `Ransack2D` overlay, loads and blits
the transfer background, parses the title/button/text descriptors, loads the
seven scaled coordinate values, expands the three message templates, opens
`goods.idf`/`islands_x.idf`, builds the island class bitmask and the 32 item
records with their localized names/descriptions/prices/images, creates the
scroll box and remaining text controls, reads the rects and `t_%d` type
formats, and creates the 1x1 pixel surface.

Source-shape fixes that close the row at **100.00%** (was 65.66%):

- The reference creates the three `Create()` virtuals as `void`: the bodies
  end after `RansackCreateButton` / `GetRectKey` / `RansackCreateSurface`
  without setting a return value, and `RansackShipExchange::Create` had an
  extra `mov eax, [m_shipSpriteRect.bottom]` from the previous `int` source.
  `RansackWindowBase::Create`, the three overrides, and the three catalogue
  symbols now use `...@@UAEXXZ`; `RansackWindow::Create` stays 100.00% and
  `RansackShipExchange::Create` rises 64.73% -> 65.04%.
- `m_screenRect` uses the `RECT` copy from `&g_screenLeft` and passes the
  global rect to `RansackBlitRect`; the redundant local `RECT`/`key`/`r2d`
  locals are gone. Query `g_gameInfo` inline instead of keeping a `locale`
  pointer (`TransferLocaleOverlay(g_gameInfo)->m_language`), and initialize
  `classValue`/`parsedPrice` without the dead `= 0` stores.
- The button surface resets are `memset(buttonState->surfaces, 0xFF, sizeof(...))`
  (VC6 expands to the reference `add eax,0x54` plus four `or edx,-1` stores),
  the title/type loops keep their local loop shape, the item loop uses one
  `itemIndex` plus `m_itemCount = 0;` before it, the coordinate scale is
  `m_x = (int)(m_x * g_uiScaleX)` (not a `double` cast), and the item fields
  index `m_items[itemIndex]` directly.
- The island class-mask block declares `int bit = 0;` with `classMask`, uses
  `TransferIslandOverlay(g_ownShip)->m_islandName` inline, and assigns the
  `oneByOne` rect in `left, right, top, bottom` order; this reproduces the
  reference register allocation (`xor eax,eax`/`test eax,eax`/`ebx` bit
  counter) and the final store order.

Measured with `SD1_TC=rtm`: `RansackTransfer::Create (0x10008160) is 100.00%
similar to the original`, Accuracy **93.73%**, Progress **93.73%**, Implemented
**196 / 196**, perfect function rows **164 / 196**; datacmp 710 variables /
0 issues, vtables 10/10 100%, `verexp` empty; `method_queue.py refresh` drops
the row from the queue.

## RansackShipExchange::Create functional identity and matching closure (2026-12-24)

REA IDA at `0x10006530` (2491 bytes) and the reconstructed source are
functionally identical: it allocates the `Ransack2D` overlay, gets the host
VAPI, loads and blits the ship-exchange background, creates the help/stat text
panels and the nine buttons, parses the title/stat descriptors and `s_ship%d`
slots, scales `m_shipRect`, reads the localized ship names/descriptions into
`m_shipNames`/`m_shipDescriptions`, creates the two columns of percent/HP/
repair/upgrade text panels, expands the change/buy/prize/get-ship button
templates, reads `shipsprite_rect` and sets `g_clearTargetHullOnExit`.

Source-shape fixes that close the row at **100.00%** (was 65.04%):

- Use the reference `RECT` struct copy
  `m_screenRect = *reinterpret_cast<RECT *>(&g_screenLeft);` (as in
  `RansackTransfer::Create`), reproducing the four-dword copy and the frame
  offset for the following surface creation.
- Remove the `RansackWorld *world` and `const char *language` locals from
  the ship name/description loops and read `g_worldData`/`g_gameInfo`
  directly in the loop condition and body. This eliminates the two stack
  spills, restores the reference `sub esp, 0x274` frame, and yields the
  reference `ebp`/`esi` induction-variable split and register rotation
  for the rest of the function.

Naming recheck: the canonical decorated symbol is
`?Create@RansackShipExchange@@UAEXXZ`, matching the void virtual override;
no reference RANSACK DLL ASCII or UTF-16 string mentions the method or its
parameter names, and the method takes no parameters.

Measured with `SD1_TC=rtm`: reccmp reports
`RansackShipExchange::Create (0x10006530) is 100.00% similar to the original`,
Accuracy **93.91%**, Progress **93.91%**, Implemented **196 / 196**, perfect
function rows **165 / 196**; `method_queue.py refresh` drops the row from the
queue.

## RansackEntity::ProcessMessage functional identity and switch layout (2026-12-24)

REA IDA at `0x10002E50` (295 bytes) and the reconstructed source are
functionally identical: a null message returns 0; otherwise it copies the
`MESSAGE_HEAD` into a local, calls `g_uiManager.UiNotify(pData)`, dispatches
`head.type == 23` (restore master volume to 1.0, `SetupCursor(1, 0)`, set
`g_screenSwitchPending = 1` and `g_requestedScreen = 0`, activate the window at
`g_screenWindows[g_activeScreen]` when the active screen index is non-negative,
and set the transfer window's `+0xE890` flag to 1) and
`head.type == 2001` (store the payload word at `+0x10` into `g_targetShip`,
return 1 if it is null, clear bit 1 of the target's `m_state` at `+0xAC`, send
the dispatcher case `21/5/0/g_strLl/2011` when `g_dispatch` is present and
`m_profile.m_isPlayer != 2`, reload `g_targetShip`, and zero the first three
`m_ship.m_goods` entries), then returns 1.

Source-shape fixes that close the row at **effective 100.00%** (was 63.22%):

- Replacing the early-return `if` chain with `switch (head.type)` over
  `case 23:` and `case 2001:` (both ending in `break;`, one trailing
  `return 1;`) reproduces the reference block layout: `cmp edi, 0x17; je case23;
  cmp edi, 0x7d1; jne common_return; case2001; case23; common_return`, the
  deferred `push edi` after the null-message branch, and the separate `case
  2001` epilogue. The old `if` chain placed the type-23 block inline and
  changed the branch and epilogue layout.

Naming recheck: the canonical decorated symbol is
`?ProcessMessage@RansackEntity@@UAEKPAE@Z` (`dword __thiscall
RansackEntity::ProcessMessage(LPBYTE)`). No reference RANSACK DLL ASCII or
UTF-16 string contains `RansackEntity`, `ProcessMessage` or `pData`; the four
`Ransack*` strings are UI text keys (`#RansackMoneyFound#`,
`#RansackItemFound#`, `#RansackMoreItemFound#` and related), so the existing
canonical method and `pData` parameter names are retained.

Raw closure (2026-12-26): the single 98.84% residue was the reference `pop edi`
position between the `m_goods[1]` and `m_goods[2]` stores. Removing the local
`target` reassignment and addressing the three goods stores directly through
`reinterpret_cast<PLAYER *>(g_targetShip)` (the same global reload after the
dispatcher call, but a direct global access in each store expression)
reproduces the reference instruction stream exactly, including the `pop edi`
placement. reccmp reports `RansackEntity::ProcessMessage(unsigned char *)
(0x10002e50) is 100.00% similar to the original`; the row is no longer in the
method queue. Re-measured with `SD1_TC=rtm`: `.text 0x1551a bytes on both
sides`, Accuracy **99.71%**, Progress **99.71%**, Implemented **100.00%
(196 / 196)**, perfect function rows **189 / 196**.

## RANSACK_UI_MANAGER::RANSACK_UI_MANAGER functional identity and matching closure (2026-12-24)

REA IDA at `0x1000EBD0` (20 bytes) matches the reconstructed source: the
constructor is the trivial memberwise initialization of `count` (0x44) = 0,
`active` (0x48) = -1, `pressed` (0x4C) = -1, then `redrawAll` (0x40) = 0, and
returns `this` (`mov eax, ecx`). The reference stores them in that exact order
with the two constants materialized once (`xor edx, edx` / `or ecx, -1`).

The only mismatch was the source assignment order (`redrawAll`, `count`,
`active`, `pressed`). Reordering the member assignments to `count = 0;
active = -1; pressed = -1; redrawAll = 0;` reproduces the reference instruction
stream exactly; the row closes at **100.00%** (was 62.50%).

Naming recheck: the canonical decorated symbol
`??0RANSACK_UI_MANAGER@@QAE@XZ` confirms
`RANSACK_UI_MANAGER::RANSACK_UI_MANAGER()`; no reference RANSACK DLL ASCII or
UTF-16 string contains `RANSACK_UI_MANAGER`, `redrawAll`, `count`, `active` or
`pressed`, so the semantic field names are retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK` reports
`.text 0x1561a bytes on both sides`; reccmp reports
`RANSACK_UI_MANAGER::RANSACK_UI_MANAGER (0x1000ebd0) is 100.00% similar to
the original`, Accuracy **94.29%**, Progress **94.29%**, Implemented
**196 / 196**, perfect function rows **166 / 196**.

## RANSACK_FLEET_OVERLAY::RemoveSlot functional identity and naming recheck (2026-12-24)

REA IDA at `0x10002280` (74 bytes) and the reconstructed source are functionally
identical: reject a null ship pointer with `3`; scan `m_reserve[0..5]` for the
matching ship pointer, returning `-1` when the scan is exhausted; retain the
reference's dead `slot < 0` check; clear the matched slot and return `0`. The
row is now **100.00%** (was 62.07%).

The remaining difference was the loop shape. Writing the scan as
`while (m_reserve[slot] != ship)` let VC6 rotate the loop and hoist the first
array element into `EDI`, adding a `push/pop edi` pair and loading the element
instead of comparing memory directly. The reference shape is an unconditional
loop with the match test as an early `break`:

```cpp
int slot = 0;
while (true)
{
    if (m_reserve[slot] == ship)
        break;
    if (++slot >= 6)
        return -1;
}
```

This reproduces the reference prologue (`push esi` only), the
`lea edx,[ecx+0xa40]` / `cmp [edx],esi` scan loop with `inc eax; add edx,4;
cmp eax,6; jl`, the `or eax,-1` exhaustion return, and the `test eax,eax`
found-path check.

Naming recheck: the canonical decorated symbol
`?RemoveSlot@RANSACK_FLEET_OVERLAY@@QAEHPAX@Z` confirms
`int __thiscall RANSACK_FLEET_OVERLAY::RemoveSlot(void *)`. No reference
RANSACK DLL ASCII or UTF-16 string contains `RemoveSlot`,
`RANSACK_FLEET_OVERLAY`, `shipPtr` or `m_reserve`, so the semantic parameter
name is retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK --skip-build`
reports `.text 0x1560a bytes on both sides`; reccmp reports
`RANSACK_FLEET_OVERLAY::RemoveSlot (0x10002280) is 100.00% similar to the
original`, Accuracy **94.48%**, Progress **94.48%**, Implemented **196 / 196**,
perfect function rows **167 / 196**, datacmp 710 variables / 0 issues, vtables
10/10 100%, `verexp` empty; `method_queue.py refresh` drops the row from the
queue.

## RANSACK_UI_MANAGER::UiDispatch exact match (2026-12-26)

REA IDA disassembly at `0x1000ef50` (554 bytes, `0x1000ef50..0x1000f17a`)
confirms the reconstruction is functionally identical: reject `count <= 0`
with 1; clear `pressed` on `WM_LBUTTONDOWN`; refresh the cursor with
`RansackGetCursor`; scan widgets for the first containing rect or modal window,
then override the hit with `active` and independently with `pressed` when
`active < 0 && pressed >= 0 && event != WM_MOUSEMOVE`; reject when
`widgets[0]->m_modal && hit != 0`; dispatch the virtual
`Input(event, wParam, lParam)` on a valid hit; and handle `switch (event)` cases
`WM_LBUTTONDOWN` (refresh cursor, scan, `UiBringToFront`, refresh cursor,
scan, set `active`) and `WM_LBUTTONUP` (`pressed = active; active = -1`).

The row closed from raw 73.17% to **100.00%** (empty diff, 205 instructions)
with two source-shape fixes:

- The first scan uses a resolved `int hit` alongside the scan counter `index`:
  `int index = 0; int hit;` with `hit = index` in the `count > 0` branch and
  `hit = -1` otherwise; the `active`/`pressed` overrides, modal check and
  `Input` call use `hit`. This reproduces the reference `ebx` index / `edi`
  pointer coloring and the `jle` targeting the shared `or ebx,-1` exhaustion
  block while keeping the array-indexed scan shape.
- `WM_LBUTTONUP` writes `this->pressed = this->active; this->active = -1;`
  directly instead of staging a local `active` temporary, which restores the
  reference `ecx` temporary and the caller-saved register roles in the two
  later `WM_LBUTTONDOWN` scans.

Naming recheck: decorated symbol `?UiDispatch@RANSACK_UI_MANAGER@@QAEHHHH@Z`
confirms `int __thiscall RANSACK_UI_MANAGER::UiDispatch(int, int, int)`; no
reference RANSACK DLL ASCII or UTF-16 string contains `UiDispatch`,
`RANSACK_UI_MANAGER`, `event`, `wParam` or `lParam`, and the canonical symbol
confirms the signature, so semantic names (including `hit`) are retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK` reports
`.text 0x1551a bytes on both sides`; reccmp reports
`RANSACK_UI_MANAGER::UiDispatch (0x1000ef50) is 100.00% similar to the
original`, Accuracy **99.71%**, Progress **99.71%**, Implemented **196 / 196**,
exact function rows **190 / 196**, datacmp 711 variables / 0 issues, vtables
10/10 100%, `verexp` empty; `method_queue.py refresh --matching` drops the row
from the queue.

## RansackTransfer::Render functional identity and naming recheck (2026-12-24)

REA IDA at `0x100093E0` (553 bytes) and the reconstructed source are now
instruction-for-instruction identical with no diff: set the font average state
to `(hasAvg=1, 160, 129, 95)`, measure `"WICKED"` with the panel font name and
size into `outWidth`/`outHeight`, create the title sprite of width
`(LONG)(g_uiScaleX * 800.0f)` and height `outHeight * (itemCount + 1)`
(releasing the previous title surface when non-negative), draw every goods row
at the three text columns with `fontSize` for the two name draws and
`fontSize + 2` for both the own-ship and target-ship quantity draws, set the
description panel from the selected item, and restore `g_ransackFont->m_hasAvg
= 1` before returning the font pointer. The row is now **100.00%** (was
61.59%).

A functional discrepancy was also fixed: the third `RansackDrawText` call
(own-ship on-board quantity) must use `fontSize + 2`, matching the reference
`mov eax,[fontSize]; add eax,2` and the fourth call; the source previously
passed bare `fontSize`. The matching source shape then followed from the
reference stack frame and register roles: keep the local `fontSize` (spilled at
`[esp+0]`), leave `outWidth`/`outHeight` uninitialized (the measure call writes
them), declare `RECT rect` before the `fontName`/`fontSize` locals so VC6 emits the
`lea ebx,[eax+0x7c]` load after the four zero stores, and use a plain
`for (int i = 0; i < m_itemCount; ++i)` without an outer `if` so the index
initialization stays before the `jle` and `EBP` holds the `0x560` goods offset.

Naming recheck: the canonical decorated symbol
`?Render@RansackTransfer@@QAEPAVRansackFont@@XZ` confirms
`RansackFont *__thiscall RansackTransfer::Render()`. No reference RANSACK DLL
ASCII or UTF-16 string contains `RansackTransfer`, `Render`, `fontSize`,
`outWidth`, `outHeight` or `fontName`; the semantic local names are retained.

Measured with `SD1_TC=rtm`: `build.ps1 -Target RANSACK` and
`build_debug_vc6.py --target RANSACK` report `.text 0x155fa bytes on both
sides`; reccmp reports `RansackTransfer::Render (0x100093e0) is 100.00%
similar to the original` with an empty diff, Accuracy **94.87%**, Progress
**94.87%**, Implemented **196 / 196**, exact function rows **168 / 196** (173
effective 100.00% rows), datacmp 710 variables / 0 issues, vtables 10/10 100%,
`verexp` empty, annotation lint clean, blindspots `gap-unexplained 0` / blind 0 /
0 Ghidra-only, structure audit 0 strong; `method_queue.py refresh` drops the
row from the queue.

## RansackCreateTextBox functional identity and SIB residue (2026-12-24)

REA IDA at `0x100049E0` (660 bytes) and Ghidra at the same address confirm
the reconstruction is functionally identical: parse `%d,%d,%d,%d` from the
path key into `selector,xCoord,yCoord,bottomCoord`, fetch the scroll
up/down sprite rects, choose the horizontal offset (`-0.6f` for selector -2,
`rectA.right + 0.6f` otherwise), scale `xCoord/yCoord/bottomCoord` into
`xPos/yPos/bottom`, derive `top = yPos + 1 + rectA.bottom` and
`height = bottom - top`, fill the `UI_EDITBOX_LAYOUT` fields and box rect,
create the edit box with page size 10, offset the copied scroll rects and
attach the edit-box buttons, then fetch the three decor sprite rects for
selector -1 / three alternate rects for selector -2 and fill the background
rect for selector >= 0. The row is now **99.50%** (was 60.50%).

The matching source shape came from the reference frame and schedule: call
`sscanf(g_ransackPath->GetKey(app, key), ...)` inline (no `text` local),
declare `float offset` after the two `GetSpriteRect` calls, interleave the
layout stores with the x87 coordinate conversions in the reference order, and
use `box.bottom = top + layout->height`. The four decor descriptor offsets
differed because the three decor RECTs were function-scope locals reused
across both branches; declaring three block-local RECTs inside each `if`
reproduces the reference's three shared 0x60/0x70/0x80 descriptor slots and
removes all four offset diffs.

Remaining residue: one instruction in 200, `top = yPos + 1 + rectA.bottom`,
at `0x10004AC3`: reference `lea ecx, [ebx + ecx + 1]`, ours
`lea ecx, [ecx + ebx + 1]`. The operands, registers (`ebx = yPos`,
`ecx = rectA.bottom`, destination `ecx`), displacement and semantics are
identical; only the SIB base/index encoding order is swapped. Source-shape
probes (all operand/parenthesis orders, split assignments/`top++`,
`layout->top` assignment chains, casts, unsigned/short types, local/struct/
declaration/name/ordering variants) do not change the VC6 `/Og` operand-order
tie. The clean source is retained with this compiler tie-break residue.

Naming recheck: the canonical decorated symbol
`?RansackCreateTextBox@@YIHPBD0PAXPAVRansack2D@@H1HH@Z` confirms the
signature. No reference RANSACK DLL ASCII or UTF-16 string contains
`RansackCreateTextBox`, the local names or `decor`; semantic names are
retained.

Measured with `SD1_TC=rtm`: `build.ps1 -Target RANSACK` and
`build_debug_vc6.py --target RANSACK --skip-build` report `.text 0x155fa bytes
on both sides`; reccmp reports RansackCreateTextBox 99.50% with one `lea`
operand-order difference, Accuracy **95.07%**, Progress **95.07%**,
Implemented **196 / 196**, exact function rows **168 / 196** (174 effective
100.00% rows), datacmp 710 variables / 0 issues, vtables 10/10 100%, `verexp`
empty; `method_queue.py refresh` drops the row as effective 100.00% with the
single SIB encoding residue documented above.

## RansackTransfer::UpdateRow functional identity and scheduling residue (2026-12-25)

REA IDA/Ghidra at `0x10009610` (436 bytes) and the reconstructed source are
functionally identical: measure `g_strDigits` with the panel font, fetch the
pixel-surface rect, build each row rect at `m_xShipOnBoard - width` and
`m_xShopStore - width` with `itemIndex * height` y offset, blit the pixel
surface through `DrawSpriteBlend` twice, then draw the own-ship and target-ship
goods counts with `fontSize + 2` through `RansackDrawText`. The row is now
**92.09%** (was 60.14%).

The reference frame is `0x38`: outWidth/outHeight at `-0x34/-0x38`, the
operation `RECT rect` at `-0x30..-0x21`, a 16-byte local at `-0x20..-0x11` whose
`right`/`bottom` fields (`-0x18/-0x14`) hold the measured width/height, and
`surfaceRect` at `-0x10..-0x1`. Modeling that local as `RECT sizeRect` whose
`right`/`bottom` are copied into `rect` reproduces the reference stack frame,
all local slots, all writes, calls and both rect offsets; the second rect
setup and the remainder of the body are instruction-for-instruction identical.

Remaining residue: only the first rect setup's instruction schedule/register
allocation (18 vs 22 instructions, 92.09% matching). The reference loads
outWidth/outHeight into EDX/EAX, stores `sizeRect.right`, zeroes `rect.top` in
EDI before `itemIndex` reaches EDI, copies outHeight to EDX before `imul`, and
reloads `sizeRect.right` into ECX for `rect.right`; our VC6 `/Og` build keeps
outWidth in ECX, zeroes rect.left/top together in EDX after `imul`, and defers
the width stores into the OffsetRect push shadow. All operands, offsets,
stores, calls and branches are present; source-assignment-order, declaration
order, struct-copy/aggregate/temporary/dx-dy variants and the TOWN
`TWN_TRADE::DrawRowAdjust` sibling (which has the same reference schedule)
show the same compiler canonicalization. The clean source is retained with
this scheduling residue.

Naming recheck: the canonical decorated symbol
`?UpdateRow@RansackTransfer@@QAEHHH@Z` confirms
`int __thiscall (int, int)`. No reference RANSACK DLL ASCII or UTF-16 string
contains `UpdateRow`, `RansackTransfer`, `sizeRect`, `outWidth`, `outHeight` or
`itemIndex`; semantic local names are retained.

Measured with `SD1_TC=rtm`: `build.ps1 -Target RANSACK` and
`build_debug_vc6.py --target RANSACK` report `.text 0x155fa bytes on both
sides`; reccmp reports RansackTransfer::UpdateRow 92.09%, Accuracy
**95.24%**, Progress **95.24%**, Implemented **196 / 196**, exact function rows
**168 / 196**, datacmp 710 variables / 0 issues, vtables 10/10 100%, `verexp`
empty; `method_queue.py refresh` leaves the row below 100% and it is marked
`done` in the method queue.

## RansackWindowButtonNotify functional identity and closure (2026-12-25)

REA IDA at `0x10001EF0` (255 bytes) and the reconstructed source are
functionally identical: save the current button state and clicked flag, clear
`m_result`, advance `m_currentButton` to the matching `m_buttonOrder` entry
when `state == 1`, blit `m_slots[m_id].m_surfaces[state]`, invoke the window
callback / `g_uiManager.UiRemove(win)` for button ids 0..4 when clicked, and
set `m_redraw = 1`.

The key reference-shape fact is that the function is declared `int` but has
**no return statement** in the original; it intentionally falls off the end and
returns the leftover EAX (clicked flag or `UiRemove` result). Because `clicked`
then has only one post-call use, VC6's `prune_low_use_live_ranges` demotes it
to its stack home, which restores the reference register assignment (state in
EBX, clicked at `[esp+0xc]`, id in loop-local EBP), the single
`mov eax,[esp+0xc]; test eax,eax` guard, and the exact switch tail. No
`volatile` or dummy locals are used; the `#pragma warning(push/disable 4716/pop)`
wrapper only suppresses the missing-return diagnostic, like the sibling
`RansackWindowEditNotify`. The row is now **100.00%** (was 60.00%).

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK --skip-build`
reports `.text 0x155fa bytes on both sides`; reccmp reports
`RansackWindowButtonNotify (0x10001ef0) is 100.00% similar to the original`,
Accuracy **95.44%**, Progress **95.44%**, Implemented **196 / 196**, perfect
function rows **169 / 196**, datacmp 710 variables / 0 issues, vtables 10/10
100%, `verexp` empty; `method_queue.py refresh` drops the row from the queue.

## RansackPath::ResolveApp functional identity and register residue (2026-12-25)

REA IDA at `0x1000BDB0` (624 bytes) and the reconstructed source are
functionally identical: clear `destination`, scan `source` for the opening `@`
marker, append the literal prefix with `strncat`, inline-split the token text
into `keyName` up to `&g_appDelimiter` with the shared null/`remaining--`
helper shape, read `GetPrivateProfileStringA(app, keyName, g_readKeyDefault,
returned, 0x400, m_dir)`, run recursive `ResolveTemplate(returned)` and
`ResolveApp(app, returned)`, expand every `$` in `returned` from `m_language`
into `expanded`, copy back with `strcpy(returned, expanded)`, append to
`destination`, scan `next` with the second `@` marker
(`0x10019B64`), append the trailing `segment`, and finish with the inlined
`strcpy(source, destination)`. The row is now **82.85%** (was 59.91%).

The remaining differences were source/data shape details:

- Added the missing second `@` global `g_strAt_2` at `0x10019B64`
  (`0_data.cpp`, `RANSACK_strings.h`, catalogue `GLOBAL`), matching the distinct
  reference marker used by the loop continuation.
- Replaced the manual split and `memcpy` result pair with the reference-shaped
  file-local `__inline SplitPathToken` helper (`if (!source || !out || !delim)`,
  `remaining--` loop, `remaining > 0 ? source + 1 : source`) and the `do { ... } while
  (cursor);` loop with `segment = next` before the profile read, the
  `strlen(returned) + 1 != 0` guard, the `if (returned)` block around the
  expansion and `strcpy`, and the unconditional tail `strcat(destination,
  returned)`; this made the helper, recursive calls, expansion loop, tail
  copy and all branches/calls instruction-identical.

Remaining residue is the same VC6 register-coloring tie-break documented for
`TWN_PATH::ResolveApp` and `MenuPath::ResolveApp`: the reference keeps `this`
in `ebx` and spills `next`/`segment` to the two scalar slots, while our build
spills `this` and keeps `next` in `ebx` (also shrink-wrapping `push ebx` past
the early no-token return). Helper declaration forms, local declaration/scope
order, loop forms and aliases were checked against TOWN/MENU and all
canonicalize to the same spill choice.

Naming recheck: the canonical decorated symbol
`?ResolveApp@RansackPath@@QAEPBDPBDPAD@Z` confirms
`const char *__thiscall RansackPath::ResolveApp(const char *, char *)`. No
reference RANSACK DLL ASCII or UTF-16 string contains `ResolveApp`,
`RansackPath`, `SplitPathToken`, `segment`, `next` or `expanded`; the semantic
names are retained.

Measured with `SD1_TC=rtm`: `build.ps1 -Target RANSACK` and
`build_debug_vc6.py --target RANSACK --skip-build` report
`.text 0x1560a bytes on both sides`; reccmp reports
`RansackPath::ResolveApp (0x1000bdb0) is 82.85% similar to the original`,
Accuracy **95.56%**, Progress **95.56%**, Implemented **196 / 196**, perfect
function rows **169 / 196**, datacmp 711 variables / 0 issues, vtables 10/10
100%, `verexp` empty; `method_queue.py refresh` leaves the row below 100% and
it is marked `done` in the method queue.

## RansackPath::ResolveTemplate functional identity and matching closure (2026-12-25)

REA IDA at `0x1000BC00` (384 bytes) and the reconstructed source are
functionally identical: reject a missing `#` token, otherwise loop
`strncat(destination, segment, token - segment - 1)` and split the key name
with the inlined `SplitPathToken` helper (null checks on token/key/delimiter,
`strlen`-bounded `remaining--` scan, terminator write and `remaining > 0`
advance), read `GetPrivateProfileStringA`, append `returned`, find the next
`#`, append the trailing segment, and finish with the inlined
`strcpy(source, destination)` whose copy length remains in `eax`. The row is
now **100.00%** (was 58.06%).

The reference body is the same 384-byte shape as the verified TOWN sibling
`TWN_PATH::ResolveTemplate` (`0x1000EAC0`), so mirroring that source closed
every instruction:

- Replace the manual key-split block with the existing file-local
  `SplitPathToken(cursor, keyName, &g_templateDelimiter)` helper and use the TOWN
  loop shape `const char *cursor = RansackFindToken(...); if (cursor) { do { ...
  const char *next = SplitPathToken(...); segment = next; ... cursor =
  RansackFindToken(segment, g_strHash_2); } while (cursor); ... strcpy(...); }`.
  The local `next` and `if (cursor)` loop make VC6 spill `this` into the
  `[esp+4]` frame slot, allocate the `0xc04` frame, keep `cursor` in `edi` and
  `segment` in `ebp`, shrink-wrap `push ebx`/`push esi` past the no-token
  exit, and reproduce the reference `strncat`/`strcat`/`strcpy` register
  roles and shared epilogue.
- Correct the reconstructed return types from reference behavior (the same
  correction applied to the TOWN sibling): `ResolveTemplate` is `void` (the
  reference body has no return materialization; callers see the leftover
  `strcpy` count in `eax`), and `GetKeyInto` is `void` as well. The catalogue
  symbols are updated to `?ResolveTemplate@RansackPath@@QAEXPAD@Z` and
  `?GetKeyInto@RansackPath@@QAEXPBD0PAD@Z`. `RansackShipExchange::UpdateShipInfo`
  drops its obsolete `return (int)GetKeyInto(...)` cast and falls through to
  its reference epilogue (C4715 mirrors the reference leftover `eax`); both
  `GetKeyInto` and `UpdateShipInfo` remain **100.00%**.

Naming recheck: no reference RANSACK DLL ASCII or UTF-16 string contains
`ResolveTemplate`, `GetKeyInto`, `RansackPath`, `SplitPathToken`, `segment`,
`next`, `keyName`, `destination` or `returned`; the semantic names and the
corrected void signatures are retained.

Measured with `SD1_TC=rtm`: `build.ps1 -Target RANSACK` and
`build_debug_vc6.py --target RANSACK --skip-build` report
`.text 0x155ea bytes on both sides`; reccmp reports
`RansackPath::ResolveTemplate (0x1000bc00) is 100.00% similar to the original`,
Accuracy **95.98%**, Progress **95.98%**, Implemented **196 / 196**,
datacmp 711 variables / 0 issues, vtables 10/10 100%, `verexp` empty,
annotation lint clean; `method_queue.py refresh` drops the row from the queue.

## RANSACK_FLEET_OVERLAY::AddShip functional identity and matching closure (2026-12-25)

REA IDA at `0x100021C0` (177 bytes) and the reconstructed source are
functionally identical: reject a null ship with `3`; scan `m_ships[0..6]`
until the first empty slot, returning `2` when all slots are occupied; load
the ship's old fleet, store the ship in the free slot, and when the old fleet
exists scan its `m_ships[0..6]` for the ship, shift the following entries down
by one slot, clear slot 6, then set `ship->m_fleet = m_leader` and return `0`.
The row is now **100.00%** (was 58.91%).

The reference loop shapes are:

- the first scan is an unconditional `while (true)` loop with an early
  `if (!m_ships[slot - 1]) break;` and the overflow return after the increment;
- the old-fleet scan is a counted `while (oldSlot < 8)` loop whose match branch
  performs the shift/clear and `break`s. Moving the shift and clear into the
  match branch (instead of a post-loop `if (oldSlot < 8)`) lets VC6 shrink-wrap
  `push edi` into the found block, place the tail assignment in `ecx` on both
  return paths, and reproduce the reference `jl` scan latch with the exact
  instruction stream.

Naming recheck: the canonical decorated symbol
`?AddShip@RANSACK_FLEET_OVERLAY@@QAEHPAX@Z` confirms
`int __thiscall RANSACK_FLEET_OVERLAY::AddShip(void *)`. No reference RANSACK
DLL ASCII or UTF-16 string contains `AddShip`, `RANSACK_FLEET_OVERLAY`,
`shipPtr`, `oldFleet`, `oldSlot` or `m_ships`; the semantic names are retained.

Measured with `SD1_TC=rtm`: `build.ps1 -Target RANSACK` and
`build_debug_vc6.py --target RANSACK --skip-build` report
`.text 0x155fa bytes on both sides`; reccmp reports
`RANSACK_FLEET_OVERLAY::AddShip (0x100021c0) is 100.00% similar to the
original`, Accuracy **95.77%**, Progress **95.77%**, Implemented **196 / 196**,
perfect function rows **170 / 196**, datacmp 711 variables / 0 issues, vtables
10/10 100%, `verexp` empty; `method_queue.py refresh` drops the row from the
queue.

## Ransack2D::AttachEditBoxButtons functional identity and matching closure (2026-12-25)

REA IDA at `0x1000C9B0` (377 bytes) and the reconstructed source are
functionally identical: reject a null edit box; scan `m_widgets[0..m_widgetCount)`
for the edit box and return when not found; create the scroll-up
`RansackButton` with `state` and `flags | 0x10`, call `Setup(0, upRect, ...,
RansackNoopCallback, edit)`, release it on failure, register it in `m_widgets`
with `m_type = 0` and store it in `edit->m_scrollUp`; call `SetSize(60)` on the
stored pointer (even when creation failed, matching the reference null
dereference documented in `docs/original-engine-bugs.md`); then repeat the
same sequence for the scroll-down button (`Setup(1, downRect, ...)`,
`edit->m_scrollDown`). The row is now **100.00%** (was 56.45%).

The remaining differences were resolved by restoring the reference source
shape used by the MENU sibling: keep a separate `createdUp`/`createdDown`
local for the result of `new` and a `up`/`down` result local initialized to 0
and assigned in both arms (`up = 0` on failure, `up = createdUp` on success).
VC6 then colors `this` to ESI, `createdUp` to EDI, the final `up` to ECX, and
keeps `edit` in EBP and the flags in EBX, giving the reference registration
store, the direct `mov ecx, edi` before `SetSize`, and the two epilogues.
The callback still resolves to the same folded empty body.

Naming recheck: the canonical decorated symbol
`?AttachEditBoxButtons@Ransack2D@@QAEXPAVRansackEditBox@@PAUtagRECT@@1HH@Z`
confirms `void __thiscall Ransack2D::AttachEditBoxButtons(RansackEditBox *,
RECT *, RECT *, int, int)`. No reference RANSACK DLL ASCII or UTF-16 string
contains `AttachEditBoxButtons`, `extraFlags`, `upRect`, `downRect`, `scrollUp` or
`scrollDown`; the semantic names are retained.

Measured with `SD1_TC=rtm`: `build.ps1 -Target RANSACK` and
`build_debug_vc6.py --target RANSACK` report `.text 0x1561a bytes on both
sides`; reccmp reports `Ransack2D::AttachEditBoxButtons (0x1000c9b0) is
100.00% similar to the original`, Accuracy **96.20%**, Progress **96.20%**,
Implemented **196 / 196**, perfect function rows **172 / 196**, datacmp 711
variables / 0 issues, vtables 10/10 100%, `verexp` empty;
`method_queue.py refresh` drops the row from the queue.

## RansackTransfer::RenderList functional identity and matching closure (2026-12-25)

REA IDA at `0x100097D0` (805 bytes, 247 instructions) and the reconstructed
source are now instruction-for-instruction identical: blit the ship and shop
item panels from the background with `RansackBlitScaled`, read the title
surface bounds, measure `"WICKED"` for the row height, iterate rows from
`m_scrollBox->m_scrollPos` through `+ m_editShipTovars->m_visibleLines`, clamp
to `m_itemCount`, compute `rowY` from the panel top and scroll offset, refresh
the selected-row highlight on both panels with `RansackBlitRect`, choose the
ship/shop item text colours from the own/target cargo flags and draw the name,
count and store texts through four `RansackDrawText` calls, blit the selected
item image after the loop, update `m_slots[1]` and `m_slots[2]`, and set
`m_redraw = 1`. The row is now **100.00%** (was 52.76%).

Source-shape details required for the reference codegen:

- Use `m_editShipTovars` directly for the panel fields, and leave
  `outWidth`/`outHeight` uninitialized before `RansackMeasureText`.
- Keep the loop's `titleRect.top`/`bottom` assignments (`row * outHeight`,
  `(row + 1) * outHeight`) after the `rowY` computation; they reproduce the
  reference loop induction and the address-taken `titleRect` stores without
  disturbing the `rowY` schedule.
- Assign `fontName` before `fontSize` so VC6 colors `EBP = fontSize`,
  spills `fontName`, and uses `EBX = row` and the shrink-wrapped loop `EDI`.
- Order the highlight rectangle stores `left`, `right`, `bottom`, `top` in
  both panels to match the reference store schedule.
- Match the reference epilogue by having no explicit `return` (the reference
  leaves the `Update()` result in EAX and stores `m_redraw` after the second
  call); the canonical symbol returns `int`, so wrap the body in
  `#pragma warning(push/disable 4716/pop)` to suppress VC6's missing-return
  diagnostic without changing codegen.

Naming recheck: the canonical decorated symbol
`?RenderList@RansackTransfer@@QAEHXZ` confirms
`int __thiscall RansackTransfer::RenderList()`. No reference RANSACK DLL ASCII
or UTF-16 string contains `RenderList`, `RansackTransfer`, or the local names,
so the semantic names are retained.

Measured with `SD1_TC=rtm`: `build.ps1 -Target RANSACK` and
`build_debug_vc6.py --target RANSACK --skip-build` report `.text 0x1563a bytes
on both sides`; reccmp reports `RansackTransfer::RenderList (0x100097d0) is
100.00% similar to the original`, Accuracy **96.44%**, Progress **96.44%**,
Implemented **196 / 196**, perfect function rows **173 / 196**, datacmp 711
variables / 0 issues, vtables 10/10 100%, `verexp` empty, annotation lint
clean; `method_queue.py refresh` drops the row from the queue.

## RansackShipExchangeButtonNotify functional identity and matching closure (2026-12-25)

REA IDA at `0x10007BC0` (883 bytes) and the reconstructed source are now
instruction-for-instruction identical: save `clicked = (m_result == 1)` and
`dragStep = m_dragStep`, clear both fields, blit
`m_buttonSlots[id].m_surfaces[state]` at the button rect, then if
`clicked || dragStep` switch on the button id: cases 7/8 scroll the description
panel top line and `Update()`, 4/5 call `UpdateShipDisplay` for own/target,
3 computes the rank-based limit and opens the swap confirmation or calls
`SwapShips()`, 0 sets edit-help text or switches to screen 15, 2 switches to
screen 0, and 6 handles the take-prize confirmation or host chain: `BuildChainList`
+ `GetEntity` owner fixup, prize state/ship/rig/extras copy, disable button 6,
`g_targetShip` reassignment, `RemoveSlot`/`AddShip`, crew rebalance across
the two ships, nation copy, and the `0x669`/`0x0E` messages; then
`m_redraw = 1`. The row is now **100.00%** (was 51.23%).

Source-shape details required for the reference codegen:

- Keep `clicked` before `dragStep` and `if (clicked || dragStep)` so the
  reference allocates `self` to EBX, `dragStep` to EBP, `clicked` to EDI and
  reserves a 4-byte `push ecx` frame for `count`.
- Leave `count` uninitialized before `BuildChainList` (the reference passes
  `&count` with no zero store) and guard the loop with `if (ids)`; the `for`
  loop supplies the count test.
- After `SetEnabledState(0)` assign `g_targetShip` from
  `static_cast<PLAYER *>(g_ownShip)->m_prizeShip` and use the global for the
  post-call pointer so VC6 reloads it after `RemoveSlot`/`AddShip`; use direct
  `reinterpret_cast<RANSACK_FLEET_OVERLAY *>(g_ownShip)` calls instead of a
  local `fleet` that stayed live across both calls.
- After `AddShip`, bind the short-lived `prizeShip`/`ownShip` locals and write
  the crew rebalance as `ownShip->m_ship.m_crewCur += prizeShip->m_ship.m_crewCur - prizeShip->m_ship.m_minCrew;`
  before `prizeShip->m_ship.m_crewCur = prizeShip->m_ship.m_minCrew;`,
  reproducing the reference `sub ecx, edx; add edi, ecx` and store order.

Naming recheck: the canonical decorated symbol
`?RansackShipExchangeButtonNotify@@YIXPAVRansackButton@@PAVRansackShipExchange@@@Z`
confirms `void __fastcall (RansackButton *, RansackShipExchange *)`. No
reference RANSACK DLL ASCII or UTF-16 string contains the function name,
parameter names or descriptive local names; semantic names are retained.

Measured with `SD1_TC=rtm`: `build.ps1 -Target RANSACK` and
`build_debug_vc6.py --target RANSACK --skip-build` report `.text 0x1562a bytes
on both sides`; reccmp reports `RansackShipExchangeButtonNotify (0x10007bc0) is
100.00% similar to the original`, Accuracy **96.69%**, Progress **96.69%**,
Implemented **196 / 196**, perfect function rows **174 / 196**, datacmp 711
variables / 0 issues, vtables 10/10 100%, `verexp` empty, annotation lint
clean; `method_queue.py refresh` drops the row from the queue.

## RansackTransferButtonNotify functional identity and matching closure (2026-12-25)

REA IDA at `0x1000A170` (557 bytes) and the reconstructed source are now
instruction-for-instruction identical: save `clicked = (m_result == 1)` and
`dragStep = m_dragStep`, clear both fields, blit the button surface at the
button rect, reset `m_hover = -1` and update the hovered button id for state 1
(ids 0, 3 and 4), then if `clicked || dragStep != 0` switch on the button id:
cases 8/10 and 9/11 scroll with `Input(256, 38/40, 0)` and return, case 7 walks
the cargo weight loop and calls `AdjustItem` for available shop goods under
capacity, cases 1/2 call `AdjustItem(+-dragStep, m_selectedIndex)` and return,
case 0 switches to screen 15, case 5 switches to screen 1, and default falls
through to `m_redraw = 1`.

The row is **100.00%** (was 50.65%). Source-shape details required for the
reference codegen:

- Case 5 calls `RansackSwitchScreen(1)` through a `screen` local initialized
  to 1 and changed to 15 in case 0; the shared call tail reuses the 1 loaded
  for the state comparison. Case order in the source follows the reference
  block order (8/10, 9/11, 7, 1, 2, 0/5, default).
- In the case-7 weight loop, test `m_type != 1` in the integer branch first
  (weight * goods) and the float branch with `(float)m_weight * m_goods *
  0.05f`.
- Keep `state = button->m_state` and initialize `id` from
  `(state == 1) ? button->m_id : transfer->m_hover` before the hover guard;
  this makes VC6 color `button` to ESI and `transfer` to EDI, reproduce the
  entry schedule, and keep the case-7 commutative operand order (reference
  loads weight from `[esi]` before multiplying `[ebx]`).

Naming recheck: the canonical decorated symbol
`?RansackTransferButtonNotify@@YIXPAVRansackButton@@PAVRansackTransfer@@@Z`
confirms `void __fastcall (RansackButton *, RansackTransfer *)`. No reference
RANSACK DLL ASCII or UTF-16 string contains `RansackTransferButtonNotify`,
`RansackButton`, `RansackTransfer`, `dragStep`, `clicked`, `screen` or
`state`; semantic names are retained.

Measured with `SD1_TC=rtm`: `build.ps1 -Target RANSACK` and
`build_debug_vc6.py --target RANSACK --skip-build` report `.text 0x1562a bytes
on both sides`; reccmp reports `RansackTransferButtonNotify (0x1000a170) is
100.00% similar to the original`, Accuracy **96.94%**, Progress **96.94%**,
Implemented **196 / 196**, perfect function rows **175 / 196**, datacmp 711
variables / 0 issues, vtables 10/10 100%, `verexp` empty, annotation lint
clean; `method_queue.py refresh` drops the row from the queue.

## RansackEntity::Execute functional identity and closure (2026-12-26)

REA IDA at `0x10002BA0` (555 bytes) and the reconstructed source are
functionally identical: reject a missing `g_targetShip`; lazily bind
`g_ownShip` from `m_owner` (offset `0x50`) and reject null; cache
`g_goldPtr` to `player->m_profile.m_items[0]` (`0x1D4`), copy the profile
title (`0x178`) with `strcpy` to `g_strJonhGorynuch`, store `g_playerRankNum`
from `m_profile.m_rankNum` (`0x1CC`) and `g_crewCurPtr` from
`m_ship.m_crewCur` (`0x52C`); scan `g_worldData->m_ships[i].filename` against
the own-ship model (`0x4F8`) and target-ship model, recording `-1` for an
empty list or a missing ship; when `g_requestedScreen == 15`, clear the target
hull (`0x51C`) if `g_clearTargetHullOnExit` is set, send dispatch message
`3002/5/0/0` and return `1`; when a screen switch is pending, remove the
active window if one is active, add the requested window, clear the pending
flag and store the requested screen index; then read the cursor, blit the
background, forward `delta` to `UiMouseMove`, update
`g_lastFrameDelta`/`g_secondAccumulator`/`g_frameCounter`, and when the
accumulator reaches 1000 store the frame count to `g_framesPerSecond` and
clear the accumulator and frame counter; finally return `1`.

The row closed at **100.00%** (was 91.88%) by restoring the reference helper
call shape: both scans are `RansackFindShipIndex(player)` and
`RansackFindShipIndex(g_targetShip)`, with the helper definition in
`i_entity.cpp` (same TU as `Execute`) so VC6 inlines both copies. This emits
the reference own-scan layout (null path first, shared success tail before the
loop, `jne` to the nonnull loop), the target-scan register roles (`edi` index,
`esi` byte offset) and the `g_targetShipIndex` store before `pop edi`; other
TUs keep out-of-line calls to the helper.
The earlier source-shape fixes retained in the body are:

- Store `g_playerRankNum` before `g_crewCurPtr`, matching the reference
  `lea [edx+0x52C]` before the inline `strcpy` tail and the rank load/store
  after it.
- Keep the helper's for-loop scan (`for (int i = 0; i <
  g_worldData->m_shipCount; ++i)`) with early returns for a null object and a
  match; when inlined this yields the reference pre-loop count guard, shared
  `-1` failure block and single-match exit.
- Merge the screen-switch test into the reference
  `if ((int)g_activeScreen < 0 || active window is active)` form with a
  guarded `UiRemove` before the shared `UiAdd` tail.
- Replace the temporary `frames`/`underLimit` locals with direct
  `g_lastFrameDelta`, `g_secondAccumulator += delta`,
  `g_frameCounter++` and `if ((int)g_secondAccumulator >= 1000)` statements,
  and keep the `g_requestedScreen == 15` test as a plain comparison (the
  reference compares the global in memory, and the same register allocation
  reproduces the screen-switch tail).

Naming recheck: the canonical decorated symbol
`?Execute@RansackEntity@@UAEKK@Z` confirms `dword __thiscall (dword)`; the
helper symbol `?RansackFindShipIndex@@YIHPBX@Z` confirms
`int __fastcall (const void *)`. No reference RANSACK DLL ASCII or UTF-16
string contains `RansackEntity`, `Execute` or `delta`, so the semantic
method/parameter names are retained.

Measured with `SD1_TC=rtm`: `build.ps1 -Target RANSACK` and
`build_debug_vc6.py --target RANSACK --skip-build` report `.text 0x1552a bytes
on both sides`; reccmp reports `RansackEntity::Execute (0x10002ba0) is 100.00%
similar to the original`, Accuracy **99.82%**, Progress **99.82%**,
Implemented **100.00% (196 / 196)**, perfect function rows 193 / 196, datacmp
711 variables / 0 issues, vtables 10/10 100%, `verexp` empty, annotation lint
clean.

## RansackFont::BlendSurfaces exact match (2026-12-25)

- Functional identity checked against REA IDA disassembly `0x1000d090`
  (659 bytes): `LockSprite` source/destination, `GetSpriteRect` byte pitches,
  flipped-screen 565 vs 555 shift/mask and `m_avgR/G/B` fill-color selection,
  then the two-row 16-bit lane blend loop (`(p0 | p1) != 0`, fill zero 16-bit
  lanes, low/high/green channel averages, two source rows per destination row)
  and both `UnlockSprite` calls. The reference body is byte-for-byte the same
  hand-written pixel-loop assembly as the verified `TWN_FONT::BlendSurfaces`
  (`0x1000ffe0`), `MenuFont::BlendSurfaces` (`0x10010800`) and
  `FONT::BlendSurfaces` bodies (only the global addresses differ); the
  fill-color C part now uses the same branch form as the TOWN/INTRODUCTION
  siblings (`if (!m_hasAvg) ... else ...`) and the pixel loop is the
  reference-matching `__asm` block under the user-approved 2026-12-25
  inline-assembly exception (same as `TWN_FONT::BlendSurfaces`,
  `MenuFont::BlendSurfaces`, `FONT::BlendSurfaces` and `MENU`
  `SaveSurfaceAsTga`; see `AGENTS.md` rule 4). No `#pragma optimize` is needed
  because inline assembly itself disables `/Oy` frame-pointer omission and
  reproduces the reference EBP frame, register allocation and spills. The
  RANSACK global and field names are retained (`g_srcPitch`, `g_dstPitch`,
  `g_blendShift`, `g_blendGreenMask`, `g_blendFillColor`, `g_blendWidth`,
  `g_blendHeight`, `g_blendRow`, `g_blendCol`, `g_blendPixel0`,
  `g_blendPixel1`, `m_avgR/G/B`, `m_hasAvg`).
- `RansackFont::BlendSurfaces` is now **100.00%** and drops out of the method
  queue; re-measured RANSACK Accuracy/Progress **97.76% / 97.76%**, Implemented
  **196 / 196**, perfect function rows **177 / 196**, `.text` parity
  `0x155aa bytes on both sides`, `datacmp` 711 variables / 0 issues, 10/10
  vtables 100%, `verexp` empty, annotation lint clean.
- Naming recheck: decorated symbol `?BlendSurfaces@RansackFont@@QAEXHH@Z`
  confirms the two `int` surface parameters; no reference RANSACK DLL string
  mentions the method or its local names, so the semantic names are retained.

## RansackFindToken functional identity and tail residue (2026-12-26)

REA IDA at `0x1000BA60` (177 bytes), with the Ghidra pseudocode cross-check,
and the updated `d_path.cpp` source are functionally identical: reject null
`text`/`token`, save `tokenBase`, reject `strlen(text) == 0`, compute
`textLength = strlen(text)` and `tokenLength = strlen(token)`, scan
`index < textLength` with `cursor` starting at `text`, try a token match at each
position, restore `token`/`cursor` on mismatch, return the first match with leading
spaces skipped, and return 0 when the scan is exhausted. The row moved from
**50.00% to 89.82%** (Accuracy/Progress **97.76% -> 97.96%**, Implemented
100.00% 196/196, perfect rows 177/196).

The body now matches the reference instruction stream and register allocation
through the end of the outer loop:

- `unsigned int textLength`, `int tokenLength`, `int index`, with `tokenBase`
  saved before the first inlined `strlen(text)` check and `textLength`/`index`
  stored to `[esp+0x18]`/`[esp+0x10]`.
- Guard `if ((int)textLength > 0)`, outer `do { ... } while (index <
  (int)textLength)`, inner precheck `if (tokenLength <= 0) goto found`, and
  `while (1)` with `if (*cursor++ != *token++)` restoring `tokenBase`/`start` then
  `break`, or `if (matched >= tokenLength) goto found` on success.
- The reference uses `ebx` for `textLength` while the inner byte compares use
  `bl`/`cl`, forcing the spill `[esp+0x18]` and mismatch reload `mov ebx,
  [esp+0x18]`; the updated source reproduces this allocation and all main-body
  instructions (0..60).

Resolved in the closure section below: the shared FindMarker scanner idiom
with the dead-path `spilledLength` guard (`if (spilledLength == 0) goto
fail;`) emits the reference 8-byte tail block
`mov eax,[esp+0x18]; test eax,eax; jz fail` while keeping the reference
main body and register allocation.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK --skip-build`
reports `.text 0x155aa bytes on both sides`; reccmp reports
`RansackFindToken (0x1000ba60) is 89.82% similar to the original`, Accuracy
**97.96%**, Progress **97.96%**, Implemented **100.00% (196 / 196)**; datacmp
**711 variables / 0 issues**; vtables **10/10 100%**; `verexp` empty;
annotation lint `--strict` clean.

Naming recheck: the canonical decorated symbol
`?RansackFindToken@@YIPBDPBD0@Z` confirms
`const char *__fastcall (const char *, const char *)`; no reference RANSACK
DLL string contains `RansackFindToken` or its local names, so the semantic
names (`text`, `token`, `cursor`, `tokenBase`, `textLength`, `tokenLength`,
`index`, `start`, `matched`) are retained.

## RansackSwitchScreen exact match and naming recheck (2026-12-26)

REA IDA at `0x10002B70` (42 bytes), with the Ghidra pseudocode cross-check,
and the reconstructed source are functionally identical: for non-negative
`index`, latch `active = g_activeScreen`, set `g_screenSwitchPending = 1` and
`g_requestedScreen = index`, and tail-call virtual slot 2 (`Activate`) on
`g_screenWindows[active]` when `active >= 0`; otherwise return with EAX left
as the loaded active screen (or unchanged for negative `index`), matching the
reference single-`ret` epilogue. The row closed from **50.00% to 100.00%**.

The remaining differences were source-shape details:

- The inner call indexes `g_screenWindows[g_activeScreen]` (letting VC6 reuse
  the `g_activeScreen` load in EAX) instead of `g_screenWindows[active]`,
  reproducing the reference `mov ecx, [eax*4 + g_screenWindows]; mov eax,
  [ecx]; jmp [eax+8]` tail without the EAX-to-ECX/EDX temporary copy.
- Removing the non-reference final `return 0;` removes the trailing
  `xor eax,eax` and lets the negative-`active` path return EAX = active screen
  as in the reference; `#pragma warning(push/disable 4715/pop)` suppresses
  VC6's missing-return warning without changing codegen.

Naming recheck: the canonical decorated symbol
`?RansackSwitchScreen@@YIHH@Z` confirms `int __fastcall (int index)`. No
reference RANSACK DLL string contains `RansackSwitchScreen` or `index`, so the
semantic parameter name is retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK --skip-build`
reports `.text 0x155aa bytes on both sides`; reccmp reports
`RansackSwitchScreen (0x10002b70) is 100.00% similar to the original`,
Accuracy **98.21%**, Progress **98.21%**, Implemented **100.00% (196 / 196)**,
perfect rows **178 / 196**; datacmp **711 variables / 0 issues**; vtables
**10/10 100%**; `verexp` empty; annotation lint `--strict` clean.

## RansackClipRects exact match and naming recheck (2026-12-26)

REA IDA at `0x1000E780` (382 bytes), with the Ghidra pseudocode cross-check,
and the reconstructed source are functionally identical: snapshot the
`bounds`, `dst` and `src` rectangle edges, compute float inverse X/Y scales
with the nonzero reciprocal guards, and clip the left, top, right and bottom
edges updating both `dst` and `src` coordinates through `__ftol`. The row
closed from **49.62% to 100.00%**.

The remaining differences were source-shape details:

- `sourceScaleX` and `sourceScaleY` are both `float` locals (not double), with
  the reciprocal written as `1.0f / sourceScaleX` and `1.0f / sourceScaleY`;
  the reference keeps `sourceScaleY` on the x87 stack and compares against
  float zero, matching the `fld dword [1.0]` / `fdiv` / `fdivr` sequence.
- The clip formulas use plain int/float arithmetic without `(double)` casts,
  so branches 2 and 4 emit the reference `fmul st(2)` against the live
  `sourceScaleY` register instead of a copied extended multiply.
- Declaration order `boundsRight`, `boundsBottom`, `boundsLeft`, `boundsTop`,
  `dstLeft`, `dstTop`, `dstWidth`, `dstHeight`, `srcRight`, `srcLeft` before
  `sourceScaleX`, then `srcBottom`, `srcTop` before `sourceScaleY`, reproduces
  the reference stack-slot assignment and prologue load/subtract order
  (`0x1000e787..0x1000e7db`). The redundant `originalDstLeft` local and
  branch-local `dstLeft = originalDstLeft` reassignments were removed; the
  post-call `dstLeft` reload comes from the compiler spill slot.

Naming recheck: the canonical decorated symbol
`?RansackClipRects@@YIXPAUtagRECT@@00@Z` confirms
`void __fastcall (RECT *, RECT *, RECT *)`. No reference RANSACK DLL string
contains `RansackClipRects` or its local names, so the semantic `src`, `dst`
and `bounds` parameter names are retained.

Measured with `SD1_TC=rtm`: `build_debug_vc6.py --target RANSACK --skip-build`
reports `.text 0x1558a bytes on both sides`; reccmp reports
`RansackClipRects (0x1000e780) is 100.00% similar to the original`,
Accuracy **98.47%**, Progress **98.47%**, Implemented **100.00% (196 / 196)**,
perfect rows **179 / 196**; datacmp **711 variables / 0 issues**; vtables
**10/10 100%**; `verexp` empty; annotation lint `--strict` clean.

## RansackEntity::Realize exact match with approved inline rdtsc (2026-12-26)

REA IDA at `0x10002DD0` (121 bytes) confirms the reference `UiUpdate` call is
followed at `0x10002e17` by `rdtsc; mov [ebp+arg_4], eax`. The user approved
this reference-matching inline-asm block on 2026-12-26 (recorded in
`AGENTS.md`, same exception as `TOWN::Realize`). The source now contains the
two-instruction `__asm { rdtsc; mov viewIndex, eax }` block between
`g_uiManager.UiUpdate()` and the `DrawSpriteBlend` call; the temporary
`#pragma optimize("y", off)/(on)` workaround is removed because inline
assembly itself disables `/Oy` frame-pointer omission and reproduces the
reference EBP frame. All C around the block is unchanged.

The row closed from **97.50% to 100.00%**, and `method_queue.py refresh` drops
it from the queue. Measured with `SD1_TC=rtm`: `build.ps1 -Target RANSACK`
(accepted + analysis), then `build_debug_vc6.py --target RANSACK --skip-build`
reports `.text 0x1557a bytes on both sides`; reccmp reports
`RansackEntity::Realize (0x10002dd0) is 100.00% similar to the original`,
Accuracy **98.76%**, Progress **98.76%**, Implemented **100.00% (196 / 196)**,
perfect function rows **181 / 196**; datacmp **711 variables / 0 issues**;
vtables **10/10 100%**; `verexp` empty; annotation lint `--strict` clean.

## RansackTextPanel::Layout functional identity and naming recheck (2026-12-26)

REA IDA at `0x1000B090` (488 bytes) and the reconstructed source are
functionally identical: reject empty text, store `m_lines[0].start`, resolve
the font id, then repeatedly measure one glyph row up to `2 * width - 20`,
wrap at punctuation/alphanumeric run boundaries, trim an overlong last line,
skip spaces, trim CR/LF and store `count`/`width`/next `start` until the end of
the string or 511 lines. The row closed from **38.64% to 100.00%**.

Source-shape details that reproduce the reference codegen:

- `lineIndex` is initialized at function entry (before `strlen`) and after
  `line[0] = 0`; the font lookup is the direct
  `m_font->GetFontId(m_fontName, m_fontSize)` call so `ecx` receives
  `&m_fontName` before the pushed arguments and `m_font` afterwards.
- `glyphs` is a local pointer computed before the outer loop; `keepCount` and
  `wrapPos` are initialized outside `if (*scan)` with `wrapPos` declared first.
  The fallback trim is the `else` of `if (keepCount > 0)` and uses
  `while (charCount) { if (lineWidth <= maxWidth) break; ... }`, matching the
  reference loop rotation and branch layout.
- `RANSACK_FONT_GLYPH` is the 12-byte record `{ unk_00, cx, unk_08 }` and the
  glyph array starts at entry offset `0x144` (with a trailing `unk_D08` keeping
  the 3340-byte entry stride). The physical `cx` offset remains `0x148`, so
  `GetFont`/`MeasureText` stay 100%, while a local glyph pointer now reproduces
  the reference `base = entry + 0x144`, `[base + index*12 + 4]` addressing in
  `Layout`.
- The punctuation guard keeps the reference explicit
  `prevChar < 0xE0 || prevChar > 0xFF` range test.

Naming recheck: the canonical decorated symbol
`?Layout@RansackTextPanel@@QAEHHPBDH@Z` confirms
`int __thiscall RansackTextPanel::Layout(int, const char *, int)`. No reference
RANSACK DLL ASCII or UTF-16 string contains `RansackTextPanel`, `Layout` or
`RansackFont`, so the semantic class/method and parameter positions are
retained.

Measured with `SD1_TC=rtm`: `build.ps1 -Target RANSACK` (accepted + analysis),
then `build_debug_vc6.py --target RANSACK --skip-build` reports
`.text 0x1554a bytes on both sides`; reccmp reports
`RansackTextPanel::Layout (0x1000b090) is 100.00% similar to the original`,
Accuracy **99.36%**, Progress **99.36%**, Implemented **100.00% (196 / 196)**,
perfect function rows **183 / 196**; datacmp **711 variables / 0 issues**;
vtables **10/10 100%**; `verexp` empty; annotation lint `--strict` clean.
`method_queue.py refresh` drops the row from the queue.

## Ransack2D::ProcessEvent functional identity and naming recheck (2026-12-26)

REA IDA at `0x1000CC50` (1086 bytes) and the reconstructed source are
functionally identical: return 1 when the widget count is non-positive or
modal; subtract the viewport origin into the local point; when `m_closeFlag`
is set run the callback, clear every widget result and call its `Update`, then
clear the flag; dispatch the event with the reference switch cases
(`WM_LBUTTONDOWN`, `WM_LBUTTONUP`, `WM_RBUTTONDOWN`, `WM_MOUSEMOVE`,
`WM_KEYDOWN` including the `VK_TAB` widget focus search, `WM_CHAR`, `WM_TIMER`,
`0x0F`, and the default active-widget forward); store the local point in
`m_drawPos` and return 1. The row closed from **31.42% to 100.00%**.

Source-shape details that reproduce the reference codegen:

- The dispatch is a real `switch ((unsigned int)event)` with explicit
  `WM_*` case constants and 0x0F, which produces the reference sparse
  binary-search tree using unsigned `ja`/`je` branches and the reference case
  block layout. The `WM_LBUTTONUP` branch tests `if (m_active < 0)` first so
  the all-widget loop is the fallthrough and the active-widget path follows,
  matching the reference branch direction.
- `Ransack2D::m_drawX`/`m_drawY` are one `POINT m_drawPos` at `+0x00C`
  (consistent with the TOWN/MAP/STATUS/MENU managers). `m_drawPos =
  localPoint` reproduces the reference struct copy and its `pop ebx` between
  the two stores; the earlier separate scalar assignments placed the pop
  before both stores.
- The local point uses split assignments (`localPoint.x = point->x;
  localPoint.y = point->y; localPoint.x -= m_viewportX; localPoint.y -=
  m_viewportY;`) to reproduce the reference `point->y`/`m_viewportX` load order.
- The `VK_TAB` focus search uses the sibling-manager loop shape
  `int step = 0; if (widgetCount >= 0) for (; step <= widgetCount && widgetCount >= 0; ++step)`,
  which reproduces the reference `ecx`/`edx`/`ebx` allocation without a
  stack spill.

Naming recheck: the canonical decorated symbol
`?ProcessEvent@Ransack2D@@QAEHPAUtagPOINT@@HHH@Z` confirms
`int __thiscall Ransack2D::ProcessEvent(POINT *, int, int, int)`. No reference
RANSACK DLL ASCII or UTF-16 string contains `ProcessEvent`, `localPoint`,
`viewport`, `VK_TAB` or `m_drawPos`; the semantic `point`, `event`, `wParam`,
`lParam` and `localPoint` names are retained.

Measured with `SD1_TC=rtm`: `build.ps1 -Target RANSACK` (accepted + analysis),
then `build_debug_vc6.py --target RANSACK --skip-build` reports
`.text 0x1551a bytes on both sides`; reccmp reports
`Ransack2D::ProcessEvent (0x1000cc50) is 100.00% similar to the original`,
Accuracy **99.71%**, Progress **99.71%**, Implemented **100.00% (196 / 196)**,
perfect function rows **184 / 196**; datacmp **711 variables / 0 issues**;
vtables **10/10 100%**; `verexp` empty; annotation lint `--strict` clean.
`method_queue.py refresh` drops the row from the queue.

## RansackParseFormat store-order closure (2026-12-26)

REA IDA `0x100031e0` matches the reconstructed behavior; the only remaining
diff was the two `textRect.top`/`textRect.left` zero stores at `0x100033b1`
(reference emits `top` then `left`, our source emitted `left` then `top`).
Swapping those two independent assignments to `textRect.top = 0;
textRect.left = 0;` reproduces the reference store order and closes
`RansackParseFormat` at **100.00%** (`?RansackParseFormat@@YIHPBD0HPAX@Z`
confirms `int __fastcall (const char *, const char *, int, void *)`; no
reference RANSACK string names its parameters/locals).

## RansackCreateTextBox closure (2026-12-26)

The single remaining `lea` SIB base/index residue recorded above closes to
**100.00%**. VC6 c2's expression-tree emission sorts commutative operands by
packed expression cost (`compare_operand_cost_desc` / `pack_expression_cost`
in `compute_tree_cost_and_sort.c` and `refresh_node_cost_shallow.c`, consumed
by `emit_tree_as_tuples.c`); `pass_select_address_modes` /
`fold_address_expression.c` then assign the LEA base/index from that operand
order. Using the stored field `layout->yPos` in the `top` expression changes
the operand cost class from the register-forwarded local, and swapping the
two independent layout stores

```c
layout->yPos = yPos;
layout->xPos2 = xPos;
```

restores the reference store schedule (`xPos2` before `yPos` in emission).
The compiled function is instruction-for-instruction identical (200
instructions, zero reccmp diff).

Measured with `SD1_TC=rtm`: `build.ps1 -Target RANSACK` (accepted + analysis)
and `build_debug_vc6.py --target RANSACK --skip-build` report
`.text 0x1551a bytes on both sides`; reccmp reports
`RansackCreateTextBox (0x100049e0) is 100.00% similar to the original`,
Accuracy **99.71%**, Progress **99.71%**, Implemented **100.00% (196 / 196)**,
perfect function rows **186 / 196**; datacmp **711 variables / 0 issues**;
vtables **10/10 100%**; `verexp` empty; annotation lint `--strict` clean.
`method_queue.py refresh` drops the row from the queue.

## RansackTransfer::UpdateRow exact match (2026-12-26)

- Functional identity rechecked against REA IDA `0x10009610` (436 bytes) and
  Ghidra: measure `g_strDigits` with the panel font, fetch the pixel-surface
  rect, build the row rect at `m_xShipOnBoard - width` and
  `m_xShopStore - width` with `itemIndex * height`, blit the pixel surface
  through `DrawSpriteBlend` twice, then draw the own-ship and target-ship
  goods counts with `fontSize + 2` through `RansackDrawText`.
- Source-shape fix that closed the row: use the same clean RECT form as the
  matching TOWN sibling `TWN_TRADE::DrawRowAdjust`: declare
  `RECT sizeRect = {0, 0, outWidth, outHeight};` and `RECT rect = sizeRect;`
  before the first `OffsetRect`, then restore `rect = sizeRect;` before the
  second `OffsetRect`. This replaces the manual field assignments and
  reproduces the reference first rect setup schedule/register allocation as
  well as the 0x38 stack frame. The row is now **100.00%**.
- Naming recheck: decorated symbol `?UpdateRow@RansackTransfer@@QAEHHH@Z`
  confirms `int __thiscall (int, int)`. No reference RANSACK DLL ASCII or
  UTF-16 string contains `UpdateRow`, `RansackTransfer`, `sizeRect`,
  `outWidth`, `outHeight` or `itemIndex`; semantic names are retained.
- Measured with `SD1_TC=rtm`: `build.ps1 -Target RANSACK` and
  `build_debug_vc6.py --target RANSACK --skip-build` report
  `.text 0x1552a bytes on both sides`; reccmp reports
  `RansackTransfer::UpdateRow (0x10009610) is 100.00% similar to the
  original`, Accuracy **99.78%**, Progress **99.78%**, Implemented
  **100.00% (196 / 196)**, perfect function rows **192 / 196**; datacmp
  **711 variables / 0 issues**; vtables 10/10 100%; `verexp` empty;
  `method_queue.py refresh` drops the row from the queue.

## RansackFindToken exact match (2026-12-26)

- Functional identity rechecked against REA IDA `0x1000BA60` (177 bytes) and
  the Ghidra pseudocode: null `text`/`token` guards, empty-`text` `strlen`
  guard, `textLength`/`tokenLength` lengths, outer scan with token match,
  mismatch restore of `tokenBase`/`start`, leading-space skip and null return
  are unchanged; the reference body is byte-identical to the accepted shared
  `FindMarker` scanner (`TWN_FindToken`, `MapFindToken`, etc.).
- Source-shape fix that closed the row: port the shared FindMarker scanner
  idiom (`int textLength`/`int tokenLength`, `cursor = text` initialization,
  `goto fail`/`goto found`, mismatch restore after the inner `while (1)`, and
  the dead-path `spilledLength` assigned in the `textLength > 0` guard and read
  by `if (spilledLength == 0) goto fail;`). The dead-path variable splits the
  two zero-length checks for VC6 so the loop guard keeps `test ebx,ebx; jle`
  and the tail emits `mov eax,[esp+0x18]; test eax,eax; jz fail`; the compiled
  body is instruction-for-instruction identical (177 bytes, zero reccmp diff).
- Naming recheck: canonical decorated symbol `?RansackFindToken@@YIPBDPBD0@Z`
  confirms `const char *__fastcall (const char *, const char *)`; no reference
  RANSACK DLL string contains `RansackFindToken` or its local names, so the
  semantic names (`text`, `token`, `cursor`, `tokenBase`, `textLength`,
  `tokenLength`, `index`, `start`, `matched`, `spilledLength`) are retained.
- Measured with `SD1_TC=rtm`: `build.ps1 -Target RANSACK` and
  `build_debug_vc6.py --target RANSACK --skip-build` report
  `.text 0x1553a bytes on both sides`; reccmp reports
  `RansackFindToken (0x1000ba60) is 100.00% similar to the original`, Accuracy
  **99.87%**, Progress **99.87%**, Implemented **100.00% (196 / 196)**,
  perfect function rows **194 / 196**; datacmp **711 variables / 0 issues**;
  vtables **10/10 100%**; `verexp` empty; `method_queue.py refresh` drops the
  row from the queue.

## Parser boundary audit (2026-12-26)

The independent boundary audit (`docs/parser-boundary-audit-2026-12-26.md`; full per-project report `reports/reccmp/parser-boundary-audit-2026-12-26.md`) confirms **2** repaired function boundary/instruction-set row(s) in this target; all now match the independent oracle (`ok`, or adjudicated `eh_outside_limit` warning only).

- EH funclets: 2

Changed rows: `0x10013915` ___crtGetStringTypeA, `0x10015c8d` ___crtLCMapStringA.

Canonical `--nolib` and `_full` reports were regenerated after the parser boundary fix.

## RansackPath::ResolveApp if-guard structure update (2026-12-26)

- Rechecked the REA IDA body `0x1000BDB0` (624 bytes): the reference has a
  single shared epilogue, not an early-return epilogue. On the initial
  no-token path `FindToken` leaves EAX zero and `jz` jumps directly to the
  final epilogue; the normal path falls off the end after the inlined
  `strcpy(source, destination)`, leaving EAX as `strlen(destination) + 1`.
  This is an original-engine missing-return defect (recorded in
  `docs/original-engine-bugs.md`).
- Rewrote `ResolveApp` around `if (cursor) { do { ... } while (cursor); if (segment)
  strcat(destination, segment); strcpy(source, destination); }` with the
  repository's existing VC6 C4716 pragma pattern (`#pragma warning(push)`,
  `disable : 4716`, `pop`). The control flow, single epilogue, branch layout,
  prologue register saves, helper inlining, recursive calls, expansion loop,
  tail copy and all data/call targets now match the reference; the row rises
  from **82.85% to 83.60%** (Accuracy/Progress **99.87%**, Implemented
  **196 / 196**, perfect rows **194 / 196**).
- Remaining residue is the C2 global-optimizer copy-equivalence propagation
  documented in `c2/globopt/find_available_copy_source.c`: the copy
  `segment = next` is available across the loop exits, so our build replaces
  the tail uses of `segment` with `next` before register allocation. That also
  gives `next` enough score to take `ebx`, pressing `this` to the stack slot
  (the reference keeps `this` in `ebx`, spills `next` to `[esp+0x10]` and
  `segment` to `[esp+0x14]`). Source-level probes covering declaration order,
  scope, `if (cursor)`/`while`/`for` layouts, helper bodies/signatures, pointer
  types/casts, inline assignment helpers, and expression rewrites all
  canonicalize to the same copy-equivalence choice. A volatile-qualified read
  would suppress the propagation, and the compiler-source recheck confirms
  the mechanism is the operand `0x40` side-effect bit set in
  `c2/ilread/reader_load_value.c`; artificial volatility is forbidden by the
  style rules, so the clean source stays at the register/copy-propagation
  residue.
- Naming recheck unchanged: `?ResolveApp@RansackPath@@QAEPBDPBDPAD@Z`; no
  reference RANSACK DLL string mentions the method or locals.
- Measured with `SD1_TC=rtm`: `build.ps1 -Target RANSACK` and
  `build_debug_vc6.py --target RANSACK --skip-build` report
  `.text 0x1553a bytes on both sides`; reccmp reports
  `RansackPath::ResolveApp (0x1000bdb0) is 83.60% similar to the original`,
  Accuracy **99.87%**, Progress **99.87%**, Implemented **196 / 196**.

## Shared goods record and PLAYER ship view

`RANSACK_TRANSFER_ITEM` (`RANSACK/RANSACK_trans.h`) was removed;
`RansackTransfer::m_items[32]` is the canonical `GAME_GOODS[32]` (stride
`0x288`, `+0x9784`, class mask at union `m_classMask` `+0x04C`);
`RansackTransfer` stays `0xFA4C` bytes and `RansackTransfer::SelectItem` uses a
`GAME_GOODS *item`.

The non-conflicting fields of the former `RANSACK_TRANSFER_SHIP_OVERLAY`
(`RANSACK_trans.h`) now use canonical `PLAYER *` views through
`TransferShipPlayer`: `+0x1D4` money is `m_profile.m_items[0]` (matches
`g_goldPtr`), `+0x1D8..+0x3D3` item flags are `m_profile.m_items[1..127]`,
`+0x4D8` display name is `m_ship.m_shipName`, and `+0x560` goods are
`m_ship.m_goods`.

`RANSACK_TRANSFER_ISLAND_OVERLAY` is also removed. The reference
`RansackTransfer::Create` (`ref/rea/ida/RANSACK/asm/10008160.asm:563`) only
loads the address `+0x14C` of `g_ownShip` and passes it to `strlen` and
`islandsIdf.FindRecord("name", ...)`; it does not establish a 0x40-byte object.
The canonical 0x20-byte slot at PLAYER+0x14C (`m_unk_14C[8]`/`m_shotHealthBits`)
now exposes `m_islandName[0x20]`, shared by `PLAYER` and `PLAYER_RECORD`, and
`RansackTransfer::Create` reads `TransferShipPlayer(g_ownShip)->m_islandName`.
All 196 report rows and diffs match baseline (196/196 implemented,
Accuracy/Progress 99.87%, `datacmp` 711 variables / 0 issues, `.text` parity
`0x1553a` bytes on both sides).

## Batch F UI cleanup (2026-12-30)

`UI_MANAGER::m_widgets` is `UI_WINDOW_BASE *[16]`, the `RANSACK_trans` `m_rect*Coords` unions are
plain `RECT` fields, and `RansackPath` RECT overloads replace the `(int *)&rect` calls. The four
`g_screenLeft..g_screenBottom` globals were unified into `RECT g_screenRect` at `0x1001a828`
(annotation updated). `UI_DIALOG_WINDOW::m_frameRect` replaces the old union. No metric change:
196/196 implemented, Accuracy/Progress 99.87%, 194 exact function rows, datacmp 0 issues,
verExp empty, 10/10 vtables 100%.

## Array-offset cleanup H1/H3 (2026-12-30)

- `RansackCreateButton` (A09): suffix loop uses `for (i...)` with
  `RansackButtonSuffixes[i]` and `formatDesc->surfaces[i]`; removed `suffix`/`surfaceSlot`.
- `g_typeImages` (A33): declared `dword[256][8]` in `RANSACK.h`/`0_globals.cpp`;
  `g_uifw.cpp` uses `g_typeImages[type][0]`.
- Build: RANSACK analysis rebuilt with SD1_TC=rtm; reccmp --nolib all rows unchanged
  vs baseline-batchH.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `a_idf.cpp`, `c_widget.cpp`, `d_path.cpp`, `e_2d.cpp`, `g_uifw.cpp`, `j_ship.cpp`, `k_trans.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.
- I6 UM-01: RansackCreateImage/RansackLoadImage (`0x1000e380`/`0x1000e430`) zero 253 bytes from `path+2`; replaced with `sizeof(path) - sizeof(prefix) - 1` and `sizeof(prefix)` (same reference behavior).

## Batch I review fixes (2026-12-31)

- `RANSACK/i_entity.cpp`: placement-new allocation for `RansackTransfer` and `RansackShipExchange` now uses `sizeof(RansackTransfer)` / `sizeof(RansackShipExchange)` instead of raw `0xFA4C` / `0x14084`; reference pushes those exact sizes (`0x100026cf`, `0x100026fc`), and reccmp rows are unchanged.

## P5 named constants

- Touched files: `0_globals.cpp`, `RANSACK.h`, `RANSACK_ship.h`, `c_win.cpp`, `g_uifw.cpp`, `i_entity.cpp`, `j_ship.cpp`, `k_trans.cpp`.
- `g_surfacePathCache` uses `UI_TRACKED_SURFACE_CAPACITY` rows and `UI_SURFACE_PATH_CAPACITY` (128) columns; the `strcpy` from `path[256]` in `RansackLoadImage` has no explicit clamp (preserved reference boundary). J2 loops use `sizeof` for item table, children, frame images, slider images and button surfaces.
- `RansackShipExchange::m_shipDescriptions`/`m_shipNames` use `RANSACK_SHIP_CAPACITY` (64 rows, 0x200 descriptions, 0x44 names); `j_ship.cpp` reads use `RANSACK_SHIP_NAME_READ_CAPACITY` (0x40, not 0x44) and `sizeof(m_shipDescriptions[ship])` (0x200), matching TOWN shipyard semantics.

## Style-rule audit (RANSACK)

- Tree state: branch `main`, HEAD `0cb92486`; style-audit edits unstaged, index untouched.
- Scanner before (`%TEMP%\opencode\style-audit-before-m3.json`): candidate=7, likely_exempt=174, approved_exception=2 (r6 5, r7 1, r8 1).
- Scanner after (`%TEMP%\opencode\style-audit-after-m3.json`): candidate=3, likely_exempt=174, approved_exception=2 (r6 3, all documented exceptions).
- Triaged: 4 fixed (r6 2, r7 1, r8 1), 3 retained exceptions.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1 raw pointer | 0 | 0 | - | - |
| 2 dummy/volatile | 0 | 0 | - | - |
| 3 cast chains | 0 | 0 | - | - |
| 4 asm/intrinsics | 0 | 0 | - | - |
| 5 goto | 0 | 0 | - | - |
| 6 names | 5 | 5 | fixed 2: `UI_2D::CreateButton` local `w` -> `button`; `RansackDrawText` local `w` -> `textWidth` (declaration order `textWidth`, `centerVertically`, `hgt` preserves `/Od` slots); exception 3: write-only coordinate parse sinks `x2`/`y2`/`x1` in `RansackSyncLayoutRect` | `e_2d.cpp:37-49`; `f_font.cpp:341,358,360,363`; `b_layout.cpp:9-11`; TOWN §8.9 precedent; `ref/rea/ida/RANSACK/asm/10002980.asm`; both renamed rows 100.00% |
| 7 byte-walking | 1 | 1 | fixed: `m_itemPrices[itemIndex * 2]` -> `m_itemPrices[itemIndex * RANSACK_ITEM_PRICE_STRIDE]` | `k_trans.cpp:190`; `RANSACK.h:15`; same immediate/layout |
| 8 magic/capacity | 1 | 1 | fixed: new `RANSACK_ITEM_PRICE_STRIDE 2` (decimal) replaces the literal stride on the same line | `RANSACK.h:15`; `k_trans.cpp:190`; `RANSACK_ITEM_PRICE_COUNT` 63 layout unchanged |

- Retained exceptions (all documented in `docs/style-rules-audit.md` §8.18):
  - `b_layout.cpp:9-11` `x2`/`y2`/`x1` write-only coordinate sinks in `RansackSyncLayoutRect`; reference `10002980.asm` fills four live stack slots and reads only `entryId`; same class as TOWN `TWN_SyncLayoutRect` §8.9.
- New constants: `RANSACK_ITEM_PRICE_STRIDE 2` (`RANSACK.h:15`, decimal).
- Renames: `UI_2D::CreateButton` `w` -> `button`; `RansackDrawText` `w` -> `textWidth`.
- Original-engine bug references: none new. GOG patches: none.
- Cross-module checks: no RANSACK header is included by an external module; only RANSACK rebuilt (with `SD1_TC=rtm`).
- Mandatory checks:
  - `build.ps1 -Target RANSACK` (`SD1_TC=rtm`): accepted+analysis OK (`pwsh 7`).
  - `build_debug_vc6.py --target RANSACK --skip-build`: `.text 0x1553a` on both sides.
  - reccmp --nolib: 196/196 implemented, Accuracy/Progress 99.87% (pre-existing `RansackPath::ResolveApp` 83.60% and `RansackBlitBackground` 91.67% residues unchanged), all report rows equal baseline (0 matching/diff/recomp differences).
  - datacmp: 102 variables, 0 issues; verexp: empty; reccmp-vtable: 10/10 100%; annotations lint: clean; git diff --check: clean; pytest: 177 passed; EOL: C/C++ CRLF, docs/notes LF.
- Open questions/residues: none new; two pre-existing open rows unchanged.

## R-016 develop cleanup (2027-01-02)

- `FONT::BlendSurfaces` pixel loop uses `BlendFontPixel2x2`; dead `rdtsc` store in `RansackEntity::Realize` removed. Covered by `test/behavior/test_font_blend.cpp` (RANSACK). `RANSACK` rebuilt clean.

## Original bug fixes in touched functions (2027-01-02)

- #61: `RansackLoadImage` stores `g_surfacePathCache` rows through `CopySurfacePath` (bounded to `UI_SURFACE_PATH_CAPACITY - 1` with NUL terminator); shared clamp behavior covered by `test/behavior/test_image_cache_path.cpp`. `RANSACK` rebuilt clean.

## Original bug fixes (2027-01-02)

- #13: `RansackWindowButtonNotify` now returns 1 after updating `m_redraw` instead of falling off the end with an undefined EAX value.
- #14: `Ransack2D::AttachEditBoxButtons` already has null guards around both `up->SetWidth(60)` and `down->SetWidth(60)` in develop (existing allocation/setup failure paths leave the pointer null and skip the virtual call); verified in source and rebuilt.
- #37: `RansackPath::ResolveApp` now returns `source` after the normal template-expansion path and returns 0 on the no-token path instead of falling off the end with stale EAX.
- #44: Added `RansackEntity::RansackEntity` initializing `m_viewId` to `(dword)-1` (and `m_cursorImage` to -1), so the destructor only calls `RemoveCamera` for an assigned slot and never reads an uninitialized slot.
- #85: all three layout position parsers use rect-center defaults and initialized token values; `RansackLayoutPositions` keeps the reference return contract (`return y` on `yr:`, `return (int)xOut` on fallback); covered by `ransack_layout_positions_use_rect_center_when_tokens_missing` (`yr:20` returns `-80`, fallback returns `(int)&x`).
- #245: Added deterministic returns: `RansackSwitchScreen` (0 invalid, 1 scheduled, `Activate()` result if active), `RansackDrawText` (0 on failure), `RansackTransfer::SelectItem` (selected index on normal path, lock result preserved), `RansackTransfer::RenderList` (1), and `RansackWindowEditNotify` (1); removed the local C4715 pragmas.
- #246: `ReadKey`/`GetKeyInto` take the caller buffer capacity and use bounded language expansion/unescaping/NUL termination; `GetRectKey`/`GetIntList` initialize parsed values, check parse results, use a bounded trailing string and copy trailing text only when supplied; `ResolveApp` now uses bounded `destination` appends and `ExpandLanguageTokens(..., sizeof(expanded))` + `CopyBoundedText` for `$` expansion while returning `source`; covered by `ransack_path_bounds_keys_and_handles_malformed_lists` and `ransack_path_resolve_app_returns_source_on_match_and_null_without_token` (899 `$` tokens bounded).
- #419: `RansackEntity::Init` now checks `GetGameConfig()` for NULL before dereferencing `language`, and the destructor only calls `RemoveCamera` when `g_api` is non-null and `m_viewId` is initialized (not `(dword)-1`).
- #422: all seven `WORLD_DATA` loaders bound loops by `WORLD_*_CAPACITY`, zero records, close the IDF and return the count at capacity; `group9_ransack_world_loaders_preserve_fraction_and_bounds` covers `LoadCannons` `firerange == 12.5f`, `params`/`unk_54` zeroing, nation filename clearing, `LoadIslands` `map_cell` 10/20/30 and all seven capacity bounds. `RANSACK` (RTM) rebuilt clean.
- `IDF` and `WORLD_DATA` loaders clean up failures and bound arrays; goods params zeroed before parsing (#420/#62/#65/#313/#345).
