# RANSACK.dll — reconstruction notes (first pass)

## Target / build configuration

- Target `RANSACK`, DLL, reference `ref/MODULES/RANSACK.dll`.
- Toolchain: `SD1_TC=rtm` (reference module objects carry `0x0b/8168`; RTM `c1/c2`).
- `tools/recon/targets.json` RANSACK cflags:
  `["/Od","/Og","/Oi","/Ot","/Oy","/Ob2","/Gs","/Ow"]`.
  This keeps reference's non-COMDAT distinct bodies (notably the shared `ret`
  slots at `0x10001680` and `0x1000a7a0` stay distinct in our build) and uses
  `/Ob2` inline policy as in the reference. No `/Gy`, `/GF`.
- Source split for matching reference call/inline shape:
  - `c_control.cpp`: `RansackControl::RansackControl` and `RansackGetCursor`.
  - `b_fill.cpp`: `RansackFillRect` (out-of-line from `RansackLoadLayoutRect`).
  - `e_editbox.cpp`: `RansackEditBox` methods (out-of-line from
    `Ransack2D::CreateEditBox`).
- Sources are grouped from the original headers/classes; where the original
  translation-unit split prevented inlining (base ctor, editbox methods, fill
  helper, cursor helper), matching helpers live in separate `.cpp` files.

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
| `build_debug_vc6.py` `.text` parity | `0x156ca bytes on both sides` |
| reccmp Accuracy | **77.49%** |
| reccmp Progress | **77.49%** |
| reccmp Implemented | **100.00% (196 / 196)** |
| `function_count` | 196 (195 FUNCTION markers + automatically paired DLL entry point) |
| perfect function rows | 60 of 196 |
| vtables | 10/10, **100% match** (`RansackIdf`, `RansackWindow`, `Entity`, `RansackEntity`, `RansackShipExchange`, `RansackTransfer`, `RansackControl`, `RansackButton`, `RansackTextPanel`, `RansackEditBox`) |
| datacmp | **692 variables, 0 issues** |
| verexp | empty (no export mismatches) |
| annotation lint `--strict` | clean |
| blindspots | inventory 378, annotated 371 at start + 1 interior, documented-unannotated 6, **blind 0 procedures / 0 bytes**, **gap-unexplained 0**, Ghidra 300 same_start / 0 Ghidra-only |
| structure audit | **0 strong** structure-only starts; module range has only alignment padding plus two 1-byte trailing table bytes documented below |

Warnings in build: `g_uifw.cpp(43) C4700 local 'center' used uninitialized` (the
reference function also has the uninitialized `center` fallback at
`0x10003016`/`0x10003016` path; kept to match) and
`f_font.cpp(412) C4806` (mirrors reference's `((flags2 & 1) == 0) | 4` DrawText
flag expression). Neither warning is an error or a functional divergence.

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

## Residues (first-pass compiler/source-shape, not missing bodies)

All 196 reccmp function rows are implemented and paired; `Implemented` is
196/196. The remaining Accuracy gap is instruction-level codegen in
function bodies. The rows below are the full list with matching below 100%
(sorted worst first). No row is missing a body; the differences checked are
block layout, register allocation, stack-frame/temporary layout, local
variable/struct-copy shape, float/double promotion choices, or symbol naming
for shared empty/virtual slots. The largest/representative causes:

- **Switch layout / stack slots**: `RansackShipExchangeButtonNotify`
  (12.12%) has all switch cases and guard paths implemented; VC6 lays the
  cases out in a different block order and allocates a larger stack frame than
  the reference because local pointer/temporary lifetimes in our source differ.
  `RansackWindow::Input` (60.87%) and `RansackTransfer::Input` (73.x%) are the
  same switch-case block-layout residue.
- **ProcessEvent**: `Ransack2D::ProcessEvent` (19.29%) uses the same `POINT`
  stack pair as the reference after consolidating `dx/dy`; the remaining
  difference is register/stack-slot allocation and block ordering in the long
  event switch.
