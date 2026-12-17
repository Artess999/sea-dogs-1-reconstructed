# DIALOG_TERMINAL reconstruction

## Result (second pass)

- Toolchain fingerprint: SP3 (`0x0b/8447` on all five module objects), 5 source TUs.
- Catalogue: `reccmp/annotations/DIALOG_TERMINAL.cpp` (50 module functions, 4 vtables,
  CRT LIBRARY markers, 84 GLOBAL data markers).
- reccmp (nolib): **Accuracy 86.45% / Progress 86.45%**, Implemented **100.00% (50/50)**.
- 28 of 50 functions are at 100.00%; all 4 vtables are 100.00%.
- `build_debug_vc6.py --target DIALOG_TERMINAL`: `.text 0xa362 bytes on both sides`.
- datacmp: **84 variables MATCH, 0 issues**.
- verexp: empty.
- vtable: 4 vtables found, 100% match.
- First pass was committed at 98148e7 (82.00%). This pass raises it to 86.45%.
- Target still IN PROGRESS until reccmp closure; all remaining rows are VC6
  register-allocation / FP conversion / scheduling tie-breaks (all calls, slots,
  branches, constants and offsets are implemented).

## Source layout

- `sd1_source/DIALOG_TERMINAL/DIALOG_TERMINAL.h`
- `sd1_source/DIALOG_TERMINAL/a_main.cpp` - main entity, globals, Layout/Init/ProcessMessage/
  Render/UpdateSlide/Realize/LoadDialog/SelectLink/f5/WrapText, DT_QUAD::Setup.
- `sd1_source/DIALOG_TERMINAL/b_path.cpp` - FindMarker, DT_PATH helpers.
- `sd1_source/DIALOG_TERMINAL/c_text.cpp` - RECT_F::Offset, DT_TEXT helpers.
- `sd1_source/DIALOG_TERMINAL/d_idf.cpp` - DT_IDF (all rows 100.00%).
- `sd1_source/DIALOG_TERMINAL/e_quad.cpp` - FindTextTag / FindActionTag in a separate TU
  so `/Ob2` does not inline them away from the reference call shape.

Target flags in `tools/recon/targets.json` (committed with 98148e7):
`/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`.

## What changed in this pass

- Matching reference stack frames and shared locals:
  - `DT_TEXT` helpers now use the address-taken parameter slot (`char *` API) the way
    the reference does (`SelectRecord`, `LoadFile`, `LoadDialog`), and LoadFile uses
    `m_fileSize` directly. LoadFile 64.27 -> 95.22.
  - `Init`: moved shared RGB/font locals to the reference declaration order/type,
    producing the exact 0x224d4 frame and matching ssanf pointer order; also matched
    the float height/line-height and button-rectangle formulas. 79.33 -> 93.27.
  - `ProcessMessage`: moved the two 256/260 byte text buffers to function scope so their
    placement matches; f5/0x202 payload signed comparisons matched.
  - `LoadDialog`: corrected the index-selection branch order and float height multiply.
    69.38 -> 73.12.
- Source-form matching:
  - `FindTextTag`/`FindActionTag`: single running index variable removes the stray
    extra `test` after `inc`; both now 100.00% (previously 74.63).
  - `SelectLink`: returns `int` (reference has `xor eax,eax` epilogues); 83.27 -> 84.21.
  - `GetLink`: combined early guards and reference `if(c!=...) { ++pos; ... }` loop with
    a single failure exit; 52.14 -> 79.44.
  - `IsLinkOne`: reference loop/break form; 38.96 -> 55.26.
  - `f5`: wrapped message dispatch in a real `switch`, matching VC6 case tree and
    case-13/32 block layout; 50.61 -> 77.34.
  - `UpdateSlide`: `int delta` parameter, `double maxSlide`, direct float assignments,
    float literals; 60.27 -> 82.79.
  - `Realize`: removed double casts so `fimul/fidiv/fadd` integer-memory forms match;
    68.48 -> 76.92.
  - `WrapText`: restructured word/trim loops without a flag; 59.87 -> 62.28.
  - `Render`: restored two-step rect scaling and float `over`; 45.51 -> 48.69.

Tried and reverted (did not improve instruction match): generated statement-order
Layout (29.94), removing Layout duplicated locals (59.10), double Layout temporaries
(54.83), DT_PATH ctor `strcat` (88.77 vs 96.63), GetString rewritten expansion loop
(77.36 vs 85.29), SelectIndex loop-return variant (56.47 vs 66.67), IsLinkOne extra
local variant (38.96 vs 55.26).

## Data / catalogue notes

