# DIALOG_TERMINAL reconstruction

## Result

- Original-engine bugs recorded: #35 (class name stale in bug-log),
  #36 (erroneous classification pending bug-log fix), #255, #300-#304, #468,
  #472, #474, #475. Open source/EOL finding: `f_link.cpp` is LF-only
  (B14-m06).

- Toolchain fingerprint: SP3 (`0x0b/8447`), six source TUs: `a_main.cpp`, `b_path.cpp`, `c_text.cpp`, `d_idf.cpp`, `e_quad.cpp`, `f_link.cpp`.
  Fingerprint verdict remains `LIB-DIFF` (ref-only Rich entry `0xc1c7b`), as in the
  earlier passes.
- Catalogue: `reccmp/annotations/DIALOG_TERMINAL.cpp` (50 FUNCTION, 20 LIBRARY, 4 VTABLE,
  12 GLOBAL + 72 STRING data markers).
- reccmp (nolib): **Accuracy 99.497930% / Progress 99.497930%**, Implemented **100.00% (50/50)**.
- 46 of 50 functions are at 100.00%; all 4 vtables are 100.00%.
- `build_debug_vc6.py --target DIALOG_TERMINAL`: `.text 0xa482 bytes accepted/analysis` (ref `0xa45c`).
- datacmp: **12 variables MATCH, 0 issues** (12 `GLOBAL` variables; 72 `STRING` literals).
- verexp: empty (exit 0).
- vtable: 4 vtables found, 100% match.
- Commit history: first pass `98148e7` (82.00%), second pass `721783b` (86.45%),
  third pass to 90.31%, plus `SelectLink` 96.39 -> 100.00% (90.38%) and
  `Init` 93.41 -> 100.00% (90.61%).
- Target still IN PROGRESS until reccmp closure; all remaining rows are VC6
  register-allocation / FP conversion / scheduling tie-breaks (all calls, slots,
  branches, constants and offsets are implemented).

## Source layout

- `sd1_source/DIALOG_TERMINAL/DIALOG_TERMINAL.h`
- `sd1_source/DIALOG_TERMINAL/a_main.cpp` - main entity, globals, Layout/Init/ProcessMessage/
  Render/UpdateSlide/Execute/Realize/LoadDialog/SelectLink/ProcessMessage/WrapText, DT_QUAD::Setup.
- `sd1_source/DIALOG_TERMINAL/b_path.cpp` - FindMarker, LOCALIZED_PATH helpers.
- `sd1_source/DIALOG_TERMINAL/c_text.cpp` - RECT_F::Offset, DT_TEXT helpers.
- `sd1_source/DIALOG_TERMINAL/d_idf.cpp` - IDF (all rows 100.00%).
- `sd1_source/DIALOG_TERMINAL/e_quad.cpp` - FindTextTag / FindActionTag in a separate TU
  so `/Ob2` does not inline them away from the reference call shape.
- `sd1_source/DIALOG_TERMINAL/f_link.cpp` - `DT_TEXT::IsLinkOne` in a separate TU so
  `/Ob2` does not inline it into `SelectRecord` and drop the standalone symbol.

Target flags in `tools/recon/targets.json` (committed with 98148e7):
`/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`.

## Layout pass (2026-12-24)

- Rechecked the reference body (`0x100012e0`) and fixed the semantic errors:
  `m_faces[4].a` is `0.375f` (reference immediate `0x3EC00000`, not
  `0.3125f`); the tail uses single-precision arithmetic
  (`m_layout.top - (float)m_lineHeight / (float)m_screenH` and
  `m_layout.top - 0.0016666667f`), removing the extra `double` temp/frame
  slot; and the 16 zero bytes of `m_slideRect` come from the inlined
  `memset(&m_slideRect, 0, sizeof(m_slideRect))`.
- Reordered face-field assignments to `x, y, u, a, b, v, color, back`
  (reference constant-store order `u, a, b, v, color`), moved `m_layout.left`
  before `m_layout.right`, and dropped the redundant
  `faceXMiddleCopy`/`faceYLowerCopy` temporaries. The compiled function now
  has the exact reference instruction multiset (only .rdata constant addresses
  differ), including the `fld/fstp` x87 stack pop order and the integer
  `mov ebp,[esp+0x1c]` copy for `m_faces[10].x`.
- 61.06 -> 80.08 (overall Accuracy 94.52 -> 94.90). Remaining difference is
  pure C2 memory-store scheduling order: the same face stores are interleaved
  around the FPU ops/constants in a different order (no missing instructions,
  branches, calls, values or offsets).

### Layout closure (2026-12-26)

- Rechecked the reference `0x100012e0` body and the earlier probe: the
  instruction multiset was already identical. The residual was C2 tuple
  grouping/window placement, which depends on source syntax even when the
  machine instruction sequence is unchanged.
- Restored the original source shape for `DIALOG_TERMINAL::Layout`:
  a static `__inline InitFace(face, color, x, y, u, v, a, b, back)` helper
  (the shared sibling helper body order `x,y,u,a,b,v,color,back`), implicit
  conversions for `bottomCoord` and `m_layout.top`, compound statement splits
  for `m_leftPanelRect.top` (`+= 0.015; *= height`) and
  `m_textAreaRect.top` (`+= 0.023333333f; *= height`), and the explicit
  `lineHeight` temporary before `slideUnit`. The literal is
  `0.023333333f` (bits `0x3cbf258c`, not `0x3cbf258a`).
- The compiled Layout now matches the reference body instruction-for-instruction
  at 100.00% (256/256 instructions, 1241 bytes); `.text` parity remains
  `0xa482` bytes, datacmp 0 issues, catalogue check clean. Overall module
  Accuracy/Progress moved 99.10% -> 99.497930%.

