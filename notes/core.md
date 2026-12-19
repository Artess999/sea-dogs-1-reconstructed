# CORE — first pass

## Result

- Target: `CORE.dll` (`ref/MODULES/CORE.dll`, 105-target suite).
- Build: VC6 SP3 toolchain, `/ML /W3 /O2 /GX-`.
  (`/GX` was tried and reverted: the reference CORE module objects carry no
  unwind frames in ordinary functions such as `CORE_PLAYER::CORE_PLAYER`; only
  the explicit `try/catch` bodies have SEH.  Reverting `cflags` restored the
  reference frame shape and raised Accuracy from about 70.5 to 71.9 before the
  later fixes.)
- Catalogue: `reccmp/annotations/CORE.cpp` (113 `FUNCTION` markers, 147 CRT
  `LIBRARY` markers, `GLOBAL` markers and 7 `VTABLE` markers).
- Final reccmp (`--nolib`):
  - **Implemented 100.00% (113 / 113)**
  - **Accuracy 74.96% / Progress 74.96%**
  - 34 rows are instruction-identical; remaining rows are VC6 register
    allocation / scheduling / stack-layout or source-idiom residues.
- `build_debug_vc6.py --target CORE --skip-build`:
  `.text 0x1472a bytes on both sides` (accepted and analysis).
- `reccmp-vtable`: 7 vtables found, **100% match** (ACTION, Entity, LCORE,
  DIALOG, IDF, DATE, PLAYER).
- `reccmp-verexp`: empty.
- `reccmp-datacmp --all`: **461 variables MATCH, 0 issues**.
- `ref_inventory --check-catalogue`: no missing module bodies (inventory still
  classifies 119 IDA-unknown bodies because of the export/call-graph gap).
- `blindspots --module CORE`: `blind: 67 procedures, 5533 bytes`,
  `gap-unexplained: 6 (2 with non-padding bytes)`, `12 outside-IDA (0 strong)`.
  The blind procedures are the CORE CRT/SEH runtime region (`0x1000f2f6`..).
  `structure_audit --module CORE`: 2479 unexplained bytes / 42 spans; in the
  module range the remaining non-padding spans are jump-table/dispatch data
  (for example `0x100034b3`, `0x10004d33`, `0x10006781`) and audit-walk
  artifacts for switch-table tails; 0 strong structure-only start.  These are
  recorded as audit residues below.

## Source layout

- `sd1_source/CORE/CORE.h` — interfaces, fake API classes for the two
  variable-argument vtable slots, `CORE_API_CALL` stack-cleanup thunks, data
  structures and LCORE/DIALOG/IDF/PLAYER/SCRIPT/DATE/ACTION layouts.
- `sd1_source/CORE/CORE_data.h`, `0_data.cpp` — all module strings/tables,
  `.rdata` exception-name strings, BSS globals, and the contiguous save
  buffers (`g_flagBlock[5]`, `CORE_NATION_TABLE`, etc.).
- `sd1_source/CORE/a_action.cpp` — `CORE_ACTION` action script interpreter.
- `sd1_source/CORE/c_idf.cpp` — `CORE_PATH`, `CORE_FindDelimiter`, `CORE_IDF`,
  `CORE_DATE`.
- `sd1_source/CORE/d_player.cpp` — `CORE_PLAYER`, `CORE_SCRIPT` record reader.
- `sd1_source/CORE/e_dialog.cpp` — `CORE_DIALOG` XML-like tag state machine.
- `sd1_source/CORE/f_lcore.cpp` — LCORE ctor/dtor/factory/Init/Tick/
  status-message/Realize/ProcessMessage/loading helpers.
- `sd1_source/CORE/g_lcore.cpp` — LoadInterface/Main/Sublevel/Characters,
  dialog terminal, quest/storyline and quest checking.
- `sd1_source/CORE/h_lcore.cpp` — `LCORE::ProcessMessage` packet dispatcher.
- `sd1_source/CORE/i_save.cpp` — save/restore, chunk/compression helpers,
  location text, pause, loading screen, autosave.
- `sd1_source/CORE/z_globals.cpp` — global objects, empty logging stub
  (`CORE_Trace`, matching the reference `ret` log stub at `0x1000d4d0`) and
  `CORE_API_CALL` thunks.

