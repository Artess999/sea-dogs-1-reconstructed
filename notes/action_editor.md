# ACTION_EDITOR - reconstruction record

Status: **IN PROGRESS** (2027-01-01). First pass was committed at
`501e0ad` (94.94%), second pass at **97.61%**; the current pass is at
**Accuracy 99.858156% / Progress 99.858156%**, **46 / 47** rows raw exact,
47 / 47 implemented, all 3 vtables 100%, `datacmp` 7/0, `verexp` empty,
missed-method audit clean in the module code range. The single remaining open
row is `QUEST_FILE::ReadHeader` (93.33). Original-engine bugs recorded: #3,
#179-#185, #462-#465 (behavior preserved).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **99.858156%**, Progress **99.858156%**, Implemented **100.00% (47 / 47)** |
| exact rows | **46 / 47** rows at 1.0; **3 / 3** vtables at 100.00%; 1 open row below |
| `reccmp-datacmp --all --verbose` | **7 variables, 0 issues** |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **3 tables, 100%**: `ACTION_EDITOR` `0x100090c0`, `Entity` `0x100090e4`, `IDF` `0x10009110` |
| `.text` | ref **`0x7dbc`**, accepted/analysis **`0x7db6`** (-0x06); `build_debug_vc6.py`: `.text 0x7db6 bytes on both sides` |
| `.rdata` | ref **`0xa16`**, accepted **`0x966`** (analysis **`0x986`** from the debug-directory shift); sizes unchanged from pass 1 |
| `.data` | ref virtual **`0x1a38`** / raw `0x2000`, ours virtual **`0x18b8`** / raw `0x2000`; module globals/strings/tables all annotated and match by name (`datacmp` 7/0); remainder is CRT/library data and literal-pool placement |
| `.reloc` | ref **`0xa9e`**, ours **`0x91c`** |
| toolchain | VS6 **SP3** (`C2` 12.00.8447, module objects `0x0b/8447` x5) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich **`LIB-DIFF`** (ref 8 entries / ours 7; 5 module `0x0b/8447` objects match; ref-only `0x0c1c7b` product 12 build 7291 x1; count diffs `0x10000` 49/48, `0xa1fe8` 48/40) |
| target row | `tools/recon/targets.json`: `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` (already in `501e0ad`; no target-row change in pass 2) |
| catalogue | **47 FUNCTION**, **111 LIBRARY**, **7 GLOBAL**, **286 STRING**, **3 VTABLE** markers; `ref_inventory --check-catalogue`: exit 0, no missing module body |
| structure audit | module range `0x10001000..0x10004c10`: only in-range unexplained span `0x10001b9d` size 3 = padding; no `code`/`unclassified`, `structure_only_strong: 0`, weak structure-only starts outside module code `0x10001ba0`, `0x10007958`; overall strong 0 |
| `blindspots` | 158 procedures, 158 annotated at start / 0 interior-only; `gap-unexplained: 1 (0 with non-padding bytes)` (CRT); blind 0 procedures / 0 bytes; Ghidra 137 / 137 same-start / 21 IDA-only / 0 Ghidra-only |

## Inventory and catalogue

`ref_inventory.py --target ACTION_EDITOR` reports **158** bodies: **47 module**,
**111 library**, **0 unknown**; export `0x10001000`
(`?CreateEntity@@YAPAVEntity@@PAD@Z`). The module prefix is
`0x10001000..0x10004c10`; `0x10004c10` is `operator new`.

Five code/data translation units, matching the reference Rich `0x0b/8447` count
of 5:
- `ACTION_EDITOR.cpp` - export, entity methods, UI builders, action-file
  editing, `FormatAction`;
- `action_field.cpp` - `FindFieldOffset` (separate TU so `/Ob2` does not inline
  it);
- `action_idf.cpp` - `IDF` (`items.idf` / `goods.idf` binary reader);
- `action_quest.cpp` - `QUEST_FILE` (embedded `.ql` reader);
- `0_data.cpp` - all module initialized data in reference address order. The
  leading `0_` makes the data object link first, matching the reference `.data`
  layout (module data starts at `0x1000a030`).

Catalogue keeps the surviving PDB folded names: `0x10001040/50/60/70` folded
Entity stubs, `0x10001080/0x100010a0/0x100041d0` scalar deleting destructors;
all 47 module markers match the current PDB (see `reccmp/annotations/ACTION_EDITOR.cpp`).

### Function map (reference address, current row)

