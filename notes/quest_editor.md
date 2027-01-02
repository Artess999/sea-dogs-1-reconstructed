# QUEST_EDITOR - reconstruction record

Status: **IN PROGRESS** (2027-01-01). All 49 module bodies are implemented and
matched; remaining rows are compiler tie-breaks only (listed below).
Accuracy/Progress **99.280565%**, 44 / 49 function rows raw exact, 3 / 3
vtables 100%, `datacmp` 15/0, `verexp` empty, missed-method audit clean in the
module code range. Original-engine bugs recorded: #3, #182, #305-#309, #470,
#473 (behavior preserved).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **99.280565%**, Progress **99.280565%**, Implemented **100.00% (49 / 49)** |
| exact rows | **44 / 49** rows at 1.0; `QUEST_EDITOR::ProcessMessage(unsigned char *)` 96.96; `QUEST_FILE::SaveRecord` 96.00; `QUEST_FILE::DeleteRecord` 90.78; `QUEST_FILE::ReplaceRecord` 87.68; `QUEST_FILE::ReadHeader` 93.33; **3 / 3** vtables at 100.00%; open rows below |
| `reccmp-datacmp --all --verbose` | **15 variables, 0 issues** (15 `GLOBAL` variables; 300 module string literals are `STRING` markers) |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **3 tables, 100%**: `IDF`, `QUEST_EDITOR`, `Entity` |
| `.text` | ref **`0x895c`**, accepted/analysis **`0x8996`** (+0x3a) |
| `.rdata` | ref **`0xa25`**, accepted **`0x975`** (analysis **`0x9a5`** from debug-directory shift) |
| `.data` | ref virtual **`0x2078`** / raw `0x2000`, ours virtual **`0x1ef8`** / raw `0x2000`; 15 module `GLOBAL` variables compare by name and the 300 module string literals are `STRING` markers; remainder is CRT/library data and literal-pool placement |
| `.reloc` | ref **`0xb00`**, ours **`0xa44`** |
| toolchain | VS6 **SP3** (`C2` 12.00.8447, module objects `0x0b/8447` x5) + RTM `VC98\LIB`, `/ML`; Rich **`LIB-DIFF`** (ref 8 entries / ours 7; 5 module `0x0b/8447` objects match; ref-only `0x0c1c7b` product 12 build 7291 x1; count diffs `0x10000` 50/49, `0xa1fe8` 51/43) |
| target row | `tools/recon/targets.json`: `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` (matching ACTION_EDITOR / CHARACTER_EDITOR) |
| catalogue | **49 FUNCTION**, **117 LIBRARY**, **15 GLOBAL**, **300 STRING**, **3 VTABLE** markers; `ref_inventory --check-catalogue`: exit 0, no missing module body |
| structure audit | module range `0x10001000..0x100052bf`: no `code`/`unclassified` span and no strong structure-only start; all in-range unexplained spans are padding or data; `structure_only_strong: 0`, weak structure-only starts outside module code `0x10002430`, `0x100084f8` (jump tables); overall code span `0x10009609` is CRT (`__except_handler3` region) |
| `blindspots` | 166 procedures, 166 annotated at start / 0 interior-only; `gap-unexplained: 2 (0 with non-padding bytes)` (CRT); blind 0 procedures / 0 bytes; Ghidra 140 / 140 same-start / 26 IDA-only / 0 Ghidra-only |

## Inventory and catalogue

`ref_inventory.py --target QUEST_EDITOR` reports **166** bodies: **49 module**,
**151 library** (14 `unknown` by the tool's first-pass classifier; all 49
module bodies are marked FUNCTION). Export `0x100015c0`
(`?CreateEntity@@YAPAVEntity@@PAD@Z`). Module prefix is
`0x10001000..0x100052bf`.

Six code/data translation units, matching the reference Rich `0x0b/8447` count
of 5 module objects (the data/strings split across `data.cpp`/`data2.cpp`):
- `QUEST_EDITOR.cpp` - export, entity methods, `QUEST_EDITOR` init/realize/
  message loop;
- `quest_ui.cpp` - UI builders, quest/dialog/item/goods/rank lists,
  `FormatContent`;
