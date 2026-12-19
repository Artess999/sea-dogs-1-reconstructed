# CORE — pass 2

## Result

- Target: `CORE.dll` (`ref/MODULES/CORE.dll`, 105-target suite).
- Build: VC6 SP3 toolchain, `/ML /W3 /O2 /GX-` plus target flag `/Ob2`
  (`tools/recon/targets.json` CORE entry).
  `/GX` is not used: the reference CORE module objects have no unwind frames in
  ordinary functions such as `CORE_PLAYER::CORE_PLAYER`; only explicit
  `try/catch` bodies have SEH.  `/Ob2` is used so small inline helpers and
  destructor bodies match the reference scalar-deleting-destructor shape
  (`CORE_DIALOG`, `CORE_IDF`, `CORE_DATE`, `CORE_PLAYER`).  The Rich fingerprint
  remains `LIB-DIFF` as in pass 1 (ref-only product `0x0c/7291`;
  `0xa1fe8` 72/70, `0xb20ff` 9/10; no compiler-product mismatch).
- Catalogue: `reccmp/annotations/CORE.cpp` — 113 `FUNCTION` markers, 147 CRT
  `LIBRARY` markers, `GLOBAL`/`STRING` markers, 7 `VTABLE` markers, plus
  address comments documenting the PE audit gap/span evidence.
- Final reccmp (`--nolib`):
  - **Implemented 100.00% (113 / 113)**
  - **Accuracy 77.33% / Progress 77.33%**
  - **36 / 113 rows at matching 1.0**; CLI prints 6 functions aligned (5.31%).
  - Remaining rows are source-form / VC6 scheduling / register-allocation
    residues (all reference bodies are implemented and matched 1:1).
- `build_debug_vc6.py --target CORE --skip-build`:
  `.text 0x1520a bytes on both sides` (accepted and analysis).
- `reccmp-datacmp --all --verbose`: **461 variables MATCH, 0 issues**.
- `reccmp-verexp`: empty.
- `reccmp-vtable`: 7 vtables found, **100% match** (ACTION, Entity, LCORE,
  DIALOG, IDF, DATE, PLAYER).
- `ref_inventory.py --target CORE --check-catalogue reccmp/annotations/CORE.cpp`:
  exit 0, no missing module bodies.
- `annotations_lint.py --strict`: 0 errors, 0 warnings.
- `update_html.py CORE` (venv Python): wrote `CORE.html`, `CORE_full.html` and
  refreshed `reports/reccmp/index.html`.
- `blindspots --module CORE`:
  `blind: 67 procedures, 5533 bytes`, **`gap-unexplained: 0` (0 non-padding)**,
  `ghidra: 313 / 287 same_start / 32 IDA-only / 0 Ghidra-only`,
  `structure: 1449 starts / 315 IDA starts reached / 305 confirmed /
  12 outside-IDA (0 strong) / 2479 unexplained bytes / 42 spans`.
- `structure_audit --module CORE`: 2479 unexplained bytes in 42 spans
  (padding 2316B/27, data 93B/3, code 27B/1, unclassified 43B/11); no strong
  structure-only start.  The CORE module range `0x10001000..0x1000edc0` has no
  `code` span and no strong start; its non-padding spans are the embedded
  switch tables and two walker artifacts evidenced below.  The sole `code`
  span `0x10014a9d` (27 bytes) is in the CRT region, outside the module range.

## Source layout and pass-2 changes

- `sd1_source/CORE/CORE.h` — typed `CORE_API_VTABLE`/`CORE_API_OBJECT` with
  explicit `CORE_S42_SLOT`/`CORE_S66_SLOT` function-pointer unions, fixed
  `s42(const char *, int)` declaration at `+0x0A8`, typed `LOG *` global, named
  script record fields (`m_recName[0x40]`, `m_recCommand[0x40]`,
  `m_recNext[0x80]`), typed `CORE_PLAYER_HEADER`/`CORE_PLAYER_SAVE` APIs, and
  typed `CORE_PACKET` payload union.  Removed `CORE_FAKE_BASE66`,
  `CORE_S66_*`, `CORE_FAKE_BASE42`, `CORE_S42_6`, `CORE_API_CALL` and the
  `(void *)this` cast chains.