## UpdateSlide pass (2026-12-22)

- The reference branches use unsigned-to-float conversions for the whole
  product: `m_slide -= (float)(maxSlide * UIntToFloat(delta) / UIntToFloat(m_slideDuration))`
  and `m_slide += (float)(UIntToDouble(delta) * maxSlide / UIntToFloat(m_slideDuration))`.
  VC6 lowers `unsigned int -> float` through the shared 8-byte zero-extended
  temp (`mov [esp+0x10], reg; mov [esp+0x14], 0`) and then folds the load into
  the x87 integer-memory forms `fimul dword [temp]` / `fidiv dword [temp]`
  (the `unsigned int -> double` delta in the positive branch stays
  `fild qword [temp]`); this reproduces both branch instruction streams and the
  `fsubr [m_slide]` / `fadd [m_slide]` forms exactly.
- The state dispatch is `if (m_slideState > 0) ... else if (m_slideState < 0) ...`,
  which emits the reference `jge` guard on the second branch.
- 82.79 -> 98.20. The remaining difference was the tail scheduler placement
  of `fadd [m_slide]`/`fadd 1.0` relative to the `memcpy` `movsb` and
  `surfaceDesc[0] = 1` store.
- Closed at 100.00 with a separate `double panelInset = screenHeight * 0.24;`
  temporary (`panelTopY = screenHeight - panelInset + m_slide`); this changes
  the C2 dependency/priority graph so the reference interleave `movsb /
  fadd m_slide / store 1 / fadd 1.0` is emitted, without changing any x87
  operation or operand. The function is now byte-identical to the reference.

## ProcessMessage(DWORD,DWORD,DWORD) pass (2026-12-22)

- Split `lparam` directly into a `POINT point` (`point.x = LOWORD(lparam)`, scalar `y = HIWORD(lparam)`,
  then `point.y = y`) and moved the two scroll-button resets before the POINT setup in case
  0x202, reproducing the reference `shr`/`and` order, `ebx`/`edi` roles, `y` spill into the
  incoming argument slot, and the store ordering.
- Dropped the redundant `m_nodeCount` guard before each node loop (the loop head emits the
  single reference check), used the comma increment `++i, ++node` to get `inc ecx` before
  `add edx,0x430`, and moved the case-0x202 `float fy = (float)y` into the loop body so the
  compiler emits `fild`/`fstp` after the loop-head check; the hover loop compares `(float)y`
  directly against the node rect, keeping `y` in x87 across iterations with the final `fstp st`.
- The whole function now matches 85.20 -> 100.00 (overall Accuracy 91.22 -> 91.58).

## LoadDialog pass (2026-12-23)

- Added the 0x894-byte local record buffer and the reference's pre-loop
  `m_nodeCount = *(int *)recordData` read, restoring the 0x99c frame and all
  stack offsets.
- Changed the link loop to direct `m_nodes[i]` / `m_text.m_links[i]` indexing
  with the 1-based display index `i + 1`; this reproduces the reference `ebx`
  induction variable, `ebp` node pointer, `ebp`/`ebx` prologue register roles,
  and tail scheduling. 75.86 -> 100.00.

## ProcessMessage(LPBYTE) pass (2026-12-22)

- Replaced the local `DT_MESSAGE_*` overlays with the shared
  `MESSAGE_PAYLOAD_STRING` view (`COMMON_H/message.h`) and a payload cursor whose
  fields are read through that struct (`length` / `text`).  The cursor is advanced
  through the variable-length strings instead of precomputing the payload pointer
  once; case 1 reads the offset before copying the dialog name.  This reproduces
  the reference prologue, frame (`0x218`), register roles and every case body:
  85.54 -> 95.05.
- The remaining diff is a pure C2 scheduler tie-break in case 7.  Reference emits
  `mov ebx,[edx]` then `add edx,4` after the first inlined `strcpy` copy block;
  ours lets `sched_break_dep_by_displacement` schedule `add edx,4` first and
  adjust the load to `[edx-4]` late (also moving the `fileName` lea and xor/and
  by one slot).  Instruction multisets, branches, calls and data are identical;
  the 1-byte shift changes rel32 jump targets and the switch table entries by +1.
  Tried source/expression/alias/declaration/pointer-type variants and the C2
  `/Od /Og /Oi /Ot` flag orderings; they lower to the same post-regalloc tuple
  order and schedule.

### ProcessMessage(LPBYTE) residue re-check (2026-12-26)

- Rechecked `0x10002130` against the compiler sources and fresh isolated
  compiles. The source already has the reference's exact instruction multiset,
  frame (`0x218`), registers and data references; only the case-7 schedule
  differs (`add edx,4` before the second `mov ebx,[edx]`, which turns the load
  into `[edx-4]`).
- Confirmed the case-7 block is one scheduling window: `sched_region_end`
  stops at branches/calls and the block is below its `0x51`-tuple cap. In
  `sched_compute_priorities` / `sched_break_dep_by_displacement` the softened
  WAR edge between the second load and `add edx,4` is resolved by the C2
  list-scheduler priority (`sched_ready_insert` ties use tuple index), matching
  the existing residue description.
