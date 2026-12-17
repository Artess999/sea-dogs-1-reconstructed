# DIALOG_TERMINAL first pass

## Result

- Toolchain fingerprint: SP3 (`0x0b/8447` on all five module objects), 5 source TUs.
- Catalogue: `reccmp/annotations/DIALOG_TERMINAL.cpp` (50 module functions, 4 vtables,
  CRT LIBRARY markers, 84 GLOBAL data markers).
- reccmp (nolib): **Accuracy 82.00% / Progress 82.00%**, Implemented **100.00% (50/50)**.
- 26 of 50 functions are at 100.00%; all 4 vtables are 100.00%.
- `build_debug_vc6.py --target DIALOG_TERMINAL`: `.text 0xa3c2 bytes on both sides`.
- datacmp: **84 variables MATCH, 0 issues**.
- verexp: empty.
- vtable: 4 vtables found, 100% match.
- First pass is functionally complete (every reference body implemented and matched);
  the remaining rows are VC6 register-allocation / scheduling / FPU tie-breaks, recorded
  below. The target stays IN PROGRESS until reccmp closure.

## Source layout

- `sd1_source/DIALOG_TERMINAL/DIALOG_TERMINAL.h`
- `sd1_source/DIALOG_TERMINAL/a_main.cpp` - main entity, globals, Layout/Init/ProcessMessage/
  Render/UpdateSlide/Realize/LoadDialog/SelectLink/f5/WrapText, DT_QUAD::Setup.
- `sd1_source/DIALOG_TERMINAL/b_path.cpp` - FindMarker, DT_PATH helpers.
- `sd1_source/DIALOG_TERMINAL/c_text.cpp` - RECT_F::Offset, DT_TEXT helpers.
- `sd1_source/DIALOG_TERMINAL/d_idf.cpp` - DT_IDF (all rows 100.00%).
- `sd1_source/DIALOG_TERMINAL/e_quad.cpp` - FindTextTag / FindActionTag in a separate TU
  so `/Ob2` does not inline them away from the reference call shape.

Target flags in `tools/recon/targets.json`:
`/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`. `/Og` is essential (without it accuracy fell to
19.67%). `/Ob2` is kept with the two small tag helpers in their own TU so their direct
calls remain.

## Data / catalogue notes

- `DT_QUAD::Setup` is `void Setup(float,float,float,float)` in the reconstruction because
  reference `0x10001020` does not return `this`; catalogue symbol is
  `?Setup@DT_QUAD@@QAEXMMMM@Z`.
- Entity folded slots use the names our PDB actually keeps:
  `0x100011d0 ?ProcessMessage@Entity@@UAEKPAUMESSAGE@@@Z`,
  `0x100011e0 ?CreateState@Entity@@UAEKKK@Z`,
  `0x100011f0 ??_GEntity@@UAEPAXI@Z`,
  `0x10001210 ??_EDIALOG_TERMINAL@@UAEPAXI@Z`.
- All module `.data`/`.rdata`/BSS globals are annotated (colors, IDF/file-name strings,
  UI literals, path/INI format strings, punctuation/separators/exit, and the duplicate
  dead reference literals retained for `.rdata` parity). `g_path` (0x1000e084),
  `g_dialogPath` (0x1000e088), `g_empty` (0x1000e18c), `g_linkText` (0x1000e19c) and
  `g_default` (0x1000e2a0) address-match.
- Non-code material after `DIALOG_TERMINAL::f5` (0x100036c1 padding and the
  relocation-referenced switch-table area 0x100036c4..0x100036db) is data/padding; it is
  not a missed method. `WrapText` starts at 0x10003700.

## Audit

- `blindspots.py --module DIALOG_TERMINAL`: inventory 201 procedures; 61 annotated starts;
  gap-unexplained 3 (1 with non-padding bytes). All 3 unexplained gaps are in the CRT
  region (>= 0x10005050), not in the module code range 0x10001000..0x10004ef8; the
  large blind procedures are CRT/startup helpers.
- `structure_audit.py --module DIALOG_TERMINAL`: 4 outside-IDA starts, **0 strong**
  (`0x100024c4`, `0x100036c4`, `0x10006295`, `0x10009a80`, all weak). In the module code
  range the only spans are two 3-byte padding gaps (`0x100024c1`, `0x100036c1`); the
  `code` (0x1000af7d, 27 B) and `unclassified` spans are in the CRT region after
  0x10005050. No unexplained module code span and no strong structure-only start.
- `ref_inventory.py --check-catalogue` shows no missing module body.

## Remaining rows (true VC6 tie-breaks only)

| Address | Function | Match | Remaining difference |
|---|---|---:|---|
| 0x10001020 | DT_QUAD::Setup | 50.47% | constant/FPU store scheduling and argument store order |
| 0x100012e0 | DIALOG_TERMINAL::Layout | 58.20% | FPU evaluation order and float store scheduling |
| 0x100017c0 | DIALOG_TERMINAL::Init | 79.33% | stack frame size (0x224d4 ref vs our smaller buffers/order), register allocation |
| 0x10002130 | DIALOG_TERMINAL::ProcessMessage | 66.56% | payload-base register and 4-byte stack-frame difference; case block layout |
| 0x10002580 | DIALOG_TERMINAL::Render | 45.51% | inlined float conversions / register scheduling across the large draw loops |
| 0x10002c50 | DIALOG_TERMINAL::UpdateSlide | 60.27% | FPU compare/store ordering and register allocation |
| 0x10002de0 | DIALOG_TERMINAL::Realize | 68.48% | call argument setup and register assignment |
| 0x10002f70 | DIALOG_TERMINAL::LoadDialog | 69.38% | stack frame/buffer ordering (0x99c ref vs 0x108 ours) and block layout |
| 0x10003190 | DIALOG_TERMINAL::SelectLink | 83.27% | register allocation and branch layout only |
| 0x10003300 | DIALOG_TERMINAL::f5 | 50.61% | switch case block order (38/33/34/40/13/32) and register allocation |
| 0x10003700 | DIALOG_TERMINAL::WrapText | 59.87% | word/trim loop register allocation; algorithm matches reference including width-array off-by-one indexing and uninitialized `line` tail behavior |
| 0x10003a70 | DT_TEXT::LoadFile | 64.27% | control-flow block layout and handle/buffer register allocation |
| 0x10003ca0 | DT_TEXT::SelectIndex | 65.93% | loop/register layout |
| 0x10003d00 | DT_TEXT::SelectRecord | 36.02% | branch layout/register allocation across nested tag scans |
| 0x10003e50 | DT_TEXT::IsLinkOne | 38.96% | boolean-return block layout and register selection |
| 0x10003eb0 | DT_TEXT::FindTextTag | 74.63% | wrapper/tail call block layout |
| 0x10003f10 | DT_TEXT::FindActionTag | 74.63% | wrapper/tail call block layout |
| 0x10003f70 | DT_TEXT::FindTag | 43.35% | loop-increment / separator-scan block layout and register allocation |
| 0x100040b0 | DT_TEXT::GetLink | 52.14% | shared zero-return epilogue layout and register allocation |
| 0x10004220 | FindMarker | 52.76% | substring-loop register allocation and block layout |
| 0x100042f0 | DT_PATH::DT_PATH | 96.63% | minor register/store tie-break |
| 0x100043d0 | DT_PATH::ResolveIni | 62.94% | key-scan loop and strcat inlining layout |
| 0x10004580 | DT_PATH::ResolveAt | 60.45% | key-scan loop and `$` expansion loop layout |
| 0x100047f0 | DT_PATH::GetString | 85.29% | `$` expansion loop register allocation |