- `DT_QUAD::Setup` is `void Setup(float,float,float,float)` because reference
  0x10001020 does not return `this`; symbol `?Setup@DT_QUAD@@QAEXMMMM@Z`.
- Text signatures use non-const `char *` where the reference reuses the parameter slot:
  LoadFile/SelectRecord `PAD`, LoadDialog `HHPAD`; `UpdateSlide` takes signed `int` (H),
  `SelectLink` returns `int` (`QAEHHH@Z`).
- Entity folded slots use our PDB names:
  `0x100011d0 ?ProcessMessage@Entity@@UAEKPAUMESSAGE@@@Z`,
  `0x100011e0 ?CreateState@Entity@@UAEKKK@Z`,
  `0x100011f0 ??_GEntity@@UAEPAXI@Z`,
  `0x10001210 ??_EDIALOG_TERMINAL@@UAEPAXI@Z`.
- All module `.data`/`.rdata`/BSS globals are annotated (84 variables all MATCH),
  including duplicate dead reference literals for `.rdata` parity.
- Non-code material after f5 (0x100036c1 padding and switch-table area
  0x100036c4..0x100036db) is data/padding, not a missed method.

## Audit

- `blindspots.py`: inventory 201 procedures; 61 annotated starts; gap-unexplained 3
  (1 non-padding), all CRT region >= 0x10005050, outside module range 0x10001000..0x10004ef8.
- `structure_audit.py`: 4 outside-IDA starts, **0 strong**; module range has only two
  3-byte padding gaps (0x100024c1, 0x100036c1). Code/unclassified spans are CRT >= 0x10005050.
- `ref_inventory.py --check-catalogue`: no missing module body.

## Remaining rows

| Address | Function | Match | Remaining difference |
|---|---|---:|---|
| 0x10001020 | DT_QUAD::Setup | 50.47% | constant-register hoisting/FP schedule; field store order |
| 0x100012e0 | DIALOG_TERMINAL::Layout | 61.06% | extra FP spill slot (0x14 vs 0x10 frame), face store scheduling/FP order |
| 0x100017c0 | DIALOG_TERMINAL::Init | 93.27% | call-result register choices in v88/v92/button block; chkstk call name |
| 0x10002130 | DIALOG_TERMINAL::ProcessMessage | 66.87% | 4-byte stack slot (payload ptr spill) and payload register folding |
| 0x10002580 | DIALOG_TERMINAL::Render | 48.69% | stack-local layout/scheduling across large draw block |
| 0x10002c50 | DIALOG_TERMINAL::UpdateSlide | 82.79% | `fimul/fidiv` vs `fild/fmul` instruction selection and FPU scheduling |
| 0x10002de0 | DIALOG_TERMINAL::Realize | 76.92% | register allocation/order in scroll step branches |
| 0x10002f70 | DIALOG_TERMINAL::LoadDialog | 73.12% | reference 0x99c frame vs 0x108 (unused 0x894 local area in reference), stack offsets |
| 0x10003190 | DIALOG_TERMINAL::SelectLink | 84.21% | ESI shrink-wrap vs prologue save; else-branch register choice |
| 0x10003300 | DIALOG_TERMINAL::f5 | 77.34% | block offsets from differing case block lengths; point register swap |
| 0x10003700 | DIALOG_TERMINAL::WrapText | 62.28% | local scalar slot layout and loop block order |
| 0x10003a70 | DT_TEXT::LoadFile | 95.22% | tail loop branch layout / shared return epilogues |
| 0x10003ca0 | DT_TEXT::SelectIndex | 66.67% | ESI/EDI swap between `this` and loop count |
| 0x10003d00 | DT_TEXT::SelectRecord | 47.34% | ESI/EDI swap and return0 epilogue placement |
| 0x10003e50 | DT_TEXT::IsLinkOne | 55.26% | register choice (no EBX) and epilogue order |
| 0x10003f70 | DT_TEXT::FindTag | 43.35% | register spill choice (`found` ECX vs stack); separator loop layout |
| 0x100040b0 | DT_TEXT::GetLink | 79.44% | loop init order, branch targets/epilogue block layout, zero-return blocks |
| 0x10004220 | FindMarker | 52.76% | loop/register shape and shared trim/fail epilogue |
| 0x100042f0 | DT_PATH::DT_PATH | 96.63% | minor register/store tie-break |
| 0x100043d0 | DT_PATH::ResolveIni | 62.94% | prologue/register layout and key-scan block order |
| 0x10004580 | DT_PATH::ResolveAt | 60.45% | register layout and `$` expansion loop ordering |
| 0x100047f0 | DT_PATH::GetString | 85.29% | ESI/EDI push placement and `$` expansion loop |