- **UI manager**: `RansackUiDispatch` (19.66%), `RansackUiMouseMove` (30.97%),
  `RansackUiUpdate` (40.72%) now call the out-of-line `RansackGetCursor`
  (`0x1000e240`) as in the reference; remaining diff is stack-frame/temporary
  layout and callback register flow.
- **Button/control return values**: reference `RansackButton::GetCallback`
  leaves its callback result in EAX and `SetState`/`SetEnabledState`/`SetActive`
  return that value; our virtual slot is declared `void` to match the shared
  `ret` slot at `0x10001680`, so the three callers materialize an explicit
  return value (`SetState` 40.00%, `SetEnabledState` 50.00%,
  `SetActive` 72.73%). The `void` slot matches the reference's ret-only shared
  body; the remaining 3 rows are source-signature residue only.
- **Shared no-op symbol naming**: `RansackEntity::~RansackEntity` (91.80%),
  `RansackFont::~RansackFont` (62.07%) and `$CRT_CPP_Initializer(2)` (50.00%)
  reference the folded `ret` at `0x1000a7a0` (catalogued as
  `RansackEditBox::GetCallback`); our binary emits distinct `ret` symbols
  (`RansackControl::~RansackControl`, `RANSACK_UI_MANAGER::~…`) because
  `/Gy` COMDAT folding is deliberately off.
- **Floating point / locals**: `RansackTransfer::Render` (31.29%),
  `RansackFont::MeasureFont` (28.21%), `RansackFont::MeasureText` (48.52%),
  `RansackFont::BlendSurfaces` (31.18%), `RansackEditBox::SetScrollPos`
  (30.77%) differ in x87/double-vs-float promotion and stack temporary slots;
  `RansackTransferShopDescNotify` (36.89%) has the same double `* 0.5`
  constant promotion instead of the reference single-precision `0.5F` multiply.
- **Struct copy**: `RansackShipExchange::OnNotify` now copies
  `RANSACK_NOTIFY_EVENT` by value like the reference (21/61 instructions
  previously); its row is 100% if checked in the final table (not listed below
  if perfect).
- **Button/Setup and small wrappers**: `RansackButton::Setup` (22.22%) has
  identical field stores but reference/store scheduling differs; the small
  setup row is pure tie-break.
- **2D destructor**: `Ransack2D::~Ransack2D` (23.33%) iterates/deletes the same
  widget array; the reference inlines the trivial `RansackControl` destructor's
  vftable reset before `operator delete`, while our out-of-line destructor call
  shape remains (cross-TU inline boundary).
- **Other low rows**: `RansackWindowButtonNotify` (24.71%),
  `RansackTransfer::SelectItem` (17.58%), `RansackTransferButtonNotify`
  (37.66%), `RansackFleetAddShip` (31.11%), `RansackLoadImageVariant` (32.61%),
  `RansackBlitBackground` (36.56%), `RansackSwapShips` (34.83%) and the
  remaining rows in the table are source-level temporary/register/layout
  residues; every referenced call and body is present in our source.

<details>
<summary>All 136 rows below 100% matching (final report)</summary>