- `quest_idf.cpp` - `IDF` binary reader;
- `quest_file.cpp` - `QUEST_FILE` embedded `.ql` reader/writer;
- `data.cpp` - module aggregate tables in reference address order
  (`g_commands`, `g_types`, `g_resources`, `g_questTypes`, `g_ranks`,
  `g_menuStrings`, `g_record`, `g_widget`, `g_textBuffer`, `g_questFile`);
- `data2.cpp` - the remaining initialized data/string literals (the
  `"NO CONDITION"`/other `g_questTypes` strings are `STRING` markers; no
  separate `g_questTypeNoCondition` global remains).

Catalogue keeps the current PDB folded names for the ICF Entity stubs
(`0x100015e0 ?Execute@Entity@@UAEJK@Z`, `0x100015f0 ?Init@Entity@@UAEHPAX@Z`,
`0x10001600 ?CreateState@Entity@@UAEKKK@Z`,
`0x10001610 ?ProcessMessage@Entity@@UAEJKKK@Z`,
`0x10001620 ??_GEntity@@UAEPAXI@Z`). `BuildQuests` is `void`; `.ql` at
`0x1000b6c0` is annotated `// STRING: QUEST_EDITOR 0x1000b6c0 // ".ql"`.

### Function map (reference address, current row)

| ref address | row | body / catalogue symbol |
|---|---:|---|
| 0x10001000 | 100.00 | `IDF::IDF` |
| 0x10001050 | 100.00 | `IDF` scalar deleting destructor |
| 0x100010d0 | 100.00 | `IDF::~IDF` |
| 0x10001140 | 100.00 | `IDF::Open` |
| 0x10001210 | 100.00 | `IDF::Close` |
| 0x10001270 | 100.00 | `IDF::LoadIndex` |
| 0x10001340 | 100.00 | `IDF::LoadRecord` |
| 0x10001520 | 100.00 | `IDF::FindField` |
| 0x10001590 | 100.00 | `$CRT_CPP_Initializer(1)` |
| 0x100015b0 | 100.00 | `$CRT_CPP_Initializer(2)` |
| 0x100015c0 | 100.00 | `CreateEntity` |
| 0x100015e0 | 100.00 | folded Entity `Execute` |
| 0x100015f0 | 100.00 | folded Entity `Init` |
| 0x10001600 | 100.00 | folded Entity `CreateState` |
| 0x10001610 | 100.00 | folded Entity `ProcessMessage` |
| 0x10001620 | 100.00 | `??_GEntity` scalar deleting destructor |
| 0x10001640 | 100.00 | `QUEST_EDITOR::Init` |
| 0x10001900 | 100.00 | `QUEST_EDITOR::Execute` |
| 0x10001910 | 100.00 | `QUEST_EDITOR::ProcessMessage(unsigned long, unsigned long, unsigned long)` |
| 0x10001950 | 96.96 | `QUEST_EDITOR::ProcessMessage(unsigned char *)` |
| 0x100024c0 | 100.00 | `QUEST_EDITOR::Realize` |
| 0x100024d0 | 100.00 | `QUEST_EDITOR::BuildMenu` |
| 0x10002650 | 100.00 | `QUEST_EDITOR::BuildList` |
| 0x10002930 | 100.00 | `QUEST_EDITOR::BuildEdit` |
| 0x10002a30 | 100.00 | `QUEST_EDITOR::BuildContent` |
| 0x10002d20 | 100.00 | `QUEST_EDITOR::LoadContent` |
| 0x10003070 | 100.00 | `QUEST_EDITOR::BuildQuestTypes` |
| 0x100031f0 | 100.00 | `QUEST_EDITOR::BuildObjects` |
| 0x100033c0 | 100.00 | `QUEST_EDITOR::FormatContent` |
| 0x100036b0 | 100.00 | `QUEST_EDITOR::BuildWizard` |
| 0x10003820 | 100.00 | `QUEST_EDITOR::BuildItems` |
| 0x100039e0 | 100.00 | `QUEST_EDITOR::BuildDialogs` |
| 0x10003ce0 | 100.00 | `QUEST_EDITOR::BuildGoods` |
| 0x10003ea0 | 100.00 | `QUEST_EDITOR::CreateEdit` |
| 0x10003f80 | 100.00 | `QUEST_EDITOR::BuildQuests` |
| 0x10004130 | 100.00 | `QUEST_EDITOR::BuildRanks` |
| 0x100042c0 | 100.00 | `QUEST_FILE::QUEST_FILE` |
| 0x10004320 | 100.00 | `QUEST_FILE::~QUEST_FILE` |
| 0x10004350 | 100.00 | `QUEST_FILE::SetDirectory` |
| 0x10004390 | 100.00 | `QUEST_FILE::Create` |
| 0x100044c0 | 100.00 | `QUEST_FILE::Open` |
| 0x10004570 | 96.00 | `QUEST_FILE::SaveRecord` |
| 0x10004760 | 90.78 | `QUEST_FILE::DeleteRecord` |
| 0x10004b30 | 87.68 | `QUEST_FILE::ReplaceRecord` |
| 0x10004f10 | 100.00 | `QUEST_FILE::LoadRecord` |
| 0x10005110 | 100.00 | `QUEST_FILE::GetIndex` |
| 0x10005120 | 100.00 | `QUEST_FILE::Load` |
| 0x10005140 | 93.33 | `QUEST_FILE::ReadHeader` |
| 0x10005200 | 100.00 | `QUEST_FILE::GetRecordName` |

