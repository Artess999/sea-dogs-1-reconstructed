# ACTION_EDITOR - reconstruction record

Status: **IN PROGRESS** (2026-12-17, second pass). First pass was committed at
`501e0ad` (Accuracy/Progress 94.94%, 47/47); the second pass is committed
above it at **Accuracy 97.61% / Progress 97.61%**, **35 / 47** rows raw exact,
47 / 47 implemented, all 3 vtables 100%, `datacmp` 286/0, `verexp` empty,
missed-method audit clean in the module code range.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **97.61%**, Progress **97.61%**, Implemented **100.00% (47 / 47)** |
| exact rows | **35 / 47** rows at 1.0; **3 / 3** vtables at 100.00%; 12 open rows below |
| `reccmp-datacmp --all --verbose` | **286 variables, 0 issues** |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **3 tables, 100%**: `ACTION_EDITOR` `0x100090c0`, `Entity` `0x100090e4`, `ACTION_IDF` `0x10009110` |
| `.text` | ref **`0x7dbc`**, accepted/analysis **`0x7e16`** (+0x5a); `build_debug_vc6.py`: `.text 0x7e16 bytes on both sides` |
| `.rdata` | ref **`0xa16`**, accepted **`0x966`** (analysis **`0x986`** from the debug-directory shift); sizes unchanged from pass 1 |
| `.data` | ref virtual **`0x1a38`** / raw `0x2000`, ours virtual **`0x18d8`** / raw `0x2000`; module globals/strings/tables all annotated and match by name (`datacmp` 286/0); remainder is CRT/library data and literal-pool placement |
| `.reloc` | ref **`0xa9e`**, ours **`0x91e`** (pass 1 was `0x920`) |
| toolchain | VS6 **SP3** (`C2` 12.00.8447, module objects `0x0b/8447` x5) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich **`LIB-DIFF`** (ref 8 entries / ours 7; 5 module `0x0b/8447` objects match; ref-only `0x0c1c7b` product 12 build 7291 x1; count diffs `0x10000` 49/48, `0xa1fe8` 48/40) |
| target row | `tools/recon/targets.json`: `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` (already in `501e0ad`; no target-row change in pass 2) |
| catalogue | **47 FUNCTION**, **111 LIBRARY**, **286 GLOBAL**, **8 STRING**, **3 VTABLE** markers; `ref_inventory --check-catalogue`: exit 0, no missing module body |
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
- `action_idf.cpp` - `ACTION_IDF` (`items.idf` / `goods.idf` binary reader);
- `action_quest.cpp` - `ACTION_QUEST_FILE` (embedded `.ql` reader);
- `data.cpp` - all module initialized data in reference address order.

Catalogue keeps the surviving PDB folded names: `0x10001040/50/60/70` folded
Entity stubs, `0x10001080/0x100010a0/0x100041d0` scalar deleting destructors;
all 47 module markers match the current PDB (see `reccmp/annotations/ACTION_EDITOR.cpp`).

### Function map (reference address, current row)