## What was implemented/fixed in this pass

- All module bodies were implemented and compiled, including the LCORE loader
  bodies (`LoadInterface`, `LoadMain`, `LoadSublevel`, `LoadCharacters`,
  `OpenDialogTerminal`, `LoadQuest`, story-line/quest checks) and all save/load
  bodies (`RestoreGameState`, `SaveGame`, `LoadGame`, dialog/quest save/load,
  compression, pause, loading screen, `SaveAuto`).
- SEH bodies were given the reference try/catch logger shape and the
  exception-name strings (`LCORE::Init(void* _API)`, `LCORE::Execute(...)`,
  `LCORE::ProcessMessage(...)`, etc.).  The `/GX-` build reproduces the
  reference's SEH funclets without unwind frames in non-SEH functions.
- Logical corrections made while comparing against the reference assembly:
  - `LCORE::LoadGame`: `CORE_ACTION::SetData` receives `m_audio` (offset
    `0x90`), and `CORE_ENV::flags` is restored from the loaded player's block
    flags; `LoadCharacterFiles` copies the selected player's location into
    `m_prevLocation` (type cleared) and initializes reputation from the block
    flags.
  - `LCORE::SyncLocationToPlayers`: children loop starts at index 1 (seven
    children), matching the reference `v13 + 76`..`v13 + 82` walk.
  - `LCORE::LoadCharacters`: clears `m_flag964` before the town-record branch.
  - `LCORE::ProcessMessage`: case 3018 returns `m_slots[0].iface`; case 3007
    reads the second dword at `data + len` (not `+ len + 4`); environment flag
    checks read `CORE_ENV::unk_000[20]`.
  - `LCORE::SomeEventA`: the camera-follow event and slot-name clear use slot
    0 (`m_slots[0]`), while `s63` uses the active mode slot.
  - `LCORE::OpenDialogTerminal`: the failing branch uses the API cmd slot
    (`0x0B4`, `table->cmd`), matching the reference `+0B4h` call.
  - `LCORE::CheckMarques` preserves the reference's implicit last-call return
    in the void method; the missing log calls in CheckQuests/AdvanceStoryLine/
    SetStoryLineQuest were added through `CORE_Trace`.
  - `LCORE::LoadQuest` frees the failed script buffer before `delete`.
  - `CORE_PLAYER::GetGoods/AddGoods/GetItem/AddItem/TakeItem` now enforce the
    reference signed `< 0 || >= 0x80` index guard and use the reference loop
    shape; `TakeItem`/`AddItem` use the in-place value update.
  - `CORE_PLAYER::LoadRecord` uses the reference float time-accumulator
    recurrence (`float * 1.92f`) instead of the IDA-displayed `__int64`/double
    artifact.
  - `CORE_PATH::ResolveText` uses the reference `aS_20` (`"#%s#"`); `CORE_PATH`
    construction copies the two-byte backslash string, and `CORE_PATH` now has
    the empty destructor that ICF folds with the log stub.
  - `CORE_IDF::Open` uses the reference early-return shape; `LoadRecord` uses
    the reference cache-loop shape; `FindRecord`/`FindKey`/`GetField` were
    reshaped to the reference loops (without raw-offset pointer arithmetic).
  - `CORE_DIALOG::Load` no longer initializes the output-only read count;
    `CORE_SCRIPT::LoadRecordAt`/`LoadRecordByName` drop output-only
    initializers and match the reference buffer-capacity allocation path.
  - `CORE_ACTION::LogMessage` remains out-of-line (the reference RunAction
    duplicates the logging body at call sites, which is a source-macro residue;
    an attempted inline-header version raised RunAction but removed the
    standalone row and regressed Realize, so it was reverted).
  - `SaveGame` zero-pads player/script name buffers in place, matching the
    reference `memset` of the trailing bytes; `SaveDialogFiles` and the
    serialization routines retain their reference call order.

## ABI notes and modelling decisions