## Historical pass log (not current state)

> The dated pass records below are historical; current state is the Numbers,
> Function map and Residues sections above (Accuracy 99.280565%, 49/49,
> datacmp 15/0, 5 below-100 rows listed above).

### Review follow-up changes

1. **Raw pointer arithmetic removed from the quest buffer.** `m_buffer` is now
   `char[0x4097]` (matching the reference's unsigned byte loads via explicit
   `(byte)` at numeric indices). The cast-deref writes/reads were replaced by
   inline typed helpers on `QUEST_EDITOR`: `AppendDword(dword)` /
   `AppendBytes(const void*, dword)` (implemented with `memcpy`, advancing
   `m_used`) and `ReadDword(dword offset)` (`memcpy` into a `dword`). All
   `ProcessMessage` appends and every `FormatContent` dword/string read now
   use them; no `*(type *)(m_buffer + off)` or `(char *)(m_buffer + off)`
   casts remain. `FormatContent` improved 91.45 -> 93.16 because the
   `memcpy`-based 4-byte read produced the reference's `mov reg,[m_buffer+pos]`
   sequence; it is now **100.00** after initializing `typeIndex` before the
   second guard and ordering the `remainingSize`/`offset` updates in `case 'l'`,
   `case 's'` and the loop tail as in the reference. `quest_file.cpp` data
   buffers are typed `byte *` instead of `void *` with byte-cast arithmetic.
2. **`strcpy(m_name, m_name)` is in the reference binary.** Verified in
   `ref/rea/ida/QUEST_EDITOR/asm/10001950.asm` 0x10001a3d..0x10001a9d and
   pseudocode line 132: both arguments resolve to `this+140` (`m_name`); the
   original game code literally self-copies (`m_name` is the only buffer in
   that sequence between `Create(m_name)` and `BuildMenu`). Kept as the
   reference self-copy without a source comment (hard rules); removing it
   would change the reference codegen.
3. **Unused parameters unnamed.** `CreateEntity(char *)`, `Execute(dword)`,
   `Realize(dword, long)`, `ProcessMessage(dword, dword, dword)` replace the
   `(void)x;` statements; decorated names and PDB rows are unchanged.
4. **`Init` 100.00 raw.** The reference layout matches with locals declared in
   reverse order (`float middleBottom;` before `float lineHeight = m_lineHeight;`),
   `m_leftPaneRect.top = m_lineHeight` (bit copy plus FPU load), deferred
   `middleBottom = 1.0 - lineHeight * 2.0` (double constant as in ref
   `fsubr qword [1.0]`), and `m_contentListRect.top` before `bottom`. This
   reproduces the reference FPU sequence exactly, including the `fst [arg]` spill
   through the dead incoming `api` slot and `fstp [m_contentListRect.top]`.
   Placing `m_questList = -1` between `m_questListRect = m_leftPaneRect` and
   `m_questListRect.bottom = 0.5f` reproduces the reference scheduler placement
   of the store and the first `m_recordListRect` copy load, so the whole body
   matches instruction-for-instruction. `m_used = 0` sits between the two
   `memset`s, matching reference order.