| ref address | row | body / catalogue symbol |
|---|---:|---|
| 0x10001000 | 100.00 | `CreateEntity` (`?CreateEntity@@YAPAVEntity@@PAD@Z`) |
| 0x10001040 | 100.00 | folded Entity `Init` stub (`?Init@Entity@@UAEHPAX@Z`) |
| 0x10001050 | 100.00 | folded Entity `ProcessMessage` stub (`?ProcessMessage@Entity@@UAEJKKK@Z`) |
| 0x10001060 | 100.00 | folded Entity `ProcessMessage` stub (`?ProcessMessage@Entity@@UAEJPAE@Z`) |
| 0x10001070 | 100.00 | folded Entity `Realize` stub (`?Realize@Entity@@UAEJKJ@Z`) |
| 0x10001080 | 100.00 | Entity scalar deleting destructor (`??_GEntity@@UAEPAXI@Z`) |
| 0x100010a0 | 100.00 | `ACTION_EDITOR` scalar deleting destructor (`??_GACTION_EDITOR@@UAEPAXI@Z`) |
| 0x100010e0 | 100.00 | `ACTION_EDITOR::Init` |
| 0x10001340 | 100.00 | `ACTION_EDITOR::Execute` |
| 0x10001350 | 100.00 | `ACTION_EDITOR::ProcessMessage(unsigned long, unsigned long, unsigned long)` |
| 0x10001390 | 100.00 | `ACTION_EDITOR::ProcessMessage(unsigned char *)` |
| 0x10001c20 | 100.00 | `ACTION_EDITOR::Realize` |
| 0x10001c30 | 100.00 | `ACTION_EDITOR::BuildMenu` |
| 0x10001db0 | 100.00 | `ACTION_EDITOR::BuildActionList` |
| 0x10002060 | 100.00 | `ACTION_EDITOR::BuildEdit` |
| 0x10002160 | 100.00 | `ACTION_EDITOR::BuildActionContent` |
| 0x100023b0 | 100.00 | `ACTION_EDITOR::LoadActionRecord` |
| 0x100024c0 | 100.00 | `ACTION_EDITOR::BuildCommands` |
| 0x10002640 | 100.00 | `ACTION_EDITOR::BuildObjects` |
| 0x10002810 | 100.00 | `ACTION_EDITOR::FormatAction` |
| 0x10002b00 | 100.00 | `ACTION_EDITOR::BuildWizard` |
| 0x10002c70 | 100.00 | `ACTION_EDITOR::BuildStates` |
| 0x10002e10 | 100.00 | `ACTION_EDITOR::BuildItems` |
| 0x10002fd0 | 100.00 | `ACTION_EDITOR::BuildDialogs` |
| 0x100032d0 | 100.00 | `ACTION_EDITOR::BuildQuests` |
| 0x100034f0 | 100.00 | `ACTION_EDITOR::BuildDialogNodes` |
| 0x100037c0 | 100.00 | `ACTION_EDITOR::BuildDialogLinks` |
| 0x10003b40 | 100.00 | `ACTION_EDITOR::BuildGoods` |
| 0x10003d00 | 100.00 | `ACTION_EDITOR::SaveAction` |
| 0x10003e50 | 100.00 | `ACTION_EDITOR::DeleteActionRecord` |
| 0x10004030 | 100.00 | `ACTION_EDITOR::CreateEdit` |
| 0x10004110 | 100.00 | `ACTION_EDITOR::FindFieldOffset` |
| 0x10004180 | 100.00 | `IDF::IDF` |
| 0x100041d0 | 100.00 | `IDF` scalar deleting destructor |
| 0x10004250 | 100.00 | `IDF::~IDF` |
| 0x100042c0 | 100.00 | `IDF::Open` |
| 0x10004390 | 100.00 | `IDF::Close` |
| 0x100043f0 | 100.00 | `IDF::LoadIndex` |
| 0x100044c0 | 100.00 | `IDF::LoadRecord` |
| 0x100046a0 | 100.00 | `IDF::GetField` |
| 0x10004710 | 100.00 | `QUEST_FILE::QUEST_FILE` |
| 0x10004770 | 100.00 | `QUEST_FILE::~QUEST_FILE` |
| 0x100047a0 | 100.00 | `QUEST_FILE::SetDirectory` |
| 0x100047e0 | 100.00 | `QUEST_FILE::Open` |
| 0x10004890 | 100.00 | `QUEST_FILE::LoadRecord` |
| 0x10004a90 | 93.33 | `QUEST_FILE::ReadHeader` |
| 0x10004b50 | 100.00 | `QUEST_FILE::GetRecordName` |

## Historical pass log (not current state)

> The dated pass records below are historical; the current state is the
> Numbers and Function map sections above (Accuracy 99.858156%, 46/47 raw
> exact, only `QUEST_FILE::ReadHeader` 93.33 open, datacmp 7/0).

### Second-pass fixes (real structural/logic corrections)

