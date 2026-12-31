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
- Reconstruction status: reference behaviour preserved; the fix in the linked
  document is deliberately uncommitted and the current sources are reverted to
  the original behaviour.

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
- Reconstruction status: preserved verbatim to match `ref/`.

### 3. Self-copy `strcpy(m_name, m_name)` (`QUEST_EDITOR`, `ACTION_EDITOR`)

- `QUEST_EDITOR::ProcessMessage` (`0x10001950`), source
  `sd1_source/QUEST_EDITOR/QUEST_EDITOR.cpp:349`; and
  `ACTION_EDITOR::ProcessMessage` (`0x10001390`), source
  `sd1_source/ACTION_EDITOR/ACTION_EDITOR.cpp:279`.
- After creating the `.act` file and before `BuildMenu()`, the original calls
  `strcpy(m_name, m_name)` with both arguments resolving to `this+140`. It is a
  self-copy (no-op, and formally overlapping `strcpy` arguments); likely a
  typo for another buffer/name.
- Evidence: `notes/quest_editor.md` (verified in
  `ref/rea/ida/QUEST_EDITOR/asm/10001950.asm` at `0x10001a3d..0x10001a9d`,
  both arguments `this+140`); the identical case `0x393` sequence is present in
  the matched `ACTION_EDITOR::ProcessMessage` source.
- Reconstruction status: preserved as in the reference.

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
- Reconstruction status: preserved to keep the reference instruction body.

### 5. `RAIN::Init`: wrong null check and uninitialized drop template (`Rain`, `0x100011f0`)

- Source: `sd1_source/Rain/b_rain.cpp:46-48,69-71`.
- After `m_sound = GetService(layer, 3)`, the reference checks
  `if (!m_service)` a second time instead of `if (!m_sound)`. A missing sound
  service therefore passes the check, and the subsequent
  `m_sound->PlaySoundByName("rain", ...)` dereferences null.
- `RAIN_DROP originDrop;` is an uninitialized stack struct copied into all 100
  initial drops (`m_drops[i] = originDrop;`), leaving the drop fields
  uninitialized (C4700; undefined values for the initial rain drops).
- Evidence: `notes/rain.md` (both notes; the reference copies the three
  uninitialised stack dwords and repeats `m_service` check verbatim).
- Reconstruction status: preserved verbatim (the C4700 warning is intentional
  reference behaviour, not a dummy variable).

### 6. Leftover `int3` debug trap in `BuildStrip` (`WaterTrail`, `0x10002130`)

- Source: `sd1_source/WaterTrail/c_points.cpp` (`BuildStrip`).
- The reference contains a literal `int3` byte at `0x10002500` inside the
  degenerate zero-length-first-edge branch (also the reason for its trailing
  `0x10002501..0x10002530` padding-class span). If that branch is reached the
  shipped code raises a breakpoint exception instead of taking the zero-length
  fallback; it looks like a leftover debug/assert trap.
- Evidence: `notes/watertrail.md` (`BuildStrip` caveat and structural audit).
- Reconstruction status: preserved with the user-approved `__asm int 3` in
  `sd1_source/WaterTrail/c_points.cpp` (AGENTS.md approval); the reference body
  is reproduced including the trap at `0x10002500`.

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
- Reconstruction status: preserved verbatim (both axes scaled by `sx`) to match
  `ref/`.

### 8. Minor string typo (`DRUNKARD`)

- Source: `sd1_source/DRUNKARD/b_drunkard.cpp:376`,
  `MessageBoxA(..., "error load druncard prior", ...)` (reference `0x1000a208`).
- "druncard" is a typo for "drunkard"; harmless to logic, but part of the
  shipped strings and preserved byte-for-byte.
- Evidence: `notes/drunkard.md`.
- Reconstruction status: preserved verbatim.

### 9. `ISLAND::LoadContext` operator-precedence flag test (`ISLAND`, `0x100024a1`)

