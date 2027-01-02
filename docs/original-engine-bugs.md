# Bugs and defects in the original Sea Dogs 1 engine

> **Status: ACTIVE (2026-12-25).** Catalogue of bugs, undefined behaviour and
> accidental defects found in the shipped game code (`ref/MODULES/*.dll`,
> `ref/ENGINE.exe`) during reconstruction. These are **original-source defects**,
> not reconstruction mistakes. Matching `ref/` wins, so the reconstructed source
> normally preserves the observed behaviour; only an explicit user request
> changes it.

## Rules for entries

- A defect must be confirmed against `ref/` (ASM/pseudocode, address, bytes) or
  reproduced in the original installed game. Do not list a reconstruction
  mistake here unless it turned out to be faithful original behaviour.
- Give the module, function and reference address, our source path, the
  observable effect, the evidence (`notes/<target>.md`, REA dump or live test)
  and whether our build preserves, works around or fixes it.
- If a fix is ever approved, record it here with the commit/patch link while
  keeping the original-behaviour description intact.

## Entries

### 1. Transparency state leak during cannon fire and splashes (`FOUNTAIN` / `NAVIGATOR` / `ENGINE`)

Full analysis, reproduction and candidate fix: [`fountain-alpha-state-bug.md`](fountain-alpha-state-bug.md).

- `ENGINE::BindTexture` for 565-format textures (`header.m_format == 0`) sets
  `D3DTSS_ALPHAARG1 = D3DTA_DIFFUSE` and disables `D3DRENDERSTATE_ALPHATESTENABLE`.
  `FOUNTAIN::Realize` draws splash textures with that state but does not restore
  `ALPHAARG1`; later sail/shroud/compass vertices have diffuse alpha 0, so their
  transparent areas are filled black until another draw restores the alpha
  source. With the HUD hidden (Ctrl), no later alpha draw flushes the state, so
  the corruption persists across the frame.
- Confirmed on the original installed game (`C:\Program Files (x86)\1C\Sea Dogs\backup`)
  with the sea save and cannon fire.
- Reconstruction status: fixed in develop (2027-01-02): `FOUNTAIN::Realize` restores stage 0 `TEXTURE_STAGE_ALPHAARG1` to `RENDER_TA_TEXTURE`; `NAVIGATOR::Realize` performs a zero-area compass texture draw when the HUD is hidden to flush alpha state; tests: group9_fountain (`group9_fountain_realize_restores_alpha_arg1`); group9_navigator (`group9_navigator_realize_flushes_texture_alpha_when_hud_hidden`); FOUNTAIN and NAVIGATOR build.ps1 OK (NAVIGATOR RTM). Visual D3D verification not possible in this environment; state transitions verified with fake render service.

### 2. `LCORE::CheckQuests` compares a buffer with itself (`CORE`, `0x100092d0`)

- Source: `sd1_source/CORE/g_lcore.cpp`, `LCORE::CheckQuests`, case type 4 /
  sub 18, tag 7:
  `if (!strcmp(dataBuffer, dataBuffer))`.
- The comparison is always true. The loop then `break`s after its first
  iteration, so only `g_worldTable.islands[0].nation` is compared with `found`;
  the parsed name in `dataBuffer` is ignored and later islands are never
  examined. The original likely intended to compare the island name (or
  another field) with `dataBuffer`.
- Evidence: `notes/core.md` (`reference self-compare bug restored`), reference
  ASM/pseudocode at `0x100092d0`; commit `9ea52ecb` restored the behaviour.
- Reconstruction status: fixed in develop (2027-01-02): `LCORE::CheckQuests` MATCH/PLAYSIDE location check now compares `g_worldTable.islands[nationIdx].name` with the quest location buffer instead of comparing the buffer with itself, so later islands are examined; tests: test/behavior/group8_core_test.cpp (`group8_check_quests_match_uses_island_name`); CORE clean.

### 3. Self-copy `strcpy(m_name, m_name)` (`QUEST_EDITOR`, `ACTION_EDITOR`)

- `QUEST_EDITOR::ProcessMessage` (`0x10001950`), source
  `sd1_source/QUEST_EDITOR/QUEST_EDITOR.cpp:348`; and
  `ACTION_EDITOR::ProcessMessage` (`0x10001390`), source
  `sd1_source/ACTION_EDITOR/ACTION_EDITOR.cpp:285`.
- After creating the `.act` file and before `BuildMenu()`, the original calls
  `strcpy(m_name, m_name)` with both arguments resolving to `this+140`. It is a
  self-copy (no-op, and formally overlapping `strcpy` arguments); likely a
  typo for another buffer/name.
- Evidence: `notes/quest_editor.md` (verified in
  `ref/rea/ida/QUEST_EDITOR/asm/10001950.asm` at `0x10001a3d..0x10001a9d`,
  both arguments `this+140`); the identical case `0x393` sequence is present in
  the matched `ACTION_EDITOR::ProcessMessage` source.
- Reconstruction status: fixed in develop (2027-01-02): Removed the overlapping self-copy strcpy(m_name, m_name) after creating the .act/.ql file; bounded surrounding name handling remains; tests: action_message_name_and_path_are_bounded; quest_name_edit_is_bounded_and_not_self_copied; ACTION_EDITOR, QUEST_EDITOR built OK.

### 4. Uninitialized `imageHandle` passed to `BlitImage` (`INTRODUCTION`, `0x10001ee0`)

- Source: `sd1_source/INTRODUCTION/a_intro.cpp:335-340`,
  `INTRODUCTION::LoadRecord`.
- `int imageHandle;` is only assigned when `idf.FindField(rec, "image")` returns
  a non-null string. The code then calls
  `BlitImage(m_surfaceA, imageHandle, ...)` and `m_surfaceB` unconditionally, so
  a record without an `image` field reads an uninitialized stack value. This is
  undefined behaviour (arbitrary image/surface handle; wrong blit or crash).
- Evidence: `notes/introduction.md` (`The local int image; is loaded
  uninitialized on the no-image path in the reference ... original UB/bug`).
- Reconstruction status: fixed in develop (2027-01-02): the missing-image record path no longer reads an uninitialized handle; `BlitImage` receives -1 and its `image >= 0` guard skips the blit. Tests: `test/behavior/group8_intro_test.cpp` (`group8_intro_load_record_bounds_line_copy_and_missing_image`) uses a counting `IntroCountingApi2D` and asserts zero `LoadSprite`/`GetSpriteRect`/`DrawSpriteBlend` calls on the missing-image path (the old uninitialized handle value cannot be forced deterministically, but the corrected no-call path is now locked); INTRODUCTION built OK.


### 5. `RAIN::Init`: wrong null check and uninitialized drop template (`Rain`, `0x100011f0`)

- Source: `sd1_source/Rain/b_rain.cpp:36-38,58-61`.
- After `m_sound = GetService(layer, 3)`, the reference checks
  `if (!m_service)` a second time instead of `if (!m_sound)`. A missing sound
  service therefore passes the check, and the subsequent
  `m_sound->PlaySoundByName("rain", ...)` dereferences null.
- `CVECTOR originDrop;` is an uninitialized stack vector copied into all 100
  initial drops (`m_drops[i] = originDrop;`), leaving the drop fields
  uninitialized (C4700; undefined values for the initial rain drops).
- Evidence: `notes/rain.md` (both notes; the reference copies the three
  uninitialised stack dwords and repeats `m_service` check verbatim).
- Reconstruction status: fixed in develop (2027-01-02): `RAIN::Init` checks `m_sound` after the context-3 lookup and initializes `originDrop` to `(0, 0, 0)` before copying it into all 100 initial drops; behavior covered by `test/behavior/test_rain_init.cpp`. `Rain` rebuilt clean.

### 6. Leftover `int3` debug trap in `BuildStrip` (`WaterTrail`, `0x10002130`)

- Source: `sd1_source/WaterTrail/c_points.cpp` (`BuildStrip`).
- The reference contains a literal `int3` byte at `0x10002500` inside the
  degenerate zero-length-first-edge branch (also the reason for its trailing
  `0x10002501..0x10002530` padding-class span). If that branch is reached the
  shipped code raises a breakpoint exception instead of taking the zero-length
  fallback; it looks like a leftover debug/assert trap.
- Evidence: `notes/watertrail.md` (`BuildStrip` caveat and structural audit).
- Reconstruction status: fixed in develop (2027-01-02): the debugger trap was removed; the degenerate branch takes the existing zero-length fallback (`g_edgeLengthScale` inverse when nonzero, otherwise `g_projectionMode = 1`). `WaterTrail` rebuilt clean.

### 7. `STATUS_PATH::GetPairScaled` ignores `sy` and scales both axes by `sx` (`STATUS`, `0x10010fb0`)

- Source: `sd1_source/STATUS/u_path.cpp:527-560`,
  `STATUS_PATH::GetPairScaled(const char *app, const char *key, int *out, float sx, float sy)`.
- The function accepts separate `sx` and `sy` scale factors (canonical symbol
  `?GetPairScaled@STATUS_PATH@@QAEXPBD0PAHMM@Z`, `retn 14h`; callers pass
  `g_scaleXBase, g_scaleYBase`), but after `sscanf(tmp, "%d,%d", out, out + 1)`
  it computes both coordinates with `sx`:
  `out[0] = (int)((double)out[0] * sx); out[1] = (int)((double)out[1] * sx);`.
  `sy` is never read; Y positions of skill-start/edit-box/button positions are
  wrong whenever the X and Y scale bases differ.
- Evidence: `notes/status.md` (`GetPairScaled` closure and `CSStuff::Init` REA
  recheck: "preserves the reference behavior of scaling both axes by `sx`"),
  source comment in `u_path.cpp`, commit `2796104b` (`docs(STATUS): note
  reference sy bug in GetPairScaled`).
- Reconstruction status: fixed in develop (2027-01-02): `GetPairScaled` scales `out[0]` by `sx` and `out[1]` by `sy`; behavior covered by `test/behavior/test_status_path.cpp`. `STATUS` rebuilt clean.

### 8. Minor string typo (`DRUNKARD`)

- Source: `sd1_source/DRUNKARD/b_drunkard.cpp:376`,
  `MessageBoxA(..., "error load druncard prior", ...)` (reference `0x1000a208`).
- "druncard" is a typo for "drunkard"; harmless to logic, but part of the
  shipped strings and preserved byte-for-byte.
- Evidence: `notes/drunkard.md`.
- Reconstruction status: fixed in develop (2027-01-02): Changed the preserved typo string "error load druncard prior" to "error load drunkard prior"; tests: MessageBox path is not exercised headlessly; literal verified in source and DRUNKARD target build; drunkard OK (build.ps1 -Target drunkard).

### 9. `ISLAND::LoadContext` operator-precedence flag test (`ISLAND`, `0x100024a1`)

- Source: `sd1_source/ISLAND/c_island.cpp` (`ISLAND::LoadContext`): the
  reference expression `if (!fortContext->m_extraState.m_flags & 1)` reads the
  rig flags word now named `PLAYER_RIG_DATA::m_rigFlags`, whose bit 0 is
  `PLAYER_RIG_FLAG_DAMAGE_INITIALIZED` (`0x1`).
- Because `!` binds tighter than `&`, the original evaluates
  `(!m_rigFlags) & 1`, i.e. it tests whether the whole `m_rigFlags` dword is
  zero, not whether bit 0 is clear. The reference confirms this with
  `cmp edx,edi; sete cl; test cl,1` at `0x100024ad..0x100024b4` (with
  `edi == 0`), and skips the state-reset block whenever any flag bit is set.
  The likely intent was `!(m_rigFlags & PLAYER_RIG_FLAG_DAMAGE_INITIALIZED)`.
- Evidence: `ref/rea/ghidra/ISLAND/asm/10002270.asm` lines 171-188;
  `notes/island.md` (`LoadContext` closure).
- Reconstruction status: fixed in develop (2027-01-02): `LoadContext` tests `!(m_rig.m_rigFlags & PLAYER_RIG_FLAG_DAMAGE_INITIALIZED)` so bit 0 alone controls the reset; flags 0/1/2 covered by `test/behavior/test_island_context.cpp`. `ISLAND` rebuilt clean.

### 10. `CORE_SCRIPT::LoadRecordAt` leaks the record-file handle when the index is not found (`CORE`, `0x1000ea80`)

- Source: `sd1_source/CORE/d_player.cpp`, `CORE_SCRIPT::LoadRecordAt`.
- The function opens the script file a second time with `CreateFileA` and scans
  records in a `for (current = 0; current < header[1]; ++current)` loop.  If
  `index` does not match any record, the loop exhausts and falls into the inline
  `return 0` epilogue at `0x1000ebb9` without closing the handle; the
  `CloseHandle(f)` block at `0x1000ec68` is reached only from the `ReadFile`
  and `malloc` failure branches.
- Evidence: REA IDA/Ghidra ASM at `0x1000ea80` (second `CreateFileA` result in
  `ebp`, loop back-edge `jl 0x1000eb7b`, loop-exhaustion epilogue
  `0x1000ebb9..0x1000ebc5` with no `CloseHandle`, shared close block
  `0x1000ec68..0x1000ec6f`), pseudocode `1000EA80.c`; `notes/core.md`
  (`CORE_SCRIPT::LoadRecordAt` functional identity).
- Reconstruction status: fixed in develop (2027-01-02): `CORE_SCRIPT::LoadRecordAt` closes the second file handle after an unsuccessful record scan; covered by `test/behavior/test_core_record_handle.cpp` (missing-index handle count and requested-record case). `CORE` rebuilt clean.

### 11. `NAVIGATOR::DrawMap` returns an undefined value on the normal path (`NAVIGATOR`, `0x100078d0`)

- Source: `sd1_source/NAVIGATOR/h_mapui.cpp`, `NAVIGATOR::DrawMap`.
- The function is declared `int DrawMap()` (`?DrawMap@NAVIGATOR@@QAEHXZ`) but
  the reference epilogue performs only the final void
  `m_renderService->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0)` call
  and then pops the frame and returns; there is no `xor eax,eax` or other
  assignment to EAX on the exit path (`0x1000818c..0x100081a8`), so the
  returned `int` is whatever EAX happens to hold after the service call. The
  only caller (`e_entity.cpp`) ignores the result.
- Evidence: `ref/rea/ida/NAVIGATOR/asm/100078D0.asm` lines 609-620 (single
  `retn`, no EAX write after the vtable `+0x6C` call); REA IDA pseudocode
  `100078D0.c` line 394 returns the call expression.
- Reconstruction status: fixed in develop (2027-01-02): `DrawMap` normal exit already returns deterministic 0 in current source; added regression test; tests: test_group1_navigator.cpp (`navigator_draw_map_returns_zero_on_normal_path`); NAVIGATOR build.ps1 OK; group1_navigator 16 tests / 49 checks / 0 failures.

### 12. `LCORE::LoadGame` leaks its file handle on failure paths and the quest buffer on write-open failure (`CORE`, `0x1000b0f0`)

- Source: `sd1_source/CORE/i_save.cpp`, `LCORE::LoadGame`.
- The reference returns 0 without `CloseHandle` when the header allocation,
  player array allocation, player construction, save-buffer allocation, land
  or sea record count (>= 32) or sea player construction fails (for example
  `0x1000b1b6`, `0x1000b221`, `0x1000b298`, `0x1000b8ce`, `0x1000bbbc`);
  only the quest malloc failure closes the handle (`0x1000b733`). In the quest
  extraction loop the buffer is freed (`0x1000b631`) only inside the block
  entered when `CreateFileA` returns a valid handle, so a failed destination
  open leaks the allocated buffer.
- Evidence: REA IDA ASM/pseudocode at `0x1000b0f0` (failure epilogues without
  `CloseHandle`, `CreateFileA` invalid-handle jump `0x1000b618` reaching the
  loop increment while free is at `0x1000b631`); `notes/core.md`
  (`LCORE::LoadGame` functional identity).
- Reconstruction status: fixed in develop (2027-01-02): `LCORE::LoadGame` now closes the save file handle on every early failure path after opening it, and the quest extraction loop frees `questBuffer` even when the destination `CreateFileA` fails; tests: test/behavior/group8_core_test.cpp (`group8_load_game_releases_handle_on_header_failure`); CORE clean.

### 13. `RansackWindowButtonNotify` returns an undefined EAX value (`RANSACK`, `0x10001ef0`)

- Source: `sd1_source/RANSACK/c_win.cpp`, `RansackWindowButtonNotify`.
- The function is declared `int __fastcall` (`?RansackWindowButtonNotify@@YIHPAVCButton@@PAVUI_DIALOG_WINDOW@@@Z`)
  but the reference has no `return` statement and falls through its final
  `m_redraw = 1` store straight to the epilogue (`0x10001fea..0x10001fee`).
  The returned value is therefore whatever EAX holds: the clicked flag loaded
  for the `if (clicked)` test, 0 when not clicked, or the EAX left by the
  `RANSACK_UI_MANAGER::UiRemove` call in the handled-button cases. Callers
  ignore the result, but this is non-void fall-off undefined behaviour.
- Evidence: REA IDA ASM at `0x10001ef0` (`mov eax,[esp+0xc]; test eax,eax`
  before the switch, no EAX write on the final `m_redraw` path); `notes/ransack.md`
  (`RansackWindowButtonNotify functional identity and closure`).
- Reconstruction status: fixed in develop (2027-01-02): `RansackWindowButtonNotify` now returns 1 after updating `m_redraw` instead of falling off the end with an undefined EAX value; tests: `group7_ransack` / `ransack_window_button_notify_returns_success` (cleared redraw state, calls notify, checks return 1 and redraw 1); RANSACK (SD1_TC=rtm) rebuilt clean.

### 14. `Ransack2D::AttachEditBoxButtons` dereferences a null button pointer on allocation or setup failure (`RANSACK`, `0x1000c9b0`)

- Source: `sd1_source/RANSACK/e_2d.cpp`, `Ransack2D::AttachEditBoxButtons`.
- Both button creation blocks release the new `RansackButton` on `Setup`
  failure and leave the result pointer at 0 (the `operator new` failure path
  also sets it to 0), then unconditionally store that pointer in
  `edit->m_scrollUp` / `edit->m_scrollDown` and call the virtual `SetWidth(60)`
  through it. The reference reaches `xor ecx,ecx; jmp 0x1000ca68` (first
  button) and `xor ecx,ecx` at `0x1000cad8` (second button), then executes
  `mov eax,[ecx]` and `call dword ptr [eax+18h]` with `ecx` equal to 0.
- Evidence: REA IDA ASM `ref/rea/ida/RANSACK/asm/1000C9B0.asm`
  (`0x1000ca0e..0x1000ca72`, `0x1000ca97..0x1000caa3`,
  `0x1000cad8..0x1000cae7`); `notes/ransack.md`
  (`Ransack2D::AttachEditBoxButtons functional identity and matching closure`).
- Reconstruction status: fixed in develop (2027-01-02): `Ransack2D::AttachEditBoxButtons` already has null guards around both `up->SetWidth(60)` and `down->SetWidth(60)` in develop (existing allocation/setup failure paths leave the pointer null and skip the virtual call); verified in source and rebuilt; tests: Allocation/setup failure is not injectable because `CButton::Setup` always succeeds in this module; verified by source inspection and RANSACK build; RANSACK (SD1_TC=rtm) rebuilt clean.

### 15. `Layout` reads an uninitialized `line[]` buffer and subtracts off-by-one glyph widths (`STATUS`, `0x1000f4f0`; same body in `INTRODUCTION`, `0x100044a0` and `INTRODUCTION_NEW`, `0x10004520`)

- Source: `sd1_source/STATUS/u_control.cpp`, `CEdit::Layout`; the identical
  instruction body exists in `sd1_source/INTRODUCTION/e_textbox.cpp`,
  `INTRO_TEXTBOX::Layout`, and `sd1_source/INTRODUCTION_NEW/e_textbox.cpp:54-147`
  (`char line[1024]`, `line[0] = 0`, no stores to `line[]`, read of
  `line[charCount - 1]` at `:135-138`, width subtraction at `:105-106` before
  the pointer decrement).
- The line-scanning loop updates `lineWidth`/`charCount` but never stores the
  consumed characters into the local `char line[1024]`; only `line[0] = 0` is
  written. The later trailing-trim block nevertheless reads
  `line[charCount - 1]` (for both CR and LF), so it inspects uninitialized
  stack bytes and may truncate the returned line count when a stale CR/LF is
  present. This is undefined behaviour.
- While backing up to a word boundary, `breakScan` (and `scan` in the fallback
  trim) already points one character past the last character counted in
  `lineWidth`, yet the loops subtract `glyphs[(unsigned char)*breakScan].cx` /
  `glyphs[(unsigned char)*scan].cx` before decrementing the pointer: they use
  the width of the next, not-yet-included character instead of the character
  being removed. The computed line widths for wrapped lines are therefore
  off by one glyph position.
- Evidence: REA IDA/Ghidra ASM `ref/rea/ida/STATUS/asm/1000F4F0.asm`
  (`0x1000f50e`/`0x1000f594` initialize only `line[0]`; no store to the line
  buffer in `0x1000f59b..0x1000f5bc`; read of `line[edi-1]` at
  `0x1000f685`/`0x1000f690`; width subtraction before pointer decrement at
  `0x1000f631..0x1000f63a` and `0x1000f65c..0x1000f669`), the byte-identical
  `ref/rea/ida/INTRODUCTION/asm/100044A0.asm`, and the same 185-instruction body
  in `ref/rea/ida/INTRODUCTION_NEW/asm/10004520.asm`.
- Reconstruction status: fixed in develop (2027-01-02): trimming and wrap loops subtract the removed glyph width (`prevChar` / `*(scan - 1)`) instead of the next character; the previously removed local `line[]` buffer is not present in current sources; tests: group9_status, group9_intro_old, group9_intro_new (`group9_*_layout_uses_removed_glyph_width`); STATUS, INTRODUCTION, INTRODUCTION_NEW OK.

### 16. `CSOUND::ControlSound` returns an undefined `char` on fallthrough and error paths (`ENGINE`, `0x423590`)

- Source: `sd1_source/ENGINE/g03_sound.cpp`, `CSOUND::ControlSound`.
- The function is declared `char` (`?ControlSound@CSOUND@@QAEDID@Z`) but the
  reference has no value-setting `return` on its shared exit: the
  `m_dsound == 0` path leaves `EAX = 0` from the pointer load, the
  `m_soundDisabled` path leaves `EAX` as the `m_dsound` pointer with `AL =
  m_soundDisabled` (1), the out-of-range/null-buffer paths leave `AL` from the
  index/load, and the `id == -1` sweep leaves the last `Stop` `HRESULT`. Only
  the `start`/`Stop` buffer paths return the low byte of the `Play`/`Stop`
  `HRESULT`. Callers (`ENGINE_SOUND_API::ControlSound`, `0x402F00`) ignore the
  result, so this is non-void fall-off undefined behaviour.
- Evidence: REA IDA ASM `ref/rea/ida/ENGINE/asm/423590.asm` (shared epilogue
  `0x423656..0x423658` has no `xor al, al`; `0x4235a0` loads `AL` with
  `m_soundDisabled`; the `Play`/`Stop` paths at `0x4235f8`/`0x423618` return
  directly; `notes/engine.md` `CSOUND::ControlSound`).
- Reconstruction status: fixed in develop (2027-01-02): `CSOUND::ControlSound` now has an explicit `return 0` on the shared exit (disabled device, out-of-range/null buffer and `SOUND_ID_ALL` paths); Play/Stop low-byte results on the buffer paths are preserved; tests: DirectSound/SERVER linkage is not available in the behavior harness; ENGINE rebuilt clean and all return paths were verified in source. Shared sound helpers covered by `group7_engine` sound helper test; ENGINE (SD1_TC=rtm) rebuilt clean.

### 17. `STATUS_CreateScroll` passes four pointers to an eight-conversion `sscanf` format (`STATUS`, `0x10006c90`)

- Source: `sd1_source/STATUS/s_chest.cpp`, `STATUS_CreateScroll`.
- The helper calls `sscanf(value, "%d,%d,%d,%d,%d,%d,%d,%d", &value0, &value1,
  &value2, &value3)` with only four destination pointers for eight `%d`
  conversions. If a scroll configuration string contains more than four
  numbers, `sscanf` reads four nonexistent variadic pointer arguments off the
  stack and writes the parsed integers through them, causing undefined
  behaviour / stack corruption.
- Evidence: REA IDA ASM `ref/rea/ida/STATUS/asm/10006C90.asm` (`push` of four
  `lea` pointers followed by `push offset "%d,%d,%d,%d,%d,%d,%d,%d"` at
  `0x10006c93..0x10006caf`) and `sd1_source/STATUS/0_data.cpp`
  (`g_strFormatInt8` at `0x10021dc4`).
- Reconstruction status: fixed in develop (2027-01-02): `STATUS_CreateScroll` parses four values through `ParseFourCommaIntegers` (`COMMON_H/parse_int_list.h`, `"%d,%d,%d,%d"`), so extra numbers are ignored without reading extra variadic pointers; four-value and longer strings covered by `test/unit/test_helpers.cpp`. `STATUS` rebuilt clean.

### 18. `CSOUND::ReleaseStreams` falls off the end without returning a value (`ENGINE`, `0x424830`)

- Source: `sd1_source/ENGINE/g03_sound.cpp`, `CSOUND::ReleaseStreams`.
- The function is declared `dword` (`?ReleaseStreams@CSOUND@@QAEKXZ`) but the
  reference has no value-setting `return` before its shared epilogue: after
  releasing the last interface (`m_basicAudio`), `EAX` is left as the `Release`
  `HRESULT` when that branch is taken, or as `0` from the null-pointer test
  when it is skipped. Callers ignore the result, so this is non-void fall-off
  undefined behaviour.
- Evidence: REA IDA ASM `ref/rea/ida/ENGINE/asm/424830.asm` (and the Ghidra
  dump `ref/rea/ghidra/ENGINE/asm/424830.asm`) at `0x424874..0x424889`:
  `call [edx+8]`, `mov dword ptr [esi+8],0`,
  `mov byte ptr [esi+0x46e8],1`, `pop esi`, `ret` with no `eax` assignment;
  `notes/engine.md` `CSOUND::ReleaseStreams`.
- Reconstruction status: fixed in develop (2027-01-02): `CSOUND::ReleaseStreams` now returns 0 deterministically after releasing all four interfaces and setting `m_musicDisabled`, removing the pragma-wrapped fall-off; tests: DirectSound/COM filter-graph teardown is not runnable in the behavior harness; ENGINE rebuilt clean and return/cleanup paths verified in source; ENGINE (SD1_TC=rtm) rebuilt clean.

### 19. `CMainMap::LoadIslands` leaks the `LOCALIZED_PATH` allocation when the islands IDF fails to open (`MAP`, `0x100033b0`)

- Source: `sd1_source/MAP/10_cmainmap1.cpp`, `CMainMap::LoadIslands`.
- The function allocates `new LOCALIZED_PATH(...)` (the 0x700-byte path object
  historically called `MAP_PATH`) and then checks
  `m_idf.Open("RESOURCE\\WORLDS\\islands_x.idf")`. The `delete mapPath` call
  is inside the success branch only; the failed-open path returns immediately, so
  the 0x700-byte `LOCALIZED_PATH` object (and its internal state) is leaked
  whenever the IDF cannot be opened.
- Evidence: REA IDA ASM `ref/rea/ida/MAP/asm/100033B0.asm`: `operator new` at
  `0x100033e6`, `LOCALIZED_PATH` constructor at `0x1000340e`, the failed-open
  `jz 0x10003778` at `0x1000342e` jumps to the epilogue after the frame
  restore label, while the destructor/`operator delete` call is at
  `0x10003763`/`0x10003769` inside the success path after
  `CScrollBar::SetScrollRange` at `0x10003746`; `notes/map.md`.
- Reconstruction status: fixed in develop (2027-01-02): `CMainMap::LoadIslands` releases the `LOCALIZED_PATH` allocation when the islands IDF fails to open; tests: code inspection and MAP build; allocation leak path is not directly observable in the behavior harness; MAP clean.

### 20. `CMainMap::DrawIslandsFlags` divides by `g_flagMissing[nation]` without a zero guard (`MAP`, `0x10008390`)

- Source: `sd1_source/MAP/10_cmainmap4.cpp`, `CMainMap::DrawIslandsFlags`.
- For every active island with `nation >= 0`, the reference computes the flag
  texture index as unsigned
  `((unsigned)g_flagCounts[nation] >> 8) % (unsigned)g_flagMissing[nation]`
  with no test that `g_flagMissing[nation]` is nonzero.
  `CMainMap::LoadFlags` only assigns `g_flagMissing[i] = j` when a
  `flags\gerb%d-%d.tga` load fails (`0x10001cb1`); the array is zero-initialized
  and is never set to 10, so if all ten flag textures for a nation load,
  `g_flagMissing[nation]` stays 0 and the `div` at `0x1000847a` raises
  divide-by-zero.
- Evidence: REA IDA ASM `ref/rea/ida/MAP/asm/10008390.asm` at
  `0x1000846e..0x10008481`: `mov eax, dword_100206F8[ecx*4]`, `shr eax, 8`,
  `xor edx, edx`, `div dword_1002070C[ecx*4]`; `LoadFlags`
  `ref/rea/ida/MAP/asm/10001C30.asm` at `0x10001c66`/`0x10001cb1`; data
  initialization in `sd1_source/MAP/0_globals.cpp`; `notes/map.md`.
- Reconstruction status: fixed in develop (2027-01-02): `LoadFlags` initializes `g_flagMissing[i]` to `MAP_FLAG_FRAME_COUNT` (still overwritten with `j` on first failed frame), and `DrawIslandsFlags` skips nations with `g_flagMissing <= 0` instead of dividing by zero; tests: test/behavior/group8_map_test.cpp (`group8_map_load_flags_sets_default_missing_and_draw_guards_zero`); MAP clean.

### 21. Transposed loop bounds and source stride in `CMainMap::ShowCell` / `ShowIslandCell` (`MAP`, `0x10003bf0` / `0x100039b0`)

- Source: `sd1_source/MAP/10_cmainmap3.cpp`, `CMainMap::ShowCell`.
- The reference loops use the sprite rectangle width (`rc.right`, `mapWidth
  offset +0x18`/`[ebp-0x18]`) as the outer row count and the height (`rc.bottom`,
  `[ebp-0x14]`) as the inner column count, while the destination strides by
  `m_mapCloseRect.right` and the source offset advances by `rc.right`
  (`srcWidth`). A correctly written rectangle copy would loop
  `row < rc.bottom` and `col < rc.right`; for any non-square sprite the
  reference therefore processes the wrong number of rows/columns and can read
  beyond the source pixel row (and leaves part of the destination unrealized).
- Evidence: REA IDA ASM `ref/rea/ida/MAP/asm/10003BF0.asm`:
  `0x10003d3a cmp ecx, [ebp-0x18]` (outer count = `rc.right`),
  `0x10003d48 cmp esi, [ebp-0x14]` (inner count = `rc.bottom`),
  `0x10003d56` uses outer `ecx` for `dy`, `0x10003d76..0x10003d7e` uses inner
  `esi` for the source/destination column, and `0x10003dce` advances the
  source index by `rc.right`. `ShowIslandCell` at `0x100039b0` has the same
  pattern (`0x10003ae1`/`0x10003aef`/`0x10003af4`/`0x10003afd`/`0x10003b78`).
- Reconstruction status: fixed in develop (2027-01-02): `ShowIslandCell` and `ShowCell` now iterate rows by `rect.bottom` (height) and columns by `rect.right` (width), matching the source stride `inputWidth = rect.right`; tests: test/behavior/group8_map_test.cpp (`group8_map_show_island_cell_uses_sprite_dimensions`, `group8_map_show_cell_uses_sprite_dimensions`); MAP clean.

### 22. Uninitialized `bestPoint` in `Camera::Execute` (`CAMERA_FOLLOW`, `0x10001410`)

- Source: `sd1_source/CAMERA_FOLLOW/b_camera.cpp`, `Camera::Execute` look-mode
  collision loop.
- The reference declares the local `bestPosition` CVECTOR without initializing
  it, sets it only inside the triangle-edge hit branch (`0x1000212c..0x10002138`),
  and then unconditionally copies the three stack slots `[ebp-0xcc]..[ebp-0xc4]`
  to `localPos` after the part/triangle loops (`0x10002172..0x10002190`). If
  `traceDistance > 1.0f` but no edge produces a hit (no write to those slots),
  the copy reads uninitialized stack data and passes it to the second `trace`
  call.
- Evidence: REA IDA ASM `ref/rea/ida/CAMERA_FOLLOW/asm/10001410.asm`:
  `0x10001848` only initializes `bestHitT` (`var_D4 = 1.0f`); the first writes
  to `var_CC/var_C8/var_C4` are at `0x1000212c/0x10002132/0x10002138`, and
  `0x10002172` copies them into `localPos` (`var_B4/B0/AC`) with no branch
  guarding the no-hit path. `ref/rea/ghidra/CAMERA_FOLLOW/pseudocode/functions/10001410.c`
  shows the same uninitialized/only-set-inside-hit flow.
- Reconstruction status: fixed in develop (2027-01-02): Initialize `bestPoint` to the current `lookAtPos` before the look-mode edge search so the no-hit path never copies uninitialized stack data into the second trace; tests: group5_test_camera_follow.cpp (`camera_execute_look_mode_missing_track_uses_current_position`); CAMERA_FOLLOW exit=0.

### 23. Uninitialized `delay` in `MAP_PLAYER::PlayerUpdate` when the rank loop is skipped (`MAP`, `0x1000BA90`)

- Source: `sd1_source/MAP/9_mapentity.cpp`, `MAP_PLAYER::PlayerUpdate`.
- The reference body has no initialization for the local rank-delay
  accumulator before the `for (i = 0; i < count; ++i)` loop; the loop sets it
  to 3000 only on `i == 0` and multiplies the previous value otherwise. When
  `count = ++m_rankNum` is `<= 0`, the zero-trip test skips the loop and the
  epilogue still loads the local and stores it to `m_nextRank`.
- Evidence: REA IDA ASM `ref/rea/ida/MAP/asm/1000BA90.asm`: after the
  `count` setup at `0x1000bac5..0x1000bad4`, `test ebx, ebx`/`jle` skips the
  loop; the skipped-path load is `0x1000bb02 mov edx, [esp+10h+arg_0]` and the
  store is `0x1000bb0a mov [esi+84h], edx`, with no stack store initializing
  that slot. The only writes to `[esp+10h+arg_0]` are inside the loop branches
  (`0x1000bae0`, `0x1000baf9`). The local's stack slot is the incoming
  `timeValue` argument home, so the shipped binary's skipped-path result is the
  stale argument value rather than 3000 (C++ source UB).
- Caveat: the binary's zero-trip result is deterministic (the incoming
  `timeValue` home slot), not arbitrary stack garbage; whether the original
  source declared `delay` uninitialized or intentionally initialized it from
  `timeValue` cannot be proven from the binary, and normal player data starts
  with a non-negative rank count. This source-level UB is inferred from the
  reconstruction, not a deviation from `ref/`.
- Reconstruction status: fixed in develop during the 2027-01-02 lint cleanup;
  `delay` is initialized to `0` (`int delay = 0;`).

### 24. No-op zero-length fill of glyph rects (`ENGINE`, `0x40e260`)

- Source: `sd1_source/ENGINE/g05_bfont.cpp`, `ENGINE_RENDER_CACHE::Load`.
- The reference unconditionally emits the setup for `memset(m_glyphRects,
  sizeof(m_glyphRects), 0)`: `xor ecx, ecx` (length 0) at `0x40e285`,
  `mov eax, 0x1000` (fill value, the array size) at `0x40e28d`, and
  `lea edi, [ebx+0x44]` (destination) at `0x40e299`, followed by no store at
  all (with `mov [ebx+104Ch], eax` at `0x40e287` in between). The likely intent
  was to clear `m_glyphRects` with `memset(m_glyphRects, 0,
  sizeof(m_glyphRects))` (or `FillMemory` with its length/fill arguments
  swapped), but the zero length makes the call a no-op.
- Effect: `m_glyphRects` entries not present in the font header are never
  cleared by `Load`; the constructor clears only `m_entries`. `g_renderCache`
  is a global (BSS zero-initialized), so unlisted glyph codes are zero on the
  first load rather than indeterminate; the defect is latent on a single load
  and leaves stale rect data if `Load` runs again.
- Evidence: `ref/rea/ida/ENGINE/asm/40E260.asm` lines
  `0x40e285`/`0x40e28d`/`0x40e299`; the rest of `Load` matches 100.00% only
  when the source contains that exact zero-length `memset`.
- Reconstruction status: fixed in develop during the 2027-01-02 lint cleanup;
  now `memset(m_glyphRects, 0, sizeof(m_glyphRects));`.

### 25. Sprite index `-1` reads before `m_sprites` (`ENGINE`, `0x40c210`, `0x40c260`)

- Source: `sd1_source/ENGINE/g04_render.cpp`, `ENGINE::GetSpriteDC` and
  `ENGINE::ReleaseSpriteDC`.
- Both reference bodies validate the index with `cmp eax, -1; jl` followed by
  `cmp eax, 0x400; jge`, so `index == -1` passes the range check and is used
  directly in `[ecx + eax*4 + 0x98178]`. With `eax == -1` this reads
  `0x98174`, the last dword (`m_bpp`) of the final texture entry
  `m_textures[0x7FF]`, and treats it as an `IDirectDrawSurface4 *`; `GetSpriteDC`
  then calls its virtual `GetDC` (`vtable + 0x44`) and `ReleaseSpriteDC` calls
  `ReleaseDC` (`vtable + 0x68`).
- Effect: `index == -1` is accepted by the guard but accesses the wrong slot
  instead of `m_renderSurface` or returning failure. If the preceding dword is
  nonzero, the call dereferences it as a COM surface pointer.
- Evidence: `ref/rea/ida/ENGINE/asm/40C210.asm` (`0x40c214..0x40c233`) and
  `40C260.asm` (`0x40c264..0x40c283`), plus the layout in
  `sd1_source/ENGINE/ENGINE_SERVER_TYPES.h` (`m_textures` ends at `+0x98177`,
  `m_sprites` starts at `+0x98178`).
- Reconstruction status: fixed in develop (2027-01-02): `GetSpriteDC` and `ReleaseSpriteDC` now use `m_renderSurface` explicitly for `index == -1` and only index `m_sprites[index]` when `index >= 0`, so `-1` never reads before `m_sprites`; tests: D3D surface DC acquisition requires a live DirectDraw surface; ENGINE rebuilt clean and guard/indexing verified in source; ENGINE (SD1_TC=rtm) rebuilt clean.

### 26. Trailing `%` hangs and `%s` overflows the format buffer (`ENGINE`, `0x40e860`)

- Source: `sd1_source/ENGINE/g05_bfont.cpp`, `ENGINE_DrawFormattedText`.
- At `0x40e942..0x40e948` the `%` handler tests `format[pos + 1]` and, when it
  is zero, jumps directly to the loop condition at `0x40eb42` without
  advancing `pos`. The loop then reads the same `%` again and repeats
  forever. The `%s` case at `0x40ea57..0x40ea8d` inlines `strcpy` into the
  256-byte `g_textFormatBuffer` with neither a NULL check nor a length check.
- Effect: a format string ending in a bare `%` spins forever; `%s` with a
  NULL pointer dereferences null, and a long `%s` argument overflows the
  global buffer.
- Evidence: `ref/rea/ida/ENGINE/asm/40E860.asm` lines `0x40e942`, `0x40e948`,
  `0x40eb42`, and `0x40ea57..0x40ea8d`.
- Reconstruction status: fixed in develop (2027-01-02): `ENGINE_DrawFormattedText` advances past a trailing `%` instead of looping forever, and `%s` treats NULL as empty and copies into `g_textFormatBuffer` with capacity-1 truncation and explicit NUL; tests: `group7_engine` / `engine_draw_formatted_text_handles_trailing_percent_and_long_string` (trailing `%` terminates after 3 glyph draws, 319-char `%s` yields 255-byte terminated buffer, NULL `%s` draws nothing); ENGINE (SD1_TC=rtm) rebuilt clean.

### 27. Swapped half-texel offsets in `FontTexturePage::BuildAtlasPage` (`ENGINE`, `0x40cb70`)

- Source: `sd1_source/ENGINE/g05_gdi.cpp`, `FontTexturePage::BuildAtlasPage`.
- The function computes `halfH = 0.5f / height` (stored at `[esp+0x28]` at
  `0x40cc21`) and `halfW = 0.5f / width` (stored at `[esp+0x24]` at
  `0x40cc3a`), but applies `halfW` to the vertical `v0` coordinate and `halfH`
  to the horizontal `u1` coordinate: `0x40ccfc..0x40cd04` computes
  `v0 = y / fHeight + [esp+0x24]`, and `0x40cd0b..0x40cd1d` computes
  `u1 = (x + size.cx) / fWidth + [esp+0x28]`. The other two coordinates use the
  matching half extents (`u0` adds `halfW`, `v1` adds `halfH`).
- Evidence: `ref/rea/ida/ENGINE/asm/40CB70.asm` (`0x40cbe0..0x40cc3a` for
  the two reciprocals, `0x40ccb1..0x40cd33` for the four UV stores). The same
  swapped use of the width/height half-texel values is present in the later
  PotC 1.03 descendant `DX8RENDER/font3d.cpp`, confirming the original form.
- Effect: for a non-square atlas page, `v0` would use the width half-texel
  and `u1` the height half-texel. Both current callers in
  `FontTexturePage::Load` pass equal width and height (`factor`/`factor` and
  `m_maxTextureSize`/`m_maxTextureSize`), so the two values are numerically
  equal today and the defect is latent.
- Reconstruction status: fixed in develop (2027-01-02): `FontTexturePage::BuildAtlasPage` now assigns `m_v0`/`m_v1` using `halfH` and `m_u0`/`m_u1` using `halfW` through `SetGlyphAtlasUv`, fixing swapped half-texel offsets for non-square pages; tests: `group7_engine` / `engine_font_atlas_uv_uses_matching_half_texels` exercise the `SetGlyphAtlasUv` helper only (the production `BuildAtlasPage` call site is not linked in the `group7_engine` harness and is verified by source review plus ENGINE build); ENGINE (SD1_TC=rtm) rebuilt clean.


### 28. `ENGINE_SERVER::SetWorldState` returns leftover `eax` on most paths (`ENGINE`, `0x422120`)

- Source: `sd1_source/ENGINE/g02_server.cpp`, `ENGINE_SERVER::SetWorldState`.
- The symbol is declared returning `int` (`?SetWorldState@ENGINE_SERVER@@QAEHHHH@Z`),
  but the reference has no `mov eax, ...` before the shared epilogue at
  `0x422233`. Mode 0 and mode 1 return the loop-reloaded `m_coreCount` left in
  `eax`; mode 2 with a valid core returns the same loop value; mode 2 with
  `m_coreCount <= 0` returns the dispatch residual `0`; any other mode returns
  the dispatch residual `mode - 2`. Only the two invalid-handle cases return a
  deliberate value (`handle`). VC6 warns `C4715` for the reconstructed switch,
  matching the reference code shape.
- Effect: every call path except the invalid-handle early returns returns an
  unspecified leftover register value; the only caller (`API_BASE_CON::SetWorldState`,
  `0x402720`) is `void` and ignores it.
- Evidence: `ref/rea/ida/ENGINE/asm/422120.asm` (`0x422120..0x422237`),
  especially the epilogues at `0x4221c1`, `0x4221d6`, `0x422204`, `0x422208`,
  `0x422233`; `ref/rea/ida/ENGINE/asm/402720.asm` discards the return.
- Reconstruction status: fixed in develop (2027-01-02): `ENGINE_SERVER::SetWorldState` now returns 0 deterministically after the switch while preserving the early invalid-handle returns; tests: World-state layer dispatch requires ENGINE server/layer runtime; ENGINE rebuilt clean and return shape verified in source; ENGINE (SD1_TC=rtm) rebuilt clean.

### 29. `ENGINE::BindTexture` undefined return and uninitialized locals (`ENGINE`, `0x4251F0`)

- Source: `sd1_source/ENGINE/g03_texture.cpp`, `ENGINE::BindTexture`.
- The symbol is declared returning `int` (`?BindTexture@ENGINE@@QAEHHH@Z`),
  but the reference falls through the shared epilogue at `0x42603E` without
  setting `eax` on the cached-stage path (`m_textureStages[stage] == texIndex`,
  `0x4253FF`), leaving `this` as the return value; the final `SetTexture`
  assignment at `0x426035` also `mov [ebp-0x14], eax` and falls through with
  the call result still in `eax`. VC6 warns `C4715` for the reconstructed
  source.
- The low-detail path (`0x4255BB..0x42561F`) unconditionally calls
  `SetFilePointer(handle, ...)` even for memory-backed textures, where
  `handle` was never assigned, and unconditionally advances `pixelBuffer`
  even for file-backed textures, where `pixelBuffer` was never initialized.
- `DDSCAPS2 capsData` at `0x42591A` only initializes `dwCaps`; the remaining
  `DDSCAPS2` fields are passed uninitialized to `GetAttachedSurface`.
- The `switch (textureHeader.m_format)` at `0x425654` has cases 0..2 and no
  default; any other format leaves the mask and depth locals uninitialized.
  The file path also does not zero `textureHeader` before `ReadFile` and
  ignores `CreateFileA` failure.
- The second `DDSURFACEDESC2` is zeroed by `memset` at `0x425ABC` and never
  sets `ddpfPixelFormat.dwSize` before `CreateSurface`.
- Evidence: `ref/rea/ida/ENGINE/asm/4251F0.asm` at those addresses;
  `notes/engine.md` `ENGINE::BindTexture` entry.
- Reconstruction status: fixed in develop (2027-01-02): `ENGINE::BindTexture` now initializes locals/headers/caps, checks `CreateFileA` and `ReadFile`, closes handles and releases temporary surfaces/textures on failure, skips file seeking for memory textures and pixel advancing for file textures in low-detail mode, zeroes `DDSCAPS2` before `GetAttachedSurface`, rejects unknown formats via a default branch, sets `ddpfPixelFormat.dwSize` on the second `DDSURFACEDESC2`, and returns explicit values on cached-stage/final paths; tests: Texture binding depends on DirectDraw/D3D surface/texture vtables; ENGINE rebuilt clean and all changed branches/failure paths verified in source (no behavior change for valid formats/mips); ENGINE (SD1_TC=rtm) rebuilt clean.

### 30. `AlphaBlender::ProcessMessage` capacity shrink check underflows (`AlphaBlender`, `0x100012D0`)

- Source: `sd1_source/AlphaBlender/AlphaBlender.h` (`EnsureItemCapacity`) and
  `sd1_source/AlphaBlender/b_alphablender.cpp` (`AlphaBlender::ProcessMessage`
  cases `0x10001`/`0x10002`).
- The growth helper first sets `m_itemCapacity = needed + 32`, then tests
  `needed < m_itemCapacity - 64`. `m_itemCapacity` is an unsigned `dword`, so
  when `needed < 32` (the normal first insert from the constructor's zero
  capacity, or any small case-`0x10002` growth) `m_itemCapacity - 64`
  underflows to a huge value and the shrink branch runs too: it sets the same
  capacity and calls `realloc` a second time on the freshly reallocated block.
- Evidence: `ref/rea/ida/AlphaBlender/asm/100012D0.asm` at `0x1000137f..0x100013d7`
  and `0x10001488..0x100014e0` (`sub eax,0x40` / `sub ecx,0x40` followed by the
  unsigned `jae`/`jnb` skip test).
- Effect: redundant `realloc` calls for small capacities (same size, so the
  allocation result and data are unchanged; still wasteful and can move the
  block). With signed arithmetic the check would not fire.
- Reconstruction status: fixed in develop (2027-01-02): made EnsureItemCapacity return allocation success, guarded shrink with m_itemCapacity > 64 to avoid unsigned underflow, used temporary realloc results and failed the create/find message path when capacity is unavailable; tests: group3_alphablender (capacity_growth_does_not_underflow; 6 tests, 188 checks, 0 failures); build.ps1 -Target AlphaBlender: OK.

### 31. `TWN_CreateTextBox` passes four pointers to an eight-conversion `sscanf` format (`TOWN`, `0x1000A420`)

- Source: `sd1_source/TOWN/g_uifw.cpp`, `TWN_CreateTextBox`.
- The helper calls `sscanf(g_townPath->GetKey(app, key), g_strFormatInt8,
  &selector, &xCoord, &yCoord, &bottomCoord)` with only four destination
  pointers for `g_strFormatInt8`'s eight `%d` conversions
  (`"%d,%d,%d,%d,%d,%d,%d,%d"`). If the parsed layout value contains more than
  four numbers, `sscanf` reads four nonexistent variadic pointer arguments off
  the stack and writes through them, causing undefined behaviour / stack
  corruption.
- Evidence: `ref/rea/ida/TOWN/asm/1000A420.asm` at
  `0x1000a426..0x1000a455` (`push` of four `lea` pointers, then
  `push offset aDDDDDDDD` and `_sscanf`) and `sd1_source/TOWN/z_strings.cpp`
  (`g_strFormatInt8`).
- Reconstruction status: fixed in develop (2027-01-02): `TWN_CreateTextBox` parses four values through `ParseFourCommaIntegers` (`COMMON_H/parse_int_list.h`, `"%d,%d,%d,%d"`); the tree has no other eight-conversion `g_strFormatInt8` call sites. Four-value and longer strings covered by `test/unit/test_helpers.cpp`. `TOWN` rebuilt clean.

### 32. `IntroDrawText` returns an undefined value on all non-success paths (`INTRODUCTION`, `0x10005c80`; same body in `INTRODUCTION_NEW`, `0x10005dc0`)

- Source: `sd1_source/INTRODUCTION/i_drawtext.cpp`,
  `sd1_source/INTRODUCTION_NEW/i_drawtext.cpp`, `IntroDrawText`.
- The function is declared returning `long` and only has a `return` inside the
  success path after `ReleaseSprite(glyphSurface)`. The `fontId < 0`,
  `measuredWidth <= 0` / `measuredHeight <= 0`, and `drawRect` zero-width /
  zero-height failure branches jump straight to the shared epilogue without
  setting EAX, so the returned value is whatever `GetFont` / `MeasureFont`
  / the rect tests left in EAX (the negative `fontId` or the measured width).
  The success path returns the `ReleaseSprite(glyphSurface)` result.
- Evidence: `ref/rea/ida/INTRODUCTION_NEW/asm/10005DC0.asm` lines 30-31, 48-50,
  78-80, 318-323 (shared epilogue, no `xor eax,eax`; `jl`/`jle`/`jz` to
  `0x100061B5`); identical shape in
  `ref/rea/ida/INTRODUCTION/asm/10005C80.asm`.
- Effect: undefined return value on every failure path (VC6 C4715); callers
  ignore the result.
- Reconstruction status: fixed in develop (2027-01-02): `IntroDrawText` returns defined 0 on all failure paths, validates font/format, and formats with bounded `_vsnprintf`; tests: group9_intro_old, group9_intro_new (`group9_intro_drawtext_returns_defined_value`); INTRODUCTION, INTRODUCTION_NEW OK.

### 33. `BLOOD::Spawn` returns an undefined value on early-exit paths (`Blood`, `0x100012a0`)

- Source: `sd1_source/Blood/BLOOD.cpp`, `BLOOD::Spawn`.
- The function returns `dword` but its only `return` statement is inside the
  frame loop (`return apiResult` after the frame-count test). The null
  `targetNode`, negative `modelId` and `GetFrameCount <= 0` branches all jump
  to the shared epilogue without setting EAX, so the returned value is the
  leftover register: 0 from `GetEntity` on the null path, the `targetNode`
  pointer on the negative-id path, and the frame count on the non-positive
  path.
- Evidence: `ref/rea/ida/Blood/asm/100012A0.asm`: `0x100012c2` / `0x100012d1`
  / `0x100012f1` jump to the shared epilogue at `0x100015b2`, which has no
  `xor eax,eax`; `0x100012a0` body has no other `ret`. Our build reproduces
  the same VC6 C4715 warning.
- Effect: undefined C++ return value on all failure/non-positive paths (in
  practice the last result in EAX); `BLOOD::ProcessMessage` ignores the
  return value, so the game does not observe it.
- Reconstruction status: fixed in develop (2027-01-02): BLOOD::Spawn now returns 0 on all failure/non-positive early paths instead of leaving an undefined EAX value; tests: test/behavior/group2_test_blood.cpp (blood_spawn_returns_zero_on_failure_paths); Blood OK.

### 34. `FANTOMS::GetShipName` bounds guard is tautologically false and success path has no return (`FANTOMS`, `0x100012F0`)

- Source: `sd1_source/FANTOMS/a_fantoms.cpp`, `FANTOMS::GetShipName`.
- The guard is compiled from `!(nation >= 0 || nation < FANTOMS_NATION_LIMIT)
  || m_data.m_nameCounts[nation] <= 0`. Because the two comparisons are
  OR-ed, the negated expression is false for every value; the reference
  assembly emits `test ebx,ebx; jge counts_check; cmp ebx,5; jge invalid`, but
  the `cmp`/`jge invalid` branch is unreachable (negative values compare below
  5 and values `>= 5` take the first `jge` to the counts check). A negative or
  `>= 5` nation therefore indexes `m_nameCounts[nation]` and `m_names[nation]`
  out of bounds instead of taking the invalid path.
- The success path (`used = 1; strcpy(...); break`) has no `return` statement
  in the `dword` function (VC6 C4715); the reference returns the stale EAX left
  by the inlined `strcpy` (length + 1), while callers ignore it.
- Evidence: `ref/rea/ida/FANTOMS/asm/100012F0.asm` lines 15-27 (guard/test),
  lines 69-91 (success block, no `xor eax,eax` before `ret 8`);
  `notes/fantoms.md` (`GetShipName` REA identity and compiler-source recheck).
- Reconstruction status: fixed in develop (2027-01-02): Fixed tautological nation guard to reject nation < 0 and >= `FANTOMS_NATION_LIMIT`; added defined success return; tests: test_group1_fantoms.cpp (`fantoms_get_ship_name_checks_nation_bounds`); FANTOMS build.ps1 OK; group1_fantoms 6 tests / 36 checks / 0 failures.

### 35. `LOCALIZED_PATH::ResolveAt` passes `m_dir` instead of `m_ini` to `GetPrivateProfileStringA` (`DIALOG_TERMINAL`, `0x10004580`)

- Source: `sd1_source/DIALOG_TERMINAL/b_path.cpp:140-219`, `LOCALIZED_PATH::ResolveAt`.
- `LOCALIZED_PATH` stores the assembled base path in `m_dir` (`+0x000`) and the
  formatted `RESOURCE\TEXTS\%s\INI\interface.ini` path in `m_ini` (`+0x500`).
  `ResolveIni` passes `m_ini` (`add ecx, 0x500` before the call at
  `0x1000447d`), but `ResolveAt` passes `EBX` (`this`, i.e. `m_dir`) directly
  at `0x10004645`. `GetString` likewise uses `m_dir`.
- Evidence: `ref/rea/ida/DIALOG_TERMINAL/asm/10004580.asm` lines 10, 74, 83
  (`mov ebx, ecx`; `push ebx ; lpFileName`); constructor
  `ref/rea/ida/DIALOG_TERMINAL/asm/100042F0.asm` lines 79-87 populates
  `this + 0x500` via `sprintf`; compare `100043D0.asm` line 70 (`add ecx, 500h`).
- Effect: `@key` substitution in `ResolveAt` reads the base path/name stored in
  `m_dir` instead of the formatted interface INI path; for an empty-file
  `LOCALIZED_PATH` `m_dir` is a directory path. The sibling `STATUS_PATH::ResolveAt`
  has the same `m_dir` call.
- Reconstruction status: reference behavior restored in develop (2027-01-02): `ResolveAt` and `GetString` pass `m_dir`, while `ResolveIni` uses `m_ini`, matching the reference ASM; the earlier `m_ini` change for `ResolveAt`/`GetString` was reverted after the reference recheck; tests: `group6` `dt_path_resolve_at_uses_interface_ini_and_is_bounded` (historical/misleading name; it actually asserts `ResolveAt`/`GetString` read `m_dir`/`fonts.ini` while `ResolveIni` uses `m_ini`/`interface.ini`) and `intro_path_long_strings_are_bounded` assert the split and bounded expansion; DIALOG_TERMINAL and INTRODUCTION_NEW built OK.


### 36. Retired: `LOCALIZED_PATH::ResolveAt` is a `void` function (not an engine defect) (`DIALOG_TERMINAL`, `0x10004580`)

- Source: `sd1_source/DIALOG_TERMINAL/b_path.cpp:140-219`, `LOCALIZED_PATH::ResolveAt`.
- The reference symbol `?ResolveAt@LOCALIZED_PATH@@QAEXPBDPAD@Z` and the source
  declaration both return `void`; reaching the shared epilogue is therefore
  ordinary `void` control flow, not undefined C++ return behaviour. On success
  the epilogue leaves EAX as the inlined `strcpy` length
  (`strlen(destination) + 1`); the no-marker path reaches the same epilogue
  with EAX zero from `FindMarker`.
- Evidence: `ref/rea/ida/DIALOG_TERMINAL/asm/10004580.asm` lines 208-226
  (shared epilogue, no `mov eax,edi`/`xor eax,eax`; `mov eax, ecx` at line
  214 is the inlined `strcpy` length); `ref/rea/ghidra/DIALOG_TERMINAL/asm/10004580.asm`
  lines 208-226; `reports/reccmp/DIALOG_TERMINAL.json` symbol
  `?ResolveAt@LOCALIZED_PATH@@QAEXPBDPAD@Z`; the source keeps a
  `#pragma warning(disable : 4716)` wrapper around the function.
- Effect: none; the EAX leftover is compiler output from the inlined `strcpy`,
  and all callers (`GetString`, recursive `ResolveAt`) ignore it. Not an
  original-engine bug; real `ResolveAt` defects are #35 (`m_dir` vs `m_ini`)
  and #255 (unbounded copies/expansion).
- Reconstruction status: reference body preserved. The number is retained as
  retired so existing references stay stable.

### 37. `RansackPath::ResolveApp` has no success-path return value (`RANSACK`, `0x1000BDB0`)

- Source: `sd1_source/RANSACK/d_path.cpp`, `RansackPath::ResolveApp`.
- The function returns `const char *`, but its normal path ends with
  `strcpy(source, destination)` inside `if (p)` and falls off the end. The
  initial no-token path jumps to the shared epilogue with EAX zero from
  `RansackFindToken`; the normal path returns the stale EAX left by the
  inlined `strcpy` (`strlen(destination) + 1`) as if it were a pointer.
- Evidence: `ref/rea/ida/RANSACK/asm/1000BDB0.asm` lines 22, 208-226
  (`jz loc_1000C014` shared epilogue; `mov eax, ecx` from inlined `strcpy`
  length; no `xor eax,eax` on the normal path); REA IDA body and compiler
  source recheck in `notes/ransack.md`.
- Effect: callers (`ReadKey`, `GetKey`, `GetKeyInto`, `GetRectKey`,
  `GetIntList`, recursive `ResolveApp`) ignore the return value, so the bogus
  pointer is not observed; the no-token path returns null as intended.
- Reconstruction status: fixed in develop (2027-01-02): `RansackPath::ResolveApp` now returns `source` after the normal template-expansion path and returns 0 on the no-token path instead of falling off the end with stale EAX; tests: `group7_ransack` / `ransack_path_resolve_app_returns_source_on_match_and_null_without_token`; RANSACK (SD1_TC=rtm) rebuilt clean.

### 38. Dead `unk_18 == 1.0f` test and identical branches in `CBoarding::Execute` (`Boarding`, `0x10002A40`)

- Source: `sd1_source/Boarding/e_boarding.cpp`, `CBoarding::Execute`, light
  flicker block (`if (m_lightObj->unk_18 == 1.0f)`).
- The reference compares `m_lightObj->unk_18` against `1.0f`
  (`0x10002C19: cmp dword ptr [eax+18h], edi`) and discards the flags: both
  paths unconditionally store `1.0f` then `0.0f` into `unk_18`
  (`0x10002C1C: mov [eax+18h], edi`, `0x10002C1F: mov [eax+18h], ecx`). The
  comparison has no observable effect and `unk_18` is always left at `0.0f`.
  Both arms of the original `if/else` were identical (or equivalent).
- Evidence: `ref/rea/ida/Boarding/asm/10002A40.asm` lines 135-138 (raw bytes
  `39 78 18 89 78 18 89 48 18`), IDA/Ghidra pseudocode and the Boarding
  method-queue closure notes in `notes/boarding.md`.
- Effect: none on game state (the test is dead; the field always becomes
  `0.0f`); it is an accidental/vestigial branch in the shipped code.
- Reconstruction status: fixed in develop (2027-01-02): removed the dead `unk_18 == 1.0f` comparison and identical arms; the flicker block now sets `unk_18 = 0.0f` once; tests: source/build verification only; the removed test was dead (both arms and the result were identical), so no runtime-observable difference exists to assert; Boarding OK.

### 40. Uninitialized `out[3]` passed to the fire event (`exp_piece`, `0x10001600`)

- Source: `sd1_source/exp_piece/exp_piece.cpp`, `EXP_PIECE::Execute`, branch
  `if (speed > 1.0f)`: `(long)out[3]` is passed as the long argument of the
  `0xBC` `"lfff"` event.
- `TraceModel` (`ENGINE.exe` `0x404d00`) writes only `normalOut[0..2]`; in the
  reference call at `0x1000177e` the normal buffer is at `esp+0x54` and the
  event argument load at `0x100018b1` reads the adjacent slot `esp+0x60`
  (normal+12), which is never written before that load. The reference passes
  uninitialized stack contents as the long event parameter.
- Evidence: `ref/rea/ida/exp_piece/asm/10001600.asm` at `0x1000177e` and
  `0x100018b1`; `ref/rea/ida/ENGINE/asm/404D00.asm` final normal writes;
  `notes/exp_piece.md` (`Execute` behaviour/residue).
- Effect: the `"fire"` creation event receives an arbitrary long value
  (entity/owner parameter) instead of a deterministic id; the rest of the
  call is valid. Reconstruction status: fixed in develop (2027-01-02): Zero-initialized the trace output block so the `"lfff"` collision fire event receives deterministic `out[3]` instead of uninitialized stack data; tests: test_group1_exp_piece.cpp (`exp_piece_execute_fire_event_uses_initialized_identifier`); exp_piece build.ps1 OK; group1_exp_piece 2 tests / 10 checks / 0 failures.

### 41. `FALL::Execute` reads an uninitialized target slot when state bit 0 is clear (`FALL`, `0x10001210`)

- Source: `sd1_source/FALL/b_fall.cpp`, `FALL::Execute`, target-list setup
  (`long targets[4]; int targetCount = 0;`).
- The code fills `targets[targetCount]` with `"island"`/`"fort"` handles and
  conditionally writes `"model"` only when `m_state & 1` is set, but then
  unconditionally tests `targets[targetCount] != -1` and increments
  `targetCount` when true. With `m_state & 1` clear, `targets[targetCount]`
  was never written, so the comparison reads uninitialized stack data; a
  non-`-1` value also leaves that garbage entry in the list passed to
  `QueryCollision` before the terminating `-1`.
- Evidence: `ref/rea/ida/FALL/asm/10001210.asm` at `0x10001c78` (`test byte
  ptr [ebp+158h], 1; jz 0x10001c9e`), `0x10001c9e` (`mov edx,[esp+ecx*4+...]`
  reading the slot with no preceding store), and `0x10001c9e..0x10001cad`
  comparing against `-1` and incrementing `ecx`.
- Effect: the collision filter array can include an arbitrary stack value and
  the `QueryCollision` target count can vary with leftover stack contents;
  Reconstruction status: fixed in develop (2027-01-02): verified target list setup never reads an unwritten slot; regression test captures QueryCollision filter for state bit 0 clear and set; tests: group3_fall (collision_targets_skip_absent_model_slot; 3 tests, 34 checks, 0 failures); build.ps1 -Target FALL: OK.

### 42. `NAVIGATOR_MAP::AtTarget` reads `m_grid[-1]` at the first cell (`NAVIGATOR`, `0x1000BA70`)

- Source: `sd1_source/NAVIGATOR/d_map.cpp`, `NAVIGATOR_MAP::AtTarget`, first
  acquisition test `m_grid[offset + col - 1] == (byte)edgeValue`.
- The inner loop starts at `col = 0` and the outer loop starts with
  `offset = 0`; the reference computes `grid + offset` and compares
  `[grid + offset + col - 1]` (`0x1000BAA1..0x1000BAAA`), so the first cell of
  the first row reads one byte before the `m_grid` allocation. The previous
  byte is later reused as the previous column for `col > 0`; only the first
  column of each row is affected and the first row reads out of bounds.
- Evidence: `ref/rea/ida/NAVIGATOR/asm/1000BA70.asm` at `0x1000BAA1`
  (`mov eax,[ebp+4]`), `0x1000BAA4` (`mov ecx,[esp+10h]`), `0x1000BAA8`
  (`add ecx,eax`), `0x1000BAAA` (`cmp byte ptr [ecx+esi-1],bl`) with `esi`
  zeroed at `0x1000BA97` and offset zeroed at `0x1000BA8D`.
- Effect: undefined out-of-bounds byte read at the start of each row scan; the
  value feeds the `edgeValue`/`targetValue` acquisition condition and can flip
  `inside` depending on the byte before the map grid. Reconstruction status: fixed in develop (2027-01-02): Guarded left-neighbor access in `NAVIGATOR_MAP::AtTarget` so the first cell no longer reads `m_grid[-1]`; tests: test_group1_navigator.cpp (`navigator_at_target_guards_row_start_and_last_cell`); NAVIGATOR build.ps1 OK; group1_navigator 16 tests / 49 checks / 0 failures.

### 43. `ENGINE::BlendRawSprite` 1:1 555 path scales only the destination term by 1/255 (`ENGINE`, `0x40b940`)

- Source: `sd1_source/ENGINE/g04_render.cpp`, `ENGINE::BlendRawSprite`
  (`0x40b940`), 1:1 555 branch (reference `0x40bbca..0x40bd00`).
- The branch computes `invFactor = 255 - alpha` and evaluates each channel as
  `(double)(dstChannel * invFactor) * 0.003921568627451
  + (double)(srcChannel * alpha)` (source lines around 737-743), so only the
  destination term is divided by 255; the source term keeps its `srcChannel *
  alpha` scale. The scaled 565/555 paths instead use the normalized
  `alphaFactor = alpha * (1/255.0f)` and `invFactor = 1.0f - alphaFactor` for
  both terms.
- Evidence: reference ASM `0x40bc43..0x40bc68` (`imul edx,eax` for
  dstRed*inv; `fmul qword ptr [0x431320]` = 1/255 on that term; `imul eax,ebx`
  for srcRed*alpha stored at `[ebp-0x3c]` and `fild qword ptr [ebp-0x3c]`
  added without any `fmul`), repeated for green (`0x40bc7a..0x40bca7`) and
  blue (`0x40bcaf..0x40bcdd`). The reference `0x431320` double is
  `0.003921568627451`.
- Effect: on the 1:1 555 path the source colour contribution is up to 255x
  too large, overflowing the 5-bit channel packing and producing incorrect
  palette/blend output whenever `alpha != 0`.
- Reconstruction status: fixed in develop (2027-01-02): the 1:1 555 path uses `BlendSourcePixelOverRgb555` with normalized alpha weights for both destination and source terms; behavior covered by `test/unit/test_r016_helpers.cpp`.


### 44. Uninitialized camera slot passed to `RemoveCamera` in `RansackEntity` destructor (`RANSACK`, `0x10002340`)

- Source: `sd1_source/RANSACK/i_entity.cpp:45`, `RansackEntity::~RansackEntity`:
  `g_api->RemoveCamera(m_viewId);`; field declared in
  `sd1_source/RANSACK/RANSACK_entity.h:39` (`dword m_viewId; // +0x88 camera slot
  released via RemoveCamera`).
- The field is never assigned in the module. Reference
  `ref/rea/ida/RANSACK/asm/10002340.asm:60` loads `mov edx, [edi+88h]`, pushes it
  and calls vtable slot `[eax+114h]` (API v69 `RemoveCamera`). A scan of the
  RANSACK reference asm finds no write to `[reg+88h]` for this field.
- Effect: destroying the Ransack entity passes an uninitialized/arbitrary dword
  as the camera slot to `RemoveCamera`; if the value is a valid slot it can
  remove an unrelated camera, otherwise it is ignored. Undefined read; no
  deterministic cleanup of the intended camera slot.
- Reconstruction status: fixed in develop (2027-01-02): Added `RansackEntity::RansackEntity` initializing `m_viewId` to `(dword)-1` (and `m_cursorImage` to -1), so the destructor only calls `RemoveCamera` for an assigned slot and never reads an uninitialized slot; tests: `group7_ransack` / `ransack_entity_lifetime_and_null_config_are_safe` (checks constructed `m_viewId == -1` and safe destruction after `Init(NULL)`/failed config); RANSACK (SD1_TC=rtm) rebuilt clean.

### 45. Uninitialized sound handle passed to `ControlSound` in `SHIP::~SHIP` (`SHIP`, `0x10003AA0`)

- Source: `sd1_source/SHIP/a_core.cpp:507-508`:
  `if (m_soundHandle >= 0) m_soundService->ControlSound((dword)m_soundHandle, 0);`;
  field `m_soundHandle` at `+0x47C0` in `sd1_source/COMMON_H/ship_entity.h:133`.
- Reference `ref/rea/ida/SHIP/asm/10003AA0.asm:53` loads `mov eax,
  [esi+47C0h]`, tests `test eax,eax; jl` and calls the sound service vtable slot
  `+0x0C` (`ControlSound`) with the value. No reference asm or source assignment
  to `+0x47C0` exists.
- Effect: the destructor stops/releases an arbitrary sound id derived from
  uninitialized object memory (or skips if the garbage is negative); undefined
  read and wrong sound cleanup.
- Reconstruction status: fixed in develop (2027-01-02): SHIP constructor initializes `m_soundHandle` to -1 so the destructor does not pass uninitialized memory to ControlSound; tests: test/behavior/group2_test_ship.cpp (ship_constructor_and_init_guard_state); SHIP OK.

### 46. Uninitialized sprite handle in `CSGoods::DrawTovars` (`STATUS`, `0x10008DC0`)

- Source: `sd1_source/STATUS/s_goods.cpp:324`
  (`g_api2d->GetSpriteRect(m_sampleSpriteId, &sampleRect);`), field `m_sampleSpriteId` at
  `STATUS/s_goods.h:62`.
- Reference `ref/rea/ida/STATUS/asm/10008DC0.asm:32` loads `mov eax,
  [esi+0F7A0h]`, pushes it and calls API2D vtable slot `+0x1C` (`GetSpriteRect`).
  The field is never written in STATUS asm/source.
- Effect: `GetSpriteRect` receives an arbitrary sprite handle; `sampleRect`
  and the later row/measurement layout can be wrong or undefined. Preserved
  to match `ref/`.

- Reconstruction status: fixed in develop (2027-01-02): `CSGoods` now initializes `m_sampleSpriteId` to -1 in the constructor and assigns `g_textureWhite` in `Init`, so `DrawTovars` no longer passes an uninitialized sprite handle to `GetSpriteRect`; tests: `group7_status` / `status_goods_constructor_initializes_sample_sprite` (constructor default checked; `Init` assignment verified in source because full UI initialization requires game assets); STATUS (SP3) rebuilt clean.

### 47. Uninitialized `TACTICLOGIC` fields in `StartBattle` (`tacticlogic`, `0x10002880`)

- Source: `sd1_source/tacticlogic/tacticlogic.cpp:361,
  371`:
  `m_uiApi->SetWorldState(-1, m_worldStateHandle, 200);` and
  `Send_Message(3005, m_seaSectorId, 0, format, m_playerContext);`; fields
  `m_worldStateHandle` (`+0xCD674`) and `m_playerContext` (`+0xCE020`) in
  `tacticlogic/tacticlogic.h:74,87`.
- Reference `ref/rea/ida/tacticlogic/asm/10002880.asm:127` loads
  `mov eax, [ebx+0CD674h]` for `SetWorldState`, and line 180 loads
  `mov ecx, [ebx+0CE020h]` for the `0x3005` sector event. Neither field has a
  write in tacticlogic asm/source.
- Effect: the missing-module path calls `SetWorldState` with an uninitialized
  state word, and the normal battle path sends event `0x3005` (`"l"`) with an
  arbitrary long parameter; undefined behavior and possible wrong sector event.
  Preserved verbatim to match `ref/`.

- Reconstruction status: fixed in develop (2027-01-02): Initialize `m_worldStateHandle` and `m_playerContext` to zero in the constructor and Init instead of passing uninitialized values to `SetWorldState` and `MSG_ENGINE_SET_PLAYER_CONTEXT`; tests: group5_test_tacticlogic.cpp (`tacticlogic_constructor_initializes_services_and_contexts`, `tacticlogic_start_battle_handles_missing_config`); tacticlogic exit=0.

### 48. `MAN::Execute` reads uninitialized action-notify fields (`MAN`, `0x100031A0`)

- Source: `sd1_source/MAN/d_logic.cpp:577-578,662`:
  `if ((int)m_actionNotifyTargetId > 0) m_api->Send_Message(0x2382, m_actionNotifyTargetId, 0, "l", ...);`
  and `Send_Message(0x1539, m_actionNotifyTargetId, 0, "lb", m_actionEventParam, ...);`; fields
  `m_actionNotifyTargetId` (`+0x22C5C`) and `m_actionEventParam` (`+0x22C88`) in `MAN/MAN.h:136,145`.
- Reference `ref/rea/ida/MAN/asm/100031A0.asm:438,638,641` reads
  `[esi+22C5Ch]`/`[esi+22C88h]`; no write to either field exists in MAN
  asm/source.
- Effect: depending on garbage in `m_actionNotifyTargetId`, MAN sends action events to an
  arbitrary destination entity id and passes an uninitialized long payload
  (`m_actionEventParam`); undefined behavior. Preserved verbatim to match `ref/`.

- Reconstruction status: fixed in develop (2027-01-02): Initialize m_actionNotifyTargetId and m_actionEventParam (and related action-notify state) in MAN constructor so action notifications are disabled instead of using garbage targets/payloads; tests: group4_test_man.cpp man_constructor_and_init_initialize_state; MAN OK (build.ps1 -Target MAN).

### 49. `ZOMBI::Execute` reads uninitialized action target id (`zombi`, `0x100032E0`)

- Source: `sd1_source/zombi/d_ai.cpp:787` (`dword actionTargetId = m_actionNotifyTargetId;`)
  and the subsequent action-notification send; field `m_actionNotifyTargetId` at
  `zombi/ZOMBI.h:146`.
- Reference `ref/rea/ida/zombi/asm/100032E0.asm:595` loads
  `mov ecx, [esi+22D2Ch]`; no write to `+0x22D2C` exists in zombi asm/source.
- Effect: the action target id is arbitrary uninitialized memory; a positive
  garbage value can send the `0x2382` action notification to an unrelated
  entity. Preserved verbatim to match `ref/`.

- Reconstruction status: fixed in develop (2027-01-02): Initialize m_actionNotifyTargetId in ZOMBI constructor so the action notification guard sees 0 instead of uninitialized memory; tests: group4_test_zombi.cpp zombi_constructor_and_init_initialize_state; zombi OK (build.ps1 -Target zombi).

### 50. `LAND_SECTOR::ProcessMessage` reads uninitialized input target id (`land_sector`, `0x10002830`)

- Source: `sd1_source/land_sector/c_entity.cpp:405-407`:
  `modelItem = (GAME_ENTITY *)m_api->GetEntity(m_inputTargetId);` then sends
  `WM_KEYDOWN` (`0x116`) to the resolved entity; field `m_inputTargetId` at
  `land_sector/LAND_SECTOR.h:158`.
- Reference `ref/rea/ida/land_sector/asm/10002830.asm:75` loads
  `mov edx, [ebx+5198h]`, calls entity lookup and, if non-null, sends the
  keydown message. No write to `+0x5198` exists in land_sector asm/source.
- Effect: `GetEntity` receives an arbitrary entity id; if it resolves, the
  module sends a `WM_KEYDOWN` to an unrelated entity. Undefined read; preserved
  verbatim to match `ref/`.

- Reconstruction status: fixed in develop (2027-01-02): Initialize m_inputTargetId to -1 in LAND_SECTOR constructor so ProcessMessage resolves a safe invalid entity id instead of an arbitrary destination; tests: group4_test_land_sector.cpp land_sector_init_null_api_and_failed_init_destructor_are_safe and land_sector_process_message_uses_initialized_target_and_empty_name_guards; land_sector OK (build.ps1 -Target land_sector).

### 51. Possible invalid green-bit mask write in `VideoCamera::Init` (`VideoCamera`, `0x10001190`)

- Source: `sd1_source/VideoCamera/b_camera.cpp`: for a 16-bpp
  `DDSURFACEDESC2` returned by `m_renderService->GetTextureDesc(-1)`, the code
  writes `mode->ddpfPixelFormat.dwGBitMask = 0x7F0;`.
- Reference `ref/rea/ida/VideoCamera/asm/10001190.asm:148`
  (`0x100013dc: mov dword ptr [eax+5Ch], 7F0h`). In the DDSURFACEDESC2 layout,
  offset `+0x5C` is `ddpfPixelFormat.dwGBitMask`; `0x7F0` is not a normal
  16-bpp RGB565 green channel mask (e.g. `0x07E0`).
- Effect: the returned 16-bpp video-mode descriptor is modified with a
  non-standard green mask (likely a typo in the original constant); exact
  display/recording impact depends on whether the descriptor is consumed after
  this write. Preserved verbatim to match `ref/`.

- Reconstruction status: fixed in develop (2027-01-02): corrected 16-bpp descriptor green mask write from 0x7F0 to standard RGB565 0x07E0; tests: group3_videocamera (init_checks_and_green_mask); build.ps1 -Target VideoCamera: OK.

### 52. Unbounded `_strcmpi` on 4-byte `GeometryGroup::m_name` tag (`Blood`, `0x100012a0`)

- Source: `sd1_source/Blood/BLOOD.cpp:122`, `BLOOD::Spawn`:
  `if (_strcmpi(group->m_name, "sab2") == 0)`.
- Reference `ref/rea/ida/Blood/asm/100012A0.asm` at `0x1000131e..0x10001331`:
  `lea ecx, [esi+24h]`; `push offset String2 ; "sab2"`; `push ecx`; `call __strcmpi`;
  `add esp, 8`; `test eax, eax`; `jnz loc_100015A5`.
- `GeometryGroup::m_name` is a 4-byte tag at `+0x24`; adjacent data starts at `+0x28`
  (material fields). The unbounded `_strcmpi` compares beyond the 4-byte field when the first
  four bytes match `"sab2"`, reading a potential 5th byte outside `m_name` and relying on the
  following byte being NUL to report equality. This is an out-of-bounds read / undefined
  behaviour in the original code and can miss a matching tag when the adjacent byte is not zero.
- Reconstruction status: fixed in develop (2027-01-02): replaced unbounded `_strcmpi` on the 4-byte `GeometryGroup::m_name` with `_strnicmp(..., sizeof(group->m_name))`; tests: test/behavior/group2_test_blood.cpp (blood_spawn_matches_four_byte_tag, with a non-zero adjacent material byte); Blood OK.

### 53. `GAME_DATE::Format` accepts month 12 and indexes past 12-entry `g_monthNames` (`CORE`, `0x1000DEC0`)

- Source: `sd1_source/CORE/c_idf.cpp:387-389`:
  `if (m_time.m_month < 1 || m_time.m_month > 12) m_time.m_month = 1;`
  and `wsprintfA(buffer, "%s %d, %d, %d.%d", g_monthNames[m_time.m_month], ...)`
  (the reference literal `0xC` is written as `12`).
- Reference `ref/rea/ida/CORE/asm/1000DEC0.asm` (`0x1000DEC8..0x1000DEF6`):
  `mov eax, [ecx+44h]; cmp eax, 1; jb ...; cmp eax, 0Ch; jbe ...` then
  `mov ecx, [ecx+44h]` and `mov eax, off_1001A66C[ecx*4] ; "January"`, passed to
  `wsprintfA` as `%s`.
- Reference `ref/MODULES/CORE.dll` table at `0x1001A66C` contains exactly 12 pointers
  (`January`..`December`, indices 0..11; strings start at `0x1001A69C`). `m_month == 12`
  passes the `<= 12` check and reads index 12 at `0x1001A69C`, the ASCII bytes
  `"Janu"` (`0x756E614A`) interpreted as a pointer, which `wsprintfA("%s")` dereferences
  (invalid address / access violation). Additionally the 0-based table is indexed with
  a 1-based month, so valid months 1..11 display the next month's name (month 1 shows
  `February`; month 12 crashes).
- Reconstruction status: fixed in develop (2027-01-02): `GAME_DATE::Format` indexes the 0-based `g_monthNames` table with `m_time.m_month - 1` after validating month 1..12, eliminating the month-12 out-of-bounds read and month-name shift; tests: test/behavior/group8_core_test.cpp (`group8_date_format_month_bounds`); CORE clean.

### 54. `SEA::GenerateCosTable` writes 1024 floats into 1023-entry `g_cosTable` (`sea`, `0x10002E70`)

- Source: `sd1_source/sea/SEA.cpp:12,104-110`: `static float g_cosTable[1023] = {0};`
  followed by `g_sinWave[4]`, and
  `for (int tableIndex = 0; tableIndex < 1024; ++tableIndex) g_cosTable[tableIndex] = (float)cos(angle);`.
- Reference `ref/rea/ida/sea/asm/10002E70.asm` (`0x10002e7a..0x10002e9f`):
  `mov eax, offset flt_1000BB74`; loop `add eax, 4` / `cmp eax, offset flt_1000CB74` /
  `fstp dword ptr [eax-4]` / `jl` writes addresses `0x1000BB74..0x1000CB70`
  inclusive (1024 floats), while `g_cosTable[1023]` spans only
  `0x1000BB74..0x1000CB6C`. The next global `g_sinWave[0]` starts at
  `0x1000CB70`, so the final iteration performs a one-element out-of-bounds write
  into `g_sinWave[0]`.
- Effect: undefined behaviour / adjacent-global overwrite of `g_sinWave[0]` by
  `cos(1023 * 0.0061359233f)` each time the table is generated.
- Reconstruction status: fixed in develop (2027-01-02): `SEA_COS_TABLE_CAPACITY` is 1024, `SEA::GenerateCosTable` loops to the capacity, and every `g_cosTable` lookup masks with `SEA_COS_TABLE_INDEX_MASK` (`SEA_COS_TABLE_CAPACITY - 1`), keeping indices 0..1023 inside the table and leaving `g_sinWave[0]` untouched; covered by `test/behavior/test_sea_cos_table.cpp`. `sea` rebuilt clean.

### 55. `MAN`/`ZOMBI` `LoadActions` clears only 35 of 39 action records (`MAN` 0x10003F00, `zombi` 0x10004300)

- Source: `sd1_source/MAN/d_logic.cpp` (`MAN::LoadActions`, `memset(m_actions, 0, 0x578)`)
  and `sd1_source/zombi/d_ai.cpp` (`ZOMBI::LoadActions`, same `memset`); both
  classes declare `m_actions[39]` of 40-byte `MAN_ACTION`/`ZOMBI_ACTION` records.
- Reference `ref/rea/ida/MAN/asm/10003F00.asm` at `0x1000481f..0x1000482c`
  (`mov ecx, 15Eh; lea edi, [esi+224E8h]; rep stosd`) and
  `ref/rea/ida/zombi/asm/10004300.asm` at `0x10004cd3..0x10004cde`
  (`mov ecx, 15Eh; add edi, 224C8h; rep stosd`) clear `0x15E * 4 = 0x578`
  bytes = 35 records; the remaining four records (indices 35..38:
  `open_door`, `start_run`, `circle_run`, `end_run`) are left uninitialized
  before the per-record `sscanf` writes name/start/end/speed. The `unk_20`
  field of those four records is never written by either path, and a record
  absent from the anim IDF keeps all of its fields uninitialized.
- Effect: undefined reads of the four trailing action records when they are
  selected by the action ring (`MAN_ACTION_START_RUN`/`CIRCLE_RUN`/`END_RUN`/
  `OPEN_DOOR`), potentially garbage speed/end-frame values.
- Reconstruction status: fixed in develop (2027-01-02): `MAN::LoadActions` and `ZOMBI::LoadActions` clear `sizeof(m_actions)` (all 39 records); covered by `test/behavior/test_man_actions.cpp` and `test/behavior/test_zombi_actions.cpp`. `MAN` and `zombi` rebuilt clean.

### 56. `WS_PROGRESS`/`WS_SLIDER` `ProcessMessage(SET_TEXT)` stack buffer overflow (`WS_PROGRESS` 0x100016A0, `WS_SLIDER` 0x100019C0)

- Source: `sd1_source/WS_PROGRESS/WS_PROGRESS.cpp` (`char text[WS_PROGRESS_TEXT_CAPACITY]`
  where `WS_PROGRESS_TEXT_CAPACITY` is 256 == `0x100`,
  `if (textLength >= 0x104) textLength = 0x103; memset(text, 0, 0x104);
  memcpy(text, cursor.PeekText(), textLength);`) and the same pattern in
  `sd1_source/WS_SLIDER/WS_SLIDER.cpp`.
- Reference `ref/rea/ida/WS_PROGRESS/asm/100016A0.asm` at
  `0x100018b1..0x100018dc` (`cmp edx, 104h`; `mov edx, 103h`;
  `mov ecx, 41h`; `rep stosd` = 0x104 bytes; then `rep movsd`/`rep movsb`)
  and `ref/rea/ida/WS_SLIDER/asm/100019C0.asm` at `0x10001b75..0x10001ba5`
  do the same into a 256-byte local buffer.
- Effect: every `MSG_XWINDOWS_SET_TEXT` zeroes four bytes past the local buffer
  and accepts lengths up to 259 bytes into it, corrupting adjacent stack frame
  data (including the saved return context). The `PROBE/pm.cpp` occurrence
  cited by the audit is not present in this tree (PROBE is not one of the 105
  targets), so only the two widget modules are reproduced here.
- Reconstruction status: preserved verbatim during reconstruction to match `ref/`. In develop this is fixed: `CopyMessageText` (`COMMON_H/message_text.h`) clamps lengths to `capacity - 1`, turns negative lengths into 0, clears exactly the destination size and always terminates; `WS_PROGRESS`, `WS_SLIDER`, `WS_HMENU`, `WS_VCHECK` and `WS_VRADIO` `SET_TEXT`/`SET_STRING` handlers use the bounded helper.
- Same signed-clamp negative-length path in `WS_HMENU`/`WS_VCHECK`/`WS_VRADIO` (`sd1_source/WS_HMENU/WS_HMENU.cpp:264-273,226-241`; `sd1_source/WS_VCHECK/WS_VCHECK.cpp:260-269,280-288`; `sd1_source/WS_VRADIO/WS_VRADIO.cpp:232-241,252-260`): the check `cmp edx,104h; jl` accepts a negative length before `memcpy`/`rep movs`/`strncpy`. Reference: `ref/rea/ida/WS_HMENU/asm/100016D0.asm` `0x1000184f..0x1000187f`; `ref/rea/ida/WS_VCHECK/asm/100014D0.asm` `0x10001708..0x100017d8`; `ref/rea/ida/WS_VRADIO/asm/100014D0.asm` `0x1000169c..0x1000176c`.

### 57. `KEY_TABLE::Load` passes a 1024-byte buffer size for a 256-byte stack buffer (`CORE`, 0x100039C0)

- Source: `sd1_source/CORE/a_action.cpp:875-890` (`KEY_TABLE::Load`): local
  `char key[256]; char iniValue[256];` then
  `GetPrivateProfileStringA("Controls", key, g_emptyProfileDefault, iniValue, 0x400u, m_fileName);`.
- Reference `ref/rea/ida/CORE/asm/100039C0.asm`: `sub esp, 200h` (two 256-byte
  stack buffers), `0x10003a0b: push 400h ; nSize` with
  `lpReturnedString = [esp+210h+ReturnedString]`.
- Effect: any `controls.ini` value longer than 255 characters overflows the
  stack `iniValue` buffer by up to 768 bytes (API writes up to `nSize - 1`
  characters plus terminator).
- Reconstruction status: fixed in develop (2027-01-02): `KEY_TABLE::Load` passes `sizeof(iniValue)` (256) to `GetPrivateProfileStringA`; long-value behavior covered by `test/behavior/test_core_key_table.cpp`. `CORE` rebuilt clean.

### 58. `WATER_TRAIL_CORE::Update` calls `Spawn(128, ...)` past `m_points[128]` (`WaterTrail`, 0x10001210)

- Source: `sd1_source/WaterTrail/b_core.cpp` (`WATER_TRAIL_CORE::Update`,
  first-spawn branch): `Spawn(128, mid.x, mid.z, ...)` while
  `TRAIL_POINT m_points[128]` has valid indices 0..127; `Spawn` evaluates
  `m_points[trailIndex].Reset(...)`.
- Reference `ref/rea/ida/WaterTrail/asm/10001210.asm` at `0x1000159e`:
  `push 80h ; int` before `call sub_100015F0` (`Spawn`). The object layout in
  `notes/watertrail.md` places `m_points[128]` at `+0x104` (64-byte
  `TRAIL_POINT`) and `m_vertices[256]` immediately at `+0x2104`, so index 128
  resolves exactly to `m_vertices[0]`.
- Effect: the first trail spawn writes a 64-byte `TRAIL_POINT` over the first
  two `TRAIL_CORE_VERTEX` slots (out-of-bounds object write); subsequent
  vertex rendering/controls may be corrupted.
- Reconstruction status: fixed in develop (2027-01-02): the first-spawn branch picks the first inactive `m_points` slot before calling `Spawn`; covered by `test/behavior/test_watertrail_core.cpp`. `WaterTrail` rebuilt clean.

### 59. `ALPHABLENDER_ITEM::Remove` reallocates three times the required record array (`AlphaBlender`, 0x10002020)

- Source: `sd1_source/AlphaBlender/c_item.cpp` (`ALPHABLENDER_ITEM::Remove`):
  `m_records = (ALPHABLENDER_RECORD *)realloc(m_records, m_count * 3 * sizeof(ALPHABLENDER_RECORD));`.
- Reference `ref/rea/ida/AlphaBlender/asm/10002020.asm` at
  `0x10002079..0x10002085`: `mov ecx, eax; shl ecx, 6; sub ecx, eax;
  shl ecx, 3; push ecx ; Size` computes `m_count * 63 * 8 = m_count * 504`
  bytes; `sizeof(ALPHABLENDER_RECORD)` is 168, so the reference passes
  `m_count * 3 * sizeof(ALPHABLENDER_RECORD)` while `AddFrom`/`AddSegment`
  allocate `sizeof(ALPHABLENDER_RECORD) * count` per record.
- Effect: every removal shrinks the allocation to three times the needed
  record-array size (wasted memory; no memory-safety consequence); likely an
  accidental extra multiplier carried by the original source.
- Reconstruction status: fixed in develop (2027-01-02): `ALPHABLENDER_ITEM::Remove` reallocates `m_count * sizeof(ALPHABLENDER_RECORD)` (and frees to NULL at count 0); behavior covered by `test/behavior/test_alphablender_remove.cpp`. `AlphaBlender` rebuilt clean.

### 60. `LCORE::CheckQuests` copies file-supplied string lengths into a 256-byte stack buffer without bounds checks (`CORE`, `0x100092D0`)

- Source: `sd1_source/CORE/g_lcore.cpp`, `LCORE::CheckQuests`:
  `char name[256]` (line 773) and the seven `memcpy(name, cursor, len)` calls
  (lines 813, 858, 875, 898, 926, 958, 986).
- Each string-carrying quest check reads a 32-bit `len` from the `.ql` record
  and then copies `len` bytes into `name` with `memcpy(name, cursor, len)`.
  `len` is never checked against `sizeof(name)` or the remaining
  `script->m_recLength`, so malformed or oversized records overflow the stack
  buffer (or read past the record buffer) in the OBTAIN Person/Item/Goods,
  KILL Person, ESCORT Person, MATCH/playside and MATCH/else branches. The only
  record guard is `(int)script->m_recLength <= 0` before parsing.
- Evidence: `ref/rea/ida/CORE/asm/100092d0.asm` performs the same unbounded
  copy; for example OBTAIN Person (`0x100093f1..0x10009415`) loads
  `ecx = [ebp]` (the file length), advances `ebp` by 4, sets
  `edi = [esp+22440h+String2]` (the stack `name` buffer), and runs
  `shr ecx, 2; rep movsd; ... and ecx, 3; rep movsb` without any clamp.
  KILL Person repeats the sequence at `0x100095fa..0x1000961e`; the same
  unbounded copy appears in Item (`0x10009534..`), Goods (`0x10009585..`),
  ESCORT (`0x100096e2..`), MATCH first (`0x10009813..`) and MATCH else
  (`0x10009906..`).
- Effect: stack buffer overflow / out-of-record copy on crafted or corrupt
  `.ql` records, potentially overwriting adjacent locals and the saved return
  context.
- Reconstruction status: fixed in develop (2027-01-02): `LCORE::CheckQuests` reads every record field through the bounded `ReadQuestRecordBytes`/`ReadQuestRecordString` helpers (`COMMON_H/quest_record.h`) with `recordEnd = m_recData + m_recLength`. All seven string sites reject lengths larger than `name[256]` or the remaining record bytes, NUL-terminate the copied name, and stop the branch without reading past the record; valid record strings keep the same comparison behaviour. Tests: `test/unit/test_helpers.cpp` covers valid, unterminated valid, oversized length, truncated field without reading past end, and `quest_record_string_rejects_truncated_field_within_capacity` (length 5 <= capacity 8 with only 2 bytes before `recordEnd`, verifying the remaining-bytes guard); `CORE` rebuilt clean.


### 61. Unbounded `strcpy` of long surface paths/keys into 128-byte cache rows (`TOWN`, `RANSACK`, `MENU`, `STATUS`, `INTRODUCTION`, `MAP`)

- Source: six surface image caches copy a local 255/256-byte path or key into
  a 128-byte cache row with `strcpy` and no length clamp:
  - `TOWN/e_2d.cpp:397-418` `TWN_LoadImage`: `char path[256]`,
    `strcpy(g_surfacePathCache[index], path)`.
  - `RANSACK/e_2d.cpp:443-469` `RansackLoadImage`: `char path[256]`,
    `strcpy(g_surfacePathCache[index], path)`.
  - `MENU/ui_helpers.cpp:102-122` `LoadImageCached`: `char path[256]`,
    `strcpy(g_surfacePathCache[g_trackedSurfaceCount], path)`.
  - `STATUS/u_font.cpp:66-85` `LoadCachedImage`: `char key[256]`,
    `strcpy(g_cacheNames[g_surfaceCount], key)`.
  - `INTRODUCTION/h_util.cpp:126-146` `LoadCachedImage`: `char key[255]`,
    `strcpy(g_cacheNames[g_surfaceCount], key)`.
  - `MAP/6_2dhelpers.cpp:156-176` `MapLoadImage`: `char path[255]`,
    `strcpy(g_surfaceNames[g_surfaceCount], path)`.
- The cache tables are `char g_surfacePathCache[][128]` (TOWN/RANSACK/MENU),
  `char g_cacheNames[][128]` (STATUS/INTRODUCTION) and
  `char g_surfaceNames[][128]` (MAP), with the row capacity named
  `UI_SURFACE_PATH_CAPACITY = 128` (`UI_TRACKED_SURFACE_CAPACITY`/
  `UI_SURFACE_CAPACITY` rows).
- Reference `ref/rea/ida/` asm confirms the same unbounded copy:
  `TOWN` `TWN_LoadImage` `0x10011380`, `RANSACK` `RansackLoadImage`
  `0x1000E430`, `MENU` `LoadImageCached` `0x10011B50`, `STATUS`
  `LoadCachedImage` `0x10012D40`, `INTRODUCTION` `LoadCachedImage`
  `0x10006300`, `MAP` `MapLoadImage` `0x10010B20`. Each allocates a
  `sub esp, 100h` local buffer (256 bytes) and copies the full length with
  `rep movsd`/`rep movsb` while indexing cache rows with a 128-byte stride
  (`add edi, 80h` / `shl ebp, 7`).
- Effect: a composed path/key longer than 127 bytes overflows the 128-byte
  cache row, overwriting following cache entries and, on the last row, data
  past the cache array. Paths are built by `strcat` from prefix/name strings
  and are not length-checked before the copy.
- The INTRODUCTION helper also lacks a bounds check on `g_surfaceCount`
  (1024 entries) and composes the stack `key[255]` with unbounded copies; see
  #516.
- Reconstruction status: fixed in develop (2027-01-02): `CopySurfacePath` (`COMMON_H/ui_globals.h`) copies at most `UI_SURFACE_PATH_CAPACITY - 1` characters and always NUL-terminates the row; all six cache loaders (`TWN_LoadImage`, `RansackLoadImage`, `LoadImageCached`, `LoadCachedImage` in STATUS and INTRODUCTION, `MapLoadImage`) use it. Long-path clamp and short-path preservation covered by `test/behavior/test_image_cache_path.cpp`, `test/behavior/test_image_cache_status.cpp` and `test/behavior/test_menu_tga.cpp`; `TOWN`, `RANSACK`, `MENU`, `STATUS`, `INTRODUCTION` and `MAP` rebuilt clean.

### 62. `WORLD_DATA::LoadNations` reads a nonexistent `filename` column (`MAP`, 0x1000C690, and all 12 other `WORLD_DATA` copies + `FANTOMS`, 0x10004400)

- Source: `sd1_source/MAP/8b_worlddata.cpp:124` (and the 12 other
  `WORLD_DATA::LoadNations` copies) and `sd1_source/FANTOMS/d_data.cpp:146`,
  `COMMON_H/game_data.h:48`: `m_filename` is filled from
  `FindField(record, "filename")`.
- Reference `ref/rea/ida/MAP/asm/1000C690.asm` opens
  `"RESOURCE\\WORLDS\\nations.idf"` at `0x1000c693`, reads `"name"` at
  `0x1000c6b6`, then `"filename"` at `0x1000c717` and on a NULL result writes
  an empty string to the field (`mov byte ptr [edx], 0` at `0x1000c750`),
  followed by `"text"` (`0x1000c759`) and `"music"` (`0x1000c79e`). The same
  lookup is present in the other 12 module copies and `FANTOMS CheckNations`
  (`ref/rea/ida/FANTOMS/asm/10004400.asm:55`).
- The shipped `nations.idf` has five records with exactly 12 columns
  (`name, class, flag, color, emb_sail, sail, tb_l_fl, tb_r_fl, model_name,
  text, music, town_music`); there is no `filename` column, so
  `GAME_NATION::m_filename` is always empty.
- Effect: the lookup always fails and the field stays empty. The only consumer,
  `MAP` (`0x10009bc0`/`0x1000a091`), builds a `"Color_%s"` key from it and
  discards the `MapLoadImage` result; the key is absent from `map.ini`.
- Reconstruction status: fixed in develop (2027-01-02): removed the read of the nonexistent `filename` column and explicitly clear `m_filename` after zeroing the record; tests: group9_navigator, group9_fantoms, group9_skiptime, group9_map, `group9_cannon_load_nations_clears_filename`, `group9_cannon_loaders_preserve_fraction_and_bounds`, group9_ransack_world_loaders_preserve_fraction_and_bounds, group3_target_world_loaders_preserve_values_and_capacity, group8_town_loaders_close_handle_and_cap_at_capacity, group9_map_world_loaders_close_idf_at_capacity, menu_world_loaders_close_idf_at_capacity; all 105 targets via build_all.ps1 OK (including NAVIGATOR/RANSACK RTM).




### 63. `PLANE::Init` looks up `reload_time` instead of the IDF column `reloadtime` (`PLANE`, 0x10001770)

- Source: `sd1_source/PLANE/c_plane.cpp:84-86`:
  `cannonsFile.GetValue(groupIndex, "reload_time")` then
  `sscanf(value, "%d", &m_cannons[i].m_reloadTime)`.
- Reference `ref/rea/ida/PLANE/asm/10001770.asm` opens
  `"resource\\worlds\\Cannons.idf"` at `0x10001909`, pushes `"reload_time"`
  at `0x10001a5a`, calls `IDF::GetValue` (`0x100016d0`), skips the `"%d"`
  `sscanf` when it returns NULL (`test eax, eax; jz` at `0x10001a6c`), then
  reads `"firerange"` (`0x10001a7f`) and `"damage"` (`0x10001aa7`).
  `IDF::GetValue` compares the key with `_strcmpi` (`PLANE/b_data_early.cpp`),
  so the underscore prevents any match.
- `Cannons.idf` stores the field as `reloadtime` (`40.0`, `45.0`, `50.0`);
  `WORLD_DATA::LoadCannons` and `CANNON::LoadWeaponTypes` use that correct
  key. `PLANE::Init` therefore never writes `m_reloadTime`. `CreateEntity`
  (`0x10001740`) allocates 0x34A4 bytes with `operator new` without zeroing,
  and the constructor at `0x10001000` clears only `+0x84..+0xC3` and
  `+0x140..+0x157`; `m_cannons` starts at `+0x174` (`m_reloadTime` at
  `+0x1B8`), leaving the three reload fields uninitialized. No other PLANE
  reference reads `m_reloadTime`, so the field is currently dead as well as
  uninitialized.
- Reconstruction status: fixed in develop (2027-01-02): Changed the cannon IDF lookup from reload_time to the actual reloadtime column, initializing reloadTime from IDF data; tests: plane_init_parses_reloadtime_and_initializes_defaults; PLANE built OK.

### 64. `MAN`/`ZOMBI`/`TWN_FONTOMS` `LoadActions` call `sscanf` on a NULL `speed` field for 4-column character IDFs (`MAN` 0x10003F00, `zombi` 0x10004300, `twn_fontoms` 0x100023D0)

- Source: `sd1_source/MAN/d_logic.cpp:781`,
  `sd1_source/zombi/d_ai.cpp:1024` and
  `sd1_source/twn_fontoms/c_twn.cpp:468` all execute
  `sscanf(FindField(record, "speed"), "%d", ...)` without checking the
  `FindField` result for NULL.
- Reference ASM confirms the missing check: `MAN::LoadActions`
  `ref/rea/ida/MAN/asm/10003F00.asm:560-564` pushes `"speed"`
  (`0x1000494e`), calls `FindField` (`0x10004954`) and pushes its `eax`
  result straight into `_sscanf` (`0x1000495a`); `ZOMBI::LoadActions`
  `ref/rea/ida/zombi/asm/10004300.asm:643-647` (`0x10004dbe`, `0x10004dca`)
  and `TWN_FONTOMS::LoadActions`
  `ref/rea/ida/twn_fontoms/asm/100023D0.asm:521-525` (`0x10002dcf`,
  `0x10002ddb`) have the identical sequence. `IDF::FindField` returns NULL
  when no field matches (for example `FANTOMS` `0x100034c0` ends in
  `xor eax, eax` at `0x1000350a`).
- The shipped data contains 25 four-column character action IDFs
  (`beltrop.idf`, `drink.idf`, `hubernator*.idf`, `salor.idf`,
  `shipmaster.idf`, the `*_dr.idf` files, etc.) with columns
  `class, end_action, name, start_action` and no `speed`/`power`.
  `anim_types.idf` maps 34 models to five of these files (`beltrop.idf` 1,
  `drink.idf` 17, `hubernator.idf` 7, `salor.idf` 5, `shipmaster.idf` 4);
  `ZOMBI::LoadActions` resolves the model through `anim_types.idf` and opens
  `RESOURCE\\WORLDS\\CHARACTERS\\<anim_file>`, while `MAN::LoadActions`
  opens the IDF derived from the configured model name. Their first record
  (`do_some1`) matches the action-name table and reaches the `"speed"`
  lookup, so `sscanf(NULL, "%d", ...)` dereferences a NULL format pointer
  (access violation). `TWN_FONTOMS` only opens the 6-column
  `CHARACTERS\\Chicken.idf` in stock code, so the same defect is latent
  there.
- Reconstruction status: fixed in develop (2027-01-02): `MAN`/`zombi`/`twn_fontoms` `LoadActions` check the `speed` field for NULL before `sscanf` and leave it at its cleared value when absent; 4-column records covered by `test/behavior/test_man_actions.cpp`, `test/behavior/test_zombi_actions.cpp` and `test/behavior/test_twn_actions.cpp`. `MAN`, `zombi` and `twn_fontoms` rebuilt clean.

### 65. `GAME_CANNON`/`GAME_GOODS` `params` are parsed with five `%d` conversions although IDF rows carry 1, 4 or 5 values (`MAP` 0x1000C330, `STATUS` 0x10008130, `TOWN` 0x1000B2E0, `RANSACK` 0x10008160, and copies)

- Source: `sd1_source/COMMON_H/game_data.h:41,112` declare `int m_params[5]`
  for both structures; all cannon loaders and goods loaders use
  `sscanf(..., "%d,%d,%d,%d,%d", &params[0], ..., &params[4])`, for example
  `MAP/8b_worlddata.cpp:102-103`, `STATUS/s_goods.cpp:145-147`,
  `TOWN/trade.cpp:257-259`, `RANSACK/k_trans.cpp:194-196`.
- Reference ASM confirms the same five-destination format: `MAP`
  `WORLD_DATA::LoadCannons` `0x1000C330` at `0x1000c5fa..0x1000c614`
  pushes five member pointers (`+0x58..+0x68`) and
  `"%d,%d,%d,%d,%d"`; `STATUS` `CSGoods::Init`
  `ref/rea/ida/STATUS/asm/10008130.asm:510-523` pushes
  `[edi+0xFA7C]..[edi+0xFA8C]` and the same format (`0x10008827`);
  `RANSACK` `RansackTransfer::Create` (`10008160.asm:756-762`, format at
  `0x10008b61`) and `TOWN` `TWN_TRADE::GenerateGoods`
  (`1000B2E0.asm:239-245`, format at `0x1000b5c9`) do likewise.
- Shipped data: `Cannons.idf` has three rows with four-value `params`
  (`12,400,40,27`, etc.); `Goods.idf` has three `type=0` rows with four
  values, four `type=1` rows with five values, and twelve `type=2`/`3` rows
  with one value. `sscanf` writes only the matching prefix and leaves the
  remaining elements of `m_params` untouched. The `GAME_GOODS` arrays are
  members of heap-allocated objects (`new CSGoods`, `new TWN_TRADE`,
  `new RansackTransfer`) whose constructors do not zero `m_goods`/`m_items`,
  so those trailing elements are indeterminate there; in the global
  `WORLD_DATA` they stay zero. `t_0Goods`/`t_1Goods`/`t_2Goods`/`t_3Goods`
  formats use 4/5/1 conversions respectively, matching the per-type data, so
  stock text output is unchanged, but the unparsed elements are still passed
  as variadic arguments to `sprintf` and `GAME_CANNON::m_params[4]` is never
  populated (it is not read elsewhere).
- Reconstruction status: fixed in develop (2027-01-02): cannon/goods records are zero-initialized before parsing so missing `params` elements and `GAME_CANNON::unk_54` are deterministic 0; heap goods loaders zero `m_params` before `sscanf`; tests: group9_navigator, group9_fantoms, group9_skiptime, group9_map, group9_cannon (params/unused fields checks); all targets via build_all.ps1 OK.

### 66. Data defect: `WORLDS\Ships.idf` Frigate record 11 has `speedrate=10,8` (`MAP` 0x1000BBD0)

- Shipped data: `RESOURCE\WORLDS\Ships.idf`, record index 11 (12th record,
  `type=Frigate`, `filename=VFrigat`), column `speedrate` contains `10,8`
  (comma instead of decimal point). All other ship records use floats with
  dots (for example record 10 `6.5`).
- `WORLD_DATA::LoadShips` parses the field with
  `sscanf(value, "%f", &ship->m_speedrate)` in every module copy; reference
  `ref/rea/ida/MAP/asm/1000BBD0.asm:233-254` (`"speedrate"` at
  `0x1000be89`, `"%f"` at `0x1000bebe`, `_sscanf` at `0x1000bec4`) does the
  same. MSVC `%f` reads the leading `10` and stops at the comma, so the
  Frigate's `m_speedrate` becomes `10.0` instead of the intended `10.8`.
- Classification: data defect / original content typo, not engine undefined
  behaviour. Reconstruction status: preserved (data is shipped content; the
  loader is not modified).

### 67. `SERVER::Init` / `SERVER::HardwareRestart` fallback loop increments `m_deviceCount` instead of `ddrawDevice` (`ENGINE`, `0x41F390` / `0x41EF10`)

- Source: `sd1_source/ENGINE/g02_server.cpp` (`SERVER::HardwareRestart` retry loop, lines
  204-214; `SERVER::Init` retry loop, lines 307-317); `m_deviceCount` in
  `sd1_source/ENGINE/ENGINE_SERVER_TYPES.h:1082`; `m_config.ddrawDevice` in `SERVER`.
- When the first `SetDisplayMode` fails and `m_deviceCount > 1`, both functions reset
  `m_config.ddrawDevice = 0` and loop `while (m_config.ddrawDevice < lpContext->m_deviceCount)`,
  calling `SetDisplayMode((int)m_config.ddrawDevice, ...)`. On every failed retry they
  increment `lpContext->m_deviceCount` instead of `m_config.ddrawDevice`.
- Evidence: `ref/rea/ida/ENGINE/asm/41F390.asm`: `0x41f4eb mov [ebx+477E0h],0`;
  `0x41f4f5`/`0x41f501` compare `[ebx+477E0h]` with `[ecx+9000Ch]`; `0x41f535 call [edx+4]`;
  `0x41f544 inc dword ptr [ecx+9000Ch]`; `0x41f54a jmp 0x41F4F5`. `41EF10.asm`:
  `0x41f0bd mov [ebx+477E0h],0`; `0x41f0cd mov edx,[ecx+9000Ch]`; `0x41f106 call [edx+4]`;
  `0x41f115 inc dword ptr [ecx+9000Ch]`; `0x41f11b jmp 0x41F0C7`.
- Effect: the adapter index stays 0 and the loop condition never becomes false while
  adapter 0 keeps failing; the engine hangs in an infinite retry loop with an ever-growing
  device count, and adapters 1..N-1 are never tried.
- Reconstruction status: fixed in develop (2027-01-02): Both `SERVER::HardwareRestart` and `SERVER::Init` display-mode retry loops now increment `m_config.ddrawDevice` instead of `lpContext->m_deviceCount`, so adapters are tried and the loop terminates; tests: Display-device enumeration/SetDisplayMode is DirectDraw-native and not runnable headless; ENGINE rebuilt clean and both loops verified in source; ENGINE (SD1_TC=rtm) rebuilt clean.

### 68. `ENGINE_2D_API::SaveScreenTga` tests the function address instead of calling `IsScreenFlipped` and leaks `hFile` on `SpriteLock` failure (`ENGINE`, `0x401450`)

- Source: `sd1_source/ENGINE/g06_api2.cpp:152-166`.
- `if (ENGINE::IsScreenFlipped == 0)` compares the non-null function/pointer-to-member
  address with 0 instead of calling `lpContext->IsScreenFlipped()`; the condition is always
  false, so the `memcpy` branch is dead and the 565-to-555 inline-asm conversion always
  runs. If `lpContext->SpriteLock(id)` returns 0 after `CreateFileA`/`WriteFile`, the
  function returns -1 without `CloseHandle(hFile)`.
- Evidence: `ref/rea/ida/ENGINE/asm/401450.asm`: `0x401587 mov edx, offset sub_40B570`;
  `0x40158c test edx,edx`; `0x401591 jnz 0x4015A8`; `0x401593..0x4015a6` is the dead
  `memcpy`; `0x4015a8..0x4015d3` is the conversion loop. `40B570.asm` is
  `ENGINE::IsScreenFlipped` (`mov eax,[ecx+9C370h]; retn`, reads `m_is565`). `401450.asm`
  `0x40152c..0x40153c`: `cmp eax,ebx` (ebx=0) / `jnz 0x40153F`, else return -1 at
  `0x401533..0x40153c` with no `CloseHandle`.
- Effect: screenshots saved on a 555-mode display (`m_is565 == 0`) have every pixel
  channel-repacked as 565-to-555, corrupting the TGA; on `SpriteLock` failure the file
  handle leaks and the TGA is left truncated. The MENU counterpart (`SaveSurfaceAsTga`, `0x10012320`) is recorded in #411.
- Reconstruction status: fixed in develop (2027-01-02): `SaveScreenToTga` (`ENGINE/g06_tga_save.h`) calls `context->IsScreenFlipped()` and closes `hFile` when `SpriteLock` fails; behavior covered by `test/behavior/test_engine_tga.cpp`.

### 69. `ENGINE::ClipPolygon` leaks negated `m_planeScaleB` / `m_tanHalfFov` on clipping failure (`ENGINE`, `0x4191A0`)

- Source: `sd1_source/ENGINE/g11_skin.cpp:666-723` (negation `m_planeScaleB` at :674,
  restore at :682, early `return 0` at :678-679; negation `m_tanHalfFov` at :715, restore
  at :721, early `return 0` at :718-719). The `ClipPlane0` failure at :698 does not leak:
  `m_planeScaleB` is already restored and `m_tanHalfFov` is not negated yet.
- Evidence: `ref/rea/ida/ENGINE/asm/4191A0.asm`: `0x419a21..0x419a38` loads/fchs/stores
  `[esi+9C44Ch]`; `0x419eba jle 0x41B455` is the `ClipPlane3` failure exit before restore;
  restore at `0x41a2a8..0x41a2b8`; `0x41abc7..0x41abd9` loads/fchs/stores `[esi+9C448h]`;
  `0x41b062 jle 0x41B455` is the `ClipPlane1` failure exit; restore at
  `0x41ac2c..0x41ac34`; shared failure epilogue `0x41b455` (`xor eax,eax; retn`) does not
  restore either field.
- Effect: whenever `ClipPlane3`/`ClipPlane1` rejects a triangle (clipped polygon collapses
  below three vertices), the negated field remains in `ENGINE` and is used by subsequent
  triangles' clipping/projection until `SetProjection` resets it, persistently distorting
  clipping for later geometry.
- Reconstruction status: fixed in develop (2027-01-02): `ENGINE::ClipPolygon` restores `m_planeScaleB` before returning when `ClipPlane3` fails and restores `m_tanHalfFov` when `ClipPlane1` fails; tests: `group7_engine` / `engine_clip_polygon_restores_negated_fields_on_plane_failure` (constructed failing plane3 and plane1 polygons, verified return 0 and both fields restored); ENGINE (SD1_TC=rtm) rebuilt clean.

### 70. `ENGINE::DrawSpriteProjected` passes uninitialized `RECT`s to `BlendRawSprite` for raw sprites (`ENGINE`, `0x40AEB0`)

- Source: `sd1_source/ENGINE/g04_render.cpp:465-471` (`RECT srcRect; RECT destRect;` and
  the `m_spriteFlags[index] & 1` branch); consumer `ENGINE::BlendRawSprite` at
  `g04_render.cpp:604-635`.
- For a raw 32-bit TGA sprite (`m_spriteFlags[index] |= 1` set in `ENGINE::LoadSprite`,
  `g04_render.cpp:200-215`), `DrawSpriteProjected` calls
  `BlendRawSprite(-1, index, &srcRect, &destRect)` and returns before the non-raw branch
  fills the two `RECT`s; `BlendRawSprite` reads `destRect->right/left`, `bottom/top` and
  `srcRect->...` as sizes/offsets.
- Evidence: `ref/rea/ida/ENGINE/asm/40AEB0.asm` `0x40aeb0..0x40aef8`: after the
  index/sprite checks and `test byte ptr [esi+eax*4+99178h],1` at `0x40aedf`, the raw
  branch executes `0x40aee9 lea ecx,[esp+0A8h+var_8C]`, `0x40aeed lea edx,[esp+0A8h+var_9C]`,
  pushes them and calls `sub_40B940` at `0x40aef8`; no stores to `var_8C`/`var_9C` precede
  the call (the non-raw branch starts at `0x40af07` and writes them later, e.g. `0x40afb9`).
- Effect: `BlendRawSprite` computes loop bounds/scales from arbitrary stack values, causing
  out-of-bounds pixel reads/writes, skipped drawing or crashes; undefined behavior.
- Reconstruction status: fixed in develop (2027-01-02): `ENGINE::DrawSpriteProjected` raw-sprite branch now fills `destRect` from the screen fractions and `srcRect` from `m_spriteWidths`/`m_spriteHeights` before calling `BlendRawSprite`; tests: Raw sprite projection requires DirectDraw surfaces/pixel buffers (D3D/2D render path); ENGINE rebuilt clean and rect calculation/guard verified in source; ENGINE (SD1_TC=rtm) rebuilt clean.

### 71. `WriteTraceLog` stack buffer overflow via unbounded `vsprintf` (`ENGINE`, `0x426410`)

- Source: `sd1_source/ENGINE/g03_util.cpp:64-86`: `char buffer[256]`;
  `vsprintf(buffer, format, args)` at :79 and `lstrcatA(buffer, "\r")` at :80 without a
  length bound; `CreateFileA` at :75-76 is not checked for `INVALID_HANDLE_VALUE` before
  `SetFilePointer`/`WriteFile`/`CloseHandle`.
- Evidence: `ref/rea/ida/ENGINE/asm/426410.asm`: `0x426414 sub esp,104h`; `0x42647c`/
  `0x426481`/`0x426482 call _vsprintf` with stack buffer; `0x426494 call lstrcatA` with
  `"\r"`; `0x426458 call CreateFileA` result goes to `esi` and is passed to
  `SetFilePointer`/`WriteFile`/`CloseHandle` with no invalid-handle check; no length limit.
- Effect: formatted trace/error text longer than 255 bytes (even 255 bytes plus `"\r"` and
  NUL) overwrites the stack frame; callers pass exception text/`g_traceBuffer` through this
  path (e.g. `SERVER::Execute` catch). An invalid `trace.log` handle is passed to file APIs.
- Reconstruction status: fixed in develop (2027-01-02): `WriteTraceLog` formats with bounded `_vsnprintf` (254 chars plus `\r` and NUL), and checks `CreateFileA` for `INVALID_HANDLE_VALUE` before `SetFilePointer`/`WriteFile`/`CloseHandle`; long-message and invalid-path behavior covered by `test/behavior/test_engine_trace_log.cpp`. `ENGINE` rebuilt clean.

### 72. `GEOMETRY::LoadFile` animation normalization uses the active LOD instead of the loop LOD (`ENGINE`, `0x40ECD0`)

- Source: `sd1_source/ENGINE/g05_geom.cpp:434-451`. The guard at :434 reads
  `m_records[index].m_lods[0]->m_maxAnimationKeyCount` without checking `m_lodCount > 0`;
  the `nn` loop bounds the inner loop with `m_records[index].m_lods[nn]->m_submeshCount`
  (:441) but :444 reads `m_records[index].m_lods[m_records[index].m_animIndex]->m_submeshes`;
  `m_animIndex` is reset to 0 at :169.
- Evidence: `ref/rea/ida/ENGINE/asm/40ECD0.asm`: `0x40fe6e..0x40fe76` reads
  `[m_lods[0]+4]` (`m_maxAnimationKeyCount`); `0x40fe97..0x40fecf` computes `m_lods[nn]`
  into `var_1354` from loop counter `var_134C`; `0x40ff07..0x40ff19` uses that pointer as
  the inner loop bound; `0x40ff2e` reloads `record->m_animIndex` and `0x40ff45` indexes
  `[record + m_animIndex*4 + 0x28]`, i.e. `m_lods[m_animIndex]`, not `m_lods[nn]`.
- Effect: for multi-LOD models (139 of 679 `.cff` files in `RESOURCE\MODELS` have
  `lodCount` 3 or 4; the whole install has a stray 680th `RESOURCE\DESC\Manowar.CfF`
  copy), LOD 0's animation keys are normalized once per `m_lods[nn]` submesh (indices past
  LOD 0's submesh table read out of bounds), while LOD `nn`'s own keys stay unnormalized
  (out-of-range angles); if LOD 0 has no animation keys the whole pass is skipped even when
  another LOD has keys.
- Reconstruction status: fixed in develop (2027-01-02): `NormalizeGeometryRecordAnimationKeys` iterates each LOD's own submeshes and normalizes every animation key; behavior covered by `test/behavior/test_engine_geometry.cpp`.

### 73. `ENGINE_LIGHT_ITEM::ApplySpecular` leaves `ENGINE_LIGHT_GROUP::selection` uninitialized (`ENGINE`, `0x417040`)

- Source: `sd1_source/ENGINE/g10_light.cpp:317-325`; `ENGINE_LIGHT_GROUP` in
  `sd1_source/ENGINE/g10_render3d.h:107-113` (`meshId`, `selection`, `count`, `records`);
  consumers `RemoveMesh` (`g10_light.cpp:537-549`) and `FreeData` (`:576-588`) call
  `SetAnimIndex(meshId, groups[...].selection)`. `ApplyDiffuse` creates groups the same way
  but stores `g_geometryCache.GetAnimIndex(meshId)` in `selection` at `g10_light.cpp:174`.
- Evidence: `ref/rea/ida/ENGINE/asm/417040.asm` `0x41731a..0x41735b`: after `realloc`,
  stores `[esi+eax]` (`meshId`), `[esi+eax+8]=0` (`count`), `operator new` at `0x417350`,
  `[esi+edx+0Ch]=records` at `0x41735b`; there is no store to `[group+4]` and no
  `GetAnimIndex` call. Compare `416990.asm` `0x416dc6 call sub_410220` and
  `0x416dd4 mov [ecx+4],eax`.
- Effect: `selection` contains uninitialized heap data; `RemoveMesh`/`FreeData` switch the
  mesh to that garbage LOD index before restoring vertex colors (wrong but in-range indices
  select a foreign LOD; out-of-range indices are ignored by `SetAnimIndex`), so restored
  colors/mesh LOD can be wrong; undefined read of uninitialized memory.
- Reconstruction status: fixed in develop (2027-01-02): `ApplySpecular` stores `g_geometryCache.GetAnimIndex(meshId)` in `ENGINE_LIGHT_GROUP::selection`; behavior covered by `test/behavior/test_engine_light.cpp`.

### 74. `CSOUND::LoadConfig` clears `m_sounds[variant].m_buffers` instead of `m_sounds[target].m_buffers` (`ENGINE`, `0x424110`)

- Source: `sd1_source/ENGINE/g03_sound.cpp:691-709`; inner loop at :702-703 writes
  `m_sounds[variant].m_buffers[j] = 0` while name/fileName/variantIndex are copied to
  `m_sounds[target]` (`target = i + variant`); the outer loop then skips over the replicated
  target records via `i = target; ++i` at :705.
- Evidence: `ref/rea/ida/ENGINE/asm/424110.asm`: `0x424126` saves `this` in `var_20C`;
  `0x424240..0x424254` computes `this + 4AECh`, which is `m_sounds[1].m_buffers` (records
  of size 0x220 starting at `this+0x46EC`, buffers at +0x1E0), and stores it in `var_214`;
  `0x4242c5..0x4242d6` clears 16 dwords with `rep stosd` at `esi`, then `0x4242df add esi,220h`
  — i.e. `m_sounds[variant].m_buffers` for variant 1.., independent of `i`.
  `RESOURCE\SOUNDS\msound.ini` has 31 variant groups (first at `i=6` `fountain`, `sail`
  `i=31`, `WDrop` `i=124`).
- Effect: target variant records (`m_sounds[i+variant]`) never have their buffers (or
  flags) cleared, and unrelated `m_sounds[variant]` buffers are zeroed instead. BSS zero
  hides it on the first initialization; on reload/a stale instance old target buffer
  pointers remain and other sounds' live buffers are zeroed without `Release`.
- Reconstruction status: fixed in develop (2027-01-02): `CSOUND::LoadConfig` now clones each variant into `m_sounds[target]` through `CloneSoundVariant`, clearing the target record's flags/data size/buffers instead of clearing `m_sounds[variant]`; base entries also use `ClearSoundEntryBuffers`; tests: `group7_engine` / `engine_sound_helpers_cover_line_end_variant_clone_and_failure_reset` exercise the `CloneSoundVariant` helper only (production `LoadConfig` call site not linked in the harness; verified by source review and ENGINE build); ENGINE (SD1_TC=rtm) rebuilt clean.


### 75. `ENGINE` texture loaders write `m_textures[0x800]` when the texture cache is full (`ENGINE`, `0x424C50`, `0x40B650`)

- Source: `sd1_source/ENGINE/g03_texture.cpp:73-83`
  (`ENGINE::CreateTexture(char *, int, int, int, int, int *)`); `sd1_source/ENGINE/g04_render.cpp:953-986`
  (`ENGINE::LoadTexture`); `ENGINE_TEXTURE_CAPACITY = 0x800` and layout
  `m_textures[0x800]` followed by `m_sprites[0x400]` in
  `sd1_source/ENGINE/ENGINE_SERVER_TYPES.h:1008,1096-1098`.
- Both slot-search loops stop at index 0x800 without checking the result; the subsequent
  stores write `m_textures[0x800]` (16-byte `ENGINE_TEXTURE_DATA` at
  `ENGINE+0x90178+0x8000 = ENGINE+0x98178`), overlapping `m_sprites[0]` and `m_sprites[1]`.
- Evidence: `ref/rea/ida/ENGINE/asm/424C50.asm`: `0x424c98 cmp esi,800h; jge 0x424CB6`;
  `0x424ccd mov [edi+9017Ch],eax` and `0x424cf1 mov [edi+90178h],eax` with
  `edi = this + esi*0x10` and `esi == 0x800`. `40B650.asm`: loop `0x40b662..0x40b679`
  (`cmp ebx,800h; jl`); `0x40b77c shl edx,4` / `0x40b785 lea esi,[edx+ebp]`;
  `0x40b793 mov [esi+9017Ch],edx`; `0x40b7e4 mov [esi+90178h],eax` (index 0x800).
- Effect: loading more than 2048 live textures (the installed game ships 2742 `.tf` files)
  overwrites sprite pointer/flag storage with texture fields and a pixel pointer, corrupting
  sprite state and causing crashes.
- Reconstruction status: fixed in develop (2027-01-02): `FindFreeEngineTextureIndex` (`ENGINE/ENGINE_SERVER_TYPES.h`) returns `INVALID_TEXTURE` for a full cache; `ENGINE::CreateTexture` returns `INVALID_TEXTURE` and sets `*outDataIndex` to `INVALID_TEXTURE` without touching `m_textures`/`m_sprites`, and `ENGINE::LoadTexture` reports `"Texture cache is full\n"`, sets `*outIndex` to `INVALID_TEXTURE` and returns the local error string before allocating or writing. Cache-full helper behavior covered by `test/behavior/test_engine_texture_cache.cpp`. `ENGINE` rebuilt clean.

### 76. `ENGINE_LIGHT_CACHE::InitLight` leaves the mesh at the last LOD (`ENGINE`, `0x416740`)

- Source: `sd1_source/ENGINE/g10_render_cache.cpp:356-385`.
  `maxCount = cache->SetAnimIndex(meshId, -1)` returns `lodCount` without changing the
  active index; the loop calls `SetAnimIndex(meshId, i)` for `i = 0..maxCount-1` and never
  restores the original index (or sets 0).
- Evidence: `ref/rea/ida/ENGINE/asm/416740.asm`: `0x4167e1 push -1`; `0x4167e4 call sub_410250`
  (`SetAnimIndex(meshId,-1)`); loop `0x4167fe..0x416807 call sub_410250` with `arg_0`;
  `0x416882 inc eax; cmp eax,ecx; jl loop`; exit `0x41688f..0x416896` has no further
  `SetAnimIndex` call.
- Effect: after light initialization a multi-LOD mesh is left at `m_animIndex = maxCount-1`
  (the lowest LOD) until something resets it (`DrawInstance`/`AnimateInstance`), so lighting
  processes the wrong LOD and later `ApplySpecular`/`ApplyDiffuse` can capture that index.
- Reconstruction status: fixed in develop (2027-01-02): `ENGINE_LIGHT_CACHE::InitLight` saves `GetAnimIndex(meshId)` before the LOD loop and restores it after processing all LODs; tests: Light cache/scene setup depends on live geometry/light records; ENGINE rebuilt clean and save/restore ordering verified in source; ENGINE (SD1_TC=rtm) rebuilt clean.

### 77. `BspBuildNode::Build` leaks empty-side triangle arrays (`ENGINE`, `0x403140`)

- Source: `sd1_source/ENGINE/g07_parse.cpp:234-237` allocates both pointer arrays
  unconditionally; `:419-439` creates a child only when `g_frontCount`/`m_backCount` > 0
  and otherwise leaves the array untouched; destructor `sd1_source/ENGINE/g07_bsp.cpp:4-14`
  deletes only `m_frontChild`/`m_backChild`.
- Evidence: `ref/rea/ida/ENGINE/asm/403140.asm`: `0x403561`/`0x40356a` `operator new`
  for `[ebx+8]`/`[ebx+0Ch]`; `0x403ce8` `operator delete` frees the input `triangles`
  array (the parent's array when passed to a child); empty-side branches
  `0x403cf5 jle 0x403D20` and `0x403d29 jle 0x403D58` contain no delete of that array.
  `403D70.asm` (`~BspBuildNode`) deletes only `[edi+10h]` and `[edi+14h]` (children).
- Effect: every BSP node with an empty front or back side leaks an array of
  `sizeof(GeometryTriangle*) * BSP_SPLIT_OUTPUT_PER_SIDE * triangleCount` (2 * 4 bytes per
  triangle = 8*triangleCount bytes per side, `BSP_SPLIT_OUTPUT_PER_SIDE = 2` in
  `g07_parse.cpp:11`); geometry/BSP loading accumulates leaks.
- Reconstruction status: fixed in develop (2027-01-02): `BspBuildNode::Build` now frees `m_frontTriangles`/`m_backTriangles` with `operator delete` when the corresponding side is empty and nulls the pointers; tests: BSP construction requires geometry resource parsing/D3D setup; ENGINE rebuilt clean and ownership paths (empty side freed, non-empty side consumed by child) verified in source; ENGINE (SD1_TC=rtm) rebuilt clean.

### 78. `ENGINE_FONT_MANAGER::LoadFont` reads an arbitrary file size into fixed `ENGINE_FONT_DATA` and leaks the texture on failure (`ENGINE`, `0x40D6A0`)

- Source: `sd1_source/ENGINE/g05_font.cpp:43-87`. `m_fonts[slot] = new ENGINE_FONT_DATA`
  (0x131C = 4892 bytes); `CreateTexture` is called at :50 before the file is opened/read;
  `GetFileSize(file, 0)` at :71 is passed directly to
  `ReadFile(file, m_fonts[slot], fileSize, ...)` at :81 with no upper bound. Error paths
  :52-56, :64-68, :72-77, :81-86 delete only the font object, never the texture.
- Evidence: `ref/rea/ida/ENGINE/asm/40D6A0.asm`: `0x40d798 push 131Ch;
  call operator new`; `0x40d81a call sub_424E90` (`CreateTexture`); `0x40d8f3 call
  GetFileSize`; `0x40d926..0x40d933` loads `m_fonts[slot]`, pushes `fileSize` as
  `nNumberOfBytesToRead` with no compare against `0x131C`, and calls `ReadFile`; error
  branches `0x40d831`/`0x40d8d1`/`0x40d905`/`0x40d93e` delete only the font object.
  Installed `.tff` files are 6 and all 4356 bytes (< 4892), so the overflow is latent for
  stock data.
- Effect: a `.tff`/resource file larger than 4892 bytes overflows the heap-allocated font
  object; any file error leaves the already-created texture slot and its pixel allocation
  claimed.
- Reconstruction status: fixed in develop (2027-01-02): `ENGINE_FONT_MANAGER::LoadFont` rejects files larger than `sizeof(ENGINE_FONT_DATA)` (and short/error reads), releases the created texture slot on file/read failures, and keeps the existing success behavior; tests: `group7_engine` / `engine_load_font_rejects_oversized_file_and_releases_texture_slot` (oversized temp TFF rejected, slot name cleared, font slot null; small TFF still loads); ENGINE (SD1_TC=rtm) rebuilt clean.

### 79. `GEOMETRY::LoadFile` trusts CFF header counts without bounds checks (`ENGINE`, `0x40ECD0`)

- Source: `sd1_source/ENGINE/g05_geom.cpp:193-292`. `int texTable[1024]` is written for
  `loopNum < geomFileHeader.m_textureCount` (:194-209); `int lodDupCounts[8]` is indexed by
  `lodLoopCounter < geomFileHeader.m_lodCount` (:239,243-278); `m_records[index].m_lods[lodLoopCounter]`
  writes into `m_lods[4]` (:292) and `m_lods[0]` is dereferenced at :434;
  `materialCount <= 0` triggers `__asm int 3` (:214-217); `m_subRecordCount` drives
  `new`/`ReadFile` sizes (:225-227).
- Evidence: `ref/rea/ida/ENGINE/asm/40ECD0.asm` matches the source 100%: CFF header fields
  at file offsets 24..40 (`m_textureCount`, `m_materialCount`, `m_lodCount`, `m_bspOffset`,
  `m_radius`) are used as loop bounds without range checks; the `int3` is at the
  `materialCount <= 0` check. Installed `RESOURCE\MODELS`: 679 `.cff`, max `lodCount=4`,
  max `textureCount=196`; 139 have `lodCount` 3 or 4 (the whole install has a stray 680th
  file `RESOURCE\DESC\Manowar.CfF`). `RESOURCE\MODELS\Reef.CfF` has
  `materialCount=0xCCCCCCCC` (-858993460) and the stray `RESOURCE\DESC\Manowar.CfF` copy
  also has `0xCCCCCCCC`; the real `RESOURCE\MODELS\Manowar.CfF` is normal
  (`materialCount=24`).
- Effect: malformed/oversized headers overflow the stack (`texTable`/`lodDupCounts`),
  overwrite fields after `m_lods[4]` (`m_bsp`/`m_fileName`), or request huge/negative
  allocations; a `materialCount <= 0` (present in `Reef.CfF`) hits `int3` and can crash a
  non-debug build if that file is loaded.
- Reconstruction status: fixed in develop (2027-01-02): `LoadFile` validates header counts (`textureCount` 0..1024, `materialCount` > 0 and bounded by file size, `lodCount` 1..4, non-negative `bspOffset`), subrecord counts and texture indices, closes the file handle on failure, and returns -1 instead of executing `int3` for `materialCount <= 0`; validation helper covered by `test/behavior/test_engine_geometry.cpp`, `ENGINE` rebuilt clean.

### 80. `API_BASE_CON::GetEntityByIndex` indexes `m_layerPtrs[-1]` when the layer index is negative (`ENGINE`, `0x402110`)

- Source: `sd1_source/ENGINE/g06_api1.cpp:220-230`. Checks only `entityIndex >= 0`; unlike
  neighboring wrappers it has no `if (m_nLayerIndex < 0) return 0;` before
  `g_server.m_layerPtrs[m_nLayerIndex]`.
- Evidence: `ref/rea/ida/ENGINE/asm/402110.asm`: `0x402110 mov edx,[esp+arg_0]`;
  `0x402114 test edx,edx; jl return0` (only `entityIndex`); `0x402118 mov eax,[ecx+4]`
  (`m_nLayerIndex`); `0x40211b mov eax, dword_7C55DC[eax*4]` (`m_layerPtrs`) without a
  negative test; `0x402122 cmp edx,[eax+3D2Ch]`; `0x40212a`/`0x402130` read
  `m_entities[index]`.
- Effect: on the server-level API object (`SERVER::Init`/`HardwareRestart` set
  `g_apiBaseCon.m_nLayerIndex = -1` in `g02_server.cpp:243,373` before `Init`), a call to
  `GetEntityByIndex` reads `m_layerPtrs[-1]` and then dereferences the resulting pointer at
  `+0x3D28`/`+0x3D2C`: out-of-bounds read/crash or garbage result. Reachability depends on
  a module calling this method while still bound to the base API.
- Reconstruction status: fixed in develop (2027-01-02): `API_BASE_CON::GetEntityByIndex` now returns 0 when `m_nLayerIndex < 0` before indexing `g_server.m_layerPtrs`; tests: Base API/server layer setup is engine-runtime state; ENGINE rebuilt clean and guard placement verified in source; ENGINE (SD1_TC=rtm) rebuilt clean.

### 81. `IDF::Open` / `IDF::LoadIndex` leak the file handle and offset array on failure paths (`ENGINE`, `0x4114B0` / `0x411580`)

- Source: `sd1_source/ENGINE/a_idf.cpp:36-56` (`IDF::Open`), `:58-90`
  (`IDF::LoadIndex`). `Open` returns 0 at :43-44 (header `ReadFile` failure via
  `goto failure`) and :45-46 (`LoadIndex` failure) without `CloseHandle(m_hFile)`.
  `LoadIndex` returns 0 at :63-64 if the `m_offsets` `malloc` fails, and at :66-67 if the
  `m_keys` `malloc` fails while `m_offsets` remains allocated.
- Evidence: `ref/rea/ida/ENGINE/asm/4114B0.asm`: `0x41150e test eax,eax; jnz 0x411519`;
  `0x411512..0x411516 pop edi; xor eax,eax; pop ebx; retn 4` (no `CloseHandle`);
  `0x41151b call sub_411580`; `0x411520 test eax,eax; jnz 0x411529`;
  `0x411524..0x411526 pop edi; pop ebx; retn 4` (no `CloseHandle`).
  `411580.asm`: `0x4115c4..0x4115db` `malloc` for `m_keys` (`[esi+222B4h]`); on null
  `0x4115dd pop esi; retn` without freeing `m_offsets` (`[esi+222B0h]`).
- Effect: on failure the handle/allocation remains stored in the object until destruction
  or overwrite by a later `Open`/`LoadIndex`. Resource leak on error paths (low practical
  impact).
- Reconstruction status: fixed in develop (2027-01-02): `IDF::Open` now normalizes `INVALID_HANDLE_VALUE`, closes the file handle and frees offset/key arrays on ReadFile/LoadIndex failure, and `IDF::LoadIndex` frees `m_offsets` if the key allocation fails; tests: `group7_engine` / `engine_idf_open_failure_closes_handle_and_clears_arrays` (huge-record-count index allocation failure and missing file both return 0 with handle/arrays cleared); ENGINE (SD1_TC=rtm) rebuilt clean.

### 82. `CSOUND::LoadSound` leaves `m_flags` set and the created/locked buffer unreleased on failure (`ENGINE`, `0x422E80`)

- Source: `sd1_source/ENGINE/g03_sound.cpp:94-128`. `m_dataSize` and `m_flags = 1` are set
  at :94-95 before `CreateSoundBuffer` (:102), `Lock` (:109), `mmioRead` (:113); any failure
  falls through to `mmioClose` and `return 0` (:121-128) without resetting
  `m_flags`/`m_dataSize` or unlocking/releasing/zeroing `m_buffers[0]`.
- Evidence: `ref/rea/ida/ENGINE/asm/422E80.asm`: `0x423024 mov dword ptr [edx+esi+4748h],1`
  (`m_flags`); `0x42307d call CreateSoundBuffer`; `0x423083 jnz 0x423128`;
  `0x4230c0 call Lock`; `0x4230c5 jnz 0x423128`; `0x4230d2 call mmioRead`;
  `0x4230db jz 0x423128`; `0x423128..0x42313c` `mmioClose`, `xor eax,eax`, `retn 4` with no
  field reset or buffer release/unlock.
- Effect: a subsequent `PlaySoundByName` sees `m_flags & 1` and skips `LoadSound`
  (`g03_sound.cpp:165-174`), treating the failed sound as loaded and taking the stream/stale
  buffer path; if `Lock` succeeded and `mmioRead` failed the buffer stays locked; if
  `CreateSoundBuffer` succeeded the buffer is never released.
- Reconstruction status: fixed in develop (2027-01-02): `CSOUND::LoadSound` now tracks lock/load state, unlocks when needed, releases the created buffer and resets flags/data size/buffer pointer via `ResetSoundEntryLoadState` on failure, rejects a null `CreateSoundBuffer` result before locking, and only sets `m_flags = 1`/`m_dataSize` after a successful read/unlock; tests: `group7_engine` / `engine_sound_helpers_cover_line_end_variant_clone_and_failure_reset` exercise the `ResetSoundEntryLoadState` helper only; DirectSound `LoadSound` production paths are verified by source review and ENGINE build; ENGINE (SD1_TC=rtm) rebuilt clean.


### 83. `CSOUND::ReadIniLine` reads `buffer[-1]` on a leading LF (`ENGINE`, `0x424430`)

- Source: `sd1_source/ENGINE/g03_sound.cpp:634-665`; condition at :647
  `if (*cursor == '\n' && buffer[count - 1] == '\r')` with `count` starting at 0: when the
  first byte read in a line is `\n`, `count == 0` reads `buffer[-1]`.
- Evidence: `ref/rea/ida/ENGINE/asm/424430.asm`: `0x42443c xor edi,edi` (`count = 0`);
  `0x42445a cmp byte ptr [esi],0Ah`; `0x42445f cmp byte ptr [edi+ebp-1],0Dh` with
  `edi=count`, `ebp=buffer`, so `edi == 0` reads `buffer-1`; the
  `0x424485 mov byte ptr [edi+ebp-1],0` store is reachable only after `cmp edi,6; jge`.
- Effect: undefined one-byte stack read before the line buffer for an LF-only/blank line
  starting with `\n`; stock CRLF `msound.ini`/`mmusic.ini` start lines with `\r`, so it is
  latent and only affects line-end detection.
- Reconstruction status: fixed in develop (2027-01-02): `CSOUND::ReadIniLine` uses `IsIniLineTerminator`, which requires `count > 0` before reading `buffer[count - 1]`, preventing the leading-LF `buffer[-1]` read; tests: `group7_engine` / `engine_sound_helpers_cover_line_end_variant_clone_and_failure_reset` exercise the `IsIniLineTerminator` helper only (production `ReadIniLine` call site not linked in the harness; verified by source review and ENGINE build); ENGINE (SD1_TC=rtm) rebuilt clean.


### 84. `STATUS_CreateLabel` passes a NULL marker pointer to `sscanf` and reads uninitialized marker coordinates (`STATUS`, `0x10005C40`)

- Source: `sd1_source/STATUS/i_create.cpp:306-309,398-399`.
- `xMarker`/`yMarker` are initialized to NULL; if the format string has none of `xo:/xl:/xr:` (or `yo:/yl:/yr:`), the unconditional `sscanf(xMarker,"%d",&markerX)`/`sscanf(yMarker,...)` passes NULL as the input string (MSVC6 `_input` dereferences it → access violation/UB). If a marker is present but the value is malformed, `markerX`/`markerY` are uninitialized stack locals and still feed `desc->m_x/m_y`.
- Reference: `ref/rea/ida/STATUS/asm/10005C40.asm` `0x10005c50 xor ebx,ebx`; `0x10005c57/0x10005c5b` zero `var_124`/`var_128`; `0x10005f86..0x10005fa9` load those slots and call `_sscanf` with no NULL or return-value check; `0x10005f95`/`0x10005fa9`.
- Effect: crash on marker-less config; garbage label position on malformed marker.
- Reconstruction status: fixed in develop (2027-01-02): `STATUS_CreateLabel` initializes marker coordinates (and dx/dy/measure locals) to 0 and only calls `sscanf` when the corresponding `xMarker`/`yMarker` pointer is non-null, so marker-less or malformed layouts no longer pass NULL/uninitialized values; tests: `group7_status` / `status_create_label_handles_missing_and_malformed_markers` (marker-less and malformed-marker configs produce base positions and parsed dx/dy); STATUS (SP3) rebuilt clean.

### 85. Layout position parsers read uninitialized `centerX`/`centerY` (`STATUS`, `MENU`, `RANSACK`, `0x100052B0` / `0x10006400` / `0x10002FB0`)

- `STATUS` (`0x100052B0`, `sd1_source/STATUS/i_create.cpp:32-97`):
  - Source: `sd1_source/STATUS/i_create.cpp:32-97` (`resultX = centerX` line 53; `resultY = centerY` line 65).
  - `centerX`/`centerY` are assigned only inside the `xo:`/`yo:` branches; the `else` paths copy uninitialized stack values into `resultX/resultY`. If the corresponding `xl:/xr:` or `yl:/yr:` marker is also absent, `*outX/*outY` receive garbage.
  - Reference: `ref/rea/ida/STATUS/asm/100052B0.asm`: `0x100052ca jz 0x10005316`; `0x10005316 mov ebx,[var_108]` (`var_108` written only at `0x10005305`); `0x10005328 jz 0x10005374`; `0x10005374 mov ebp,[var_108]` (y slot written only at `0x10005363`).
  - Effect: undefined offsets/rect layout when configuration omits center markers.
- `MENU` (`0x10006400`, `sd1_source/MENU/menu_ui.cpp:64-65,70-93`):
  - Source: `sd1_source/MENU/menu_ui.cpp:64-65,70-93`: `x = centerX` (line 80) and `y = centerY` (line 93) in the `else` branches; `centerX`/`centerY` are assigned only in the corresponding `xo:`/`yo:` branches.
  - Reference: `ref/rea/ida/MENU/asm/10006400.asm`: `var_108` written only in the `xo:` branch (`0x10006455`) but read in `else` (`0x10006466`); `yo:`/`else` at `0x100064c4`; C4700 at `menu_ui.cpp:80,93`.
  - Effect: undefined offsets/rect layout when configuration omits center markers; latently often overwritten by `xl:/xr:/yl:/yr:`.
- `RANSACK` (`0x10002FB0`, `sd1_source/RANSACK/g_uifw.cpp:5-40`):
  - Source: `sd1_source/RANSACK/g_uifw.cpp:5-40`.
  - When the layout has no `xo:` token, `x = centerX` (line 26) reads an uninitialized local; when there is no `yo:`, `y = centerY` (line 39) does the same (the compiler uses one `[esp+var_108]` stack slot for both). If a later `xl:/xr:` or `yl:/yr:` token overwrites the coordinate the value is replaced, otherwise the output `RECT` contains garbage. Reference asm `10002FB0.asm`: `0x10002FCA jz 0x10003016` loads `[esp+11Ch+var_108]` before any store in the `xo:` branch, and `0x10003028 jz 0x10003074` does the same for `yo:`. Build warning C4700 (`notes/RANSACK.md:72`).
  - The fallthrough return (line 79) returns `(int)xOut` (truncated pointer; asm `0x100031BB..D7` leaves `arg_0` in EAX); the `yr:` path (line 74; `0x1000319C..B8`) returns `y`. Callers ignore the result.
- Reconstruction status: fixed in develop (2027-01-02): all three layout position parsers use rect-center defaults (`centerX = rect->right / 2`, `centerY = rect->bottom / 2`) and initialize parsed token values/coordinates to 0 instead of reading uninitialized center locals; the original reference return contract is retained/restored (`return y` on the `yr:` branch and `return (int)xOut` on the fallback branch, including `ParseLayoutPosition` and `RansackLayoutPositions`, while STATUS keeps its defined return); tests: `group7_status` / `status_parse_rect_uses_rect_center_for_missing_tokens`; `group7_menu` / `menu_parse_layout_position_uses_rect_center_when_tokens_missing` (fallback returns `(int)&x`, `yr:20` returns `-80`); `group7_ransack` / `ransack_layout_positions_use_rect_center_when_tokens_missing` (same fallback/`yr:` expectations); STATUS (SP3), MENU (SP3), RANSACK (SD1_TC=rtm) rebuilt clean.


### 86. `CSStuff::DrawOfficers` scales an uninitialized `rowHeight` when `SStuff/dy_officer` is missing or malformed (`STATUS`, `0x1000D180`)

- Source: `sd1_source/STATUS/s_stuff.cpp:394-399` (`int rowHeight; sscanf(...,"%d",&rowHeight);` result ignored).
- Reference: `ref/rea/ida/STATUS/asm/1000D180.asm`: `0x1000d1c2..0x1000d1d8` pass `var_138` to `_sscanf`; `0x1000d1f8 fild [var_138]` with no prior store or result test; scaled into `rowHeightScaled` and used for row rects/offsets.
- Effect: garbage row spacing, layout/out-of-range list positions.
- Reconstruction status: fixed in develop (2027-01-02): `CSStuff::DrawOfficers` parses `dy_officer` through `ParseStatusIntOrDefault(..., 0)`, so missing/malformed values default deterministically to 0 instead of scaling an uninitialized `rowHeight`; tests: `group7_status` / `status_parse_int_or_default_handles_invalid_text` (valid, malformed, and NULL text); full officers UI layout verified by source review and STATUS build; STATUS (SP3) rebuilt clean.

### 87. `ProcessMessage` copies message-supplied lengths into fixed name buffers (`INTRODUCTION`, `INTRODUCTION_NEW`, `ZOMBI`, `ISLAND`, `DRUNKARD`, `MAN`, `0x10002170` / `0x10002210` / `0x10001930` / `0x10001750` / `0x100012F0` / `0x10001A80`)

- `INTRODUCTION` (`0x10002170`, `sd1_source/INTRODUCTION/a_intro.cpp:393`, `m_recordName[256]`):
  - Source: `sd1_source/INTRODUCTION/a_intro.cpp:393`; field `COMMON_H/introduction_types.h:91` `char m_recordName[256]`.
  - For `MSG_ENGINE_SET_DATA`, `memcpy(m_recordName, editMessage->text, editMessage->length)` uses the incoming length with no bound; can overwrite following object fields and over-read the message buffer.
  - Reference: `ref/rea/ida/INTRODUCTION/asm/10002170.asm` `0x10002204 mov ecx,[eax+10h]`; `0x10002207 lea esi,[eax+14h]`; `0x1000220c lea edi,[ebx+349A8h]`; `0x10002212 rep movsd`; `0x1000221c rep movsb`.
  - Effect: object corruption / potential crash on long message length.
- `INTRODUCTION_NEW` (`0x10002210`, `sd1_source/INTRODUCTION_NEW/a_intro.cpp:379-399`, `m_recordName[256]`):
  - Source `sd1_source/INTRODUCTION_NEW/a_intro.cpp:379-399`; `COMMON_H/introduction_types.h:91`.
  - `pData` null IS guarded at line 381 (`10002210.asm 0x10002217 test eax,eax; jnz`). In the type `MSG_ENGINE_SET_DATA` branch, `editMessage->length` (payload +0x10; `0x100022A4 mov ecx,[eax+10h]`) is copied by `memcpy(m_recordName, editMessage->text, editMessage->length)` from payload +0x14 into `m_recordName[256]` (object +0x349A8) with no clamp; `10002210.asm 0x100022A4..BC` runs `rep movsd/movsb` without comparing with 0x100, so length >255 overwrites `m_delta`, `m_lastFrameTick`, `m_shade` and following members.
- `ZOMBI` (`0x10001930`, `sd1_source/zombi/c_logic.cpp:155-170,209`, `m_modelFileName[0x3C]`/`m_soundName[0x50]`):
  - Source: `sd1_source/zombi/c_logic.cpp:155-170,209`; `memcpy(m_modelFileName,...,payloadLength)` line 159; `memcpy(m_soundName,...)` line 167; fields `zombi/ZOMBI.h:165` `m_modelFileName[0x3C]`, `:192` `m_soundName[0x50]`.
  - Reference: `ref/rea/ida/zombi/asm/10001930.asm` `0x100019b0 mov eax,[ebx-4]`; `0x100019b3 lea edi,[ebp+22E60h]`; `0x100019c9..0x100019da rep movsd/rep movsb`; second length `0x100019f8`, copy ends `0x10001a17` to `[ebp+23898h]`; no `cmp`/clamp. The `strlen(m_modelFileName)-7` comparison at `0x10001bfe..0x10001c0d` also reads before the buffer for names shorter than 7.
  - Effect: overflow into adjacent `m_points`/`m_actionsPath`/sound fields; OOB read for short names.
- `ISLAND` (`0x10001750`, `sd1_source/ISLAND/c_island.cpp:122-132`, `m_modelsID[MAX_PATH]`):
  - Source: `sd1_source/ISLAND/c_island.cpp:122-132` (`memcpy(m_modelsID,...)` line 127); field `ISLAND.h:116` `char m_modelsID[MAX_PATH]` (260 bytes).
  - Reference: `ref/rea/ida/ISLAND/asm/10001750.asm` `0x10001844 lea ebp,[ebx+270h]`; `0x1000184a mov ecx,41h; rep stosd`; `0x10001858 mov ecx,[edx-4]` (length); `0x10001861..0x1000186c rep movsd/rep movsb` with no clamp.
  - Effect: overwrites following ISLAND fields and can over-read the message buffer.
- `DRUNKARD` (`0x100012F0`, `sd1_source/drunkard/b_drunkard.cpp:69-78`, `m_modelName[0x50]`):
  - Source: `sd1_source/drunkard/b_drunkard.cpp:69-78` (`memcpy(m_modelName,...,nameLength)` line 74); field `drunkard.h:131` `m_modelName[0x50]`, followed by `m_modelPath`, `m_mode`, `m_prevChoice`, `m_animFile`.
  - Reference: `ref/rea/ida/drunkard/asm/100012F0.asm` `0x1000135f mov eax,[ebx]`; `0x10001369 lea edi,[ebp+23194h]`; `0x10001373 rep movsd`; `0x10001384 rep movsb`.
  - Effect: buffer overflow corrupting following object fields on long name.
- `MAN` (`0x10001A80`, `sd1_source/MAN/c_man.cpp:140-242`, `m_modelFileName[0x50]`/`m_soundName[0x50]` plus `sprintf`/pointer/model defects):
  - Source `sd1_source/MAN/c_man.cpp:140-242`, `MAN.h:179-180,196,215`.
  - `MSG_CHARACTER_CONFIGURE` reads `payloadLength = PeekWord(0)` and copies it into `m_modelFileName[0x50]` and `m_soundName[0x50]` without clamping or forced NUL (asm `10001A80.asm`: `0x10001B34..B57` `rep movsd/movsb` to `[ebx+22DF4h]`; `0x10001BA8..C06` for `m_soundName`), then `strcpy(m_soundFileName, m_soundName)`. `sprintf(m_actionsPath, "RESOURCE\\WORLDS\\%s", m_modelFileName)` writes into `m_actionsPath[0x34]` (overflows when the model name is longer than about 35 chars); `m_actionsPath[strlen(m_actionsPath)-4] = 0` (line 149; asm `0x10001B83..8B`) is always at index ≥12 because the prefix is 16 chars, but truncates the prefix for names shorter than 4; `_strcmpi(m_modelFileName + strlen(m_modelFileName) - 7, "_fk.cff")` (line 176; `0x10001C5B..`) points before the array when the copied string length is <7. Later lines 184, 200-207 dereference `m_model` unconditionally after the conditional creation block (`if (m_model)` at 162), causing null deref if `GetEntity` fails; line 192 also overwrites `m_modelFileName` with segment names (`m_modelFileName[4] = 0`).
- Reconstruction status: fixed in develop (2027-01-02): INTRODUCTION/INTRODUCTION_NEW `MSG_ENGINE_SET_DATA` record-name copies clamp to 255, respect the declared packet size when present and NUL-terminate; ISLAND `MSG_ENGINE_SET_DATA` model-ID copy is bounded and `LoadModels` builds its path with `_snprintf` into `m_modelsDir`; ZOMBI (#501) and MAN (#503) `MSG_CHARACTER_CONFIGURE` copies of `m_modelFileName`/`m_soundName` clamp to destination capacity minus one and NUL-terminate, build `m_actionsPath`/`m_soundFileName` with bounded copies and guard the `_fk.cff` suffix check with `strlen >= 7`; DRUNKARD (#505) `MSG_CHARACTER_CONFIGURE` clamps `m_modelName` to destination capacity minus one with NUL termination and builds `m_modelPath` with bounded `_snprintf`; tests: group9_intro_old, group9_intro_new (`group9_intro_process_message_clamps_record_name`), group9_island (`group9_island_process_message_clamps_models_id`), group4_test_drunkard.cpp (`drunkard_configure_missing_entity_and_group_cap`), module tests group4_test_man.cpp/group4_test_zombi.cpp (#503/#501); MAN/ZOMBI long Configure-copy clamps are source-verified (no dedicated long-payload Configure test); ISLAND, INTRODUCTION, INTRODUCTION_NEW, MAN, ZOMBI, DRUNKARD OK.

### 88. `LoadTextResource` allocates `2*size` bytes but expands every tab to four bytes (`INTRODUCTION`, `INTRODUCTION_NEW`, `0x10002310` / `0x10002390`)

- `INTRODUCTION` (`0x10002310`, `sd1_source/INTRODUCTION/a_intro.cpp:429-483`):
  - Source: `sd1_source/INTRODUCTION/a_intro.cpp:429-483`; `out = malloc(sizeof(word) * size)` at line 443 (`word` is 16-bit, so `2*size`); tab branch writes four `0x20` bytes at lines 459-467; final NUL at line 480.
  - Reference: `ref/rea/ida/INTRODUCTION/asm/10002310.asm`: `0x1000238c/0x1000238d` `malloc(size)`; `0x10002392 lea ecx,[esi+esi]`; `0x10002398 malloc(2*size)`; tab path `0x100023e5..0x100023f9`; CRLF `src[1]` reads at `0x100023c9/0x100023d7`; final `0x1000241c mov byte ptr [eax],0`.
  - Effect: heap overflow on texts whose tab share exceeds roughly one third (minus CRLF savings); `size==1` reads one byte past `raw`; `size==0` writes the NUL into a zero-size allocation.
- `INTRODUCTION_NEW` (`0x10002390`, `sd1_source/INTRODUCTION_NEW/a_intro.cpp:429-482`):
  - Source `sd1_source/INTRODUCTION_NEW/a_intro.cpp:429-482`.
  - `GetFileSize` → `size`; `raw = malloc(size)`, `out = malloc(sizeof(word) * size)` = `2 * size` (asm `10002390.asm`: `0x1000240C malloc(esi)`, `0x10002412 lea ecx,[esi+esi]`, `0x10002418 malloc`). Each `\t` expands to four `' '` bytes (`0x10002465 cmp dl,9`, `0x1000246A..79` four stores), so output can reach ~4× input and overflow `out` (worst-case tabs); `*dst = 0` can also land one past the allocation. The CR/LF lookahead `[ecx+1]` (`0x1000244E`, `0x10002457`) reads `raw[size]` when the last byte is CR/LF. `malloc`/`GetFileSize`/`ReadFile` results are unchecked; empty file writes `*dst = 0` into `malloc(0)`.
- Reconstruction status: fixed in develop (2027-01-02): `LoadTextResource` checks file size/alloc/read, allocates worst-case 4*size+1 output, guards CR/LF lookahead at last byte, and handles empty files without `malloc(0)` writes; tests: group9_intro_old, group9_intro_new (`group9_intro_load_text_resource_handles_tabs_and_empty`); INTRODUCTION, INTRODUCTION_NEW OK.

### 89. `INTRODUCTION::Init` ignores `LoadConfig` failure; later `m_textBox`/`m_recordName` uses are invalid (`INTRODUCTION`, `0x10001110` / `0x10001BA0`; same in `INTRODUCTION_NEW`, `0x10001120`)

- Source: `sd1_source/INTRODUCTION/a_intro.cpp:96-98` (`m_textBox=0; LoadConfig(-1);` result ignored), `206-207,250-252,419` (`m_textBox` derefs), `198` (`LoadRecord(m_recordName)`).
- `LoadConfig` returns 0 when `resource\worlds\INTRODUCTION.idf` cannot open or lacks `default_settings`; Init still returns 1. `m_textBox` remains NULL and is dereferenced in Execute/Realize/mouse-wheel; `m_recordName` has no init write and reaches `LoadRecord` if no record-name message arrived. If `CreateTextPanel` returns NULL, LoadConfig crashes immediately at line 319 instead of returning 0.
- Reference: `ref/rea/ida/INTRODUCTION/asm/10001110.asm` `0x100014a7 call sub_10001BA0`, followed by `0x100014ac` with no test; `LoadConfig` early returns at `0x10001c49/0x10001c80`; `m_textBox` (+3391C) loaded at `0x10001901` (Execute), `0x10001afd/0x10001b54` (Realize), `0x10002263` (mouse wheel); `m_recordName` (+349A8) loaded at `0x100018c5`.
- `INTRODUCTION_NEW` counterpart (`0x10001120`): `sd1_source/INTRODUCTION_NEW/a_intro.cpp:99` calls `LoadConfig(-1);` without checking the result; `ref/rea/ida/INTRODUCTION_NEW/asm/10001120.asm` `0x100014b7 call sub_10001C90` is not followed by a test, so a failed load leaves the same invalid `m_textBox`/`m_recordName` uses.
- Effect: NULL dereference on missing/malformed IDF; uninitialized record name passed to IDF lookup on normal fade path.
- Reconstruction status: fixed in develop (2027-01-02): `Init` fails when `LoadConfig` fails, `LoadConfig` rejects null text panel, `m_recordName`/`m_textBox` are initialized and guarded in Execute/Realize/mouse-wheel; tests: group9_intro_old, group9_intro_new (`group9_intro_init_and_destructor_survive_missing_services`); INTRODUCTION, INTRODUCTION_NEW OK.

### 90. `LoadSounds`/`LoadSnd` dereference a NULL `FILE*` and use unbounded `%s` `fscanf` (`ZOMBI`, `MAN`, `0x10004E40` / `0x10004980`)

- `ZOMBI` (`0x10004E40`, `sd1_source/zombi/d_ai.cpp:1032-1052`):
  - Source: `sd1_source/zombi/d_ai.cpp:1032-1052` (`FILE *soundFile=fopen(...)`; 12 `fscanf(soundFile,"%s",m_sndNames[i])` calls); buffer `ZOMBI.h:194` `m_sndNames[12][0x50]`.
  - Reference: `ref/rea/ida/zombi/asm/10004E40.asm` `0x10004ec0 call sub_1000522F` (fopen), `0x10004ec5 mov esi,eax`, then immediate `0x10004ed3 push esi; 0x10004ed4 call sub_100051F9` (fscanf) with no `test esi,esi`; PE `.data` `0x1000D448` is `%s\0`.
  - Effect: access violation when the `.snd` file is missing; unbounded `%s` overwrites adjacent `m_sndNames` rows on long tokens.
- `MAN` (`0x10004980`, `sd1_source/MAN/d_logic.cpp:788-808`):
  - Source `sd1_source/MAN/d_logic.cpp:788-808`; `MAN.h:211-212`.
  - `char fileName[80]` is built by `strcpy("RESOURCE\\WORLDS\\locations\\snd\\")` + `strcat(name)` + `strcat(".snd")` without bounds checks; `FILE *soundFile = fopen(fileName, "r")` is not checked; twelve `fscanf(soundFile, "%s", m_sndNames[i])` calls read into `m_sndNames[12][0x50]` with no width and crash on `fopen` failure/overflow on long tokens. Reference asm `10004980.asm`: path assembly up to `0x100049FB`, `0x10004A00 call _fopen`, `0x10004A05 mov esi,eax`, `0x10004A07..14 push/mov/call _fscanf` with no `test esi,esi`, then further `fscanf` calls through `0x10004AE0`.
- Reconstruction status: fixed in develop (2027-01-02): Build sound paths with bounded _snprintf, check fopen for NULL, and read tokens with width-limited fscanf formats derived from the sound-name capacity; tests: group4_test_man.cpp man_load_snd_handles_missing_file_and_long_tokens; group4_test_zombi.cpp zombi_load_sounds_handles_missing_file_and_long_tokens; MAN and zombi OK (build.ps1 -Target MAN/zombi).

### 91. `ZOMBI::Init` leaves `m_avoidDirection` uninitialized; `UpdateAI` branches on it (`zombi`, `0x100016F0` / `0x10002FA0`)

- Source: `sd1_source/zombi/c_logic.cpp:17-101` never writes `m_avoidDirection`; `d_ai.cpp:474` reads it (`int avoidDirection = (int)m_avoidDirection;`); field `ZOMBI.h:199`.
- Reference: `ref/rea/ida/zombi/asm/100016F0.asm` writes `+23D00`, `+23CFC`, `+23D04` but no `+23D08`; `10002FA0.asm:0x100031a0 mov eax,[esi+23D08h]`, branches at `0x100031c7/0x10003206/0x10003228` write it.
- Effect: first AI manoeuvre may choose a wrong/absent direction from garbage state.
- Reconstruction status: fixed in develop (2027-01-02): Initialize m_avoidDirection to 0 in ZOMBI constructor and Init before UpdateAI branches on it; tests: group4_test_zombi.cpp zombi_constructor_and_init_initialize_state; zombi OK (build.ps1 -Target zombi).

### 92. `ZOMBI::UpdateAI` passes `(x,x,x)` as the `nSpeech` sound position (`zombi`, `0x10002FA0`)

- Source: `sd1_source/zombi/d_ai.cpp:460-466` (`speechX/Y/Z` all use `m_value[0]`).
- Reference: `ref/rea/ida/zombi/asm/10002FA0.asm` `0x10003149`, `0x10003153`, `0x10003167` each load `[esi+140h]` and store to `var_C/var_8/var_4`; `0x10003175` pushes `"nSpeech"` and `0x1000317a` calls sound service.
- Effect: 3-D speech audio is positioned at `(x,x,x)` instead of `(x,y,z)`.
- Reconstruction status: fixed in develop (2027-01-02): Use m_value[1] and m_value[2] for speech Y/Z instead of duplicating m_value[0]; tests: group4_test_zombi.cpp zombi_update_ai_uses_y_z_speech_position_and_handles_zero_id; zombi OK (build.ps1 -Target zombi).

### 93. `ProcessMessage` dereferences the created entity after its NULL-checked block (`ZOMBI`, `DRUNKARD`, `0x10001930` / `0x100012F0`)

- `ZOMBI` (`0x10001930`, `sd1_source/zombi/c_logic.cpp:194-245`, `m_model`):
  - Source: `sd1_source/zombi/c_logic.cpp:194-245` (`m_model=GetEntity(...)` 194; `if (m_model)` 195; `m_model->m_handle` at 216; `m_model->m_pos` at 239/283).
  - Reference: `ref/rea/ida/zombi/asm/10001930.asm` `0x10001b59 call GetEntity`, result stored to `+2247C` at `0x10001b61`, `0x10001b67 jz 0x10001BF8`; the null path reaches `0x10001c5e mov edx,[ebp+2247Ch]`, `0x10001c6a mov edx,[edx+10h]` and calls `GetFrameCount` without testing `edx`; later `0x10001d6d`/`0x10001ee6` also use `+2247C`.
  - Effect: access violation when model creation/lookup fails.
- `DRUNKARD` (`0x100012F0`, `sd1_source/drunkard/b_drunkard.cpp:81-97,129-139`, `m_target`):
  - Source: `sd1_source/drunkard/b_drunkard.cpp:81-97,129-139` (`m_target=GetEntity(...)` 81; `if (m_target)` 83; `m_target->m_handle` 97; `m_target->m_pos` 129-139).
  - Reference: `ref/rea/ida/drunkard/asm/100012F0.asm` `0x100013c9 call GetEntity`; `0x100013d1 mov [ebp+22460h],eax`; `0x100013d7 jz 0x1000146D`; `0x1000146d mov eax,[ebp+22460h]`; `0x10001479 mov eax,[eax+10h]` unconditionally.
  - Effect: access violation if model entity creation/lookup fails.
- Reconstruction status: fixed in develop (2027-01-02): Guard ZOMBI START_TALK/REFRESH m_model dereferences and DRUNKARD m_target use after failed entity lookup; tests: group4_test_zombi.cpp zombi_null_entity_checks_are_safe; group4_test_drunkard.cpp drunkard_configure_missing_entity_and_group_cap; zombi and drunkard OK (build.ps1 -Target zombi/drunkard).

### 94. Missing NULL checks after `GetEntity` in ZOMBI AI paths (`zombi`, `0x10001930` / `0x100022E0` / `0x10002480` / `0x10002620` / `0x100032E0` / `0x10003F10`)

- Source: `sd1_source/zombi/c_logic.cpp:124-125`; `d_ai.cpp:71-72,112-113,147-148,599-600,869-870`.
- Reference: no `test`/`jz` between GetEntity and first dereference in `10001930.asm` (`0x10002071` call / `0x10002077` read), `100022E0.asm` (`0x10002327/0x10002335`), `10002480.asm` (`0x100024c7/0x100024d5`), `10002620.asm` (`0x1000263d/0x10002643`), `100032E0.asm` (`0x100035a1/0x100035ad`), `10003F10.asm` (`0x10003fac/0x10003fb2`).
- Effect: null dereference when a referenced entity does not exist/was deleted; `Execute` target id comes from the START_TALK payload, while scan paths rely on live enumeration.
- The same unchecked `GetEntity` dereference during live entity enumeration occurs in `land_sector` `LAND_SECTOR::Execute`; see #521.
- Reconstruction status: fixed in develop (2027-01-02): Add NULL checks after GetEntity in ZOMBI alert, ScanZombies, ScanMen, IsFacing, tracking, Realize land-sector lookup, and LAND_SECTOR Execute scan loop; tests: group4_test_zombi.cpp zombi_null_entity_checks_are_safe; group4_test_land_sector.cpp land_sector_execute_skips_missing_location_and_scan_model; zombi and land_sector OK (build.ps1 -Target zombi/land_sector).

### 95. `VIDEO_AVI::Frame` case 4 advances the 24-bpp destination by 4 bytes per pixel and overflows the frame buffer (`VideoCamera`, `0x10003C30` / `0x10003970`)

- Source: `sd1_source/VideoCamera/d_avi.cpp:47-60,106-107,242-272`. `Open` always sets `biBitCount=24`, `stride=align4(3*w)`, `biSizeImage=stride*h`, and allocates `stride*h + sizeof(BIH)`. `Frame(...,format=4)` (called with `m_bytesPerPixel=4` for 32-bpp display) writes 3 bytes per pixel but does `add esi,3` (source 32-bpp needs 4) and `add edi,4` (24-bpp destination needs 3).
- Reference: `ref/rea/ida/VideoCamera/asm/10003C30.asm` case 4 `0x10003dd0 mov [edi+2],ah`; `0x10003dd3 add esi,3`; `0x10003dd6 add edi,4`; `10003970.asm` `0x10003a4f word [ebp+52h]=18h`, stride `0x10003a0d..0x10003a13`, size `0x10003a32..0x10003a35`, `GlobalAlloc(size+0x28)` `0x10003b78..0x10003b7e`, lock `0x10003b88`.
- Effect: writes past the allocated block by `4w - stride - 41 ≈ w - 41` bytes (about 599 B at 640×480, 759 B at 800×600), corrupting the heap; rows also overlap inside the buffer (each spans ~4w bytes at ~3w stride), and source pixels are misread because `esi` advances by 3.
- Reconstruction status: fixed in develop (2027-01-02): format 4 reads 4-byte 32-bpp source pixels and writes 3-byte 24-bpp destination pixels with the row stride; behavior covered by `test/behavior/test_avi_frame.cpp`.

### 96. `VideoCamera::Execute` copies an uninitialized `CVECTOR point` to `desiredPos` when no collision triangle matches (`VideoCamera`, `0x10001470`)

- Source: `sd1_source/VideoCamera/b_camera.cpp:261-331` (`CVECTOR point;` line 261; assigned only in the hit branch; `desiredPos=point` line 331).
- Reference: `ref/rea/ida/VideoCamera/asm/10001470.asm` hit-only writes `0x10001b68/0x10001b7a/0x10001b89` to `var_28/var_24/var_20`; unconditional reads `0x10001bd4/0x10001bd7/0x10001bda` and copy to `desiredPos` at `0x10001bdd/0x10001be3`. `CVECTOR` default ctor is empty (`COMMON_H/cvector.h`).
- Effect: camera teleports to stack garbage and subsequent collision/transform uses invalid coordinates when no triangle is hit.
- Reconstruction status: fixed in develop (2027-01-02): `hitFound` tracks whether a collision triangle produced `point`; `desiredPos` is updated only when a hit was found (`VideoCamera::Execute`), with null checks for `GetTrack`/`GetEntity` results from #401; `VideoCamera` rebuilt clean.

### 97. `VideoCamera::ProcessMessage` dereferences `GetEntity` results before NULL checks in the `T` and `Q` key handlers (`VideoCamera`, `0x100023B0`)

- Source: `sd1_source/VideoCamera/b_camera.cpp:536-565` (Q: `oldObj` fetched at 545 and `oldObj->m_matrix` dereferenced at 556-561 with no null check), `600-618` (T: `entity->m_owner` at 607 before `if (entity && owner)` at 608).
- Reference: `ref/rea/ida/VideoCamera/asm/100023B0.asm` T `0x10002921 call GetEntity`; `0x10002927 mov ecx,[eax+50h]`; `0x1000292a test eax,eax`. Q oldObj `0x100025bf call GetEntity`; newObj `0x10002615` tested at `0x1000261d`; oldObj matrix derefs at `0x1000267f/0x100026cf/0x10002703` with no test.
- Effect: access violation in T when no valid ship/owner exists; in Q when the previously attached entity is missing.
- Reconstruction status: fixed in develop (2027-01-02): null-check GetEntity results in Q detach path (fallback to saved camera position) and T ship cycle before reading m_owner; tests: group3_videocamera (key_handlers_check_entity_results); build.ps1 -Target VideoCamera: OK.

### 98. `VIDEO_HUD` destructor deletes an uninitialized `HFONT` after an early `VideoCamera::Init` failure (`VideoCamera`, `0x10001190` / `0x10003750` / `0x100037A0`)

- Source: `sd1_source/VideoCamera/c_font.cpp:4-14` (ctor leaves `m_font` uninitialized, dtor calls `DeleteObject(m_font)`); `b_camera.cpp:106-179` (Init early returns at 110/114/118 before `m_hud.InitFont` at 177); field `VideoCamera.h:35`.
- Reference: `ref/rea/ida/VideoCamera/asm/10003750.asm` writes vptr/+8/+2C/+6C only; `100037A0.asm:0x100037a0 mov eax,[ecx+4]` then `DeleteObject`; `10001410.asm` dtor calls `m_api->vtable[+0F8h]` at `0x10001429` before HUD dtor `0x10001435`; `10001190.asm` early exits before InitFont.
- Effect: deleting a partially initialized VideoCamera passes a garbage HFONT to `DeleteObject`; with `Init(nullptr)`, `~VideoCamera` dereferences null `m_api` first.
- Reconstruction status: fixed in develop (2027-01-02): initialized VIDEO_HUD::m_font and other fields, added VideoCamera constructor pointer initialization and guarded destructor SetWatcher against null API/HUD DeleteObject null handle; tests: group3_videocamera (init_checks_and_green_mask, failsafe destructor path); build.ps1 -Target VideoCamera: OK.

### 99. `VIDEO_AVI::Open` leaks `m_hMem` when `GlobalLock` fails (`VideoCamera`, `0x10003970`)

- Source: `sd1_source/VideoCamera/d_avi.cpp:24-35,106-115`: after `GlobalAlloc`, `GlobalLock` failure releases streams/file and returns 0 without `GlobalFree(m_hMem)`; `m_open` remains 0 so later `Close()` frees nothing.
- Reference: `ref/rea/ida/VideoCamera/asm/10003970.asm` `0x10003b7e call GlobalAlloc`, handle at `[ebp+70h]` `0x10003b85`, `0x10003b88 call GlobalLock`; null branch `0x10003b95..0x10003bc3` releases `AVIStream`/`AVIFile` only; `10003BE0.asm` `Close` frees `m_hMem` only when `m_open` (+34h) is set.
- Effect: GMEM block leak on rare lock failure.
- Reconstruction status: fixed in develop (2027-01-02): released m_hMem with GlobalFree when GlobalLock fails in VIDEO_AVI::Open; tests: group3_videocamera (avi_open_frees_memory_on_lock_failure using import hooks); build.ps1 -Target VideoCamera: OK.

### 100. `ISLAND::LoadModels` trusts the `.def` parent index and can read out of bounds or loop forever (`ISLAND`, `0x100019E0`)

- Source: `sd1_source/ISLAND/c_island.cpp:289-304` (`int parent=(int)records[i].parent; int parentDepth=m_models[parent].depth;` without bounds check; `while (resolved < m_modelCount)` has no failure counter).
- Reference: `ref/rea/ida/ISLAND/asm/100019E0.asm` `0x10001ba7 cmp [edx],-1`; `0x10001bac mov eax,[ecx]`; `0x10001bae lea eax,[eax+eax*4]`; `0x10001bb1 mov eax,[edi+eax*4+8]`; loop `0x10001bd5 jl 0x10001b8e`.
- Effect: corrupt/foreign `.def` with `parent >= count` reads past `m_models`; a cycle/self-parent leaves `depth == -1` and hangs loading.
- Reconstruction status: fixed in develop (2027-01-02): Validate parent indices against m_modelCount, resolve terminated roots, and break no-progress cycles; guard linking parent index range; tests: group4_test_island.cpp island_load_models_validates_parents_and_cycle; ISLAND OK (build.ps1 -Target ISLAND).

### 101. `ISLAND::LoadModels` leaks `hFile` on allocation/read failures (`ISLAND`, `0x100019E0`)

- Source: `sd1_source/ISLAND/c_island.cpp:269-280`: `m_models` malloc failure (269-271), `records` malloc failure (273-275) and short read (278-279) return 0 before `CloseHandle(hFile)` at 280; also initial `ReadFile` for `m_modelCount` at 264 ignores its result.
- Reference: `ref/rea/ida/ISLAND/asm/100019E0.asm` `0x10001ad5..0x10001add` returns without close; `0x10001b00..0x10001b0c` returns without close; `0x10001b33..0x10001b43` returns without close; only `0x10001b44..0x10001b45` calls `CloseHandle`.
- Effect: handle leak on repeated/truncated `.def` loads; stale `m_modelCount` on failed header read.
- Reconstruction status: fixed in develop (2027-01-02): Check header/record ReadFile results, reset m_modelCount on failed header, and close handles/free partial allocations on all early failure paths; tests: group4_test_island.cpp island_load_models_closes_handle_on_failures; ISLAND OK (build.ps1 -Target ISLAND).

### 102. `AlphaBlender::SortEntries` reads `m_entries[m_count]` before checking the empty right run (`AlphaBlender`, `0x10002A70` / `0x100028F0`)

- Source: `sd1_source/AlphaBlender/d_render.cpp:143-215,226` (`pRight=&manager->m_entries[rightPos]` line 153; `if (pLeft->m_key > pRight->m_key)` line 159; call `SortEntries(this,0,m_count,0)` line 226).
- Reference: `ref/rea/ida/AlphaBlender/asm/100028F0.asm` `0x1000291e push 0` (right=0), `0x10002920 push eax`, `0x10002921 push 0`, `0x10002923 push ebx`, `0x10002924 call sub_10002A70`; `10002A70.asm` `0x10002ac1 lea edx,[ebx+esi]`; `0x10002ac6 lea ebx,[eax+ebx*8]`; `0x10002ad4 fld [ebx]`; `0x10002ad6 fcomp [edx]` before `0x10002adf test esi`/`0x10002b06 test ebp`.
- Effect: when `m_count == m_capacity` (after every 128th `AddRecord`), the 8-byte `ALPHABLENDER_DRAW_ITEM` at `m_entries[m_count]` is read past the heap block; otherwise an inactive zeroed slot is read.
- Reconstruction status: fixed in develop (2027-01-02): restructured merge to copy remaining left/right runs before comparing keys, avoiding m_entries[m_count] read when right run is empty; tests: group3_alphablender (sort_at_chunk_boundary); build.ps1 -Target AlphaBlender: OK.

### 103. `ALPHABLENDER_ITEM::ComputeBounds` dereferences `m_records[0]` before checking `m_count` (`AlphaBlender`, `0x10002130`)

- Source: `sd1_source/AlphaBlender/c_item.cpp:192-199` (first six lines read `m_records[0].m_origin[0]`; count checked only by loop condition).
- Reference: `ref/rea/ida/AlphaBlender/asm/10002130.asm` `0x10002133 mov eax,[ecx+0Ch]`; `0x10002137 mov esi,[ecx+8]`; `0x1000213a mov edx,[eax+84h]`; `0x10002140 fld [eax+8Ch]` before `0x10002162 test esi,esi`.
- Effect: NULL/out-of-bounds dereference if called on an empty item (`m_records==0` after ctor/Clear); latent because current SHIP caller checks `GetCount()` first.
- Reconstruction status: fixed in develop (2027-01-02): initialized bounds fields in constructor and made ComputeBounds handle empty/missing record arrays safely; tests: group3_alphablender (empty_compute_bounds_is_safe); build.ps1 -Target AlphaBlender: OK.

### 104. AlphaBlender `realloc` calls drop the old pointer and dereference NULL on allocation failure (`AlphaBlender`, `0x10002420` / `0x100028F0` / `0x100019D0` / `0x10001BB0` / `0x100012D0`)

- Source: `sd1_source/AlphaBlender/d_render.cpp:72,223,231,240`; `c_item.cpp:35,92`; `sd1_source/AlphaBlender/b_alphablender.cpp:83,89` (`MSG_ALPHABLENDER_FIND_ITEM` path in `ProcessMessage`); `sd1_source/AlphaBlender/AlphaBlender.h:135-147` (inline `EnsureItemCapacity`, reallocs at `:140,145`). All assign `realloc` directly without a temporary/NULL test; capacity/count may be updated before failure, and subsequent writes use NULL (`m_items[m_itemCount] = item` at `b_alphablender.cpp:166`).
- Reference: `ref/rea/ida/AlphaBlender/asm/10002420.asm` `0x10002440 call _realloc`; `100028F0.asm` `0x1000290c/0x10002942/0x100029b9`; `100019D0.asm` `0x100019f2`; `10001BB0.asm` `0x10001c90`; `100012D0.asm` `0x10001397`, `0x100013ca`, `0x100014a0`, `0x100014d3`; none tests `eax` before storing/using (in `100012D0.asm` `call _realloc; add esp,8; mov [esi+160h],eax` with no `test eax,eax`).
- Effect: OOM leaks old buffers and crashes on immediate NULL writes.
- Reconstruction status: fixed in develop (2027-01-02): all realloc sites use temporary pointers and preserve old buffers/capacity on failure; message creation and record adding/rendering paths abort cleanly on allocation failure; tests: group3_alphablender (realloc_failures_preserve_state, add_segment_realloc_failure_preserves_state, capacity_growth_does_not_underflow); build.ps1 -Target AlphaBlender: OK.

### 105. `DRUNKARD::ProcessMessage` overflows the five-entry btl/mug group arrays on models with more than five matching groups (`drunkard`, `0x100012F0`)

- Source: `sd1_source/drunkard/b_drunkard.cpp:98-119` (`m_btl1[m_btl1Count++]=...` 113, btl2 115, mug1 117, mug2 119); arrays `drunkard.h:96-103` are `[5]`.
- Reference: `ref/rea/ida/drunkard/asm/100012F0.asm` `0x100014fa/0x10001500/0x1000150d` (btl1), `0x1000152c/0x10001538` (btl2), `0x1000155e/0x1000156a` (mug1), `0x10001590/0x1000159c` (mug2), no compare with 5.
- Effect: out-of-bounds object writes for models with >5 tagged groups.
- Reconstruction status: fixed in develop (2027-01-02): Bound btl1/btl2/mug1/mug2 group writes to DRUNKARD_ANIMATION_GROUP_CAPACITY; tests: group4_test_drunkard.cpp drunkard_configure_missing_entity_and_group_cap; drunkard OK (build.ps1 -Target drunkard).

### 106. `LoadWeatherIni` reads `weather.ini` into fixed buffers without bounds checks and trusts the period index (`CinemaSun`, `SUN`, `0x100019F0` / `0x10001FC0` / `0x10003300`)

- `CinemaSun` buffer overflow/underflow (`0x100019F0`, `sd1_source/CinemaSun/CINEMASUN.cpp:275,326-340,369-397`):
  - Source: `sd1_source/CinemaSun/CINEMASUN.cpp:275,326-340,369-397`: `headerBuffer[32]` filled byte-wise; `headerBuffer[headerIndex-1]=0` (340); `tokenBuffer[256]` key/value reads; `tokenBuffer[lineIndex-2]=0` (395).
  - Reference: `ref/rea/ida/CinemaSun/asm/100019F0.asm` header loop `0x100022aa..0x100022f9`, write `0x100022ff`; value loop `0x10002402..0x10002443`, NUL write `0x1000247d`; no 32/256 bound or empty-line guard.
  - Effect: stack overflow on long lines/tokens; `headerBuffer[-1]` on empty first line; `tokenBuffer[-1]` on empty value; malformed/custom `weather.ini` can corrupt stack. Stock `RESOURCE\weather.ini` (590 lines, max line 30, periods 0..18, 0 tabs) stays within bounds.
- `CinemaSun` period index (`0x100019F0`, `sd1_source/CinemaSun/CINEMASUN.cpp:402-510`, `m_presets[25]`):
  - Source: `sd1_source/CinemaSun/CINEMASUN.cpp:402-510` (`periodIndex=(int)strtoul(...)` 402; indexed `m_presets[periodIndex]` writes 405-500; `m_count=periodIndex+1` 510); fields `CINEMASUN.h:41,43`.
  - Reference: `ref/rea/ida/CinemaSun/asm/100019F0.asm` case 0 `0x100024a4..0x100024bd` parses into `ebp`; array accesses e.g. case 1 `0x100024c2..0x100024e4` compute from `ebp` without `cmp ebp,19h`; final `0x10002af3..0x10002af9` `inc ebp`/store `m_count` (`+7338h`).
  - Effect: out-of-bounds object writes and `m_count>25`; later ProcessMessage/Apply read outside `m_presets`. Stock periods 0..18 are safe.
- `SUN` buffers, period index and missing-file `m_presets[-1]` (`0x10001FC0`, `sd1_source/SUN/SUN.cpp:347-596,661,714`, `m_presets[64]`):
  - Source `sd1_source/SUN/SUN.cpp:347-596,661,714`; `SUN.h:50-56`.
  - First line is read char-by-char into `char indexBuffer[31]` with no bound; a line longer than 30 characters before `\n` overflows the stack (and an empty first line reaches `indexBuffer[keyIndex-1]` = `indexBuffer[-1] = 0` at line 416). Key tokens are read into `char inputBuffer[256]` with `inputBuffer[keyLength++]` and no `<256` check. `case 0` sets `periodIndex = strtoul(inputBuffer, ...)` from file data and subsequent cases index `m_presets[periodIndex]` without validating `0 <= periodIndex < 64`. If `CreateFileA("RESOURCE\\weather.ini")` fails, function returns before `m_count = periodIndex + 1` (line 594), leaving `m_count == 0`; `ProcessMessage` then evaluates `m_presets[m_count - 1]` at lines 661/714 (negative array index inside SUN object). Reference asm `10001FC0.asm` (`0x10002894..C9` unbounded first-line loop; `0x1000291C..44` unbounded key loop; `strtoul`/`m_presets` addressing without 0..63 compare; `0x10002874 jz loc_10003160` early return; `0x10003154` `m_count=periodIndex+1`) and `10003300.asm 0x100033D7..33EE`.
- `CinemaSun` missing/unopenable `weather.ini`: `sd1_source/CinemaSun/CINEMASUN.cpp:41-55,270-511` leaves `m_count` (`+0x7338`) uninitialized when `CreateFileA` fails; reference `ref/rea/ida/CinemaSun/asm/10001070.asm` (`Init` never stores `+7338h`) and `100019F0.asm` lines 424-428 (`CreateFileA` failure `jz loc_10002B05`; the only `mov [ebx+7338h], ebp` is at `0x10002af9`); later `ProcessMessage` reads `m_count - 1`/`m_presets[index]`. Separate entry #439.
- Reconstruction status: fixed in develop (2027-01-02): Bound first-line/header buffers, key and value token buffers, empty-value NUL handling, texture name appends; validate period/preset indices before indexing presets; clamp `m_count`; stopped unknown/indented lines from looping forever and handled missing weather.ini safely. Also guarded zero sun-direction length in SUN::Realize; tests: group5_test_sun.cpp (`sun_load_weather_bounds_and_unknown_lines`), group5_test_cinemasun.cpp (`cinemasun_load_weather_bounds_and_unknown_lines`); SUN exit=0, CinemaSun exit=0.

### 107. `CINEMASUN::Init` dereferences `api` and an unchecked `GetService` result (`CinemaSun`, `0x10001070`)

- Source: `sd1_source/CinemaSun/CINEMASUN.cpp:41-56` (`m_api` 45; `m_renderer` 46; returns 1 without tests).
- Reference: `ref/rea/ida/CinemaSun/asm/10001070.asm` `0x10001080 mov edi,[ecx]` (api deref, no test); `0x10001092 call [edi+0C8h]`; `0x1000109f call [edi+0ECh]`; `0x100010ac mov [esi+8Ch],eax` (no NULL test); returns 1 at `0x100010f2`.
- Effect: api NULL access violation at Init; NULL renderer stored and later dereferenced in Realize/Apply.
- Reconstruction status: fixed in develop (2027-01-02): Check `api` and `GetService(...,2)` renderer for null before use; return 0 on failure; tests: group5_test_cinemasun.cpp (`cinemasun_init_checks_api_and_service`); CinemaSun exit=0.

### 108. `FISH::Execute` permanently disables fish spawning when the one-shot timer expires without a successful random/island check (`Fish`, `0x10001520`)

- Source: `sd1_source/Fish/b_fish.cpp:15,64-86` (timer initialized 20; decremented; spawn attempted only when `m_spawnTimer==0 && (rand()&7)==0 && FindEntityByName("island",0)<0` and coordinator/sea checks; `if (!m_schoolActive) return 0`).
- Reference: `ref/rea/ida/Fish/asm/10001520.asm` `0x10001527 mov eax,[esi+94h]`; `0x1000152f jz 0x10001605`; `0x10001544 call _rand`; `0x10001549 test al,7`; `0x1000154b jnz 0x100015FB`; `0x10001605` only checks schoolActive and returns 0.
- Effect: in ~7/8 runs (or when an island is present/coordinator condition fails at that exact tick), `m_spawnTimer` stays 0 forever and no fish school ever spawns.
- Reconstruction status: fixed in develop (2027-01-02): Re-arms `m_spawnTimer` after a failed spawn tick instead of leaving it permanently zero; successful spawn keeps timer at zero and starts normal movement; tests: test_group1_fish.cpp (`fish_spawn_timer_rearms_after_failed_attempt`); Fish build.ps1 OK; group1_fish 4 tests / 15 checks / 0 failures.

### 109. `FISH::Init` ORs bit 0 into an uninitialized `m_flags` field (`Fish`, `0x100013F0`)

- Source: `sd1_source/Fish/b_fish.cpp:13-42` (ctor doesn't initialize `m_flags`; `m_flags |= 1` line 39).
- Reference: `ref/rea/ida/Fish/asm/10001270.asm` CreateEntity+ctor writes no `+0Ch`; `100013F0.asm` `0x10001435 mov edi,[esi+0Ch]`; `0x10001438 or edi,1`; `0x10001444 mov [esi+0Ch],edi`.
- Effect: random high flag bits inherited from heap memory; entity category/behaviour may be wrong.
- Reconstruction status: fixed in develop (2027-01-02): `FISH` constructor initializes `m_flags` to zero before `Init` sets bit 0; tests: test_group1_fish.cpp (`fish_init_initializes_flags_before_setting_bit`); Fish build.ps1 OK; group1_fish 4 tests / 15 checks / 0 failures.

### 110. `WS_VMENU` leaves `m_current`, `m_flags` and `m_lastWidth` uninitialized (`WS_VMENU`, `0x10001050` / `0x100010E0`)

- Source: `sd1_source/WS_VMENU/WS_VMENU.cpp:10-71,110,312-318,332,343-352`; fields `WS_VMENU.h:33,40,42`.
- Reference: `ref/rea/ida/WS_VMENU/asm/10001050.asm` writes only vptr, `m_count` (+154h)=0, `m_handle` (+1594h)=0; `100010E0.asm` (`Init`) writes +0Ch, +150h, +154h, +157Ch, +1580h etc. but never `m_current` (+158h), `m_flags` (+1584h), `m_lastWidth` (+158Ch).
- Same `m_flags` defect in `WS_VCHECK` (`+0x15C4`; `sd1_source/WS_VCHECK/WS_VCHECK.cpp:298,306,310,317`), `WS_VRADIO` (`+0x1584`; `sd1_source/WS_VRADIO/WS_VRADIO.cpp:270,278,282,289`) and `WS_LIST` (`+0x28254`; `sd1_source/WS_LIST/WS_LIST.cpp:668,681`): none is written by the constructor/`Init` and they are read in `SET_STRING`/`SET_RECT` before the first `SET_FLAGS`. Reference: `ref/rea/ida/WS_VCHECK/asm/10001050.asm`/`100010F0.asm` with no store, reads in `100014D0.asm` `0x10001871`/`0x100018ba`/`0x1000192c`; `ref/rea/ida/WS_VRADIO/asm/100014D0.asm`; `ref/rea/ida/WS_LIST/asm/100018A0.asm` `0x10001b71`/`0x10001c32`.
- Effect: SET_STRING/DrawList read garbage current/hover/flags/width before first SET_FLAGS/CLEAR/mouse message; width auto-resize can be suppressed or corrupted; the same garbage-flag reads occur in WS_VCHECK/WS_VRADIO/WS_LIST.
- Reconstruction status: fixed in develop (2027-01-02): added constructors and Init resets initializing m_current/m_flags/m_lastWidth for VMENU/VCHECK/VRADIO/LIST before any message; tests: group3_ws_vmenu, group3_ws_vcheck, group3_ws_vradio, group3_ws_list (fields and width-resize tests); build.ps1 targets WS_VMENU, WS_VCHECK, WS_VRADIO, WS_LIST: OK.

### 111. Widgets accept negative message lengths before `memcpy` due to signed upper-bound-only clamps (`WS_VMENU`, `WS_EDITSTRING`, `WS_BACKGROUND`, `WSPOPUP`, `WS_LIST`, ...)

- `WS_EDITSTRING` `SET_TEXT` (`0x100016D0`, `sd1_source/WS_EDITSTRING/WS_EDITSTRING.cpp:220-232`):
  - Source: `sd1_source/WS_EDITSTRING/WS_EDITSTRING.cpp:220-232`.
  - Evidence: `100016D0.asm` 0x10001878 `cmp edx,104h` / `jl`; if >=0x104 sets `edx=0x103`; no `test edx`/lower bound; 0x1000189b `rep movsd`/`movsb` with `edx` into stack `eventText[0x104]`.
  - Effect: negative `length` becomes huge unsigned `memcpy` size → stack overflow/read past message; normal stock messages positive.
- `WS_VMENU` (`0x10001450`, `sd1_source/WS_VMENU/WS_VMENU.cpp:251-264,270-334`):
  - Source: `sd1_source/WS_VMENU/WS_VMENU.cpp:251-264,270-334` (`long length=(long)cursor.PeekWord();` 253/275; upper-bound clamp only; `memcpy(text,...)` 260 / `memcpy(&m_data[m_count],...)` 283).
  - Reference: `ref/rea/ida/WS_VMENU/asm/10001450.asm` case 0x388 `0x100015cb..0x100015d6` (`cmp edx,104h; jl` signed, no `<0` check, then `rep movsd/movsb` with `ecx=edx`); case 0x38B `0x1000165c..0x10001687` same with `cmp ebp,40h; jl`.
  - Effect: a length with bit 31 set becomes negative, bypasses the clamp, and `memcpy` receives a huge size → stack/object overwrite or AV.
- `WS_BACKGROUND` `SET_TEXT` (`0x100016F0`, `sd1_source/WS_BACKGROUND/WS_BACKGROUND.cpp:272-285`):
  - Source: `sd1_source/WS_BACKGROUND/WS_BACKGROUND.cpp:272-285`: `length` is a 32-bit `PeekWord` cast to `long`; only `if (length >= (long)sizeof(m_text)) length = sizeof(m_text)-1;` is checked, then `memcpy(m_text, cursor.PeekText(), length)`.
  - Reference `ref/rea/ida/WS_BACKGROUND/asm/100016F0.asm` (`0x1000185b..0x100018a2`): `cmp ebp,104h` at `0x10001861`, signed `jl` at `0x10001867`, clamp to `103h` at `0x10001869`, zero fill `0x104` bytes (`ecx=41h`) at `0x10001874..0x1000187d`, and copy with `ecx=ebp` at `0x1000187f..0x10001890`; no negative check.
  - Effect: negative payload length becomes a huge `size_t` in `memcpy`, overflowing the widget object/heap. Preserved to match `ref/`.
- `WSPOPUP` (`0x10002560`, `sd1_source/WSPOPUP/e_wspopup.cpp:368-379`):
  - Source `sd1_source/WSPOPUP/e_wspopup.cpp:368-379`, `WSPOPUP.h:93`.
  - In `MSG_ENGINE_SET_PARAMETER`, `long textLength = (long)messageCursor.PeekWord();` (dword) is compared `if (textLength >= (long)sizeof(m_items[m_count]))` and clamped only on the upper bound; a negative value (high bit set) passes the signed comparison, and `(size_t)textLength` in `memcpy(m_items[m_count], ..., (size_t)textLength)` becomes a huge size, overflowing the object/heap. Reference asm `10002560.asm`: `0x100027AB mov ebp,[esi]`, `0x100027C1 cmp ebp,400h`, `0x100027C9 jl`, else `mov ebp,3FFh`, then `rep movsd/movsb` (`0x100027E7..EE`) with no sign test.
- `WS_LIST` (`0x100018A0`, `sd1_source/WS_LIST/WS_LIST.cpp:692-697,707-712`):
  - Source: `sd1_source/WS_LIST/WS_LIST.cpp:692-697,707-712`: only `length >= sizeof` is clamped; a negative `long` becomes a huge `size_t` in `memcpy`.
  - Reference `ref/rea/ida/WS_LIST/asm/100018A0.asm` matches (row 100%).
  - Effect: stack/global overflow on malformed message; preserved to match `ref/`.
- `XWINDOWS` local copies (`0x100016B0`/`0x10002840`): `sd1_source/XWINDOWS/b_background.cpp:259-269` (`SET_TEXT`) and `sd1_source/XWINDOWS/c_list.cpp:360-373,376-390` (`SET_TEXT`/`SET_STRING`) use the same signed upper-bound-only clamp (`cmp ...; jl`). Reference: `ref/rea/ida/XWINDOWS/asm/100016B0.asm` lines 124-140 and `10002840.asm` lines 298-314/351-364.
- `WS_BUTTON` `SET_TEXT` (`0x10001720`, `sd1_source/WS_BUTTON/WS_BUTTON.cpp:355-364`): a negative length passes the signed upper-bound clamp because there is no `< 0` test; reference `ref/rea/ida/WS_BUTTON/asm/10001720.asm` lines 109-126 (`cmp edx,104h; jl`, `mov edx,103h`, `rep movsd/movsb`). Entry #235 covers only `SET_STRING`.
- `WS_HMENU`, `WS_VCHECK`, `WS_VRADIO`: `sd1_source/WS_HMENU/WS_HMENU.cpp:264-273,226-241`, `sd1_source/WS_VCHECK/WS_VCHECK.cpp:260-269,280-288` and `sd1_source/WS_VRADIO/WS_VRADIO.cpp:232-241,252-260` compare the payload length with `cmp edx,104h; jl` before `memcpy`/`rep movs`/`strncpy`, so a negative length bypasses the clamp. Reference: `ref/rea/ida/WS_HMENU/asm/100016D0.asm` `0x1000184f..0x1000187f`, `ref/rea/ida/WS_VCHECK/asm/100014D0.asm` `0x10001708..0x100017d8`, `ref/rea/ida/WS_VRADIO/asm/100014D0.asm` `0x1000169c..0x1000176c`.
- `WS_SPIN` (`0x100015A0`, `sd1_source/WS_SPIN/WS_SPIN.cpp:156-166`): forwards the original 32-bit payload `textLength` to `WS_EDITSTRING` `SET_STRING` without clamping; reference `ref/rea/ida/WS_SPIN/asm/100015A0.asm` `0x100018ed..0x10001918`; the receiving unbounded copy is recorded in #202.
- Reconstruction status: fixed in develop (2027-01-02): negative signed payload lengths are clamped to zero before all memcpy/strncpy paths; HMENU/VCHECK/VRADIO existing CopyMessageText/clamp paths verified with negative tests; tests: group3_ws_editstring, group3_ws_vmenu, group3_ws_background, group3_wspopup, group3_ws_list, group3_xwindows, group3_ws_button, group3_ws_spin, group3_ws_hmenu, group3_ws_vcheck, group3_ws_vradio (negative-length cases); build.ps1 targets WS_EDITSTRING, WS_VMENU, WS_BACKGROUND, WSPOPUP, WS_LIST, XWINDOWS, WS_BUTTON, WS_SPIN, WS_HMENU, WS_VCHECK, WS_VRADIO: OK.

### 112. Fire entity destructors use uninitialized handles and service pointers after failed `Init` (`FIRE1`, `Fakel2`, `0x10001180` / `0x100011F0` / `0x100011E0`)

- `FIRE1` (`0x10001180`, `sd1_source/FIRE1/FIRE1.cpp:63-90`):
  - Source: `sd1_source/FIRE1/FIRE1.h:17-25,35-37,47-50`; `FIRE1.cpp:63-90` (Init doesn't initialize `+164/+168/+16C` handles or `+190` node; services set only after early checks).
  - Reference: `ref/rea/ida/FIRE1/asm/100011F0.asm` early `retn 4` at `0x100011fa/0x10001223/0x10001252/0x1000127b`; success stores `+160h/+174h/+170h/+180h/+17Ch/+184h/+178h` but never `+164h/+168h/+16Ch`; `10001180.asm` dtor reads `+16Ch/+164h/+168h` and calls through `[+19Ch]`/`[+198h]` with no validity checks.
  - Effect: `ControlSound`/`RemoveLight` called with garbage handles/services; AV or foreign-light corruption.
- `Fakel2` (`0x10001180`, `0x100011E0`, `sd1_source/Fakel2/FAKEL2.cpp:59-86`):
  - Source: `sd1_source/Fakel2/FAKEL2.h:23-46`; `FAKEL2.cpp:59-86` (Init sets `m_fireHandle=-1` only at line 84 at successful end; never initializes `m_spawnHandle`, and services only after early checks).
  - Reference: `ref/rea/ida/Fakel2/asm/100011E0.asm` `+164h` (`m_fireHandle`) set to -1 only at `0x1000129c`; `+160h` (`m_spawnHandle`) never written; early returns `0x100011fa/0x10001223/0x10001252/0x1000127b`; `10001180.asm` `0x10001183 mov eax,[esi+164h]`; `0x100011a1 mov eax,[esi+160h]`; calls through `+190h`/`+18Ch` without validity checks.
  - Effect: destructor calls `ControlSound`/`RemoveLight` with garbage handles/services; AV or foreign-light removal.
- Reconstruction status: fixed in develop (2027-01-02): Initialize handles/service pointers in constructors and guard destructor releases against NULL services; tests: group4_test_fire1.cpp fire1_failed_init_destructor_is_safe; group4_test_fakel2.cpp fakel2_failed_init_destructor_is_safe; FIRE1 and Fakel2 OK (build.ps1 -Target FIRE1/Fakel2).

### 113. `ProcessMessage` passes an uninitialized `CVECTOR` position to `PlaySoundByName` (`FIRE1`, `Fakel2`, `0x100015F0` / `0x100014C0`)

- `FIRE1` (`0x100015F0`, `sd1_source/FIRE1/FIRE1.cpp:194-269`):
  - Source: `sd1_source/FIRE1/FIRE1.cpp:194-269` (`CVECTOR pos;` line 197; assigned only in `MSG_ENGINE_SET_DATA`; tail calls `PlaySoundByName("fire_tn",(dword)pos.v,1)` line 266).
  - Reference: `ref/rea/ida/FIRE1/asm/100015F0.asm` `var_1C/var_18/var_14` written only at `0x100016e5/0x10001709/0x1000171b` (0x0E branch); common tail `0x1000186e lea eax,[esp+28h+var_1C]`, `0x10001877 push "fire_tn"`, `0x10001896 call [edx+4]`.
  - Effect: sound starts at garbage stack coordinates/undefined read on other message types.
- `Fakel2` (`0x100014C0`, `sd1_source/Fakel2/FAKEL2.cpp:132-200`):
  - Source: `sd1_source/Fakel2/FAKEL2.cpp:132-200` (`CVECTOR pos;` 135; assigned only in found block 176; tail calls `PlaySoundByName("fire_fkl",(dword)pos.v,1)` 197).
  - Reference: `ref/rea/ida/Fakel2/asm/100014C0.asm` `var_1C/var_18/var_14` written only `0x100015c6/0x100015ca/0x100015d4`; tail `0x10001674 lea eax,[esp+34h+var_1C]`, `0x1000167b push "fire_fkl"`, `0x1000168a call [edx+4]`.
  - Effect: sound played with garbage stack coordinates for non-0x0E or not-found messages.
- Reconstruction status: fixed in develop (2027-01-02): Initialize the sound-position CVECTOR from m_pos before message dispatch so non-SET_DATA messages do not use stack garbage; tests: group4_test_fire1.cpp fire1_non_set_data_message_uses_initialized_sound_position; group4_test_fakel2.cpp fakel2_non_set_data_message_uses_initialized_sound_position; FIRE1 and Fakel2 OK (build.ps1 -Target FIRE1/Fakel2).

### 114. `FIRE1::Execute` dereferences `m_secondNode` after a failed second `AddLight` (`FIRE1`, `0x100015F0` / `0x100018C0`)

- Source: `sd1_source/FIRE1/FIRE1.cpp:249-267,271-281` (`m_secondNode` assigned only if second handle >=0; `m_ready=1` unconditional; Execute line 281 writes `m_secondNode->m_scale`).
- Reference: `ref/rea/ida/FIRE1/asm/100015F0.asm` `0x100017de call AddLight`; `0x100017e4 test eax,eax`; `0x100017e6 mov [esi+168h],eax`; `0x100017ec jl 0x10001868`; tail sets `byte [esi+178h]=1` at `0x1000189f`; `100018C0.asm` `0x10001924 mov ecx,[esi+190h]`; `0x1000193a fstp [ecx+30h]`.
- The first `AddLight`→`GetLight` result (`FIRE1.cpp:240`, ref `100015F0.asm` `0x10001766 call [eax+98h]`, `0x1000177f call [edx+0A0h]`) is also dereferenced without a null test, and the non-`0x0E` path (`FIRE1.cpp:262-268`) still sets `m_ready = 1` (`0x1000189f`) with `m_secondNode` unset while `Execute` dereferences it at `0x10001924`/`0x1000193a`.
- Effect: uninitialized/stale `m_secondNode` dereferenced when the second light allocation fails; `GetLight` null is also immediately dereferenced at `FIRE1.cpp:253-258`.
- Reconstruction status: fixed in develop (2027-01-02): Check both GetLight results for NULL, clear m_secondNode on failed second AddLight, and guard Execute m_secondNode dereference; tests: group4_test_fire1.cpp fire1_null_light_results_and_missing_second_light_are_safe; FIRE1 OK (build.ps1 -Target FIRE1).

### 115. `FIRE_CANDLE2` destructor walks uninitialized node handles after texture-load failure (`Fire_Candle2`, `0x10001250` / `0x100011A0`)

- Source: `sd1_source/Fire_Candle2/Fire_Candle2.cpp:68-98` (Init dereferences api/renderer without tests; returns 0 on `fire3.tf`/`fire4.tf` handle `<0` before filling `m_nodeHandles` with -1; destructor loops 64 handles and calls `RemoveLight` for `>=0`); field `Fire_Candle2.h:48`.
- Reference: `ref/rea/ida/Fire_Candle2/asm/100011A0.asm` `0x100011b4 mov edi,[ecx]` (api deref); `0x100011d9 mov edx,[eax]` (service deref); early return `0x10001214..0x1000121a`→`0x10001245` before handle init `0x1000121c..0x10001239`; `10001250.asm` `0x10001260 lea esi,[edi+560h]`; `0x10001266..0x10001275` read handles and call `RemoveLight`.
- Effect: destructor removes random/foreign lights or crashes; NULL api/service crashes in Init itself.
- Reconstruction status: fixed in develop (2027-01-02): added constructor initialization of API/renderer/handles; Init validates API and renderer and resets node handles before texture loading; destructor checks the renderer before RemoveLight; tests: test/behavior/group2_test_fire_candle2.cpp (fire_candle2_init_failure_leaves_safe_state); Fire_Candle2 OK.

### 116. `FIRE_CANDLE2::ProcessMessage` dereferences unchecked `GetTrack`/`GetLight` results (`Fire_Candle2`, `0x10001290`)

- Source: `sd1_source/Fire_Candle2/Fire_Candle2.cpp:132-165` (`group=GetTrack(...)` 132-133; `strncmp(group->m_name,...)` 135; `nodeObject=GetLight(...)` 156; writes `nodeObject->...` 162-165).
- Reference: `ref/rea/ida/Fire_Candle2/asm/10001290.asm` `0x10001324 call [eax+54h]` (`GetTrack`), `0x10001327 mov ebx,eax`, `0x10001330 lea eax,[ebx+24h]` before `_strncmp`; `0x1000144a call [edx+0A0h]` (`GetLight`), `0x10001450..0x10001476` write through `eax` with no test.
- Effect: null dereference on missing/out-of-range geometry group or light. In stock valid frames, `frameCount` comes from the same handle, so the GetTrack NULL path is normally prevented, and a NULL GetLight after a successful AddLight is defensive; still an unchecked API result (low-severity/API-error defect).
- Reconstruction status: fixed in develop (2027-01-02): ProcessMessage checks renderer, skips null GetTrack results, and guards GetLight node writes; tests: test/behavior/group2_test_fire_candle2.cpp (fire_candle2_process_message_handles_missing_track_and_light); Fire_Candle2 OK.

### 117. `FAKEL2::ProcessMessage` dereferences `m_target` and `group` without NULL checks (`Fakel2`, `0x100014C0`)

- Source: `sd1_source/Fakel2/FAKEL2.cpp:152-161` (`m_target=GetEntity(...)` 152; `m_target->m_handle` 153; `group=GetTrack(...)` 158; `strcmp(group->m_name,"fkl")` 161).
- Reference: `ref/rea/ida/Fakel2/asm/100014C0.asm` `0x1000151a call [edx+0A0h]`; `0x10001526 mov [ebx+17Ch],eax`; `0x1000152c mov eax,[eax+10h]` with no test; `0x10001562 call [edx+54h]`; `0x1000156a lea esi,[eax+24h]` with no test.
- Effect: access violation when payload entity id is invalid/deleted or the track lookup fails.
- Reconstruction status: fixed in develop (2027-01-02): Check m_target after GetEntity and track lookup result before use; skip frame scan when target is missing; tests: group4_test_fakel2.cpp fakel2_missing_target_null_track_and_null_light_are_safe; Fakel2 OK (build.ps1 -Target Fakel2).

### 118. `FAKEL2::ProcessMessage` writes through an unchecked `GetLight` result (`Fakel2`, `0x100014C0`)

- Source: `sd1_source/Fakel2/FAKEL2.cpp:178-190` (`m_node=GetLight(m_spawnHandle)` 181; immediate writes 182-189).
- Reference: `ref/rea/ida/Fakel2/asm/100014C0.asm` `0x100015de call [edx+98h]` (`AddLight`); `0x100015ee..0x100015f7 call [edx+0A0h]` (`GetLight`); `0x100015fd mov [eax+8],2` with no `test eax,eax`.
- Effect: null dereference if GetLight returns NULL for the allocated handle; defensive/latent on normal successful handles.
- Reconstruction status: fixed in develop (2027-01-02): Check GetLight result before writing light node fields; tests: group4_test_fakel2.cpp fakel2_missing_target_null_track_and_null_light_are_safe; Fakel2 OK (build.ps1 -Target Fakel2).

### 119. `LINKER::Init` dereferences `api` and an unchecked `GetService` result (`Linker`, `0x10001180`)

- Source: `sd1_source/Linker/Linker.cpp:57-70` (`m_api` 59; `m_service` 60; returns 1).
- Reference: `ref/rea/ida/Linker/asm/10001180.asm` `0x10001190 mov edi,[ecx]` (api deref); `0x1000119f call [edi+0ECh]` (`GetService`); `0x100011a5 mov [esi+174h],eax`; returns 1 at `0x100011dc..0x100011e2`.
- Effect: api NULL crashes in Init; NULL service stored and later dereferenced in `Update`/`Execute`.
- Reconstruction status: fixed in develop (2027-01-02): LINKER::Init returns failure for null api or null service before using them; tests: test/behavior/group2_test_linker.cpp (linker_init_rejects_null_api_and_missing_service); Linker OK.

### 120. `ProcessMessage` dereferences a NULL `pData` message pointer (`LINKER`, `WaterTrail`, `Tornado`, `BLOOD`, `Shadow`, `Boarding`, `FOUNTAIN`, `Marker`, ...)

- `LINKER` (`0x100011F0`, `sd1_source/Linker/Linker.cpp:72-98`):
  - Source: `sd1_source/Linker/Linker.cpp:72-98` (dereferences `((MESSAGE_CURSOR*)pData)->head` at line 74).
  - Reference: `ref/rea/ida/Linker/asm/100011F0.asm` `0x100011f3 mov eax,[esp+10h+arg_0]`; `0x10001200 mov ecx,[edx]` with no `test eax,eax`.
  - Effect: null dereference if a caller supplies NULL; unlike several sibling modules there is no guard. ENGINE dispatch currently passes constructed non-NULL message buffers, so no in-engine NULL trigger was demonstrated; low-severity defensive defect.
- `WaterTrail` (`0x10003330`, `sd1_source/WaterTrail/e_entity.cpp:50-54`):
  - Source: `sd1_source/WaterTrail/e_entity.cpp:50-54`: `MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;` runs without checking `pData`.
  - Reference: `ref/rea/ida/WaterTrail/asm/10003330.asm:10-18`: `mov edi,[esp+arg_0]; mov edx,edi; mov ecx,[edx]` with no `test edi,edi`.
  - Effect: NULL `pData` message causes an access violation.
- `Tornado` (`0x10001C60`, `sd1_source/Tornado/TORNADO.cpp:74-86`):
  - Source: `sd1_source/Tornado/TORNADO.cpp:74-86` (line 76): `((MESSAGE_CURSOR *)pData)->head.type == MSG_ENGINE_SET_DATA` reads `head.type` before checking `pData`; `m_coordinator`/`m_smoke` are also used unchecked.
  - Reference: `ref/rea/ida/Tornado/asm/10001c60.asm:7-11`: `mov eax,[esp+arg_0]; ... cmp dword ptr [eax+4],0Eh` with no `test eax,eax`.
  - Effect: NULL message pointer causes an access violation.
- `BLOOD` (`0x100011E0`, `sd1_source/Blood/BLOOD.cpp:65-68`):
  - Source: `sd1_source/Blood/BLOOD.cpp:65-68`.
  - Evidence: `100011E0.asm` 0x100011e9 `cmp dword ptr [edi+4],1000h` dereferences `pData` (edi) before any null test (unlike many other modules).
  - Effect: NULL message pointer crashes; low robustness.
- `Shadow` (`0x10001160`, `sd1_source/Shadow/Shadow.cpp:44-57`):
  - Source: `sd1_source/Shadow/Shadow.cpp:44-57`: `MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;` immediately uses `pData`; `ProcessMessage(NULL)` is unchecked.
  - Reference `ref/rea/ida/Shadow/asm/10001160.asm` (`0x10001163..0x1000116f`) loads `arg_0` into `eax`/`edx` and dereferences `[edx]` with no null test.
  - Effect: a null message causes an access violation; normal entity dispatch passes valid data, but this module omits the guard used by sibling modules. Preserved to match `ref/`.
- `Boarding` (`0x100026F0`, `sd1_source/Boarding/e_boarding.cpp:104-106`):
  - Source: `sd1_source/Boarding/e_boarding.cpp:104-106` reads `((MESSAGE_HEAD *)data)->type` without checking `data`.
  - Reference `ref/rea/ida/Boarding/asm/100026F0.asm` `0x10002718..0x10002726` loads `arg_0` and compares `[eax+4]` with no NULL test.
  - Effect: crash on NULL message; preserved to match `ref/`.
- `FOUNTAIN` (`0x100018F0`, `sd1_source/FOUNTAIN/c_fountain.cpp:50-53`):
  - Source: `sd1_source/FOUNTAIN/c_fountain.cpp:50-53` reads `message->head.type` without checking `pData`.
  - Reference `ref/rea/ida/FOUNTAIN/asm/100018F0.asm` `0x100018f0..0x100018ff` reads `[ecx+4]` with no NULL test.
  - Effect: crash on NULL message; preserved to match `ref/`.
- `Marker` (`0x10001180`, `sd1_source/Marker/Marker.cpp:38-46`):
  - Source: `sd1_source/Marker/Marker.cpp:38-46` (first access to `pData` at line 42).
  - Reference: `ref/rea/ida/Marker/asm/10001180.asm` `0x10001189 cmp dword ptr [eax+4],0Eh` with no `test eax`.
  - Effect: NULL `pData` crash.
- Reconstruction status: fixed in develop (2027-01-02): every listed ProcessMessage guards NULL pData before dereferencing it; Shadow also guards missing api, Tornado guards missing coordinator/smoke, FOUNTAIN guards missing sound service; tests: group2_test_linker/blood/shadow/boarding/watertrail/fountain/marker/tornado ProcessMessage null checks; Linker, WaterTrail, Tornado, Blood, Shadow, Boarding, FOUNTAIN, Marker OK.

### 121. `CreateLayoutEditBox` passes four pointers to an eight-conversion `sscanf` format (`MENU`, `0x10007EF0`)

- Source: `sd1_source/MENU/menu_ui.cpp:913`: `sscanf(..., "%d,%d,%d,%d,%d,%d,%d,%d", &selector, &xCoord, &yCoord, &bottomCoord)`.
- Reference: `ref/rea/ida/MENU/asm/10007ef0.asm:6-22` (`0x10007ef0..0x10007f25`): four `lea`/`push` destination addresses, the eight-`%d` format string and `call _sscanf`.
- Effect: a value with five or more numbers makes `sscanf` write four `int`s to arbitrary stack addresses (stack corruption/crash). The stock `scroll_files` value has four numbers, so the defect is latent.
- Reconstruction status: fixed in develop (2027-01-02): `CreateLayoutEditBox` parses its layout with four `%d` conversions (`"%d,%d,%d,%d"`) into the four supplied pointers and initializes the coordinates, ignoring any extra numbers safely; tests: `group7_menu` / `menu_create_layout_edit_box_ignores_extra_numbers` (8-number config parsed with 4 pointers, layout geometry verified); MENU (SP3) rebuilt clean.

### 122. Save file names used as `sprintf` format strings (`MENU`, `0x10003EF0` / `0x100046C0` / `0x100048A0`)

- Source: `sd1_source/MENU/window_loadgame.cpp:250,329,466,506` pass `m_saveFiles[...].name` as the format to `sprintf`; the name comes from the user edit box (`window_savegame.cpp:590`).
- Reference: `ref/rea/ida/MENU/asm/10003ef0.asm` (`0x100040ec/ee`, `0x100041b7/b9`, `0x10004241/43`), `100046c0.asm` (`0x100047b7/8`), `100048a0.asm` (`0x1000496d/6f`) push the `name` pointer as `Format` before `_sprintf`.
- Effect: a `%` in a saved name triggers format-string conversions, stack reads or `%n` writes.
- Reconstruction status: fixed in develop (2027-01-02): All four save-name `sprintf` sites now use `"%s"` so `%` characters in saved names are literal instead of format conversions; tests: `group7_menu` / `menu_load_game_input_uses_save_name_as_literal_text` (name `100%%save` dispatched as `100%%save.sav`); the other three identical call sites verified in source and MENU build; MENU (SP3) rebuilt clean.

### 123. User save text passed as format to `MenuDrawText` (`vsprintf`) (`MENU`, `0x10004B20` / `0x1000BFF0` / `0x1000C210`)

- Source: `sd1_source/MENU/window_loadgame.cpp:550-551`, `window_savegame.cpp:634-635,667-668` pass `Destination` (save name/description) as the format argument to `MenuDrawText` (`0x10010FB0`), a variadic wrapper over `vsprintf`.
- Reference: `ref/rea/ida/MENU/asm/10004b20.asm` (`0x10004b72` `push edx ; Format`, `call sub_10010FB0`), `1000bff0.asm` (`0x1000c090`), `1000c210.asm` (`0x1000c262`).
- Effect: a `%` in the text performs format conversions without matching arguments, reading the stack or crashing.
- Reconstruction status: fixed in develop (2027-01-02): The three user-save-text `MenuDrawText` calls now pass `"%s", Destination` instead of the user text as the format string; tests: Direct GDI/vsprintf text rendering requires a live font/DC; call sites verified in source and MENU rebuilt clean (`MenuDrawText` falloff/return covered by `group7_menu` / `menu_draw_text_returns_zero_for_invalid_font`); MENU (SP3) rebuilt clean.

### 124. `MENU` non-void functions fall off without a return value (`MENU`, `0x100060F0` / `0x10010FB0` / `0x100039A0` / `0x10004B20`)

- Source: `sd1_source/MENU/menu_ui.cpp:48-57` (`RequestScreenSwitch`), `font_text.cpp:326-445` (`MenuDrawText`), `window_loadgame.cpp:108-163` (`LoadGameWindow::RefreshFiles`), `window_loadgame.cpp:539-569` (`LoadGameEditFileNameNotify`).
- Reference: `ref/rea/ida/MENU/asm/100060f0.asm:6-16` (`jl locret_10006119` without writing EAX); `10010fb0.asm` early exits; `100039a0.asm` (`jz loc_10003C33`, EAX=0 from `xor eax,eax`); `10004b20.asm:148-162` (leftover EAX from `MenuDrawText`).
- Effect: undefined return values on these paths (C4715); `MenuDrawText`/`LoadGameEditFileNameNotify` callers may observe stale EAX.
- Reconstruction status: fixed in develop (2027-01-02): `RequestScreenSwitch` returns 0 for negative screen and 1 after scheduling; `MenuDrawText` and `LoadGameEditFileNameNotify` return 0 on fallthrough; `LoadGameWindow::RefreshFiles` returns 0 when no find handle exists; tests: `group7_menu` / `menu_request_screen_switch_returns_deterministic_values`, `menu_draw_text_returns_zero_for_invalid_font`, `menu_load_game_refresh_files_returns_zero_without_saves`; `LoadGameEditFileNameNotify` visual/GDI edit path verified by source review and MENU build; MENU (SP3) rebuilt clean.

### 125. `SaveGameWindow::RefreshFileList` never fills `lastWrite` (`MENU`, `0x1000AC90`)

- Source: `sd1_source/MENU/window_savegame.cpp:135-160`: after `memset(m_files, 0, ...)` copies name/icon/description but never assigns `findData.ftLastWriteTime` to `m_files[m_count].lastWrite`; `CompareFileTime` at line 153 always compares against zero, so date sorting never works. `LoadGameWindow::RefreshFiles` (`0x100039A0`) writes the field.
- Reference: `ref/rea/ida/MENU/asm/1000ac90.asm` loop `0x1000ad06..0x1000ae13` has no `ftLastWriteTime` store; `CompareFileTime` at `0x1000ae4d` compares `+20Ch`, zeroed by `rep stosd` at `0x1000ace5..0x1000acf5`; contrast `100039a0.asm:45-49` (`0x10003a1e..0x10003a2f`).
- Effect: save-game list sorting by modification time is permanently disabled.
- Reconstruction status: fixed in develop (2027-01-02): `SaveGameWindow::RefreshFileList` now stores `findData.ftLastWriteTime` into `m_files[m_count].lastWrite` before sorting, enabling modification-time sorting; tests: `group7_menu` / `menu_save_game_refresh_fills_last_write_and_terminates_description` (known file times preserved and used for sorted order); MENU (SP3) rebuilt clean.

### 126. `fread` of a `.txt` save description does not guarantee NUL termination (`MENU`, `0x100039A0` / `0x1000AC90`)

- Source: `sd1_source/MENU/window_loadgame.cpp:133-137`, `window_savegame.cpp:140-144`: `fread(description, 1, sizeof(description), file)` reads up to `0x100` bytes into `char description[0x100]` without appending NUL.
- Reference: `ref/rea/ida/MENU/asm/100039a0.asm` (`0x10003af1..0x10003b0e`) and `1000ac90.asm` (`0x1000adc1..0x1000adde`) push `0x100` as `ElementCount` and call `_fread` without writing a terminator.
- Effect: a file with at least `0x100` bytes and no NUL in the first chunk makes following `strlen`/`strcat`/`SetText` calls read past the array; stock short files retain zeroed bytes.
- Reconstruction status: fixed in develop (2027-01-02): Both `fread` description sites read at most `sizeof(description) - 1` bytes and explicitly NUL-terminate at the returned count; tests: `group7_menu` / `menu_save_game_refresh_fills_last_write_and_terminates_description` (300-byte description loaded as 255 chars with terminating NUL); MENU (SP3) rebuilt clean.

### 127. `SaveGameWindow::RefreshFileList` writes `m_files[m_count]` with 256 saves (`MENU`, `0x1000AC90`)

- Source: `sd1_source/MENU/window_savegame.cpp:131-146,162-187`: the loop allows `m_count == 256`, then writes `m_files[m_count].description/name/icon` and `m_selected = m_count` without a bound check.
- Reference: `ref/rea/ida/MENU/asm/1000ac90.asm` `0x1000ae06-0d` (`cmp [ebx+60h], 100h; jl`) admits `m_count == 256`, and following stores use `[ebx+60h]` without a cap.
- Effect: with 256 `.sav` files the routine writes past `m_files[256]` into adjacent object fields.
- Reconstruction status: fixed in develop (2027-01-02): `SaveGameWindow::RefreshFileList` now caps existing save records at `MENU_SAVE_FILE_CAPACITY - 1`, reserving one slot for the appended current save before writing/selecting it; tests: `group7_menu` / `menu_save_game_refresh_reserves_slot_for_new_save_at_capacity` (260 save files, count capped at 256, selected index 255, no overflow); MENU (SP3) rebuilt clean.

### 128. `FillPatchVertices` gives `normal.z` the X derivative (`nsea`, `0x10003320`)

- Source: `sd1_source/nsea/b_nsea.cpp:901-904,931-934` (line 933): `nz0` is updated as `nz0 += dnx0` instead of using its own Z derivative (`dnz0` is never computed).
- Reference: `ref/rea/ida/nsea/asm/10003320.asm`: `dnx0` in `var_28` (`0x10003588..0x100035af`); `0x1000367a..0x1000368c` executes `fld [var_58]; fadd [var_28]; fstp [var_58]`; `0x10003676` updates only `nx1`.
- Effect: LOD patch vertices get a wrong `normal.z` (X-normal increment), distorting lighting/colouring.
- Reconstruction status: fixed in develop (2027-01-02): added `leftNormalZStep` computation from the Z normal difference and use it for the leftNormalZ interpolation instead of the X derivative; tests: test/behavior/group2_test_nsea.cpp (nsea_fill_patch_uses_z_normal_step); nsea OK.

### 129. `NSEA::~NSEA` does not free the mesh arrays (`nsea`, `0x10001840`)

- Source: `sd1_source/nsea/b_nsea.cpp:61-67,99-112`: constructor allocates `new NSEA_VERTEX[4485]` and `new NSEA_TRI[8704]`; destructor frees only `m_heightMap[0]`, `m_heightMap` and the LOD grids/spectrum.
- Reference: `ref/rea/ida/nsea/asm/10001840.asm:9-56` frees only `[ebp+170h]`/`m_heightMap` and loops over four `NSEA_LOD` entries; no access to `m_mesh` fields.
- Effect: mesh vertex/triangle arrays leak when an NSEA entity is deleted.
- Reconstruction status: fixed in develop (2027-01-02): NSEA destructor now deletes `m_mesh.m_vertices` and `m_mesh.m_triangles` and clears the pointers; tests: test/behavior/group2_test_nsea.cpp (nsea_destructor_releases_mesh_arrays with allocation counting); nsea OK.

### 130. `WATER_TRAIL::ResetTrail` dereferences a NULL `shipEntity` before the first `Execute` (`WaterTrail`, `0x10003D10`)

- Source: `sd1_source/WaterTrail/e_entity.cpp:91-93,193-216`: `shipEntity` is assigned only in `Execute` (`:158-164`); `ProcessMessage` handles `MSG_WATER_TRAIL_RESET` by calling `ResetTrail()` unconditionally, and `ResetTrail` immediately dereferences `shipEntity`.
- Reference: `ref/rea/ida/WaterTrail/asm/10003330.asm:23-32` calls `sub_10003D10` without a check; `10003d10.asm:10-16` loads `[esi+4C80h]` and immediately accesses `[eax+150h]/[140h]/[148h]`.
- Effect: reset message before the first `Execute` (or without a root entity) causes a NULL dereference.
- Reconstruction status: fixed in develop (2027-01-02): ResetTrail returns immediately when shipEntity is null, so reset before first Execute is safe; tests: test/behavior/group2_test_watertrail.cpp (watertrail_constructor_and_reset_guard_state); WaterTrail OK.

### 131. `WATER_TRAIL::Execute`/`UpdateTrail`/`Realize` have mismatched NULL guards (`WaterTrail`, `0x10003740` / `0x100038A0` / `0x100034D0`)

- Source: `sd1_source/WaterTrail/e_entity.cpp:98-109,144,156-185,329-355`: `Execute` checks `shipEntity` but reads `emitterEntity->m_boundsB.x` (`:182`); `Realize` checks `emitterEntity` (`:100-103`) but reads `shipEntity->m_state.m_speed.z` (`:144`); `UpdateTrail` uses both without its own checks.
- Reference: `ref/rea/ida/WaterTrail/asm/10003740.asm` guards `+4C80` but uses `+4C84` at `0x1000385a`; `100034d0.asm` guards `+4C84` at `0x100034d6` but uses `[+4C80+19Ch]` at `0x10003696`; `100038a0.asm` uses both unchecked.
- Effect: NULL dereference when the entity references are inconsistent or one was deleted.
- Reconstruction status: fixed in develop (2027-01-02): Execute requires both shipEntity and emitterEntity; Realize requires both plus service/api; UpdateTrail guards both pointers consistently; tests: test/behavior/group2_test_watertrail.cpp (watertrail_execute_and_realize_guard_mismatched_entities); WaterTrail OK.

### 132. `PLANE::Init` leaves `m_cannons`/`m_ammo` uninitialized when an IDF fails or records are missing (`PLANE`, `0x10001770`)

- Source: `sd1_source/PLANE/c_plane.cpp:72-136`: `PLANE` has no constructor and the base constructor does not zero `m_cannons[3]`/`m_ammo[4]`; when `Cannons.idf` or `goods.idf` fails to open, the whole `if (Open && Open)` block is skipped, and missing records/fields leave the corresponding fields uninitialized. The `reload_time` lookup is separately #63.
- Reference: `ref/rea/ida/PLANE/asm/10001770.asm` enters the block only after both `Open` calls (`0x10001909`, `0x10001922`); no writes to `+174..` happen outside it; base constructor `10001000.asm` does not clear these fields.
- Effect: garbage cannon/ammo AI parameters (id, reload, range, damage modifiers) on missing/malformed IDF data.
- Reconstruction status: fixed in develop (2027-01-02): Zero-initialized and named all m_cannons/m_ammo entries before opening Cannons.idf/goods.idf so missing files or records leave deterministic defaults; tests: plane_init_initializes_cannons_and_ammo_when_idf_files_missing; PLANE built OK.

### 133. `PLANE::ChooseShipOrder` allows `index == m_count` (off-by-one) (`PLANE`, `0x100023D0`)

- Source: `sd1_source/PLANE/c_plane.cpp:356-360`: `if (index < 0 || index > m_count) return;` admits `index == m_count` and then reads/writes `m_records[index]`; with `m_count == 48` this is `m_records[48]`. Internal callers currently pass `< m_count`, so it is latent.
- Reference: `ref/rea/ida/PLANE/asm/100023d0.asm:15-17` (`cmp eax,[esi+33A4h]; jg loc_10002640`), then `shl eax,8` and access to `[esi+3A4h + index*0x100]`.
- Effect: writes one record past the last active element (out of bounds at full capacity 48).
- Reconstruction status: fixed in develop (2027-01-02): ChooseShipOrder now rejects index >= m_count instead of allowing index == m_count; tests: plane_choose_ship_order_rejects_index_equal_to_count; PLANE built OK.

### 134. `PLANE::UpdateShipEffects` passes `&m_state.m_navTarget.x` as an integer target id (`PLANE`, `0x10002B30` / `0x10002DB0`)

- Source: `sd1_source/PLANE/c_plane.cpp:613-614,756-767`: when `m_flags & 2` it calls `SetShipOrder(record.m_id, SHIP_ORDER_REGROUP, (dword *)&entity->m_state.m_navTarget.x)`; `SetShipOrder` reads `m_orderArg = (int)*commandArg` and sends it as an integer for REGROUP/FOLLOW/INTERCEPT/PATROL.
- Reference: `ref/rea/ida/PLANE/asm/10002b30.asm:35-43` (`test [esi+158h],2`, `lea eax,[esi+1E0h]`, `push 7`, `call 0x10002DB0`); `10002db0.asm` `0x10002e46..0x10002e52` (`mov ecx,[esp+arg_8]; mov ebp,[ecx]; mov [edi+3D0h],ebp`).
- Effect: the bit pattern of the float X coordinate is used as an entity target id; `SHIP` has no separate REGROUP case, so the observed effect is a wrong `m_orderArg`/message.
- Reconstruction status: fixed in develop (2027-01-02): UpdateShipEffects passes the current ship id pointer (&m_currentId) for SHIP_ORDER_REGROUP instead of the float navTarget.x bit pattern; tests: plane_update_ship_effects_regroups_to_current_ship; PLANE built OK.

### 135. `PLANE::IsHostile` dereferences a NULL `m_currentShip` (`PLANE`, `0x10003860`)

- Source: `sd1_source/PLANE/c_plane.cpp:1078-1111` (line 1107): `sideA != m_currentShip->m_profile.m_nation` has no NULL test; `m_currentShip` is zero after `Init`, and `MSG_PLANE_SET_CURRENT_SHIP` (`:961-969`) leaves it zero when the entity exists with `m_owner == 0`. Called from `ProcessEngagements` (`MSG_PLANE_SHIP_ORDER`/`ENTITY_DELETED`) and `ChooseShipOrder`.
- Reference: `ref/rea/ida/PLANE/asm/10003860.asm` `0x100038de mov ecx,[esi+16Ch]`; `0x100038e4 cmp edi,[ecx+1C8h]` with no `test ecx,ecx`.
- Effect: NULL dereference when a valid ship pair and non-neutral nations are compared before a current ship is bound.
- Reconstruction status: fixed in develop (2027-01-02): IsHostile checks m_currentShip before reading m_currentShip->m_profile.m_nation and preserves null-current-ship hostility behavior; tests: plane_is_hostile_handles_null_current_ship; PLANE built OK.

### 136. `SKIP_TIME::SelectBehavior8` indexes `m_ships[FindShipIndex(...)]` without checking `-1` (`SKIP_TIME`, `0x100038E0`)

- Source: `sd1_source/SKIP_TIME/d_main.cpp:230-234`; `FindShipIndex` (`c_world.cpp:43-53`) returns `-1` when the model is not found, yet the code immediately reads `m_world.m_ships[index].m_speedrate` for `primaryShip` and `selectedShipData`.
- Reference: `ref/rea/ida/SKIP_TIME/asm/100038e0.asm:37-60`: calls `0x10002770` then computes `lea ecx,[eax*8]; sub ecx,eax; shl ecx,5` (stride 224) and `fld [ecx+esi+22570h]` with no test; `10002770.asm` returns `-1` at `0x100027b2`.
- Effect: with `-1` it reads `this+0x22490` (tail of `m_idf`/preceding memory), changing the speed comparison and branch choice.
- Reconstruction status: fixed in develop (2027-01-02): `SelectBehavior8` checks `FindShipIndex` results against -1 before indexing `m_ships`, using zero speed for unknown models; tests: test_group1_skiptime.cpp (`skip_time_select_behavior8_handles_missing_ship_model`); SKIP_TIME build.ps1 OK; group1_skiptime 7 tests / 34 checks / 0 failures.

### 137. `SKIP_TIME::Init` reads uninitialized `scaleX`/`scaleY` (`SKIP_TIME`, `0x10002E80`)

- Source: `sd1_source/SKIP_TIME/d_main.cpp:100-101`, fields `SKIP_TIME.h:66-67`: `m_world.width3 = (int)(m_world.scaleX * 3.0f)` and `height3 = (int)(m_world.scaleY * 3.0f)` execute before any write to `scaleX`/`scaleY`; constructor/`new SKIP_TIME` never initializes them.
- Reference: `ref/rea/ida/SKIP_TIME/asm/10002e80.asm` loads `[ebp+34334h]` (`0x100030c1`) and `[ebp+34338h]` (`0x100030de`) before the first stores at `0x100030ea`/`0x100030fb`.
- Effect: formal undefined read; `width3`/`height3` are not read later.
- Reconstruction status: fixed in develop (2027-01-02): Initialized `scaleX`/`scaleY` in constructor and before computing `width3`/`height3` in `Init`, removing the uninitialized read; tests: test_group1_skiptime.cpp (`skip_time_init_initializes_scale_and_checks_services`); SKIP_TIME build.ps1 OK; group1_skiptime 7 tests / 34 checks / 0 failures.

### 138. `SKIP_TIME::Init` double-checks the sound service and never checks render/node (`SKIP_TIME`, `0x10002E80`)

- Source: `sd1_source/SKIP_TIME/d_main.cpp:66-77,87`, `Realize:523,540`: obtains `m_renderService = GetService(...,2)` and `m_soundService = GetService(...,3)` but only tests `m_soundService` (and then calls/tests `GetService(...,3)` again); `m_renderService` and `nodeApi = GetService(...,1)` are unchecked.
- Reference: `ref/rea/ida/SKIP_TIME/asm/10002e80.asm`: `GetService(2)` into `+342FC` has no test; `GetService(3)` into `+34300` is checked; `GetService(1)` into `+342F8` has no test; a second `GetService(3)` is tested at `0x10002f59..`.
- Effect: NULL dereference in `LoadTextureResource`/`ReleaseSprite`/`Realize` when render or node services are unavailable.
- Reconstruction status: fixed in develop (2027-01-02): `Init` now rejects missing render and node services and only checks the sound service once; tests: test_group1_skiptime.cpp (`skip_time_init_requires_render_and_node_services`, `skip_time_init_initializes_scale_and_checks_services`); SKIP_TIME build.ps1 OK; group1_skiptime 7 tests / 34 checks / 0 failures.

### 139. `DAMAGE::RestoreStain` divides by zero/NaN in `tParam` (`DAMAGE`, `0x10002710`)

- Source: `sd1_source/DAMAGE/b_damage.cpp:671-681` (line 674): `tParam = (1.0f - (aSize * tx - bProj * ty) / (lenBsq * ty / bProj - bProj * ty)) * hgt * ty`; decoded 8-bit `ty` can be 0 -> `0/0`/inf into `NaN` for the `v` coordinates (`:679-681`); `bProj == 0` divides by zero in the intermediate `lenBsq*ty/bProj` (even when final value would be finite).
- Reference: `ref/rea/ida/DAMAGE/asm/10002710.asm` `0x100029b6..0x100029e2` (`fdiv [var_2C]` at `0x100029cf`, `fdivp`, `fsubr 1.0`, multiply by `hgt*ty`) with no zero checks.
- Effect: NaN/invalid stain coordinates or FP exception/UB for degenerate damage orientation.
- Reconstruction status: fixed in develop (2027-01-02): Guard RestoreStain `tParam` division when `ty`, `bProj` or denominator is degenerate, and clamp negative sqrt radicands; no NaN/inf stain coordinates; tests: group5_test_damage.cpp (`damage_restore_stain_zero_ty_stays_finite`); DAMAGE exit=0.

### 140. `DAMAGE::Init`/`Realize` dereference unchecked `GetLayerData()`/`GetCamera()` (`DAMAGE`, `0x100011E0` / `0x10001660`)

- Source: `sd1_source/DAMAGE/b_damage.cpp:83,227-236`: `Init` does `m_colorRamp = ((LAYER_DATA *)m_service->GetLayerData())->m_alphaRamp` without checking; `Realize` obtains `viewInfo = GetCamera(GetCameraSlotByIndex(vp_ind))` and reads `viewInfo->m_vecA` without checking NULL.
- Reference: `ref/rea/ida/DAMAGE/asm/100011e0.asm` `0x100012e1 call [edx+74h]` -> `0x100012e4 mov eax,[eax+4]` with no test; `10001660.asm` `0x10001744`/`0x10001751` (`GetCameraSlotByIndex`/`GetCamera`) -> `0x10001799` uses `[edi+20h]`/`[edi+18h]` with no test.
- Effect: NULL dereference for invalid `vp_ind`/layer data or missing camera.
- Reconstruction status: fixed in develop (2027-01-02): Check `GetLayerData()` in Init and `GetCamera(...)` in Realize for null before dereferencing; tests: group5_test_damage.cpp (`damage_init_rejects_missing_layer_data`, `damage_realize_rejects_missing_camera`); DAMAGE exit=0.

### 141. `EXPLOSION_X` does not check `realloc`/`new` results (`EXPLOSION_X`, `0x100013E0` / `0x10001AB0`)

- Source: `sd1_source/EXPLOSION_X/c_explosion_x.cpp:55-71`, `e_manager.cpp:41-50`: `ProcessMessage` increments `m_groupCount`, then `m_groups = realloc(...)` and `new EXPLOSION_X_GROUP` unchecked; `Manager::Add` increments `m_capacity`, calls `realloc` for `m_slots`, `memset(&m_slots[index],...)` and `new EXPLOSION_X_ITEM` unchecked.
- Reference: `ref/rea/ida/EXPLOSION_X/asm/100012C0.asm` `0x10001481 call _realloc` -> `mov [esi+160h],eax`; `0x10001491 call ??2` + `test/jz` stores NULL and calls `sub_10001180` (`0x100014bb..0x100014c5`); `0x10001ae0 call _realloc`, `0x10001aff call ??2`, `0x10001b2b` virtual call with no checks.
- Effect: on allocation failure the old pointer is lost and NULL is dereferenced by `Activate`/`memset`/virtual call.
- Reconstruction status: fixed in develop (2027-01-02): Checked new/realloc results when growing groups and manager slots; failed allocations keep the previous buffer/count and failed item construction is not stored; tests: explosion_manager_rejects_failed_item_init; EXPLOSION_X built OK.

### 142. `EXPLOSION_X` frees a `realloc` buffer with C++ `operator delete` (`EXPLOSION_X`, `0x10001300`)

- Source: `sd1_source/EXPLOSION_X/EXPLOSION_X.h:95-106`: `m_groups` is allocated/resized with `realloc` (`c_explosion_x.cpp:58`) but destroyed with `operator delete(m_groups)` instead of `free`.
- Reference: `ref/rea/ida/EXPLOSION_X/asm/100012C0.asm` `0x10001345 call ??3` for `[esi+160h]`; allocations via `_realloc` at `0x10001481` and `0x10001ae0`.
- Effect: formal mismatched allocator UB (MSVC6 CRT usually resolves to heap free).
- Reconstruction status: fixed in develop (2027-01-02): Freed realloc-allocated group and slot buffers with free() and allocated manager slots with malloc(); tests: explosion_destructor_frees_reallocated_groups; EXPLOSION_X built OK.

### 143. `EXPLOSION_X` ignores `SPARK`/`ITEM` `Init` failures (`EXPLOSION_X`, `0x10001DA0` / `0x10001180` / `0x10001600` / `0x10001AB0` / `0x10001720`)

- Source: `sd1_source/EXPLOSION_X/g_spark.cpp:7-53`, `b_group.cpp:12-20`, `d_item.cpp:14-39,68`, `e_manager.cpp:48-50`: `Group::Activate` sets `m_active = 1` and calls `m_particles[i].Init(...)` unchecked; `SPARK::Init` returns 0 early on NULL api/service 2/`texture == -1` before writing `m_active` and other fields, then `Group::Update`/`Draw` read the uninitialized `m_active`; `Manager::Add` stores the new item and calls `Init` unchecked, and on early failure `m_spawnTimer`/`m_sparkState` stay unset while `ITEM::Realize` reads uninitialized `m_spawnTimer` and dereferences `m_sparkState->y` when positive.
- Reference: `ref/rea/ida/EXPLOSION_X/asm/10001180.asm:22-35` sets `m_active` at `0x10001195` and calls `Init` in the loop at `0x100011CD` with no test; `10001DA0.asm` early `retn 14h` at `0x10001DB9`/`0x10001DDC`/`0x10001E00` before `m_active` write `0x10001F46`; `100012C0.asm` `0x10001B2B` (Add unchecked); `10001720.asm` (`Realize` reads `+18` at `0x1000172A`, dereferences `m_sparkState` at `0x10001773`/`0x10001788`).
- Effect: uninitialized particle/state fields and NULL dereference after failed `Init`.
- Reconstruction status: fixed in develop (2027-01-02): SPARK::Init clears m_active before early returns, Activate only marks group active on successful Init, ITEM constructor initializes spawn/particle state, Realize guards m_sparkState, and Manager::Add discards items whose Init fails; tests: explosion_group_inactive_when_particles_fail_init; explosion_manager_rejects_failed_item_init; explosion_item_realize_is_safe_after_constructor; EXPLOSION_X built OK.

### 144. `TORNADO::~TORNADO` does not free `m_smoke` (`Tornado`, `0x10001A40` / `0x10001A60`)

- Source: `sd1_source/Tornado/TORNADO.cpp:19-21,49`: `Init` allocates `m_smoke = new TORNADO_SMOKE(g_tornadoTex)` (0x83B0 bytes); the destructor only runs vptr/`TORNADO_PARTICLES` cleanup and never deletes `m_smoke`; repeated `Init` also overwrites the pointer.
- Reference: `ref/rea/ida/Tornado/asm/10001a40.asm` has no `delete [esi+168h]`/`~TORNADO_SMOKE`; `10001a60.asm` `0x10001b5d..` `new 0x83B0`, stores at `+168h`.
- Effect: leaks about 33.7 KB per instance (and per repeated `Init`).
- Reconstruction status: fixed in develop (2027-01-02): constructor clears pointers, destructor deletes m_smoke, repeated Init deletes the previous smoke before allocating a new one; tests: test/behavior/group2_test_tornado.cpp (tornado_destructor_frees_smoke with allocation counting, tornado_guards_uninitialized_state); Tornado OK.

### 145. `ADDRESS_MAKER::ProcessMessage` unbounded `strcpy` of message text into `AREA_INFO::name[0x40]` (`ADDRESS_MAKER`, `0x100012F0`)

- Source: `sd1_source/ADDRESS_MAKER/a_address_maker.cpp:135-138`; field `sd1_source/COMMON_H/quest_file.h:19-24` (`char name[0x40]`): in `ADDRESS_MAKER_LIST_ISLAND` on `MSG_XWINDOWS_NOTIFY_ACTION`, `strcpy(m_data.name, ((MESSAGE_STRING_PACKET *)pData)->text)` has no length bound.
- Reference: `ref/rea/ida/ADDRESS_MAKER/asm/100012f0.asm` `0x10001363..0x1000136d` (`repne scasb` on text at `pData+0x1Ch`), `0x10001377..0x10001387` (`rep movsd`/`rep movsb` into `[ebx+0B4h]` with no 0x40 cap); `10001000.asm` confirms object size 0xFC.
- Effect: text longer than 63 overwrites `m_data.value/spare`; longer than 71 including NUL exits the 0xFC-byte heap object. Stock `islands_x.idf` names are short.
- Reconstruction status: fixed in develop (2027-01-02): island name message copy is bounded with strncpy to sizeof(m_data.name)-1 and explicit NUL termination; tests: test/behavior/group2_test_address_maker.cpp (address_maker_name_copy_is_bounded); ADDRESS_MAKER OK.

### 146. `WS_VCHECK::ProcessMessage` writes `m_checked[i]` without the 64-entry bound (`WS_VCHECK`, `0x100014D0`)

- Source: `sd1_source/WS_VCHECK/WS_VCHECK.cpp:213-230`, field `byte m_checked[64]` (`WS_VCHECK.h:36`): `MSG_XWINDOWS_NOTIFY_STATE` (`case 0x38F`) reads `count = PeekWord()` and writes `m_checked[i]` for every `i` with no `count <= 64` check; stock self-send `GET_VALUE` keeps count <= `m_count` <= 64, so abnormal/external messages are required.
- Reference: `ref/rea/ida/WS_VCHECK/asm/100014d0.asm` `0x100015a9 mov edx,[esi]`, loop `0x100015ba..0x100015d7` writes `[eax+ebp+155Ch]` with `cmp eax,edx; jl` and no `cmp edx,0x40`; contrast `SET_STRING` case `0x38B` at `0x1000178a` (`cmp [ebp+154h],40h`).
- Effect: out-of-bounds writes past `m_checked` into `m_area`, `m_clip`, `m_rowHeight`, `m_bg`, `m_flags` and beyond the object for large counts.
- Reconstruction status: fixed in develop (2027-01-02): clamped NOTIFY_STATE count to [0, WS_SELECTION_ITEM_COUNT] before writing m_checked; tests: group3_ws_vcheck (notify_state_is_bounded); build.ps1 -Target WS_VCHECK: OK.

### 147. `SHADER::Init` leaves fade-state fields uninitialized (`SHADER`, `0x100011C0` / `0x100015E0` / `0x10001430`)

- Source: `sd1_source/SHADER/SHADER.cpp:67-70,91-144,159-189`; fields `SHADER.h:25-38`: `Init` writes only `m_levelRatio=1`, `m_levelBase=1`, `m_alpha=1`, `m_alphaBase=1`; `m_levelScale`, `m_alphaScale`, `m_currentFrame`, `m_endFrame`, `m_applyAlpha`, `m_target` are uninitialized. `ProcessMessage` sets scales only for `target > 0`/`target < 0`; `target == 0` leaves them unset, and `Realize` uses them in division and compares uninitialized frame fields.
- Reference: `ref/rea/ida/SHADER/asm/100011c0.asm` `0x10001385..0x10001397` writes only `+168/+16C/+174/+178`; `100015e0.asm` writes scales only in the ±1 branches (`+170/+17C` unwritten for `target == 0` at `0x10001681..`/`0x100016d4..`); `10001430.asm` uses `+160/+164/+170/+17C` in computations.
- Effect: UB and garbage brightness/alpha if `target == 0` or `Realize` runs before the message; stock Cinema/CORE pass ±1.
- Reconstruction status: fixed in develop (2027-01-02): Constructor and Init initialize all fade fields and ProcessMessage resets level/alpha scales for target == 0; tests: shader_init_initializes_fade_fields_and_handles_null_config; SHADER built OK.

### 148. `SHADER::Init` checks only `m_render` and dereferences a NULL `m_material` (`SHADER`, `0x100011C0` / `0x10001180`)

- Source: `sd1_source/SHADER/SHADER.cpp:19-24,130,140,172-173,184-185`, `SHADER.h:15-18`: `Init` obtains `m_material = GetService(...,3)` but only tests `if (!m_render) return 0;`; with a NULL material the destructor calls `m_material->SetMasterVolume(1.0f)` unconditionally, and `Realize`/`ProcessMessage` call `SetMasterVolume(0/1)` when `m_applyAlpha`.
- Reference: `ref/rea/ida/SHADER/asm/100011c0.asm` `0x10001219 mov [ebx+194h],eax` (`GetService(3)`), `0x1000121f..0x10001227` tests only `+190h`; `10001180.asm` `0x10001188 mov ecx,[esi+194h]`, `0x10001196 call [eax+24h]` with no test.
- Effect: NULL dereference when the sound service is unavailable.
- Reconstruction status: fixed in develop (2027-01-02): Init rejects a missing sound/material service; constructor and destructor guard m_material and all master-volume uses check it; tests: shader_init_rejects_missing_services_and_destructor_is_safe; SHADER built OK.

### 149. `EXPLOSION` zero-radius particle (`rand() == 0x3FFF`) divides by zero/NaN in `Realize` (`EXPLOSION`, `0x10001080` / `0x100012F0`)

- Source: `sd1_source/EXPLOSION/EXPLOSION.cpp:63-79,102-127`: for 20 particles `radius = (float)(rand() - 0x3FFF) * s_rand_scale * 0.09f`; when `rand() == 16383` the radius, position and `vel = pos * 1.1` are zero; in `Realize` with `ratio < 1` (initial 0) `velocityLength == 0` and `normalizedVelocity = velocity / 0` yields `0/0 = NaN` passed to `DrawGridSprite`. Probability 1/32768 per particle (~0.06% per 20-particle explosion); `limit` is always >= 2150 so the particle stays active.
- Reference: `ref/rea/ida/EXPLOSION/asm/10001080.asm` `0x1000117c sub eax,3FFFh`, 20-iteration loop at `0x10001172`; `100012f0.asm` `0x10001405..0x10001417` `fdiv`/`fdivr` velocity components without a length check; `0x100012d1` sets `ratio = 0`.
- Effect: NaN sprite geometry/colour for that explosion.
- Reconstruction status: fixed in develop (2027-01-02): Avoid dividing by zero velocity length; use zero position when velocity length is zero while preserving nonzero direction behavior; tests: group4_test_explosion.cpp explosion_zero_velocity_particle_produces_finite_position and explosion_nonzero_velocity_particle_keeps_direction; EXPLOSION OK (build.ps1 -Target EXPLOSION).

### 150. `ITEM::ProcessMessage` indexes `names[m_itemIndex]` without the 19-entry bound (`ITEM`, `0x10001270`)

- Source: `sd1_source/ITEM/ITEM.cpp:34-52,56-79` (line 79): `m_itemIndex = cursor.PeekWord()` from `MSG_ENGINE_SET_DATA` indexes local `const char *names[19]` (0..18) without a check; values >= 19 read a stack pointer and pass it to `LoadResourceByName` (OOB read/possible crash). Entries 1..6 are NULL and safe because `LoadResourceByName` checks `!name` (`ENGINE/g02_server.cpp:579-582`).
- Reference: `ref/rea/ida/ITEM/asm/10001270.asm` `0x1000129b..0x10001313` (19-entry table), `0x10001412 mov edx,[edi+158h]`, `0x10001421 mov edx,[esp+edx*4+60h+var_4C]` with no `cmp edx,13h`, `0x1000142a call LoadResourceByName`.
- Effect: out-of-bounds pointer read/crash for `m_itemIndex >= 19`.
- Reconstruction status: fixed in develop (2027-01-02): Added ITEM_SPRITE_NAME_COUNT bound and null-entry guard before indexing names[] and calling LoadResourceByName; tests: item_set_data_rejects_out_of_range_sprite_and_uses_valid_name; ITEM built OK.

### 151. `ITEM` leaves `m_fallHandle`/`m_itemIndex`/`m_itemAmount` uninitialized; destructor uses `m_fallHandle` (`ITEM`, `0x10001150` / `0x10001180` / `0x10001270` / `0x100011E0`)

- Source: `sd1_source/ITEM/ITEM.cpp:27-103`, `ITEM.h:19-29`, `ITEM/BASE.cpp:5-12,52-55`: `new ITEM` runs only the base `GAME_ENTITY` constructor (`BASE.cpp:5-12`), which does not initialize `m_itemIndex` (+0x158), `m_itemAmount` (+0x15C), `m_fallHandle` (+0x164), `m_api` (+0x168); `Init` sets `m_api/m_service/m_flags/m_elapsedTime` but not these fields. The destructor sends `MSG_ENGINE_DELETE_ENTITY` with `m_fallHandle` through `m_api` (garbage handle before `SET_DATA`; garbage/NULL api before `Init`); `MSG_ENGINE_EVENT` can return garbage `m_itemIndex`/`m_itemAmount`.
- Reference: `ref/rea/ida/ITEM/asm/10001150.asm` (`new 0x170`, base constructor, no stores to `+158/+15C/+164/+168`), `10001180.asm` (only `+168/+16C/+0C/+160`), `100011e0.asm` (`mov edx,[esi+164h]; mov eax,[esi+168h]; ... call [ecx+0B4h]` with no checks).
- Effect: garbage entity handle/id/amount and potential crash/corruption.
- Reconstruction status: fixed in develop (2027-01-02): Added ITEM constructor initializing index/amount/elapsed/fallHandle/api/service and guarded the destructor delete-entity call on non-null API and valid handle; tests: item_constructor_initializes_fields_and_destructor_handles_missing_api; item_event_message_returns_initialized_values; ITEM built OK.

### 152. `MODEL::Init` ORs `0x18` into an uninitialized `m_flags` field (`MODEL`, `0x10001180` / `0x10001000`)

- Source: `sd1_source/MODEL/MODEL.cpp:5-12,57-68` (line 66): `new MODEL` runs the base constructor, which clears matrix/angles/pos/dir and writes `m_active = 1` (+0x18) and `m_handle = -1` (+0x10) but never initializes `m_flags` (+0x0C). `MODEL::Init` does not call base `GAME_ENTITY::Init` (which would set `m_flags = 0x10`) and executes `m_flags |= 0x18`, reading garbage and preserving random upper/lower bits.
- Reference: `ref/rea/ida/MODEL/asm/10001000.asm` (`rep stosd` only `+84..+C3`, `+104..+10F`, `+140..+157`; no `+0Ch` store), `10001180.asm` `0x100011be..0x100011c3` (`mov eax,[esi+0Ch]; or al,18h; mov [esi+0Ch],eax`).
- Effect: random flag bits / undefined behaviour from reused heap memory.
- Reconstruction status: fixed in develop (2027-01-02): Initialize `m_flags` in the module's GAME_ENTITY constructor so `MODEL::Init` `m_flags |= 0x18` starts from zero instead of heap garbage; tests: group5_test_model.cpp (`model_constructor_initializes_flags`); MODEL exit=0.

### 153. TOWN shipyard/trade index `m_ships[g_shipIndex]` when `g_shipIndex == -1` (`TOWN`, `0x10005310` / `0x10004CC0` / `0x1000C5B0`)

- Source: `sd1_source/TOWN/shipyard.cpp:485,467,576`; `sd1_source/TOWN/trade.cpp:645`.
- Evidence: `ref/rea/ida/TOWN/asm/10005310.asm` 0x10005316 loads `g_shipIndex` (`dword_1001C168`), 0x10005326..0x1000533a computes stride `0xE0` (`lea ecx,[eax*8]; sub ecx,eax; shl ecx,5; lea ebx,[ecx+edx+222C0h]`) with no test/guard; `10004CC0.asm` 0x10005179 calls `sub_10005310` unconditionally; `1000C5B0.asm` 0x1000c675..c68c indexes the same array for `m_capacity`. `TWN_FindShipIndex` (`b_data.cpp:285-295`) returns `-1` when the model is empty/unknown; selling the last ship sets `g_shipIndex = -1` (`shipyard.cpp:1291`).
- Effect: OOB read before `m_ships` (wrong prices/class/hull/capacity, possible access violation at object boundary); `Show`/`UpdateMode` explicitly handle `g_shipIndex < 0` while `UpdateCost`/`DrawTradeInfo` do not.
- Reconstruction status: fixed in develop (2027-01-02): Shipyard `UpdateCost` uses a zeroed fallback `GAME_SHIP` when `g_shipIndex` is out of range (including -1); trade `DrawTradeInfo` and `ChangeQuantity` report/use capacity 0 instead of indexing `m_ships[-1]`; tests: test/behavior/group8_town_test.cpp (`group8_town_shipyard_update_cost_handles_no_ship_index` with poisoned bytes before `m_ships[0]`, `group8_town_trade_handles_no_ship_index`); TOWN clean.


### 154. `TWN_SHIPYARD::Show` leaks the `.sht` FILE handle (`TOWN`, `0x10004CC0`)

- Source: `sd1_source/TOWN/shipyard.cpp:394-413`.
- Evidence: `10004CC0.asm` 0x10004ed7 `call _fopen`, 0x10004f09 `call _fgets`; no `_fclose` anywhere in the body.
- Effect: every shipyard screen open leaks a file handle; repeated visits exhaust handles/lock file.
- Reconstruction status: fixed in develop (2027-01-02): `TWN_SHIPYARD::Show` closes the opened `.sht` FILE with `fclose` after reading island lines; tests: code inspection/TOWN build; `.sht` read path is covered indirectly by TOWN test build and the loop-bounds fix; TOWN clean.

### 155. `TWN_TRADE::GenerateGoods` copies `.gst` lines into fixed `[64][64]` lists without count cap (`TOWN`, `0x1000B2E0`)

- Source: `sd1_source/TOWN/trade.cpp:196-235`.
- Evidence: `1000B2E0.asm` 0x1000b402/440/47e handles `+/-/!`, then `rep movsd/movsb` into stack lists with unchecked `inc` counters (no `cmp < 0x40`). Shipped `all.gst`: 74 lines, 28 `+`, 25 `-`, 0 `!`; other `.gst` <=5 per prefix.
- Effect: >64 prefixed lines overwrite adjacent stack data/return address; stock data safe (latent).
- Reconstruction status: fixed in develop (2027-01-02): `TWN_TRADE::GenerateGoods` uses named list/line capacities and caps `+`/`-`/`!` entries at 64 before copying; also closes the `.gst` FILE after parsing; tests: test/behavior/group8_town_test.cpp (`group8_town_generate_goods_caps_station_lists`); TOWN clean.

### 156. `TWN_SHIPYARD::Show` writes `.sht` lines and ship-list entries without `[64]` bounds (`TOWN`, `0x10004CC0`)

- Source: `sd1_source/TOWN/shipyard.cpp:399-452`.
- Evidence: `10004CC0.asm` 0x10004f09 `_fgets`, 0x10004f4e `inc m_islandLineCount` (`+8460h`) without `cmp 0x40`; ship loop writes `m_shipListShipIndex`/`m_shipNames[m_itemCount]` (`m_itemCount` starts at 2) without cap. Shipped max `.sht` = 25 lines (`Highrock.sht`), max generated entries <=32.
- Effect: >64 `.sht` lines or >62 generated ship/class entries overflow object arrays; latent for modified data (also classic `feof` loop writes one extra empty line).
- Reconstruction status: fixed in develop (2027-01-02): `TWN_SHIPYARD::Show` bounds `.sht` line storage to `TOWN_SHIP_LIST_CAPACITY` and caps generated class/ship list entries before writing `m_shipListShipIndex`/`m_shipNames`; valid-data behavior (including the feof loop) is preserved; tests: code inspection/TOWN build; UI Show setup is not duplicated in the behaviour test; TOWN clean.

### 157. `TWN_SHIPYARD` rig loops use `m_maxRig` over `m_rigDamage[16]` (`TOWN`, `0x10005270` / `0x10006BA0`)

- Source: `sd1_source/TOWN/shipyard.cpp:29-45,1126-1139`; `COMMON_H/player_types.h` (`m_maxRig`, `m_rigDamage[16]`).
- Evidence: `10005270.asm` 0x1000528b..f5 iterates `rows = [ecx+7F0h]` over `[ecx+7FCh]` without clamp; `10006BA0.asm` 0x10006c8f..6d2f outer loop bound `[esi+7F0h]` writes `[ebx+esi]` (`m_rigDamage`). `SHIP/c_ship.cpp:1189` grows `m_maxRig` from mast count.
- Effect: ship DEF with >16 masts reads/writes past `m_rigDamage` into neighboring rig fields; stock ships likely <=16 (latent).
- Reconstruction status: fixed in develop (2027-01-02): Shipyard rig percentage and repair loops clamp `m_maxRig` to `PLAYER_RIG_DAMAGE_COUNT` (16) for both row iteration and percentage denominator; tests: test/behavior/group8_town_test.cpp (`group8_town_shipyard_rig_percent_clamps_to_damage_capacity`, `group8_town_shipyard_apply_repair_clamps_rig_rows`); TOWN clean.

### 158. TOWN shipyard/trade `Show` pass unchecked `FindField` results to `strcpy`/`sprintf` (`TOWN`, `0x1000BB60` / `0x10004CC0`)

- Source: `sd1_source/TOWN/trade.cpp:443-445`; `sd1_source/TOWN/shipyard.cpp:383-384`.
- Evidence: `1000BB60.asm` `FindField("type")`→`strcpy/rep movs` and `FindField("name")`→`sprintf` with no `test`; `10004CC0.asm` `FindField(record,"name")`→`sprintf` without check. Stock `islands_x.idf` records contain `type`/`name`.
- Effect: missing column/record yields NULL into `strcpy` (crash) or `sprintf("%s")` (MSVC may print `(null)` or crash); malformed IDF only.
- Reconstruction status: fixed in develop (2027-01-02): Trade and shipyard `Show` now null-check `FindField` results before `strcpy`/`sprintf` for island `type`/`name`; tests: code inspection/TOWN build; stock IDF paths and missing-column guards are not separately unit-tested through UI Show; TOWN clean.

### 159. `TWN_DrawText` uses unbounded `vsprintf` into `char[2048]` (`TOWN`, `0x10010790`)

- Source: `sd1_source/TOWN/f_font.cpp:347,350-353`.
- Evidence: `10010790.asm` 0x100107bc `call _vsprintf` with stack `chText[0x800]` and caller-controlled format/args; no size limit.
- Effect: long localized/name/format output >2047 bytes overflows stack; stock strings short (latent).
- Reconstruction status: fixed in develop (2027-01-02): `TWN_DrawText` formats with `_vsnprintf(chText, sizeof(chText), ...)` and forces the last byte to NUL instead of unbounded `vsprintf`; tests: test/behavior/group8_town_test.cpp (`group8_town_draw_text_bounds_output`); TOWN clean.

### 160. `TWN_SwitchScreen`/`SelectGoodsRow` fall off non-void functions (`TOWN`, `0x10008410` / `0x1000D720`)

- Source: `sd1_source/TOWN/TOWN.cpp:359-372`; `sd1_source/TOWN/trade.cpp:908-920`.
- Evidence: `10008410.asm` 0x10008412/0x1000844d jump to `locret_10008435` without EAX write on `index<0`/no-active-screen; `1000D720.asm` success path 0x1000d7b8..c7 reaches `retn 4` without `xor eax` (EAX leftover from `TWN_ReadFile`). VC6 C4715.
- Effect: undefined return value on those paths; `TWN_SwitchScreen` callers ignore it; `TwnTradeEditNotify` returns it but UI likely ignores.
- Reconstruction status: fixed in develop (2027-01-02): `TWN_SwitchScreen` returns 0 on invalid/no-active-screen paths; `TWN_TRADE::SelectGoodsRow` returns 1 after its success path; tests: test/behavior/group8_town_test.cpp (`group8_town_switch_screen_returns_on_unhandled_paths`, `group8_town_select_goods_row_returns_value`); TOWN clean.

### 161. `CANNON::AcceptStateChanges` dereferences `m_ship` before null check (`CANNON`, `0x10003420`)

- Source: `sd1_source/CANNON/d_actions.cpp:188-219` (lines 193-203).
- Evidence: `10003420.asm` 0x1000344b `mov eax,[esi+50h]`; 0x1000344e store `m_ship` (`+33AB8h`); 0x10003454 call `CalculateAllSkills`; 0x10003459/5f load `m_ship` and `[eax+90h]` (`m_pMarqueStates`) with no test; deletion guard `test eax,eax; jz` only at 0x1000346b.
- Effect: `m_owner == NULL` crashes before the `if (!m_ship) delete` path; deletion path effectively dead.
- Reconstruction status: fixed in develop (2027-01-02): `AcceptStateChanges` handles null `m_ship` before `m_teamFlags`/ship dereferences and takes the delete-entity path; tests: test_group1_cannon.cpp (`cannon_accept_state_changes_without_owner_deletes_entity`); CANNON build.ps1 OK; group1_cannon 11 tests / 39 checks / 0 failures.

### 162. `CANNON::ProcessMessage` falls through from `MSG_ENGINE_EVENT` into `MSG_CANNON_SYNC_STATE` (`CANNON`, `0x10003050`)

- Source: `sd1_source/CANNON/c_cannon.cpp:221-244`.
- Evidence: `10003050.asm` case 0x15 (`MSG_ENGINE_EVENT`) at 0x100030fd; command==1 path at 0x10003123 and command==2 path 0x1000315d..0x10003160 both continue into 0x10003165, the common target of `cmp eax,203h` (`MSG_CANNON_SYNC_STATE`), which reads another dword `[esi]` and `add esi,4`; no `break`/jump to epilogue.
- Effect: every entity-created/deleted event consumes an extra payload dword (OOB read on short payload); unintended processing.
- Reconstruction status: fixed in develop (2027-01-02): Added the missing `break` after `MSG_ENGINE_EVENT`, preventing fallthrough into `MSG_CANNON_SYNC_STATE` and extra payload reads; tests: test_group1_cannon.cpp (`cannon_process_message_engine_event_does_not_read_past_payload`, guard-page exact-size payload); CANNON build.ps1 OK; group1_cannon 11 tests / 39 checks / 0 failures.

### 163. `CANNON::Fire` dereferences null `targetShipData` when `myNation != pirate` (`CANNON`, `0x10004D90`)

- Source: `sd1_source/CANNON/e_fire.cpp:425-440`.
- Evidence: `10004D90.asm` 0x100060fc `mov edi,[eax+50h]` (`targetShipData`); only team branch tests `test eax,eax`/`test edi,edi` (0x1000610b/10f); manual-aim path then reads `[edi+1c8h]`/`[edi+1bch]` at 0x10006141/15b without null check.
- Effect: `target->m_ship == NULL` with non-pirate nation crashes on `targetShipData->m_profile...`.
- Reconstruction status: fixed in develop (2027-01-02): `targetShipData` is already null-checked at both team/flag and manual-aim nationality accesses; added regression test covering manual-aim target with null owner; tests: test_group1_cannon.cpp (`cannon_fire_manual_aim_tolerates_target_without_owner`); CANNON build.ps1 OK; group1_cannon 11 tests / 39 checks / 0 failures.

### 164. `ProcessMessage`/`SelectAmmo` pass a NULL `FindField` result to `strtod` (`CANNON`, `NAVIGATOR`, `0x10003050` / `0x100072D0`)

- `CANNON` (`0x10003050`, `sd1_source/CANNON/c_cannon.cpp:183-184`):
  - Source: `sd1_source/CANNON/c_cannon.cpp:183-184`.
  - Evidence: `10003050.asm` 0x10003315 `FindRecord("name", payload)` → 0x1000332e push `"firerange_modificator"` → 0x10003334 `FindField` → 0x1000333f push eax → 0x10003340 `_strtod` with no `test eax`. Parsed shipped `Goods.idf`: 19 records; only 4 have the field (Knippels, Grapes, Bombs, Cannonballs); 15 lack it (Demi-culverins, Culverins, Demi-cannons, 12 goods).
  - Effect: setting/selecting ammo/goods whose row lacks `firerange_modificator` (or unknown name → record -1 → NULL field) calls `strtod(NULL,0)` → access violation.
- `NAVIGATOR` (`0x100072D0`, `sd1_source/NAVIGATOR/h_mapui.cpp:429-432`):
  - Source: `sd1_source/NAVIGATOR/h_mapui.cpp:429-432`: `Open`, `FindRecord` and `FindField` results are not checked.
  - Reference: `ref/rea/ida/NAVIGATOR/asm/100072D0.asm` `0x10007411..0x10007445`: `Open` result untested; `FindRecord` -> `FindField` -> `strtod` at `0x1000743f..0x10007440` with no NULL test.
  - Effect: `strtod(NULL,0)` when the record or field is missing; stock `Goods.idf` ammo rows contain the field.
- Reconstruction status: fixed in develop (2027-01-02): Checked `IDF::Open`, `FindRecord`, and `FindField` results before parsing `firerange_modificator`; missing field uses default 1.0; tests: test_group1_cannon.cpp (`cannon_set_ammo_missing_record_and_field_does_not_crash`); test_group1_navigator.cpp (`navigator_select_ammo_missing_field_uses_default`); CANNON and NAVIGATOR build.ps1 OK; group1_cannon 11/39/0; group1_navigator 16/49/0.

### 165. `CANNON::GetFirstCannonIdxFromBort` returns -1/last gun when bort not found (`CANNON`, `0x10001BD0`)

- Source: `sd1_source/CANNON/d_actions.cpp:162-173,624,656,712`; `sd1_source/CANNON/c_cannon.cpp:382`.
- Evidence: `10001BD0.asm` 0x10001c1d..23 `mov eax,[ecx+3547Ch](m_cannonCount); dec eax; retn 4` when no gun matches; callers `10004500.asm:32-35`, `10004650.asm:40-43`, `100047B0.asm:152-155` and `CANNON::Execute` use returned index in `m_guns` (`+33E74h`) without check.
- Effect: `m_cannonCount == 0` → `m_guns[-1]` (OOB read of fields before array, garbage muzzle/aim); existing guns but missing bort → silently uses last gun of another bort.
- Reconstruction status: fixed in develop (2027-01-02): `GetFirstCannonIdxFromBort` now returns -1 when no gun matches; all callers (`GetMaximumDistance`, `isCanFire`, `Execute` manual aim) guard the index before indexing `m_guns`; tests: test_group1_cannon.cpp (`cannon_get_first_cannon_index_and_range_checks`); CANNON build.ps1 OK; group1_cannon 11 tests / 39 checks / 0 failures.

### 166. `CANNON::CalculateAngle`/`CalculateAngleForCannon` dereference null `GetShipEntity()` (`CANNON`, `0x10001630` / `0x10001880`)

- Source: `sd1_source/CANNON/d_actions.cpp:84-90,117-123`.
- Evidence: `10001630.asm` 0x10001678 `call GetEntity`, store `[var_18]` at 0x1000167e; switch case reads `[eax+154h]`/`[eax+14Ch]` at 0x1000169c/171c without `test`; `10001880.asm` same.
- Effect: missing/deleted ship entity or `m_ship == NULL` → null deref in angle calculation.
- Reconstruction status: fixed in develop (2027-01-02): `CalculateAngle` and `CalculateAngleForCannon` return the default angle (-1) when `GetShipEntity()` is null; tests: test_group1_cannon.cpp (`cannon_calculate_angle_tolerates_missing_ship_entity`); CANNON build.ps1 OK; group1_cannon 11 tests / 39 checks / 0 failures.

### 167. `CANNON::AddLight` stores pointer `m_flagship` in timer `best` and reuses inner loop index (`CANNON`, `0x100064A0`)

- Source: `sd1_source/CANNON/d_actions.cpp:843-885` (864-878).
- Evidence: `100064A0.asm` 0x10006606 `mov ebx,[ecx+33ABCh]` (`m_flagship`), 0x1000660c `mov [ebp+var_14],ebx` (`best`), 0x1000660f `mov [ebp+var_1C],edi` (`index`), 0x10006612 `inc edx` (inner `j` now 5) then 0x10006619 jumps to outer loop header; outer test fails/exits.
- Effect: slot-timer comparison uses an address instead of timer; outer loop loses its saved `j`; wrong/missed light slot selection.
- Reconstruction status: fixed in develop (2027-01-02): `AddLight` now uses a separate inner loop index, stores the actual timer in `best` instead of `m_flagship`, and selects the real least-timer slot; tests: test_group1_cannon.cpp (`cannon_add_light_selects_slot_with_smallest_timer`); CANNON build.ps1 OK; group1_cannon 11 tests / 39 checks / 0 failures.

### 168. `CANNON::Fire` dereferences `GetEntity` result after `TraceModel` hit (`CANNON`, `0x10004D90`)

- Source: `sd1_source/CANNON/e_fire.cpp:292-298` (line 297).
- Evidence: `10004D90.asm` in the `TraceModel <= 1.0f` branch calls `GetEntity(traceOut[0])` then reads `[eax+50h]` (`m_ship`) without `test eax`; reference 100% body except residue frame/register.
- Effect: if trace ID resolves to deleted/unavailable entity, NULL deref.
- Reconstruction status: fixed in develop (2027-01-02): `Fire` checks `GetEntity(traceOut[0])` before dereferencing `m_owner` after a trace hit; tests: test_group1_cannon.cpp (`cannon_fire_trace_null_entity_does_not_crash`); CANNON build.ps1 OK; group1_cannon 11 tests / 39 checks / 0 failures.

### 169. `CANNON::LoadWeaponTypes` trusts IDF record count/fields (`CANNON`, `0x100035B0`)

- Source: `sd1_source/CANNON/d_actions.cpp:222-235`; `CANNON.h:171` (`m_weaponTypes[32]`).
- Evidence: `100035B0.asm` 0x100035fc..3661 loops over `m_recordCount` with no `cmp i,20h`; `FindField`→`strtod`/`atof`/`strtol` at 0x10003619/49/6d with no null test; `Open` result at 0x100035f7 is ignored.
- Effect: >32 records overwrite fields after `m_weaponTypes`; missing field passes NULL to CRT; failed Open leaves table untouched/uninitialized.
- Reconstruction status: fixed in develop (2027-01-02): `LoadWeaponTypes` zeroes the table, checks `Open`, caps record count at `CANNON_WEAPON_TYPE_COUNT`, and guards missing fields before `strtod`/`atof`/`strtol`; tests: test_group1_cannon.cpp (`cannon_load_weapon_types_bounds_records_and_fields`); CANNON build.ps1 OK; group1_cannon 11 tests / 39 checks / 0 failures.

### 170. CANNON `IDF::Open` does not close/free on failure and copies filename without bound (`CANNON`, `0x10006830`)

- Source: `sd1_source/CANNON/a_idf.cpp:46-68`.
- Evidence: `10006830.asm` CreateFile 0x1000684b stores `m_hFile` (+221A0h); `ReadFile` fail path 0x10006892 returns 0 with no `CloseHandle`; `LoadIndex` fail 0x100068a4 returns 0 with no Close/free; 0x100068a9..d0 unbounded `rep movsd/movsb` into `m_filename` (+221ACh, `MAX_PATH`); `cmp eax,-1` at 0x10006851 makes later 0x10006863 `test eax,eax` ineffective.
- Remaining CANNON IDF paths (`sd1_source/CANNON/a_idf.cpp:71-151`): `LoadIndex` leaks `m_offsets` at `0x10006990`/`0x100069ab` (`ref/rea/ida/CANNON/asm/10006960.asm`); `LoadRecord` accepts a negative index (`0x10006a52 jl`), cache-hit path at `0x10006a92` versus disk-path `m_currentRecord` write at `0x10006ac9` (`ref/rea/ida/CANNON/asm/10006A30.asm`); `Close`/`~IDF` call `CloseHandle(-1)` at `0x100067d2` and `0x10006851` (`ref/rea/ida/CANNON/asm/100067C0.asm`, `10006830.asm`).
- Effect: handle and partially allocated `m_offsets/m_keys` stay owned until `Close`/destructor; repeated `Open` overwrites handle and leaks it; overlong filename overflows `m_filename`; negative-index reads, stale `m_currentRecord` on cache hits and `CloseHandle(-1)` after failed open. The SHIP IDF copy is recorded in #440.
- Reconstruction status: fixed in develop (2027-01-02): CANNON `IDF` closes/frees on all `Open`/`LoadIndex` failures, normalizes invalid handles, bounds filename copy, checks negative indices, updates `m_currentRecord` on cache hits, and checks handles in `Close`/destructor; tests: test_group1_cannon.cpp (`cannon_idf_open_load_cache_and_failure_cleanup`); CANNON build.ps1 OK; group1_cannon 11 tests / 39 checks / 0 failures.

### 171. CINEMA `INIT_SEA` replaces existing `cinemasun` id with boolean (`Cinema`, `0x10003150`)

- Source: `sd1_source/Cinema/CINEMA.cpp:960-975` (line 964).
- Evidence: `10003150.asm` 0x10003270 push `"cinemasun"`; 0x1000327d `xor ecx,ecx`; 0x1000327f `test eax,eax`; 0x10003281 `setl cl`; 0x10003284 `mov edi,ecx`; 0x10003286 `test edi,edi`; 0x10003288 `jz 0x100032A3`; 0x10003310 push edi (`Send_Message`) and 0x10003327 push edi (`GetEntity/Realize`). Shipped `DESC\end.ani`, `Scene8.ani`, `Scene10.ani` and `SOUNDS\DESC\` copies have time-0 order INIT_SKY(2) before INIT_SEA(3).
- Effect: when `cinemasun` already exists, `edi=0`; SET_DATA/GetEntity/Realize target entity 0 instead of the real sun; sun misses data/realization.
- Reconstruction status: fixed in develop (2027-01-02): INIT_SEA keeps the existing cinemasun entity id instead of collapsing it to a boolean; creates only when absent; tests: cinema_init_sea_keeps_existing_cinemasun_entity_id; Cinema built OK.

### 172. `CINEMA_FRAME::m_modelIdA` uninitialized unless an `*_a.cff` model is loaded (`Cinema`, `0x10002860` / `0x10003150` / `0x10004110`)

- Source: `sd1_source/Cinema/CINEMA.cpp:709-726` (Init), `1030-1044` (CREATE_FLAG), `1168-1172` (SPAWN_BLOOD), `1458-1462` (flicker); `CINEMA.h:286` (`m_modelIdA` at `+0xB8`).
- Evidence: `10002860.asm` stores offsets `+84..+B4`, `+BC..`, `+E8..+F8`; never `+B8`. `10003150.asm` pushes `[m_modelIdA]` for Linker (CREATE_FLAG) and SPAWN_BLOOD; `10004110.asm` calls `GetEntity(m_modelIdA)` without null test. `LoadModel` writes `m_modelIdA` only when basename ends `_a` (`CINEMA.cpp:1257-1261`).
- Effect: without variant-A model, `m_modelIdA` is garbage; Linker/GetEntity get invalid id, flicker derefs null/garbage model; for shipped flicker/flag scenes both `SceneN.cff` and `SceneN_a.cff` load, masking it.
- Reconstruction status: fixed in develop (2027-01-02): CINEMA_FRAME::Init initializes m_modelIdA to -1 and flicker Execute guards the GetEntity(m_modelIdA) result; tests: cinema_frame_init_sets_model_id_a_and_flicker_is_safe; Cinema built OK.

### 173. `CINEMA_FRAME::OpenFile` reads `m_tracks[0]` when `trackCount == 0` (`Cinema`, `0x10002BB0`)

- Source: `sd1_source/Cinema/CINEMA.cpp:753-759,782-791`.
- Evidence: `10002BB0.asm` tests `header.m_dataOffset == 0x10` (not `trackCount`), allocates `new CINEMA_TRACK_FRAME[trackCount]` (0 allowed), `memset` zero length, then 0x10002d27..d5c unconditionally reads `[m_tracks+0..0x14]` when model exists. Shipped scan of 133 ANI: offset=16/trackCount>0 =113; offset=16/trackCount=0 =20 (all root scripts).
- Effect: frame file with 0 tracks (or direct frame B/C) reads past zero-size allocation/heap block and copies garbage pos/rot into model.
- Reconstruction status: fixed in develop (2027-01-02): OpenFile validates trackCount/dataEnd and retains the m_trackCount > 0 and m_tracks non-null guard before reading m_tracks[0]; tests: cinema_frame_open_file_handles_malformed_and_empty_records now asserts `m_tracks == 0` and untouched model position/rotation for `trackCount == 0`; Cinema built OK.


### 174. `CINEMA::ProcessMessage` copies 127 bytes to `char[0x80]` without NUL termination (`Cinema`, `0x10001590`)

- Source: `sd1_source/Cinema/CINEMA.cpp:112-126`.
- Evidence: `10001590.asm` 0x100015c6 `cmp ecx,80h`; 0x100015db/e2 `rep movsd/movsb` count bytes into stack buffer with no terminator store; 0x100015eb calls `sub_10001910` (`Load`), which does `strcpy/strcat/strrchr` on it. `pData` is dereferenced before null check.
- Effect: `count == 127` fills buffer with no NUL; `Load` reads past stack buffer; NULL `pData` crashes.
- Reconstruction status: fixed in develop (2027-01-02): CINEMA::ProcessMessage checks pData, zero-fills the stack path and NUL-terminates it after copying count bytes; tests: cinema_process_message_handles_null_and_terminates_path; Cinema built OK.

### 175. CINEMA `CLEANUP_FRAMES` leaves `m_currentFrame=1` with `m_frames[1]=NULL` (`Cinema`, `0x10001BB0` / `0x100012E0`)

- Source: `sd1_source/Cinema/CINEMA.cpp:526-542,231-249,478-524`.
- Evidence: `10001BB0.asm` case 23 deletes frames 1.., zeroes them, sets `m_frameCount=1`, `m_currentFrame=1` (0x100021f3..)`; `100012E0.asm` Execute reads `m_frames[m_currentFrame]`, then `->m_done` without null/bounds guard; NEXT/ADVANCE index `currentFrame+1/+2` with no `<32` bound; SET_FRAME_1 sets currentFrame=1 without existence check.
- Effect: after CLEANUP_FRAMES, next Execute dereferences NULL at `m_frames[1]->m_done` unless a new frame is created first; SET_FRAME/NEXT can similarly point to absent frame.
- Reconstruction status: fixed in develop (2027-01-02): CLEANUP_FRAMES selects existing frame 0, SET_FRAME_1 requires frame 1, NEXT/PREV/ADVANCE bounds-check frame indices and Execute/StartEffect guard frame lookups; tests: cinema_cleanup_frames_and_set_frame_1_are_safe; Cinema built OK.

### 176. `CINEMA_FRAME::LoadModel` reads `Filename[-1/-2]` for short basenames (`Cinema`, `0x10003E90`)

- Source: `sd1_source/Cinema/CINEMA.cpp:1232-1236`.
- Evidence: `10003E90.asm` after `_splitpath`/`strlen` compares `[eax-2]` (`'_'`) and `[eax-1]` (`'a'`) with no `nameLength >= 2` check.
- Effect: empty/1-char basename reads stack bytes before buffer and randomly sets `isVariantA`.
- Reconstruction status: fixed in develop (2027-01-02): LoadModel requires nameLength >= 2 before checking the _a suffix; tests: cinema_frame_load_model_handles_short_basename_and_null_alpha now uses a valid model handle/entity and checks the non-variant path (`m_modelIdA == -1`, `m_modelTexB`, flags `0x402`) then the variant `_a` path; Cinema built OK.


### 177. `CINEMA_FRAME::LoadModel` does not check alphabetizer item pointer (`Cinema`, `0x10003E90`)

- Source: `sd1_source/Cinema/CINEMA.cpp:1292-1314`.
- Evidence: `10003E90.asm` calls `Send_Message(MSG_ALPHABLENDER_CREATE_ITEM, ...)`, then uses `eax` as `this` (`alpha->Load/SetMatrix`) with no `test eax`.
- Effect: NULL return from service crashes in LoadModel.
- Reconstruction status: fixed in develop (2027-01-02): LoadModel checks the ALPHABLENDER_CREATE_ITEM result before calling Load/SetMatrix in both variant branches; tests: cinema_frame_load_model_handles_short_basename_and_null_alpha; Cinema built OK.

### 178. `CINEMA_FRAME::OpenFile`/`ParseRecords` trust ANI header/record sizes (`Cinema`, `0x10002BB0` / `0x10002D90`)

- Source: `sd1_source/Cinema/CINEMA.cpp:744-876`.
- Evidence: `10002BB0.asm` 0x10002c85 `tellg`, 0x10002c8a `sub ebx,eax` (`dataEnd-dataStart`), 0x10002c91 `operator new(ebx)` without rejecting negative/huge size; `10002D90.asm` loops `eventCount`, advances by `record->size` and `memcpy`s payload without checking against `dataSize`.
- Effect: malformed ANI with `dataEnd < dataStart` requests huge allocation; bad record sizes cause OOB read/write; stock 133 ANI parse cleanly. The zero-event (`eventCount == 0`) and `m_tracks` allocation-order subsets are recorded in #512 and #513.
- Reconstruction status: fixed in develop (2027-01-02): OpenFile validates file size, header offsets/dataEnd, track allocation bounds and event count; ParseRecords validates each record header/payload against dataSize and clamps counts; tests: cinema_frame_open_file_handles_malformed_and_empty_records; Cinema built OK.

### 179. ACTION_EDITOR reads `.act` record length into `m_buffer` without bounds check (`ACTION_EDITOR`, `0x10002160` / `0x100023B0`)

- Source: `sd1_source/ACTION_EDITOR/ACTION_EDITOR.cpp:490-491,524-525`.
- Evidence: `10002160.asm` 0x10002317 `ReadFile` 4 bytes into `[esi+46D0h]` (`m_used`); 0x1000232f `ReadFile` count=`[ebx]` into `this+638h` (`m_buffer[0x4097]`); `100023B0.asm` 0x10002459/471 same loop; no check `m_used <= sizeof(m_buffer)` or sign.
- Effect: oversized/corrupt `.act` overwrites fields after `m_buffer` (m_used/m_building/m_selectedType/m_fieldIndex/heap); negative dword becomes huge DWORD count; loop counter `fileSize -= 4+m_used` also corrupted.
- Reconstruction status: fixed in develop (2027-01-02): BuildActionContent and LoadActionRecord validate remaining file size, record length against m_buffer capacity and exact ReadFile byte counts before reading; tests: action_record_reads_validate_lengths_and_preserve_valid_file; ACTION_EDITOR built OK.

### 180. `ACTION_EDITOR::ProcessMessage` appends message `textLength` bytes to `m_buffer` without bounds check (`ACTION_EDITOR`, `0x10001390`)

- Source: `sd1_source/ACTION_EDITOR/ACTION_EDITOR.cpp:231-250,305-322` (also `221,301,354`).
- Evidence: `10001390.asm` reads `textLength` from payload, `rep movsd/movsb` to `this+m_used` (0x100019d8..ed), adds to `m_used` with no comparison to `0x4097`; same in mode 6.
- Effect: long/repeated fields overflow `m_buffer` and adjacent object fields/heap.
- Reconstruction status: fixed in develop (2027-01-02): Added capacity-checked AppendDword/AppendBytes helpers and used them for ProcessMessage payload appends, preventing m_buffer overflow; tests: action_message_name_and_path_are_bounded; action_format_action_and_find_field_offset_reject_malformed_data; ACTION_EDITOR built OK.

### 181. `ACTION_EDITOR::FormatAction`/`FindFieldOffset` trust file-derived offsets and lengths (`ACTION_EDITOR`, `0x10002810` / `0x10004110`)

- Source: `sd1_source/ACTION_EDITOR/ACTION_EDITOR.cpp:862-941`; `sd1_source/ACTION_EDITOR/action_field.cpp:5-38`.
- Evidence: `10002810.asm` indexes `g_commands[(byte)m_buffer[0]]`/`g_types[(byte)m_buffer[1]]` without range check (tables sizes 13/26), `wsprintfA`/`strcat` into `formatBuffer[256]`/`g_fileName` without bounds; `10004110.asm` 0x10004154..5b `offset += textLength+4` with no check before reading `m_buffer`.
- Effect: corrupt `.act` causes OOB table reads, stack/global buffer overflow, crash.
- Reconstruction status: fixed in develop (2027-01-02): FormatAction case `'s'` and FindFieldOffset validate string lengths/offsets in unsigned `dword` arithmetic before changing `offset`/`remainingSize` (early return on a missing length dword), preventing high-bit lengths such as `0xC0000000`/`0xFFFFFFFF`/`0x80000000` from turning offsets negative; command/type table indices and output appends are bounded as well; tests: `action_format_action_and_find_field_offset_reject_malformed_data` includes the high-bit length cases; ACTION_EDITOR built OK.


### 182. `QUEST_FILE::LoadRecord` leaks `hFile` when the record index is not found (`ACTION_EDITOR`, `QUEST_EDITOR`, `0x10004890` / `0x10004F10`)

- `ACTION_EDITOR` (`0x10004890`, `sd1_source/ACTION_EDITOR/action_quest.cpp:53-121`):
  - Source: `sd1_source/ACTION_EDITOR/action_quest.cpp:53-121`.
  - Evidence: `10004890.asm` CreateFile 0x1000495d; success path closes at 0x10004a60, ReadFile failure closes at 0x10004a79; loop-exhaustion exit 0x100049c9..d5 returns 0 with no `CloseHandle`. Also `if (!fileHeader)`/`if (!headerBuffer)` null checks are tautologically false for local arrays.
  - Effect: each failed `LoadRecord` leaks a file handle.
- `QUEST_EDITOR` (`0x10004F10`, `sd1_source/QUEST_EDITOR/quest_file.cpp:391-459`):
  - Source: `sd1_source/QUEST_EDITOR/quest_file.cpp:391-459`: the fall-through `return 0` after the loop omits `CloseHandle(hFile)`.
  - Reference `ref/rea/ida/QUEST_EDITOR/asm/10004F10.asm`: second `CreateFileA` at `0x10004fdd` → `ebp`; loop exhaustion `0x10005049..0x10005055 xor eax,eax; retn 4` with no `CloseHandle`; failure branches go through `0x100050f8 call CloseHandle`.
  - Effect: handle leak on repeated invalid indices; preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): LoadRecord closes hFile on loop exhaustion when the requested record index is not found in both editors; tests: quest_file_load_record_closes_handle_when_index_missing; action_quest_file_load_record_closes_handle_when_index_missing; ACTION_EDITOR, QUEST_EDITOR built OK.

### 183. `QUEST_FILE` copies caller paths into `MAX_PATH` fields without bounds checks (`ACTION_EDITOR`, `0x100047A0` / `0x100047E0` / `0x10004890`)

- Source: `sd1_source/ACTION_EDITOR/action_quest.cpp:31,37-38,66,79,133,159`; `COMMON_H/quest_file.h:58-60`.
- Evidence: `100047A0.asm` unbounded `rep movsd/movsb` (`strcpy m_dir`); `100047E0.asm` `rep movs` (`m_file`) and `wsprintfA` (`m_path`); `10004890.asm`, `10004A90.asm`, `10004B50.asm` `wsprintfA` into `m_path` without length limits.
- Effect: overlong directory/file/`%s` paths overflow `m_dir/m_file/m_path` and adjacent `QUEST_FILE` memory.
- Reconstruction status: fixed in develop (2027-01-02): QUEST_FILE::SetDirectory/Open and path formatting copy/format into m_dir/m_file/m_path with bounds and explicit NUL termination; tests: action_quest_file_path_fields_are_bounded; ACTION_EDITOR built OK.

### 184. `ACTION_EDITOR::DeleteActionRecord` trusts `recordLength`/`fileSize` (`ACTION_EDITOR`, `0x10003E50`)

- Source: `sd1_source/ACTION_EDITOR/ACTION_EDITOR.cpp:973-1021`.
- Evidence: `10003E50.asm` allocates `malloc(fileSize)`, reads/loops `while(fileSize>0)`, copies `recordLength` from buffer without checking `fileSize>=4`, advances `dataBuffer = recordBody+recordLength` and `fileSize += -4-recordLength` without bounds; `ReadFile` bytesRead ignored.
- Effect: corrupted/truncated `.act` causes OOB read/infinite loop/crash; stock files valid.
- Reconstruction status: fixed in develop (2027-01-02): DeleteActionRecord validates ReadFile results, recordLength against remaining file size while rewriting, and frees dataBuffer; tests: `action_delete_record_validates_lengths_and_removes_matching_record` covers both valid removal and malformed/truncated record handling with repeated calls; ACTION_EDITOR built OK.


### 185. `ACTION_EDITOR::ProcessMessage` `strcpy`s edit-box name into `m_name[MAX_PATH]` and appends `.act` (`ACTION_EDITOR`, `0x10001390`)

- Source: `sd1_source/ACTION_EDITOR/ACTION_EDITOR.cpp:271-290`; `ACTION_EDITOR.h:63`.
- Evidence: `10001390.asm` on `MSG_XWINDOWS_EDIT_SUBMIT` copies payload with `rep movsd/movsb` into `this+m_name`, appends `.act`, then `wsprintfA` into stack `filePath[MAX_PATH]`; no length check. WS_EDITSTRING can supply up to ~4095 bytes.
- Effect: long name overflows `m_name` into `m_actionListRect`/other fields and possibly stack `filePath`.
- Additional path-buffer overflows (`sd1_source/ACTION_EDITOR/ACTION_EDITOR.cpp:394,955-956,977-978`, `BuildActionContent`/`LoadActionRecord`/`SaveAction`/`DeleteActionRecord`): `wsprintfA(g_fileName[260], " [ %s ] ", m_name[260])` adds six bytes past the 260-byte source bound; `SaveAction`/`DeleteActionRecord` `wsprintfA` into `fileName[MAX_PATH]` without a length check. Reference: `ref/rea/ida/ACTION_EDITOR/asm/10001C30.asm` `0x10001d14`, `10003D00.asm` `0x10003d71`, `10003E50.asm` `0x10003e6f`, `10002160.asm` `0x10002299`, `100023B0.asm` `0x100023da`.
- Reconstruction status: fixed in develop (2027-01-02): Bounded edit-box m_name copy/extension, filePath and action filenames in BuildActionContent/LoadActionRecord/SaveAction/DeleteActionRecord/BuildMenu, and all dialog/quest list builders; tests: action_message_name_and_path_are_bounded; action_delete_record_validates_lengths_and_removes_matching_record; ACTION_EDITOR built OK.

### 186. `CHARACTER_EDITOR::SaveCharacter` overflows 32-byte profile strings from unbounded edit fields (`CHARACTER_EDITOR`, `0x100029E0`)

- Source: `sd1_source/CHARACTER_EDITOR/CHARACTER_EDITOR.cpp:595,599-604`; `COMMON_H/player_types.h:33-51` (`char[0x20]` fields).
- Evidence: `100029E0.asm` copies `m_values` strings into `g_characterData.m_profile` fields via unbounded `rep movsd/movsb`/`strcpy` without comparison to `0x20`; `m_values[i]` are `char[0x104]` and line 595 copies from edit field to `m_values` unbounded too; WS_EDITSTRING allows up to 0x1000.
- Effect: name/title/model/etc >31 chars overwrites adjacent fields of global `g_characterData` (and line 595 can overflow `m_values` itself), corrupting profile/save.
- Reconstruction status: fixed in develop (2027-01-02): Bounded edit-field copies into `m_values` and bounded copies into the 32-byte profile strings (title/name/model/ship/speech/dialog) with guaranteed NUL termination; tests: group5_test_character_editor.cpp (`character_save_bounds_profile_strings`); CHARACTER_EDITOR exit=0.

### 187. `CHARACTER_EDITOR::LoadCharacter` leaks `hFile` and `DeserializeData` trusts unchecked `.mtx` length (`CHARACTER_EDITOR`, `0x10002DE0` / `0x10003EF0`)

- Source: `sd1_source/CHARACTER_EDITOR/CHARACTER_EDITOR.cpp:682-696`; `sd1_source/CHARACTER_EDITOR/entity_data.cpp:127-176`.
- Evidence: `10002DE0.asm` GetFileSize 0x10002e59 (`INVALID_FILE_SIZE` unchecked), malloc 0x10002e64; NULL branch 0x10002e72..8a returns 0 without CloseHandle; ReadFile 0x10002e9b does not check bytesRead; `10003EF0.asm` only compares tag `0x950` (0x10003f07) then reads fixed `PLAYER_RECORD` layout (0x950 bytes total) via `rep movsd`/memcpy without length.
- Effect: failed malloc/GetFileSize leaks handle; truncated/malicious `.mtx` with first dword 0x950 causes OOB read past heap buffer; stock files 2384 bytes (0x950) parse cleanly.
- Reconstruction status: fixed in develop (2027-01-02): LoadCharacter validates file size/tag/read byte count, closes the handle on every failure path, frees the buffer on failure, and rejects a failed Deserialize before using serialized data; tests: group5_test_character_editor.cpp (`character_load_rejects_truncated_file_and_closes_handle`, `character_load_round_trip_from_file`); CHARACTER_EDITOR exit=0.

### 188. `CHARACTER_EDITOR::LoadCharacter` indexes `g_ranks[slot+1]` without bounds check (`CHARACTER_EDITOR`, `0x10002DE0`)

- Source: `sd1_source/CHARACTER_EDITOR/CHARACTER_EDITOR.cpp:751`; `g_ranks[7]` at `CHARACTER_EDITOR/data.cpp:9`.
- Evidence: `10002DE0.asm` loads `m_slotBlock.m_slot` from deserialized data and indexes `g_ranks + 4*(slot+1)` without check; active record validation absent.
- Effect: corrupt `.mtx` with `slot < -1` or `>=6` reads arbitrary pointer/string and copies it into `m_values[11]` (OOB read/crash); normal ranks 1..6 safe.
- Reconstruction status: fixed in develop (2027-01-02): Validate `m_slotBlock.m_slot + 1` against `g_ranks` bounds before indexing; clear `m_values[11]` and normalize slot to -1 for corrupt values; tests: group5_test_character_editor.cpp (`character_load_bounds_rank_index`); CHARACTER_EDITOR exit=0.

### 189. `CHARACTER_EDITOR::Init` leaves `m_rightList` uninitialized before `ShowRelations` deletes it (`CHARACTER_EDITOR`, `0x100010E0` / `0x10002830`)

- Source: `sd1_source/CHARACTER_EDITOR/CHARACTER_EDITOR.cpp:30-45,71-73,554-557`; `CHARACTER_EDITOR.h:54`.
- Evidence: `100010E0.asm` Init stores `+88,+8C,+94,+198,+19C,+1A0..+17F4/+17F8/+17FC` but never `+17F0` (`m_rightList`); `10002830.asm` 0x1000283f reads `[esi+17F0h]`, tests `>0`, calls `DeleteEntity`; `new CHARACTER_EDITOR` does not zero-fill.
- Effect: if heap memory for `m_rightList` is positive garbage, Init deletes arbitrary entity handle/crashes; commonly zero heap masks it.
- Reconstruction status: fixed in develop (2027-01-02): Initialize `m_rightList = -1` in Init before Build/ShowRelations so ShowRelations does not delete an uninitialized handle; tests: group5_test_character_editor.cpp (`character_init_initializes_right_list`); CHARACTER_EDITOR exit=0.

### 190. `CHARACTER_EDITOR::BuildDialogList` overflows `suffix[MAX_PATH]` / `itemText` for long names (`CHARACTER_EDITOR`, `0x10002420`)

- Source: `sd1_source/CHARACTER_EDITOR/CHARACTER_EDITOR.cpp:489-510`.
- Evidence: `10002420.asm` `wsprintfA(suffix, "%slg", findData.cFileName)` without bounds (0x10002555 etc); `itemText = suffix + nameLength + 1` with `nameLength=strlen(m_values[1])`; `FileName[256]` also built with `wsprintfA("%s_*.d", m_values[1])` unchecked.
- Effect: long filename/name (`MAX_PATH` + "lg", or `m_values[1]` >259) overflows stack `suffix`, makes `itemText` point outside buffer; stock names short (latent).
- Reconstruction status: fixed in develop (2027-01-02): Bound dialog pattern and suffix formatting with `_snprintf` and clamp itemText offset within `suffix`; long names cannot overflow stack buffers; tests: group5_test_character_editor.cpp (`character_dialog_list_bounds_long_names`); CHARACTER_EDITOR exit=0.

### 191. `PLAYER::DeserializeData` uses uninitialized `experience` when `m_rankNum <= -1` (`CHARACTER_EDITOR`, `0x10003EF0`)

- Source: `sd1_source/CHARACTER_EDITOR/entity_data.cpp:162-176`.
- Evidence: `10003EF0.asm` computes `edi = rankNum+1` (`[ebx+1CCh]+1`), `test edi,edi; jle 0x1000404A` at 0x10004018..1a. Before loop, local `nextExperience`/`arg_0`=0xBB8 (3000) at 0x10003f6c and `mov ebp,[esp+arg_0]` at 0x10003ff4; skipped path stores `m_nextRank=ebp` at 0x1000404b. Source `int experience;` is uninitialized if loop zero-trip (C++ UB), but the shipped binary deterministically stores 0xBB8 (3000), not arbitrary stack garbage.
- Effect: source-level UB on corrupted/edge `.mtx` with rankNum <= -1; actual ref value is 3000 (same caveat as entry #23); stock rank >=1.
- Reconstruction status: fixed in develop (2027-01-02): Initialize DeserializeData local `experience` to 3000 so zero-trip rank loop (`m_rankNum <= -1`) stores the deterministic reference default 3000 instead of 0/UB; tests: group5_test_character_editor.cpp (`character_deserialize_negative_rank_uses_default_experience`); CHARACTER_EDITOR exit=0.

### 192. FLAG destructor dereferences `m_handle == -1` after failed `Init` (`FLAG`, `0x10001180`)

- Source: `sd1_source/FLAG/FLAG.h:129-138`; `sd1_source/FLAG/a_core.cpp:25-32,77-87`.
- Evidence: `10001000.asm` 0x1000103a stores `m_handle=-1` (`+0x10`); `100011E0.asm` early returns for null api/service before mesh creation/handle store at 0x10001389; `10001180.asm` 0x10001184 loads `[esi+10h]`, 0x1000118d tests only nonzero, 0x10001191 dereferences `[edi+8]`; `LAYER::CreateEntity` deletes entity when `Init` returns 0 (`g09_layer.cpp:635-637`).
- Effect: failed `FLAG::Init` → destructor treats `-1` as `FLAG_MESH*`, dereferences `0xFFFFFFFF+8` → access violation.
- Reconstruction status: fixed in develop (2027-01-02): destructor skips cleanup when m_handle is non-positive, so failed Init with sentinel -1 is safe; tests: group3_flag (destructor_handles_uninitialized_handle); build.ps1 -Target FLAG: OK.

### 193. FLAG uses scalar `delete` on `new[]` arrays (`FLAG`, `0x100015F0` / `0x10001180`)

- Source: `sd1_source/FLAG/FLAG.h:134-135`; `sd1_source/FLAG/a_core.cpp:232-243`.
- Evidence: `100015F0.asm` allocates arrays with `??2@YAPAXI@Z` (0x1000164d/667) and frees old pointers with scalar `??3@YAXPAX@Z` (0x10001643/65d); destructor also scalar-deletes `faces`/`vertices` (0x10001195/19e); source uses `new FLAG_FACE[...]`/`new FLAG_VERTEX[...]`.
- Effect: formal C++ UB/mismatched `new[]`/`delete`; VC6 POD arrays do not use cookies so observed effect is benign.
- Reconstruction status: fixed in develop (2027-01-02): faces/vertices allocated with new[] are released with delete[] in destructor and RebuildMesh; tests: group3_flag (allocations_are_checked_and_freed); build.ps1 -Target FLAG: OK.

### 194. `FLAG::ProcessMessage` reads payload without length check (`FLAG`, `0x10003530`)

- Source: `sd1_source/FLAG/a_core.cpp:743-803` (769-787).
- Evidence: `10003530.asm` checks only `pData`; case `'K'` at 0x10003602..05 reads `word` from payload (`mov ax,[eax]`) and case `'L'` at 0x10003631 reads `float` (`mov eax,[eax]`) without checking packet size/`MESSAGE_HEAD.id`.
- Effect: malformed/short `MSG_ENGINE_SET_PARAMETER` packet causes OOB read by up to 4 bytes; normal senders supply enough data (latent robustness).
- Reconstruction status: fixed in develop (2027-01-02): no ABI change: `FLAG::ProcessMessage` uses the packet size already carried in `MESSAGE_HEAD.id` (as other modules do) to subtract the header and validate available payload bytes before reading the command byte, `K` word and `L` float; legacy direct calls with zero `id` keep old behavior; tests: group9_flag (`group9_flag_process_message_rejects_short_payloads`); FLAG OK.

### 195. `FLAG::Init` does not check `new` results (`FLAG`, `0x100011E0`)

- Source: `sd1_source/FLAG/a_core.cpp:122-134`.
- Evidence: `100011E0.asm` calls `??2@YAPAXI@Z` at 0x1000136a (mesh), 0x1000138c (faces), 0x1000139d (vertices) with no `test eax` before `memset(mesh,...)`, `mesh->faces=faces`, `mesh->vertices=vertices`.
- Effect: allocation failure causes NULL deref/write during Init; normal memory conditions safe.
- Reconstruction status: fixed in develop (2027-01-02): checked mesh/faces/vertices new results in Init, cleaning up prior allocations and leaving m_handle unset on failure; tests: group3_flag (allocations_are_checked_and_freed); build.ps1 -Target FLAG: OK.

### 196. `TWN_FONTOMS::LoadActions` dereferences NULL `FindField("name")` when no sentinel record (`twn_fontoms`, `0x100023D0`)

- Source: `sd1_source/twn_fontoms/c_twn.cpp:441-470`.
- Evidence: `100023D0.asm` 0x10002cbb calls `FindField("name")`, moves eax→edi, then 0x10002cc2..cc7 runs `repne scasb` (strlen) without `test eax`; if record exceeds `m_recordCount` or lacks `name`, `FindField` returns NULL (`a_base.cpp:187-203`); loop has no explicit sentinel-before-record check. Shipped `Chicken.idf` has 14 records, last `name="0"` (6 columns).
- Effect: missing/truncated IDF or missing `name="0"` sentinel crashes in `strlen(NULL)`/`strcmp`; separate `"speed"` NULL issue is already #64.
- Reconstruction status: fixed in develop (2027-01-02): Check `FindField("name")`, start_action and end_action for null; break on missing record/name and skip missing optional fields instead of dereferencing NULL; tests: group5_test_twn_fontoms.cpp (`twn_load_actions_missing_name_and_sentinel`); twn_fontoms built OK.


### 197. `TWN_FONTOMS::Init` continues with uninitialized `m_actions` when action IDF fails to open (`twn_fontoms`, `0x100016E0` / `0x100023D0`)

- Source: `sd1_source/twn_fontoms/c_twn.cpp:35-41,43-90,398-473`.
- Evidence: `100016E0.asm` 0x10001757 calls `LoadActions` without checking result; `100023D0.asm` Open test at 0x10002c96 jumps to 0x10002df1 (epilogue) skipping `memset(m_actions)` at 0x10002ca4..cb1; ctor empty (`c_twn.cpp:35-37`), base ctor doesn't zero `m_actions`.
- Effect: failed Open leaves `m_actions` garbage while Init returns 1; after `MSG_CHARACTER_CONFIGURE` sets `m_active=1`, Execute uses random action start/end/speed → corrupt animation/OOB-like frames.
- Reconstruction status: fixed in develop (2027-01-02): Zero `m_actions` in the constructor and at the start of LoadActions before opening the IDF so a failed open cannot leave garbage actions; tests: group5_test_twn_fontoms.cpp (`twn_load_actions_missing_file_zeroes_actions`); twn_fontoms exit=0.

### 198. `TWN_FONTOMS::ProcessMessage` does not check `m_target` (`twn_fontoms`, `0x10001890`)

- Source: `sd1_source/twn_fontoms/c_twn.cpp:100-116`.
- Evidence: `10001890.asm` checks only `pData` at 0x10001897; loads `m_target` from `[ecx+22420h]` and unconditionally writes `[esi+140/144/148h]` at 0x100018f6/905/90f. Init returns 1 only with non-null target, but external model deletion (or direct ProcessMessage before Init) leaves NULL.
- Effect: `m_target == NULL` on `MSG_CHARACTER_CONFIGURE` causes null deref; low/defensive in normal lifecycle.
- Reconstruction status: fixed in develop (2027-01-02): Guard `MSG_CHARACTER_CONFIGURE` against a null `m_target` before writing its position; tests: group5_test_twn_fontoms.cpp (`twn_process_message_missing_target`); twn_fontoms exit=0.

### 199. `TWN_FONTOMS::CheckZombi`/`CheckMan` do not check `GetEntity` result (`twn_fontoms`, `0x10001930` / `0x10001AD0`)

- Source: `sd1_source/twn_fontoms/c_twn.cpp:132-164,175-208`.
- Evidence: `10001930.asm`/`10001AD0.asm` call `GetEntity` at 0x10001977/1b17, then immediately read `[ebx+140h]` (`target->m_pos.x`) at 0x1000198b/1b2b without `test eax`.
- Effect: if entity disappears between FindEntityByName/SelectNextEntity and GetEntity, NULL deref.
- Reconstruction status: fixed in develop (2027-01-02): Check `GetEntity` results in CheckZombi and CheckMan before reading target position/direction fields; tests: group5_test_twn_fontoms.cpp (`twn_target_queries_ignore_missing_entity`); twn_fontoms exit=0.

### 200. TWN_FONTOMS `IDF::Open` does not close handle on `ReadHeader`/`LoadIndex` failure (`twn_fontoms`, `0x100011D0`)

- Source: `sd1_source/twn_fontoms/a_base.cpp:71-86`.
- Evidence: `100011C0.asm` entry `0x100011d0`: CreateFile 0x100011eb stores `[ebx+221A0h]`; ReadHeader failure at 0x10001205 returns at 0x1000120e without Close/free; LoadIndex failure 0x10001215 returns at 0x1000121e without Close/free; `Close` (`sub_10001270`, `10001270.asm`) only later from destructor/explicit call; `if (m_hFile)` is true for `-1`.
- Effect: failed Open retains handle and partial allocations until Close/destructor; repeated `Open` on same `IDF` overwrites handle without closing old one → leak; `CloseHandle(-1)` on invalid handle is harmless but wrong check.
- Reconstruction status: fixed in develop (2027-01-02): IDF::Open closes previous handle and calls Close on ReadHeader/LoadIndex failure, normalizes INVALID_HANDLE_VALUE to 0, bounds filename copy, rejects negative record indices, updates m_currentRecord on cache hits and validates FindField load; `LoadIndex` now checks `LoadRecord(record)` result and `m_fieldCount != 0`, freeing partial `m_offsets`/`m_keys` on failure; tests: group5_test_twn_fontoms.cpp (`twn_idf_open_failure_releases_handle`, including truncated/empty-record IDF cases); twn_fontoms built OK.


### 201. WS_EDITSTRING `Realize`/`AdjustScroll` overflow `visibleText[0x200]` (`WS_EDITSTRING`, `0x100012F0` / `0x10001AE0`)

- Source: `sd1_source/WS_EDITSTRING/WS_EDITSTRING.cpp:135-138,291-306`; `WS_EDITSTRING.h` (`m_text[0x1000]`, `m_limit` default `sizeof(m_text)=0x1000`).
- Evidence: `100012F0.asm` 0x10001500/506 load `m_scroll`/`m_cursor`; 0x1000150c `sub ecx,eax`; 0x1000151c `call _strncpy` into stack `visibleText` without clamping to 0x200; `10001AE0.asm` 0x10001b3b same. `m_cursor` can reach 4095; `VK_END` sets `m_cursor=strlen(m_text)` then calls AdjustScroll, which first copies `cursor-scroll` bytes before scrolling.
- Effect: stack overflow and NUL write past `visibleText` when `cursor-scroll >= 512` (long text + wide enough edit rect or END/SetText); high.
- Reconstruction status: fixed in develop (2027-01-02): clamped visibleText copy length to [0, WS_EDITSTRING_VISIBLE_TEXT_CAPACITY-1] in Realize and AdjustScroll; tests: group3_ws_editstring (scroll_copy_is_clamped); build.ps1 -Target WS_EDITSTRING: OK.

### 202. WS_EDITSTRING `SET_STRING` copies unbounded length into `m_text[0x1000]` (`WS_EDITSTRING`, `0x100016D0`)

- Source: `sd1_source/WS_EDITSTRING/WS_EDITSTRING.cpp:249-261`.
- Evidence: `100016D0.asm` reads `length` from payload, `0x10001966 call _strncpy`, 0x1000196f `mov [edi+ebp+8Ch],bl` (`m_text[length]=0`) without upper/lower clamp; `m_text` at `+0x8C` size 0x1000.
- Effect: `length >= 0x1000` overflows `m_text` into `m_scroll/m_cursor/...` (at 0x1000 one NUL byte hits `m_scroll`); negative `long` → huge `size_t` copy crash/overflow; high.
- `WS_SPIN` forwards `long textLength = cursor.PeekWord()` into `MSG_XWINDOWS_SET_STRING` (`"s", textLength, text`) toward its `m_edit` (`sd1_source/WS_SPIN/WS_SPIN.cpp:156-166`); reference `ref/rea/ida/WS_SPIN/asm/100015A0.asm` `0x100018ed..0x10001918` passes the original 32-bit length to `WS_EDITSTRING`, which then performs the unbounded `_strncpy`/`m_text[length] = 0` above (`ref/rea/ida/WS_EDITSTRING/asm/100016D0.asm:203-211` `0x10001959..0x1000196f`).
- Reconstruction status: fixed in develop (2027-01-02): clamped SET_STRING length to m_text capacity (and negative to zero) before strncpy/terminator; SPIN now clamps negative forwarded length; tests: group3_ws_editstring (set_string_and_text_lengths_are_clamped), group3_ws_spin (forwards_clamped_string_length); build.ps1 targets WS_EDITSTRING, WS_SPIN: OK.

### 203. WS_EDITSTRING `InsertChar` trusts `m_limit` above `m_text` capacity (`WS_EDITSTRING`, `0x10001BC0` / `0x100016D0`)

- Source: `sd1_source/WS_EDITSTRING/WS_EDITSTRING.cpp:191-197,347-366`.
- Evidence: `100016D0.asm` SET_PARAMETER case 0x1000184e writes `m_limit`, 0x1000185b sets 0x1000 only when negative (`test/jge`); `10001BC0.asm` 0x10001c3b compares `length` with `m_limit-1` and writes `m_text[length]`/`[length+1]`; no upper clamp to 0x1000.
- Effect: `m_limit > 0x1000` allows appending past `m_text` (e.g. `m_limit=0x1001`, length 4095 writes terminator at m_text[4096]); corrupts `m_scroll`/following fields.
- Reconstruction status: fixed in develop (2027-01-02): clamped m_limit above WS_EDITSTRING_TEXT_CAPACITY in SET_PARAMETER and enforced effective capacity in InsertChar; tests: group3_ws_editstring (limit_and_insert_do_not_exceed_text_capacity); build.ps1 -Target WS_EDITSTRING: OK.

### 204. WS_EDITSTRING `Layout` dereferences null `g_widget` when flags bit 4 (`WS_EDITSTRING`, `0x100015A0`)

- Source: `sd1_source/WS_EDITSTRING/WS_EDITSTRING.cpp:150-162` (line 161); `Init` line 61.
- Evidence: `100015A0.asm` 0x100015ae/15b4 checks `g_widget` only for flags&0x80 branch; 0x100015f2 `mov ecx,[ecx+1314h]` when flags&4 without test; `10001170.asm` Init calls `GetFont(0)` and ignores failure.
- Effect: `GetFont(0)` returns NULL and flags&4 → null deref in Layout (layout math); low.
- Reconstruction status: fixed in develop (2027-01-02): verified Layout only reads g_widget under null checks, including flags bit 4; test initializes with GetFont(0)==NULL and lays out flags 0x84; tests: group3_ws_editstring (init_and_layout_fields_are_initialized); build.ps1 -Target WS_EDITSTRING: OK.

### 205. LIGHTNING `DrawThunder` swaps x/y of second flash-triangle vertex (`Lightning`, `0x10002010`)

- Source: `sd1_source/Lightning/b_lightning.cpp:373-380`; `LIGHTNING.h` `m_rect`.
- Evidence: `10002010.asm` first triangle uses Windows `RECT` fields `[eax+30h]`=left, `[eax+34h]`=top, `[eax+38h]`=right, `[eax+3Ch]`=bottom (0x10002075/2087/20be/20f4); second triangle third vertex uses `0x100021c1 fild [eax+34h]` (top) for x and `0x100021dc fild [eax+30h]` (left) for y; swap is confirmed.
- Effect: visual only when `left != top`; origin-aligned viewport (`left==top==0`) unchanged; low severity.
- Reconstruction status: fixed in develop (2027-01-02): Use m_rect.left/m_rect.top (not swapped top/left) for second flash triangle third vertex; tests: group4_test_lightning.cpp lightning_draw_thunder_second_triangle_uses_left_top; Lightning OK (build.ps1 -Target Lightning).

### 206. LIGHTNING `Realize` reads `m_points[m_progress + 2]` while clamped to `m_pointCount` (`Lightning`, `0x10001400`)

- Source: `sd1_source/Lightning/b_lightning.cpp:132-150` (line 144); `LIGHTNING.h` `m_points[128]`.
- Evidence: `10001400.asm` 0x10001586 `mov ecx,[esi+170h]` (`m_progress`), 0x1000158f `add ecx,22h` (base `m_points[0]` 0x180 /4 /3 =32, +2 =34), 0x100015a4 `lea ecx,[ecx+ecx*2]`, 0x100015b7 `lea edx,[esi+ecx*4]`; clamp at source lines 113-116 sets progress=pointCount; AddSegment increments pointCount after writing `m_points[pointCount]` (max 128 due vertex/triangle cursor guard).
- Effect: at strike end reads two stale/uninitialized points (`m_points[count+2]`), and at count=128 reads `m_points[130]` (24 bytes past array into `m_vertices`); wrong light position, no crash; low-medium visual/data bug.
- Reconstruction status: fixed in develop (2027-01-02): Clamp the quad point index to the last valid m_points entry and handle zero point count instead of reading m_points[progress+2] out of bounds; tests: group4_test_lightning.cpp lightning_realize_clamps_point_index_and_checks_light; Lightning OK (build.ps1 -Target Lightning).

### 207. LIGHTNING destructor reads uninitialized `m_handle`/`m_service` after failed `Init` (`Lightning`, `0x100011A0`)

- Source: `sd1_source/Lightning/b_lightning.cpp:14-18,20-61`; `Lightning/LIGHTNING.h:56-90`.
- Evidence: `10001000.asm` (base ctor) writes only base fields (`+10h` handle=-1 at 0x1000103a), not derived `+15Ch` (`LIGHTNING::m_handle`) or `+0C7A4h` (`m_service`); `100011D0.asm` writes `+15Ch=-1` only at 0x10001304 after all checks; `100011A0.asm` 0x100011a3 reads `[esi+15Ch]`, 0x100011b1 `jl`, 0x100011b3 reads `[esi+0C7A4h]`, 0x100011bc calls `[edx+9Ch]` (`RemoveLight`).
- Effect: failed Init (null api/service/view/sound/texture) → engine deletes entity → destructor reads garbage handle and service pointer; if handle>=0, virtual call through garbage/null `m_service` crashes.
- Reconstruction status: fixed in develop (2027-01-02): Add LIGHTNING constructor initializing handle/service/view/sound/state and guard destructor RemoveLight with m_service check; tests: group4_test_lightning.cpp lightning_failed_init_destructor_is_safe; Lightning OK (build.ps1 -Target Lightning).

### 208. LIGHTNING `Realize` does not check `GetLight` result (`Lightning`, `0x10001400`)

- Source: `sd1_source/Lightning/b_lightning.cpp:135-151`.
- Evidence: `10001400.asm` 0x10001580 `call [edx+0A0h]` (`GetLight`), then 0x10001586.. uses `eax` as `LIGHTNING_QUAD*` (`mov [eax+8],edi`, `mov [eax+30h],40400000h`, etc.) without `test eax`.
- Effect: if light service returns NULL, null deref; low robustness.
- Reconstruction status: fixed in develop (2027-01-02): Check GetLight result before writing quad fields; tests: group4_test_lightning.cpp lightning_realize_clamps_point_index_and_checks_light; Lightning OK (build.ps1 -Target Lightning).

### 209. Rain `Init`/`Execute` do not check `m_sea` for NULL (`Rain`, `0x100011F0` / `0x10001B50`)

- Source: `sd1_source/Rain/b_rain.cpp:44-46,240-242`; `sd1_source/ENGINE/g09_layer.cpp:618,621,636`.
- Evidence: `100011F0.asm` FindEntityByName/cmp -1; GetEntity result stored `[esi+60C4h]` (`m_sea`) with no `test`; `10001B50.asm` 0x10001cf9 loads `[esi+60C4h]` and calls `WaveHeight` with no NULL branch. `Rain::Init` returns `-1` when the `sea` entity is missing, but the BOOL/dword return is truthy to ENGINE, which treats `Init` as successful (`0x100012ad cmp -1`, `0x100012b0 jnz`, `0x100012b2 or eax,eax`, `0x100012b9 retn`); `m_sea`/textures remain uninitialized and `Execute` dereferences `m_sea->WaveHeight`.
- Effect: if sea id resolves but GetEntity returns NULL, or when the `sea` entity is missing and `Init` returns -1 (treated as success), Execute crashes in splash spawn loop; low robustness.
- Reconstruction status: fixed in develop (2027-01-02): `Init` returns failure (0) when the sea entity is missing or resolves to null; `Execute` skips null sea/API/view safely and `Realize` guards missing service/view/API; tests: group9_rain (`group9_rain_init_rejects_missing_sea_and_execute_is_null_safe`); Rain OK.

### 210. RAIN `Execute` compaction loops skip the element moved from the end (`Rain`, `0x10001B50`)

- Source: `sd1_source/Rain/b_rain.cpp:248-265`.
- Evidence: `10001B50.asm` drop loop copy last→i and `dec [count]` (0x10001c4c) then `inc` loop index without `--`; splash loop same (0x10001d4e/1db6 etc.).
- Effect: newly swapped element is not tested in the same frame; expired/dropped item remains one extra frame (or until index reaches it); minor visual/logic bug.
- Reconstruction status: fixed in develop (2027-01-02): Keep the compaction index on removed drops/splashes so the element moved from the end is tested in the same frame; tests: group4_test_rain.cpp rain_execute_compaction_rechecks_swapped_element; Rain OK (build.ps1 -Target Rain).

### 211. `BLOOD::ProcessMessage` does not check `realloc`/`new` results (`Blood`, `0x100011E0`)

- Source: `sd1_source/Blood/BLOOD.cpp:65-86`.
- Evidence: `100011E0.asm` 0x10001227 `call _realloc`, 0x10001231 stores result directly `[esi+8Ch]` with no test (old pointer lost on failure); 0x10001237 `call ??2`, 0x1000123f `test eax; jz 0x10001263` only guards constructor call, 0x10001263 `xor eax,eax` and 0x10001271 stores NULL into `m_items[m_count]`; then `Spawn`/`Realize` dereference `m_items[m_count]`.
- Effect: on `realloc` failure `m_items==NULL` then write `[edx+ecx*4]` / OOB crash and old allocation leaks; on `new` failure NULL item stored, next Spawn/Realize crashes.
- Reconstruction status: fixed in develop (2027-01-02): ProcessMessage checks realloc and new results before overwriting m_items or storing a null item; tests: test/behavior/group2_test_blood.cpp (blood_process_message_allocates_item_and_guards_null); allocation-failure injection not available in the CRT, failure branches verified by code inspection/build; Blood OK.

### 212. WS_SPIN horizontal layout overwrites left button label and never labels right button (`WS_SPIN`, `0x100012C0`)

- Source: `sd1_source/WS_SPIN/WS_SPIN.cpp:98-113` (line 110).
- Evidence: `100012C0.asm` 0x100014a8 `mov edx,[esi+98h]` (`m_btnLeft`) for `"^"`; 0x1000153c `mov edx,[esi+98h]` again for `"&"`; right button is `+9Ch` (used in vertical branch 0x10001405). Second button rect passes `[esi+9Ch]` at 0x10001508, but string goes to left.
- Effect: horizontal spin buttons both show `&` on left (right unlabeled); medium-low UI defect.
- Reconstruction status: fixed in develop (2027-01-02): Layout now sends the "&" label to m_btnRight instead of m_btnLeft; tests: group3_ws_spin (layout_labels_right_button_and_geometry); build.ps1 -Target WS_SPIN: OK.

### 213. WS_SPIN `0x400` `editRect.bottom` uses `+gap` instead of `-gap` (`WS_SPIN`, `0x100012C0`)

- Source: `sd1_source/WS_SPIN/WS_SPIN.cpp:112`.
- Evidence: `100012C0.asm` 0x100014bb `fld var_18; fadd gap` computes upper button bottom; 0x1000154f `fld [esp+var_14]` (buttonRect.top of lower button), 0x10001553 `fadd gap`, 0x1000155c `fstp [var_8]` (editRect.bottom). Symmetry with vertical branch (`fsub gap` at 0x1000141c) requires subtract.
- Effect: edit box overlaps lower button by one gap and bottom bound is `2*gap` too low; low UI geometry defect.
- Reconstruction status: fixed in develop (2027-01-02): 0x400 Layout computes editRect.bottom as buttonRect.top - gap; tests: group3_ws_spin (layout_labels_right_button_and_geometry); build.ps1 -Target WS_SPIN: OK.

### 214. WS_SPIN `Init` does not check failed child-button creation (`WS_SPIN`, `0x10001120`)

- Source: `sd1_source/WS_SPIN/WS_SPIN.cpp:46-50`.
- Evidence: `10001120.asm` calls `CreateEntityDefault("ws_button",...)` twice without checking result; then sends `SET_NOTIFY_TARGET`/Layout messages with returned handle (possibly `-1`).
- Effect: failed button creation causes messages/work on invalid handle; low robustness.
- Reconstruction status: fixed in develop (2027-01-02): Init checks both CreateEntityDefault button handles, deletes any created sibling and returns 0 on failure; tests: group3_ws_spin (initializes_fields_and_checks_child_creation); build.ps1 -Target WS_SPIN: OK.

### 215. `FIRE::Init` rejects every fresh entity because `m_handle` is initialized to `-1` and never loaded (`FIRE`, `0x10001180`)

- Source: `sd1_source/FIRE/FIRE.cpp:8-15,60-72`; `FIRE.h:21-35`.
- Evidence: `10001000.asm` 0x1000103a `mov dword ptr [edx+10h],0FFFFFFFFh`; `10001150.asm` CreateEntity `new 0x880` + ctor; `10001180.asm` Init: 0x100011be `mov eax,[esi+10h]`; 0x100011c1 `mov [esi+0Ch],11h`; 0x100011c8 `cmp eax,-1`; 0x100011cd `xor eax,eax; retn 4`; no write to `+10h` anywhere in module. `LAYER::CreateEntity` (`g09_layer.cpp:635-637`) deletes entity when `Init` returns 0; `exp_piece.cpp:73,154` creates `"fire"` via `CreateEntityDefault`/`CreateEntity_By_LogicName`.
- Effect: every `"fire"` entity fails Init and is deleted; fire effect never appears in shipped game (high).
- Reconstruction status: fixed in develop (2027-01-02): Load the fire texture (`fire.tf`) into `m_handle` in FIRE::Init before rejecting `m_handle == -1`, so fresh fire entities initialize; tests: group5_test_fire.cpp (`fire_init_loads_texture_handle`); FIRE exit=0.

### 216. FLY destructor uses uninitialized cleanup fields after failed `Init` (`Fly`, `0x10001180`)

- Source: `sd1_source/Fly/Fly.h:25-29`; `sd1_source/Fly/Fly.cpp:60-87`.
- Evidence: base ctor `10001000.asm` only sets base fields (`+10h` handle=-1); `100011C0.asm` Init sets `+160h` (`m_count`)=0 only at 0x10001278 after all resource checks; `10001180.asm` deleting destructor 0x10001183 `mov eax,[esi+160h]`, 0x1000118f `test eax,eax; jle`, 0x10001193 `mov ecx,[esi+474h]` (`m_particleService`), 0x1000119e `call [edx+0Ch]`.
- Effect: any early `Init` failure → engine deletes entity → destructor reads garbage `m_count`; if >0 calls `ControlSound` through garbage/null `m_particleService` → crash.
- Reconstruction status: fixed in develop (2027-01-02): added FLY constructor initializing sound/particle/API fields and guarded destructor ControlSound with m_count > 0 && m_particleService; tests: group3_fly (failed_init_destructor_is_safe); build.ps1 -Target Fly: OK.

### 217. FLY particle initialization copies `m_pos.x` into x/y/z (`Fly`, `0x10001380`)

- Source: `sd1_source/Fly/Fly.cpp:136-138`.
- Evidence: `10001380.asm` 0x100013fe, 0x10001407, 0x1000140f all load `[esi+140h]` (`m_pos.x`, see writes +140/+144/+148 at 0x100013c6/13dd) and store to `[edi-4]`, `[edi]`, `[edi+4]`.
- Effect: initial 32 particles all placed at `(x,x,x)` instead of `(x,y,z)` until Execute recomputes them; visual glitch.
- Reconstruction status: fixed in develop (2027-01-02): particle initialization uses m_pos.x/y/z for x/y/z respectively; tests: group3_fly (particles_and_sound_use_full_position); build.ps1 -Target Fly: OK.

### 218. FLY sound position uses z twice (`Fly`, `0x10001472` / `0x1000155b`)

- Source: `sd1_source/Fly/Fly.cpp:148,179`.
- Evidence: `10001380.asm` 0x10001472/147c/1490 load `[esi+140h]` (x), `[esi+148h]` (z), `[esi+148h]` (z) into `CVECTOR`; `100014C0.asm` 0x1000155b/1565/1579 repeat x,z,z.
- Effect: 3D sound position (`PlaySoundByName("fly", centre.v, 1)`) has z in y; wrong vertical placement if sound backend uses y; low.
- Reconstruction status: fixed in develop (2027-01-02): sound centre vectors use (m_pos.x, m_pos.y, m_pos.z) in ProcessMessage and Execute; tests: group3_fly (particles_and_sound_use_full_position); build.ps1 -Target Fly: OK.

### 219. `LOCALIZED_PATH::GetPoint` scales both coordinates by `scaleX` (`MAP`, `0x1000ED50`)

- Source: `sd1_source/MAP/2_path.cpp:218-224`: after `sscanf("%d,%d")`, both `out[0]` and `out[1]` are multiplied by `scaleX`; `scaleY` is unused.
- Reference `ref/rea/ida/MAP/asm/1000ED50.asm` (`0x1000ee5d..0x1000ee7e`): both `fmul` instructions use `[esp+414h+arg_C]` (`scaleX`, argument slot +0x10); `arg_10` (`scaleY`) is never read. Caller `10_cmainmap2.cpp:63` passes `g_uiScaleX, g_uiScaleY`, so the map Y position is wrong whenever the scale factors differ. Same defect shape as #7, but a distinct function/module.
- Reconstruction status: fixed in develop (2027-01-02): `LOCALIZED_PATH::GetPoint` scales `out[1]` by `scaleY` instead of `scaleX`; tests: test/behavior/group8_map_test.cpp (`group8_map_get_point_scales_y_with_scale_y`); MAP clean.

### 220. `SQC_QUAD::Setup` leaves faces uninitialized on failed texture load (`SQUAD_CONTROL`, `0x10001080`)

- Source: `sd1_source/SQUAD_CONTROL/b_quad.cpp:18-27` stores `m_service` before `if (texture < 0) return 0;`; `SQC_QUAD` ctor leaves `m_faces` uninitialized; `b2_quad_draw.cpp:4-9` checks only `m_service` and submits `&m_faces[0]`/`&m_faces[3]`.
- Reference `ref/rea/ida/SQUAD_CONTROL/asm/10001080.asm` (`0x10001088..0x1000109f`) stores `m_service` and returns 0 before the face-init loop; `100013B0.asm` (`0x100013b3..0x100013d8`) checks only `m_service` and calls `DrawProjectedTriangles` with the uninitialized faces and `m_texture`.
- Effect: a missing icon/flag/background texture makes the quad submit garbage geometry/UV/color with an invalid texture id. Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): Zero-initialize SQC_QUAD faces in constructor and on failed Setup, and skip Draw when service is missing or texture is invalid; tests: group4_test_squad.cpp squad_quad_setup_failure_initializes_faces_and_skips_draw; SQUAD_CONTROL OK (build.ps1 -Target SQUAD_CONTROL).

### 221. `SQC_COMMAND::SetText` unbounded `strcpy` into 0x20-byte text field (`SQUAD_CONTROL`, `0x10001580`)

- Source: `sd1_source/SQUAD_CONTROL/e_action.cpp:113-118` copies `g_actionText`/`g_commandText` (`SQUAD_TEXT_CAPACITY=0x80`) into `SQC_COMMAND::m_text[0x20]` (`SQUAD_CONTROL.h:186`).
- Reference `ref/rea/ida/SQUAD_CONTROL/asm/10001580.asm` (`0x1000158a..0x100015ab`) performs full-length `repne scasb`/`rep movsd`/`rep movsb` into `this+0x124` with no clamp; `m_textWidth` at +0x144 is the first corrupted field.
- Effect: localized command/action text longer than 31 chars corrupts adjacent object fields. Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): Bound SQC_COMMAND::SetText copies to SQUAD_CONTROL_TEXT_CAPACITY with guaranteed NUL terminator; tests: group4_test_squad.cpp squad_command_set_text_is_bounded; SQUAD_CONTROL OK (build.ps1 -Target SQUAD_CONTROL).

### 222. `IDF::Open`/`LoadIndex` leak the file handle and partial allocations on failure (`SQUAD_CONTROL`, `0x100036D0`/`0x100037D0`)

- Source: `sd1_source/SQUAD_CONTROL/h_idf.cpp:19-33,50-72`: `Open` stores `CreateFileA` in `m_hFile` and returns 0 on `ReadHeader`/`LoadIndex` failure without `CloseHandle` or freeing `m_offsets`/`m_keys`; if the first `malloc` in `LoadIndex` fails, the previously freed `m_keys` pointer is left dangling; if the second fails, `m_offsets` remains allocated.
- Reference `ref/rea/ida/SQUAD_CONTROL/asm/100036D0.asm` (`0x100036f4..0x10003720`) and `100037D0.asm` (`0x100037f9..0x1000382e`) have the same early returns.
- Remaining IDF paths (`sd1_source/SQUAD_CONTROL/h_idf.cpp:21-23,35-38,84-95`): `Close` calls `CloseHandle(-1)` after a failed open, and the `LoadRecord` cache-hit branch returns without updating `m_currentRecord`; reference `ref/rea/ida/SQUAD_CONTROL/asm/100038E0.asm` `0x10003933..0x100039c7` cache path versus the disk-path store at `0x10003a0e`. The `SQC_SHIP_DATA::Draw` undefined-return path is recorded in #429.
- Effect: a malformed/short IDF leaks the handle/allocation; the only caller (`f_shipdata.cpp:49`) does not call `Close()` when `Open()` returns 0; `CloseHandle(-1)` and stale `m_currentRecord` on cache hits. Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): Close handles/free allocations on IDF Open/LoadIndex failures, reject invalid handles in Close, bound filename copy, validate header/record reads, reject negative records, update m_currentRecord on cache hits; tests: group4_test_squad.cpp squad_idf_open_failure_cache_and_negative_records; SQUAD_CONTROL OK (build.ps1 -Target SQUAD_CONTROL).

### 223. `TACTIC::LoadMap` leaks handle/texture slot and ignores short reads (`TOOLS_TACTIC`, `0x10004A30`)

- Source: `sd1_source/TOOLS_TACTIC/d_entity.cpp:431-462`: after `CreateFileA`, `texIndex < 0` (445-446) and `pixels == 0` (451-452) return without closing/releasing the texture slot; both `ReadFile` calls (455-456) ignore `bytesRead`, and `g_mapPixelDataSize` from the 20-byte DLT header is used without checking the pixel-buffer capacity.
- Reference `ref/rea/ida/TOOLS_TACTIC/asm/10004A30.asm:0x10004afc..0x10004b08` and `0x10004b2c..0x10004b36` confirm the early returns without cleanup; `0x10004b39..0x10004b63` confirms the unchecked reads and the single `CloseHandle` only on the success path.
- Effect: handle/texture-slot leak on missing map/texture and OOB write/partial texture load for a corrupt DLT header.
- Reconstruction status: fixed in develop (2027-01-02): LoadMap closes the file and releases texture slots on every failure path, checks header/pixel ReadFile byte counts, reads texture dimensions and `mipCount` from `GetTextureInfo`, and validates `g_mapPixelDataSize` against the overflow-safe full mip-chain capacity (`width x height` sum over `mipCount` levels, `mipCount > 0`); standard 256x256/6 = 174720-byte maps pass and 174721 is rejected; tests: group5_test_tools_tactic.cpp (`tactic_load_map_cleanup_and_bounds` includes the mip-chain accept/reject cases); TOOLS_TACTIC built OK.


### 224. `TACTIC::LoadTactic` has an unchecked backward extension scan, ignores short reads, and can overflow the path buffer (`TOOLS_TACTIC`, `0x10002DA0`)

- Source: `sd1_source/TOOLS_TACTIC/d_entity.cpp:344-354,394-397`: `strcpy(fileName, name)` and `sprintf(pathBuffer, "RESOURCE\\TACTICS\\%s", fileName)` can overflow the 256-byte buffers with a long filename; `fread(&m_save, sizeof(m_save), 1, file)` ignores its result; `while (pathBuffer[strlen(pathBuffer)-1] != '.') pathBuffer[strlen(pathBuffer)-1] = 0;` has no lower bound.
- Reference `ref/rea/ida/TOOLS_TACTIC/asm/10002DA0.asm`: `0x10002e13..0x10002e27` performs `fread` with no result test; `0x1000314b..0x1000317f` performs the unchecked backward `dec ecx`/`cmp [..],'.'` scan. For an existing extensionless file the loop strips the string to empty, then indexes `pathBuffer[-1]` and can loop indefinitely.
- Effect: stack overflow on a long tactic name, OOB read/write/hang on an empty/no-dot file, and stale/uninitialized `m_save` fields on a short file. Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): LoadTactic bounds fileName/path formatting, zeroes m_save and rejects short reads, and scans the extension with a lower bound so empty/extensionless names cannot underrun or hang; tests: group5_test_tools_tactic.cpp (`tactic_load_tactic_short_missing_extension_and_long_name`); TOOLS_TACTIC exit=0.

### 225. `XWINDOWS::MoveItem` updates the wrong `m_map` entry after shifting (`XWINDOWS`, `0x10003C10`)

- Source: `sd1_source/XWINDOWS/d_manager.cpp:191-203`: after shifting `m_items[index..m_count-2]` left, line 203 uses `m_map[m_items[index]->m_id] = m_count - 1` (the shifted next element) instead of `m_map[item->m_id]`.
- Reference `ref/rea/ida/XWINDOWS/asm/10003C10.asm` (`0x10003c84..0x10003ca6`): `0x10003c8a` stores `item` at `m_items[last]`, while `edi` still points to `m_items[index]`; `0x10003c91 mov eax,[edi]; 0x10003c9a mov eax,[eax+4]; 0x10003c9f mov [ecx+eax*4+88h], edx` writes the map entry of the shifted element.
- Effect: moving a non-last widget corrupts the id→slot map; later remove/move/dispatch by id addresses the wrong widget (for `[A,B,C]`, `m_map[B]` becomes 2 and `m_map[A]` stays 0). Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): MoveItem updates m_map[item->m_id] after shifting instead of the shifted next element's map entry; tests: group3_xwindows (move_item_updates_map); build.ps1 -Target XWINDOWS: OK.

### 226. `XWINDOWS::ProcessMessage(CREATE_WIDGET)` unbounded `strcpy` into `g_windowName[260]` (`XWINDOWS`, `0x10003980`)

- Source: `sd1_source/XWINDOWS/d_manager.cpp:80`: `strcpy(g_windowName, cursor.PeekText());` where `g_windowName` is `char[260]` (`d_manager.cpp:8`).
- Reference `ref/rea/ida/XWINDOWS/asm/10003980.asm` (`0x10003a1d..0x10003a42`) performs inline `repne scasb`/`rep movsd`/`rep movsb` of the payload string with no cap into `g_windowName` (`0x1000A984`).
- Effect: a long `CREATE_WIDGET` message overwrites adjacent globals. Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): bounded g_windowName copy with strncpy and explicit terminator; tests: group3_xwindows (window_name_is_bounded); build.ps1 -Target XWINDOWS: OK.

### 227. `FORT_CANNON::ApplyDamage` sends target events from `m_shots[explosionIndex]` instead of the selected `randomShotIndex` (`FORT_CANNON`, `0x10002870`)

- Source: `sd1_source/FORT_CANNON/b_cannon.cpp:767-784`: `randomShotIndex = rand() % m_shotCount` is used only for the first `MSG_ENGINE_SET_DATA` cloud-position event (lines 777-778); the following `MSG_FORT_FIND_TARGET` (`0xF0AA`) and yaw values use `m_shots[explosionIndex]` in an 8-iteration loop, regardless of `m_shotCount`.
- Reference `ref/rea/ida/FORT_CANNON/asm/10002870.asm` (`0x10002c31..0x10002ceb`): `edi` starts at `shot[0]+0x10` and advances by `0x68` for 8 iterations; `fld [edi]`/`[edi-8..-10]` feed the `0xF0AA` event, while `edx = rand() % m_shotCount` (`0x10002c4d..0x10002c53`) is used only for the `0x0E` cloud message (`0x10002c61..0x10002c82`).
- Effect: with `m_shotCount < 8`, slots beyond the last spawned shot are read uninitialized (garbage positions/yaw/pitch and target events); with more shots, cloud and target events refer to different shot records. Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): Use the selected randomShotIndex consistently for both cloud position and MSG_FORT_FIND_TARGET position/yaw in fort destruction events; tests: group4_test_fort_cannon.cpp fort_cannon_apply_damage_uses_selected_shot_for_explosion_events; FORT_CANNON OK (build.ps1 -Target FORT_CANNON).

### 228. `FORT_CANNON::SelectTarget` dereferences NULL `m_worldFort`/`m_pMarqueStates` (`FORT_CANNON`, `0x10002320`)

- Source: `sd1_source/FORT_CANNON/b_cannon.cpp:525-526,572-589`: `m_worldFort` is assigned only when a candidate is owned by `PLAYER_KIND_HUMAN`; when candidates exist without one, line 575 dereferences the NULL `m_worldFort->m_pointers.m_pMarqueStates`; line 582 indexes `marqueStates[ownFortIndex]` without checking `marqueStates`.
- Reference `ref/rea/ida/FORT_CANNON/asm/10002320.asm` (`0x100023f5..0x10002408`, `0x100025ab..0x100025f1`) confirms no NULL test before `mov eax,[eax+90h]` and `cmp [ebp+ebx*4],2`.
- Effect: access violation in fort targeting when the candidate set has no human-owned target or the marque-state pointer is NULL. Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): Guard NULL m_worldFort/m_pMarqueStates and target owner pointers during candidate filtering; tests: group4_test_fort_cannon.cpp fort_cannon_select_target_handles_null_world_and_marque_states; FORT_CANNON OK (build.ps1 -Target FORT_CANNON).

### 229. `SEA::Init`/`Execute` use uninitialized/stale `m_sunDir` and sky fields (`sea`, `0x100011A0`/`0x10002830`)

- Source: `sd1_source/sea/SEA.cpp:209-304` (`Init` never initializes `m_sunDir`, `m_skyColor`, `m_skySpecular`, `m_skyBrightArea`, `m_directColor`, then calls `Execute(1)` at line 296); `306-400` (`Execute` fills local `sunDir` from coordinator but computes `length`/`dir` from member `m_sunDir`, updates `m_sunDir = sunDir * 50` only when `alignment < 0.95f`); `688-691` (`Realize` normalizes `m_sunDir`).
- Reference `ref/rea/ida/sea/asm/100011A0.asm` has no writes to sky/direct offsets `+0x158/+0x164/+0x170/+0x17C` or `m_sunDir` `+0x38278..+0x38280`; `10002830.asm` loads the old `m_sunDir` at `0x10002b42..0x10002b4e`, compares alignment at `0x10002ba4 fcomp flt_1000A194` (0.95), branch `0x10002bb1`, and stores `sunDir*50` from `0x10002bb3`.
- Effect: first `Execute` reads indeterminate floats (potential sqrt/NaN/garbage alignment) and skips updating `m_sunDir` when alignment stays >= 0.95; if the coordinator is absent, `Realize` uses permanently uninitialized sun/sky values. Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): `Init` initializes sun direction, sky color/specular/brightness and direct color defaults; `Execute`/`Realize` guard zero sun length instead of producing NaN; tests: group9_sea (`group9_sea_init_initializes_sun_and_sky_fields`); SEA OK.

### 230. `SEA::ProcessMessage`/`Execute` update `m_islandHandle` before validating the island (`sea`, `0x10003040`/`0x10002830`)

- Source: `sd1_source/sea/SEA.cpp:354-375,500-518`: `m_islandHandle = islandHandle` is written before `GetEntity(islandHandle)`; if `GetEntity` returns NULL the function returns with the new handle and stale map/dimensions. In `Execute`, `new char[m_mapWidth*m_mapHeight]` can leave `m_pMap == NULL` after the old map is deleted, while `m_islandHandle` is already new; `Realize` then reads `m_pMap` without a NULL check (`782-793`). In `ProcessMessage`, `memset(m_pMap, 1, ...)` has no NULL check after `new`.
- Reference `ref/rea/ida/sea/asm/10002830.asm:0x10002a4e..0x10002a81` stores the handle before `GetEntity` and returns 0 on NULL; `0x10002ad9..0x10002b2c` deletes the old map and checks the new pointer. `10003040.asm:0x100031a6..0x1000327b` has the same pre-assignment and an unchecked `new`+`memset`.
- Effect: failed island lookup leaves a permanently mismatched handle (same handle is not retried) and failed allocation in `Execute` can null-dereference in `Realize`; `ProcessMessage` can crash in `memset(NULL)`. Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): `SEA::Execute` and `SEA::ProcessMessage` validate the island entity and allocate the new map before committing `m_islandHandle`/deleting the old map; `SEA::Realize` checks `m_pMap` before indexing it; tests: test/behavior/group8_sea_test.cpp (`group8_sea_process_message_keeps_handle_on_failed_island_lookup`, `group8_sea_process_message_validates_island_before_update`); sea clean.

### 231. `CSmokeContainer::Init` calls `api->GetLog()` before the NULL check (`Smoke`, `0x10002160`)

- Source: `sd1_source/Smoke/d_container.cpp:17-23`: `g_log = (LOG *)api->GetLog(); m_api = api; if (!api) return 0;`.
- Reference `ref/rea/ida/Smoke/asm/10002160.asm` (`0x10002163..0x10002184`): loads `arg_0` into `edi`, calls `[eax+30h]` (`GetLog`) with `ecx=edi`, then tests `edi`; the null return path is after the call.
- Effect: `Init(NULL)` crashes in `GetLog` instead of returning 0. Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): CSmokeContainer::Init validates api before calling api->GetLog(); tests: smoke_container_init_checks_null_api_before_get_log; Smoke built OK.

### 232. `CSmokeContainer::Execute` dereferences unchecked `m_coord` (`Smoke`, `0x10002400`)

- Source: `sd1_source/Smoke/d_container.cpp:31,119-123`: `m_coord` is obtained via `GetEntity(FindEntityByName("coordinator","coordinator"))`; `Init` returns 1 even on failure, and `Execute` calls `m_coord->GetFloat(1)`/`GetFloat(0)` with no NULL check.
- Reference `ref/rea/ida/Smoke/asm/10002400.asm` (`0x1000240b..0x10002424`) loads `[edi+16060h]` and calls `[eax+2Ch]` twice without testing; `10002160.asm:0x100021e8..0x100021fb` stores the lookup result at `+16060h` without validation before returning 1.
- Effect: NULL-pointer crash in `Execute` if the coordinator entity is missing. Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): CSmokeContainer::Execute returns 0 when m_coord is null; tests: smoke_container_execute_handles_missing_coordinator; Smoke built OK.

### 233. `WS_SLIDER::Execute` reads uninitialized rect/knob/drag state before `SET_RECT` (`WS_SLIDER`, `0x10001620`)

- Source: `sd1_source/WS_SLIDER/WS_SLIDER.cpp:26-70,158-177`: `Init` sets `m_drag=-1`, `m_value/min/max`, `m_ready=0`, but never initializes `m_rect`, `m_knobX`, or `m_dragOffset`; `Execute` calls `m_rect.IsInside`, then reads `m_dragOffset`/`m_knobX` without checking `m_ready`. `Draw` also reads `m_knobX` after `SET_RECT` until a `SetValue` occurs.
- Reference `ref/rea/ida/WS_SLIDER/asm/10001170.asm` (Init stores) and `10001620.asm` (`0x1000163c..0x10001670`) confirm the uninitialized reads. Because `m_drag` is initialized to -1, `TrackPoint`/`SetValue` are not reached from `Execute` before `SET_RECT`; the observable issue is undefined hit-testing and undefined `m_dragOffset`/knob reads.
- Effect: undefined hit-test/state when `Execute` runs before `MSG_XWINDOWS_SET_RECT (0x387)` and an uninitialized knob position in `Draw` before the first `SetValue`. Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): Initialize rect/fillRect/knob/drag/dragOffset/ready state in the constructor and Init, initialize knob at rect left on SET_RECT, and skip Execute until m_ready; tests: group5_test_ws_slider.cpp (`ws_slider_constructor_initializes_state`, `ws_slider_execute_before_rect_does_nothing`); WS_SLIDER exit=0.

### 234. `WS_SLIDER::TrackPoint`/`SetValue` divide by zero when `m_max == m_min` (`WS_SLIDER`, `0x100017C0`/`0x10001710`)

- Source: `sd1_source/WS_SLIDER/WS_SLIDER.cpp:203-249`: `TrackPoint` computes `halfStep = track / (float)range * 0.5f` before the `range ? range/10 : 1` fallback; `SetValue` line 215 divides by `(float)(m_max - m_min)` unconditionally; `Init` lines 57-60 set both bounds to 0.
- Reference `ref/rea/ida/WS_SLIDER/asm/100017C0.asm` (`0x10001814..0x1000185a`) performs `fdiv` at `0x1000184c` before the `jz` fallback at `0x1000185a`; `10001710.asm` (`0x1000174a..0x10001766`) has the unguarded `fidiv`.
- Effect: floating divide-by-zero/NaN/inf and undefined float→long conversion, producing invalid slider values/events when the range is empty. Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): Guard SetValue and TrackPoint against zero range and zero track width, placing the knob at rect left and avoiding float division by zero; tests: group5_test_ws_slider.cpp (`ws_slider_empty_range_does_not_divide_by_zero`); WS_SLIDER exit=0.

### 235. `WS_BUTTON::ProcessMessage(SET_STRING)` unbounded `strncpy`/`m_data[length]=0` (`WS_BUTTON`, `0x10001720`)

- Source: `sd1_source/WS_BUTTON/WS_BUTTON.cpp:325-332`: payload length is passed directly to `strncpy(m_data, ..., length)` and then used to write `m_data[length] = 0`; `m_data` is `char[0x1000]` (`WS_BUTTON.h:37`). Only `SET_TEXT` (lines 359-364) clamps to `sizeof(text)-1`.
- Reference `ref/rea/ida/WS_BUTTON/asm/10001720.asm` (`0x10001791..0x100017a7`) passes the length straight to `_strncpy` and stores the terminator at `m_data + length` with no bound or sign test. The sibling `SET_TEXT` path (`sd1_source/WS_BUTTON/WS_BUTTON.cpp:355-364`) accepts a negative length through the signed upper-bound-only clamp (`ref/rea/ida/WS_BUTTON/asm/10001720.asm` lines 109-126: `cmp edx,104h; jl`, `mov edx,103h`, `rep movsd/movsb`); #111 lists the same pattern.
- Effect: a long or negative `SET_STRING` message overflows widget fields/heap; a negative `SET_TEXT` length bypasses the clamp as in #111. Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): SET_STRING clamps negative/oversized lengths to m_data capacity; SET_TEXT negative length clamped to zero; tests: group3_ws_button (string_lengths_are_clamped); build.ps1 -Target WS_BUTTON: OK.

### 236. `WS_BUTTON::Execute` uses uninitialized `m_rect`/`m_repeatStep` before message-driven init (`WS_BUTTON`, `0x10001330`)

- Source: `sd1_source/WS_BUTTON/WS_BUTTON.cpp:68-109,152-167`: `Init` never initializes `m_rect` (`WS_BUTTON.h:50`) or `m_repeatStep` (`:44`); `Execute` calls `m_rect.IsInside` before checking `m_handle`/`m_ready`, then reads `m_repeatStep`. `m_ready` is set only by `SET_RECT`; `SET_FLAGS` initializes `m_repeatStep=0`.
- Reference `ref/rea/ida/WS_BUTTON/asm/100011F0.asm` and `10001330.asm:0x1000134d..0x10001372` confirm the uninitialized reads and check order. `m_flags` is initialized to 0 in `Init`, so an uninitialized `m_repeatStep` read before `SET_FLAGS` cannot emit a repeat event; the hit-test on `m_rect` is the main observable effect.
- Effect: undefined hit-test/state if `Execute` runs before `0x385/0x387/0x38A` messages and a formal uninitialized read of `m_repeatStep`. Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): constructor and Init initialize m_rect/m_repeatStep; Execute returns early until m_ready is set; tests: group3_ws_button (execute_before_set_rect_is_safe); build.ps1 -Target WS_BUTTON: OK.

### 237. `FIREPLACE2` destructor uses uninitialized `m_soundHandle` (`FirePlace2`, `0x100011A0`)

- Source: `sd1_source/FirePlace2/FIREPLACE2.cpp:64-72`: `if (m_soundHandle >= 0) m_soundService->ControlSound(m_soundHandle, 0);`; `Init` (`76-106`) never assigns `m_soundHandle` (`FIREPLACE2.h`, +0x16C), and early failure leaves `m_soundService`/`m_renderer` unwritten (and `m_firstNodeHandle`/`m_secondNodeHandle` unwritten as well).
- Reference `ref/rea/ida/FirePlace2/asm/100011A0.asm` (`0x100011a3..0x100011be`) reads `[esi+16Ch]` and calls through `[esi+1A0h]` without prior initialization; `10001200.asm` (`0x1000129e..0x100012d7`) confirms Init writes only `+15C/+160/+170/+188/+184/+18C/+181/+180/+174/+168/+164` and never `+16C` or `+194`.
- Effect: destructor reads indeterminate heap data; a non-negative value calls `ControlSound` with a garbage handle, and early Init failure can dereference an unwritten service pointer. Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): Added `FIREPLACE2` constructor initializing sound/light handles, pointers, and fields; destructor now checks service pointers before calls; tests: test_group1_fireplace2.cpp (`fireplace_destructor_handles_fresh_and_failed_init_objects`); FirePlace2 build.ps1 OK; group1_fireplace2 4 tests / 19 checks / 0 failures.

### 238. `FIREPLACE2::Execute` dereferences uninitialized `m_node` (`FirePlace2`, `0x10001880`)

- Source: `sd1_source/FirePlace2/FIREPLACE2.cpp:218-291,296-328`: `m_node` (+0x194) is assigned only when `m_renderer->AddLight()` returns `>= 0` (lines 275-285), but `m_ready=1` is set unconditionally (line 290), including the type-0x0D path that never assigns `m_node`; `Execute` lines 323-324 read/write `m_node->m_scale` when `m_fadeFrames > 0`.
- Reference `ref/rea/ida/FirePlace2/asm/10001610.asm` confirms the 0x0D path skips `+194`, the 0x0E failure branch `jl 0x10001868` still sets `m_ready=1` (`0x1000186d`), and `10001880.asm` (`0x100018b4..0x10001961`) loads `[esi+194h]` and dereferences `[edx+30h]` without a NULL test; `10001200.asm` does not initialize `+194`.
- Effect: indeterminate pointer dereference/access violation when `Execute` runs after type 0x0D or failed `AddLight`. Preserved to match `ref/`. The separate 0x0E `ProcessMessage` unchecked `GetLight` dereference is recorded in #408.
- Reconstruction status: fixed in develop (2027-01-02): `m_node` is initialized, cleared when no light is created, and `Execute` only updates `m_node->m_scale` when `m_node` is non-null; tests: test_group1_fireplace2.cpp (`fireplace_execute_tolerates_missing_node`); FirePlace2 build.ps1 OK; group1_fireplace2 4 tests / 19 checks / 0 failures.

### 239. Repeated `FIREPLACE2::ProcessMessage(0x0E)` overwrites `m_secondNodeHandle` without releasing the old light (`FirePlace2`, `0x10001610`)

- Source: `sd1_source/FirePlace2/FIREPLACE2.cpp:275-286`: each `MSG_ENGINE_SET_DATA (0x0E)` calls `m_renderer->AddLight()` and stores the result in `m_secondNodeHandle`; the previous handle is never passed to `RemoveLight`. The destructor only removes the last handle (`69-71`).
- Reference `ref/rea/ida/FirePlace2/asm/10001610.asm` (`0x10001773..0x1000178c`) calls `ResetLayerLights`, then `AddLight` and stores `+168h` with no `RemoveLight` of the previous handle; `100011A0.asm` (`0x100011da..0x100011ed`) frees only the final `+168h`. `ResetLayer` in `ENGINE/g10_render_cache.cpp:28-40` calls `FreeData()` but does not decrement `count` or clear `ids`, so old slots remain allocated.
- Effect: repeated 0x0E messages accumulate light entries/slots until capacity and leak all but the final one; preserved to match `ref/`.
- The identical repeated-`AddLight` leak in `Fakel2` is recorded in #517.
- Reconstruction status: fixed in develop (2027-01-02): Repeated `MSG_ENGINE_SET_DATA (0x0E)` now removes the previous second light handle before allocating a new one; tests: test_group1_fireplace2.cpp (`fireplace_repeated_set_data_releases_previous_light`); FirePlace2 build.ps1 OK; group1_fireplace2 4 tests / 19 checks / 0 failures.

### 240. `DIALOG_EDITOR` formats dialog path/status into fixed buffers without size limits (`DIALOG_EDITOR`, `0x10001390`/`0x100014F0`)

- Source: `sd1_source/DIALOG_EDITOR/DIALOG_EDITOR.cpp:136-146,194`: `wsprintfA(m_file, "%s.d", payloadText)` into `m_file[260]`, `wsprintfA(path, "resource\\ini\\dialogs\\%s", m_file)` into `path[260]`, and `wsprintfA(g_status, " [ %s ] ", m_file)` into `g_status[0x104]`.
- Reference `ref/rea/ida/DIALOG_EDITOR/asm/10001390.asm` (`0x1000140b`, `0x10001453`) and `100014F0.asm` (`0x100015d3`) call `wsprintfA` on the same fixed stack/global buffers without length checks.
- Effect: stack/global overflow for a long dialog filename/text; even a maximum-length filename plus the path prefix overflows `path`. Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): Replaced unbounded wsprintfA into m_file, path and g_status with bounded _snprintf and explicit NUL termination; tests: dialog_editor_file_and_status_formatting_is_bounded; DIALOG_EDITOR built OK.

### 241. `CANCLOUDS::Init` leaves `m_node` uninitialized when coordinator lookup fails (`CANCLOUDS`, `0x10001080`)

- Source: `sd1_source/CANCLOUDS/CANCLOUDS.cpp:26-28`: `m_node` (`CANCLOUDS.h:58`, +0x478) is assigned only when `FindEntityByName("coordinator","coordinator") >= 0`; `CreateEntity` allocates 0x47C bytes with `new` without zeroing and `Entity` ctor does not initialize it. `ProcessMessage` lines 107-114 test `if (m_node)` and dereference it.
- Reference `ref/rea/ida/CANCLOUDS/asm/10001080.asm` (`0x100010d5..0x100010f0`) skips the `[esi+478h]` store on negative id; `10001000.asm` allocates without zeroing; `100012C0.asm` tests/uses `[esi+478h]` in type 0x0E.
- Effect: indeterminate pointer read and possible crash/garbage wind lookup when the coordinator is unavailable. Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): Added constructor initializing `m_node` to null and reset lookup result before coordinator search, keeping `ProcessMessage` null-safe; tests: test_group1_canclouds.cpp (`canclouds_init_without_coordinator_initializes_node_and_wind`); CANCLOUDS build.ps1 OK; group1_canclouds 1 test / 8 checks / 0 failures.

### 242. `CANCLOUDS::Init` leaves `m_windX`/`m_windZ` uninitialized (`CANCLOUDS`, `0x10001080`)

- Source: `sd1_source/CANCLOUDS/CANCLOUDS.cpp:16-47` never initializes `m_windX`/`m_windZ` (+0x84/+0x88); `Execute` lines 208-210 integrate particles with `(m_windX + vx)` and `(m_windZ + vz)`. They are updated only in `ProcessMessage(0x0E)` when `m_node` is non-NULL.
- Reference `ref/rea/ida/CANCLOUDS/asm/10001080.asm` (`0x100010fb..0x10001174`) has no stores to `+84h/+88h`; `100013B0.asm` (`0x1000170c`, `0x1000175b`) loads them for particle integration.
- Effect: uninitialized wind values produce random drift/NaN motion when no coordinator wind update occurred. Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): Constructor initializes `m_windX`/`m_windZ` to zero so particle integration is deterministic without coordinator wind updates; tests: test_group1_canclouds.cpp (`canclouds_init_without_coordinator_initializes_node_and_wind`); CANCLOUDS build.ps1 OK; group1_canclouds 1 test / 8 checks / 0 failures.

### 243. `SHADOW::Realize` dereferences unchecked `m_service`/`GetLayerData` and camera view (`Shadow`, `0x100011C0`)

- Source: `sd1_source/Shadow/Shadow.cpp:17-40,61-75`: ctor only sets `m_target=-1`; if `Init` returns 0 on `api==NULL`/`service==NULL`, `m_service` is unwritten or 0; `Realize` does `m_palette = ((LAYER_DATA *)m_service->GetLayerData())->m_alphaRamp;` and then `view = m_api->GetCamera(...); view->m_vecA...` without checking `m_service`, `GetLayerData`, or `view`; only `node` is tested.
- Reference `ref/rea/ida/Shadow/asm/100011C0.asm` (`0x100011ca..0x100011d5`) calls `GetLayerData` through `[esi+8Ch]` and dereferences `[eax+4]` without tests; `0x10001204..0x10001228` obtains `view` and immediately executes `fld [eax+20h]`.
- Effect: access violation after failed Init or invalid camera/view context. Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): constructor initializes all pointers; Realize guards api, service, GetLayerData, alpha ramp and camera view before dereferencing; tests: test/behavior/group2_test_shadow.cpp (shadow_realize_guards_failed_init_and_null_results); Shadow OK.

### 244. `GAME_ENTITY::SetValue` writes `m_pos.v[index]`/`m_value[index]` without bounds check (`Fakel`/`FirePlace2`/`sea` copies)

- Source: `sd1_source/Fakel/Fakel.cpp:43-47`, `FirePlace2/FIREPLACE2.cpp:48-52`, `sea/SEA.cpp:60-64`: caller-supplied `dword index` is stored with no range test (`CVECTOR m_pos` has 3 floats; `sea` has `m_value[6]`). The same `GAME_ENTITY::SetValue` pattern occurs in many other entity modules.
- Reference `ref/rea/ida/Fakel/asm/10001110.asm` (`fld [esp+arg_4]; mov eax,[esp+arg_0]; fstp [ecx+eax*4+140h]`) confirms the unchecked indexed store.
- Effect: out-of-bounds object write when the engine/script calls `SetValue` with `index >= 3` (or a wrapped negative dword). Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): `GAME_VECTOR_COMPONENT_COUNT` (3) and `GAME_ENTITY_VALUE_COUNT` (6) constants added; all `GAME_ENTITY::SetValue` implementations reject out-of-range indices returning 0; `ENGINE_API_OBJECT::SetValue` bounds camera params; tests: group9_navigator, group9_sea, group9_target (`*_set_value_is_bounded`), group9_fakel (`group9_fakel_set_pos_value_is_bounded`); all targets via build_all.ps1 OK; ENGINE RTM OK.

### 245. additional non-void fall-through returns (`RANSACK`, `0x1000D840`, `0x1000A7B0`, `0x100097D0`, `0x10002010`, `0x10002B70`)

- `RansackDrawText` (`0x1000D840`), `RansackTransfer::SelectItem` (`0x1000A7B0`), `RansackTransfer::RenderList` (`0x100097D0`), `RansackWindowEditNotify` (`0x10002010`), `RansackSwitchScreen` (`0x10002B70`); source `f_font.cpp:323-442`, `k_select.cpp:3-16`, `k_trans.cpp:294-350`, `c_win.cpp:288-315`, `i_entity.cpp:173-187`.
- Failure/fall-through paths leave EAX as the last call/argument result (asm epilogues have no `xor eax,eax`: `1000D840.asm`, `1000A7B0.asm` at `0x1000A866 retn 4`, `100097D0.asm`, `10002010.asm`; `10002B70.asm` early `jl` returns). `RansackSwitchScreen` returns `Activate()` only on its normal path. Callers ignore the value. Preserved verbatim (`#pragma warning 4715/4716`). Related category: #13, #37; other functions.
- Reconstruction status: fixed in develop (2027-01-02): Added deterministic returns: `RansackSwitchScreen` (0 invalid, 1 scheduled, `Activate()` result if active), `RansackDrawText` (0 on failure), `RansackTransfer::SelectItem` (selected index on normal path, lock result preserved), `RansackTransfer::RenderList` (1), and `RansackWindowEditNotify` (1); removed the local C4715 pragmas; tests: `group7_ransack` / `ransack_switch_screen_returns_deterministic_values`, `ransack_draw_text_returns_zero_on_invalid_font`, `ransack_window_button_notify_returns_success`; UI render/list paths (`SelectItem` unlocked path, `RenderList`, `RansackWindowEditNotify`) verified in source and RANSACK build; RANSACK (SD1_TC=rtm) rebuilt clean.

### 246. `RansackPath::ReadKey`/`GetKeyInto`/`GetRectKey`/`GetIntList` trust buffer sizes and `sscanf` success (`RANSACK`, `0x1000C020`, `0x1000C250`, `0x1000C3B0`, `0x1000C550`)

- Source `sd1_source/RANSACK/d_path.cpp:196-389`; callers `i_entity.cpp:103,153,157`, `j_ship.cpp:111,129,181,319-322`, `k_trans.cpp:117,218-223`.
- `ReadKey` passes `RANSACK_PATH_OUTPUT_CAPACITY = 1024` to `GetPrivateProfileStringA` (`1000C020.asm 0x1000C041 push 400h`), while callers provide `Buffer[256]` (`i_entity.cpp:153,157`) and `m_goldText[0x100]` (`j_ship.cpp:129`); an INI value longer than 255 bytes overflows the caller. `GetKeyInto` copies up to 4096 bytes from `m_value` into `source` without a limit (`1000C250.asm`), overflowing the 256-byte `m_hullRepair*Text`/`m_typeFormats[10][0x100]` fields (`j_ship.cpp:319-322`, `k_trans.cpp:223`). `GetRectKey`/`GetIntList` declare `int left, top, width, height;` and call `sscanf` without checking the result (`1000C3B0.asm`, `1000C550.asm`), leaving uninitialized locals on empty/non-numeric values; `GetIntList` also passes `%s` without width (`0x1000C663 "%d,%d,%d,%d,%s"`), and its sole caller `j_ship.cpp:111` passes `trailingDest = 0`, so a fifth token writes through NULL.
- Related: #57 (`CORE` `KEY_TABLE::Load`, same 1024/256 class in another module).
- Reconstruction status: fixed in develop (2027-01-02): `ReadKey` and `GetKeyInto` take the caller buffer capacity and use bounded language expansion/unescaping/NUL termination; `GetRectKey`/`GetIntList` initialize all parsed values, check parse results, use a bounded trailing string, and only copy trailing text when a destination is supplied; `ResolveApp` now uses bounded `destination` appends and `ExpandLanguageTokens(..., sizeof(expanded))` + `CopyBoundedText` for `$` expansion while still returning `source`; tests: `ransack_path_bounds_keys_and_handles_malformed_lists` and `ransack_path_resolve_app_returns_source_on_match_and_null_without_token` (899 `$` tokens bounded to 1023); RANSACK (SD1_TC=rtm) rebuilt clean.


### 247. `SAIL::LoadResource` writes every face UV into `u` and never writes `v` (`SAIL`, `0x10002520`)

- Source `sd1_source/SAIL/a_sail.cpp:261-266`; `SAIL_DESC_VERTEX` layout `SAIL.h:84-100` (`u` at +0x18, `v` at +0x1C, empty user ctor).
- For each face, all six assignments target `.u` (lines 261-266): final `u` is `m_uv[1]` for `m_i0`, `m_uv[3]` for `m_i1`, `m_uv[5]` for `m_i2`; `.v` is never written. Reference asm `ref/rea/ida/SAIL/asm/10002520.asm` at `0x100028A8..0x10002912` has six `fstp dword ptr [eax+ecx*8+18h]`/`[eax+edx*8+18h]` with stride 40 (`lea ecx,[ecx+ecx*4]`, `*8`) and no `+1Ch` store. `new SAIL_DESC_VERTEX[]` invokes the empty constructor, so `.v` remains uninitialized heap data; static sail sections render with broken UVs.
- Reconstruction status: fixed in develop (2027-01-02): LoadResource now writes each face UV into its vertex u/v pair (uv[0]/uv[1], uv[2]/uv[3], uv[4]/uv[5]) instead of overwriting u only; tests: test/behavior/group2_test_sail.cpp (sail_load_resource_reads_uv_and_validates_face_indices); SAIL OK.

### 248. `SAIL_MESH::ChangeColors`/`SAIL_MESH_LOD1::ChangeColors` write lower-face blocked colour into `m_faces32` (`SAIL`, `0x10003D10`, `0x10006FA0`)

- Source `sd1_source/SAIL/b_mesh.cpp:397-423,1002-1028`.
- After recolouring `m_faces32`, the `m_faces8` loop writes the blocked colour to `m_faces32[lowerFaceIndex]` instead of `m_faces8[lowerFaceIndex]` on the `oldColor` branch (line 410), and the `m_faces2` loop writes `m_faces32[lowestFaceIndex]` (line 417). LOD1 does the same with `upperFacePtr` (= `m_faces32`) instead of `lowerFacePtr` (= `m_faces8`) (line 1018), and writes `m_faces32[0]` for `m_faces2[0]` (line 1023). Matching lower faces keep stale colours while upper faces 0..7 (LOD0) / 0..3 (LOD1) are recoloured blocked. Reference asm `10003D10.asm` (`0x10003D3C..0x10003D7B`) and `10006FA0.asm` (`0x10006FD7..0x10006FFA`).
- Reconstruction status: fixed in develop (2027-01-02): SAIL_MESH and SAIL_MESH_LOD1 ChangeColors write blocked colours into m_faces8/m_faces2 rather than m_faces32; tests: test/behavior/group2_test_sail.cpp (sail_change_colors_updates_all_face_groups); SAIL OK.

### 249. `SAIL::Init` invokes `GetCoreInterface(-1)` without a NULL check (`SAIL`, `0x10001430`)

- Source `sd1_source/SAIL/a_sail.cpp:188-189`.
- `VAPI_DISPATCH_OBJECT *dispatch = (VAPI_DISPATCH_OBJECT *)m_api->GetCoreInterface(-1); m_timeObj = (PLAYER *)VAPI_SEND_MESSAGE_OF(dispatch)(dispatch, MSG_CORE_GET_PLAYER, 0, -1, 0);` — no null test before the virtual call. Reference asm `10001430.asm`: `0x100014D6 call dword ptr [eax+0F0h]`, `0x100014DC mov ecx,[eax]` immediately; other services are checked.
- Reconstruction status: fixed in develop (2027-01-02): constructor initializes m_timeObj; Init checks GetCoreInterface(-1) before the dispatch virtual call; tests: test/behavior/group2_test_sail.cpp (sail_init_and_process_message_guard_null_results); SAIL OK.

### 250. `SAIL::LoadResource`/`SAIL::ProcessMessage` leak the previous `m_sections`/`m_cloth` (`SAIL`, `0x10002520`, `0x10001510`)

- Source `sd1_source/SAIL/a_sail.cpp:215-240,427-441`.
- Repeated `MSG_ENGINE_SET_DATA`/`LoadResource` on the same entity overwrites `m_sections = new SAIL_SECTION[...]` without deleting the old array or its `m_verts`/`m_faces`, and overwrites `m_cloth = CreateCloth(...)` without deleting the previous cloth; only the destructor frees them. Reference asm `10002520.asm` (`operator new` at `0x100026AF` without matching delete of old sections; delete blocks at `0x1000297B..AF` clean up only the new partial allocation) and `10001510.asm` (`0x1000188A call sub_100029C0`, `0x10001891 mov [esi+1A0h],eax`).
- Reconstruction status: fixed in develop (2027-01-02): added ReleaseSailSections; LoadResource frees previous sections and clears on failure paths; ProcessMessage deletes previous m_cloth before creating a new one; tests: test/behavior/group2_test_sail.cpp (sail_load_resource_reads_uv_and_validates_face_indices, repeated load and invalid-file cleanup covered); leak counts not directly instrumented, lifetime/double-free paths verified; SAIL OK.

### 251. `SAIL` trusts file/message indices for vertices and `m_rig.m_rigDamage[16]` (`SAIL`, `0x10002520`, `0x10001510`)

- Source `sd1_source/SAIL/a_sail.cpp:223-271,334,392,424-446,815`.
- `LoadResource` uses `SAIL_FILE_FACE::m_i0/m_i1/m_i2` (`unsigned short`) as `m_verts[]` indices without checking `< secRec.m_vertCount` and does not validate file-supplied counts before `new[]`/loops (asm `10002520.asm`: `and ecx,0FFFFh` then indexed `fstp [eax+ecx*8+18h]` with no compare). `ProcessMessage` takes `m_slotIndex = cursor.PeekWord(1)` and only checks `slotIndex < 16` at line 436; negative values pass and read `m_rig.m_rigDamage[slotIndex]` before the array at line 438, while `ReleaseCloth` (line 334), `BlockRandom` (line 392) and `Execute` (line 815) write `m_rig.m_rigDamage[m_slotIndex]` with no range check at all. `ReleaseCloth` line 334 also dereferences `m_cloth->m_mask` after `if (player)` without a null-`m_cloth` check. Reference asm `10001510.asm` (`0x10001861` stores slot; `0x100018C8` only `cmp eax,10h`) and `10002520.asm`.
- Reconstruction status: fixed in develop (2027-01-02): LoadResource rejects negative section counts, allocates only non-negative sizes, validates face vertex indices, cleans partial sections; m_slotIndex is bounded (>=0 and <16) for ProcessMessage, ReleaseCloth, BlockRandom and Execute; BlockRandom guards null cloth; tests: test/behavior/group2_test_sail.cpp (invalid face index cleanup and negative slot guard in sail_realize_and_release_cloth_guard_state); SAIL OK.

### 252. `INTRODUCTION::Init` ignores NULL render/API2D services (`INTRODUCTION_NEW`, `0x10001120`; `INTRODUCTION`, `0x10001110`)

- Source `sd1_source/INTRODUCTION_NEW/a_intro.cpp:51-53,65-67`; `h_util.cpp:6-11,41-49`.
- `m_renderApi = GetService(layer,2)` and `m_api2d = GetService(layer,1)` are stored without NULL tests (only `api`, `m_dispatch`, `m_sound` are checked), then `RegisterApi2D(m_api2d)` stores a possibly NULL global; `CreateManagedSurface` dereferences `g_api2dGlobal` and `m_renderApi->LoadTextureResource` is called at line 67. Reference asm `10001120.asm`: `0x1000116F..17C` (`GetService(2)` → `[ebx+33930h]`), `0x10001192..1A7` (`GetService(1)` → `[ebx+3392Ch]`), no test/jz; `0x1000123F mov ecx,[ebx+33930h]; mov eax,[ecx]`.
- `INTRODUCTION` counterpart (`0x10001110`): `sd1_source/INTRODUCTION/a_intro.cpp:50-54,66,77` stores `m_renderApi = GetService(layer,2)` and `m_api2d = GetService(layer,1)` without NULL tests, calls `RegisterApi2D(m_api2d)` with a possibly NULL global and dereferences `m_renderApi->LoadTextureResource`; `ref/rea/ida/INTRODUCTION/asm/10001110.asm` `0x1000115f`/`0x1000116c` show the same unchecked service calls.
- Reconstruction status: fixed in develop (2027-01-02): `Init` validates render and API2D services before `RegisterApi2D` or use; tests: group9_intro_old, group9_intro_new (`group9_intro_init_and_destructor_survive_missing_services`); INTRODUCTION, INTRODUCTION_NEW OK.

### 253. `INTRODUCTION::~INTRODUCTION` uses fields uninitialized after failed `Init` (`INTRODUCTION_NEW`, `0x100010A0`; `INTRODUCTION`, `0x100010A0`)

- Source `sd1_source/INTRODUCTION_NEW/a_intro.cpp:32-39,41-66`; `COMMON_H/introduction_types.h:62-86`.
- `m_font` (+0x84), `m_api` (+0x33924), `m_textBuffer` (+0x33974) are not initialized by `CreateEntity`/empty constructor (`10001000.asm`: `operator new(34CCCh)` and subobject ctor, no zeroing of these fields). `Init` returns 0 at `!api`, `!m_dispatch` or `!m_sound` (`10001120.asm` early returns `0x10001139`, `0x10001159`, `0x100011EE`) before `m_textBuffer = 0` (`0x10001210`) and before creating `m_font`; the engine calls `_DeleteEntity` when `Init` fails (`ENGINE/g09_layer.cpp:620-637`), invoking the destructor: `delete m_font`, `m_api->GetSetTimeScale`, `free(m_textBuffer)` (asm `100010A0.asm` `0x100010AF`, `0x100010C9`, `0x100010DE`) operate on garbage/null.
- `INTRODUCTION` counterpart (`0x100010A0`): `sd1_source/INTRODUCTION/a_intro.cpp:32-38` has the same destructor/uninitialized-field shape; `ref/rea/ida/INTRODUCTION/asm/100010A0.asm` lines 10-23 (`mov edi,[esi+84h]` -> `delete m_font`; `mov ecx,[esi+33924h]` -> `call [eax+84h]`) and early `Init` returns before `m_font`/`m_textBuffer` (the OLD module has no `free(m_textBuffer)`, but the `delete m_font` and `m_api->GetSetTimeScale` uses are identical).
- Reconstruction status: fixed in develop (2027-01-02): constructor initializes font/API/text buffer/surface/textbox/texture fields; destructor guards `m_api`, releases only when `m_font` non-null, frees null-safe text buffer; `ReleaseSurfaces` guards global API2D; tests: group9_intro_old, group9_intro_new (`group9_intro_init_and_destructor_survive_missing_services`); INTRODUCTION, INTRODUCTION_NEW OK.

### 254. `BlitSurface`/`BlitRect`/`BlitImage` return undefined EAX on rejected surface handles (`INTRODUCTION_NEW`, `0x100065C0`, `0x10006650`; `INTRODUCTION`, `0x100067E0`, `0x100068E0`, `0x10006870`)

- Source `sd1_source/INTRODUCTION_NEW/h_util.cpp:97-123`.
- Both are declared `int` and return `DrawSpriteBlend` only inside the `if (destSurface >= -2 && src... >= 0)` success branch. Reject handles jump to the shared epilogue without writing EAX: `100065C0.asm` `0x100065C9 cmp edi,0FFFFFFFEh; jl 10006648` / `0x100065CE test esi,esi; jl 10006648`; `10006650.asm` `0x10006657..64` / `jz loc_100066E3`; epilogue leaves stale EAX (C4715; `notes/INTRODUCTION_NEW.md:374-385`). Callers ignore the result. Related category: #32 (`IntroDrawText`).
- `INTRODUCTION` counterpart: `sd1_source/INTRODUCTION/h_util.cpp:97-124` (`BlitSurface`, `BlitRect`) and `:185-195` (`BlitImage`) have the same undefined-return reject paths; rows `0x100067E0`/`0x100068E0` and the old-module-only `BlitImage` row `0x10006870` show the same epilogue without EAX.
- Reconstruction status: fixed in develop (2027-01-02): `BlitSurface`, `BlitRect` and old-only `BlitImage` return 0 on rejected handles; managed surface cache rejects entries beyond `UI_SURFACE_CAPACITY`; tests: group9_intro_old, group9_intro_new (`group9_intro_blit_rejects_invalid_surfaces_with_zero`); INTRODUCTION, INTRODUCTION_NEW OK.

### 255. `LOCALIZED_PATH` concatenates/expands INI strings into fixed 1024-byte buffers without bounds checks (`INTRODUCTION_NEW`, `0x10004FC0`, `0x10005140`, `0x100053B0`; `DIALOG_TERMINAL`, `0x100042F0`, `0x100043D0`, `0x10004580`, `0x100047F0`, `0x10004550`)

- Source `sd1_source/INTRODUCTION_NEW/f_path.cpp:101-223`; class `path.h` (`m_key[0x400]`); addresses from `reports/reccmp/INTRODUCTION_NEW.json`: `ResolveIni 0x10004FC0`, `ResolveAt 0x10005140`, `GetString 0x100053B0`.
- `destination/returned/expandedText/Destination/ReturnedString/KeyName[1024]` and `m_key[1024]` are filled by unbounded `strncat`/`strcat`/`strcpy` and by the `$` expansion loop, which copies the whole `m_language[0x100]` on each `$` without checking remaining capacity (`expandedText[outIndex++]`); long INI/localization values overflow stack/member buffers. `ResolveAt` passes `m_dir` (the `fonts.ini` path) to `GetPrivateProfileStringA` while `ResolveIni` uses `m_ini` (`interface.ini`) — different from #35 (`DIALOG_TERMINAL`), not a duplicate. Assembly: `10004FC0.asm`, `10005140.asm`, `100053B0.asm` (unbounded string copies and `$` loops).
- `DIALOG_TERMINAL` counterpart: `sd1_source/DIALOG_TERMINAL/b_path.cpp:66-83,85-126,140-219` has the same `LOCALIZED_PATH` class; the constructor `strcat`s into `m_dir[256]`, `strcpy`s `m_language` and `sprintf`s `m_ini[256]`, while `ResolveIni`/`ResolveAt`/`GetString` concatenate/copy into `destination[1024]` without bounds. Reference: `ref/rea/ida/DIALOG_TERMINAL/asm/100042F0.asm` (`rep movsd/movsb` + `sprintf` at `0x100043b5`), `100043D0.asm`/`10004580.asm` (`strncat` at `0x10004414`/`0x100045d2` + `rep movs`), `100047F0.asm` (`rep movs`), `10004550.asm` (`sprintf`).
- `INTRODUCTION` counterpart: same `LOCALIZED_PATH` class copy in `sd1_source/INTRODUCTION/f_path.cpp` (same `m_dir[256]`/`m_ini[256]`/`m_language[0x100]` layout; no separate reference addresses cited here); same bounded copy/append and `$` expansion hardening, with `ResolveAt`/`GetString` keeping this copy's original `m_dir` lookup.
- Reconstruction status: fixed in develop (2027-01-02): bounded copy/append helpers for constructor fields, ResolveIni, ResolveAt, GetString and $ expansion are applied to all three LOCALIZED_PATH copies (INTRODUCTION_NEW, DIALOG_TERMINAL, INTRODUCTION); reference INI selection is preserved/restored (`ResolveAt`/`GetString` use `m_dir`, `ResolveIni` uses `m_ini`); truncated INI values and expanded output cannot exceed fixed buffers; tests: `dt_path_resolve_at_uses_interface_ini_and_is_bounded` (historical name; asserts `m_dir`/fonts.ini for `ResolveAt`/`GetString` and `m_ini` for `ResolveIni`) and `dt_path_long_constructor_and_resolve_ini_are_bounded` (DIALOG_TERMINAL), `intro_path_long_strings_are_bounded` (INTRODUCTION_NEW), `intro_old_path_long_strings_are_bounded` (INTRODUCTION); DIALOG_TERMINAL, INTRODUCTION_NEW, INTRODUCTION built OK.


### 256. `MAN::Init` reads `m_actions[0]` before `m_actions` is initialized (`MAN`, `0x100017A0`)

- Source `sd1_source/MAN/c_man.cpp:9-11,54-56`; `MAN.h:115`.
- `MAN::MAN()` is empty and the base constructors do not initialize `m_actions[39]`; `Init` executes `int actionIndex = MAN_ACTION_STAND_ATTACK; m_actionId = m_actions[actionIndex].start_action; m_actionEnd = m_actions[actionIndex].end_action;` before any `LoadActions` call (which performs the later partial `memset` in `10003F00.asm 0x1000481F`). Reference asm `100017A0.asm`: `0x100018D3 mov eax,[esi+22500h]` (`m_actions[0].start_action`, base `+224E8h`), `0x100018DF mov ecx,[esi+22504h]`, with no preceding `m_actions` write. UB/garbage `m_actionId`/`m_actionEnd` until the later configure resets them; related to #55 (partial clear in `LoadActions`) but a distinct pre-initialization read.
- Reconstruction status: fixed in develop (2027-01-02): Zero-initialize m_actions in MAN constructor and before the initial m_actions[0] read in Init; tests: group4_test_man.cpp man_constructor_and_init_initialize_state; MAN OK (build.ps1 -Target MAN).

### 257. `MAN` uses `m_controls` and `m_model` without NULL checks (`MAN`, `0x100017A0`, `0x10001A80`, `0x100031A0`)

- Source `sd1_source/MAN/c_man.cpp:36,135,245-256,280-308,367`, `d_logic.cpp`.
- `Init` stores `m_controls = (KEY_TABLE *)m_extra->Send_Message(MSG_CORE_GET_CONTROLS, 5, 0, 0)` without checking (`100017A0.asm`: `0x10001843 call dword ptr [ecx+0B8h]`, `0x10001852 mov [esi+23334h],eax`); `ProcessMessage(dword,dword,dword)` then calls `m_controls->Find(...)` unconditionally on `WM_KEYDOWN`/`WM_KEYUP`. Other paths (`ProcessMessage(LPBYTE)` at `0x10001AEC mov ebx,[ebx+22488h]` / `fld [ebx+150h]`, `Update`, `CheckCollision`, `Execute` at `0x100031A0`) dereference `m_model` without checking whether configuration has created it.
- Reconstruction status: fixed in develop (2027-01-02): Reject NULL m_controls in Init and guard m_controls/m_model/m_gameInfo dereferences in messages, Update, CheckCollision, and Execute; tests: group4_test_man.cpp man_constructor_and_init_initialize_state and man_null_controls_and_model_operations_are_safe; MAN OK (build.ps1 -Target MAN).

### 258. `ABORDAGE_LOADER::Init` ignores NULL render/node services (`ABORDAGE_LOADER`, `0x10001230`)

- Source `sd1_source/ABORDAGE_LOADER/b_2_init.cpp:34-36,62`; `e_util.cpp:21-27,49-59`.
- `m_world.service = GetService(layer,2)` and `m_world.nodeApi = GetService(layer,1)` are stored without checks; `InitNodes(m_world.nodeApi)` accepts null, and `m_world.service->LoadTextureResource("toolbar\\white-zapolnenie.tf")` (line 62), `AllocateNode` → `g_nodeApi->CreateSprite` (`e_util.cpp:59`), and `Realize` dereference them. Only `api`, `m_world.extra`, sound and gameInfo are checked. Reference asm `10001230.asm`: both `GetService` results stored with no `test/jz`; first dereference at texture load.
- Reconstruction status: fixed in develop (2027-01-02): Init requires non-null render and node services; InitNodes/ReleaseNodes/AllocateNode guard g_nodeApi; tests: test/behavior/group2_test_abordage_loader.cpp (abordage_loader_init_rejects_missing_services); ABORDAGE_LOADER OK.

### 259. `ABORDAGE_LOADER` uses uninitialized/null entity and ship pointers and divides by zero `travelDuration` (`ABORDAGE_LOADER`, `0x10001670`, `0x10001AB0`, `0x10001E10`)

- Source `sd1_source/ABORDAGE_LOADER/b_5_message.cpp:21-52`, `b_3_execute.cpp:22-96,97-135`, `b_4_realize.cpp:28-58`; `ABORDAGE_LOADER.h:38-49,66-67`.
- `m_world.entity1/entity2`, `shipData1/2` are not initialized by `Init`/`CreateEntity` (only `WORLD_DATA` base constructor runs; derived fields untouched); `ProcessMessage` sets `entity1/entity2` from `GetEntity` and `break`s if either is null (leaving `entity1/entity2` null and `shipData1/2` old/garbage; asm `10001E10.asm 0x10001E6E..EC0`). `Execute` dereferences `entity1`/`entity2` on every fade branch (`10001670.asm` `[entity+140h]` at `0x100017E7` etc.) and `Realize` dereferences `shipData1/2` (`+34BB4h/+34BB8h`) when `fadeState == -1` (`10001AB0.asm` reads `ship1->m_block.m_stats[6]`/`m_ship.m_crewCur` without tests). `ProcessMessage` computes `travelDuration = (distance - stopDistance) * 3000.0f` (line 51), which can be 0 (or negative); `Execute` divides by it (`10001670.asm 0x1000198B fdiv dword ptr [esi+33B2Ch]`).
- Reconstruction status: fixed in develop (2027-01-02): added ABORDAGE_LOADER constructor initialization of world pointers/counts/travelDuration; ProcessMessage clears entity/ship pointers on failure and clamps non-positive travelDuration to 1.0f; Execute/Realize guard null entities, ships, path and non-positive travelDuration; tests: test/behavior/group2_test_abordage_loader.cpp (abordage_loader_execute_and_realize_guard_cameras_and_entities); ABORDAGE_LOADER OK.

### 260. `ABORDAGE_LOADER::Realize` passes localized INI text as `sprintf` format (`ABORDAGE_LOADER`, `0x10001AB0`)

- Source `sd1_source/ABORDAGE_LOADER/b_4_realize.cpp:47-51`.
- `strcpy(expFormat, "#exp_point_for_abordage#")`, `m_world.path->ResolveIni(expFormat)`, then `sprintf(expText, expFormat, experiencePoints)` into `char expText[256]`; the resolved localization string is used as a format string. If a translation contains `%s`/`%n`/extra `%`, it reads garbage stack arguments or writes memory; >255 bytes also overflows `expText` (and `ResolveIni` itself has no bound on `expFormat[256]`). In the shipped Russian file `interface.ini:638` the value is `+%d` and works. Reference asm `10001AB0.asm`: `0x10001C70 call sub_100033D0` (`ResolveIni`), `0x10001C83 call _sprintf` with the resolved `Format` and one int.
- Reconstruction status: fixed in develop (2027-01-02): Realize substitutes `%d` safely with bounded `%.*s%d%s` formatting (no localized format-string interpretation); ResolveIni bounds all appends to a 256-byte destination; tests: test/behavior/group2_test_abordage_loader.cpp (abordage_loader_resolve_ini_is_bounded_and_format_is_safe, using `%s%d` localized text and 400-char value); ABORDAGE_LOADER OK.

### 261. `AllocateNode` appends to `g_handles[1024]` without bounds check (`ABORDAGE_LOADER`, `0x100035C0`)

- Source `sd1_source/ABORDAGE_LOADER/e_util.cpp:13-19,45-66`.
- `g_handles[ABORDAGE_HANDLE_CAPACITY]` has 0x400 entries; `AllocateNode` stores `g_handles[g_handleCount] = handle; ++g_handleCount;` with no `< 1024` check (`100035C0.asm`: `0x100035D8 mov dword_1002C208[ecx*4],eax`, `inc ecx`, no compare; `10003500.asm` initializes 0x400 entries). More than 1024 successful sprite allocations overflow BSS into following globals; `ReleaseNodes` resets `g_handleCount` only when called.
- Reconstruction status: fixed in develop (2027-01-02): AllocateNode enforces ABORDAGE_HANDLE_CAPACITY, releases the new sprite and returns -1 when full; InitNodes resets g_handleCount; tests: test/behavior/group2_test_abordage_loader.cpp (abordage_loader_node_list_is_bounded); ABORDAGE_LOADER OK.

### 262. `WSPOPUP` constructor does not initialize `m_fontObj`, destructor deletes it after failed `Init` (`WSPOPUP`, `0x10001BE0`, `0x10001B70`)

- Source `sd1_source/WSPOPUP/WSPOPUP.h:57-66,105`, `e_wspopup.cpp:17-45,70-86`.
- `WSPOPUP::WSPOPUP` initializes `m_font = INVALID_FONT` (and `m_fontName`, etc.) but never writes `m_fontObj` (+0x42E8); only `InitResources` sets it (line 42). Reference asm `10001BE0.asm` has no store to `[ebx+42E8h]`; `10001B70.asm` (`??_GWSPOPUP2`) does `0x10001B9D mov edi,[esi+42E8h]; test edi,edi; jz` then `call sub_10002AC0` + `operator delete`. `Init` returns 0 early at `!api`, `!m_service` or `!m_api2d` (`10001E00.asm`) before `InitResources`; engine deletes the entity on `Init` failure, so the destructor reads an uninitialized pointer and may delete arbitrary memory.
- Reconstruction status: fixed in develop (2027-01-02): WSPOPUP constructor initializes m_fontObj and other fields; destructor guards null m_api; tests: group3_wspopup (constructor_destructor_after_failed_init); build.ps1 -Target WSPOPUP: OK.

### 263. `WSPOPUP::ProcessMessage` parses IDF `font` then discards it (`WSPOPUP`, `0x10002560`)

- Source `sd1_source/WSPOPUP/e_wspopup.cpp:340-349`; `wspopup.idf` (all four records `font=17,logbook_italic`); `10001CA0.asm` (`LoadFontPage("arial", 10, 2)`).
- `sscanf(fieldValue, "%d,%s", &m_fontHeight, m_fontName)` parses the IDF font then line 345 unconditionally overwrites `m_fontName` with `"times new roman"`; `m_fontName` is never read elsewhere (constructor writes `"arial"`, Draw uses `m_font`), and the loaded font page is always `"arial"`. Reference asm `10002560.asm`: `0x100026B3 call _sscanf`, `0x100026D0..6E9` loads/copies `"times new roman"` into `[ebx+41E8h]`. Also note the `"%s"` conversion itself has no width into `m_fontName[0x100]`. The fix intentionally preserves the parsed IDF font name instead of following that reference overwrite (the field is not read for rendering anywhere in WSPOPUP, which uses `m_font`), so this is a deliberate deviation from reference locked by `group3_wspopup_font_field_is_preserved_from_idf`.
- Reconstruction status: fixed in develop (2027-01-02): removed the unconditional overwrite of the parsed IDF font name with "times new roman"; `m_fontName` now keeps the IDF value (`logbook_italic` in `wspopup.idf`), the `%s` scan is width-bounded and NUL-terminated; this is an intentional reference deviation (the field is unused for rendering); tests: group3_wspopup.cpp (`group3_wspopup_font_field_is_preserved_from_idf`); WSPOPUP built OK.


### 264. `WSPOPUP_FONT` constructor dereferences `api` before the guard and leaves fields uninitialized on failure (`WSPOPUP`, `0x100029D0`, `0x10002AC0`)

- Source `sd1_source/WSPOPUP/g_font.cpp:23-60`, `WSPOPUP.h:34-52`.
- Constructor executes `m_api = api; m_api2d = (API2D *)m_api->GetService(m_api->GetLayerId(), 1); if (m_api && m_api2d) { ... } else OutputDebugStringA(...)`: `api == 0` crashes in the call before the condition; if `GetService` returns null, the `else` branch leaves `m_surface`, `m_dc`, `m_path`, `m_count` uninitialized. Destructor iterates `while (entryIndex < m_count)` (garbage), calls `m_api2d->ReleaseSpriteDC(...)` (null), deletes `m_path` (garbage). Reference asm `100029D0.asm`: `0x100029F3 mov edi,[ecx]` (deref before test), `0x10002A0D cmp ecx,ebx; jz 0x10002AA0` after calls; `0x10002AC0.asm`: `mov eax,[esi+9FD68h]`, `mov ecx,[esi+4]` then virtual `[edx+30h]`/`[edx+20h]` without null checks.
- Reconstruction status: fixed in develop (2027-01-02): WSPOPUP_FONT initializes all fields before API guard, checks m_api before GetService, and destructor guards m_api2d; tests: group3_wspopup (font_constructor_and_destructor_are_safe); build.ps1 -Target WSPOPUP: OK.

### 265. `SUN::ProcessMessage` falls back to `(PLAYER *)pData` on missing core interface (`SUN`, `0x10003300`)

- Source `sd1_source/SUN/SUN.cpp:650-659`.
- If `m_api->GetCoreInterface(-1)` returns null, `player = (PLAYER *)pData` treats the message buffer as a `PLAYER*` and reads minute/hour at `+0xE8/+0xEC`; for a normal short message this is a type confusion/OOB read yielding garbage time (or access violation). Reference asm `10003300.asm`: `0x1000337C call [eax+0F0h]`, `0x10003382 cmp eax,edi`, `0x10003384 jz 0x1000339D`; `0x1000339D mov eax,[esp+18h+arg_0]`; `0x100033A1 cmp eax,edi; jz`; `0x100033A5 mov edx,[eax+0E8h]`, `0x100033AB mov eax,[eax+0ECh]`.
- Reconstruction status: fixed in develop (2027-01-02): Removed the `(PLAYER *)pData` fallback when GetCoreInterface(-1) is missing; player remains null and time is left unchanged; tests: group5_test_sun.cpp (`sun_missing_weather_and_missing_core_interface`); SUN exit=0.

### 266. `SUN::Realize` divides by zero `m_sunSize`/`m_moonSize` before `__ftol` (`SUN`, `0x100011E0`)

- Source `sd1_source/SUN/SUN.cpp:201,267`; `SUN.h:72-73`; constructor zeros `m_presets` and defaults `m_presetIndex=11`.
- `sunShade = 128 - (int)(lightYC * -25499744.0f / m_sunSize)` and analogous `moonShade` divide by preset sizes with no zero check; with an empty/partial/missing `weather.ini` preset (sizes 0) the float division yields inf/NaN and `__ftol` conversion is undefined (typically clamping the result and suppressing the sprite). Reference asm `100011E0.asm`: `0x10001981..91` (`fmul ...; fdiv [esi+11BD0h]; call __ftol`) and `0x10001C3D..4B` (for `m_moonSize` at `11BD4h`/local).
- Reconstruction status: fixed in develop (2027-01-02): Guard sun/moon shade calculations when m_sunSize or m_moonSize is zero; avoid division by zero before __ftol; tests: group5_test_sun.cpp (`sun_realize_zero_sizes_avoids_division`); SUN exit=0.

### 267. `BALLISTIC_TRAIL` leaves most fields uninitialized before `Add(1000, ...)` (`BALLISTIC`, `0x10001150`, `0x10001190`)

- Source `sd1_source/BALLISTIC/b_trail.cpp:5-47`, `c_ballistic.cpp:232-236`, `BALLISTIC.h:21-39`.
- `BALLISTIC_TRAIL` object is 0x58 bytes; its constructor (16-byte asm body `10001150.asm`) sets only vptr and `m_accum = 0`; `m_total` (+8), `m_prevX/Y/Z` (+0C/10/14), `m_dx/dy/dz` (+18/1C/20), `m_points[4]` (+0x24..0x53) and `m_frameParity` (+0x54) remain uninitialized. The first bomb `m_trail.Add(1000, x,y,z)` (lines 234-235) reads garbage `m_total` (`10001190.asm 0x10001190 mov edx,[ecx+8]`) and `m_prev*` (`0x100011C8 fld dword [ecx+0Ch]`...), producing garbage direction/parity; the second identical `Add` computes `m_dx=0`, returns early at `lengthSquared==0` (line 31-32) leaving the already-garbage points.
- Reconstruction status: fixed in develop (2027-01-02): `BALLISTIC_TRAIL` constructor now initializes total, previous position, delta, points, and frame parity; tests: test_group1_ballistic.cpp (`ballistic_trail_constructor_initializes_state`); BALLISTIC build.ps1 OK; group1_ballistic 3 tests / 29 checks / 0 failures.

### 268. `BALLISTIC::Init` dereferences unchecked layer-2 service (`BALLISTIC`, `0x10001390`)

- Source `sd1_source/BALLISTIC/c_ballistic.cpp:44-73`.
- `m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2)` has no null check (only `api` is checked); immediately `m_service->LoadTextureResource("cannonball.tf")` (line 58) dereferences its vtable, and `Realize`/`Execute`/`ProcessMessage` use `m_service` thereafter. Reference asm `10001390.asm`: `0x100013AC/0x100013B9` GetService calls, store `m_service` at `[esi+15Ch]`, no `test`; `0x100013F0 mov edx,[eax]` first texture branch.
- Reconstruction status: fixed in develop (2027-01-02): `Init` checks layer-2 service for null before dereferencing it and returns failure; tests: test_group1_ballistic.cpp (`ballistic_init_rejects_missing_render_service`); BALLISTIC build.ps1 OK; group1_ballistic 3 tests / 29 checks / 0 failures.

### 269. `BALLISTIC::ProcessMessage` divides by zero `speedSquared` when `power == 0` (`BALLISTIC`, `0x100014B0`)

- Source `sd1_source/BALLISTIC/c_ballistic.cpp:163-171`.
- `float speedSquared = power * power; root = sqrt((halfGravity*m_startY)*...*4.0f / speedSquared + ...); m_maxRange = (root + ...) / ((halfGravity+halfGravity)/speedSquared);` has no `power != 0` guard; `power == 0.0f` gives inf/NaN `m_maxRange`, corrupting `Execute` range clamp/`m_flightTime`. Reference asm `100014B0.asm` computes the same `fdiv` chain with no `fcom 0` or branch.
- Reconstruction status: fixed in develop (2027-01-02): `ProcessMessage` guards zero `power * power` before the range formula and yields zero range/speeds instead of inf/NaN; tests: test_group1_ballistic.cpp (`ballistic_process_message_zero_power_keeps_range_finite`); BALLISTIC build.ps1 OK; group1_ballistic 3 tests / 29 checks / 0 failures.

### 270. `DEMOLOGIC::ProcessMessage(LPBYTE)` copies unbounded payload into stack `loadName[0x40]` with no NULL `pData` guard (`DemoLogic`, `0x100013A0`)

- Source `sd1_source/DemoLogic/DEMOLOGIC.cpp:113-125` (`:115` head dereference, `:119` `char loadName[0x40]`, `:121-122` `memcpy`, `:123` `Load(loadName)`; `Load` uses `strcpy/strcat/strrchr` at `:136-139`).
- `MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;` immediately dereferences `pData` (no null test); in `MSG_ENGINE_SET_DATA`, `memcpy(loadName, &((MESSAGE_CURSOR *)pData)->payload.word.secondWord, ((MESSAGE_CURSOR *)pData)->payload.word.firstWord)` copies the message length into `char loadName[0x40]` without clamping/forced NUL, then calls `Load(loadName)` (which uses `strcpy/strcat/strrchr` on it). Reference asm `100013A0.asm`: `0x100013A3 mov eax,[arg_0]`, `0x100013AD mov ecx,[esi]` no test; `0x100013C9 mov ecx,[eax+10h]` (length), `0x100013D8/Df rep movsd/movsb` into stack `[esp+58h+var_40]`, `0x100013E8 call sub_10001400`.
- Reconstruction status: fixed in develop (2027-01-02): Check pData for null in ProcessMessage, clamp copied payload length to loadName capacity and force NUL termination before Load; tests: group5_test_demologic.cpp (`demologic_process_message_null_and_long_name`); DemoLogic exit=0.

### 271. `DEMOLOGIC::Load` dereferences `ship` outside `if (ship)` (`DemoLogic`, `0x10001400`)

- Source `sd1_source/DemoLogic/DEMOLOGIC.cpp:331-334`.
- `SHIP *ship = (SHIP *)m_api->GetEntity(m_shipIds[shipIndex]); if (ship) ship->Execute(50); memcpy(&ship->m_bits[1], &ship->m_state.m_pos.y, sizeof(dword));` - `memcpy` runs even when `GetEntity` returns null, dereferencing `[ship+0x180]`/`[ship+0x144]`. Reference asm `10001400.asm` in the 40-round loop: `0x10001C13 mov esi,eax`, `0x10001C15 test esi,esi`, `0x10001C17 jz 0x10001C22`; `0x10001C22 mov eax,[esi+180h]`, `0x10001C2E mov [esi+144h],eax` - the `jz` lands directly on the null-based access.
- Reconstruction status: fixed in develop (2027-01-02): Move the ship `memcpy` inside the existing `if (ship)` guard in Load's round loop; tests: group5_test_demologic.cpp (`demologic_load_null_ship_skips_round_execute`); DemoLogic exit=0.

### 272. `DEMOLOGIC::Load` trusts `.dem` record count/capacities/short reads and overflows `PLAYER::m_model[0x20]` (`DemoLogic`, `0x10001400`)

- Source `sd1_source/DemoLogic/DEMOLOGIC.cpp:150-321` (`recordCount` read at `:221-222`, loop `:224-321`, short-read `file.read` at `:230`, capacity indexing at `:237,252,270,292`, `strcpy` at `:253`, `strlen` at `:271`); `DEMOLOGIC.h:29-37,66-71`; `COMMON_H/player_types.h:72,104` (`PLAYER_PROFILE::m_model` / `PLAYER_SHIP::m_model`, both 32 bytes via `PLAYER_SHIP_MODEL_CAPACITY 32` at `:26`).
- `recordCount` is read from `Resource\Desc\*.dem` (lines 221-222) and used as loop bound with no upper limit; `m_shipIds[32]`, `m_ships[32]`, `m_islandIds[16]`, `m_modelIds[32]` are indexed with counters without `< capacity` checks (lines 237,252,270,292), overwriting adjacent `DEMOLOGIC` fields. `file.read((char *)&record, sizeof(record))` (line 230) ignores short reads, leaving `record` members uninitialized; `strcpy(shipLogic->m_ship.m_model, record.name)` (line 253) copies up to 64 bytes of `record.name` into `m_model[0x20]` (32 bytes), overflowing `m_shipName`/`m_hullMax`... of the heap `PLAYER`; `strlen(record.name)` (line 271) and other string uses can read past the record without NUL. Reference asm `10001400.asm`: record loop `0x1000179D..A7`; `m_shipIds`/`m_ships` indexing without capacity compares; `0x100018A6..8DF` `repne scasb` + `rep movsd/movsb` from `record.name` into `logic+4F8h`. (The unchecked `GetEntity("touch")` in Load/Execute is recorded under #273.)
- Reconstruction status: fixed in develop (2027-01-02): Validate record count/short reads, zero records before reading, force record names NUL-terminated, enforce ship/island/model capacities, and bounded-copy `record.name` into PLAYER_SHIP::m_model; tests: group5_test_demologic.cpp (`demologic_load_short_payload_bounds_ships_and_model`); DemoLogic exit=0.

### 273. `DEMOLOGIC::Init` and entity lookups dereference unchecked `api`/service/`touch` (`DemoLogic`, `0x100010B0`, `0x10001E00`, `0x10001400`)

- Source `sd1_source/DemoLogic/DEMOLOGIC.cpp:46-50,181,404`; destructor at `0x10001240`.
- `Init` sets `m_api = (VAPI *)api` then immediately `m_renderService = m_api->GetService(...)` and `m_renderService->SetGamma(0.05f)` with no null checks (`100010B0.asm`: `0x100010C7 mov edi,[ecx]` without test; `0x100010DC mov edx,[eax]` after `GetService`; `0x100010EB call [edx+3Ch]`). `Load` line 181 and `Execute` line 404 do `((GAME_ENTITY *)GetEntity(FindEntityByName("touch", 0)))->m_active = 0/1` without checking (`10001E00.asm`: `0x10001E44 call GetEntity`, `0x10001E4A mov [eax+18h],1`; `10001400.asm` similar at Load). Destructor uses `m_api` unconditionally (`10001240.asm`).
- Reconstruction status: fixed in develop (2027-01-02): Add constructor initializing m_api/service/counts/handles; check api and GetService in Init; guard Cleanup/destructor against null m_api; check touch entity lookups in Load and Execute; tests: group5_test_demologic.cpp (`demologic_init_checks_api_and_service`, `demologic_load_and_execute_ignore_missing_touch`); DemoLogic exit=0.

### 274. `FALL::Execute` unbounded chain copy into `ids[256]`, uninitialized `ids[1]`, unchecked `BuildChainList`/`GetEntity` (`FALL`, `0x10001210`)

- Source `sd1_source/FALL/b_fall.cpp:73-82,114-116,309-321`; `FALL.h:14-20`; `ENGINE/g09_layer.h:30`, `g10_layer.cpp:231-265`, `g06_api1.cpp:767-775`.
- `dword *idList = (dword *)m_api->BuildChainList(m_id, &scanOut); dword ids[256]; memcpy(ids, idList, scanOut.count * sizeof(dword)); dword targetId = ids[1];`. `ENGINE_LAYER_CHAIN_CAPACITY = 0x400` (1024), and `Add_ChainNode` appends the root plus recursive children into `m_chain[1024]`; `BuildChainList` returns `m_chain` and `m_chainCount` (up to 1024), so a chain with >256 nodes overflows the 1024-byte `ids` stack array by up to 3072 bytes. If `m_nLayerIndex < 0`, `BuildChainList` returns 0 without writing `outCount`, leaving `scanOut.count` uninitialized before `memcpy`. When the chain has fewer than two nodes (typical leaf: count 1), `ids[1]` is read uninitialized (asm `0x10001395 mov edi,[esp+55Ch+var_3F0]`; ids base `var_3F4`), producing a garbage `targetId` passed to `UpdateEntityTransform`/`GetEntity`. In the `pos.y < -3.0f` branch, `GetEntity(id)` is dereferenced immediately (`1000247D call [eax+0A0h]`; `0x10002483 mov eax,[eax+10h]`, no test). Reference asm `10001210.asm`: `0x10001251 call [edx+154h]`, `0x10001257 mov ecx,[esp+var_490]`, `0x1000126A lea edi,[esp+var_3F4]`, `0x10001277 rep movsd` with no clamp.
- Reconstruction status: fixed in develop (2027-01-02): initialized scanOut.count, cleared the chain length when BuildChainList returns null so copy/target/sinking paths never read uninitialized ids, bounded chain memcpy/loop to FALL_CHAIN_ID_CAPACITY, defaulted missing ids[1] target to -1, and null-checked GetEntity in the sinking branch; tests: group3_fall (chain_copy_is_bounded_and_handles_missing_target); build.ps1 -Target FALL: OK.

### 275. `WS_PROGRESS::ProcessMessage` unbounded `strcpy` into `m_text[0x100]` and `Draw` stack copy (`WS_PROGRESS`, `0x100016A0`, `0x10001360`)

- Source `sd1_source/WS_PROGRESS/WS_PROGRESS.cpp:121-172,209-236`; `WS_PROGRESS.h:54-56`.
- In `MSG_ENGINE_SET_PARAMETER`, `m_value = cursor.PeekFloat(0); strcpy(m_text, cursor.PeekText(8));` copies the message text with no length limit into `char m_text[0x100]` (member at +0x90), overflowing following members (`m_child`, `m_color`, `m_direction`, `m_value`, ...). `Draw` then does `char text[0x100]; strcpy(text, m_text);` with no limit, overflowing the stack. Reference asm `100016A0.asm`: `0x10001767 lea edi,[esi+8]` (payload+8), `0x10001771 repne scasb`, `0x1000177D lea edx,[ebx+90h]`, `0x1000178C rep movsd`/`0x10001795 rep movsb` with no compare against 0x100; `10001360.asm` (`Draw`) `0x100014C6 rep movsd`/`0x100014D4 rep movsb` into the stack buffer. Separate from #56 (`MSG_XWINDOWS_SET_TEXT` local buffer).
- Reconstruction status: fixed in develop (2027-01-02): MSG_ENGINE_SET_PARAMETER text copy and Draw stack copy now use bounded copies with NUL termination into m_text[256]/text[256]; tests: ws_progress_set_parameter_text_is_bounded; WS_PROGRESS built OK.

### 276. `EXP_PIECE::ProcessMessage` passes `(x,x,x)` coordinates to the initial `"fire"` event (`exp_piece`, `0x10001430`)

- Source `sd1_source/exp_piece/exp_piece.cpp:71-75`.
- The `"lfff"` `MSG_ENGINE_SET_DATA` event sends `(double)m_value[0], (double)m_value[0], (double)m_value[0]` instead of `m_value[0], m_value[1], m_value[2]`; the child fire receives `(x,x,x)`. Reference asm `10001430.asm 0x10001567..1598`: `0x10001567 fld dword ptr [ebp+0]` loads only `m_value[0]`, stores one 8-byte double at `0x10001576`; `0x10001582..8C` pushes the same `edx:esi` pair three times; `0x1000158E push offset "lfff"`; `0x10001598 call [ebp+0B8h]`.
- Reconstruction status: fixed in develop (2027-01-02): Initial `"fire"` event now sends `m_value[0]`, `m_value[1]`, `m_value[2]` instead of repeating `m_value[0]` three times; tests: test_group1_exp_piece.cpp (`exp_piece_process_message_keeps_three_coordinates`); exp_piece build.ps1 OK; group1_exp_piece 2 tests / 10 checks / 0 failures.

### 277. `ANIMAL::Init` checks `m_renderService` twice instead of `m_secondaryService` (`animal`, `0x10001180`, `0x10001360`)

- Source `sd1_source/animal/ANIMAL.cpp:69-75,125-131`.
- After `m_secondaryService = (SOUND_API *)m_api->GetService(layer, 3)`, the guard repeats `if (!m_renderService) return 0;`; a missing layer-3 sound service passes `Init`, then `Execute` calls `m_secondaryService->PlaySoundByName("seal", ...)` when `(rand() & 0xFFF) == 0xFFF` → null deref. Reference asm `10001180.asm`: `0x100011CD/0x100011EA` store render at `+1B8h` and sound at `+1BCh`; `0x100011F0 mov eax,[esi+1B8h]; test eax,eax; jnz` checks render again; `10001360.asm` calls `[eax+0B4h]` through sound without test. Same pattern as #5 (`RAIN::Init`) in another module.
- Reconstruction status: fixed in develop (2027-01-02): Init checks `m_secondaryService` instead of repeating the render service check; tests: test/behavior/group2_test_animal.cpp (animal_init_rejects_missing_sound_service); animal OK.

### 278. `ANIMAL::Execute` uses uninitialized `m_frameCount` (`animal`, `0x10001360`)

- Source `sd1_source/animal/ANIMAL.cpp:7-14,59-112,114-123`; `ANIMAL.h:26`.
- `m_frameCount` (+0x158) is never initialized: base constructor `10001000.asm` clears `+0x84..+0xC3` (`rep stosd` ecx=0x10 at `0x1000100A`), `+0x104..+0x10F`, and `+0x140..+0x157` (`rep stosd` ecx=6 at `0x1000101E..31`), stopping before +0x158; `ANIMAL::Init` (`10001180.asm`) writes the other fields but never `+0x158`; `CreateEntity` (`10001150.asm`) only calls `operator new(0x1C0)` + constructor (no zero fill). `Execute` compares `if (m_handle >= 0 && m_frame >= (long)m_frameCount)` at `10001360.asm 0x10001396 cmp eax,[esi+158h]`, so the animation wrap bound is garbage (never wraps or resets to 1 depending on leftover memory).
- Reconstruction status: fixed in develop (2027-01-02): Init initializes m_frameCount to 1 and overrides it with GetFrameCount when a valid geometry handle is loaded; tests: test/behavior/group2_test_animal.cpp (animal_init_initializes_frame_count_and_signed_turn_rate); animal OK.

### 279. `ANIMAL::Init` computes `m_turnRate` twice and discards the signed range (`animal`, `0x10001180`)

- Source `sd1_source/animal/ANIMAL.cpp:98-110,138,158`.
- `m_turnRate = (float)rand() * (0.002f / 32767.0f) - 0.001f;` (line 101) is overwritten before any read by `randomValue = (float)rand() * 0.0002f; ... m_turnRate = randomValue * (1.0f / 32767.0f);` (lines 107-110), so the first draw is dead and `m_turnRate` is restricted to `[0, 0.0002]` instead of `[-0.001, 0.001]`. Reference asm `10001180.asm`: `0x100012C8 fstp [esi+1ACh]` (`m_forwardSpeed`), `0x100012E7 fstp [esi+1B0h]` (first `m_turnRate`), no read until overwritten at `0x1000134B fstp [esi+1B0h]`. (`Execute` still adds signed `m_headingDrift` separately at line 158, so total heading change is not always positive.)
- Reconstruction status: fixed in develop (2027-01-02): removed the dead first/discarded second turn-rate computation; m_turnRate now keeps the intended signed [-0.001, 0.001] range; tests: test/behavior/group2_test_animal.cpp (negative turn rate observed over seeded Init runs and range checked); animal OK.

### 280. `TOUCH::ProcessMessage` appends created entity ids to `m_items[256]` without bound (`TOUCH`, `0x10001110`)

- Source `sd1_source/TOUCH/TOUCH.cpp:55-92`; `TOUCH.h:22-27`.
- In `ENGINE_EVENT_ENTITY_CREATED`, `m_items[m_count] = m_api->GetEntity(...); ++m_count;` never compares `m_count` with 256; `m_items[256]` spans +0x84..+0x483 and `m_count` sits at +0x484. Reference asm `10001110.asm`: `0x100011C1 mov ecx,[esi+484h]`, `0x100011C7 mov [esi+ecx*4+84h],eax`, `0x100011CE..D5` increments/stores `m_count`; no `cmp ecx,100h`. More than 256 matching entity-created events overwrite `m_count` (with the entity handle), then `m_api`, `m_service` and adjacent heap; `Execute` then iterates corrupted `m_count`. `Init` (`10001040.asm`) registers the filtered event (`SetEvent(1, m_id, ENGINE_EVENT_ENTITY_CREATED, 0xF, 0x10)`).
- Reconstruction status: fixed in develop (2027-01-02): `ENTITY_CREATED` handler stops appending when `m_count` reaches `TOUCH_ITEM_COUNT`, preventing overwrite of `m_count`/adjacent fields; tests: test_group1_touch.cpp (`touch_process_message_bounds_created_entities`); TOUCH build.ps1 OK; group1_touch 1 test / 298 checks / 0 failures.

### 281. `CORE_ACTION::RunAction` stores integer-truncated hull/crew ratios (`CORE`, `0x100014a0`)

- Source: `sd1_source/CORE/a_action.cpp:465,478`: `(float)(player->m_ship.m_hullCur / player->m_ship.m_hullMax)` and `(float)(player->m_ship.m_crewCur / player->m_ship.m_crewMax)` (both pools are `int`, ratios `float`, `COMMON_H/player_types.h:82-87`).
- Reference `ref/rea/ida/CORE/asm/100014A0.asm` `0x1000205d..0x10002067` (`idiv ecx; mov [var_22938],eax; fild; fstp [ebp+520h]`) and `0x10002128..0x10002132` (`idiv ecx; fild; fstp [ebp+530h]`) perform integer division before the float conversion.
- Effect: after an add/repair action the stored ratio is 0 unless the pool is full (then 1), never the fractional share; consumers of `m_hullRatio`/`m_crewRatio` see wrong proportions. Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): `CORE_ACTION::RunAction` computes hull and crew ratios with float division before casting instead of integer division; tests: test/behavior/group8_core_test.cpp (`group8_run_action_ratio_fractions`); CORE clean.

### 282. `LCORE::SaveGame` dereferences a NULL player for an ownerless sea entity (`CORE`, `0x1000a430`)

- Source: `sd1_source/CORE/i_save.cpp:554-577`: `player` stays 0 when `m_slots[0].iface`/`GetEntity`/`lookupNode->m_owner` is missing; the `found` loop compares non-null `m_players[k]` with 0, leaves `found=0`, and line 577 calls `player->SaveToBuffer(&size)`.
- Reference `ref/rea/ida/CORE/asm/1000A430.asm` `0x1000aa65..0x1000aa8f` sets `edi=0`; `0x1000aab5..0x1000aab8` executes `mov ecx,edi; call sub_1000E3F0` (`PLAYER::SaveToBuffer`, `0x1000e3f0`) with no `test ecx`.
- Effect: crash while saving a sea location containing a `ship` entity without an owner (or a failed lookup). Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): `LCORE::SaveGame` writes an empty player record for ownerless/missing sea entities instead of dereferencing a NULL player; tests: verified by code inspection in `LCORE::SaveGame`; CORE behavior suite loaded and built clean; CORE clean.

### 283. `LCORE::LoadGame` reuses the first player's save buffer for later larger records and does not check the sea buffer (`CORE`, `0x1000b0f0`)

- Source: `sd1_source/CORE/i_save.cpp:776-782` allocates `saveBuffer` once (`if (!saveBuffer)`) but reads every record with its own `size`; `i_save.cpp:955-957` calls `ReadFile` with `seaBuffer` from an unchecked `malloc`.
- Reference `ref/rea/ida/CORE/asm/1000B0F0.asm` `0x1000b283..0x1000b293` (allocation only while `edi==0`) and `0x1000b93b..0x1000b958` (unchecked `_malloc(size)` then `ReadFile`) confirm the same shape.
- Effect: heap overflow on a save whose later player records are larger (or null dereference on sea-buffer allocation failure). Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): `LCORE::LoadGame` grows/reallocates the player save buffer when a later record is larger instead of reusing a too-small first buffer; sea entity record allocation failure is checked, cleaned up, and the buffer freed; tests: test/behavior/group8_core_test.cpp (`group8_load_game_grows_player_record_buffer`); CORE clean.

### 284. `LCORE::ProcessMessage(LPBYTE)` writes a player location for an unchecked `targetIndex` (`CORE`, `0x10004d40`)

- Source: `sd1_source/CORE/h_lcore.cpp:333-335`: `if (targetIndex >= 0 && targetIndex != m_selectedPlayer)` then `memcpy(&m_players[targetIndex]->m_profile.m_location, ...)` without `targetIndex < m_playerCount`.
- Reference `ref/rea/ida/CORE/asm/10004D40.asm`: case 804 at `0x100050a2`/`0x10005199`; guard `0x100051b8 cmp ecx,edi; jl` and `0x100051bc cmp ecx,[ebx+0A8h]`; no compare against `m_playerCount` (`[ebx+0A0h]`) before `0x100051c4 mov eax,[ebx+98h]; mov edi,[eax+ecx*4]; add edi,468h` and the 0x12-dword copy.
- Effect: malformed `MSG_CORE_SET_PLAYER_LOCATION` writes outside `m_players[]` (potential crash/corruption). Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): `LCORE::ProcessMessage` for `MSG_CORE_SET_PLAYER_LOCATION` checks `targetIndex < m_playerCount` before writing a player profile location; out-of-range targets are ignored; tests: test/behavior/group8_core_test.cpp (`group8_process_message_rejects_invalid_target_player_index`); CORE clean.

### 285. `LCORE::LoadSublevel` indexes `m_players[m_selectedPlayer]` without checking the selection (`CORE`, `0x10007f00`)

- Source: `sd1_source/CORE/g_lcore.cpp:350-351` guards the first hookup with `coreNode && m_selectedPlayer >= 0`, but the second hookup at lines 358-359 has only `if (coreNode)` before `m_players[m_selectedPlayer]`.
- Reference `ref/rea/ida/CORE/asm/10007F00.asm`: first hookup `0x10008245..0x1000825c` checks `test ecx,ecx; jl`; second `0x100082cc..0x100082df` checks only `test eax,eax` (coreNode) and loads `m_players[m_selectedPlayer]` unconditionally.
- Effect: OOB read/crash when loading a sublevel with `m_selectedPlayer == -1`. Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): `LCORE::LoadSublevel` second `coreNode` hookup now also checks `m_selectedPlayer >= 0` before indexing `m_players`; tests: test/behavior/group8_core_test.cpp (`group8_load_sublevel_skips_owner_without_selected_player`); CORE clean.

### 286. `CORE_ACTION::ParseLocation`/`RunAction` scan for delimiters past the NUL terminator (`CORE`, `0x10003680`, `0x100014a0`)

- Source: `sd1_source/CORE/a_action.cpp:840-845` (`while (text[dot] != '.')`) and `a_action.cpp:799-814` (`while (dialogSpec[firstColon] != ':')`, `while (dialogSpec[secondColon] != ':')`).
- Reference `ref/rea/ida/CORE/asm/10003680.asm` `0x1000368d..0x10003694` and `100014A0.asm` DLINK `0x1000324d..0x10003256`/`0x1000329f..0x100032a8` contain the same unbounded scans.
- Effect: action/location text without the expected delimiter reads past the string/file buffer. Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): `ParseLocation` and the `SET DLINK` parser scan only up to the string NUL terminator; malformed text without delimiters no longer reads past the buffer and malformed DLINK specs are ignored; tests: test/behavior/group8_core_test.cpp (`group8_parse_location_delimiter_scan`, `group8_run_action_invalid_dlink_does_not_scan_past_end`); CORE clean.

### 287. `CORE_ACTION::RunAction` inlined `ParseQuotedValue` overflows `g_scriptArgs[].text` (`CORE`, `0x100014a0`)

- Source: `sd1_source/CORE/b_run_internal.h:21` (`strcpy(out, quotedValue)`) writes into the 260-byte `SCRIPT_ARG_SLOT::text` (`CORE/CORE.h:215-219`); called from `a_action.cpp:276,285`.
- Reference `ref/rea/ida/CORE/asm/100014A0.asm` `0x10001585..0x100015e5` performs the same unbounded inline copy (`rep movsd`/`rep movsb`).
- Effect: a long quoted action argument overwrites adjacent `g_scriptArgs`/globals. Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): `ParseQuotedValue` takes the destination capacity and copies at most `capacity - 1` bytes with a NUL terminator instead of unbounded `strcpy` into `g_scriptArgs[].text`; tests: test/behavior/group8_core_test.cpp (`group8_parse_quoted_value_bounds`); CORE clean.

### 288. `CORE_ACTION::RunAction` appends a quest record through an unchecked `CreateFileA` handle (`CORE`, `0x100014a0`)

- Source: `sd1_source/CORE/a_action.cpp:419-431`: `out = CreateFileA(m_text, 0x40000000u, 1u, 0, 4u, 0x80u, 0);` for `RESOURCE\QUESTS\english.qst`, followed by `SetFilePointer(out,...)`, four `WriteFile(out,...)`, `CloseHandle(out)` with no `INVALID_HANDLE_VALUE` test, then `wsprintfA(m_text, g_eventText[5])` success log.
- Reference `ref/rea/ida/CORE/asm/100014A0.asm`: the first open (`RESOURCE\TEXTS\RECORDS\%s.rcd`, `0x10001bf8`) is checked (`0x10001c00 cmp edi,0FFFFFFFFh; jnz 0x10001C75`, error `"Missing record file"`), but the second open (`"RESOURCE\\QUESTS\\english.qst"`, `0x10001d86`) goes straight to `SetFilePointer` (`0x10001d94..0x10001d95`) and `WriteFile` (`0x10001dd7`, `0x10001de8`, `0x10001dfc`, `0x10001e0d`) with no handle test.
- Effect: if the quest file cannot be opened, the action still reports success and silently loses the record append. Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): `CORE_ACTION::RunAction` checks the quest `CreateFileA` handle before writing; on failure it frees the record buffer and logs a missing-quest message instead of reporting success. Also closes the record handle on its allocation failure; tests: test/behavior/group8_core_test.cpp (`group8_record_action_requires_quest_file_handle`); CORE clean.

### 289. `CORE_DIALOG::Parse` writes past `m_links[256]` for records with more than 256 active links (`CORE`, `0x1000cf20`)

- Source: `sd1_source/CORE/e_dialog.cpp:161-168` writes `m_links[m_linkCount]` and increments without a capacity check; `sd1_source/CORE/CORE.h:184` declares `m_links[CORE_DIALOG_LINK_CAPACITY]` (capacity 256, defined at `CORE/CORE.h:57`).
- Reference `ref/rea/ida/CORE/asm/1000CF20.asm` `0x1000cffa..0x1000d045` indexes with `m_linkCount` (`[edi+1A0h]`, `shl ecx,4`), stores at `+1ACh`, and `inc [edi+1A0h]` with no `cmp ... 100h`.
- Effect: object corruption/crash on a dialog record with >256 active links; stock 554 `.d` files have max 5 active links per record, so this is latent on modified data. Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): `CORE_DIALOG::Parse` only stores links while `m_linkCount < CORE_DIALOG_LINK_CAPACITY`, preventing writes past `m_links[256]`; tests: test/behavior/group8_core_test.cpp (`group8_dialog_parse_link_capacity`); CORE clean.

### 290. `COORDINATOR::GetValue`/`SetValue` type 2 use `m_ints[index]` instead of `m_vecs[index]` (`coordinator`, `0x100015d0`, `0x10001640`)

- Source: `sd1_source/coordinator/coordinator.cpp:267-269,288-290` copy `sizeof(CVECTOR)` at `&m_ints[index]` (stride 4) instead of `CVECTOR m_vecs[32]` (stride 12).
- Reference `ref/rea/ida/coordinator/asm/100015D0.asm` (`0x100015f5 lea ecx,[ecx+edx*4+90h]`) and `10001640.asm` (`0x10001665` same) use the `m_ints` base (`+0x90`); `GetVec3` (`10001770.asm` `0x10001784 lea ecx,[ecx+eax*4+190h]`, stride 12) shows the true `m_vecs` base `+0x190`.
- Effect: every type-2 vector read/write uses the wrong storage; `SetValue` at index 30 corrupts `m_floats[0]`, at index 31 corrupts `m_floats[0..1]`. Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): `GetValue`/`SetValue` type 2 now copy `CVECTOR` data from/to `m_vecs[index]` rather than `m_ints[index]`; tests: test_group1_coordinator.cpp (`coordinator_value_type2_uses_vector_storage`); coordinator build.ps1 OK; group1_coordinator 4 tests / 29 checks / 0 failures.

### 291. `COORDINATOR::GetVec3`/`SetVec3` dereference NULL out/in pointers (`coordinator`, `0x10001770`, `0x100017b0`)

- Source: `sd1_source/coordinator/coordinator.cpp:339-359` check only `index`, then write/read `*out`/`*in`.
- Reference `ref/rea/ida/coordinator/asm/10001770.asm` tests only `arg_0` (index) before `mov [edx],eax`; `100017B0.asm` tests only `arg_0` before `mov edi,[esi]`.
- Effect: NULL dereference; preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): `GetVec3` and `SetVec3` reject null output/input pointers; tests: test_group1_coordinator.cpp (`coordinator_vec3_rejects_null_pointers`); coordinator build.ps1 OK; group1_coordinator 4 tests / 29 checks / 0 failures.

### 292. `COORDINATOR::Execute` dereferences unchecked `GetLayerData`/`GetLight` results (`coordinator`, `0x10001210`)

- Source: `sd1_source/coordinator/coordinator.cpp:99,128` (writes through both results).
- Reference `ref/rea/ida/coordinator/asm/10001210.asm`: `0x10001258/0x10001262 call [eax+74h]`, result `edi` used at `0x10001297 mov [edi],ebp`; `0x10001328 call [edx+0A0h]`, result used at `0x1000133a..0x10001344` — no tests.
- Effect: NULL dereference when layer data/light node is unavailable; preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): `Execute` checks `GetLayerData()` and `GetLight()` results before dereferencing them; tests: test_group1_coordinator.cpp (`coordinator_execute_handles_missing_layer_data_and_light`); coordinator build.ps1 OK; group1_coordinator 4 tests / 29 checks / 0 failures.

### 293. `COORDINATOR` constructor does not check the 64 KiB gamma buffer allocation (`coordinator`, `0x100010e0`)

- Source: `sd1_source/coordinator/coordinator.cpp:49` (`m_texbuf = new byte[GAMMA_RAMP_BYTES]`); `Execute` writes through it at `:119`.
- Reference `ref/rea/ida/coordinator/asm/10001000.asm` `0x10001140 call operator new`, `0x10001148 mov [esi+310h],eax` with no NULL check.
- Effect: NULL write on allocation failure; preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): `Init` fails if the gamma buffer allocation is null and `Execute` skips gamma generation when `m_texbuf` is null; tests: test_group1_coordinator.cpp (`coordinator_handles_missing_gamma_buffer`); coordinator build.ps1 OK; group1_coordinator 4 tests / 29 checks / 0 failures.

### 294. `CBoarding::Init` passes an uninitialized `m_entityB` with `m_flags = 5` (`Boarding`, `0x10003000`)

- Source: `sd1_source/Boarding/e_init.cpp:18,63-69`; `cameraDesc` is only partly filled, then `AddCamera(&cameraDesc)` copies it and reads `m_entityB` because flag 4 is set.
- Reference `ref/rea/ida/Boarding/asm/10003000.asm` `0x1000314e` stores `flags=5`, `0x1000317d` writes `m_entityA`; `m_entityB` (`+0xC`) is never written; `0x10003192` calls `AddCamera` (`[edx+110h]`); `ENGINE/g09_layer.cpp:1407-1435` reads `m_entityB` when `flags & 4`.
- Effect: arbitrary stack garbage can resolve to an entity handle and set `m_flags2 |= 2` on another entity. Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): memset the ENGINE_CAMERA_RECORD and set m_entityB = -1 before AddCamera so no stack garbage entity handle is resolved; tests: build and source verification; full CBoarding::Init path requires game asset/decoration setup and is not runnable in the unit harness; Boarding OK.

### 295. `CActorController::StartAction` indexes `m_actions[-1]` for an unknown action id (`Boarding`, `0x10001280`)

- Source: `sd1_source/Boarding/b_actor.cpp:107-148`: `FindAction` may return `-1`; only the power check is guarded; for `id != 0` the code sets `m_currentAction=-1` and reads `&m_actions[index]` (start/end/power).
- Reference `ref/rea/ida/Boarding/asm/10001280.asm`: `0x1000128b call sub_10001900` (FindAction); `0x10001295 cmp edi,-1; jz` skips only the power check; `0x100012d0 mov [esi+1Ch],edi`; `0x10001309 lea eax,[edi+edi*4]; 0x10001314 lea ecx,[ecx+eax*4]` (stride 20) reads `m_actions[-1]`.
- Effect: OOB reads/state corruption on a missing action record; preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): StartAction returns 0 for an unknown action id (index < 0) after stopping the previous action, without indexing m_actions[-1]; tests: test/behavior/group2_test_boarding.cpp (boarding_actor_unknown_action_is_rejected); Boarding OK.

### 296. `CBoarding::EndBoarding` appends `"_"` to the location name without bounds (`Boarding`, `0x10004c60`)

- Source: `sd1_source/Boarding/e_boarding.cpp:567,596`: `strcat(..., "_")` on `PLAYER_LOCATION::m_name[64]`.
- Reference `ref/rea/ida/Boarding/asm/10004C60.asm` `0x10004d26 lea edi,[edx+468h]`, `0x10004d34 repne scasb`, `0x10004d36 mov ax,word_10011558`, `0x10004d3c mov [edi-1],ax` (inlined `strcat`).
- Effect: long/corrupt location name overflows `m_name`; preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): both EndBoarding location suffix appends check remaining capacity before writing '_' and NUL; tests: test/behavior/group2_test_boarding.cpp (boarding_end_boarding_name_append_is_bounded); Boarding OK.

### 297. `CBoarding::LoadMan` leaks its newly created `model` entity on error paths (`Boarding`, `0x100040d0`)

- Source: `sd1_source/Boarding/f_loading.cpp:298-304,379-384,403-407,410-421`.
- Reference `ref/rea/ida/Boarding/asm/100040D0.asm`: `0x10004112/0x10004117` creates `"model"` via `[eax+8Ch]`; early returns (`0x10004122`, `0x10004158`, etc.) and catch paths do not call `DeleteEntity` (`[edx+94h]` is called only at `0x1000455b` after `Send_Message` failure at `0x10004545/0x10004550`).
- Effect: leaked entities on missing/malformed character IDF or model-load failure; preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): LoadMan deletes the created model entity on IDF-open, nation, missing-field and exception error paths; tests: test/behavior/group2_test_boarding.cpp (boarding_load_man_deletes_created_model_on_error); Boarding OK.

### 298. `CBOARDING_HUD::Setup` dereferences a NULL `GetFont` result (`Boarding`, `0x10005ca0`)

- Source: `sd1_source/Boarding/h_hud.cpp:33-35,94-104`; only `m_font == INVALID_FONT` is checked, then `fontObj->m_fontHeight` is used.
- Reference `ref/rea/ida/Boarding/asm/10005CA0.asm`: `0x10005ec9 call [edx+34h]` (GetFont), result kept in `edi`, used at `0x10005f38 fild [edi+1314h]` with no test.
- Effect: NULL dereference when the font handle resolves to no object; preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): CBOARDING_HUD::Setup returns 0 when GetFont returns null before using fontObj; tests: test/behavior/group2_test_boarding.cpp (boarding_hud_setup_guards_null_font); Boarding OK.

### 299. `CActorController::LoadActionFile` ignores `realloc` failure and always returns 0 (`Boarding`, `0x10001e60`)

- Source: `sd1_source/Boarding/f_loading.cpp:48-52,118-121`.
- Reference `ref/rea/ida/Boarding/asm/10001E60.asm`: `0x10002020 _realloc` → `0x10002028 mov [ebx+14h],eax`; `0x1000225a _realloc` → `0x10002262 mov [ebx+14h],eax`; both unchecked; return `0` at `0x10002281`.
- Effect: NULL write/leak on allocation failure and silent load failures; preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): LoadActionFile checks realloc results, preserves old pointer on failure, frees on zero actions, and returns 1 on successful load; tests: test/behavior/group2_test_boarding.cpp (boarding_load_action_file_returns_success, empty IDF returns 1); Boarding OK.

### 300. `DIALOG_TERMINAL::LoadDialog` reads an uninitialized local into `m_nodeCount` (`DIALOG_TERMINAL`, `0x10002f70`)

- Source: `sd1_source/DIALOG_TERMINAL/a_main.cpp:904,931,950`: `char recordData[...]` is never initialized before `m_nodeCount = *(int *)recordData;`, then overwritten at line 950.
- Reference `ref/rea/ida/DIALOG_TERMINAL/asm/10002F70.asm` `0x1000307c mov edx,[esp+9ACh+var_894]` → `0x10003083 mov [esi+26080h],edx`; overwritten at `0x10003177 mov [esi+26080h],edx`; `notes/dialog_terminal.md:487-494` documents it.
- Effect: undefined stack read/warning only; preserved to match `ref/`.
- Reconstruction status: fixed in develop during the 2027-01-02 lint cleanup;
  the dead uninitialized read into `m_nodeCount` was removed (it was
  overwritten unconditionally later).

### 301. `DIALOG_TERMINAL::WrapText` indexes `line[strlen(line)-1]` on an empty buffer (`DIALOG_TERMINAL`, `0x10003700`)

- Source: `sd1_source/DIALOG_TERMINAL/a_main.cpp:819-821,837,890-893`: `line` is only zeroed and never filled, so both CR/LF checks read `line[-1]`; a stack byte of 13/10 decrements `charCount` (possibly to -1, then `lines[lineIndex][-1] = 0` corrupts the record).
- Reference `ref/rea/ida/DIALOG_TERMINAL/asm/10003700.asm` `0x100038f1..0x100038f6` and `0x1000390a..0x1000390f` compute `strlen(line)` (`repne scasb`), `dec ecx`, then compare `[line+ecx-1]` with 0Dh/0Ah; `line` is only zeroed at `0x10003717/0x100037e1`.
- Effect: OOB stack read and potential dropped character/lineCount corruption; preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): WrapText checks strlen(line) > 0 before peeking line[length-1] and clamps charCount to [0, capacity-1]; tests: dt_wrap_text_handles_empty_and_long_text_without_overflow; DIALOG_TERMINAL built OK.

### 302. `DIALOG_TERMINAL::WrapText` has unbounded `sourceText` copy and `lineIndex` (`DIALOG_TERMINAL`, `0x10003700`)

- Source: `sd1_source/DIALOG_TERMINAL/a_main.cpp:819-829,894-896`: `strcpy(sourceText, text)` into an 8192-byte stack buffer, and `lines[lineIndex+1]` with unbounded `lineIndex` in `DT_LINE_RECORD::lines[25]`/`m_lines[16]`.
- Reference `ref/rea/ida/DIALOG_TERMINAL/asm/10003700.asm` (frame `0x241C`; `0x1000373b..0x10003750` clears 0x2000; `0x10003752..0x1000377c` is an unbounded inlined `strcpy` into `Source`; unbounded `lineIndex`).
- Effect: stack/object corruption for oversized or heavily wrapped dialog text; preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): WrapText bounds sourceText copy, line text copies, lineIndex against DIALOG_TERMINAL_LINE_COUNT and index against DIALOG_TERMINAL_LINE_RECORD_COUNT; tests: dt_wrap_text_handles_empty_and_long_text_without_overflow; DIALOG_TERMINAL built OK.

### 303. `DT_TEXT::SelectRecord`/`LoadDialog` trust `m_linkCount` past `m_links[256]`/`m_lines[16]` (`DIALOG_TERMINAL`, `0x10003d00`, `0x10002f70`)

- Source: `sd1_source/DIALOG_TERMINAL/c_text.cpp:164-168` increments `m_linkCount` without a 256 cap; `a_main.cpp:932-943` indexes `m_nodes[i]` and calls `WrapText(entryBuffer, i+1)` (`m_lines[16]`); `DIALOG_TERMINAL.h:73,99,130`.
- Reference `ref/rea/ida/DIALOG_TERMINAL/asm/10003D00.asm` `0x10003dda..0x10003e25` uses `m_linkCount` (`[edi+1A0h]`, `shl ecx,4`) without a capacity test; `10002F70.asm` loops to `m_linkCount`. Stock 554 `.d` files have max 5 active links per record (`IsLinkOne`: third field == `1`).
- Effect: object overflow on crafted dialogs with >15/>256 active links; preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): SelectRecord stops at DIALOG_TERMINAL_NODE_COUNT links; LoadDialog clamps linkCount to the line record capacity and m_nodeCount follows processed links; tests: `dt_wrap_text_handles_empty_and_long_text_without_overflow` (index/line bounds) and `dt_select_record_caps_link_count` (guard-page 300-link record returns 1 with `m_linkCount == 256`); DIALOG_TERMINAL built OK.


### 304. `DT_TEXT::GetLink` and `FindTag` read/copy dialog strings without bounds (`DIALOG_TERMINAL`, `0x100040b0`, `0x10003f70`)

- Source: `sd1_source/DIALOG_TERMINAL/c_text.cpp:214-240,249-275,313-319` (`strcpy` into `targetName[256]`/`g_linkText[0x104]`; token loop without `m_fileSize` bound).
- Reference `ref/rea/ida/DIALOG_TERMINAL/asm/100040B0.asm` `0x10004145..0x1000415c` and `0x10004178..0x1000419e` (unbounded inlined strcpy); `10003F70.asm` `0x1000400e..0x10004024` and `0x10004047..0x1000405d` (unbounded token cycles).
- Effect: overflow/OOB read on crafted dialog tags; preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): FindTag stops token scans at m_fileSize; GetLink copies target/action strings with available-size and destination-capacity bounds; tests: `dt_text_find_tag_and_get_link_are_bounded` and `dt_text_tag_and_link_stay_inside_file_boundary` (guard-page boundary for FindTag/GetLink); DIALOG_TERMINAL built OK.


### 305. `QUEST_EDITOR::BuildDialogs` strips four characters from `"*.d"` dialog filenames (`QUEST_EDITOR`, `0x100039e0`)

- Source: `sd1_source/QUEST_EDITOR/quest_ui.cpp:365-379` computes `extensionLength = strlen("*.dlg") - 1` (4) but searches `"*.d"` and writes `fileName[strlen(fileName) - extensionLength] = 0`.
- Reference `ref/rea/ida/QUEST_EDITOR/asm/100039E0.asm` `0x10003b3d push "*.d"`, `0x10003b5a mov edi,"*.dlg"`, `0x10003b62 repne scasb`, `0x10003b64 not ecx`, `0x10003b66 add ecx,-2` → 4.
- Effect: every `.d` name is truncated by two extra characters; names shorter than four characters write before the buffer. Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): BuildDialogs computes the extension length from its actual *.d filter (2) and strips only when the filename is long enough; tests: quest_build_dialogs_strips_dialog_extension; QUEST_EDITOR built OK.

### 306. `QUEST_EDITOR::FormatContent` concatenates into `g_textBuffer` without a remaining-size check (`QUEST_EDITOR`, `0x100033c0`)

- Source: `sd1_source/QUEST_EDITOR/quest_ui.cpp:245,266,270,280,292` repeatedly `strcat`s `formatBuffer[256]` into the 0x104-byte global `g_textBuffer`.
- Reference `ref/rea/ida/QUEST_EDITOR/asm/100033C0.asm` (row 100%; destination `byte_1000C5B4` = `g_textBuffer`) matches.
- Effect: global overflow for large/crafted quest records; preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): FormatContent appends every formatted fragment through AppendBoundedText with the g_textBuffer capacity; tests: quest_format_content_bounds_and_valid_formatting; QUEST_EDITOR built OK.

### 307. `QUEST_EDITOR::FormatContent` trusts record lengths and uses `m_used > 7` as a per-string guard (`QUEST_EDITOR`, `0x100033c0`)

- Source: `sd1_source/QUEST_EDITOR/quest_ui.cpp:250-295` copies `AREA_INFO`/reads strings without `remainingSize`/`offset` bounds; line 275 checks `m_used > 7` instead of the remaining length.
- Reference `ref/rea/ida/QUEST_EDITOR/asm/100033C0.asm` `0x100034ca cmp dword ptr [ebp+4288h], 7` matches.
- Effect: OOB reads/infinite/incorrect offsets on malformed quest data; preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): FormatContent clamps m_used to m_buffer, bounds type table indices, offset/remainingSize operations and string lengths before reading; case `'s'` validates lengths in unsigned `dword` arithmetic before offset updates and returns early on a missing length dword; tests: `quest_format_content_bounds_and_valid_formatting` includes high-bit lengths `0xFFFFFFFF`/`0xFFFFFC18`/`0x80000000`; QUEST_EDITOR built OK.


### 308. `QUEST_EDITOR::LoadContent` copies a record-size-controlled length into `m_buffer[0x4097]` (`QUEST_EDITOR`, `0x10002d20`)

- Source: `sd1_source/QUEST_EDITOR/quest_ui.cpp:144-147` ignores the `LoadRecord` result and `memcpy`s `m_record.size` bytes without checking `sizeof(m_buffer)`; line 139 passes possibly-NULL `GetRecordName` to `%s`.
- Reference `ref/rea/ida/QUEST_EDITOR/asm/10002D20.asm` `0x10002e73 call sub_10004F10` (result ignored), then `0x10002e78..0x10002ea8` inlined `memcpy` into `[ebx+1F0h]` (`m_buffer`) from `m_data` with size `m_record.size`, no 0x4097 check.
- Effect: object corruption/crash on crafted/large quest record or failed load; preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): LoadContent handles GetRecordName NULL and LoadRecord failure, clamps record size to m_buffer capacity and only copies available data; tests: quest_load_content_clamps_record_size_and_handles_missing_record; QUEST_EDITOR built OK.

### 309. `QUEST_EDITOR::ProcessMessage` copies unbounded edit text into `m_name` and `g_record` fields (`QUEST_EDITOR`, `0x10001950`)

- Source: `sd1_source/QUEST_EDITOR/QUEST_EDITOR.cpp:177,192,197,336,345` (`strcpy` from message/edit-control text into `m_name[MAX_PATH]` and 64-byte `g_record.name/begin/complete`; `strcat(m_name, ".ql")` at 346).
- Reference `ref/rea/ida/QUEST_EDITOR/asm/10001950.asm` contains the same unbounded inlined `strcpy` sequences (row 96.96%, codegen tie only).
- Effect: overflow/corruption with long user input; preserved to match `ref/`. (Self-copy at line 348 is existing `#3`.)
- Reconstruction status: fixed in develop (2027-01-02): Bounded m_name, g_record.name/begin/complete copies and .ql formatting in ProcessMessage; removed the self-copy; tests: quest_name_edit_is_bounded_and_not_self_copied; quest_record_fields_are_bounded; QUEST_EDITOR built OK.

### 310. `PLAYER::AddGoodsCount` clamps `m_profile.m_items` instead of `m_ship.m_goods` (`TOOLS_SHIPEDITOR`, `0x10001d60`)

- Source: `sd1_source/TOOLS_SHIPEDITOR/d_state.cpp:99-101`: increments `m_ship.m_goods[itemIndex]`, then `if (m_profile.m_items[itemIndex] < 0) m_profile.m_items[itemIndex] = 0;`.
- Reference `ref/rea/ida/TOOLS_SHIPEDITOR/asm/10001D60.asm` `0x10001db7..0x10001dc0` adds at `[ebx+edi*4+560h]`; `0x10001dc7..0x10001dd2` clamps at `[ebx+edi*4+1D4h]` — two different arrays.
- Effect: ship goods can go negative and the profile item count is corrupted; preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): Clamp `m_ship.m_goods[itemIndex]` instead of `m_profile.m_items[itemIndex]` after adding goods count; tests: group5_test_tools_shipeditor.cpp (`shippeditor_add_goods_clamps_ship_goods`); TOOLS_SHIPEDITOR exit=0.

### 311. `SHIP_EDITOR` copies unbounded edit-control text into fixed name/path buffers (`TOOLS_SHIPEDITOR`, `0x100046b0`, `0x10004ad0`)

- Source: `sd1_source/TOOLS_SHIPEDITOR/f_main.cpp:339-341` (`strcpy` into `m_ship.m_shipName[0x20]`), `404,419` (`sprintf` into `pathBuffer[256]`), `425` (`strcpy` into `m_currentShipName[0x100]`).
- Reference `ref/rea/ida/TOOLS_SHIPEDITOR/asm/100046B0.asm` `0x10004710..0x1000472e` (inlined strcpy into `byte_100458A0`) and `10004AD0.asm` `0x10004b29` (`sprintf` into 256-byte stack buffer) / `0x10004c11..0x10004c2f` (inlined strcpy into `[esi+0ECh]`) match.
- Effect: user-entered long ship name overflows stack/object memory; preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): Bounded edit-text copy into m_shipName/model, bounded path formatting in SaveShip/LoadShip, and bounded m_currentShipName copy; overlong paths abort save/load instead of overflowing; tests: group5_test_tools_shipeditor.cpp (`shippeditor_update_controls_bounds_strings`); TOOLS_SHIPEDITOR exit=0.

### 312. `SHIP_EDITOR::LoadShip` reads 792 bytes from the 740-byte `empty.shp` without checking short reads (`TOOLS_SHIPEDITOR`, `0x10004c40`)

- Source: `sd1_source/TOOLS_SHIPEDITOR/f_main.cpp:441-443` ignores `fread` results for 4 + 0x2F0 + 0x24 bytes; `RESOURCE\SHIPS\reserved\empty.shp` is 740 bytes.
- Reference `ref/rea/ida/TOOLS_SHIPEDITOR/asm/10004C40.asm` `0x10004c8e push 4`, `0x10004c9d push 2F0h`, `0x10004caf push 24h` with no result check.
- Effect: on stock `New Ship` the tail fields of `m_ship` and all of `m_shipSkills` remain zero (LoadShip first calls SaveShip→UpdateFromControls, which memsets the three structs); the loader/format mismatch silently drops data when a longer prefix is present. Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): ReadShip blocks via zero-filling ReadFileBlock helper and check fread results; short stock/truncated files leave deterministic zeroed tail without stale data; tests: group5_test_tools_shipeditor.cpp (`shippeditor_load_ship_short_read_zeroes_tail`); TOOLS_SHIPEDITOR exit=0.

### 313. `WORLD_DATA::Load*` loops fill fixed arrays without capacity checks (`TOOLS_SHIPEDITOR`, `TARGET`, `FANTOMS`, `ABORDAGE_LOADER`, multiple anchors)

- `TOOLS_SHIPEDITOR` (`sd1_source/TOOLS_SHIPEDITOR/c_world.cpp:43+,94-118,126-143,153-174,190-209,225-240,256-278`):
  - Source: `sd1_source/TOOLS_SHIPEDITOR/c_world.cpp:43+,94-118,126-143,153-174,190-209,225-240,256-278` advance `m_*Count` and index `m_ships/m_cannons/m_nations/m_officers/m_items/m_skills/m_islands` with no upper bound.
  - Reference bodies match; `COMMON_H/world_data.h` capacities are ships[64], cannons[32], nations[5], islands[48], officers[16], items[128], skills[32]. Stock IDF counts (44 ships, 3 cannons, 5 nations, 6 officers, 47 items, 9 skills, 29 islands_x) fit; nations is exactly 5/5.
  - Effect: OOB write on oversized/modified IDF; preserved to match `ref/`.
- `TARGET` (`0x10001E40`, `0x10002900`, `sd1_source/TARGET/e_loaders.cpp:33-283`):
  - Source: `sd1_source/TARGET/e_loaders.cpp:33-283` (`LoadShips`/`LoadCannons`/`LoadNations`/`LoadOfficers`/`LoadItems`/`LoadSkills`/`LoadIslands`).
  - Reference: `ref/rea/ida/TARGET/asm/10001E40.asm` `0x10001e79..0x10001ea1`, `10002900.asm` `0x10002916..0x10002946` and other loaders loop over `FindField` without capacity checks (e.g. nations has no compare against 5).
  - Effect: overflow with longer IDF files; shipped counts fit (nations 5/5). Additionally `LoadOfficers` `memset`s the record before `FindField`, so on 16 rows the zeroed record past the end overwrites `m_officerCount`/`m_items`.
- `FANTOMS` (`0x100013E0`, `0x10003940`, `0x100040A0`, `0x10004400`, `0x10004900`, `0x10004A70`, `0x10004CB0`; `d_data.cpp`/`e_data2.cpp`/`a_fantoms.cpp`):
  - Source: `sd1_source/FANTOMS/d_data.cpp:21-205`, `e_data2.cpp:20-121`, `a_fantoms.cpp:99-114`; capacities in `world_data.h`/`FANTOMS.h:20-27,103-104`.
  - Reference: `ref/rea/ida/FANTOMS/asm/10003940.asm` (`0x10003979..0x100039a1`), `100040A0.asm` (`0x100040c6..0x100040f5`), `10004400.asm` (`0x10004420..0x10004448`), `10004900.asm` (`0x10004942..0x10004951`), `10004A70.asm` (`0x10004aa3..0x10004ab2`), `10004CB0.asm` (`0x10004ce3..0x10004cf2`), `LoadGoods` `100013E0.asm` (`0x1000143d..0x100014a5`) loop over `FindField` without capacity checks.
  - Effect: overflow with longer IDF files; shipped data fits within limits.
- `ABORDAGE_LOADER` (`0x10002590`, `0x10002940`, `0x10002AE0`, `0x10002BC0`, `0x10002DE0`, `0x10002EB0`, `0x10002FC0`; `sd1_source/ABORDAGE_LOADER/c_world.cpp:57,110,142,167-173,208,243,274`):
  - Source: `sd1_source/ABORDAGE_LOADER/c_world.cpp:57` (`LoadShips`), `:110` (`LoadCannons`), `:142` (`LoadNations`), `:167-173` (`LoadOfficers`; `memset` at `:169` before `FindField` at `:171`), `:208` (`LoadItems`), `:243` (`LoadSkills`), `:274` (`LoadIslands`); fixed capacities in `sd1_source/COMMON_H/world_data.h:7-13` are ships[64], cannons[32], nations[5], islands[48], officers[16], items[128], skills[32].
  - Reference: `ref/rea/ida/ABORDAGE_LOADER/asm/10002590.asm` (`LoadShips`), `10002940.asm` (`LoadCannons`), `10002AE0.asm` (`LoadNations`), `10002BC0.asm` (`LoadOfficers`: `0x10002c06 rep stosd` zeroes the record before `FindField`), `10002DE0.asm` (`LoadItems`: `0x10002df7 rep stosd`), `10002EB0.asm` (`LoadSkills`), `10002FC0.asm` (`LoadIslands`); loops are bounded only by `m_recordCount`/`FindField`, with no compare against `0x40/0x20/5/0x30/0x10/0x80/0x20`.
  - Effect: oversized/modified IDF files overwrite adjacent `ABORDAGE_LOADER_WORLD_DATA` fields; in `LoadOfficers` the `memset` before `FindField` clears memory past `m_officers[15]` (counter/`m_items`) even on exactly 16 records.
- `MAP` (`0x1000BBD0`, `0x1000C330`, `0x1000C690`, `0x1000C810`, `0x1000CB90`, `0x1000CD00`, `0x1000CF40`; `sd1_source/MAP/8b_worlddata.cpp:33-245`): seven `WORLD_DATA::Load*` loops increment counters and index the fixed arrays without capacity checks; `CMainMap::LoadIslands`/`LoadAnchors` (`sd1_source/MAP/10_cmainmap1.cpp:365-435,449-466`) likewise omit the 64/10 caps. Reference rows match 100%; full entry #418.
- `RANSACK` (`0x10004D30`, `0x10005490`, `0x100057F0`, `0x10005970`, `0x10005CF0`, `0x10005EC0`, `0x10006100`; `sd1_source/RANSACK/b_data.cpp:44-253`): all seven loaders lack capacity compares and `LoadOfficers` `memset`s before `FindField`; `ref/rea/ida/RANSACK/asm/10004D30.asm` `0x10004d69..0x10004da1` computes `&m_ships[count]` with no compare against 64. Full entry #422.
- `CANNON` (`0x10007180`, `0x100078E0`, `0x10007C40`, `0x10007DC0`, `0x10008140`, `0x10008310`, `0x10008550`, `0x10008880`; `sd1_source/CANNON/b_world.cpp:43-250`): seven `WORLD_DATA::Load*` fill fixed arrays without capacity checks (`sd1_source/COMMON_H/world_data.h:7-13`); all rows match 100%, and CANNON was not listed in #313 before.
- `SKIP_TIME` (`0x10001640`, `0x10001DA0`, `0x10002100`, `0x10002280`, `0x10002600`, `0x100027D0`, `0x10002A10`; `sd1_source/SKIP_TIME/c_world.cpp:55-305`; `sd1_source/SKIP_TIME/SKIP_TIME.h:52-101`): `WORLD_DATA::Load*` loops have no capacity compares (e.g. `10001640.asm` loop without `cmp 64`, `10001DA0.asm` `0x10001ed9`/`0x1000207e`, `10002280.asm` `0x100022c9`, `100027D0.asm` `0x1000288e`, `10002A10.asm` `0x10002b3b`), and `LoadOfficers` `memset`s before `FindField`; see #345 and #370 for the loader field/record-clearing defects.
- Reconstruction status: fixed in develop (2027-01-02): all Load*/Check* loops bounded by `WORLD_*_CAPACITY`; records zeroed per entry; `FANTOMS::LoadGoods` bounded by `FANTOMS_GOODS_LIMIT`; officer loaders bounded before indexing; TOWN, MAP and MENU `LoadShips`/`LoadCannons`/`LoadNations`/`LoadOfficers`/`LoadSkills`/`LoadIslands` close the IDF and return the count when capacity is reached (stock `nations.idf` has exactly 5 rows); tests: group9_navigator, group9_fantoms, group9_skiptime, group9_map, group9_cannon, `group9_ransack_world_loaders_preserve_fraction_and_bounds`, `group3_target_world_loaders_preserve_values_and_capacity`, `group8_town_loaders_close_handle_and_cap_at_capacity`, `group9_map_world_loaders_close_idf_at_capacity`, `menu_world_loaders_close_idf_at_capacity`; all 105 targets via build_all.ps1 OK.




### 314. `TACTICLOGIC::m_overlayService` is read uninitialized in `StartBattle` (`tacticlogic`, `0x10002880`)

- Source: `sd1_source/tacticlogic/tacticlogic.h:71`; ctor (`:50-54`) and `Init` (`tacticlogic.cpp:28-54`) never assign it; `tacticlogic.cpp:352-353` conditionally calls `m_overlayService->SetRenderState`.
- Reference `ref/rea/ida/tacticlogic/asm/10002880.asm` `0x10002962 mov ecx,[ebx+8Ch]; test ecx,ecx; jz`; `0x1000297a mov eax,[ecx]`; `0x10002980 call [eax+6Ch]`. `10001BB0.asm` (CreateEntity) sets only vptr/+CE000/+CE01C and constructs IDF at `+90`; `Init` does not write `+8C`; no write to `+8Ch` exists in the module (`100019E0.asm` `+8Ch` is `PLAYER::PLAYER`, another class). `notes/tacticlogic.md:140-147`.
- Effect: random non-null value causes an indirect call through garbage; distinct from existing `#47` (`m_worldStateHandle`/`m_playerContext`). Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): Initialize `m_overlayService = 0` in constructor and Init so StartBattle does not call through garbage; tests: group5_test_tacticlogic.cpp (`tacticlogic_constructor_initializes_services_and_contexts`); tacticlogic exit=0.

### 315. `TACTICLOGIC::LoadShips` links NPCs before initializing the leader's `m_children[0]` (`tacticlogic`, `0x10002d70`)

- Source: `sd1_source/tacticlogic/tacticlogic.cpp:485` calls `AddLink` while `m_children[0]` is still NULL; the self-assignment is at line 501 after the loop. `ship.cpp:103` copies `m_children[0]` into `other->m_parent`. The second side (lines 506-534) never calls `AddLink` either.
- Reference `ref/rea/ida/tacticlogic/asm/10002D70.asm`: `0x10002ec2 mov ecx,dword_1000ED20; 0x10002ed3 call sub_10001AF0` (`PLAYER::AddLink`) inside the loop; `0x10002f5b/0x10002f60 mov eax,dword_1000ED20; mov [eax+12Ch],eax` only after the loop (when playerLoaded > 0); `PLAYER::PLAYER` zeroes `m_children` (`100019E0.asm` 0x10001a45..0x10001a57).
- Effect: loaded NPCs have `m_parent == NULL`; preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): Initialize leader's `m_children[0]` self-link when the player ship is created so subsequent NPC AddLink sets m_parent to the leader; keep post-loop self link idempotent; tests: group5_test_tacticlogic.cpp (`tacticlogic_load_ships_links_leader_and_resets_counts`); tacticlogic exit=0.

### 316. `TACTICLOGIC::LoadShips` leaks previous ships and accumulates counters on repeated loads (`tacticlogic`, `0x10002d70`)

- Source: `sd1_source/tacticlogic/tacticlogic.cpp:454-455` clears `g_allShips` without deleting old `PLAYER`s; lines 493/530 increment `m_playerCount`/`m_enemyCount` without a reset in `LoadShips` (only `Init` resets them at lines 50-51).
- Reference `ref/rea/ida/tacticlogic/asm/10002D70.asm` has the same `memset` and increments (`0x10002f2d [ebx+0CE038h]`, `0x100030cb [ebx+0CE03Ch]`) with no delete/reset.
- Effect: leaked ships and accumulated counts on repeated battles in one entity; preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): Delete existing player ships and reset m_playerCount/m_enemyCount at start of LoadShips before rebuilding; tests: group5_test_tacticlogic.cpp (`tacticlogic_load_ships_links_leader_and_resets_counts`); tacticlogic exit=0.

### 317. `TACTICLOGIC::ShowResult` indexes `messages[5]` without checking `index` (`tacticlogic`, `0x10001e10`)

- Source: `sd1_source/tacticlogic/tacticlogic.cpp:64,118`; `ProcessMessage` (`:320-322`) passes the task's win condition (`m_result.m_winCondition` from `MSG_TOOLS_TACTIC_START_TASK`).
- Reference `ref/rea/ida/tacticlogic/asm/10001E10.asm` `0x1000201d mov eax,[esp+270h+arg_0]; 0x10002029 shl eax,6; 0x1000203b lea edx,[esp+eax+280h+var_140]` (`messages[index]`) with no bounds check.
- Effect: stack OOB read for win conditions outside 0..4; preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): Clamp out-of-range ShowResult message index to the last message (lost battle) before indexing messages[5]; tests: group5_test_tacticlogic.cpp (`tacticlogic_show_result_clamps_invalid_index`); tacticlogic exit=0.

### 318. `TACTICLOGIC::StartBattle` dereferences `GetGameConfig()` without a NULL check (`tacticlogic`, `0x10002880`)

- Source: `sd1_source/tacticlogic/tacticlogic.cpp:340,352`.
- Reference `ref/rea/ida/tacticlogic/asm/10002880.asm`: `0x100028c0 call [eax+7Ch]` (GetGameConfig) → `var_222C4`; `0x10002970 mov edx,[var_222C4]; 0x10002974 test byte ptr [edx+14h],1` with no NULL test (only executed when `m_overlayService` is non-null).
- Effect: NULL dereference when game config is unavailable; preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): Check GetGameConfig() result for null before reading antialias flags in StartBattle; tests: group5_test_tacticlogic.cpp (`tacticlogic_start_battle_handles_missing_config`); tacticlogic exit=0.

### 319. `WS_LIST::ProcessMessage` scans `m_count` row rects when only `m_visibleRows` are laid out (`WS_LIST`, `0x10001dd0`)

- Source: `sd1_source/WS_LIST/WS_LIST.cpp:473,566` (`count = m_count`), while `SET_RECT` initializes only `m_rowRects[0..m_visibleRows-1]` (`:664-685`); `m_hover = m_first + i` then `m_items[m_hover]` (`:490`) has no upper bound.
- Reference `WS_LIST::f5` body at `0x10001dd0` (`10001DB0.asm`; `notes/ws_list.md:35-40` explains 0x10001db0 is the switch table) matches; row 100%.
- Effect: reads uninitialized/stale rects and can compute wrong/out-of-range hover; preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): mouse row scanning clamps count to min(m_count, m_visibleRows, row capacity) and validates computed hover top index; tests: group3_ws_list (mouse_scan_is_bounded_by_visible_rows); build.ps1 -Target WS_LIST: OK.

### 320. `WS_LIST::ProcessMessage(SET_STRING)` uses uninitialized/absolute `m_hover` for `UpdateHoverFace` (`WS_LIST`, `0x100018a0`)

- Source: `sd1_source/WS_LIST/WS_LIST.cpp:714`; `m_hover`/`m_visibleRows` are never initialized in `CreateEntity`/`Init`, and `UpdateHoverFace` expects a relative visible-row index (`:211-228`, uses `m_rowRects[index]`), while `m_hover` stores `m_first + i` (`:480`).
- Reference `ref/rea/ida/WS_LIST/asm/100018A0.asm` matches (row 100%).
- Effect: reads random/stale `m_rowRects` and builds wrong hover face; preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): SET_STRING calls UpdateHoverFace with relative visible-row index; face updaters bound against visibleRows; tests: group3_ws_list (set_string_uses_relative_hover); build.ps1 -Target WS_LIST: OK.

### 321. `WS_LIST::ProcessMessage(NOTIFY_ACTION)` indexes `m_items[m_selected]` without bounds (`WS_LIST`, `0x100018a0`)

- Source: `sd1_source/WS_LIST/WS_LIST.cpp:620-626`; `m_selected` comes from message payload, only `m_hover >= 0` is checked.
- Reference `ref/rea/ida/WS_LIST/asm/100018A0.asm` matches (row 100%).
- Effect: OOB read/crash on invalid notification index; preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): NOTIFY_ACTION requires m_selected in [0, m_count) before indexing m_items and sending notification; tests: group3_ws_list (notify_action_is_bounded_and_text_is_clamped); build.ps1 -Target WS_LIST: OK.

### 322. `FORT::Init` calls `_API->GetLog()` before checking `_API` for NULL (`FORT`, `0x100011e0`)

- Source: `sd1_source/FORT/b_fort.cpp:22-28`: `g_log = ((VAPI *)_API)->GetLog();` precedes `if (!m_api) return 0;`.
- Reference `ref/rea/ida/FORT/asm/100011E0.asm` `0x10001203 mov edi,[ebp+arg_0]; 0x10001206 mov eax,[edi]; 0x1000120a call [eax+30h]` (GetLog) before `0x1000121f test edi,edi`.
- Effect: NULL dereference on invalid `_API`; preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): `FORT::Init` now checks `_API` before calling `GetLog()`; the failed-Init constructor/destructor lifecycle is fixed under #524; tests: test_group1_fort.cpp (`fort_init_rejects_null_api`, now deleting after `Init(0)`/failed service Init without manual handle setup); FORT built OK; group1_fort 2 tests / 12 checks / 0 failures.


### 323. `FORT::FindTarget` dereferences the `MSG_CORE_GET_PLAYER` result without NULL checks (`FORT`, `0x10001900`)

- Source: `sd1_source/FORT/c_target.cpp:81-86` and `:104-110`.
- Reference `ref/rea/ida/FORT/asm/10001900.asm`: `0x10001b16 push 0BC5h; 0x10001b1c call [ecx+0B8h]; 0x10001b22 mov ecx,eax; 0x10001b27..0x10001b47` reads `[ecx+0F8h]/[+0F4h]/[+0F0h]` without test; second block `0x10001c0e/0x10001c14/0x10001c1a/0x10001c1f..` likewise (`GetCoreInterface(-1)` `[eax+0F0h]` also unchecked).
- Effect: NULL dereference if the core player is unavailable; preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): `FindTarget` and `UpdateTarget` check the core interface and `MSG_CORE_GET_PLAYER` result before dereferencing the player/date; tests: test_group1_fort.cpp (`fort_find_target_handles_missing_core_player`); FORT build.ps1 OK; group1_fort 2 tests / 3 checks / 0 failures.

### 324. `FOUNTAIN::Spawn` overwrites `m_particles` with an unchecked `realloc` result (`FOUNTAIN`, `0x10001950`)

- Source: `sd1_source/FOUNTAIN/c_fountain.cpp:79-82`.
- Reference `ref/rea/ida/FOUNTAIN/asm/10001950.asm` `0x1000198e call _realloc`, result into `edx`, `0x100019a8 mov [ebx+98h],edx`, `0x100019ae lea edi,[esi+edx]` and `rep stosd` with no test; `m_count` incremented at `0x10001977` before the call.
- Effect: NULL dereference/leak on allocation failure; preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): Spawn reallocs into a temporary pointer, returns on failure without changing m_count/pointer, and increments m_count only after success; tests: test/behavior/group2_test_fountain.cpp (fountain_spawn_extends_particle_storage); allocation-failure branch not injectable with CRT realloc, verified by inspection/build; FOUNTAIN OK.

### 325. `FOUNTAIN::Realize` dereferences a NULL `GetCamera` result (`FOUNTAIN`, `0x10001a30`)

- Source: `sd1_source/FOUNTAIN/c_fountain.cpp:102-109`.
- Reference `ref/rea/ida/FOUNTAIN/asm/10001A30.asm` `0x10001ad3 call [edi+124h]` (GetCameraSlotByIndex), `0x10001ae0 call [edi+12Ch]` (GetCamera), `mov edi,eax`, then `0x10001b1e mov eax,[edi+20h]` / `0x10001b21 mov edx,[edi+18h]` without test.
- Effect: NULL dereference with missing/invalid camera; preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): Realize checks api/renderer and the GetCamera result before changing render state or dereferencing the view; tests: test/behavior/group2_test_fountain.cpp (fountain_realize_guards_missing_camera); FOUNTAIN OK.

### 326. `L_FLARE::Realize` uses uninitialized `m_sun` and ignores `m_sunValid` (`l_flare`, `0x100012a0`)

- Source: `sd1_source/l_flare/L_FLARE.h:27-30` only sets `m_sunValid = 0`; `sd1_source/l_flare/L_FLARE.cpp:74-76,100-104` read `m_sun` unconditionally, while `ProcessMessage` is what sets `m_sun` and `m_sunValid = 1`.
- Reference `ref/rea/ida/l_flare/asm/100012A0.asm` reads `[esi+168h]` (`0x1000134e`), `+16Ch` (`0x1000135c`, `0x10001496`), `+170h` (`0x1000136a`, `0x100014bb`), `0x10001485`; no reference to `+174h` (`m_sunValid`) in the body.
- Effect: garbage sun projection/trace before the sun message arrives; preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): constructor initializes m_sun, m_lastCenter, m_screenCenter, m_sunOffset and m_sunValid; Realize returns 0 until a sun is valid; tests: test/behavior/group2_test_lflare.cpp (lflare_realize_requires_sun_and_view); l_flare OK.

### 327. `L_FLARE::Realize` dereferences `m_view` without a NULL check (`l_flare`, `0x100012a0`)

- Source: `sd1_source/l_flare/L_FLARE.cpp:58-62`; only `Init` checks `GetCamera(0)` (`:33-36`); `DrawQuad` also dereferences `m_view` (`:174-177`).
- Reference `ref/rea/ida/l_flare/asm/100012A0.asm` `0x100012ac mov ecx,[esi+1B4h]; 0x100012b2 mov eax,[ecx+38h]` — no test.
- Effect: NULL dereference if `Realize` runs after a failed `Init`; preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): constructor initializes m_view/renderer pointers; Realize and DrawQuad return early when m_view or renderer is null; tests: test/behavior/group2_test_lflare.cpp (lflare_realize_requires_sun_and_view and DrawQuad null view); l_flare OK.

### 328. `SKY::Realize` uses uninitialized view angle/camera position when `GetCamera(0)` returns NULL (`sky`, `0x10001190`)

- Source: `sd1_source/sky/sky.cpp:97-116`: `GetRenderState` fills only 8 bytes of `viewBuffer`, `camPos` is set only inside `if (view)`, but `angle = -viewBuffer.f[2]` is unconditional.
- Reference `ref/rea/ida/sky/asm/10001190.asm` `0x100011f5..0x10001201` fills `var_10/var_C`; `0x1000120e` GetCamera(0); `jz 0x10001258`; `0x10001258 fld [esp+0F0h+var_8]` (`f[2]`) unconditional; `camPos` at `var_44..var_3C` written only at `0x10001218..0x1000123d`.
- Effect: garbage sky orientation/position or NaN on missing camera; preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): zero-initialized viewBuffer before GetRenderState so missing GetCamera(0) uses defined zero angle/position; tests: group3_sky (realize_handles_missing_camera); build.ps1 -Target sky: OK.

### 329. `SKY::ProcessMessage` normalizes a zero light vector without a guard (`sky`, `0x10001a20`)

- Source: `sd1_source/sky/sky.cpp:243-245` divides by `sqrt(x²+y²+z²)` unconditionally.
- Reference `ref/rea/ida/sky/asm/10001A20.asm` `0x10001b09..0x10001b2d` computes squares, `fsqrt`, `fdivr 1.0f` (`flt_100080F4`), then multiplies `m_light` (`0x10001b33..0x10001b55`), no zero check.
- Effect: `+inf`/NaN light vector for a zero vector; preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): skip light normalization when squared length is zero, preventing NaN/inf light vector; tests: group3_sky (process_message_handles_zero_light_vector); build.ps1 -Target sky: OK.

### 330. `TOOLS_LAUNCHER::Execute` uses mismatched `m_handles` indices and has no Item editor case (`TOOLS_LAUNCHER`, `0x10001150`)

- Source: `sd1_source/TOOLS_LAUNCHER/TOOLS_LAUNCHER.cpp:44-67` stores quest/ship/action/tactic handles in slots 4/0/2/3, overwrites slot 0, and has no `case 3` for menu item `"Item editor"`.
- Reference `ref/rea/ida/TOOLS_LAUNCHER/asm/10001150.asm` stores `[esi+0A4h]` character, `[0A8h]` dialog, `[0B4h]` quest, `[0A4h]` ship, `[0ACh]` action, `[0B0h]` tactic; `jmp ds:jpt_10001173` has default/case 3 with no Load; `m_handles` is written (Execute/Load) but never read anywhere in the module.
- Effect: lost handles and a no-op Item editor selection; preserved to match `ref/`. (Absence of Item editor may be intentional; the index mismatch is objective.)
- Reconstruction status: fixed in develop (2027-01-02): m_handles capacity raised to 7; Execute stores each editor handle at its menu row index (0,1,2,4,5,6), case 3 is an explicit no-op, and Load no longer overwrites slot 0; tests: test/behavior/group2_test_tools_launcher.cpp (tools_launcher_stores_handles_by_menu_row); TOOLS_LAUNCHER OK.

### 331. `MAKE_LIGHT` destructor scans uninitialized `m_entries` when `Init` fails early (`Make_Light`, `0x10001180`)

- Source: `sd1_source/Make_Light/Make_Light.cpp:10-31` initializes `m_entries` only after three service checks; `sd1_source/Make_Light/Make_Light.h:25-35` destructor loops 64 entries and calls `m_renderService->RemoveLight`/`VAPI_SEND_MESSAGE_OF(m_api)` for nonnegative values.
- Reference `ref/rea/ida/Make_Light/asm/10001180.asm`: `mov ebx,40h; lea edi,[esi+174h]`; loop `mov eax,[edi+4]; test; jl`; `mov ecx,[esi+378h]; call [edx+9Ch]` (RemoveLight); `mov ecx,[edi]; test; jl`; `mov eax,[esi+374h]; call [edx+0B8h]` (Send_Message 0Ch) — no entry/service checks.
- Effect: random indirect calls on failed initialization; preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): Constructor initializes services and all entries to -1 before any Init failure; destructor guards service/api pointers; tests: make_light_constructor_initializes_entries_and_failed_init_destructor_is_safe; Make_Light built OK.

### 332. `MAKE_LIGHT::ProcessMessage` dereferences a NULL `GetTrack` result (`Make_Light`, `0x100012b0`)

- Source: `sd1_source/Make_Light/Make_Light.cpp:59-64`.
- Reference `ref/rea/ida/Make_Light/asm/100012B0.asm` `0x10001339 call [edx+54h]` (GetTrack); `0x1000133c mov cl,[eax+20h]` without test.
- Effect: NULL dereference for a missing geometry track/frame; preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): ProcessMessage skips null GetTrack results before dereferencing GeometryGroup; tests: make_light_handles_missing_track_and_light; Make_Light built OK.

### 333. `MAKE_LIGHT::ProcessMessage` dereferences a NULL `GetLight` node (`Make_Light`, `0x100012b0`)

- Source: `sd1_source/Make_Light/Make_Light.cpp:75-88` checks only the `AddLight` handle `>= 0`.
- Reference `ref/rea/ida/Make_Light/asm/100012B0.asm` `0x1000142c call [edx+0A0h]` (GetLight); `0x10001434 lea ecx,[eax+0Ch]`; `0x10001437 mov dword [eax+34h],3FE66666h` — no test.
- Effect: NULL dereference if `GetLight` cannot resolve the handle; preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): ProcessMessage checks GetLight(RENDER_NODE*) before writing node fields; tests: make_light_handles_missing_track_and_light; Make_Light built OK.

### 334. `NAVIGATOR::UpdateTargets` uses uninitialized `targetIndex` when `m_filterEnemies` is set (`NAVIGATOR`, `0x100083C0`)

- Source: `sd1_source/NAVIGATOR/h_mapui.cpp:559,593-601`; `int targetIndex` is assigned only inside the loop when `!m_ui.m_filterEnemies`.
- Reference: `ref/rea/ida/NAVIGATOR/asm/100083C0.asm` `0x100083e5..0x100083ed` jumps to `0x10008559` when `m_filterEnemies` is set and reads `var_1C`; stores only at `0x100083fd`/`0x1000849d`; uses at `0x100084c2..0x100084c9`, compare at `0x10008523`.
- Effect: with the filter enabled an arbitrary stack index indexes `m_map.m_targets[targetIndex]` (out-of-bounds read/write, wrong target skipped).
- Reconstruction status: fixed in develop (2027-01-02): `UpdateTargets` now resolves the current-target index deterministically in both filter modes and guards the pre-loop clear when no current target exists; tests: test_group1_navigator.cpp (`navigator_update_targets_ignores_filter_without_current_target`); NAVIGATOR build.ps1 OK; group1_navigator 16 tests / 49 checks / 0 failures.

### 335. `NAVIGATOR::Execute` coalition loop compares `m_children[i]` instead of `m_children[k]` (`NAVIGATOR`, `0x100048E0`)

- Source: `sd1_source/NAVIGATOR/e_entity.cpp:593-603` (line 598): inner index `k` is unused; the loop compares `m_children[i]` instead of `m_children[k]`.
- Reference: `ref/rea/ida/NAVIGATOR/asm/100048E0.asm` `0x10004aa0..0x10004ab1`: `edi` (outer index) is loaded once and the inner loop changes only `ecx`; outer `add esi,4` at `0x10004b4d`.
- Effect: does not search the eight children; for `i >= 8` reads past `m_children[8]` (PLAYER fields) and mis-updates marque states.
- Reconstruction status: fixed in develop (2027-01-02): Coalition child search compares `m_children[k]` instead of `m_children[i]`; tests: test_group1_navigator.cpp (`navigator_execute_searches_all_children_for_flagship`); NAVIGATOR build.ps1 OK; group1_navigator 16 tests / 49 checks / 0 failures.

### 336. `NAVIGATOR::Realize` indexes `m_targets[m_currentIndex]` without negative guard (`NAVIGATOR`, `0x10005700`)

- Source: `sd1_source/NAVIGATOR/e_entity.cpp:1197` (cf. guarded `UpdateCompassUV` `1189-1190`); `m_currentIndex` is initialized to `-1` (`Init` 518) and can be reset to `-1` (`Execute` 627-629).
- Reference: `ref/rea/ida/NAVIGATOR/asm/10005700.asm` `0x100061b1..0x100061cf`: `mov eax,[esi+7B53Ch]` with no `test/jl`, then `shl ecx,5; add ecx,eax; mov edx,[esi+ecx*4+73134h]`; cf. guarded `0x10006151..0x10006159`.
- Effect: `m_targets[-1].id` is read and passed to `RotateCompassUV` when no target is selected.
- Reconstruction status: fixed in develop (2027-01-02): `Realize` only calls `RotateCompassUV` when `m_currentIndex` is a valid target index; tests: test_group1_navigator.cpp (`navigator_realize_skips_rotation_without_target`); NAVIGATOR build.ps1 OK; group1_navigator 16 tests / 49 checks / 0 failures.

### 337. `MSG_NAVIGATOR_GET_COMBAT_SHIPS` overflows 64-entry `g_combatShips.m_ships` (`NAVIGATOR`, `0x100037E0`)

- Source: `sd1_source/NAVIGATOR/j_process.cpp:403-404`: `m_map.m_targetCount` can reach 256 and `m_ships[count++]` is written without checking `count < 64`.
- Reference: `ref/rea/ida/NAVIGATOR/asm/100037E0.asm` `0x1000467a` clears `0x108` bytes of `g_combatShips`; `0x100046cb..0x100046de` writes `dword_100179A8[count*4] = ship; inc count` with no compare against 64; `m_listSize = 4*count` (`j_process.cpp:409`).
- Effect: global `g_combatShips.m_ships[64]` overflow when more than 64 AI targets are returned.
- Reconstruction status: fixed in develop (2027-01-02): `MSG_NAVIGATOR_GET_COMBAT_SHIPS` stops adding when `g_combatShips.m_count` reaches `NAVIGATOR_SHIP_CAPACITY`; tests: test_group1_navigator.cpp (`navigator_get_combat_ships_bounds_result`); NAVIGATOR build.ps1 OK; group1_navigator 16 tests / 49 checks / 0 failures.

### 338. `NAVIGATOR::UpdateGame` stack arrays `listA[128]`/`listB[128]` unbounded (`NAVIGATOR`, `0x10008E20`)

- Source: `sd1_source/NAVIGATOR/h_mapui.cpp:1226-1227,1285-1290`: `listCount` is incremented without checking `< 128`.
- Reference: `ref/rea/ida/NAVIGATOR/asm/10008E20.asm` `0x100096f4..0x10009715`: writes to two 128-dword stack arrays (`var_200`/`var_400`) with `inc eax` and no bound; frame `sub esp,480h`.
- Effect: stack buffer overflow when more than 128 hostile targets are collected.
- Reconstruction status: fixed in develop (2027-01-02): `UpdateGame` bounds `listA`/`listB` writes with a named capacity constant (128); tests: test_group1_navigator.cpp (`navigator_update_game_bounds_combat_lists`, 140 targets); NAVIGATOR build.ps1 OK; group1_navigator 16 tests / 49 checks / 0 failures.

### 339. `NAVIGATOR::UpdateGame` dereferences null `GetEntity` result (`NAVIGATOR`, `0x10008E20`)

- Source: `sd1_source/NAVIGATOR/h_mapui.cpp:1233-1235`: `te->m_serviceId` is read without checking `te`.
- Reference: `ref/rea/ida/NAVIGATOR/asm/10008E20.asm` `0x100093fd call GetEntity; 0x10009403 mov ebx,eax; 0x10009409 cmp eax,[ebx+8]` with no NULL test.
- Effect: NULL dereference for a stale/deleted target id.
- Reconstruction status: fixed in develop (2027-01-02): `UpdateGame` skips missing `GetEntity` results before dereferencing `m_serviceId`; tests: test_group1_navigator.cpp (`navigator_update_game_handles_missing_target_and_coordinator`); NAVIGATOR build.ps1 OK; group1_navigator 16 tests / 49 checks / 0 failures.

### 340. `m_coordinator` dereferenced without null check (`NAVIGATOR`, `0x10008E20`, `0x100037E0`)

- Source: `sd1_source/NAVIGATOR/h_mapui.cpp:1220`; `j_process.cpp:214-216`; the field can remain 0 (`e_entity.cpp:88-93`).
- Reference: `ref/rea/ida/NAVIGATOR/asm/10008E20.asm` `0x1000936b..0x10009371` (`mov edx,[esi+72F38h]; mov edi,[edx]`), `100037E0.asm` `0x10004040..0x10004048`, no NULL tests.
- Effect: NULL dereference when the coordinator entity does not exist.
- Reconstruction status: fixed in develop (2027-01-02): Both `UpdateGame` and `MSG_NAVIGATOR_UPDATE_COMBAT` guard missing `m_coordinator` before reading/writing it; tests: test_group1_navigator.cpp (`navigator_update_game_handles_missing_target_and_coordinator`, `navigator_update_combat_without_coordinator`); NAVIGATOR build.ps1 OK; group1_navigator 16 tests / 49 checks / 0 failures.

### 341. `NAVIGATOR::SendTargetEvent` missing return (`NAVIGATOR`, `0x10008780`)

- Source: `sd1_source/NAVIGATOR/h_mapui.cpp:942-979`: the `int` function reaches the end without a return (C4715).
- Reference: `ref/rea/ida/NAVIGATOR/asm/10008780.asm` fall-through paths to `0x10008861 retn 0Ch` and `0x100088a1 retn 0Ch` do not write EAX; only the ship branch at `0x10008843` calls `ProcessMessage`.
- Effect: stale EAX returned; both callers (`UpdateGame:1306,1347`) ignore the result.
- Reconstruction status: fixed in develop (2027-01-02): `SendTargetEvent` returns defined 0 on the early/no-plane path; tests: test_group1_navigator.cpp (`navigator_send_target_event_returns_zero_without_plane`); NAVIGATOR build.ps1 OK; group1_navigator 16 tests / 49 checks / 0 failures.

### 342. `NAVIGATOR::UpdateGame` int function falls off without return (`NAVIGATOR`, `0x10008E20`)

- Source: `sd1_source/NAVIGATOR/h_mapui.cpp:1089-1092,1384-1386` with `#pragma warning(disable:4716)`.
- Reference: `ref/rea/ida/NAVIGATOR/asm/10008E20.asm` `0x100099c7..0x10009a55` reaches `retn 0Ch` after `call [edi+38h]` at `0x10009a3f` without setting EAX.
- Effect: stale EAX returned; caller `j_process.cpp:207` ignores it.
- Reconstruction status: fixed in develop (2027-01-02): `UpdateGame` has a defined `return 1` epilogue; removed the 4716 suppression pragmas; tests: test_group1_navigator.cpp (`navigator_update_game_returns_one_without_current_ship`); NAVIGATOR build.ps1 OK; group1_navigator 16 tests / 49 checks / 0 failures.

### 343. `NAVIGATOR::InitMapTexture` leaks `.dlt` handle, reads uninitialized texture id, unchecked header/read (`NAVIGATOR`, `0x10007755`)

- Source: `sd1_source/NAVIGATOR/h_mapui.cpp:443-470`; `m_mapTextureId` is not initialized by the constructor (`d_map.cpp:7-13`).
- Reference: `ref/rea/ida/NAVIGATOR/asm/10007755.asm` `0x100077d7 CreateFileA`; `0x100077f0..0x10007807 LoadTexture`; early returns at `0x10007807..0x10007816` and `0x10007831..0x10007843` without `CloseHandle`; `ReadFile` at `0x10007857` (0x14) and `0x1000786e` (header dword); `CloseHandle` only at `0x10007875`.
- Effect: handle leak on error paths, read of an uninitialized texture id, unchecked header/read sizes.
- Reconstruction status: fixed in develop (2027-01-02): InitMapTexture initializes/resets `m_mapTextureId`, validates the `.dlt` header (positive size/width/height/levels and finite positive scale), reads texture dimensions and `mipCount` from `GetTextureInfo` (separate `outC` variable), and validates `header.size` against the overflow-safe sum of all `width x height` levels in the mip chain (standard 256x256/6 = 174720-byte maps from all 21 installed `.dlt` resources pass; capacity+1 is rejected), with exact ReadFile counts and handle/texture-slot cleanup on every failure path; tests: test_group1_navigator.cpp (`navigator_init_map_texture_requires_valid_header`, `navigator_init_map_texture_validates_header_and_capacity` covered with the 256x256/6 mip chain); NAVIGATOR (RTM) built OK.




### 344. `IDF::Open` failure leaks handle; negative index accepted; cache hit misses `m_currentRecord` (`NAVIGATOR`, `0x100012C0`/`0x100014C0`)

- Source: `sd1_source/NAVIGATOR/b_idf.cpp:19-42,59-83,85-125`.
- Reference: `ref/rea/ida/NAVIGATOR/asm/100012C0.asm` `0x10001318..0x10001336` returns without `CloseHandle` on Open failure; `100014C0.asm` `0x100014df..0x100014e4` only checks `jl` (no `index < 0`), `0x1000152c` reads `m_offsets[index]`; cache-hit path `0x10001563..0x100015a7` does not write `m_currentRecord` (disk path writes at `0x100015ee`); `LoadIndex` ignores `LoadRecord` failure.
- Effect: handle leaks, negative-index OOB read, stale `m_currentRecord`/`m_fieldCount` on cache hits.
- Reconstruction status: fixed in develop (2027-01-02): NAVIGATOR `IDF` closes/frees on failure, normalizes invalid handles, bounds filename copy, rejects negative indices, updates `m_currentRecord` on cache hits, and frees partial index allocations; tests: test_group1_navigator.cpp (`navigator_idf_open_load_cache_and_failure_cleanup`); NAVIGATOR build.ps1 OK; group1_navigator 16 tests / 49 checks / 0 failures.

### 345. `WORLD_DATA` loaders leave fields uninitialized and truncate fractional `firerange` (`NAVIGATOR`, `FANTOMS`, multiple anchors)

- `NAVIGATOR` loaders (`0x1000AEE0`/`0x1000A460`/`0x1000B120`, `sd1_source/NAVIGATOR/c_world.cpp:29-37,90-115,205-249`):
  - Source: `sd1_source/NAVIGATOR/c_world.cpp:29-37,90-115,205-249`; the `WORLD_DATA` constructor does not zero its arrays.
  - Reference: `ref/rea/ida/NAVIGATOR/asm/1000AEE0.asm` `0x1000af61..0x1000af9e` parses `%s` filename without prior zeroing; `1000A460.asm` `0x1000a56c..`; `LoadIslands`; installed `skills.idf` has 9 rows with empty `filename`.
  - Effect: `m_skills[i].m_filename` stays uninitialized; `m_params[4]`, `unk_54`, island `unk_114/unk_118` are not filled; `m_params[4]` shares the root of #65.
- `NAVIGATOR::LoadCannons` (`0x1000A460`, `sd1_source/NAVIGATOR/c_world.cpp:103`):
  - Source: `sd1_source/NAVIGATOR/c_world.cpp:103`; `m_firerange` is `int`.
  - Reference: `ref/rea/ida/NAVIGATOR/asm/1000A460.asm` `0x1000a56c..0x1000a5a0` parses with `%d`; stock `cannons.idf` row 0 `firerange=12.5` becomes 12.
  - Effect: fractional range truncated; NAV does not use this value for firing.
- `FANTOMS::CheckSkills` (`0x10004A70`, `sd1_source/FANTOMS/e_data2.cpp:56-84`):
  - Source: `sd1_source/FANTOMS/e_data2.cpp:56-84` (line 73); `c_ship.cpp:140-148` constructor does not zero; `world_data.h:55`.
  - Reference: `ref/rea/ida/FANTOMS/asm/10004A70.asm` has no `memset`/`rep stosd`; filename lookup + `sscanf("%s")` at `0x10004b15..0x10004b33`; text at `0x10004c4c..0x10004c67`; stock `skills.idf` has 9 rows with empty `filename`.
  - Effect: `m_skills[i].m_filename` remains uninitialized (`sscanf` of an empty string writes nothing).
- `FANTOMS::CheckCannons` (`0x100040A0`, `sd1_source/FANTOMS/d_data.cpp:74-103`):
  - Source: `sd1_source/FANTOMS/d_data.cpp:74-103` (90,96-98); `game_data.h:36-47`.
  - Reference: `ref/rea/ida/FANTOMS/asm/100040A0.asm` parses `firerange` with `%d` at `0x100041c4..0x100041df` (12.5 -> 12); `params` with five `%d` at `0x1000436a..0x10004384` for four values; no `memset`; `unk_54` is never written.
  - Effect: `m_params[4]`/`unk_54` uninitialized (params part shares #65) and `firerange` truncated.
- `FANTOMS::CheckIslands` (`0x10004CB0`, `sd1_source/FANTOMS/e_data2.cpp:87-120`):
  - Source: `sd1_source/FANTOMS/e_data2.cpp:87-120` (105); `game_data.h:89-95`.
  - Reference: `ref/rea/ida/FANTOMS/asm/10004CB0.asm` `0x10004d9b map_cell`; `0x10004dd4..0x10004de0` `sscanf("%d")` into one int; `type` uses `%d,%d,%d`; array not zeroed; stock `islands_x.idf` `map_cell` has three components.
  - Effect: two values are dropped; `unk_114/unk_118` stay uninitialized (currently unused).
- `SKIP_TIME` loaders (`0x10001640`, `0x10001DA0`, `0x10002100`, `0x10002280`, `0x10002600`, `0x100027D0`, `0x10002A10`; `sd1_source/SKIP_TIME/c_world.cpp:55-305`; `sd1_source/SKIP_TIME/SKIP_TIME.h:52-101`):
  - Source: `sd1_source/SKIP_TIME/c_world.cpp:55-305`; the `WORLD_DATA` constructor does not zero the arrays; `LoadCannons` parses `firerange` with `%d` into an `int` and requests five `%d` parameters for four values, leaving some fields unset; `LoadOfficers` clears each record before `FindField`.
  - Reference: `ref/rea/ida/SKIP_TIME/asm/10001DA0.asm` `0x10001ed9`/`0x1000207e`; `10002280.asm` `0x100022c9`; `100027D0.asm` `0x1000288e`; `10002A10.asm` `0x10002b3b`; same unchecked parsing/no zeroing as the other anchors.
  - Effect: uninitialized loader fields and truncated fractional `firerange`; full entries #495/#497.
- Reconstruction status: fixed in develop (2027-01-02): `GAME_CANNON::m_firerange` changed int->float (same size/layout); every `WORLD_DATA` loader parses `firerange` with `%f`, parses full three-component `map_cell`, zeroes records (so skill filenames/unknown island fields/params are initialized) and clears nation filenames; TOWN/MAP/MENU capacity paths also close the IDF and return counts; tests: group9_navigator, group9_fantoms, group9_skiptime, group9_map, group9_cannon, `group9_ransack_world_loaders_preserve_fraction_and_bounds`, `group3_target_world_loaders_preserve_values_and_capacity`, `group8_town_loaders_close_handle_and_cap_at_capacity`, `group9_map_world_loaders_close_idf_at_capacity`, `menu_world_loaders_close_idf_at_capacity`; all 105 targets via build_all.ps1 OK; ENGINE/NAVIGATOR/RANSACK rebuilt with SD1_TC=rtm OK.




### 346. `FindPath3`/`FindPath2` append to `m_path[2048]` without bounds (`NAVIGATOR`, `0x1000C3B0`/`0x1000C180`)

- Source: `sd1_source/NAVIGATOR/d_map.cpp:606-653,696-766`; `m_path[0x800]` in `NAVIGATOR.h:68,368`.
- Reference: `ref/rea/ida/NAVIGATOR/asm/1000C3B0.asm` `0x1000c4ee..0x1000c51a`, `0x1000c677..0x1000c69d`, `0x1000c704..0x1000c727`: copies into `m_path + (m_pathCount+i)*8` with no compare against 0x800; `FindPath2` starts with `m_pathCount = 2` and retries up to 255 times.
- Effect: OOB write for long/repeated paths, corrupting following fields.
- Reconstruction status: fixed in develop (2027-01-02): Added `NAVIGATOR_POINT_CAPACITY` checks in `FindPath2`/`FindPath3` before appending to `m_path`, returning failure without overflow; tests: test_group1_navigator.cpp (`navigator_find_path3_bounds_path_array`); NAVIGATOR build.ps1 OK; group1_navigator 16 tests / 49 checks / 0 failures.

### 347. `AtTarget` reads `m_grid[cellIndex+1]` past final cell (`NAVIGATOR`, `0x1000BA70`)

- Source: `sd1_source/NAVIGATOR/d_map.cpp:287`; `m_grid[256][256]`.
- Reference: `ref/rea/ida/NAVIGATOR/asm/1000BA70.asm` `0x1000bac6..0x1000baca mov cl,[edx+eax+1]; test cl,cl; jnz` with no end guard; for `cellIndex == 65535` it reads the first byte of `m_worldScale`.
- Effect: OOB read at the last cell; separate from #42 (`m_grid[-1]`).
- Reconstruction status: fixed in develop (2027-01-02): Guarded `AtTarget` next-cell access at the end of the grid so the final cell does not read past `m_grid`; tests: test_group1_navigator.cpp (`navigator_at_target_guards_row_start_and_last_cell`); NAVIGATOR build.ps1 OK; group1_navigator 16 tests / 49 checks / 0 failures.

### 348. uninitialized `fireRanges[3]` fills avoidance row 3 (`SHIP`, `0x10009400`)

- Source: `sd1_source/SHIP/z_process.cpp:51-83`: only `fireRanges[0..2]` are assigned, while the nested loop iterates 4x4.
- Reference: `ref/rea/ida/SHIP/asm/10009400.asm` `0x1000a5a5..0x1000a6a0` writes only `var_22358/54/50`; loop `0x1000a6cc..0x1000a6d3` runs four ranges (`cmp ecx,4`) and four modifiers; `var_2234C` is never written; `Move` indexes table `0x10005b98..0x10005b9b` without checking `weaponIndex`.
- Effect: uninitialized `fireRanges[3]` fills `g_avoidRangeTable[3][*]`; the effect appears for `weaponIndex == 3`.
- Reconstruction status: fixed in develop (2027-01-02): fireRanges/mods are zero-initialized and avoidance rows with non-positive maxRange (including tier 3) are written as 0 instead of using an uninitialized range; tests: test/behavior/group2_test_ship.cpp (ship_fire_ranges_skip_uninitialized_tier); SHIP OK.

### 349. `SHIP::LoadDef` leaks handle/records and ignores first ReadFile (`SHIP`, `0x10001E60`)

- Source: `sd1_source/SHIP/c_ship.cpp:959-975`: first `ReadFile` result unchecked; early returns omit `CloseHandle`, and `records` leaks on a short read.
- Reference: `ref/rea/ida/SHIP/asm/10001E60.asm` `0x10001f8d..0x10001fa4` unchecked `ReadFile`; returns at `0x10001fe4..0x10001fef`, `0x10002006..0x10002015`, `0x1000202d..0x10002049` without `CloseHandle`; `CloseHandle` at `0x1000204b`.
- Effect: handle/record leaks and stale `m_entryCount` on repeated `LoadDef`.
- Reconstruction status: fixed in develop (2027-01-02): LoadDef checks the first ReadFile and count, closes the handle and frees entries/records on all failure paths, and clears m_entryCount instead of leaving stale or leaked data; tests: test/behavior/group2_test_ship.cpp (ship_load_def_closes_handle_and_clears_count, empty and truncated .def files); SHIP OK.

### 350. `MSG_NAVIGATOR_SET_PATH` overcopy into `CVECTOR[byteSize/12]` (`SHIP`, `0x10009400`)

- Source: `sd1_source/SHIP/z_process.cpp:625-635`: count is `byteSize/12` but `memcpy` copies the raw `byteSize`.
- Reference: `ref/rea/ida/SHIP/asm/10009400.asm` size at `0x1000b565..0x1000b56d`; count at `0x1000b573..0x1000b57d`; allocation `count*12` at `0x1000b5a2..0x1000b5b5`; raw length at `0x1000b5f6`; `rep movsd`/`rep movsb` at `0x1000b600..0x1000b60c`.
- Effect: heap overcopy up to 11 bytes when `byteSize % 12 != 0`; `new` is also unchecked.
- Reconstruction status: fixed in develop (2027-01-02): MSG_NAVIGATOR_SET_PATH copies only m_waypointCount * sizeof(CVECTOR) bytes and guards the new[] result; tests: test/behavior/group2_test_ship.cpp (`ship_waypoints_copy_only_whole_vectors`, byteSize=13 with a canary after the allocation); SHIP built OK.


### 351. `MSG_ENGINE_DAMAGE` uses uninitialized `factor`/`baseDamage` on unknown `hitKind` (`SHIP`, `0x10009400`)

- Source: `sd1_source/SHIP/z_process.cpp:367-424,429`: both switches use `default: break`.
- Reference: `ref/rea/ida/SHIP/asm/10009400.asm` factor switch `0x100097e5..0x1000981f` and baseDamage switch `0x1000989f..0x10009999` do not write the variables in `default`; uses at `0x100099b7` etc.
- Effect: UB/garbage damage when `hitKind` is outside 0..3.
- Reconstruction status: fixed in develop (2027-01-02): factor and baseDamage are zero-initialized before both hitKind switches, so unknown hit kinds apply zero damage instead of uninitialized values; tests: test/behavior/group2_test_ship.cpp (ship_damage_message_guards_missing_owner_and_entries, unknown hitKind keeps crew/hull unchanged); SHIP OK.

### 352. unguarded `GetEntity` owner deref and `m_entries[1]` read (`SHIP`, `0x10009400`)

- Source: `sd1_source/SHIP/z_process.cpp:333-334,351,427`.
- Reference: `ref/rea/ida/SHIP/asm/10009400.asm` `0x100096a3 call [eax+0A0h]; 0x100096ac mov eax,[eax+50h]` with no NULL test; `0x100099ab..0x100099ae cmp ecx,[eax+18h]` without checking `m_entryCount`.
- Effect: NULL dereference of the entity owner and OOB read of `m_entries[1]`.
- Reconstruction status: fixed in develop (2027-01-02): ownerPlayerRef is null-checked before reading m_owner; secondEntryId is read only when m_entries is non-null and m_entryCount > 1; tests: test/behavior/group2_test_ship.cpp (ship_damage_message_guards_missing_owner_and_entries with null owner entity and empty entries); SHIP OK.

### 353. `UpdateSails` dereferences null `m_owner`/unchecked `sailBase` (`SHIP`, `0x1000D7E0`)

- Source: `sd1_source/SHIP/c_ship.cpp:900-925` (919,922).
- Reference: `ref/rea/ida/SHIP/asm/1000D7E0.asm` `0x1000d8d1 mov eax,[esi+50h]; 0x1000d8d9 mov eax,[eax+1C8h]` with no test; `0x1000d8e6 FindField` -> `sprintf` with no fallback.
- Effect: NULL dereference of `m_owner` in the SAIL else branch; `%s` with a NULL `sailBase`.
- Reconstruction status: fixed in develop (2027-01-02): UpdateSails checks m_owner in the flag lookup, falls back from null flag/sail fields to defaults, and closes m_idf before returning; tests: test/behavior/group2_test_ship.cpp (ship_update_sails_closes_idf_and_guards_missing_owner); SHIP OK.

### 354. `LAND_SECTOR::ProcessMessage` reads uninitialized local `idNode` (`land_sector`, `0x10002830`)

- Source: `sd1_source/land_sector/c_entity.cpp:424-435` (line 431).
- Reference: `ref/rea/ida/land_sector/asm/10002830.asm` `0x10002acb mov ecx,[ebp+var_223F4]` before the first store at `0x10002adb`; `setzombie` does not read `arg_0`.
- Effect: UB/C4700 on every spawn; the value is unused because `setzombie` ignores `arg_0`. Different from #50 (`m_inputTargetId`).
- Reconstruction status: fixed in develop (2027-01-02): Verified idNode is initialized to 0 before setzombie and retained safe initialized use in the spawn message path; tests: covered by land_sector process/execute group4 tests and build; no additional behavioral change required; land_sector OK (build.ps1 -Target land_sector).

### 355. negative index `strlen(name)-1` on empty names (`land_sector`, `0x10002830`/`0x10004730`)

- Source: `sd1_source/land_sector/c_entity.cpp:447,497,577-578`; `d_loaders.cpp:482-483`.
- Reference: `ref/rea/ida/land_sector/asm/10002830.asm` `0x10002cd1..0x10002ce9`, `0x100032e5..0x1000330d`; `10004730.asm` `0x100048ef..0x10004907` (`repne scasb; not ecx; dec ecx; cmp [base+ecx-1]`).
- Effect: for an empty name it reads/writes `name[-1]` (`m_msgB` hits the last byte of `m_msgA`; `m_msgC` hits the last byte of `m_msgB`), writing NUL into a foreign byte on '_'.
- Reconstruction status: fixed in develop (2027-01-02): Guard last-character checks with non-empty name checks before strlen(name)-1 access in message handlers and loader nation parsing; tests: group4_test_land_sector.cpp land_sector_process_message_uses_initialized_target_and_empty_name_guards and land_sector_loaders_handle_missing_and_malformed_data; land_sector OK (build.ps1 -Target land_sector).

### 356. `LoadLocatinFile`/`LoadLocSound`/`loadpoint` trust file/IDF data (`land_sector`, `0x10004730`/`0x100044B0`/`0x10004E20`)

- Source: `sd1_source/land_sector/d_loaders.cpp:393-436,460-610`.
- Reference: `ref/rea/ida/land_sector/asm/10004730.asm` `FindField` calls at `0x100047de/484e/488b/48a5/48aa` with no NULL check; `fopen` `0x10004994`/`0x10004c80` -> `fscanf` `0x100049ae`/`0x10004c9a` with no check; `atoi` `0x10004d45` without clamp to 70; `10004E20.asm` `fopen`/`fscanf` unchecked; `%s` without width.
- Effect: NULL dereference, crash and overflow on missing/long data; stock data fits.
- Reconstruction status: fixed in develop (2027-01-02): Check FindField/fopen results, read tokens with bounded widths, clamp location count to LAND_SECTOR_LOCATION_COUNT, and validate IDF fields in LoadLocatinFile/LoadLocSound/loadpoint; tests: group4_test_land_sector.cpp land_sector_loaders_handle_missing_and_malformed_data; land_sector OK (build.ps1 -Target land_sector).

### 357. `LAND_SECTOR::Execute` indexes `m_locations[location]` after failed search (`land_sector`, `0x10001E10`)

- Source: `sd1_source/land_sector/c_entity.cpp:198-201`.
- Reference: `ref/rea/ida/land_sector/asm/10001E10.asm` `0x1000209e..0x100020ff`: searches up to `m_locationCount`, then `mov edi,[eax+ebx+2AE8h]; add edi,178h` with no check that `location < count` or that `player` is valid.
- Effect: if the id is a generic "zombi" or not found in `m_locations`, `location == count` and the code dereferences an OOB player pointer.
- An unchecked `GetEntity` result earlier in the same scan loop is recorded in #521.
- Reconstruction status: fixed in develop (2027-01-02): Validate location index and player pointer before indexing m_locations[location] in Execute; tests: group4_test_land_sector.cpp land_sector_execute_skips_missing_location_and_scan_model; land_sector OK (build.ps1 -Target land_sector).

### 358. `TARGET::Realize` uses `FindShip` `-1` as `m_ships[]` index (`TARGET`, `0x10004530`)

- Source: `sd1_source/TARGET/g_ui.cpp:284,304-310`.
- Reference: `ref/rea/ida/TARGET/asm/10004530.asm` `0x10004da1..0x10004dac` `FindShip` -> `ebp`; `0x10004e71..0x10004e94` computes `ebp*0xE0` and reads `dword_10031B34/BB8` without checking `ebp >= 0`.
- Effect: `FindShip == -1` reads `m_ships[-1].m_type/m_cannonstotal` in `sprintf` for an unknown model.
- Reconstruction status: fixed in develop (2027-01-02): FindShip -1 now uses empty ship type and zero cannon total instead of indexing m_ships[-1]; tests: group3_target (realize_handles_unknown_ship_and_missing_hit_entity); build.ps1 -Target TARGET: OK.

### 359. `TARGET::Init` null `ENGINE_CONFIG*` deref and infinite goods loop (`TARGET`, `0x10003850`)

- Source: `sd1_source/TARGET/f_target.cpp:67-104,167,190-212`.
- Reference: `ref/rea/ida/TARGET/asm/10003850.asm` `0x100038e1` calls `GetGameConfig`; the `jz` only skips the nme block; `0x10003d21..0x10003d35`/`0x10003f97..0x10003faa` use `[var]+0x74` with no NULL test; goods loop `0x10003f52..0x10003f95` jumps back to head on NULL filename and increments only at `0x10003ff6`.
- Effect: NULL dereference of `info->language`; infinite loop when a `name` row has no `filename`.
- Reconstruction status: fixed in develop (2027-01-02): Init fails safely when ENGINE_CONFIG is null; goods loop advances record index when filename is missing instead of looping forever; constructor/destructor initialize/guard cleanup fields; tests: group3_target (init_rejects_missing_config, init_skips_goods_record_without_filename); build.ps1 -Target TARGET: OK.

### 360. `Camera::Move` dereferences unchecked `hitEntity` (`CAMERA_FOLLOW`, `0x100046C0`)

- Source: `sd1_source/CAMERA_FOLLOW/c_move.cpp:63-67`.
- Reference: `ref/rea/ida/CAMERA_FOLLOW/asm/100046C0.asm` `0x1000478d call GetEntity; 0x10004793..0x10004795` stores the result; `0x100047a5 mov eax,[esi+10h]` with no test; `0x100047a9`/`0x100047d3` use the handle.
- Effect: NULL dereference for a stale/deleted hit entity.
- Reconstruction status: fixed in develop (2027-01-02): Skip collision hits whose entity handle returns null before accessing m_handle/matrix; tests: group5_test_camera_follow.cpp (`camera_move_ignores_missing_hit_entity`); CAMERA_FOLLOW exit=0.

### 361. `Camera::Execute` doesn't check `GetTrack` model/outputs (`CAMERA_FOLLOW`, `0x10001410`)

- Source: `sd1_source/CAMERA_FOLLOW/b_camera.cpp:224-260`.
- Reference: `ref/rea/ida/CAMERA_FOLLOW/asm/10001410.asm` `0x100018a0 call [edx+54h]`; `0x100018b7 mov edx,[var_D8]; 0x100018bd cmp ecx,[edx+0Ch]` with no NULL test.
- Effect: NULL dereference/wrong buffers when the geometry part is missing.
- Reconstruction status: fixed in develop (2027-01-02): Check GeometryGroup and output pointers from GetTrack in the Execute look-mode loop; skip invalid parts; tests: group5_test_camera_follow.cpp (`camera_execute_look_mode_missing_track_uses_current_position`); CAMERA_FOLLOW exit=0.

### 362. `Camera::trace` doesn't check `GetTrack` model/outputs (`CAMERA_FOLLOW`, `0x10005280`)

- Source: `sd1_source/CAMERA_FOLLOW/d_trace.cpp:26-29`.
- Reference: `ref/rea/ida/CAMERA_FOLLOW/asm/10005280.asm` `0x100052c2 call [eax+54h]`; `0x100052d6..0x100052d9 mov eax,[var_14]; cmp edx,[eax+0Ch]` with no test.
- Effect: NULL dereference instead of the `999.999f` fallback.
- Reconstruction status: fixed in develop (2027-01-02): Check GetTrack model/vertex/triangle outputs in Camera::trace and return the 999.999 fallback when missing; tests: group5_test_camera_follow.cpp (`camera_trace_missing_track_returns_far_value`); CAMERA_FOLLOW exit=0.

### 363. Ctrl+L loop dereferences `entity->m_owner` before null check (`CAMERA_FOLLOW`, `0x100031E0`)

- Source: `sd1_source/CAMERA_FOLLOW/b_camera.cpp:504-519` (507-509).
- Reference: `ref/rea/ida/CAMERA_FOLLOW/asm/100031E0.asm` `0x100032ad call GetEntity; 0x100032b3` stores EAX; `0x100032b6 mov ecx,[eax+50h]`; `0x100032bc test eax,eax`.
- Effect: NULL dereference of `entity->m_owner` before the NULL check in the Ctrl+L loop.
- Reconstruction status: fixed in develop (2027-01-02): Guard `entity` before reading `entity->m_owner` in the Ctrl+L loop; tests: group5_test_camera_follow.cpp (`camera_control_l_loop_ignores_missing_entity`, with test-local GetAsyncKeyState stub); CAMERA_FOLLOW exit=0.

### 364. `ProcessMessage(ulong,ulong,ulong)` uses `attachedEntity` without null check (`CAMERA_FOLLOW`, `0x100031E0`)

- Source: `sd1_source/CAMERA_FOLLOW/b_camera.cpp:647-665`.
- Reference: `ref/rea/ida/CAMERA_FOLLOW/asm/100031E0.asm` `0x10003810..0x10003824` obtains `GetEntity` in `edi`/`var_44`; only `newTarget` (`ebx`) is tested at `0x1000388c`; then `edi` is dereferenced (matrix `+0x94` etc).
- Effect: NULL dereference of the `attachedEntity` matrix when `m_refId` is absent.
- Reconstruction status: fixed in develop (2027-01-02): Guard `attachedEntity` before matrix access when leaving look mode; tests: group5_test_camera_follow.cpp (`camera_key_look_exit_ignores_missing_attached_entity`); CAMERA_FOLLOW exit=0.

### 365. `GetTrack` outputs unchecked in both ProcessMessage overloads (`CAMERA_FOLLOW`, `0x100031E0`/`0x10003D40`)

- Source: `sd1_source/CAMERA_FOLLOW/b_camera.cpp:674-687,846-855`.
- Reference: `ref/rea/ida/CAMERA_FOLLOW/asm/100031E0.asm` `0x10003a2a call GetTrack; 0x10003a6c mov ax,[edx+ecx*2]` with no test; `10003D40.asm` `0x10004527 call GetTrack; 0x10004575 mov ax,[edx+ecx*2]` with no test.
- Effect: NULL dereference/garbage mesh outputs in both `ProcessMessage` overloads.
- Reconstruction status: fixed in develop (2027-01-02): Initialize and check GetTrack vertex/index outputs before use in both ProcessMessage overloads (look-mode entry and camera set-target); tests: group5_test_camera_follow.cpp (`camera_process_message_target_missing_track`, `camera_key_look_enter_missing_track`); CAMERA_FOLLOW exit=0.

### 366. `Camera::Init` dereferences `apiPtr` before null check (`CAMERA_FOLLOW`, `0x10001170`)

- Source: `sd1_source/CAMERA_FOLLOW/b_camera.cpp:26-31`: `api->GetLog()` runs before `if (!m_api)`; `m_controls` from `Send_Message` is also unchecked.
- Reference: `ref/rea/ida/CAMERA_FOLLOW/asm/10001170.asm` `0x1000117f..0x10001183 call GetLog`; `0x1000118d cmp edi,ebx` happens after the dereference.
- Effect: NULL dereference instead of returning 0.
- Reconstruction status: fixed in develop (2027-01-02): Check apiPtr before GetLog, and reject missing m_controls from MSG_CORE_GET_CONTROLS in Init; the failed-Init constructor/destructor lifecycle is fixed under #525; tests: group5_test_camera_follow.cpp (`camera_init_rejects_null_api` deletes after `Init(0)` without api substitution, `camera_init_rejects_missing_controls`); CAMERA_FOLLOW built OK.


### 367. `AddCargo` cargo-capacity logic is inverted (`FANTOMS`, `0x10001530`)

- Source: `sd1_source/FANTOMS/FANTOMS.h:82-98` (inline `AddCargo`, 21 sites in `ProcessMessage`).
- Reference: `ref/rea/ida/FANTOMS/asm/10001530.asm` `0x10001a27..0x10001ad0`: `AddGood`; `cmp eax,max; jle skip`; `RemoveGood`; `CalcWeight`; `cmp; jle skip`; `AddGood(1)`; `dec/jg`.
- Effect: after normal overload `RemoveGood` lowers the weight below max so the loop exits immediately and all cargo is lost; an already overloaded ship adds units until `cargoCount` is exhausted.
- Reconstruction status: fixed in develop (2027-01-02): `AddCargo` overload path now adds cargo back one unit at a time while capacity permits and stops at the first overweight unit, preserving maximum cargo that fits instead of dropping all cargo; tests: test_group1_fantoms.cpp (`fantoms_add_cargo_respects_capacity`); FANTOMS build.ps1 OK; group1_fantoms 6 tests / 36 checks / 0 failures.

### 368. `ProcessMessage` unchecked `eventSize` in `memcpy` (`FANTOMS`, `0x10001530`)

- Source: `sd1_source/FANTOMS/a_fantoms.cpp:148-152`.
- Reference: `ref/rea/ida/FANTOMS/asm/10001530.asm` `0x10001585..0x100015c8`: `eventSize = [pData+0x14]`; compare against `0xE8`; `MessageBox` without abort; `lea eax,[ebx+0A3DDCh]`; `rep movsd`/`rep movsb` of `eventSize` bytes.
- Effect: corrupts `m_event` and adjacent fields/object when `eventSize != 232` or is too large.
- Reconstruction status: fixed in develop (2027-01-02): `ProcessMessage` rejects event payload size different from `sizeof(m_event)` before `memcpy`, preventing overflow of `m_event`/adjacent fields; tests: test_group1_fantoms.cpp (`fantoms_process_message_rejects_wrong_event_size`); FANTOMS build.ps1 OK; group1_fantoms 6 tests / 36 checks / 0 failures.

### 369. ship-name copies overflow 32-byte `m_shipName` into `m_model` and 64-byte stack buffer (`FANTOMS`, `0x10001530`/`0x100012F0`/`0x10001170`)

- Source: `sd1_source/FANTOMS/a_fantoms.cpp:89,93,165,178,185-189`; `COMMON_H/player_types.h:79-80`; `FANTOMS.h:29-33`.
- Reference: `ref/rea/ida/FANTOMS/asm/10001170.asm` `0x100011ff..0x10001226` `fgets` 0x60 into `name[96]`; `100012F0.asm` unbounded `strcpy` to caller; `10001530.asm` `0x10001625` stack[64], `0x100017c9..0x100017f5` copy into `+4D8` (`m_shipName[32]`), `m_model` at `+4F8` (`0x10001718`).
- Effect: the stock name `"Mary the greates Lassy of West-end"` (34 chars) in `names_america.txt`/`names_pirate.txt:344` becomes 35 bytes with NUL and overwrites 3 bytes of `m_model`; an HMS prefix in `shipName[64]` can also overflow the stack.
- Reconstruction status: fixed in develop (2027-01-02): Bounded name copies in `GetShipName` and `ProcessMessage` to caller/name/model/ship-name capacities, preventing `m_shipName`/`m_model` and stack-buffer overflows; tests: test_group1_fantoms.cpp (`fantoms_get_ship_name_checks_nation_bounds`, `fantoms_process_message_checks_ship_and_nation_bounds`); FANTOMS build.ps1 OK; group1_fantoms 6 tests / 36 checks / 0 failures.

### 370. `CheckOfficers` zeroes one extra record past terminating lookup (`FANTOMS`, `0x10004580`; same in `SKIP_TIME`, `0x10002280`)

- Source: `sd1_source/FANTOMS/d_data.cpp:181-188`; `world_data.h:51-53`; `sd1_source/SKIP_TIME/c_world.cpp:168-201` (`WORLD_DATA::LoadOfficers`).
- Reference: `ref/rea/ida/FANTOMS/asm/10004580.asm` `0x100045a2..0x100045cd` runs `mov ecx,46h; rep stosd` (0x118 bytes) into `m_officers[count]` before `FindField` (`0x100045cf..0x100045dd`, test at `0x100045e5`). `SKIP_TIME` `ref/rea/ida/SKIP_TIME/asm/10002280.asm` (`LoadOfficers`) clears the record before `FindField` in the same way (`0x100022c9`).
- Effect: always zeroes one extra element; with 16 rows it overwrites `m_officerCount` and the start of `m_items`; same record-clearing-before-lookup behaviour in SKIP_TIME.
- Reconstruction status: fixed in develop (2027-01-02): Officer loaders check the record/name before zeroing and bound loops to `WORLD_OFFICER_CAPACITY`, so the terminating lookup no longer zeroes an extra record or `m_officerCount`/following fields; tests: test_group1_navigator.cpp (`navigator_world_data_constructor_and_loaders`); test_group1_skiptime.cpp (`skip_time_world_data_constructor_and_loaders`); fantoms loader coverage in `test_group1_fantoms.cpp`; FANTOMS, SKIP_TIME, NAVIGATOR build.ps1 OK; groups 1 tests all pass.

### 371. event ship index and nation are not range-checked (`FANTOMS`, `0x10001530`)

- Source: `sd1_source/FANTOMS/a_fantoms.cpp:156-179,182-190`.
- Reference: `ref/rea/ida/FANTOMS/asm/10001530.asm` `0x100016fb` uses the event ship index directly (`*224`); `0x10001619..0x10001634` checks the nation only for `>= 0` and passes it to `GetShipName` with the tautological guard of #34.
- Effect: OOB `m_ships[recordIndex]`/`m_names[nation]` for a damaged event; nation >= 5 passes the guard.
- Reconstruction status: fixed in develop (2027-01-02): Event processing checks nation range and ship record index against loaded ship table before accessing `m_names`/`m_ships`; tests: test_group1_fantoms.cpp (`fantoms_process_message_checks_ship_and_nation_bounds`); FANTOMS build.ps1 OK; group1_fantoms 6 tests / 36 checks / 0 failures.

### 372. `m_shipIndex` never incremented (`FANTOMS`, `0x10001530`)

- Source: `sd1_source/FANTOMS/FANTOMS.h:106,108,114`; `a_fantoms.cpp:167..366`.
- Reference: constructor `10001060.asm` `0x10001097` writes 0; all accesses to `+0A42C8h` in `10001530.asm` are reads; no increment or write exists.
- Effect: all ships write `m_ships[0]`; slots 1..15 are never used and pointers are lost.
- Reconstruction status: fixed in develop (2027-01-02): `ProcessMessage` resets `m_shipIndex` to 0 at the start of each valid event and bounds/increments it against `FANTOMS_ACTIVE_SHIP_CAPACITY`, which is now `FANTOMS_EVENT_GROUP_COUNT * FANTOMS_EVENT_SHIP_SLOT_COUNT` (2 x 24 = 48) so the full event ship table fits; `FANTOMS.h` is module-private and not externally sized, all access uses named fields; tests: test_group1_fantoms.cpp (`fantoms_process_message_checks_ship_and_nation_bounds` reset/overflow checks, `fantoms_process_message_accepts_full_event_ship_count` for all 48 ships); FANTOMS built OK; group1_fantoms 7 tests / 87 checks / 0 failures.


### 373. `IDF::Open` leaks handle/index and `Close` calls `CloseHandle(-1)` (`FANTOMS`, `0x100030E0`/`0x100031B0`; `LoadIndex`/`LoadRecord`, `0x10003210`/`0x100032E0`)

- Source: `sd1_source/FANTOMS/b_idf.cpp:30-68`; `LoadIndex`/`LoadRecord` at `:70-95,97-141`.
- Reference: `ref/rea/ida/FANTOMS/asm/100030E0.asm` `0x100030fb CreateFileA`; `0x10003138..0x10003140` ReadFile failure returns 0 without `CloseHandle`; `0x10003150..0x10003156` LoadIndex failure returns 0 without Close/free; `100031B0.asm` `cmp eax,0; jz` on `m_hFile == -1` is true and calls `CloseHandle(-1)`. `LoadIndex` (`10003210.asm` `0x10003250..0x1000326e`/`0x100032a1`) ignores `LoadRecord` failures and does not free `m_offsets` when the `m_keys` allocation fails; `LoadRecord` (`100032E0.asm` `0x100032ff..0x10003304` signed compare) accepts negative indices, and the cache-hit path `0x10003383..0x100033c7` returns before writing `m_currentRecord`, which the disk path stores at `0x1000340e`.
- Effect: handle/partial allocation leaks and wrong `CloseHandle(-1)`; ignored `LoadRecord` failures, negative-index reads and stale `m_currentRecord` on cache hits.
- Reconstruction status: fixed in develop (2027-01-02): FANTOMS `IDF` closes/frees on `Open`/`LoadIndex` failures, avoids `CloseHandle(-1)`, bounds filename copy, rejects negative indices, updates `m_currentRecord` on cache hits, and frees partial allocations; tests: test_group1_fantoms.cpp (`fantoms_idf_open_load_cache_and_failure_cleanup`); FANTOMS build.ps1 OK; group1_fantoms 6 tests / 36 checks / 0 failures.

### 374. `LoadShipNames` off-by-one count cap and unchecked `fgets` (`FANTOMS`, `0x10001170`)

- Source: `sd1_source/FANTOMS/a_fantoms.cpp:31-68` (43-63).
- Reference: `ref/rea/ida/FANTOMS/asm/10001170.asm` `0x100011f1..0x100011f9` (`cmp ecx,27Fh; jge`); exit `0x100012aa..0x100012ba` (`fclose`, `dec eax`, store back); `0x10001226 fgets` result unchecked.
- Effect: with >= 639 valid lines the loop breaks before reading and the unconditional decrement yields 638 lines instead of 639; unchecked `fgets` and empty lines are counted.
- Reconstruction status: fixed in develop (2027-01-02): `LoadShipNames` loops while count < `FANTOMS_NAME_ROWS`, checks `fgets`, skips empty lines, and removed the unconditional decrement/off-by-one cap; tests: test_group1_fantoms.cpp (`fantoms_load_ship_names_reads_full_capacity`); FANTOMS build.ps1 OK; group1_fantoms 6 tests / 36 checks / 0 failures.

### 375. `chaek_free_pos` returns out-of-bounds `probeAngles[6] + pi` on no-hit path (`cam_twn`, `0x100021B0`)

- Source: `sd1_source/cam_twn/b_cam_twn.cpp:477,517-546`; `float probeAngles[6]`.
- Reference: `ref/rea/ida/cam_twn/asm/100021B0.asm` `0x100021ee..0x10002211` array; `0x100024ff cmp edi,6`; when all probes miss `edi == 6`, `0x10002520 fld [ebp+edi*4+var_58]` = `[ebp-0x40]` = `secondPos.x` (written from `endEntity->m_pos.x` at `0x10002333..0x10002339`), then `0x10002524 fadd pi`.
- Effect: formally OOB indexing but actually reads initialized `secondPos.x` and returns `secondPos.x + pi`; result is stored in `m_freePosAngle`, which is unread in this module; `m_savedFreeX/Z` come from the last probe. Low/medium severity, not "random garbage".
- Reconstruction status: fixed in develop (2027-01-02): Avoid probeAngles[6] OOB and return secondPos.x + pi on all-miss path matching reference behavior; tests: group4_test_cam_twn.cpp cam_twn_free_pos_handles_nulls_and_no_hit_path; cam_twn OK (build.ps1 -Target cam_twn).

### 376. `chaek_free_pos` dereferences unchecked `GetEntity` results (`cam_twn`, `0x100021B0`)

- Source: `sd1_source/cam_twn/b_cam_twn.cpp:492-497` (and 501-531).
- Reference: `ref/rea/ida/cam_twn/asm/100021B0.asm` `0x10002218..0x1000224a`: two `GetEntity` calls immediately followed by `fld [eax+140h]; fsub [edi+140h]` with no NULL test.
- Effect: NULL dereference for missing/stale id1/id2.
- Reconstruction status: fixed in develop (2027-01-02): Check targetActor/endEntity GetEntity results before use in chaek_free_pos; tests: group4_test_cam_twn.cpp cam_twn_free_pos_handles_nulls_and_no_hit_path; cam_twn OK (build.ps1 -Target cam_twn).

### 377. `CheckZombi` dereferences unchecked entity after `GetEntity` (`cam_twn`, `0x100014E0`)

- Source: `sd1_source/cam_twn/b_cam_twn.cpp:142-170` (145-150,160-165).
- Reference: `ref/rea/ida/cam_twn/asm/100014E0.asm` `0x1000152d..` and `0x100015a5..`: `GetEntity` result stored, only `entityId <= 0` checked, then `fld [eax+148h]` with no test of EAX.
- Effect: NULL dereference for a positive but nonexistent id.
- Reconstruction status: fixed in develop (2027-01-02): Skip NULL entities after GetEntity in CheckZombi loops instead of dereferencing; tests: group4_test_cam_twn.cpp cam_twn_check_zombi_and_execute_handle_missing_entities; cam_twn OK (build.ps1 -Target cam_twn).

### 378. `Execute` dereferences `m_man` after unchecked `GetEntity` (`cam_twn`, `0x10001670`)

- Source: `sd1_source/cam_twn/b_cam_twn.cpp:216-232` (and 261-283,316-318).
- Reference: `ref/rea/ida/cam_twn/asm/10001670.asm` `0x100016ec..0x1000171e`: `GetEntity` -> `[esi+3B8h]` with no test; `0x1000171e fld [eax+150h]`; then `0x1000176a` uses `m_man`.
- Effect: NULL dereference of `m_man` in `Execute`.
- Reconstruction status: fixed in develop (2027-01-02): Guard Execute man-entity operations with m_man NULL check and reuse the checked m_man instead of issuing a second unchecked GetEntity inside `if (!m_positionInitialized)`; tests: group4_test_cam_twn.cpp cam_twn_check_zombi_and_execute_handle_missing_entities; cam_twn built OK.


### 379. `Init` dereferences `_API` before null check (`cam_twn`, `0x10001180`)

- Source: `sd1_source/cam_twn/b_cam_twn.cpp:38-46` (line 40).
- Reference: `ref/rea/ida/cam_twn/asm/10001180.asm` `0x100011a6..0x100011ad` calls `GetLog` and stores `g_log`; `0x100011be cmp edi,ebx` occurs after the dereference.
- Effect: NULL API crash instead of returning 0.
- Reconstruction status: fixed in develop (2027-01-02): Set/check m_api before calling GetLog, initialize CAM_TWN fields, and guard destructor SetWatcher on m_api; tests: group4_test_cam_twn.cpp cam_twn_init_null_api_and_missing_services_are_safe; cam_twn OK (build.ps1 -Target cam_twn).

### 380. unbounded `strcpy` from payload into 3×256 line buffer (`MESSAGE_TERMINAL`, `0x10001A90`)

- Source: `sd1_source/MESSAGE_TERMINAL/MESSAGE_TERMINAL.cpp:369-377` (`strcpy` at `:369,:375,:377`); `m_textLines[3][0x100]` in `MESSAGE_TERMINAL.h:61` (object offsets `+0x498`, `+0x598`, `+0x698`; `m_lineCount` at `+0x798`).
- Reference: `ref/rea/ida/MESSAGE_TERMINAL/asm/10001A90.asm` `0x10001ae2` text=p+0x14; `0x10001af3..0x10001b18` unbounded inlined `strcpy` into `+0x498+count*0x100`; `0x10001b22..0x10001b83` shifts lines 1->0/2->1 and copies text into `+0x698`; no clamp.
- Effect: a line of >= 0x100 bytes overwrites adjacent lines/fields; copying into line 2 (`+0x698`) exits the 0x7AC-byte object at length >= 0x114 (line 0 at >= 0x314).
- Reconstruction status: fixed in develop (2027-01-02): Copy payload text into line buffers with bounded strncpy plus explicit terminators for both append and shift paths; tests: group4_test_message_terminal.cpp message_terminal_process_message_truncates_long_lines; MESSAGE_TERMINAL OK (build.ps1 -Target MESSAGE_TERMINAL).

### 381. unbounded `strncpy`/terminator from payload into 256-byte row text (`WS_HMENU`, `0x100016D0`)

- Source: `sd1_source/WS_HMENU/WS_HMENU.cpp:225-239` (230-234); `WS_ROW::text[0x100]` in `WS_HMENU.h:15`, rows at `+0x98` stride `0x108`.
- Reference: `ref/rea/ida/WS_HMENU/asm/100016D0.asm` `0x10001741..0x1000174d` checks only the row count; `0x10001753` loads length -> `0x10001769 _strncpy` without clamp; `0x10001781` writes NUL at `row+len`.
- Effect: length > 0x100 overwrites `x`/width and following rows; the NUL at `row+len` goes further; `length` bytes are read from the payload without bounds.
- Reconstruction status: fixed in develop (2027-01-02): SET_STRING clamps negative and oversized lengths before strncpy and terminator write; test covers negative and 300-byte payloads; tests: group3_ws_hmenu (accepts_full_row_capacity_and_clamps_text); build.ps1 -Target WS_HMENU: OK.

### 382. row capacity off-by-one rejects 32nd row (`WS_HMENU`, `0x100016D0`)

- Source: `sd1_source/WS_HMENU/WS_HMENU.cpp:227`: `if (m_count + 1 >= 32) break;`.
- Reference: `ref/rea/ida/WS_HMENU/asm/100016D0.asm` `0x10001741..0x1000174d`: `lea edx,[eax+1]; cmp edx,20h; jge` is the same condition.
- Effect: with `m_count == 31` insertion is rejected, using 31 of 32 rows; logic off-by-one without corruption.
- Reconstruction status: fixed in develop (2027-01-02): row insertion condition changed to m_count >= WS_HMENU_ROW_COUNT, allowing all 32 rows; tests: group3_ws_hmenu (accepts_full_row_capacity_and_clamps_text); build.ps1 -Target WS_HMENU: OK.

### 383. `Init` loads three textures overwriting `m_texture` (`WS_VRADIO`, `0x100010F0`; same in `WS_VCHECK`, `0x100010F0`)

- Source: `sd1_source/WS_VRADIO/WS_VRADIO.cpp:68-70`; `sd1_source/WS_VCHECK/WS_VCHECK.cpp:68-70`.
- Reference: `ref/rea/ida/WS_VRADIO/asm/100010F0.asm` `0x10001297` pushes `"cloud843.tf"` -> `LoadTextureResource`; `0x100012c9` `"sle\\medium_fon.tf"`; `0x100012e5` `"sline.tf"`; all results are stored into `[esi+1588h]`. `ref/rea/ida/WS_VCHECK/asm/100010F0.asm` `0x100012c0`/`0x100012ce`, `0x100012d6`/`0x100012df`, `0x100012ec`/`0x100012f2` show `"cloud843.tf"` -> `"medium_fon.tf"` -> `"sline.tf"` all overwriting the same `m_texture` field.
- Effect: the first two results are overwritten by `sline.tf`; likely copy-paste/extra loads (possible cache-slot use), no functional failure proven. Low/question.
- Reconstruction status: fixed in develop (2027-01-02): removed the two preloaded texture loads (`cloud843.tf`, `sle\medium_fon.tf`) and kept only `sline.tf` in `m_texture`; this is a deliberate behavior change relative to reference (it removes the possible cache-slot side effect of the overwritten preloads; no runtime game check of texture-cache consumers is recorded); tests: `group3_ws_vcheck.cpp` and `group3_ws_vradio.cpp` (`group3_ws_vcheck_fields_texture_and_geometry_are_initialized`, `group3_ws_vradio_fields_texture_and_geometry_are_initialized` assert exactly one load and `sline.tf`); WS_VRADIO, WS_VCHECK built OK.


### 384. payload `nameLength` copies into 64-byte stack `textureName` without bound (`Fakels_Group`, `0x10001270`)

- Source: `sd1_source/Fakels_Group/Fakels_Group.cpp:98,110,116-119`.
- Reference: `ref/rea/ida/Fakels_Group/asm/10001270.asm` `0x100012b6..0x100012c4` zeroes 0x40 bytes `var_40`; `0x100012e8 mov eax,[edx-4]` loads payload length; `0x100012f4..0x10001301` `rep movsd`/`rep movsb` with no compare against 0x40; `0x10001341..0x10001348` passes the buffer to `LoadTextureResource`.
- Effect: stack overflow for `nameLength > 64`, read past payload, and `SkipBytes(nameLength)` desynchronizes subsequent parsing.
- Reconstruction status: fixed in develop (2027-01-02): textureName copy is clamped to sizeof(textureName)-1 with NUL; declared nameLength is validated against head.id payload bounds when head.id is present; tests: test/behavior/group2_test_fakels_group.cpp (fakels_group_long_name_is_truncated_and_parsing_stays_aligned); Fakels_Group OK.

### 385. frame index 0 treated as static sentinel and never updated (`Fakels_Group`, `0x10001270`/`0x100015A0`)

- Source: `sd1_source/Fakels_Group/Fakels_Group.cpp:175,219`.
- Reference: `ref/rea/ida/Fakels_Group/asm/10001270.asm` `0x100014ab` stores loop index `di` (can be 0) in `m_pointFrames`; `0x100014b3` sets `m_animated = 1`; `100015A0.asm` `0x10001628 mov ax,[edx]; 0x1000162b test ax,ax; jz skip`.
- Effect: a point with the valid frame index 0 is not updated in `Execute`, staying at its `ProcessMessage` position.
- Reconstruction status: fixed in develop (2027-01-02): introduced FAKELS_GROUP_NO_FRAME sentinel (0xFFFF) for static points; animated points with frame index 0 are now updated in Execute; tests: test/behavior/group2_test_fakels_group.cpp (fakels_group_execute_updates_frame_zero_and_guards_null_results); Fakels_Group OK.

### 386. `Init` lacks API/service null checks and derived fields uninitialized until Init (`Fakels_Group`, `0x100011A0`)

- Source: `sd1_source/Fakels_Group/Fakels_Group.cpp:59-86`.
- Reference: `ref/rea/ida/Fakels_Group/asm/100011A0.asm` `0x100011a3..0x100011ac` dereferences `arg` with no test; `0x100011f3..0x100011f9` `GetService` -> `[esi+15Ch]` with no test; `0x10001226 mov eax,1`; destructor `10001230.asm` loops over handles without checking the renderer.
- Effect: NULL API/service dereference, `Init` returns 1 with a NULL renderer; without a constructor `m_renderer`/`m_handles` are uninitialized until `Init`.
- Reconstruction status: fixed in develop (2027-01-02): added FAKELS_GROUP constructor initialization; Init validates api and renderer; destructor checks renderer before RemoveLight; tests: test/behavior/group2_test_fakels_group.cpp (fakels_group_init_and_constructor_guard_state); Fakels_Group OK.

### 387. uninitialized `m_baseY`/`m_vertex.x/z` drawn when target entity is missing (`Marker`, `0x10001410`/`0x100014E0`)

- Source: `sd1_source/Marker/Marker_Element.cpp:7-16,22-31,41-69,73-89`.
- Reference: constructor `10001360.asm` does not write `+10,+14,+20,+24,+2C,+34`; `Spawn` `100013C0.asm` does not write `+24/+2C/+34`; `UpdatePosition` `100014E0.asm` `0x1000150b..0x10001517` calls `Kill` and returns before the writes when the node is NULL; `Realize` `10001410.asm` `0x10001491 fadd [esi+24h]`, `0x100014b9` draws a vertex with uninitialized x/z.
- Effect: with no target entity the sprite is drawn with uninitialized `m_baseY`/`m_vertex.x/z` (`Kill` does not mark it dead immediately).
- Reconstruction status: fixed in develop (2027-01-02): constructor initializes m_baseY and vertex x/y/z (and api/service/target/offset/speed); Spawn resets draw fields; UpdatePosition clears position fields when the target entity is missing; tests: test/behavior/group2_test_marker.cpp (marker_element_constructor_initializes_draw_fields, marker_element_missing_target_resets_position); Marker OK.

### 388. `Init` dereferences NULL API/service without checks (`Binokular`, `0x10001080`)

- Source: `sd1_source/Binokular/BINOKULAR.cpp:11-20`.
- Reference: `ref/rea/ida/Binokular/asm/10001080.asm` `0x1000108a` stores `api`; `0x10001090 mov edi,[ecx]` with no test; `0x1000109f GetService`; `0x100010b5..0x100010b7` stores the service and immediately dereferences it; `0x100010c7 LoadTextureResource` result unchecked; `0x100010d1 mov eax,1`.
- Effect: NULL API/service dereference, `INVALID_TEXTURE` ignored, `Init` always returns 1.
- Reconstruction status: fixed in develop (2027-01-02): Init checks null API/service and INVALID_TEXTURE result, returning 0 on failure; tests: group3_binokular (init_checks_api_service_and_texture); build.ps1 -Target Binokular: OK.

### 389. `LOCALIZED_PATH::ResolveAt` copies to a NULL `source` (`INTRODUCTION`, `0x10005000`)

- Source: `sd1_source/INTRODUCTION/f_path.cpp:189` (`LOCALIZED_PATH::ResolveAt`).
- Reference: `ref/rea/ida/INTRODUCTION/asm/10005000.asm` `0x1000523b..0x10005262` computes the length of `Destination` and performs unconditional `mov edi,[esp+1014h+Source]; shr ecx,2; rep movsd; and ecx,3; rep movsb` with no `test`/`je` between `0x1000520f` and `0x1000523b`; `strcpy` into `Source` is unconditional.
- Effect: when `source == 0` the original writes the resolved string to address 0 (`rep movsd`/`rep movsb` fault), crashing instead of silently skipping the copy.
- Reconstruction status: fixed in develop (2027-01-02): `ResolveAt` returns early when `source` is NULL; covered by `test/behavior/test_intro_path.cpp`. `INTRODUCTION` rebuilt clean.

### 390. `IDF` leaks handles/index and skips `m_currentRecord` update (`CORE`, `0x1000D8B0` / `0x1000D840` / `0x1000D9E0` / `0x1000DAB0`)

- Source: `sd1_source/CORE/c_idf.cpp:167-202` (`IDF::~IDF`, `IDF::Open`), `:204-217` (`IDF::Close`), `:219-245` (`IDF::LoadIndex`), `:247-293` (`IDF::LoadRecord`); `m_filename[MAX_PATH]` is declared in `sd1_source/COMMON_H/idf_reader.h:49`.
- `IDF::Open` stores the `CreateFileA` result in `m_hFile` and returns 0 on `INVALID_HANDLE_VALUE` (`:184-186`) without clearing it, so the `if (m_hFile)` checks in `~IDF` (`:169-170`) and `Close` (`:206-207`) call `CloseHandle(-1)`. A header `ReadFile` failure (`:191-192`) falls into `fail:` (`:200-201`) and returns 0 without closing the open handle; a `LoadIndex` failure (`:193-194`) also returns 0 without closing it. The success path copies `fileName` into `m_filename` with unbounded `strcpy` (`:195`).
- `IDF::LoadIndex` frees `m_offsets` and `m_keys` without clearing those pointers (`:221-224`); if the `m_offsets` allocation fails it returns 0 leaving the freed pointers stale (`:225-227`), and if the `m_keys` allocation fails it returns 0 leaving `m_offsets` allocated (`:228-230`).
- `IDF::LoadRecord` returns 1 from the cache-hit branch (`:256-268`) without updating `m_currentRecord`; the disk path writes it at `:280`.
- Reference: `ref/rea/ida/CORE/asm/1000D8B0.asm` `0x1000d8cb CreateFileA; 0x1000d8d1 cmp eax,0FFFFFFFFh; 0x1000d8d4 mov [ebx+221A0h],eax; 0x1000d8dc..0x1000d8e0` returns 0; ReadFile failure `0x1000d90e test eax,eax` + `0x1000d912..0x1000d916` returns 0 with no `CloseHandle`; LoadIndex failure `0x1000d920 test eax,eax` + `0x1000d924..0x1000d926` returns 0 with no `CloseHandle`; `0x1000d92e..0x1000d950` `repne scasb` + `rep movsd`/`rep movsb` copies the filename into `[ebx+221ACh]` without a length check. `1000D840.asm` `0x1000d846 mov eax,[esi+221A0h]; 0x1000d852 cmp eax,edi; 0x1000d854 jz` only skips zero, so `0x1000d856..0x1000d857` calls `CloseHandle` on the `-1` left by a failed open. `1000D9E0.asm` `0x1000d9e3..0x1000da09` frees both pointers without clearing them; `0x1000da10..0x1000da23` returns 0 when the first `malloc` fails and `0x1000da2b..0x1000da3e` returns 0 when the second fails, leaving `[esi+222B0h]` allocated. `1000DAB0.asm` cache-hit branch `0x1000db53..0x1000db97` copies the cached fields and returns without writing `[ebx+221A4h]` (`m_currentRecord`), while the disk path stores it at `0x1000dbde`.
- Effect: handles are leaked on failed header read/`LoadIndex` and on open error `CloseHandle(-1)` is attempted; a failed `m_keys` allocation leaks `m_offsets`, a failed `m_offsets` allocation leaves dangling pointers that are freed again by `~IDF`/`Close`; a cache-hit `LoadRecord` leaves `m_currentRecord` pointing at the previously loaded record; a filename longer than `MAX_PATH` overflows `m_filename`.
- Reconstruction status: fixed in develop (2027-01-02): `Open` closes prior resources, clears invalid handle, closes/frees on ReadFile/LoadIndex failure and bounds `m_filename`; `Close`/destructor handle sentinel; `LoadIndex` clears dangling pointers and frees partial index; `LoadRecord` rejects negative indices and updates `m_currentRecord` on cache hits; tests: group9_core (`group9_core_idf_failure_cache_and_reopen_cleanup`); CORE OK.

### 391. `LCORE::SaveDialogFiles` leaks find handles and `LCORE::WriteChunk` leaks a handle/ignores `ReadFile` (`CORE`, `0x1000BE30` / `0x1000AEB0`)

- Source: `sd1_source/CORE/i_save.cpp:223-251` (`LCORE::SaveDialogFiles`), `:13-39` (`LCORE::WriteChunk`, specifically `:21-23`, `:31`).
- `SaveDialogFiles` opens the `RESOURCE\DIALOGS\*.d` search twice with `FindFirstFileA` (`:228`, `:240`) and never calls `FindClose` for either handle, including the early return when the second `FindFirstFileA` fails (`:241-242`).
- `WriteChunk` checks `GetFileSize` and returns 0 on `INVALID_FILE_SIZE` (`:21-23`) without closing `fileHandle`; it then calls `ReadFile(fileHandle, chunkData, fileSize, &read, 0)` (`:31`) without testing the result or byte count and writes the buffer into the save file (`:35-36`).
- Reference: `ref/rea/ida/CORE/asm/1000BE30.asm` has `FindFirstFileA` at `0x1000be6b` and `0x1000bf04`, `FindNextFileA` at `0x1000beb4`, `0x1000bec9`, `0x1000bf45`, `0x1000bf74`, and no `FindClose` anywhere before the returns at `0x1000be9c`, `0x1000bf19`, `0x1000bf89`. `1000AEB0.asm` `0x1000af07 GetFileSize; 0x1000af0d cmp eax,0FFFFFFFFh; 0x1000af16..0x1000af1f` returns 0 without `CloseHandle`, while the malloc-failure branch does call it at `0x1000af31..0x1000af32`; `0x1000af52 ReadFile` is followed directly by `0x1000af59 CloseHandle` with the result and count unused, and the following `WriteFile` calls (`0x1000af78`, `0x1000af88`, `0x1000af99`, `0x1000afa9`) write the unvalidated buffer.
- Effect: every successful save leaks two search handles; a failed `GetFileSize` leaks the source file handle; a failed or short `ReadFile` copies uninitialized heap memory into the save chunk.
- Reconstruction status: fixed in develop (2027-01-02): `LCORE::WriteChunk` closes the source handle on `GetFileSize` failure and validates `ReadFile` result/byte count before writing; `LCORE::SaveDialogFiles` calls `FindClose` for both find handles; tests: test/behavior/group8_core_test.cpp (`group8_write_chunk_and_save_dialog_files`); CORE clean.

### 392. `PLAYER::LoadRecord` reads uninitialized `rankXp` when `m_rankNum <= -1` (`CORE`, `0x1000E6A0`)

- Source: `sd1_source/CORE/d_player.cpp:283-297` (`PLAYER::LoadRecord`): `int rankXp;` is written only inside `for (int i = 0; i < m_profile.m_rankNum + 1; ++i)`, and `m_nextRank = rankXp;` (`:297`) reads it after the loop. For `m_profile.m_rankNum <= -1` the loop body never executes.
- Reference: `ref/rea/ida/CORE/asm/1000E6A0.asm` `0x1000e71c mov dword ptr [esp+10h+arg_0],0BB8h; 0x1000e7a4 mov ebp,[esp+10h+arg_0]; 0x1000e7c3 lea edi,[eax+1]; 0x1000e7c8 test edi,edi; 0x1000e7ca jle short 0x1000e7fa`; the skipped path `0x1000e7fa..0x1000e7fb` stores `ebp` (3000) into `[ebx+84h]` (`m_nextRank`), while the loop path overwrites `ebp` at `0x1000e7d0`/`0x1000e7d9`/`0x1000e7f3`.
- Effect: undefined behaviour (uninitialized local read); in the shipped binary VC6 happens to preload `ebp` from the initialized `nextRank` slot (3000), so a skipped loop deterministically sets `m_nextRank = 3000`. Same class of defect as entries #23 and #191.
- Reconstruction status: fixed in develop (2027-01-02): `rankXp` initialized from `nextRank` (3000), so skipped loop deterministically yields `m_nextRank = 3000` while normal rank calculations are unchanged; tests: group9_core (`group9_core_player_load_record_rank_is_defined`); CORE OK.

### 393. `LCORE::SetStatusMessage` falls through to `strcpy` after clearing pending text (`CORE`, `0x10004270`)

- Source: `sd1_source/CORE/f_lcore.cpp:228-252` (`LCORE::SetStatusMessage`), specifically `:234-251`: inside `if (flags & 1)`, the empty/NULL `text` branch clears `m_pendingMessage[0]`, `m_pendingMessageFlags` and `m_pendingMessageTimer` but has no `return`/`else`; execution continues to `strcpy(m_pendingMessage, text)` (`:242`) and then sets `m_pendingMessageFlags = flags`, `m_pendingMessageTimer = time`, clears bit 3 of `m_messageFlags` when nonzero and calls `m_audio->ControlMusic(-1)` (`:243-251`).
- Reference: `ref/rea/ida/CORE/asm/10004270.asm` `0x100042be mov edx,[esp+114h+arg_4]; 0x100042c5 test dl,1; 0x100042c8 jz 0x1000435E`; the NULL/empty test `0x100042d0 cmp esi,ebx; 0x100042d2 jz 0x100042E2` (and the strlen scan at `0x100042d4..0x100042e0`) reaches the clear stores at `0x100042e2..0x100042ee` (`[ebp+850h]`, `[ebp+954h]`, `[ebp+95Ch]`), then falls through unconditionally to `0x100042f4 lea eax,[ebp+850h]; 0x100042fa mov edi,esi; 0x10004305 repne scasb; 0x10004316 rep movsd; 0x1000431d rep movsb` (a `strcpy` from `esi`, which is NULL when `text == 0`), followed by `0x1000431f..0x1000434e` writing `[ebp+954h] = edx`, `[ebp+95Ch] = ecx`, clearing bit 3 (`and al,0F7h`) of `[ebp+950h]` when nonzero, and calling `[edx+18h]` with `-1`.
- Effect: `text == NULL` with `flags & 1` runs `repne scasb` over NULL and crashes; an empty string with `flags & 1` clears the pending message and immediately re-sets nonzero flags/timer and calls `ControlMusic(-1)`, defeating the clear. The likely intended control flow was an early return or `else`.
- Reconstruction status: fixed in develop (2027-01-02): `LCORE::SetStatusMessage` guards NULL `text` in the progress comparison and returns after clearing pending message fields instead of falling through to `strcpy`/`ControlMusic`; tests: test/behavior/group8_core_test.cpp (`group8_set_status_message_clear_stops`); CORE clean.

### 394. `CORE_CompressFile` reads past the input buffer and `CORE_DecompressFile` lacks output/size bounds (`CORE`, `0x1000C000` / `0x1000C210`)

- Source: `sd1_source/CORE/i_save.cpp:77-149` (`LCORE::CORE_CompressFile`, loops at `:113-129`) and `:151-221` (`LCORE::CORE_DecompressFile`, lines `:174-211`); `CORE_DECOMPRESS_GUARD_BYTES = 16` at `:8-11`.
- `CORE_CompressFile` evaluates `cursor[k] != cursor[k + 1]` and `*cursor == cursor[j + 1]` for `k`/`j < 126` (`:118`, `:125`) without checking that `pos + k + 1`/`pos + j + 1` is still inside the `size`-byte input allocation; near the end of input it reads up to 126 bytes past the `malloc(size)` buffer.
- `CORE_DecompressFile` takes `outSize` from the first four compressed bytes without validation (`:174-175`) and allocates `outSize + 16` (`:176`), which can wrap in 32-bit arithmetic. Its decode loop (`:186-203`) writes to `out + outPos` and advances `outPos` without comparing against `outSize` or the allocation size (the 16-byte guard does not bound it), and the literal branch `memcpy(out + outPos, compressedData + pos, length)` (`:199`) does not check `pos + length <= size`. `WriteFile(dst, out, outSize, ...)` (`:211`) then writes `outSize` bytes, including uninitialized heap bytes if actual decoded output is shorter and overflowing the allocation if it is longer.
- Reference: `ref/rea/ida/CORE/asm/1000C000.asm` `0x1000c125 mov dl,[edi+eax]; 0x1000c128 cmp dl,[edi+eax+1]` with the loop limited only by `0x1000c131 cmp eax,7Eh; 0x1000c138 jl 0x1000C125`, and `0x1000c141 mov dl,[edi]; 0x1000c143 cmp dl,[edi+eax+1]` limited only by `0x1000c150 cmp eax,7Eh`, with no comparison against the remaining input length. `1000C210.asm` `0x1000c2c9 mov eax,[edi]; 0x1000c2cf add eax,10h; 0x1000c2d3 call _malloc` has no overflow check; the decode loop `0x1000c30d..0x1000c397` advances the output cursor `edx` and writes via `rep stosd` (`0x1000c344`), `rep movsd` (`0x1000c380`) and `rep movsb` (`0x1000c38d`) without comparing against `outSize` or the allocation size; literal reads at `0x1000c30d..0x1000c38b` also advance `ebp` by the literal length without a remaining-size check; `0x1000c3ea WriteFile` passes the saved `outSize` (`0x1000c2cb`) as the write length.
- Effect: malformed or boundary-length compressed data causes out-of-bounds heap reads during compression and heap overflow/over-read/uninitialized-data disclosure during decompression; a crafted `outSize` near `0xFFFFFFFF` overflows the allocation size. Legacy saves: the original compressor emitted a trailing RLE run past `outSize` (up to 127 bytes; 7-103 bytes observed in 9 installed `.sav` files), while the original decompressor wrote exactly `outSize` bytes; the fix clamps that final run to `outSize` rather than rejecting the save, while a genuinely truncated stream (`outPos != outSize`) is still rejected without writing output.
- Reconstruction status: fixed in develop (2027-01-02): `CORE_CompressFile` bounds its look-ahead loops by the remaining input size; `CORE_DecompressFile` preserves all input checks from #394 (run value byte, literal `pos + length <= size`, header overflow guard), clamps a legacy final RLE-run overrun to `outSize` instead of rejecting it (the original compressor emitted trailing RLE runs past `outSize`, up to 127 bytes, and the original decompressor wrote exactly `outSize`; verified against 9 legacy `.sav` files in the installed game), requires `outPos == outSize` after decoding so a truncated stream returns 0 without creating the output file, writes exactly `outSize` bytes, and frees buffers on failure; tests: test/behavior/group8_core_test.cpp (`group8_compress_decompress_roundtrip`, `group8_decompress_rejects_invalid_bounds`, `group8_decompress_rejects_truncated_stream`, `group8_decompress_accepts_legacy_final_run_overrun`); CORE rebuilt clean.


### 395. `ABORDAGE_LOADER` destructor deletes an uninitialized `m_world.path` after an early `Init` failure (`ABORDAGE_LOADER`, `0x100011F0` / `0x10001000` / `0x10001230`)

- Source: `sd1_source/ABORDAGE_LOADER/a_main.cpp:15-21` (`if (m_world.path) delete m_world.path;` at `:19`); `sd1_source/ABORDAGE_LOADER/ABORDAGE_LOADER.h:62,99-116` (`m_world.path` at `:62`; no explicit `ABORDAGE_LOADER` constructor); early `Init` returns in `sd1_source/ABORDAGE_LOADER/b_2_init.cpp:26-27,31-32,42-43,50-51`; the only assignment to `m_world.path` is `:53`.
- `CreateEntity` (`a_main.cpp:10-13`) allocates `new ABORDAGE_LOADER`; the implicit constructor runs `WORLD_DATA::WORLD_DATA` but leaves `path` uninitialized. When `Init` fails on `!api`, `!m_world.extra`, `!m_world.m_soundService` or `!gameInfo`, the engine deletes the entity (`sd1_source/ENGINE/g09_layer.cpp:621,636-639`) and `~ABORDAGE_LOADER` tests and deletes the garbage pointer.
- Reference: `ref/rea/ida/ABORDAGE_LOADER/asm/10001000.asm` `0x10001001 push 34EE8h; 0x10001006 call ??2@YAPAXI@Z; 0x10001014 lea ecx,[esi+25Ch]; 0x10001020 call sub_10002500` (only the `WORLD_DATA` constructor runs; no store to `+33B58h`). `100011F0.asm` `0x100011ff mov esi,[edi+33B58h]; 0x10001205 test esi,esi; 0x10001207 jz; 0x10001209 mov ecx,esi; 0x1000120b call nullsub_1; 0x10001210 push esi; 0x10001211 call ??3@YAXPAX@Z`. `10001230.asm` early returns `0x10001249` (`api==0`), `0x10001269` (`extra==0`), `0x100012fe` (`sound==0`), `0x10001328` (`gameInfo==0`) all precede the allocation `0x10001334 push 700h; 0x10001339 call ??2` and store `0x10001364 mov [ebx+33B58h],eax`.
- Effect: a failed `Init` leaves `m_world.path` as garbage; destruction calls a virtual `nullsub_1` and `operator delete` on an arbitrary pointer (crash or heap corruption).
- Reconstruction status: fixed in develop (2027-01-02): constructor initializes `m_world.path = 0` and destructor guards null before delete; regression test covers uninitialized/null/failed-Init deletion; tests: group9_abordage (`group9_abordage_destructor_survives_failed_init`); ABORDAGE_LOADER OK.

### 396. `ABORDAGE_LOADER` `IDF` leaks handles/index and stale pointers, closes `-1`, accepts negative record indices and skips `m_currentRecord` on a cache hit (`ABORDAGE_LOADER`, `0x100020A0` / `0x10002140` / `0x100021A0` / `0x100022B0`)

- Source: `sd1_source/ABORDAGE_LOADER/b_idf.cpp:24-42` (`IDF::Open`), `:44-60` (`IDF::Close`), `:73-107` (`IDF::LoadIndex`), `:109-166` (`IDF::LoadRecord`); `m_filename[MAX_PATH]` at `sd1_source/COMMON_H/idf_reader.h:49`.
- `Open` stores the `CreateFileA` result in `m_hFile` and returns 0 on `INVALID_HANDLE_VALUE` (`:28-29`) leaving `-1`; a failed `ReadHeader` (`:31-32`) or `LoadIndex` (`:34-35`) returns 0 without closing `m_hFile`; `strcpy(m_filename, filename)` (`:37`) is unbounded. `Close` checks `if (m_hFile) CloseHandle(m_hFile)` (`:46-47`), so `-1` is truthy and `CloseHandle(-1)` is called. `LoadIndex` frees `m_offsets`/`m_keys` without clearing them (`:75-79`); a failed first `malloc` returns 0 leaving dangling freed pointers (`:81-84`), and a failed second `malloc` returns 0 leaving `m_offsets` allocated (`:86-89`). `LoadRecord` checks only `recordIndex >= m_recordCount` (`:116-117`), so negative indices reach `m_offsets[recordIndex]` (`:135`); the cache-hit branch (`:122-132`) returns 1 without updating `m_currentRecord`, which is written only on the disk path (`:148`).
- Reference: `ref/rea/ida/ABORDAGE_LOADER/asm/10002090.asm` `Open` `0x100020bb call CreateFileA; 0x100020c1 cmp eax,0FFFFFFFFh; 0x100020c4 mov [ebx+221A0h],eax`; `ReadHeader` failure `0x100020d5 call sub_10002270; 0x100020dc jnz; 0x100020de pop edi; ... retn 4` and `LoadIndex` failure `0x100020e5 call sub_100021A0; 0x100020ea test eax,eax; 0x100020ee pop edi; ... retn 4` have no `CloseHandle`; filename copy `0x100020f3..0x1000211a` (`repne scasb`/`rep movsd`/`rep movsb`) has no length check; `Close` `0x10002146 mov eax,[esi+221A0h]; 0x1000214c cmp eax,edi; 0x1000214e jz; 0x10002150 push eax; 0x10002151 call CloseHandle` has no compare with `-1`. `100021A0.asm` `0x100021a3..c6` frees old `+222B0h`/`+222B4h` without storing 0; `0x100021c9..1e3` first `malloc` and early `retn` on NULL; `0x100021e4..1fe` second `malloc` and early `retn` on NULL after both old pointers were freed. `100022B0.asm` `0x100022cf mov eax,[ebx+8]; 0x100022d2 cmp esi,eax; 0x100022d4 jl loc_100022E0` (no `esi < 0` test), `0x1000231c mov eax,[edi+esi*4]`; cache-hit `0x10002353..0x10002397` returns 1 before `0x100023de mov [ebx+221A4h],edx` (`m_currentRecord`).
- Effect: handles leak on failed header read/`LoadIndex`; `CloseHandle(-1)` is attempted after a failed open; a failed `m_keys` allocation leaks `m_offsets`, while a failed `m_offsets` allocation leaves dangling pointers that `~IDF`/`Close` free again; a negative record index reads before `m_offsets`; a cache hit leaves `m_currentRecord` pointing at a previously loaded record; a filename longer than `MAX_PATH` overflows `m_filename`.
- Reconstruction status: fixed in develop (2027-01-02): Open resets invalid handle and closes on header/index failure; Close checks INVALID_HANDLE_VALUE; LoadIndex clears/frees pointers and frees offsets on second malloc failure; LoadRecord rejects negative indices and updates m_currentRecord on cache hits; filename copy bounded; tests: test/behavior/group2_test_abordage_loader.cpp (abordage_loader_idf_bounds_and_cache, negative index, cache-hit current record, failed Open handle); ABORDAGE_LOADER OK.

### 397. `ABORDAGE_LOADER` `WORLD_DATA::Load*` fill fixed arrays without capacity checks and `LoadOfficers` clears the record before `FindField` (`ABORDAGE_LOADER`, `0x10002590` / `0x10002940` / `0x10002AE0` / `0x10002BC0` / `0x10002DE0` / `0x10002EB0` / `0x10002FC0`)

- Source: `sd1_source/ABORDAGE_LOADER/c_world.cpp:57` (`LoadShips`), `:110` (`LoadCannons`), `:142` (`LoadNations`), `:167-173` (`LoadOfficers`; `memset` at `:169` before `FindField` at `:171`), `:208` (`LoadItems`), `:243` (`LoadSkills`), `:274` (`LoadIslands`); capacities in `sd1_source/COMMON_H/world_data.h:7-13` (`64/32/5/48/16/128/32`, with `WORLD_NATION_CAPACITY 5` at `:9`).
- The counters/indices `m_shipCount`, `m_cannonCount`, `m_nationCount`, `m_officerCount`, `recordIndex` are never bounded by the fixed array extents, so oversized IDF files write out of bounds. `LoadOfficers` `memset`s each record before checking whether `FindField(m_officerCount, "name")` exists; on iteration 16 (even with exactly 16 records) it clears memory past `m_officers[15]` (the counter/`m_items` area) before breaking.
- Reference: `ref/rea/ida/ABORDAGE_LOADER/asm/10002590.asm` (`LoadShips`), `10002940.asm` (`LoadCannons`), `10002AE0.asm` (`LoadNations`), `10002BC0.asm` (`LoadOfficers`: `0x10002c06 rep stosd` zeroes the record before `FindField`), `10002DE0.asm` (`LoadItems`: `0x10002df7 rep stosd`), `10002EB0.asm` (`LoadSkills`), `10002FC0.asm` (`LoadIslands`): loops are bounded only by `m_recordCount`/`FindField`, with no compare against `0x40/0x20/5/0x30/0x10/0x80/0x20`.
- Effect: out-of-bounds overwrite of adjacent `ABORDAGE_LOADER_WORLD_DATA` fields for oversized IDF data; `LoadOfficers` corrupts the counter/`m_items` even on a valid 16-row `officer.idf`.
- Reconstruction status: fixed in develop (2027-01-02): all WORLD_DATA Load* loops are bounded by the corresponding WORLD_*_CAPACITY; LoadOfficers checks FindField before zeroing the record; tests: test/behavior/group2_test_abordage_loader.cpp (abordage_loader_world_loads_are_capacity_bounded with 70 ships and exactly 16 officers); ABORDAGE_LOADER OK.

### 398. `ABORDAGE_LOADER` `Execute`/`Realize` dereference an unchecked `GetCamera(0)` result (`ABORDAGE_LOADER`, `0x10001670` / `0x10001AB0`)

- Source: `sd1_source/ABORDAGE_LOADER/b_3_execute.cpp:20,50-51` (`node = m_world.api->GetCamera(0);` then `node->m_rect.top/bottom`) and `sd1_source/ABORDAGE_LOADER/b_4_realize.cpp:68-69` (`node = m_world.api->GetCamera(0); node->m_rect.bottom = ...`).
- Reference: `ref/rea/ida/ABORDAGE_LOADER/asm/10001670.asm` `0x100016c6 call dword ptr [edx+12Ch]` (GetCamera), `0x100016cc mov edi,eax`, then `node` is used with no `test edi,edi`; `10001AB0.asm` `0x10001d74 call dword ptr [eax+12Ch]`, `0x10001d7a mov ecx,[ebx+33AE4h]`, `0x10001d80 push eax`, `0x10001d81 mov [eax+3Ch],ecx` with no test of `eax`.
- Effect: when camera slot 0 is absent (`GetCamera(0) == NULL`), both bodies write through a null pointer.
- Reconstruction status: fixed in develop (2027-01-02): Execute returns 0 when GetCamera(0) is null; Realize guards UpdateCamera node writes when GetCamera(0) is null; tests: test/behavior/group2_test_abordage_loader.cpp (abordage_loader_execute_and_realize_guard_cameras_and_entities); ABORDAGE_LOADER OK.

### 399. `AlphaBlender` dereferences unchecked `GetCamera`, `GetTrack` and `m_geometry` results (`AlphaBlender`, `0x10001720` / `0x10001BB0` / `0x10001EC0`)

- Source: `sd1_source/AlphaBlender/b_alphablender.cpp:173-175` (`GetCamera(...)` result immediately used as `view->m_vecB.x`), `sd1_source/AlphaBlender/c_item.cpp:71-75` (`GetTrack(...)` result used as `segment->m_unk_04`), `sd1_source/AlphaBlender/c_item.cpp:138-145` (`GetTrack(...)` used as `segment->m_unk_04`; `if (model)` guards only `model`, then `model->m_geometry->m_vtable->QueryGeometry` is called without checking `model->m_geometry`).
- Reference: `ref/rea/ida/AlphaBlender/asm/10001720.asm` `0x10001733 call [edi+124h]` (GetCameraSlotByIndex), `0x10001740 call [edi+12Ch]` (GetCamera), `0x10001746 fld dword ptr [eax+24h]` with no `test eax,eax`; `10001BB0.asm` `0x10001be8 call [eax+54h]` (GetTrack), `0x10001beb mov ebp,eax`, `0x10001c02 mov edx,[ebp+4]` without a test; `10001EC0.asm` `0x10001f78 call [eax+54h]`, `0x10001f81 mov ebx,eax`, `0x10001f83 mov edx,[ebx+4]` (no test), then `0x10001fa7 mov edx,[edx+118h]` and the `QueryGeometry` call without testing `m_geometry`.
- Effect: null API results (`GetCamera`, `GetTrack`) or a model with null `m_geometry` are dereferenced immediately, causing an access violation.
- Reconstruction status: fixed in develop (2027-01-02): Realize checks API/service and GetCamera result; AddSegment/Load check GetTrack, model geometry and geometry vtable null results; tests: group3_alphablender (unchecked_camera_track_and_geometry_are_safe); build.ps1 -Target AlphaBlender: OK.

### 400. `VideoCamera::Init` does not check `GetService(...,1)` (`m_api2d`) or `GetTextureDesc(-1)` (`VideoCamera`, `0x10001190`)

- Source: `sd1_source/VideoCamera/b_camera.cpp:120` (`m_api2d = (API2D *)m_api->GetService(m_api->GetLayerId(), 1);`, used in `Execute` at `:185,187`), `:156-160` (`DDSURFACEDESC2 *mode = (DDSURFACEDESC2 *)m_renderService->GetTextureDesc(-1); m_pitch = mode->lPitch; ...`).
- Reference: `ref/rea/ida/VideoCamera/asm/10001190.asm` `0x10001211..0x1000122e` (`GetService(...,1)` stored at `[esi+424h]` with no `test`/`jz`), `0x1000138a mov edx,[ecx]; 0x1000138c call [edx+20h]` (GetTextureDesc), `0x1000138f mov ecx,[eax+10h]` with no null check.
- Effect: if layer-1 service creation fails, `Init` still returns 1 with `m_api2d == NULL` and `Execute` calls `m_api2d->LockSprite`/`UnlockSprite` after recording starts (`'s'`); a null `GetTextureDesc(-1)` result is dereferenced immediately in `Init`.
- Reconstruction status: fixed in develop (2027-01-02): Init rejects missing layer-1 API2D and null GetTextureDesc; Execute also guards m_api2d before recording; tests: group3_videocamera (init_checks_and_green_mask); build.ps1 -Target VideoCamera: OK.

### 401. `VideoCamera` dereferences unchecked `GetTrack` results in `Collide`/`Execute` and unchecked `GetEntity->m_serviceId` in `Execute` (`VideoCamera`, `0x100034B0` / `0x10001470`)

- Source: `sd1_source/VideoCamera/b_camera.cpp:31-32` (`Collide`: `meshInfo = GetTrack(...); int triangleCount = meshInfo->m_triangleCount;`), `:278-280` (`Execute`: `mesh = GetTrack(...); int triCount = mesh->m_triangleCount;`), `:359-373` (`Execute`: `island`/`model`/`fort` lookups copy `entity->m_serviceId` with no check of the `GetEntity` result at `:359-360,365-366,371-372`).
- Reference: `ref/rea/ida/VideoCamera/asm/100034B0.asm` `0x100034d1 call [eax+54h]` (GetTrack), `0x100034d4 mov eax,[eax+0Ch]` with no `test`; `10001470.asm` `0x10001841 call [edx+54h]`, `0x10001844 mov eax,[eax+0Ch]`; `0x10001cc9 call [edx+0A0h]` (GetEntity), `0x10001ccf mov eax,[eax+8]`; `0x10001d00 call [edx+0A0h]`, `0x10001d06 mov eax,[eax+8]`; `0x10001d34 call [edx+0A0h]`, `0x10001d3a mov eax,[eax+8]`, all with no null tests.
- Effect: a null `GetTrack` or `GetEntity` result is dereferenced immediately in collision/recording and target setup.
- Reconstruction status: fixed in develop (2027-01-02): `Collide`/`Execute` check the `GetTrack` result before dereference and `Execute` skips null `GetEntity` results in the island/model/fort lookups; `VideoCamera` rebuilt clean.

### 402. `VideoCamera::ProcessMessage(dword,dword,dword)` dereferences an unchecked `GetCoreInterface(-1)` result in the `'s'`/`'t'` handlers (`VideoCamera`, `0x100023B0`)

- Source: `sd1_source/VideoCamera/b_camera.cpp:677-679` (case `'s'`: `void *systemApi = m_api->GetCoreInterface(-1); (VAPI_SEND_MESSAGE_OF((VAPI *)systemApi))(...)`), `:687-689` (case `'t'`).
- Reference: `ref/rea/ida/VideoCamera/asm/100023B0.asm` case `'s'` `0x10002bd3 call [edx+0F0h]` (GetCoreInterface(-1)), `0x10002bd9 mov ecx,[eax]` with no `test eax,eax`; case `'t'` `0x10002c15 call [edx+0F0h]`, `0x10002c1b mov ecx,[eax]` with no check.
- Effect: when `GetCoreInterface(-1)` returns NULL, `VAPI_SEND_MESSAGE_OF` dereferences the null dispatch table during recording start/stop.
- Reconstruction status: fixed in develop (2027-01-02): recording 's'/'t' handlers check GetCoreInterface(-1) result; 's' closes writer and clears recording when missing; tests: group3_videocamera (recording_handlers_check_core_interface); build.ps1 -Target VideoCamera: OK.

### 403. `MESSAGE_TERMINAL` destructor reads an uninitialized `m_font` and dereferences `m_api` after an early `Init` failure (`MESSAGE_TERMINAL`, `0x100013C0` / `0x10001460` / `0x100014C0`)

- Source: `sd1_source/MESSAGE_TERMINAL/MESSAGE_TERMINAL.cpp:20-30` (`CreateEntity` at `:20-24`; `~MESSAGE_TERMINAL` `if (m_font >= 0) m_api->ReleaseFontPage(m_font);` at `:26-30`); early `Init` returns `:36-37` (`!_API`), `:45-46` (`!m_event`), `:52-53` (`!m_renderService`), `:57-58` (`!m_secondaryService`); `m_font` is written only at `:110`; fields at `sd1_source/MESSAGE_TERMINAL/MESSAGE_TERMINAL.h:50-54`.
- `CreateEntity` does `new MESSAGE_TERMINAL`; the implicit constructor initializes neither `m_font` nor `m_api` (the reference only writes the vptr and calls `PANEL::PANEL` four times). When `Init` fails before `:110` (including `_API == NULL`), the engine deletes the entity and the destructor tests the garbage `m_font` and, if `>= 0`, calls `ReleaseFontPage` through `m_api` (NULL or a valid stale pointer).
- Reference: `ref/rea/ida/MESSAGE_TERMINAL/asm/100013C0.asm` (`CreateEntity`): `0x100013d7 push 7ACh; call ??2@YAPAXI@Z; 0x100013f4 mov [esi],off_100091F8; lea ecx,[esi+98h]; call sub_10001030` four times, `mov [esi],off_100091D4`, with no store to `+84h`/`+94h`. `10001460.asm`: `0x10001483 mov eax,[esi+94h]; 0x10001491 test eax,eax; 0x10001493 jl short loc_100014A4; 0x10001495 mov ecx,[esi+84h]; 0x1000149e call [edx+164h]`. `100014C0.asm`: early jumps `0x100014f0` (`api==0`), `0x1000151b` (`m_event==0`), `0x10001562` (`renderService==0`), `0x1000158f` (`secondaryService==0`) target `loc_10001974` before `0x100017c5 mov [esi+94h],eax` (`m_font`).
- Effect: a failed `Init` leaves a partially initialized object; deletion passes a garbage `HFONT` index to `ReleaseFontPage` and dereferences null `m_api` when `_API == NULL` (crash/corruption).
- Reconstruction status: fixed in develop (2027-01-02): Add MESSAGE_TERMINAL constructor initializing m_font=INVALID_FONT and m_api/service pointers; guard destructor ReleaseFontPage on both; tests: group4_test_message_terminal.cpp message_terminal_failed_init_destructor_is_safe; MESSAGE_TERMINAL OK (build.ps1 -Target MESSAGE_TERMINAL).

### 404. `MESSAGE_TERMINAL` dereferences unchecked `g_keytable`/`g_log` in `ProcessMessage` and catch handlers (`MESSAGE_TERMINAL`, `0x100014C0` / `0x10001990` / `0x10001A90` / `0x10001C70`)

- Source: `sd1_source/MESSAGE_TERMINAL/MESSAGE_TERMINAL.cpp:39` (`g_log = (void *)m_api->GetLog();`), `:48` (`g_keytable = (KEY_TABLE *)VAPI_SEND_MESSAGE_OF(m_event)(m_event, MSG_CORE_GET_CONTROLS, ...)`); `:325,331` (`g_keytable->Find(0, wParam)`); catch handlers `:141-147,300-306,339-345,395-401` call `((LOG *)g_log)->AppendTrace(...)`.
- Reference: `ref/rea/ida/MESSAGE_TERMINAL/asm/100014C0.asm` `0x100014fb mov dword_1000C0A4,eax` (`GetLog`) and `0x10001533 mov dword_1000C0A8,eax` (result of `[ecx+0B8h]`, `MSG_CORE_GET_CONTROLS`), both without a null test. `10001990.asm` `0x100019ca mov ecx,dword_1000C0A8; 0x100019d0 push eax; 0x100019d1 push 0; 0x100019d3 call sub_10001000` (`KEY_TABLE::Find`), and `0x10001a1e` likewise; funclets `0x10001a3d/0x10001a4c/0x10001a71` load `dword_1000C0A4` and call `[edx+4]` without a check; the same occurs in `10001A90.asm`/`10001C70.asm` (`0x10001bf2/0x10001c01/0x10001c26` and `0x10001fcd/0x10001fdc/0x10002001`).
- Effect: if `MSG_CORE_GET_CONTROLS` returns 0, `ProcessMessage(dword,dword,dword)` dereferences null `g_keytable`; if `GetLog()` returns 0, any catch handler dereferences null `g_log`.
- Reconstruction status: fixed in develop (2027-01-02): Guard g_keytable lookups and route catch-handler trace logging through a NULL-checked helper; tests: group4_test_message_terminal.cpp message_terminal_missing_keytable_is_safe; MESSAGE_TERMINAL OK (build.ps1 -Target MESSAGE_TERMINAL).

### 405. `DEMOLOGIC::Load` dereferences unchecked `new PLAYER` on allocation failure (`DemoLogic`, `0x10001400`)

- Source: `sd1_source/DemoLogic/DEMOLOGIC.cpp:250-257` (`PLAYER *shipLogic = new PLAYER; shipLogic->m_profile.m_nodeHandle = shipId; ... strcpy(shipLogic->m_ship.m_model, record.name);` at `:250-253`).
- Reference: `ref/rea/ida/DemoLogic/asm/10001400.asm` `0x10001883 call ??2@YAPAXI@Z; 0x10001888 add esp,4; 0x1000188b test eax,eax; 0x1000188d jz loc_1000189A`; the NULL branch `0x1000189a xor edx,edx` reaches `0x1000189c mov eax,[ebx+9Ch]; ... 0x100018a9 mov [edx+1BCh],esi` and then `0x100018bc lea esi,[edx+4F8h]`, `0x100018e5 mov [edx+518h],eax` with no separate failure path.
- Effect: under `/GX-` `operator new` returns NULL on OOM; `Load` immediately writes `m_profile.m_nodeHandle`, `m_ship.m_model`, and other fields through the null `shipLogic` pointer (crash).
- Reconstruction status: fixed in develop (2027-01-02): Check `new PLAYER` result before writing profile/ship fields and assigning owner; store null slot and continue safely on OOM; tests: group5_test_demologic.cpp (`demologic_load_allocation_failure_keeps_null_ship_logic`); DemoLogic exit=0.

### 406. `FIRE2::Init` ignores a failed geometry `svecha%d.cff` load and still returns success (`Fire2`, `0x10001180`)

- Source: `sd1_source/Fire2/FIRE2.cpp:81-86` (`m_handle = m_api->LoadResourceByName(VAPI_RESOURCE_TYPE_GEOMETRY, textureName); if (m_handle >= 0) { m_radius = m_service->GetBounds(...); memset(&unk_128, 0, sizeof(unk_128)); }`; the function still returns 1 at `:102`).
- Reference: `ref/rea/ida/Fire2/asm/10001180.asm` `0x10001234 push eax; 0x10001235 push 1; 0x10001237 call dword ptr [edx+18h]` (LoadResourceByName), `0x1000123a cmp eax, ebx; 0x1000123c mov [esi+10h], eax; 0x1000123f jl short loc_10001271` skips `GetBounds` (`0x10001258 call [edx+4Ch]`) and the `unk_128` clear, then continues with the unconditional `fire3.tf`/`fire4.tf` loads and `0x100012ed mov eax, 1` / `0x100012f9 retn 4`. `GEOMETRY::GetFrameCount(-1)` returns -1 (`sd1_source/ENGINE/g04_cache.cpp:24-27`), so `FIRE2::ProcessMessage` skips the group loop and leaves `m_height` at its default `0.07f`.
- Effect: a missing/failed candle geometry leaves `m_handle == -1` and `m_radius`/`unk_128` unset while `Init` reports success; the entity renders through the invalid geometry handle, and `GetFrameCount(-1)` returns -1 so `ProcessMessage` never searches for the `"up"` group. Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): `FIRE2::Init` now returns 0 when the candle geometry `LoadResourceByName` fails instead of continuing and reporting success with `m_handle == -1`; tests: `group7_fire2` / `fire2_init_fails_when_geometry_load_fails`; FIRE2 (SP3) rebuilt clean.

### 407. `FIRE2::ProcessMessage` dereferences an unchecked `GetTrack` result (`Fire2`, `0x10001410`)

- Source: `sd1_source/Fire2/FIRE2.cpp:154-165` (`long frameCount = m_service->GetFrameCount(m_handle);` loop, `GeometryGroup *group = (GeometryGroup *)m_service->GetTrack((dword)&vertexData, (dword)&triangleData, m_handle, i);` at `:160-161`, then `if (strcmp(group->m_name, "up") == 0)` at `:163` with no NULL test on `group`).
- Reference: `ref/rea/ida/Fire2/asm/10001410.asm` `0x100014b4 call dword ptr [edx+54h]` (GetTrack), `0x100014b7 mov edi, offset aUp`, `0x100014bc lea esi, [eax+24h]`, `0x100014c6 repe cmpsb` with no `test eax,eax`; `GetTrack` returns 0 when `index < 0`, `index >= m_cacheLimit` or `subIndex` is outside the LOD (`sd1_source/ENGINE/g04_cache.cpp:31-43`).
- Effect: null dereference of `eax+0x24` when `GetTrack` fails for a frame index reported by `GetFrameCount`; with a valid handle the frame count normally matches the loaded LOD, so the defect is latent/API-error behaviour. Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): `FIRE2::ProcessMessage` now checks the `GetTrack` result for NULL before dereferencing `group->m_name` and continues to the next track; tests: `group7_fire2` / `fire2_process_message_skips_null_track` (frame count 1, null track: message succeeds with ready=1 and height unchanged); FIRE2 (SP3) rebuilt clean.

### 408. `FIREPLACE2::ProcessMessage` dereferences an unchecked `GetLight` result (`FirePlace2`, `0x10001610`)

- Source: `sd1_source/FirePlace2/FIREPLACE2.cpp:275-285`: in the `MSG_ENGINE_SET_DATA (0x0E)` branch, after `m_secondNodeHandle = m_renderer->AddLight(); if (m_secondNodeHandle >= 0)`, `m_node = (RENDER_NODE *)m_renderer->GetLight((dword)m_secondNodeHandle);` at `:279` is followed immediately by `m_node->kind = 2;` and further field writes at `:280-284` with no NULL check. Related to entry #238 (uninitialized `m_node`).
- Reference: `ref/rea/ida/FirePlace2/asm/10001610.asm` `0x100017a9 call dword ptr [edx+0A0h]` (GetLight), `0x100017af mov edx, [esp+34h+var_8]`, `0x100017b3 lea ecx, [eax+0Ch]`, `0x100017b6 mov dword ptr [eax+8], 2` with no `test eax,eax`.
- Effect: null dereference when `GetLight` returns NULL for the handle just allocated by `AddLight`; defensive/latent on normal successful handles. Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): `GetLight` result is checked before writing light node fields in `ProcessMessage(0x0E)`; tests: test_group1_fireplace2.cpp (`fireplace_process_message_tolerates_missing_light`); FirePlace2 build.ps1 OK; group1_fireplace2 4 tests / 19 checks / 0 failures.

### 409. `ENGINE_RENDER_CACHE::AddColor` uses the 565 green shift in the 555 fallback packing (`ENGINE`, `0x40E3B0`)

- Source: `sd1_source/ENGINE/g05_bfont.cpp:137-158` (`ENGINE_RENDER_CACHE::AddColor`, fallback at `:151-158`).
- In the 555 case (`case 0x3E0`, `dwGBitMask == 0x3E0`) the main path packs `(((redValue << 5) | greenValue) << 5) | blueValue`, but when `packedColor == 0` the fallback packs `(((fallbackRedValue << 5) | fallbackGreenValue) << 6) | fallbackBlueValue` with the 565 green shift `<< 6` instead of `<< 5`; the 555 fallback colour is therefore mispacked (green shifted one bit high and blue left in the low 6-bit position).
- Reference: `ref/rea/ida/ENGINE/asm/40E3B0.asm` main packing `0x40e70a`/`0x40e729` (`shl 5`), fallback `0x40e758`/`0x40e76a` (green path `shl 6`); Ghidra decompilation `ref/rea/ghidra/ENGINE/asm/40E3B0.c`; `notes/ENGINE.md:262-265` calls it a quirk.
- Effect: in 16-bit 555 display mode, font pixels whose converted colour is zero (for example pure black/zero-alpha source pixels) receive a wrong 555 value with the green channel shifted into the blue bit range.
- Reconstruction status: fixed in develop (2027-01-02): The 555 fallback colour packing in `ENGINE_RENDER_CACHE::AddColor` now uses the 5-bit green shift (`<< 5`) instead of the 565 `<< 6` shift; tests: `group7_engine` / `engine_add_color_555_fallback_uses_555_green_shift` (black source pixel with fallback 1,1,1 packs as 0x0421); ENGINE (SD1_TC=rtm) rebuilt clean.

### 410. `SPYGLASS::Init` early return leaves `m_viewId`/`m_api` uninitialized and the destructor dereferences them (`SPYGLASS`, `0x100011E0` / `0x10001180`)

- Source: `sd1_source/SPYGLASS/SPYGLASS.cpp:9-27`, inline destructor `sd1_source/SPYGLASS/SPYGLASS.h:19-24`.
- `Init` writes `m_api = api` and returns 0 for `api == NULL` (leaving `m_api == NULL`); it returns 0 for a NULL `GetService(...)` result before writing `m_viewId = -1` (`:25`), so `m_viewId` stays uninitialized. The engine deletes the entity when `Init` fails (`sd1_source/ENGINE/g09_layer.cpp:636-639`), and the destructor calls `m_api->SetWatcher(0, m_id, 0)` without checking `m_api` and reads `m_viewId` (only `>= 0` is tested); the service teardown also reads uninitialized state at `+0x160`.
- Reference: `ref/rea/ida/SPYGLASS/asm/100011E0.asm` `0x100011f1 test ecx,ecx` / store `m_api` at `[esi+158h]` / early `retn 4` at `0x100011ff`; NULL service `0x1000121f test eax,eax`, store `[esi+15Ch]`, early return `0x10001231`; `m_viewId = -1` is written only at `0x10001272`/`0x10001278`. Destructor `ref/rea/ida/SPYGLASS/asm/10001180.asm` `0x10001185`/`0x10001191` dereference `m_api`, and `0x1000119f` reads `[esi+160h]` without an initialization check.
- Effect: destroying a SPYGLASS entity after a failed `Init` dereferences a NULL `m_api` or acts on an arbitrary `m_viewId`.
- Reconstruction status: fixed in develop (2027-01-02): Added `SPYGLASS` constructor initializing `m_api`/`m_service` to null and `m_viewId` to -1 (plus other fields), set `m_viewId = -1` at the start of `Init`, and guarded the inline destructor with `if (m_api && m_service)` before calling `SetWatcher`/`RemoveCamera`; tests: `group7_spyglass` / `spyglass_constructor_initializes_state_and_failed_init_destroys_safely` and `spyglass_failed_service_lookup_leaves_invalid_view_and_destroys_safely`; SPYGLASS (SP3) rebuilt clean.

### 411. `SaveSurfaceAsTga` tests the `QueryDisplayMode` address instead of calling `IsScreenFlipped` and leaks the `FILE*` when `LockSprite` fails (`MENU`, `0x10012320`)

- Source: `sd1_source/MENU/ui_helpers.cpp:320-372` (`SaveSurfaceAsTga`; `if (QueryDisplayMode == 0)` at `:338`, early `return` after failed `LockSprite` at `:327-328`).
- `QueryDisplayMode` is compared with 0 instead of being called, so the non-NULL function address always selects the 565-to-555 conversion and the `memcpy` branch is dead. After `fopen` and writing the TGA header, a NULL `LockSprite` result returns without `fclose(stream)` or `UnlockSprite`, leaking the handle and leaving a truncated TGA. This is the MENU counterpart of the ENGINE defect recorded in #68.
- Reference: `ref/rea/ida/MENU/asm/10012320.asm` `0x100123f1 mov ecx, offset sub_10012490`; `0x100123f6 test ecx,ecx`; `0x100123fb jnz 0x10012414`; dead `memcpy` branch `0x100123fd..0x10012412`; conversion loop `0x10012414..`. `ref/rea/ida/MENU/asm/10012490.asm` is the 5-byte thunk `mov eax,[ecx]; jmp dword ptr [eax+38h]` (`IsScreenFlipped`) and its only xref is the `mov ecx, offset sub_10012490` in `10012320.asm`, so it is never called. `10012320.asm` `0x100123a1 call LockSprite`, `0x100123a6 test esi,esi`, `0x100123a8 jz loc_10012487`; the epilogue at `0x10012487` contains no `fclose`.
- Effect: screenshots taken on a 555-mode display have their pixels repacked as 565-to-555; a `LockSprite` failure leaks the open file and leaves a partial TGA.
- Reconstruction status: fixed in develop (2027-01-02): `SaveSurfaceAsTga` calls `QueryDisplayMode(g_helperApi2d)` and closes `stream` when `LockSprite` fails; behavior covered by `test/behavior/test_menu_tga.cpp`.

### 412. `STATUS::Init` calls `api->GetLog()` before the NULL check on `api` (`STATUS`, `0x10004500`)

- Source: `sd1_source/STATUS/s_status.cpp:47` (`g_log = (LOG *)api->GetLog();`) and `:52` (`if (!api) return 0;`).
- The virtual `GetLog()` call dereferences `api` before the guard that tests it for NULL, so `Init(NULL)` crashes inside the first call instead of returning 0.
- Reference: `ref/rea/ida/STATUS/asm/10004500.asm` `0x10004526 mov ecx,esi`; `0x10004528 mov eax,[esi]`; `0x1000452d call dword ptr [eax+30h]` executed before `0x10004540 test esi,esi`.
- Effect: NULL API access violation during `Init`; same defect class as #322/#366/#379. Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): `STATUS::Init` now checks the `api` pointer and returns 0 before calling `api->GetLog()`/`DeleteFileA`, removing the NULL virtual call; tests: `group7_status` / `status_init_null_api_returns_failure`; STATUS (SP3) rebuilt clean.

### 413. `STATUS` `IDF::Open`/`LoadIndex` leak the file handle and offsets and copy the filename without bound (`STATUS`, `0x100011A0` / `0x100012D0`)

- Source: `sd1_source/STATUS/a_idf.cpp:25-47` (`IDF::Open`: `goto fail` at `:31`/`:36` and `if (!LoadIndex()) return 0;` at `:37-38` return without `CloseHandle(m_hFile)`; `strcpy(m_filename, filename)` at `:40`), `:50-70` (`IDF::LoadIndex`: failed `m_keys` allocation at `:61-62` leaves `m_offsets` allocated).
- A failed `CreateFileA` stores `INVALID_HANDLE_VALUE` (-1) in `m_hFile` and the later `if (m_hFile)` checks in `Close`/`~IDF` treat `-1` as open and call `CloseHandle(-1)`.
- Reference: `ref/rea/ida/STATUS/asm/100011A0.asm` early returns 0 at `0x10001206` (after `ReadFile` failure) and `0x10001216` (after `LoadIndex` failure) without `CloseHandle`; inline filename copy `0x10001231..0x10001240` (`rep movsd`/`rep movsb`) has no `MAX_PATH` clamp. `ref/rea/ida/STATUS/asm/100012D0.asm` returns 0 at `0x10001313` and `0x1000132e` without freeing the previously allocated array.
- Effect: handle/memory leaks on malformed or unreadable IDF files; `CloseHandle(-1)` after an open failure; a path longer than `MAX_PATH` overflows `m_filename`.
- Reconstruction status: fixed in develop (2027-01-02): `STATUS` `IDF::Open` now normalizes `INVALID_HANDLE_VALUE` to 0, closes the file handle and clears offsets/keys on ReadFile/LoadIndex failure, bounds the filename copy to `MAX_PATH` with NUL termination, and `LoadIndex` frees `m_offsets` if key allocation fails; tests: `group7_status` / `status_idf_open_failure_releases_handle_and_arrays` (huge record-count allocation failure and missing file both clean up; filename bounded copy verified by source/build); STATUS (SP3) rebuilt clean.

### 414. `ISLAND` `IDF::Open`/`LoadIndex` leak the handle and offsets and copy the filename without bound (`ISLAND`, `0x10002A20` / `0x10002B50`)

- Source: `sd1_source/ISLAND/d_idf.cpp:34-57` (`IDF::Open`; `goto fail` at `:40`/`:45` and `if (!LoadIndex()) return 0;` at `:46-47` without `CloseHandle`; `strcpy(m_filename, filename)` at `:49`), `:74-99` (`IDF::LoadIndex`; failed `m_keys` allocation at `:85-86` leaves `m_offsets` allocated).
- Reference: `ref/rea/ida/ISLAND/asm/10002A20.asm` returns 0 at `0x10002a82` (`ReadFile` failure) and `0x10002a94` (`LoadIndex` failure) with no `CloseHandle`; `0x10002a99..0x10002ac0` performs an unbounded inline `strcpy` into `m_filename`. `ref/rea/ida/ISLAND/asm/10002B50.asm` returns 0 at `0x10002bad` when the `m_keys` allocation fails while the `m_offsets` block allocated at `0x10002b80` is not freed.
- Effect: handle/allocation leaks on failure paths, `CloseHandle(-1)` after a failed open, and overflow of `m_filename` for overlong paths.
- Reconstruction status: fixed in develop (2027-01-02): Clean up handle/allocations on IDF Open/LoadIndex failures, bound filename copy, validate header/records, reject negative records, update m_currentRecord on cache hits; tests: group4_test_island.cpp island_idf_open_failure_cache_and_negative_records; ISLAND OK (build.ps1 -Target ISLAND).

### 415. `COORDINATOR` constructor/`Init` leave `m_api`/`m_service` NULL or garbage and the destructor dereferences them (`coordinator`, `0x10001080` / `0x10001180`)

- Source: `sd1_source/COMMON_H/coordinator.h:26-30` (inline destructor calls `m_service->RemoveLight(m_nodeHandle)` and `m_api->SetWatcher(0, m_id, 0)` without checks), `sd1_source/coordinator/coordinator.cpp:38-57` (constructor does not initialize `m_api`/`m_service`), `:59-68` (`Init` assigns `m_api = (VAPI *)api` before `if (!api) return 0;`; a failed `GetService(...,2)` returns 0 with `m_service == 0`, and `api == NULL` leaves `m_service` as garbage).
- The engine deletes the entity when `Init` fails (`sd1_source/ENGINE/g09_layer.cpp:621,636-638`), invoking the destructor; `RemoveLight` through a NULL/garbage `m_service` and `SetWatcher` through a NULL `m_api` are immediate invalid dereferences.
- Reference: `ref/rea/ghidra/coordinator/asm/10001080.asm` (destructor) `0x10001083 mov ecx,[esi+8Ch]`, `0x10001096 mov eax,[ecx]`, `0x10001098 call dword ptr [eax+9Ch]` without `test ecx,ecx`, then `0x1000109e mov ecx,[esi+88h]` and the `[eax+0F8h]` call. `ref/rea/ida/coordinator/asm/10001000.asm` constructor code (`0x100010e0..0x10001171`) stores neither `+0x88` nor `+0x8C`. `ref/rea/ida/coordinator/asm/10001180.asm` (`Init`) stores `[esi+88h]` at `0x10001189` before the NULL test, stores `[esi+8Ch]` at `0x100011b1`, and returns 0 at `0x100011bb` when the service is NULL.
- Effect: destruction of a coordinator whose `Init` failed dereferences NULL or uninitialized `m_service`/`m_api` (crash/corruption).
- Reconstruction status: fixed in develop (2027-01-02): constructor initializes `m_api`/`m_service`/`m_texbuf`; destructor checks service/node handle and API before calls; tests: group9_coordinator (`group9_coordinator_destructor_survives_failed_init`, `group9_coordinator_destructor_releases_light`); coordinator OK.

### 416. `MAP` `IDF` leaks handles/offsets, closes `-1`, accepts negative record indices and skips `m_currentRecord` on cache hits (`MAP`, `0x10001190` / `0x10001120` / `0x100012C0` / `0x10001260` / `0x10001390`)

- Source: `sd1_source/MAP/8_idf_world.cpp:20-33` (`~IDF`), `:35-58` (`IDF::Open`), `:60-84` (`IDF::LoadIndex`), `:86-125` (`IDF::LoadRecord`); `sd1_source/MAP/10_cmainmap1.cpp:7-20` (`IDF::Close`).
- `Open` stores the `CreateFileA` result in `m_hFile` and returns 0 on `INVALID_HANDLE_VALUE` leaving `-1`; `ReadFile` failure (`:45-46`) and `LoadIndex` failure (`:47-48`) return 0 without `CloseHandle`; repeated `Open` overwrites an existing handle. `LoadIndex` frees the old arrays and returns 0 on the second `malloc` failure (`:69-71`) leaving `m_offsets` allocated. `LoadRecord` checks only `recordIndex >= m_recordCount` (`:90`), so negative indices reach `m_offsets[recordIndex]` (`:106`); the cache branch (`:96-104`) does not update `m_currentRecord`. `~IDF`/`Close` call `CloseHandle(m_hFile)` for any nonzero value, including `-1`.
- Reference: `ref/rea/ida/MAP/asm/10001190.asm` early returns at `0x100011bc`, `0x100011f2` and `0x10001204` without `CloseHandle`; `100012C0.asm` early returns at `0x10001302`/`0x1000131d` without releasing allocated arrays; `10001390.asm` checks only `0x100013af..0x100013bd cmp esi,[ebx+8]; jl`, the cache-hit path at `0x10001433` never writes `[ebx+221A4h]` (`m_currentRecord`); `10001120.asm`/`10001260.asm` call `CloseHandle` without comparing the handle to `-1`.
- Effect: handle/memory leaks and `CloseHandle(-1)` on failure paths; negative record index reads before the offset table; a cache-hit `LoadRecord` leaves `m_currentRecord` stale.
- Reconstruction status: fixed in develop (2027-01-02): MAP `IDF` closes an existing handle before reopening, closes on read/index failures, resets `m_hFile` to 0 (no `CloseHandle(-1)`), releases offsets on keys allocation failure, rejects negative record indices, and updates `m_currentRecord` on cache hits; filename copy bounded under #527; tests: test/behavior/group8_map_test.cpp (`group8_map_idf_guards_and_cache_current_record`); MAP built OK.


### 417. `MAP` `FONT` dereferences `m_api` before its guard, fails to initialize fields, and writes past `glyphs[FONT_GLYPH_COUNT]` (`MAP`, `0x1000FC50` / `0x1000FD40` / `0x1000FDC0`)

- Source: `sd1_source/MAP/4_font.cpp:21-43` (`FONT::FONT`; `m_api2d = m_api->GetService(...)` at `:25` before `if (m_api && m_api2d)` at `:26`; error branch `:39-42`), `:45-53` (`FONT::~FONT`), `:55-110` (`FONT::GetFont`, loop `:98-105`); `sd1_source/COMMON_H/font.h:9` (`FONT_GLYPH_COUNT` = 251), `:11` (`FONT_CAPACITY` = 196), `:38,48-51,91`.
- The constructor dereferences `m_api` before testing it and leaves `m_path`/`m_surface`/`m_hdc`/`m_tail.m_fontCount`/`m_scale`/`m_hasAvg` uninitialized when `GetService` returns NULL; the destructor then reads the garbage font count, calls `m_api2d->ReleaseSpriteDC(...)` through NULL and deletes a garbage `m_path`. `GetFont` iterates `ch < 256` and writes `m_fonts[index].glyphs[ch].cx` although `glyphs` holds 251 entries, writing slots 251..255 into the following `FONT_ENTRY` wrap area (and into `FONT_TAIL` for the last font); `m_tail.m_fontCount`/`m_fonts[index]` are used without capping at `FONT_CAPACITY`.
- Reference: `ref/rea/ida/MAP/asm/1000FC50.asm` `0x1000fc73 mov edi,[ecx]` before `0x1000fc8d cmp ecx,ebx`; the error branch `0x1000fd20..0x1000fd33` stores none of the missing fields; `1000FD40.asm` reads `[esi+9FD68h]` (`m_tail.m_fontCount`), calls `[edx+30h]` (`ReleaseSpriteDC`) and `delete` without NULL tests; `1000FDC0.asm` (`GetFont`) loops with `cmp eax,100h` and writes with `0xD0C` stride, and indexes `m_fonts` without a `196` compare.
- Effect: NULL dereference/garbage free after a failed construction; out-of-bounds writes past the declared glyph array (last font writes into `FONT_TAIL`) and past `m_fonts[195]`.
- Reconstruction status: fixed in develop (2027-01-02): MAP/COMMON_H `FONT` uses layout-safe spill accessors (`FONT_SPILL_GLYPH_COUNT 5`, `FONT_CHAR_COUNT`; `FONT_ENTRY`/`FONT_TAIL` Get/SetSpillGlyphWidth; `FONT::GetGlyphWidth`/`SetGlyphWidth`) so `GetFont` stores all 256 glyph metrics including 251..255 in the existing spill slots without layout/ABI change; `MeasureFont` reads via `GetGlyphWidth`; constructor initializes `m_surface=-1`, `m_hdc=0`, `unk_18`/`unk_1C`/`unk_20=0` before guards, `GetFont` rejects `!m_api || !m_hdc`, and `BlendSurfaces`/`ClipBlit` check `m_api2d`; tests: group9_map_test.cpp (`group9_map_font_ctor_destructor_and_glyph_bounds` with spill sentinels, widths 251..255, `MeasureFont` for `0xFB..0xFF`, constructor fields and safe calls); MAP built OK.


### 418. `MAP` `LoadIslands`/`LoadAnchors` and `WORLD_DATA::Load*` fill fixed arrays without capacity checks (`MAP`, `0x100033B0` / `0x100037E0` / `0x1000BBD0`..`0x1000CF40`)

- Source: `sd1_source/MAP/10_cmainmap1.cpp:365-435` (`CMainMap::LoadIslands`; writes `m_islands[position]` and `m_visibleIslands[m_visibleIslandCount]` at `:412-414`; `strcpy` from `FindField("class"/"town")` at `:396-397` without NULL checks), `:449-466` (`CMainMap::LoadAnchors`; `sscanf(..., "%d", &m_anchorCount)` at `:455`, loop at `:456-464`); `sd1_source/MAP/8b_worlddata.cpp:33-245` (`WORLD_DATA::LoadShips` at `:33`, `LoadCannons` `:81`, `LoadNations` `:109`, `LoadOfficers` `:131`, `LoadItems` `:160`, `LoadSkills` `:188`, `LoadIslands` `:215`). Capacities: `sd1_source/MAP/MAP.h:53,55,239-240,248` (`MAP_ISLAND_CAPACITY` 64, `MAP_ANCHOR_CAPACITY` 10) and `sd1_source/COMMON_H/world_data.h:7-14,46-63`.
- None of the loops compares `position`/`m_visibleIslandCount`/`m_anchorCount` or the `WORLD_*` counters against their array extents, and `FindField`/`sscanf` inputs are not NULL-checked; `LoadOfficers` clears the record before `FindField`.
- Reference: `ref/rea/ida/MAP/asm/100033B0.asm` (`LoadIslands`) has only the loop checks `0x100033f4 cmp eax,edi` and `0x100035e6 cmp esi,[edi]`, with no compare against 64 or a visible-island cap; `100037E0.asm` (`LoadAnchors`) calls `_sscanf` at `0x1000386d` for `m_anchorCount` and uses only `0x1000387b cmp esi,[edi+321E8h]`, with no compare against 10. `WORLD_DATA::LoadShips` (`0x1000BBD0`), `LoadCannons` (`0x1000C330`), `LoadNations` (`0x1000C690`), `LoadOfficers` (`0x1000C810`), `LoadItems` (`0x1000CB90`), `LoadSkills` (`0x1000CD00`) and `LoadIslands` (`0x1000CF40`) match `ref` at 100% and loop without capacity compares.
- Effect: modified or oversized island/anchor INI or IDF data overwrites adjacent `CMainMap`/`WORLD_DATA` fields; stock data fits within the limits (latent). Extends the IDF/loader family in #313 to MAP.
- Reconstruction status: fixed in develop (2027-01-02): `LoadIslands` caps `position` and `m_visibleIslandCount` to `MAP_ISLAND_CAPACITY` and checks optional fields before `strcpy`/`sscanf`, closes IDF; `LoadAnchors` clamps `m_anchorCount` to `MAP_ANCHOR_CAPACITY`; MAP `WORLD_DATA` loaders bounded; tests: group9_map (`group9_map_load_anchors_is_bounded`, `group9_map_world_loaders_are_bounded`); MAP OK.

### 419. `RansackEntity::Init` dereferences an unchecked `GetGameConfig()` and the destructor uses `g_api` after `Init(NULL)` (`RANSACK`, `0x10002410` / `0x10002340`)

- Source: `sd1_source/RANSACK/i_entity.cpp:47-52,91,102` (`Init` stores `g_api = (VAPI *)api` and returns 0 for NULL `api`; `g_gameInfo = (ENGINE_CONFIG *)g_api->GetGameConfig();` at `:91`; `new RansackPath(..., g_gameInfo->language)` at `:102` with no NULL check), destructor `:29-45` (`g_api->RemoveCamera(m_viewId)` at `:44`).
- After `Init(NULL)` or any failed `Init`, `g_api` is NULL or valid but the engine deletes the entity (`sd1_source/ENGINE/g09_layer.cpp:636-639`), so the destructor calls `RemoveCamera` through NULL `g_api`; `GetGameConfig()` returning NULL is immediately dereferenced when reading `language`.
- Reference: `ref/rea/ida/RANSACK/asm/10002410.asm` `0x1000241e..0x10002427` stores NULL `g_api` on `Init(NULL)` and `0x1000242f..0x1000243b` returns 0; `0x100025c4`/`0x100025d1`/`0x10002616..0x10002620` show the unchecked config/language uses; destructor `ref/rea/ida/RANSACK/asm/10002340.asm` `0x100023eb..0x100023fa` calls `g_api->RemoveCamera` without a test.
- Effect: access violation in `Init` on a missing game config and in the destructor after a failed `Init`.
- Reconstruction status: fixed in develop (2027-01-02): `RansackEntity::Init` now checks `GetGameConfig()` for NULL before dereferencing `language`, and the destructor only calls `RemoveCamera` when `g_api` is non-null and `m_viewId` is initialized (not `(dword)-1`); tests: `group7_ransack` / `ransack_entity_lifetime_and_null_config_are_safe` (`Init(NULL)` returns 0 and deletion is safe; fake VAPI with null `GetGameConfig` returns 0 and deletion is safe); RANSACK (SD1_TC=rtm) rebuilt clean.

### 420. `RANSACK`/`tacticlogic`/`TARGET` `IDF` copies leak handles/offsets and close `INVALID_HANDLE_VALUE` (`RANSACK` `0x10001140`/`0x10001210`/`0x10001270`, `tacticlogic` `0x100014E0`/`0x100015B0`/`0x10001610`, `TARGET` `0x100018C0`/`0x10001990`/`0x100019F0`)

- `RANSACK`: source `sd1_source/RANSACK/a_idf.cpp:31-54` (`Open`), `:56-68` (`Close`), `:71-93` (`LoadIndex`); reference `ref/rea/ida/RANSACK/asm/10001140.asm`/`10001210.asm`/`10001270.asm`.
- `tacticlogic`: source `sd1_source/tacticlogic/idf.cpp:37-55` (`Open`), `:57-69` (`Close`), `:77-100` (`LoadIndex`); reference `ref/rea/ida/tacticlogic/asm/100014E0.asm` (`0x10001501 cmp eax,-1; mov [ebx+221A0h],eax; jnz`; `0x10001538 ReadFile; test eax,eax; jnz`; `0x10001542 pop edi; xor eax,eax; retn 4` without `CloseHandle`), `100015B0.asm` and `10001610.asm` (`0x10001640 malloc -> mov [esi+222B0h],eax; test; jz retn`; `0x1000165b malloc -> mov [esi+222B4h],eax; test; jz retn` without freeing `m_offsets`).
- `TARGET`: source `sd1_source/TARGET/c_idf.cpp:34-52` (`Open`), `:54-66` (`Close`), `:74-98` (`LoadIndex`); reference `ref/rea/ida/TARGET/asm/100018C0.asm`/`10001990.asm`/`100019F0.asm`.
- In all three copies `Open` returns 0 on a `ReadFile` or `LoadIndex` failure without closing `m_hFile` or releasing allocated arrays, and repeated `Open` overwrites an existing handle; a failed `CreateFileA` leaves `m_hFile == INVALID_HANDLE_VALUE` (-1) that `Close`/`~IDF` treat as open (`CloseHandle(-1)`). A failed `m_keys` allocation leaves `m_offsets` allocated.
- Effect: handle/memory leaks on malformed IDF files and `CloseHandle(-1)` on an unopened IDF; same family as #81/#170/#222/#373. Preserved to match `ref/`.
- Reconstruction status: fixed in develop (2027-01-02): all three IDF copies close prior files/resources on repeated Open, normalize invalid handles, close/free on ReadFile/LoadIndex failure, bound filename copy, free partial index allocations, reject negative records and update `m_currentRecord` on cache hits; tests: group9_idf_ransack, group9_idf_tacticlogic, group9_idf_target (`group9_idf_failure_cache_and_reopen_cleanup`); RANSACK (RTM), tacticlogic, TARGET OK.

### 421. `tacticlogic::LoadShips` calls `SetTables` through a NULL `new PLAYER` and `LoadNames` copies records without a capacity cap (`tacticlogic`, `0x10002D70` / `0x10002C30`)

- Source: `sd1_source/tacticlogic/tacticlogic.cpp:468-470` and `:513-515` (`*shipSlot = new PLAYER; (*shipSlot)->SetTables((void *)g_goods, (void *)g_items); if (!*shipSlot) return 0;`); `:401-442` (`LoadNames`; `count = m_idf.m_recordCount` at `:413`/`:430`; `strcpy(g_goods[i], name)` at `:421` and `strcpy(g_items[j], name)` at `:439`).
- Under `/GX-`, a failed `operator new` returns NULL; `SetTables` is still invoked with `this == NULL` (writing `m_goodsNames`/`m_itemNames`) before the NULL check. `g_goods`/`g_items` are `[PLAYER_GOODS_CAPACITY][...]` (`tacticlogic.h:118-119`, capacity 128 in `COMMON_H/player_types.h:15`) and are indexed by the IDF `recordCount` with no `< 128` check.
- Reference: `ref/rea/ida/tacticlogic/asm/10002D70.asm` `0x10002dca call ??2`; `0x10002dd2 test eax,eax`; `0x10002dd4 jz 0x10002ddf` (`xor eax,eax`); `0x10002df0 call sub_10001AD0` (`SetTables`) with `ecx = eax = 0`; only then `0x10002df5 mov eax,[ebp+0]; 0x10002df8 test eax,eax; 0x10002dfa jz 0x10003131`; the second loop repeats at `0x10002f8f..0x10002fc3`. `ref/rea/ida/tacticlogic/asm/10002C30.asm` loads `recordCount` at `0x10002c6d mov edi,[ebp+98h]` and fills `g_goods`/`g_items` through `0x10002c..d1` without a 128 compare.
- Effect: NULL-`this` writes on OOM and out-of-bounds global writes for an oversized goods/items IDF.
- Reconstruction status: fixed in develop (2027-01-02): Check `new PLAYER` for null before SetTables in both LoadShips loops; cap LoadNames goods/items record count to PLAYER_GOODS_CAPACITY and bounded-copy names; tests: group5_test_tacticlogic.cpp (`tacticlogic_load_names_caps_capacity`, `tacticlogic_load_ships_links_leader_and_resets_counts` OOM branch); tacticlogic exit=0.

### 422. `RANSACK` `WORLD_DATA::Load*` loops fill fixed arrays without capacity checks (`RANSACK`, `0x10004D30` / `0x10005490` / `0x100057F0` / `0x10005970` / `0x10005CF0` / `0x10005EC0` / `0x10006100`)

- Source: `sd1_source/RANSACK/b_data.cpp:44-95` (`LoadShips`), `:91-117` (`LoadCannons`), `:119-139` (`LoadNations`), `:141-167` (`LoadOfficers`), `:169-195` (`LoadItems`), `:197-221` (`LoadSkills`), `:223-253` (`LoadIslands`); capacities in `sd1_source/COMMON_H/world_data.h:7-14,46-63`.
- All seven loaders index `m_ships`/`m_cannons`/`m_nations`/`m_officers`/`m_items`/`m_skills`/`m_islands` by a counter without comparing against `WORLD_*_CAPACITY`; `LoadOfficers` also `memset`s each record before `FindField`.
- Reference: `ref/rea/ida/RANSACK/asm/10004D30.asm` (`0x10004d69..0x10004da1` takes `m_shipCount` and computes `&m_ships[count]` with no compare against 64); `10005490.asm`, `100057F0.asm`, `10005970.asm`, `10005CF0.asm`, `10005EC0.asm` and `10006100.asm` match `ref` at 100% and have the same unbounded loops.
- Effect: oversized IDF data overwrites adjacent `RANSACK` world-data fields; stock data fits (latent). Extends #313 to RANSACK.
- Reconstruction status: fixed in develop (2027-01-02): all seven RANSACK `WORLD_DATA` Load* loops are bounded by the `WORLD_*_CAPACITY` constants, zero records before parsing, and close the IDF and return the count when a capacity is reached; tests: `group9_ransack_world_loaders_preserve_fraction_and_bounds` (`test/behavior/group9_ransack_data_test.cpp`) covers `LoadCannons` `firerange == 12.5f` with `params`/`unk_54` zeroing, `LoadNations` filename clearing, `LoadIslands` `map_cell` 10/20/30, and capacity bounds for all seven loaders; the shared loader pattern is also covered by group9_navigator/fantoms/skiptime/map/cannon; see #313/#345; RANSACK (RTM) rebuilt OK.

### 423. `TARGET::Realize` and `TARGET::UpdateGeometry` dereference unchecked `GetEntity`/`GetCamera` results (`TARGET`, `0x10004530` / `0x10004030`)

- Source: `sd1_source/TARGET/g_ui.cpp:228-229` (`GAME_ENTITY *hitEntity = ...GetEntity(hitId); TARGET_SYSTEMDATA *systemData = (TARGET_SYSTEMDATA *)hitEntity->m_owner;`); `sd1_source/TARGET/f_target.cpp:224-226` (`view = (ENGINE_CAMERA_RECORD *)m_api->GetCamera(0); top = (float)view->m_rect.top;`).
- `Realize` reads `m_owner` (`[eax+0x50]`) immediately after `GetEntity`; `UpdateGeometry` reads `m_rect` (`[eax+0x30..0x3C]`) immediately after `GetCamera(0)` before any NULL test.
- Reference: `ref/rea/ida/TARGET/asm/10004530.asm` `0x10004bde call dword ptr [eax+0A0h]` (`GetEntity`), `0x10004be4 mov esi,[eax+50h]` without `test eax,eax`, the later `0x10004be7 test esi,esi` checks only `m_owner`; `ref/rea/ida/TARGET/asm/10004030.asm` `0x10004050 call dword ptr [eax+12Ch]` (`GetCamera`), `0x10004056 fild dword ptr [eax+34h]` without a test (also reads `+0x30`, `+0x38`, `+0x3C`).
- Effect: NULL dereference when the traced entity no longer exists or camera slot 0 is absent; same class as #360.
- Reconstruction status: fixed in develop (2027-01-02): Realize checks GetEntity(hitId) before reading m_owner; UpdateGeometry returns early when GetCamera(0) is null; tests: group3_target (realize_handles_unknown_ship_and_missing_hit_entity); build.ps1 -Target TARGET: OK.

### 424. `TARGET` destructor uses NULL `m_api` and uninitialized `m_path` after a failed `Init` (`TARGET`, `0x10003630` / `0x10003850` / `0x100037F0`)

- Source: `sd1_source/TARGET/h_misc.cpp:4-13` (`TARGET::~TARGET`: `m_api->SetWatcher(0, m_id, 0)` at `:9`, `if (m_path) delete m_path;` at `:12`); `sd1_source/TARGET/TARGET.h:149` (`LOCALIZED_PATH *m_path`); `sd1_source/TARGET/f_target.cpp:52-60` (`Init` sets `m_api = api` and returns 0 for NULL `api` or NULL service), `:167` (`m_path = new LOCALIZED_PATH(...)` only later).
- `CreateEntity`/constructor writes only the vptr and `m_font = -1`; `m_path` (`+0x1C70`) is never initialized. A failed `Init` is followed by entity deletion (`sd1_source/ENGINE/g09_layer.cpp:636-639`), so the destructor dereferences NULL `m_api` in `SetWatcher` and deletes a garbage `m_path`.
- Reference: `ref/rea/ida/TARGET/asm/10003630.asm` `0x10003646 call sub_10001000`; `0x1000366c mov dword ptr [esi], off_1000D134`; `0x10003672 mov dword ptr [esi+1F98h], 0FFFFFFFFh` with no store to `+1C70`; `ref/rea/ida/TARGET/asm/10003850.asm` early returns at `0x1000386b` and `0x10003899`; `ref/rea/ida/TARGET/asm/100037F0.asm` destructor `0x10003813`/`0x1000381f`/`0x10003829..0x1000383b` calls `SetWatcher` and `delete m_path` without checks.
- Effect: access violation/garbage delete when destroying a TARGET entity after a failed `Init`.
- Reconstruction status: fixed in develop (2027-01-02): constructor initializes `m_api`/`m_path`/font and fields; destructor guards API and null path before cleanup; regression test covers destruction after failed Init; tests: group9_target (`group9_target_destructor_survives_failed_init`); TARGET OK.

### 425. `Boarding` `IDF` leaks handles/offsets and dangling pointers, closes `-1`, accepts negative indices and skips `m_currentRecord` on cache hits (`Boarding`, `0x10005580` / `0x10005680` / `0x10005790`)

- Source: `sd1_source/Boarding/g_idf.cpp:26-39` (`~IDF`/`Open`), `:52-65` (`IDF::Close`/`LoadIndex` area), `:67-91`, `:103-113` (`LoadRecord`); see `sd1_source/COMMON_H/idf_reader.h:49` for `m_filename[MAX_PATH]`.
- `Open` returns 0 on `ReadFile`/`LoadIndex` failures without `CloseHandle`; `LoadIndex` frees `m_keys`/`m_offsets` without clearing those pointers and returns 0 on a failed allocation, leaving dangling or allocated-but-unreleased pointers; `Close` calls `CloseHandle` on `-1`; `LoadRecord` accepts a negative `recordIndex` and its cache-hit branch returns before updating `m_currentRecord`.
- Reference: `ref/rea/ida/Boarding/asm/10005580.asm` early returns at `0x100055c0`/`0x100055d0` without `CloseHandle`; `10005680.asm` `0x1000568e`/`0x100056a1`/`0x100056b8`/`0x100056c3`/`0x100056d3`/`0x100056de` frees old pointers without clearing and returns 0 on allocation failure; `10005790.asm` cache-hit path `0x10005833..0x10005877` versus the disk-path store at `0x100058be` shows `m_currentRecord` is not written on a cache hit.
- Effect: handle/memory leaks, double-free of stale pointers, `CloseHandle(-1)`, negative-index reads before `m_offsets`, and stale `m_currentRecord`.
- Reconstruction status: fixed in develop (2027-01-02): Boarding IDF Open closes on failure and resets invalid handle; Close guards invalid handle; LoadIndex clears/frees pointers and cleans up on allocation failure; LoadRecord rejects negative indices and updates m_currentRecord on cache hits; NextField rejects negative records; filename copy bounded; tests: test/behavior/group2_test_boarding.cpp (boarding_idf_bounds_and_cache); Boarding OK.

### 426. `SQUAD_CONTROL` dereferences `m_playerShip` before its NULL checks (`SQUAD_CONTROL`, `0x10004570` / `0x100053D0` / `0x10003ED0`)

- Source: `sd1_source/SQUAD_CONTROL/e_entity.cpp:332-336` (`ProcessMessage` case 19), `:687-688` (`Realize`), `:43-44` (`Init` does not check `MSG_CORE_GET_PLAYER`).
- `m_playerShip` is dereferenced before the null test in the case-19 message handler and in `Realize`, and `Init` accepts a NULL result from `MSG_CORE_GET_PLAYER` without failing.
- Reference: `ref/rea/ida/SQUAD_CONTROL/asm/10004570.asm` `0x10004645`/`0x10004657`/`0x10004665`; `100053D0.asm` `0x100054b3`/`0x100054bc`; `10003ED0.asm` `0x10003fc7`/`0x10003fd0`.
- Effect: NULL dereference when no player ship is available.
- Reconstruction status: fixed in develop (2027-01-02): Reject NULL m_playerShip in Init and move/guard player dereferences in ProcessMessage, Boarding command, and Realize state flags; tests: group4_test_squad.cpp squad_init_rejects_missing_player_and_rolls_back_on_config_failure and squad_realize_handles_missing_player; SQUAD_CONTROL OK (build.ps1 -Target SQUAD_CONTROL).

### 427. `SQUAD_CONTROL` destructors read uninitialized `m_font`/`m_api` of 256 `SQC_SHIP_DATA` and `SQC_SHIP_INFO`/`SQC_COMMAND` records (`SQUAD_CONTROL`, `0x10003E70` / `0x10002AB0` / `0x100021D0` / `0x10001410`)

- Source: `sd1_source/SQUAD_CONTROL/f_shipdata.cpp:6-16,18-47` (`SQC_SHIP_DATA` constructor/destructor over 256 entries), `sd1_source/SQUAD_CONTROL/d_shipinfo.cpp:6-10`, `sd1_source/SQUAD_CONTROL/e_action.cpp:77-81`.
- The destructors walk 256 fixed records and release `m_font`/`m_api` even when the records were never initialized.
- Reference: `ref/rea/ida/SQUAD_CONTROL/asm/10003E70.asm` loop of 256 (`0x10003e91..0x10003eea`); `10002AB0.asm` `0x10002ab0`/`0x10002ab8`/`0x10002aba`; `100021D0.asm`; `10001410.asm`.
- Effect: random `ReleaseFont`/API calls or crash when destroying partially initialized UI data.
- Reconstruction status: fixed in develop (2027-01-02): Initialize m_api/m_font with INVALID_FONT in SQC_SHIP_DATA/SQC_SHIP_INFO/SQC_COMMAND constructors and guard destructor ReleaseFontPage calls; tests: group4_test_squad.cpp squad_ui_destructors_are_safe_without_init; SQUAD_CONTROL OK (build.ps1 -Target SQUAD_CONTROL).

### 428. `SQUAD_CONTROL::Init` returns 0 after creating the marker and subscriptions without rolling them back (`SQUAD_CONTROL`, `0x10003ED0`)

- Source: `sd1_source/SQUAD_CONTROL/e_entity.cpp:51-55,121-128`: after registering four `SetEvent` calls, a `SetWatcher` and `CreateEntityDefault("marker")`, a failed `GetGameConfig` or `new LOCALIZED_PATH` returns 0 without undoing those registrations/creation.
- Reference: `ref/rea/ida/SQUAD_CONTROL/asm/10003ED0.asm` `0x1000400f..0x10004059` (`SetEvent`), `0x1000405f..0x1000406d` (`SetWatcher`), `0x1000438d..0x100043a6` (`CreateEntityDefault`), `0x100043b4..0x100043c1` and failure return `0x10004552` with no matching cleanup.
- Effect: leaked marker entity and stale event/watcher registrations after a failed initialization.
- Reconstruction status: fixed in develop (2027-01-02): Roll back marker entity deletion, SetEvent registrations, and SetWatcher when Init fails after creating them; tests: group4_test_squad.cpp squad_init_rejects_missing_player_and_rolls_back_on_config_failure; SQUAD_CONTROL OK (build.ps1 -Target SQUAD_CONTROL).

### 429. `SQC_SHIP_DATA::Draw` falls off a non-void function and `SQUAD_CONTROL` `IDF` closes `-1`/skips `m_currentRecord` (`SQUAD_CONTROL`, `0x100030A0` / `0x100038E0`)

- Source: `sd1_source/SQUAD_CONTROL/f_shipdata.cpp:121-174` (`SQC_SHIP_DATA::Draw` has paths reaching the end without a `return`); `sd1_source/SQUAD_CONTROL/h_idf.cpp:21-23,35-38,84-95` (`Close` calls `CloseHandle` on `-1`; `LoadRecord` cache-hit omits `m_currentRecord` update). Extends #222 (which covers only `Open`/`LoadIndex`).
- Reference: `ref/rea/ida/SQUAD_CONTROL/asm/100030A0.asm` `0x100030b8`/`0x100030bd jz 0x1000328D` reaches the epilogue with EAX = 0 (undefined return value in C); `100038E0.asm` `0x10003933..0x100039c7` cache path versus disk-path store of `m_currentRecord` at `0x10003a0e`, and the `CloseHandle` call reaches `-1` without a comparison.
- Effect: undefined return value from `Draw` (callers ignore or use stale EAX) and stale `m_currentRecord`/`CloseHandle(-1)` in the IDF.
- Reconstruction status: fixed in develop (2027-01-02): Add explicit return 0 to SQC_SHIP_DATA::Draw paths and fix IDF Close(-1), cache-hit m_currentRecord, and failure cleanup; tests: group4_test_squad.cpp squad_ship_data_draw_returns_zero_without_ship and squad_idf_open_failure_cache_and_negative_records; SQUAD_CONTROL OK (build.ps1 -Target SQUAD_CONTROL).

### 430. `cam_twn::Init` does not check `GetService(2/3)` and returns success with NULL renderer/sound services (`cam_twn`, `0x10001180`)

- Source: `sd1_source/cam_twn/b_cam_twn.cpp:54-55` (`m_renderService`/`m_soundService` fetched via `GetService`), used at `:248,271,311,340,529-537`; `Init` still returns 1.
- The `GetService` results are stored without tests and the subsequent calls (`m_renderService->...`, `m_soundService->...`) dereference them.
- Reference: `ref/rea/ida/cam_twn/asm/10001180.asm` `0x100011e8`/`0x100011ee` store the service results, `0x10001211` uses them without a `test`, and the function still reaches `0x1000141d mov eax,1`; entries #375-#379 cover other cam_twn defects, not this one.
- Effect: NULL dereference when layer 2/3 services are unavailable.
- Reconstruction status: fixed in develop (2027-01-02): Fail CAM_TWN::Init when renderer or sound service is NULL; tests: group4_test_cam_twn.cpp cam_twn_init_null_api_and_missing_services_are_safe; cam_twn OK (build.ps1 -Target cam_twn).

### 431. `NAVIGATOR` destructor dereferences NULL/uninitialized `m_api`/`m_renderService`/`m_mapTextureId`/`m_font` after a failed `Init` (`NAVIGATOR`, `0x10001A50`)

- Source: `sd1_source/NAVIGATOR/z_misc.cpp:4-10` (base destructor), `sd1_source/NAVIGATOR/d_map.cpp:7-13`, `sd1_source/NAVIGATOR/e_entity.cpp:27-42,195-228,524`.
- The destructor releases the map texture, render service, font and API without NULL/initialization checks; when `Init` failed early, the engine deletes the entity (`sd1_source/ENGINE/g09_layer.cpp:636-639`) and those fields hold NULL/garbage.
- Reference: `ref/rea/ida/NAVIGATOR/asm/10001A50.asm` `0x10001a55`/`0x10001a61`/`0x10001a6f`/`0x10001a79`/`0x10001a85` perform the calls with no guard.
- Effect: access violation/garbage release on destruction after a failed `Init`.
- Reconstruction status: fixed in develop (2027-01-02): added `NAVIGATOR` constructor initializing API/service pointers, initialized `m_map.m_font` to `INVALID_FONT`, destructor guards API/render service/texture/font; tests: group9_navigator (`group9_navigator_destructor_survives_uninitialized_object`); NAVIGATOR (RTM) OK.

### 432. `NAVIGATOR` uses `g_keyTable` and `m_ui.m_currentShip` without NULL checks (`NAVIGATOR`, `0x10001AD0` / `0x10007470`)

- Source: `sd1_source/NAVIGATOR/e_entity.cpp:43,1250-1273`; `sd1_source/CORE/h_lcore.cpp:91-92,106-107`.
- `g_keyTable` (the result of `MSG_CORE_GET_CONTROLS`) and `m_ui.m_currentShip` are dereferenced without testing for NULL.
- Reference: `ref/rea/ida/NAVIGATOR/asm/10001AD0.asm` stores `g_keyTable` (`mov dword_10017AA8,eax`) without a test; `ref/rea/ida/NAVIGATOR/asm/10007470.asm` lines 72-75, 105-107 and 128-133 use `m_currentShip` unchecked. Same defect class as the MAN entry #257.
- Effect: NULL dereference when the controls message returns NULL or no current ship exists.
- Reconstruction status: fixed in develop (2027-01-02): `Init` fails when `MSG_CORE_GET_CONTROLS` returns null; `ProcessMessage` guards `g_keyTable` for key down/up and null `m_currentShip` before the map-mode view-state update; `Execute` guards dispatch before requesting player; tests: group9_navigator (`group9_navigator_process_message_guards_controls_and_ship`); NAVIGATOR (RTM) OK.

### 433. `PLANE` constructor/`Init` leaves `m_command` uninitialized (`PLANE`, `0x10001740` / `0x10001770` / `0x10003150`)

- Source: `sd1_source/PLANE/PLANE.h:103` (`m_command` at `+0x33A8`), `sd1_source/PLANE/c_plane.cpp:28-139,817,848,875,898-901,908`, `sd1_source/PLANE/a_base.cpp:5-12`.
- The constructor/`Init` does not initialize `m_command`; `Execute`/other methods read `[esi+0x33A8]`. Entry #132 covers only cannons/ammo, not `m_command`.
- Reference: `ref/rea/ida/PLANE/asm/10001740.asm` allocates `0x34A4` bytes without zeroing; `10001770.asm` clears only `0xC00` dwords of records/fields; `10003150.asm` reads `[esi+33A8h]`.
- Effect: `m_command` contains allocator garbage until the first write/receive of the command message; undefined command behaviour.
- Reconstruction status: fixed in develop (2027-01-02): Init zeroes m_command and sets m_state = PLANE_COMMAND_STATE_NONE; tests: plane_init_initializes_cannons_and_ammo_when_idf_files_missing; plane_init_parses_reloadtime_and_initializes_defaults; PLANE built OK.

### 434. `SEA::Realize` dereferences the unchecked `GetCamera(viewportId)` result (`sea`, `0x100015C0`)

- Source: `sd1_source/sea/SEA.cpp:534-539`.
- `GetCamera(viewportId)` is dereferenced for `view->m_fov` before any NULL test; the check occurs only much later.
- Reference: `ref/rea/ida/sea/asm/100015C0.asm` `0x100015fd call dword ptr [eax+12Ch]` (`GetCamera`), `0x10001603 fld dword ptr [eax+10h]` with no `test eax,eax`; the later check is at `0x100017ca`.
- Effect: NULL dereference when the viewport camera is absent.
- Reconstruction status: fixed in develop (2027-01-02): `SEA::Realize` returns 0 when `GetCamera(viewportId)` is NULL at both lookups; behavior covered by `test/behavior/test_sea_realize.cpp`.

### 435. `SEA_SECTOR` destructor dereferences `m_api` after `Init(NULL)` or without `Init` (`sea_sector`, `0x10001080` / `0x10001180`)

- Source: `sd1_source/sea_sector/SEA_SECTOR.cpp:14-30,9-12`.
- The destructor dereferences `m_api` (`m_api->SetWatcher`/release calls) although `Init(NULL)` leaves it NULL and the constructor does not initialize it; the engine deletes on failed `Init` (`sd1_source/ENGINE/g09_layer.cpp:636-639`).
- Reference: `ref/rea/ida/sea_sector/asm/10001080.asm` `0x10001086 mov ecx,[esi+84h]`, `0x10001097 mov edi,[ecx]` without a test; `10001180.asm` `0x10001191`/`0x10001193`/`0x10001199` show the same unchecked destructor accesses.
- Effect: NULL/garbage dereference on destruction after a failed initialization.
- Reconstruction status: fixed in develop (2027-01-02): constructor initializes API/service/event/handles fields; destructor returns early when `m_api` is null; tests: group9_seasector (`group9_sea_sector_destructor_survives_uninitialized_and_failed_init`); sea_sector OK.

### 436. `GetFont` writes glyph slots 251..255 past `glyphs[FONT_GLYPH_COUNT]` (`INTRODUCTION`, `INTRODUCTION_NEW`, `0x10005A20` / `0x10005B60`)

- Source: `sd1_source/INTRODUCTION/g_font.cpp:128-138` and `sd1_source/INTRODUCTION_NEW/g_font.cpp:128-135` (`GetFont` loop `for (int ch = 0; ch < 256; ++ch)` writes `m_fonts[index].glyphs[ch].cx`); `sd1_source/COMMON_H/font.h:9` (`FONT_GLYPH_COUNT` = 251), `:38`.
- The loop bound 256 exceeds the declared 251-entry `glyphs` array, so slots 251..255 write into the next `FONT_ENTRY`'s wrap area (and into `FONT_TAIL` for the last font index 195).
- Reference: `ref/rea/ida/INTRODUCTION/asm/10005A20.asm` lines 157-178 (`cmp eax,100h` loop bound, glyph stride write); `ref/rea/ida/INTRODUCTION_NEW/asm/10005B60.asm` lines 157-176 and 181-182 show the same `0x100` bound and overflow write.
- Effect: out-of-bounds member writes during font creation; the last font overwrites `FONT_TAIL` fields such as the tail glyph width.
- Reconstruction status: fixed in develop (2027-01-02): `GetFont` now fills all 256 metrics (0..255) through layout-safe spill accessors in COMMON_H/font.h (`FONT_SPILL_GLYPH_COUNT 5`/`FONT_CHAR_COUNT`; 251..255 stored in `wrap[]` slots of the next entry / `FONT_TAIL`) so CP1251 0xFB..0xFF widths are preserved without layout/ABI change; `MeasureFont` and `CEdit::Layout` read via `GetGlyphWidth`; tests: group9_intro_old/group9_intro_new `group9_intro_font_glyphs_and_capacity_are_bounded` (spill sentinels + `MeasureFont` for 0xFB..0xFF) and `group9_intro_layout_uses_spill_glyph_width`; INTRODUCTION, INTRODUCTION_NEW built OK.


### 437. `IntroDrawText` passes unchecked arguments to `vsprintf` into a 2048-byte stack buffer (`INTRODUCTION`, `INTRODUCTION_NEW`, `0x10005C80` / `0x10005DC0`)

- Source: `sd1_source/INTRODUCTION/i_drawtext.cpp:32,38` and `sd1_source/INTRODUCTION_NEW/i_drawtext.cpp:32,38` (`IntroDrawText` calls `vsprintf(formattedText, fmt, args)` with `char formattedText[2048]` on the stack, no `fmt`/font validation and no length limit).
- Reference: `ref/rea/ida/INTRODUCTION/asm/10005C80.asm` lines 6-20 (`sub esp,884h`; `vsprintf` call) and `ref/rea/ida/INTRODUCTION_NEW/asm/10005DC0.asm` lines 6-20 show the same unbounded `vsprintf`.
- Effect: a formatted string longer than the 2048-byte stack buffer overflows the stack; a NULL `fmt` or font pointer is dereferenced in the same routine.
- Reconstruction status: fixed in develop (2027-01-02): `IntroDrawText` uses bounded `_vsnprintf` into 2048-byte buffer, forces NUL terminator and rejects null font/format; tests: group9_intro_old, group9_intro_new (`group9_intro_drawtext_returns_defined_value` with long formatted input); INTRODUCTION, INTRODUCTION_NEW OK.

### 438. `INTRODUCTION`/`INTRODUCTION_NEW` `g_font` lacks font-index/count caps and indexes `m_fonts[-1]` for `INVALID_FONT` (`INTRODUCTION`, `INTRODUCTION_NEW`, `0x10005A20` / `0x10005B60`)

- Source: `sd1_source/INTRODUCTION/g_font.cpp:95,100-101,105-118,156-186` and `sd1_source/INTRODUCTION_NEW/g_font.cpp:95,100-101,105-122,153-183`; `sd1_source/COMMON_H/font.h` (`FONT_CAPACITY` = 196).
- `fontIndex` is used without comparing against `FONT_CAPACITY`/`m_fontCount`; font-name copies use unbounded `strcpy`/`sscanf` into `char[256]`; `MeasureText`/`MeasureFont` index `m_fonts[fontIndex]` even for `INVALID_FONT` (-1), reading before the array.
- Reference: `ref/rea/ida/INTRODUCTION/asm/10005A20.asm` and `ref/rea/ida/INTRODUCTION_NEW/asm/10005B60.asm` (font lookup, `MeasureText`/`MeasureFont` indexing with no `196`/`0` check and unbounded name copies).
- Effect: out-of-bounds font-table reads/writes on an invalid or oversized font index, and stack/object corruption for long font names.
- Reconstruction status: fixed in develop (2027-01-02): `GetFont` caps index/count at `FONT_CAPACITY`, uses bounded face-name copies/width-limited `sscanf`; `MeasureText`/`MeasureFont` reject negative/out-of-range font IDs and set outputs to 0; tests: group9_intro_old, group9_intro_new (`group9_intro_font_glyphs_and_capacity_are_bounded`); INTRODUCTION, INTRODUCTION_NEW OK.

### 439. `CINEMASUN` leaves `m_count` uninitialized when `weather.ini` is missing or cannot be opened (`CinemaSun`, `0x10001070` / `0x100019F0`)

- Source: `sd1_source/CinemaSun/CINEMASUN.cpp:41-55,270-511` (`Init` does not initialize `m_count` at `+0x7338`; `LoadWeatherIni` sets it only after a successful open at `:510`); `notes/cinemasun.md:147`; later `ProcessMessage` uses `m_count - 1` and indexes `m_presets[index]`.
- Reference: `ref/rea/ida/CinemaSun/asm/10001070.asm` (`Init`) never writes `[ebx+7338h]`; `ref/rea/ida/CinemaSun/asm/100019F0.asm` lines 424-428 (`CreateFileA` failure `jz loc_10002B05`) and the only `mov [ebx+7338h], ebp` at `0x10002af9` confirm that the failure path leaves `m_count` untouched.
- Effect: with a missing/unreadable `RESOURCE\weather.ini`, `m_count` holds garbage/NULL-dependent value and `ProcessMessage`/`Apply` read `m_presets[m_count - 1]` out of bounds. Extends #106/#107.
- Reconstruction status: fixed in develop (2027-01-02): Add CINEMASUN constructor initializing m_count=0 and reset m_count in Init before LoadWeatherIni so missing weather.ini leaves a deterministic count; tests: group5_test_cinemasun.cpp (`cinemasun_missing_weather_initializes_count`); CinemaSun exit=0.

### 440. `SHIP` `IDF` leaks handles/offsets and skips `m_currentRecord` on cache hits, and `UpdateSails` opens the IDF without closing it (`SHIP`, `0x100030C0` / `0x10003190` / `0x100031F0` / `0x100032C0` / `0x1000D7E0`)

- Source: `sd1_source/SHIP/a_core.cpp:133-244` (`IDF::Open`/`LoadIndex`/`LoadRecord`), `sd1_source/SHIP/z_vec.cpp:40-53`, `sd1_source/SHIP/c_ship.cpp:887-892` (`UpdateSails` opens `m_idf` and never calls `Close`).
- The SHIP IDF copy leaks `m_hFile`/`m_offsets` on failure paths, calls `CloseHandle(-1)` after a failed open, lacks a negative-index check and skips the `m_currentRecord` store on cache hits, and copies the filename without a bound; `UpdateSails` performs a virtual `Open` without a matching `Close`.
- Reference: `ref/rea/ida/SHIP/asm/100030C0.asm` failure returns `0x10003122` and `0x10003134..0x10003136`; `10003190.asm` `CloseHandle` with `-1` at `0x1000319c`/`0x100031a1`; `100031F0.asm` `0x10003225`/`0x1000323b`/`0x1000324d`; `100032C0.asm` `0x100032e2..0x100032e3` and cache hit at `0x10003363`; `1000D7E0.asm` `0x1000d801` calls the virtual `Open` and never calls `Close`.
- Effect: handle/memory leaks, `CloseHandle(-1)`, stale `m_currentRecord`, unchecked filename copy, and a leaked IDF handle on every `UpdateSails` call. Extends the IDF family of #170/#81.
- Reconstruction status: fixed in develop (2027-01-02): SHIP IDF Open/Close/LoadIndex/LoadRecord fixed for invalid handle, failure cleanup, stale pointers, negative indices, cache-hit current record and bounded filename; destructor checks invalid handle; UpdateSails closes m_idf; tests: test/behavior/group2_test_ship.cpp (ship_idf_bounds_and_cache, ship_update_sails_closes_idf_and_guards_missing_owner); SHIP OK.

### 441. `SHIP::Init` calls `api->GetLog()` before the NULL check on `api` (`SHIP`, `0x10003BC0`)

- Source: `sd1_source/SHIP/c_ship.cpp:24-29`.
- `api->GetLog()` is invoked before `if (!api)`, so `Init(NULL)` dereferences NULL instead of returning failure.
- Reference: `ref/rea/ida/SHIP/asm/10003BC0.asm` `0x10003bd7`/`0x10003bd9` call `[eax+30h]` before `0x10003be5 cmp edi,ebx`.
- Effect: NULL API crash during `Init`.
- Reconstruction status: fixed in develop (2027-01-02): SHIP::Init checks and stores m_api before calling GetLog/getting services; tests: test/behavior/group2_test_ship.cpp (ship_constructor_and_init_guard_state, `direct.SHIP::Init(0)` returns 0); SHIP OK.

### 442. `SAIL::Realize` dereferences an unchecked `GetCamera(0)` and `ProcessMessage` dereferences `pData` without a NULL test (`SAIL`, `0x10001AC0` / `0x10001510`)

- Source: `sd1_source/SAIL/a_sail.cpp:633-637` (`Realize` reads `view->m_vecA.z/x/width/m_tan` from `GetCamera(0)`), `:405-409` (`ProcessMessage` dereferences `pData`).
- Reference: `ref/rea/ida/SAIL/asm/10001AC0.asm` `0x10001b23..0x10001b2d call [eax+12Ch]` (`GetCamera`), `0x10001b33 fld [eax+20h]`, `0x10001b3c fld [eax+18h]` with no `test`; `ref/rea/ida/SAIL/asm/10001510.asm` `0x10001513..0x10001520` dereferences `pData` without a null test.
- Effect: NULL dereference when no camera is registered or a message payload is NULL.
- Reconstruction status: fixed in develop (2027-01-02): SAIL::ProcessMessage returns 0 on null pData; Realize guards api/renderer and only uses GetCamera(0) when non-null; tests: test/behavior/group2_test_sail.cpp (sail_init_and_process_message_guard_null_results, sail_realize_and_release_cloth_guard_state); SAIL OK.

### 443. `CANNON` destructor calls `UnloadCannons()` through an uninitialized `m_ship` after a failed `Init` (`CANNON`, `0x10001150` / `0x100011A0` / `0x10001200`)

- Source: `sd1_source/CANNON/CANNON.h:141-164,189-244`; `sd1_source/CANNON/c_cannon.cpp:41-63`; `sd1_source/CANNON/d_actions.cpp:374-431,738-789`.
- `CreateEntity` does not initialize `m_ship`; when `Init` fails early (before the fields are assigned) the engine deletes the entity and `~CANNON` calls `UnloadCannons()` on garbage `m_ship`, dereferencing it.
- Reference: `ref/rea/ida/CANNON/asm/10001150.asm` (`CreateEntity`) does not initialize `m_ship`; `100011A0.asm` destructor `0x100011ab call 10003C30` (`UnloadCannons`); `10001200.asm` early returns at `0x10001226`, `0x10001268`, `0x10001293`, `0x100012b1` occur before the field stores.
- Effect: access violation/garbage writes on destruction after a failed `Init`.
- Reconstruction status: fixed in develop (2027-01-02): Added `CANNON` constructor initializing `m_ship`, service/dispatch pointers, light handles, and related fields, making destructor `UnloadCannons()` safe after failed `Init`; tests: test_group1_cannon.cpp (`cannon_destructor_safe_after_failed_init`); CANNON build.ps1 OK; group1_cannon 11 tests / 39 checks / 0 failures.

### 444. `NSEA::Realize` dereferences an unchecked `GetCamera(0)` result (`nsea`, `0x10001900`)

- Source: `sd1_source/nsea/b_nsea.cpp:157-161` (`view->m_height` from `GetCamera(0)`).
- Reference: `ref/rea/ida/nsea/asm/10001900.asm` `0x10001911 call [eax+12Ch]` (`GetCamera`), `0x10001917 fild [eax+58h]` with no `test`; #128/#129 cover other nsea defects, not this one.
- Effect: NULL dereference when camera slot 0 is absent.
- Reconstruction status: fixed in develop (2027-01-02): NSEA::Realize checks api/service and GetCamera(0) before dereferencing the view; tests: test/behavior/group2_test_nsea.cpp (nsea_realize_guards_missing_camera); nsea OK.

### 445. `SHELF::Realize` dereferences an unchecked `GetCamera(0)` result (`shelf`, `0x10001310`)

- Source: `sd1_source/shelf/SHELF.cpp:117-118,125,141,206-207` (`cameraView->m_vecA`/`m_vecB`).
- Reference: `ref/rea/ida/shelf/asm/10001310.asm` `0x10001324 call [eax+12Ch]` (`GetCamera`), `0x1000132c mov ebp,eax`, `0x10001338 mov edx,[ebp+18h]` with no `test`.
- Effect: NULL dereference when camera slot 0 is absent; no prior shelf bug-log entry existed.
- Reconstruction status: fixed in develop (2027-01-02): Check GetCamera(0) result in SHELF::Realize and return 0 when absent; tests: group5_test_shelf.cpp (`shelf_realize_missing_camera_returns`); shelf exit=0.

### 446. `land_sector::Init` calls `((VAPI *)_API)->GetLog()` before the `_API` NULL check (`land_sector`, `0x10001B20`)

- Source: `sd1_source/land_sector/c_entity.cpp:32,36`.
- Reference: `ref/rea/ida/land_sector/asm/10001B20.asm` `0x10001b46 call [eax+30h]` (`GetLog`) before `0x10001b5e cmp ebx,edi` and `0x10001b60 jz`.
- Effect: NULL API crash during `Init` before the intended early return 0.
- Reconstruction status: fixed in develop (2027-01-02): Move GetLog call after _API NULL check in LAND_SECTOR::Init; tests: group4_test_land_sector.cpp land_sector_init_null_api_and_failed_init_destructor_are_safe; land_sector OK (build.ps1 -Target land_sector).

### 447. `land_sector` destructor uses uninitialized fields after a failed `Init` (`land_sector`, `0x10001A10` / `0x10001A80` / `0x10001B20`)

- Source: `sd1_source/land_sector/c_entity.cpp:18-28`; `sd1_source/land_sector/LAND_SECTOR.h:231-239`; `sd1_source/land_sector/c_entity.cpp:36-51,87-92`.
- The constructor initializes only the vptr, `+0x98` and the popup handle; `m_alphaBlenderId`, `m_effectIdA/B` and `m_renderService` remain uninitialized when `Init` returns early, and the destructor releases them without checks after the engine deletes the entity.
- Reference: `ref/rea/ida/land_sector/asm/10001A10.asm` (constructor stores only vptr/`+98h`/popup); `10001A80.asm` destructor `0x10001a84`/`0x10001aa4`/`0x10001abd`/`0x10001ad6`; `10001B20.asm` early returns at `0x10001b8d`, `0x10001bb8`, `0x10001c0c`.
- Effect: access violation/garbage release on destruction after an early `Init` failure.
- Reconstruction status: fixed in develop (2027-01-02): Initialize LAND_SECTOR destructor-used fields (alpha blender/effect handles, service/api pointers, state) in constructor and guard destructor releases; tests: group4_test_land_sector.cpp land_sector_init_null_api_and_failed_init_destructor_are_safe; land_sector OK (build.ps1 -Target land_sector).

### 448. `land_sector` `IDF` leaks handles/offsets, closes `-1`, copies the filename without bound and skips `m_currentRecord` on cache hits (`land_sector`, `0x10001540` / `0x10001670` / `0x10001610` / `0x10001450` / `0x100014D0` / `0x10001740`)

- Source: `sd1_source/land_sector/b_idf.cpp:19-145`.
- `Open` returns 0 on `ReadFile`/`LoadIndex` failures without `CloseHandle`; `LoadIndex` leaks/frees to stale pointers; `Close` calls `CloseHandle(-1)`; the filename is copied without a bound; `LoadRecord` accepts negative indices and the cache-hit path does not update `m_currentRecord`.
- Reference: `ref/rea/ida/land_sector/asm/10001540.asm` `0x1000159e`/`0x100015b0`/`0x100015c4..0x100015e0`; `10001670.asm` `0x1000169f..0x100016ce`; `10001610.asm`; `10001450.asm`/`100014D0.asm` (`cmp`/`-1`); `10001740.asm` `0x10001762 jl`, `0x100017ac`, `0x100017e3..0x10001827` versus the disk-path store at `0x1000186e`.
- Effect: handle/memory leaks, `CloseHandle(-1)`, filename overflow, negative-index reads and stale `m_currentRecord`.
- Reconstruction status: fixed in develop (2027-01-02): Fix IDF Open/LoadIndex cleanup, Close invalid handle, bounded filename, header/record validation, negative record rejection, and cache-hit m_currentRecord update; tests: group4_test_land_sector.cpp land_sector_idf_open_failure_cache_and_negative_records; land_sector OK (build.ps1 -Target land_sector).

### 449. `land_sector::LoadGoodsWeight` and `CheckModelType` trust `FindField` results and lack capacity/string bounds (`land_sector`, `0x10005290` / `0x10005050`)

- Source: `sd1_source/land_sector/d_loaders.cpp:646-664` (`LoadGoodsWeight` writes `m_types/m_weights[recordIndex]` without a cap of 128 and passes `FindField` to `sscanf` without NULL checks), `:681-704` (`CheckModelType` calls `strlen(FindField(...))`/`strcpy` without NULL or size checks).
- Reference: `ref/rea/ida/land_sector/asm/10005290.asm` `0x100052c0..0x100052da`; loop `0x10005317..0x1000538e` with no `cmp esi,80h`; `sscanf` at `0x10005331..0x1000535e`. `10005050.asm` (`CheckModelType`) shows the unchecked field/string accesses.
- Effect: out-of-bounds writes for >128 goods/weight records, NULL `sscanf`/`strlen` crashes on a malformed IDF, and string overflow in `CheckModelType`. Not covered by #356.
- Reconstruction status: fixed in develop (2027-01-02): Cap LoadGoodsWeight records at LAND_SECTOR_WEIGHT_COUNT, check FindField before sscanf, bound and NULL-check CheckModelType path/fields; tests: group4_test_land_sector.cpp land_sector_loaders_handle_missing_and_malformed_data; land_sector OK (build.ps1 -Target land_sector).

### 450. `land_sector::LoadLocation` dereferences unchecked `locationModel`, `m_owner`, `alphaBlender` and `myPlayer` results (`land_sector`, `0x10003FF0`)

- Source: `sd1_source/land_sector/d_loaders.cpp:304-309` (`alphaBlender` result used after `Send_Message`), `:325` (`m_owner` dereferenced), `:344` (`locationModel->m_id` read outside the `if (locationModel)` block), `:542-543` (`myPlayer = m_owner; myPlayer->m_date...`).
- `locationModel` is tested before the branch but the fire loop later reads `locationModel->m_id` unconditionally; the `m_owner`/`alphaBlender`/`myPlayer` paths have no NULL tests.
- Reference: `ref/rea/ghidra/land_sector/asm/10003FF0.asm` `0x10004111 call [edx+0xa0]`; `0x10004117 mov esi,eax`; `0x1000411e jz 0x10004277`; fire loop `0x10004277..0x100042d1` ends in `0x100042d1 mov esi,[esi+4]` with ESI zero on the skipped path; coordinator call `0x10004206`, then `0x10004213 mov eax,[ebx+50h]`, `0x10004216 mov eax,[eax+0xec]` with no `m_owner` test.
- Effect: NULL dereference when the location model, owner, alpha blender or player entity is unavailable.
- Reconstruction status: fixed in develop (2027-01-02): Check alphaBlender, m_owner, and myPlayer results before use in LoadLocation/LoadLocatinFile; tests: group4_test_land_sector.cpp land_sector_loaders_handle_missing_and_malformed_data; land_sector OK (build.ps1 -Target land_sector).

### 451. `WATER_TRAIL` constructor leaves `m_coordinator` uninitialized and `Realize` calls virtual methods through it (`WaterTrail`, `0x10003140` / `0x10003240` / `0x100034D0`)

- Source: `sd1_source/WaterTrail/WATER_TRAIL.h:251-263`; `sd1_source/WaterTrail/e_entity.cpp:36-38,117-121`.
- The constructor does not initialize `m_coordinator`; `Init` writes it only inside `if (coordId >= 0)`, and `Realize` checks `if (m_coordinator)` and invokes virtual methods through the garbage value when `Init` skipped the assignment.
- Reference: `ref/rea/ida/WaterTrail/asm/10003140.asm` constructor has no store to `[esi+160h]`; `10003240.asm` `0x10003297 test/jl` skips the store at `0x100032aa`; `100034D0.asm` `0x10003551`/`0x1000355f` tests the garbage field. #131 covers only ship/emitter defects.
- Effect: wild virtual call when a WaterTrail entity has no coordinator id or `Init` fails before assigning it.
- Reconstruction status: fixed in develop (2027-01-02): WATER_TRAIL constructor initializes m_coordinator (and api/renderer pointers); Init clears coordinator before lookup; tests: test/behavior/group2_test_watertrail.cpp (watertrail_constructor_and_reset_guard_state uses placement-new over 0x7F storage); WaterTrail OK.

### 452. `WATER_TRAIL::Realize` dereferences an unchecked `GetCamera(viewId)` result (`WaterTrail`, `0x100034D0`)

- Source: `sd1_source/WaterTrail/e_entity.cpp:105-109` (`view->m_vecA.z/x/width/tan`).
- Reference: `ref/rea/ida/WaterTrail/asm/100034D0.asm` `0x1000350c call [edx+12Ch]` (`GetCamera`), `0x10003512 fld [eax+20h]` with no `test`.
- Effect: NULL dereference when the requested camera is unavailable.
- Reconstruction status: fixed in develop (2027-01-02): WATER_TRAIL::Realize returns 0 when GetCamera(viewId) returns null before using view fields; tests: test/behavior/group2_test_watertrail.cpp (watertrail_execute_and_realize_guard_mismatched_entities); WaterTrail OK.

### 453. `TOOLS_TACTIC` `IDF` leaks handles/offsets and frees, closes `-1`, accepts negative indices and skips `m_currentRecord` on cache hits (`TOOLS_TACTIC`, `0x10001C00` / `0x10001CD0` / `0x10001D30` / `0x10001E00`)

- Source: `sd1_source/TOOLS_TACTIC/c_idf.cpp:20-136` (`Open`, `Close`, `LoadIndex`, `LoadRecord`, `~IDF`).
- Reference: `ref/rea/ida/TOOLS_TACTIC/asm/10001C00.asm` early returns at `0x10001c62`/`0x10001c74` without `CloseHandle`, inline filename copy `0x10001c79..0x10001ca0` without a bound; `10001CD0.asm` `0x10001cd6..0x10001ce1` calls `CloseHandle` without a `-1` comparison; `10001D30.asm` `0x10001d7b..0x10001d8e` returns 0 on `malloc` failure without releasing prior buffers; `10001E00.asm` `0x10001e22` signed `jl` accepts negative indices and the cache path at `0x10001e6c` skips the `m_currentRecord` store.
- Effect: handle/memory leaks, `CloseHandle(-1)`, filename overflow, negative-index reads and stale `m_currentRecord`.
- Reconstruction status: fixed in develop (2027-01-02): IDF Open closes previous/partial handles on all failure paths, normalizes INVALID_HANDLE_VALUE, bounds filename copy, frees partial allocations, Close skips invalid handles, LoadRecord rejects negative indices and updates m_currentRecord on cache hits, FindField validates load; `LoadIndex` now checks `LoadRecord(record)` result and `m_fieldCount != 0`, freeing partial arrays on failure; tests: group5_test_tools_tactic.cpp (`tactic_idf_failure_and_cache`, including truncated/empty-record cases); TOOLS_TACTIC built OK.


### 454. `TOOLS_TACTIC::BuildSaveBlock`/`SaveTactic` truncate names and overflow fixed path buffers (`TOOLS_TACTIC`, `0x10002C70` / `0x10002910`)

- Source: `sd1_source/TOOLS_TACTIC/d_entity.cpp:300-304,309-338` (`BuildSaveBlock`/`SaveTactic`: copies names from 256-byte fields into 64-byte buffers, `sprintf(pathBuffer[256], ...)`, `m_tacticName` length unchecked).
- Reference: `ref/rea/ida/TOOLS_TACTIC/asm/10002C70.asm` `0x10002ccb`/`0x10002d2d`/`0x10002d7f..0x10002d89` (unbounded copies/`sprintf`); `10002910.asm` (`SaveTactic`); entry #224 covers only `LoadTactic`.
- Effect: long tactic/ship names overflow `pathBuffer`, `m_tacticName` and adjacent fields, or are silently truncated in save blocks.
- Reconstruction status: fixed in develop (2027-01-02): Bound ship-name copies in BuildSaveBlock to 64-byte save slots, bound tactic name/path buffers in SaveTactic, and abort overlong profile paths instead of overflowing; tests: group5_test_tools_tactic.cpp (`tactic_build_save_block_bounds_names`, `tactic_save_tactic_bounds_profile_name`); TOOLS_TACTIC exit=0.

### 455. `TOOLS_TACTIC::LoadIslands`/`LoadNationsInto` lack capacity checks and trust `FindField` results (`TOOLS_TACTIC`, `0x10003B50` / `0x10003C70`)

- Source: `sd1_source/TOOLS_TACTIC/e_draw.cpp:9-32,261-278`: `m_forts[islandCount]` without the 64 cap, `m_nations[nationIndex]` without the 16 cap, and unchecked `FindField("class"/"nation")` passed to `strcpy`/`sscanf`.
- Reference: `ref/rea/ida/TOOLS_TACTIC/asm/10003B50.asm` `0x10003b8e..0x10003c32` loops with no capacity compare, `0x10003bf7`/`0x10003c2c` field copies; `10003C70.asm` (`LoadNationsInto`) has the same unchecked indexing.
- Effect: out-of-bounds writes for oversized IDF data and NULL crashes on missing fields.
- Reconstruction status: fixed in develop (2027-01-02): Cap LoadIslands at TACTIC_FORT_COUNT and LoadNationsInto at TACTIC_NATION_CAPACITY, bound string copies, and guard null class/nation fields; the reference field mapping is preserved (`className <- FindField("name")`, `name <- FindField("class")`), not swapped; tests: group5_test_tools_tactic.cpp (`tactic_load_islands_and_nations_caps` asserts `className == "island0"`, `name == "class0"`); TOOLS_TACTIC built OK.


### 456. `TOOLS_TACTIC::ProcessMessage(LPBYTE)` indexes global tables with unbounded payload values (`TOOLS_TACTIC`, `0x10004BB0`)

- Source: `sd1_source/TOOLS_TACTIC/d_entity.cpp:465-663`.
- `ProcessMessage(LPBYTE)` uses payload values as indices into `m_ourShipNames`/`m_enemyShipNames`/`g_strWeatherNames`/`m_forts`/`m_nations` and other arrays without range checks.
- Reference: `ref/rea/ida/TOOLS_TACTIC/asm/10004BB0.asm` (row matches 1.0) performs the same unchecked table indexing.
- Effect: out-of-bounds reads/writes driven by message payload values.
- Reconstruction status: fixed in develop (2027-01-02): Range-check weather/fort/nation/ship-menu payload indices in ProcessMessage and fort index in BuildSaveBlock; bounded menu string copies; tests: group5_test_tools_tactic.cpp (`tactic_process_message_out_of_range_indices`, `tactic_build_save_block_bounds_names`); TOOLS_TACTIC exit=0.

### 457. `TOOLS_SHIPEDITOR` `IDF` leaks handles/offsets, closes `-1`, accepts negative indices and skips `m_currentRecord` on cache hits (`TOOLS_SHIPEDITOR`, `0x100016E0` / `0x100017B0` / `0x10001810` / `0x100018E0`)

- Source: `sd1_source/TOOLS_SHIPEDITOR/b_idf.cpp:22-148`.
- Reference: `ref/rea/ida/TOOLS_SHIPEDITOR/asm/100016E0.asm` `CreateFile` at `0x100016fb`, `ReadFile` at `0x10001738`, `LoadIndex` at `0x1000174b`, filename `rep movs` at `0x10001774`/`0x10001780`; `100017B0.asm` return `0x100017c1` without cleanup; `10001810.asm` `0x10001840`/`0x1000185b` returns 0 on `malloc` failure without free; `100018E0.asm` signed `jl` and cache-hit path without `m_currentRecord`.
- Effect: handle/memory leaks, `CloseHandle(-1)`, filename overflow, negative-index reads and stale `m_currentRecord`.
- Reconstruction status: fixed in develop (2027-01-02): Apply the same IDF handle/offset lifecycle, filename, negative-index, cache m_currentRecord and FindField load fixes as TOOLS_TACTIC IDF; tests: group5_test_tools_shipeditor.cpp (`shippeditor_idf_failure_and_cache`); TOOLS_SHIPEDITOR exit=0.

### 458. `TOOLS_SHIPEDITOR::LoadNameTables` fills fixed goods/items tables without capacity or string bounds (`TOOLS_SHIPEDITOR`, `0x10003620`)

- Source: `sd1_source/TOOLS_SHIPEDITOR/f_main.cpp:15-46`: loops over `recordCount` write `g_goods[128][32]`/`g_items` without a `< 128` check and `strcpy` IDF names up to 64 bytes into 32-byte rows.
- Reference: `ref/rea/ida/TOOLS_SHIPEDITOR/asm/10003620.asm` `0x10003672..0x100036ae` loop without a `128` compare, `rep movsd/movsb` at `0x1000369b`/`0x100036a2`, second loop `0x100036f4..0x10003730`.
- Effect: out-of-bounds table writes and row overflows for longer goods/items IDFs.
- Reconstruction status: fixed in develop (2027-01-02): Cap goods/items table loops at PLAYER_GOODS_CAPACITY and bounded-copy names into 32-byte rows; tests: group5_test_tools_shipeditor.cpp (`shippeditor_load_name_tables_caps_and_bounds`); TOOLS_SHIPEDITOR exit=0.

### 459. `TOOLS_SHIPEDITOR::LoadGoods` passes `FindField` results to `sprintf`/`sscanf` without NULL checks (`TOOLS_SHIPEDITOR`, `0x10003800`)

- Source: `sd1_source/TOOLS_SHIPEDITOR/f_main.cpp:60-69`.
- `FindField("filename"/"type"/"weight")` results are passed to `sprintf`/`sscanf` with no NULL tests, and format sizes are unchecked.
- Reference: `ref/rea/ida/TOOLS_SHIPEDITOR/asm/10003800.asm` pushes `"filename"`/`"type"`/`"weight"` at `0x100038a3`/`0x100038a8`/`0x100038ae`, `0x100038e3`/`0x100038e8`, and calls `sprintf`/`sscanf` at `0x10003907`/`0x1000390c` without testing the returned pointers.
- Effect: access violation on a record missing any of these fields.
- Reconstruction status: fixed in develop (2027-01-02): Check FindField results for filename/type/weight before formatting/scanf; default missing numeric fields and bound icon paths; tests: group5_test_tools_shipeditor.cpp (`shippeditor_load_goods_handles_missing_fields`); TOOLS_SHIPEDITOR exit=0.

### 460. `TOOLS_SHIPEDITOR::OnControlChanged` indexes `m_ships[value]` without a range check and sends an uninitialized `textBuffer` (`TOOLS_SHIPEDITOR`, `0x10004260` / `0x100044FD`)

- Source: `sd1_source/TOOLS_SHIPEDITOR/f_main.cpp:238-331`: `g_world.m_ships[value]` is indexed without a range test; in the `weaponSpin` branch a `value` outside 0..3 leaves `textBuffer` uninitialized before `strlen` and message send.
- Reference: `ref/rea/ida/TOOLS_SHIPEDITOR/asm/10004260.asm` `0x10004292..0x1000429e` (no range check), `0x100044fd..0x10004557` (uninitialized buffer path), `0x10004564` (`strlen`/send).
- Effect: out-of-bounds ship record access and undefined text sent for out-of-range weapon indices.
- Reconstruction status: fixed in develop (2027-01-02): Range-check shipTypeSpin value against g_world.m_shipCount and initialize textBuffer so out-of-range weapon indices send a defined empty string; guard world ship indexing in UpdateFromControls; tests: group5_test_tools_shipeditor.cpp (`shippeditor_control_changed_bounds_indices_and_text`); TOOLS_SHIPEDITOR exit=0.

### 461. `TOOLS_SHIPEDITOR::ProcessMessage` formats a ship path into a 256-byte buffer without a length limit (`TOOLS_SHIPEDITOR`, `0x10005020`)

- Source: `sd1_source/TOOLS_SHIPEDITOR/f_main.cpp:524-543` (`:529`: `sprintf(pathBuffer, "RESOURCE\\SHIPS\\%s", cursor.PeekText())`).
- Reference: `ref/rea/ida/TOOLS_SHIPEDITOR/asm/10005020.asm` `0x10005077`/`0x1000507a..0x10005088` performs the unbounded formatting; #311 covers only `UpdateFromControls`/`SaveShip`.
- Effect: a long ship name overflows the 256-byte stack `pathBuffer`.
- Reconstruction status: fixed in develop (2027-01-02): Bound ProcessMessage list-activate path formatting; skip DeleteFileA when the formatted path would truncate; tests: group5_test_tools_shipeditor.cpp (`shippeditor_process_message_long_activate_path`); TOOLS_SHIPEDITOR exit=0.

### 462. `ACTION_EDITOR` `IDF` leaks handles/offsets, closes `-1`, accepts negative indices and skips `m_currentRecord` on cache hits (`ACTION_EDITOR`, `0x100042C0` / `0x10004390` / `0x100043F0` / `0x100044C0`)

- Source: `sd1_source/ACTION_EDITOR/action_idf.cpp:19-164`.
- Reference: `ref/rea/ida/ACTION_EDITOR/asm/100042C0.asm` `CreateFile` at `0x100042db`, `ReadFile` at `0x10004318`, `LoadIndex` at `0x1000432b`, filename `rep movs` at `0x10004354`/`0x10004360`; `10004390.asm` return `0x100043a1` without cleanup; `100043F0.asm` `0x10004420`/`0x1000443b` returns 0 on allocation failure without free; `100044C0.asm` signed `jl` and cache-hit path without `m_currentRecord`.
- Effect: handle/memory leaks, `CloseHandle(-1)`, filename overflow, negative-index reads and stale `m_currentRecord`.
- Reconstruction status: fixed in develop (2027-01-02): IDF cleans up handles/allocations on Open/LoadIndex failure, avoids CloseHandle(-1), bounds m_filename copy, rejects negative record indices and updates m_currentRecord on cache hits; tests: action_idf_checks_record_index_and_cache_current_record; action_quest_file_path_fields_are_bounded; ACTION_EDITOR built OK.

### 463. `ACTION_EDITOR::BuildDialogs`/`BuildQuests`/`BuildDialogNodes`/`BuildDialogLinks` `strcpy` into 256-byte stack buffers without bounds (`ACTION_EDITOR`, `0x100032D0` / `0x100034F0` / `0x100037C0` / `0x10002FD0`)

- Source: `sd1_source/ACTION_EDITOR/ACTION_EDITOR.cpp:671,712,745,750,792,797,803`: unbounded `strcpy` from `m_buffer[0x4097]` into `folderName[256]`, `questFileName[256]`, `dialogFile[256]` and `linkName[256]`.
- Reference: `ref/rea/ida/ACTION_EDITOR/asm/100032D0.asm` `0x10003438`/`0x10003441`; `100034F0.asm` `0x1000365c`/`0x10003663`/`0x1000366a`/`0x100036a1`/`0x100036aa`; `100037C0.asm` `0x1000392c`/`0x10003933`/`0x10003976`/`0x1000397f`/`0x100039d9`/`0x100039e0`; `10002FD0.asm`.
- Effect: parsing a long dialog/quest buffer entry overflows the stack buffers and corrupts the call frame.
- Reconstruction status: fixed in develop (2027-01-02): BuildDialogs/BuildQuests/BuildDialogNodes/BuildDialogLinks copy buffer-derived folder/dialog/link/quest names with m_used and destination bounds; path formats use bounded _snprintf; tests: action_dialog_and_quest_builders_are_bounded; ACTION_EDITOR built OK.

### 464. `ACTION_EDITOR::BuildDialogNodes`/`BuildDialogLinks` ignore `ReadFile` results and scan records without bounds (`ACTION_EDITOR`, `0x100034F0` / `0x100037C0`)

- Source: `sd1_source/ACTION_EDITOR/ACTION_EDITOR.cpp:753-783,805-858`.
- `ReadFile` for the header and records is not checked, the loop uses the unvalidated `headerData[0]`, and `recordData+4` is scanned without a record-size bound.
- Reference: `ref/rea/ida/ACTION_EDITOR/asm/100034F0.asm` `0x10003722`/`0x10003728`/`0x1000374a`/`0x10003757..0x1000376a`/`0x10003794..0x1000379e`; `100037C0.asm` `0x10003a3c`/`0x10003a6b`/`0x10003ab4..0x10003b24`.
- Effect: a short/failed read or malformed header leaves the record buffer uninitialized and drives out-of-bounds reads.
- Reconstruction status: fixed in develop (2027-01-02): BuildDialogNodes/Links validate ReadFile results and byte counts, NUL-terminate record data, bound node/entry offsets and copy entries into bounded buffers; tests: action_dialog_and_quest_builders_are_bounded; ACTION_EDITOR built OK.

### 465. `ACTION_EDITOR::ProcessMessage` reads uninitialized `m_building` before the first `Execute` (`ACTION_EDITOR`, `0x10001000` / `0x100010E0` / `0x10001340` / `0x10001390`)

- Source: `sd1_source/ACTION_EDITOR/ACTION_EDITOR.cpp:101,154`.
- `m_building` (`+0x46D4`) is never initialized by the constructor or `Init`; `ProcessMessage` reads it (`:154`) before the first `Execute` writes 0 (`:101`), so the first messages act on garbage state.
- Reference: `ref/rea/ida/ACTION_EDITOR/asm/10001000.asm` constructor does not write `+46D4h`; `100010E0.asm` (`Init`) does not initialize it; `10001340.asm` (`Execute`) stores 0; `10001390.asm` `0x1000139c` reads `[ebp+46D4h]`.
- Effect: undefined behaviour and skipped/incorrect message handling before the first `Execute`.
- Reconstruction status: fixed in develop (2027-01-02): Added ACTION_EDITOR constructor and Init initialization of m_building/m_used/m_api; tests: action_building_initialized_and_self_copy_removed; ACTION_EDITOR built OK.

### 466. `DAMAGE::Normalize`/`MoveByNormal` divide by zero on degenerate triangles (`DAMAGE`, `0x10002B00`)

- Source: `sd1_source/DAMAGE/b_damage.cpp:717-724,733-745`.
- `1.0f / sqrt(...)` is computed without checking for a zero-length normal or degenerate triangle, producing inf/NaN that is then added to vertex positions.
- Reference: `ref/rea/ida/DAMAGE/asm/10002B00.asm` `0x10002c94 fsqrt`, `0x10002ca2 fdiv [ebp+var_A8]` with no zero test, followed by `fadd`/`fstp` of vertices at `0x10002cf9..0x10002d02`.
- Effect: infinite/NaN vertex normals/positions for degenerate damage geometry.
- Reconstruction status: fixed in develop (2027-01-02): Guard Normalize against zero magnitude so degenerate damage triangles keep finite vertices/normals; tests: group5_test_damage.cpp (`damage_move_by_normal_degenerate_triangle_stays_finite`); DAMAGE exit=0.

### 467. `ADDRESS_MAKER` destructor uses `m_api`/`m_listHandle` after a failed `Init` (`ADDRESS_MAKER`, `0x10001000` / `0x10001100` / `0x10001090`)

- Source: `sd1_source/ADDRESS_MAKER/ADDRESS_MAKER.h:23-31`; `sd1_source/ADDRESS_MAKER/a_address_maker.cpp:13-70`.
- `CreateEntity` allocates `0xFC` bytes and writes only `+0A4` and `+0AC = -1`; `+0A0` (`m_listHandle`) is not initialized. `Init` stores `m_api` before its early returns; the destructor reads `m_api`/`m_listHandle` without checks.
- Reference: `ref/rea/ida/ADDRESS_MAKER/asm/10001000.asm` (`CreateEntity`) writes only `+0A4`/`+0AC=-1`; `10001100.asm` early returns at `0x10001117`/`0x10001135`/`0x1000119d` and `+0A0h` stores at `0x10001259`/`0x10001268`; `10001090.asm` `0x100010b6`/`0x100010cd` dereference the fields without tests.
- Effect: access violation/garbage handle release when an entity is destroyed after failed `Init`.
- Reconstruction status: fixed in develop (2027-01-02): CreateEntity initializes m_api/m_specialApi/m_listHandle/m_echoEnabled; destructor returns early when m_api is null and only releases a valid list handle; tests: test/behavior/group2_test_address_maker.cpp (address_maker_destructor_safe_after_failed_init); ADDRESS_MAKER OK.

### 468. `DIALOG_TERMINAL` destructor uses uninitialized API/font/popup/cursor fields after early `Init` returns (`DIALOG_TERMINAL`, `0x100010F0` / `0x100017C0`)

- Source: `sd1_source/DIALOG_TERMINAL/a_main.cpp:102-115,180-324` (destructor uses `m_api`, `m_font`, `m_fontShadow`, `m_popup`, `m_savedCursorMode`; `Init` has early returns before all are assigned).
- Reference: `ref/rea/ghidra/DIALOG_TERMINAL/asm/100010F0.asm` `0x100010f4`/`0x10001107`/`0x10001115`/`0x10001124`/`0x10001165`/`0x1000116b` call through the fields without checks; `ref/rea/ida/DIALOG_TERMINAL/asm/100017C0.asm` shows the early `Init` returns.
- Effect: NULL/garbage dereference or release on destruction after a failed `Init`.
- Reconstruction status: fixed in develop (2027-01-02): Constructor initializes API/services/fonts/popup/cursor flags/font metadata; destructor guards m_api, validates font handles and skips cleanup on failed Init; tests: dt_destructor_safe_after_early_init_failure; DIALOG_TERMINAL built OK.

### 469. `CHARACTER_EDITOR` `IDF` leaks handles/offsets and frees, closes `-1`, accepts negative indices and skips `m_currentRecord` on cache hits (`CHARACTER_EDITOR`, `0x100036F0` / `0x10003820` / `0x100038F0` / `0x100037C0` / `0x10003600` / `0x10003B50`)

- Source: `sd1_source/CHARACTER_EDITOR/idf.cpp:50-73,75-100` (`Open`/`LoadIndex`) plus `LoadRecord`/`Close`/`FindField`.
- Reference: `ref/rea/ida/CHARACTER_EDITOR/asm/100036F0.asm` (`Open`), `10003820.asm`/`100038F0.asm` (`LoadIndex`/`LoadRecord`), `100037C0.asm` (`Close`), `10003600.asm` (`~IDF`), `10003B50.asm` (`FindField`): failure paths leak handles/offsets, `CloseHandle(-1)`, unbounded filename copy, negative index accepted, cache hit does not update `m_currentRecord`; the original rows match 100%.
- Effect: handle/memory leaks, `CloseHandle(-1)`, filename overflow, negative-index reads and stale `m_currentRecord`; `FindField` scans stale fields.
- Reconstruction status: fixed in develop (2027-01-02): Apply IDF handle/offset cleanup, invalid handle check, bounded filename copy, negative index rejection, cache current-record update, partial allocation cleanup and FindField load validation; tests: group5_test_character_editor.cpp (`idf_open_failure_negative_index_and_cache`); CHARACTER_EDITOR exit=0.

### 470. `QUEST_EDITOR` `IDF` leaks handles/offsets and frees, closes `-1`, accepts negative indices and skips `m_currentRecord` on cache hits (`QUEST_EDITOR`, `0x10001140` / `0x10001270` / `0x10001340` / `0x10001050` / `0x100010D0`)

- Source: `sd1_source/QUEST_EDITOR/quest_idf.cpp:19-164`.
- Reference: `ref/rea/ida/QUEST_EDITOR/asm/10001140.asm` (`Open`), `10001270.asm` (`Close`), `10001340.asm` (`LoadIndex`), `10001050.asm` (`LoadRecord`), `100010D0.asm`/`10001050.asm` (`FindField` area): leaks/`CloseHandle(-1)`/unbounded `strcpy`/negative index/cache-hit without `m_currentRecord`; rows match 100%.
- Effect: handle/memory leaks, `CloseHandle(-1)`, filename overflow, negative-index reads and stale `m_currentRecord`.
- Reconstruction status: fixed in develop (2027-01-02): IDF cleans up handles/allocations on Open/LoadIndex failure, avoids CloseHandle(-1), bounds m_filename copy, rejects negative record indices and updates m_currentRecord on cache hits; tests: quest_idf_checks_record_index_and_cache_current_record; QUEST_EDITOR built OK.

### 471. `ADDRESS_MAKER` `IDF` leaks handles/offsets and frees, closes `-1`, copies the filename without bound and skips `m_currentRecord` on cache hits (`ADDRESS_MAKER`, `0x100018B0` / `0x100019E0` / `0x10001AB0` / `0x100017C0` / `0x10001840` / `0x10001980`)

- Source: `sd1_source/ADDRESS_MAKER/c_idf.cpp:37-65,85-124,121-164,180-197`.
- Reference: `ref/rea/ida/ADDRESS_MAKER/asm/100018B0.asm` (`Open`), `100019E0.asm` (`LoadIndex`), `10001AB0.asm` (`LoadRecord`/`FindField`), `100017C0.asm` (`Close`), `10001840.asm`/`10001980.asm`; IDF rows match 100% and show leaks/`CloseHandle(-1)`/unbounded `strcpy`/negative index/cache-hit without `m_currentRecord`.
- Effect: handle/memory leaks, `CloseHandle(-1)`, filename overflow, negative-index reads and stale `m_currentRecord`.
- Reconstruction status: fixed in develop (2027-01-02): ADDRESS_MAKER IDF Open closes on failure, Close guards invalid handle, LoadIndex clears/frees pointers and cleans up on allocation failure, LoadRecord rejects negative indices and updates m_currentRecord on cache hits, filename copy bounded; tests: test/behavior/group2_test_address_maker.cpp (address_maker_idf_bounds_and_cache); ADDRESS_MAKER OK.

### 472. `DIALOG_TERMINAL` `IDF` leaks handles/offsets, closes `-1`, copies the filename without bound and skips `m_currentRecord` on cache hits (`DIALOG_TERMINAL`, `0x10004A50` / `0x10004B80` / `0x10004C50` / `0x100049E0` / `0x10004960`)

- Source: `sd1_source/DIALOG_TERMINAL/d_idf.cpp:19-185` (`Open`/`LoadIndex`/`LoadRecord`/`Close`/`FindField`/`FindRecord`).
- Reference: `ref/rea/ida/DIALOG_TERMINAL/asm/10004A50.asm` (`Open` returns without `Close`), `10004B80.asm` (`LoadIndex`), `10004C50.asm` (`LoadRecord`), `100049E0.asm` (`Close`), `10004960.asm` (destructor); rows `0x10004910..0x10004e90` match 100% and show leaks/`CloseHandle(-1)`/unbounded `strcpy`/negative index/cache-hit without `m_currentRecord`.
- Effect: handle/memory leaks, `CloseHandle(-1)`, filename overflow, negative-index reads and stale `m_currentRecord`.
- Reconstruction status: fixed in develop (2027-01-02): IDF cleans up handles/allocations on Open/LoadIndex failure, avoids CloseHandle(-1), bounds m_filename copy, rejects negative record indices and updates m_currentRecord on cache hits; tests: dt_idf_rejects_negative_index_sets_current_record_on_cache_hit_and_closes_cleanly; DIALOG_TERMINAL built OK.

### 473. `QUEST_EDITOR` `BuildDialogs`/`AppendDword`/`AppendBytes` bypass the `m_buffer` capacity and `folderName` bound (`QUEST_EDITOR`, `0x100039E0` / `0x10001950`)

- Source: `sd1_source/QUEST_EDITOR/quest_ui.cpp:361-385`; `sd1_source/QUEST_EDITOR/QUEST_EDITOR.h:47-64`; `sd1_source/QUEST_EDITOR/QUEST_EDITOR.cpp:211,228,296-297,370-371,420-421`.
- `BuildDialogs` does `strcpy(folderName, m_buffer + 6)` into `char[256]` without a NUL/size guarantee; `AppendDword`/`AppendBytes`/`m_buffer[m_used]` append without checking `EDITOR_FILE_BUFFER_CAPACITY` (0x4097).
- Reference: `ref/rea/ida/QUEST_EDITOR/asm/100039E0.asm` `0x10003b4f`/`0x10003b58` inline `rep movs`; `10001950.asm` inline `rep movs` into `[ebx+1F0h]` without a `cmp` against `0x4097`; entries #308/#309 cover other paths only.
- Effect: stack/object corruption when dialog/quest content exceeds the fixed buffers.
- Reconstruction status: fixed in develop (2027-01-02): AppendDword/AppendBytes enforce EDITOR_FILE_BUFFER_CAPACITY; direct m_buffer[m_used] writes are guarded; BuildDialogs bounds folderName to remaining valid buffer data; tests: quest_append_helpers_respect_capacity; quest_build_dialogs_strips_dialog_extension; QUEST_EDITOR built OK.

### 474. `DIALOG_TERMINAL` performs unbounded string copies in dialog loading/message handlers (`DIALOG_TERMINAL`, `0x10002130` / `0x10003190` / `0x10002F70` / `0x10003A70` / `0x100017C0`)

- Source: `sd1_source/DIALOG_TERMINAL/a_main.cpp:283` (`sscanf(..., "%s", m_fontName)` in `Init`), `:371-384` (`strcpy(recordName[256], message)` at `:375`, `strcpy(fileName, message)` at `:379`, `strcpy(recordName, ...)` at `:380`, `strcpy(m_messageText, ...)` at `:384`), `:412-431` (`wsprintfA(g_dialogPath[MAX_PATH], ...)` at `:412`, `strcpy(m_dialogName, message)` at `:421`, `strcpy(recordName/fileName, ...)` at `:430-431`), `:942` (`sprintf(entryBuffer[260], ...)`), `:961` (`strcpy(actionText[256], ...)` in `SelectLink`).
- Reference: `ref/rea/ida/DIALOG_TERMINAL/asm/10002130.asm` inline `rep movs`/`wsprintfA` at `0x100023ae`; `10003190.asm` `0x100031e1`/`0x100031ea`; `10002F70.asm` `sprintf` at `0x100030cf`; `10003A70.asm` `0x10003aa5`/`0x10003abd`; `100017C0.asm` (`Init`).
- Effect: long dialog/message strings overflow fixed stack/object buffers.
- Reconstruction status: fixed in develop (2027-01-02): Replaced unbounded strcpy/wsprintfA/sprintf for fontName, textures, dialog/message file and record fields, status/menu path, entryBuffer and actionText with bounded copies/formats and NUL termination; tests: dt_process_message_set_text_is_bounded; dt_destructor_safe_after_early_init_failure; DIALOG_TERMINAL built OK.

### 475. `DIALOG_TERMINAL::UpdateSlide` dereferences an unchecked `GetCamera(0)` result (`DIALOG_TERMINAL`, `0x10002C50`)

- Source: `sd1_source/DIALOG_TERMINAL/a_main.cpp:611-614,615-627`: `memcpy(surfaceDesc, surfaceData, sizeof(ENGINE_CAMERA_RECORD))` after `GetCamera(0)` is used without a NULL test; called from `Execute` every frame.
- Reference: `ref/rea/ida/DIALOG_TERMINAL/asm/10002C50.asm` `0x10002d34` loads `m_api`, `0x10002d3d call [eax+12Ch]` (`GetCamera`), `0x10002d4e mov esi,eax`, `0x10002d50..0x10002d60 rep movsd/movsb` with no `test eax,eax`.
- Effect: NULL dereference every frame when camera slot 0 is absent.
- Reconstruction status: fixed in develop (2027-01-02): UpdateSlide checks GetCamera(0) for null before memcpy/UpdateCamera and still lays out the panel; tests: dt_update_slide_handles_missing_camera; DIALOG_TERMINAL built OK.

### 476. `XWINDOWS` local `WS_LIST::ProcessMessage(NOTIFY_ACTION)` indexes `m_items[m_selected]` without bounds (`XWINDOWS`, `0x10002840`)

- Source: `sd1_source/XWINDOWS/c_list.cpp:287-298` (`m_selected` indexing at `:289`/`:293`).
- Reference: `ref/rea/ida/XWINDOWS/asm/10002840.asm` case `0x38D` `0x10002927..0x10002982`; `0x10002950` shift/`lea`, `0x1000295f repne scasb` with no `cmp` against `m_count`. This is the XWINDOWS copy of the class whose WS_LIST counterpart is #321.
- Effect: out-of-bounds read/write through `m_items[m_selected]` on a notify message with an invalid selection.
- Reconstruction status: fixed in develop (2027-01-02): local WS_LIST NOTIFY_ACTION requires m_selected in [0, m_count) before indexing text; tests: group3_xwindows (local_list_notify_and_text_bounds); build.ps1 -Target XWINDOWS: OK.

### 477. `XWINDOWS` local `WS_BACKGROUND`/`WS_LIST` fields are uninitialized until their first messages (`XWINDOWS`, `0x10001080` / `0x10001130` / `0x100016B0` / `0x10002130` / `0x100021B0` / `0x10002730`)

- Source: `sd1_source/XWINDOWS/b_background.cpp:8-19,21-127,194-204`; `sd1_source/XWINDOWS/c_list.cpp:7-14,16-139,146,175,236,246,289-291,338-355,449,546,557`.
- The local widget constructors/`Init` do not initialize the flags (`+0x0A04`), list fields (`+0x5254`/`+0x5220`/`+0x5224`) that are read by later message/realize paths.
- Reference: `ref/rea/ida/XWINDOWS/asm/10001080.asm`/`10001130.asm` have no store to `+0A04h` while `100016B0.asm` reads it; `10002130.asm` constructor and `100021B0.asm` `Init` omit `+5254/+5220/+5224`, which `10002730.asm` reads.
- Effect: garbage flags/list state before the first `SET_FLAGS`/init message, causing random behaviour.
- Reconstruction status: fixed in develop (2027-01-02): local WS_BACKGROUND/WS_LIST constructors and Init initialize flags, hover/visibleRows, rects, faces and render-state fields; tests: group3_xwindows (local_widget_fields_and_init_checks); build.ps1 -Target XWINDOWS: OK.

### 478. `XWINDOWS` ignores widget `Init` results and dereferences unchecked `new` results (`XWINDOWS`, `0x10003CB0` / `0x100021B0`)

- Source: `sd1_source/XWINDOWS/d_manager.cpp:234-239` (result of widget `Init` ignored); `sd1_source/XWINDOWS/c_list.cpp:50-51` (unchecked allocation/creation).
- Reference: `ref/rea/ida/XWINDOWS/asm/10003CB0.asm` lines 79-91 call `Init` without a `test` and continue at `0x10003D6C mov eax,esi`; `100021B0.asm` lines 80-90 branch on a NULL `new` result (`0x100022AA xor eax,eax`; `0x100022B2 mov edx,[eax]`) and still dereference it.
- Effect: widgets remain half-initialized after a failed `Init`, and an allocation failure dereferences NULL.
- Reconstruction status: fixed in develop (2027-01-02): CreateWidget checks widget Init result and deletes it on failure; local WS_LIST Init checks new/Init result of m_bgChild; tests: group3_xwindows (local_widget_fields_and_init_checks); build.ps1 -Target XWINDOWS: OK.

### 479. `WS_BACKGROUND` leaves `m_flags` (`+0x0A04`) uninitialized until `SET_FLAGS` (`WS_BACKGROUND`, `0x10001080` / `0x10001160` / `0x100016A0`)

- Source: `sd1_source/WS_BACKGROUND/WS_BACKGROUND.cpp:8-127,202-218` (`m_flags` is not initialized by `CreateEntity`/`Init`, read in `Realize`).
- Reference: `ref/rea/ida/WS_BACKGROUND/asm/10001080.asm`/`10001160.asm` have no store to `+0A04h`; `100016A0.asm` reads the field during realize.
- Effect: garbage flags/visibility/state before the first `SET_FLAGS` message.
- Reconstruction status: fixed in develop (2027-01-02): added standalone constructor (via existing header guard) and Init reset initializing m_flags and all widget fields; tests: group3_ws_background (fields_initialized_before_messages); build.ps1 -Target WS_BACKGROUND: OK.

### 480. `WS_BUTTON` destructor reads uninitialized `m_bg` and calls `m_api` after an early `Init` failure (`WS_BUTTON`, `0x100011A0` / `0x100011F0`)

- Source: `sd1_source/WS_BUTTON/WS_BUTTON.h:18-23`; `sd1_source/WS_BUTTON/WS_BUTTON.cpp:69-110` (destructor releases `m_bg` at `+0x10EC` and calls through `m_api`; `Init` has early returns before the field stores at `:110`).
- Reference: `ref/rea/ida/WS_BUTTON/asm/100011A0.asm` lines 8-19 `0x100011a3`/`0x100011b3`/`0x100011c3` without checks; `100011F0.asm` early returns `0x100011fd`/`0x10001226`/`0x100012a6` before the store at `0x100012e2`.
- Effect: garbage background release/NULL API call on destruction after failed `Init`.
- Reconstruction status: fixed in develop (2027-01-02): constructor initializes m_api/m_bg and widget state; destructor checks m_api before sending delete; tests: group3_ws_button (failed_init_destructor_is_safe); build.ps1 -Target WS_BUTTON: OK.

### 481. `WS_EDITSTRING` destructor reads uninitialized `m_bg`/`m_api` after an early `Init` failure (`WS_EDITSTRING`, `0x10001120` / `0x10001170`)

- Source: `sd1_source/WS_EDITSTRING/WS_EDITSTRING.h:19-23`; `sd1_source/WS_EDITSTRING/WS_EDITSTRING.cpp:25-75`.
- Reference: `ref/rea/ida/WS_EDITSTRING/asm/10001120.asm` lines 8-19 `0x10001123`/`0x10001133`/`0x10001143` without checks; `10001170.asm` early returns `0x10001183`/`0x100011ac` before the store at `0x1000128b`.
- Effect: NULL/garbage dereference or resource release on destruction after failed `Init`.
- Reconstruction status: fixed in develop (2027-01-02): constructor initializes API/bg/widget fields, Init sets m_bg sentinel early, destructor guards m_api; tests: group3_ws_editstring (failed_init_destructor_is_safe); build.ps1 -Target WS_EDITSTRING: OK.

### 482. `WS_EDITSTRING::Init` leaves `m_rect`, `m_clip` and `m_caretOn` uninitialized and `Layout` publishes them (`WS_EDITSTRING`, `0x10001170` / `0x100015A0`)

- Source: `sd1_source/WS_EDITSTRING/WS_EDITSTRING.cpp:25-75,126,151-177,200-205,221-237`.
- `Init` misses stores to `m_rect` (`+0x10A0`), `m_clip` (`+0x10B4..0x10C3`) and `m_caretOn` (`+0x10E0..0x10EF`); `Layout` reads `m_rect.top/left` and publishes the uninitialized `m_clip`.
- Reference: `ref/rea/ida/WS_EDITSTRING/asm/10001170.asm` store list omits those offsets; `100015A0.asm` (`Layout`) reads them.
- Effect: garbage layout/clip/caret state before the first geometry message.
- Reconstruction status: fixed in develop (2027-01-02): constructor and Init zero-initialize m_rect, m_clip and m_caretOn before Layout can publish them; tests: group3_ws_editstring (init_and_layout_fields_are_initialized); build.ps1 -Target WS_EDITSTRING: OK.

### 483. `WSPOPUP` `IDF::Open`/`LoadIndex`/`Close` leak handles/keys and close `-1` (`WSPOPUP`, `0x10001600` / `0x100016D0` / `0x10001730`)

- Source: `sd1_source/WSPOPUP/d_idf.cpp:26-79` (`Open`/`LoadIndex`), `:81-106` (`Close`).
- Reference: `ref/rea/ida/WSPOPUP/asm/10001600.asm` lines 17-26 `0x10001640..0x10001666`/`0x10001669..0x10001676`; `100016D0.asm` lines 10-14; `10001730.asm` (`Close`/`~IDF`). `Open` returns 0 on `ReadFile`/`LoadIndex` failure without `CloseHandle`; `LoadIndex` leaves dangling `m_keys` on failure; `Close` treats `-1` as open.
- Effect: handle/array leaks on malformed IDF and `CloseHandle(-1)`.
- Reconstruction status: fixed in develop (2027-01-02): Close/destructor ignore null/INVALID_HANDLE_VALUE, Open closes on ReadFile/LoadIndex failure and resets handle, LoadIndex clears dangling arrays on failure; tests: group3_wspopup (idf_open_and_record_bounds); build.ps1 -Target WSPOPUP: OK.

### 484. `WSPOPUP` `IDF::LoadRecord` accepts negative indices and skips `m_currentRecord` on cache hits (`WSPOPUP`, `0x10001800`)

- Source: `sd1_source/WSPOPUP/d_idf.cpp:108-152`.
- Reference: `ref/rea/ida/WSPOPUP/asm/10001800.asm` lines 22-25 signed `cmp`/`jl` (negative index accepted), `0x1000186c mov eax,[edi+esi*4]`; cache-hit path `0x100018a3..0x100018e7` returns without writing `m_currentRecord`, whereas the disk path stores it at `0x1000192e`.
- Effect: negative-index reads before the offset table and stale `m_currentRecord` on repeated records.
- Reconstruction status: fixed in develop (2027-01-02): LoadRecord rejects negative indices and updates m_currentRecord on cache hits; tests: group3_wspopup (idf_open_and_record_bounds); build.ps1 -Target WSPOPUP: OK.

### 485. `WSPOPUP::Draw` dereferences an unchecked `GetCamera(0)` result (`WSPOPUP`, `0x10002000` / `0x10002430`)

- Source: `sd1_source/WSPOPUP/e_wspopup.cpp:125,139` (`SetFontCacheClipRect(&cameraView->m_rect)`).
- Reference: `ref/rea/ida/WSPOPUP/asm/10002000.asm` lines 10-14 call `[eax+12Ch]` (`GetCamera`) and `mov edi,eax` without a `test`, using the result at `0x100020dd`/`0x100020e3`; call site `10002430.asm`.
- Effect: NULL dereference when camera slot 0 is absent.
- Reconstruction status: fixed in develop (2027-01-02): Draw returns early when GetCamera(0) returns null; tests: group3_wspopup (draw_and_init_resources_failure); build.ps1 -Target WSPOPUP: OK.

### 486. `WSPOPUP2::Init` ignores a failed `InitResources()` result and returns success (`WSPOPUP`, `0x100028E0`)

- Source: `sd1_source/WSPOPUP/f_wspopup2.cpp:19,37`.
- Reference: `ref/rea/ida/WSPOPUP/asm/100028E0.asm` `0x1000294d call sub_10001CA0` (`InitResources`) with no `test`, followed by `0x100029c3 mov eax,1`.
- Effect: `Init` returns 1 with missing resources, leading to later invalid sprite/font use.
- Reconstruction status: fixed in develop (2027-01-02): WSPOPUP2::Init returns 0 when InitResources fails; tests: group3_wspopup (draw_and_init_resources_failure with allocation failure injection); build.ps1 -Target WSPOPUP: OK.

### 487. `WS_SPIN` leaves `m_unusedChild` uninitialized and its destructor reads uninitialized children/API after a failed `Init` (`WS_SPIN`, `0x10001000` / `0x10001090` / `0x10001120`)

- Source: `sd1_source/WS_SPIN/WS_SPIN.h:16-24,18-19,73`; `sd1_source/WS_SPIN/WS_SPIN.cpp:21-33,46-54`.
- `m_unusedChild` (`+0xFC`) is never assigned but is used in `Init` (`SET_FLAGS`) and the destructor (`DELETE_ENTITY`); the destructor after a failed `Init` also reads uninitialized `m_btnLeft`/`m_btnRight`/`m_api` (covering B17-WS2-M01 and M02).
- Reference: `ref/rea/ida/WS_SPIN/asm/10001000.asm` has no store to `+0FCh`; `10001120.asm` `0x1000124a mov ecx,[esi+0FCh]`/`0x1000125f`/`0x10001266`, early returns `0x1000113a`/`0x10001163`; `ref/rea/ida/WS_SPIN/asm/10001090.asm` `0x10001093`/`0x1000109f`/`0x100010a1`/`0x100010a3`, `0x100010bc`/`0x100010df`/`0x100010a3`.
- Effect: `SET_FLAGS` targets a garbage child/entity handle; destruction dereferences garbage/`NULL` `m_api`.
- Reconstruction status: fixed in develop (2027-01-02): constructor/Init initialize m_unusedChild, buttons, API and widget state; destructor guards m_api; SET_FLAGS to unused child only when non-zero; tests: group3_ws_spin (initializes_fields_and_checks_child_creation); build.ps1 -Target WS_SPIN: OK.

### 488. `WS_HMENU` destructor reads `m_bg` and calls `m_api` after an early `Init` failure (`WS_HMENU`, `0x10001050` / `0x10001150` / `0x10001200`)

- Source: `sd1_source/WS_HMENU/WS_HMENU.h:28-32`; `sd1_source/WS_HMENU/WS_HMENU.cpp:67-104`.
- Reference: `ref/rea/ida/WS_HMENU/asm/10001050.asm` constructor has no store to `+21FCh`; `10001200.asm` early returns at `0x1000121a`/`0x10001243` before the store at `0x10001303`; `10001150.asm` destructor `0x10001153`/`0x1000115f`/`0x10001163`/`0x10001173` without checks.
- Effect: garbage background release/NULL API call on destruction after failed `Init`.
- Reconstruction status: fixed in develop (2027-01-02): constructor initializes API/bg and widget state, Init sets m_bg sentinel early and resets geometry, destructor guards m_api; tests: group3_ws_hmenu (failed_init_destructor_and_geometry_are_safe); build.ps1 -Target WS_HMENU: OK.

### 489. `WS_PROGRESS` destructor reads uninitialized `m_child` and calls `m_api` after an early `Init` failure (`WS_PROGRESS`, `0x10001050` / `0x100011C0` / `0x10001210`)

- Source: `sd1_source/WS_PROGRESS/WS_PROGRESS.h:18-22`; `sd1_source/WS_PROGRESS/WS_PROGRESS.cpp:70-101`.
- Reference: `ref/rea/ida/WS_PROGRESS/asm/10001050.asm` constructor has no store to `+190`; `10001210.asm` early returns at `0x10001225`/`0x1000124e` before the store at `0x100012fb`; `100011C0.asm` destructor `0x100011c3`/`0x100011cf`/`0x100011d3`/`0x100011e3` without checks.
- Effect: garbage child release/NULL API call on destruction after failed `Init`.
- Reconstruction status: fixed in develop (2027-01-02): Added WS_PROGRESS constructor initializing m_api/m_service/m_child/m_texture/m_notifyOwner/m_text; destructor requires non-null m_api before deleting child; tests: ws_progress_constructor_initializes_child_and_destructor_safe; WS_PROGRESS built OK.

### 490. `WS_SLIDER` destructor reads uninitialized `m_child` and calls `m_api` after an early `Init` failure (`WS_SLIDER`, `0x10001090` / `0x10001120` / `0x10001170`)

- Source: `sd1_source/WS_SLIDER/WS_SLIDER.h:17-21`; `sd1_source/WS_SLIDER/WS_SLIDER.cpp:26-62`.
- Reference: `ref/rea/ida/WS_SLIDER/asm/10001090.asm` has no store to `+104`; `10001170.asm` early returns at `0x10001185`/`0x100011ae`; `10001120.asm` destructor `0x10001123`/`0x1000112f`/`0x10001133`/`0x10001143` without checks.
- Effect: garbage child release/NULL API call on destruction after failed `Init`.
- Reconstruction status: fixed in develop (2027-01-02): Initialize m_api/m_child (and related state) in constructor and guard destructor command send on both m_child and m_api; tests: group5_test_ws_slider.cpp (`ws_slider_failed_init_destructor_does_not_touch_uninitialized_child`); WS_SLIDER exit=0.

### 491. `SUN::LoadWeatherIni` loops forever on an unknown key or a line with leading whitespace (`SUN`, `0x10001FC0`)

- Source: `sd1_source/SUN/SUN.cpp:419-443`: on an unrecognized key/leading-space line the code calls `SetFilePointer` with `-1` (rewinding) and `continue` returns to the same character without advancing the read position.
- Reference: `ref/rea/ida/SUN/asm/10001FC0.asm` `0x1000295d` (`SetFilePointer` rewind), `0x1000296d..0x10002987`, and `0x1000298d jmp def_10002A8A` back to `0x100028f4`; `notes/sun.md:142-143` incorrectly describes this as skipping to the next key.
- Effect: loading a customized `weather.ini` containing an unknown key or an indented line hangs the process in an infinite loop.
- Reconstruction status: fixed in develop (2027-01-02): On unknown keys or leading-whitespace lines advance to end of line before continuing instead of rewinding forever; same skip added in CinemaSun loader; tests: group5_test_sun.cpp (`sun_load_weather_bounds_and_unknown_lines`); SUN exit=0.

### 492. `CSmokeContainer::Init` stores an unchecked `GetService(...,3)` result in `g_soundService` (`Smoke`, `0x10002160` / `0x100012D0` / `0x100011C0`)

- Source: `sd1_source/Smoke/d_container.cpp:29-30` (`g_soundService = (SOUND_API *)api->GetService(...,3)`); `sd1_source/Smoke/b_fire.cpp:23-27,49-54,61-66,72-100` (`CFireFort` calls through it).
- Reference: `ref/rea/ida/Smoke/asm/10002160.asm` `0x100021d1 mov dword_10009860,eax` with no `test`; calls through `g_soundService` at `100012D0.asm` `0x100012ee`/`0x1000134d`/`0x1000138f` and `100011C0.asm` `0x100011d3`.
- Effect: NULL sound-service dereference in smoke/fire sound playback when layer 3 is unavailable.
- Reconstruction status: fixed in develop (2027-01-02): CFireFort guards every g_soundService call (release/play/set-param) and initializes m_invDuration in constructor/Init; tests: smoke_sound_service_null_is_safe; Smoke built OK.

### 493. `CSmoke::Init` divides `1.0f / duration` when `duration == 0` (`Smoke`, `0x10001970` / `0x10002220`)

- Source: `sd1_source/Smoke/c_smoke.cpp:52-53,75-77,130` (`elapsedFraction = ... / duration`); `sd1_source/Smoke/d_container.cpp:56,79` passes `duration` without validation.
- Reference: `ref/rea/ida/Smoke/asm/10001970.asm` `0x10001a05 fild`, `0x10001a09 fst`, `0x10001a0c fld 1.0`, `0x10001a12 fdiv st,st(1)` with no zero test; `10002220.asm` passes the unvalidated duration.
- Effect: division by zero yields inf/NaN (`elapsedFraction` becomes NaN from `inf * 0`), corrupting smoke lifetimes/rendering.
- Reconstruction status: fixed in develop (2027-01-02): CSmoke::Init sets m_invDuration to 0 when duration is zero instead of dividing by zero; tests: smoke_zero_duration_avoids_division_by_zero; Smoke built OK.

### 494. `SHADER::Init` `memcpy`s from an unchecked `GetGameConfig()` result (`SHADER`, `0x100011C0`)

- Source: `sd1_source/SHADER/SHADER.cpp:77`: `memcpy(g_interface, m_api->GetGameConfig(), sizeof(g_interface))` with no NULL check.
- Reference: `ref/rea/ida/SHADER/asm/100011C0.asm` `0x100013b2`/`0x100013b4 call [edx+7Ch]` (`GetGameConfig`), `0x100013bc mov esi,eax`, `0x100013c5 rep movsd` with no `test`; same class as TACTICLOGIC #318.
- Effect: NULL source dereference in `Init` if the game config is unavailable.
- Reconstruction status: fixed in develop (2027-01-02): SHADER::Init checks GetGameConfig() for null before memcpy into g_interface; tests: shader_init_initializes_fade_fields_and_handles_null_config; SHADER built OK.

### 495. `SKIP_TIME` `IDF` leaks handles/offsets, closes `-1`, accepts negative indices and skips `m_currentRecord` on cache hits (`SKIP_TIME`, `0x10001140` / `0x10001270` / `0x10001340` / `0x10001210` / `0x100010D0`)

- Source: `sd1_source/SKIP_TIME/b_idf.cpp:19-72` (`Open`), `:74-100` (`LoadIndex`), `:102-146` (`LoadRecord`/`Close`/`~IDF` area).
- Reference: `ref/rea/ida/SKIP_TIME/asm/10001140.asm` `0x1000119e`/`0x100011a2` and `0x100011b0`/`0x100011b4` (`Open` failure returns without `CloseHandle`/cleanup); `10001270.asm` `0x100012c9`/`0x100012cd`; `10001340.asm` `0x10001362`/`0x100013ac`, cache-hit path `0x100013e3..0x10001427` versus disk store `0x1000146e` (`m_currentRecord`), `10001210.asm` `0x10001216..0x10001221` (`CloseHandle` without `-1` test), `100010D0.asm` destructor; `LoadIndex` ignores `LoadRecord` failures and leaks `m_offsets`.
- Effect: handle/memory leaks, `CloseHandle(-1)`, negative-index reads and stale `m_currentRecord`.
- Reconstruction status: fixed in develop (2027-01-02): SKIP_TIME `IDF` closes/frees on failures, avoids `CloseHandle(-1)`, bounds filename copy, rejects negative indices, updates `m_currentRecord` on cache hits, and frees partial index allocations; tests: test_group1_skiptime.cpp (`skip_time_idf_open_load_cache_and_failure_cleanup`); SKIP_TIME build.ps1 OK; group1_skiptime 7 tests / 34 checks / 0 failures.

### 496. `SKIP_TIME` destructor calls through NULL/uninitialized world API/node fields after a failed `Init` (`SKIP_TIME`, `0x10002E10` / `0x10002DD0`)

- Source: `sd1_source/SKIP_TIME/SKIP_TIME.h:106-112`; `sd1_source/SKIP_TIME/d_main.cpp:51-54,56-81`.
- The destructor calls `m_world.api->GetSetTimeScale` and `nodeApi->ReleaseSprite` without checking the world API/node fields, which are NULL/uninitialized when `Init` returned early (`CreateEntity` does not zero them).
- Reference: `ref/rea/ida/SKIP_TIME/asm/10002E10.asm` `0x10002e13`/`0x10002e1f`/`0x10002e23`/`0x10002e2a`/`0x10002e2c`/`0x10002e2f`/`0x10002e46`/`0x10002e48` without checks; `10002DD0.asm` (`CreateEntity`) does not initialize the object.
- Effect: access violation on destruction after a failed `Init`.
- Reconstruction status: fixed in develop (2027-01-02): Added `SKIP_TIME` constructor initializing world api/node/service pointers and sprite handle; destructor checks node API and world API before calls; tests: test_group1_skiptime.cpp (`skip_time_destructor_handles_fresh_and_failed_init_objects`); SKIP_TIME build.ps1 OK; group1_skiptime 7 tests / 34 checks / 0 failures.

### 497. `SKIP_TIME::Execute` dereferences unchecked `GetCamera(0)` and `GetGameConfig()` results (`SKIP_TIME`, `0x100032A0`)

- Source: `sd1_source/SKIP_TIME/d_main.cpp:397,405-443,456-458`.
- Reference: `ref/rea/ida/SKIP_TIME/asm/100032A0.asm` `0x100032c1..0x100032d6 call [edx+12Ch]` (`GetCamera`) result in `edi` with no `test`, `0x1000343a mov [edi+34h]`; `0x100034fa..0x10003505 call GetGameConfig` followed by `test byte ptr [eax+14h],1` with no NULL test. Entry #138 covers only `Init`.
- Effect: NULL dereference every frame when camera slot 0 or the game config is unavailable.
- Reconstruction status: fixed in develop (2027-01-02): `Execute` checks camera record and game config results before dereferencing them; tests: test_group1_skiptime.cpp (`skip_time_execute_tolerates_missing_camera_and_config`); SKIP_TIME build.ps1 OK; group1_skiptime 7 tests / 34 checks / 0 failures.

### 498. `Fakels_Group` dereferences unchecked `GetTrack`/`GetLight` results in `ProcessMessage`/`Execute` (`Fakels_Group`, `0x10001270` / `0x100015A0`)

- Source: `sd1_source/Fakels_Group/Fakels_Group.cpp:138,139,182-187,221-223,245-246`.
- Reference: `ref/rea/ida/Fakels_Group/asm/10001270.asm` `0x100013a0 call [edx+54h]` (`GetTrack`), `0x100013a3 mov esi,eax`, `0x100013ac..0x100013b0 strncmp` without a test; `0x100014f2 call [edx+0A0h]` (`GetLight`), `0x100014fe lea esi,[eax+0Ch]`, `0x10001501 add eax,24h` and writes with no test; `100015A0.asm` `0x10001653`/`0x10001656`/`0x1000165a`, `0x100016df`/`0x100016e5`/`0x100016e7`. Not covered by #384-#386.
- Effect: NULL dereference in message animation/light updates when the track/light lookup fails.
- Reconstruction status: fixed in develop (2027-01-02): ProcessMessage skips null GetTrack and guards GetLight writes; Execute skips null GetTrack and GetLight; Realize/Execute guard missing renderer; tests: test/behavior/group2_test_fakels_group.cpp (fakels_group_execute_updates_frame_zero_and_guards_null_results); Fakels_Group OK.

### 499. `FISH_GROUP::Init(float x, float z)` ignores its arguments and spawns the school around the origin (`Fish`, `0x10001860` / `0x10001460` / `0x10001990`)

- Source: `sd1_source/Fish/c_fish_group.cpp:26-40` (`m_x = cos(...) * dist`, `m_z = sin(...) * dist` from the origin); `sd1_source/Fish/b_fish.cpp:59` (`Spawn` passes camera coordinates); `sd1_source/Fish/FISH.h:49`.
- Reference: `ref/rea/ida/Fish/asm/10001860.asm` (195 bytes) reads only `rand`/`sin`/`cos` and never reads `arg_0`/`arg_4`; `10001460.asm` `0x100014ef`/`0x100014f2`/`0x100014f6` passes the view coordinates, which `10001520.asm`/`100016e8.asm` and `10001990.asm` use for the update comparison. All rows match 100%.
- Effect: fish groups spawn around world origin instead of the camera/player position, so they appear far from the player until the update logic compares against the real coordinates.
- Reconstruction status: fixed in develop (2027-01-02): `FISH_GROUP::Init(x, z)` now offsets the spawn position by the supplied camera/player coordinates; tests: test_group1_fish.cpp (`fish_group_init_uses_position_arguments`); Fish build.ps1 OK; group1_fish 4 tests / 15 checks / 0 failures.

### 500. `zombi` `IDF` closes `-1`, leaks handles/offsets, copies the filename without bound and skips `m_currentRecord`/scans stale fields (`zombi`, `0x100011C0` / `0x100012D0` / `0x100013E0` / `0x100015C0`)

- Source: `sd1_source/zombi/b_idf.cpp:26-61` (`Open`/`~IDF`), `:73-87` (`Close`), `:97-145` (`LoadIndex`/`LoadRecord`), `:150-165` (`FindField`).
- Reference: `ref/rea/ida/zombi/asm/100011C0.asm` `0x100011eb`/`0x100011f1`/`0x10001205`/`0x10001276..0x10001281`; `100012D0.asm` `0x1000131b`/`0x1000132d`/`0x10001361`/`0x1000136c`; `100013E0.asm` `0x10001402`/`0x10001483..0x100014c7`/`0x1000150e`; `100015C0.asm` `0x100015d6`. Rows match 100%.
- Effect: handle/memory leaks, `CloseHandle(-1)`, unbounded `strcpy` into `m_filename`, ignored `LoadRecord` failures, negative-index/cache-hit stale `m_currentRecord`, and `FindField` scanning stale record fields.
- Reconstruction status: fixed in develop (2027-01-02): Fix zombi IDF cleanup/invalid handle/bounded filename/negative record/cache m_currentRecord and FindField LoadRecord failure guard; tests: group4_test_zombi.cpp zombi_idf_open_failure_cache_and_negative_records; zombi OK (build.ps1 -Target zombi).

### 501. `zombi::Init`/`LoadActions` read uninitialized `m_actions` and trust IDF data/capacities (`zombi`, `0x100016F0` / `0x10004300` / `0x10001930` / `0x10004DF0` / `0x10002FA0`)

- Source: `sd1_source/zombi/c_logic.cpp:41-42,162,227,229`; `sd1_source/zombi/d_ai.cpp:402,524-530,978-1030,1034`.
- `Init` reads `m_actions[0]` before the `memset` that clears the array; `LoadActions` includes `recordCount` as a valid loop index, passes NULL `FindField` results to `strcmpi`/`strlen`/`sscanf`, uses an uninitialized `animFileName`, stores `sab1`/`sab2` without a 2-entry cap and `m_points` without the 100-entry cap, computes `% m_id` without a zero check, and overflows `m_actionsPath[60]`/`fileName[80]`.
- Reference: `ref/rea/ida/zombi/asm/100016F0.asm` `0x100017c4`/`0x100017d5`; `10004300.asm` `0x10004ba1`/`0x10004ba7`/`0x10004ce8`/`0x10004d5e..0x10004dca`; `10001930.asm` `0x10001cdf..0x10001d29`; `10004DF0.asm`; `10002FA0.asm` `0x10002ffd`. Extends #64/#87/#90 to these sub-defects.
- Effect: undefined behaviour/garbage action state at startup, NULL dereferences and buffer overflows on modified or malformed character action IDFs, and division by zero when `m_id == 0`.
- Reconstruction status: fixed in develop (2027-01-02): Initialize m_actions/avoidDirection, validate IDF fields and loop bounds in LoadActions/LoadSounds, cap sab/m_points arrays, bound paths/payload copies, and guard modulo-by-zero m_id; tests: group4_test_zombi.cpp zombi_constructor_and_init_initialize_state, zombi_load_actions_clears_and_handles_malformed_files, zombi_update_ai_uses_y_z_speech_position_and_handles_zero_id; zombi OK (build.ps1 -Target zombi).

### 502. `MAN` `IDF` closes `-1`, leaks handles/offsets, copies the filename without bound and skips `m_currentRecord`/scans stale fields (`MAN`, `0x100012A0` / `0x100014A0`)

- Source: `sd1_source/MAN/b_idf.cpp:47-64,88-109,112-148,151-165`.
- Reference: `ref/rea/ida/MAN/asm/100012A0.asm` `0x100012bb`/`0x100012c1`/`0x100012f8`/`0x1000130b`; `100014A0.asm` `0x100014c2`/`0x100015ce`. Rows match 100%.
- Effect: handle/memory leaks, `CloseHandle(-1)`, unbounded `strcpy`, ignored `LoadRecord`, negative-index/cache-hit stale `m_currentRecord`, and `FindField` scanning stale fields.
- Reconstruction status: fixed in develop (2027-01-02): Fix MAN IDF failure cleanup, Close invalid handle, bounded filename, header/record validation, negative record rejection, and cache-hit m_currentRecord update; tests: group4_test_man.cpp man_idf_open_failure_cache_and_negative_records; MAN OK (build.ps1 -Target MAN).

### 503. `MAN::LoadActions` only clears on a successful open, loops without limit and trusts IDF field results/capacities (`MAN`, `0x10003F00` / `0x10001A80`)

- Source: `sd1_source/MAN/d_logic.cpp:752-782`; `sd1_source/MAN/c_man.cpp:195,197`.
- `memset(m_actions)` runs only when `IDF::Open` succeeds; the read loop is an unbounded `while (1)`; `FindField` results are passed to `strlen`/`strcmp`/`sscanf` without NULL checks; `sab1`/`sab2` are stored without the 2-entry cap.
- Reference: `ref/rea/ida/MAN/asm/10003F00.asm` `0x10004836`/`0x10004868`/`0x100048e8..0x100048f4` (loop/cap), `10001A80.asm` `0x10001dc7..0x10001e11`. Entry #64 covers only the NULL `speed` field for 4-column IDFs.
- Effect: stale action arrays on failed open, unbounded reads/overflows with malformed IDFs, NULL dereferences in string functions and `sab1`/`sab2` overflow past their arrays.
- Reconstruction status: fixed in develop (2027-01-02): Clear m_actions before Open attempt, bound action record loop, NULL-check IDF fields, bound sscanf name, and cap sab arrays; tests: group4_test_man.cpp man_load_actions_clears_on_failed_open_and_handles_missing_fields (existing test_man_actions also passes); MAN OK (build.ps1 -Target MAN).

### 504. `drunkard` `DRUNKARD_IDF` closes `-1`, leaks handles/offsets and skips `m_currentRecord` on cache hits (`drunkard`, `0x10002570` / `0x10002770`)

- Source: `sd1_source/drunkard/d_file.cpp:51-67,81-96,105-145,154-166`.
- Reference: `ref/rea/ida/drunkard/asm/10002570.asm` `0x1000258b`/`0x10002591`/`0x100025c8`/`0x100025db`; `10002770.asm` `0x10002792`/`0x1000289e`. Rows match 100%.
- Effect: handle/memory leaks, `CloseHandle(-1)`, unbounded filename copy, negative-index reads and stale `m_currentRecord`.
- Reconstruction status: fixed in develop (2027-01-02): Fix DRUNKARD_IDF failure cleanup, invalid handle Close, bounded filename, negative record rejection, and cache-hit m_currentRecord update; tests: group4_test_drunkard.cpp drunkard_idf_open_failure_cache_and_negative_records; drunkard OK (build.ps1 -Target drunkard).

### 505. `drunkard::Init`/`LoadAnimSet`/`Execute` read uninitialized `m_anims`, trust IDF data/capacities and divide by zero (`drunkard`, `0x100011D0` / `0x10001BC0` / `0x100016F0` / `0x100012F0`)

- Source: `sd1_source/drunkard/b_drunkard.cpp:33-34,74,77,186-194,218-223,326-358,193,222`.
- `Init` reads `m_anims[0]` before initialization; `LoadAnimSet` includes `recordCount`, passes NULL `FindField` results to `strcmpi`/`strcat`/`strlen`/`sscanf`, and loops `while (1)` without a capacity cap; `Execute` divides by `m_totalWeight == 0` (continues after a `MessageBox`) and computes `% m_id` when `m_id == 0`; `sprintf` into `m_modelPath[80]` is unbounded.
- Reference: `ref/rea/ida/drunkard/asm/100011D0.asm` `0x1000127b`/`0x10001281`; `10001BC0.asm` `0x100021b8..0x100021c1`/`0x100021a6`/`0x100021ac`/`0x10002202`/`0x10002207`/`0x100022a4`/`0x100022a9`/`0x100022d4`/`0x100022d9`/`0x10002357..0x100023c6`; `100016F0.asm` `0x10001791`/`0x100017be`/`0x100018af`/`0x100017aa`/`0x1000189b`; `100012F0.asm` `0x10001369..0x10001392`. Entry #87 does not cover `m_modelPath`.
- Effect: garbage animation state on failed load, NULL dereferences/overflows on malformed IDFs, integer division by zero on empty weights or zero model id, and buffer overflow on long model paths.
- Reconstruction status: fixed in develop (2027-01-02): Initialize DRUNKARD/m_anims, bound LoadAnimSet record loop by `DRUNKARD_MAX_ANIMS` and action loop by `DRUNKARD_ANIM_NAME_ROW_COUNT`, validate IDF fields, sum `m_totalWeight` over all `m_anims[0..DRUNKARD_MAX_ANIMS-1]`, guard zero-weight/%m_id division in Execute, and bound model path/payload copies; tests: group4_test_drunkard.cpp drunkard_constructor_and_init_initialize_state, drunkard_execute_handles_zero_weights_and_zero_id, drunkard_load_anim_set_handles_missing_and_malformed_files, drunkard_load_anim_set_bounds_record_count_and_sums_anim_weights; drunkard built OK.


### 506. `BLOOD_ITEM::Update` uses `m_free &= (y < 0)`, so a busy slot is never freed (`Blood`, `0x10001760`)

- Source: `sd1_source/Blood/BLOOD_ITEM.cpp:9,45,50,71`; `sd1_source/Blood/BLOOD.cpp:75`.
- When `m_free == 0`, the code executes `m_free &= (y < 0)`, which is always 0 for a 0 left operand; `m_free` therefore never becomes 1, particles are never reused, active particles remain until removal and the array keeps reallocating/growing.
- Reference: `ref/rea/ida/Blood/asm/10001760.asm` `0x10001766 test al,al; jnz` (skips busy slots), `0x10001806..0x1000181a` computes the condition, and `0x1000181c and [ebx+4],al` updates `m_free` with `0 & al`.
- Effect: dead/expired blood particles are not returned to the free pool; long sessions accumulate particles and grow allocations.
- Reconstruction status: fixed in develop (2027-01-02): Update tracks whether all vertices fell below ground and sets m_free to 1 only then, allowing busy slots to be reused; tests: test/behavior/group2_test_blood.cpp (blood_item_frees_slot_after_all_vertices_fall); Blood OK.

### 507. `FALL::Execute` reads uninitialized state/velocity fields before the first message and dereferences an unchecked `GetTrack` result (`FALL`, `0x10001000` / `0x10001180` / `0x10001210` / `0x10001E0C`)

- Source: `sd1_source/FALL/FALL.h:61-64`; `sd1_source/FALL/b_fall.cpp:29-44,56-70,83-88,122,132,160,166,194,231-233`.
- `Execute` reads `m_state`/`m_mass`/`m_velocity`/`m_angularVelocity` before a `ProcessMessage(0x0E)` initializes them; it also uses the unchecked `GetTrack(...)` result as `group->m_vertexCount`.
- Reference: `ref/rea/ida/FALL/asm/10001000.asm` constructor clears only `+84`/`+104`/`+140`; `10001180.asm` `Init` writes `+184`/`+188`/`+C`/`+178..0x17F` but not those fields; `10001210.asm` reads `+158`/`+160`/`+16C`; `0x10001e0c call [edx+54h]` (`GetTrack`), `0x10001e0f mov edx,[eax+8]` with no test. Entry #274 covers only `BuildChainList`/`GetEntity`.
- Effect: undefined physics state before initialization and NULL dereference when `GetTrack` fails.
- Reconstruction status: fixed in develop (2027-01-02): added FALL constructor initializing state/mass/velocities/API pointers; Execute guards uninitialized API/service and null GetTrack group/points; tests: group3_fall (uninitialized_state_and_missing_track_are_safe); build.ps1 -Target FALL: OK.

### 508. `FORT_CANNON::ProcessMessage(MSG_FORT_CANNON_GET_SHOTS)` writes through a payload-supplied pointer without validation (`FORT_CANNON`, `0x100015D0`)

- Source: `sd1_source/FORT_CANNON/b_cannon.cpp:233-238`.
- `MSG_FORT_CANNON_GET_SHOTS` (`0xCA00`) takes the first payload dword as an output pointer and writes `*shotOut = &m_shots[0]` without checking NULL or payload length.
- Reference: `ref/rea/ida/FORT_CANNON/asm/100015D0.asm` lines 217-227: `0x10001845 cmp ecx,0CA00h`, `0x10001851 mov eax,[eax]` (payload pointer), `0x10001853 lea edx,[esi+22Ch]`, `0x10001859 mov [eax],edx` with no `test eax,eax`. Only #227/#228 existed in the bug log.
- Effect: an arbitrary/NULL pointer from the message payload is written to (crash or memory corruption); malformed or spoofed messages control the destination.
- Reconstruction status: fixed in develop (2027-01-02): MSG_FORT_CANNON_GET_SHOTS validates the output pointer for NULL before writing and rejects a nonzero `head.id` shorter than `sizeof(MESSAGE_HEAD) + sizeof(dword)` before `PeekPointer()` (legacy `id == 0` preserved as in #194/FLAG); tests: group4_test_fort_cannon.cpp fort_cannon_get_shots_validates_output_pointer (NULL and short `head.id` cases); FORT_CANNON built OK.


### 509. `WS_SLIDER::SetValue` falls off the end of a non-void function on the NULL-owner path (`WS_SLIDER`, `0x10001710`)

- Source: `sd1_source/WS_SLIDER/WS_SLIDER.cpp:203-225` (`dword WS_SLIDER::SetValue(long value)` returns only inside `if (owner)` and has no trailing return).
- Reference: `ref/rea/ida/WS_SLIDER/asm/10001710.asm` `0x10001783 mov eax,[esi+108h]; 0x10001789 test eax,eax; 0x1000178b jz short loc_100017B0`; `0x100017b0 pop edi; pop esi; 0x100017b2 retn 4` returns `eax=0` because the zero from the `test` path stays in `eax` and shares the epilogue.
- Effect: C++ undefined behavior (C4715: not all control paths return a value); compiled code returns 0 by accident of the shared epilogue, matching the reference. An explicit `return 0;` adds a separate `xor eax,eax` epilogue and drops the row 100.00% -> 93.75%.
- Reconstruction status: preserved verbatim during reconstruction to match `ref/`; in develop an explicit `return 0;` was added (matches the reference `eax=0` return path) for defined C++ behavior.

### 510. `WS_VCHECK`/`WS_VMENU`/`WS_VRADIO` leak their `ws_background` child on deletion (`WS_VCHECK`, `WS_VMENU`, `WS_VRADIO`, `0x100010F0` / `0x100010E0`)

- Source: `sd1_source/WS_VCHECK/WS_VCHECK.cpp:37`, `sd1_source/WS_VMENU/WS_VMENU.cpp:37`, `sd1_source/WS_VRADIO/WS_VRADIO.cpp:37` create `m_bg = (void *)m_api->CreateEntityDefault("ws_background", 0x40, 0)` in `Init`; the three classes declare no derived destructor and never send `MSG_ENGINE_DELETE_ENTITY` (unlike `WS_HMENU`/`WS_LIST`/`WS_PROGRESS`/`WS_SLIDER`/`WS_SPIN`).
- Reference: `ref/rea/ida/WS_VCHECK/asm/100010F0.asm:70-73`, `ref/rea/ida/WS_VMENU/asm/100010E0.asm:71-74`, `ref/rea/ida/WS_VRADIO/asm/100010F0.asm:70-73` call `CreateEntityDefault` via `[edx+8Ch]`; no module asm contains a `0B4h`/`MSG_ENGINE_DELETE_ENTITY` call, and the vtable slot 0 is the shared `Entity::scalar deleting destructor`. `sd1_source/ENGINE/g09_layer.cpp:534-654,669-672` does not link the child to the parent and `_DeleteEntity` (`:325-464`) only removes the target handle.
- Effect: deleting a `WS_VCHECK`/`WS_VMENU`/`WS_VRADIO` entity leaves its `ws_background` entity alive in the layer (entity/handle/background leak) until layer teardown.
- Reconstruction status: fixed in develop (2027-01-02): derived destructors send `MSG_ENGINE_DELETE_ENTITY` for `m_bg` when valid and API present; tests: group9_ws_vcheck, group9_ws_vmenu, group9_ws_vradio (`group9_ws_child_destructor_deletes_background`); WS_VCHECK, WS_VMENU, WS_VRADIO OK.

### 511. Widgets read uninitialized geometry state before `MSG_XWINDOWS_SET_RECT` (`WS_HMENU`, `WS_LIST`, `WS_VCHECK`, `WS_VMENU`, `WS_VRADIO`, `0x10001520` / `0x10001DB0` / `0x100014D0`)

- `WS_HMENU`: `sd1_source/WS_HMENU/WS_HMENU.cpp:81-104` `Init` never initializes `m_rect`; `Layout()` (`:175-206`) reads `m_rect.top/bottom/left/right` and is called from `SET_STRING` (`:239`), `SET_FLAGS` (`:246`) and `SET_TEXT` (`:278`) before `SET_RECT`; `m_ready` only guards `Realize`/mouse. Reference `ref/rea/ida/WS_HMENU/asm/10001200.asm` has no stores to `+21E4..+21F3`; `10001520.asm` reads `[esi+21F0h]`/other `m_rect` fields; `100016D0.asm` `0x100018ca`/`0x100018cc` calls `sub_10001520` for `SET_FLAGS`/`SET_STRING`.
- `WS_LIST`: `sd1_source/WS_LIST/WS_LIST.cpp:16-19,24-152` never initializes `m_rect`, `m_upRect`, `m_downRect`, `m_visibleRows`, `m_hover` or `m_rowRects`; mouse `ProcessMessage` (`:420-447,455-471,510`) reads the rects without a ready gate (`m_enabled` starts 1), and `Realize`/`Draw` (`:155-210,309-387`) uses `m_visibleRows`/`m_rowRects` before `SET_RECT`. Reference `ref/rea/ida/WS_LIST/asm/10001170.asm` Init stores `+28420`/`+28418`/`+2826C` but no rect/visibleRows; `10001DB0.asm` `0x10001dd8`, `0x1000242f..43e` and `10001720.asm` `0x10001726..17e0` read these fields without a ready check. Partly related to #319/#320 (`m_count`/`m_hover`/`m_visibleRows`).
- `WS_VCHECK`/`WS_VMENU`/`WS_VRADIO`: `Init` does not initialize `m_area`; `SET_STRING` uses it for `m_pos` (`sd1_source/WS_VCHECK/WS_VCHECK.cpp:290-296`, `sd1_source/WS_VMENU/WS_VMENU.cpp:285-291`, `sd1_source/WS_VRADIO/WS_VRADIO.cpp:262-268`) before `SET_RECT`. Reference reads `[ebp+159Ch]` (`ref/rea/ida/WS_VCHECK/asm/100014D0.asm:259-261`), `[ebx+155Ch]` (`ref/rea/ida/WS_VMENU/asm/10001450.asm:197-199`), `[ebx+155Ch]` (`ref/rea/ida/WS_VRADIO/asm/100014D0.asm:216-218`) with no initialization or ready check; #110 covers their `m_flags`/`m_current`/`m_lastWidth`, not geometry.
- Effect: if `SET_FLAGS`/`SET_STRING`/`SET_TEXT` or mouse input arrives before `SET_RECT`, the widgets read garbage rect/area/visible-row values and compute/send garbage positions/clip rects; undefined behaviour on non-standard message order.
- Reconstruction status: fixed in develop (2027-01-02): constructors and Init zero-initialize rects/clip/area/m_visibleRows/m_hover/row rects before SET_RECT or first mouse/string messages; tests: group3_ws_hmenu, group3_ws_list, group3_ws_vcheck, group3_ws_vmenu, group3_ws_vradio (initialization tests); build.ps1 targets WS_HMENU, WS_LIST, WS_VCHECK, WS_VMENU, WS_VRADIO: OK.

### 512. `CINEMA_FRAME::ParseRecords` dereferences the zero-size record buffer when `eventCount == 0` (`Cinema`, `0x10002D90`)

- Source: `sd1_source/Cinema/CINEMA.cpp:831-832,872-876`: `m_records = (CINEMA_RECORD *)operator new(totalSize);` with `totalSize == 0`, then `int firstTime = m_records->time;` (`time` at +4). #178 covers ANI header/record-size trust but not this zero-event path.
- Reference: `ref/rea/ida/Cinema/asm/10002D90.asm` `0x10002da0` zeroes `ebp` (totalSize); when `eventCount <= 0` it jumps to `0x10002e22 push ebp; 0x10002e23 call operator new`; `0x10002e33 mov [esi+0A0h],edi` stores `m_records`; `0x10002f1d mov eax,[esi+0A0h]`, `0x10002f34 mov eax,[eax+4]` reads `m_records->time` without a null/size check.
- Effect: an empty/malformed ANI with `eventCount == 0` dereferences `operator new(0)` at +4 (NULL access violation or read past the zero-size allocation); `m_nextTime`/`m_startTime` receive garbage.
- Reconstruction status: fixed in develop (2027-01-02): ParseRecords handles eventCount == 0/empty data by leaving m_records null, m_nextTime = -1 and m_startTime = 0 without dereferencing an empty allocation; tests: cinema_frame_open_file_handles_malformed_and_empty_records; Cinema built OK.

### 513. `CINEMA_FRAME::OpenFile` zeroes `m_tracks` before checking the allocation result (`Cinema`, `0x10002BB0`)

- Source: `sd1_source/Cinema/CINEMA.cpp:757-760`: `m_tracks = new CINEMA_TRACK_FRAME[m_trackCount]; memset(m_tracks, 0, ...); if (!m_tracks) m_trackCount = 0;`. Related to #173/#178.
- Reference: `ref/rea/ida/Cinema/asm/10002BB0.asm` `0x10002c18 call ??2`, `0x10002c20 test eax,eax`, `0x10002c22 jz 0x10002c2d` (`xor edi,edi`), `0x10002c35 mov [esi+9Ch],edi`, then `0x10002c3b..0x10002c55 rep stosd/rep stosb` writes through `edi` before `0x10002c5d test eax,eax`.
- Effect: when `trackCount > 0` and `new[]` fails, `memset` writes through NULL; the later `if (!m_tracks)` check is too late.
- Reconstruction status: fixed in develop (2027-01-02): OpenFile checks the new[] result before memset and sets m_trackCount = 0 on allocation failure; tests: cinema_frame_open_file_handles_malformed_and_empty_records (allocation path protected; forced OOM not simulated); Cinema built OK.

### 514. `CINEMA::Init` passes sequential indices to `RemoveCamera` instead of actual slot IDs (`Cinema`, `0x10001040`)

- Source: `sd1_source/Cinema/CINEMA.cpp:81-86`: `entityCount = GetCameraCount(); for (entityIndex = 0; entityIndex < entityCount; ++entityIndex) m_api->RemoveCamera(entityIndex);`.
- Reference: `ref/rea/ida/Cinema/asm/10001040.asm` `0x10001121 call dword ptr [eax+10Ch]` (`GetCameraCount`), `0x1000112d xor ebp,ebp`, `0x10001133..0x10001145` loop `push ebp; call [edx+114h]` (`RemoveCamera`) for `ebp = 0..<edi` with no lookup of `m_cameras[i].m_slot`.
- Engine: `LAYER::AddCamera` (`sd1_source/ENGINE/g09_layer.cpp:1380-1399`) allocates the lowest free slot and `LAYER::RemoveCamera(int slot)` (`:1488-1500`) resolves a slot through `m_cameraIndexMap` and compacts the array; holes in slot IDs remain after removals. With contiguous slots `0..count-1` all cameras are removed, but if slots are non-contiguous (for example remaining slots `1,2` with count 2), the loop passes `0,1`, fails on slot 0 and leaves slot 2 alive.
- Effect: leftover camera/view records after `CINEMA::Init` when camera slot IDs contain gaps; latent because shipped initialization usually has contiguous slots.
- Reconstruction status: fixed in develop (2027-01-02): `Init` removes cameras by actual slot ID from `GetCameraSlotByIndex(0)` until count is zero, handling gaps; tests: group9_cinema (`group9_cinema_init_removes_all_camera_slots` with slots 1 and 2); Cinema OK.

### 515. `INTRODUCTION::LoadRecord` copies an unbounded line count into stack `lineText[1024]` (`INTRODUCTION`, `0x10001EE0`)

- Source: `sd1_source/INTRODUCTION/a_intro.cpp:356-363`: `char lineText[1024]; strncpy(lineText, m_textBox->m_lines[i].start, m_textBox->m_lines[i].count); lineText[m_textBox->m_lines[i].count] = 0;` with no `count < 1024` check.
- Reference: `ref/rea/ida/INTRODUCTION/asm/10001EE0.asm` `0x10002061..0x1000207c` loads `m_lines[i].count` from `[edx+ebp+184h]` and calls `_strncpy` into stack `Destination`; `0x1000208e..0x10002095` writes `[esp+eax+Destination] = 0` without a bound check. `CEdit::Layout` (`sd1_source/INTRODUCTION/e_textbox.cpp:54-152`) sets `count = charCount` from the line-width loop; long lines or narrow glyph widths can exceed 1023.
- Effect: stack overflow/terminator write past `lineText[1024]` when a formatted line's `count >= 1024`; latent for shipped text but reachable with a long/malformed resource or zero-width glyphs.
- `INTRODUCTION_NEW` sibling (`sd1_source/INTRODUCTION_NEW/a_intro.cpp`): the same `strncpy(lineText, ..., m_lines[i].count)`/`lineText[count] = 0` pattern existed; fixed by clamping `copyCount` to `sizeof(lineText) - 1` (no separate reference address asserted here).
- Reconstruction status: fixed in develop (2027-01-02): `INTRODUCTION::LoadRecord` and the sibling `INTRODUCTION_NEW::LoadRecord` clamp the line copy count to `sizeof(lineText) - 1` before `strncpy` and NUL-terminate, preventing stack overflow for lines with `count >= 1024`; tests: test/behavior/group8_intro_test.cpp (`group8_intro_load_record_bounds_line_copy_and_missing_image`) and group9_intro_test.cpp (`group9_intro_load_record_clamps_line_text`, count=4000, for INTRODUCTION_NEW); INTRODUCTION and INTRODUCTION_NEW built OK.


### 516. `CreateManagedSurface`/`LoadCachedImage` write past the 1024-entry surface cache and unbounded stack key (`INTRODUCTION`, `0x100062D0` / `0x10006300`)

- Source: `sd1_source/INTRODUCTION/h_util.cpp:41-48` (`g_surfaces[g_surfaceCount++] = surfaceIndex`) and `:126-148` (`g_surfaces[g_surfaceCount] = handle; strcpy(g_cacheNames[g_surfaceCount], key); g_surfaceCount++`) never check `g_surfaceCount < UI_SURFACE_CAPACITY` (1024, `sd1_source/COMMON_H/ui_globals.h:80`). `LoadCachedImage` also composes `char key[255]` with `memcpy`/two unbounded `strcat` calls (`:128-132`).
- Reference: `ref/rea/ida/INTRODUCTION/asm/100062D0.asm` `0x100062e2..0x100062f0` writes `dword_1002F490[ecx*4]` and increments `dword_10030490` with no `cmp ecx,400h`; `10006300.asm` `0x1000633c..0x10006377` copies prefix/name into the 256-byte stack key without length clamp and `0x100063fc..0x1000643a` writes `dword_1002F490[ebx*4]` and the `unk_1000F490` cache row (stride 128) and increments `dword_10030490` without a cap. #61 covers only the unbounded `strcpy` from key into the 128-byte cache row.
- Effect: after 1024 managed/cached surfaces the next surface overwrites globals past `g_surfaces`/`g_cacheNames`; a long prefix/name path (>255 bytes) overflows the stack `key` buffer.
- Reconstruction status: fixed in develop (2027-01-02): managed surface cache checks `UI_SURFACE_CAPACITY` before appending (releasing overflow surface for `CreateManagedSurface`, returning failure for `LoadCachedImage`); `LoadCachedImage` composes key with bounded `strncpy`/`strncat`; tests: group9_intro_old (`group9_intro_surface_cache_is_bounded`); INTRODUCTION, INTRODUCTION_NEW OK.

### 517. Repeated `FAKEL2::ProcessMessage(0x0E)` overwrites `m_spawnHandle` without removing the previous light (`Fakel2`, `0x100014C0`)

- Source: `sd1_source/Fakel2/FAKEL2.cpp:145-198`: every `MSG_ENGINE_SET_DATA` with a found geometry group calls `m_spawnHandle = m_renderService->AddLight()` (`:178`), stores `m_node = GetLight(m_spawnHandle)` (`:181`) and overwrites the previous handle; the destructor (`sd1_source/Fakel2/FAKEL2.h:23-29`) removes only the final `m_spawnHandle`.
- Reference: `ref/rea/ida/Fakel2/asm/100014C0.asm:90-98` `0x100015de call dword ptr [edx+98h]` (`AddLight`), `0x100015e6 mov [ebx+160h],eax`, `0x100015ee..0x100015f7 call [edx+0A0h]` (`GetLight`) with no preceding `RemoveLight`.
- Effect: repeated 0x0E messages to the same `fakel2` entity accumulate/leak light slots until capacity (same class as #239 for `FirePlace2`). Shipped callers (`sd1_source/MAN/c_man.cpp:179-181`, `sd1_source/zombi/c_logic.cpp:211-213`) create a fresh `fakel2` and send 0x0E once, so repetition is latent/API-driven.
- Reconstruction status: fixed in develop (2027-01-02): Remove existing m_spawnHandle light before allocating a new one on repeated SET_DATA; clear m_node on replacement/failure; tests: group4_test_fakel2.cpp fakel2_repeated_set_data_removes_previous_light; Fakel2 OK (build.ps1 -Target Fakel2).

### 518. `FISH_UNIT::m_visible` is written but never read, so distance culling has no effect (`Fish`, `0x10001990` / `0x10001060` / `0x10001740`)

- Source: `sd1_source/Fish/FISH.h:29`; `sd1_source/Fish/c_fish_group.cpp:85,131-133` computes `visible = distanceSq < 900.0f` and writes `m_units[i]->m_visible = visible`; `sd1_source/Fish/a_fish_unit.cpp:57` sets `m_visible = 0`; no code in `sd1_source/Fish` reads `m_visible`; `FISH::Realize` (`sd1_source/Fish/b_fish.cpp:111-125`) draws every `m_unitCount` unit without consulting it.
- Reference: `ref/rea/ida/Fish/asm/10001990.asm` (group update) writes the flag, `10001060.asm` (unit update) clears it, `10001740.asm` (`FISH::Realize`) has no read of the flag; rows `10001990`/`10001060`/`10001740` are 100% in `reports/reccmp/Fish.json`.
- Effect: intended distance visibility/culling is dead; all fish units are rendered regardless of distance, with the associated unnecessary draw work and missing far-distance behavior.
- Reconstruction status: fixed in develop (2027-01-02): Unit visibility is initialized in constructor, no longer cleared by `FISH_UNIT::Update`, and `FISH::Realize` skips units whose `m_visible` flag is false; tests: test_group1_fish.cpp (`fish_visibility_flag_controls_realize`); Fish build.ps1 OK; group1_fish 4 tests / 15 checks / 0 failures.

### 519. `SHELF` constructor/destructor share one global `g_height` and double-free/leak across instances (`shelf`, `0x10001080` / `0x10001230`)

- Source: `sd1_source/shelf/SHELF.cpp:51-55` (`SHELF::SHELF`) allocates `g_height = new byte[SHELF_HEIGHTMAP_BYTES]` and overwrites the global without deleting an existing buffer; `sd1_source/shelf/SHELF.h:61-66` (`~SHELF`) executes `delete[] g_height` without clearing it or reference counting. `sd1_source/MODULE_LOADER/MODULE_LOADER.cpp:68` and `sd1_source/sea_sector/SEA_SECTOR.cpp:88` both create `"shelf"` entities.
- Reference: `ref/rea/ghidra/shelf/asm/10001080.asm` `0x1000112b mov dword_100087E0,edi` stores the newly allocated buffer into the global; `ref/rea/ida/shelf/asm/10001230.asm` `0x10001230 mov eax,dword_100087E0` then `0x1000123f call ??3` deletes the current global buffer in every destructor.
- Effect: with two live/overlapping `shelf` instances, the first buffer is leaked, the second constructor replaces the global, and destructors free the current buffer twice / free the wrong instance's buffer; latent if only one `shelf` entity exists at a time (simultaneous lifetime of the two creation sites was not traced).
- Reconstruction status: fixed in develop (2027-01-02): reference-count the shared heightmap: constructor always increments `g_heightRefCount` even when the first allocation fails, allocation/initialization happens only on success, each destructor decrements its own accounting and deletes/clears `g_height` only when the count reaches zero; MODULE_LOADER/sea_sector need no edits; tests: group5_test_shelf.cpp (`shelf_shared_heightmap_lifetime` for two live instances and delete order, `shelf_first_heightmap_oom_preserves_second_lifetime` with injected OOM on the first allocation: second lives, deleting first keeps `g_height`, deleting second frees it); shelf built OK.




### 520. `SHELF::Realize`/`MakeEdgeVertex` divides by zero distance/camera delta (`shelf`, `0x10001310`)

- Source: `sd1_source/shelf/SHELF.cpp:90-98` computes `distance = sqrt(deltaX*deltaX + deltaY*deltaY + deltaZ*deltaZ)` with `deltaY == 0` and then `deltaX/distance`, `deltaY/distance`, `deltaZ/distance` without a zero guard; `:215-220` computes `fogExponent = sqrt(...) * vertex->pos.y * -0.8f / cameraDeltaY` with `cameraDeltaY = vertex->pos.y - cameraPos.y` unguarded.
- Reference: `ref/rea/ida/shelf/asm/10001310.asm` `0x10001786 fsqrt` then `0x10001795 fdiv [esp+118h+var_D8]` (fog divisor), `0x1000194f fsqrt` then `0x10001955`/`0x1000195d`/`0x10001969 fdiv [esp+118h+var_104]` (edge normal `delta/distance`) and repeated edge blocks, with no zero check.
- Effect: when a vertex's x/z equals the camera x/z (`distance == 0`) or vertex y equals camera y (`cameraDeltaY == 0`), the divisions produce Inf/NaN normals/vertex positions/fog/colors; latent on exact coordinate alignment.
- Reconstruction status: fixed in develop (2027-01-02): Guard MakeEdgeVertex normalization when camera/source distance is zero and guard fogExponent division when cameraDeltaY is zero; tests: group5_test_shelf.cpp (`shelf_realize_aligned_camera_produces_finite_vertices`); shelf exit=0.

### 521. `LAND_SECTOR::Execute` dereferences the unchecked `GetEntity` result while scanning `zombi` (`land_sector`, `0x10001E10`)

- Source: `sd1_source/land_sector/c_entity.cpp:151-183`: `scanId = FindEntityByName("zombi", 0); scanModel = GetEntity(scanId); while (scanId != -1) { ... scanModel->m_pos ...; scanId = SelectNextEntity(); scanModel = GetEntity(scanId); }` with no NULL check on `scanModel`.
- Reference: `ref/rea/ida/land_sector/asm/10001E10.asm:42-52` `0x10001e92 call [eax+0A8h]` (`FindEntityByName`), `0x10001ea6 call [edx+0A0h]` (`GetEntity`), `0x10001eb1 cmp edi,esi` / `0x10001eb3 jz` only test `scanId == -1`, then `0x10001eb9 mov eax,[ecx+148h]` dereferences `scanModel` without `test ecx`; the loop path after `SelectNextEntity` is the same.
- Effect: NULL dereference if `GetEntity` rejects a handle returned by enumeration (stale/invalid handle); standard live enumeration normally supplies valid handles, so this is the same defensive/latent class as #94.
- Reconstruction status: fixed in develop (2027-01-02): Check GetEntity results before dereferencing in LAND_SECTOR Execute scan loop and ZOMBI Realize land-sector lookup; tests: group4_test_land_sector.cpp land_sector_execute_skips_missing_location_and_scan_model; group4_test_zombi.cpp zombi_null_entity_checks_are_safe; land_sector and zombi OK (build.ps1 -Target land_sector/zombi).

### 522. `LAND_SECTOR::ProcessMessage` passes unchecked `FindField(shipRec, "capacity")` to `sscanf` (`land_sector`, `0x10002830`)

- Source: `sd1_source/land_sector/c_entity.cpp:530-535`: after `FindRecord("filename", ...)` succeeds, `sscanf(recordReader.FindField(shipRec, "capacity"), "%d", &m_shipCapacity)` is called without checking the field pointer.
- Reference: `ref/rea/ida/land_sector/asm/10002830.asm:535-558` `0x10003004 call sub_10001540` (`IDF::Open`), `0x10003023 call sub_10001920` (`FindRecord`), `0x10003030 jl`, `0x1000304a call sub_100019A0` (`FindField("capacity")`), `0x1000304f push eax; 0x10003050 call _sscanf` with no `test eax` before the call; `0x10003058` reads `m_shipCapacity`.
- Effect: NULL pointer passed to `sscanf`/crash on a malformed `ships.idf` record missing the `capacity` field.
- Reconstruction status: fixed in develop (2027-01-02): Check FindField(shipRec, "capacity") for NULL before sscanf in LAND_SECTOR ProcessMessage; tests: group4_test_land_sector.cpp land_sector_interact_handles_missing_ship_capacity_field; land_sector OK (build.ps1 -Target land_sector).

### 523. `NSEA::UpdateTransform` divides `1.0f` by an unguarded zero/NaN determinant (`nsea`, `0x10001AD0`)

- Source: `sd1_source/nsea/b_nsea.cpp:290`: `float invDet = 1.0f / (originDelta.x * m_inv[6] + originDelta.y * m_inv[7] + originDelta.z * m_inv[8]);` without a zero/NaN check, followed by multiplying all `m_inv[0..8]` by `invDet` (`:291-294`).
- Reference: `ref/rea/ida/nsea/asm/10001AD0.asm:371-407`: `0x100020f7..0x10002113` computes the determinant, `0x10002115 fdivr ds:flt_1000A0E8` (1.0 / determinant) and multiplies `m_inv[0..8]` with no zero test.
- Effect: a degenerate/NaN camera transform yields Inf/NaN `m_inv` values that propagate into `CalcDistanceFactor`, `BuildQuadtree`/patch selection and water vertices; latent for normal camera parameters.
- Reconstruction status: fixed in develop (2027-01-02): UpdateTransform checks for zero/NaN determinant and zeroes m_inv instead of dividing 1.0 by it; tests: test/behavior/group2_test_nsea.cpp (nsea_update_transform_guards_degenerate_determinant, zero-size view produces finite m_inv); nsea OK.

### 524. `FORT` failed-`Init` destructor uses uninitialized fields and can delete foreign entities (`FORT`, `~FORT`)

- Source: `sd1_source/FORT/FORT.h` (`~FORT`) and `sd1_source/FORT/b_fort.cpp` (`FORT::Init`).
- `FORT` has no constructor in the reference layout: `m_api`, `m_meshService`, `m_soundService`, `m_damageHandle` and `m_smokeHandle` are uninitialized, and `~FORT` unconditionally dereferences `m_api` and deletes `m_damageHandle`/`m_smokeHandle`. The engine deletes an entity whose `Init` returned 0 (`sd1_source/ENGINE/g09_layer.cpp:637-641`), so `Init(0)`/missing-service failure reaches the destructor with null/garbage fields (and can delete unrelated entity ids).
- Reference: original class has no constructor/guard (source review; same `FORT::Init` ASM `0x100011E0` as #322; no separate destructor address asserted).
- Effect: null dereference or deletion of arbitrary entities after a failed `Init`.
- Reconstruction status: fixed in develop (2027-01-02): `FORT` constructor initializes API/services to 0, damage/smoke handles to -1 and record ids to -1; `~FORT` returns early when `m_api` is null; tests: test_group1_fort.cpp (`fort_init_rejects_null_api` deletes after `Init(0)` and failed-service `Init` without manual field setup); FORT built OK.

### 525. `Camera` failed-`Init` destructor dereferences uninitialized/null `m_api` (`CAMERA_FOLLOW`, `~Camera`)

- Source: `sd1_source/CAMERA_FOLLOW/CAMERA_FOLLOW.h` (`~Camera`), `sd1_source/CAMERA_FOLLOW/b_camera.cpp` (`Camera::Init`).
- `Camera` has no constructor in the reference layout; `~Camera` unconditionally calls `m_api->SetWatcher(0, m_id, 0)`. `Init(0)` returns before assigning `m_api`, and the engine deletes an entity whose `Init` returned 0 (`ENGINE/g09_layer.cpp:637-641`), producing a null/garbage dereference; the old test helper masked it by assigning `m_api` before delete.
- Reference: original class has no constructor/guard (source review; same `Camera::Init` ASM `0x10001170` as #366; no separate destructor address asserted).
- Effect: null/invalid pointer dereference during failed-`Init` cleanup.
- Reconstruction status: fixed in develop (2027-01-02): `Camera` constructor initializes `m_api`/render/sound/coordinator/controls pointers to 0; `~Camera` calls `SetWatcher` only when `m_api` is non-null; tests: group5_test_camera_follow.cpp (`camera_init_rejects_null_api` deletes after `Init(0)` without api substitution; all camera deletes use initialized objects); CAMERA_FOLLOW built OK.

### 526. `MESSAGE_TERMINAL::ProcessMessage(LPBYTE)` reads short payload without `head.id` length check and contains a dead NULL check (`MESSAGE_TERMINAL`, `0x10001A90`)

- Source: `sd1_source/MESSAGE_TERMINAL/MESSAGE_TERMINAL.cpp` (`ProcessMessage(LPBYTE)`): `char *text = payload->text; if (!text) return 0;` checks a `char[1]` array that always decays non-null, and the payload is consumed without checking `head.id` against `sizeof(MESSAGE_HEAD)` + payload length.
- Reference: the `MSG_ENGINE_SET_DATA` handler in `ref/rea/ida/MESSAGE_TERMINAL/asm/10001A90.asm` (same handler as #380) has no packet-length test; no separate address asserted (source review).
- Effect: malformed/short packets can read past the payload; the dead NULL check gives no protection.
- Reconstruction status: fixed in develop (2027-01-02): removed the dead NULL check, rejects nonzero `head.id < sizeof(MESSAGE_HEAD) + sizeof(dword)` (legacy `id == 0` preserved by analogy with #194/FLAG), and keeps bounded line copies; tests: group4_test_message_terminal.cpp `message_terminal_process_message_truncates_long_lines` includes a `head.id = sizeof(MESSAGE_HEAD)` short-packet case; MESSAGE_TERMINAL built OK.

### 527. MAP `IDF::Open` copies the caller filename without a bound (`MAP`, `0x10001190`)

- Source: `sd1_source/MAP/8_idf_world.cpp` (`IDF::Open`, `strcpy(m_filename, filename)`), where `m_filename` is a fixed `MAX_PATH` member; sibling IDF copies bound this copy under #170/#396/#471/#414/#440/#472/#470.
- Reference: same `IDF::Open` body as #416 (`ref/rea/ida/MAP/asm/10001190.asm`); source review confirmed the filename copy was unbounded (no separate address asserted).
- Effect: a long filename overflows the fixed `m_filename` member.
- Reconstruction status: fixed in develop (2027-01-02): `IDF::Open` uses `strncpy(m_filename, filename, sizeof(m_filename) - 1)` plus explicit NUL; existing group8_map IDF cleanup/cache tests pass; no dedicated overlong-filename test exists; MAP built OK.

### 528. `TWN_FONTOMS::LoadActions` copies the action name with unbounded `sscanf("%s")` into `m_actions[row].name[24]` (`twn_fontoms`, `0x100023D0`)

- Source: `sd1_source/twn_fontoms/c_twn.cpp` (`LoadActions`: `sscanf(nameField, "%s", m_actions[row].name)`), `m_actions[row].name` has `TWN_ACTION_NAME_CAPACITY` = 24 bytes.
- Reference: same `LoadActions` body as #64/#196 (`ref/rea/ida/twn_fontoms/asm/100023D0.asm`); source review confirmed the unbounded copy (no separate address asserted).
- Effect: an overlong `name` field would overwrite adjacent action fields; with the current literal `names[]` table the longest matched literal is 18 characters (`"stap_forward_atack"`) against the 24-byte buffer, so the matched branch cannot reach the overflow, while an unmatched long `name` still traverses the bounded copy path.
- Reconstruction status: fixed in develop (2027-01-02): `LoadActions` uses `_snprintf(m_actions[row].name, sizeof(m_actions[row].name), "%s", nameField)` with explicit NUL at `TWN_ACTION_NAME_CAPACITY - 1`; this is hardening of a theoretical/unreachable matched-name overflow (current literals <= 18 chars in a 24-byte buffer); tests: group5_test_twn_fontoms.cpp (`twn_load_actions_ignores_long_unmatched_name` covers only a long unmatched name); twn_fontoms built OK.

### 529. `MENU` `IDF::Open` overwrites an existing handle without closing and leaks partial index state on failures (`MENU`, `menu_idf.cpp`)

- Source: `sd1_source/MENU/menu_idf.cpp` (`IDF::Open`, `IDF::Close`, `IDF::LoadIndex`, `IDF::~IDF`).
- `IDF::Open` replaced `m_hFile` with a new `CreateFileA` result without closing a previous handle; failures in `ReadFile`/`LoadIndex` could leave the handle or partial `m_offsets`/`m_keys` allocations behind, and `LoadIndex` freed the old arrays without clearing the pointers.
- Reference: MENU `IDF` follows the same lifecycle pattern as sibling IDF readers; source review confirmed the previous-handle overwrite/leak and the exact-capacity loader fall-through leaving the handle open (no separate MENU IDF ASM address asserted).
- Effect: repeated `Open` calls and failed loads leak file handles/partial index arrays; stock `nations.idf` with exactly 5 rows hit the loader fall-through and left the handle open until the next loader overwrote it.
- Reconstruction status: fixed in develop (2027-01-02): `Open` calls `Close()` before `CreateFileA`, normalizes `INVALID_HANDLE_VALUE`/null to `m_hFile = 0`, calls `Close()` on ReadFile/LoadIndex failure, and `LoadIndex` clears the freed pointers so `Close` is idempotent across repeated opens; tests: test/behavior/group7_test_menu.cpp (`menu_world_loaders_close_idf_at_capacity` covers exact-capacity close/return, repeated `IDF::Open`/`Close`, and handle-count stability over 20 opens); MENU built OK.