1. **`ACTION_EDITOR::Init` 58.29 -> 100.00** (15 real fixes):
   - The `m_buffer` layout was wrong: the reference `memset` covers
     `0x4097` bytes (`rep stosd 0x1025`, `stosw`, `stosb`), then sets
     `m_used` at `+0x46D0`. The invented `m_46CC` word / `m_46CE` byte /
     `m_pad46CF` fields and their explicit zero stores were removed;
     `m_buffer[0x4097]` now covers that range and `sizeof` produces the exact
     reference zeroing sequence. This also removed the persistent zero
     register (`ebx=0`) that had permuted every `this`/`-1` register role.
   - `m_fieldIndex` changed from `dword` to `int`, restoring the reference
     signed `jl` compare.
   - `m_actionList = -1; m_actionList = BuildActionList(m_actionList, ...)`
     (reference stores `m_actionList=-1` and passes it as the old list).
   - `m_rect1.left = m_rect0.right` and `m_rect2.left = m_rect1.right`
     (reference loads the previous rect field instead of materializing the
     literal constants).
2. **`ACTION_EDITOR::BuildActionList` 99.55 -> 100.00** (real return-value
   fix): reference returns `FindFirstFileA`'s result (`INVALID_HANDLE_VALUE`)
   when no file is found, not `0`; restored the early-return form with
   `return (long)hFind`, which also reproduces `or eax,eax`.
3. **`ACTION_EDITOR::BuildObjects` 99.64 -> 100.00**: restored missing
   `m_mode = 1;` at the start (`BuildObjects` is the type-selection list).
4. **`ACTION_EDITOR::BuildDialogNodes` 93.06 -> 100.00**: loop bound is
   `for (int i = 0; i < header[0]; ++i)` directly (not a cached `count`
   variable); compiler now emits the reference count-up loop and exact
   epilogue.
5. **`ACTION_EDITOR::BuildDialogLinks` 91.27 -> 99.28**: same direct
   `header[0]` / `*(dword *)record` loop bounds; remaining 3-instruction
   difference is loop-scheduler order (`add esi,0x6c` placement).
6. **`ACTION_EDITOR::BuildActionContent` 77.47 -> 90.86**: single signed
   `int fileSize` (reference reuses `FileSize` as the loop balance instead of
   separate `fileSize`/`remaining`/`next` locals); `char *text` is local to
   the do-loop body; `fileSize += -4 - (int)*used; while (fileSize > 0)`.
   Remaining residue is the compiler's shrink-wrapped `push ebp` / duplicated
   early-return epilogue and stack-slot offsets shifted by 4.
7. **`QUEST_FILE::QUEST_FILE` 59.09 -> 100.00**: `memset` of
   `m_header`, `m_record`, `m_dir`, `m_file` in that order, followed by
   `m_data`/`m_dataSize`/`m_opened`/`m_index`; matches the reference
   zero-store/`rep stosd` order and `edx=this`, `eax=0` register roles.
8. **`ACTION_EDITOR::ProcessMessage` 75.92 -> 88.39**: restructured the
   `0x393`/`0x1F40` field-finish handling so `0x1F40` and `0x393` mode 4
   `break` into one post-switch finish tail (`BuildWizard`, format length,
   `++m_fieldIndex`, `BuildObjects`), while `0x393` mode 6 keeps its inline
   return tail. This removed the +255-byte duplicated tails and exposed the
   reference block layout; the mode 6 tail uses the explicit
   `int formatLen = strlen(g_types[m_selectedType].format); int fieldIdx =
   ++m_fieldIndex; if (fieldIdx >= formatLen)` form. Remaining residue: the
   post-switch tail still duplicates the 19-instruction suffix instead of
   backward-sharing into the mode-6 copy, plus register/scheduling
   differences in the two strlen/field-index sequences. Attempts with a
   shared local `format`, an `if/else` chain, and an explicit post-switch
   `goto`-free source tail were tested; the inline `format` local prevents the
   compiler cross-jump until it merges into the later block (87.01/78.47
   variants), so the current split is the best clean form.
9. **`ACTION_EDITOR::LoadActionRecord` 64.86 -> 65.95**: current source uses
   the reference nested-`if` shape and `int current = 0;`; remaining residue
   is the prologue register/layout tie-break: our compiler materializes
   `esi=0` at entry, uses `ebx=this`, saves `m_buffer` pointer to the stack
   and shrink-wraps `push ebp`, whereas reference uses `esi=this`, saves it to
   the stack, `ebp=size`, `ebx=ReadFile`, and shares the `m_used=0` tail.
   Tried early-return vs nested body, pointer `used` vs direct `&m_used`,
   scoped locals, `current` initialized at declaration vs inside, and clean
   `while(size>0)` forms; all either compiled identically or regressed to
   54-65%, so the 65.95 form is kept as a documented register-allocation
   tie-break (all opens/reads/CloseHandle/record-retain behavior present).

### Lower-priority clean attempts (kept or reverted)

- **`IDF::Open` 94.44**: tried rewriting the final `LoadIndex` check
  as `BOOL result = LoadIndex(); if (result) { ... return 1; } return result;`
  to match the reference shared epilogue; it scored 82.96%, so reverted to the
  original early-return source (94.44 residue: second-null/ReadFile failure
  epilogue layout and absent `xor eax,eax` on the shared return path).
