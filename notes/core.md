# CORE

## Current state

- Authoritative state: this block is the single source of current numbers;
  dated sections below preserve historical measurements and residue evidence.
- Target: `CORE.dll` (reference `ref/MODULES/CORE.dll`; 105-target suite).
- Build: VC6 SP3 toolchain, default `/ML /W3 /O2 /GX-` overridden by target
  cflags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy`, plus per-file `/Ow` for
  `e_dialog.cpp` (`tools/recon/targets.json` CORE entry; the reference
  `CORE_DIALOG::Load` matches the sibling `DIALOG_TERMINAL` `DT_TEXT::LoadFile`
  build only with `/Ow` on that TU) and `d_player.cpp` (the reference
  `CORE_PLAYER::SaveRecord`/`LoadRecord` sequential record cursor matches the
  sibling `CHARACTER_EDITOR` `CHARACTER_DATA::SerializeData`/`DeserializeData`
  schedule only with `/Ow` on that TU), `a_action.cpp` (the reference
  `CORE_ACTION::LoadAction` aliasing-sensitive schedule and register split
  match only with `/Ow` on that TU), and `g_lcore.cpp` (the reference
  `LCORE::LoadCharacters` alias/CSE scope schedule and separate vtable spill
  slots match only with `/Ow` on that TU; the file also keeps the existing
  function-scoped `#pragma optimize("w", on)` around
  `LCORE::OpenDialogTerminal` and `LCORE::AdvanceStoryLine`).
  `/Od` clears `/O2`'s `/Gf` string
  pooling, so string literals stay
  unnamed role-`'%'` data symbols as in the reference (`strcat(..., "\\")`
  takes C2's known-length `lower_strcat` path).  Rich fingerprint: `LIB-DIFF`
  (no compiler-product mismatch; counts `0x10000` 66/65, `0xa1fe8` 72/70,
  `0xb20ff` 9/12, `0xc1c7b` 1/0; ref-only `0xc1c7b` is a library/linker object).
- Catalogue: `reccmp/annotations/CORE.cpp` - 113 `FUNCTION` markers,
  148 CRT `LIBRARY` markers, 7 `VTABLE` markers, 76 `GLOBAL` markers,
  388 `STRING` markers and 13 `UNCOVERED` audit notes.
  `ref_inventory.py --target CORE --check-catalogue reccmp/annotations/CORE.cpp`
  exits 0 with no missing module bodies; its inventory classification is `343
  bodies, 7 module, 219 library, 117 unknown` (`module bodies: 7, marked: 261`):
  the 117 `unknown` entries are 85 FUNCTION-marked report rows not reached by
  the export walk plus 32 unmarked EH-funclet/SEH fragments, not missed game
  bodies (`blindspots` `gap-unexplained: 0`, structure audit 0 strong starts).
  `annotations_lint.py --strict` exits 0.
- Final reccmp (`--nolib`):
  - **Implemented 100.00% (114 / 114)**
  - **Accuracy 98.88% / Progress 98.88%** (98.877374% exact)
  - **101 / 114 function rows at matching 1.0**; CLI prints 6 functions aligned
    (5.26%); 13 function rows are below 100 and documented below.
- `build_debug_vc6.py --target CORE`: `.text 0x1564a` bytes on both sides.
- `reccmp-datacmp --target CORE --all --verbose`: **76 variables, 0 issues**
  (exit 0).  `g_eventNames[21..26]` (`street`, `tavern`, `store`, `shipyard`,
  `townhall`, `fort`) match the reference pointers: `g_eventNames` is defined
  in `z_globals.cpp`, which links after `a_action.cpp`, so its 27 literal
  copies follow the `a_action.cpp` copies in the same order as the reference
  duplicate groups (`0x100197e4..0x10019820` before
  `0x10019a6c..0x10019a9c`).  Both reference copy groups stay catalogued as
  `STRING` markers; no codegen or annotation change was needed.  `reccmp-verexp`:
  empty.  `reccmp-vtable`: **7 vtables, 100% match** (`CORE_ACTION`, `Entity`,
  `LCORE`, `CORE_DIALOG`, `IDF`, `GAME_DATE`, `PLAYER`).
- `blindspots --module CORE`: `blind: 66 procedures, 5532 bytes`,
  **`gap-unexplained: 0` (0 non-padding)**, `ghidra: 313 / 287 same_start /
  32 IDA-only / 0 Ghidra-only`, `structure: 1449 starts / 315 IDA starts
  reached / 305 confirmed / 12 outside-IDA (0 strong) / 2479 unexplained
  bytes / 42 spans`.
- `structure_audit --module CORE`: 2479 unexplained bytes in 42 spans
  (padding 2316B/27, data 93B/3, code 27B/1, unclassified 43B/11); no strong
  structure-only start.  The CORE module range `0x10001000..0x1000edc0` has no
  `code` or `unclassified` candidate that is a game body; its eight
  non-code spans are the switch-table/loop-walker artifacts listed below.
  The sole `code` span `0x10014a9d` (27 bytes) is CRT-region code outside the
  module range.
- Build warnings are only the expected `/GX-` `C4530` warnings in the three
  files with reference `try/catch` bodies (`f_lcore.cpp`, `g_lcore.cpp`,
  `h_lcore.cpp`).

## String globals and literals

- All 58 `g_arg*` strings of `g_argDesc` (from `0x100191e0` `"Person"`
  through `0x1001936c` `g_argTeamHpType`) are inline literals with
  `STRING` markers; they were entries written directly in the table
  initializer.
- The `g_cmdNames` (13 strings plus the null terminator), `g_eventNames` (27
  strings) and `g_monthNames` (12 strings) pointer-table entries are inline
  literals with `STRING` markers; the tables themselves stay `GLOBAL` DATA
  (`g_cmdNames`, `g_eventNames`, `g_monthNames`; `g_argDesc` and its 58 inline
  string entries likewise).  `g_eventNames` is defined in `z_globals.cpp`,
  after `a_action.cpp` in link order, so the six duplicate event words
  `street`..`fort` pair with their reference duplicate copies in datacmp.
- Boolean array-address tests (24) stay `GLOBAL` (`g_menuDefault`,
  `g_quickSaveImagePath`, `g_noCdMessageImagePath`, `g_menuCinemaPlay`,
  `g_menuCinemaIntro`, `g_subMenuIntro`, `g_loadingScreenPath`/`Main`/
  `Sublevel`, the six `g_menuCinemaDeath*`/`g_subMenu*` pairs and
  `g_menuSeaSector`/`g_menuLandSector`/`g_menuBoarding`): inlining folds the
  test to constant-true and removes the reference `mov/test/jz` branch.
- `g_menuCinema` stays `GLOBAL`: a literal changes the compiler schedule of
  `_strcmpi` beside inlined `strcpy` in five LCORE methods.
- `g_tempSaveFilePathSave`/`Load` (`sizeof`), `g_tokenDelimiters` (indexed)
  stay `GLOBAL`.
- The 11 reference `.rdata` LCORE trace/name strings at
  `0x1001710c..0x10017294` are restored as `const char[]` `GLOBAL` arrays
  (`g_lcore*Name`, `g_soundName`): `.rdata` placement in the reference proves
  they were const module variables rather than inline literals.
- Current verification: `.text` parity `0x1564a`, 121 report rows (114/114
  implemented), Accuracy/Progress 98.88%, `datacmp` 76 variables / 0 issues,
  13 residue rows below 100.

## Source layout and corrections

- `sd1_source/CORE/CORE.h` - uses the shared `COMMON_H` `vapi.h` interface
  (`VAPI`, `VAPI_DISPATCH_TABLE`); cdecl dispatch calls go through the shared
  `VAPI_SEND_COMMAND_OF` / `VAPI_SEND_MESSAGE_OF` /
  `VAPI_SEND_EVENT_FOR_REPLY_OF` macros (`Send_Command` at `+0xB4`,
  `Send_Message` at `+0xB8`, `Send_Event_For_Reply` at `+0xBC`).
  `VAPI_DISPATCH_TABLE::unk_00[0xB4/4]` is the intentional untyped prefix of
  the engine dispatch table (those slots are reached through the `VAPI`
  virtual interface; only the three cdecl entries at `+0xB4..+0xBC` are
  called directly by module dispatch code). `VAPI`
  provides `FindEntityByName` as an ordinary thiscall method and
  `GetSelectedEntityId()` at `+0x108`. Also: typed
  `LOG *dword_1002050C`, named `CORE_SCRIPT` record fields
  (`m_recName[0x40]`, `m_recCommand[0x40]`, `m_recNext[0x80]`), typed
  `CORE_PLAYER_HEADER`/`CORE_PLAYER_SAVE` APIs and typed `CORE_PACKET` union.
  No fake API classes, no `#pragma optimize`, no `(void *)this` cast chains
  and no `__try/__except` ABI frame remain. `SOUND_API::GetMusicProgress`
  returns `float` as in the reference (`fstp dword` in `Tick`/`SetStatusMessage`).
- `sd1_source/CORE/z_globals.cpp` - only globals and the empty cdecl
  `CORE_Trace` stub; the former ad-hoc API dispatch helpers were removed
  after correcting the underlying call model.
- `sd1_source/CORE/h_lcore.cpp` — `ProcessMessage` is one flat `switch(cmd)`.
  The command list now matches the reference exactly, including **`case 2010`**
  (previously the erroneous `case 1205`, which dropped `m_api->SetupCursor(2, 0)`).
  The 9003 `.ql` extension is a reference `.data` string-literal operand
  (`STRING` marker at `0x10019bc0`), not a C global: `strcat(NewFileName,
  ".ql")` reproduces the known-length inline copy, so the stray
  `g_questListExtension` data definition/export was removed from `0_data.cpp`
  and `CORE_data.h`.
  Event calls now pass the format arguments to the interface `Send_Message`
  slot (the `GetSelectedEntityId()` result is the event's target argument)
  instead of folding them into a helper call; packet payloads use the typed
  union/scalar `memcpy`.
- `sd1_source/CORE/g_lcore.cpp` — `CheckQuests` is `void`, declares the large
  buffers separately (`char dataBuffer[72]; char name[256]; CORE_IDF idf;`)
  to reproduce the reference frame slot layout, uses the reference switch case
  order (12, 0, 24, 20, 3, 4), and calls `AdvanceStoryLine(scriptIdx)` directly
  at each advancing site (no shared `advance` flag; VC6 cross-jumps the call
  tail as in the reference).  The type-4 tag-7 island lookup deliberately keeps
  the reference's self-comparison `strcmp(dataBuffer, dataBuffer)`; the earlier
  fix that compared against `g_worldTable.islands[nationIdx].name` changed
  behavior and lowered the match.  Rank/reputation/officer checks use signed
  `int` bounds; the player lookup loops cache `playerCount` and use the local
  `players` alias only in the loop while the final lookups read `m_players`
  directly, so VC6 places the players temp at `[esp+0x18]` and `found` at
  `[esp+0x1c]` as in the reference.  The type-1 sub-0 and type-2 length reads
  advance `cursor` before loading the dword at `cursor - sizeof(dword)`
  (`add ebp,4; mov esi,ebp`), the type-2 state guard tests `player->m_state`
  directly (`test al,1`/`test al,2` layout), and dead cursor increments past
  consumed name/need fields are omitted.  Cursor reads use typed loads and
  `memcpy`.  `LoadCharacters` now uses the reference nesting
  `if (!m_flag964) { if (!m_flag960) {...} } else if (!m_flag960) {...}` with
  the common `m_flag960` tail; its location match and
  `SyncLocationToPlayers` compare `m_location.type` (`+0xEC`) rather than the
  unrelated `m_unk_9C` (`+0x9C`), so the player character node is created and
  town controls attach to it.  `LoadInterface`, `LoadMain`, `LoadSublevel`,
  `LoadQuest`, `AdvanceStoryLine`, `SetStoryLineQuest` and `SomeEventA` use
  the direct `FindEntityByName`/`GetSelectedEntityId`/`Send_Message` call
  shapes with full event arguments.  `AdvanceStoryLine` uses the reference
  `char name[MAX_PATH]` buffer, separate bounds (`sl_index < 0 || sl_index >=
  m_scriptCount`) and `m_isOpen` early returns, and the clamp branch before
  the advance branch with its shared return epilogue; assigning
  `m_currentRecord = m_recordCount - 1; cur = m_currentRecord;` inside a
  `#pragma optimize("w", on)` scope reproduces the reference clamp store
  order and `mov ecx, edx` `LoadRecord` receiver (100.00%).
- `sd1_source/CORE/i_save.cpp` — `SaveGame` now clears and writes
  **`m_prevLocation` in-place** (no local copy), matching `this + 0xF4`;
  the temp save-file name copy uses `memcpy(..., sizeof(aResourceSavesT))` to
  match the reference fixed 24-byte copy. The land-character save loop keeps
  the reference's separate `if` selection chains: the `j == zombieEnd` branch
  runs after the `j == 1` zombie lookup, so with no zombies (`zombieEnd == 1`)
  the second entry resolves to the `drunkard` window instead of writing an
  inactive record (saving in the Highrock shipmaster room previously dropped
  Alexander Bishop, who then vanished after loading that save; SaveGame
  39.35 -> 41.68, project CORE Accuracy 78.62 -> 78.64). `LoadGame` uses typed player header
  records and typed save buffers. `SetPause`/`SaveGame` message events call
  `FindEntityByName` for the message terminal handle and pass `"s"`, length
  and text to `VAPI_SEND_MESSAGE_OF`. `UpdateLoadingScreen` keeps the
  pre-patch loop/buffer shape (`while (driveBuf[pos] == 0)` / `while
  (driveBuf[pos] != 0)` skip loops with `if (pos >= length) return 0` and
  `strcat(path, "seadogs.dat")`; `seadogs.dat` is a reference `STRING`, not a
  global) but mirrors the GOG reference's functional no-CD behavior: on a
  fixed drive the success path (`SetFrameFlags(4); m_cdPresent = 1;
  CloseHandle(fileHandle); return 1;`) runs regardless of the `CreateFileA` handle, so
  a fixed drive satisfies the CD check even when `seadogs.dat` is absent.
  The GOG image's third binary patch at `0x1000c8ed` (`EB 2C` replacing
  `75 2C`) makes the handle test jump unconditionally into that block; the
  source keeps the handle-test shape with a non-empty drive-root check
  (`if (fileHandle != INVALID_HANDLE_VALUE || driveBuf[pos] != 0)`; `DRIVE_FIXED`
  implies a non-empty root), reproducing the unconditional success path
  without byte patches.  `CORE_CompressFile` and
  `CORE_DecompressFile` use `memcpy`/`memset` only as VC6 intrinsics; the
  disassembly contains no `_memcpy`/`_memset` call and reproduces the
  reference `rep movsd`/`rep movsb` and `rep stosd`/`rep stosb` dword-plus-tail
  expansion.  A hand-written scalar dword loop was tested and compiled to
  scalar instructions, so the intrinsic source form is retained.
  `CORE_DecompressFile` matches 100.00%: the read-failure path uses a
  standard single-exit cleanup block (`goto read_fail` before the success
  block, label after it), which reproduces the reference `mov eax,[got]` /
  `push ebx` / `cmp eax,esi` compare sequence.  The shared run-length byte
  is kept through a function-scope byte reference (`byte lenValue;
  byte &length = lenValue;`) so VC6's alias pass marks the stack slot
  memory-resident; the reference scheduler then sees the byte store/load
  as memory dependencies (latency 0) and emits the fill broadcast and
  literal destination LEA in the reference order.  A plain byte local is
  treated as a spilled register (latency 1) and reorders those moves
  without changing any other statement.
- `sd1_source/CORE/e_dialog.cpp`, `c_idf.cpp` - `CoreScanDelimiter` scans a
  cached `char ch` and a `found` flag (the two inlined star/tag copies match
  the reference scan loops); `FindTag` mirrors the sibling
  `DT_TEXT::FindTag` source shape: early `start` validation before the
  `char *&rawData = m_origData` alias, `star`/`tagPos` declared after the
  checks, then `while (pos < dataSize)` with early `return tagPos` on `>` and
  per-branch `cursor` null check/scan call, matching the reference registers,
  stack slots, branch layout and preamble order at 100.00%; `FindLinkAt`
  matches the reference exactly with inline `(int)m_dataSize - 1` bounds
  (hoisted to the reference `ecx`/`esi` limit pair), early `char` flag load
  and a local `char` for the found-state test;
  `FindNextAttribute`, `SetState`, `FindKey`, `GetField` and
  `FindRecord` follow the reference branches.  `Parse` reproduces the
  reference with a `pos` variable, a `found` loop guard, `FindTag(..., &nodeName)`
  reusing the argument slot for every `out`, and a single error-exit
  `goto error` / `error: return 0` placed after the main loop so the error
  epilogue follows the return-1 epilogue (now 100.00%).  `FindNextAttribute`
  uses the reference `if (pos >= 0)` body guard inside a `do/while` with the
  `pos >= 0 && pos <= (int)m_dataSize` tail condition (now 100.00%).
  `CORE_DIALOG`/`CORE_IDF` destructors remain out-of-line and are inlined by
  `/Ob2` where required.  `CORE_PATH::CORE_PATH` uses the reference
  `strcat(m_path, "\\")` form; address `0x1001a4d8` is that string literal
  (`STRING` marker, not a global), and the non-pooling flags lower it through
  C2 `lower_strcat` known-length branch (`repne scasb; mov ax,[literal];
  mov [edi-1],ax`) to match the reference at 100%.  Parameter names
  `sub`/`logic`/`lang` were rechecked against the call site and body order
  and retained; no reference string anchors them.
- `sd1_source/CORE/a_action.cpp` - `CORE_ACTION::LoadAction` reconstructs the
  reference inline byte-rotate `__asm` block (`mov esi, fileData; add esi, i; mov
  ah, [esi]; mov cl, rotate; ror ah, cl; mov [esi], ah; ...`) together with the
  loop update in that block; the inline asm keeps the EBP frame and the
  `/Ow` TU flag reproduces the reference scheduling and register roles exactly
  (100.00%). **Approved AGENTS.md rule-4 exception** (user-approved
  2026-12-25): VC6 C shift/or expression probes emit `shl`/`shr`/`or` only,
  and VC6 headers expose only 32-bit `_rotl`/`_rotr` (`ror ebx,cl`), which
  cannot produce the reference's 8-bit `ror ah,cl`; only this `__asm` block
  reproduces the reference instruction sequence (reference CORE ASM
  `0x100013fc..0x1000142e`).
- `sd1_source/CORE/d_player.cpp`, `f_lcore.cpp`, `a_action.cpp`,
  `b_run_internal.h`, `0_data.cpp` - typed save-buffer APIs, `SetChildSlot`
  goto removal, pointer comparisons without pointer-to-dword casts, typed
  dispatch calls, reference string globals mapped for string literals and
  removed always-true string-array guards (except the `g_noCdMessageImagePath`
  guard in `LCORE::Realize`, restored to match the reference).  Reference asm
  does emit explicit tests for those global array addresses (for example
  `aSeaSector` in `LoadGame` at `0x1000bc37` `test eax,eax; jz`); restoring
  such a guard has a real codegen effect and is recorded in the residue rows
  when it is not matched.
- `sd1_source/CORE/z_action_tokens.cpp` — `FindCommand`/`FindArgDesc` use the
  inlined `IsTokenDelimiter` helper; keeping them in a separate translation
  unit keeps the reference standalone calls from `RunAction` (the helper makes
  the bodies small enough for `/Ob2` to inline into `RunAction` when they stay
  in `a_action.cpp`). `g_tokenDelimiters` is declared immediately after
  `g_argDesc` so the table-end compare resolves to `g_tokenDelimiters` on both
  sides. `g_cmdNames` carries a trailing null pointer (`[14]`, with the loop
  still over 13 commands); its last element occupies the reference's zero
  alignment word at `0x10019084`, so the table-end compare resolves to the
  same `g_cmdNames` array offset on both sides. The `0x10003c70` folded stub
  marker uses `?Realize@Entity@@UAEJKJ@Z`, the ICF survivor our PDB has for
  that address.

- `sd1_source/CORE/f_lcore.cpp` - `LCORE::LCORE` initializes
  `m_playerCount = 0` before the `g_coreTable` `memset`; with `/Ow` on the TU
  the compiler moves that store after the `rep stosd` and promotes the shared
  zero constant to `ebx`, matching the reference exactly (100.00%;
  `0x10003cd0`). `LCORE::LoadCharacterFiles` strips the
  four-character `.mtx` extension when copying `findData.cFileName` into
  `m_profile.name` (`name[length - 5] = 0`, matching the reference
  `mov byte ptr [eax+ecx-0x275], 0`). Keeping `.mtx` broke new-game action
  lookups by character name and made `OpenDialogTerminal` build a nonexistent
  `resource\dialogs\<name>.mtx_<dialog>.d` path, leaving dialog text empty;
  saved games already contain the stripped names.

## Call-model note (no ABI helper)

The engine interface uses ordinary thiscall calls for
`FindEntityByName(const char*, const char*)` (callee pops its stack arguments)
and `GetSelectedEntityId()` (no stack arguments). The extra values that appear
around those calls in the reference assembly belong to the following cdecl
`Send_Message(iface, command, target, id, fmt, ...)` dispatch call; VC6
schedules those trailing event arguments before the nested
`FindEntityByName`/`GetSelectedEntityId` call. Calling
`iface->FindEntityByName(...)`/`iface->GetSelectedEntityId()` directly and
passing all format arguments to `VAPI_SEND_MESSAGE_OF(iface)(...)` fixes the
former pass-2 mis-split without any SEH frame, duplicated register argument or
ABI helper.

## LCORE::LoadCharacters

CLOSED at 100.00% matching (0 hunks).  REA IDA at `0x100083C0` confirms the
complete body and branch order: after `CheckMarques`, selected-location copy,
interface load and the player-goods zero loop, the world guards run the
sea-character loop when both world flags are clear, the common sea/core load
path under an independent `m_loadedSeaWorld` check, and the town path under an
independent `m_loadedLandWorld` check; `return 1` after the catch handlers
supplies the state-reset epilogue seen at `0x10008B8D`.  The exact match keeps
the outer source shape with direct `m_players[playerIdx]` expressions, the
combined `i < 0 || i >= m_playerCount` guard in `PlayerLocationMatches`, the
reference early-continue form `if (!PlayerLocationMatches(this, playerIdx))
continue;`, and the `m_location.type` filter.  `zeroArgBlock` is a `float[3]`
zero initializer so VC6 emits the reference immediate stores and
selected-player `test`; declaring `coreDataNode`/`coordinatorNode` inside the
`m_loadedSeaWorld` scope and `branchTemp` inside the `m_loadedLandWorld` scope
gives the separate vtable spill slots (`-0x74`/`-0x78`/`-0x7C`) without
shifting the named locals.  The `g_lcore.cpp` per-file `/Ow` flag reproduces
the reference schedule and closes the row.

## LCORE::SaveGame functional identity and residue (2026-12-27)

REA IDA at `0x1000A430` confirms the full save path and all calls. Source
alignment: shared `ClearStringTail(char *, int)` helper expands to the reference
inline null-guarded `strlen` + `memset` tail clear; `written`, `size`,
`questSize` and the first-loop pointer temp stay uninitialized where the
reference has no initializer; the first player loop uses a local `targetPlayer` copy for
`WriteFile(&targetPlayer)` plus a cached `name` pointer for the clear/write pair; the
script loop caches `scriptName`; the quest-size branch initializes `questSize`
in the `else` path; each loop has its own index variable. The sea/land
branches use branch-local `count`, split marker/ship/land failure tails
(`marker != 's'`, `iface` check fail, land `iface` check fail), a `found`
boolean for the land condition and the sea player search, inverted
`if (!m_slots[0].iface)` lookup shape, `else if (j > 1 && j < zombieEnd)` land
selection, direct `((COORDINATOR *)coordinatorNode)->GetData()` inside the
coordinator `WriteFile` call, and direct `m_slots[0].iface` receiver reloads in
the final `VAPI_SEND_MESSAGE_OF` call. `LCORE::CORE_CompressFile` /
`CORE_DecompressFile` are non-static members so the save/load call sites emit
the reference `mov ecx, esi` / `mov ecx, ebx` receiver loads. Row is now
**83.90%** (CORE Accuracy/Progress 98.88%, Implemented 114 / 114 100.00%,
101 / 114 rows at 1.0, `.text` parity `0x1564a`, `datacmp` 76 variables / 0 issues, `verexp` empty, `vtable` 7 / 100%). Remaining residue is C2
stack-slot/register allocation and scheduling ties: the reference keeps `this`
spill at `[esp+0x1c]`, groups `findHandle`/`iface`/`zombieEnd` at `[esp+0x20]`,
and keeps `windowHandle`/`player` at `[esp+0x28]`; our compile shares
`findHandle` with `windowHandle` at `[esp+0x1c]`, stores `this` at
`[esp+0x20]`, keeps `questCount`/`questSize` shifted (`0x28`/`0x30` vs
reference `0x30`/`0x38`), leaves land `player` in `edi` instead of the
reference stack slot `[esp+0x28]`, keeps the sea `iface` check fail block
out-of-line (`jl` instead of reference `jge` with inline fail block), and
orders the sea count-loop vtable load and several land zombie/drunkard loop
loads/registers differently. `ClearStringTail` on the player and script names
drops the reference explicit `test edx, edx` after `add edx, 0x198/0x220`
because `/Og` folds the test into the add flags. The function body is
functionally complete; all reference branches, calls, writes, loops and
handlers are present and matched.

## Per-row residues below 100% (all implemented and matched 1:1)

Scores are from the final `reports/reccmp/CORE.json`.  Every reference body is
present and matched; differences are source-form scheduling/register-allocation
or one of the documented call-shape/guard differences, not missing statements
or handlers.  These seven rows have detailed table entries; the other six
below-100 rows are summarized after the table and explained in their profile
sections.

| Address | Row | Score | Evidence / residue |
|---|---|---:|---|
| 0x10004d40 | `LCORE::ProcessMessage(unsigned char *)` | 89.91 | Functional identity: every case body, guard, packet cursor update, helper expansion and both catch handlers match; the 9003 `.ql` extension now matches the reference string-literal operand at `0x10019bc0` (`STRING` marker). Source uses inline `UpdateLoading`, `SetCoreMenu`, `ProcessStoryPacket` and `FindScript` helpers; residue is missing original unreferenced helper-local slots (reference frame `0x32c` vs ours `0x318`, holes at `-0x178`, `-0x1a0`, `-0x1ac`, `-0x1b0`, `-0x2d8`), helper-local/temp slot offsets shifted by those holes (including 19 inlined-strcpy temps), two extra header local stores for `msgCmd`/`dialogPlayer`, and C2 block-order tie-break in the `3010` location switch (shared cinema tail after the middle branch rather than the first, shifting jump-table offsets) |
| 0x100014a0 | `CORE_ACTION::RunAction` | 89.24 | Functional identity restored: case 3's inner item transfer now calls `m_players[playerIndex]->AddItem` (not `m_currentPlayer`), matching the reference; the outer/inner `switch` case orders match the reference jump tables (case 1/2 case 23 after case 0, case 3 inner 3/13/7/19/18/2, outer case 3 15/7/0, case 7 15/17, case 11 7/16, case 0 `switch` on type 1), case 5 uses the failure-first `CreateFileA` branch, money checks use the equal-money first branch, hull/crew updates use `+=`/compare order, `ParseQuotedValue` uses one index, and the `.dlg` extension is a `STRING` literal (`0x1001962c`) instead of a named global. Residue is C2 stack-slot density/reuse layout (induction pointer vs `cmd` slot, `typePtr`/`textPtr` pair, case 5 `marker`/`size`/`fileData`/`got` slots, case 12 `dialogName`/`linkName` array order, `oldNation` slot), C2 shared-tail placement between cases (case 3 case 2 vs case 10 wsprintf+log tail; case 7 type 15 vs case 11 type 7 log tail), the `ParseQuotedValue` value-pointer register and `rem` association, and local register/spill tie-breaks in cases 1/2/12/27/28; frame `0x22940` and all logical branches match. CORE Accuracy/Progress 98.88%, `datacmp` 76 variables / 0 issues |
| 0x1000c810 | `LCORE::UpdateLoadingScreen` | 88.57 | Functional identity with the GOG reference: on a fixed drive the success path (`SetFrameFlags(4)`, `m_cdPresent = 1`, `CloseHandle(fileHandle)`, `return 1`) runs even when `CreateFileA("...seadogs.dat")` fails, matching the GOG image's no-CD patch. The source restores the pre-patch loop/buffer shape and handle-test codegen (frame 0x208, reference register roles) with `if (fileHandle != INVALID_HANDLE_VALUE || driveBuf[pos] != 0)`; `DRIVE_FIXED` implies a non-empty root string, so the condition reproduces the reference patch's unconditional success jump. Residue is the three GOG binary patches themselves: `0x1000c84b` six NOPs replace `jle 0x1000c90e`, `0x1000c857` `EB 11` replaces `75 11`, and `0x1000c8ed` `EB 2C` replaces `75 2C` (unconditional jump into the success block), plus the extra guard instructions and resulting branch-displacement shifts; clean source cannot emit the patched NOPs/forced jumps. Row 54.19 -> 88.57; CORE Accuracy/Progress 98.88%, `.text` parity `0x1564a`, `datacmp` 76 variables / 0 issues |
| 0x10004680 | `LCORE::ProcessMessage` (3-arg) | 85.18 | Functional identity: nested `switch` dispatch, guards, rect copy and handlers match. The two menu branches now call the inlined `SetCoreMenu` helper (reproducing the two reference dead-init `reload` stores), and the `if (!m_paused) SetPause(1); else SetPause(0);` shape reproduces the two separate reference `SetPause` call blocks. Every instruction shape matches; residue is frame/name-hash slot layout only: reference frame `0x190` vs ours `0x84` (a 0x100-byte unreferenced local slot plus three 4-byte unaccessed slots beyond the shared temp gap), and the reference post-catch helper-scope/name-bucket order of the quicksave locals; no missing statement, guard, handler or body |
| 0x100092d0 | `LCORE::CheckQuests` | 88.34 | Functional identity: dispatcher/case order, separate buffer locals, direct AdvanceStoryLine call sites, reference self-compare bug, player/found stack slots (0x18/0x1c), type-1 sub-0/type-2 `add ebp,4; mov esi,ebp` cursor form and type-2 two-test state layout restored. Residue is C2 scheduling/register tie-breaks: hoisted `m_players` load/store in type-1 sub-0/type-2 (reference loads after the loop guard via `mov ecx/eax,ebx`), swapped `and ecx,3`/`add esp,8` order in the same blocks, combined `mov ebp,[eax+ebp]` vs `add ebp,eax; mov ebp,[ebp]` in item/goods, item/goods success checks not cross-jumped (success tail uses `mov ecx,scriptIdx; push ecx` vs shared compare + `jmp` Advance), type-2 post-loop this/players/scriptIdx register choices, `FindChild` this register ecx vs edx, and type-3 dataBuffer cursor `lea esi,[ebp+4]` vs `add ebp,4; mov esi,ebp` |
| 0x1000ecb0 | `CORE_SCRIPT::LoadRecordByName` | 95.88 | Compiler block-layout tie-break: reference shares the `count = 0; goto check` tail for m_isOpen/header/CreateFile after the m_isOpen test and branches header/CreateFile backward to it; our clean goto form places the labelled join block after the last predecessor (CreateFile) and keeps the early inline copy. Logic and all register roles match; see compiler-source audit below |
| 0x10003b50 | `LCORE::~LCORE` | 98.78 | Full deallocation order and register/prologue match, and the loop-end compare resolves to `NewFileName` on both sides after the BSS split (plain char-array `z_globals.cpp` linked immediately after `0_data.cpp`, class-typed `g_controls`/`g_action` in aligned `zz_globals.cpp`). Only the final loading-texture sign check encodes `cmp eax,ebx` instead of the reference `test eax,eax` (VC6 constant-candidate promotion) |

The `0x10003580` find-loop immediate now resolves through the shared
`g_cmdNames` entity offset, so both `CORE_ACTION::FindCommand` and
`CORE_ACTION::FindArgDesc` are at 100.00%.

`LCORE::HandlePlayerDeath` (0x10009A30) is at 100.00%.  The body uses the
reference two-case `switch` for 2011/2018, restores the
`g_menu*`/`g_subMenu*` array-address guards with the `g_defaultSubName`
fallback, matches the tick-bit branch order, returns early after the
player-death cinematic setup, and inlines `FindEntityByName` as the
`Send_Message` argument so the trailing zero arguments schedule before the
nested call.  The packet payload is read through the `CORE_PACKET_FIELD`
word cursor over `&packet->argument`: loading the event word and advancing
the cursor by one dword reproduces the reference
`mov ecx,[eax+0x10]; add eax,0x10; add eax,4; mov eax,[eax]` address shape
exactly.

The other six function rows below 100% are explained in their profile
sections: `LCORE::SaveGame` 83.90 (`0x1000a430`), `LCORE::LoadInterface` 84.19
(`0x10007150`), `LCORE::LoadGame` 85.40 (`0x1000b0f0`), `LCORE::LoadSublevel`
92.90 (`0x10007f00`), `LCORE::Init` 94.47 (`0x10003d80`) and
`LCORE::LoadMain` 95.26 (`0x100078b0`).  All remaining function rows, including
`PLAYER::FindChildSlot`, `CORE_DIALOG::Load` and `__DllMainCRTStartup@12`,
are at 100.00%.

## Audit evidence

`blindspots --module CORE` reports `blind: 66 procedures, 5532 bytes`,
`gap-unexplained: 0 (0 with non-padding bytes)`, `ghidra 313 / 287 same_start /
32 IDA-only / 0 Ghidra-only`.  The 66 blind procedures are CRT/SEH runtime
helpers in the library region (`0x1000f2f6` onward); the six IDA coverage-gap
starts are documented in `reccmp/annotations/CORE.cpp` (`0x10001035`,
`0x10003491`, `0x100099ef`, `0x1000cc6b`, `0x1000d7b3`, `0x100166bc`).

`structure_audit --module CORE` reports 2479 unexplained bytes in 42 spans (no
strong structure-only start; 12 structure-only outside-IDA starts are
jump-table/relocation targets: `0x10003494`, `0x100034c8`, `0x100034f0`,
`0x10004d10`, `0x1000667c`, `0x100066c8`, `0x100099f0`, `0x1000a408`,
`0x1000be0c`, `0x1000c66c`, `0x10011de1`, `0x10014f70`).  In the CORE module
range `0x10001000..0x1000edc0` the spans and JSON classes are:

| Address | Bytes | JSON class | Evidence |
|---|---:|---|---|
| 0x10003491 | 3 | padding | `8d 49 00` alignment before RunAction switch table at 0x10003494 |
| 0x100034b3 | 1 | unclassified | high byte of 4-byte RunAction jump-table entry `0x10002ec2` at 0x100034b0 (bytes `c2 2e 00 10`; low bytes decode as `ret 2Eh`); table data |
| 0x10004d33 | 1 | unclassified | high byte of 4-byte ProcessMessage jump-table entry `0x10004ac2` at 0x10004d30 (bytes `c2 4a 00 10`; low bytes decode as `ret 4Ah`); table data |
| 0x10006781 | 8 | unclassified | first 8 bytes of the real 11-byte instruction `mov dword ptr [esp+0xd0],1` (`c7 84 24 d0 00 00 00 01`) at 0x10006781 inside `LCORE::Realize`; walker false split inside its immediate, IDA function 0x10006750..0x10006870 |
| 0x1000be0a | 2 | padding | `8b ff` (`mov edi,edi`) alignment before SaveDialogFiles switch-table data at 0x1000be0c |
| 0x1000c671 | 3 | padding | high three bytes of 4-byte GetLocationText/SetPause jump-table entry `0x1000c5c3` at 0x1000c670 (bytes `c3 c5 00 10`; low byte `c3` decodes as `ret`); switch-table data `0x1000c66c..0x1000c68f` |
| 0x1000c859 | 17 | padding | dead original skip-loop bytes after the reference's patched `jmp` at 0x1000c857 (IDA 0x1000c810..0x1000c94d); walker mis-seeds inside loop; not a separate body |
| 0x1000c8ef | 4 | padding | dead handle-failure restore (`mov esi,[esp+0x14]`) after the reference's patched `jmp` at 0x1000c8ed; covered by IDA function 0x1000c810 |

The sole `code` span in `structure_audit` is `0x10014a9d` (27 bytes), in the
CRT region outside the CORE module range (`0x10014a98` tail and
`0x10014a9d..0x10014ab7` fragment around CRT code); it is CRT library code,
not a missing CORE body.  The remaining unexplained spans are in the
CRT/library tail (`0x1000f12f` onward, including the 2214-byte `0x1001675a`
padding region); no CORE game body is unexplained.

## Live save-load fix: coordinator GetData call model (2026-12-21)

`CORE_NODE_VTABLE::getData` is a cdecl function pointer, but the reference
calls the coordinator node's vtable slot `+0x44` with `this` in ECX
(`GetData` is `__thiscall`). VC6 rejects `__thiscall` on a function pointer, so
`LCORE::LoadCharacters` and `LCORE::SaveGame` cast the node to the shared
`COORDINATOR` class from `COMMON_H/coordinator.h` and call
`((COORDINATOR *)node)->GetData()`. With a cdecl pointer the restored
coordinator camera vector (`world.fieldValues`) got the wrong stack argument,
breaking the sea-save view; with the thiscall call the sea save matches the
original `backup/MODULES/CORE.dll` live (ship, camera, HUD and ammo counts).

Naming recheck in `LCORE::LoadCharacters`/`LCORE::SaveGame` (2026-12-21):
`g_worldTable` is the `islands_x.idf` island table loaded in `LoadWorldTables`,
so its array field `nations[64]` is now `islands[64]` (struct
`CORE_ISLAND_RECORD`); the coordinator data locals are named `coordData`.

Naming recheck (2026-12-22): the reference trace strings are canonical for
the LCORE methods.  `LCORE::LoadSublevel` is
`LCORE::LoadSublevel(char * logic_name,PLAYER * sub_PTR)`, not `int sub`: the
second argument is a `PLAYER *` stored at `LCORE+0x9C` (field `m_subPlayer`) and
forwarded as the 32-bit vararg to interface message 2001.  `LoadSublevel`
73.22 (was 68.67); `LCORE::SetStoryLineQuest` has
`char * story_name, char * quest_name` (non-const first parameter; 68.81, was
67.89).  The chunk writer at `0x1000AEB0` is the non-static member
`LCORE::WriteChunk(HANDLE hSaveFile, const char *fileName)`: the reference
`LCORE::SaveGame` and `LCORE::SaveDialogFiles` call sites load `this` into ECX
right before the call (`mov ecx, esi` / reload from the saved local), and the
body never reads the incoming ECX; the member declaration is what makes VC6
emit those loads and closes both rows.
The 2026-12-21 save/load renames were rechecked against the same evidence and
kept: `m_crewSalary`/`salary` (`STATUS` `s_CrewSalary` and crew-payment
messages), `m_hideInterface` (control 21 hides the HUD), `windSpeed` /
`m_windSpeedText` / `g_formatWindSpeedFloat` (coordinator `GetFloat(0)` is wind
speed in SHIP/SAIL/CANCLOUDS), `cannonType` / `alphaBlender` / `ownerIndex`
(CANNON `AddCannon` `wtype`, `alphablender` string), and CORE
`g_worldTable.islands` (`islands_x.idf`) / `coordData`.

## LCORE::WriteChunk functional identity (0x1000AEB0)

REA IDA/Ghidra at `0x1000AEB0` confirms the full control flow and failure
paths: null name -> 0; `strlen+1`, read-only `CreateFileA`, `GetFileSize`,
`malloc`, unchecked `ReadFile`, `CloseHandle`, four `WriteFile` calls
(nameLen, name, fileSize, data), `free`, return 1; `read` is intentionally
uninitialized.  The function is a non-static `LCORE` member: `LCORE::SaveGame`
(calls at `0x1000AE00` and `0x1000AE0D`) and `LCORE::SaveDialogFiles` (reload at
`0x1000BF2D`) set ECX to the LCORE pointer before each call, and the body
leaves the incoming ECX unused.  Declaring it as the member
`LCORE::WriteChunk(HANDLE hSaveFile, const char *fileName)` reproduces those
call-site loads; the earlier free `CORE_WriteChunk` form scored 97.52% with
three moved loads (`0x1000AF5F`, `0x1000AF7A`, `0x1000AF9B`), and the member
form reproduces the reference body exactly (100.00%).

## LCORE::SaveDialogFiles functional identity (0x1000BE30)

REA IDA/Ghidra at `0x1000BE30` confirms the body and its `0x14c` frame:
`wsprintfA(ExistingFileName, "RESOURCE\\DIALOGS\\*.d")` saves `this` into the
frame local (`[esp+0x14]`), zeroes the count, counts the matching files with
`FindFirstFileA`/`FindNextFileA` (noting the reference's missing `FindClose`),
writes the count, resets the pattern, and for each dialog file formats
`"RESOURCE\\DIALOGS\\%s"` and calls `WriteChunk(hFile, ExistingFileName)`
reloading `this` into ECX before each call.  The `written` local is passed to
`WriteFile` without initialization (the reference never stores to that slot);
initializing it added an extra store.  Making `WriteChunk` a member and
dropping the initializer matches the reference at 100.00%.

## CORE_IDF::Open functional identity and naming recheck (2026-12-22)

REA IDA at `0x1000D8B0` (asm + pseudocode) confirms the whole body: `CreateFileA`
with `GENERIC_READ` / `FILE_SHARE_READ` / `OPEN_EXISTING`, store to `m_file`,
`INVALID_HANDLE_VALUE` -> 0, null handle and failed 12-byte header `ReadFile`
share the `fail` return-0 block (`cmp eax,-1`; `test eax,eax; jz`; `ReadFile`
failure falls into the same epilogue with `xor eax,eax`), `LoadIndex()` failure
returns 0 without reloading EAX, success `strcpy`s `m_fileName`, resets
`m_cachedRecord=-1`, `m_cacheCount=0`, `m_cacheNext=0`, returns 1. Our old
source used separate `if (...) return 0;` returns, so VC6 kept separate
epilogues and elided the `xor eax,eax` at the shared failure path (94.44).
Using the sibling 1.0 IDF readers' `goto fail` shape (the C1 return/label tuple
emission in `c1/statements/stmt_return.c` / `stmt_define_label.c` and C2
label-block handling) reproduces the shared `fail` block and the row is now
100.00%.

Naming recheck: no reference DLL string anchors `CORE_IDF::Open` (only the
`LCORE::...` trace strings carry signatures); the canonical decorated symbol
`?Open@CORE_IDF@@UAEHPBD@Z` matches the declared virtual `int Open(const char
*fileName)`. `fileName`, `m_file`, `m_fileName` and the header/cache field names
are kept; no rename was needed.

## LCORE::Realize functional identity (2026-12-22)

REA IDA at `0x10006750` shows the complete body: `m_cdPresent` early-out,
`ENGINE_CONFIG` `changeFlags +0x6C = 0x10` and `clearScreen +0xA0 = 1`,
`ChangeMode(view, 0)`, `SetFrameFlags(2)`, then a guard on
`g_noCdMessageImagePath` wrapping `LoadSprite`, `GetSpriteRect`,
`GetScreenSize`, `OffsetRect`, `DrawSpriteBlend` and `ReleaseSprite`, return 0.
The guard is the reference address test
`mov ecx, offset message_nocd.tga; test ecx,ecx; jz` and is kept in source.
The reference allocates a `0x10C` frame versus `0xCC`; the `0x40` difference is
`sizeof(ENGINE_CONFIG) = 0xE4`.  `ENGINE_CONFIG` is the shared engine settings
block in `COMMON_H/engine_config.h`, passed to `VAPI::ChangeMode` and read by
ENGINE, CORE, MENU, ABORDAGE_LOADER and SKIP_TIME (`+0x6C changeFlags`,
`+0x70 gamma`, `+0x74 language[0x20]`, `+0x98 textureDetail`,
`+0x9C systemMonitor`, `+0xA0 clearScreen`, `+0xA4 eaxSetting`,
`+0xA8 languageMask`, `+0xAC sleepTime`, `+0xB0..+0xE3 unk_B0`).  Row is now
100.00% (`LCORE::Realize`, 0x10006750).

## LCORE::LoadWorldTables functional identity and naming recheck (2026-12-22)

REA IDA/Ghidra at `0x10006F30` confirms the complete body: `goods.idf` and
`items.idf` `name` tables copied into `g_goodsNames`/`g_itemNames`, then
`islands_x.idf` stored in `g_worldTable.count` (clamped to 64) and
`g_worldTable.islands[k]` (`nation` via `atoi` with 0 fallback, `name` with
`"unknown"` fallback); missing-file paths return 0 after the IDF destructor,
success returns 1. The row was 93.37% because the islands section used a local
count copy and merged the `nation` assignment / fallback name branches; using
`g_worldTable.count` directly with signed compare, separate `fieldValue` and
`name` assignment branches (the two `strcpy` expansions share the reference
tail), and the reloaded global loop bound makes `LCORE::LoadWorldTables`
100.00% (`0x10006F30`). Naming recheck: the canonical decorated symbol
`?LoadWorldTables@LCORE@@QAEHXZ` confirms `int LCORE::LoadWorldTables()`
(no arguments); no reference string anchors this method. The island-name
fallback global renamed `g_unknownNationName` -> `g_unknownIslandName`
(leftover from the old `nations[]` field name, since corrected to
`islands[]`); source, header and catalogue updated, `datacmp` 76 variables / 0 issues

## CORE_PLAYER::GetGoods functional identity and naming recheck (2026-12-22)

REA IDA at `0x1000E020` (`0x1000E020..0x1000E07E`, 97 bytes) confirms the
complete body: if `m_goodsNames` (`+0xA58`) is non-null, walk the 128 entries
as `esi = offset` (`+0x20` per entry, up to `0x1000`) and `edi = index`, check
the computed entry pointer for null again, compare with `__strcmpi(name,
entry)`, bounds-check `index` (`< 0 || >= 0x80`), and return
`m_ship.goods[index]` (`this+0x560`); all failure paths return 0. The
remaining 92.68% diff was only the entry-address block: the reference emits
`mov eax,[ebx+0xA58]; add eax,esi; test eax,eax; jz`, whereas the local
`const char *entry` form lowered to `mov ecx,[ebx+0xA58]; mov eax,esi;
add eax,ecx; jz` (C2 removed the latter test as redundant with the add flags;
see `c2/lower/eliminate_compare_with_zero.c`, `c2/lower/legalize_machine_tuple.c`).
Using the direct `m_goodsNames + offset` expression in both places lets C2 CSE
the address into EAX (the reference shape, with the test preserved) and the
row is now 100.00%. Naming recheck: the canonical decorated symbol
`?GetGoods@CORE_PLAYER@@QAEHPBD@Z` confirms `int __thiscall
CORE_PLAYER::GetGoods(const char *)`; no reference DLL/trace string mentions
`GetGoods`, so the semantic parameter name `name` and exact signature are
kept.

## CORE_PLAYER::GetItem functional identity (2026-12-22)

REA IDA at `0x1000E120` (`0x1000E120..0x1000E17E`) confirms the body matches
the sibling `GetGoods` walk: if `m_itemNames` (`+0xA5C`) is non-null, walk the
128 entries as `esi = offset` (`+0x20` per entry, up to `0x1000`) and
`edi = index`, check the computed entry pointer for null, compare with
`__strcmpi(name, entry)`, bounds-check `index`, and return
`m_profile.items[index]`; all failure paths return 0. The local `const char
*entry` form lowered to `mov ecx,[ebx+0xA5C]; mov eax,esi; add eax,ecx`, so the
reference `mov eax,[ebx+0xA5C]; add eax,esi; test eax,eax; jz` block did not
match. Using the direct `m_itemNames + offset` expression in both places (the
same fix as `GetGoods`) lets C2 CSE the address into EAX and the row is now
100.00%.

## CORE_PLAYER::RemoveChildSlot functional identity (2026-12-22)

REA IDA/Ghidra at `0x1000E890` (74 bytes) confirms the body: null `other` returns
3; the six-entry `m_slots` walk stops on the first match, returns -1 when the
loop exhausts, tests the matched index for negative, then clears `m_slots[slotIndex]`
and returns 0. The reference body is an inlined `FindChildSlot(other)` call
followed by the caller's `slotIndex < 0` guard: the matched path jumps to
`test eax,eax; jge clear`, while the not-found path tail is `or eax,-1; ret 4`.
Our old independent `while (slotIndex < 6 && ...)` plus `slotIndex >= 6` check produced a
second `cmp eax,6; jge` on the matched path (92.59). Rewriting
`FindChildSlot` as `for (idx = 0; idx < 6; ++idx) if (m_slots[idx] == other)
return idx; return -1;` and having `RemoveChildSlot` call it with a `slotIndex < 0`
guard reproduces the reference at 100.00%; `FindChildSlot` itself is also
100.00% (`0x1000E8E0`). Naming recheck: the canonical decorated symbols
`?RemoveChildSlot@CORE_PLAYER@@QAEHPAV1@@Z` and
`?FindChildSlot@CORE_PLAYER@@QAEHPAV1@@Z` confirm both `int __thiscall
CORE_PLAYER::...(CORE_PLAYER *)` signatures; no reference DLL trace string
mentions either method, so the semantic parameter name `other` and loop index `idx` stay.
After recompiling, the linker ICF survivor at `0x10003c60` changed from the
catalogue's `?f2@Entity@@UAEKK@Z` to `?Execute@Entity@@UAEKK@Z`; per the folded
name rule the catalogue marker was updated to `?Execute@Entity@@UAEKK@Z`
(`?f2`, `?Execute` and `?LoadState` fold to the same zero-return stub), keeping
`Implemented 114 / 114`.

## LCORE::SyncLocationToPlayers functional identity (2026-12-22)

REA IDA at `0x10006E20` (267 bytes) confirms the body: negative
`m_selectedPlayer` returns 0; `selected = m_players[m_selectedPlayer]` gets the
72-byte `m_location` copy; child indices 1..7 and slot indices 0..5 are walked,
each non-null player gets the location copy, and when `m_location.type >= 3 &&
(m_location.type <= 6 || m_location.type == 8)` the copied **type** is set to
2. The reference writes `[edx+0x4A8]` (`player->m_profile.location.type`), not
`+0x4AC`, and loads `[ebx+0xEC]` (`m_location.type`) before the `rep movsd`
copy in each iteration, comparing it right after the copy setup. Our old
source wrote the unused guessed field `location.extra` (`+0x44`) instead of
`location.type` (`+0x40`); the struct's trailing field was renamed `unk_44`
(it is only carried by the 72-byte struct copy and no reference body accesses
it). Using `location.type = 2` and a per-iteration `int locType =
m_location.type;` before the assignment gives the reference load order and the
row is now 100.00% (`LCORE::SyncLocationToPlayers`, 0x10006E20; CORE Accuracy
79.22 -> 79.29).

## CORE_PLAYER::RemoveChild functional identity and naming recheck (2026-12-22)

REA IDA/Ghidra at `0x1000E390` (0x55 bytes, `0x1000E390..0x1000E3E4`)
confirms the body: scan `m_children[1..7]` with a running index starting at 1;
if an entry matches `child`, shift the remaining entries down with the
seven-minus-index copy loop, clear `m_children[7]`, and return 0; if the scan
exhausts the seven slots, return 1. The reference loop checks the current slot
at the top with a direct memory compare, increments both the index and pointer,
and branches back while the index is below 8; the not-found path is one shared
epilogue. Our previous `while (childIndex < 8 && m_children[childIndex] != child) ++childIndex;`
followed by a separate `if (childIndex >= 8) return 1;` made VC6 emit an extra
`cmp eax,8; jl` guard and a second return-1 epilogue on the found path
(91.53%). Moving the found path (shift loop, clear, `return 0`) inside the
`while (childIndex < 8)` loop and keeping `return 1` after the loop removes that
guard; the compiled function is now 100.00% (`CORE_PLAYER::RemoveChild`,
0x1000E390; CORE Accuracy 79.29 -> 79.36). Naming recheck: the canonical
decorated symbol `?RemoveChild@CORE_PLAYER@@QAEHPAV1@@Z` confirms `int
__thiscall CORE_PLAYER::RemoveChild(CORE_PLAYER *)`; no reference DLL/trace
string mentions `RemoveChild`, so the semantic parameter name `child` is kept.
`datacmp` stays 76 variables / 0 issues and `verexp` stays empty.

## CORE_IDF::LoadRecord functional identity and naming recheck (2026-12-22)

REA IDA at `0x1000DAB0` (466 bytes) confirms the full body: null `m_file`,
`index >= m_recordCount` and null `m_recordOffsets` early-outs; a cache hit
scan over `m_cacheCount` entries comparing `m_cacheIndices[i] == index` and
copying the cached field block; otherwise `SetFilePointer` to
`m_recordOffsets[index]`, a 4-byte `ReadFile` of `m_fieldCount`, clamp to 32,
the 132-byte-per-field `ReadFile`, then `m_cachedRecord = index` and the cache
write. The reference indexes `m_cache[m_cacheNext]` / `m_cacheIndices[m_cacheNext]`
directly (reloading `m_cacheNext` between the field copy and the index store)
and uses `int next = ++m_cacheNext; if (next >= 32) m_cacheNext = 0;`, matching
the sibling IDF readers. Using the same shape replaces our local `slot` copy
and separate `next = m_cacheNext + 1` store (which put `index` in EBP and
folded the cache-base LEA); the row is now 100.00% (`CORE_IDF::LoadRecord`,
0x1000DAB0; CORE Accuracy 79.57 -> 79.66). Naming recheck: the canonical
decorated symbol `?LoadRecord@CORE_IDF@@QAEHH@Z` confirms `int __thiscall
CORE_IDF::LoadRecord(int)`; no reference DLL/trace string mentions
`LoadRecord` (only the `LCORE::...` trace strings carry signatures), so the
semantic parameter name `index` and field names are kept. `datacmp` stays 76 variables / 0 issues and `verexp` stays empty.

## LCORE::SaveAuto functional identity, naming and residue (2026-12-22)

REA IDA/Ghidra at `0x1000C950` confirms the full body: clear `+0x994`, fetch
the `CORE_ENV` from `m_api->GetGameConfig()`, reject null env, missing
`flags & 0x20`, `m_mode`, empty `m_slots[0].name` and a `dialog_terminal`
entity; destroy/create the second core slot and copy `"empty"` into its name;
`SaveGame("resource\\saves\\autosave.sav")`; capture the full screen sprite;
then create the 116x89 thumbnail sprite, copy its rect, blend it,
`SaveScreenTga("resource\\saves\\autosave.tga")` and release it. The reference
never sets a return value (no `xor eax,eax` on any exit), so the canonical
signature is `void LCORE::SaveAuto()` (`?SaveAuto@LCORE@@QAEXXZ`); the old
`int` declaration emitted a separate zeroing epilogue and a second epilogue
block (91.21). The first `DrawSpriteBlend` call had its middle arguments
swapped; the reference push order is `(0, m_screenTexture, -2, ...)`.
The row is now 100.00% (0x1000C950): the last diff was the order of five prologue
instructions (`push esi`, `mov ecx,[ebx+84]`, `xor ebp,ebp`, `push edi`,
`mov [ebx+994],ebp`), which VC6 `/Ow` (assume cross-function aliasing) changes
along the store/call alias edge. The `i_save.cpp` tail uses
`#pragma optimize("w", on)` from `LCORE::SetPause` onward, which sets that
per-function flag for the reference schedule while leaving earlier functions
such as `LoadGame` untouched; the target flags stay without a global `/Ow`.
Naming recheck: no reference DLL or trace string mentions `SaveAuto`; the
semantic name and no-argument signature are kept and both callers ignore the
result. `datacmp` reports 76 variables / 0 issues and `verexp` stays
empty.

## CORE_DIALOG::FindNextAttribute functional identity (2026-12-22)

REA IDA/Ghidra at `0x1000D0D0` confirms the complete body: null `m_origData`
or `start < 0` returns -1; the loop calls `FindTag(pos, '*', out)`, returns
-1 on a negative result, reads `m_origData[pos + 1]`, returns `pos` for `'T'`
and -1 for `'N'`/`'L'`, otherwise increments `pos`, returns -1 when it goes
negative, and repeats while `pos <= (int)m_dataSize`; all failure paths share
the final `or eax,-1`. The reference has no initial `start <= m_dataSize`
check and a single `FindTag` call at the loop head. A plain `while (pos <= ...)`
emitted an extra top guard (91.18). A plain `do/while` let VC6 `/Og` loop
inversion treat the header `if (pos < 0) return -1` branch as a top-test loop
condition, peeling and duplicating the `FindTag` call (50.00). Guarding the
body with `if (pos >= 0)` and using `while (pos >= 0 && pos <= (int)m_dataSize)`
keeps the early exit branch target inside the loop, prevents the inversion,
and reproduces the reference exactly (100.00%; CORE Accuracy 79.50 -> 79.57,
50 / 114 function rows at 1.0). Naming recheck: the canonical decorated symbol
`?FindNextAttribute@CORE_DIALOG@@QAEHHPAPAD@Z` confirms `int __thiscall
CORE_DIALOG::FindNextAttribute(int, char **)`; no reference DLL/trace string
mentions it, so `start` and `out` stay. `datacmp` stays 76 variables / 0 issues

## LCORE::SetStatusMessage functional identity and naming recheck (2026-12-22)

REA IDA at `0x10004270` (456 bytes) confirms the full body: query
`m_audio->GetMusicProgress` with the 256-byte local buffer, compare the buffer
with `text` via `__strcmpi`, and on mismatch or negative progress take the
`flags & 1` pending path (`m_pendingMessage` copy, flags/timer, clear bit 8 of
a nonzero `m_messageFlags`, `ControlMusic(-1)`), else the active path for
non-null non-empty `text` (zero `flags`: `ControlMusic(0)`, `PlayMusic(text,
0)`, clear `m_message`/flags/timer; nonzero `flags`: copy to `m_message`, set
flags/timer, `ControlMusic(time)` only when `flags & 2`), then clear the
pending triple; empty/null `text` clears only the active triple. The reference
uses `fcomp dword ptr [0.0]` (float constant, not double promotion), and lays
out the `flags` branch with the zero-flags block first (`cmp edx, ebx; jnz`
into the copy block). Writing `progress < 0.0f` and the clean `if (flags == 0)`
/ `else` order reproduces the reference exactly (100.00%;
`LCORE::SetStatusMessage`, 0x10004270; CORE Accuracy 79.66 -> 79.75).
Naming recheck: the canonical decorated symbol
`?SetStatusMessage@LCORE@@QAEXPADHH@Z` confirms `void __thiscall
LCORE::SetStatusMessage(char *, int, int)`; no reference DLL/trace string
mentions `SetStatusMessage`, so the semantic parameter names `text`, `flags`
and `time` stay. `datacmp` stays 76 variables / 0 issues and `verexp`
stays empty.

## LCORE::Tick functional identity and naming recheck (2026-12-22)

REA IDA at `0x10004170` (240 bytes) confirms the complete body: if
`m_message` is empty and `m_pendingMessage` is non-empty with pending flag bit
0 set, query `m_audio->GetMusicProgress(0)`; when the float progress is `>= 1.0`
or `< 0.0`, clear pending flag bit 0, call `SetStatusMessage(m_pendingMessage,
flags, m_pendingMessageTimer)` and return. Otherwise, when `m_message` is
non-empty, subtract `delta` from `m_messageTimer` if `m_messageFlags & 6`,
and when the timer is `<= 0` call `ControlMusic(0)` and `PlayMusic(m_message,
m_messageFlags & 8)`, then clear `m_messageFlags` and `m_message[0]`. The
reference compares with single-precision constants (`fcom dword ptr [1.0]` /
`fcomp dword ptr [0.0]`), so the literals are `1.0f` / `0.0f`. It also masks
`m_pendingMessageFlags` directly with `&= ~1` and passes the reloaded field to
`SetStatusMessage`, which makes VC6 allocate the value in `edi` and emit
`and edi, 0xfffffffe` plus the `mov eax, edi` argument copy. That exact source
form reproduces the reference exactly (100.00%; CORE Accuracy 79.77 -> 79.86,
53 / 114 function rows at 1.0). Naming recheck: the canonical decorated symbol
`?Tick@LCORE@@QAEXH@Z` confirms `void __thiscall LCORE::Tick(int)`; no
reference DLL/trace string mentions `Tick`, so `delta` stays. `datacmp` stays 76 variables / 0 issues and `verexp` stays empty.

## CORE_ACTION::ParseLocation functional identity and naming recheck (2026-12-23)

REA IDA/Ghidra at `0x10003680` (300 bytes) confirms the complete body: locate
the first `.` (keeping `dot == 0` when the text starts with one), terminate
the name at that separator, copy it into `out->name`, then assign `out->type`
0..8 when the suffix case-insensitively equals `void`, `ship`, `street`,
`tavern`, `store`, `shipyard`, `townhall`, `reflection` or `fort`; all exits
return 1. The reference keeps `text` in `ebx` and `dot` in `edx`, and reuses
`ebx` for `&text[dot + 1]` after the inlined `strcpy` length scan; an explicit
local `tail` before `strcpy` made VC6 allocate `text` to `edi` and `dot` to
`eax` (85.13%). Using `&text[dot + 1]` directly in the nine `_strcmpi` calls
reproduces the reference instructions and registers exactly (100.00%;
`CORE_ACTION::ParseLocation`, 0x10003680; CORE Accuracy 79.86 -> 79.99).
Naming recheck: the canonical decorated symbol
`?ParseLocation@CORE_ACTION@@QAEHPAUCORE_LOCATION@@PAD@Z` confirms
`int __thiscall CORE_ACTION::ParseLocation(CORE_LOCATION *, char *)`; no
reference DLL string mentions `ParseLocation`, so the semantic parameter names
`out` and `text` stay. `datacmp` stays 76 variables / 0 issues and
`verexp` stays empty.

## CORE_DIALOG::Load functional identity (2026-12-23)

REA IDA/Ghidra at `0x1000CCF0` confirms the complete body: null file name -> 0;
`strcpy` into `m_fileName`, `CreateFileA`/`GetFileSize`/`ReadFile`/`CloseHandle`
error paths, two `malloc` buffers (`m_origData`, `m_editData`), copy into
`m_editData`, zero every `'>'`, then the same node-search shape as the sibling
`DT_TEXT::LoadFile` (`index = 0`, first `FindTag(index, 'N', &node)`, guarded
`while (pos >= 0)` whose backedge only exists in the unreachable non-first
branch, and `Parse(node)` on the first iteration); all exits return 1 after
opening. The reference `Load` and `DIALOG_TERMINAL` `DT_TEXT::LoadFile`
(0x10003A70, matching 1.0) have identical filter/search instructions, including
the `[ecx + eax]` `m_editData[i]` addressing and the `test esi, esi` node-search
loop; reproducing it needs the direct member filter loop, and the `e_dialog.cpp`
per-file `/Ow` flag emits the reference schedule. Naming recheck: the
canonical symbol `?Load@CORE_DIALOG@@QAEHPBD@Z` confirms
`int __thiscall CORE_DIALOG::Load(const char *)`; no reference string anchors
the parameter, so `fileName` stays. Row is now 100.00% (0x1000CCF0); CORE
Accuracy 80.12% with 55 / 114 rows at 1.0; `datacmp` stays 76 variables / 0 issues and `verexp` stays empty.

## CORE_PLAYER::SetChildSlot functional identity and naming recheck (2026-12-23)

REA IDA at `0x1000E810` (118 bytes) confirms the body: null `other` returns 3;
`slotIndex = other->m_slot` (`+0xA3C`) is rejected when `< 0 || >= 6`;
`oldChild = m_slots[slotIndex]` (`+0xA40`), and when non-null the body scans
`m_slots[0..5]` for it and clears the matching entry; then it stores `other`
into `m_slots[slotIndex]`, writes `0` to `other->m_profile.location.type`
(`+0x4A8`) and returns 0. The reference scan is the inlined `FindChildSlot`
helper followed by its `idx >= 0` guard (`test eax,eax; jl`), with the
exhausted loop jumping straight to the store (the constant-folded -1 result).
Our source had a separate `while (oldIndex < 6 && *scan != oldChild)` loop
plus `oldIndex < 6`, which emitted `cmp eax,6; jge` and reordered the pointer
increment. Replacing the scan with `int oldIndex = FindChildSlot(oldChild); if
(oldIndex >= 0) m_slots[oldIndex] = 0;` reproduces the reference exactly
(100.00%; `CORE_PLAYER::SetChildSlot`, 0x1000E810). Naming recheck: the
canonical decorated symbol `?SetChildSlot@CORE_PLAYER@@QAEHPAV1@@Z` confirms
`int __thiscall CORE_PLAYER::SetChildSlot(CORE_PLAYER *)`; no reference
DLL/trace string mentions `SetChildSlot`, so the semantic parameter name
`other` is kept. CORE Accuracy is 80.27% with 56 / 114 rows at 1.0;
`datacmp` stays 76 variables / 0 issues and `verexp` stays empty.

## LCORE::LoadInterface functional identity and residue (2026-12-23)

REA IDA/Ghidra at `0x10007150` (`0x10007150..0x100078a4`, 1875 reference
bytes) confirms the complete body and both exception scopes: the start
message 42, optional `SetPause(0)`, `ENGINE_CONFIG` view/ChangeMode, an
inner `try/catch` around `m_audio->ControlSound(-1, 0)` whose handlers log
`g_soundName` (`"sound"`, the reference's only use of that string), the
`_strcmpi(logic_name, "cinema") == 0` cursor/music branch with the
cinema fallthrough layout, initial screen sprite, reuse path messages
2001/23/14, guarded loading screen (`if (g_loadingScreenPath)`), new core
slot, `GetScreenSize`/interface descriptor, AddCamera/CreateEntityDefault/
SetControlledEntity/GetEntity player hookup, messages 19/2001/14/23, and
return 0/1 paths.  Source fixes made for the reference shapes: inner
sound try/catch and log strings, `_strcmpi(...) == 0` branch order, single
`iface` local reused for the new interface (null check on the slot before
the local assignment), direct `desc.node` access (no extra `node` local),
the `g_loadingScreenPath` guard, and the `LONG right` / explicit rect-copy
sequence.  The canonical decorated symbol
`?LoadInterface@LCORE@@QAEHPAD0@Z` and trace string
`"LCORE::LoadInterface(char * logic_name,char * sub_name)"` confirm
`int __thiscall LCORE::LoadInterface(char *, char *)` and both parameter
names; no rename was needed.  Row is 84.67% (CORE Accuracy 80.27 ->
80.46, Implemented 114 / 114, `datacmp` 76 variables / 0 issues, `verexp`
empty).  Remaining residue is compiler frame/register shape only: the
reference frame is `0x1e4` vs ours `0x1c8` (the reference has a 16-byte
`screenRect` local write sequence plus 12 bytes of unaccessed frame slots
between `fullRect`/`rect` and before the vtable spill, and its name-hash
scope order places the `screenRect`/`screen`/`fullRect`/`rect`/`src`/`right`/
`tex` groups at different offsets); our descriptor zero constant is kept
in `edi` (`xor edi,edi`) while the reference materializes zeros in
`edx/eax/ecx` after the inline `strcpy`, so `windowId` stays in `eax`
instead of `edi` and several downstream `test` vs `cmp`/reload choices
differ; and our `return 1` emits its epilogue inline before the catch
functlets while the reference jumps to the shared epilogue after them.
The message-call tail is merged in both (`jmp` from the reuse path to
the new-path tail).  Adding unused locals solely to reserve the reference
frame gaps or forcing the epilogue shape violates the AGENTS dummy-local
rule, so the clean functional-identity source is kept at 84.67%.

## LCORE::LoadInterface compiler frame alignment (2026-12-27)

Rechecked the IDA/Ghidra body at `0x10007150` and the compiler sources
(`c2/regalloc`, `c2/frame`, `c1xx/declarations/hash_scope_emit_il.c`).
The reference frame is ordered by C1XX name-hash buckets plus C2 inline
expansion: `renderSize` (bucket 0), `iface` (bucket 0), the 16-byte
`screenBounds` rect (bucket 5), `view` (bucket 5), `coreDesc` (bucket 12)
and `windowId` (bucket 14) occupy the reference `-0x18`..`-0x18c` slots,
and all catch/throw slots and the first inlined sprite helper's
`screen`/`fullRect` pair land at the reference `-0x190`..`-0x1b4` offsets.
The initial sprite block and guarded loading block are now the semantic
inlined helpers `ShowScreenSprite` and `ShowLoadingScreen`, which reproduce
the reference's post-catch helper-local allocation; `screenBounds` is
filled from `renderSize` and used for `coreDesc.rect`, reproducing the
reference dead-rect write sequence without an unused dummy local.  Row is
84.19% (`LCORE::LoadInterface`, `0x10007150`; CORE Accuracy/Progress 98.88%,
Implemented 114 / 114, canonical `--nolib` report regenerated).
Residue is compiler tie-break/placement only: the reference frame is
`0x1e4` vs ours `0x1d8` because of three unreferenced 4-byte helper slots
before `rect`, between `src`/`rightEdge` and after `texture`; the zero
constant is held in `edi` across the descriptor block instead of the
reference `edx`/`eax`/`ecx` split (so `windowId` spills instead of living
in `edi`, several `push 0`/`test` vs `push edi`/`cmp` forms differ, and the
reuse-path tail does not sink into the new-path tail); the inlined loading
helper's `rect`/`src`/`rightEdge`/`texture` offsets are 4/8 bytes higher and
the vtable-spill temp is `-0x1e4` vs `-0x1f0`; and the `return 1` epilogue
sits inline before the catch funclets instead of the shared post-funclet
epilogue.  Adding unused locals to fill the three helper slots would
violate the dummy-local rule, so the clean source keeps this residue.

## CORE_PLAYER::UpdateExperience functional identity and naming recheck (2026-12-23)

REA IDA at `0x1000E410` (352 bytes) confirms the full body: add the delta
in-place to `m_profile.experience` (`+0x1D0`), derive the rank by walking the
3000-first, `*1.92f` truncated experience steps while `remaining > 0`,
promote `rankNum` (`+0x1CC`) and set `m_levelUpPending` (`+0x88`), compute
`m_nextRank` (`+0x84`) through the 0/3000/step loop, award 5/4/3 skill points
by the `m_block.flags` (`+0x864`) bits, set `m_block.level` (`+0x860`) with
the floor at 0, and propagate half the delta to `m_parent` (`+0x128`) until
the player flag (`+0x1C4`) or a null parent. The reference shape identified
two source forms: the experience update is `cur->m_profile.experience +=
delta; int remainingXp = cur->m_profile.experience;` (keeps the sum in
`ecx`, with `eax` free for the 3000 constant), the rank loop is `while (1)`
with `if (remainingXp <= 0) break;` (MSVC peels `for (;;)` but not
`while (1)`), and the rank table loop checks `rankIndex == 0` first. Row is
now 100.00% (`CORE_PLAYER::UpdateExperience`, 0x1000E410; CORE Accuracy
80.82 -> 81.00, 61 / 114 rows at 1.0, `datacmp` 76 variables / 0 issues).
Naming recheck: the canonical decorated symbol
`?UpdateExperience@CORE_PLAYER@@QAEHH@Z` and plan decision 12 confirm
`int __thiscall CORE_PLAYER::UpdateExperience(int delta)`; no reference
string overrides the name or parameter.

## LCORE::FindPlayerByLocation functional identity and naming recheck (2026-12-23)

REA IDA/Ghidra at `0x1000BF90` (107 bytes) confirms the body: return 0 when
`m_playerCount <= 0`; walk `m_players[0..m_playerCount)`, skip entries whose
`m_profile.isPlayer == 1`, skip zero location types, require
`loc->type == player->m_profile.location.type` and
`_strcmpi(loc->name, player->m_profile.location.name) == 0`, then return the
matched `m_players[index]`; return 0 after the loop. The reference loop has a
single bottom compare and one shared failure epilogue. Our separate `for (;;)`
plus `if (++playerIndex >= m_playerCount) return 0;` emitted an extra jump
and a second zero-return block (79.01%). Replacing it with a plain
`for (int playerIndex = 0; playerIndex < m_playerCount; ++playerIndex)` and
`return m_players[playerIndex]` inside the match reproduces the reference
exactly (100.00%; CORE Accuracy 81.19 -> 81.37, 63 / 114 rows at 1.0).
Naming recheck: the canonical decorated symbol
`?FindPlayerByLocation@LCORE@@QAEPAVCORE_PLAYER@@PAUCORE_LOCATION@@@Z`
confirms `CORE_PLAYER *__thiscall LCORE::FindPlayerByLocation(CORE_LOCATION *)`;
no reference string mentions the method, so `loc` and the semantic field names
stay. `datacmp` stays 76 variables / 0 issues; `verexp` stays empty.

## CORE_IDF::FindRecord functional identity and naming recheck (2026-12-23)

REA IDA at `0x1000DC90` (127 bytes) confirms the body: clear `m_queryRecord`,
scan records while `recordIndex < m_recordCount` (unsigned), call
`LoadRecord(recordIndex)`, scan fields while `fieldIndex < m_fieldCount`, match
`_strcmpi(fieldName, m_fields[fieldIndex].name) == 0` and
`_strcmpi(m_fields[fieldIndex].value, fieldValue) == 0`, set
`m_queryRecord = recordIndex` and return it, else return -1. The reference
shapes the two loops as plain unsigned `for` loops (entry `cmp/jbe` on
`m_recordCount`, `test/jbe` on `m_fieldCount`, single bottom compare per loop)
and swaps the second `_strcmpi` arguments to `(value, fieldValue)`. Rewriting
the old manual `for(;;)`/`break`/post-loop `i < m_fieldCount` shape to the
sibling `SHIP_IDF::FindRecord` loop form reproduces the reference exactly
(100.00%; `CORE_IDF::FindRecord`, 0x1000dc90; CORE Accuracy 81.37 -> 81.56,
64 / 114 rows at 1.0, `datacmp` 76 variables / 0 issues). Naming recheck: the
canonical decorated symbol `?FindRecord@CORE_IDF@@QAEHPBD0@Z` confirms
`int __thiscall CORE_IDF::FindRecord(const char *, const char *)`; no reference
DLL/trace string mentions the method, so the semantic parameter names
`fieldName` and `fieldValue` stay.

## LCORE::Init functional identity and residue (recheck 2026-12-27)

REA IDA/Ghidra at `0x10003D80` confirms the complete 1004-byte body;
reccmp measures `LCORE::Init` at 94.47% with a 997-byte recomp. Every
instruction matches except the reference's write-only
`mov dword ptr [ebp-0x38], 0` after the `m_location` copy (`0x10003fbc`), plus
the frame/slot shape. Reference frame is `0x34` vs ours `0x2c`: reference has
an unreferenced front-end slot at `-0x14`, `i` `-0x18`, `env` `-0x1c`, `path`
`-0x20`, catch `e` `-0x24`, new temp `-0x28`, delete temps `-0x2c`/`-0x30`,
throw temp `-0x34`, write-only zero C2 slot `-0x38`, bottom slack `-0x3c`,
strcpy spill `-0x40`; ours has `path` `-0x14`, `i` `-0x18`, `env` `-0x1c`,
`e` `-0x20`, new temp `-0x24`, delete temps `-0x28`/`-0x2c`, throw temp
`-0x30`, slack `-0x34`, strcpy spill `-0x38`. A `/Bk` IL dump of
`f_lcore.cpp` confirms C1XX emits only the scope/bucket-ordered front-end
locals (`path` bucket 3, `i` bucket 9, try-scope `env`, catch `e`), while the
`m_location` copy is a direct `asg b72`/`rep movsd` with no `ctemp`; the
reference's extra `-0x14` front-end slot and the post-throw write-only zero
temp are therefore not produced by any clean source form here. A probe with
`int probe = 0;` in the try block emits the same 7-byte zero store and restores
the 1004-byte size, but places `probe` at `-0x20` and still leaves frame
`0x30`; adding the unreferenced local/zero-store locals would be the forbidden
dummy locals (same rule as `LAND_SECTOR::LoadLocation`), so the clean source
is kept. Naming recheck: the canonical decorated symbol
`?Init@LCORE@@UAEKPAX@Z` confirms `dword __thiscall LCORE::Init(void *)`; no
reference string overrides it. Fresh measurement 2026-12-27: `LCORE::Init`
94.47%, CORE Accuracy/Progress 97.91%, Implemented 114 / 114, `.text`
`0x155aa` bytes on both sides.

## CORE_ACTION::CORE_ACTION functional identity and naming recheck (2026-12-23)

REA/reccmp at `0x10001000` (53 bytes) confirms the body: construct the
`CORE_DIALOG m_dialog` member at `+0x130`, zero `m_api` (`+4`),
`m_dispatch` (`+8`), `m_interfaceValue` (`+0x12C`) and `m_logEnabled`
(`+0x20`), set `m_window` (`+0x128`) and `m_msgTerminal` (`+0x10`) to `-1`,
store the vftable, and return `this`. The reference keeps both constants live
(`xor eax, eax` / `or ecx, -1`) across the zero stores and emits the `-1`
stores in `m_window` then `m_msgTerminal` order. Placing the `m_window = -1`
assignment before `m_logEnabled = 0` reproduces that sequence exactly
(100.00%; `CORE_ACTION::CORE_ACTION`, 0x10001000; CORE Accuracy 81.73 ->
81.95, 65 / 114 rows at 1.0, `datacmp` 76 variables / 0 issues, `verexp` empty).
Naming recheck: the canonical decorated symbol `??0CORE_ACTION@@QAE@XZ`
confirms the `__thiscall` constructor and member names come from `CORE.h`;
no reference string mentions the constructor.

## CORE_PLAYER::AddChild functional identity and naming recheck (2026-12-23)

REA/reccmp at `0x1000E2D0` (0xAF bytes) confirms the body: null `child`
returns 3; scan `m_children[1..7]` (`+0x130`) from slot 1 and return 2 when
the loop exhausts; otherwise capture `oldParent = child->m_parent`
(`+0x128`), store `m_children[slot] = child`, detach `child` from `oldParent`
when non-null by scanning `oldParent->m_children[1..7]` for it, shifting the
remaining entries down and clearing `oldParent->m_children[7]` (`+0x148`),
then write `child->m_parent = m_children[0]` and return 0. The reference
compiles as one body with the `oldParent->RemoveChild(child)` helper inlined
(the ignored return still yields the two return-0 tails and the
`jz` oldParent-null path into the found tail). Expressing the body that way
with the outer slot scan as the reference's `while (slot < 8)`/found
`if (!m_children[slot])` block reproduces the reference byte-for-byte
instruction sequence, including the deferred `push edi` at the found block
(100.00%; `CORE_PLAYER::AddChild`, 0x1000E2D0; CORE Accuracy 81.95 ->
82.17, 66 / 114 rows at 1.0, `datacmp` 76 variables / 0 issues, `verexp` empty).
Naming recheck: the canonical decorated symbol
`?AddChild@CORE_PLAYER@@QAEHPAV1@@Z` confirms `int __thiscall
CORE_PLAYER::AddChild(CORE_PLAYER *)`; no reference DLL/trace string
mentions `AddChild`, so the semantic parameter name `child` is kept.

## CORE_IDF::FindKey functional identity and naming recheck (2026-12-23)

REA IDA at `0x1000DD10` (81 bytes) confirms the body: reject a null
`m_recordKeys`; compute `hash = 0` while `key[i]` by adding the sign-extended
character and `hash << i`; load `m_recordCount` and reject `<= 0`; scan
`m_recordKeys[0..count)` for the matching hash and return the index, otherwise
return -1. The reference hash loop is a plain `for (i = 0; key[i]; ++i)` with
`hash += key[i]; hash += hash << i;` (carrying the next character in `al` is
the compiler result, not source), and the lookup is a plain counted `for` loop
returning the index directly. Replacing the previous carried-`char`/`while`
source with those two plain loops reproduces the reference instruction
sequence byte-for-byte (100.00%; `CORE_IDF::FindKey`, 0x1000dd10; CORE
Accuracy/Progress 84.93 -> 85.25, 72 / 114 function rows at 1.0, `.text`
parity `0x14f9a`, `datacmp` 76 variables / 0 issues). Naming recheck: the
canonical decorated symbol `?FindKey@CORE_IDF@@QAEHPBD@Z` confirms
`int __thiscall CORE_IDF::FindKey(const char *)`; no reference DLL/trace
string mentions the method, so the semantic parameter name `key` is kept.

## LCORE::LoadSublevel functional identity and residue (2026-12-27)

REA IDA/Ghidra at `0x10007F00` (1214 bytes) confirms the complete body: start
message 42/`LoadSublevelStart`, `ENGINE_CONFIG` view (`changeFlags=0x10`,
`clearScreen=0`) via `ChangeMode`, save `m_mode`, stop sound/music, pending
music replay, `m_mode=2`, `SetupCursor(2,0)`, the old `m_slots[m_mode].iface`,
`GetGameConfig` CORE_ENV test (`unk_000[20] & 1` -> `SetRenderState(2,2)`),
guarded `loading0.tga` sprite load/rect/blend/release, destroy/create slot core
and interface checks, `strcpy(m_slots[m_mode].name, logic_name)`, shader
creation and message 13 (`lll`, `1,1,5000`), window creation/controlled entity,
first node player hookup (guarded by `m_selectedPlayer >= 0`), message 14,
reload the interface from `m_slots[m_mode].iface`, message 2001 with
`sub_PTR`, second node hookup (unguarded `m_selectedPlayer`), world state,
frame flags, end message 42, and the two catch handlers (including the normal
path's EH state reset before returning 1).  Source fixes made for the reference
shapes: `m_slots[m_mode]` instead of constant-folded `m_slots[2]`, restored the
`g_loadingScreenPathSublevel` guard, dropped the env null check (reference
tests `env->unk_000[20]` directly), reused one node local and kept the second
hookup as `if (coreNode)` only, reloaded the interface after message 14, and
moved `return 1` after the catch blocks so VC6 emits the reference
`mov dword ptr [ebp-4], -1` on the normal try exit.

Naming recheck: the canonical symbol `?LoadSublevel@LCORE@@QAEHPADPAVPLAYER@@@Z`
and reference trace string
`"LCORE::LoadSublevel(char * logic_name,PLAYER * sub_PTR)"` confirm
`int __thiscall LCORE::LoadSublevel(char *, PLAYER *)` and both parameter
names; no reference string names the locals.  Local names now follow the
copy-pasted LoadMain naming (`settings`, `coreInterface`, `view`,
`shaderWidget`, `coreNode`, `resultNodeHandle`): C1XX's name hash
(`c1xx/lexer/name_intern.c`, `hash = hash*4 + (hash>>4) + c`;
`c1xx/declarations/hash_scope_link.c`, bucket `hash16 & 0xf`; ascending
buckets in `hash_scope_emit_il.c`) puts settings/coreInterface/view in buckets
0/2/5, so the try-scope order matches the reference `-0x14`/`-0x18`/`-0xFC`
slots.  The `rect = src` copy is replaced by the reference explicit
`LONG right = src.right;` / field-copy sequence shared with LoadInterface and
LoadMain, which restores the 9-instruction block and its dead `right` stack
store and equalizes every branch displacement.  Row is now 92.90%
(LoadSublevel 0x10007f00; CORE Accuracy 98.00 -> 98.03, Progress 98.00 ->
98.03, Implemented 114 / 114, `datacmp` 76 variables / 0 issues, `verexp`
empty, vtables 100%).  Remaining residue is stack-frame placement only: the
reference frame is `0x24c` vs our `0x134`, with an unaccessed 0x108-byte local
block after `view` plus 4-byte unreferenced slots, pushing every local after
`view` (node, nodeHandle, shader, catch `e`, throw temp, rect/src/right/tex and
the inlined-strcpy temp) to `-0x208..-0x258` beyond this frame.  Compiler-source
check: `c2/ir/fe_symbol_assign_frame.c` calls `frame_alloc_local` for every
emitted auto local (`c2/ir/frame_alloc_local.c`) and probes confirm
unreferenced locals still reserve slots, so the reference gaps are original
unused source declarations; adding unused locals to reproduce the frame gap
would violate the AGENTS dummy-local rule, so the clean functional-identity
source is kept.

## LCORE::LoadMain functional identity and residue (2026-12-23)

REA IDA/Ghidra at `0x100078B0` (1612 bytes) confirms the complete body: start
message 42/`LoadMainStart`; selected-player state reset plus guarded
`GetGameConfig` block; saved `m_mode`, `ENGINE_CONFIG` view
(`changeFlags=0x10`, `clearScreen=0`) through `ChangeMode`; sound stop, pending
music replay, screen-texture release, `m_mode=0`, `SetupCursor(3,0)`, initial
`m_slots[m_mode].iface` and unguarded CORE_ENV render-state test; guarded
`loading0.tga` sprite load/rect/blend/release; `DestroyCore`/`CreateCore` and
slot interface handle checks; `m_slots[m_mode]` name copy, shader creation and
message 13 (`lll`, `1,1,2000`); location copy from the selected player; window
creation, controlled-entity call and first node player hookup; messages
14/2009/3000/516; interface-data cleanup; optional quest loop; `LoadCharacters`;
message 23 ready; world/frame state; `GetLocationText`/`wsprintfA`/log tail
and end message 42; the explicit `m_slots[0].iface` accesses on the three
`g_action` calls; and both catch handlers with the normal path returning 1
after them.  Source fixes made for the reference shapes: index `m_slots` by
`m_mode` (keeping `m_slots[0]` only on the three `g_action` calls), use one
`settings` (`CORE_ENV *`) local and write the selected player block through
`m_players[...]` directly, drop the second null check, restore the
`g_loadingScreenPathMain` guard around the loading sprite, copy the rectangle
through a `LONG right` temp, and move `return 1` after the catch handlers so
VC6 emits the reference EH-state reset.  The canonical symbol
`?LoadMain@LCORE@@QAEHPAD0@Z` and reference trace string
`"LCORE::LoadMain(char * logic_name,char * sub_name)"` confirm
`int __thiscall LCORE::LoadMain(char *, char *)` and both parameter names; no
function/parameter rename was needed.  Local names are semantic and aligned to
the C1XX front-end frame order (`fe_symbol_assign_frame`/`assign_temp_homes_in_reference_order`):
C1XX emits each scope's locals in identifier-hash bucket order, and `/GX-`
functions take the FE-assigned offsets, so `settings` (0) -> `-0x14`,
`coreInterface` (2) -> `-0x18`, `view` (5) -> `-0xFC`, `locationDisplay` (9),
`shaderWidget` (11), `coreNode` (14, at the reference node slot `-0x208`),
then inner-scope `tex`/`rect`/`right`/`src` and catch `e`.  Row is 95.26%
(Implemented 114 / 114, `datacmp` 76 variables / 0 issues, `.text` parity
`0x155aa` both sides).  The 21 remaining operand diffs are stack-slot offsets
only: the reference frame `0x344` vs ours `0x230` has an unaccessed 0x108-byte
FE local plus two unaccessed 4-byte holes seen in `LoadSublevel`, which shift
the deeper reference locals (`locationDisplay`/`shaderWidget`/`e`/`rect`/`src`/
`right`/`tex` are at `-0x30C..-0x348` in the reference, beyond this frame's
`-0x238` depth); every instruction sequence, call, guard, handler and branch is
present and identical.  Adding unused locals to reproduce the reference frame
gap would violate the dummy-local rule, so the clean functional-identity source
is kept.

## LCORE::RestoreGameState functional identity and signature recheck (2026-12-23)

REA IDA/Ghidra at `0x10009FF0` (1048 bytes) confirms the body: construct the
local `CORE_IDF`, clear `m_sequenceTimer`/`m_returnToMenu`, `DeleteFileA` the
default quest file, zero `g_marqueStates` before setting `[0]=0`, `[2]=0`,
`[1]=2`, `[3]=2`, `[4]=1`, copy every matching dialog `.d` file from
`RESOURCE\INI\DIALOGS` to `RESOURCE\DIALOGS`, `ClearGameData`, clear
`m_prevLocation.type`, free `m_interfaceData`, release all scripts, reset
`m_scriptCount`, `LoadCharacterFiles`, open `story_lines.idf` and for every
`name` field append `.ql` and `LoadQuest(..., 1)`, close the IDF, copy the
selected player's `location` (`m_location`), then run the type switch (1 =
sea_sector, 2..6 = land_sector, 8 = boarding; set quest-check/state and the
cinema flags). The reference has no return-value materialization and all
callers ignore the result, so the canonical signature is `void __thiscall
LCORE::RestoreGameState()` (`?RestoreGameState@LCORE@@QAEXXZ`); no reference
string mentions the method, the name stays and the catalogue symbol was
updated. Source fixes matching the reference shapes: `memset(g_marqueStates,
0, sizeof(g_marqueStates))` before the five stores; a single function-scope
loop index with one `script` pointer local and no redundant outer
`m_scriptCount > 0` guard; no `name` null check before `*name`; the reference
`.rdata` literal `".ql"` at `0x1001A080` in this function (the separate
`g_questListExtension` global at `0x10019BC0` is used by `ProcessMessage`);
and the reference array-address guards around the sea/land/boarding menu name
copies. Row is now 100.00% (`LCORE::RestoreGameState`, 0x10009FF0; CORE
Accuracy 82.76 -> 83.01, 68 / 114 rows at 1.0, `.text` parity `0x14fda`,
`datacmp` 76 variables / 0 issues, `verexp` empty).

## LCORE::SetPause functional identity and naming (2026-12-23)

REA IDA at `0x1000C690` (377 bytes) confirms the full body: `pause != 0`
sets `m_paused = 1` and `m_fadeLevel = 0.0f`, formats `g_eventText[2]`, and
sends the `message_terminal` message `14` with `"s"` and the formatted
length/text through `FindEntityByName`/`VAPI_SEND_MESSAGE_OF`; the unpause
path formats `g_eventText[3]`, uses `g_unpauseTerminal`, sets
`m_fadeLevel = 1.0f` and `m_paused = 0`. Both paths call
`m_api->GetSetTimeScale(m_fadeLevel, 0)` and then set/clear bit `0x80` on
`m_selectedPlayer`'s state flags. The reference never materializes a return
value, so the canonical signature is `void __thiscall LCORE::SetPause(int)`
(`?SetPause@LCORE@@QAEXH@Z`); both callers ignore the result. The interface
pointer is re-read from `m_slots[0].iface` for the cdecl `Send_Message`
argument instead of being cached in a local, which also removes the extra
callee-saved register. Row raw matching is now 100.00% (`LCORE::SetPause`
0x1000C690): the last diff was the order of the two stores `m_fadeLevel = 1.0f`
and `m_paused = 0` around the `GetSetTimeScale` argument pushes. VC6's
`#pragma optimize("w", on)` (`c1/preprocessor/pragma_dispatch.c` case 0x15 sets
the per-function flag consumed by `opt_unpack_optimize_flags`) reproduces the
reference order; placing it before `LCORE::SetPause` scopes it to the tail of
`i_save.cpp` (also closing `SaveAuto` at 100.00) without regressing `LoadGame`
as a whole-file `/Ow` does. The target flags remain without `/Ow`. `.text`
parity is `0x155ca` on both sides.

## LCORE::SetStoryLineQuest functional identity and naming recheck (2026-12-23)

REA IDA at `0x100090F0` confirms the full body: set `m_questCheckPending = 1`,
format `fileName` as `"%s.ql"` from `story_name`, search `m_scripts[]` for a
case-insensitive `m_fileName` match, return 0 when none matches, then
`LoadRecordByName(quest_name)` on the found script.  If the current record is
below `m_recordCount`, load `m_recCommand` through `g_action.LoadAction`, trace
`g_setStoryQuestFormat`, and while `m_questCheckPending` is set call
`g_action.SetInterface(..., 5000)` and loop `CheckQuests()` until
`m_questAdvanced` clears, then clear `m_questCheckPending`; otherwise trace
`g_storyClosedFormat`.  Both success paths return 1; the `catch`/`catch(...)`
handlers log through `g_log` and rethrow.

The reference search codegen comes from an inlined search helper returning the
matched index or `-1`: a static `FindScriptByName(LCORE *, const char *)`
in the translation unit is expanded by `/Ob2` into the reference loop and
yields the exact prologue, loop/exit stores, frame layout and register roles
(`xor ebx,ebx`, `edi` loop/index, `[ebp-0x124]` loop slot, `[ebp-0x14]`
result slot).  The query comparison is `if (index < 0) return 0;` and the
closed-record branch returns 1 early from the `try` block, with the final
`return 1;` after the catches matching the reference shared epilogue.  Row is
now 100.00% (`LCORE::SetStoryLineQuest`, 0x100090F0; CORE Accuracy 83.81%,
Progress 83.81%, 114 / 114 implemented, 77 rows at 1.0).  Naming recheck: the
canonical decorated symbol `?SetStoryLineQuest@LCORE@@QAEHPAD0@Z` and trace
string `"LCORE::SetStoryLineQuest(char * story_name, char * quest_name)"`
confirm `int __thiscall LCORE::SetStoryLineQuest(char *, char *)` and both
parameter names; the inlined helper is not named by any reference string and
keeps the semantic name `FindScriptByName`.  `.text` parity is `0x14fda` on
both sides, `datacmp` stays 76 variables / 0 issues and `verexp` stays empty.

## LCORE::OpenDialogTerminal functional identity and naming (2026-12-26)

REA IDA at `0x10008C00` (434 bytes) confirms the complete body: load
`iface = m_slots[m_mode].iface` first, reject `m_selectedPlayer < 0`, scan
`m_players[0..m_playerCount)` for the `player` argument (the loop guard also
covers an empty player table), reject a missing player, reject
`FindEntityByName("dialog_terminal", 0) > 0`, create the 512-width dialog
terminal window, send message 32, format `resource\dialogs\%s_%s` from the
player profile name and dialog into `NewFileName`, truncate the trailing `.d`
via `strlen - 2`, send message 8 with arg type `s` and length+1 (on failure
send command 12 for a positive window, clear `m_dialogWindow = -1` and return
0), send message 6 with arg type `l`, `SetupCursor(1, 0)`, play the player
profile name on `m_audio` and return 1.  Source alignment: initialize `iface`
before the selected-player guard (the reference loads the slot before testing
`m_selectedPlayer`), drop the redundant explicit `m_playerCount <= 0` guard,
compare `player == m_players[i]`, and index `m_players[playerIndex]` directly instead
of caching a `CORE_PLAYER *p` local; the local `p` kept the repeated
`m_profile.name` address live in `ebp` across the calls.  Naming recheck:
canonical symbol `?OpenDialogTerminal@LCORE@@QAEHPAVCORE_PLAYER@@@Z` confirms
`int __thiscall LCORE::OpenDialogTerminal(CORE_PLAYER *)`; no reference
DLL/trace string names the parameter, so `player` stays.  Row is 100.00%
(0x10008C00).  The last residue was scheduling order: the reference issues the
vtable load (`mov edx,[ebx]`) before the first inline `strlen` scan and the
final `push NewFileName` after the scan address setup, while the baseline
build issued the push before the scan and the load after the store.
`#pragma optimize("w", on)` around `LCORE::OpenDialogTerminal` reproduces the
reference order exactly, and `#pragma optimize("", on)` after the function
restores the command-line optimization word for the following functions
(a `"w", off` pragma leaves the altered flag set for later functions and
regresses LoadQuest/AdvanceStoryLine/SetStoryLineQuest/HandlePlayerDeath/
CheckMarques).  The target flags stay without a global `/Ow`.  CORE Accuracy
98.14%, Progress 98.14%, Implemented 114 / 114, 93 / 114 function rows at 1.0,
`datacmp` 76 variables / 0 issues, `verexp` empty, `.text` parity `0x155ca`.

## LCORE::~LCORE functional identity and residue (2026-12-23)

REA Ghidra/IDA at `0x10003B50` (252 bytes, `0x10003B50..0x10003C4C`) confirms
the complete destructor body: rebind the `LCORE` vtable, delete every
`m_players[i]` (`m_players` and `m_playerCount` guards), free `m_players` and
clear it, free/clear `m_interfaceData`, run the plain `m_scriptCount` for-loop
over `m_scripts[i]` calling `FreeBuffer` then `operator delete`, reset
`m_scriptCount`, release negative-filtered `m_screenTexture`, and release the
three non-negative `g_loadingTextures[i]`.  Canonical symbol
`??1LCORE@@UAE@XZ` confirms `LCORE::~LCORE()`; no reference string names it.

Source fixes to the reference shape:
- split the `m_players` deletion loop and `free(m_players)` into two guarded
  blocks with `m_players = 0;` unconditionally after them;
- use one function-scope `int i` shared by the player, script and loading
  loops, and remove the redundant outer `if (m_scriptCount > 0)` guard so the
  plain for-loop emits the reference `cmp [m_scriptCount], ebx; jle` and the
  reference `ebx` zero/loop-counter, `ebp` script-pointer roles (including the
  late `push ebp`/`pop ebp` around the script loop);
- keep `NewFileName` and `g_defaultIniValue` in `z_globals.cpp`, but move the
  class-typed `g_controls` and `g_action` definitions to a separate
  `zz_globals.cpp` linked after it.  VC6 gives a TU `.bss` the alignment of its
  largest object: class objects force 8-byte alignment and inserted a 4-byte
  gap after `0_data.cpp`'s `g_loadingTextures` (which already ends the
  `0_data.cpp` contribution and is followed by `NewFileName` in address order
  only when the next contribution starts immediately).  With `z_globals.cpp`
  holding only plain `char` arrays its `.bss` aligns to 4 bytes and starts at
  `g_loadingTextures + 12`, so `NewFileName` is adjacent to it and the loop-end
  immediate resolves to `NewFileName` on both sides.  `datacmp` remains 76 variables / 0 issues

Row is now 98.78% (81/82 instructions; up from 67.48).  The only remaining
instruction difference is the sign test of `g_loadingTextures[i]`: reference
`test eax,eax` vs our `cmp eax,ebx`.  Compiler-source check
(`c2/regalloc/promote_immediates_to_candidates.c`,
`c2/ir/tuple_allows_constant_candidate.c`, `c2/postopt/final_lowering_peepholes.c`)
shows the mechanism: `tuple_allows_constant_candidate` refuses to promote the
compare's immediate zero only when the compare's first source is a non-web
(hard) register or a lowering temporary (class 3); for our web register first
source it promotes the zero to the shared constant candidate in `ebx` and
`final_lowering_peepholes` never applies the `cmp reg,0 -> test reg,reg`
rewrite.  The reference compare keeps the immediate zero through that pass and
is rewritten to `test`.  Equivalent source forms (positive/negative/continue
tests, local/register/pointer temporaries, different loop indices/heads,
casts/constant spellings, inline accessors, and `/Ow`/optimization flags)
reproduce the reference instruction sequence but leave this same
constant-candidate promotion.  CORE Accuracy/Progress **97.86%**, Implemented
114 / 114, 95 / 114 function rows at 1.0, `.text` parity `0x1559a`, `verexp`
empty, `datacmp` 76 variables / 0 issues

## CORE_ReadChunk functional identity and naming recheck (2026-12-23)

REA IDA/Ghidra at `0x1000AFD0` (278 bytes, frame `0x110`) confirms the full
body: `ReadFile` the 4-byte name length and reject a failed read, zero byte
count, negative length or length `>= 0x104`; `ReadFile` the name into
`fileName[MAX_PATH]`, then the 4-byte file size and reject `-1`; `malloc` the
payload and `ReadFile` it; `CreateFileA(fileName, 0x40000000, 1, 0, 2, 0x80,
0)` and reject `-1`; `WriteFile` the payload, `CloseHandle`, `free`, return 1.
All failure checks jump to one shared `fail` epilogue (`xor eax,eax`), while
the success path returns 1 before it. The previous source used separate
`return 0` statements (a separate epilogue before every later block) and
zero-initialized the locals, which added dead zero stores and changed the
signed length test. Removing the initializers, using a function-top
declaration block with `goto fail`, and declaring `nameLen` as signed `int`
with `if (nameLen < 0 || nameLen >= 0x104)` reproduces the reference body
exactly (100.00%; `CORE_ReadChunk`, 0x1000afd0; CORE Accuracy/Progress 84.35
-> 84.65, 71 / 114 function rows at 1.0, `.text` parity `0x14f8a`, `datacmp` 76 variables / 0 issues, `verexp` empty). Naming recheck: the canonical decorated
symbol `?CORE_ReadChunk@@YGHPAX@Z` confirms `int __stdcall
CORE_ReadChunk(HANDLE)`; no reference DLL/trace string mentions it, so the
semantic parameter name `hFile` is kept.

## CORE_SCRIPT::LoadRecordByName functional identity and residue (2026-12-23)

REA IDA/Ghidra at `0x1000ECB0` (261 bytes) confirms the full body: save
`m_currentRecord` (`+0x118`); reject `!m_isOpen` (`+0x428`), a null header
buffer, `CreateFileA` returning `-1`, and failed `ReadFile`; on a 12-byte
header read, close the handle, copy the three header dwords into the script
(`memcpy(this, header, 0x0C)` covers `unk_00`, `m_recordCount`, `unk_08`),
and set `count = m_recordCount`; otherwise `count = 0`.  The record loop runs
`LoadRecordAt(i)` for `i = 0..count-1` and returns 1 on
`!_strcmpi(m_recName, name)`; the fallback path calls `LoadRecordAt(saved)`
and returns 0.  The local array null guard `if (!header)` is emitted as
`lea ecx,[esp+0x18]; test ecx,ecx; jz` just like the sibling
`LoadRecordAt` body.  The `memcpy` intrinsic expands to the reference
three-dword copy sequence with the `eax = esi` destination pointer, and the
top-level `DWORD read`, `HANDLE fileHandle`, `int i` declarations reproduce the
reference `count=ebx`, `i=edi` register roles and the `mov ebx,[esi+4]`
reload.  Row is 95.88% (up from 64.17; CORE Accuracy/Progress 84.65 ->
84.93, Implemented 114 / 114, 71 / 114 rows at 1.0, `.text` parity
`0x14f9a`, `datacmp` 76 variables / 0 issues, `verexp` empty).  The remaining
difference is a compiler block-layout tie-break only: reference shares one
early `xor ebx,ebx; jmp check` tail for the m_isOpen/header/CreateFile
failures and places it immediately after the m_isOpen test, while the
cleanest goto source keeps a duplicate `fail` tail after the CreateFile
check (98 vs 96 instructions); moving the label into the early branch made
VC6 relocate the labeled block after the CreateFile check.  Naming recheck:
the canonical decorated symbol `?LoadRecordByName@CORE_SCRIPT@@QAEHPAD@Z`
confirms `int __thiscall CORE_SCRIPT::LoadRecordByName(char *)`; no reference
DLL/trace string mentions it, so the semantic parameter name `name` is kept.

Compiler-source and probe audit (2026-12-27): C2 builds the initial CFG in C1
tuple order and runs `cfg_remove_unreachable_blocks` -> `cfg_dfs_rpo` ->
`cfg_relayout_rpo` (`c2/flowgraph/optimize_flow_graph_initial.c`,
`cfg_build_edges.c`, `cfg_dfs_rpo.c`, `cfg_relayout_rpo.c`): the labelled
`fail` join block is laid out after its last linear predecessor, so a single
source label shared by m_isOpen/header/CreateFile always lands after the
CreateFile test (the 96-instruction form), never after the first m_isOpen
branch; `c2/postopt/block_mover.c` and `jump_optimize_sweep.c` preserve that
order rather than rotating the label block. A source branch-over-jump tunnel
(`invert_branch_over_jump`, `c2/common/invert_branch_over_jump.c`) can put an
early fail block after the m_isOpen test (`jnz body; fail; body`), but only
while that block has the single m_isOpen predecessor; adding header/CreateFile
targets moves it back, and the all-inline tunnel form leaves duplicate inline
failure tails and swaps the reference `count=ebx`/`i=edi` register roles to
`edi`/`ebx`. Probe sweeps over goto/inline/else/short-circuit/switch/do-while
tunnel forms, fail-label placements and optimization flags reproduced only the
known layouts (98-instruction duplicate tail, 96-instruction shared block after
CreateFile, or 100-instruction tunnel duplicates); no clean source form reached
the reference early shared-block rotation. The functional-identity 95.88%
source (the original inline m_isOpen tail plus shared `fail:` tail) is kept.
Naming recheck: `ref/MODULES/CORE.dll` contains no `LoadRecordByName` or
`CORE_SCRIPT` string, and the canonical symbol
`?LoadRecordByName@CORE_SCRIPT@@QAEHPAD@Z` still confirms
`int __thiscall CORE_SCRIPT::LoadRecordByName(char *)`; the semantic parameter
name `name` stays.

## CORE_PATH::ResolveIni functional identity and signature (2026-12-27)

REA IDA/Ghidra at `0x1000D5C0` (384 bytes, frame `0xC04`) confirms the whole
body and it matches the sibling `ISLAND_PATH::ResolveIni` reference
instruction-for-instruction.  The source now uses the same shape as that
sibling: the inline `CORE_ExtractIniToken` helper expands to the exact token
loop (including the `remaining--` post-decrement break and the `if
(!source || !out || !delim) return 0` guard), `cursor` is initialized from
`source` before the first `CORE_FindDelimiter` call, and the loop runs only
when the first marker is non-null.  This also restores the reference
prologue source load/EBP copy, the EDX length guard and the direct
`GetPrivateProfileStringA` IAT call with EBX used by the inlined `strcat`,
bringing the row from 91.76% to 100.00%.

The reference tail is the inline `strcpy(source, destination)` expansion
whose leftover EAX is `strlen(destination) + 1`; it is not a returned
pointer.  `ResolveIni` and `ResolveText` are therefore canonical `void`
members (`?ResolveIni@CORE_PATH@@QAEXPAD@Z`,
`?ResolveText@CORE_PATH@@QAEXPADPBD@Z`).  No reference string anchors the
signatures; callers ignore the result and the reconstructed sibling path
classes use `void ResolveIni(char *)`.
`keyName`/`returned` names keep the reference `/Od` name-hash stack slot
order (`destination` bucket 15 at `S+4`, `keyName` bucket 12 at `S+0x404`,
`returned` bucket 6 at `S+0x804`).

CORE remains 114 / 114 implemented with `.text` parity `0x1559a`,
`datacmp` 76 variables / 0 issues, `verexp` empty and 7 vtables 100%.

## CORE_PLAYER::LoadRecord/SaveRecord functional identity (2026-12-24)

REA IDA at `0x1000E6A0` (361 bytes) and `0x1000E570` (301 bytes) shows the
player-record load/save pair is instruction-for-instruction identical to the
sibling `CHARACTER_EDITOR` `CHARACTER_DATA::DeserializeData` (`0x10003EF0`) /
`SerializeData` (`0x10003DC0`), including the sequential dword cursor that
advances by 4 / 8 / 0x20 / 0x24 / ... between `rep movsd` copies and the
`m_nextRank` recurrence.  Reconstructed `CORE_PLAYER::LoadRecord` and
`SaveRecord` now use the same typed `dword *cursor` record walk over the
0x950-byte `CORE_PLAYER_SAVE` layout: tag check, state/parent, children(8),
`unk_14C[8]`, `unk_16C[3]`, profile(0x338), `unk_4B0[9]`, ship(0x2F0),
`unk_7C4[10]`, `unk_7EC[20]`, date(6), block(0x200), and the contiguous
slot+slots(7) tail; `LoadRecord` then recomputes `m_nextRank` with the
0/3000/`*1.92f` recurrence (sibling `CalcExperience`/`DeserializeData` loop
shape).  `CORE_PLAYER_SAVE` and `CORE_PLAYER` split `unk_14C[11]` into
`unk_14C[8]` plus `unk_16C[3]` to match the 0x20 + 0xC field groups.

The reference schedule requires `/Ow` on `d_player.cpp` (same sibling
`CHARACTER_EDITOR` flag); it is added to the CORE `file_cflags` in
`tools/recon/targets.json`.  All other `d_player.cpp` rows are unchanged
(CORE_SCRIPT rows keep their scores); both `SaveRecord` and `LoadRecord` are
now 100.00%.  Naming recheck: canonical symbols
`?LoadRecord@CORE_PLAYER@@QAEHPAUCORE_PLAYER_SAVE@@@Z` and
`?SaveRecord@CORE_PLAYER@@QAEPAUCORE_PLAYER_SAVE@@PAK@Z` confirm the
signatures; no reference string mentions either method, so the semantic
parameter names `saveData` and `size` stay.

CORE Accuracy/Progress 86.74 -> 87.48, 76 / 114 function rows at 1.0,
`.text` parity `0x150ca`, `datacmp` 76 variables / 0 issues, `verexp` empty.

## CORE_PLAYER save-record field naming (2026-12-24)

Named the serialized `CORE_PLAYER`/`CORE_PLAYER_SAVE` sub-fields from the
reconstructed sibling views and reference accesses; layout, offsets and total
sizes are unchanged.

- `CORE_PLAYER_PROFILE::unk_3D4` (player+0x3D4) -> `relation`:
  `CHARACTER_EDITOR` `CHARACTER_DATA_BODY::m_relation` at the same offset is
  the `relations.idf` record index saved from the "relation:" field.
- `unk_4B0[9]` (player+0x4B0..0x4D3) -> `CORE_SHIP_SKILLS`: CORE
  `LoadCharacterFiles`/`RunAction` read the 0x24-byte tail of
  `RESOURCE/SHIPS/*.shp`; `TOOLS_SHIPEDITOR` writes the same 0x24-byte block as
  `SHIP_EDITOR_SKILLS` (`soldierSkill`/`cannoneerSkill`/`sailorSkill` at
  +0x4BC/+0x4C0/+0x4C4 and derived `soldierValue`/`cannoneerValue`/
  `sailorValue` floats at +0x4C8/+0x4CC/+0x4D0).  The first three dwords
  (+0x4B0..+0x4BB) stay `unk_000[3]`: the reference only tests
  `[+0x4B4] & 3` in the SHIP speed setup (adds 4 to the crew stat) and writes
  `[+0x4B8] = 5` for the player in `LCORE::LoadCharacterFiles`; no name
  anchors those three words.
- `CORE_SHIP_DATA::unk_024[0x20]` -> `model`: player+0x4F8 ship model filename
  (`PLAYER_SHIP::m_model`; `SHIP` looks it up under ships.idf `filename`,
  `TARGET` compares it with `model_fort`).
- `CORE_SHIP_DATA::unk_054` -> `crewMin`: player+0x528 minimum crew
  (`PLAYER_SHIP::m_minCrew`; CANNON/RANSACK/TOWN/SHIP minimum-crew checks).
- `CORE_SHIP_DATA::unk_060[0x2C]` -> `ammoName[0x20]` + `weaponIndex` +
  `unk_558[8]`: CANNON/STATUS/TARGET/SHIP access player+0x534 loaded ammo name
  and player+0x554 cannon weapon type index (`m_ammoName`/`m_weaponIndex`);
  +0x558 padding stays unknown.
- `CORE_SHIP_DATA::unk_2EC` -> `shipClass`: player+0x7C0 ship class
  (`PLAYER_SHIP::m_shipClass`, 7 = special; CORE `UpdateExperience` and
  RANSACK/TOWN/SHIP/NAVIGATOR/PLANE use the same field).
- `unk_7C4[10]` (player+0x7C4..0x7EB) -> `CORE_SHIP_BORT borts[5]`:
  `CANNON_SHIP` aliases the same block as 5 x `{int count; float progress;}`
  (`m_borts[5]`): CANNON writes per-side gun count and reload progress,
  NAVIGATOR reads both, and FORT_CANNON writes +0x7C4 (fort shot/cannon count,
  read as `m_fortCannonCount` in TARGET).
- `unk_7EC[20]` (player+0x7EC..0x83B) -> `CORE_SHIP_RIG rig`: STATUS/SAIL/
  RANSACK/TOWN/PLANE/TARGET/MAP use player+0x7F0 max sail/rig segments,
  +0x7F4 current rig HP, +0x7F8 rig ratio and +0x7FC..+0x83B 16 per-segment
  damage/cloth masks (`maxRig`, `curRig`, `rigRatio`, `rigDamage[16]`);
  +0x7EC stays `unk_00`.
- `CORE_PLAYER_BLOCK::unk_000[9]` -> `stats[9]`: SHIP/STATUS/TOWN/BOARDING/
  CANNON/NAVIGATOR/SAIL read skill ranks 0..8 at player+0x83C
  (`PLAYER_BLOCK::m_stats`/`GetStat`), with `level` at +0x860 and `flags` at
  +0x864; +0x868..+0xA3B stays `unk_02C[117]`.
- Kept `unk_14C[8]`/`unk_16C[3]` (player+0x14C..0x177),
  `CORE_SHIP_DATA::unk_000[4]` (+0x4D4..+0x4D7), `unk_28C[0x60]`
  (+0x760..+0x7BF), `CORE_LOCATION::unk_44` and `CORE_DATE::unk_34`: no
  reference body reads them with a discernible meaning (only save-record copies
  and constructor clears carry them).

`CORE_PLAYER::SaveRecord` and `LoadRecord` remain 100.00%, CORE
Accuracy/Progress remain 87.48%, `datacmp` 76 variables / 0 issues, `verexp`
empty and `.text` parity stays `0x150ca`.

## LCORE::ProcessMessage (3-arg) functional identity and residue (2026-12-25)

REA IDA/Ghidra at `0x10004680` confirms the full body: outer `switch (iMsg)`
(`WM_KEYDOWN`/`WM_KEYUP`), inner `switch (wParam)` with `19` (pause toggle via
two `SetPause` calls sharing the explicit-return epilogue) and `VK_ESCAPE`
(sequence timer clear, dialog-terminal check, pending quest/state set, guarded
`g_menuEsc` name copy, `"cinema"` flag update, return), and the controls
`switch (g_controls.Find(0, wParam))` ordered `20` (status menu via
`g_menuStatus`), `22` (quicksave slot reset, guarded `g_quickSaveImagePath`
thumbnail draw, `SaveGame`, `GetScreenSize`/`fullRect` screenshot plus
`CreateSprite`/`DrawSpriteBlend` and 116x89 icon TGA), `23` (quickload via
`g_loadSlotName`/`LoadGame`), `15` (5.0f timescale). All cases and
`WM_KEYUP` fall out of the `try` and share the `state = -1` return epilogue;
`wParam == 19`/escape and the early case-22 `return 0`s share the explicit
return epilogue; both catch handlers log the message string and rethrow. The
canonical symbol `?ProcessMessage@LCORE@@UAEKKKK@Z` and reference string
`"LCORE::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)"` confirm the
signature and parameter names. Source fixes made for the reference shapes:
outer `switch (iMsg)` with nested `switch (wParam)` and `return 0` after the
catch handlers, `g_menuEsc`/`g_menuStatus`/`g_quickSaveImagePath` array-address
guards, nested `if (!_strcmpi(m_menuName, g_menuCinema))` blocks, direct
`m_screenTexture` assignment, `break` on the early case-22 `m_mode` and
missing-screenshot exits, and the `LONG right` explicit rect-copy sequence.
Row is 85.18% (`0x10004680`; CORE Accuracy/Progress 98.88%, Implemented
114 / 114, `.text` parity `0x1564a`, `datacmp` 76 variables / 0 issues,
`verexp` empty). Remaining residue is compiler
frame/slot shape only: reference frame `0x190` vs ours `0x84` (a 0x100-byte
unreferenced local slot plus three 4-byte unaccessed slots), name-hash
scope-order differences for the quicksave/helper locals, and the inlined
`SetCoreMenu`/split `SetPause` blocks described in the 2026-12-27 section
below; no missing statement, guard, handler or body. Adding unused locals to
reserve the reference frame gap violates the AGENTS dummy-local rule, so the
clean functional-identity source is kept.

## CORE_SCRIPT::CORE_SCRIPT functional identity and naming recheck (2026-12-25)

REA IDA/Ghidra at `0x1000E900` (81 bytes) confirms the complete constructor:
three scalar stores to `+0x00`/`+0x04`/`+0x08`, three `rep stosd` clears of
`unk_rec0` (`+0x0C`, 0x10C bytes), `m_basePath` (`+0x11C`, 0x104 bytes) and
`m_fileName` (`+0x220`, 0x104 bytes), stores to `m_buffer`/`m_bufferCap`/
`m_isOpen` (`+0x42C`/`+0x430`/`+0x428`) and `m_currentRecord = -1`
(`+0x118`), return `this`. Our separate scalar assignments for the first three
dwords made VC6 allocate the scalar zero in `esi` and the memset zero in `eax`
(two live ranges, extra `push esi`/`xor esi,esi`/`pop esi`); writing the first
12-byte block as `memset(&unk_00, 0, 12)` makes C1 expand it to the same three
stores while sharing the `eax` zero with the following `memset` intrinsics,
reproducing the reference instruction-for-instruction (100.00%). Naming
recheck: canonical symbol `??0CORE_SCRIPT@@QAE@XZ` confirms the no-argument
constructor; no reference string anchors any field name, so the existing names
stay. CORE Accuracy/Progress 88.47 -> 88.86, 78 / 114 function rows at 1.0,
`.text` parity `0x1513a` on both sides, `datacmp` 76 variables / 0 issues,
`verexp` empty and 7 vtables 100%.

## LCORE::Execute functional identity (2026-12-25)

REA Ghidra at 0x10004440 (497 bytes) and the reccmp diff confirm the body:
CD-present early exit, sequence-timer countdown, level-up message on the
selected player (`wsprintfA` into `NewFileName`, `g_action.LogMessage` with
`m_slots[0].iface` as the first argument, not 0), a `switch (m_state)` with
cases 0 `LoadMain`, 1 `LoadInterface`, 2 `LoadSublevel` (the old nested
`stateOffset` form mis-shaped the dispatch), case 0's `unk_994 = 1` and
`m_mode == 2` core rebuild that destroys `m_slots[2].handle` but stores the new
handle/iface through `m_slots[m_mode]`, then `Tick`, `m_state = -1` and the
timescale restore. `return 1` belongs after the catch handlers, as in the
reference; this makes VC6 emit the try-end trylevel reset and keep EBX as the
zero constant / EDI as the scratch+(-1) register, reproducing the reference
instruction-for-instruction (100.00%). CORE Accuracy/Progress 89.92 -> 90.06,
114 / 114 implemented, `datacmp` 76 variables / 0 issues, `verexp` empty.

## LCORE::GetLocationText functional identity and signature recheck (2026-12-25)

REA IDA asm/pseudocode at `0x1000C420` (587 bytes) confirms the complete body:
`type == 0` copies `g_vacuumLocationName` into `out`; otherwise the name has
its trailing `'_'` stripped, formats `"%s"` with `g_locationNameFormat`,
formats `g_islandLocationTextFormat` with the game-config language, opens and
reads up to 250 bytes of the `.nme` file NUL-terminated, then switches on
`loc->type`: case 1 copies `g_eventText[20]` when `loc->name` is empty or
formats `g_seaLocationTextFormat`, cases 2..8 copy the corresponding
`g_eventText[21..26]` suffix and format `g_locationSuffixFormat`, and the
default formats `g_unknownLocationText`. The canonical `void` signature
(`?GetLocationText@LCORE@@QAEXPAUCORE_LOCATION@@PAD@Z`) is what reproduces the
reference: the earlier `dword` return and manual `strlen+1`/`memcpy` copies
made the compiler materialize explicit return lengths and duplicate the
vacuum/case-1 and case-2..8 blocks. With `void`, `strcpy` for the vacuum and
case-1 message, `break` after the case-2..8 suffix copies followed by one
shared `wsprintfA(out, g_locationSuffixFormat, ...)`, and the real
`g_locationSuffixFormat` global instead of the literal `"%s, %s"`, VC6
cross-jumps both copies exactly as in the reference (the inline `strcpy`
leaves the copy length in `eax` without an extra return sequence). Row is now
100.00% (`0x1000C420`), CORE Accuracy/Progress 90.06 -> 90.48, 82 / 114
function rows at 1.0, `.text` parity `0x14fda` on both sides, `datacmp` 76 variables / 0 issues, `verexp` empty, 7 vtables 100%. Naming recheck:
canonical symbol confirms `LCORE::GetLocationText(CORE_LOCATION *, char *)`;
no reference string names the method or parameters, so `loc`/`out` stay.

## LCORE::CORE_CompressFile / CORE_DecompressFile functional identity (2026-12-27)

REA IDA/Ghidra at `0x1000C000` (519 bytes) and `0x1000C210` (516 bytes) confirm
the complete bodies: read-only `CreateFileA`/`GetFileSize`/`malloc`/`ReadFile`/
`CloseHandle` with the shared size/failure epilogues, destination
`CreateFileA`/`WriteFile(&size)`/RLE (compress) or expansion (decompress)
loop/`free`/`CloseHandle`/return 1. Source fixes: one reused `HANDLE fileHandle`, `got`
left uninitialized before `ReadFile`, function-scope `byte litCount`/`byte run`
so the frame is `0x10` with the reference slots (`run` shares the dead
`lpFileName` argument slot), `if (litCount > 1)` with the literal branch first,
and the reference loop forms (`while (k < 126 && cursor[k] != cursor[k+1])`,
`while (j < 126 && *cursor == cursor[j+1])`). The 2026-12-27 fix is the calling
convention: both functions are non-static `LCORE` members
(`int LCORE::CORE_CompressFile(const char *, const char *)` and
`LCORE::CORE_DecompressFile`), not free `__stdcall` functions. The reference
`LCORE::SaveGame` call site at `0x1000AE28` and `LCORE::LoadGame` at
`0x1000B11B` load `this` into `ECX` before the call, and the callee bodies
ignore the incoming `ECX`; declaring them as members reproduces the call-site
`mov ecx, esi` / `mov ecx, ebx` receiver loads. Both rows now measure
**100.00%** against the current report (`0x1000C000`, `0x1000C210`); the
annotation symbols were updated to
`?CORE_CompressFile@LCORE@@QAEHPBD0@Z` and
`?CORE_DecompressFile@LCORE@@QAEHPBD0@Z`, and `annotations_lint.py --strict`
passes. Parameter/local names `lpFileName`, `outName`, `fileHandle`, `size`, `inputData`/`compressedData`,
`got`, `litCount`, `run`, `pos`, `k`, `cursor`, `j` stay (no reference string
anchors them).

## CORE_SCRIPT::LoadRecordAt functional identity and naming recheck (2026-12-25)

REA IDA/Ghidra at `0x1000EA80` (510 bytes, frame `0x124`) confirms the complete
body: `m_isOpen` (`+0x428`) gate, local `header[3]` null guard, initial
`wsprintfA` with `g_scriptRecordPathFormat` (`"%s\\%s"`), `CreateFileA`,
12-byte header `ReadFile`/failure `CloseHandle`, `header[1] > 0` guard, second
`wsprintfA` with the distinct `g_pathJoinFormatAlt2` string, `CreateFileA`,
`SetFilePointer(12)`, count-prechecked `for (current = 0; current <
header[1]; ++current)` loop: record `ReadFile(saveData, 0x10C)` with failure
`CloseHandle`+return 0, `current == index` record copy (`rep movsd` 0x43 dwords),
signed `m_recLength > m_bufferCap` growth (`free`+`malloc`, `m_bufferCap =
m_recLength`), payload `ReadFile` with separate `read` count, `m_recData =
m_buffer`/`m_currentRecord = index`/`CloseHandle`/return 1, otherwise
`SetFilePointer(saveData[1], 1)` and loop increment.  Source fixes that
reproduce the reference exactly: `int header[3]` (signed `header[1]` compares),
`int m_recLength`/`m_bufferCap` in `CORE_SCRIPT` (signed `jle` growth test),
separate `bytesRead` (header read) and `read` (record/payload reads), local
array guard `if (!header)`, explicit `CloseHandle(fileHandle); return 0;` on loop/payload
failures (shared out-of-line close block), the `for` loop with precheck and
bottom `inc/cmp/jl` (no duplicated `ReadFile` tail), and the second format
string `g_pathJoinFormatAlt2`.  Row is now 100.00% (`0x1000EA80`; CORE
Accuracy/Progress 91.74%, 84 / 114 function rows at 1.0).  Naming recheck: the
canonical decorated symbol `?LoadRecordAt@CORE_SCRIPT@@QAEHH@Z` confirms
`BOOL __thiscall CORE_SCRIPT::LoadRecordAt(int)`; no reference DLL/trace string
mentions the method or its parameters, so the semantic `index`, `header`,
`read`, `bytesRead`, `fileHandle`, `saveData`, `current` names stay.  The reference
leaks the second handle when `index` is not found (loop exhausts into an inline
return-0 epilogue that skips `CloseHandle`); the matched source preserves that
behaviour (`docs/original-engine-bugs.md` entry 10).

## CORE_DIALOG::SetState functional identity and naming recheck (2026-12-25)

REA IDA/Ghidra at `0x1000D270` (404 bytes, frame `8`) confirms the complete
body: `Parse(pathName)` gate; outer `start = m_currentOffset` scan loop with
`FindTag(pos, '*', &linkName)` and the `'L'`/`'N'` tag dispatch; on `'L'`
update `start`, walk `i` over commas in `m_origData` to compare each edited
link name with `nodeName`, then scan `p` from the tag position for the second
comma, stop at `'>'` returning 0, write `'1'`/`'0'` at `p + 1`, and on a
non-null `m_origData` open `m_fileName` for write, `WriteFile` the original
buffer and close the handle; all failure paths return 1. Source fixes that
reproduce the reference: outer scan is `while (1)` (VC6 peels `for (;;)` into
a rotated header, while `while (1)` keeps the reference shared header and
`lea esi, [start + 1]`), a single `pos` is reused for `FindTag` results and
the `++pos` retry path, the comma scan uses a separate `for (int i = pos; ...)`
and `for (int p = pos; ...)` with direct `(int)m_dataSize` compares (no cached
limit register), `start` is a stack-resident `DWORD` whose address is reused
by the `WriteFile` byte-count argument (the reference's `NumberOfBytesWritten`
slot is the same `[esp + 0x1c]` slot as `start`), and the nested p-scan loop
is followed by the outer `'L'` loop break. Row is now 100.00%
(`0x1000D270`; CORE Accuracy/Progress 92.20%, 85 / 114 function rows at 1.0,
`.text` parity `0x1501a` on both sides, `datacmp` 76 variables / 0 issues,
`verexp` empty). Naming recheck: the canonical
decorated symbol `?SetState@CORE_DIALOG@@QAEHPADPBDH@Z` confirms
`int __thiscall CORE_DIALOG::SetState(char *, const char *, int)`; no
reference DLL/trace string anchors the parameters, so `pathName`, `nodeName`
and `state` stay.

## LCORE::LoadGame functional identity and residue (2026-12-27)

REA IDA/Ghidra at `0x1000B0F0` (3354 bytes) confirms the complete body: fixed
24-byte temp-name copy, `m_sequenceTimer`/`m_cinemaMenu` clear,
`CORE_DecompressFile` + `CreateFileA`, `ClearGameData`, 0x48-byte
`m_prevLocation` read, player count/header records (0x24-byte pointer + name),
player pointer array allocation, per-player `new CORE_PLAYER`/size
`ReadFile`/shared `saveBuffer`/`LoadFromBuffer`, `isPlayer == 1` selected
index + `g_action.SetData` + `GetGameConfig` flags copy, `SetNameTables` and
marque/world pointers, child(1..7)/slot(0..5) remap via header-pointer lookup
then player-name lookup, quest-chunk extraction (`questCount`, 0x104 name,
size/malloc/read, `RESOURCE\QUESTS\%s`, write/close/free only on a valid
destination handle), script cleanup and per-script `LoadQuest` + inlined
`FindScriptByName` + `LoadRecord`, marque/world/chunk reads and
`CORE_ReadChunk`, marker read, old player deletion, `g_coreTable` clear,
`switch (marker)` land/sea/default branches (counts rejected at >= 32),
`CORE_ReadChunk` x2, close, selected-player location copy, location-type
switch with menu-name guards, temp-file delete and return 1.

Source fixes that moved the row from 41.97% to 82.78%: fixed-size `memcpy`
for the temp name; `switch (marker)` for the reference `else`-first / sea /
land block order; direct nested relink loops with `strcmp` argument order
matching the inline byte loop; `FindScriptByName(LCORE *, const char *)` and
`FindPlayerIndexByName` inline forms; shared `i`/`count`/`size` variables;
`chunkCount` plus a separate `chunkRead` in the chunk block; `if
(!(m_players[playerIndex] = new CORE_PLAYER))`; local `p` for the two tail
pointer stores; and `questName[276]`/`scriptName[304]` buffer capacities,
which reproduce the reference 0x2b8 frame and the two 304/276-byte stack
slots around the 24-byte file name and 32-byte name buffer. `CORE_READChunk`
was corrected to member `LCORE::ReadChunk(HANDLE)` (call sites emit the
reference `mov ecx,ebx; call` sequence; body remains 100.00% and the
catalogue symbol is `?ReadChunk@LCORE@@QAEHPAX@Z`). The world block uses the
0x61-byte packed `ENGINE_CAMERA_RECORD`, preserving the reference
`CORE_CORE_TABLE` offsets (`g_coreTable+0x1D69` coordinate data and
`g_coreTable+0x1FEC` `hasCoordData`). `datacmp`: 76 variables / 0 issues.

REA IDA/Ghidra at `0x1000B0F0` plus the reccmp diff found one missing guard:
the sea branch loads `g_coreTable.chars` (`offset g_coreTable+8`), tests it and
returns 0 on null after storing `g_coreTable.count` (reference `0x1000B88F`
`mov ecx, offset chars; mov g_coreTable.count,eax; test ecx,ecx; jnz ...`).
Adding `if (!g_coreTable.chars) return 0;` in that position reproduces the
instruction sequence and moved the row from 82.78% to 85.25% at that step;
the current row is **85.40%** (CORE Accuracy/Progress 98.88%, Implemented
114 / 114, 101 / 114 rows at 1.0).

Residue (functional identity complete, no missing statements or handlers):
C2 register/slot tie-breaks. The count/scripts `FindScriptByName` helper keeps
`m_scriptCount` in `EDI` instead of reloading it each iteration, and the stack
slot density order permutes `hFile`/`playerHeaders`/`chunkCount`/`marker`/`size`/
`nameptr` and swaps `questCount`/`this` relative to the reference. Inlining the
script search loop directly at the call site produces the reference loop code
(reloading `m_scriptCount` each iteration) and fixes the slot layout except a
`count`/`marker` equal-density tie, but trades `this` and the `&m_playerCount`
address between `EBX`/`EBP` and drops the row to 76.94%, so the helper form is
kept. The register trade causes cascading register-role differences in the
quest/land/sea branches and the sea induction pointer's biased base. The
prologue also lacks the reference dead `mov ecx,ebx`. All reads, calls, loops,
bounds checks, guards, handlers and branch structure are present and matched.
The reference's failure paths return 0 without `CloseHandle` (and the quest
file buffer is freed only inside the valid-handle branch); the source
preserves that original behaviour (`docs/original-engine-bugs.md`).