- Source: `sd1_source/ISLAND/c_island.cpp:260`,
  `ISLAND::LoadContext`: `if (!fortContext->m_extraState.m_flags & 1)`.
- Because `!` binds tighter than `&`, this evaluates `(!m_flags) & 1`, i.e.
  it tests whether the whole `m_flags` dword is zero, not whether bit 0 is
  clear. The reference confirms this with `cmp edx,edi; sete cl; test cl,1`
  at `0x100024ad..0x100024b4` (with `edi == 0`), and skips the state-reset
  block whenever any flag bit is set. The likely intent was
  `!(m_flags & 1)`.
- Evidence: `ref/rea/ghidra/ISLAND/asm/10002270.asm` lines 171-188;
  `notes/ISLAND.md` (`LoadContext` closure).
- Reconstruction status: preserved verbatim (`!m_flags & 1`) to match the
  reference byte-for-byte.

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
- Reconstruction status: preserved verbatim to match `ref/` (the `for` loop
  falls into return 0 without `CloseHandle`; failure branches close `f`).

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
- Reconstruction status: the body is functionally identical, but C4716
  rejects a non-void function with no return statement, so our source ends
  with `return 0`; this adds one `xor eax,eax` before the epilogue. Callers do
  not consume the result.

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
- Reconstruction status: preserved verbatim to match `ref/` (the previous
  reconstruction closed/freed on those paths; the source now keeps the
  reference failure/leak behaviour).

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
- Reconstruction status: preserved verbatim to match `ref/`; the C4716
  missing-return warning is suppressed locally with `#pragma warning(disable :
  4716)` so the generated body is instruction-identical.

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
- Reconstruction status: preserved verbatim to match `ref/` (the source still
  calls `up->SetSize(60)`/`down->SetSize(60)` after the failure path leaves the
  pointer null). Setup or allocation failure therefore crashes.

### 15. `Layout` reads an uninitialized `line[]` buffer and subtracts off-by-one glyph widths (`STATUS`, `0x1000f4f0`; same body in `INTRODUCTION`, `0x100044a0`)

- Source: `sd1_source/STATUS/u_control.cpp`, `CEdit::Layout`; the identical
  instruction body exists in `sd1_source/INTRODUCTION/e_textbox.cpp`,
  `INTRO_TEXTBOX::Layout`.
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
  `0x1000f631..0x1000f63a` and `0x1000f65c..0x1000f669`) and the byte-identical
  `ref/rea/ida/INTRODUCTION/asm/100044A0.asm`.