- Additional variants beyond the earlier pass: all semantic orderings of the
  first/second string loads and copies, pointer/union/struct views
  (`MESSAGE_PAYLOAD_STRING *`, raw `dword *`, inline cursor helpers), const and
  register qualifiers, explicit conversions, inferred pointer temporaries and
  no-op expression forms all lower to the same post-RA tuple order and
  schedule. Compiler options `/G3`-`/G5`, `/GB`, `/Gd`, `/Gr`, `/Gv`, `/Gw`,
  `/Gx`, `/Oa`, `/Oz`, `/Ow-` and `/O2` without `/Ot`, plus mixed C1XX/C2
  builds (8168/8472/8447) and per-function `#pragma optimize` letter probes,
  either compile byte-identically or change other instructions; `/G6` changes
  the schedule but does not reproduce the reference. `/Os`/`/Oz` do not
  reproduce the jump-table code shape. Naming recheck: reference
  `DIALOG_TERMINAL.dll` has no string naming `ProcessMessage` or its parameter;
  the canonical decorated symbol `?ProcessMessage@DIALOG_TERMINAL@@UAEKPAE@Z`
  and semantic `pData` argument are kept.
- The row stays a pure scheduling residue at 95.05%; functional identity is
  complete and the queue item is marked done.

## Execute pass (2026-12-23)

- Replaced the local scroll snapshots (`scrollPositive`/`scrollNegative`,
  `accumulatedRemainder`) with direct `m_scrollAmount`/`m_scrollRemainder`
  member expressions and ordered the negative-branch updates
  `m_scroll`, `m_scrollRemainder`, `m_scrollAmount`. This changes the live-range
  colouring (reference keeps the scroll amount in `ecx`/`edi` and the remainder
  in `edi`/`ecx`) and keeps `lea edx,[eax*8]` instead of `shl eax,3`;
  76.92 -> 100.00 (overall Accuracy 91.92 -> 92.38).

## ResolveIni pass (2026-12-23)

- Rechecked the signature against the reference tail: `ResolveIni` ends with an
  inlined `strcpy(source, destination)` whose leftover EAX is the `strlen + 1`
  value IDA misread as a returned pointer. The canonical sibling form is
  `void ResolveIni(char *source)` (`?ResolveIni@LOCALIZED_PATH@@QAEXPAD@Z`); the
  provisional `const char *` signature was replaced. `strcpy` in the tail
  reproduces the reference `not ecx` / `sub edi,ecx` / `mov eax,ecx` copy block.
- Inlined token extraction with the reference `while (1)` loop shape and
  reproduced the reference destination/remaining register split. The current
  token setup is `remaining = strlen(cursor); length = remaining; dst = keyName;
  --remaining; if (length != 0) ...`; this yields `lea esi` for `keyName`,
  `remaining` in ECX and `length` in a caller-saved register with the exact loop
  and post-loop increment sequence. The helper `ExtractToken` remains for
  `ResolveAt` only.
- 64.31 -> 91.76 (overall Accuracy 93.53 -> 94.08). Remaining difference is a
  C2 register-allocation/scheduling tie: the reference keeps `this` in its
  stack slot without hoisting the `GetPrivateProfileStringA` import target
  (so the inline `strcat` saves its length in EBX); ours hoists the import
  into EBX (forcing EDX for the strcat saved length), uses EAX instead of EDX
  for the `length` guard copy, and schedules the `source` load before the
  `destination` clear (`mov ebp,[source]` vs `mov ecx,[source]` after
  `rep stosd`). All statements, guards, calls, branches and data match.

### ResolveIni token-loop pass (2026-12-26)

- Replaced the separate `remaining`/`length` guard and delimiter temporary with
  the canonical `int length = (int)strlen(cursor); char *dst = keyName;
  while (length--) { if (*cursor == g_iniKeyDelim[0]) break; *dst++ = *cursor++; }
  *dst = 0; if (length > 0) ++cursor;` form (the same shape used by the 93.19%
  SHIP/STATUS sibling rows).  It preserves the reference token-loop instruction
  stream and selects EDX for the length guard, removing the token-guard and
  tail-strcat register hunks: 91.76 -> 93.19 (overall Accuracy 98.98 -> 99.01).
- Remaining diff: the C2 prologue schedules `mov ebp,[source]` and the marker
  address load before `rep stosd` (reference loads source into ECX after the
  clear and copies `mov ebp,ecx`), and the loop-invariant import load is kept
  in EBX (`mov ebx,[imp]; call ebx`) instead of the direct `call [imp]`, which
  also forces the first inline `strcat` length save to EDX (reference EBX).
  All statements, guards, calls, branches and data match.
- Compiler-source checks: `/Bk` IL dumps show the cursor declaration/assignment
  scope controls whether C2 puts `this` in EBX or spills it, while the hoisted
  import target tracks a free callee-saved register (`cache_loop_memory_base`
  / live-range allocation).  Source probes (cursor/marker ordering, early
  return, loop forms, declaration scopes, casts/address spellings, inline
  wrappers, pointer aliases, braces, compiler-flag variants, RTM toolchain)
  either leave this tie or change the loop/prologue instruction count; no
  clean source form reproduced the reference EBX/direct-call allocation.

## ResolveAt pass (2026-12-23)

- Rechecked the reference body (`0x10004580`) and rebuilt the source shape:
  the token extraction is inlined exactly like `ResolveIni` (`keyCursor` in
  `EBP`, `strlen(marker)` scan, `remaining`/`length` split), the `$` expansion is
  the reference `for` loop with `expandedValue[0]`/`expandedLength`
  initialized outside the `if (iniValue)` guard, and the final
  `marker = (const char *)(strlen(destination) + 1)` copy is shared with the
  `marker` return value.
- The loop is the reference rotated `while (1)` with `FindMarker(afterKey,
  g_iniAtNextMarker)`, `if (!marker) break;`, and a loop-carried
  `segmentStart`/`segmentResume` cursor. Keeping the branch-assigned
  `segmentResume` alongside `afterKey` restores the reference `0x1008` frame in
  our build; 61.57 -> 83.56 (overall Accuracy 94.08 -> 94.52).