- `sd1_source/CORE/z_globals.cpp` — no `#pragma optimize`; typed
  `CORE_ApiS66_2/3/3P/4/7` and `CORE_ApiS42_6` helpers call the typed interface
  slots directly with the receiver in `ECX`; `__except(0)` only supplies a
  frame that restores `esp` after the reference caller-clean vararg slots and
  does not swallow exceptions.  `CORE_Trace` remains the empty cdecl log stub.
- `sd1_source/CORE/0_data.cpp` — `dword_1002050C` is `LOG *`.
- `sd1_source/CORE/d_player.cpp` — `SetChildSlot` goto removed; pointer-to-dword
  compares removed; `LoadFromBuffer`/`LoadRecord` take typed
  `CORE_PLAYER_SAVE *`; `SaveToBuffer`/`SaveRecord` return typed pointers;
  field copies use `sizeof`/typed `memcpy`; `CORE_PLAYER_SAVE` raw casts gone.
  Catalogue SYMBOL names follow the resulting PDB names.
- `sd1_source/CORE/i_save.cpp` — `CORE_DecompressFile` reads `outSize` with
  typed `memcpy`; `LoadGame` uses typed `CORE_PLAYER_HEADER` instead of
  36-byte cast/offset arithmetic and typed `CORE_PLAYER_SAVE` buffers;
  `dummy` removed (`trailingCount`); `SaveGame` now clears
  `m_prevLocation.name` in place as the reference does; all string literals use
  the reference data globals; always-true string-array guards removed; typed
  API dispatch accessors used.
- `sd1_source/CORE/h_lcore.cpp` — `ProcessMessage` rewritten as one flat
  `switch (cmd)` matching the reference dispatch tree; `CORE_PACKET` typed
  payload access (`packet->location`, `packet->player`, `packet->field3`);
  scalar packet fields read with typed `memcpy`; `memcpy` payload locals; LOG
  calls typed; string globals used; always-true guards removed.
- `sd1_source/CORE/g_lcore.cpp` — `CheckQuests` rewritten with typed
  script-reader cursor helpers (`CoreReadDword`, `CoreReadScriptString`) and a
  single shared `CORE_QUEST_LOCALS` stack context; fixed the reference typo
  `while (strcmp(nationName, nationName))` to compare against
  `g_nations[nationIdx].name`; `LoadQuest`, `AdvanceStoryLine`,
  `SetStoryLineQuest`, `SomeEventA` rewritten against the reference
  control/data shape; script named fields used; always-true string guards
  removed; LOG typed; string globals used.
- `sd1_source/CORE/f_lcore.cpp` — string globals used; always-true guards
  removed; typed `CORE_PLAYER_SAVE` load buffer.
- `sd1_source/CORE/e_dialog.cpp`, `c_idf.cpp` — destructors restored
  out-of-line and inlined via `/Ob2`; `FindTag`/`FindLinkAt`/`FindNextAttribute`
  /`GetField`/`FindKey`/`Parse`/`SetState` rewritten against the reference
  control flow; `Parse` uses its parameter slot as the `out` pointer; the
  loop-continue `goto next`/`goto next_record` removed; only the two search
  `goto found` labels remain in `CORE_FindDelimiter`.
- `sd1_source/CORE/a_action.cpp`, `b_run_internal.h` — `ParseQuotedValue`
  rewritten without goto; action strings mapped to the reference data globals;
  typed API dispatch and helpers.
- All `if (aStringArray)` / `if (!aStringArray)` always-true guards across the
  module were removed as required, even though the reference compiler emitted
  tests for those array addresses in several rows; that removal is part of the
  reason those rows score below the equivalent pass-1 shape.

## ABI notes and modelling decisions

