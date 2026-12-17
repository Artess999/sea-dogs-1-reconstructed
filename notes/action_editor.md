# ACTION_EDITOR - first pass record

Status: **IN PROGRESS** (2026-12-17). First pass completed: **47 / 47**
module bodies implemented and matched (`Implemented == function_count`);
`reccmp --nolib` Accuracy **94.94%**, Progress **94.94%**; 30 rows raw exact;
17 rows are open compiler/layout residues listed below; `datacmp` **286
variables / 0 issues**; `verexp` empty; all **3 vtables 100%**; PE
missed-method audit clean in the module code range.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **94.94%**, Progress **94.94%**, Implemented **100.00% (47 / 47)** |
| exact rows | **30 / 47** rows at 1.0; **3 / 3** vtables at 100.00%; 17 open rows below |
| `reccmp-datacmp --all --verbose` | **286 variables, 0 issues** |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **3 tables, 100%**: `ACTION_EDITOR` `0x100090c0`, `Entity` `0x100090e4`, `ACTION_IDF` `0x10009110` |
| `.text` | ref **`0x7dbc`**, accepted/analysis **`0x7e16`** (+0x5a); `build_debug_vc6.py`: `.text 0x7e16 bytes on both sides` |
| `.rdata` | ref **`0xa16`**, accepted **`0x966`** (analysis **`0x986`** from the debug-directory shift) |
| `.data` | ref virtual **`0x1a3c`**, ours **`0x18d8`**; module globals/strings/tables all annotated and match (`datacmp` 286/0); remaining size is CRT/library data and string-literal pool placement |
| `.reloc` | ref **`0xa9e`**, ours **`0x920`** |
| toolchain | VS6 **SP3** (`C2` 12.00.8447, module objects `0x0b/8447` x5) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich **`LIB-DIFF`** (ref 8 entries / ours 7; 5 module `0x0b/8447` objects match; ref-only `0x0c1c7b` product 12 build 7291 x1; count diffs `0x10000` 49/48, `0xa1fe8` 48/40) |
| target row | `tools/recon/targets.json`: `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` |
| catalogue | **47 FUNCTION**, **111 LIBRARY**, **286 GLOBAL**, **8 STRING**, **3 VTABLE** markers; `ref_inventory --check-catalogue`: exit 0, no missing module body |
| structure audit | module range `0x10001000..0x10004c10`: only in-range unexplained span `0x10001b9d` size 3 = padding; no `code`/`unclassified`, `structure_only_strong: 0`, weak structure-only starts outside module code are jump-table/CRT tables (`0x10001ba0`, `0x10007958`); overall strong 0 |
| `blindspots` | 158 procedures, 158 annotated at start / 0 interior-only; `gap-unexplained: 1 (0 with non-padding bytes)` (CRT); blind 0 procedures / 0 bytes; Ghidra 137 / 137 same-start / 21 IDA-only / 0 Ghidra-only |

## Inventory and catalogue

`python tools\recon\ref_inventory.py --target ACTION_EDITOR` reports **158**
bodies: **47 module**, **111 library**, **0 unknown**; export `0x10001000`
(`?CreateEntity@@YAPAVEntity@@PAD@Z`). The module prefix is
`0x10001000..0x10004c10`; `0x10004c10` is `operator new`.

The module was split into **five code/data translation units**, matching the
reference Rich `0x0b/8447` count of 5:
- `ACTION_EDITOR.cpp` - export, entity methods, UI builders, action-file
  editing, `FormatAction`;
- `action_field.cpp` - `FindFieldOffset` (kept out of the main TU so `/Ob2`
  does not inline it, as in the reference);
- `action_idf.cpp` - `ACTION_IDF` (`items.idf` / `goods.idf` binary reader);
- `action_quest.cpp` - `ACTION_QUEST_FILE` (embedded `.ql` reader);
- `data.cpp` - all module initialized data in reference address order.

The 47 module bodies are catalogued with the surviving PDB folded names:
- `0x10001040/50/60/70` are the folded Entity stubs mapped to
  `?Init@Entity@@UAEKPAX@Z`, `?f5@Entity@@UAEKKKK@Z`,
  `?ProcessMessage@Entity@@UAEKPAUMESSAGE@@@Z`, and
  `?f4@Entity@@UAEKKK@Z` (ICF picks one public per folded address; the
  reference slots are `Init`, `f5` ret 0Ch, ret-4-zero group, ret-8-zero
  group);