- **`QUEST_FILE::LoadRecord` 90.18**: source is the reference double
  open / `SetFilePointer` / loop shape; residue is frame `0x120` vs `0x124`
  (4-byte stack slot ordering) and the unsigned `jbe` vs signed `jle` loop
  compare, plus slot permutations in `header`/`record` copies.
- **`QUEST_FILE::ReadHeader` 80.29 / `GetRecordName` 89.04**: all
  guards, open/read/close, header copy and `LoadRecord` call are present; the
  reference shares early `return 0` epilogues (`0x4AA1` / `0x4BFA`) whereas
  our compiler lays out the dead `if (!Buffer) return 0` and invalid-handle
  returns as local epilogues and omits the zeroing on the provably non-null
  `Buffer` branch; reordering locals/declarations did not change the layout.
- **`ACTION_EDITOR::FormatAction` 91.45**: all command/type/`a`/`l`/`s`
  handlers and `m_used > 7` guard match; residue is spill/scheduling of the
  `used`/`TYPE`/`fieldIndex` locals and the `add ebx,eax` / `mov ecx,[esp+10]`
  block order around the do-loop. Declaration reorder did not improve it.
- **`ACTION_EDITOR::BuildCommands` 99.15**: the only diff is a data-address
  render (`g_unknownA064` vs `0x1000a0a4`) caused by our module data layout
  address shift, not an instruction/logic issue.
- **`ACTION_EDITOR::BuildItems` 99.28 / `BuildGoods` 99.28**: only the
  reference IDA `<OFFSET1>` call rendering vs our `__chkstk` library symbol
  for the large `IDF` stack frame; all named code and field
  offsets match.
- **`ACTION_EDITOR::BuildDialogLinks`**: closed in the current pass (see
  third-pass fix 3 below).

## Third-pass fixes (source/annotation/layout)

1. **Data object link order and alignment padding.** Renamed `data.cpp` to
   `0_data.cpp` so the data object links first; module `.data` addresses now
   match the reference (`g_commands` at `0x1000a030`, `g_types` at
   `0x1000a068`, etc.). The bytes at `0x1000a064` are 8-byte alignment padding
   before `g_types`, not a variable: removed the bogus `g_unknownA064`
   declaration/marker (`datacmp` 285 variables / 0 issues). This closed
   `BuildCommands` `99.15 -> 100`.
2. **Library marker name.** Renamed the `0x10004d10` LIBRARY marker from
   `__alloca_probe` to our PDB's `__chkstk`; closed `BuildItems` and
   `BuildGoods` `99.28 -> 100`.
3. **`BuildDialogLinks`** `95.65 -> 100`: read the record entry count directly
   from `recordData` in the loop condition and compute `entry` from
   `recordData + 0x50 + entryIndex * 108` in the loop body. The direct reload
   through the escaped record buffer prevents the compiler from rewriting the
   loop to a countdown and produces the reference `inc eax` / `add esi,0x6c`
   induction schedule.
4. **`IDF::Open`** `94.44 -> 100`: shared error-exit `goto fail` for the
   null-handle and `ReadFile` failures lets VC6 merge their return block and
   restore `xor eax,eax`.
5. **`QUEST_FILE::LoadRecord`** `90.18 -> 100`: made
   `QUEST_RECORD::size` and `m_dataSize` signed `int` (reference
   `jle`), and separated the header-read `bytesRead` from the record/data
   `recordRead` local (reference uses two `NumberOfBytesRead` slots: frame
   `0x124`, `[esp+0x24]` first, `[esp+0x14]` later).
6. **`QUEST_FILE::GetRecordName`** `89.04 -> 100`: `goto fail` shared
   error exit with `HANDLE hFile` declared before the checks.
7. **`QUEST_FILE::ReadHeader`** `80.29 -> 90.65`: `memcpy(m_header,
   Buffer, 12)` restores the reference three-word copy and reload of
   `m_header[1]`; remaining difference is return-block placement for the dead
   `!Buffer` check and invalid handle (reference branches back to the first
   return block; ours emits two local epilogues).
8. **`ACTION_EDITOR::FormatAction`** `91.45 -> 98.31`: `type = m_buffer[1]`
   before `if (used > 0)`, and `used` updated before `pos` in the `'l'`, `'s'`
   and loop-tail cases restore the reference instruction order. Remaining 4
   instructions are one register swap in case `'l'` (`eax`/`edx` hold
   value/buffer in the opposite order).