- Reconstruction status: preserved verbatim to match `ref/` (no line stores,
  same off-by-one subtraction order); `CEdit::Layout` matches at 100%.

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
- Reconstruction status: preserved verbatim to match `ref/`; the source uses
  the combined `if (m_dsound && !m_soundDisabled)` shape with no final return,
  reproducing the reference body and the C4715 warning.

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
- Reconstruction status: preserved verbatim to match `ref/` (still passes only
  four destinations); the row now matches at 100%.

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
- Reconstruction status: preserved verbatim to match `ref/`; the source keeps
  the four release branches with no final return, wrapped in
  `#pragma warning(push/disable:4716/pop)` like the RANSACK fall-off
  functions, and matches at 100%.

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
- Reconstruction status: preserved verbatim to match `ref/` (early return on
  failed open, same leak).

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
- Reconstruction status: preserved verbatim to match `ref/` (the previous
  `if (missing != 0)` guard was removed); the row now matches at 100%.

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
- Reconstruction status: preserved verbatim in both `ShowCell` and
  `ShowIslandCell` to match `ref/` (both rows match at 100%).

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
- Reconstruction status: preserved in our source as `CVECTOR bestPoint;`
  without an initializer to match the reference stack shape and behaviour.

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
- Reconstruction status: preserved verbatim as `int delay;` declared inside
  the `if` branch with no initializer to match the reference stack shape and
  opcodes; the row now matches at 100%.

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
- Reconstruction status: preserved as `memset(m_glyphRects,
  sizeof(m_glyphRects), 0);` to keep the reference instruction stream and
  register assignment; the row matches at 100.00%.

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
- Reconstruction status: preserved verbatim (no `index >= 0` guard) to match
  the reference; `ENGINE::GetSpriteDC` matches 100.00%.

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
- Reconstruction status: preserved (`if (!format[pos + 1]) continue;` and an
  unconditional `strcpy(g_textFormatBuffer, va_arg(args, const char *));`);
  `ENGINE_DrawFormattedText` matches 100.00%.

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
- Reconstruction status: preserved in the source (`m_v0` adds `halfW`,
  `m_u1` adds `halfH`) with an explanatory comment so the body matches at
  100.00%.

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
- Reconstruction status: preserved verbatim (switch cases without a final
  `return`, early `return handle;` in the two invalid-handle checks); the row
  matches at 100.00%.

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
- Reconstruction status: preserved verbatim to match `ref/` (including the
  bare fallthroughs and `#pragma optimize("", off)`); reccmp 99.75% with only
  two reccmp symbolization residues: the RVA `0x401000` symbol-label at
  `0x42591A` and the `0x401808` immediate rendered as `<OFFSET4>` at
  `0x4257A8` (`notes/engine.md`, `ENGINE::BindTexture`).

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
- Reconstruction status: preserved verbatim to match `ref/` (`m_itemCapacity`
  remains `dword` and the comparison order/types are unchanged).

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
- Reconstruction status: preserved verbatim to match `ref/` (still passes only
  four destinations); the row now matches at 100.00%.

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
- Reconstruction status: preserved verbatim to match `ref/` (no fallback
  `return`; no final `return`; the reference 318-instruction body matches at
  100.00%).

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
- Reconstruction status: preserved verbatim to match `ref/` (`return` only in
  the loop; no fallback return).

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
- Reconstruction status: preserved verbatim to match `ref/`; the guard and the
  missing success return are not fixed.

### 35. `DT_PATH::ResolveAt` passes `m_dir` instead of `m_ini` to `GetPrivateProfileStringA` (`DIALOG_TERMINAL`, `0x10004580`)

- Source: `sd1_source/DIALOG_TERMINAL/b_path.cpp`, `DT_PATH::ResolveAt`.
- `DT_PATH` stores the assembled base path in `m_dir` (`+0x000`) and the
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
  `DT_PATH` `m_dir` is a directory path. The sibling `STATUS_PATH::ResolveAt`
  has the same `m_dir` call.
- Reconstruction status: preserved verbatim to match `ref/` (`m_dir` passed).

### 36. `DT_PATH::ResolveAt` has no success-path return value (`DIALOG_TERMINAL`, `0x10004580`)

- Source: `sd1_source/DIALOG_TERMINAL/b_path.cpp`, `DT_PATH::ResolveAt`.
- The function is declared returning `const char *`, but the `if (marker)` body
  ends with `strcpy(source, destination)` and falls off the end. The success
  path leaves EAX as the inlined `strcpy` length (`strlen(destination) + 1`)
  instead of a pointer; the failure path branches directly to the shared
  epilogue with EAX still zero from `FindMarker`.
- Evidence: `ref/rea/ida/DIALOG_TERMINAL/asm/10004580.asm` lines 208-226
  (shared epilogue, no `mov eax,edi`/`xor eax,eax`; `mov eax, ecx` at line
  214 is the inlined `strcpy` length); `ref/rea/ghidra/DIALOG_TERMINAL/asm/10004580.asm`
  lines 208-226. Our source uses `#pragma warning(disable : 4716)` for the
  same VC6 C4716 shape and matches the reference epilogue.
- Effect: undefined C++ return value on success; all callers (`GetString`,
  recursive `ResolveAt`) ignore the result, so the game does not observe it.