- `0x10001080` is `??_GEntity@@UAEPAXI@Z` (folded with the facet-style
  destructor body), `0x100010a0` is `??_GACTION_EDITOR@@UAEPAXI@Z`,
  `0x100041d0` is `??_EACTION_IDF@@UAEPAXI@Z`.

### Function map (reference address, row, body)

| ref address | row | body / catalogue symbol |
|---|---:|---|
| 0x10001000 | 100.00 | `CreateEntity` - `?CreateEntity@@YAPAVEntity@@PAD@Z` (new 0x46E0, embedded quest ctor) |
| 0x10001040 | 100.00 | folded Entity `Init` stub `?Init@Entity@@UAEKPAX@Z` |
| 0x10001050 | 100.00 | folded Entity `f5` stub `?f5@Entity@@UAEKKKK@Z` |
| 0x10001060 | 100.00 | folded ret-4-zero Entity group `?ProcessMessage@Entity@@UAEKPAUMESSAGE@@@Z` |
| 0x10001070 | 100.00 | folded ret-8-zero Entity group `?f4@Entity@@UAEKKK@Z` |
| 0x10001080 | 100.00 | Entity scalar deleting destructor `??_GEntity@@UAEPAXI@Z` |
| 0x100010a0 | 100.00 | `ACTION_EDITOR` scalar deleting destructor `??_GACTION_EDITOR@@UAEPAXI@Z` |
| 0x100010e0 | 58.29 | `ACTION_EDITOR::Init` |
| 0x10001340 | 100.00 | `ACTION_EDITOR::Realize` |
| 0x10001350 | 100.00 | `ACTION_EDITOR::f5` (ESC -> event 0x391,3) |
| 0x10001390 | 75.92 | `ACTION_EDITOR::ProcessMessage` (0x38D/0x393/0x394/0x396/0x1F40) |
| 0x10001c20 | 100.00 | `ACTION_EDITOR::f4` |
| 0x10001c30 | 100.00 | `ACTION_EDITOR::BuildMenu` |
| 0x10001db0 | 99.55 | `ACTION_EDITOR::BuildActionList` |
| 0x10002060 | 100.00 | `ACTION_EDITOR::BuildEdit` |
| 0x10002160 | 77.47 | `ACTION_EDITOR::BuildActionContent` |
| 0x100023b0 | 64.86 | `ACTION_EDITOR::LoadActionRecord` |
| 0x100024c0 | 99.15 | `ACTION_EDITOR::BuildCommands` |
| 0x10002640 | 99.64 | `ACTION_EDITOR::BuildObjects` |
| 0x10002810 | 91.45 | `ACTION_EDITOR::FormatAction` |
| 0x10002b00 | 100.00 | `ACTION_EDITOR::BuildWizard` |
| 0x10002c70 | 100.00 | `ACTION_EDITOR::BuildStates` |
| 0x10002e10 | 99.28 | `ACTION_EDITOR::BuildItems` |
| 0x10002fd0 | 100.00 | `ACTION_EDITOR::BuildDialogs` |
| 0x100032d0 | 100.00 | `ACTION_EDITOR::BuildQuests` |
| 0x100034f0 | 93.06 | `ACTION_EDITOR::BuildDialogNodes` |
| 0x100037c0 | 91.27 | `ACTION_EDITOR::BuildDialogLinks` |
| 0x10003b40 | 99.28 | `ACTION_EDITOR::BuildGoods` |
| 0x10003d00 | 100.00 | `ACTION_EDITOR::SaveAction` |
| 0x10003e50 | 100.00 | `ACTION_EDITOR::DeleteActionRecord` |
| 0x10004030 | 100.00 | `ACTION_EDITOR::CreateEdit` |
| 0x10004110 | 100.00 | `ACTION_EDITOR::FindFieldOffset` (`switch` on format char) |
| 0x10004180 | 100.00 | `ACTION_IDF::ACTION_IDF` |
| 0x100041d0 | 100.00 | `ACTION_IDF` scalar deleting destructor |
| 0x10004250 | 100.00 | `ACTION_IDF::~ACTION_IDF` |
| 0x100042c0 | 94.44 | `ACTION_IDF::Open` |
| 0x10004390 | 100.00 | `ACTION_IDF::Close` |
| 0x100043f0 | 100.00 | `ACTION_IDF::LoadIndex` |
| 0x100044c0 | 100.00 | `ACTION_IDF::LoadRecord` |
| 0x100046a0 | 100.00 | `ACTION_IDF::GetField` |
| 0x10004710 | 59.09 | `ACTION_QUEST_FILE::ACTION_QUEST_FILE` |
| 0x10004770 | 100.00 | `ACTION_QUEST_FILE::~ACTION_QUEST_FILE` |
| 0x100047a0 | 100.00 | `ACTION_QUEST_FILE::SetDirectory` |
| 0x100047e0 | 100.00 | `ACTION_QUEST_FILE::Open` |
| 0x10004890 | 90.18 | `ACTION_QUEST_FILE::LoadRecord` |
| 0x10004a90 | 80.29 | `ACTION_QUEST_FILE::ReadHeader` |
| 0x10004b50 | 89.04 | `ACTION_QUEST_FILE::GetRecordName` |