- Remaining differences are C2 register/slot choices: reference stores
  `afterKey` at `[esp+0x10]` and its copy at `[esp+0x14]`, with `EBX` holding
  `this`; ours also keeps both locals but assigns the two stack slots in the
  opposite order and swaps the `expandedValue`/`destination` stack order, so
  every array displacement differs by 0x400. The token `length` copy is `EAX` vs
  the reference `EDX`, and the final `memcpy` length materializes `dec/inc`
  instead of folding into the `not ecx` strlen expansion. All calls, guards,
  branch targets and data references match.

### ResolveAt functional fix and 88.18% pass (2026-12-26)

- REA recheck (`ref/rea/ida/DIALOG_TERMINAL/asm/10004580.asm` and
  `ref/rea/ghidra/DIALOG_TERMINAL/asm/10004580.asm`) found a real semantic
  mismatch in the earlier source: `ResolveAt` passes `EBX` (`this`, i.e.
  `m_dir`) as `lpFileName` to `GetPrivateProfileStringA` at `0x10004645`,
  exactly like the `STATUS_PATH::ResolveAt` sibling; it does not pass
  `m_ini`. `ResolveIni` separately uses `m_ini` (`this + 0x500`). Changed the
  call to `m_dir`.
- Replaced `iniValue`/`expandedValue` with the sibling `returned`/`expanded`
  locals, changed the trailing `strlen + 1`/`memcpy` to the reference inlined
  `strcpy(source, destination)` and the reference no-return wrapper
  (`if (marker) { ... strcpy(...); }`, with `#pragma warning(disable : 4716)`).
  This restores the shared epilogue and leaves EAX as the inlined `strcpy`
  length on success, matching the reference; the array slots now match the
  reference `returned`/`expanded`/`destination`/`keyName` order and the
  `0x1008` frame.
- Compiler-source and `/FAs` probe checks confirmed that the `/Od` frame
  layout and the `afterKey`/`segmentResume` callee-saved register choice depend
  on the front-end local list/reference order; tested branch/common
  `segmentResume` assignments, declaration orders, loop shapes, simple
  `while (length--)` token form, and names. None reproduced the reference's
  combined `afterKey`/`segmentResume` slot and register allocation without
  regressing elsewhere.
- Remaining diff is the documented C2 tie: reference keeps `afterKey` at
  `[esp+0x10]`, `segmentResume` at `[esp+0x14]`, stores `segmentResume`
  commonly before the call and reloads `[esp+0x14]` at the loop top; ours
  stores `segmentResume` in both branches, reloads `[esp+0x10]` through ESI,
  omits the redundant `keyCursor` null test, uses EAX for the `length` guard
  (reference EDX), and orders the `GetPrivateProfileStringA` argument setup
  registers differently. All statements, calls, branches, guards and data
  references match; 83.56 -> 88.18 (overall Accuracy 99.01 -> 99.10).

## SelectIndex pass (2026-12-23)

- Restructured the loop to `while (tagPos >= 0)` with an early
  `if (index == recordIndex) return SelectRecord(recordName);` and a trailing
  `return 0;`. This is functionally equivalent to the previous `while (1)` /
  `break` form, but lets VC6 keep the redundant mid-loop `tagPos < 0` check,
  share one failure epilogue, assign `this` to ESI and the record counter to
  EDI, and emit `cmp ebx, edi` in the reference operand order. The compiled
  body is byte-identical to the 86-byte reference function apart from the three
  call rel32 displacements; 66.67 -> 100.00 (overall Accuracy 93.53%).

## What changed in this pass

- `GetString`: use the local `localizedKey = m_key` pointer, guard the expansion
  with `if (localizedKey)`, and write the terminator inside each branch of the
  `$`/literal split. This reproduces the reference's null-check block,
  stack spill choice and `[edx+ebx]` index form; 86.83 -> 100.00.
- `Init`: pass the `fonts.ini` font value straight into `sscanf` via
  `fontsPath->GetString(...)` so the reference push order matches, and assign the
  next/prev button `RECT` fields in `left, right, top, bottom` order; 93.41 -> 100.00.
- `DT_TEXT::LoadFile`: tail loop uses an early `if (tagPos < 0) return 1;`, a
  bottom-tested `while (tagPos >= 0)` and direct `return 1` after `SelectRecord`,
  matching the reference loop inversion and the two return-1 epilogues;
  95.22 -> 100.00.
- `DT_QUAD::Setup`: reordered coordinate/alpha assignments per face (0..5) to the
  reference statement order. The constant, UV, coordinate and a/b stores now schedule
  identically; 50.47 -> 100.00.
- `WrapText`: replaced the `DT_LINE_RECORD *rec`, `dest` and `term` temporaries with
  direct `m_lines[index]` indexing plus `lineIndex`, matching the reference's compiler-
  synthesized rec/offset/destination locals. Ordered `++lines; ++lineIndex;
  m_lines[index].lineCount++;` at the line tail; 62.28 -> 88.69.