| Matching | Address | Function |
|---:|---|---|
| 12.12% | 0x10007bc0 | RansackShipExchangeButtonNotify |
| 17.58% | 0x1000a7b0 | RansackTransfer::SelectItem |
| 19.29% | 0x1000cc50 | Ransack2D::ProcessEvent |
| 19.66% | 0x1000ef50 | RansackUiDispatch |
| 22.22% | 0x1000aa70 | RansackButton::Setup |
| 23.33% | 0x1000c750 | Ransack2D::~Ransack2D |
| 24.71% | 0x10001ef0 | RansackWindowButtonNotify |
| 28.21% | 0x1000dd20 | RansackFont::MeasureFont |
| 28.26% | 0x10002980 | RansackSyncLayoutRect |
| 30.77% | 0x1000dff0 | RansackEditBox::SetScrollPos |
| 30.97% | 0x1000edd0 | RansackUiMouseMove |
| 31.11% | 0x100021c0 | RansackFleetAddShip |
| 31.18% | 0x1000d090 | RansackFont::BlendSurfaces |
| 31.29% | 0x100093e0 | RansackTransfer::Render |
| 32.61% | 0x1000e250 | RansackLoadImageVariant |
| 34.83% | 0x10007800 | RansackShipExchange::SwapShips |
| 36.56% | 0x1000e160 | RansackBlitBackground |
| 36.89% | 0x1000a660 | RansackTransferShopDescNotify |
| 37.66% | 0x1000a170 | RansackTransferButtonNotify |
| 38.64% | 0x1000b090 | RansackTextPanel::Layout |
| 39.22% | 0x1000ba60 | RansackFindToken |
| 40.00% | 0x1000ab00 | RansackButton::SetState |
| 40.72% | 0x1000ecf0 | RansackUiUpdate |
| 41.01% | 0x10009610 | RansackTransfer::UpdateRow |
| 42.23% | 0x1000c9b0 | Ransack2D::AttachEditBoxButtons |
| 42.72% | 0x1000ec70 | RansackUiRemove |
| 43.48% | 0x1000b520 | RansackTextPanel::SetActive |
| 43.84% | 0x1000a3d0 | RansackTransferEditNotify |
| 44.23% | 0x1000a520 | RansackTransferShipDescNotify |
| 44.76% | 0x1000e630 | RansackClipScreenRects |
| 45.22% | 0x100090e0 | RansackTransfer::Update |
| 45.26% | 0x10004610 | RansackDrawTextBlock |
| 47.42% | 0x1000e5d0 | RansackSplitToken |
| 48.06% | 0x1000e430 | RansackLoadImage |
| 48.52% | 0x1000dc40 | RansackFont::MeasureText |
| 49.32% | 0x10004c80 | RansackFindShipIndex |
| 49.62% | 0x1000e780 | RansackClipRects |
| 50.00% | 0x10002330 | $CRT_CPP_Initializer(2) |
| 50.00% | 0x10002b70 | RansackSwitchScreen |
| 50.00% | 0x1000ab20 | RansackButton::SetEnabledState |
| 50.73% | 0x10002ba0 | RansackEntity::Realize |
| 52.76% | 0x100097d0 | RansackTransfer::RenderList |
| 52.83% | 0x10002280 | RansackFleetRemoveSlot |
| 53.78% | 0x1000ebf0 | RansackUiAdd |
| 56.00% | 0x100049e0 | RansackCreateTextBox |
| 57.83% | 0x1000c6b0 | Ransack2D::Ransack2D |
| 58.06% | 0x1000bc00 | RansackPath::ResolveTemplate |
| 58.62% | 0x10002e50 | RansackEntity::ProcessMessage |
| 59.01% | 0x1000bdb0 | RansackPath::ResolveApp |
| 60.87% | 0x10001a10 | RansackWindow::Input |
| 61.90% | 0x10001690 | RansackWindow::~RansackWindow |
| 62.07% | 0x1000d560 | RansackFont::~RansackFont |
| 62.50% | 0x1000ebd0 | RANSACK_UI_MANAGER::RANSACK_UI_MANAGER |
| 64.58% | 0x1000eee0 | RansackUiBringToFront |
| 64.60% | 0x10006530 | RansackShipExchange::Create |
| 65.33% | 0x10008160 | RansackTransfer::Create |
| 65.51% | 0x1000d840 | RansackDrawText |
| 66.44% | 0x1000abb0 | RansackButton::Process |
| 66.67% | 0x1000dea0 | RansackEditBox::SetActive |
| 66.84% | 0x10008df0 | RansackTransfer::Show |
| 67.33% | 0x10009b00 | RansackTransfer::MouseMove |
| 67.72% | 0x1000c550 | RansackPath::GetIntList |
| 68.24% | 0x10009dc0 | RansackTransfer::AdjustItem |
| 68.51% | 0x1000b640 | RansackTextPanel::HandleKey |
| 68.92% | 0x1000d470 | RansackFont::RansackFont |
| 69.57% | 0x1000a8c0 | RansackControl::RansackControl |
| 69.57% | 0x1000d330 | RansackFont::ClipBlit |
| 69.78% | 0x1000d5e0 | RansackFont::GetFont |
| 70.50% | 0x1000c3b0 | RansackPath::GetRectKey |
| 72.73% | 0x1000ab70 | RansackButton::SetActive |
| 73.05% | 0x1000deb0 | RansackEditBox::UpdateScrollBar |
| 73.13% | 0x10009c20 | RansackTransfer::Input |
| 74.01% | 0x10002fb0 | RansackLayoutPositions |
| 74.73% | 0x100016d0 | RansackWindow::Create |
| 74.87% | 0x10007100 | RansackShipExchange::UpdateShipInfo |
| 75.00% | 0x10008120 | RansackTransfer::~RansackTransfer |
| 75.25% | 0x10003970 | RansackParseFormatEx |
| 75.93% | 0x1000c7d0 | Ransack2D::CreateButton |
| 76.19% | 0x1000b540 | RansackTextPanel::InputChar |
| 76.24% | 0x1000c020 | RansackPath::ReadKey |
| 76.52% | 0x10005cf0 | RansackWorld::LoadItems |
| 76.60% | 0x1000eea0 | RansackUiNotify |
| 77.25% | 0x10002410 | RansackEntity::Init |
| 77.33% | 0x10002dd0 | RansackEntity::f4 |
| 77.52% | 0x1000c250 | RansackPath::GetKeyInto |
| 78.87% | 0x1000c130 | RansackPath::GetKey |
| 80.00% | 0x100080b0 | RansackShipExchangeSwapCallback |
| 80.00% | 0x1000a9b0 | RansackControl::SetSize |
| 80.00% | 0x1000e130 | RansackFileExists |
| 80.18% | 0x1000b3d0 | RansackTextPanel::GetCallback |
| 80.81% | 0x1000af40 | RansackTextPanel::Setup |
| 81.82% | 0x1000bd80 | RansackPath::ResolveKey |
| 81.97% | 0x1000eb90 | RansackBlitRects |
| 82.76% | 0x10005490 | RansackWorld::LoadCannons |
| 82.96% | 0x100035f0 | RansackCreateText |
| 83.33% | 0x10002a80 | RansackLoadLayoutRect |
| 83.33% | 0x10006fe0 | RansackShipExchange::Show |
| 84.76% | 0x10002010 | RansackWindowEditNotify |
| 84.89% | 0x10003e40 | RansackCreateButton |
| 85.86% | 0x10001be0 | RansackWindow::OpenDialog |
| 86.40% | 0x10006ef0 | RansackShipExchange::UpdateShipDisplay |
| 87.50% | 0x1000e0e0 | RansackRegisterApi2D |
| 88.00% | 0x10002f80 | RansackEntity::f5 |
| 88.48% | 0x10007f60 | RansackShipExchangeEditNotify |
| 90.00% | 0x1000e1f0 | RansackScaleRect |
| 90.14% | 0x1000e380 | RansackCreateImage |
| 90.91% | 0x1000ddd0 | RansackEditBox::Reset |
| 91.43% | 0x1000de10 | RansackEditBox::Setup |
| 91.67% | 0x1000e350 | RansackCreateSurface |
| 91.80% | 0x10002340 | RansackEntity::~RansackEntity |
| 93.75% | 0x100064c0 | RansackShipExchange::RansackShipExchange |
| 94.12% | 0x10001610 | RansackWindow::RansackWindow |
| 94.34% | 0x1000c910 | Ransack2D::CreateEditBox |
| 94.44% | 0x10001140 | RansackIdf::Open |
| 94.59% | 0x10005e60 | RansackWorld::FindShip |
| 94.64% | 0x1000c870 | Ransack2D::CreateTextPanel |
| 94.74% | 0x100080c0 | RansackTransfer::RansackTransfer |
| 96.42% | 0x10005ec0 | RansackWorld::LoadSkills |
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