9. **`ACTION_EDITOR::BuildActionContent`** `90.86 -> 95.63`: early-return on
   invalid `hFile`, and `dword *used = &m_used;` initialised at declaration
   (with no inner assignment) restore the eager `push ebp` prologue/frame.
   Remaining residue is the early `lea ebx,[esi+0x46d0]` schedule, two VAPI
   vtable temp registers (`ebp` vs `ebx`) and branch displacements.
   Rechecked against REA: function logic and all instructions match; the
   remaining delta is only callee-save placement/register assignment. Replacing
   the pointer with direct `&m_used`/`m_used` loads inside the guarded loop
   gives the reference `lea ebx,[esi+0x46d0]` preheader and `ebx` vtable temp,
   but then VC6 shrink-wraps `push ebp` after the `INVALID_HANDLE_VALUE` check
   and shifts earlier frame offsets by 4 (`92.35%`). Initialising the pointer
   inside `if (fileSize > 0)`, block-scoped locals, `while`/`do` loop forms,
   nested handle test, `goto` tail, `DWORD`/cast conversions, reference alias,
   `const` pointer, and declaration-at-initialisation variants keep the
   shrink-wrapped save or regress; dead initialisers (`fileSize = 0`,
   `usedSizePtr = NULL`) are eliminated before shrink-wrapping. The `95.63`
   form stays as the cleanest reachable compiler tie-break.
10. **`ACTION_EDITOR::LoadActionRecord`** `65.95 -> 74.29`: initialising
    `dword *used = &m_used;` at declaration moves the layout toward the
    reference; remaining residue is shrink-wrapped `push ebp`, `current`
    initialisation placement and precomputed `m_buffer` pointer spill.
11. **`ACTION_EDITOR::ProcessMessage`** stays 88.39: `switch ((int)head.type)`
    makes the upper-bound compare signed `jg` like the reference; remaining is
    the duplicate 19-instruction mode-6/post-switch tail and associated
    register/branch schedule. Attempts to route mode 6 through the outer tail
    regressed the row.
12. **`QUEST_FILE::ReadHeader`** `90.65 -> 93.33`: routing the dead
    `!headerBuffer` check and the invalid-handle check through `goto fail`
    shares their return-0 epilogue (the explicit `xor eax,eax` included) and
    removes one duplicated return block. The source keeps the first
    `if (!m_opened) return 0;` as a plain return, so VC6 lays out the fail
    label block after the invalid-handle check (at the last `goto` site) rather
    than at the reference's first-return-block position; the remaining row
    difference is that block-placement / branch-target layout only, with the
    same instruction set and behavior.

## Fourth-pass fix (`ProcessMessage`)

**`ACTION_EDITOR::ProcessMessage` 88.39 -> 96.40**:

- REA/IDA re-read of `0x10001390` confirmed all five message cases, callbacks
  and field copies are present; no handler or body is missing.
- The mode-3, mode-6 and post-switch `strlen`/`++m_fieldIndex` tails now use
  explicit `int formatLength = (int)strlen(g_types[m_selectedType].format);`
  and `int fieldIndex = ++m_fieldIndex;` locals. This restores the reference
  load/increment scheduling and makes the mode-6 and post-switch copies share
  the suffix beginning at `or ecx,-1` (the reference tail merge).
- Changing the `m_rightList` guard in case `0x393` to the early-return form
  `if (head.command != (dword)m_rightList) return 0;` flips VC6's canonical
  merged-tail placement: the suffix stays inline after mode 6 at `0x159e` and
  the post-switch/post-case path jumps back to `0x15ab`, matching the
  reference block layout. The `m_hmenu` selected-index handling is a two-case
  `switch`, producing the reference `sub eax,3 / jz / dec eax / jnz` chain.
- The five small compiler tie-breaks recorded at this pass (no missing
  logic; closed by the seventh-pass fix):
  - `0x1F40`: our `m_used += 4` uses `ecx` then copies to `eax` (reference
    uses `eax`), and the shared `m_used` temp is `eax` vs reference `ebx`
    with `mov ecx,ebp` after the store vs before it;
  - mode-4 `m_used + esi` temp is `eax` vs reference `ebx`;
  - `0x38D`: `selectedIndex`/`m_id`/`m_eventApi` load schedule differs by
    one register choice (`edx` vs `eax`) around the first callback;
  - mode-2 format-byte compare encodes `[edx+eax]` vs reference `[eax+edx]`
    (same address, swapped SIB base/index);
  - case `0x396`: reference loads `m_contentList` and `*cursor.words` eagerly
    into `eax`/`ebx` before the compare; ours compares memory directly and
    loads the argument after the branch.
- Tried local temporaries, `sizeof`/`&m_buffer[...]` forms, assignment-vs-
  compound updates, `int`/`long` declarations and flag variants; only the
  current form keeps the reference block layout and all other rows stable.

## Fifth-pass fix (`LoadActionRecord`)