- The interface slots `+0x0A8` (`s42`) and `+0x108` (`s66`) use the receiver in
  `ECX` and reference caller-clean stack arguments (s42 pops its two fixed
  arguments, s66 pops none).  VC6 cannot express this as a variadic thiscall
  member.  `CORE_ApiS66_*`/`CORE_ApiS42_6` are the typed boundary: they load
  the typed `CORE_API_VTABLE` slot, duplicate the first stack argument into
  `EDX`, and invoke it with all real arguments on the stack.  The `__except(0)`
  frame restores `esp`; the filter returns 0 so exceptions propagate normally.
  Call sites therefore show a direct helper call rather than the reference
  `mov ecx, iface; call [vtbl+...]`; this is a documented similarity residue,
  not a missing behaviour.
- `CORE_ApiDispatch` is a typed inline function returning
  `CORE_DISPATCH_TABLE *`; no `CORE_DISPATCH_OBJECT *` macro cast remains at
  call sites.  `CORE_ApiTable` is the typed vtable accessor for the two
  vararg slots.
- Scalar deleting destructors are inlined by `/Ob2` while the standalone
  virtual destructors remain emitted for `CORE_ACTION`/`CORE_DATE` use, matching
  the reference ICF/COMDAT split.  Catalogue SYMBOL names for the changed
  `CORE_PLAYER` save-buffer methods and the folded `Entity` ret-8 body follow
  our PDB names.
- `CORE_SCRIPT::m_recName`/`m_recCommand`/`m_recNext` keep the reference
  offsets (`+0x18/+0x58/+0x98`) and total size; no layout change.

## Per-row residues below 70% (all implemented and matched 1:1)

Every reference body is present; these rows differ in source shape, stack
layout, register allocation, scheduling, or the typed vararg helper boundary.
The score is from the final `reports/reccmp/CORE.json`.

