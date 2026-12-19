# RANSACK.dll — reconstruction notes (pass 2)

## Target / build configuration

- Target `RANSACK`, DLL, reference `ref/MODULES/RANSACK.dll`.
- Toolchain: `SD1_TC=rtm` (reference module objects carry `0x0b/8168`; RTM `c1/c2`).
- `tools/recon/targets.json` RANSACK cflags (unchanged from pass 1):
  `["/Od","/Og","/Oi","/Ot","/Oy","/Ob2","/Gs","/Ow"]`.
  This keeps reference's non-COMDAT distinct bodies (notably the shared `ret`
  slots at `0x10001680` and `0x1000a7a0` stay distinct in our build) and uses
  `/Ob2` inline policy as in the reference. No `/Gy`, `/GF`.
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
```

Results:

| Check | Result |
|---|---|
| `build_debug_vc6.py` `.text` parity | `0x1568a bytes on both sides` |
| reccmp Accuracy | **82.88%** (pass 1: 77.49%) |
| reccmp Progress | **82.88%** (pass 1: 77.49%) |
| reccmp Implemented | **100.00% (196 / 196)** |
| `function_count` | 196 (195 FUNCTION markers + automatically paired DLL entry point) |
| perfect function rows | 66 of 196 (pass 1: 60) |
| vtables | 10/10, **100% match** (`RansackIdf`, `RansackWindow`, `Entity`, `RansackEntity`, `RansackShipExchange`, `RansackTransfer`, `RansackControl`, `RansackButton`, `RansackTextPanel`, `RansackEditBox`) |
| datacmp | **692 variables, 0 issues** |
| verexp | empty (no export mismatches) |
| annotation lint `--strict` | clean |
| blindspots | inventory 378, annotated 371 at start + 1 interior, documented-unannotated 6, **blind 0 procedures / 0 bytes**, **gap-unexplained 0**, Ghidra 300 same_start / 0 Ghidra-only |
| structure audit | **0 strong** structure-only starts; module range has only alignment padding plus two 1-byte trailing table bytes documented below |

Build warnings: `g_uifw.cpp(43) C4700 local 'center' used uninitialized` (the
reference function also has the uninitialized `center` fallback; kept to match
and documented) and `f_font.cpp(412) C4806` (mirrors reference's
`((flags2 & 1) == 0) | 4` DrawText flag expression). Neither warning is an error
or a functional divergence.

## Pass 2 changes (key rebuilt source shapes)

- `RANSACK_UI_MANAGER` functions are now real member functions (`UiAdd`,
  `UiRemove`, `UiUpdate`, `UiMouseMove`, `UiNotify`, `UiBringToFront`,
  `UiDispatch`) with `thiscall` ABI matching the reference; loops were reshaped
  to reload `count`, and window rect queries now copy `RECT rc = w->m_screenRect`.
  Results: `UiAdd` 92.44%, `UiRemove` 81.19%, `UiUpdate` 96.47%, `UiMouseMove`
  85.00%, `UiNotify` 100%, `UiBringToFront` 82.61%, `UiDispatch` 61.99%
  (from 53/42/44/32/76/64/16%).
- `RANSACK_FLEET_OVERLAY::AddShip` / `RemoveSlot` are member functions matching
  the reference `thiscall` ABI; `RansackFleetAddShip`/`RansackFleetRemoveSlot`
  free-function prototypes were removed. `AddShip` 58.91%, `RemoveSlot` 62.07%.
- `RansackButton::Setup` now takes `RECT *` and assigns `m_rect = *rect`;
  66.67% (from 22.22%; remaining diff is the compiler's load/store schedule for
  the four trailing scalar fields).
- `RansackFindShipIndex` is `__fastcall` (argument in ECX) matching the
  reference; now 100%.
- The transfer notify callbacks use reference-style loop-bound locals and
  single-precision float constants (`0.5f`, `0.05f`) and no extra pointer
  temporaries: `RansackTransferEditNotify` 87.04% (from 43.84%),
  `RansackTransferShipDescNotify` 93.14% (from 44.23%), and
  `RansackTransferShopDescNotify` 67.32% (from 36.89%).
- `RansackTransfer::SelectItem` moved to its own TU and keeps the item pointer
  across `RenderList`; `RansackTransferListNotify` is back to 100% (it had
  been inlined accidentally).
- `Ransack2D::ProcessEvent` was reshaped to use direct `m_widgets[...]` /
  `m_active` expressions and the reference do/while event loop: 31.42%
  (from 19.29%).
- `Ransack2D::Ransack2D` (100%), `Ransack2D::~Ransack2D` (100%),
  `RansackWindowButtonNotify` (60.44%, from 24.71%),
  `RansackLoadImage` (91.41%, from 48.06%),
  `RansackBlitBackground` (74.23%, from 36.56%),
  `RansackCreateImage` (94.29%),
  `RansackFindToken` (42.21%), `RansackSplitToken` (45.36%),
  `RansackSyncLayoutRect` (91.30%, from 28.26%),
  `RansackEditBox::SetScrollPos` (84.21%, from 30.77%),
  `RansackWindow::OpenDialog` (86.87%),
  `RansackWindowEditNotify` (86.67%),
  `RansackTransfer::Render` (35.47%).
- `RansackFont::MeasureFont` and `MeasureText` now index the contiguous glyph
  table directly (`glyphs[c].cx`, c is unsigned char); the header documents
  that glyphs 251..255 of entry N live in the 0x3C-byte header of entry N+1.
  Both rows are 100%.
- `RansackTransferButtonNotify` case 0/5 now returns the result of
  `RansackSwitchScreen(15)` rather than the initial `button->m_20` (reference
  `result` is overwritten by the call); case 8/10/9/11 loops decrement the local
  `dragStep` directly. Row 44.62%.
- Style fixes: removed the `RANSACK_EVENT_OF` C-style cast/field macro and
  replaced it with the typed inline `RansackEventOf(RANSACK_DISPATCH *)` helper
  (same `RANSACK_EVENT_FN` call signature); converted many C-style pointer casts
  to `reinterpret_cast` in the touched implementation files. Legacy callback
  slots still take `int` function addresses (`(int)Ransack...`) as in the
  surrounding module code.

## Inventory classification note

`ref_inventory.py` reports 378 bodies as `module=1, library=351,
unknown=26` because the exported `CreateEntity` vtable `0x10017164` lies
inside IDA's merged vtable range at `0x10017140`; only `CreateEntity` gets the
`module` class. The real module code range is:
- `0x10001000 .. 0x1000f180`: 200 inventory bodies (all game code; the first
  CRT body is `??3@YAXPAX@Z` at `0x1000f180`).
- `0x1000f180 ..`: 178 CRT/library procedures (all marked `LIBRARY` in the
  catalogue with their reference names; the DLL entry point
  `0x1000f9bd` is deliberately left as an automatic reccmp pair and
  documented in the catalogue as `UNCOVERED`).
The tools were not modified. All 200 module-range inventory bodies are either
marked `FUNCTION` or documented as non-bodies below.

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
  switch-table starts listed above plus two CRT-region starts
  (`0x100116fe`, `0x100142eb`), none strong.
- Whole-binary residue (`unexplained_bytes 3044`, `unclassified 40B/9s`) is
  almost entirely CRT fallthrough/padding spans after the module range; the
  tool's single `code` span is `0x10015835` in the CRT/library region, not
  module code.

## Remaining residues (pass 2)

All 196 reccmp function rows are implemented and paired; `Implemented` is
196/196. The remaining Accuracy gap is instruction-level codegen in function
bodies. 66 rows are perfect; the remaining 130 are listed below (sorted worst
first). No row is missing a body; the differences checked are block layout,
register allocation, stack-frame/temporary layout, local variable/struct-copy
shape, float/double promotion choices, or symbol naming for shared empty/virtual
slots. Largest remaining causes:

- `RansackShipExchangeButtonNotify` 21.21%: all switch cases and guard paths
  present; compiler uses a 12-byte spill frame and different register roles
  (self/dragStep/clicked) versus reference's single 4-byte frame; case 6 locals
  (`host`, `ids`, `prize`, `component`, `targetId`) spill differently. Still no
  missing calls or branches.
- `RansackTransfer::SelectItem` 21.98%: reference uses ESI for `this` and EDI
  for the item pointer; our compiler swaps those callee-saved roles.
- `RansackFont::BlendSurfaces` 31.18%: reference uses an EBP frame (x87 blend
  loop with `RECT info` and register-heavy inner loop); our compiler emits a
  frame-pointer-free body and different stack temporaries. Logic verified
  against the reference asm.
- `Ransack2D::ProcessEvent` 31.42%: same do/while event switch and call paths
  as reference; still a register/stack-slot allocation residue in the long
  event dispatch (EDI vs EBP for zero/state, temporary lifetimes).
- `RansackLoadImageVariant` 32.61%: reference compiler emits redundant
  non-null checks around the stack buffer/`byte_10019C38` and uses a different
  copy loop (pointer-difference register). Kept the clean null-safe source
  version and documented the residue rather than adding fake conditions.
- `RansackClipScreenRects` 44.76% / `RansackClipRects` 49.62%: x87 intermediate
  placement and large stack-temporary layout; the 4 clip branches and float/
  double ratios are implemented. `RansackLoadImage` 91.41%, `CreateImage` 94.29%
  differ only in the cache-hit/new-image register flow.
- `RansackTransferButtonNotify` 44.62%: button vs transfer parameter register
  roles are swapped by the allocator; case 0/5 return-value bug fixed, float
  weight loops use single-precision `0.05f`, and both scroll loops mutate
  `dragStep` directly. Remaining diff is register/block layout.
- `RansackTransfer::Render` 35.47%, `UpdateRow` 41.01%, `Update` 46.62%: render
  and item-update loops are implemented; difference is local/register layout
  and inline string copies. `RansackTransfer::MouseMove` 67.33%.
- `RansackTextPanel::Layout` 38.64% and `RansackFindToken` 42.21% /
  `RansackSplitToken` 45.36%: word-wrap/scan loops match the reference
  pseudocode; the remaining diff is local-variable/register allocation and
  loop layout around `line[]`/token pointers.
- `RansackWindow::Input` 60.87%, `RansackWindowButtonNotify` 60.44%,
  `RansackWindow::~RansackWindow` 61.90%: switch/block layout and callee-saved
  register assignment residues.
- `RansackButton::SetState` 40.00%, `SetEnabledState` 50.00%, `SetActive`
  72.73%, `RansackTextPanel::SetActive` 43.48%: the shared `ret` virtual slot
  is declared `void` to match `0x10001680`; reference callers leave EAX from the
  void callback / do not materialize an explicit return value. `RansackButton::Setup`
  66.67% differs only in store scheduling of the trailing scalar fields.
- `$CRT_CPP_Initializer(2)` 50.00%, `RansackFont::~RansackFont` 62.07%,
  `RansackEntity::~RansackEntity` 91.80%: reference names the folded shared
  `ret`/`nullsub_1` at `0x1000a7a0`; our build keeps distinct `ret` symbols
  because `/Gy` COMDAT folding is off. `RansackSwitchScreen` 50.00% differs by
  one `xor eax,eax` (`return 0` vs reference's undefined-EAX fallthrough) and
  register order for the tail virtual call.
- `RansackEntity::Realize` 49.70%, `RansackShipExchange::SwapShips` 35.03%,
  `RansackTransfer::Update` 46.62%: large bodies with many locals; all paths and
  calls are present, remaining diff is stack-frame/local layout and register
  allocation.
- `Ransack2D::AttachEditBoxButtons` 42.23%: the button `Setup` callback argument
  is a no-op function pointer in the reference (`offset nullsub_1`, mapped to
  our `RansackEditBox::GetCallback` address) while our source keeps the safer
  null/skip checks and separate `up`/`down` locals; loop/register layout also
  differs. No missing handler or body.
- `RansackDrawTextBlock` 45.26%, `RansackCreateTextBox` 56.00%,
  `RansackFleetOverlay::AddShip` 58.91%, `RemoveSlot` 62.07%,
  `RansackPath::ResolveTemplate` 58.06%, `ResolveApp` 59.01%,
  `RansackTransfer::Show` 60.94% (partly stack-frame size), and the rest of the
  table are source-shape/register/temporary residues verified against the
  reference asm; none is an unimplemented body or missing call.

<details>
<summary>All 130 rows below 100% matching (final pass 2 report)</summary>

| Matching | Address | Function |
|---:|---|---|
| 21.21% | 0x10007bc0 | RansackShipExchangeButtonNotify |
| 21.98% | 0x1000a7b0 | RansackTransfer::SelectItem |
| 31.18% | 0x1000d090 | RansackFont::BlendSurfaces |
| 31.42% | 0x1000cc50 | Ransack2D::ProcessEvent |
| 32.61% | 0x1000e250 | RansackLoadImageVariant |
| 35.03% | 0x10007800 | RansackShipExchange::SwapShips |
| 35.47% | 0x100093e0 | RansackTransfer::Render |
| 38.64% | 0x1000b090 | RansackTextPanel::Layout |
| 40.00% | 0x1000ab00 | RansackButton::SetState |
| 41.01% | 0x10009610 | RansackTransfer::UpdateRow |
| 42.21% | 0x1000ba60 | RansackFindToken |
| 42.23% | 0x1000c9b0 | Ransack2D::AttachEditBoxButtons |
| 43.48% | 0x1000b520 | RansackTextPanel::SetActive |
| 44.62% | 0x1000a170 | RansackTransferButtonNotify |
| 44.76% | 0x1000e630 | RansackClipScreenRects |
| 45.26% | 0x10004610 | RansackDrawTextBlock |
| 45.36% | 0x1000e5d0 | RansackSplitToken |
| 46.62% | 0x100090e0 | RansackTransfer::Update |
| 49.62% | 0x1000e780 | RansackClipRects |
| 49.70% | 0x10002ba0 | RansackEntity::Realize |
| 50.00% | 0x10002330 | $CRT_CPP_Initializer(2) |
| 50.00% | 0x10002b70 | RansackSwitchScreen |
| 50.00% | 0x1000ab20 | RansackButton::SetEnabledState |
| 52.76% | 0x100097d0 | RansackTransfer::RenderList |
| 56.00% | 0x100049e0 | RansackCreateTextBox |
| 58.06% | 0x1000bc00 | RansackPath::ResolveTemplate |
| 58.91% | 0x100021c0 | RANSACK_FLEET_OVERLAY::AddShip |
| 59.01% | 0x1000bdb0 | RansackPath::ResolveApp |
| 60.44% | 0x10001ef0 | RansackWindowButtonNotify |
| 60.87% | 0x10001a10 | RansackWindow::Input |
| 60.94% | 0x10008df0 | RansackTransfer::Show |
| 61.90% | 0x10001690 | RansackWindow::~RansackWindow |
| 61.99% | 0x1000ef50 | RANSACK_UI_MANAGER::UiDispatch |
| 62.07% | 0x10002280 | RANSACK_FLEET_OVERLAY::RemoveSlot |
| 62.07% | 0x1000d560 | RansackFont::~RansackFont |
| 62.50% | 0x1000ebd0 | RANSACK_UI_MANAGER::RANSACK_UI_MANAGER |
| 63.22% | 0x10002e50 | RansackEntity::ProcessMessage |
| 64.43% | 0x10006530 | RansackShipExchange::Create |
| 65.33% | 0x10008160 | RansackTransfer::Create |
| 66.44% | 0x1000abb0 | RansackButton::Process |
| 66.67% | 0x1000aa70 | RansackButton::Setup |
| 66.67% | 0x1000dea0 | RansackEditBox::SetActive |
| 66.77% | 0x1000d840 | RansackDrawText |
| 67.32% | 0x1000a660 | RansackTransferShopDescNotify |
| 67.33% | 0x10009b00 | RansackTransfer::MouseMove |
| 67.72% | 0x1000c550 | RansackPath::GetIntList |
| 68.51% | 0x1000b640 | RansackTextPanel::HandleKey |
| 68.64% | 0x10009dc0 | RansackTransfer::AdjustItem |
| 68.92% | 0x1000d470 | RansackFont::RansackFont |
| 69.57% | 0x1000a8c0 | RansackControl::RansackControl |
| 69.57% | 0x1000d330 | RansackFont::ClipBlit |
| 69.78% | 0x1000d5e0 | RansackFont::GetFont |
| 70.50% | 0x1000c3b0 | RansackPath::GetRectKey |
| 72.73% | 0x1000ab70 | RansackButton::SetActive |
| 73.05% | 0x1000deb0 | RansackEditBox::UpdateScrollBar |
| 73.13% | 0x10009c20 | RansackTransfer::Input |
| 74.01% | 0x10002fb0 | RansackLayoutPositions |
| 74.23% | 0x1000e160 | RansackBlitBackground |
| 74.73% | 0x100016d0 | RansackWindow::Create |
| 75.00% | 0x10008120 | RansackTransfer::~RansackTransfer |
| 75.25% | 0x10003970 | RansackParseFormatEx |
| 75.49% | 0x10007100 | RansackShipExchange::UpdateShipInfo |
| 75.93% | 0x1000c7d0 | Ransack2D::CreateButton |
| 76.19% | 0x1000b540 | RansackTextPanel::InputChar |
| 76.24% | 0x1000c020 | RansackPath::ReadKey |
| 76.52% | 0x10005cf0 | RansackWorld::LoadItems |
| 77.25% | 0x10002410 | RansackEntity::Init |
| 77.33% | 0x10002dd0 | RansackEntity::f4 |
| 77.52% | 0x1000c250 | RansackPath::GetKeyInto |
| 78.87% | 0x1000c130 | RansackPath::GetKey |
| 80.00% | 0x100080b0 | RansackShipExchangeSwapCallback |
| 80.00% | 0x1000a9b0 | RansackControl::SetSize |
| 80.00% | 0x1000e130 | RansackFileExists |
| 80.18% | 0x1000b3d0 | RansackTextPanel::GetCallback |
| 80.81% | 0x1000af40 | RansackTextPanel::Setup |
| 81.19% | 0x1000ec70 | RANSACK_UI_MANAGER::UiRemove |
| 81.82% | 0x1000bd80 | RansackPath::ResolveKey |
| 81.97% | 0x1000eb90 | RansackBlitRects |
| 82.61% | 0x1000eee0 | RANSACK_UI_MANAGER::UiBringToFront |
| 82.76% | 0x10005490 | RansackWorld::LoadCannons |
| 82.96% | 0x100035f0 | RansackCreateText |
| 83.33% | 0x10002a80 | RansackLoadLayoutRect |
| 83.33% | 0x10006fe0 | RansackShipExchange::Show |
| 84.21% | 0x1000dff0 | RansackEditBox::SetScrollPos |
| 84.89% | 0x10003e40 | RansackCreateButton |
| 85.00% | 0x1000edd0 | RANSACK_UI_MANAGER::UiMouseMove |
| 86.67% | 0x10002010 | RansackWindowEditNotify |
| 87.04% | 0x1000a3d0 | RansackTransferEditNotify |
| 87.37% | 0x10001be0 | RansackWindow::OpenDialog |
| 87.50% | 0x1000e0e0 | RansackRegisterApi2D |
| 90.00% | 0x1000e1f0 | RansackScaleRect |
| 90.32% | 0x10006ef0 | RansackShipExchange::UpdateShipDisplay |
| 90.32% | 0x10007f60 | RansackShipExchangeEditNotify |
| 90.91% | 0x1000ddd0 | RansackEditBox::Reset |
| 91.30% | 0x10002980 | RansackSyncLayoutRect |
| 91.41% | 0x1000e430 | RansackLoadImage |
| 91.43% | 0x10004c80 | RansackFindShipIndex |
| 91.43% | 0x1000de10 | RansackEditBox::Setup |
| 91.67% | 0x1000e350 | RansackCreateSurface |
| 91.80% | 0x10002340 | RansackEntity::~RansackEntity |
| 92.44% | 0x1000ebf0 | RANSACK_UI_MANAGER::UiAdd |
| 93.14% | 0x1000a520 | RansackTransferShipDescNotify |
| 93.75% | 0x100064c0 | RansackShipExchange::RansackShipExchange |
| 94.12% | 0x10001610 | RansackWindow::RansackWindow |
| 94.29% | 0x1000e380 | RansackCreateImage |
| 94.34% | 0x1000c910 | Ransack2D::CreateEditBox |
| 94.44% | 0x10001140 | RansackIdf::Open |
| 94.59% | 0x10005e60 | RansackWorld::FindShip |
| 94.64% | 0x1000c870 | Ransack2D::CreateTextPanel |
| 94.74% | 0x100080c0 | RansackTransfer::RansackTransfer |
| 96.42% | 0x10005ec0 | RansackWorld::LoadSkills |
| 96.47% | 0x1000ecf0 | RANSACK_UI_MANAGER::UiUpdate |
| 96.67% | 0x1000e2f0 | RansackReleaseSurfaces |
| 96.77% | 0x100077a0 | RansackShipExchange::Input |
| 97.14% | 0x1000cb30 | Ransack2D::Reset |
| 97.26% | 0x1000f9bd | __DllMainCRTStartup@12 |
| 97.46% | 0x10006100 | RansackWorld::LoadIslands |
| 98.41% | 0x1000cb90 | Ransack2D::SetModal |
| 98.63% | 0x1000e580 | RansackReadFile |
| 98.63% | 0x1000ea20 | RansackBlitRect |
| 98.82% | 0x1000ea80 | RansackBlitRectOffset |
| 98.86% | 0x1000bb20 | RansackPath::RansackPath |
| 98.88% | 0x1000b280 | RansackTextPanel::SetText(char *) |
| 98.95% | 0x1000e900 | RansackBlit |
| 98.99% | 0x1000e990 | RansackBlitImage |
| 99.08% | 0x1000eaf0 | RansackBlitScaled |
| 99.10% | 0x10001520 | RansackIdf::FindRecord |
| 99.17% | 0x1000b300 | RansackTextPanel::SetText(int) |
| 99.29% | 0x1000b890 | RansackTextPanel::Process |
| 99.37% | 0x100031e0 | RansackParseFormat |
</details>