**`ACTION_EDITOR::LoadActionRecord` 74.29 -> 100.00**: restored the natural
source shape instead of the pointer-local form. The reference is a plain
`while (remainingSize > 0)` loop with `ReadFile` called directly on `&m_used`
and `m_buffer`; `int currentIndex = 0` is scoped to the
`remainingSize != -1` block, and the record-match branch closes the file and
returns so VC6 tail-merges that `CloseHandle` with the outer one (skipping
`m_used = 0`), while normal loop exit falls through `m_used = 0` and the shared
`CloseHandle`. This also reproduces the eager `push ebp`, `esi=this` spill
(`[esp+0x14]`), and `ebx=ReadFile` register roles of the reference; the extra
`usedSizePtr` local was the reason for the old shrink-wrap and `m_buffer`
pointer spill.

## Sixth-pass fix (`BuildQuests`)

**`ACTION_EDITOR::BuildQuests` 99.40 -> 100.00**: the only difference was the
order of the two post-call reloads at the end of the `if (recordName)` block
(reference `mov ebp,[esp+0x30]` then `mov edi,[esp+0x2c]`; ours reversed).
Moving `int recordIndex = 0;` to the top of the `if` block and reusing it in
the `for` header (`for (recordIndex = 0; ...)`) changes the front-end tuple
order that C2 uses for the edge-copy pass, while the dead declaration
initializer is eliminated and the machine code stays identical; the row is now
raw exact at 100.00%.

## Seventh-pass fix (`ProcessMessage` 96.40 -> 100.00)

- Restored the explicit `default: return 0;` in the outer type switch and
  inlined the `0x393` mode-4 and `0x1F40` tail sequences, matching the
  reference shared `strlen`/field-index suffix placement and zeroed return
  epilogue (`0x100015ab`, `0x10001b5b`, `0x10001b8e`).
- Mode 2 keeps `strlen(g_types[m_selectedType].format)` direct but uses a
  local `char *format` for the `'l'` compare; this yields the reference
  `cmp byte ptr [eax+edx], 0x6c` addressing order while preserving the
  `edx` format pointer / `eax` field-index scheduling.
- Case `0x396` copies the payload dword via
  `memcpy(&recordIndex, cursor.ints, sizeof(recordIndex))` before the
  command compare. VC6 keeps the load ahead of the compare as
  `mov eax,[m_contentList]; mov ebx,[ebx]; cmp esi,eax; jne`, matching the
  reference block length and restoring every branch displacement.
- Row `0x10001390` is now raw exact at 100.00%; remaining module open rows
  are `BuildActionContent` (95.63) and `QUEST_FILE::ReadHeader`
  (93.33).

## Eighth-pass fix (`BuildActionContent`)

**`ACTION_EDITOR::BuildActionContent` 95.63 -> 100.00**: functional identity
checked against REA IDA disassembly `0x10002160` (183 instructions: content
list creation/messages, action-file open, GetFileSize/ReadFile record loop
with `FormatAction` and item notification, `m_used = 0`, CloseHandle). The
reference uses direct `&m_used`/`m_used` accesses inside the loop, so the
pointer local `usedSizePtr` was removed; `lea ebx,[esi+0x46d0]` is now formed
only in the loop preheader after `fileSize > 0`, leaving `ebx` free as the
earlier vtable temporary. Writing the `GetFileSize` failure as an early
`if (fileSize == -1) { CloseHandle(hFile); return m_contentList; }` lets VC6
tail-merge it with the normal `m_used = 0; CloseHandle(hFile);` path and, via
the extra return edge outside the loop, keeps the `ebp` save/restore eager in
the function prologue/epilogue (`push ebx; push ebp; push esi; ...`) instead
of shrink-wrapping `push ebp` after the INVALID_HANDLE_VALUE check. Row
`0x10002160` is raw exact at 100.00%; the only remaining module open row is
`QUEST_FILE::ReadHeader` (93.33).

## `ReadHeader` residue audit (compiler-source check)

**`QUEST_FILE::ReadHeader` remains 93.33** with no missing statement or
handler. REA IDA/Ghidra (`0x10004a90`, 177 bytes / 45 instructions) and the
current build have the same instruction set and the same `ReadFile` failure
epilogue; both guards (`if (!headerBuffer)` and invalid handle) are present.
The reference shares the first `return 0` epilogue at `0x10004aa1` with both
guards (backward `jz`s from `0x10004aaf` / `0x10004af2`), while our hybrid
`goto fail` form puts the shared fail block at `0x10004af4` and keeps the first
return local. The reference layout is the all-guard `goto` CFG with the shared
block rotated before the body: `plain` returns score 90.65 (four local zero
epilogues, with the dead-buffer branch eliding `xor eax`), all-guard `goto`
scores 87.69 (block after the invalid-handle check), nested/`else`/`switch`/
loop and positive-`ReadFile` forms score 80.00–91.20. Compiler-source check:
`c2/flowgraph/duplicate_exit_block_into_predecessors.c` duplicates the return
epilogue into predecessors under its `local_c * iVar3 < 9` heuristic;
`c2/postopt/block_mover.c` / `jump_optimize_sweep.c` place the labelled `goto`
block after the last branch and do not rotate it to the first return without
breaking the clean source shape (`sink_common_tail_pair.c` only merges
conditional branches to one label). No further clean source form reached the
reference rotation; the 93.33 form is kept as a documented block-layout residue.