## LCORE::ProcessMessage functional identity and residue (2026-12-25)

REA IDA/Ghidra at `0x10004d40` and the reccmp diff confirm the complete flat
packet dispatcher: header decode (`pMData`, `header0`, `cmd`, `reserved8`,
`dialogPlayer`, cursor at `+0x10`), every case 42/21/516/517/803/2010/805/804/
2017/3011/3002/3001/3007/3003/3009/3010/3006/3012/3028/3027/3022/3021/3017/
3018/3016/3015/3023/3013/3025/3024/3014/8000/9003/9002/9001 body and the
`catch (int)`/`catch (...)` trace-and-rethrow handlers are reconstructed, with
the 14 top-level packet/local slots matching reference offsets through
`messagePtr` (`-0x16c`).  The repeated sea/land/boarding/return/quit/cinema
menu setup is the inlined `SetCoreMenu` helper (11 expansions with one dead
reload-local initialisation each), and the 9001 story lookup is the inlined
`FindScript` helper (loop index in EDI plus the caller index local); the
source case order reproduces the reference case-body layout and inline-local
allocation groups.

Measured row: **89.91%** (`0x10004d40`), CORE Accuracy/Progress **98.88%**,
`Implemented 114 / 114`, **101 / 114 function rows at 1.0**, `.text` parity
`0x1564a` bytes on both sides, `datacmp` **76 variables / 0 issues**
(no data edits).  Residue
is compiler tie-break/frame layout only: the reference frame is `0x32c` vs
ours `0x318` because five 4-byte helper-local slots are unreferenced in the
reference (holes at `-0x178`, `-0x1a0`, `-0x1ac`, `-0x1b0`, `-0x2d8`), which
also shift the referenced UpdateLoading/SetCoreMenu/FindScript locals and the
19 inlined-`strcpy` temp slots by 4-0x14 bytes; the two header locals
`msgCmd`/`dialogPlayer` are stack-resident in our source (two extra stores and
+10 code bytes vs reference register-only values); and C2 places the shared
`3010` location-menu cinema tail after the middle branch instead of the first,
changing the two conditional jump encodings and the switch jump-table byte
offsets (67 table entries).  No missing statement, guard, handler, case body or
call remains.