- Reconstruction status: preserved verbatim to match `ref/` (no final
  `return`; EAX leftover retained).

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
- Reconstruction status: preserved verbatim to match `ref/` (`if (p)` block
  with `#pragma warning(disable : 4716)`, no final return; stale EAX kept).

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
- Reconstruction status: preserved verbatim to match `ref/`: the source keeps
  the identical `if/else` arms, which also reproduce the reference constant
  register allocation (`edi = 1.0f`, `ecx = 0`).

### 39. `MenuPath::ResolveApp` has no success-path return value (`MENU`, `0x1000F1A0`)

- Source: `sd1_source/MENU/path_2d.cpp`, `MenuPath::ResolveApp`.
- The function returns `const char *`, but its normal path ends with
  `strcpy(source, destination)` inside `if (p)` and falls off the end. The
  initial no-token path jumps to the shared epilogue with EAX zero from
  `FindLayoutToken`; the normal path returns the stale EAX left by the inlined
  `strcpy` (`strlen(destination) + 1`) as if it were a pointer.
- Evidence: `ref/rea/ida/MENU/asm/1000F1A0.asm` lines 22, 208-226
  (`jz loc_1000F404` shared epilogue; `mov eax, ecx` from inlined `strcpy`
  length; no `xor eax,eax` on the normal path); REA IDA body and compiler
  source recheck in `notes/menu.md`.
- Effect: callers (`ReadKey`, `GetKey`, `GetKeyCopy`, `GetInt`, `GetIntList`,
  `GetRect`, `GetPoint`, recursive `ResolveApp`) ignore the return value, so
  the bogus pointer is not observed; the no-token path returns null as intended.
- Reconstruction status: preserved verbatim to match `ref/` (`if (p)` block
  with `#pragma warning(disable : 4716)`, no final return; stale EAX kept).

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
  call is valid. Reconstruction status: preserved (`float out[4]` with
  uninitialized `out[3]`) to match `ref/`.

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
  reconstruction status: preserved verbatim to match `ref/`.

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
  `inside` depending on the byte before the map grid. Reconstruction status:
  preserved verbatim to match `ref/`.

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
- Reconstruction status: preserved verbatim to match `ref/`; see
  `notes/engine.md` (`ENGINE::BlendRawSprite (2026-12-27)`).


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
- Reconstruction status: preserved verbatim to match `ref/` (`m_viewId` remains
  unassigned).

### 45. Uninitialized sound handle passed to `ControlSound` in `SHIP::~SHIP` (`SHIP`, `0x10003AA0`)

- Source: `sd1_source/SHIP/a_core.cpp:565-566`:
  `if (m_soundHandle >= 0) m_soundService->ControlSound((dword)m_soundHandle, 0);`;
  field `m_soundHandle` at `+0x47C0` in `sd1_source/COMMON_H/ship_entity.h:125`.
- Reference `ref/rea/ida/SHIP/asm/10003AA0.asm:53` loads `mov eax,
  [esi+47C0h]`, tests `test eax,eax; jl` and calls the sound service vtable slot
  `+0x0C` (`ControlSound`) with the value. No reference asm or source assignment
  to `+0x47C0` exists.
- Effect: the destructor stops/releases an arbitrary sound id derived from
  uninitialized object memory (or skips if the garbage is negative); undefined
  read and wrong sound cleanup.
- Reconstruction status: preserved verbatim to match `ref/`.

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

### 49. `ZOMBI::Execute` reads uninitialized action target id (`zombi`, `0x100032E0`)

- Source: `sd1_source/zombi/d_ai.cpp:787` (`dword actionTargetId = m_actionNotifyTargetId;`)
  and the subsequent action-notification send; field `m_actionNotifyTargetId` at
  `zombi/ZOMBI.h:146`.
- Reference `ref/rea/ida/zombi/asm/100032E0.asm:595` loads
  `mov ecx, [esi+22D2Ch]`; no write to `+0x22D2C` exists in zombi asm/source.
- Effect: the action target id is arbitrary uninitialized memory; a positive
  garbage value can send the `0x2382` action notification to an unrelated
  entity. Preserved verbatim to match `ref/`.