## Source and data layout

- `ACTION_EDITOR` (0x46E0 bytes) starts with `Entity`'s vptr at `+0x00`,
  `m_04` `+0x04`, `m_0C` `+0x0C`, VAPI `m_api` `+0x84`, event interface
  `m_extra` `+0x88`, embedded `ACTION_QUEST_FILE` at `+0x08C..+0x4BF`
  (0x434 bytes), handles `m_hmenu/m_actionList/m_nameEdit/m_contentList/
  m_rightList/m_wizardEdit` at `+0x4C0..+0x4D4`, name `m_name[0x104]` at
  `+0x4D8`, four `RECT_F` `+0x5DC/+0x5EC/+0x5FC/+0x60C`, font/line metrics
  `+0x61C/+0x620`, `m_624/m_628/m_mode` `+0x624..+0x62C`, command buffer
  `m_buffer[0x4094]` at `+0x638`, `m_46CC/m_46CE`, `m_used` at `+0x46D0`,
  `m_building` at `+0x46D4`, `m_selectedType` at `+0x46D8`, `m_fieldIndex`
  at `+0x46DC`.
- `ACTION_QUEST_FILE` (0x434 bytes): header dwords `+0x00..+0x08`, record
  `ACTION_QUEST_RECORD` `+0x00C..+0x117` (0x10C bytes: `unk_00`, `size`,
  `data`, `name[0x100]`), current index `+0x118`, `dir/file/path[0x104]`
  at `+0x11C/+0x220/+0x324`, `opened` `+0x428`, `data` `+0x42C`,
  `dataSize` `+0x430`.
- `ACTION_IDF` (0x222C0 bytes): same binary IDF layout as the sibling
  `CHARACTER_IDF` (`recordCount` +0x08, `fieldCount` +0x10, 32 x 0x84-byte
  fields at +0x14, 32-entry cache at +0x1120, file handle +0x221A0,
  filename +0x221AC, offset/key arrays +0x222B0/+0x222B4, last field index
  +0x222BC).
- `data.cpp` contains 26-entry `g_types` (`{name, format}`) at
  `0x1000a068`, 26-entry `g_resources` (`{dir, filter}`) at `0x1000a138`,
  `g_commands[13]` at `0x1000a030`, `g_menuStrings[4]` at `0x1000a5a0`,
  and every module string/global at its reference address (all annotated as
  GLOBAL; 286 datacmp variables). The eight inline-copied suffix constants
  (`.act`/`.ql`/`.dlg` at 0x1000a5f8/70c/72c/92c/97c/9d8/aa60/aa7c) are
  annotated as STRING markers; `g_widget` (0x1000b3a4) and `g_fileName[260]`
  (0x1000b3a8) are GLOBAL.
- Event protocol: `0x385` flags, `0x387` rect, `0x388` title,
  `0x38A` `m_04/m_api`, `0x38B` item text, `0x38C` edit flags; list edits
  send `0x393` (length + text at +0x10/+0x14), list selections `0x38D`
  (index at +0x10, length/text at +0x18/+0x1C), `0x394` rebuild content,
  `0x396` delete record, `0x1F40` location block. The action buffer holds
  command byte, then object type bytes followed by fields (`a`=76 bytes,
  `l`=4, `s`=length dword + bytes).

## Residues (compiler/layout tie-breaks and source-shape residues)

All 17 open rows have every reference statement, call, branch, field offset,
event and handler. The differences are instruction scheduling, register/stack
slot coloring, or VC6 block layout/jump-target displacement. The low rows
were checked against the reference asm and pseudo side by side; no handler or
statement is missing.

1. **`ACTION_EDITOR::Init` 58.29** (599 vs 602 bytes, same 175-ish
   instruction body): register roles are permuted (`this` in `ebp` vs ref
   `ebx`, shared `-1` in `esi` vs ref `ebp`, zero constant in `ebx`); same
   VAPI calls, field stores, rect constants, ordering and branch targets.
   The allocator choice changes all this-relative operands and branch
   displacements.