## LCORE::UpdateLoadingScreen GOG no-CD behavior (2026-12-26)

The full audit of all GOG reference PEs is in
`docs/gog-binary-patches.md` (these three patches are the only known binary
patches in the 105-file reference set). The GOG reference `CORE.dll` (backup and `ref/MODULES/CORE.dll`, SHA-256
`7c34e8c9...`) is the shipped image with three binary patches in
`LCORE::UpdateLoadingScreen` (`0x1000c810`): `0x1000c84b` six NOPs, and
`0x1000c857` `EB 11` / `0x1000c8ed` `EB 2C` replacing conditional jumps. The
third patch is the no-CD bypass: after `CreateFileA("...seadogs.dat")` it
unconditionally jumps to the success block (`SetFrameFlags(4)`,
`m_cdPresent = 1`, `CloseHandle(fileHandle)`, `return 1`) even when the handle is
`INVALID_HANDLE_VALUE`. A clean unpatched source handle test instead leaves
`m_cdPresent` at 0 when no fixed-drive root contains `seadogs.dat`; then
`LCORE::Realize` draws `g_noCdMessageImagePath` (`message_nocd.tga`) and
`LCORE::Execute` returns early, showing the Russian insert-CD screen.

The source preserves the GOG image's functional behavior without byte patches:
it keeps the pre-patch loop/buffer shape and handle-test codegen (frame 0x208,
reference register roles) and accepts a fixed drive when the root string is
non-empty (`if (fileHandle != INVALID_HANDLE_VALUE || driveBuf[pos] != 0)`;
`DRIVE_FIXED` implies a non-empty root), so any fixed drive counts as a valid
CD even without `seadogs.dat`. This is preserving the GOG reference behavior,
not a reconstruction/engine bug fix. The initial loop guards remain in the
reconstructed pre-patch shape and are functionally irrelevant for normal
non-empty Windows drive strings. Measurements: `LCORE::UpdateLoadingScreen`
54.19% -> 88.57% (`0x1000c810`; residue is the three GOG binary patches plus
the extra guard instructions and resulting branch-displacement shifts; clean
source cannot emit the patched NOPs/forced jumps); CORE Accuracy/Progress
98.88%, Implemented 114 / 114, 101 / 114 rows at 1.0, `.text` parity `0x1564a`
on both sides, `datacmp` 76 variables / 0 issues, `verexp`
empty, `vtable` 7/7 100%. No other function row changed.