5. **`QUEST_FILE::GetRecordName`** `89.04 -> 100`: `goto fail` shared error
   exit with `HANDLE hFile` declared before the checks, matching the
   `QUEST_FILE::GetRecordName` fix in ACTION_EDITOR.
6. **`QUEST_FILE` review check.** DeleteRecord/ReplaceRecord frames are
   `0x12c` on both sides (the old 0x130 note was stale; no 4-byte frame
   difference remains). SaveRecord frame is `0x18` on both sides; its
   remaining difference includes the shared return-0 block placement and the
   reference reusing the dead incoming `record` argument slot for the final
   header `WriteFile` byte counter (`lea eax,[esp+0x2c]`, IDA
   `(LPDWORD)&lpBuffer`) while ours uses the local `bytesWritten` slot `0x10`. A scoped second local raises our frame to
   `0x1c` (measured), so the clean one-variable form is kept. Delete/Replace
   store-slot assignment is lifetime-driven (six declaration-order variants
   compiled to identical code), and the reference has multiple inline
   epilogues (7 in DeleteRecord) plus merged bare-return blocks; a single-exit
   cleanup rewrite would not match the reference CFG. `GetRecordName` closed
   89.04 -> 100 with `goto fail` shared error exit and `HANDLE hFile`
   declared before the checks (matching `ACTION_EDITOR`, see below).
7. **`QUEST_FILE::ReadHeader` 80.29 -> 93.33.** REA/IDA and Ghidra confirm the
   logic and signature (`?ReadHeader@QUEST_FILE@@QAEHXZ`, no arguments, int
   result); no reference string contradicts the name. Declaring `HANDLE hFile`
   with the locals, routing the dead `if (!headerBuffer)` guard and invalid
   handle through `goto fail`, and using `memcpy(m_header, headerBuffer, 12)`
   restores the reference's three-word header copy and shared fail epilogue
   (the same fix that took `QUEST_FILE::ReadHeader` to 93.33). Plain
   early returns score 90.65 (header copy matches, three separate return
   epilogues), all-guard `goto fail` 87.69, nested-if 91.20, and a final
   fall-through return 80.00. Compiler-source check: C1 lowers every
   `goto fail` to a conditional branch plus tunnel/trampoline; C2
   `flowgraph/invert_jcc_over_jmp.c` collapses the guard tunnel, and
   `postopt/block_mover.c` first loop can rotate a skipped body behind an
   unconditional jump to the fail block only while that tunnel survives.
   Flat all-guard `goto` still leaves the fail block after the last guard, and
   probes of nested/positive/`else`/loop/`switch`/short-circuit/`break`/
   `return`/duplicate-guard/label-chain/declaration/condition-spelling forms
   all canonicalize to either the 2-return merged tail or the 3-return layout
   with fail after the last successor guard; none produces the reference
   guard-1 fallthrough rotation. `/Os`, RTM/SP3 C1/C2 and flag-order probes
   behave the same, so the clean 93.33 form is kept.
8. **`QUEST_EDITOR::ProcessMessage(unsigned char *)` 84.33 -> 96.96.**
   Fixed the two `%s.ql` global uses to the reference addresses
   (`0x1000b6c4` for name-edit open, `0x1000b714` for quest-list open);
   renamed the latter from `g_questFileNameFormatUnused` to
   `g_questFileNameFormatList` (it is used). The `0x393` edit-mode 3
   branch advances `cursor.text += 4` before copying `g_record.complete`
   (reference `add ebx,4`; IDA `v17 += 4`), and `g_record.data` now
   precedes `g_record.size` while `m_editMode = -1` comes first, matching
   the reference store order in the save/replace cases. The field-length
   comparison uses a named `formatLength` so `strlen` is evaluated before
   `m_fieldIndex` increments, matching rightMode 2/3 and the tail. The
   rightMode 6 path carries the complete field-advance tail (BuildWizard +
   length compare + return), while rightMode 4 and message `0x1F40` share
   the common tail after the outer switch; that reproduces the reference
   block layout and the duplicated BuildWizard setup at case 6. Remaining
   differences are register-allocation/scheduling only (see residue).

## Residues (compiler tie-breaks only, all logic present)