- `WrapText` closure: separate `strcpy(sourceText, text);` from `char *cursor =
  sourceText;` (reproduces the reference's second `lea ebp` after the early `push 0x180`),
  scan with `while (usedWidth < width)` and advance `cursor` in the delimiter branch,
  express the high-byte range as signed `(ch < -32 || ch > -1)`, and order `--charCount`
  before `--cursor`; 89.14 -> 100.00.
- `LoadDialog`: assign `m_header.m_text = m_text.m_recordTitle` first and then patch
  the NULL case to `g_noTextData`, matching the reference store/branch layout;
  73.12 -> 75.86.
- Dispatch calls use the shared `COMMON_H` `VAPI` / `VAPI_DISPATCH_TABLE`:
  `Send_Command` at +0xB4, `Send_Message` at +0xB8 and
  `Send_Event_For_Reply` at +0xBC are reached through the
  `VAPI_SEND_COMMAND_OF` / `VAPI_SEND_MESSAGE_OF` macros, and
  `VAPI::GetSelectedEntityId()` at +0x108 supplies the selected target id.
- `SelectLink`: call `m_api->Send_Command(2010, m_api->GetSelectedEntityId(), m_id,
  g_strFormatLong_5, m_dialogId)` directly with the dialog id and selected-entity
  call inline; 96.39 -> 100.00. The earlier dispatch-object/dialog-id locals only
  left a register copy and swapped first-argument loads.
- `ProcessMessage(LPBYTE)`: use `VAPI_SEND_MESSAGE_OF(m_event)` /
  `VAPI_SEND_COMMAND_OF` in cases 8 and 2; 66.87 -> 85.58.
- `ProcessMessage(DWORD,DWORD,DWORD)`: keep LOWORD/HIWORD in named `x`/`y`
  locals used by `POINT point` and the `float fy` conversion, and restore the
  shared case-13/32 block shape; 77.34 -> 85.20.
- Earlier third-pass work retained in this commit:
  - `FindMarker`: copied the accepted ABORDAGE/ISLAND `goto fail`/`goto found`
    source idiom; 52.76 -> 100.00.
  - `GetLink`: separate tag checks, inline `pos >= (int)m_fileSize - 1` guard,
    `if (c != '>' && ++pos < ...) continue;`, success-first `FindActionTag >= 0`
    and `strcpy(g_linkText, field); *out = g_linkText;`; 79.44 -> 97.20.
  - `GetString`: unsigned loop over `strlen(m_key) + 1`; 85.29 -> 86.83.
  - `ResolveIni`: token extraction now inlined as `while (1)` (later pass moved
    the signature to `void` and the token setup to the reference register split);
    `ResolveAt` retains the local `ExtractToken` helper and `const char *`
    return; 62.94 -> 64.31 and 60.45 -> 61.12 originally, `ResolveIni` now
    `void` (`QAEXPAD@Z`) and `ResolveAt` `const char *` (`QAEPBDPBDPAD@Z`).
  - Text signatures use non-const `char *` where the reference reuses the parameter
    slot: LoadFile/SelectRecord `PAD`, LoadDialog `HHPAD`; `UpdateSlide` takes signed
    `int` (H), `SelectLink` returns `int` (`QAEHHH@Z`); ResolveIni/ResolveAt catalogue
    symbols are `QAEXPAD@Z` / `QAEPBPBDPAD@Z`.

Tried and reverted (did not improve instruction match):
- `/Ob1` module flags: Accuracy 83.82%, Implemented 49/50; kept `/Ob2`.
- `Layout`: generated statement-order layout 29.94, removing duplicated locals 59.10,
  double temporaries 54.83.
- `FindTag`: `if (p)` guard around token scan 25.23, inline helper variant 25.23,
  `bool found` 32.67, do-while outer/while-inner/declaration swaps 43.35 (unchanged).
- `SelectRecord`: pseudocode-faithful nested `next` loop/early returns 46.30 vs 47.34.
- `SelectIndex`: `while (count != index)` 53.49 vs 66.67 (earlier loop-return 56.47).
- `ResolveIni`: ISLAND-style inline token extraction 62.94, ABORDAGE early-return shape
  63.19 vs 64.31 helper form.
- `ProcessMessage`: `DT_MESSAGE_PAYLOAD *` view 73.37 vs 77.83 with `length`/`payload`.
- `SelectLink`: local `VAPI *api` 89.96, `VAPI_SEND_COMMAND_OF(api)(api, ...)` 79.84,
  table variable before id 92.74, table variable only 97.17 vs id-first 96.39.
- `WrapText`: pointer-based rec/dest/term form 62.28, no-dest/no-term 57.08,
  line-index with dest 60.96; direct indexing reached 82.48 and the tail-ordering
  variant reached 88.69.
- `f5`: POINT-only assignments 84.23 / 79.46 vs named x/y locals 85.20.
- `LOCALIZED_PATH` ctor uses reference `strcat(m_dir, "\\")` literal form (100%);
  `IsLinkOne` extra local 38.96 vs 55.26.
- Earlier: GetString do-while 77.36, Realize generated locals 73.63,
  SelectLink local api 79.84.

## IsLinkOne pass

- Rewrote the scan to the reference `while (pos < (int)m_fileSize - 1)` loop with
  the inline comma-count check and an early `return rawData[pos + 1] == '1'`.
  Keeping `m_fileSize - 1` as an inline expression instead of a local makes VC6
  hold `rawData` in EDX and compute the unsigned bound through `ECX`/`LEA ESI`,
  which in turn forces the byte temporaries into BL and yields the reference
  body byte-for-byte; 55.26 -> 100.00 (overall Accuracy 94.90 -> 95.80).
- Definition lives in `sd1_source/DIALOG_TERMINAL/f_link.cpp` (a separate TU) so
  `/Ob2` does not inline it into `SelectRecord` and drop the standalone symbol;
  `SelectRecord` remains at its prior 47.34%.

## SelectRecord pass

- Rebuilt `DT_TEXT::SelectRecord` (`0x10003d00`) with the single `tagPos`
  variable and the reference's two `while (1)` loops: the first node search
  (`++tagPos`, `FindTag(..., 'N', &name)`, `goto fail` at the function end) and
  the second star-tag scan (outer `++tagPos; if (!m_rawData || tagPos < 0)
  return 1;` plus the inner `FindTag(..., '*')` loop). Keeping the title lookup
  as `< 0 -> 0, else name` restores the reference `jge` branch orientation.
- This reproduces the reference block layout, register roles (`EDI=this`,
  `ESI=tagPos`, `EBX=requestedName`), branch orientation and shared epilogues:
  47.34 -> 99.04 (overall Accuracy 96.79 -> 97.85).
- Closure (100.00%): binding a reference alias `char *&rawData = m_rawData;`
  and comparing `rawData[tagPos + 1]` directly yields the reference
  `mov al, [eax+esi+1]` with the same 104-instruction body and register roles;
  the local pointer/reference alias changes C2's address-fold order for the
  member load without adding instructions. 99.04 -> 100.00.

## Render pass

- Rebuilt `DIALOG_TERMINAL::Render` from the reference `0x10002580` body:
  `DT_QUAD::Setup` takes `RECT_F` by value (fixes the `sub esp,0x10` outgoing
  copy and restores the 0x110 frame slot layout); the first-loop, title, and
  node loops share the function-scope loop index `i` (matching the reference
  slot reuse and `ebp` node index); `clip` is copied from `m_textRect` before
  applying the slide; `more` uses the reversed branch layout (`if (!more)`
  node pass, else next button); title/node text uses direct
  `lines[i]`/`lines[j]` indexing and `i * lineHeight` so C2 emits the reference
  induction variables; node font selection is an if/else call pair and the
  selected-color check is a second independent `if`, matching the reference
  control flow; `Setup` is annotated as
  `?Setup@DT_QUAD@@QAEXURECT_F@@@Z`.
- Render 48.69 -> 98.48 (overall Accuracy 95.80 -> 96.79). 460/460
  instructions are present with the same branches/calls/constants and stack
  offsets; only the first-loop temp-register/`lea` placement and the overflow
  `fisub`/`fisubr` operand form remain (7 instruction differences, C2
  register-allocation/operand-lowering tie-breaks).

### Render residue re-check (2026-12-26)

- Re-read the reference `0x10002580` body and re-ran the SP3 compiler on
  `Render` variants; no clean source form changes the two ties.
- Overflow: reference `fild [esp+0x10]; fisubr [esi+0x69be8]` is emitted by
  `lower_x87_binary_op` only when the right operand is already an x87 stack
  symbol (`fild` of the diff). A plain
  `(float)m_contentHeight - (float)(m_textRect.bottom - m_textRect.top)`
  loads `fild content` then folds the right cast into `fisub [temp]`.
  Probes confirm `fisubr` appears only when an earlier control-flow boundary
  keeps a `float textHeight` local live (`if (1) {}` or a dead branch; no
  extra emitted instructions). That boundary is artificial in this body, so
  the clean expression is retained and the operand-form tie is documented as
  residue.
- First draw loop: reference keeps `&quad` in `ecx` from `lea ecx,[esp+0x70]`
  before the rect stores and uses `eax` for the four float-to-outgoing-field
  copies; ours schedules the `lea` just before the call and reuses `ecx` for
  the copies. Swapping `quad`/`rect` declarations, hoisting `quad`/`rect` out
  of the loop, commuting the scale multiplies, compound assignment, and local
  `left`/`right` temporaries either leave the same 7-instruction diff or
  regress (local temporaries 98.48 -> 89.86). Frame offsets, calls, branches,
  FPU ops and instruction multiset match.

## GetLink pass

- Removed the local `char *rawData = m_rawData;` copy and indexed
  `m_rawData[tagPos]` / `m_rawData[scanPos]` directly. The member access makes C2
  keep `m_rawData` in ESI as the base and emit the reference SIB forms
  `[esi+edx]`, `[esi+edx+1]` and `[esi+eax]`; the local copy made C2 emit the
  reversed `[edx+esi]` / `[eax+esi]`. The function body is now identical to the
  reference; 97.20% raw matching -> 100.00% (queue item closed).

## FindTag pass

- Replaced the local pointer copy `char *rawData = m_rawData;` with the same
  reference alias idiom used by `SelectRecord`: `char *&rawData = m_rawData;`.
  The alias changes C2's `fold_address_expression` operand order for the
  `rawData + scanPos` address and matches the reference SIB base/index bytes
  (`[eax+edx]`, `[eax+edx+1]`, `lea [eax+edx+2]` instead of `[edx+eax]`).
  All 104 instructions, registers, branches, stack slots, calls and constants
  match; raw matching 95.19 -> 100.00%.
- The function is closed (no remaining raw difference); the other listed
  closures (`UpdateSlide`, `IsLinkOne`, `GetLink`, `LOCALIZED_PATH::LOCALIZED_PATH`) are
  reflected in the current report below.

## Data / catalogue notes

- `DT_QUAD::Setup` takes `RECT_F` by value (the reference caller copies the
  16-byte rectangle with `sub esp,0x10` and the callee reads the fields from the
  outgoing stack block); reference 0x10001020 does not return `this`; symbol
  `?Setup@DT_QUAD@@QAEXURECT_F@@@Z`. The body remains 100.00%.
- `VAPI_DISPATCH_TABLE` is the shared table with `Send_Command`/`Send_Message`/
  `Send_Event_For_Reply` at +0xB4/+0xB8/+0xBC; `VAPI::GetSelectedEntityId()`
  sits at +0x108.
- Reference `LoadDialog` has a 0x99c frame whose 0x894-byte local starts at
  `[esp+0x118]` and is read as a dword into `m_nodeCount` before the link loop
  (overwritten again at the end); this is the same 0x894-byte dialog-link record
  size used in `ACTION_EDITOR` (`DIALOG_RECORD_BYTES = 2196` in
  `COMMON_H/message.h`). The source matches with
  `char recordData[DIALOG_RECORD_BYTES]` and `m_nodeCount = *(int *)recordData`
  (uninitialized read warning in build,
  as in the reference idiom).
- Text signatures use non-const `char *` where the reference reuses the parameter slot:
  LoadFile/SelectRecord `PAD`, LoadDialog `HHPAD`; `UpdateSlide` takes signed `int` (H),
  `SelectLink` returns `int` (`QAEHHH@Z`).
- Entity folded slots use our PDB names:
  `0x100011c0 ?ProcessMessage@Entity@@UAEJKKK@Z` and
  `0x100011d0 ?ProcessMessage@Entity@@UAEJPAE@Z`,
  `0x100011e0 ?CreateState@Entity@@UAEKKK@Z`,
  `0x100011f0 ??_GEntity@@UAEPAXI@Z`,
  `0x10001210 ??_EDIALOG_TERMINAL@@UAEPAXI@Z`.
- All module `.data`/`.rdata`/BSS globals are annotated: 12 `GLOBAL` variables
  match `datacmp` and 72 `STRING` literals cover the string data (including the
  duplicate dead reference literals for `.rdata` parity).
- Non-code material after f5 (0x100036c1..0x100039a0): 3 bytes `8d 49 00`
  padding at `0x100036c1..0x100036c4`; 6-dword jump table `jpt_1000334E`
  `0x100036c4..0x100036dc` (dispatch `0x10003348`/`0x1000334e`); 28-byte
  byte-index table `sub_100036DC` `0x100036dc..0x100036f8`; 8 bytes `0x90`
  padding to `0x10003700`; the annotated `WrapText` body
  `0x10003700..0x10003997` (row 100%) plus 9 bytes `0x90` padding to
  `0x100039a0`. Not a missed method and not CRT.
- Build warnings are reference-idiom warnings: `b_path.cpp(67)` `n` uninitialized in
  the copied FindMarker goto form, and existing double-to-float conversions in
  `UpdateSlide` (a_main.cpp 773/782).

## Audit

- `blindspots.py`: inventory 201 procedures; 61 annotated starts; gap-unexplained 2
  (0 non-padding): `0x100039eb` and `0x10004953` are alignment padding before known
  starts inside the module range `0x10001000..0x10004ef8`. The former non-padding
  row `0x100036c1..0x100039a0` (padding + jump table + byte-index table + `WrapText`
  body + padding, AUDIT-GAPS-P0) is classified above and in the catalogue comment;
  4 outside-IDA starts, **0 strong**.
- `structure_audit.py`: 4 outside-IDA starts, **0 strong**; module range has only two
  3-byte padding gaps (0x100024c1, 0x100036c1). Code/unclassified spans are CRT >= 0x10005050.
- `ref_inventory.py --check-catalogue`: no missing module body.
- `reccmp-vtable`: 4 vtables found, 100% match.

## Remaining rows

| Address | Function | Match | Remaining difference |
|---|---|---:|---|
| 0x10002130 | DIALOG_TERMINAL::ProcessMessage(LPBYTE) | 95.05% | case-7 C2 scheduler tie-break: reference emits `mov ebx,[edx]` then `add edx,4` late; ours emits `add edx,4` early and loads `[edx-4]` late (sched_break_dep_by_displacement), shifting one lea and xor/and slot; jump/table offsets +1 |
| 0x10002580 | DIALOG_TERMINAL::Render | 98.48% | 7 instructions: first draw-loop argument-copy temps use `ecx` instead of `eax` and `lea ecx,[quad]` lands after the copies; `overflow` emits `fild [content]; fisub [diff]` instead of `fild [diff]; fisubr [content]` (C2 operand-lowering/register-allocation tie; instruction multiset, branches, calls, constants and all 0x110 frame offsets match) |
| 0x100043d0 | LOCALIZED_PATH::ResolveIni | 93.19% | C2 register/scheduling tie: prologue source/marker loads before `rep stosd` (vs ECX load + `mov ebp,ecx` after clear), import-target hoist into EBX (vs direct call + EBX first strcat length) |
| 0x10004580 | LOCALIZED_PATH::ResolveAt | 88.18% | C2 slot/register tie: branch-assigned `segmentResume` store vs common store, loop-top reload uses ESI from `[esp+0x10]` instead of `[esp+0x14]`, omitted redundant `keyCursor` null test, token `length` guard EAX vs EDX, and `GetPrivateProfileStringA` argument-setup register order; statements/calls/branches/data match |

## Missing CRT code closure restored (2026-12-18)

The reference's discarded closure member(s) `_strncmp` (`strncmp.obj`) were missing from our
`.text`. `tools/recon/targets.json` now passes the corresponding
`/INCLUDE:` linker flag(s), so LINK pulls the exact `LIBC.LIB` members without
changing module code. Current accepted/analysis `.text` is `0xa482` vs ref
`0xa45c` (the earlier `0xa3e2` figure is superseded); the missing-member scan
reports no reference code member absent from ours; imports are unchanged.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `a_main.cpp`, `b_path.cpp`, `d_idf.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Batch H6 boundary-helper residues (O3)

- `c_text.cpp`: attempted `ScanTagTokenLength` helper deduplicating the two token scans inside `DT_TEXT::FindTag`; the reference contains both inline copies, so removing one copy dropped 1.0 -> 0.864078 even with `__inline`/`__forceinline`; reverted. `FindTag` remains the string-format boundary. All DIALOG_TERMINAL rows unchanged vs `baseline-batchH6`.


## P5 named constants

- Touched files: `DIALOG_TERMINAL.h`, `a_main.cpp`.
- `m_filename` and `m_dialogName` use `MAX_PATH`; `m_messageText` remains a non-path text buffer. J1/J2 loops use `sizeof` for `m_face`, `m_charWidths`, `m_textures` and render-state arrays.

## Style-rule audit (DIALOG_TERMINAL)

- Tree state: branch `main`, HEAD `fa18cd7f`; unstaged batch S-2 edits (SM-03).
- Scanner: `python tools\recon\style_rules_scan.py --module DIALOG_TERMINAL --include-exempt --json %TEMP%\opencode\style-audit-after-s2.json`
- Summary: before candidate=13 (r6 8, r1 2, r7 1, r8 2) -> after candidate=0; fixed 13, retained documented exceptions 0. Final global scan candidate 468; DIALOG_TERMINAL candidate 0.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1 raw pointer | 2 | 2 | fixed 2 | `a_main.cpp:422` typed `reinterpret_cast<MESSAGE_PAYLOAD_STRING *>(&message[textOffset])`; `:931` `*reinterpret_cast<int *>(recordData)` |
| 2-5 | 0 | 0 | - | - |
| 6 names | 8 | 8 | fixed 8 | `DIALOG_TERMINAL.h:105`/`a_main.cpp:454` `Render(long, long)` unnamed unused parameters; `a_main.cpp:24-34` `InitFace` `u/v/a/b` -> `texU/texV/quadX/quadY` (same two-line signature, writes `u/a/b/v`; `Layout`/`Init` 100.00%, `Render` 98.48% baseline diff unchanged) |
| 7 byte-walking | 1 | 1 | fixed 1 | `a_main.cpp:422` `&message[textOffset]` typed payload indexing (same protocol offset) |
| 8 magic/capacity | 2 | 2 | fixed 2 | `DIALOG_TERMINAL.h:28-29` `DIALOG_TERMINAL_EMPTY_STRINGS_CAPACITY 16`, `DIALOG_TERMINAL_INI_DEFAULT_VALUE_CAPACITY 28`; `a_main.cpp:21`, `b_path.cpp:8` |

- Retained exceptions: none.
- Original-engine bug references: existing #35/#36/#255/#300-#304 and review entries #468/#472/#474/#475 preserved; no new original-engine bug identified by this style-only batch. Open bug-log follow-up (B14-m05): #35/#36 still carry the old `DT_PATH` class name and the erroneous `ResolveAt` success-return classification; fix belongs to the bug-log owner. GOG patches: none.
- Cross-module checks: `DIALOG_TERMINAL.h` included only by DIALOG_TERMINAL sources; only DIALOG_TERMINAL rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0xa482` bytes on both sides.
  - reccmp --nolib: 50/50 implemented, Accuracy/Progress 99.497930% (equal baseline; pre-existing ProcessMessage 95.05%, Render 98.48%, ResolveIni 93.19%, ResolveAt 88.18% residues/diffs unchanged).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 4/4 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL: C/C++ CRLF except `f_link.cpp` (LF-only, open finding B14-m06), docs/notes LF.
- Open questions/residues: pre-existing four residues unchanged; no open questions.

## Original bug fixes (2027-01-02)

- #35: reference behavior restored: `ResolveAt` and `GetString` read `@` keys from `m_dir` (fonts.ini) and `ResolveIni` uses `m_ini` (interface.ini); the `group6` test named `dt_path_resolve_at_uses_interface_ini_and_is_bounded` is a historical/misleading name and actually asserts this `m_dir`/`m_ini` split plus bounds, alongside `intro_path_long_strings_are_bounded`.
- #255: bounded copy/append helpers are applied to all three `LOCALIZED_PATH` copies; reference INI selection restored (`ResolveAt`/`GetString` use `m_dir`, `ResolveIni` uses `m_ini`); truncated INI values and `$` output stay inside fixed buffers; covered by the `m_dir`-asserting `dt_path_resolve_at_uses_interface_ini_and_is_bounded` (legacy name) and `dt_path_long_constructor_and_resolve_ini_are_bounded`.
- #301: WrapText checks strlen(line) > 0 before peeking line[length-1] and clamps charCount to [0, capacity-1].
- #302: WrapText bounds sourceText copy, line text copies, lineIndex against DIALOG_TERMINAL_LINE_COUNT and index against DIALOG_TERMINAL_LINE_RECORD_COUNT.
- #303: `SelectRecord` stops at `DIALOG_TERMINAL_NODE_COUNT` links; `LoadDialog` clamps linkCount to the line record capacity and `m_nodeCount` follows processed links; covered by `dt_wrap_text_handles_empty_and_long_text_without_overflow` and `dt_select_record_caps_link_count` (guard-page 300-link record -> `m_linkCount == 256`).
- #304: `FindTag` stops token scans at `m_fileSize`; `GetLink` copies target/action strings with available-size and destination-capacity bounds; covered by `dt_text_find_tag_and_get_link_are_bounded` and `dt_text_tag_and_link_stay_inside_file_boundary` (guard-page boundary).
- #468: Constructor initializes API/services/fonts/popup/cursor flags/font metadata; destructor guards m_api, validates font handles and skips cleanup on failed Init.
- #472: IDF cleans up handles/allocations on Open/LoadIndex failure, avoids CloseHandle(-1), bounds m_filename copy, rejects negative record indices and updates m_currentRecord on cache hits.
- #474: Replaced unbounded strcpy/wsprintfA/sprintf for fontName, textures, dialog/message file and record fields, status/menu path, entryBuffer and actionText with bounded copies/formats and NUL termination.
- #475: UpdateSlide checks GetCamera(0) for null before memcpy/UpdateCamera and still lays out the panel.