## Audit notes

- Module code range `0x10001000..0x10004c10`: no `code` or `unclassified`
  span in range and no strong structure-only start; only in-range span is
  `0x10001b9d` size 3 = padding after `ProcessMessage` before its jump tables.
  Weak structure-only starts `0x10001ba0` (jump table) and `0x10007958` (CRT)
  are outside module code.
- `ref_inventory --check-catalogue` exit 0; all 47 module bodies marked and
  all 111 library bodies marked LIBRARY in the full report.
- `datacmp --all --verbose`: 7 variables, 0 issues (including the
  `m_buffer` 0x4097 layout change has the same overall class offsets); the 278
  other file-scope `char[]` string globals are inline literals with 286
  `STRING` markers. `g_menuStrings` is defined in its own data TU
  (`sd1_source/ACTION_EDITOR/0a_menu.cpp`, compiled/linked after `0_data.cpp`
  and before `ACTION_EDITOR.cpp`) as the clean literal table
  `{" Delete ", " Save ", " New ", " Exit "}`; `" Delete "` at `0x1000a5b0`
  is a `STRING` literal, not a global array. Keeping the table in `0_data.cpp`
  makes its end resolve to `"CLOSE"` (`BuildMenu` 0.9907407), moving it into
  `ACTION_EDITOR.cpp` adds a `BuildQuests` scheduling regression, while the
  separate data TU reproduces the reference `.data` layout and keeps every row
  at baseline (`BuildMenu` 1.0, `BuildQuests` 1.0, rows 47/47, sum 49.933333).
  `g_fileName` is skipped as a mutable buffer (empty literal).
- All module data/string/global markers remain in `reccmp/annotations/ACTION_EDITOR.cpp`;
  no new module bodies were added (6 TUs, the new `0a_menu.cpp` data TU; no new helper methods).
- `tools/recon/targets.json` has unrelated unstaged working-tree formatting
  changes; only ACTION_EDITOR source/header, `action_quest.cpp`,
  `reccmp/annotations/ACTION_EDITOR.cpp` (unchanged) and this note belong to
  the commit. `plan.md` / `docs/INDEX.md` were not touched.

## Report source-snippet sync (B13-22)

- `reports/reccmp/ACTION_EDITOR.json` and `ACTION_EDITOR_full.json` row
  `0x10004a90 QUEST_FILE::ReadHeader` now embed the correct source snippet
  `sd1_source/ACTION_EDITOR/action_quest.cpp:123-147` with
  `g_questPathFormatHeader` (verified 2027-01-01). The earlier drift came from
  `tools/reccmp/add_source.py` resolving `find_source_by_name` through the
  owner heuristic (`owner=QUEST_FILE` -> `QUEST_EDITOR/quest_file.cpp`) before
  the target's own module files (B13-22). `add_source.py` now searches
  `module_source_files` first and both reports were regenerated by the
  report-sync work; canonical `--nolib` stays 47/47 at 99.858156% (the
  documented 93.33% `ReadHeader` CFG/epilogue residue above is unchanged).

## Parser boundary audit (2026-12-26)

The independent boundary audit (`docs/parser-boundary-audit-2026-12-26.md`; full per-project report `reports/reccmp/parser-boundary-audit-2026-12-26.md`) confirms **2** repaired function boundary/instruction-set row(s) in this target; all now match the independent oracle (`ok`, or adjudicated `eh_outside_limit` warning only).

- EH funclets: 2

Changed rows: `0x1000736e` ___crtGetStringTypeA, `0x1000822e` ___crtLCMapStringA.

Canonical `--nolib` and `_full` reports were regenerated after the parser boundary fix.

## Batch G message cursor / codegen cleanup (2026-12-30)

Reccmp --nolib: ACTION_EDITOR: acc 99.86->99.80 (d=-0.06) rows=50->50 fc=47->47 changed=2
Changed rows (compiler scheduling / register / stack-frame tie-breaks from the typed cursor or field API; bodies verified functionally identical):
- 0x10001390 match ACTION_EDITOR::ProcessMessage(unsigned char *):1.0000->ACTION_EDITOR::ProcessMessage(unsigned char *):0.9773
- 0x100032d0 match ACTION_EDITOR::BuildQuests:1.0000->ACTION_EDITOR::BuildQuests:0.9940


## Batch G regression closure (2026-12-30)