| ref address | row | body / catalogue symbol |
|---|---:|---|
| 0x10001000 | 100.00 | `CreateEntity` (`?CreateEntity@@YAPAVEntity@@PAD@Z`) |
| 0x10001040 | 100.00 | folded Entity `Init` stub |
| 0x10001050 | 100.00 | folded Entity `f5` stub |
| 0x10001060 | 100.00 | folded ret-4-zero Entity group |
| 0x10001070 | 100.00 | folded ret-8-zero Entity group |
| 0x10001080 | 100.00 | Entity scalar deleting destructor |
| 0x100010a0 | 100.00 | `ACTION_EDITOR` scalar deleting destructor |
| 0x100010e0 | 100.00 | `ACTION_EDITOR::Init` |
| 0x10001340 | 100.00 | `ACTION_EDITOR::Realize` |
| 0x10001350 | 100.00 | `ACTION_EDITOR::f5` |
| 0x10001390 | 88.39 | `ACTION_EDITOR::ProcessMessage` |
| 0x10001c20 | 100.00 | `ACTION_EDITOR::f4` |
| 0x10001c30 | 100.00 | `ACTION_EDITOR::BuildMenu` |
| 0x10001db0 | 100.00 | `ACTION_EDITOR::BuildActionList` |
| 0x10002060 | 100.00 | `ACTION_EDITOR::BuildEdit` |
| 0x10002160 | 90.86 | `ACTION_EDITOR::BuildActionContent` |
| 0x100023b0 | 65.95 | `ACTION_EDITOR::LoadActionRecord` |
| 0x100024c0 | 99.15 | `ACTION_EDITOR::BuildCommands` |
| 0x10002640 | 100.00 | `ACTION_EDITOR::BuildObjects` |
| 0x10002810 | 91.45 | `ACTION_EDITOR::FormatAction` |
| 0x10002b00 | 100.00 | `ACTION_EDITOR::BuildWizard` |
| 0x10002c70 | 100.00 | `ACTION_EDITOR::BuildStates` |
| 0x10002e10 | 99.28 | `ACTION_EDITOR::BuildItems` |
| 0x10002fd0 | 100.00 | `ACTION_EDITOR::BuildDialogs` |
| 0x100032d0 | 100.00 | `ACTION_EDITOR::BuildQuests` |
| 0x100034f0 | 100.00 | `ACTION_EDITOR::BuildDialogNodes` |
| 0x100037c0 | 99.28 | `ACTION_EDITOR::BuildDialogLinks` |
| 0x10003b40 | 99.28 | `ACTION_EDITOR::BuildGoods` |
| 0x10003d00 | 100.00 | `ACTION_EDITOR::SaveAction` |
| 0x10003e50 | 100.00 | `ACTION_EDITOR::DeleteActionRecord` |
| 0x10004030 | 100.00 | `ACTION_EDITOR::CreateEdit` |
| 0x10004110 | 100.00 | `ACTION_EDITOR::FindFieldOffset` |
| 0x10004180 | 100.00 | `ACTION_IDF::ACTION_IDF` |
| 0x100041d0 | 100.00 | `ACTION_IDF` scalar deleting destructor |
| 0x10004250 | 100.00 | `ACTION_IDF::~ACTION_IDF` |
| 0x100042c0 | 94.44 | `ACTION_IDF::Open` |
| 0x10004390 | 100.00 | `ACTION_IDF::Close` |
| 0x100043f0 | 100.00 | `ACTION_IDF::LoadIndex` |
| 0x100044c0 | 100.00 | `ACTION_IDF::LoadRecord` |
| 0x100046a0 | 100.00 | `ACTION_IDF::GetField` |
| 0x10004710 | 100.00 | `ACTION_QUEST_FILE::ACTION_QUEST_FILE` |
| 0x10004770 | 100.00 | `ACTION_QUEST_FILE::~ACTION_QUEST_FILE` |
| 0x100047a0 | 100.00 | `ACTION_QUEST_FILE::SetDirectory` |
| 0x100047e0 | 100.00 | `ACTION_QUEST_FILE::Open` |
| 0x10004890 | 90.18 | `ACTION_QUEST_FILE::LoadRecord` |
| 0x10004a90 | 80.29 | `ACTION_QUEST_FILE::ReadHeader` |
| 0x10004b50 | 89.04 | `ACTION_QUEST_FILE::GetRecordName` |

## Second-pass fixes (real structural/logic corrections)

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
7. **`ACTION_QUEST_FILE::ACTION_QUEST_FILE` 59.09 -> 100.00**: `memset` of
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

- **`ACTION_IDF::Open` 94.44**: tried rewriting the final `LoadIndex` check
  as `BOOL result = LoadIndex(); if (result) { ... return 1; } return result;`
  to match the reference shared epilogue; it scored 82.96%, so reverted to the
  original early-return source (94.44 residue: second-null/ReadFile failure
  epilogue layout and absent `xor eax,eax` on the shared return path).
- **`ACTION_QUEST_FILE::LoadRecord` 90.18**: source is the reference double
  open / `SetFilePointer` / loop shape; residue is frame `0x120` vs `0x124`
  (4-byte stack slot ordering) and the unsigned `jbe` vs signed `jle` loop
  compare, plus slot permutations in `header`/`record` copies.
- **`ACTION_QUEST_FILE::ReadHeader` 80.29 / `GetRecordName` 89.04**: all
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
  for the large `ACTION_IDF` stack frame; all named code and field
  offsets match.
- **`ACTION_EDITOR::BuildDialogLinks` 99.28**: three-instruction loop
  scheduler placement (`add esi,0x6c` / branch target) remains.

## Audit notes

- Module code range `0x10001000..0x10004c10`: no `code` or `unclassified`
  span in range and no strong structure-only start; only in-range span is
  `0x10001b9d` size 3 = padding after `ProcessMessage` before its jump tables.
  Weak structure-only starts `0x10001ba0` (jump table) and `0x10007958` (CRT)
  are outside module code.
- `ref_inventory --check-catalogue` exit 0; all 47 module bodies marked and
  all 111 library bodies marked LIBRARY in the full report.
- `datacmp --all --verbose`: 286 variables, 0 issues (including the
  `m_buffer` 0x4097 layout change has the same overall class offsets).
- All module data/string/global markers remain in `reccmp/annotations/ACTION_EDITOR.cpp`;
  no new module bodies were added (5 TUs unchanged; no new helper methods).
- `tools/recon/targets.json` has unrelated unstaged working-tree formatting
  changes; only ACTION_EDITOR source/header, `action_quest.cpp`,
  `reccmp/annotations/ACTION_EDITOR.cpp` (unchanged) and this note belong to
  the commit. `plan.md` / `docs/INDEX.md` were not touched.