- **`QUEST_EDITOR::ProcessMessage(unsigned char *)` 96.96**: every case,
  handler, callback, string address and message cursor offset matches.
  Remaining residue is VC6 register allocation/scheduling:
  - at `0x38D` entry the reference loads `selectedIndex`, stores it to the
    stack slot, then loads `m_eventApi`; our compiler loads `m_eventApi`
    before that store (same instructions, reordered);
  - on the `0x393` rightMode 4 path and the common `0x1F40` tail the
    reference carries the new `m_used` in `ebx` into the shared store/compare
    tail; ours uses `eax`;
  - at `0x1F40` reference `AppendDword` reloads `m_used` into `eax`
    (`mov eax,[m_used]; add eax,4`) while ours reloads into `ecx`, copies
    `mov eax,ecx` and stores `ecx`; `AppendBytes` then uses `eax` instead of
    `ebx` (the extra 2-byte copy shifts every relative jump in the function
    by +2 and accounts for the residual jump-offset diffs).
  All logic, branches and handlers are present; no missing statements. The
  remaining source forms tried (local value/info temps, direct memcpy,
  helper return values, formatLength scoping) produced identical register
  choices, so the clean form is kept.
  - Compiler-source check: `C2.DLL` 12.00.8447 `select_local_register.c`
    rotates local picks through `g_local_register_order` (rotatable prefix
    EAX/ECX/EDX), bypassed only by `order_next` copy/base preferences or
    conflicts. The `0x38D` index and `0x1F40` `m_used` update are local
    rotation picks; the reference phase lands on EAX where ours lands on
    EDX/ECX. Additional probes (direct `memcpy` at all append sites, helper
    body/parameter/cast/type variants, local pointer/value aliases, hoisted or
    reordered declarations, case/brace/scope permutations, member signedness,
    per-function `#pragma optimize` toggles and flag variants) either collapsed
    to the same post-opt IL (front-end `/Bk` IL confirms helper inlining and
    direct `memcpy` are identical before C2) or changed the emitted stream /
    block layout; none moved the two rotation picks without breaking other
    matched instructions.