## Parser boundary audit (2026-12-26)

The independent boundary audit (`docs/parser-boundary-audit-2026-12-26.md`; full per-project report `reports/reccmp/parser-boundary-audit-2026-12-26.md`) confirms **14** repaired function boundary/instruction-set row(s) in this target; all now match the independent oracle (`ok`, or adjudicated `eh_outside_limit` warning only).

- DATA_TAB padding trimmed: 1
- EH funclets: 13

Changed rows: `0x100014a0` CORE_ACTION::RunAction, `0x10003d80` LCORE::Init, `0x10004440` LCORE::Execute, `0x10004680` LCORE::ProcessMessage(unsigned long, unsigned long, unsigned long), `0x10004d40` LCORE::ProcessMessage(unsigned char *), `0x10007150` LCORE::LoadInterface, `0x100078b0` LCORE::LoadMain, `0x10007f00` LCORE::LoadSublevel (+6 more; see report).

Canonical `--nolib` and `_full` reports were regenerated after the parser boundary fix.

## LCORE::Execute `_TI1H` marker recheck (2026-12-27)

After the parser-boundary fix exposed the EH funclet at `0x10004631`, the only
remaining difference in `LCORE::Execute` was the `catch (int)` rethrow:
reference `push 0x100178d0` (`__TI1H` ThrowInfo in `.rdata`) displayed as
`<OFFSET14>` because the catalogue had no marker for it, while our analysis
build resolved its shifted copy `0x10017728` through the PDB public
`_TI1H`. Adding the reference marker (`// GLOBAL: CORE 0x100178d0`,
`void * _TI1H;`) pairs both sides by name and restores the row to 100.00%
(`0x10004440`). `datacmp` reports `_TI1H` MATCH and 76 variables / 0 issues;
CORE Accuracy/Progress 98.88%, `Implemented 114 / 114`,
`.text` parity `0x1564a` on both sides. String recheck: `g_lcoreExecuteName` still anchors
`LCORE::Execute(DWORD DeltaTime)`, so the existing name and parameter stay.