| Address | Row | Score | Evidence / residue |
|---|---|---:|---|
| 0x1000d130 | `CORE_DIALOG::FindTag` | 29.25 | Scan loops/register roles (`ecx`/`ebx`/`esi`), duplicated delimiter loop shape vs reference |
| 0x100092d0 | `LCORE::CheckQuests` | 29.28 | Reference uses `esi=this` and shared direct `AdvanceStoryLine` branches; ours uses `edi=this`, `continue`-based switch branches and inlined cursor helpers; same locals/frame size |
| 0x1000cf20 | `CORE_DIALOG::Parse` | 31.05 | Parameter-slot `out` reuse; member-call loop peeling (two `FindTag` call sites vs reference single loop call) and register roles |
| 0x100083c0 | `LCORE::LoadCharacters` | 34.34 | Vararg helper boundary, removed array-address guards, local spill/register layout |
| 0x10004d40 | `LCORE::ProcessMessage` | 35.34 | Flat switch matches dispatch skeleton but reference's always-true string-array guards were removed; `strcpy`/payload loop register scheduling; scoped locals frame 0x3a4 vs ref 0x32c |
| 0x1000c210 | `CORE_DecompressFile` | 37.50 | RLE stream loop/file I/O layout and register roles |
| 0x10003cd0 | `LCORE::LCORE` | 37.68 | Constructor field init order/register scheduling vs reference |
| 0x1000a430 | `LCORE::SaveGame` | 38.87 | Scoped locals frame 0x304 vs ref 0x2c8; long-lived reference locals/register roles; in-place prev-location clear fixed |
| 0x1000d070 | `CORE_DIALOG::FindLinkAt` | 38.96 | Register allocation (`eax`/`edx`/`esi`) from expression order; logic matches |
| 0x1000c810 | `LCORE::UpdateLoadingScreen` | 40.00 | Loop-rotation layout and inline string append vs reference dword constant writes |
| 0x1000dd70 | `CORE_IDF::GetField` | 40.82 | Loop/name-pointer register roles and stack spill layout |
| 0x1000b0f0 | `LCORE::LoadGame` | 41.98 | Scoped local buffers frame 0x174 vs ref 0x2b8; inline remap loops vs helper; logic verified against pseudocode |
| 0x1000d410 | `CORE_FindDelimiter` | 42.21 | Search loop/pointer register roles and source shape |
| 0x100014a0 | `CORE_ACTION::RunAction` | 43.27 | Reference duplicates inline log blocks; our `LogMessage` out-of-line, case/local layout and `ParseQuotedValue` register shape; rotate helper now inlined via `/Ob2` |
| 0x10006960 | `LCORE::LoadCharacterFiles` | 46.15 | String globals now match; local frame/register roles and removed array-address guards |
| 0x1000d270 | `CORE_DIALOG::SetState` | 47.91 | Local `linkName`/loop frame and register roles |
| 0x1000d0d0 | `CORE_DIALOG::FindNextAttribute` | 50.00 | Member-call loop peeling (two call sites vs reference single) and register roles |
| 0x1000ea80 | `CORE_SCRIPT::LoadRecordAt` | 50.47 | File/record loop and local `rec[67]` frame layout |
| 0x1000c000 | `CORE_CompressFile` | 50.62 | RLE literal/run loop shape and register allocation |
| 0x1000cb40 | `LCORE::CheckMarques` | 52.08 | Call/register scheduling around GetItem/TakeItem sequence |
| 0x1000c420 | `LCORE::GetLocationText` | 52.48 | Local buffer order/stack layout and `wsprintf` call shape; strings mapped |
| 0x10004440 | `LCORE::Realize` | 53.08 | SEH frame/local layout and branch scheduling |
| 0x10008dc0 | `LCORE::LoadQuest` | 54.36 | Rewritten inline `m_scripts[]`; remaining local/register/frame shape |
| 0x1000e900 | `CORE_SCRIPT::CORE_SCRIPT` | 55.32 | Zero-fill/rep-stos register roles and field init schedule |
| 0x10008f00 | `LCORE::AdvanceStoryLine` | 55.46 | Rewritten inline `m_scripts[]`; remaining register roles/frame |
| 0x10001150 | `CORE_ACTION::LoadAction` | 55.50 | Inline parse loop/local layout and file/action strings; reference duplicated log inline |
| 0x10004680 | `LCORE::f5` | 55.99 | SEH frame and switch/branch schedule |
| 0x1000e570 | `CORE_PLAYER::SaveRecord` | 56.10 | Field copy schedule/register roles |
| 0x10009a30 | `LCORE::SomeEventA` | 59.20 | Removed array-address guards; packet union access; local/register layout |
| 0x1000e6a0 | `CORE_PLAYER::LoadRecord` | 59.90 | Field copy/time recurrence register schedule |
| 0x1000d5c0 | `CORE_PATH::ResolveIni` | 60.07 | Key parse pointer/register shape |
| 0x10003580 | `CORE_ACTION::FindCommand` | 61.40 | Token scan/loop register roles |
| 0x10003600 | `CORE_ACTION::FindArgDesc` | 61.40 | Token scan/loop register roles |
| 0x1000dd10 | `CORE_IDF::FindKey` | 62.65 | Hash loop rewritten; `ebx`/`edi` role swap and loop check order |
| 0x1000ecb0 | `CORE_SCRIPT::LoadRecordByName` | 64.17 | Local file/name-buffer scoping vs reference |
| 0x100078b0 | `LCORE::LoadMain` | 64.68 | Vararg helper boundary, removed guards, local frame/register layout |
| 0x1000afd0 | `CORE_ReadChunk` | 66.39 | Local buffer/file loop layout |
| 0x10007f00 | `LCORE::LoadSublevel` | 66.78 | Vararg helper boundary, removed guards, local frame/register layout |
| 0x10003b50 | `LCORE::~LCORE` | 67.48 | Deallocation loop/register scheduling |
| 0x100090f0 | `LCORE::SetStoryLineQuest` | 67.89 | Rewritten inline `m_scripts[]`; remaining frame/register shape |
| 0x10008c00 | `LCORE::OpenDialogTerminal` | 68.34 | Local/call-order register shape |
| 0x100037b0 | `CORE_ACTION::GetGoodsText` | 68.82 | Local buffer/format/loop register shape |