- **`QUEST_FILE::SaveRecord` 96.00**: full read/increment/append/write-header
  path present. The final header WriteFile counter is a block-scoped
  `DWORD headerWritten`; VC6 reuses the dead incoming `record` argument slot
  for it (`lea eax,[esp+0x2c]`, matching the reference) while the frame stays
  `0x18`. Routing the fileHeader, first CreateFile, post-increment m_opened
  and final CreateFile failures through `goto fail` makes VC6 merge them into
  one return-0 block (matching the reference's single shared tail semantics).
  Residue: the reference places that shared block at the second CreateFile
  failure (so all five failure branches converge there), while our build
  keeps the second CreateFile failure inline at that point and places the goto
  label block at the final CreateFile check; the dead-argument write-counter
  slot is now matched. Splitting the late failures onto a second identical
  return label was measured at 97.07 but duplicates a failure block only to
  steer VC6 block placement, so the single-label clean form is kept.
- **`QUEST_FILE::DeleteRecord` 90.78**: full read-all / recreate / copy-or-
  replace / header-update path present; frame `0x12c` matches. The header
  zero-fill is `memset(m_header, 0, sizeof(m_header))` (matches the reference
  three-store zero fill), the three out-counter locals (`bytesRead` for the
  header read and block-scoped `headerWritten` counters for the two header
  writes) match the reference's short-lived address-taken slots, and the loop
  uses the reference `scanCursor += sizeof` / `recordData.data = scanCursor` /
  `scanCursor += recordData.size` form so the cursor value is spilled across
  `SaveRecord` in the same slot as the read counters. The loop instruction
  sequence and recordData/member offsets now match the reference. Residue:
  C2 `/Od` stack-slot assignment orders the three 4-byte slots as
  `{bytesRead/headerWritten/scanCursor/Open bytesRead}` (0x14),
  `{dataBuffer}` (0x18), `{fileSize/loop counter}` (0x1c) instead of the
  reference `{fileSize/loop counter/Open bytesRead}` (0x14),
  `{bytesRead/headerWritten/scanCursor}` (0x18), `{dataBuffer}` (0x1c); the
  shared `fail` epilogue is placed at the final CreateFile check while the
  `failFree` block gets its own epilogue (reference falls through `failFree`
  into one shared epilogue before the open/loop code); and the inlined `Open`
  `strcpy` sequence uses a rotated register order (length in `eax` vs `edx`,
  loading `this+0x11c` after the copy). Declaration-order, scope and semantic
  rename variants compile to the same slot grouping (slot creation is
  reference-count driven after `/Og` frame packing); no missing branch or
  statement.
- **`QUEST_FILE::ReplaceRecord` 87.68**: full read-all / recreate / copy-or-
  replace / header-update path present; frame `0x12c` and local stack layout
  match the reference exactly (`bytesRead` at `0x10`, `this` `0x14`,
  `dataBuffer` `0x18`, `scanCursor` `0x1c`, `fileHeader` `0x20`,
  `bytesReadFile` `0x2c`, `recordData` `0x30`): the temporary `fileSize` is
  folded into `bytesRead`, `bytesRead` is reused as the record-loop counter,
  the record header zero-fill uses `memset(m_header, 0, sizeof(m_header))`,
  the create/write failures free `dataBuffer` directly and return, and the
  loop updates `recordData.data` and `scanCursor` from the same pointer
  expression before the conditional `SaveRecord` call. Remaining residue is
  VC6 register allocation/block scheduling: the loop counter stays in `eax`
  instead of being reloaded from the slot with `scanCursor` held in `eax`
  (and `bytesRead` therefore has one fewer stack reference, which also swaps
  the density-sorted `bytesRead`/`this` and `dataBuffer`/`scanCursor` slots in
  the L-order variants); the inlined `Open` `strcpy` loop and final
  header-copy move use a rotated register order; the `fail` epilogue is placed
  at the final CreateFile check instead of falling through after the write
  failure cleanup. No missing branch, handler or statement.
- **`QUEST_FILE::ReadHeader` 93.33**: all guards, file open/read/close, header
  copy and return value match the reference byte-for-byte. Residue is only
  fail-block placement: the reference branches the dead `if (!headerBuffer)`
  guard and invalid-handle check backwards to the first `return 0` epilogue
  at `0x10005151`; ours keeps that first block local to `if (!m_opened)` and
  places a second identical `goto fail` epilogue after the invalid-handle
  check (`0x100051a4`), so both guards branch forward to it. Plain returns,
  all-guard goto, nested-if and final-return forms were measured lower
  (90.65 / 87.69 / 91.20 / 80.00). `c2/flowgraph/invert_jcc_over_jmp.c`
  collapses the guard-1 branch-over-jump tunnel (the only route that could
  let `c2/postopt/block_mover.c`'s first loop rotate the body behind the fail
  block), and the source-shape sweep (positive/negative/nested/else/goto/
  loop/switch/short-circuit/break/return/label-chain/duplicate-guard/scope/
  condition-spelling variants, `/Os`, RTM/SP3 toolchains) only yields the
  2-return merged tail or the 3-return last-guard fail placement. Same residue
  as ACTION_EDITOR (93.33). `GetRecordName` is 100.00 in QUEST, closed via
  `goto fail` shared error exit; `LoadRecord` is 100.00 in QUEST (two DWORD
  counters + signed size compare).

## Parser boundary audit (2026-12-26)

The independent boundary audit (`docs/parser-boundary-audit-2026-12-26.md`; full per-project report `reports/reccmp/parser-boundary-audit-2026-12-26.md`) confirms **2** repaired function boundary/instruction-set row(s) in this target; all now match the independent oracle (`ok`, or adjudicated `eh_outside_limit` warning only).

- EH funclets: 2

Changed rows: `0x10007f0e` ___crtGetStringTypeA, `0x10008dce` ___crtLCMapStringA.

Canonical `--nolib` and `_full` reports were regenerated after the parser boundary fix.

## Current string-global state

- Current data markers: `GLOBAL g_questTypes[5]` at `0x1000b5a0`; the
  `"NO CONDITION"`.. strings at `0x1000b5e0` and the other module strings are
  `STRING` markers (the earlier separate `g_questTypeNoCondition` global is
  no longer present; the current literal form keeps `.text 0x8996` and all
  rows at baseline).

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `quest_file.cpp`, `quest_idf.cpp`, `quest_ui.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.
- I5: QUEST_EDITOR format offsets use `sizeof(dword)`/`sizeof(AREA_INFO)`; zero metric changes.

## Batch H6 boundary helpers (O3)

- `quest_file.cpp`: added `QuestReadRecordHeader`/`QuestSkipRecordData` cursor helpers for the 12-byte header + `QUEST_RECORD` + payload format; `ReplaceRecord` uses them, `DeleteRecord` and `LoadRecord` use `sizeof(fileHeader)` instead of literal `12`. `DeleteRecord` keeps its duplicated header/payload statements because sharing the helper regressed 0.907760 -> 0.885965. All QUEST_EDITOR rows unchanged vs `baseline-batchH6` (`ReplaceRecord` 0.876791, `DeleteRecord` 0.907760).
- `quest_ui.cpp` parser already uses `ReadDword`/`sizeof(dword)`/`sizeof(AREA_INFO)` after Batch I; no raw cursor remains there.


## P5 named constants

- Touched files: `quest_ui.cpp`.
- J1 table loops use `sizeof` on `g_questTypes`, `g_types` and `g_ranks`; `quest_file.h` path buffers use `MAX_PATH`.

## Style-rule audit (QUEST_EDITOR)

- Tree state: branch `main`, HEAD `c5999e20`; unstaged batch S-3 edits (SM-05).
- Scanner: `python tools\recon\style_rules_scan.py --module QUEST_EDITOR --include-exempt --json %TEMP%\opencode\style-audit-after-s3.json`
- Summary: before candidate=4 (r8 2, r6 2) -> after candidate=2 (r8 2); fixed 2, retained documented exception 2. Final global scan candidate 432; QUEST_EDITOR candidate 2.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-5 | 0 | 0 | - | - |
| 6 names | 2 | 2 | fixed 2 | `QUEST_EDITOR.h:40` and `QUEST_EDITOR.cpp:93` `Realize` params `a`/`b` -> `delta`/`viewportCode` |
| 7 | 0 | 0 | - | - |
| 8 magic/capacity | 2 | 2 | exception 2 | `QUEST_EDITOR.h:20,26` flexible-tail `text[1]` in `QUEST_MESSAGE_LIST_TAIL`/`QUEST_MESSAGE_EDIT` |

- Retained exceptions (documented in 8.52):
  - `QUEST_EDITOR.h:20`, `:26` classic flexible-tail message payload `text[1]` placeholders read through `MessagePayloadView`.
- Original-engine bug references: existing #3, #182, #305-#309 and review entries #470, #473 preserved; no new original-engine bug identified by this style-only batch. GOG patches: none.
- Cross-module checks: `QUEST_EDITOR.h` changed, included only by QUEST_EDITOR sources; only QUEST_EDITOR rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x8996` bytes on both sides.
  - reccmp --nolib: 49/49 implemented, Accuracy/Progress 99.280565% (5 pre-existing open rows unchanged; equal baseline).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 3/3 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: none new.

## Original bug fixes (2027-01-02)

- #3: Removed the overlapping self-copy strcpy(m_name, m_name) after creating the .act/.ql file; bounded surrounding name handling remains.
- #182: LoadRecord closes hFile on loop exhaustion when the requested record index is not found in both editors.
- #305: BuildDialogs computes the extension length from its actual *.d filter (2) and strips only when the filename is long enough.
- #306: FormatContent appends every formatted fragment through AppendBoundedText with the g_textBuffer capacity.
- #307: `FormatContent` clamps `m_used` to `m_buffer`, bounds type table indices and offset/remainingSize operations; case `'s'` validates string lengths in unsigned `dword` arithmetic before updating offset/remainingSize and returns early on a missing length dword; covered by `quest_format_content_bounds_and_valid_formatting` including high-bit lengths 0xFFFFFFFF/0xFFFFFC18/0x80000000.
- #308: LoadContent handles GetRecordName NULL and LoadRecord failure, clamps record size to m_buffer capacity and only copies available data.
- #309: Bounded m_name, g_record.name/begin/complete copies and .ql formatting in ProcessMessage; removed the self-copy.
- #470: IDF cleans up handles/allocations on Open/LoadIndex failure, avoids CloseHandle(-1), bounds m_filename copy, rejects negative record indices and updates m_currentRecord on cache hits.
- #473: AppendDword/AppendBytes enforce EDITOR_FILE_BUFFER_CAPACITY; direct m_buffer[m_used] writes are guarded; BuildDialogs bounds folderName to remaining valid buffer data.