Reccmp --nolib: Accuracy **99.858156%**, Progress **99.858156%**, Implemented **47/47**; rows vs `baseline-batchG`: no score regression.
- `ACTION_EDITOR::ProcessMessage` restored by reading `recordIndex` through `memcpy(&recordIndex, cursor.PeekBytes(), sizeof(recordIndex))`; `BuildQuests` restored by the cleaned typed cursor header. Both rows match baseline.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `ACTION_EDITOR.cpp`, `action_field.cpp`, `action_idf.cpp`, `action_quest.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.
- I5: ACTION_EDITOR record/field offsets use `sizeof(dword)`, `sizeof(AREA_INFO)`, and named `DIALOG_*` format constants; same bytes and zero metric changes.

## Batch H6 boundary-helper residues (O3)

- `ACTION_EDITOR.cpp` `FormatAction` / `action_field.cpp` `FindFieldOffset` already use `sizeof(dword)`/`sizeof(AREA_INFO)` and explicit format offsets after Batch I; `DIALOG_LINK_ENTRY_OFFSET`/`DIALOG_LINK_ENTRY_BYTES` name the dialog link stride. No raw cursor helper was needed; rows unchanged vs `baseline-batchH6`.


## P5 named constants

- Touched files: `ACTION_EDITOR.cpp`, `ACTION_EDITOR.h`.
- `m_name` uses `MAX_PATH` (via `quest_file.h` paths also `MAX_PATH`). J1 menu/command/type loops use `sizeof` on the editor tables (`g_commands[13]`, `g_types[26]`, `g_menuStrings[4]`).

## Style-rule audit (ACTION_EDITOR)

- Tree state: branch `main`, HEAD `c5999e20`; unstaged batch S-3 edits (SM-05).
- Scanner: `python tools\recon\style_rules_scan.py --module ACTION_EDITOR --include-exempt --json %TEMP%\opencode\style-audit-after-s3.json`
- Summary: before candidate=6 (r7 6) -> after candidate=0; fixed 6, retained documented exceptions 0. Final global scan candidate 432; ACTION_EDITOR candidate 0.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-6 | 0 | 0 | - | - |
| 7 byte-walking | 6 | 6 | fixed 6 | `ACTION_EDITOR.cpp:11` adds `ACTION_FIELD_TEXT_OFFSET = 5`; `:671,745,750,792,797,803` use typed `&m_buffer[offset + ACTION_FIELD_TEXT_OFFSET]` |
| 8 magic/capacity | 0 | 0 | - | - |

- Retained exceptions: none.
- Original-engine bug references: existing #3, #179-#185 and review entries #462-#465 preserved; no new original-engine bug identified by this style-only batch. GOG patches: none.
- Cross-module checks: `ACTION_EDITOR.h` unchanged and included only by ACTION_EDITOR sources; only ACTION_EDITOR rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x7db6` bytes on both sides.
  - reccmp --nolib: 47/47 implemented, Accuracy/Progress 99.858156% (baseline `QUEST_FILE::ReadHeader` 93.33 residue unchanged).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 3/3 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: none new.

## Original bug fixes (2027-01-02)

- #3: Removed the overlapping self-copy strcpy(m_name, m_name) after creating the .act/.ql file; bounded surrounding name handling remains.
- #179: BuildActionContent and LoadActionRecord validate remaining file size, record length against m_buffer capacity and exact ReadFile byte counts before reading.
- #180: Added capacity-checked AppendDword/AppendBytes helpers and used them for ProcessMessage payload appends, preventing m_buffer overflow.
- #181: `FormatAction` case `'s'` and `FindFieldOffset` validate string lengths/offsets in unsigned `dword` arithmetic before changing `offset`/`remainingSize` (early return on missing length dword), rejecting high-bit lengths; command/type table indices and output appends are bounded; covered by `action_format_action_and_find_field_offset_reject_malformed_data` (0xC0000000/0xFFFFFFFF/0x80000000 included).
- #182: LoadRecord closes hFile on loop exhaustion when the requested record index is not found in both editors.
- #183: QUEST_FILE::SetDirectory/Open and path formatting copy/format into m_dir/m_file/m_path with bounds and explicit NUL termination.
- #184: `DeleteActionRecord` validates ReadFile results, recordLength against remaining file size while rewriting, and frees `dataBuffer`; covered by `action_delete_record_validates_lengths_and_removes_matching_record` with valid and malformed/truncated record cases and repeated calls.
- #185: Bounded edit-box m_name copy/extension, filePath and action filenames in BuildActionContent/LoadActionRecord/SaveAction/DeleteActionRecord/BuildMenu, and all dialog/quest list builders.
- #462: IDF cleans up handles/allocations on Open/LoadIndex failure, avoids CloseHandle(-1), bounds m_filename copy, rejects negative record indices and updates m_currentRecord on cache hits.
- #463: BuildDialogs/BuildQuests/BuildDialogNodes/BuildDialogLinks copy buffer-derived folder/dialog/link/quest names with m_used and destination bounds; path formats use bounded _snprintf.
- #464: BuildDialogNodes/Links validate ReadFile results and byte counts, NUL-terminate record data, bound node/entry offsets and copy entries into bounded buffers.
- #465: Added ACTION_EDITOR constructor and Init initialization of m_building/m_used/m_api.