### 50. `LAND_SECTOR::ProcessMessage` reads uninitialized input target id (`land_sector`, `0x10002830`)

- Source: `sd1_source/land_sector/c_entity.cpp:412-414`:
  `modelItem = (GAME_ENTITY *)m_api->GetEntity(m_inputTargetId);` then sends
  `WM_KEYDOWN` (`0x116`) to the resolved entity; field `m_inputTargetId` at
  `land_sector/LAND_SECTOR.h:154`.
- Reference `ref/rea/ida/land_sector/asm/10002830.asm:75` loads
  `mov edx, [ebx+5198h]`, calls entity lookup and, if non-null, sends the
  keydown message. No write to `+0x5198` exists in land_sector asm/source.
- Effect: `GetEntity` receives an arbitrary entity id; if it resolves, the
  module sends a `WM_KEYDOWN` to an unrelated entity. Undefined read; preserved
  verbatim to match `ref/`.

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
- Reconstruction status: preserved verbatim by explicit user decision (original `_strcmpi`
  behaviour restored; `BLOOD::Spawn` reccmp matching 0.909524, Blood 99.13%).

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
- Reconstruction status: preserved to match `ref/` (the current source keeps the same
  check and indexing; only `0xCu` is cleaned up to decimal `12`).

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
  `cos(1023 * 0.0061359233f)` each time the table is generated. Preserved
  verbatim to match `ref/` (declaration size/order and 1024-iteration loop kept;
  `SEA::GenerateCosTable` remains 100%).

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
- Reconstruction status: preserved verbatim (`0x578` clear) to match `ref/`.

### 56. `WS_PROGRESS`/`WS_SLIDER` `ProcessMessage(SET_TEXT)` stack buffer overflow (`WS_PROGRESS` 0x100016A0, `WS_SLIDER` 0x100019C0)

- Source: `sd1_source/WS_PROGRESS/WS_PROGRESS.cpp` (`char text[0x100]`,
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
- Reconstruction status: preserved verbatim to match `ref/`.

### 57. `KEY_TABLE::Load` passes a 1024-byte buffer size for a 256-byte stack buffer (`CORE`, 0x100039C0)

- Source: `sd1_source/CORE/a_action.cpp` (`KEY_TABLE::Load`): local
  `char key[256]; char value[256];` then
  `GetPrivateProfileStringA("Controls", key, g_emptyProfileDefault, value, 0x400u, m_fileName);`.
- Reference `ref/rea/ida/CORE/asm/100039C0.asm`: `sub esp, 200h` (two 256-byte
  stack buffers), `0x10003a0b: push 400h ; nSize` with
  `lpReturnedString = [esp+210h+ReturnedString]`.
- Effect: any `controls.ini` value longer than 255 characters overflows the
  stack `value` buffer by up to 768 bytes (API writes up to `nSize - 1`
  characters plus terminator).
- Reconstruction status: preserved verbatim (`0x400u` left unchanged) to match
  `ref/`.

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
- Reconstruction status: preserved verbatim (`Spawn(128, ...)`) to match
  `ref/`.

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
- Reconstruction status: preserved verbatim (`m_count * 3 * sizeof(...)`) to
  match `ref/`.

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
- Reconstruction status: preserved verbatim (no clamp added) to match `ref/`;
  K1 only changed the preceding length read to a typed `memcpy`.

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
- Reconstruction status: preserved verbatim (no clamp added) to match `ref/`;
  P5 only named the row/entry capacities and did not change the copy behavior.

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
- Reconstruction status: preserved verbatim (`"filename"` lookup in all 13
  copies and `FANTOMS`).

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
- Reconstruction status: preserved verbatim (`"reload_time"` and the NULL
  guard in `PLANE/c_plane.cpp`).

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
- Reconstruction status: preserved verbatim (no NULL guard added) to match
  `ref/`.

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
- Reconstruction status: preserved verbatim (same five-conversion
  `sscanf` calls and same structures).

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