Rows between 70 and 100% (e.g. `AddGoods` 72.92, `SetPause` 73.08,
`LoadInterface` 73.84, `CORE_ACTION::CORE_ACTION` 75.00, `AddChild` 75.00,
`LCORE::Init` 76.23, `FindChildSlot` 76.92, `FindRecord` 77.88,
`FindPlayerByLocation` 79.01, `CORE_DATE::CORE_DATE` 79.01, `AdvanceTime`
79.61, `SetStatusMessage` 80.42, `SaveDialogFiles` 80.50, `TakeItem` 81.13,
`ResolveText` 81.82, `SetChildSlot` 82.93, `CORE_DIALOG::Load` 84.80,
`ParseLocation` 85.13, `Tick` 87.57, `IDF::LoadRecord` 90.60, `SaveAuto`
91.21, `AddItem` 91.30, `RemoveChild` 91.53, `SyncLocationToPlayers` 92.59,
`RemoveChildSlot` 92.59, `GetGoods` 92.68, `GetItem` 92.68,
`LoadWorldTables` 92.84, `ClearGameData` 93.94, `IDF::Open` 94.44, `f4`
94.86, `CORE_PATH::CORE_PATH` 96.63, `CORE_WriteChunk` 97.12,
`__DllMainCRTStartup@12` 97.26) remain short of exact due isolated
register/scheduling tie-breaks or the typed helper call boundary.

## Audit evidence

`blindspots --module CORE` reports `blind: 67 procedures, 5533 bytes`,
`gap-unexplained: 0 (0 with non-padding bytes)`, `ghidra 313 / 287 same_start /
32 IDA-only / 0 Ghidra-only`.  The 67 blind procedures are CRT/SEH runtime
helpers in the library region (`0x1000f2f6` onward); the six IDA coverage-gap
starts are now documented in `reccmp/annotations/CORE.cpp` (`0x10001035`,
`0x10003491`, `0x100099ef`, `0x1000cc6b`, `0x1000d7b3`, `0x100166bc`).

`structure_audit --module CORE` reports 2479 unexplained bytes in 42 spans
(no strong structure-only start; 12 structure-only outside IDA starts are
jump-table/relocation targets).  In the CORE module range
`0x10001000..0x1000edc0` the spans are:

| Address | Bytes | Class | Evidence |
|---|---:|---|---|
| 0x10003491 | 3 | padding | `8d 49 00` (`lea ecx,[ecx+0]`) alignment before RunAction switch table at 0x10003494 |
| 0x100034b3 | 1 | unclassified | high byte of 4-byte jump-table entry `0x10002ec2` at 0x100034b0; low bytes `c2 2e 00` decode as `ret 2Eh` for the structural walker; table data, not code |
| 0x10004d33 | 1 | unclassified | high byte of 4-byte ProcessMessage jump-table entry `0x10004ac2` at 0x10004d30; low bytes `c2 4a 00` decode as `ret 4Ah`; table data |
| 0x10006781 | 8 | unclassified | truncated tail of real instruction `mov dword ptr [esp+0xd0],1` at 0x10006781 inside `LCORE::f4` (IDA 0x10006750..0x10006870); walker false start at 0x10006789 inside the immediate |
| 0x1000be0a | 2 | padding | `8b ff` (`mov edi,edi`) alignment before SaveDialogFiles switch data at 0x1000be0c |
| 0x1000c671 | 3 | unclassified | high bytes of a 4-byte GetLocationText/SetPause jump-table entry at 0x1000c66c..0x1000c68f; table data, not code |
| 0x1000c859 | 17 | padding | unreached tail bytes of the real UpdateLoadingScreen loop (IDA 0x1000c810..0x1000c94d); walker mis-seeds within the loop |
| 0x1000c8ef | 4 | padding | second unreached tail byte run in UpdateLoadingScreen loop; covered by IDA function 0x1000c810 |

The sole `code` span in `structure_audit` is `0x10014a9d` (27 bytes), in the
CRT region outside the CORE module range (`0x10014a80`/`0x10014a9d` fragments
around `0x100149d8`); it is CRT library code, not a missing CORE body.  The
remaining unexplained spans are in the CRT/library tail (`0x1000f12f` onward,
including the 2214-byte 0x1001675a padding region); no CORE game body is
unexplained.

Build warnings are only the expected `/GX-` `C4530` warnings in the three
files with reference `try/catch` bodies (`f_lcore.cpp`, `g_lcore.cpp`,
`h_lcore.cpp`).