## LCORE::ProcessMessage (3-arg) helper and SetPause shape (2026-12-27)

REA IDA/Ghidra at `0x10004680` plus the compiler front-end rules
(`c1xx` scope name-hash order, probes `c1-od-locals-in-name-hash-order` and
`il/scope-hash`) rechecked the residue. The reference's two dead
`[ebp-0x120]`/`[ebp-0x11c]` stores are the inlined `SetCoreMenu` helper's
`int reload = 0` locals: replacing the two inline menu blocks with the same
`static __inline SetCoreMenu` helper used by the pointer overload now reproduces
both stores. The reference's two separate `SetPause(1)`/`SetPause(0)` call
blocks are reproduced by `if (!m_paused) SetPause(1); else SetPause(0);
return 0;` (the earlier `return 0` inside the branch let C2 tail-merge the call
tails). After both source fixes the normalized instruction stream matches the
reference instruction-for-instruction (471 reference vs 470 object
instructions; the one extra reference instruction is trailing `mov edi, edi`
padding; jump-table base is the only absolute operand difference). Row is
85.18% (`0x10004680`; CORE Accuracy/Progress 98.88%, `Implemented 114 / 114`,
101 / 114 rows at 1.0). Remaining residue is stack layout only: reference frame
`0x190` vs ours `0x84` because of a 0x100-byte unaccessed local block plus
three additional 4-byte unaccessed slots (the shared compiler temp gap is
present in both), and the reference allocates the quicksave locals after the
catch/helper scopes via inlined helper scope order (wrapping the whole case-22
body in an inline helper moved them post-catch but changed branch/epilogue
shape and scored lower, so the instruction-identical inline body stays).
Adding unused locals to fill the reference frame gaps would violate the
AGENTS dummy-local rule; the clean source is kept. `.text` parity `0x1564a`
on both sides, `datacmp` 76 variables / 0 issues, `verexp`
empty, `vtable` 7/7 100%.