2. **`ACTION_EDITOR::ProcessMessage` 75.92** (2316 vs 2061 bytes): all five
   message types (`0x38D`, `0x393`, `0x394`, `0x396`, `0x1F40`), all 26
   type handlers, mode 0..6 switch, menu/list/edit handling and events are
   present; the reference shares common post-append tails across cases
   (notably `0x393` mode 4 -> `0x1F40` tail at `0x10001b5b`, and mode 4/6
   layout around `0x10001534`) while our compiler emits the duplicated
   tails in each arm and different branch-target displacements. Body is
   logically identical; second pass candidate is explicit shared-tail
   source/layout shaping.
3. **`ACTION_EDITOR::BuildActionContent` 77.47** (587 vs 591 bytes): same
   calls/events/reads, but `next/remaining` stay in registers and the stack
   frame is 0x118 vs reference 0x11c (missing spilled rest slot / early
   `ebp` prologue save), shifting local stack operands and branch
   displacements.
4. **`ACTION_EDITOR::LoadActionRecord` 64.86** (282 vs 266 bytes): same
   open/append/ReadFile/GetFileSize/retain-record logic; compiler rotates
   the record loop and defers `ebx`/`ebp` save into the valid-file branch
   (`ebp`/`ebx` prologue layout differs), plus loop block layout/branch
   displacements.
5. **`ACTION_EDITOR::FormatAction` 91.45** (733 vs 744 bytes): all format
   handlers (`a`, `l`, `s`, nested object, command/type labels) and the
   `m_used > 7` string guard match; residual is stack-slot ordering for the
   12-byte `ACTION_AREA_INFO`/`buf` locals and scheduler/branch layout.
6. **`ACTION_EDITOR::BuildDialogNodes` 93.06** (699 vs 706 bytes) and
   **`BuildDialogLinks` 91.27** (870 vs 892 bytes): same FindFieldOffset
   offsets, file paths, 0x108/0x894 record reads, `strcmp` link filter and
   events; residual is local-array stack layout and branch displacement
   (mode store and rect/title scheduling).
7. **`ACTION_EDITOR::BuildActionList` 99.55** (682 B same), **`BuildCommands`
   99.15** (370 B same), **`BuildObjects` 99.64** (440 vs 450),
   **`BuildItems` 99.28** (447 B same), **`BuildGoods` 99.28** (447 B same):
   one/two scheduler, rect-argument copy or local-register tie-break
   instructions; no missing call/offset.
8. **`ACTION_IDF::Open` 94.44** (201 vs 198 bytes): two `return 0` blocks
   (`!m_hFile` / `ReadFile` failure) are laid out as inline epilogues vs the
   reference shared `xor eax,eax` epilogue; three instructions differ.
9. **`ACTION_QUEST_FILE::ACTION_QUEST_FILE` 59.09** (81 B same): exact
   same instruction multiset and 22-instruction size; compiler orders the
   zero stores (header/scalar) around the three `rep stosd` blocks in the
   source order variation we used; no missing init.
10. **`ACTION_QUEST_FILE::LoadRecord` 90.18** (510 B same): same logic;
    register/argument stack slot for `header`/`record` and branch
    displacement differences; `aSS` global path format strings used.
11. **`ACTION_QUEST_FILE::ReadHeader` 80.29** (186 vs 177 bytes) and
    **`GetRecordName` 89.04** (203 vs 191 bytes): same checks/open/read/close
    and `aSS_1` path; our early returns duplicate epilogue blocks where the
    reference merges some failure returns, and stack/register ordering
    differs.

## Audit notes

- Module code range `0x10001000..0x10004c10`: no `code` or `unclassified`
  span in range, no strong structure-only start; the only in-range span is
  `0x10001b9d` (3 bytes, padding between `ProcessMessage` and its jump
  table). The weak structure-only starts `0x10001ba0` (inside the reference
  jump tables) and `0x10007958` (CRT) are not module functions.
- `ref_inventory --check-catalogue` exit 0; all 47 module bodies are marked;
  all 111 library bodies are marked as LIBRARY for the full report.
- `.data`/`.rdata` module values are all verified by name (`datacmp` 286/0);
  physical ordering differs from the reference string-literal pool because
  the eight inline suffix constants are emitted as literal strings by the
  code TUs while the remaining module data is in `data.cpp`; the accepted
  `.data`/`.text` sizes reflect this plus the CRT closure (`LIB-DIFF`).