- `CORE_API::s66` (vtable `+0x108`) is a variable-argument API call with
  `ecx = iface`, all arguments on the stack and caller cleanup; the reference
  callee pops no arguments.  `CORE_API::s42` (vtable `+0xA8`) pops its two
  fixed arguments (`ret 8`) and is caller-cleaned for the extra varargs.
  VC6 cannot declare a `thiscall` variadic member with this ABI, and modelling
  it as a variadic member pushes `this` as a stack argument.  The source uses
  fake fixed-argument virtual classes for the correct pre-call register/stack
  shape plus non-virtual `CORE_API_CALL` thunks (`z_globals.cpp`, compiled
  with `#pragma optimize("", off)`) that call the real virtual slot and restore
  the stack with `mov esp,ebp; pop ebp; ret`; this prevents the residual
  caller stack arguments from corrupting the calling function's epilogue.
  Call sites therefore show a direct `call CORE_API_CALL::...` instead of the
  reference `call [vtbl+...]`, which is part of the similarity residue.
- `CORE_Trace` is the empty cdecl log stub; the reference module has a `ret`
  stub at `0x1000d4d0` (ICF-folded with the empty `CORE_PATH` destructor) and
  the story-line/quest functions pass the reference format strings through it.
- The Fake `s66`/`s42` classes and `CORE_API_CALL` live only as compile-time
  ABI models; no behavior is added to the API objects.
- Scalar deleting destructor catalogue names use `??_E...` where the PDB
  survivor is the `E` form (matching the reference ICF fold), and the folded
  `Entity` rows use the names reccmp resolves in the final PDB
  (`Entity::LoadState`/`Entity::CreateState` for `0x10003c60`/`0x10003c70`).

## Residues / open items

- Low-similarity rows are documented compiler/source-shape residues, not
  missing bodies: `CORE_DIALOG::FindTag` (15.89), `LCORE::LoadGame` (23.49),
  `LCORE::ProcessMessage` (24.43), `LCORE::CheckQuests` (27.60),
  `CORE_DIALOG::Parse` (27.93), `CORE_IDF::GetField` (30.91),
  `LCORE::AdvanceStoryLine` (31.22), `LCORE::LoadCharacterFiles` (35.69),
  `CORE_ACTION::RunAction` (36.43), `CORE_DecompressFile` (37.50),
  `CORE_IDF::scalar deleting destructor` (37.50), `LCORE::LCORE` (37.68),
  `LCORE::LoadCharacters` (38.60), `LCORE::SaveGame` (38.87),
  `CORE_DIALOG::FindLinkAt` (38.96), `LCORE::UpdateLoadingScreen` (40.00),
  `LCORE::SomeEventA` (42.15), `CORE_FindDelimiter` (42.21),
  `CORE_DIALOG::SetState` (44.19), `CORE_IDF::FindKey` (47.06),
  `CORE_DIALOG::scalar deleting destructor` (47.37),
  `CORE_DIALOG::FindNextAttribute` (49.32), etc.  Checked comparisons show
  the branches, calls, slots, constants and offsets present; the remaining
  gaps are VC6 register/scheduling choices, the vararg thunk call shape, and
  source idioms (reference inlined log blocks, switch jump-table layout,
  frame-pointer/local ordering, and duplicated epilogues for early returns).
- `CORE_DIALOG::scalar deleting destructor` calls the out-of-line destructor
  instead of inlining it (the reference destructor is inline in the class);
  keeping the out-of-line destructor preserves the standalone row.  Same
  reason for `CORE_IDF::scalar deleting destructor`.
- `structure_audit`: module-range `unclassified` spans are embedded switch
  jump-table bytes (`0x100034b3` 1B, `0x10004d33` 1B, `0x10006781` 8B) and the
  `code` span at `0x1000a3d1` (27B) is the tail of `RestoreGameState` after
  its switch table; the neutral walker does not use the catalogue markers for
  these tables.  `blindspots` `gap-unexplained: 6` are the same table/walker
  gaps plus CRT-region bodies; 0 strong structure-only starts outside IDA.
- Build warnings are the intended `/GX-` warning `C4530` in the three files
  with reference try/catch bodies (`f_lcore.cpp`, `g_lcore.cpp`,
  `h_lcore.cpp`); no new type/truncation warnings remain.
- `ref_inventory` still reports only 7 "module" bodies because IDA's call
  graph does not identify the CORE functions exported through API/vtable
  dispatch; all 113 reference function rows are catalogued and matched
  1:1 in reccmp.