## Post-fix2 review cleanup (2026-12-30)

- `GAME_DATE::Format` (`CORE/c_idf.cpp`) validates months with readable `12` instead of the disassembly literal `0xCu`; CORE metrics/rows unchanged (0 regressions).

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `a_action.cpp`, `c_idf.cpp`, `d_player.cpp`, `f_lcore.cpp`, `g_lcore.cpp`, `i_save.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.
- I6 UM-09: `LCORE::SaveGame` town path (`0x1000a430`, `0x1000ad86..0x1000ada2` push `10h`) writes 16 bytes from `node->data`, matching the 4-int `g_townRecords[i].data` read in LoadGame; replaced `0x10` with `sizeof(g_townRecords[0].data)`. I6 UM-PROFILE: `KEY_TABLE::Load` (`0x100039c0`, `0x10003a0b` push `400h`) leaves `GetPrivateProfileStringA` nSize `0x400` over `char value[256]`; verified original stack overflow, preserved and recorded as bug #57 in `docs/original-engine-bugs.md`.

## Batch I review fixes (2026-12-31)

- `CORE/c_idf.cpp`: IDF cache wrap uses `sizeof(m_cache) / sizeof(m_cache[0])` (32 entries; reference constant 32, rows unchanged).
- `CORE/a_action.cpp`: quest-file separator uses `sizeof(marker[0]) * CORE_ACTION_CRLF_LENGTH` (2 bytes) instead of `sizeof(marker) / 2`; the final marker still writes all 4 bytes.

## Batch H6 boundary-helper residues (O3)

- `d_player.cpp`: attempted `PlayerSaveWrite`/`PlayerSaveRead` cursor helpers in `PLAYER::SaveRecord`/`LoadRecord`; the reference uses a raw `dword *` cursor (`*cursor++` plus `memcpy` and advance). The helpers changed stack/register allocation and dropped `SaveRecord` 1.0 -> 0.903226 and `LoadRecord` 1.0 -> 0.783784, so reverted; the `sizeof` sizes from Batch I remain.
- `e_dialog.cpp` already uses `CoreScanDelimiter` as its local string-scan helper. K1-reserved `h_lcore.cpp:93-98` and `g_lcore.cpp` OBTAIN/KILL length reads were left untouched by H6; both were handled in Batch K1 below. All CORE rows unchanged vs `baseline-batchH6`.

## Batch K1 typed reads (2026-12-31)

- `h_lcore.cpp` `LCORE::ProcessMessage` (`0x10004d40`): header reads now use `MESSAGE_CURSOR`/`MESSAGE_HEAD` fields (`((MESSAGE_CURSOR *)payload)->head.id/type/source/command`) and payload via `payload = (byte *)&((MESSAGE_CURSOR *)payload)->payload`; added `message_cursor.h` include. Exact named `MESSAGE_CURSOR *message` variant raised the frame `0x318 -> 0x31c` and dropped the row to 86.91%; direct casts without the initial `payload = (byte *)pMData` store dropped to 89.884%; reading through the initial `payload` preserves the reference initial store/codegen and keeps 89.91 (0 row change vs `baseline-batchI`). Existing frame/header-store/scheduling residue remains as documented above.
- `g_lcore.cpp` `LCORE::CheckQuests` (`0x100092d0`): both unaligned length reads (`*(const dword *)(cursor - sizeof(dword))` in OBTAIN Person and KILL Person) were replaced with typed `memcpy`; the requested order `memcpy(&length, cursor, sizeof(length)); cursor += sizeof(length);` emitted `lea esi,[ebp+4]` and dropped the row 88.34 -> 87.81, so the zero-regression form `cursor += sizeof(length); memcpy(&length, cursor - sizeof(length), sizeof(length));` is kept. Behavior is unchanged, including the unbounded `memcpy(name, cursor, length)` copies recorded as bug #60 in `docs/original-engine-bugs.md`; row remains 88.34.
- CORE `reccmp --nolib`: Accuracy 98.88% / Progress 98.88%, Implemented 114/114, 0 row differences vs `baseline-batchI`.

## P5 named constants

- Touched files: `CORE.h`, `a_action.cpp`, `d_player.cpp`, `e_dialog.cpp`, `f_lcore.cpp`, `i_save.cpp`, `z_action_tokens.cpp`.
- `CORE.h` adds `CORE_ACTION_COMMAND_COUNT = 13`; `z_action_tokens.cpp` uses it for `g_cmdNames[14]` (the 14th entry is the NUL terminator, preserving the 13-command bound). `e_dialog`, `f_lcore`, `z_action_tokens` loops use `sizeof` on the referenced tables; `a_action`, `d_player`, `f_lcore`, `i_save` child/slot loops use `sizeof` on the indexed member arrays.

## IDF header naming

- `IDF::m_header2` (`COMMON_H/idf_reader.h`) keeps its neutral name: the fan IDF format names the third dword `PropertyCount`, and in 25 of 26 sample files the header dword matches the maximum field count across records; only `anim_types.idf` differs (header 7 vs maximum 3 fields per record; its 89 records comprise 88 three-field records and one service record with 2 fields). Because the value is inconsistent across the samples and `CORE_IDF::Open` reads but ignores it (each record carries its own `m_fieldCount`, `LoadRecord`), it is not renamed. The field layout and behaviour are unchanged.

## Style-rule audit (CORE)

- Tree state: branch `main`, HEAD `7fd46557`; only CORE source, `notes/core.md` and `docs/style-rules-audit.md` changed for this batch.
- Scanner: `python tools\recon\style_rules_scan.py --module CORE --include-exempt --json %TEMP%\opencode\core-scan-trial.json` (full before/after snapshots in `%TEMP%\opencode\style-audit-before-core.json` and `%TEMP%\opencode\style-audit-after-core.json`).
- Summary: before candidate=98, likely_exempt=137, approved_exception=1 (rules 1=29, 5=4, 6=11, 7=29, 8=25); after candidate=26, likely_exempt=137, approved_exception=1 (rules 5=4, 8=22).

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1 raw pointer | 29 | 29 | fixed: 28 payload reads in `LCORE::ProcessMessage(LPBYTE)` use typed `reinterpret_cast` reads (`h_lcore.cpp:109..477`), `CORE_ExtractIniToken` returns `const char *` without byte-pointer cast (`c_idf.cpp:103,116`) | `ref/rea/ida/CORE/asm/10004D40.asm`, `notes/core.md:1713-1742,1849-1852`; 0 row diffs vs baseline |
| 2 dummy/volatile | 0 | 0 | none | - |
| 3 cast chains | 0 | 0 | none | - |
| 4 asm/intrinsics | 0 | 0 | existing `approved_exception` `CORE_ACTION::LoadAction`; unchanged | `AGENTS.md` rule 4, `notes/core.md:220-230` |
| 5 goto | 4 | 4 | exception: `CORE_SCRIPT::LoadRecordByName` `goto check`/`check:` (`d_player.cpp:551,563,568,578`); clean `if/else` retest dropped 95.88 -> 86.73 | `ref/rea/ida/CORE/asm/1000ECB0.asm`, `notes/core.md:1306-1355`; `goto fail`/`fail:` are cleanup-exempt |
| 6 names | 11 | 11 | fixed: `catch (int e)` -> `catch (int exceptionCode)` (`f_lcore.cpp:189,330,467`, `g_lcore.cpp:69,158,279,364,572,699,756`, `h_lcore.cpp:533`) | same convention as MAP/STATUS; no reference trace string names catch locals |
| 7 byte-walking | 29 | 29 | fixed: 28 `payload += 4` -> `payload += sizeof(dword)` (`h_lcore.cpp`), 1 byte array arithmetic removed in `c_idf.cpp:116` | `ref/rea/ida/CORE/asm/10004D40.asm`, `1000D5C0.asm`; 0 row diffs |
| 8 magic/capacity | 25 | 25 | fixed: 3 `literal_array_extent` (`CORE.h:304,313,332`) via `CORE_NODE_DATA_WORD_COUNT 54` and `CORE_TOWN_RECORD_DATA_WORD_COUNT 4` (`CORE.h:59-60`); exception: 22 structural `sizeof(member) / sizeof(dword)` cursor steps in `PLAYER::SaveRecord`/`LoadRecord` (`d_player.cpp:223..243,261..281`) | `notes/core.md:1389-1414,1846`; `CHARACTER_EDITOR` sibling identity; helper rewrite regressed 1.0 -> 0.903226/0.783784 |

- Retained exceptions (with justification and AGENTS/notes/ref link):
  - Rule 5: `CORE_SCRIPT::LoadRecordByName` shared lookup/error join `goto check` at `d_player.cpp:551,563,578` and `check:` at `:568` (plus cleanup-exempt `goto fail`/`fail:` at `:554,558,576`). Reference `0x1000ecb0` shares the early fail tail at `0x1000eccd` for m_isOpen/header/CreateFile and keeps the inline ReadFile-fail tail; C2 CFG relayout/probe audit in `notes/core.md:1306-1355` found no clean source form with the reference early block; the structured `if/else` retest dropped the row 95.88 -> 86.73. Reference-matching goto kept.
  - Rule 8: 22 structural serialization/deserialization cursor advances `cursor += sizeof(member) / sizeof(dword);` in `PLAYER::SaveRecord` (`d_player.cpp:223,225,227,229,231,233,235,237,239,241,243`) and `PLAYER::LoadRecord` (`:261,263,265,267,269,271,273,275,277,279,281`). These convert the byte size of typed field blocks to dwords in the fixed `PLAYER_RECORD` record walk, not array capacity; reference `0x1000e570`/`0x1000e6a0` is instruction-identical to sibling `CHARACTER_EDITOR` `SerializeData`/`DeserializeData`; helper/typed-cursor rewrites regressed both rows (`notes/core.md:1846`, SaveRecord 1.0 -> 0.903226, LoadRecord 1.0 -> 0.783784). Both rows stay 100.00%.
- Original-engine bug references (`docs/original-engine-bugs.md`): existing CORE entries preserved; no new original-engine bug identified by this style-only batch.
- GOG patches (`docs/gog-binary-patches.md`): unchanged (`LCORE::UpdateLoadingScreen` behaviour and residue preserved).
- Cross-module checks (COMMON_H/extern vs definition/shared constants): `CORE.h`/`CORE_data.h`/`b_run_internal.h` have 0 external includes; only CORE sources were rebuilt; no COMMON_H or other module changes; `g_defaultIniValue[16]` was already `CORE_INI_DEFAULT_VALUE_CAPACITY 16` from B2.2.
- Mandatory checks after edits:
  - build.ps1: CORE accepted + analysis built with `pwsh 7`.
  - build_debug_vc6.py: `--target CORE --skip-build` parity `.text 0x1564a` bytes on both sides.
  - reccmp --nolib Accuracy/Progress: CORE 114/114 implemented, all 121 report rows equal to baseline (98.88% / 98.88%; before 98.88% / 98.88%, 0 row diffs); overall 4632/4632, 99.361729%.
  - datacmp: 76 variables, 0 issues; verexp: empty; annotations_lint --strict: clean; git diff --check: clean.
  - regress.py: no drops (row-by-row JSON comparison 0 diffs).
  - update_html.py --include-exact CORE: regenerated `CORE.html`, `CORE_full.html`, `CORE.json`, `CORE_full.json`, `index.html`; all 210 canonical JSON reports match `baseline-style-audit` semantically (0 row/matching/diff differences ignoring timestamp/source), other 208 canonical JSON untouched.
  - scanner after: `%TEMP%\opencode\style-audit-after-core.json` CORE candidate=26 (all documented above), likely_exempt=137, approved_exception=1; total candidate=989.
  - pytest: 177 passed.
- Open questions/residues: rule 5 block layout in `LoadRecordByName` (compiler tie-break, documented); structural serialization `sizeof/sizeof` steps kept as documented exceptions.

## R-016 develop cleanup (2027-01-02)

- `CORE_ACTION::LoadAction` byte-rotation `__asm` loop replaced with `RotateRightByte` (`COMMON_H/byte_ops.h`); exhaustive rotate behavior covered by `test/unit/test_r016_helpers.cpp`. `CORE` rebuilt clean.

## Original bug fixes in touched functions (2027-01-02)

- #57: `KEY_TABLE::Load` passes `sizeof(iniValue)` to `GetPrivateProfileStringA`; covered by `test/behavior/test_core_key_table.cpp`. `CORE` rebuilt clean.
- #10: `CORE_SCRIPT::LoadRecordAt` closes the second file handle when the requested index is not found; covered by `test/behavior/test_core_record_handle.cpp`. `CORE` rebuilt clean.
- #60: `LCORE::CheckQuests` uses the bounded `COMMON_H/quest_record.h` cursor helpers for all record fields and all seven string copies, rejecting oversized or truncated fields and NUL-terminating names; covered by `test/unit/test_helpers.cpp` including `quest_record_string_rejects_truncated_field_within_capacity` (length <= capacity, remaining-bytes guard). `CORE` rebuilt clean.

## Original bug fixes (2027-01-02)

- #2: `LCORE::CheckQuests` MATCH/PLAYSIDE location check now compares `g_worldTable.islands[nationIdx].name` with the quest location buffer instead of comparing the buffer with itself, so later islands are examined.
- #12: `LCORE::LoadGame` now closes the save file handle on every early failure path after opening it, and the quest extraction loop frees `questBuffer` even when the destination `CreateFileA` fails.
- #53: `GAME_DATE::Format` indexes the 0-based `g_monthNames` table with `m_time.m_month - 1` after validating month 1..12, eliminating the month-12 out-of-bounds read and month-name shift.
- #281: `CORE_ACTION::RunAction` computes hull and crew ratios with float division before casting instead of integer division.
- #282: `LCORE::SaveGame` writes an empty player record for ownerless/missing sea entities instead of dereferencing a NULL player.
- #283: `LCORE::LoadGame` grows/reallocates the player save buffer when a later record is larger instead of reusing a too-small first buffer; sea entity record allocation failure is checked, cleaned up, and the buffer freed.
- #284: `LCORE::ProcessMessage` for `MSG_CORE_SET_PLAYER_LOCATION` checks `targetIndex < m_playerCount` before writing a player profile location; out-of-range targets are ignored.
- #285: `LCORE::LoadSublevel` second `coreNode` hookup now also checks `m_selectedPlayer >= 0` before indexing `m_players`.
- #286: `ParseLocation` and the `SET DLINK` parser scan only up to the string NUL terminator; malformed text without delimiters no longer reads past the buffer and malformed DLINK specs are ignored.
- #287: `ParseQuotedValue` takes the destination capacity and copies at most `capacity - 1` bytes with a NUL terminator instead of unbounded `strcpy` into `g_scriptArgs[].text`.
- #288: `CORE_ACTION::RunAction` checks the quest `CreateFileA` handle before writing; on failure it frees the record buffer and logs a missing-quest message instead of reporting success. Also closes the record handle on its allocation failure.
- #289: `CORE_DIALOG::Parse` only stores links while `m_linkCount < CORE_DIALOG_LINK_CAPACITY`, preventing writes past `m_links[256]`.
- #391: `LCORE::WriteChunk` closes the source handle on `GetFileSize` failure and validates `ReadFile` result/byte count before writing; `LCORE::SaveDialogFiles` calls `FindClose` for both find handles.
- #393: `LCORE::SetStatusMessage` guards NULL `text` in the progress comparison and returns after clearing pending message fields instead of falling through to `strcpy`/`ControlMusic`.
- #394: `CORE_CompressFile` bounds its look-ahead loops by the remaining input size; `CORE_DecompressFile` preserves its input/size overflow checks, clamps a legacy final RLE-run overrun to `outSize` instead of failing (original compressor wrote trailing runs past `outSize`, original decompressor wrote exactly `outSize`; verified on 9 installed `.sav` files), rejects truncated streams when `outPos != outSize` without creating output, writes exactly `outSize` bytes and frees buffers on failure; covered by `group8_compress_decompress_roundtrip`, `group8_decompress_rejects_invalid_bounds`, `group8_decompress_rejects_truncated_stream` and `group8_decompress_accepts_legacy_final_run_overrun`; `CORE` rebuilt clean.
- `IDF` closes cleared handles, frees partial indexes, bounds filename copy and updates `m_currentRecord` on cache hits; `PLAYER::LoadRecord` defines skipped-rank `m_nextRank` as 3000 (#390/#392).
