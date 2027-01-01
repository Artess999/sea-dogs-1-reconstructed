# MAP.dll - reconstruction notes (first pass)

## CMainMap::EditMessagesCallback functional identity and exact match (2026-12-27)

REA IDA at `0x10009480` (`0x10009480..0x100096f7`, 643 bytes plus both EH catch
handlers) confirms the complete body: mark `m_redraw`, copy `m_messageRect` into
`rect`, copy the edit rect into `g_messageEditRect`, call `MapBlitImage` with
`m_canvasSurface`, `g_mapMessageTexture2` and the message rect origin, pick the
masked/text buffer from `e->m_mode`, compute `top`, the clamped `textBlock` using
`m_lineHeight`, and the half-height `bottom`, then loop the visible lines
copying each `m_lines[i]` start/count into a local buffer with `strncpy`, writing
the terminator and drawing via `MapDrawText` with the centred X and computed Y.
After the loop it calls `Update()` on the `m_buttons[4/5/6/11/12/7/8].widget`
controls in that order. Both catch handlers log `g_logEditMessagesCallback`
unconditionally (`int` also logs the exception value) and rethrow.

Source-shape fix that closed the 62.72% row: the source used the `top` local in
the `bottom` expression, which made VC6 reassociate the subtraction as
`bottom - textBlock - top` and shifted the allocator's ecx/edx roles across the
whole body (even the seven `Update` calls and both catch handlers). Using the
same field expression as the sibling `CMainMap::EditCallback`
(`e->m_rect.bottom - e->m_rect.top - textBlock`) restores the reference
`bottom - top - textBlock` evaluation and every register role, producing an
empty diff. The row is now **100.00%** and left the method queue.

Naming recheck: the canonical decorated symbol
`?EditMessagesCallback@CMainMap@@SIXPAVCEdit@@PAD@Z` and reference trace string
`g_logEditMessagesCallback` (`"void CMainMap::EditMessagesCallback(CEdit *e,
char *Temp)"`) confirm the static `__fastcall` signature and `e`/`Temp`
parameter names; no reference MAP string names the locals, so their semantic
names are kept. Measured after a full MAP rebuild and analysis parity check
(`.text 0x1912a bytes on both sides`): reccmp `--nolib` **199 / 199
implemented**, Accuracy **99.89%**, Progress **99.89%**.

## MapBlitBackground compiler-source residue recheck (2026-12-27)

REA IDA `0x10010950` confirms the already-reconstructed body is functionally
complete and instruction-identical except for the documented four-instruction
entry-save/load-order residue (`91.67%`, 44/48). Rechecked the compiler-source
paths: `c2/frame/shrink_wrap_callee_saves.c` keeps the entry block's `de` bits a
subset of its own uses, so entry `push ebx`/`push edi` require either an entry
tuple touching `ebx`/`edi` or an early bail-out. The bail-outs are inline-asm
stack clobber, an unreachable last block, or a non-EBP move from `esp` (alloca/
EH/setjmp markers), and the front-end markers that generate the last case also
clear `/Oy` and add an EBP frame, none matching the reference. A probe showed
`shrink_wrap_callee_saves` can hoist a save to entry when a second CFG block uses
the register, but that needs an extra branch surviving to final code. Post-shrink
peepholes/late CSE only remove identity or redundant register copies; no clean C
form produces such an entry tuple while keeping the offsets in the body. The
clean source stays at `91.67%`; the residue remains a compiler tie-break.

## CMainMap::ProcessButtonYes residue recheck (2026-12-27)

REA IDA at `0x10008D30` (`0x10008D30..0x10008E6A` main body, catch funclets
`0x10008E6B`/`0x10008E9F`) confirms complete functional identity: the clean
source reproduces every body instruction, the switch jump-table layout, and
both unconditional catch handlers (`AppendTrace(e)` + `AppendTrace` +
`throw 0`; `AppendTrace` + `throw`). The only diffs are the reference frame
`sub esp, 0x14` vs `0x10`, the unreferenced zero-store `wait; mov [ebp-0x14],
edi` before `SetMessages`, and the resulting 4-byte shifts in the catch/throw
slots and jump-table relative offsets.

Compiler-source check: `c2/emit/encode_instruction.c:103` emits prefix byte
`0x9b` (FWAIT) when `g_x86_op_flags[t->op] & 0x200`;
`c2/lower/lower_float_move_as_integer.c` keeps the floating-move tuple op while
rewriting `float x = 0.0f;` to an integer `mov`, so the `0x9b` prefix survives
as `fwait; mov [ebp-0x14], <zero>`. A probe under MAP's flags (`/Od /Og /Oi
/Ot /Oy /Ob2 /Gs /Ow /Gy /GX-`) produces exactly that pair and the 0x14 frame
for a top-of-try `float x = 0.0f;`; it also shows any float/double construct in
a try/catch function emits `fwait` at the try entry/exit blocks (try/catch-only
probes have none). Adding the unused declaration would raise the row to 100%,
but it is an unused variable added only for codegen, forbidden by the AGENTS
dummy-local rule. Current report row: **92.62%** (`0.926174`); MAP reccmp
`--nolib` **199 / 199 implemented**, Accuracy **99.62%**, Progress **99.62%**.
The clean source keeps its complete functional identity and the residue stays.

## Folded base-stub names for vtable closure (2026-12-27)

Seven vtable rows were below 100% (`Entity`, `CMainMap`,
`MAP_WINDOW_BASE`, `MAP`, `CControl`, `CButton`, `CScrollBar`). Every slot
difference came from three ICF-folded stubs whose reference addresses serve
multiple table slots and whose catalogue `SYMBOL` markers did not name this
build's analysis-PDB survivor:

- `0x10001010` (ret-4 zero stubs in `Entity`/`MAP` tables) was `?f2@Entity@@UAEKK@Z`;
  our build exposes `?Execute@Entity@@UAEKK@Z` at the matching `0x10011180`.
- `0x100016D0` (inline `return 1` stubs in `Entity`/`MAP_WINDOW_BASE` tables)
  was `?Init@Entity@@UAEKPAX@Z`; our build exposes
  `?ProcessMessage@MAP_WINDOW_BASE@@UAEHPAE@Z` at the matching `0x10002290`.
- `0x1000D3B0` (shared empty stubs in `MAP_WINDOW_BASE` and control `OnNotify`
  slots) was `?v9@MAP_WINDOW_BASE@@UAEXXZ`; our build exposes
  `?Start@MAP_WINDOW_BASE@@UAEXXZ` at the matching `0x10002260`.

Re-pointing the three `SYMBOL` markers to the PDB survivors (the folded-name
rule) restores the missing function pairings and all vtable slots; no source
changed. Measured with the existing analysis build: `reccmp-vtable` **9/9
tables 100%**; reccmp `--nolib` **Implemented 100.00% (199 / 199)**, Accuracy
**99.59%**, Progress **99.59%** (was 196 / 199, Accuracy 99.58% / Progress
98.08%); `datacmp` 749 variables, 0 issues; `verexp` empty; annotations lint
clean.

## CMainMap::ButtonCallback frame-residue recheck (2026-12-27)

REA IDA at `0x10008FE0` (`0x10008FE0..0x1000922E`, 590 bytes, catch funclets
`0x100091E1`/`0x10009215`) confirms the complete body and both handlers:
`isPressed = (m_result == 1)`, clear `m_result`/`m_dragStep`, save
`m_state`/`m_dragStep`, dispatch on `m_id` (`4/5/11 -> ProcessButtonYes`,
`8 -> StartNewSector(m_nearIsland)`, `6/12 -> clear savedState[6]/
patternNations/enemyPatterns, optional 0x20 reputation -5 / crew-angry /
pendingMessage 0xB, SetMessages(0,0,0), optional 6 same update`, `7 -> clear
patternNations + SetMessages`, `0 -> PressExit`, `9/10 -> scroll loops calling
SetScrollPos/DrawIslands`), then the unconditional `MapBlitImage` with
`m_buttons[m_id].surfaces[oldState]` and `m_redraw = 1`. Both catch handlers log
`g_logButtonCallback` unconditionally and rethrow (`throw 0`/`throw;`). The
clean source already reproduces every instruction; the only diff is the frame
size (`sub esp, 0x34` vs `0x28`) and three slot displacements: the reference
has three unaccessed 4-byte slots at `-0x24/-0x28/-0x2c` between `owner`
(`-0x20`) and `scrollStep` (`-0x30`).

Compiler-source check: C1XX emits FE locals per scope in name-hash bucket order
(`c1xx/declarations/hash_scope_emit_il.c`; C1XX buckets in
`probes/il/scope-hash.*`), and C2's `read_function_symbols.c:66-68` calls
`fe_symbol_assign_frame` for every emitted auto local
(`c2/ir/fe_symbol_assign_frame.c` -> `frame_alloc_local.c`), so an unreferenced
auto local still gets a frame home; `c2/frame/stack_frame_layout_pass.c` takes
`assign_temp_homes_in_reference_order` for this `/Og` + `/GX-` EH function
(`fn->flags & 0x10000 && g_opt_eh_enabled == 0`). Probes with MAP's flags
(`/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Ow /Gy /GX-`) confirm used
int/pointer/const/initialized locals always emit stack accesses, while
uninitialized unreferenced locals in the `if` scope reserve slots; three such
locals (buckets 0/1/3) place `scrollStep` at `-0x30`, catch `e` at `-0x34` and
the `throw 0` temp at `-0x38`. These are therefore dead source declarations in
the original; adding unused locals to shift the frame is forbidden by the
AGENTS dummy-local rule, so the clean source stays at **95.43%** with complete
functional identity. Naming recheck: the canonical decorated symbol
`?ButtonCallback@CMainMap@@SIXPAVCButton@@PAD@Z` and reference string
`g_logButtonCallback` (`"void CMainMap::ButtonCallback(CButton *b, char *Temp)"`)
confirm the static `__fastcall` signature and `b`/`Temp` parameter names; the
semantic locals keep the reference slot order. Re-measured after the parity
check (`.text 0x1912a bytes on both sides`): reccmp `--nolib` Accuracy
**99.58%**, Progress **98.08%**, Implemented **98.49% (196 / 199)**.

## CMainMap::GetNationFromLayer catch-handler fix (2026-12-27)

REA IDA at `0x10004D40` (`0x10004D40..0x10004E59`) shows both catch funclets
(`0x10004E0C` / `0x10004E40`) load `g_log` (`0x10055114`) and call
`AppendTrace` directly with no null test, as in the other MAP EH bodies. The
source's `if (g_log)` guards emitted two extra `test ecx, ecx; je` pairs,
which were the only differences in the 97.94% row. Removing both guards makes
the row **100.00%** with an empty diff. Functional identity recheck: the body
reads `m_patterns[layer][x][z]`, returns -1 when zero, stores it to the optional
`pattern`, returns `nation = layer` except for `layer == 4`, which selects
`m_islands[near_island].nation` when `near_island >= 0` else -1 and rerolls a
non-null `pattern <= 0x14` when `nation == 1` with
`rand() % m_patternCount2 + 0x15`; both catch blocks log
`g_logGetNationFromLayer` and rethrow. Naming recheck: the canonical decorated
symbol `?GetNationFromLayer@CMainMap@@QAEJJJJJPAJ@Z` and the reference trace
string `g_logGetNationFromLayer` (`"long CMainMap::GetNationFromLayer(long
layer, long x, long z, long near_island, long *pattern)"`) confirm the
signature and parameter names; the semantic local `nation` is kept.

The same unconditional-`AppendTrace` catch-handler fix was completed for the
remaining guarded MAP EH bodies while rebuilding: `CMainMap::Stop`,
`CMainMap::Realize`, `CMainMap::CheckCell` (`10_cmainmap3.cpp`), `CMainMap::CMainMap`,
`CMainMap::~CMainMap`, `CMainMap::LoadFlags` (`10_cmainmap1.cpp`), and
`CMainMap::PressExit`, `CMainMap::TryBuntInSea`, `CMainMap::TryBunt`,
`CMainMap::SetReputationMessage`, `CMainMap::ButtonCallback` (`10_cmainmap5.cpp`).
All of those rows except `ButtonCallback` (95.43%, remaining non-guard
residue) now match at **100.00%**. Measured after a full MAP rebuild:
`.text 0x1912a bytes on both sides` (analysis parity); reccmp `--nolib` Accuracy
**99.58%**, Progress **98.08%**, Implemented **98.49% (196 / 199)**; `datacmp`
749 variables, 0 issues; `verexp` empty. The method left the queue.

## CMainMap::Sail2Island catch-handler fix (2026-12-27)

REA IDA at `0x100098B0` shows both catch funclets (`0x100099A3` /
`0x100099D7`) load `g_log` (`0x10055114`) and call `AppendTrace` directly with
no null test, as in the other MAP EH bodies. The source's `if (g_log)` guards
emitted two extra `test ecx, ecx; je` pairs, which were the only differences in
the 97.98% row. Removing both guards makes the row **100.00%** with an empty
diff. Functional identity recheck: the body maps `island` through
`m_visibleIslands`, returns 0 when it equals `m_currentIsland`; otherwise it
loads `m_islands[islandIndex].mapCell`, computes `row = cell / 20` and
`col = cell - row * 20`, sets `m_targetX = col * 60 + 30` and
`m_targetY = row * 60 + 30`, calls `GoGoGo()` when `g_pendingIslandOpen == 0`,
stores `m_currentIsland`, calls `DrawIslands()` and returns 1; both catch blocks
log `g_logSail2Island` and rethrow. Naming recheck: the canonical decorated
symbol `?Sail2Island@CMainMap@@QAEHJ@Z` and the reference trace string
`g_logSail2Island` (`"BOOL CMainMap::Sail2Island(long island)"`) confirm
`BOOL __thiscall CMainMap::Sail2Island(long island)`; no reference MAP string
names the local cell coordinates, so the semantic `row`/`col` names are kept.
Measured after a full MAP rebuild: `.text 0x191ca bytes on both sides`
(analysis parity); reccmp `--nolib` Accuracy **99.38%**, Progress **97.88%**,
Implemented **98.49% (196 / 199)**; `datacmp` 749 variables, 0 issues; `verexp`
empty. The method left the queue.

## CMainMap::CalculateOurEnemyHP catch-handler fix (2026-12-27)

REA IDA at `0x10005230` shows both catch funclets (`0x10005310` /
`0x10005344`) load `g_log` (`0x10055114`) and call `AppendTrace` directly with
no null test, as in the other MAP EH bodies. The source's `if (g_log)` guards
emitted two extra `test ecx, ecx; je` pairs, which were the only differences in
the 97.98% row. Removing both guards makes the row **100.00%** with an empty
diff. Functional identity recheck: the body sums
`g_worldData.m_ships[m_enemyPatterns[i][j]].hitPoint` over rows with a
non-negative `m_patternNations[i]` and a non-negative ship index, adds
`g_player->unk_518` and each non-null `g_player->unk_12C[i]->unk_518` for
`i = 1..7`, writes the optional `our_hp`/`enemy_hp` outputs, and rethrows from
both log handlers. Naming recheck: the canonical decorated symbol
`?CalculateOurEnemyHP@CMainMap@@QAEXPAJ0@Z` and the reference trace string
`g_logCalculateOurEnemyHP` (`"void CMainMap::CalculateOurEnemyHP(long *our_hp,
long *enemy_hp)"`) confirm the signature and both parameter names; no reference
MAP string names the locals, so their semantic names are kept. Measured after a
full MAP rebuild: `.text 0x191da bytes on both sides` (analysis parity); reccmp
`--nolib` Accuracy **99.37%**, Progress **97.87%**, Implemented **98.49% (196 /
199)**; `datacmp` 749 variables, 0 issues; `verexp` empty. The method left the
queue.

## CMainMap::LoadSprites catch-handler fix (2026-12-27)

REA IDA at `0x10003240` shows both catch funclets (`0x10003354` /
`0x10003388`) load `g_log` (`0x10055114`) and call `AppendTrace` directly with
no null test, as in the other MAP EH bodies. The source's `if (g_log)` guards
emitted two extra `test ecx, ecx; je` pairs, which were the only differences in
the 98.11% row. Removing both guards makes the row **100.00%** with an empty
diff. Naming recheck: the canonical decorated symbol
`?LoadSprites@CMainMap@@QAEXXZ` and the reference trace string `g_logLoadSprites`
(`"void CMainMap::LoadSprites()"`) confirm
`void __thiscall CMainMap::LoadSprites(void)`; no reference MAP string names
the locals, so their semantic names are kept. Measured after a full MAP
rebuild: `.text 0x191ea bytes on both sides` (analysis parity); reccmp `--nolib`
Accuracy **99.36%**, Progress **97.86%**, Implemented **98.49% (196 / 199)**;
`datacmp` 749 variables, 0 issues; `verexp` empty.

## CMainMap::DrawAnchors catch-handler fix (2026-12-27)

REA IDA at `0x100081f0` shows both catch funclets (`0x1000833f` / `0x10008373`)
load `g_log` and call `AppendTrace` directly with no null test, as in the other
MAP EH bodies. The source's `if (g_log)` guards emitted two extra
`test ecx, ecx; je` pairs, which were the only differences in the 98.51% row.
Removing both guards makes the row **100.00%** with an empty diff. Naming
recheck: the canonical decorated symbol `?DrawAnchors@CMainMap@@QAEXXZ` and the
reference trace string `g_logDrawAnchors` (`"void CMainMap::DrawAnchors()"`)
confirm `void __thiscall CMainMap::DrawAnchors(void)`; no reference MAP string
names the locals, so their semantic names are kept. Measured after a full MAP
rebuild: `.text 0x191fa bytes on both sides` (analysis parity); reccmp `--nolib`
Accuracy **99.32%**, Progress **97.83%**, Implemented **98.49% (196 / 199)**;
`datacmp` 749 variables, 0 issues; `verexp` empty.

## CMainMap::Start catch-handler fix (2026-12-27)

REA IDA at `0x10003e40` shows both catch funclets load `g_log` and call
`AppendTrace` directly with no null test (`0x10004265` / `0x100042a2`, matching
the `Init` handlers). The source's `if (g_log)` guards emitted two extra
`test ecx, ecx; je` pairs, which were the only differences in the 99.32% row.
Removing both guards makes the row **100.00%** with an empty diff. Naming
recheck: the canonical decorated symbol `?Start@CMainMap@@UAEXXZ` and the
reference trace string `g_logStart` (`"void CMainMap::Start()"`) confirm
`void __thiscall CMainMap::Start(void)`; no reference string names the locals,
so their semantic names are kept. Measured after a full MAP rebuild: `.text
0x1922a bytes on both sides` (analysis parity); reccmp `--nolib` Accuracy
**99.29%**, Progress **97.79%**, Implemented **98.49% (196 / 199)**;
`datacmp` 749 variables, 0 issues; `verexp` empty.

## CMainMap::Init catch-handler fix (2026-12-27)

REA IDA at `0x10001D30` shows the catch funclets `0x100029A8` (`catch (int)`)
and `0x100029E5` (`catch (...)`) load `g_log` (`0x10055114`) and call
`AppendTrace` directly with no null test. The source's `if (g_log)` guards
emitted two extra `test ecx, ecx; je` pairs that accounted for the 99.78% row.
Removing both guards makes the catch handlers reproduce the reference's
unconditional `g_log` dereference; the row is now **100.00%** with an empty
diff. Naming recheck: the canonical decorated symbol
`?Init@CMainMap@@UAEXXZ` and reference trace string `g_logInit`
(`"void CMainMap::Init()"`) confirm `void __thiscall CMainMap::Init(void)`;
no reference MAP string names the locals, so their semantic names are kept.
Measured after a full MAP rebuild: `.text 0x1925a bytes on both sides`
(analysis parity); reccmp `--nolib` Accuracy **99.28%**, Progress **97.78%**,
Implemented **98.49% (196 / 199)**; `datacmp` 749 variables, 0 issues; `verexp`
empty.

## CEdit::HandleKey functional identity and exact match (2026-12-26)

REA IDA at `0x1000DFD0` (`0x1000DFD0..0x1000E19D`, 461 bytes, with its
52-byte case map at `0x1000E1BC` and 7-dword jump table at `0x1000E1A0`)
confirms the complete body: dispatch `key` in `8..0x2E` to `VK_DELETE`,
`VK_LEFT`, `VK_RIGHT`, `VK_RETURN`, `VK_END`/`VK_HOME`/`VK_UP`/`VK_DOWN`,
`VK_BACK`, or the default exit; on editable keys reset `m_clearFlag`, clear
`m_text` only on the first guarded keystroke, shift the text with the
reference `strlen` length and `memcpy` calls for Delete/Backspace, update
`m_cursor`, set `m_result` on Return, and set `m_redraw = 1` on every exit
path (including no-op keys and the Backspace tail).

Source-shape fix that closed the 97.66% row: express each exit path's
`m_redraw = 1` explicitly (with explicit `break` on no-op/failure paths and
`return` only on the Left/Delete insert paths) instead of relying on one
post-switch `m_redraw = 1; return;` tail. That matches the sibling
`TWN_TEXTPANEL::HandleKey` shape: VC6's post-optimizer cross-jumps the
break-exit redraw tails into one shared block but leaves the VK_LEFT
fallthrough return inline (`jle` to the shared tail followed by `dec eax`,
`mov [m_cursor], eax`, `mov [m_redraw], 1`), so the reference block layout
is reproduced exactly. The Backspace branch uses `if (cursor != length)` for
the `memcpy` path and `m_text[length - 1] = 0` for the other, which selects the
reference `ecx`/strlen index and `je` layout; the two-step
`cursor = m_cursor - 1; m_cursor = cursor;` keeps the reference `eax`
temporary for the copy length.

The row is now **100.00%** with an empty diff and left the method queue.
Naming recheck: the canonical decorated symbol `?HandleKey@CEdit@@QAEXH@Z`
confirms `void CEdit::HandleKey(int)`; no reference MAP string names the
parameter or locals, and the existing `CEdit` fields (`m_cursor`,
`m_clearFlag`, `m_text`, `m_result`, `m_redraw`) match
`sd1_source/COMMON_H/ui_controls.h`, so the parameter `key` and local
`cursor` keep their semantic names. Measured after a full MAP rebuild:
`.text 0x1926a bytes on both sides` (analysis parity); reccmp `--nolib`
Accuracy **99.59%**, Progress **98.09%**, Implemented **98.49% (196 / 199)**;
`datacmp` 749 variables, 0 issues.

## CMainMap::Init functional identity and exact match (2026-12-26)

REA IDA at `0x10001d30` (`0x10001d30..0x10003497`) confirms the complete body
already reconstructed in `sd1_source/MAP/10_cmainmap2.cpp`: map setup, textures
and sprite rects, buttons and edit controls, message-rect scaling, flags and
cell data loading, island/message/sprite/anchor/pattern loaders, localized
repair strings, and both catch handlers. The reccmp diff had no missing
statement, call or handler; the only remaining differences were four
commutative x87 operand-order pairs in the message-rectangle block.

Source-shape fix: VC6 C2 sorts commutative operands by expression cost, which
put the global `g_screenRect`/`g_designHalfWidth`/`g_designHalfHeight` loads
first. Wrapping the member/global first factor in a compiler-folded `* 1.0f`
(e.g. `((float)m_messageRect.right * 1.0f) * g_screenRect.right`) gives that
operand higher tree cost so it sorts first, then the identity constant is
removed in simplification and the reference `fild`/`fld` order is restored for
all four pairs (`m_messageRect.right * g_screenRect.right`,
`m_messageRect.bottom * g_screenRect.bottom`, `g_uiScaleX * g_designHalfWidth`,
`g_uiScaleY * g_designHalfHeight`). This is the same folded-operand ordering
pattern recorded for `CMainMap::WaitForTime`.

The row is now **100.00%** with an empty diff and left the method queue. Naming
recheck: the canonical decorated symbol `?Init@CMainMap@@UAEXXZ` and the
reference trace string `g_logInit` (`"void CMainMap::Init()"`) confirm
`void CMainMap::Init()` with no parameters; no reference MAP string names the
locals, so the semantic names are kept. Measured after a full MAP rebuild:
`.text 0x1926a bytes on both sides` (analysis parity); reccmp `--nolib`
Accuracy **99.58%**, Progress **98.07%**, Implemented **98.49% (196 / 199)**;
`datacmp` 749 variables, 0 issues.

## CMainMap::WaitForTime functional identity and exact match (2026-12-26)

REA IDA at `0x10004630` (`0x10004630..0x100048AB`, 635 bytes including both
EH catch funclets at `0x1000485E`/`0x10004892`) confirms the complete body:
reject a missing `g_player` or a message-open state other than type 7; compute
`deltaRate = (float)DeltaTime * g_deltaTimeFactor`, advance `m_timeFactor` by
`(float)DeltaTime * g_anchorTimeStep` (clamped to `300.0f` above
`g_designHalfHeight`), and set `g_timeRate = g_anchorTimeRate * (deltaRate *
m_timeFactor)`; open the anchor message when no message is open and a current
anchor exists; clear the message/anchor and call `DrawAnchors` when the current
anchor island is `-1` and the month is 6, `-2` and the month is `0x12`, or
`> 0` and the expiry day matches; convert `m_shipX`/`m_shipY` to grid cells
with `g_cellGridScale`, rebuild the fractional world coordinates, and call
`MapSailAndEvent(DeltaTime, worldPositionX, worldPositionY)`. Both catch
handlers log unconditionally through `g_log` (no null guard; `int` also logs
the exception value) and rethrow.

Source-shape fix that closed the 97.52% row: the only remaining difference was
the operand order of the two grid-cell multiplications (`fld g_cellGridScale;
fmul [m_shipX]` versus the reference `fld [m_shipX]; fmul g_cellGridScale`).
VC6 C2 sorts commutative expression operands by operand cost, which puts the
global first for a plain `m_shipX * g_cellGridScale`; wrapping the member in a
compiler-folded `* 1.0f` preserves the value while restoring the reference
member-first x87 operand order and making both positions match byte-for-byte.

The row is now **100.00%** with an empty diff and left the method queue. Naming
recheck: the canonical decorated symbol `?WaitForTime@CMainMap@@QAEXK@Z` and
the reference trace string `g_logWaitForTime` (`"void
CMainMap::WaitForTime(DWORD DeltaTime)"`) confirm the signature and
`DeltaTime` parameter name; no reference MAP string names the locals, so the
semantic names are kept. Measured after a full MAP rebuild: `.text 0x1926a
bytes on both sides` (analysis parity); reccmp `--nolib` Accuracy **99.57%**,
Progress **98.07%**, Implemented **98.49% (196 / 199)**; `datacmp` 749
variables, 0 issues; `verexp` empty.

## ``MAP::`scalar deleting destructor'`` functional identity and exact match (2026-12-26)

REA IDA at `0x10009AE0` (`0x10009AE0..0x10009B5B`, 123 bytes) confirms the
complete body: store the `MAP` vftable, delete non-null `g_mainMapA`
(`CMainMap::~CMainMap` plus `operator delete`), call `MapReleaseSurfaces`,
delete non-null `g_path` (`MAP_PATH::~MAP_PATH`, the folded empty stub, plus
`operator delete`), delete non-null `g_font` (`MAP_FONT::~MAP_FONT` plus
`operator delete`), store the `Entity` vftable, delete `this` when the
deleting-destructor flag has bit 0 set, and return `this`. The reference
leaves all three globals unchanged after deletion (no zero stores) and keeps
the loaded `g_mainMapA`/`g_path`/`g_font` pointer in `esi` across the
destructor and `operator delete` calls.

Source-shape fixes that closed the row:

- Replace the explicit `g_mainMapA->~CMainMap(); operator delete(g_mainMapA);`
  sequences with natural `if (g_...) delete g_...;` expressions. The explicit
  form reloaded the global before `operator delete`, omitted the
  `MAP_PATH::~MAP_PATH` call on `g_path`, and emitted extra zero stores to
  the globals; `delete` produces the reference call/reload stream, including
  the `ECX`/`ESI` register roles and `edi = this`.
- Remove the `g_mainMapA = 0`, `g_path = 0`, `g_font = 0` stores because the
  reference destructor does not clear them; `MAP::~MAP` stays defined before
  `CreateEntity` so VC6 inlines it into the scalar deleting destructor.

The row is now **100.00%** with an empty diff and left the method queue.
Naming recheck: the canonical decorated symbol `??_EMAP@@UAEPAXI@Z` confirms
the compiler-generated ``MAP::`scalar deleting destructor'(unsigned int)``; no
reference MAP DLL string mentions destructor locals, so the canonical class
destructor name is kept. Measured after a full MAP rebuild: `.text 0x1926a
bytes on both sides` (analysis parity); reccmp `--nolib` Accuracy **99.57%**,
Progress **98.07%**, Implemented **98.49% (196 / 199)**; `datacmp` 749
variables, 0 issues.

## MAP_PLAYER_TIME::TimeUpdate functional identity and exact match (2026-12-26)

REA IDA at `0x1000B970` (`0x1000B970..0x1000BA1D`, 176 bytes including
alignment) confirms the complete body: when `m_waitForSavedDate` is set, clear
`m_savedDateReached` on the first guard and, when `m_waitForSavedDate` is still
set, compare `savedParts` against `dateParts` from index 5 down to 0; a
difference greater than zero skips the update, otherwise set
`m_savedDateReached = 1` and clear `m_waitForSavedDate`. Then compute
`elapsed = (int)((float)deltaTime * rate)`, add it to `dateParts[0]`, clear
`m_rolloverFlag`, and run the carry loop over indices `0..4` using `divisors[i]`,
`resets[i]`, `m_watchUnit == i + 1` (after incrementing `i`) and
`m_rolloverFlag = 1` when the carry is nonzero; a zero quotient returns early.

Source-shape fixes that closed the row:

- Split the outer flag test into two sequential `if (m_waitForSavedDate)` blocks
  (the reference reuses the loaded value `eax` for the second `test`/`jz` after
  the `m_savedDateReached` clear).
- Use `while (i >= 0)` in the first loop with `int *savedBase = savedParts;`
  checked and an `int i = 5; int *saved = &savedBase[5];` walking pointer;
  indexing `dateParts[i]` gives the reference two decreasing pointers
  (`ecx`/`dateParts+5`, `edx`/`savedParts+5`), the `dec eax; sub ecx,4; sub
  edx,4` update order and `this` in `edi` with only three callee-saved
  registers.
- Reorder the date-part update to `dateParts[0] += elapsed; m_rolloverFlag = 0;` and
  use `while (i < 5)` with `dateParts[i]`, `divisors[i]`, `resets[i]`,
  `dateParts[i - 1] = resets[i - 1]`/`dateParts[i] += carry` expressed via
  `i`/`i + 1`: this makes VC6 keep a single base pointer `ecx` (`div
  [ecx-0x30]`, `mov edx,[ecx-0x18]`, `[ecx]`, `[ecx+4]`) and increments it
  after the body as in the reference, with `i` in `esi` and the `parts[1]`
  temporary in `ebx`.

The row is now **100.00%** with an empty diff and left the method queue.
Naming recheck: the canonical decorated symbol
`?TimeUpdate@MAP_PLAYER_TIME@@QAEXH@Z` confirms
`void __thiscall MAP_PLAYER_TIME::TimeUpdate(int)`; no reference MAP DLL
string mentions `TimeUpdate` or `deltaTime`, and local names are not present
in reference strings, so the canonical method name and semantic local names
are kept. Measured after a full MAP rebuild: `.text 0x1928a bytes on both
sides` (analysis parity); reccmp `--nolib` Accuracy **99.15%**, Progress
**97.65%**, Implemented **98.49% (196 / 199)**; `datacmp` 749 variables, 0
issues.

## MAP_PLAYER::PlayerUpdate functional identity and exact match (2026-12-26)

REA IDA at `0x1000BA90` (`0x1000BA90..0x1000BB1C`, 140 bytes) confirms the
complete body: call `m_time.TimeUpdate(timeValue)`, clear bit 4 in `m_state`,
and when `m_experience >= m_nextRank` increment `m_rankNum` into `rankNum`,
compute the rank delay from `3000` on the first iteration and
`(int)((float)delay * g_repairTimeFactor)` on the remaining iterations, store
`m_nextRank = delay`, and set bit 4 in `m_state`. The loop runs `rankNum` times
with a zero-trip test and uses the 1.5 float at `0x1001BAA0`
(`g_repairTimeFactor`).

Source-shape fixes that closed the row:

- Write the condition as `if (m_experience >= m_nextRank)` so VC6 emits the
  reference `mov eax,[nextRank]; ... mov ecx,[experience]; cmp ecx,eax; jl`.
- Use `int rankNum = ++m_rankNum;` with a `for (int i = 0; i < rankNum; ++i)`
  loop: this produces the reference pre-increment in `ecx`, copy to `ebx`
  (`mov ebx,ecx`), zero-trip `test ebx,ebx; jle`, and `ebx`/`edi` loop
  registers.
- Declare the loop accumulator as a separate local `int delay;` (no
  initializer) inside the branch and store it to `m_nextRank`. The local's
  stack slot aliases the incoming `timeValue` argument home (`+0x14`), which
  keeps `timeValue` out of callee-saved registers (`mov eax,[esp+4];
  push eax` and direct `fild [esp+14h]`) and lets the compiler retain the
  cleared `m_state` bits in `ebp` through `mov ecx,[m_state]; ... mov ebp,ecx`.
  The body writes `delay` in both branches (`mov [esp+14h],3000` /
  `mov [esp+14h],eax`), matching the reference byte for byte.

The row is now **100.00%** with an empty diff and left the method queue.
Naming recheck: the canonical decorated symbol
`?PlayerUpdate@MAP_PLAYER@@QAEXH@Z` confirms
`void __thiscall MAP_PLAYER::PlayerUpdate(int)`; no reference MAP DLL string
mentions `PlayerUpdate`, `timeValue` or `delay`, so the canonical method name
and semantic local names are kept. Note the uninitialized `delay` source
form is a latent original-source UB when `rankNum <= 0` (the reference assembly
then reads the stale argument slot); recorded in
`docs/original-engine-bugs.md` and preserved by our source. Measured after a
full MAP rebuild: `.text 0x1929a bytes on both sides` (analysis parity);
reccmp `--nolib` Accuracy **98.37%**, Progress **97.38%**, Implemented
**98.99% (197 / 199)**; `datacmp` 749 variables, 0 issues.

## CMainMap::LoadPatterns functional identity and exact match (2026-12-26)

REA IDA at `0x10002BA0` (`0x10002BA0..0x10002F8F`, main body plus both EH
handlers) confirms the complete body: construct `MAP_PATH` for
`RESOURCE\INI\mapparam.ini` with `g_emptyDirs[1]` and `g_gameInfo->name`; set
`m_patternCount2 = 0`; clear `m_patterns`, `m_patternInfo` and
`m_patternIsland`; read sections `MapPatterns` keys `pattern%d` for 0..63, and
when `strlen(rowBuffer)` parse the six comma-separated counts directly into
`m_patternInfo[i]` fields and increment `m_patternCount2` for `i > 20`; for four
nations format `groupText = "Pattern%s"` from `m_worldData.m_nations[i].name`,
read `map%d` rows 0..14 and split 20 comma tokens, storing `sscanf("%d")`
directly into `m_patterns[i][col][row]` when `strlen(token)`; parse
`PatternIsland`/`dxdy` `"%d,%d"` into `m_patternWidth`/`m_patternHeight`; read
`PatternIsland` keys `map%d` for each height row and split width comma tokens
into `m_patternIsland[row][col]`; delete `path`; both catch handlers log
unconditionally (`int` also logs the exception value) and rethrow.

Source-shape fixes from the 29.49% row:

- Replace the `for(;;)` loop with the reference sequential loops and delete the
  path after the island loop.
- Clear in reference order: `m_patterns` (0x5DC dwords), `m_patternInfo`
  (0x180), `m_patternIsland` (0x400).
- Store `sscanf` results directly into `m_patterns`/`m_patternIsland` under
  `if (strlen(token))`; the old `cellValue != -1` guard skipped explicit `-1`
  cells and the old `*token` test missed the reference inline `strlen`
  (`repne scasb`). The `strlen` form also drives the reference register roles
  (`ebx` column loop, `edi` token scan, `this` spilled at `-0x53c`).
- Under `/Od`, VC6 lays out frame slots by scope and 16-bucket name hash
  ascending. The outer-scope declarations `key` (6), `groupText` (2),
  `rowBuffer` (1), `token` (3, older) and `cursor` (3, newest) place
  `rowBuffer` at `-0x210`, `groupText` at `-0x310`, `cursor` at `-0x314`,
  `token` at `-0x414` and `key` at `-0x514`. Declaring `path` inside the try
  scope with reused loop counters `mapIndex` (1), `rowIdx` (5) and `colNum` (7)
  puts `mapIndex` at `-0x518`, `path` at `-0x51c`, `rowIdx` at `-0x520` and
  `colNum` at `-0x524`, matching the reference `0x530` frame exactly.
- Use plain `delete path;` so VC6 emits the reference `test esi,esi; je` null
  guard; the redundant `if (path)` guard dropped it in our build.

The row is now **100.00%** with an empty diff and left the method queue. Naming
recheck: the canonical decorated symbol `?LoadPatterns@CMainMap@@QAEXXZ` confirms
`void __thiscall CMainMap::LoadPatterns()`, and the trace string
`g_logLoadPatterns` reads `"void CMainMap::LoadPatterns()"`; no reference string
names the locals, so the semantic bucket-aligned names are kept. Measured after
a full MAP rebuild: `.text 0x192aa bytes on both sides` (analysis parity);
reccmp `--nolib` Accuracy **98.01%**, Progress **97.02%**, Implemented
**98.99% (197 / 199)**; `datacmp` 749 variables, 0 issues; `verexp` empty.

## `MAP_2D::ProcessEvent` functional identity and exact match (2026-12-26)

REA IDA at `0x1000F430` (`0x1000f430..0x1000f86b`, 1086 bytes) confirms the
complete body: widget-count and modal guards, viewport translation of the point,
`m_closeFlag` callback and widget-update loop, unsigned event switch dispatch,
`WM_LBUTTONDOWN`/`WM_LBUTTONUP`/`WM_RBUTTONDOWN`/`WM_MOUSEMOVE` handlers
(including the active-widget and type-2 text-panel rules), `WM_TIMER` repeat
guard, `WM_CHAR`, `0x0F` broadcast, `WM_KEYDOWN` Tab scan across widgets,
default active-widget dispatch, and the shared draw-position/return-1 tail.

Source-shape fixes that closed the row:

- The if/else chain is replaced by `switch ((unsigned int)event)` with the
  reference body order (`WM_KEYDOWN`, `0x0F`/`WM_PAINT`, `WM_CHAR`, `WM_TIMER`,
  `WM_MOUSEMOVE`, `default`, `WM_RBUTTONDOWN`, `WM_LBUTTONUP`,
  `WM_LBUTTONDOWN`), reproducing the reference unsigned `ja` dispatch tree.
- `localPt` copies `point` first and then subtracts the viewport, restoring the
  reference `mov ecx,[eax]; mov edx,[eax+4]; mov ebp,[esi+824h]` load order.
- `WM_LBUTTONUP` tests the inactive (`m_active < 0`) loop first; the
  `WM_MOUSEMOVE` handler tests the inactive/type-2 loop first with the shared
  `m_moveX`/`m_moveY` update source shape.
- The `WM_KEYDOWN` Tab loop uses `int widgetCount = m_widgetCount; int step = 0;`
  with `if (widgetCount >= 0) for (; step <= widgetCount && widgetCount >= 0; ++step)`, which
  keeps VC6 `/Og` from strength-reducing the rotated widget index and matches
  `lea ebx,[eax+edx+1]` / `inc edx; cmp edx,ecx; jle`.
- The draw position at `+0x0C..+0x13` is modeled as `POINT m_drawPos` and
  assigned `m_drawPos = localPt;`, reproducing the reference struct-copy
  epilogue schedule (`pop ebp; mov [esi+0Ch],ecx; pop ebx; mov [esi+10h],edx`).

The row is now **100.00%** with an empty diff and left the method queue. Naming
recheck: the decorated symbol `?ProcessEvent@MAP_2D@@QAEHPAUtagPOINT@@HHH@Z`
confirms `int __thiscall MAP_2D::ProcessEvent(POINT *, int, int, int)`; no
reference MAP DLL string mentions `ProcessEvent`, `point`, `event`, `wParam`,
`lParam` or `m_drawPos`, so the canonical method name and semantic names are
retained. Measured after a full MAP rebuild: `.text 0x1925a bytes on both
sides`; reccmp `--nolib` Accuracy **97.30%**, Progress **96.32%**, Implemented
**98.99% (197 / 199)**; `datacmp` 749 variables, 0 issues; `verexp` empty;
annotations lint clean.

## CMainMap::ProcessPattern functional identity and exact match (2026-12-26)

REA IDA at `0x100050d0` (`0x100050d0..0x1000522f`, main body plus both EH
catch handlers) confirms the complete body: store `_nation` into
`m_patternNations[idx]`; fill `m_enemyPatterns[idx]` with `-1`; when `idx == 0`
fill `m_enemyPatterns[1]` with `-1`; loop `i` over
`m_patternInfo[_pattern].merchantCount` storing
`GetShipType(1, merchantMinClass, merchantMaxClass)` into
`m_enemyPatterns[idx][i]`; loop `i` over `m_patternInfo[_pattern].enemyCount`
storing `GetShipType(0, enemyMinClass, enemyMaxClass)` into
`m_enemyPatterns[idx][12 + i]`; return `enemyCount + merchantCount`. Both catch
handlers log `g_logProcessPattern` unconditionally (the `int` catch also logs
the exception value) and rethrow.

The 32.34% row cached `row`/`info` pointers, used separate loop counters and
wrote the `-1` fills as `for` loops (which VC6 emits as the explicit
load/compare/store loop inside an EH function), giving a `0x28` frame, extra
spills and guarded catches. The reference fill is the `/Oi` intrinsic expansion
of `memset(..., -1, ...)`: a VC6 probe with the MAP flags confirms an explicit
`memset(m_enemyPatterns[idx], -1, sizeof(m_enemyPatterns[idx]))` inside the
`try` emits the reference `mov ecx, 0x18; or eax, -1; lea/shl/lea; rep stosd`
sequence (the same explicit fill loop does not become `rep stosd` under EH).
Removing the cached pointers, using one shared `int i`, indexing
`m_patternInfo[_pattern]` directly in the bounds and arguments, and dropping
the `if (g_log)` guards reproduces the reference prologue (`esi=this`,
`ebx=idx`, `edi=_pattern`, `0x14` frame), both loops, return and both catches.
The row is now 100.00% with an empty diff and left the queue.

Naming recheck: the canonical decorated symbol
`?ProcessPattern@CMainMap@@QAEJJJJ@Z` confirms
`long __thiscall CMainMap::ProcessPattern(long idx, long _nation, long _pattern)`,
and the reference trace string `g_logProcessPattern` reads
`"long CMainMap::ProcessPattern(long idx, long _nation, long _pattern)"`,
confirming the parameter names; no reference string names the local `i`, so
the semantic names are kept. Measured after a full MAP rebuild: `.text
0x1928a bytes on both sides`; reccmp `--nolib` Accuracy **96.95%**, Progress
**95.97%**, Implemented **98.99% (197 / 199)**; `datacmp` 749 variables, 0
issues; `verexp` empty; analysis parity clean.

## MapBlitBackground functional identity and source-shape match (2026-12-25)

REA IDA at `0x10010950` (`0x10010950..0x100109de`, 142 bytes) confirms the
complete body: cache `g_bgSurface` in `surface`; when `surface >= 0`, call
`g_blitApi2d->GetSpriteRect(surface, &src)` (vtable slot `+0x1C`), copy `src`
to `dst`, call `OffsetRect(&dst, dx, dy)` with `dx`/`dy` from
`g_bgOffsetX`/`g_bgOffsetY`, clip with `MapClipScreenRects(&src, &dst)`, and
call `g_blitApi2d->DrawSpriteBlend(0, g_currentSurface, surface, &dst, &src,
0)` (vtable slot `+0x14`). The body has no missing statement, branch or call.

The 36.56% row used the globals directly inside the guard, which kept the
local `surface` in `esi` only for the first call and reordered the offset
loads and `DrawSpriteBlend` arguments. Mirroring the verified sibling source
shape (`MENU::DrawDraggedImage`/`TOWN::TWN_BlitBackground`/
`RANSACK::RansackBlitBackground`, all the same 142-byte reference body) declares
`RECT src; RECT dst;` first and initializes `int surface = g_bgSurface; int dy
= g_bgOffsetY; int dx = g_bgOffsetX;` **before** the guard in that order. This
restores the reference 48-instruction length, entry `push ebx; push esi; mov
esi,[surface]; push edi` save order and register roles (`esi = surface`,
`ebx = dx`, `edi = dy`), and matches the whole tail from `CopyRect` through
`OffsetRect`, `MapClipScreenRects`, `DrawSpriteBlend` and `ret`.

Residue: the reference places the two `g_bgOffset*` loads after `test esi,esi;
jl` (four instructions, including the `jl` displacement) and loads the
`g_blitApi2d` vtable before `push edx; push esi`; our build places the offset
loads before the test and loads the vtable after the two pushes. This is the
same documented VC6 shrink-wrap/scheduler conflict as the three sibling rows:
loading the offsets inside the guard makes `shrink_wrap_callee_saves` place the
`push ebx`/`push edi` saves in the body (83.33%), while initializing them
before the guard puts all saves at entry but leaves the loads in the entry
block (the scheduler branch barrier prevents sinking them past `jl`). Source
declaration/scope/control-flow variants and flag checks do not separate the
two effects; the row stays at **91.67%** (44/48 instructions) as a compiler
tie-break residue.

Naming recheck: the canonical decorated symbol `?MapBlitBackground@@YAXXZ`
confirms `void __cdecl MapBlitBackground()`; no reference string names the
function or its locals, so the semantic `surface`/`dx`/`dy`/`src`/`dst` names
are kept. Measured after a full MAP rebuild: `.text 0x1925a bytes on both
sides`; reccmp `--nolib` Accuracy **95.17%**, Progress **93.26%**, Implemented
**97.99% (195 / 199)**; `datacmp` 738 variables, 0 issues; `verexp` empty;
analysis parity clean.

## CMainMap::ProcessMessage(LPBYTE) functional identity and exact match (2026-12-25)

REA IDA at `0x10007980` (`0x10007980..0x10007b7c`, 508 bytes including both EH
catch funclets) confirms the complete body: reject a null `pMData`; copy the
16-byte `MESSAGE_HEAD` from the buffer and advance a sliding cursor over the
payload; dispatch `head.type` as a signed `switch` with cases `0x7D5`, `0x17`,
`0x7D6` and `0xBC8`. Cases `0x7D5` and `0x7D6` do nothing when
`g_sectorActive != 0`; otherwise they set `g_lastMessageValue` from the first
payload dword, load the second payload dword into the `argument` local, advance
to the text at buffer `+0x18` and call `SetMessages(1, 3, text)` /
`SetMessages(1, 0, text)`. Case `0x17` sets `m_refresh`, clears
`g_sectorActive`, calls `Start()` and `SetMessages(0, 0, 0)`, clears
`g_cursorIndex`, and when `g_player` and its world table exist with
`list[0].count > 0` copies `list[0].nation` into `m_islands[0].nation`
(normalising nation 4 to 1), then calls `UpdateIslandsLayer()`. Case `0xBC8`
calls `SaveAllFiles()`. Every path returns 1. Both catch handlers log
unconditionally (`int` also appends the exception value) and rethrow.

Source-shape fixes: use a real `MESSAGE_HEAD` copy and a `cursor` whose
declaration order (C1XX bucket 3: `cursor` before `argument`) places `argument`
at `-0x24` and `cursor` at `-0x28`, with `head` at `-0x20..-0x14`, `list` at
`-0x2c`, `i` at `-0x30` and catch `e` at `-0x34` (frame `0x30`). The payload
cursor starts at `pMData` and advances by `sizeof(MESSAGE_HEAD)`; reading the
middle payload dword into the `argument` local before the two `+= sizeof(dword)`
steps reproduces the reference `mov [ebp-0x28],eax` / `mov [ebp-0x24],edx`
sequence (the shipped binary stores `argument` and never reads it). The
world-table block uses `if (list) { int i = 0; if (list[i].count > 0) ... }`
with `list[i]`/`m_islands[i]`, which reproduces the reference `mov [ebp-0x30],edi`
store and constant-folded zero offsets, and lets `/Og` keep the constant 1 in
`ebx` for both `m_refresh` and the nation-4 fallback. Each `0x7D5`/`0x7D6` case
puts `break;` inside the active branch and `return 1;` after the `if`, and case
`0x17` ends with `break;`; under `/Ot` C2's
`duplicate_exit_block_into_predecessors` (`g_opt_favor_speed`) then duplicates
the exit block into each predecessor, producing the reference's five separate
epilogues (`ret 4`) and per-path `mov eax,1` instead of the tail-merged single
epilogue. Declaration order of the switch cases yields the reference block
layout (`0x7D5`, `0x17`, `0x7D6`, `0xBC8`), and the cast `(int)head.type`
yields the reference signed `jg` decision tree. The catches drop the
reconstructed `if (g_log)` guards and log unconditionally. The row is now
100.00% with an empty diff and left the queue.

Naming recheck: the canonical decorated symbol
`?ProcessMessage@CMainMap@@UAEHPAE@Z` confirms
`BOOL __thiscall CMainMap::ProcessMessage(LPBYTE)`, and the reference trace
string `g_logProcessMessageData` reads
`"BOOL CMainMap::ProcessMessage(LPBYTE pMData)"`, confirming the parameter name
`pMData`; no reference string names the locals, so the semantic
`cursor`/`head`/`argument`/`list`/`i` names are kept. Measured after a full MAP
rebuild: `.text 0x1927a bytes on both sides`; reccmp `--nolib` Accuracy
**94.25%**, Progress **92.35%**, Implemented **97.99% (195 / 199)**; `datacmp`
738 variables, 0 issues; `verexp` empty; analysis parity clean.

## CMainMap::DrawIslands functional identity and exact match (2026-12-25)

REA IDA at `0x10007FF0` (`0x10007FF0..0x100081F0`, 508 bytes including both EH
handlers) confirms the complete body: when `m_currentIsland >= 0`, set the
description edit text to `m_islands[m_currentIsland].text`; leave early when
`m_editIsland->m_enabled` is false; copy `m_editIsland->m_rect` into a local
`rect`, blit the edit background, measure the `WICKED` text into `outWidth` and
`outHeight`, then iterate `m_scroll->m_scrollPos .. m_scrollPos +
m_scroll->m_pageSize`, skipping entries beyond `m_visibleIslandCount`. For each
visible island it computes `y = line * outHeight + m_editIsland->m_rect.top`
and `x = m_editIsland->m_rect.left`, highlights the selected entry with
`MapBlitRect(m_canvasSurface, g_highlightTexture, &rect, 0)` using the fields in
left/right/top/bottom order, draws the display name with `MapDrawText`, and
advances the line counter; it sets `m_redraw = 1` after the loop. Both catch
blocks log unconditionally (`int` also logs the exception value) and rethrow.

Source-shape fixes: the reference passes `&m_editIsland->m_rect` (not `&rect`) to
`MapBlitScaled`; keeping that call while still initializing `RECT rect = ...`
preserves `eax` as the edit-rect pointer, producing the reference
`add eax, 0Ch; mov ecx, eax` copy and also restoring the reference
`MeasureText` argument-address register order. `textWidth`/`textHeight` are
left uninitialized (the reference emits no zero stores) and `lineNo`/`slot`
use the reference C1XX hash buckets (`rc` 2, `lineNo` 3, `slot` 4,
`textWidth` 6, `textHeight` 9) to place the locals at `-0x20..-0x14`, `-0x24`,
`-0x28`, `-0x2C`, `-0x30` (the V3 rename `rc` -> `rect`, bucket 1, preserves this slot order); the loop-body `x`/`y` locals occupy `-0x34/-0x38`.
The highlight writes `rect.left = m_editIsland->m_rect.left` (the separate `x`
local remains for the `MapDrawText` argument), which matches the reference
`imul edi, [ebp-0x30]` memory operand, keeps `x` in `ecx`, reloads
`textHeight` in the highlight, and puts `&rect` in `eax` for `MapBlitRect`.
The enabled check is written as an early return so the false edge skips the EH
state clear as in the reference; both catches log unconditionally. The row is
now 100.00% with an empty diff and left the queue.

Naming recheck: the canonical decorated symbol `?DrawIslands@CMainMap@@QAEXXZ`
confirms `void __thiscall CMainMap::DrawIslands()`, and the reference trace
string `g_logDrawIslands` reads `"void CMainMap::DrawIslands()"`; no reference
string names the locals, so the semantic names `rect`/`textWidth`/`textHeight`/
`lineNo`/`slot`/`x`/`y` are kept. Measured after a full MAP rebuild: `.text
0x1922a bytes on both sides`; reccmp `--nolib` row **100.00%**, Accuracy
**93.61%**, Progress **91.73%**, Implemented **97.99% (195 / 199)**; `datacmp`
738 variables, 0 issues; annotations lint clean.

## CEdit::Layout functional identity and exact match (2026-12-25)

REA IDA disassembly `0x1000dae0` (488 bytes, `0x1000dae0..0x1000dcc8`)
confirms the complete body: measure `text` with the object's own `m_font`
(`GetFontId(m_fontName, m_fontSize)`), compute `maxWidth = 2 * (m_rect.right -
m_rect.left) - 20`, and for each output line scan glyph widths from
`m_font->m_fonts[fontId].glyphs`, stopping on NUL, CR/LF (consuming the EOL
byte), or reaching `maxWidth`. When the scan stopped before NUL, back up over
alphanumeric/extended characters and characters in `g_wordBreakChars` while
removing their widths, updating `cursor` only if a positive prefix remains;
otherwise trim from the line end while `lineWidth > maxWidth`. Skip runs of
spaces, strip trailing CR then LF from `lineLength`, and store
`m_lines[i].count/width` plus `m_lines[i+1].start` until NUL or 511 lines.
The reference still tests the full unsigned range `prevChar < 0xE0 ||
prevChar > 0xFF` (VC6 emits both `cmp 0xE0` and `cmp 0xFF`), so the condition
keeps the explicit upper bound.

The previous source used the global `g_font` instead of `m_font`, had an extra
`checkLength`/`emptyLine` state machine, and accessed the glyph table through
`map_font_entry::glyphs` starting at `+0x148` with `cx` at `+0x00`. Reference
accesses the glyph width as `[entry + 0x144 + ch*12 + 4]`; the true
`MAP_FONT_GLYPH` layout is `{unk_00, cx, unk_08}` with the table at
`entry+0x144`, keeping every `cx` address identical while matching the
reference addressing (verified by the still-100% `GetFont`/`MeasureFont`/
`MeasureText` rows). `unk_D08` keeps the `0xD0C` entry stride. Declaring
`lineIndex` after `line[0] = 0` before the length check, `wordEnd` before
`keepLength`, and a `lineKept` flag for the shared trim path reproduces the
reference frame slots (`[esp+0x10]` line index, `0x18` max width, `0x1c` next
line, `0x20` glyph base) and instruction stream with an empty diff. The row is
now 100.00% and left the queue.

Measured after a full MAP build and analysis parity check (`.text 0x1921a bytes
on both sides`): reccmp `--nolib` Accuracy **93.30%**, Progress **91.43%**,
Implemented **97.99% (195 / 199)**; `datacmp` 738 variables, 0 issues; `verexp`
empty; annotations lint and pre-commit hook clean.

## CMainMap::OpenIsland(char *, int) functional identity and matching closure (2026-12-25)

REA IDA at `0x10006420` (`0x10006420..0x100065b5`, main body plus both EH catch
handlers) confirms the complete body: scan `m_islands[i].name` with `_strcmpi`
from `i = 0` until a match, skip the body when `i >= m_islandCount`, read
`m_islands[i].mapCell`, derive `cellRow = cell / 20` and
`col = cell - cellRow * 20`, compute integer shifted coordinates
`shiftedX = (int)((float)(col * 60 + 30) - (float)m_mapRect.right * g_half)`
and the matching Y expression with `m_mapRect.bottom`, store them into
`m_mapShiftX`/`m_mapShiftY`, set `m_shipX`/`m_shipY` to the cell centre floats
when `set_ship` is nonzero, and call `OpenIsland((long)i, (long)cell)`. Both
catch handlers log `g_logOpenIslandByName` unconditionally and rethrow (the
`int` catch also appends the exception value).

The 40.93% row used an `islandIndex = -1` search result and an early `return`
when not found, kept separate `tx`/`ty` locals with the wrong shift expression
(`tx - (int)(right * g_half)` instead of the float subtraction truncated once),
and guarded the catches with `if (g_log)`. Removing `islandIndex` and wrapping
the body in `if (i < m_islandCount)` shares the single epilogue, and declaring
the integer shift results in locals with reference hash-bucket order
(`col` 0, `shiftedX` 4, `cellRow` 6, `shiftedY` 7, `cell` 14; `i` at function
scope) reproduces the reference frame and instruction stream exactly, leaving
an empty diff. Naming recheck: the canonical decorated symbol
`?OpenIsland@CMainMap@@QAEXPADH@Z` confirms
`void __thiscall CMainMap::OpenIsland(char *, int)`, and the reference trace
string `g_logOpenIslandByName` reads
`"void CMainMap::OpenIsland(char *_NewIslandName,BOOL set_ship)"`, confirming
the parameter names; no reference string names the locals, so the semantic
names are kept. The row is now 100.00% with an empty diff and left the queue.
Measured after a full rebuild: `.text 0x1924a bytes on both sides`; reccmp
`--nolib` Accuracy **92.99%**, Progress **91.13%**, Implemented **97.99%
(195 / 199)**; `datacmp` 738 variables, 0 issues; analysis parity clean;
annotations lint clean.

## CMainMap::Execute functional identity and exact match (2026-12-25)

REA IDA at `0x100067f0` (`0x100067f0..0x1000794c`, main body plus both catch
funclets) confirms the complete body: acquire the cursor, select among the eight
edge/corner cursors and half-rectangle offsets, advance the cursor movement
speed (`g_moveSpeedRemainder` / 10 and remainder), apply arrow-key map scrolling
with clamping, advance the moving-ship interpolation and `g_timeRate`, clamp
ship/cell coordinates, compute the 3x3 map-cell offsets, refresh the visible
cell, scroll the map near the ship, detect/announce nearby islands, update the
edit-time text on date change, add the frame delta to `g_flagCounts[4]`, update
the inactive-time clock text, run the monthly salary / weekly crew message and
`MAP_PLAYER_TIME::TimeSet` / `MAP_PLAYER::PlayerUpdate` block, then zero
`g_timeRate` and dispatch `m_map2d->ProcessEvent(&pointValue, 0x113, DeltaTime, 0)`.
Both catches log unconditionally and rethrow (`int` also logs the exception
value).

Functional fixes from the 41.49% source: use `m_mapPosX`/`m_mapPosY` for the
cursor-rect `OffsetRect` (the reference offsets fields `0x167BCC/BD0`, not
`m_mapShiftX/Y`), divide the edge cursor offsets for `g_cursorRects[6].right`,
`[6].bottom` and `[2].bottom` by 2, use the short-circuit key condition
`(!PtInRect && LBUTTON) || SHIFT`, set `m_redraw` only when motion remains for
cases 7/8, compare against `g_zeroFloat`, index `g_monthTable` without a bounds
guard, use `g_periodPmUnused`/`g_periodAmUnused` for the >=10-minute time
format, copy the six cached date fields with the reference `rep movsd`, pass
`displayName` before the nation template in the island message, invert the
month-change branch and compute the week `(unsigned)dateParts[3] / 7` once,
and make the catches log unconditionally. Source-shape fixes: one shared `rect`
for cursor and cell rectangles, separate cursor-zone `if` blocks matching the
reference branch layout, non-loop locals declared at function scope in `/Od`
name-hash bucket order (fields match the reference frame exactly: `source`
-0x220, `format` -0x628, `nationBuf` -0x424, `work` -0x790, `pointValue` -0x65c,
`mapCells` -0x654, etc.), `motion = 1` assigned at the start of the try block,
inline cell-offset formulas without extra intermediate locals, and branch-local
`work`/`msgIndex` inside the month branch.

Exact-match fixes: wrap the desired-first x87 operands in the compiler-folded
identity `(deltaStep * 1.0f)` / `(m_shipX * 1.0f)` / `(m_shipY * 1.0f)` so C2
sorts them ahead of the global scale operands and the x87 load order matches
`g_sailingTimeRate`, `g_cellGridScale` and `g_negCellGridScale`. For the 3x3
grid block, `mainMoveDy` is initialized to `-20` at function scope and the
vertical additions are written as `x - mainMoveDy * (int)(...)`; C2 propagates
the constant `-20` into the cell expressions, eliminates the dead initializer,
and emits the reference shared negate/shift/subtract vertical-term sequence
before `mainMoveDy` is reassigned to the ship Y move delta. The cursor drag
block uses `if (cursorSpeed != 0) { switch ... } if (motion) m_redraw = 1;`
(equivalent because `motion` stays 1 when the switch is skipped), restoring the
reference branch layout and avoiding VC6's constant-1 register coalescing so
`push 1` and both `m_redraw = 1` stores stay immediate.

The row is now **100.00%** with an empty diff and left the queue. Measured
after a full rebuild: `.text 0x1913a bytes on both sides`; reccmp `--nolib`
Accuracy **99.62%**, Progress **99.62%**; `datacmp` 749 variables, 0 issues;
analysis parity clean. Naming recheck: the canonical decorated symbol
`?Execute@CMainMap@@UAEHK@Z` confirms
`BOOL __thiscall CMainMap::Execute(DWORD DeltaTime)`, and the reference trace
string `"BOOL CMainMap::Execute(DWORD DeltaTime)"` names the parameter
`DeltaTime`; local names are not present in reference strings and the chosen
semantic names reproduce the `/Od` bucket frame layout.

REA IDA at `0x10008d30` (`0x10008d30..0x10008f00`, main body plus both catch
funclets) confirms the complete body: call `SetMessages(0, 0, 0)`; switch on
`m_messageType` where cases 0-5, 9, 10 copy `m_eventType = m_messageType`, call
`Send_Message(g_dispatch, 0x204, 5, 0, g_eventTagYes, 0xE8, &m_eventType)` and
`StartNewSector(m_nearIsland)`; cases 6 and 0x20 compare `m_crewSalary` with
`g_player->m_gold`, setting `m_crewAngryFlag = 1`/`m_pendingMessage = 0x21` when
the salary exceeds gold and otherwise clearing `m_crewAngryFlag` and
subtracting the salary from gold; case 0xC sends `0xBD3` with
`g_buntEventTag`/`g_buntEventString`; case 0x21 subtracts 5 from
`m_reputationScore` and sets `m_pendingMessage = 0xB`. The `int` catch logs the
exception value and `g_logProcessButtonYes`, then `throw 0`; the `...` catch
logs `g_logProcessButtonYes` and rethrows; both log unconditionally (no
`g_log` null guard). Source-shape fixes: removed the `if (g_log)` guards and
the `salary`/`gold` locals, expanded cases 6 and 0x20 as separate direct
`m_crewSalary > g_player->m_gold` blocks, and ordered the cases as 0x21, 6,
0x20, 0xC, then the 0-5/9/10 group to match the reference jump-table indices,
case-block layout and branch directions. `g_logProcessButtonYes` is
`"void CMainMap::ProcessButtonYes()"`, and the canonical
`?ProcessButtonYes@CMainMap@@QAEXXZ` confirms `void __thiscall
CMainMap::ProcessButtonYes()` with no parameters; no reference string names
any locals, so the semantic locals/field names are kept.

Residue: the reference has a 4-byte float local at `[ebp-0x14]` initialized to
zero before `SetMessages` (`wait` + `mov dword ptr [ebp-0x14], edi`) that is
never read anywhere in the body or either catch funclet. A compiler probe
confirms VC6 emits exactly `fwait` + that zero store for an unreferenced
`float x = 0.0f;` at the top of the try block (and reserves the 4-byte slot,
giving the reference frame `0x14`). Adding that declaration raises this row to
100.00%, but it would be an unused variable added only for codegen, which the
AGENTS dummy-local rule forbids. The clean source therefore keeps frame `0x10`;
the only reccmp differences are `sub esp, 0x14` vs `0x10`, the missing
`wait`/dead float store, and the jump-table relative addresses shifted by the
4-byte frame difference. Measured after a full rebuild: `.text 0x1931a bytes on
both sides`; reccmp `--nolib` row **93.70%**, Accuracy **92.43%**, Progress
**90.57%**, Implemented **97.99% (195 / 199)**; `datacmp` 737 variables, 0
issues; analysis parity clean.

## CMainMap::LoadIslands functional identity and matching closure (2026-12-25)

REA IDA at `0x100033b0` (`0x100033b0..0x10003788`, 985-byte main body plus both
EH handlers) confirms the complete body: construct `MAP_PATH` for
`RESOURCE\INI\mapparam.ini` with `g_emptyDirs[4]` and `g_gameInfo->name`; if
`m_idf.Open("RESOURCE\\WORLDS\\islands_x.idf")` succeeds, clear
`m_visibleIslandCount` and `m_islands`; read the comma-separated active flags
list via `MAP_PATH::GetKey("Islands", "islands")`; loop `position` while
`m_idf.FindField(position, "name")` is non-null, copy the name, parse the active
flag, `map_cell` triple, class and town fields, match the island against
`g_player->m_pWorldTable` with `_strcmpi` (mapping nation 4 to 1), parse `nation`
when unmatched, append active islands to `m_visibleIslands`, format/read the
`.txt` and `.nme` files into `text`/`displayName`, and stop after a negative
`mapCell`; then store `m_islandCount`, call
`m_scroll->SetScrollRange(0, 0, m_visibleIslandCount)`, and delete the path. Both
catch handlers log unconditionally (`int` also logs the exception value) and
rethrow. On `Open` failure the reference returns immediately without deleting
the already-allocated `MAP_PATH` (see `docs/original-engine-bugs.md` entry 19).

Source-shape fixes: use a single 256-byte `buffer` (the old code had an extra
`file[256]`, giving a `0x244` frame instead of `0x144`); drop the null guards
around the class/town `FindField` results and the `g_player` ternary (the
reference copies both strings and dereferences `g_player->m_pWorldTable`
unconditionally); index `m_islands[position]` directly instead of a local island
pointer (restores the reference `this + 0x314*i` CSE slot and register
allocation); use `plist[0].count` directly (no cached count); make the failed
`Open` an early `return` so the false edge jumps past the state store as in the
reference. Under `/Od`, VC6 orders frame slots by scope and then the 16-bucket
name hash ascending (newest declaration first within a bucket). With all five
working locals in the try scope, the reference slot order (`name` at `-0x114`,
`list` at `-0x118`, `index` at `-0x11c`, `path` at `-0x120`, `plist` at
`-0x124`, with `j` deeper in the `for` scope at `-0x128`) requires ascending
buckets; the semantic names `namePtr` (bucket 0), `flagsStr` (1), `position`
(3), `mapPath` (6) and `worldTable` (13) reproduce the exact frame. The row is
now 100.00% with an empty diff and left the queue. Naming recheck: the canonical
symbol `?LoadIslands@CMainMap@@QAEXXZ` confirms
`void __thiscall CMainMap::LoadIslands()`, and the trace string
`"void CMainMap::LoadIslands()"` names no parameters; local names are not present
in reference strings. Measured after a full rebuild: `.text 0x192fa bytes on
both sides`; reccmp `--nolib` Accuracy **91.89%**, Progress **90.04%**,
Implemented **97.99% (195 / 199)**; `datacmp` 737 variables, 0 issues; analysis
parity clean.

## MAP::ProcessMessage(LPBYTE) functional identity and matching closure (2026-12-25)

REA IDA at `0x1000a420` (`0x1000a420..0x1000a4ea`, 205 bytes) confirms the
complete body: return 0 for a null `pData`, copy the 16-byte `MESSAGE_HEAD`
from `pData` (the reference keeps `head.type` in `esi` and stores the other
three fields to a dead local copy), call `g_uiManager.UiNotify(pData)`, then
dispatch `head.type`: case `0x0E` compares the string at payload+4 against
`g_mapMessageName` with `_strcmpi`, and when different sets
`g_pendingIslandOpen = 1` and inlines `strcpy` into `g_islandNameBuf`; case
`0x17` clears `g_player`, and when the saved `g_prevMapIndex` is nonnegative
sets `g_activeMapIndex`, fetches `g_maps[prevIndex]`, sets `g_mapActive = 1`,
and calls `Stop()` through vtable slot 2; every path returns 1. The 47.06% row
used `if`/`else if` with a direct `head.type` extraction and a direct
`payload.word.word1` address, which produced a different prologue and register
assignment (`pData` in `esi`, `lea +0x14`). Declaring the `MESSAGE_HEAD` copy
and a payload-base pointer before `UiNotify`, then using a `switch` on
`head.type` with a local `prevIndex` for the `0x17` case, reproduces the
reference instruction stream exactly, including the `lea edi,[eax+0x10]` plus
case-local `add edi,4` and the out-of-line `0x0E` block. Naming recheck: the
canonical decorated symbol `?ProcessMessage@MAP@@UAEKPAE@Z` confirms
`dword __thiscall MAP::ProcessMessage(LPBYTE)`; no reference string names the
function or its parameters, so the semantic `head`/`payload`/`prevIndex`/`map`
locals and `pData` parameter are kept. The row is now 100.00% with an empty
diff and left the queue. Measured after a full rebuild: `.text 0x192ea bytes
on both sides`; reccmp `--nolib` Accuracy **91.61%**, Progress **89.77%**,
Implemented **97.99% (195 / 199)**; `datacmp` 737 variables, 0 issues; analysis
parity clean.

## CMainMap::GoGoGo functional identity and matching closure (2026-12-25)

REA IDA at `0x10007b80` (`0x10007b80..0x10007cb4`, main body plus both EH catch
handlers) confirms the complete body: copy `m_shipX`/`m_shipY` to
`m_moveStartX`/`m_moveStartY`, compute `m_moveDeltaX = m_targetX - m_shipX` and
`m_moveDeltaY = m_targetY - m_shipY`, `m_moveDistance = sqrt(deltaX^2 +
deltaY^2)`, clear `m_moveProgress`, clear `g_firstMovePending` when either
delta is nonzero and it was set, copy the current ship coordinates to
`m_prevShipX`/`m_prevShipY`, and set `m_moving = 1`. Both catch handlers log
unconditionally (`int` appends the exception value then `g_logGoGoGo` and
rethrows 0; `catch (...)` appends `g_logGoGoGo` and rethrows). The 47.06% row
had no try/catch and used source-local `dx`/`dy` copies; that left a `0x18`
frame and spilled both deltas (`83.2%` after adding catches). Writing the
expressions through the member fields lets VC6 keep `m_moveDeltaX` in the x87
register and emit the reference `0x14` frame with one temporary delta slot.
Naming recheck: the canonical decorated symbol and `g_logGoGoGo` string confirm
`void CMainMap::GoGoGo()` with no parameters; local names are not present in
reference strings, so only the semantic field names are used. The row is now
100.00% with an empty diff and left the queue. Measured after a full rebuild:
`.text 0x192ca bytes on both sides`; reccmp `--nolib` Accuracy **91.34%**,
Progress **89.50%**, Implemented **97.99% (195 / 199)**; `datacmp` 737
variables, 0 issues; analysis parity clean.

## CMainMap::EditCallback functional identity and matching closure (2026-12-25)

REA IDA at `0x10009270` (`0x10009270..0x10009479`, main body plus both EH catch
handlers) confirms the complete body: store `owner->m_redraw = 1`, copy
`e->m_rect` to a local `RECT`, call `MapBlitScaled(owner->m_canvasSurface,
owner->m_backgroundSurface, &rect, 0, 0, 0)`, compute the reference's dead
`sourceText` local from `e->m_mode == 1 ? e->m_maskedText : e->m_text`, cache
`top = e->m_rect.top` and `textBlock = min(lineCount, visibleLines) *
m_measuredHeight`, compute `bottom = (int)((float)(e->m_rect.bottom -
e->m_rect.top - textBlock) * g_half)`, then loop `i = m_topLine ..
m_topLine + m_visibleLines`, skip `i >= m_lineCount`, copy each line with
`strncpy` and NUL-terminate, and call `MapDrawText` with x from
`rect.left + rect.right`, y from `(i - m_topLine) * m_measuredHeight + bottom +
top`, `1, 1`, `m_color`, `g_editTextFormat`, and the text buffer. Both catch
handlers call `g_log->AppendTrace` unconditionally (the `int` catch appends the
exception value then `g_logEditCallback` and rethrows 0; `catch (...)` appends
`g_logEditCallback` and rethrows).

Source-shape fixes: the buffer is `char text[256]` and is declared in the same
scope as the reference so the frame is exactly `0x144` with `text` at
`-0x120`, `sourceText` at `-0x124`, `i` at `-0x128`, `top` at `-0x12c`,
`textBlock` at `-0x130`, `mapOwner` at `-0x134`, and `bottom` at `-0x138`.
Remove the extra `lineCount`/`visible`/`shown`/`remaining`/`x`/`y` locals and
use `e->m_lines[i]` directly; inline the `MapDrawText` x/y expressions. The
decisive register-allocation fix is using `e->m_rect.top` (not the local `top`)
in the `bottom` expression: the reference's global optimizer reuses the cached
`top` value in `ecx`, which aligns the whole `ecx`/`edx`/`eax` temporary
coloring and the `bottom - top - textBlock` subtraction order. The two catch
blocks also drop the reconstructed `if (g_log)` guards; the reference logs
unconditionally. The row is now 100.00% with an empty diff and left the queue.
Naming recheck: the canonical decorated symbol
`?EditCallback@CMainMap@@SIXPAVCEdit@@PAD@Z` confirms
`static void __fastcall CMainMap::EditCallback(CEdit *e, char *Temp)`, and the
reference trace string `g_logEditCallback` reads
`"void CMainMap::EditCallback(CEdit *e, char *Temp)"`, confirming the parameter
names; local names are not present in reference strings, so the semantic
`mapOwner`/`sourceText`/`top`/`textBlock`/`bottom`/`text`/`i` names are kept.
Measured after a full rebuild: `.text 0x1923a bytes on both sides`; reccmp
`--nolib` Accuracy **91.07%**, Progress **89.24%**, Implemented **97.99%
(195 / 199)**; `datacmp` 737 variables, 0 issues; `verexp` empty; analysis
parity clean.

## CMainMap::isEnemy functional identity and matching closure (2026-12-25)

REA IDA at `0x10005360` (`0x10005360..0x10005472`, body plus both EH catch
handlers) confirms the complete body: reject `nation1 < 0`, `nation2 < 0`, or
`nation1 == nation2`; compute `withPlayer = (nation1 == 1 || nation2 == 1)`;
cache `g_player->m_pMarqueStates` in a local; when not at war with the player's
nation, compare the player's nation (`g_player->m_nation` at `+0x1C8`) against
both nations, require the marque-state pointer, select
`enemyNation = (ownNation == nation1) ? nation2 : nation1`, and return 0 unless
`relations[enemyNation] == 2`; otherwise return 1. Both catch handlers log
unconditionally (`int` also logs the exception value) and rethrow. The 47.76%
row had a combined three-way guard, mutated the `nation2` parameter, loaded
`m_pMarqueStates` repeatedly, and guarded the catches with `if (g_log)`.

Source-shape fixes: a file-local `static inline int MapPlayerNation()` returning
`g_player->m_nation` is called three times so the inlined calls reproduce the
three reference temporary slots (`-0x28`, `-0x2C`, `-0x30`) and the exact
register allocation (`edx`/`edi` params, `esi` relations pointer). Caching
`relations` places it at `-0x14`; `withPlayer` lands at `-0x18` and
`enemyNation` at `-0x1C`, giving the reference frame `0x24`. Splitting the
combined guard into three separate `if` statements makes VC6 place the shared
`return 0` epilogue after the EH handlers and emit `jne` from the marque check.
Naming recheck: the canonical decorated symbol
`?isEnemy@CMainMap@@QAEHJJ@Z` confirms `BOOL __thiscall CMainMap::isEnemy(long
nation1, long nation2)`, and the reference trace string `g_logIsEnemy` reads
`"BOOL CMainMap::isEnemy(long nation1, long nation2)"`, confirming the
parameter names; local names are not present in reference strings, so the
semantic `withPlayer`/`relations`/`enemyNation` names are kept. The row is now
100.00% with an empty diff and left the queue. Measured after a full rebuild:
`.text 0x1924a bytes on both sides`; reccmp `--nolib` Accuracy **90.80%**,
Progress **88.97%**, Implemented **97.99% (195 / 199)**; `datacmp` 737
variables, 0 issues; analysis parity clean.

## MapFindToken functional identity and matching closure (2026-12-25)

REA IDA disassembly at `0x10010C70` (`0x10010C70..0x10010D21`, 177 bytes)
confirms the complete body: reject a null `text` or `token`, reject an empty
`text` through `strlen`, save the token base, compute `strlen(text)` and
`strlen(token)`, then scan `text` with an index/counter loop. For each position
save the current text pointer, compare the first byte, and on a match run the
inner token-length loop advancing both pointers. A mismatch restores the token
base and saved text pointer, the outer loop advances, and success skips leading
spaces before returning the text pointer; loop exhaustion returns 0. The 50.00%
row was a structured `while` rewrite with extra locals (`textSize`,
`scanLimit`, `matched`, `stop`), a 16-byte frame and a different register
allocation. Restoring the original `found`/`savedText`/`tokenBase` loop shape
(the same source shape as the PotC 1.03 `FindToken` hint, without the duplicate
null guard and with the v1 space skip) reproduces the reference instruction
stream exactly; the row is now 100.00% with an empty diff and left the queue.
Naming recheck: the canonical decorated symbol
`?MapFindToken@@YIPADPBD0@Z` confirms
`char *__fastcall MapFindToken(const char *, const char *)`; no reference
string names the function or its parameters, so the semantic locals `found`,
`savedText`, `tokenBase`, `textLength`, `tokenLength`, `i` and `j` are kept.
Measured after a full rebuild: `.text 0x1923a bytes on both sides`; reccmp
`--nolib` Accuracy **90.45%**, Progress **88.63%**, Implemented **97.99%
(195 / 199)**; `datacmp` 736 variables, 0 issues; analysis parity clean.

## MapLoadImageVariant functional identity and matching closure (2026-12-25)

REA IDA at `0x100109f0` (`0x100109f0..0x10010a80`, 147 bytes) confirms the
complete body: call the inlined `MapSplitToken(name, base,
g_imageNameDelimiter)` helper (the three null guards on `name`, `base` and the
delimiter address, `strlen`-bounded copy loop stopping at the delimiter, and
terminating NUL), format `base` and `suffix` into `buffer` with
`g_imageVariantNameFormat` (`"%s%s"`) via `_sprintf`, then call
`MapLoadImage(buffer, prefix)` and return its result. The 50.47% row
open-coded a split loop plus an `else base[0] = 0` store; that kept `suffix`
live in an extra `ebp` callee-saved register and introduced a second loop
shape and a post-loop `jmp`. Replacing the hand-inlined code with the direct
`MapSplitToken(name, base, g_imageNameDelimiter)` call lets `/Ob2` emit the
reference inline expansion, keeps `suffix` in `edx` with no extra push/pop and
removes the extra null branch and store. The row is now 100.00% with an empty
diff and left the queue. Naming recheck: the canonical decorated symbol
`?MapLoadImageVariant@@YIHPBD00@Z` confirms
`int __fastcall MapLoadImageVariant(const char *, const char *, const char *)`;
the reference call sites in `MAP::Init` pass `(Buffer, <scroll suffix>,
ReturnedString)` and the third argument is forwarded as `prefix` to
`MapLoadImage`, so the existing semantic `name`/`suffix`/`prefix` names are
kept (no reference string names the parameters). Measured after a full
rebuild: `.text 0x1920a bytes on both sides`; reccmp `--nolib` Accuracy
**90.03%**, Progress **88.22%**, Implemented **97.99% (195 / 199)**;
`datacmp` 736 variables, 0 issues; analysis parity clean.

## CMainMap::SetMessages functional identity and matching closure (2026-12-25)

REA IDA/Ghidra at `0x10008580` (`0x10008580..0x10008A4D`) confirms the complete
body: reject flag updates while pending/delay or while the message is already
open, accept a matching pending message, then either close the message
(`CButton::SetState(1)`, disable the editor and the eight controls) or open it
(`MAP_PLAYER_TIME::TimeSet(0)`, reset the button state, set the four default
titles, play `mapevent2` and the pay titles for message 6, store the message
type, copy/shift `m_mapRect`, draw islands flags, blit the ship and optional
anchor clipped to the shifted rect, build the message texture, set the edit
text and enable the type-dependent buttons, select the island nation for
message 3, and set `m_redraw` on both paths). Both catch blocks log
`g_logSetMessages` (the `int` catch also logs the exception value) without a
null guard on `g_log`, matching the reference. Source-shape fixes: restore the
reference guard order (`if (m_messageOpen != 0) ... else ...`), write
`if (flag)` with the close branch out-of-line, inline the ship/anchor
coordinates into the `MapBlitClipped` calls, reuse the single `RECT rect` for the
message rect (`rect = m_messageRect; rect.right -= rect.left; rect.bottom -= rect.top;
rect.left = 0; rect.top = 0;`), use `txt ? txt : g_emptyMessage`, read
`m_messages[message].number` directly instead of a scalar/pointer local, and
place `m_redraw = 1` after the message-3 check inside the open branch (plus in
the close branch) instead of an early `return`. These choices reproduce the
reference frame `0x30`, register allocation, epilogues and the EH state stores
exactly (empty diff). Naming recheck: the canonical decorated symbol
`?SetMessages@CMainMap@@QAEXHJPAD@Z` confirms
`void __thiscall CMainMap::SetMessages(BOOL, long, char *)`, and the reference
trace string `g_logSetMessages` reads
`"void CMainMap::SetMessages(BOOL flag,long message,char *txt)"`, confirming
the parameter names. The row is now 100.00% (`51.66 -> 100.00`) and left the
queue. Measured after a full rebuild: `.text 0x1920a bytes on both sides`;
reccmp `--nolib` Accuracy **89.77%**, Progress **87.97%**, Implemented
**97.99% (195 / 199)**; `datacmp` 736 variables, 0 issues; `verexp` empty.

## MAP_2D::MAP_2D functional identity and matching closure (2026-12-25)

REA IDA/Ghidra at `0x1000EE90` (`0x1000EE90..0x1000EF1E`, 145 bytes) confirms
the complete constructor: store `g_uiApi = api`, `m_api = api`, initialise
`g_uiApi2d` with `GetService(GetLayerId(), 1)` and `g_sound` with
`GetService(GetLayerId(), 3)`, set `g_uiDispatch` to
`GetCoreInterface(-1)`, clear `m_active` to -1 and
`m_widgetCount`/`m_mouseDown`/`m_modal`/`m_closeFlag`/`m_viewportX`/`m_viewportY`
to 0, store `m_cookie = cookie`, and return `this`. The 53.01% row called all
three service methods through the `api` parameter, keeping `api` live across
calls in an extra callee-saved register (`push ebx`/`mov edi,[esp+0x10]`/
vtable kept in `ebx`). The reference reloads `m_api` from `[esi]` for each
call and only keeps `this`/vtable in `esi`/`edi`; calling through `m_api` in
the source reproduces the reference registration and instruction stream
exactly. Added the missing `GLOBAL` markers `g_uiDispatch` (`0x10055A2C`),
`g_uiApi` (`0x10055A30`) and `g_uiApi2d` (`0x10055A34`), resolving the three
`<OFFSET>` operands. The row is now 100.00% with an empty diff and left the
queue. Naming recheck: the canonical decorated symbol
`??0MAP_2D@@QAE@PAVVAPI@@PAX@Z` confirms
`__thiscall MAP_2D::MAP_2D(VAPI *, void *)`; no reference DLL string mentions
the constructor or its parameter names, so the semantic `api`/`cookie` names
are kept. Measured after a full rebuild: `.text 0x191aa bytes on both sides`;
reccmp `--nolib` Accuracy **89.28%**, Progress **87.48%**, Implemented
**97.99% (195 / 199)**; `datacmp` 734 variables, 0 issues; annotations lint
clean.

## CMainMap::GetWar functional identity and matching closure (2026-12-25)

REA IDA at `0x10005480` (`0x10005480..0x10005634`, 436 bytes including EH
funclets) confirms the complete body: scan the five pattern layers at
`m_patterns[layer][x][y]`, count non-zero layers, return 0 when at most one is
set, then for each non-zero layer different from `exist_layer` resolve both
nations with `GetNationFromLayer`, collect `isEnemy` matches, and roll
`rand() % 300 > 0xDC` to set `m_eventType = 9`, call
`ProcessPattern(1, nations[pickedIndex], patterns[pickedIndex])` and return 1.
The reference does not write `*nation` and does not use `first_nation`; the
extra out-param store in our source was removed.

Source-shape fixes: the original data is five contiguous pattern layers,
`int m_patterns[5][20][15]` (the old `m_layer[300]` was the fifth layer), so
the struct now exposes that array directly and `UpdateIslandsLayer` /
`MapSailAndEvent` index it as `m_patterns[4][c][r]` / `m_patterns[layer][x][z]`.
`GetWar` indexes `m_patterns[layerIndex][x][y]` directly (no `layerIndex < 4`
ternary), leaves `localPattern` uninitialized, computes `rand() % 300` inline,
and relies on the `/Od` frame's name-hash bucket ordering: `patterns` (0),
`localPattern` (3), `layerCount` (14) in function scope with `layerCount = 0`
assigned inside the `try`; `layerIndex` (1), `matchCount` (9), `layers` (11),
`nations` (13) in the `try` scope; `otherNation` (6), `existNation` (9) in the
condition block; `pickedIndex` (13) in the inner block. This reproduces the
exact `-0x68..-0x10` frame and an empty diff. Naming recheck: the canonical
symbol `?GetWar@CMainMap@@QAEHJJJJJPAJ@Z` and trace string
`"BOOL CMainMap::GetWar(long exist_layer, long x, long y, long first_nation, long near_island, long *nation)"`
confirm the signature; `first_nation` and `nation` are intentionally unused in
the body, and local names are not present in reference strings, so the semantic
names are kept. The row is now 100.00% with an empty diff and left the queue.
Measured after a full rebuild: `.text 0x1909a bytes on both sides`; reccmp
`--nolib` Accuracy **88.83%**, Progress **88.83%**, Implemented
**100.00% (199 / 199)**; `datacmp` 731 variables, 0 issues; analysis parity
clean.

## MapCreateTextBox functional identity and matching closure (2026-12-24)

REA IDA at `0x1000B700` (`0x1000B700..0x1000B930`, 563 bytes) confirms the
complete body: initialise only the first parsed value to -1, read the layout
string through `g_path->GetKey(app, key)` inline inside the `sscanf` call, scale
the eight `%d` fields with `g_uiScaleX`/`g_uiScaleY` (x fields subtract the
`g_editBoxScrollWidth` 22.0 constant) into `MAP_EDITBOX_LAYOUT` at `+0x04..+0x18`,
`+0x4C`, build the edit box RECT from x3/y3/height, call
`MAP_2D::CreateEditBox`, fetch/offset the scroll-up and scroll-down sprite
rects and call `AttachEditBoxButtons`, optionally fetch three unused sprite
rects when the first value is -1, and draw the fill rect when it is >= 0.
Source-shape fixes: the eight parsed integers are eight separate `int` locals
(`type`, `x1`, `y1`, `x2`, `y2`, `x3`, `y3`, `height`), not `int values[8]`;
under `/Og` pack_frame_locals the 32-byte array was a single large slot
allocated at the top of the frame, whereas eight 4-byte locals sort after the
six 16-byte RECT slots and land in the reference bottom `-0x80..-0x64` block,
reproducing the exact `-0x80..-0x10` frame layout. The source calls
`sscanf` with `g_path->GetKey(app, key)` directly, uses `g_editBoxScrollWidth` instead of
the literal `22.0f`, and uses `layout->x3`/`layout->y3`/`layout->height` for the
box RECT. `MAP_EDITBOX_LAYOUT::height` was moved from `+0x50` to the reference
`+0x4C` (`unk_1C[12]`, height, `unk_50` keeps the struct size and the
`CMainMap::Init` allocation shape unchanged). Added `GLOBAL` markers for
`g_unk_100555A0` (`0x100555A0`), `g_unk_100555A4` (`0x100555A4`) and
`g_unk_100555A8` (`0x100555A8`), resolving the remaining `<OFFSET>` operands.
The row is now 100.00% with an empty diff and left the queue. Naming recheck:
the canonical decorated symbol
`?MapCreateTextBox@@YIPAVCScrollBar@@PBD0HPAVMAP_2D@@HPAXP6IX2K@ZK@Z` confirms
`CScrollBar *__fastcall MapCreateTextBox(const char *, const char *, int, MAP_2D *, int, void *, UI_NOTIFY, dword)`;
no reference string mentions the method or its parameter/local names, so the
semantic names are kept. Measured after a full rebuild: `.text 0x1915a bytes on
both sides`; reccmp `--nolib` Accuracy **87.72%**, Progress **85.96%**,
Implemented **97.99% (195 / 199)**; `datacmp` 731 variables, 0 issues; `verexp`
empty; annotations lint clean.

## CMainMap::ProcessMessage(DWORD,DWORD,DWORD) functional identity and matching closure (2026-12-24)

REA IDA at `0x10007CC0` (`0x10007cc0..0x10007ff0`, 816 bytes: body, both
catch funclets and EH tables) confirms the complete body: capture the cursor
with `MapGetCursor(&point)`, dispatch `iMsg` through a `switch` with cases
`WM_LBUTTONUP` (0x202), `WM_LBUTTONDOWN` (0x201) and `WM_KEYDOWN` (0x100);
`WM_LBUTTONUP` clears `m_suppressIslandMessage`, and when `m_messageOpen == 0`
checks `GetTickCount() - g_lastClickTick < 300` for `m_pendingSectorStart`,
updates `g_lastClickTick`, clears the description edit, offsets `m_mapRect` by
the map position and on `PtInRect` updates the target coordinates, computes the
cell from the two grid scales, scans `m_visibleIslands` for a matching active
island (`Sail2Island` on hit), redraws islands on miss and calls `GoGoGo` when
no island open is pending. `WM_KEYDOWN` is a nested switch on `wParam`:
`VK_RETURN`/`VK_SPACE` press buttons 4, 5, 11 and 8 when a message is open;
`VK_ESCAPE` either calls `PressExit` (no message) or closes a type-7 anchor
and presses buttons 6, 12 and 7. Finally it calls
`m_map2d->ProcessEvent(&point, iMsg, wParam, lParam)`. The source-shape fixes:
the dispatch is a `switch` in descending case order (VC6 emits the
`sub 0x100`/`sub 0x101`/`dec` chain) with the inner `wParam` switch sharing
the return/space body, `GetTickCount()` is called directly (no `now` local),
the cell expression is inline (no `row`/`col` locals), `m_islands[...]` is
indexed directly (no `islandIndex` local), button presses use direct
`static_cast<CControl *>(m_buttons[n].widget)` expressions (a named pointer
forces a frame home under EH), `return 1` sits inside the `try` block (no
state-clear store, with the reference `fwait`), and both catches log
unconditionally (the reference has no `g_log` null check). Locals are hoisted
to the try scope and named so the locals reproduce the exact
frame (`rect` at `-0x20`, `islandMissing` at `-0x24`, `i` at `-0x28`, `point` at `-0x30`, `cell` at `-0x34`, catch `e` at `-0x38`,
throw temp at `-0x3c`, frame `0x34`). Added `GLOBAL` markers for
`g_emptyDescription` (`0x10020758`) and `g_emptyMessage` (`0x1002075C`),
resolving the remaining `push <OFFSET5>` operand. The row is now 100.00% with
an empty diff and left the queue. Naming recheck: the canonical decorated
symbol `?ProcessMessage@CMainMap@@UAEHKKK@Z` confirms
`BOOL __thiscall CMainMap::ProcessMessage(DWORD, DWORD, DWORD)`, and the
reference trace string `g_logProcessMessage` reads
`"BOOL CMainMap::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)"`,
confirming the parameter names `iMsg`/`wParam`/`lParam`; no reference string
mentions the locals, so the semantic hash-aligned names are kept. Measured
after a full rebuild: `.text 0x1918a bytes on both sides`; reccmp `--nolib`
Accuracy **87.32%**, Progress **85.56%**, Implemented **97.99% (195 / 199)**;
`datacmp` 728 variables, 0 issues; annotations lint clean.

## MAP_PATH::ResolveTemplate functional identity and matching closure (2026-12-24)

REA IDA at `0x1000E4D0` (`0x1000E4D0..0x1000E650`, 384 bytes) confirms the
complete body: zero `destination`, find the first `#` token with
`MapFindToken`, loop over `strncat(destination, segment, marker - segment - 1)`,
split the key through the `#` delimiter into `keyName` (the inlined
`MapSplitToken` guards and remaining-count loop), read
`GetPrivateProfileStringA(g_interfaceIniSection, keyName, Default, returned,
0x400, m_interface)`, append `returned`, look up the next `#` end token, then
append the tail and `strcpy(source, destination)`. The 60.97% row manually
inlined key extraction with a different loop and no null guards; the reference
inlines `MapSplitToken` with its `if (!source || !out || !delim)` guards and
`remaining--` loop, and completes with inlined `strcpy` (`strlen + 1` copy), not
an explicit `memcpy` result local. A file-local `__inline SplitTemplateToken`
reproduces the reference inline expansion while keeping the out-of-line
`MapSplitToken` body at `0x10010D80` unchanged, and using `next` for the
helper return before assigning `segment` makes VC6 spill `this` into the
reference `0xc04` frame slot and allocate `ebx` to the inlined `strcat` length
(otherwise `this` stays in `ebx` at `0xc00`, capping the row at 82.31%). Added
the missing `GLOBAL` marker for `Default` (`0x10055A40`), resolving the
`push <OFFSET5>` operand. The row is now 100.00% with an empty diff and left
the queue. Naming recheck: the canonical decorated symbol
`?ResolveTemplate@MAP_PATH@@QAEXPAD@Z` confirms
`void __thiscall MAP_PATH::ResolveTemplate(char *)`; no reference string
mentions the method or renames its semantic locals, so they are kept. Measured
after a full rebuild: `.text 0x191ba bytes on both sides`; reccmp `--nolib`
Accuracy **87.11%**, Progress **85.36%**, Implemented **97.99% (195 / 199)**;
`datacmp` 726 variables, 0 issues; `verexp` empty; annotations lint clean.

## MapCreateText functional identity and matching closure (2026-12-24)

REA IDA at `0x1000ABB0` (`0x1000ABB0..0x1000AF27`, 887 bytes) confirms the
complete body: fetch the layout through `g_path->GetKey`, leave with 0 when it
is empty, parse the font/type/shadow/dx/dy/rgb/rgb1 tokens (`fontSize` scaled by
`g_uiScaleX` with `g_zeroFloat`/`g_fontScaleBias`, dx/dy scaled by the inline
`g_uiScaleX`/`g_uiScaleY` or `g_oneFloat` ternary), reset and populate `rect`
through `MapLayoutPositions`/`OffsetRect`, fill the optional type-icon extent
and shadow blit, then create the panel with `MAP_2D::CreateTextPanel` and store
the `shadowColor` local into the panel's `shadowColor` (`+0x30`) and `color` into its
`color` field (`+0x2C`).
Source-shape fixes: the initial value stores belong only to `scaleFlag`, `type`,
`shadow`, `color` and `shadowColor` (the other locals are uninitialized), the scale
expressions use the module globals rather than literals and the font-size add
uses the `denom` form so x87 emits `fld g_uiScaleX; fadd g_fontScaleBias`, and
`red`/`green`/`blue` are block-local in each rgb `if` body, which makes the
VC6 `/Od` frame slots match the reference exactly (block-1 `red`/`green`/`blue`
at `S+0x10/0x08/0x04`, block-2 `red`/`green`/`blue` at
`S+0x2C/0x08/0x10`, with `color` at `S+0x04`, `rect` at `S+0x18`, `imageRect` at
`S+0x40`, `token` at `S+0x50`, `fontName` at `S+0x150`). The row is now 100.00%
with an empty diff and left the queue. Naming recheck: the canonical decorated
symbol `?MapCreateText@@YIPAVCEdit@@PBD0HHP6IXPAXK@ZKPAVMAP_2D@@@Z` confirms
`CEdit *__fastcall MapCreateText(const char *, const char *, int, int, UI_NOTIFY, dword, MAP_2D *)`;
no reference DLL string mentions this function or renames its parameters/locals,
so the semantic parameter/local names are kept. Measured after a full rebuild:
`.text 0x191aa bytes on both sides`; reccmp `--nolib` Accuracy **86.91%**,
Progress **85.17%**, Implemented **97.99% (195 / 199)**; `datacmp` 725
variables, 0 issues; `verexp` empty.

## MAP::Execute functional identity and matching closure (2026-12-24)

REA IDA at `0x1000A290` (`0x1000A290..0x1000A397`, 263 bytes) confirms the
complete body: lazily recover `g_player` from `m_owner` (`+0x50`), return 0 when
it is still null, otherwise copy `g_playerMonth` from `g_player->m_time` at
`+0xF4` (`m_time + 0x44`); when `g_mapActive` is set, require either a negative
`g_prevMapIndex` or the previous map's `m_active` (`+0x14`), remove that old map
when `g_prevMapIndex >= 0`, add `g_maps[g_activeMapIndex]` to the UI manager,
save the previous index, clear `g_mapActive`, and open a pending island through
`g_mainMapA->OpenIsland(g_islandNameBuf, 0)`; finally capture the cursor, blit
the background, dispatch the mouse move, and update the frame/FPS accumulators
before returning 1. Source-shape fixes: the early null-owner return is `0` (the
reference returns the still-zero `eax`, not a merged `return 1` epilogue); the
map activation guard is the combined condition
`g_prevMapIndex < 0 || g_maps[g_prevMapIndex]->m_active` so both rejection
branches share the reference skip target at `0x1000A32B`; the frame counters
are updated directly as globals (`g_frameTimeAccum += ...; g_frameCount++;`)
so VC6 emits the reference `add`/`inc` and store schedule instead of `lea`
temporaries. Added the missing catalogue globals `g_playerMonth` (`0x100555F0`),
`g_islandNameBuf` (`0x1005560C`), `g_lastDelta` (`0x100559FC`), `g_fps`
(`0x10055A10`), `g_frameTimeAccum` (`0x10055A14`) and `g_frameCount`
(`0x10055A18`), resolving all `<OFFSET>` operands in the row. The row is now
100.00% with an empty diff and left the queue. Naming recheck: the canonical
decorated symbol `?Execute@MAP@@UAEKK@Z` confirms
`dword __thiscall MAP::Execute(dword)`; the reference strings name only
`CMainMap::Execute(DWORD DeltaTime)` and `_ValidateExecute`, not this method,
and no reference string renames its parameter, so `delta` and the existing
semantic global names are kept. Measured after a full rebuild: `.text 0x191aa
bytes on both sides`; reccmp `--nolib` Accuracy **86.72%**, Progress **84.98%**,
Implemented **97.99% (195 / 199)**; `datacmp` 725 variables, 0 issues;
annotations lint clean.

## MAP::Init functional identity and matching closure (2026-12-24)

REA IDA at `0x10009BC0` (`0x10009bc0..0x1000a13d`, body plus both catch
handlers) confirms the complete body: fetch `g_log`, start the try block by
storing `g_api`, create `g_api2d` from service layer 1 and `g_soundApi` from
layer 3, fetch `g_dispatch` with `GetCoreInterface(-1)`, call
`MapRegisterApi2D`, mark `m_flags`, register the watcher, reset
`g_screenSurface` and `g_cursorTex[0]` to -1, query `Screen[2]`, zero
`g_screenRect` then set its right/bottom from `Screen` and copy it to
`g_screenRect2`, create the screen surface, compute the scale pair, set the
surface/scale/current surface, read `g_gameInfo`, check `RESOURCE\INI\map.ini`,
allocate and load `g_path`, load the cursor image and sprite rect, call
`WorldData::LoadAll`, allocate `g_font` and set `m_scale = g_uiScaleY`,
allocate `g_mainMapA`, publish `g_maps[0]`, reset the map indices/state, load
the shadow/highlight textures, read scroll up/down keys and three variants
each, loop three scroll-thumb keys, clear `g_unk_10055888` (0x55 dwords), loop
27 face textures and the nation colour keys, clear the cursor offsets/index and
return 1; failures return 0 from inside the try block, and both catch handlers
log `g_logMapInit` unconditionally (the int handler also logs the code) and
rethrow. The previous 61.76% row used a local `mapApi`/`path`/`cursorName`/`key`
and separate loop counters, placed the null check and `return 0` outside the
try, initialized the wrong global (`g_savedCursorMode` instead of
`g_cursorTex[0]`), and omitted data markers for the referenced globals. The
source now uses the reference local frame names/order `Screen[2]`, `i`,
`Buffer[256]` (hash buckets 11, 9, 1 place `Buffer` at -0x110, `i` at -0x114
and `Screen` at -0x11c; one `i` is reused by all three loops), calls the
GetKey/MapLoadImage pairs nested, keeps the `return 0` inside the try, and
treats both handlers as unconditional. The annotation catalogue now marks
`g_log`, `g_screenRect2`, `g_facesTex`, `g_scrollTexUp`, `g_scrollUpTex`,
`g_scrollDownTex`, `g_maps`, `g_cursorBaseRect`, `g_unk_10055888`,
`g_path`, `g_mapActive`, `g_emptyPath`/`g_emptyPath2`,
`g_prevMapIndex`, `g_shadowTexture` and `g_highlightTexture`, names the
initialized active-index data as `g_activeMapIndex`/`g_unk_1edac` (-1,-1)
instead of the folded placeholder, and zeroes the BSS-style initial values
(`g_prevMapIndex`, `g_mapActive`) to match the reference image. The row is now
100.00% with an empty diff and left the queue. Naming recheck: the canonical
decorated symbol `?Init@MAP@@UAEKPAX@Z` confirms
`dword __thiscall MAP::Init(void *)`, and the reference trace string
`g_logMapInit` reads `"MAP::Init(void * __API)"`, confirming the parameter name
`__API`; no reference string renames the semantic locals, so `Screen`/`i`/
`Buffer` are kept. Measured after a full rebuild: `.text 0x191aa bytes on both
sides`; reccmp `--nolib` Accuracy **86.82%**, Progress **86.82%**, Implemented
**100.00% (199 / 199)**; `datacmp` 719 variables, 0 issues; `verexp` empty;
vtables 9/9, **100% match**; annotations lint clean; `MAP::Init` 100.00%.

## CMainMap::SaveAllFiles functional identity and matching closure (2026-12-24)

REA IDA at `0x10001700` (`0x10001700..0x10001b5b`, 1115 bytes: body plus both
catch handlers) confirms the complete body: open the map data file, lock the
open-map sprite and copy its alpha bytes into `m_cells`, write the cell block,
quantise the grid from the cell stride, then write the island list, ship point,
map shift, first-start and crew-angry keys before re-saving each sprite entry
with the preserved token tail and calling `_flushall`; both catch blocks log
`g_logSaveAllFiles` unconditionally (no `g_log` null guard) and rethrow. The
guarded catch handlers added two `test ecx, ecx; je` checks absent from the
reference; removing the `if (g_log)` guards makes the row 100.00% with an empty
diff. Naming recheck: the canonical decorated symbol
`?SaveAllFiles@CMainMap@@QAEXXZ` confirms `void __thiscall CMainMap::SaveAllFiles(void)`,
and the reference trace string `g_logSaveAllFiles` reads
`"void CMainMap::SaveAllFiles()"`; no reference string renames the semantic
locals, so they are kept. Measured after a full analysis rebuild: `.text
0x1924a bytes on both sides`; reccmp `--nolib` Accuracy **99.28%**, Progress
**97.79%**, Implemented **98.49% (196 / 199)**; `datacmp` 749 variables,
0 issues.

## MAP_UI_MANAGER::MAP_UI_MANAGER functional identity and matching closure (2026-12-23)

REA IDA at `0x100114A0` (`0x100114A0..0x100114B4`, 20 bytes) confirms the
complete constructor: initialise `count` (`+0x44`) to 0, `active` (`+0x48`) and
`pressed` (`+0x4C`) to -1, and `m_redrawAll` (`+0x40`) to 0, returning `this`.
The 62.50% row assigned `m_redrawAll` first, so VC6 emitted the stores in source
order with the zero constant already in ECX (`xor ecx,ecx` followed by the
`+0x40`/`+0x44` stores, then `or ecx,-1` and the `+0x48`/`+0x4C` stores).
Matching the reference assignment order (`count`, `active`, `pressed`,
`m_redrawAll`) makes C2 allocate zero to EDX and -1 to ECX and emit the exact
reference stream: `xor edx,edx; or ecx,-1; mov [eax+0x44],edx; mov
[eax+0x48],ecx; mov [eax+0x4C],ecx; mov [eax+0x40],edx; ret`. The row is now
100.00% with an empty diff and left the queue. Naming recheck: the canonical
decorated symbol `??0MAP_UI_MANAGER@@QAE@XZ` confirms
`__thiscall MAP_UI_MANAGER::MAP_UI_MANAGER(void)`; no reference string mentions
the constructor or renames its fields, so the semantic `count`/`active`/
`pressed`/`m_redrawAll` names are kept. Measured after a full rebuild:
`build_debug_vc6.py` `.text` parity `0x1921a bytes on both sides`; reccmp
`--nolib` Accuracy **86.02%**, Progress **85.15%**, Implemented **197 / 199**;
`datacmp` 702 variables, 0 issues.

## CMainMap::GetNationFromLayer functional identity and matching closure (2026-12-23)

REA IDA at `0x10004D40` (`0x10004D40..0x10004E59`, 281 bytes: body plus both
catch blocks) confirms the complete body: read the layer pattern from
`m_patterns[layer][x][z]` (the `m_layer[300]` table follows the
`int m_patterns[4][20][15]` array contiguously, so `layer == 4` naturally
lands on `m_layer[x * 15 + z]`), return -1 when it is zero, store it to
`*pattern` when non-null, set `nation = layer`, and for `layer == 4` derive
`nation = (near_island >= 0) ? m_islands[near_island].nation : -1` and when
`nation == 1` with a non-null pattern whose value is `<= 0x14` replace it with
`rand() % m_patternCount2 + 0x15`; both catch blocks log
`g_logGetNationFromLayer` and rethrow. The 63.86% row used a ternary
`(layer < 4) ? m_patterns[...] : m_layer[...]` (an extra branch, second array
path and `0x18` frame) plus a named `layerPattern` local; the reference indexes
`m_patterns[layer][x][z]` directly. Writing the positive guard
`if (m_patterns[layer][x][z] != 0) { ... return nation; } return -1;` lets
C1XX CSE the second array read into `eax`, keeps the single `return -1` block
out of line after the normal epilogue, and restores the `0x14` frame. Changing
`*pattern < 0x15` to `*pattern <= 0x14` emits the reference
`cmp [ebx], 0x14; jg`, and spelling the near-island selection as the ternary
restores the `jl`/`jmp` arms merging through `eax` into `mov edi, eax` plus the
`[ebp - 0x14]` spill. The row is now 100.00% with an empty diff and left the
queue. Naming recheck: the canonical decorated symbol
`?GetNationFromLayer@CMainMap@@QAEJJJJJPAJ@Z` confirms
`long __thiscall CMainMap::GetNationFromLayer(long layer, long x, long z, long near_island, long *pattern)`,
and the reference trace string `g_logGetNationFromLayer` reads the same
signature with those parameter names; the remaining local `nation` keeps its
semantic name. Measured after a full rebuild: `.text 0x1921a bytes on both
sides`; reccmp `--nolib` Accuracy **85.75%**, Progress **84.46%**, Implemented
**98.49% (196 / 199)**; `datacmp` 702 variables, 0 issues; `verexp` empty;
annotations lint clean.

## CMainMap::Start functional identity and matching closure (2026-12-23)

REA IDA at `0x10003E40` (`0x10003E40..0x10004264`, body plus catch funcs)
confirms the complete body: fill the 58-dword `m_eventType`..`m_savedState`
block with -1, set message delay/pending defaults, call `Init()` once when
`m_created == 0`, copy the six player date parts into `m_playerState`, open the
three initial islands on first start, seed `rand`, blit the map background,
dispatch the `0x205` script message, seed event/nation state, derive the
current cell and nearest island, clear sector/anchor/UI state, build the
hull/rig repair lines from planks, sailcloth, skill and the repair texts, set
the description edit and saved cursor mode, center the map shift and request
redraw; both catch blocks log `g_logStart` and rethrow. Source-shape fixes:
the 0x3A-dword clear is `memset(&m_eventType, -1, ...)` so VC6 emits the
reference `rep stosd`; the date-part copy is bitwise `memcpy` (`rep movsd`)
instead of a float-converting loop; `Send_Message` takes the nine reference
arguments with `strlen(g_mapScriptNameUnused) + 1` for the length-prefixed
string; `m_lastEventNation = -1`; one `currentCell` computes the reference
row/col pair; `fabsf` inlines the reference `fild`/`fst` temp/`fabs` sequence;
the repair branch uses the duplicate `g_repairLineFormatUnused` literal and
direct ternaries for the two repair texts, with the comparison written as
`>=` to reproduce the reference `lea; je; lea` arm order. Locals follow the
C1XX hash buckets so the reference frame/slot layout matches: `Buffer`
(bucket 1) at `-0x810`, `extra` (4) at `-0x910`, `currentCell` (3) at
`-0x914`, `sailCloth` (6) at `-0x918`, `islandIdx` (8) at `-0x91c`,
`threshold` (12) at `-0x920`, `planks` (14) at `-0x924`, catch `e` at
`-0x928`. Widening the two grid-scale products to `double` (the float
operands load directly as x87 extended values with identical instructions)
restores the reference member-first `fld`/`fmul` operand order. Added
`GLOBAL` markers `g_sectorActive` (`0x10020730`) and `g_timeRate`
(`0x10020734`) to resolve the original operands. The row is now 100.00% with
an empty diff and left the queue. Naming recheck: the canonical decorated
symbol `?Start@CMainMap@@UAEXXZ` confirms
`void __thiscall CMainMap::Start(void)`, and the reference trace string
`g_logStart` reads `"void CMainMap::Start()"`; no parameter names exist and
the locals keep semantic names. Measured after a full clean rebuild:
`.text 0x1924a bytes on both sides`; reccmp `--nolib` Accuracy **85.64%**,
Progress **84.78%**, Implemented **197 / 199**; `datacmp` 702 variables,
0 issues.

## MapClipRects functional identity and matching closure (2026-12-23)

REA IDA at `0x10010F30` (`0x10010F30..0x100110AB`, 382 bytes) and the Ghidra
pseudocode confirm the complete body: cache the four `bounds` edges and the two
destination origin coordinates, derive the destination width/height, compute
`scaleX`/`scaleY` from the source extent (reciprocals when non-zero), then clip
the four sides in left/top/right/bottom order, updating `dst` and the matching
source coordinate with the floating-point offset. The previous 65.35% row cached
`src->left/top/right/bottom` in locals, which made the register allocator keep
different live ranges and assign the 11 frame slots/instructions in a different
order. Reading the source edges directly in the scale/update expressions matches
the reference prologue schedule, register choice and exact stack-slot layout;
the row is now 100.00% with an empty diff and left the queue. `.text` parity is
`0x1925a` on both sides. Naming recheck: the canonical decorated symbol
`?MapClipRects@@YIXPAUtagRECT@@00@Z` confirms
`void __fastcall MapClipRects(RECT *, RECT *, RECT *)`; no reference DLL string
names this function or its locals, so the semantic parameter/local names are
kept. Measured after a full rebuild: reccmp `--nolib` Accuracy **85.45%**,
Progress **84.59%**, Implemented **197 / 199**.

## MapDrawText functional identity and matching closure (2026-12-23)

REA IDA at `0x10010020` (`0x10010020..0x10010420`, 1024 bytes) and the Ghidra
pseudocode confirm the complete body: format the varargs text, resolve the font
id and measure the text, create the text sprite and the doubled scaled sprite,
apply the four alignment offsets, blend the text into the scaled surface with
`DrawTextA`, then blit and release both sprites. Source-shape fixes mirror the
verified sibling `MenuDrawText`: drop the `result` local so the `GetFont` result
stays in `edi` and failure paths keep the reference leftover `eax`; copy
`scaledRect = textRect` before `placedRect = textRect` and scale the copied rect
in place (`right -= left`, `left = 0`, `bottom -= top`, `top = 0`,
`right += right`, `bottom += bottom`, which restores the `/Od` frame-slot order
and the `sub`/`add reg,reg` sequence); use `g_half` for the center scalings; and
branch on `(flags & bit) != 0` while keeping the `align*` mask stores, which
restores the reference `mov eax,[flags]` reloads. The row is now 100.00% with an
empty diff and left the queue; `.text` parity is `0x1926a` on both sides. Naming
recheck: the canonical decorated symbol `?MapDrawText@@YAJPAVMAP_FONT@@PADHHHHHHKPBDZZ`
confirms `long __cdecl MapDrawText(MAP_FONT *, char *, int, int, int, int, int, int, COLORREF, const char *, ...)`;
no reference DLL string names this function or its locals, so the semantic local
names are kept. Measured after a full rebuild: reccmp `--nolib` Accuracy
**85.28%**, Progress **84.42%**.

## CButton::ProcessMessage functional identity and matching closure (2026-12-23)

REA IDA at `0x1000D5F0` (`0x1000D5F0..0x1000D830`, body plus jump table
`0x1000D830..0x1000D843` and case map `0x1000D844`) confirms the complete body:
when `m_enabled` is non-zero, switch on the message `0x113`/`0x200`/`0x201`/
`0x202` (275/512/513/514). The reference emits the case blocks in descending
source order (`514`, `513`, `512`, `275`), so reordering the `switch` cases to
that order restores the block and jump-table layout. Case 275 computes
`steps = m_dragOffset / m_stepSize`, stores `m_dragStep = steps`, and on a
positive quotient sets `m_dragOffset = offset - steps * stepSize` (the old
`offset % stepSize` form emitted a second `idiv`); the reload of
`m_dragOffset` into `ecx` comes from reading it again after the branch. Case
512 normalises the `PtInRect` result through `(inside != 0)` in each
`m_dragging` branch and clears `hover` only for `hover == 1 && (m_flags & 2) == 0`,
which produces the reference `xor reg, reg; test eax, eax; setnz reg8`
normalisation and the `test byte [esi+28h], 2; jnz` guard instead of the old
`shr`/`and` boolean materialisation. The `g_sound` global operand at
`0x10055A38` was missing from the catalogue and is now marked as a `GLOBAL`,
resolving the final `<OFFSET4>` diff. The row is now 100.00% with an empty diff
and left the queue. Naming recheck: the canonical decorated symbol
`?ProcessMessage@CButton@@UAEKPAHKKK@Z` confirms
`dword __thiscall CButton::ProcessMessage(int *, dword, dword, dword)`; no
reference DLL string mentions this method or its parameter names, so the
semantic `point`/`msg`/`wParam`/`lParam` names are kept. Measured after a full
rebuild: `.text 0x1926a bytes on both sides`; reccmp `--nolib` Accuracy
**85.10%**, Progress **84.25%**, Implemented **197 / 199**; `datacmp` 700
variables, 0 issues; `verexp` empty; annotations lint clean.

## CMainMap::OpenIsland(long, long) functional identity and matching closure (2026-12-23)

REA IDA at `0x100065C0` (`0x100065C0..0x1000675C`, body plus catch handlers and
SEH funclets) confirms the complete body: append `i` to `m_visibleIslands`,
increment `m_visibleIslandCount`, call `m_scroll->SetScrollRange(0, 0,
m_visibleIslandCount)`, mark `m_islands[i].active = 1`, derive the cell row and
column (`row = cell / 20`, `col = cell - row * 20`), compute the cell centre
(`col * 60 + 30`, `row * 60 + 30`), fetch the island mask sprite rect, offset it
by half its width/height, call `ShowIslandCell(x, y, 1, m_islandMaskImage)`, blit
both map images scaled with `MapBlitScaled`, and call `DrawIslands()`; both catch
blocks log `g_logOpenIslandByIndex` and rethrow. The previous 66.37% row used
separate `(int)cell / 20` and `(int)cell % 20` expressions (real `idiv` plus
split locals) and `cx`/`cy` temporaries (frame `0x38` vs reference `0x30`, extra
spills). The shared quotient/remainder pair plus the direct `OffsetRect`
expressions restore the reference instruction stream. VC6's `/Od` frame-slot
order follows the name hash buckets (`frameorder`/`c1-od-locals-in-name-hash-order`
in `MSVC6-tooling`): the reference slot order (`rc`, `tx`, `col`, `row`, `ty`) is
reproduced by the semantic local names `rc` (bucket 2; V3 `rect` bucket 1 keeps
the same slot order), `islandX`, `cellCol`, `cellRow`, `islandY`. The row is now 100.00% with an empty diff and
left the queue. Naming recheck: the canonical decorated symbol
`?OpenIsland@CMainMap@@QAEXJJ@Z` confirms
`void __thiscall CMainMap::OpenIsland(long, long)`, and the reference trace
string `g_logOpenIslandByIndex` reads
`"void CMainMap::OpenIsland(long i, long cell)"`, so the parameter names
`i`/`cell` are kept. Measured after a full rebuild: `.text 0x1924a bytes on both
sides`; reccmp `--nolib` Accuracy **84.92%**, Progress **84.06%**, Implemented
**197 / 199**; `datacmp` 699 variables, 0 issues; `verexp` empty.

## CButton::Setup functional identity and matching closure (2026-12-23)

REA IDA at `0x1000D4D0` (`0x1000D4D0..0x1000D51A`, 77 bytes) confirms the
complete body: store `id` at `m_id` (`+0x1C`), copy the four-dword `RECT` into
`m_rect` (`+0x0C`), store the remaining four arguments into `m_flags`
(`+0x28`), `m_state` (`+0x20`), `m_userData` (`+0x44`) and `m_callback`
(`+0x180`), then return 1. The 66.67% row emitted the four tail stores as
`m_state`, `m_flags`, `m_callback`, `m_userData` (source order was
`m_flags`, `m_state`, `m_userData`, `m_callback`). VC6's register/scheduler
pass reorders these independent member stores; compiling the 24 assignment
permutations with the target flags showed that source order `m_state`,
`m_flags`, `m_callback`, `m_userData` emits the reference sequence
(`flags`, `state`, `user`, `callback`) with identical loads, register choices
and interleaving. The row is now 100.00% with an empty diff and left the queue.
Naming recheck: the canonical decorated symbol
`?Setup@CButton@@QAEHKPAUtagRECT@@KKKK@Z` confirms
`int __thiscall CButton::Setup(dword, RECT *, dword, dword, dword, dword)`;
no reference string mentions `CButton::Setup` or names its parameters, so the
semantic `id`/`rect`/`state`/`flags`/`callback`/`user` names are kept. Measured
after a full rebuild: `.text 0x1925a bytes on both sides`; reccmp `--nolib`
Accuracy **84.75%**, Progress **83.90%**, Implemented **197 / 199**; `datacmp`
699 variables, 0 issues; `verexp` empty; annotations lint clean.

## CMainMap::Sail2Island functional identity and matching closure (2026-12-23)

REA IDA at `0x100098B0` (`0x100098B0..0x100099EB`, body plus catch handlers and
SEH funclets) confirms the complete body: map `island` through
`m_visibleIslands`, return 0 when it equals `m_currentIsland`; otherwise load
`m_islands[islandIndex].mapCell`, compute the cell coordinates as
`row = cell / 20` and `col = cell - row * 20`, set
`m_targetX = col * 60 + 30` and `m_targetY = row * 60 + 30` as floats, call
`GoGoGo()` when `g_pendingIslandOpen == 0`, store `m_currentIsland`,
`DrawIslands()` and return 1; both catch blocks log `g_logSail2Island` and
rethrow. The 67.11% row used a `cell` local with `cell % 20` before `cell / 20`:
VC6 emitted a real `idiv` for `%`, a separate magic-multiply for `/`, spilled
the extra `cell` local (`0x28` frame vs the reference `0x24`) and laid the
early `return 0` inline. Replacing the two expressions with the shared
quotient/remainder pair (`row = cell / 20`, `col = cell - row * 20`) removes the
`idiv` and the extra spill, and structuring the condition as
`if (islandIndex != m_currentIsland) { ... return 1; } return 0;` puts the body
in the fallthrough path with the zero return out of line, reproducing the
reference instruction stream. The row is now 100.00% with an empty diff and left
the queue. Naming recheck: the canonical decorated symbol
`?Sail2Island@CMainMap@@QAEHJ@Z` confirms
`BOOL __thiscall CMainMap::Sail2Island(long)`, and the reference trace string
`g_logSail2Island` reads `"BOOL CMainMap::Sail2Island(long island)"`, so the
parameter name `island` is kept; no reference string names the local cell
coordinates, so the semantic `row`/`col` names are kept. Measured after a full
rebuild: `.text 0x1925a bytes on both sides`; reccmp `--nolib` Accuracy
**84.58%**, Progress **83.73%**, Implemented **197 / 199**; `datacmp` 699
variables, 0 issues; `verexp` empty; annotations lint clean.

## MAP_PLAYER::GetSkill functional identity and matching closure (2026-12-23)

REA IDA at `0x1000BB20` (`0x1000BB20..0x1000BB7E`, 95 bytes) confirms the
complete body: return `m_level` for index 9, return 1 for an out-of-range
index, start from `m_stats[index]`, add `sub->unk_83C[index]` for each non-null
`m_officerStats[i]` over six slots, subtract `m_level`, clamp a negative result
to 0 and return it. The 68.57% row used `if (skillValue < 0) return 0; return
skillValue;`, which VC6 canonicalised to the branchless `sets al; dec eax; and`
max idiom and allocated the accumulator in `edx`; writing `if (skillValue < 0)
skillValue = 0; return skillValue;` produces the reference `sub eax, edx; jns`
sequence with the accumulator in `eax` and an empty diff. The row is now
100.00% and left the queue. Naming recheck: the canonical decorated symbol
`?GetSkill@MAP_PLAYER@@QAEHH@Z` confirms `int __thiscall MAP_PLAYER::GetSkill(int)`;
no reference DLL string mentions `GetSkill` or its parameter, so the semantic
`index` name is kept. Measured after a full rebuild: `.text 0x1925a bytes on
both sides`; reccmp `--nolib` Accuracy **84.41%**, Progress **83.56%**,
Implemented **197 / 199**; `datacmp` 699 variables, 0 issues.

## MAP_FONT::MAP_FONT functional identity and matching closure (2026-12-23)

REA IDA/Ghidra at `0x1000FC50` (`0x1000FC50..0x1000FD36`, 230 bytes) confirms
the complete constructor: initialise the local `RECT` to `{0, 0, 5, 5}`, store
`m_api`, obtain `m_api2d` via `GetService(GetLayerId(), 1)`, and when both are
non-null construct a `0x700`-byte `MAP_PATH` from `g_fontsIniFilename`,
`g_iniResourceDir` and `g_fontLang`, clear `m_tail.fontCount`, set
`m_scale = 1.0f`, create the sprite from the `RECT`, fetch its DC, call
`SetMapMode(..., MM_TEXT)`, store `0x74`/`0x45`/`0x16` at `+0x18`/`+0x1C`/
`+0x20` and clear `m_hasAvg`; otherwise call
`OutputDebugStringA(g_fontInitErrorMessage)`. The previous row used
`api->GetService(api->GetLayerId(), 1)`, which kept the raw parameter live in a
fourth callee-saved register (`ebp` zero, `edi` API, `ebx` vtable) and added a
frame push and extra moves. Calling through `m_api->...` reloads the stored
member, matches the reference reload before `GetService`, uses the reference's
three callee-saved registers and reproduces the instruction stream. The only
residual diff was the unresolved original operand `<OFFSET2>`; the catalogue
was missing the reference `g_fontLang` global, so adding
`GLOBAL: MAP 0x10055A90` resolves it. The row is now 100.00% with an empty diff
and left the queue. Naming recheck: the canonical decorated symbol
`??0MAP_FONT@@QAE@PAVVAPI@@PAVAPI2D@@@Z` confirms
`MAP_FONT::MAP_FONT(VAPI *, API2D *)`; the reference string
`g_fontInitErrorMessage` reads `"ERROR: Newfont - API || API2D == NULL\n"`, so
the semantic `api`/`m_api`/`m_api2d` names are kept. Measured after a full
rebuild: reccmp `--nolib` Accuracy **84.25%**, Progress **83.40%**, Implemented
**197 / 199**; `datacmp` 699 variables, 0 issues.

## CMainMap::~CMainMap functional identity and matching closure (2026-12-23)

REA IDA/Ghidra at `0x10001B60` (`0x10001B60..0x10001C22`, body plus catch
handlers) confirms the complete body: store the `CMainMap` vtable, call
`SaveAllFiles()`, delete the non-null `m_map2d` (`+0x167B80`) through
`MAP_2D::~MAP_2D` and `operator delete`, then run the implicit `IDF::~IDF`
member destructor at `+0x68`; both catch blocks log `g_logCMainMapDtor` and
rethrow. The 69.33% row used an explicit `m_map2d->~MAP_2D(); operator
delete(m_map2d); m_map2d = 0;` sequence, which compiled with `this` in ESI, a
`0x14` frame, a reload of `m_map2d` before delete, and an extra zero store.
Writing the natural `delete m_map2d;` reproduces the reference instruction
stream exactly: the compiler's delete-EH temporaries create the two pointer
spills `[ebp-0x1c]`/`[ebp-0x18]` and the `0x18` frame, keep `this` in EDI, and
reuse the saved pointer for the delete call without clearing the member. The
row is now 100.00% with an empty diff and left the queue. Naming recheck: the
canonical symbol `??1CMainMap@@QAE@XZ` confirms
`void __thiscall CMainMap::~CMainMap(void)` and the reference trace string
`g_logCMainMapDtor` reads `"CMainMap::~CMainMap()"`; no parameters exist.
Measured after a full rebuild: `.text 0x1926a bytes on both sides`; reccmp
`--nolib` Accuracy **84.01%**, Progress **82.75%**, Implemented **196 / 199**;
`datacmp` 698 variables, 0 issues; `verexp` empty; annotations lint clean.

## CMainMap::TryBunt functional identity and naming recheck (2026-12-23)

REA IDA at `0x10008C40` (`0x10008C40..0x10008D2F`, body plus catch handlers
and SEH funclets) confirms the complete body: clamp
`g_player->m_reputationScore` (`+0x3D8`) to `-0x23`; if the score is negative,
loop `i = 1..abs(score)-1`, call `rand()`, and when `rand() % 100 == 0x32` set
`m_pendingMessage = 0xC` and break; both catch blocks log
`g_logTryBunt` and rethrow. The previous 69.39% row declared locals
`rep = -g_player->m_reputationScore` and `roll = rand()`, which allocated an
extra frame (`0x1c` vs reference `0x14`), hoisted the abs calculation out of
the loop, spilled the `rand()` result, and kept `this` in EBX instead of EDI.
Using `abs(g_player->m_reputationScore)` directly in the loop condition and
`(rand() % 100) == 0x32` inline removes both locals and reproduces the
reference instruction stream (including the `esi` counter, its home store at
`[ebp-0x14]`, and the reference `cdq`/`xor`/`sub` abs sequence). The row is
now 100.00% with an empty diff and left the queue. Naming recheck: the
canonical decorated symbol `?TryBunt@CMainMap@@QAEXXZ` confirms
`void __thiscall CMainMap::TryBunt(void)`, and the reference trace string
`g_logTryBunt` reads `"void CMainMap::TryBunt()"`; no parameter names exist,
so the semantic local `i` is kept. Measured after a full rebuild: `.text
0x1927a bytes on both sides`; reccmp `--nolib` Accuracy **83.94%**, Progress
**83.09%**, Implemented **197 / 199**; `datacmp` 698 variables, 0 issues;
`verexp` empty; annotations lint clean.

## CControl::CControl functional identity and matching closure (2026-12-23)

REA IDA/Ghidra at `0x1000D300` (`0x1000D300..0x1000D34B`, 76 bytes) confirms the
complete constructor: zero `m_dragAccum`, `m_flags`, `m_state` and `m_userData`;
set `m_id`/`m_type` to -1 and `m_enabled`/`m_inputActive` to 1; write the
`CControl` vtable; set `m_stepSize = 80` and `m_color = 0xCEFFFF`; then clear the
128-byte `m_title` buffer with `rep stosd`. The reference instruction stream
uses `ecx` for the -1 constants and `eax` for the 0/1 constants, with the title
clear scheduled last. Reordering the source assignments to interleave the
`m_id`/`m_type` -1 stores with the surrounding zero/one stores and moving the
`memset(m_title, ...)` after `m_stepSize`/`m_color` reproduces that register
choice and schedule exactly. The row is now 100.00% with an empty diff and left
the queue. Naming recheck: the canonical decorated symbol
`??0CControl@@QAE@XZ` confirms `__thiscall CControl::CControl(void)`; no
reference DLL string mentions the constructor or its fields, so the existing
semantic field names are kept. Measured after a full rebuild: `.text 0x1926a
bytes on both sides`; reccmp `--nolib` Accuracy **83.54%**, Progress **82.28%**,
Implemented **196 / 199**; `datacmp` 698 variables, 0 issues.

## MAP_FONT::GetFont functional identity and naming recheck (2026-12-23)

REA IDA/Ghidra at `0x1000FDC0` (`0x1000FDC0..0x1001017`, 602 bytes) confirms the
complete body: return -1 for a null `faceName`, copy it into the temporary face
buffer, read the optional `%f,%d,%d,%s` font override from
`m_path->GetKey(info->name, faceName)` when `GetGameConfig()` returns a config,
compute `height = (int)(size * scale * fontScale)`, scan `m_tail.fontCount`
entries for a matching `height` and case-insensitive `faceName`, otherwise create
the font with `CreateFontA`, copy the entry face name, lowercase it and compare
with `g_boldFontName` ("seadogs"), measure all 256 character widths through
`GetTextExtentPoint32A` (substituting 5 only when the measured width is zero),
clear glyphs 10/13, restore the old font and increment `m_tail.fontCount`. The
reference loop writes the 256 widths sequentially from `entry->glyphs` across
the contiguous `glyphs[251]`/next-entry `wrap[5]` layout instead of branching on
`ch < 251` / `index < 195`. The previous 69.78% row had an extra `count` local
(frame 0x128 vs reference 0x124), a `lower` local instead of nesting
`_strlwr`/`_strcmpi`, the reversed `scale`/`fontScale` declaration order, a
double-cast height expression with reversed x87 operand order, and signed
`<= 0` testing on a temporary width. Using `m_tail.fontCount` directly, declaring
`fontScale` before `scale`, plain `size * scale * fontScale`, the nested
`_strcmpi(_strlwr(entry->faceName), g_boldFontName)` expression, the direct
sequential `m_fonts[index].glyphs[ch].cx` writes and an unsigned
`MAP_FONT_GLYPH::cx` (matching the reference `ja` zero/nonzero test) reproduces
the reference instruction stream exactly. The row is now 100.00% with an empty
diff and left the queue. Naming recheck: the canonical decorated symbol
`?GetFont@MAP_FONT@@QAEHPADH@Z` confirms
`int __thiscall MAP_FONT::GetFont(char *, int)`; no reference DLL string mentions
`GetFont` or its parameter names, so the semantic `faceName`/`size` names are
kept. Measured after a full rebuild: `.text 0x1926a bytes on both sides`; reccmp
`--nolib` Accuracy **83.47%**, Progress **82.63%**, Implemented **197 / 199**;
`datacmp` 698 variables, 0 issues; `verexp` empty; annotations lint clean.

## MapLayoutPositions closure (2026-12-23)

REA IDA/Ghidra at `0x1000A570` (`0x1000A570..0x1000A797`, 554 bytes) confirms the
complete body: parse the optional `xo:`/`yo:`/`xl:`/`yl:`/`xr:`/`yr:` layout
tokens with `MapFindToken`/`MapSplitToken`/`sscanf`, scale the parsed integers by
`g_uiScaleX`/`g_uiScaleY`, subtract half of `rect->right`/`rect->bottom` (or the
full right/bottom) and write `x`/`y` through `xOut`/`yOut`. The previous 70.52%
row had initialised locals (absent in the reference) and used integer*float
double-promoted expressions that loaded the scale before the integer; removing
those initializers and using the plain `valueX * g_uiScaleX` form restores the
`fild`/`fmul`/`fisub` sequence. The remaining `/Og` pack-frame/register-coloring
difference was resolved by declaring separate per-axis halves `centerX` and
`centerY`: their non-overlapping live ranges share the reference's single
`[esp+0x14]` slot, and the reference's register mapping (`esi=layout`,
`edi=rect`, `ebx=x`, `ebp=y`) appears. Writing the no-`yr` output as
`*xOut = x; *yOut = y; return (int)xOut;` reproduces the reference's two
pre-popped pointer loads and y-then-x stores. The row is now 100.00% with an
empty diff and left the queue. Measured after a full rebuild: reccmp `--nolib`
Accuracy **83.32%**, Progress **82.48%**; `datacmp` 698 variables, 0 issues;
annotations lint clean. Naming recheck: the canonical decorated symbol
`?MapLayoutPositions@@YIHPBDPAUtagRECT@@PAH2@Z` confirms
`int __fastcall MapLayoutPositions(const char *, RECT *, int *, int *)`; no
reference string names the parameters, so the semantic names are kept.

## CMainMap::EditAnchorCallback functional identity and naming recheck (2026-12-23, rechecked 2026-12-27)

REA IDA at `0x10009710` (`0x10009710..0x100098AE`, 414 bytes plus SEH
handlers) confirms the complete body: when `e->m_result == 100` and
`owner->m_messageOpen == 0`, read `line = e->m_clickLine`, reject out-of-range
lines, and when `m_currentAnchor < 0` play `g_soundAnchor` ("yakor"), set
`m_currentAnchor = line`, `m_timeFactor = 20.0f`, adjust the hour for anchor
islands `-2` (18 -> 19) and `-1` (6 -> 7), set `m_anchorExpireDay` for positive
islands as the unsigned `(dateParts[3] + island) % 0x1F`, then call
`DrawAnchors()`, `SetMessages(1, 7, m_messages[7].text)`, clear
`g_firstMovePending` and set `m_redraw = 1`; both catch blocks log
`g_logEditAnchorCallback` and rethrow. The 75.41% row declared an `edit` local
and hoisted `owner` outside the try block, allocated an extra `islandRef` slot
(frame `0x24` vs reference `0x1c`), used signed `idiv` instead of unsigned
`div`, and laid out the `-2` block inline whereas the reference branches to
`-2` after the `-1` block. Using `e` directly, declaring `owner` inside the
try block (restoring the reference `[ebp-0x14]` spill and `[ebp-0x18]` line
slot), writing the island expression directly so C1XX reloads `m_currentAnchor`
and CSEs the loaded island into ECX, casting the modulo to `dword`, and
expressing the condition as `island != -2` with the `-1` test nested and the
`-2` date check in the `else` branch reproduces the reference instruction stream
exactly. Added the `g_soundApi` GLOBAL marker at `0x100559E8`, which resolves
the `<OFFSET2>` operand. The row is now 100.00% with an empty diff and left the
queue. On recheck (2026-12-27) the catch funclets again showed extra `test ecx,
ecx; je` pairs: the reference calls `g_log->AppendTrace` directly with no null
guard. Removing the redundant `if (g_log)` guards from both catch handlers
restores the reference instruction stream and 100.00% matching. Measured after
the rebuild: reccmp `--nolib` on the current tree shows the row at 100.00% and
leaves the queue; `datacmp` 749 variables, 0 issues; `verexp` empty. Naming
recheck: the reference trace string `g_logEditAnchorCallback` reads `"void
CMainMap::EditAnchorCallback(CEdit *e, char *Temp)"` and the canonical
decorated symbol is `?EditAnchorCallback@CMainMap@@SIXPAVCEdit@@PAD@Z`,
confirming the existing `static void __fastcall` declaration and `e`/`Temp`
parameter names; the remaining locals use semantic names.

## MapCreateButton closure (2026-12-23)

`MapCreateButton` now matches the reference at **100.00%** (`0x1000af30`,
recomp `0x1000e8b0`): aligned with the TOWN/RANSACK sibling helper — `colors[5]`
frame reserve, in-place `options &= 0xFFF7FFFF`, indexed `for (buttonSurfaceIndex = 0; ...)`
array loop, `rect.top` before `rect.left`, the int×float scaling form, and the
named data globals (`g_zeroFloat`, `g_fontScaleBias`, `g_oneFloat`). `g_typeIconScale`
at `0x1001BB20` is the compiler's 8-byte `1.2` double; the two-float split
previously posited for these bytes (historically `g_unk_1bb20`/`g_unk_1bb24`)
is not present in this layout, and `g_typeIcons` is catalogued at `0x10055140`.

Measured after a full rebuild: `.text 0x192ba bytes on both sides`; reccmp
`--nolib` Accuracy **82.30%**, Progress **81.47%**, Implemented **197 / 199**;
`datacmp` 698 variables, 0 issues; `verexp` empty; annotations lint clean.

## Encounter popup fix (2026-12-23)

Encounter popups were triggered by `CMainMap::SetMessages` (which blitted the
scroll/text onto `m_canvasSurface` through `EditMessagesCallback`), but were
immediately erased every frame by `CMainMap::Realize`. The source accessed
`m_messageVisible` (+0x40, which stays 0) where the reference accesses
`m_messageOpen` (+0x64): `Realize` therefore kept calling `DrawIslandsFlags()`
and redrawing the ship, covering the popup before the canvas was presented.
Fixed the six wrong-field reads/writes in `10_cmainmap3.cpp` (`Realize`,
`WaitForTime`) and `Init` in `10_cmainmap2.cpp`, matching reference offsets
`0x10004350`, `0x10004630` and `0x10001d30`.

Also matched reference `CMainMap::Init` for the seven popup buttons (`lb_Ok`,
`lb_Yes`, `lb_No`, `lb_Yes1`, `lb_No1`, `lb_Continue`, `lb_Sail2Island`): they
are created with surface `-1` (not `m_backgroundSurface`), so
`MapCreateButton` leaves their state surfaces transparent and only captions are
drawn over the scroll (fixes the opaque black button boxes seen once the popup
became visible).

Verified live against the original `backup/MODULES` build with the Highrock sea
save: Enter -> Enter -> click top of map -> encounter popup appears with the
original text and transparent buttons; clicking `Пропустить` closes it and
sailing continues to the next encounter. `build_debug_vc6.py` `.text` parity
`0x192da bytes on both sides`; reccmp `--nolib` Accuracy **80.83%**, Progress
**80.02%**, Implemented **197 / 199**; `datacmp` 0 issues; `verexp` empty.

## Sea-map open fix (2026-12-22)

Selecting `Карта` in the sea command bar now opens `CMainMap` without the
`Destructor DST<10000` error box. Two functional bugs were fixed:

- `MAP_PATH` language (`$`) expansion in `2_path.cpp` wrote the result through
  `dest` while `dest == src`, so `GetKey` cleared every value to empty. The
  helper now expands into a local 0x400-byte buffer and copies it back;
  `MAP_PATH::GetKey` rows improved 47.83% -> 80.40% and 56.54% -> 81.69%.
- `CMainMap::LoadIslands` parsed `map_cell = "%d,%d,%d"` into two discarded
  locals instead of `island->mapCell`, `island->flagX`, `island->flagY`; the
  island flags were therefore drawn at (0,0) and clipped. The parsed values now
  populate `flagX`/`flagY` (matching reference `0x10003504..0x10003535`), and
  the live map screen matches the original layout and flags.

Verified live against `backup/MODULES` from the Highrock sea save: Enter opens
the command bar, Enter on `Карта` loads the map screen with the same islands,
flags, panel labels and date as the original. Reccmp `--nolib` at that
checkpoint: Accuracy **80.47%**, Progress **79.66%**, Implemented **197 / 199**
(`CMainMap::LoadIslands` 45.68%, `MAP_PATH::GetKey` 80.40/81.69%).

## Target / build configuration

- Target `MAP`, DLL, reference `ref/MODULES/MAP.dll`.
- Toolchain: VS6 SP3 default back end; reference module objects carry
  `0x0b/8447`, CRT objects `0x0a/8168`/`0x0b/8168`; fingerprint verdict
  `LIB-DIFF` (missing MASM product `0xc1c7b` only). C++ EH/try-catch present.
- Local working-tree cflags in `tools/recon/targets.json` (uncommitted machine
  configuration, must not be committed):
  `["/Od","/Og","/Oi","/Ot","/Oy","/Ob2","/Gs","/Ow"]`.
  No `/Gy`, no `/GF`, no `/GX`. Removing `/GX` keeps the reference's non-COMDAT
  bodies and EH frames; `/GX` builds drop trivial try/catch and score lower.
- Link flags are the build script defaults (`/OPT:REF`, `/OPT:ICF`); no target
  ldflags override is used.
- Build warning kept intentionally: `9_mapentity.cpp(189): warning C4530`
  (C++ exception handler used without unwind semantics) on `MAP::Init`; this is
  the expected consequence of the reference-matching no-`/GX` configuration.
  Existing C4101/C4244 warnings are also non-errors.
- Source split / layout decisions for matching the reference call and inline
  shape:
  - `8b_worlddata.cpp`: `WorldData` loaders/helpers, keeping `IDF::IDF` and
    `IDF::FindField` out of line instead of `/Ob2`-inline from loaders.
  - `1a_control_ctor.cpp`: `CButton::CButton` and `CEdit::CEdit`, keeping
    `CControl::CControl` out of line.
- Shared definitions: `IDF` lives in `COMMON_H/idf_reader.h` (shared with
    `FANTOMS`); `CControl`/`CButton`/`CEdit` live in `COMMON_H/ui_controls.h`
    (shared with `STATUS`, with `UI_FONT_TYPE` selecting the module font
    wrapper); `CScrollBar` remains MAP-local on the shared base.
  - `7a_uifw_fill.cpp`: `MapFillRect` kept in its own TU so
    `MapLoadLayoutRect`, `MapCreateText`, `MapCreateButton`, and
    `MapCreateTextBox` call it out of line as in the reference.
  - `10_cmainmap4a_gogogo.cpp`: `CMainMap::GoGoGo` kept out of line from
    `ProcessMessage(DWORD,...)` instead of being inlined into it.
  - `WorldData` uses composition (`IDF m_idf` at offset 0) and an explicit
    out-of-line `~WorldData` to match the reference destructor thunk.
  - Simple virtual stubs in `CMainMap`/controls are inline in `MAP.h` so
    linker ICF reproduces shared reference stubs; `ProcessMessage` overloads
    are ordered `LPBYTE` then `DWORD` for vtable slot order.
  - `MAP_PLAYER` layout includes the missing `pad_51C[4]`; `m_55790`/`m_55794`
    are `int m_55790[2]`.
  - `MAP_PATH` has an explicit out-of-line empty destructor (call sites now
    match the reference's folded empty-destructor call shape).
  - `StartNewSector` uses the reference nested try/catch: inner
    `api_core == NULL` path logs `aCmainmapStartn_0`, outer path logs
    `aVoidCmainmapSt`; `MapSailAndEvent` uses inline `(int)x`/`(int)z` casts
    at the reference call sites (repeated `__ftol`), and
    `AttachEditBoxButtons` calls `SetSize(60)` unconditionally as the reference
    does (including on allocation/Setup-failure paths).
  - `CMainMap::EditCallback` / `CMainMap::EditMessagesCallback` contain the reference-shaped
    inlined edit-panel drawing loop rather than a shared out-of-line helper.

## Measured state (final analysis build)

Commands run from repository root:

```powershell
.\tools\recon\build.ps1 -Target MAP
python tools\reccmp\build_debug_vc6.py --target MAP
.\.venv-reccmp\Scripts\reccmp-reccmp.exe --target MAP --nolib ``
    --json reports\reccmp\MAP.json --html reports\reccmp\MAP.html
.\.venv-reccmp\Scripts\reccmp-datacmp.exe --target MAP --all --verbose
.\.venv-reccmp\Scripts\reccmp-verexp.exe --target MAP
.\.venv-reccmp\Scripts\reccmp-vtable.exe --target MAP
python tools\reccmp\annotations_lint.py --strict
python tools\recon\ref_inventory.py --target MAP --check-catalogue reccmp\annotations\MAP.cpp
python tools\recon\blindspots.py --module MAP
python tools\recon\structure_audit.py --module MAP
.\.venv-reccmp\Scripts\python.exe tools\reccmp\update_html.py MAP
```

Results:

| Check | Result |
|---|---|
| `build_debug_vc6.py` `.text` parity | `0x1903a bytes on both sides` (reference `.text` VSIZE `0x1912a`) |
| reccmp Accuracy | **80.99%** |
| reccmp Progress | **80.18%** |
| reccmp Implemented | **98.99% (197 / 199)** |
| `function_count` | 199 (198 FUNCTION markers + automatically paired DLL entry point `0x100128dc`) |
| catalogue markers | 198 FUNCTION, 216 LIBRARY, 8 VTABLE, 667 GLOBAL + 1 STRING |
| perfect function rows | 113 of 197; 84 rows below 100%, 66 below 70% |
| vtables | 8/8, **100% match** (`Entity`, `IDF`, `CMainMap`, `MAP`, `CControl`, `CButton`, `CEdit`, `CScrollBar`) |
| datacmp | **667 variables, 0 issues** (includes BSS markers `g_uiManager` at `0x10020778`, `g_worldData` at `0x10020810`) |
| verexp | empty (no export mismatches) |
| annotation lint `--strict` | clean |
| ref_inventory | 567 bodies: 180 module, 220 library, 167 unknown; all 180 module bodies marked; expected non-module review list only |
| blindspots | inventory 466, annotated 413 at start + 1 interior, documented-unannotated 52, **blind 0 procedures / 0 bytes**, **gap-unexplained 0 (0 non-padding)**, Ghidra 462 procedures / 361 same_start / 105 IDA-only / 0 Ghidra-only |
| structure audit | 1595 starts, 463 IDA starts reached, 424 confirmed, 7 outside-IDA (0 strong), 4026 unexplained bytes / 39 spans; classes: padding 3909B/28s, data 62B/2s, code 27B/1s, unclassified 28B/8s |

## Audit / non-body addresses in the module range

Module range is `0x10001000..0x10011a50` (first module FUNCTION marker through
the first LIBRARY marker in the catalogue). The only non-padding structure-audit
spans there are two artifacts inside already-marked game bodies:

| Address | Bytes / evidence |
|---|---|
| `0x1000d80e..0x1000d80f` | 2-byte `unclassified` span; these are the first two bytes (`89 56`) of the valid instruction `mov [esi+0x48], edx` (`89 56 48`) at `0x1000d80e` inside marked `CButton::Process` (`0x1000d5f0`). Structure-audit walker boundary artifact; real code is implemented in that body. |
| `0x1000e1b7` | 1-byte `unclassified` span; byte `0x10`, the high byte of jump-table pointer `0x1000dff4` (entry at `0x1000e1b4..0x1000e1b7`) in `CEdit::HandleKey`'s table `0x1000e1a0..0x1000e1bb`. Table data, not code. |

Other documented non-body addresses:

| Address | Evidence |
|---|---|
| `0x10007951..0x10007953` | 3-byte NOP padding (`8d 49 00`) before the `CMainMap::ProcessMessage(LPBYTE)` switch table. |
| `0x10007954..0x10007973` | 8-dword jump table (`0x10006ad7, 0x10006cf6, 0x10006d1f, 0x10006d36, 0x10006d5b, 0x10006d72, 0x10006d9b, 0x10006dcb`) for `CMainMap::ProcessMessage(LPBYTE)`; weak structure-only candidate at `0x10007954`. |
| `0x10008eb8..0x10008ecf` | 6-dword jump table (`0x10008e18, 0x10008da1, 0x10008df1, 0x10008db9, 0x10008d86, 0x10008e53`); weak candidates `0x10008eb8`, `0x10008ed0` (case map at `0x10008ed0`). |
| `0x1000d830..0x1000d843` | 5-dword jump table (`0x1000d797, 0x1000d712, 0x1000d67d, 0x1000d623, 0x1000d828`) for `CButton::Process` (`0x1000d5f0`); weak candidate at `0x1000d830`. |
| `0x1000d844..0x1000d93f` | 252-byte switch case map for `CButton::Process`; IDA split as `sub_1000D844`; documented as `UNCOVERED` in catalogue. |
| `0x1000e19d..0x1000e19f` | 3-byte NOP padding (`8d 49 00`) before `CEdit::HandleKey` table. |
| `0x1000e1a0..0x1000e1bb` | 7-dword jump table for `CEdit::HandleKey` (`0x1000e10c, 0x1000e0d1, 0x1000e0f2, 0x1000e065, 0x1000e092, 0x1000dff4, 0x1000e18d`); weak candidate at `0x1000e1a0`. |
| `0x1000e1bc..0x1000e1ef` | 52-byte switch case map for `CEdit::HandleKey`; `0x1000e1f6` is an interior IDA split of marked `CEdit::OnEvent` (`0x1000e1f0`). |
| `0x10019e20..0x1001a120` | 49 MSVC6 compiler-generated exception-handler funclets (10 bytes each, addresses listed in catalogue audit comment); compiler data, not game bodies. |
| `0x10019e1a` and other `coverage.before` gaps | Alignment padding before functions in the module/CRT range (`0x10001093`, `0x10009adb`, `0x1000d34c`, `0x1000d830`, `0x1000e19d`, `0x10019e1a`); documented in catalogue `UNCOVERED` notes. |

Outside the module range (`>= 0x10011a50`) the structure audit's remaining spans
are CRT/library alignment padding, pointer/switch tables, or CRT helper code:
`0x1001506f` is a pointer table following `__output` (`0x1001494e`), `0x10018118`
is a pointer table following `___strgtold12` (`0x10017c77`), and the only
`code`-class span `0x1001825d` (27 bytes) is library `__seh_longjmp_unwind@4`
(marked `LIBRARY`). The seven outside-IDA weak candidates are the four switch
tables above plus `0x1001506f`, `0x10018118`; none is strong and none is game
code.

## Remaining residues

All 199 function rows are implemented and paired (`Implemented` 199/199); no
reference body, handler, or named call is missing. Call-set review and the
low-row diffs show only compiler tie-breaks / source-shape residues: branch
layout, register allocation, stack-frame local layout, x87 float temporaries,
inline/outlining choices, tail-call merging of identical call sequences, and
folded empty-body symbol naming. Key groups:

- `MAP::`scalar deleting destructor`` (17.72%): separate `??1MAP` wrapper and
  out-of-line cleanup calls vs reference's single body with inlined stores and
  folded nullsub; all cleanup calls are present.
- `MAP_PLAYER_TIME::TimeUpdate` (22.54%), `MAP_PLAYER::PlayerUpdate` (26.32%),
  `MAP_PLAYER::GetSkill` (68.57%): loop/register/struct-offset shape; logic and
  counts match. `TimeUpdate` uses structured `updateState` flag + `break` (no
  `goto`/labels); the compiled bytes still match the previous 22.54% row.
- `MAP_FONT::BlendSurfaces` (26.32%): x87 blend temporaries and EBP/stack frame
  placement.
- `LoadPatterns` (28.69%), `LoadIslands` (43.65%): loop and branch shape plus
  the explicit `MAP_PATH::~MAP_PATH` call whose PDB name differs from the
  reference's ICF-folded `CScrollBar::Update` stub (call count matches).
- `ShowIslandCell` (31.01%): `MessageBoxA` reaches through a loaded pointer in
  both builds; branch/register layout differs. `ShowCell` (34.76%) and
  `GetShipType` (35.76%) are same-shape branch/loop residues.
- `MAP_2D::ProcessEvent` (31.42%), `CMainMap::ProcessPattern` (32.34%),
  `UpdateIslandsLayer` (33.48%), `DrawAnchors` (38.05%), `DrawIslands`
  (41.79%): all handlers/paths present; remaining diff is switch/branch tree
  order and register/stack allocation.
- `CEdit::HandleKey` (37.12%) / `CEdit::Layout` (40.21%): switch/word-wrap and
  local-stack shape.
- `OpenIsland` (39.07%), `Execute` (40.07%), `ProcessMessage(LPBYTE)` (41.15%),
  `ProcessMessage(DWORD,...)` (59.86%), `StartNewSector` (44.78%): try/catch
  local copies, branch order and register shape; `StartNewSector` now has the
  nested catch strings and call count; `ProcessMessage` calls `GoGoGo`
  out-of-line after the source split. Only an extra `__ftol`/register-shape
  residue remains (and in `WaitForTime`, the compiler merges identical
  `SetMessages`/`DrawAnchors` branches; the reference keeps separate copies).
- `ButtonCallback` (96.75%): the reference uses an unconditional redraw blit
  (no `m_id` bounds check), one shared `scrollStep` slot for both scroll loops,
  and two `memset(..., -1, ...)` fills that compile to the paired `rep stosd`;
  the local `isPressed` name puts the early locals in the reference C1XX
  scope-name-hash frame order (`dragStep`, `oldState`, `isPressed`, `owner`).
  The remaining difference is the reference frame (`sub esp, 0x34`) having
  three unreferenced outer-`try` stack slots after `owner`; they are dead local
  declarations in the original source and are not reproduced here because
  dummy variables are forbidden, leaving only `sub esp` and the shared
  `scrollStep` slot offset (0x30 vs 0x24) mismatched.
- `MAP_2D::AttachEditBoxButtons` (100.00%): closed after mirroring the
  null-first `up`/`down` source shape (see the closure section at the end of
  these notes).
- `MapSailAndEvent` (51.09%): inline `(int)x`/`(int)z` casts now produce the
  reference repeated `__ftol` sites; remaining diff is branch/register layout
  and tail-merged `g_soundApi->PlaySoundByName` call blocks.
- `WaitForTime` (57.78%), `LoadMessages` (73.96%), `LoadSprites` (92.77%):
  destructor-call naming and compiler branch/tail merging; all calls present.
- `MAP_2D::~MAP_2D` / `$CRT_CPP_Initializer(2)` (50.00%): the CRT initializer
  jumps to our `MAP_UI_MANAGER::~MAP_UI_MANAGER` symbol while the reference's
  folded one-byte `ret` survivor is annotated `CScrollBar::Update`; both
  bodies are empty.
- `__DllMainCRTStartup@12` (97.26%): automatic entry point row; two
  `__pRawDllMain` operand-name mismatches only.
- Other sub-75 rows (see table) are verified logic-equivalent register/stack/
  scheduler residues; no row is missing a body, a handler, or a named call.
  `WorldData` loaders: `LoadShips` 97.08%, `LoadCannons` 98.06%,
  `LoadNations` 100%, `LoadOfficers` 97.80%, `LoadItems` 100%,
  `LoadSkills` 97.62%, `LoadIslands` 98.99%, `LoadAll` 100%; `WorldData`
  ctor/dtor 100%; `CButton`/`CEdit` ctors 100%; `CMainMap` ctor 74.70%,
  dtor 69.33%.

<details>
<summary>All 84 function rows below 100% matching (current report)</summary>

| Matching | Address | Function |
|---:|---|---|
| 17.72% | 0x10009ae0 | MAP::`scalar deleting destructor' |
| 22.54% | 0x1000b970 | MAP_PLAYER_TIME::TimeUpdate |
| 23.82% | 0x10009bc0 | MAP::Init |
| 26.32% | 0x1000f870 | MAP_FONT::BlendSurfaces |
| 28.26% | 0x1000ba90 | MAP_PLAYER::PlayerUpdate |
| 29.49% | 0x10002ba0 | CMainMap::LoadPatterns |
| 30.41% | 0x100081f0 | CMainMap::DrawAnchors |
| 31.01% | 0x100039b0 | CMainMap::ShowIslandCell |
| 31.42% | 0x1000f430 | MAP_2D::ProcessEvent |
| 32.34% | 0x100050d0 | CMainMap::ProcessPattern |
| 32.62% | 0x10002a00 | CMainMap::UpdateIslandsLayer |
| 34.76% | 0x10003bf0 | CMainMap::ShowCell |
| 36.56% | 0x10010950 | MapBlitBackground |
| 36.73% | 0x10011340 | MapBlitRectAt |
| 37.04% | 0x10007980 | CMainMap::ProcessMessage(unsigned char *) |
| 37.84% | 0x10007ff0 | CMainMap::DrawIslands |
| 38.41% | 0x10004e60 | CMainMap::GetShipType(int, long, long) |
| 40.21% | 0x1000dae0 | CEdit::Layout |
| 40.57% | 0x100067f0 | CMainMap::Execute |
| 40.93% | 0x10006420 | CMainMap::OpenIsland(char *, int) |
| 42.91% | 0x10008d30 | CMainMap::ProcessButtonYes |
| 43.70% | 0x1000a420 | MAP::ProcessMessage(unsigned char *) |
| 45.68% | 0x100033b0 | CMainMap::LoadIslands |
| 47.06% | 0x10007b80 | CMainMap::GoGoGo |
| 47.30% | 0x10009480 | CMainMap::EditMessagesCallback |
| 47.54% | 0x10009270 | CMainMap::EditCallback |
| 47.76% | 0x10005360 | CMainMap::isEnemy |
| 49.89% | 0x1000e680 | MAP_PATH::ResolveApp |
| 50.00% | 0x10010c70 | MapFindToken |
| 50.19% | 0x100048b0 | CMainMap::StartNewSector |
| 50.47% | 0x100109f0 | MapLoadImageVariant |
| 50.60% | 0x1000ee90 | MAP_2D::MAP_2D |
| 50.79% | 0x10008580 | CMainMap::SetMessages |
| 52.54% | 0x10005640 | CMainMap::MapSailAndEvent |
| 52.71% | 0x1000a290 | MAP::Execute |
| 55.52% | 0x10005480 | CMainMap::GetWar |
| 55.81% | 0x1000b700 | MapCreateTextBox |
| 57.97% | 0x10010de0 | MapClipScreenRects |
| 58.41% | 0x10004630 | CMainMap::WaitForTime |
| 59.26% | 0x10008a50 | CMainMap::SetReputationMessage |
| 59.86% | 0x10007cc0 | CMainMap::ProcessMessage(unsigned long, unsigned long, unsigned long) |
| 60.00% | 0x1000dfd0 | CEdit::HandleKey |
| 60.41% | 0x1000abb0 | MapCreateText |
| 60.97% | 0x1000e4d0 | MAP_PATH::ResolveTemplate |
| 61.99% | 0x10011820 | MAP_UI_MANAGER::UiDispatch |
| 62.17% | 0x10004350 | CMainMap::Realize |
| 62.50% | 0x100114a0 | MAP_UI_MANAGER::MAP_UI_MANAGER |
| 63.86% | 0x10004d40 | CMainMap::GetNationFromLayer |
| 64.36% | 0x10003e40 | CMainMap::Start |
| 65.35% | 0x10010f30 | MapClipRects |
| 65.47% | 0x100065c0 | CMainMap::OpenIsland(long, long) |
| 65.51% | 0x10010020 | MapDrawText |
| 65.79% | 0x100098b0 | CMainMap::Sail2Island |
| 66.28% | 0x1000d5f0 | CButton::ProcessMessage |
| 66.67% | 0x1000d4d0 | CButton::Setup |
| 68.57% | 0x1000bb20 | MAP_PLAYER::GetSkill |
| 68.92% | 0x1000fc50 | MAP_FONT::MAP_FONT |
| 69.33% | 0x10001b60 | CMainMap::~CMainMap |
| 69.39% | 0x10008c40 | CMainMap::TryBunt |
| 69.57% | 0x1000d300 | CControl::CControl |
| 69.57% | 0x1000fb10 | MAP_FONT::ClipBlit |
| 69.78% | 0x1000fdc0 | MAP_FONT::GetFont |
| 70.52% | 0x1000a570 | MapLayoutPositions |
| 73.70% | 0x10001700 | CMainMap::SaveAllFiles |
| 75.41% | 0x10009710 | CMainMap::EditAnchorCallback |
| 75.61% | 0x100106a0 | CScrollBar::UpdateScrollBar |
| 75.64% | 0x10001d30 | CMainMap::Init |
| 76.00% | 0x10010d80 | MapSplitToken |
| 76.11% | 0x10008b50 | CMainMap::TryBuntInSea |
| 76.19% | 0x1000ded0 | CEdit::InputChar |
| 76.33% | 0x1000af30 | MapCreateButton |
| 76.33% | 0x10002f90 | CMainMap::LoadMessages |
| 78.43% | 0x10005230 | CMainMap::CalculateOurEnemyHP |
| 78.80% | 0x1000a7a0 | MapParseFormat |
| 80.00% | 0x1000a4f0 | MAP::ProcessMessage(unsigned long, unsigned long, unsigned long) |
| 80.00% | 0x1000d400 | CControl::SetWidth |
| 80.75% | 0x10004f80 | CMainMap::GetShipType(int, long) |
| 81.48% | 0x1000a140 | MapFillRect |
| 81.90% | 0x10001c30 | CMainMap::LoadFlags |
| 96.75% | 0x10008fe0 | CMainMap::ButtonCallback |

</details>

## Doubts / notes for integration

- `tools/recon/targets.json` MAP cflags are a local working-tree edit (needed
  for this measured build) and are intentionally not staged/committed. The
  target cannot be rebuilt with the same scores from a clean clone unless that
  cflags row is applied by the integration owner.
- First-pass functional identity is complete per the acceptance rules
  (`Implemented` 199/199, datacmp 0, vtables 100%, verexp empty, blindspots and
  structure audit documented). Accuracy is 77.95%, not 100%; MAP remains
  IN PROGRESS until reccmp closure. No `plan.md` / `docs/INDEX.md` edits were
  made by this target pass.
- `AttachEditBoxButtons` intentionally reproduces the reference's unconditional
  `SetSize(60)` calls on failure paths (which would fault on null in the
  reference too); this is a source-fidelity choice, not a safety fix.
- `MAP_PATH::~MAP_PATH` and `MAP_UI_MANAGER::~MAP_UI_MANAGER` are empty
  out-of-line bodies; actual linker/PDB survivor names for folded `ret` stubs
  can differ by object order. The calls and behavior match; only the symbol
  name row is residual.
- The `WorldData` BSS global markers `g_uiManager`/`g_worldData` were added at
  reference addresses `0x10020778`/`0x10020810` to resolve CRT initializer
  references; datacmp matches both (667 variables, 0 issues). 

- `MAP_SECTOR_INFO` (`MAP/10_cmainmap3.cpp`) keeps `int unk_04[3]` at
  `+0x04..+0x0F`: `StartNewSector` writes/reads only `cell` (`+0x00`),
  `dispatchResult` (`+0x10`), `name` (`+0x14`, sent as the 0x48-byte `0x1F40`
  payload), `type` (`+0x54`) and `sectorCell` (`+0x58`). The reference
  (`0x100048B0`) never accesses the three slots (`var_168`/`var_164`/`var_160`),
  so they remain reserved/unwritten padding.

Naming recheck in `CMainMap::ProcessButtonYes` (2026-12-21): `m_repairCost`
was a naming-audit error. `mapparam.ini` messages 6 and 32 (`Mapparammessage6`
and `MapMessageWeekMoney`) are the monthly/weekly crew payment ("time to pay
the crew ... %d gold") and `CalculateCrewSalary()` (formerly `UpdatePlayerHP()`)
supplies that payment sum, so the field is now `m_crewSalary` and the local is
`salary`. The `gold` local
matches `g_player->m_gold` (STATUS/TOWN `t_gold`/`s_gold*` strings confirm
the currency is gold).

## MAP_PLAYER::GetGoods functional identity and naming recheck (2026-12-22)

REA IDA/Ghidra at `0x1000BA20` (`0x1000BA20..0x1000BA80`, 97 bytes) confirms
the complete body: if `m_goodsNames` (`+0xA58`) is non-null, walk the 128
entries as `esi = offset` (`+0x20` per entry, up to `0x1000`) and `edi = index`,
check the computed entry pointer for null again, compare with
`__strcmpi(name, entry)`, bounds-check `index` (`< 0 || >= 0x80`), and return
`m_goods[index]` (`this+0x560`); all failure paths return 0. The previous
`char (*m_goodsNames)[0x20]` field type and `const char *entry` local lowered to
`mov ecx,[ebx+0xA58]; mov eax,esi; add eax,ecx` without the reference's
address test. Making `m_goodsNames` a byte pointer and using the direct
`m_goodsNames + offset` expression in both places (the same fix as
`CORE_PLAYER::GetGoods`) lets C2 CSE the address into EAX and preserve the
`test`, and the row is now 100.00%. Naming recheck: the canonical decorated
symbol `?GetGoods@MAP_PLAYER@@QAEHPBD@Z` confirms `int __thiscall
MAP_PLAYER::GetGoods(const char *)`; no reference DLL/trace string mentions
`GetGoods`, so the semantic parameter name `name` and exact signature are
kept.

## MAP_PATH::GetText functional identity and naming recheck (2026-12-22)

REA IDA/Ghidra at `0x1000EB20` (`0x1000EB20..0x1000EBA5`, 133 bytes) confirms
the complete body: if `text` is non-null, call `ResolveTemplate(text)`, copy
`text` into `m_value` (`+0x100`), clear `text[0]`, then walk `m_value[readPos]`
converting the `\n` two-byte sequence to newline and copying the remaining
bytes to `text[writePos++]` until `readPos < strlen(m_value)`, finally
terminating `text[writePos]`. Moving the post-write increment into each branch
and declaring `writePos` before `readPos` reproduces the reference's two branch
increments and initial register/instruction schedule; the row is now 100.00%
and `datacmp` remains 0 issues. Naming recheck: the canonical decorated symbol
`?GetText@MAP_PATH@@QAEXPAD@Z` confirms `void __thiscall MAP_PATH::GetText(char *)`;
no reference DLL/trace string mentions this method (`GetTextExtentPoint32A` is
the unrelated GDI import), so the semantic parameter name `text` is kept.

## MAP_UI_MANAGER::UiMouseMove functional identity and naming recheck (2026-12-22)

REA IDA/Ghidra at `0x100116A0` (`0x100116A0..0x1001176A`, 202 bytes) confirms
the complete body: return 1 when `count <= 0`; call `MapGetCursor(&point)`; scan
`widgets[target]` (`target` starts at 0) computing its offset screen rect and
stopping on `PtInRect(&rect, point) || m_modal`; if the scan reaches `count`, set
`target = -1`; then `if (active >= 0) target = active; if (active < 0 &&
pressed >= 0) target = pressed; if (target >= 0)
widgets[target]->Execute(delta); return 1;`. The reference shares the
loop-exhaustion/zero-count path into `or edi, -1` and pushes `ebp/esi/edi`
together after the early return; a `for` with a post-loop `if (target ==
count)` kept an extra compare and pushed `ebp/esi` inside the loop preheader.
Writing the scan as a bounded `for (;;)` with the `target >= count` check and
`target = -1; break;` at the top of the body, plus two independent `if`s for
`active`/`pressed`, reproduces the reference CFG, register assignment and
instruction sequence without `goto`; the row is now 100.00% and `datacmp`
remains 0 issues (682 variables). Naming recheck: the canonical decorated
symbol `?UiMouseMove@MAP_UI_MANAGER@@QAEHH@Z` confirms `int __thiscall
MAP_UI_MANAGER::UiMouseMove(int)`; no reference DLL/trace string mentions
`UiMouseMove`, and the parameter `delta` matches the caller's mouse-move delta
passed to `Execute`, so the semantic name is kept.

## CMainMap::LoadAnchors functional identity and naming recheck (2026-12-22, rechecked 2026-12-27)

REA/reccmp at `0x100037E0` (`0x100037E0..0x10003950`) confirms the complete body
matches instruction-for-instruction (100.00%, empty diff): construct
`MAP_PATH`, read the anchor count, loop `anchorReadIndex < m_anchorCount` formatting the key,
reading the anchor value, parsing the island and splitting the quoted position,
then delete the path; the catch blocks log `g_logLoadAnchors` and rethrow. The
reference catch handlers call `g_log->AppendTrace` directly with no null test
on `g_log`: the earlier source guards emitted extra `test ecx, ecx; je` pairs
at the `catch (int)` and `catch (...)` funclets, and removing them restores the
reference instruction stream and 100.00%. The earlier 99.00% row was only the
`delete path` call naming the ICF-folded empty stub: the current analysis PDB
exposes the public `?Update@CScrollBar@@UAEXXZ` at that folded stub, so the
annotation now matches and both call operands resolve identically. Naming
recheck: the reference string `g_logLoadAnchors` is
`"void CMainMap::LoadAnchors()"` and the canonical decorated symbol
`?LoadAnchors@CMainMap@@QAEXXZ` confirms `void __thiscall
CMainMap::LoadAnchors(void)`; no parameter list or name change is needed.

## MAP_PATH::GetRectKey functional identity and naming recheck (2026-12-22)

REA IDA at `0x1000EBE0` (`0x1000EBE0..0x1000ED4C`, 367 bytes) confirms the
complete body: the inlined `GetKey(app, key)` loads `m_value` (`+0x100`) via
`GetPrivateProfileStringA(app, key, g_empty2, out, 0x400, m_path)`, calls
`ResolveTemplate(out)` and `ResolveApp(app, out)`, then the inlined
`ExpandLanguage` expands `m_language` (`+0x600`) into a local `0x400` buffer
and copies it back with `strcpy`, followed by `sscanf("%d,%d,%d,%d", ...)` and
the four float-scaled `(int)` stores. Making `ExpandLanguage` `static __inline`
keeps the reference's full inline at all callers (the body is at the VC6
auto-inline size threshold when out of line), and the `g_empty2` marker at
`0x10055A48` resolves the `lpDefault` operand; `GetRectKey` is now 100.00%
(exact 367-byte body match) and `GetKey(char const *, char const *)` /
`GetPointKey` also reach 100.00%. `datacmp` remains 0 issues (683 variables).
Naming recheck: the canonical decorated symbol
`?GetRectKey@MAP_PATH@@QAEXPBD0PAHMM@Z` confirms `void __thiscall
MAP_PATH::GetRectKey(const char *, const char *, int *, float, float)`; no
reference string mentions `GetRectKey` or `ExpandLanguage`, so the semantic
parameter names are kept.

## MAP_PATH::GetKey(char const *, char const *, char *) functional identity and naming recheck (2026-12-22)

REA IDA at `0x1000E8F0` (`0x1000E8F0..0x1000E9F4`, 260 bytes) confirms the
complete body: `GetPrivateProfileStringA(app, key, byte_10055A44, out, 0x400,
m_path)` into the caller buffer, `ResolveTemplate(out)`, `ResolveApp(app, out)`,
then the inlined `ExpandLanguage` loop expanding `$` from `m_language` (`+0x600`)
into a local `0x400` buffer and copying it back with `strcpy`. The only
remaining diff was the `lpDefault` operand at `0x1000e917`: the reference pushes
`0x10055A44`, our build pushed `g_empty1`, and the catalogue had no marker at
that address, so reccmp reported `<OFFSET1>`. Adding `GLOBAL: MAP 0x10055A44`
for `g_empty1` (the 4-byte zero buffer immediately before `g_empty2` at
`0x10055A48`) resolves the operand and the row is now 100.00%; `datacmp` remains
0 issues (684 variables). Naming recheck: the canonical decorated symbol
`?GetKey@MAP_PATH@@QAEXPBD0PAD@Z` confirms `void __thiscall
MAP_PATH::GetKey(const char *, const char *, char *)`; no reference string
mentions `GetKey`, so the parameter names are kept.

## MAP::Realize functional identity and naming recheck (2026-12-23)

REA IDA at `0x1000A3A0` (`0x1000A3A0..0x1000A412`, 114 bytes) confirms the
complete body: `MapGetCursor(&point)`, then when `g_player` is non-null
`g_uiManager.UiUpdate()`, `MapBlitImage(-2, g_screenSurface, 0, 0, 0)`, and
`MapBlitImage(-2, g_cursorTex[g_cursorIndex], g_cursorOffsetX + point.x,
g_cursorOffsetY + point.y, 1)`; return 1. The source already matched the
instruction stream; the 83.33% score came from five unmarked data operands
(`<OFFSET#>`): adding `GLOBAL` markers for `g_cursorTex` (`0x100207D0`),
`g_cursorOffsetX` (`0x10054094`), `g_cursorOffsetY` (`0x10054098`),
`g_cursorIndex` (`0x10055544`) and `g_screenSurface` (`0x100555F4`) resolves
them and the row is now 100.00%. Datacmp also showed the reference's
`g_screenSurface` is an uninitialized (zero) BSS word while the source
initialized it to -1; changed it to 0 (reference `MAP::Init` still assigns -1
at runtime), and `datacmp` is 0 issues (689 variables). Naming recheck: the
canonical decorated symbol `?Realize@MAP@@UAEJKJ@Z` confirms
`long __thiscall MAP::Realize(dword, long)`; no reference string mentions this
method under another name, so the semantic name and placeholder parameters are
kept (matching plan decision 12 for Entity slot 4).

## MAP_UI_MANAGER::UiRemove functional identity and naming recheck (2026-12-23)

REA IDA at `0x10011540` (`0x10011540..0x100115B6`, 118 bytes) confirms the
complete body: if `widget` is non-null and `widget->Stop()` returns non-zero,
scan `widgets[0..count)` for the matching pointer; on match clear `active`
(`+0x48`) and `pressed` (`+0x4C`), shift the tail with `for (j = i; j < count;
++j) widgets[j] = widgets[j + 1]`, decrement `count` (`+0x44`) and stop.
Then load `count` into `result`; if `result > 0`, mark `m_refresh` (`+0x3C`) on
every remaining widget while decrementing `result` to 0, and return `result`
(0 when non-empty, `count` otherwise). The 81.19% row had two source-level
differences from the reference: the shift loop used `count - 1` (the reference
compares against `count` itself and decrements `count` after the loop), and the
final loop used a fresh `i` plus an explicit `return 0`, which emitted an extra
`xor eax, eax`; writing the final loop as a `do { ... } while (--result);` over
`widgets[i]` lets VC6 reuse `result` in EAX (`dec eax; jnz`) and return it
without the trailing zeroing. The row is now 100.00%, `datacmp` remains 0
issues (694 variables) and the method left the queue. Naming recheck: the
canonical decorated symbol `?UiRemove@MAP_UI_MANAGER@@QAEHPAX@Z` confirms
`int __thiscall MAP_UI_MANAGER::UiRemove(void *)`; no reference string mentions
`UiRemove` or `windowPtr`, so the semantic parameter name is kept.

## CMainMap::GetShipType(BOOL, long) functional identity and naming recheck (2026-12-23)

REA IDA at `0x10004F80` (`0x10004F80..0x100050CF`, 335 bytes) confirms the
complete body: initialise `count = 0`, then in the `try` block scan
`g_worldData.m_ships[0..m_shipCount)` for entries whose `shipClass == class_code`
and whose `name` has bit 2 set when `merchant` is non-zero (bit 1 otherwise),
recording matching indices in `matches[count++]`; if any matched return a random
entry (`rand() % count`), otherwise return -1. The catch handlers log
`g_logGetShipTypeByClass` and rethrow, as before. The 80.75% row declared local
`GAME_SHIP_RECORD *ship` pointers, which made VC6 spill the computed element
address into stack temps (`[ebp-0x21c]`/`[ebp-0x224]`) and emit a separate
`add eax, base` instead of the reference's direct indexed global operands
(`cmp [eax+0x10042AD0], edx` / `test [eax+0x10042BA8], bl`), and initialised
`count` before the SEH `try` state store. Indexing
`g_worldData.m_ships[i].shipClass` and `.name` directly and moving the `matches`
and `count` declarations inside the `try` block reproduces the reference
instruction stream exactly; the row is now 100.00% (Accuracy 81.42%, Progress
80.60%, Implemented 197/199) and the method left the queue. Naming recheck: the
canonical decorated symbol `?GetShipType@CMainMap@@QAEJHJ@Z` confirms
`long __thiscall CMainMap::GetShipType(int, long)`, and the reference trace
string `g_logGetShipTypeByClass` reads
`"long CMainMap::GetShipType(BOOL merchant, long class_code)"`; the BOOL/int
parameter and `merchant`/`class_code` names are kept.

## MapParseFormat functional identity and naming recheck (2026-12-23)

REA IDA/Ghidra at `0x1000A7A0` (`0x1000A7A0..0x1000AB9F`, 1026 bytes) confirms
the complete body: validate `out`, clear the 0x1D0-byte descriptor and set
`surfaces[0] = -1234`, read the layout string, then parse the optional `font`,
`file`, `rgb`, `txt`, `run` and `rgbfont` tokens, scale the font size when
requested, load the image/rect, parse the color/font average, blit and create
the image surface, draw the text to the format surface and target surface, and
clear `m_hasAvg` before returning 1. The 79.43% row had three source-shape
differences: it initialised `fontSize`/`width`/`height` (absent at prologue in
the reference), used `0.0f`/`0.1f` literals instead of the catalogue constants
`g_zeroFloat`/`g_fontScaleBias`, and assigned `textRect.left` before `textRect.top`
(reference stores `top` then `left`). Removing the redundant zero-initializers,
using the named constants with a local denominator, and writing `top` before
`left` reproduces the reference instruction stream exactly; the row is now
100.00% with an empty diff, and the method left the queue. The new `g_font`
GLOBAL marker at `0x10055A08` resolves the four `g_font` loads in this body and
is confirmed by `datacmp` 0 issues (696 variables). Naming recheck: the
canonical decorated symbol `?MapParseFormat@@YIHPBD0HPAX@Z` confirms
`int __fastcall MapParseFormat(const char *, const char *, int, void *)`; no
reference string names the parameters, so the semantic `app`/`key`/`surface`/`out`
names are kept.

## CMainMap::CalculateOurEnemyHP functional identity and naming recheck (2026-12-23)

REA IDA at `0x10005230` (`0x10005230..0x1000535D`, 301 bytes) confirms the
complete body: sum `g_worldData.m_ships[m_enemyPatterns[i][j]].hitPoint` over
merchant/enemy pattern rows where `m_patternNations[i] >= 0` and the ship index
is non-negative, then add `g_player->unk_518` and each non-null
`g_player->unk_12C[i]->unk_518` for `i = 1..7`, and write the two totals through
the optional `our_hp`/`enemy_hp` pointers; both catch blocks log
`g_logCalculateOurEnemyHP` and rethrow. The 78.43% row used `for`-scoped loop
counters and a local `shipIndex`, which added stack spills and changed the frame
layout. Reusing `int i, j` for both loops, indexing
`m_enemyPatterns[i][j]` directly (VC6 CSE keeps the single load), and declaring
`sub` inside the non-null `if` body reproduce the reference stream.
The remaining 8 operand differences were `/Od` frame-slot ordering: per the
VC6 probes `c1-od-locals-in-name-hash-order` / `c2-od-frame-in-name-hash-order`
locals are laid out by C1XX name-hash bucket ascending (`hash = c + (hash >> 4)
+ hash * 4`, folded to `(h >> 16 ^ h & 0xffff) & 0xF`), ties newest-first, with
inner-scope locals after the parent block. Naming the accumulators
`enemy_total` (bucket 3) and `our_total` (bucket 13) around `i` (9) / `j` (10)
gives the reference slots `-0x14/-0x18/-0x1c/-0x20/-0x24/-0x28` and an exact
100.00% diff with no body changes. Naming recheck: the reference trace string
`g_logCalculateOurEnemyHP` reads
`"void CMainMap::CalculateOurEnemyHP(long *our_hp, long *enemy_hp)"`, confirming
the canonical decorated symbol `?CalculateOurEnemyHP@CMainMap@@QAEXPAJ0@Z` and
both parameter names; the locals use semantic names. `datacmp` remains 0 issues
and the method left the queue.

## CMainMap::Init functional identity and naming recheck (2026-12-23)

REA IDA at `0x10001D30` (`0x10001D30..0x10002A0E`, 3278 bytes) confirms the
complete body: construct `MAP_2D`, load the background/key/layout/cursor/
anchor/close/open/mask/ship/message images and surfaces, parse map rect/pos/
cell-size, create the map/edit/scroll/button controls, resolve labels, scale
and offset the message rect, clear and load `m_cells` from `map.dat`, apply
the masked pixel alpha and cell-grid pass, then load flags/messages/sprites/
islands/anchors/patterns, update the islands layer and fetch the localized
repair texts; both catch blocks log `g_logInit` and rethrow. The 77.68% row
had an unused `char key[256]` (extra 0x100 frame), a local `rectVals[4]` copy
instead of passing `(int *)&m_mapRect`, a local `imgW`/`imgH` pair, and
`memset(m_cells, 0, sizeof(m_cells))` inlined as `rep stosd` instead of the
reference 1200x900 byte loops. Moving all locals to the try scope, using the
C1XX name-hash buckets to order the 16 named locals (flags 0, textLine 1,
frameRect 2, fpFile 3, tileY 4, cloneSurface 5, curIdx 6, basePrefix 7, cellX
8, mapCoord 9, surfaceAddr 10, pixRow 11, pixelWidth 12, innerX 13, elementPtr
14, xCell 15) yields the exact 0x268 frame and reference slot offsets, and
splitting the pixel mask update into `*elementPtr &= 0xFFFFFF; *elementPtr |=
...;` reproduces the intermediate store. Other source fixes: inline the
background/cursor `GetKey` calls, pass `&m_mapRect` directly to `GetRectKey`,
use `flags = 0x0F` with `flags | 0x10` for the two island buttons, and
`m_shipX = 200.0f` (reference stores `0x43480000`). Added reference `GLOBAL`
markers `g_screenRect` (`0x10020760`) and `g_cursorRects[8]` (`0x10055798`).
The row now reads 99.09%; the only remaining 4 diffs are x87 commutative
operand order (`fild`/`fimul` and `fld`/`fmul` pairs at `0x10002635`,
`0x10002658`, `0x1000267b`, `0x1000269b`). Compiler-source recheck
(2026-12-23): `c2/ir/compute_tree_cost_and_sort.c` sorts commutative
operands by `pack_expression_cost` rank; for float globals (operand kind 2)
the leaf hash is `((id << 5) >> 16) ^ ((id & 0x7ff) << 5)` over the C2
symbol id. C2 assigns those ids per function in first-reference reader order
from 32-slot `symbol_chunk_new` chunks (`symbol_pools_reset` preallocates
pools A-D), so the order is a symbol-id hash tie-break, not source order.
Source operand swaps, parenthesization/association, explicit cast variants,
local declaration order and `/Og` sub-flag variants all keep the same four
reversals while preserving the reference instruction stream. With only `/Od`
(no `/Og`) the emitted order matches the reference source order, but the
whole body loses the reference's `/Og` register/frame allocation (2113 vs
1868 listing lines), so that is not a usable module configuration. No clean
source change was found that keeps the reference body and flips all four
pairs without artificial expressions; the clean form is kept under the
matching rules. Naming recheck: the reference trace string `g_logInit` reads
`"void CMainMap::Init()"` and the canonical decorated symbol is
`?Init@CMainMap@@UAEXXZ`, confirming `void __thiscall CMainMap::Init(void)`;
no parameter names exist and all locals keep semantic names. Final measured
state after recheck: Accuracy 82.30%, Progress 81.47%, Implemented 197/199;
`datacmp` 0 issues (698 variables).

## CMainMap::LoadMessages functional identity and naming recheck (2026-12-23)

REA IDA at `0x10002F90` (`0x10002F90..0x10003235`, 677 bytes) confirms the
complete body: zero `m_messages`, allocate and construct the `MAP_PATH` for
`RESOURCE\INI\mapparam.ini`, read `Common/first_start` and
`Messages/nummessages`, then for each message format `message%d`, read
`Messages/<key>` into the output buffer, parse the number, take the text after
the `,` delimiter with `MapFindToken`/`strncpy`, and call `GetText`; after the
loop delete the path, copy `#months#` into the key buffer, resolve it through
`g_path->ResolveTemplate`, clear the month table, and split the resolved string
into `g_monthTable[month]` starting at `month = 1` while
`cursor && strlen(cursor)`. Source-shape fixes: the reference has exactly two
`0x800` buffers (the key buffer is reused for `#months#`, the output buffer is
separate), the month table is a single `13x32` table at `0x1001E060` whose
row 0 is the old `g_unk_1e060` zero padding (display code now indexes
`g_monthTable[month]`), `cursor` is reused for the token and month cursor,
`delete ini` is unconditional, and the loop condition uses `strlen(cursor)`.
Local names follow C1XX hash buckets so the reference `0x1028` frame slots
match (`month` bucket 1 at `-0x14`, `key` 6, `buffer` 11, try-block `cursor`
3, `i` 9, `ini` 10, catch `e` 5). The LIBRARY symbol at `0x100124D0` is
annotated with our PDB name `__chkstk` instead of IDA's `__alloca_probe`,
which resolves the prologue `call` operand. The row is now 100.00% (empty
diff). Naming recheck: the canonical decorated symbol
`?LoadMessages@CMainMap@@QAEXXZ` confirms
`void __thiscall CMainMap::LoadMessages(void)`, and the reference trace
string `g_logLoadMessages` reads `"void CMainMap::LoadMessages()"`; no
parameter names exist and all locals use semantic names. Measured after a full
rebuild: `.text 0x192aa bytes on both sides`; reccmp `--nolib` Accuracy
82.42%, Progress 81.59%, Implemented 197/199; `datacmp` 697 variables, 0
issues; `verexp` empty; annotations lint clean.

## CMainMap::TryBuntInSea functional identity and naming recheck (2026-12-23)

REA IDA/Ghidra at `0x10008B50` (`0x10008B50..0x10008BEF`, 160 bytes plus the
SEH funclets at `0x10008BF0..0x10008C3C`) confirms the complete body: clamp
`g_player->m_reputationScore` (`+0x3D8`) to `-0x23`; if it is below `-0x1E`,
compute `limit = (abs(score) - 0x1E) * 6`; when `limit != 0`, return 1 and set
`m_pendingMessage = 0xC` only when `rand() % limit == (limit >> 1)`, otherwise
return 0; both catch blocks log `g_logTryBuntInSea` and rethrow. The 76.11% row
kept the clamped score in an extra local (frame `0x18` vs reference `0x14`),
formed `-score - 0x1E` (`mov eax, 0xffffffe2; sub eax, ecx`) instead of the
reference `abs()` sequence (`cdq / xor / sub / sub 0x1e`), and used signed
`limit / 2` (extra `cdq / sub / sar`) instead of arithmetic `limit >> 1`
(`sar esi, 1`). Reading `g_player->m_reputationScore` directly, using `abs()`
and `limit >> 1` reproduces the reference instruction stream exactly; the row
is now 100.00% (empty diff) and the method left the queue. Naming recheck: the
canonical decorated symbol `?TryBuntInSea@CMainMap@@QAEHXZ` confirms
`BOOL __thiscall CMainMap::TryBuntInSea(void)`, and the reference trace string
`g_logTryBuntInSea` reads `"void CMainMap::TryBuntInSea()"`; no parameter
names exist, so the existing declaration and semantic locals are kept.
Measured after a full rebuild: `.text 0x192aa bytes on both sides`; reccmp
`--nolib` Accuracy 82.66%, Progress 81.83%, Implemented 197/199; `datacmp` 697
variables, 0 issues; `verexp` empty.

## MapSplitToken functional identity and naming recheck (2026-12-23)

REA IDA/Ghidra at `0x10010D80` (`0x10010D80..0x10010DDA`, 90 bytes) confirms
the complete body: reject a null `source`/`out`/`delim` with 0; take
`remaining = strlen(source)`, then run `while (remaining-- != 0)`, copying
`*source` to `*dst` until `*source == *delim`; terminate `*dst`; return
`source + 1` when `remaining > 0`, otherwise `source`. The previous 76.00%
source computed `remaining = strlen(source) - 1` with `if (remaining >= 0)`,
a `do`/`break` loop and a `nextToken` local, which produced `dec ecx; js`, a
duplicated delimiter compare and separate branch epilogues. Writing the
reference's post-decrement count (`int remaining = (int)strlen(source);
while (remaining-- != 0)`), comparing directly against `*delim` and returning
`remaining > 0 ? (char *)(source + 1) : (char *)source` reproduces the
reference instruction stream exactly (empty diff). Naming recheck: the
canonical decorated symbol `?MapSplitToken@@YIPADPBDPAD0@Z` confirms
`char *__fastcall MapSplitToken(const char *source, char *out, const char
*delim)`; no reference string mentions `MapSplitToken` or its parameter
names, so the semantic parameter names are kept. Measured after a full
rebuild: `.text 0x1929a bytes on both sides`; reccmp `--nolib` Accuracy
82.79%, Progress 81.95%, Implemented 197/199; `datacmp` 697 variables, 0
issues; `verexp` empty; annotations lint clean. The row is now 100.00% and
left the queue.

## CScrollBar::UpdateScrollBar functional identity and naming recheck (2026-12-23)

REA IDA/Ghidra at `0x100106A0` (`0x100106A0..0x100107B6`, 278 bytes)
confirms the complete body: compute the visible height and scroll range from
`m_rect`/`m_scrollMin`/`m_scrollMax`, convert range to float with the
divide-by-one guard, convert the page size, compute `avail = height - 40.0f`
and the thumb size clamped to `[1.0f, avail]`, then place the thumb from
`m_scrollPos - m_scrollMin` over the remaining track with the scroll-range
divide-by-one guard, write `m_thumbPos`, and call virtual `SetEnabled` with
`range >= page`. The 75.61% row used literal float constants (emitting local
`__real` constants instead of the reference's `g_zeroFloat`/`g_oneFloat`/
`g_scrollThumbPadding` globals), kept an `int range` local (swapping the range/start
registers `ebx`/`edi`), used `(height - 40.0f)` again in the thumb formula
(swapping the `rangeF`/`avail` frame slots), and ordered `top`/height/range
so the prologue stores differed. Referencing the named globals, declaring
`top` and `height` first, dropping the `int range` local (computing the end
condition from `m_scrollMax - m_scrollMin` as the reference does) and using
`avail` directly in the thumb formula reproduces the reference instruction
stream exactly (empty diff). Naming recheck: the canonical decorated symbol
`?UpdateScrollBar@CScrollBar@@QAEXXZ` confirms
`void __thiscall CScrollBar::UpdateScrollBar(void)`; no parameter list exists
and the semantic local names are kept. Measured after a full rebuild:
`.text 0x1929a bytes on both sides`; reccmp `--nolib` Accuracy 82.91%,
Progress 82.08%, Implemented 197/199; `datacmp` 697 variables, 0 issues;
`verexp` empty. The row is now 100.00% and left the queue.

## CMainMap::Realize functional identity and naming recheck (2026-12-23)

REA IDA at `0x10004350` (`0x10004350..0x100044FE`, 508 bytes plus the SEH
handlers at `0x100044FF..0x1000454C`) confirms the complete body: when
`m_refresh` is set, blit `m_backgroundSurface`, draw islands and anchors, reset
`m_map2d`, blit `m_messageTexture` when `m_messageOpen`, clear `m_refresh` and
set `m_redraw`; when `m_messageDelay == 0 && m_pendingMessage >= 0`, call
`SetMessages(1, m_pendingMessage, m_messages[m_pendingMessage].text)` and clear
`m_pendingMessage`; when `m_redraw`, call `DrawIslandsFlags` if the message is
closed, and when `g_mainMapA->m_messageOpen == 0` copy `m_mapRect`, call
`OffsetRect(&rect, (int)m_mapPosX, (int)m_mapPosY)`, then `MapBlitClipped` with
the computed ship X/Y and sprite-clipped rect; blit with `m_offsetX`/`m_offsetY`,
set `m_redraw`, decrement `m_messageDelay` and return 1; both catch blocks log
`g_logRealize` and rethrow. The 62.17% row used explicit `idx`, `dx`, `dy`,
`shipX` and `shipY` locals, which enlarged the frame (`0x3c` vs `0x28`), moved
the RECT copy to `-0x28`, forced `ebx` for the zero constant and evaluated the
`OffsetRect` and `MapBlitClipped` arguments in declaration order instead of the
reference right-to-left order. Inlining `m_pendingMessage` and the coordinate
expressions directly into the calls, removing the locals, and placing
`return 1;` inside the `try` block (so VC6 omits the trailing trylevel restore)
reproduces the reference instruction stream exactly (empty diff). Added the
missing `GLOBAL` marker for `g_mainMapA` (`0x10055A04`). The row is now 100.00%
and left the queue. Naming recheck: the canonical decorated symbol
`?Realize@CMainMap@@UAEHXZ` confirms `BOOL __thiscall CMainMap::Realize(void)`;
the reference trace string `g_logRealize` reads `"BOOL CMainMap::Realize()"`;
no parameters exist and semantic locals are used. Measured after a full
rebuild: `.text 0x1920a bytes on both sides`; reccmp `--nolib` Accuracy 86.15%,
Progress 84.85%; `datacmp` 703 variables, 0 issues; `verexp` empty; annotations
lint clean.

## MAP_UI_MANAGER::UiDispatch functional identity and naming recheck (2026-12-23)

REA IDA/Ghidra at `0x10011820` (`0x10011820..0x10011A49`, 554 bytes) confirms
the complete body: reject `count <= 0` with 1; clear `pressed` on
`WM_LBUTTONDOWN`; `MapGetCursor`; scan widgets for the first containing rect or
modal widget, then override the hit with `active`, then with `pressed` when
`active < 0 && pressed >= 0 && event != WM_MOUSEMOVE` (two separate `if`
checks); reject when `widgets[0]->m_modal && hit != 0`; call virtual
`ProcessMessage(event, wParam, lParam)` on a valid hit; switch on
`WM_LBUTTONUP` (`pressed = active; active = -1; return 1`) and
`WM_LBUTTONDOWN` (refresh cursor, hit-test, `UiBringToFront`, refresh cursor,
hit-test and set `active`). All named calls and paths are present. The 61.99%
row used `for` loops with a post-loop count compare, an `else if` for
`active`/`pressed`, `if`/`else if` event dispatch, and an `old` temporary in
the button-up path. Switching to `for (;;)` loops with `index = -1` inside the
exhaustion branch, an explicit pointer `p` with `(*p)->m_modal` in the first
scan, separate `if` checks for `active`/`pressed`, array indexing with
`widgets[index]` modal reload in the two `WM_LBUTTONDOWN` scans, and
`switch (event)` with `pressed = active; active = -1; return 1;` reproduces
the reference instruction stream except for one scheduler tie-break: the
reference emits `jle notfound` before the first-scan preheader `mov edi, esi`,
while VC6 schedules `mov edi, esi` before `jle` in this build. The two
instructions are independent (`p = widgets` and `index >= count`), so behavior
is identical; the row reaches 99.51% (204/205 instructions matched) and remains
in the queue as a scheduler residue. Naming recheck: the canonical decorated
symbol `?UiDispatch@MAP_UI_MANAGER@@QAEHHHH@Z` confirms
`int __thiscall MAP_UI_MANAGER::UiDispatch(int, int, int)`; no reference string
mentions `UiDispatch` or its parameter/local names, so semantic names are kept.
Measured after a full rebuild: `.text 0x191fa bytes on both sides`; reccmp
`--nolib` Accuracy 86.41%, Progress 85.54%, Implemented 197/199; `datacmp`
703 variables, 0 issues.

## MAP_UI_MANAGER::UiDispatch compiler tie-break recheck (2026-12-24)

Rechecked the remaining 99.51% row against the VC6 optimizer references
(`MSVC6-decomp/c2/regalloc/score_live_ranges.c`,
`insert_live_range_by_priority.c`, `choose_register_for_live_range.c` and
`build_live_ranges.c`) and probed source shapes with the real MAP compiler
flags in a scratch translation unit. Every shape that makes C2 emit the
reference `jle notfound` before the first-scan pointer init (moving `p =
widgets` behind the `count > 0` branch, or using `widgets[index]` so C2 creates
the pointer induction inside the guard) also makes C2 color the pointer live
range before `index`, yielding the swapped `xor edi,edi; ...; mov ebx,esi`
pair: the resulting 93.66% row matches the reference control flow but not the
register roles. Keeping the explicit pointer before the loop preserves the
reference `ebx` index / `edi` pointer split (all 204 other instructions match)
but C2 schedules `mov edi,esi` before `jle`. Tested declaration/name/scope
changes (which the `/Od` frame-order probe says can affect only frame-slot
buckets), loop forms (`for(;;)`, `while`, `for(;cond;)`, `do/while`), single
`index = -1` normalisation after the loop, conditional pointer init, pointer
alias/const, and pointer recomputation; none produced both the reference
branch order and register split without changing another instruction or the
count<=0 semantics. The clean baseline source is kept unchanged; the row stays
at 99.51% (204/205 instructions, one independent `jle`/`mov` scheduler
tie-break) as a documented residue. Measured after a full rebuild: `.text
0x191fa bytes on both sides`; reccmp `--nolib` Accuracy 86.27%, Progress
84.54%, Implemented 97.99% (195/199); `datacmp` 703 variables, 0 issues.

## CMainMap::WaitForTime functional identity (2026-12-25)

REA IDA `0x10004630` (635 bytes plus the SEH handlers) and the reconstructed
source are functionally identical: reject when `g_player` is null or an
open message has type != 7; compute `deltaRate`, advance `m_timeFactor`, clamp
it to 300 when above `g_designHalfHeight`, update `g_timeRate`;
`SetMessages(1, 7, m_messages[7].text)` when the message is closed and
`m_currentAnchor >= 0`; clear the anchor on island `-2` (date part 18) or `-1`
(date part 6), and when a positive island's `m_anchorExpireDay` matches date
part 3 (calling `SetMessages(0, 0, 0)`, setting `m_currentAnchor = -1` and
`DrawAnchors`); finally wrap the ship coordinates and call
`MapSailAndEvent(DeltaTime, x, y)`. Both catch blocks log
`g_logWaitForTime` and rethrow. The reference C1XX reads
`m_anchors[m_currentAnchor].island` directly (no ternary): for
`m_currentAnchor == -1` the indexed address lands on `m_spriteCount`, which
immediately precedes `m_anchors` at the same `MAP_ANCHOR::island` offset
(`0x31F3C`). Matching source-shape fixes: write the time advance directly to
`m_timeFactor` with the comparison as `m_timeFactor > g_designHalfHeight`
(removing the stack copy), use the nested `island != -2` / inner `island == -1`
condition with the `-2` date check in `else` (restores the reference branch
layout), scale `rate` as `g_anchorTimeRate * (deltaRate * m_timeFactor)`
(restores the reference x87 operand order), and name the coordinate locals in
symmetric X/Y pairs so the C1XX name-hash buckets reproduce the reference frame
slots (`worldPositionY` bucket 0 / `deltaRate` bucket 0 / `tileGridX` bucket 14
/ `worldPositionX` bucket 15 / `tileGridY` bucket 15 at
`-0x14/-0x18/-0x1C/-0x20/-0x24`). The row
now reaches 100.00% effective (raw numeric matching 97.52%): only the two
commutative x87 operand-order pairs at `0x100047B5` and `0x100047CB` remain
(`fld m_shipX; fmul g_cellGridScale` in the reference versus the C2
symbol-id-hash tie-break `fld g_cellGridScale; fmul m_shipX` in our build),
the same compiler residue documented for `CMainMap::Init` above; all calls,
branches, frame slots and remaining instructions match exactly. Naming recheck:
the canonical decorated symbol `?WaitForTime@CMainMap@@QAEXK@Z` matches
`void __thiscall CMainMap::WaitForTime(DWORD)` and the reference trace string
`g_logWaitForTime` reads `"void CMainMap::WaitForTime(DWORD DeltaTime)"`;
semantic local names are kept. Measured after a full rebuild: `.text 0x1919a
bytes on both sides`; reccmp `--nolib` Accuracy **88.16%**, Progress **86.39%**;
`datacmp` 731 variables, 0 issues; `verexp` empty; annotations lint clean.

## MapClipScreenRects functional identity and matching closure (2026-12-25)

REA IDA at `0x10010DE0` (`0x10010DE0..0x10010F2F`, 335 bytes) confirms the
complete body: derive `screenWidth`/`screenHeight` from the screen base size,
scale and round bias; compute `dstLeft`, `dstTop`, `width` and `height` from
the destination rect, compute `scaleX`/`scaleY` from the width/height and the
source extents, then clip left, top, right and bottom against the screen bounds
and map each clipped destination edge back to its source edge. The reference
keeps `dstLeft` in `edx`, `dstTop` in `ecx`, `width` in `ebx` and `height` in
`ebp`, and caches the four source edges in compiler temps rather than source
locals. Source-shape fixes: drop the `srcLeft`/`srcTop`/`srcRight`/`srcBottom`
locals and read `src->left`/`top`/`right`/`bottom` directly in the scale and
clip expressions; express `width` and `height` as
`dst->right - dst->left` and `dst->bottom - dst->top` (not via the `dstLeft`/
`dstTop` locals); keep `width`/`height` locals in the scale numerators; and
write the scale base expressions as `g_screenBaseWidth * g_scaleX` /
`g_screenBaseHeight * g_scaleY` to match the reference x87 load order. These
choices reproduce the reference frame slots, register allocation and exact
104-instruction body; the row is 100.00% with an empty diff and left the queue.
Naming recheck: the canonical decorated symbol
`?MapClipScreenRects@@YIXPAUtagRECT@@0@Z` confirms
`void __fastcall MapClipScreenRects(RECT *, RECT *)`; no reference string
mentions the function or its locals, so the semantic names are kept. Measured
after a full rebuild: `.text 0x1919a bytes on both sides`; reccmp `--nolib`
Accuracy **88.35%**, Progress **86.58%**, Implemented **97.99% (195 / 199)**;
`datacmp` 731 variables, 0 issues; annotations lint clean.

## CMainMap::MapSailAndEvent functional identity and register residue (2026-12-26)

REA IDA at `0x10005640` (`0x10005640..0x10006420`) confirms the complete body:
update `m_prevHour` from `g_player->m_time.dateParts[2]`; early-return when
`m_pendingMessage >= 0` (storing last-sail coordinates); scan islands with the
cell-centre helper, closest-distance tracking, `1 / distSq` density sum and
clamp; compute `randInterval` with the game-info multipliers; count occupied
pattern cells; apply the `TryBuntInSea` and hour-15 message branches; handle
the armada/fleet hourly branches with `ProcessPattern`, fleet-pattern clear and
`SetMessages`; trigger events on the timer/pattern check, select a nation,
compute thresholds/rolls, `CalculateOurEnemyHP`, `GetWar`, sounds and event
templates; then update messages, anchor reset/`DrawAnchors`, event timer and
last event type, and store last-sail coordinates. Both catches log
`g_logMapSailAndEvent` (the `int` catch also logs `e`) and rethrow. All calls,
branches, handlers and call ordering are present; the source uses the named
local hash placement (`textBuf`/`formatLine`/`source`/`stageText`/`msgText`,
`fleetIndex`, `previousHour`, `currentPos`, `shipsFound`, `nearIslandIndex`,
`closestDistSq`, `sumDensity`, `patternLayer`, `ourHitPoints`, `adversaryHP`,
`cell`, `gridPos`, `distSq`, `randInterval`, `intervalMultiplier`, `initial`,
`nationIndex`, `pattern`, `patternNum`, `eventType`, `shipTotal`, `pickedIdx`,
`layerIndex`, `threshold`, `roll`, `relations`, `e`), and the `try` scope
frame layout matches the reference at `-0x14..-0x594` with frame `0x5e4`.
The cell-centre temporary is now constructed as a `MapCellPosition`
temporary (`CVECTOR gridPos = MapCellPosition(cell);`) whose constructor
fills x/y/z in source order. That emits the reference instructions with the
parse-time CVECTOR temp at `-0x5AC..-0x5A4`, operator- copy at
`-0x5B8..-0x5B0`, throw object at `-0x5BC`, and difference temp at
`-0x5C8..-0x5C0`; the earlier out-parameter helper put its inlined local after
the operator- and throw temps and shifted the same instructions. All 928
instructions of the body now match the reference in order, operands and stack
offsets except the fleet-branch zero register below.

Remaining difference is one VC6 constant-candidate/register-coloring tie-break
in the fleet hourly branch. The reference materializes the zero once in
callee-saved `edi` (`xor edi,edi; mov m_eventType,edi; mov m_savedState[6],edi`)
and reuses it at the later `ProcessPattern(0, ...)` call (`push edi`); our
build colors that shared zero candidate as `eax` for the two stores and
rematerializes the call argument as immediate `push 0`, making the call one
byte longer and shifting three dependent branch displacements by one byte.
MSVC6-decomp evidence: `promote_immediates_to_candidates` and
`make_constant_candidate_operand` share immediate constant candidates via the
value hash, `handle_unprofitable_live_range` / `split_constant_range_at_blocks`
split or demote them, and `choose_register_for_live_range` colors the split
piece; the reference zero candidate spans from the two stores through the
do-while loop and intervening calls to `ProcessPattern`, forcing a
callee-saved register (`ebx` is `this`, `esi` is live in the loop, leaving
`edi`), while our build splits/rematerializes it in `eax`. Probed source
variants that preserve the 928-instruction stream (literal spellings/types,
casts, chain assignments, const/static/enum/inline zero helpers, nested
conditions, loop syntaxes, helper/struct names/orders/signatures, local and
member field types, declaration scopes, and added no-op casts) either keep
`eax`/`push 0` or change instruction bytes or the frame; changing later literal
constants or the loop to `while` flips to `edi` only by changing emitted
instructions, so it is not a valid match. The residue is a compiler
register-color tie-break, not missing behavior.

Re-verified after a full MAP rebuild (2026-12-27): `.text 0x1922a bytes on
both sides` (analysis/accepted parity clean); reccmp `--nolib` on the row
**99.14% matching** (0.991379, 3 diff blocks: the fleet `eax`/`edi` store
pair, `push 0`/`push edi`, and the resulting shifted jump displacements),
overall Accuracy **99.29%**, Progress **97.79%**, Implemented **98.49%
(196 / 199)**; `datacmp` 749 variables / 0 issues, `verexp` empty.
Additional clean source-shape probes (expression/cast/loop forms, declaration
order, field/local types, helper shapes) either canonicalize to the same IL or
change emitted instructions while cascading register allocation across the
function, so the clean source is retained. The row remains below 100% and is
marked `done` in the method queue.

## MAP_PATH::ResolveApp functional identity and exact match (2026-12-27)

REA IDA disassembly `0x1000E680` (624 bytes) and the reconstructed source are
functionally identical: clear `destination`, find the first `@` marker with
`MapFindToken`, then loop `strncat(destination, segment, cursor - segment - 1)`,
split the token with the file-local `SplitTemplateToken` helper (null guards,
`remaining--` scan against `g_appDelimiter`, `remaining > 0 ? source + 1 :
source`), assign `segment = next`, read
`GetPrivateProfileStringA(app, keyName, g_empty1, returned, 0x400, m_path)`,
call `ResolveTemplate(returned)` and `ResolveApp(app, returned)`, expand `$`
from `m_language` into `expanded`, copy back with
`strcpy(returned, expanded)`, append to `destination`, look up the next `@` via
`MapFindToken(next, g_appTokenEnd)`, append the trailing `segment`, and finish
with the inlined `strcpy(source, destination)`.

The row is now **100.00% matching** with an empty diff and the full 221
instruction reference body. The previous 83.60% residue was the VC6 `/Og`
live-range allocation tie between `this` and `next` (`this` spilled, `next` in
`ebx`, and copy propagation of the tail `segment` use to `next`). Using the
reference `TWN_PATH::ResolveApp` expansion-loop shape fixes both: the
`for (unsigned int in = 0; in < strlen(returned) + 1; ++in)` loop writes
`expanded[out] = 0` in each branch and contains the no-op invariant
`next = segment;` at loop entry; C2 eliminates the invariant store while
anchoring the post-loop tail comparison to `segment`. C2 then keeps `this` in
`ebx`, spills `next` and `segment` to the two scalar slots, and emits the
reference prologue, loop branches, shared epilogue and instruction stream
exactly. Naming recheck: no reference MAP DLL string mentions `ResolveApp`,
`MAP_PATH`, `SplitTemplateToken`, `segment`, `next` or the local buffer names;
the canonical decorated symbol `?ResolveApp@MAP_PATH@@QAEXPBDPAD@Z` confirms
`void __thiscall MAP_PATH::ResolveApp(const char *, char *)`, so the semantic
names are retained.

Measured after a full rebuild: accepted/analysis `.text` parity `0x1912a
bytes`; reccmp `--nolib` on the row **100.00% matching**, overall Accuracy
**99.71%**, Progress **99.71%**, Implemented **100.00% (199 / 199)**; `datacmp`
749 variables / 0 issues; `verexp` empty; reports regenerated. The row left the
method queue.

## CMainMap::EditMessagesCallback functional identity and register residue (2026-12-25)

REA IDA disassembly `0x10009480` (643 bytes, body `0x10009480..0x100096ac`
plus both catch funclets) confirms the complete body: request redraw, copy
`m_messageRect` into a local `RECT`, copy `e->m_rect` into
`g_messageEditRect`, blit `g_mapMessageTexture2`, compute the dead
`m_maskedText`/`m_text` pointer (`m_mode == 1`), compute `top`, the visible
line block from `min(m_lineCount, m_visibleLines) * m_lineHeight` and the
bottom padding from `(m_rect.bottom - top - block) * g_half`, then loop over
`m_topLine .. m_topLine + m_visibleLines`, skip `i >= m_lineCount`, copy each
`m_lines[i]` text into the 256-byte stack buffer with `strncpy`, terminate it,
and call `MapDrawText` at the half-width/half-height centre with the line
height offset plus bottom padding and top; finally `Update` buttons
`4,5,6,11,12,7,8`. Both catch handlers log unconditionally and rethrow; the
previous source wrapped both `AppendTrace` calls in `if (g_log)` guards that
the reference does not have. Reference stack frame is `0x148`; local names
were chosen for C1XX name-hash buckets so the frame slots match:
`rc` (2; V3 `rect` 1 preserves the slot order) at `-0x20`, `text[256]` (8) at `-0x120`, `sourceText` (8, declared
before `text`) at `-0x124`, `i` (9) at `-0x128`, `top` (12) at `-0x12c`,
`textBlock` (13) at `-0x130`, `mapOwner` (14) at `-0x134`, `bottom` (15) at
`-0x138`, catch `e` at `-0x13c`, throw temp at `-0x140`, and the C2 cast/CSE
temps at `-0x14c/-0x150/-0x154`. Added the missing `GLOBAL` marker
`g_messageEditRect` at `0x10020720`, which resolved the four `<OFFSET>`
operands in this body.

Remaining residue is a C2 `/Og` local-register rotation/conflict tie:
the reference starts the post-Cast region with `mov ecx, [esi+0x10]` and
cycles scratch registers (`ecx/edx/eax`), ending the `MapDrawText` argument
setup with `mov eax, [g_font]` (the 5-byte accumulator `A1` form); our build
starts with `mov edx, [esi+0x10]`, cycles the same temporary roles shifted
(`edx/ecx/eax`), and ends with `mov edx, [g_font]` (6-byte `8B 15`), which
also shifts the two loop jump displacements by one byte (`jge 0xb2/jmp -0xcc`
vs reference `jge 0xb1/jmp -0xcb`). The 148-instruction body, all mnemonics,
operands, stack slots and control flow match; only register selection (and
the resulting one-byte encoding/offset difference) remains. Probes with
declaration/operand order, casts, expression grouping, prototype/header field
types, loop scope forms, and compiler sub-flags all kept the same clean
allocation phase; shifting a statement before `top` changes the emitted
instruction order, not the reference shape. Naming recheck: canonical symbol
`?EditMessagesCallback@CMainMap@@SIXPAVCEdit@@PAD@Z` and reference trace string
`g_logEditMessagesCallback` read
`"void CMainMap::EditMessagesCallback(CEdit *e, char *Temp)"`, confirming the
`static __fastcall` signature and `e`/`Temp` parameter names; locals retain
semantic names.

Measured after a full rebuild: `.text 0x1923a bytes on both sides`; reccmp
`--nolib` on the row **62.84% matching** (0.628378; effective false because
of the one-byte jump displacement), overall Accuracy **90.53%**, Progress
**88.71%**, Implemented **97.99% (195 / 199)**; `datacmp` 737 variables /
0 issues; `verexp` empty; vtables 9/9 100%; annotations lint clean. The row
remains below 100% and is marked `done` in the method queue.

## MAP_2D::AttachEditBoxButtons functional identity and exact match (2026-12-25)

REA IDA disassembly `0x1000f190` (377 bytes) confirms the complete body: null
`edit` guard, `m_widgets[0..m_widgetCount]` scan, two `CButton` creations with
id 0/`upRect` then 1/`downRect`, `flags | 0x10`, `Setup` with the empty
callback and `edit` as user data, failure cleanup (`~CControl` + `operator
delete` then null result), widget registration with `m_type = 0`, `edit`
scroll pointer stores at `+0x19C`/`+0x1A0`, and unconditional virtual
`SetWidth(60)` calls. Mirroring the `Menu2D`/`Ransack2D` null-first source
shape (`if (!createdUp) { up = 0; } else { ... }` with distinct result
pointers) reproduces the reference `esi`=`this`, `edi`=created button and
`ecx`=result roles, the three tail-duplicated `store + SetWidth` paths and
the shared first-button tail. The callback was changed from a translation-unit
`static` two-argument helper to a non-static `__fastcall` one-argument stub
like the sibling modules so `/Gy`/`/OPT:ICF` folds it with
`MAP_PATH::~MAP_PATH` at the reference target address.

Naming recheck: the decorated symbol
`?AttachEditBoxButtons@MAP_2D@@QAEXPAVCScrollBar@@PAUtagRECT@@1HH@Z` confirms
`void __thiscall MAP_2D::AttachEditBoxButtons(CScrollBar *, RECT *, RECT *, int,
int)`. No reference MAP DLL string contains `AttachEditBoxButtons`,
`MapScrollNullCallback`, `upRect` or `downRect`; semantic names are retained.

Re-measured after a full rebuild: `.text 0x1931a bytes on both sides`; reccmp
`--nolib` target row **100.00% matching** (0x1000f190), overall Accuracy
**92.17%**, Progress **90.32%**, Implemented **97.99% (195 / 199)**;
`datacmp` 737 variables / 0 issues; `verexp` empty; annotations lint clean.
`method_queue.py refresh` drops the row from the queue.

## CMainMap::GetShipType(BOOL, long, long) functional identity and exact match (2026-12-26)

REA IDA disassembly `0x10004E60` (281 bytes, body `0x10004E60..0x10004F78`
with the two catch funclets at `0x10004F2C`/`0x10004F60`) confirms the complete
body: seed `shipClass` with `max_class + rand() % (min_class - max_class + 1)`,
loop while `shipIndex < 0` calling the two-argument overload with
`(merchant, shipClass)`, stop at 64 attempts (`attempts >= 64` break), then scan
`g_worldData.m_ships[0..m_shipCount)` for the found class and return its index
or `shipIndex`. The reference catch handlers log unconditionally and rethrow;
the previous source wrapped both `AppendTrace` calls in `if (g_log)` guards
that the reference does not have. The same unconditional catch shape was
applied to the sibling `GetShipType(BOOL, long)` body at `0x10004F80`, whose
catch at `0x10005079` also has no null guard; its main body remains 100.00%.

Reproducing the reference instruction stream required the `while`/`break` +
post-loop `if (shipIndex < 0)` source shape (instead of returning `result`
inside the loop), declaring `attempts = 0` and `shipIndex = -1` before the
`rand()` seed, and naming the locals for the `/Od` C1XX name-hash buckets:
`attempts` (4) at `-0x14`, `shipClass` (7) at `-0x18`, `shipIndex` (11) at
`-0x1c`, inner loop `i` (9) at `-0x20`. The final 88.31% residue was C2
register-colouring swapping the two parameter homes (`min_class` was in `ebx`
and `max_class` in `edi`, against the reference `min_class` in `edi` and
`max_class` in `ebx`, with `shipClass` in `esi` on both sides). Writing the
same loop update as the natural `if (shipClass > min_class) shipClass =
max_class; else if (shipClass < max_class) shipClass = min_class; ++attempts;`
keeps the reference instruction stream (VC6 still tail-duplicates the shared
`++attempts` onto both loop paths) while shifting the live-range priority so
C2 chooses `edi` for `min_class` and `ebx` for `max_class` exactly as in the
reference. The row is now **100.00% matching** with an empty diff and left the
method queue.

Naming recheck: the decorated symbol `?GetShipType@CMainMap@@QAEJHJJ@Z` confirms
`long __thiscall CMainMap::GetShipType(int, long, long)` (`BOOL` as `int`), and
the reference trace string `g_logGetShipTypeByClassRange` reads
`"long CMainMap::GetShipType(BOOL merchant, long min_class, long max_class)"`;
the canonical parameter names and signature are retained.

Measured after a full rebuild: `.text 0x1926a bytes on both sides` (accepted
and analysis parity); reccmp `--nolib` on the row **100.00% matching**, overall
Accuracy **99.57%**, Progress **98.07%**, Implemented **98.49% (196 / 199)**;
`datacmp` 749 variables / 0 issues. `method_queue.py refresh --matching` drops
the row from the queue.

## CMainMap::DrawIslandsFlags functional identity and exact match (2026-12-25)

REA IDA/Ghidra disassembly `0x10008390` (`0x10008390..0x1000852e`, 415 bytes,
catch funclets at `0x1000852f`/`0x10008563`) confirms the complete body: copy
`m_mapRect` to a local, offset it by `(int)m_mapShiftX/Y`, blit `m_mapCloseImage`
with `MapBlitRectAt(..., (int)m_mapPosX, (int)m_mapPosY, 0)`; then for every
active island with `nation >= 0`, load `flagX`/`flagY`, compute the flag texture
index as unsigned
`((unsigned)g_flagCounts[nation] >> 8) % (unsigned)g_flagMissing[nation]`
(no zero guard), copy `m_mapRect`, offset it by `(int)m_mapPosX/Y`, and call
`MapBlitClipped` with `g_flagTextures[flagIndex + nation * 10]` and
`(int)((float)flagX - m_mapShiftX + m_mapPosX)`,
`(int)((float)flagY - m_mapShiftY + m_mapPosY)`. Both catch blocks call
`g_log->AppendTrace` unconditionally (the reference has no `if (g_log)` null
check; funclets `0x1000852f` and `0x10008563` load `g_log` and immediately
dispatch the virtual call) and rethrow. Removing the guards restored the two
catch funclets to the reference instruction stream.

The previous 37.40% source declared the loop-body locals inside the loop block,
declared `int nation`, guarded the modulo with `if (missing != 0)` (the reference
unconditionally uses unsigned `shr`/`div`), and precomputed `dx`/`dy` temporaries.
Hoisting the locals into the `try` block, keeping the unsigned modulo inline,
indexing `m_islands[index]` directly instead of through a pointer local, and
inlining the `dx`/`dy` expressions into the call restores the reference
instruction stream. The remaining stack-slot permutation was resolved by the
`/Od` C1XX name-hash frame order: the semantic local names hash to ascending
buckets `yPos` 2, `flagX` 5, `flagImageRect` 6, `dstRect` 9, `index` 12,
`flagVariant` 13, reproducing the reference slots `flagY -0x14`, `flagX -0x18`,
`flagRect -0x28..-0x1c`, `rc -0x38..-0x2c`, `i -0x3c`, `flagIndex -0x40`.

Naming recheck: the canonical symbol `?DrawIslandsFlags@CMainMap@@QAEXXZ` and
reference string `"void CMainMap::DrawIslandsFlags()"` confirm the method; no
reference string names the locals, so their semantic names are retained.

Re-measured after a full rebuild: reccmp `--nolib` row **100.00% matching**
(0x10008390, recomp 0x10006aa0); overall Accuracy **99.32%**, Progress
**97.82%**, Implemented **98.49% (196 / 199)**. `method_queue.py refresh`
drops the row from the queue.

## MapBlitRectAt functional identity and exact match (2026-12-25)

REA IDA at `0x10011340` (`0x10011340..0x100113bf`, 127 bytes) confirms the
complete body: require `surface >= -2` and `image >= 0`, copy `*rect` into a
local `RECT dst`, replace its left/top with zero while preserving the original
left/top for the width and height deltas, offset the rectangle by `(dx, dy)`,
clip it against the screen with `MapClipScreenRects(rect, &dst)`, and call
`g_blitApi2d->DrawSpriteBlend(0, surface, image, &dst, rect, flag)`.

The previous 36.73% row computed the deltas directly from `rect` into separate
fields of a default-constructed `dst`. That kept `surface`/`image` in
`ebx`/`edi` and omitted the reference's temporary rect-pointer copy. Sourcing
`RECT dst = *rect` and saving its original left/top into semantic locals
(`left`/`top`) before zeroing them makes VC6 allocate `ebp`/`ebx` for
`surface`/`image`, keep `rect` in `esi` with the `edi` field-read copy, reuse
`eax` for both zero stores, and emit the reference load/subtract/store order
and `OffsetRect` argument sequence exactly. The row is now 100.00% with an
empty diff and left the queue. Naming recheck: the canonical decorated symbol
`?MapBlitRectAt@@YIXHHPAUtagRECT@@HHH@Z` confirms
`void __fastcall MapBlitRectAt(int surface, int image, RECT *rect, int dx, int dy, int flag)`;
no reference string mentions the helper or its parameters/locals, so the
semantic names are kept. Measured after a full rebuild:
`.text 0x1925a bytes on both sides`; reccmp `--nolib` row **100.00%**, Accuracy
**94.89%**, Progress **92.98%**, Implemented **97.99% (195 / 199)**; `datacmp`
738 variables, 0 issues; analysis parity clean; annotations lint clean.

## `MAP_FONT::BlendSurfaces` exact match (2026-12-25)

- Functional identity checked against REA IDA/Ghidra disassembly `0x1000f870`
  (659 bytes): `LockSprite` source/destination, `GetSpriteRect` byte pitches,
  flipped-screen 565 vs 555 shift/mask and `m_avgR/G/B` fill-color selection,
  then the two-row 16-bit lane blend loop (`(p0 | p1) != 0`, fill zero 16-bit
  lanes, low/high/green channel averages, two source rows per destination row)
  and both `UnlockSprite` calls. The body is byte-for-byte the same hand-written
  pixel-loop assembly as the sibling `BlendSurfaces` bodies
  (`INTRODUCTION`, `MENU`, `TOWN`, `RANSACK`, `STATUS`), differing only in the
  global addresses; the fill-color C part now uses the same `if (!m_hasAvg)`
  branch form as the approved sibling implementations and the pixel loop is the
  reference-matching `__asm` block under the **user-approved 2026-12-25**
  inline-assembly exception (see `AGENTS.md` rule 4). No `#pragma optimize` is
  needed because inline assembly itself disables `/Oy` frame-pointer omission
  and reproduces the reference EBP frame, register allocation and spills.
- Added the missing `GLOBAL` markers for the eleven blend globals
  (`g_blendP0`, `g_blendSrcPitch`, `g_blendMask`, `g_blendDstPitch`,
  `g_blendWidth`, `g_blendP1`, `g_blendHeight`, `g_blendCol`, `g_blendShift`,
  `g_blendRow`, `g_blendAverage`) at `0x10055A4C`..`0x10055A8C` in
  `reccmp/annotations/MAP.cpp`, resolving the previously unresolved `<OFFSET>`
  operands in this row.
- `MAP_FONT::BlendSurfaces` is now **100.00%** and drops out of the method
  queue; re-measured after a full MAP rebuild: `.text 0x191fa bytes on both
  sides`; reccmp `--nolib` Accuracy **95.55%**, Progress **93.63%**,
  Implemented **97.99% (195 / 199)**; `datacmp` 749 variables / 0 issues;
  `verexp` empty; annotations lint clean. `reccmp-vtable` finds 9 tables with
  the same 7 pre-existing folded empty-stub naming mismatches as the HEAD
  baseline (verified unchanged with the previous `4_font.cpp` source); this row
  touches no vtable.
- Naming recheck: decorated symbol `?BlendSurfaces@MAP_FONT@@QAEXHH@Z`
  confirms the two `int` surface parameters; no reference MAP DLL string
  mentions the method or its local names, so the semantic names are retained.

## CMainMap::ShowCell functional identity and exact match (2026-12-25)

REA IDA disassembly `0x10003BF0` (`0x10003BF0..0x10003DEC`, 588 bytes incl.
SEH prologue and both catch funclets) confirms the complete body: `GetSpriteRect`,
early `return 0` when `flag == 0 && m_cells[x][y] != 0`, mark the cell, compute
the destination sprite start from `g_mapCellWidth`/`g_mapCellHeight`, lock the
sprite and `m_mapOpenImage`, show the two `MessageBoxA` lock-failure errors,
then compose the sprite over the map surface: `(*dst & 0xFFFFFF) |
(min((src >> 24) + (*dst >> 24), 0xFF) << 24)`. Both catch handlers log through
`g_log` unconditionally (`int` also logs the exception value) and rethrow.

The previous source had no `try`/`catch`, so the SEH prologue, catch funclets
and string references were missing, and it used untransposed loop bounds.
The reference loop actually iterates `scanLine < rect.right` and
`srcColumn < rect.bottom` while indexing the source with `rect.right` as its row
stride; this original defect is preserved verbatim (see
`docs/original-engine-bugs.md` entry 21). Moving all try-scope declarations to
the top of the `try` block, naming them with semantic `/Od` name-hash bucket
order (`readPos`, `lineOffset`, `topY`, `dstPixels`, `imagePixels`, `destWidth`,
`inputWidth`, `scanLine`, `mapX`, `srcColumn`, `destXPos`, `colorPtr` before
`resultAlpha`, `dy`), and using the reference expression shapes
(`srcColumn + mapX`, `scanLine + topY`, `srcColumn + lineOffset + mapX`, and
the ternary alpha clamp) reproduces every instruction and stack slot with an
empty diff. The row is now **100.00%** and
left the queue.

Naming recheck: the canonical symbol `?ShowCell@CMainMap@@QAEHJJJJ@Z` and the
reference trace string `"BOOL CMainMap::ShowCell(long x, long y, long flag,
long sprite)"` confirm the four parameters `x`, `y`, `flag`, `sprite`; no
reference MAP DLL string names the locals, so their semantic names are kept.

Measured after a full MAP rebuild: `.text 0x1925a bytes on both sides`; reccmp
`--nolib` row **100.00%**; Accuracy **95.92%**, Progress **94.96%**, Implemented
**98.99% (197 / 199)**; `datacmp` 749 variables / 0 issues; analysis parity
clean; annotations lint clean.

## CMainMap::DrawAnchors functional identity and exact match (2026-12-26)

REA IDA `0x100081F0` (`0x100081F0..0x1000838E`, 412 bytes including both EH
catch funclets) confirms the complete body: early-return when
`m_editAnchor->m_enabled` is zero; copy `m_editAnchor->m_rect` into a local
`RECT` (used for the current-anchor highlight); `MapBlitScaled` the background
behind `m_editAnchor->m_rect`; measure `g_anchorListMeasureChars` ("WICKED")
with `g_font->MeasureText` into uninitialized `drawWidth`/`drawHeight`; walk
`i < m_anchorCount`, computing `y = linePos * drawHeight + edit rect top` and
`x = edit rect left`; on `i == m_currentAnchor` fill the highlight rect
(left = edit rect left, right = edit rect right, top = y, bottom = y +
drawHeight) and `MapBlitRect` `g_highlightTexture`; call `MapDrawText` with
`g_anchorListTextFormat` ("%s") and `m_anchors[i].pos`, then `++linePos`;
finally set `m_redraw = 1`. Both catch blocks log through `g_log` (int also logs
`e`) and rethrow.

The earlier 33.18%/38.05% row declared a cached `edit` local, initialized
`outWidth`/`outHeight` to zero, declared the highlight `RECT` only inside the
branch with statement-local fields, and wrapped the body in `if
(m_editAnchor->m_enabled)`. Reference checks show direct `m_editAnchor->`
accesses (reloaded across calls), uninitialized measure outputs, the highlight
`RECT` initialized before `MapBlitScaled` and written left/right/top/bottom,
and the early `if (!m_editAnchor->m_enabled) return;` form (the false path
jumps past the EH state reset at `0x10008327`, to `0x1000832E`). Semantic
name-hash bucket ordering (`highlightBox` 3, `linePos` 7, `i` 9, `drawWidth`
10, `drawHeight` 11; loop-scope `x` 8, `y` 9) restores every `/Od` frame slot.
The row is now **100.00%** with an empty diff and left the queue.

Naming recheck: the canonical symbol `?DrawAnchors@CMainMap@@QAEXXZ` and the
reference trace string `g_logDrawAnchors` ("void CMainMap::DrawAnchors()")
confirm the method name and void/no-argument signature; no reference string
names the locals, so the semantic names are kept.

Measured after a full MAP rebuild: `.text 0x1927a bytes on both sides`; reccmp
`--nolib` row **100.00%**; Accuracy **96.26%**, Progress **95.29%**, Implemented
**98.99% (197 / 199)**; `datacmp` 749 variables / 0 issues; `verexp` empty;
analysis parity clean; annotations lint clean. `reccmp-vtable` still reports the
same 3 pre-existing folded empty-stub table naming mismatches (unchanged
baseline); this row touches no vtable.

## CMainMap::UpdateIslandsLayer functional identity and exact match (2026-12-26)

REA IDA at `0x10002a00` (`0x10002a00..0x10002b9f`, 415 bytes including both
EH catch funclets) confirms the complete body: compute `halfWidth =
m_patternWidth / 2` and `halfRowSpan = m_patternHeight / 2`; walk
`island = 0 .. m_islandCount - 1`, skip negative `m_islands[island].mapCell`,
derive the cell row and column from one signed quotient (`row = cell / 20`,
`col = cell - row * 20`), iterate the `2*halfRowSpan+1` by `2*halfWidth+1`
neighborhood around that cell clamped to `20 x 15`, choose pattern `0` when
`m_islands[island].nation < 0` else `m_patternIsland[row - cellRow +
halfRowSpan][col - mapCol + halfWidth]`, and when nonzero write it to
`m_patterns[4][col][rowLoop]`. Both catches log unconditionally through
`g_log` (int logs the exception value first) and rethrow.

Source-shape fixes: replace the separate `cell / 20` and `cell % 20`
expressions (real `idiv`, separate spills) with the shared quotient/remainder
pair `col = cell - row * 20`, use `m_islands[island].mapCell` directly instead
of a named `cell` local (removes the extra `0x34` frame slot and the spill
store), hoist all locals to the try scope, and choose semantic `/Od` name-hash
bucket-ordered names (`col` 0, `rowLoop` 1, `island` 3, `halfWidth` 3 with
`island` declared newer, `halfRowSpan` 4, `cellRow` 6, `mapCol` 7, `pattern`
11) so the frame is the reference `0x30` with slots `-0x14..-0x30` in the
reference order. The row is now **100.00%** with an empty diff and left the
queue.

Naming recheck: the canonical symbol `?UpdateIslandsLayer@CMainMap@@QAEXXZ`
confirms `void __thiscall CMainMap::UpdateIslandsLayer()`, and the reference
trace string `g_logUpdateIslandsLayer` reads `"void
CMainMap::UpdateIslandsLayer()"`; no reference MAP string names the locals, so
the semantic names are kept.

Measured after a full MAP rebuild: `.text 0x1926a bytes on both sides`; reccmp
`--nolib` row **100.00%**; Accuracy **96.60%**, Progress **95.63%**,
Implemented **98.99% (197 / 199)**; `datacmp` 749 variables / 0 issues;
`verexp` empty; analysis parity clean.

## CMainMap::ShowIslandCell functional identity and exact match (2026-12-26)

REA IDA disassembly `0x100039B0` (`0x100039B0..0x10003B93` plus the two
catch funclets at `0x10003B96..`, 563 bytes) confirms the complete body:
`GetSpriteRect`, early `return 0` when `flag == 0 && m_cells[x][y] != 0`,
mark the cell, compute `startX = x - rect.right / 2` and
`startY = y - rect.bottom / 2`, lock the sprite and `m_mapOpenImage`, show the
two `MessageBoxA` lock-failure errors, then compose the sprite over the map
surface: `(*dst & 0xFFFFFF) | (min((src >> 24) + (*dst >> 24), 0xFF) << 24)`.
Both catch handlers log through `g_log` unconditionally (`int` also logs
the exception value) and rethrow. The outer loop iterates `rect.right` and the
inner loop `rect.bottom` while the source stride advances by `rect.right`, the
same transposed-bounds original defect as `ShowCell` (preserved verbatim per
`docs/original-engine-bugs.md` entry 21).

The previous 30.38% source had no `try`/`catch` so the SEH prologue, catch
funclets and trace-string references were missing, and it used untransposed
loop bounds. Mirroring the verified `ShowCell` source shape (try-scope locals
in reference `/Od` name-hash order: `readPos`, `lineOffset`, `topY`,
`dstPixels`, `imagePixels`, `destWidth`, `inputWidth`, `scanLine`,
`mapX`, `srcColumn`, `destXPos`, `colorPtr`, `resultAlpha`, `dy`;
reference expression shapes and ternary alpha clamp) reproduces every
instruction and stack slot with an empty diff. The row is now **100.00%** and
left the queue.

Naming recheck: the canonical symbol `?ShowIslandCell@CMainMap@@QAEHJJJJ@Z`
and the reference trace string `"BOOL CMainMap::ShowIslandCell(long x, long y,
long flag, long sprite)"` confirm the four parameters `x`, `y`, `flag`,
`sprite`; no reference MAP DLL string names the locals, so their semantic
names are kept.

Measured after a full MAP rebuild: `.text 0x192ca bytes on both sides`; reccmp
`--nolib` row **100.00%**; Accuracy **97.66%**, Progress **97.17%**,
Implemented **99.50% (198 / 199)**; `datacmp` 749 variables / 0 issues;
`verexp` empty; analysis parity clean; annotations lint clean.

## MAP_2D::~MAP_2D functional identity and exact match (2026-12-26)

REA IDA disassembly `0x1000EF30` (`0x1000EF30..0x1000EF88`, 89 bytes) confirms
the complete body: iterate `i = 0 .. m_widgetCount - 1`, and for each non-null
`m_widgets[i]` reset its vptr to the `CControl` vftable and call
`operator delete`; then store `m_active = -1`, `m_widgetCount = 0`,
`m_mouseDown = 0`. The control destructor is non-virtual and empty, so the
reference inlines `CControl::~CControl` down to the vptr reset plus delete.
Our previous source compiled the destructor body in `3_2d.cpp`, where the
out-of-line `CControl::~CControl` definition in `1_control.cpp` was invisible,
so VC6 emitted a `call CControl::~CControl`; moving `MAP_2D::~MAP_2D` into
`1_control.cpp` beside the destructor definition restores the exact inlined
instruction stream, register assignment (`esi=this`, `ebx=i`, `edi=&widgets`)
and member reload in the loop condition. The row is now **100.00%** with an
empty diff and left the queue.

Naming recheck: the canonical symbol `??1MAP_2D@@QAE@XZ` confirms
`MAP_2D::~MAP_2D()`, and no reference MAP string names its locals or fields, so
the semantic names are kept.

Measured after a full MAP rebuild: `.text 0x1929a bytes on both sides`; reccmp
`--nolib` row **100.00%**; Accuracy **98.75%**, Progress **97.27%**,
Implemented **98.49% (196 / 199)**; analysis parity clean.

## MAP_UI_MANAGER::UiDispatch exact match (2026-12-26)

REA IDA disassembly `0x10011820` (`0x10011820..0x10011A49`, 554 bytes, 205
instructions) confirms the reconstruction is functionally identical: reject
`count <= 0` with 1; clear `pressed` on `WM_LBUTTONDOWN`; refresh the cursor
with `MapGetCursor`; scan widgets for the first containing rect or modal
window, then override the hit with `active` and independently with `pressed`
when `active < 0 && pressed >= 0 && event != WM_MOUSEMOVE`; reject when
`widgets[0]->m_modal && hit != 0`; dispatch the virtual
`ProcessMessage(event, wParam, lParam)` on a valid hit; and handle the switch
cases `WM_LBUTTONDOWN` (refresh cursor, scan, `UiBringToFront`, refresh
cursor, scan, set `active`) and `WM_LBUTTONUP` (`pressed = active;
active = -1`).

The row closed from raw 99.51% to **100.00%** (empty diff, 205 instructions)
by mirroring the verified TOWN/RANSACK `UiDispatch` source shape:

- The first scan resolves `int hit` alongside the scan counter `index`
  (`if (count > 0) { for (;;) { ... } hit = index; } else hit = -1;`) using
  array-indexed `widgets[index]`; the `active`/`pressed` overrides, modal check
  and `ProcessMessage` call use `hit`. This reproduces the reference `ebx`
  index / `edi` pointer coloring and the `jle` targeting the shared
  `or ebx,-1` exhaustion block.
- `WM_LBUTTONUP` writes `pressed = active; active = -1;` and breaks to the
  shared `return 1`, matching the reference `ecx` temporary store order.

Naming recheck: the canonical decorated symbol
`?UiDispatch@MAP_UI_MANAGER@@QAEHHHH@Z` confirms
`int __thiscall MAP_UI_MANAGER::UiDispatch(int, int, int)`; no reference MAP
string mentions `UiDispatch`, `event`, `wParam`, `lParam` or `hit`, so the
canonical method name and semantic local names are retained.

Measured after a full MAP rebuild: `.text 0x1926a bytes on both sides`; reccmp
`--nolib` row **100.00%**; Accuracy **99.57%**, Progress **98.07%**,
Implemented **98.49% (196 / 199)**; `datacmp` 749 variables / 0 issues;
`verexp` empty; analysis parity clean; annotations lint clean; the row left
the matching method queue.

## Parser boundary audit (2026-12-26)

The independent boundary audit (`docs/parser-boundary-audit-2026-12-26.md`; full per-project report `reports/reccmp/parser-boundary-audit-2026-12-26.md`) confirms **52** repaired function boundary/instruction-set row(s) in this target; all now match the independent oracle (`ok`, or adjudicated `eh_outside_limit` warning only).

- EH funclets: 52

Changed rows: `0x100015e0` CMainMap::CMainMap, `0x10001700` CMainMap::SaveAllFiles, `0x10001b60` CMainMap::~CMainMap, `0x10001c30` CMainMap::LoadFlags, `0x10001d30` CMainMap::Init, `0x10002a00` CMainMap::UpdateIslandsLayer, `0x10002ba0` CMainMap::LoadPatterns, `0x10002f90` CMainMap::LoadMessages (+44 more; see report).

Canonical `--nolib` and `_full` reports were regenerated after the parser boundary fix.

## MAP_PLAYER_FLEET_SUB removed (2026-12-28)

`MAP_PLAYER_FLEET_SUB` was replaced by the canonical `PLAYER` class in
`CalculateOurEnemyHP` (`m_ship.m_hullMax` at +0x518), `CalculateCrewSalary`
(`m_profile.m_items[0]` at +0x1D4, `m_ship.m_crewCur` at +0x52C, `m_slot` at
+0xA3C) and `PLAYER::GetSkill` (`m_block.m_stats[index]` at +0x83C). All 208
report rows (199/199 implemented, Accuracy/Progress 99.89%, `.text` parity
`0x1912a` bytes on both sides, `datacmp` 749 variables / 0 issues) are unchanged
against the pre-pass baseline.

## MAP_PLAYER_TIME canonical view (superseded by Batch G review)

`MAP_PLAYER_TIME` was removed in Batch G review. `GAME_DATE`
(`COMMON_H/game_date.h`) is now 0x78 bytes and owns
`PLAYER_TIME_TAIL m_timeTail` at +0x5C; `PLAYER::m_date` (+0xB0) is a plain
`GAME_DATE`, so its tail is at +0x10C. `GAME_DATE` declares the thiscall
`int TimeSet(float)` / `void TimeUpdate(int)` methods, implemented in
`MAP/9_mapentity.cpp` using `PlayerDateParts` for the six contiguous date
fields. MAP annotations use `?TimeSet@GAME_DATE@@QAEHM@Z` and
`?TimeUpdate@GAME_DATE@@QAEXH@Z`. MAP current report: 199/199 implemented,
Accuracy/Progress 99.89%, `TimeSet`/`TimeUpdate` 100%, `datacmp` 749
variables / 0 issues.

## Current string-global state

- The 48 log/name strings at `0x1001b14c..0x1001bad8` are restored as
  `const char[]` `GLOBAL` arrays (reference `.rdata` placement; matching
  reference bytes). `datacmp` 193 variables / 0 issues; rows and `.text 0x1912a` parity
  unchanged.

## Batch F UI cleanup (2026-12-30)

MAP keeps its own `UI_MANAGER` definition in `MAP/MAP_ui_manager.h` with `UI_PANEL *m_widgets[16]`
because MAP panels use `UI_PANEL` while MENU/TOWN/RANSACK windows use `UI_WINDOW_BASE`; the six
helper casts in `6_2dhelpers.cpp` are gone. `ui_globals.h` forward-declares `UI_MANAGER`.
`CMainMap::Init` uses `RectToIntPtr(&m_mapRect)` for the path call. No metric change: 199/199
implemented, Accuracy/Progress 99.89%, 195 exact rows, datacmp 0 issues, 9/9 vtables 100%.

## Batch G review: GAME_DATE time tail and thiscall methods (2026-12-30)

`GAME_DATE` now owns `PLAYER_TIME_TAIL m_timeTail` at +0x5C and declares
`int TimeSet(float)` / `void TimeUpdate(int)`; `PLAYER::m_date` is a plain
`GAME_DATE` (0x78), preserving the old pair layout and GAME_DATE vtable with no
derived member or cast. MAP implements `GAME_DATE::TimeSet`/`TimeUpdate`
(annotations MAP symbols updated to `?TimeSet@GAME_DATE@@QAEHM@Z` and
`?TimeUpdate@GAME_DATE@@QAEXH@Z`); call sites use `m_date.TimeSet(...)` /
`m_date.TimeUpdate(...)` thiscall. MAP remains 99.89%, TimeSet/TimeUpdate 1.0,
CORE 98.88 restored. (A derived `MAP_PLAYER_TIME` member was tried and rejected:
it changed PLAYER constructor/vtable bytes and CORE/ISLAND rows.)


## Batch G regression closure (2026-12-30)

Reccmp --nolib: Accuracy **99.89%**, Progress **99.89%**, Implemented **199/199**; rows vs `baseline-batchG`: no score regression.
- `GAME_DATE` groups the six clock fields in `GAME_DATE_TIME m_time` (+0x34, layout unchanged) and exposes `SerialValue`; `PlayerDateParts` addresses `m_time.m_milliseconds`. `MAP_PLAYER_TIME` remains removed; `GAME_DATE::TimeSet/TimeUpdate` remain 1.0 (only the expected rename rows). MAP 199/199, Accuracy/Progress 99.89%.

## Array-offset cleanup H1/H3 (2026-12-30)

- `MapCreateButton` (A07): suffix loop uses `for (i...)` with `g_buttonSuffixes[i]` and
  `formatBlock->surfaces[i]`; removed `suffix`/`surfaceSlot` and pointer-to-int loop bound.
- `g_flagTextures` (A35): declared `int[4][10]` in `MAP.h`/`0_globals.cpp`;
  `LoadFlags` uses `g_flagTextures[i][j]`, `DrawIslandsFlags` uses
  `g_flagTextures[m_islands[index].nation][flagVariant]`.
- Build: MAP analysis rebuilt; reccmp --nolib all rows unchanged vs baseline-batchH.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `10_cmainmap1.cpp`, `10_cmainmap2.cpp`, `10_cmainmap3.cpp`, `10_cmainmap5.cpp`, `10_cmainmap6.cpp`, `10_cmainmap7.cpp`, `1_control.cpp`, `1a_control_ctor.cpp`, `2_path.cpp`, `6_2dhelpers.cpp`, `7_uifw.cpp`, `8_idf_world.cpp`, `9_mapentity.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Batch H6 boundary-helper residues (O4)

- `10_cmainmap3.cpp`: attempted `BlendCellPixel` helper for the identical alpha-blend block in `CMainMap::ShowIslandCell`/`CMainMap::ShowCell`; the helper changed stack/register allocation and dropped 0.659459/0.623037, so reverted. The pixel loops stay typed `dword *` row-index code. All MAP rows unchanged vs `baseline-batchH6`.


## P5 named constants

- Touched files: `10_cmainmap3.cpp`, `10_cmainmap4.cpp`, `10_cmainmap6.cpp`, `10_cmainmap7.cpp`, `0_globals.cpp`, `MAP.h`.
- Replaced literal loop bounds and fixed-array capacities with `sizeof(array)/sizeof(array[0])` and named capacities where applicable; no layout or behavior change and all 105 reccmp rows remain at baseline.
- `g_surfaceNames` uses `[UI_SURFACE_CAPACITY][UI_SURFACE_PATH_CAPACITY]` and `g_surfaceHandles` uses `[UI_SURFACE_CAPACITY]` in `MAP.h`/`0_globals.cpp` (same surface cache contract as `g_surfaces`/`g_cacheNames`; constants visible through `ui_globals.h` include chain). `MapLoadImage` builds `char path[255]` then `strcpy`s into a 128-byte cache row with no clamp; reference behavior preserved and the boundary is noted like `g_surfacePathCache`.

## Style-rule audit (L-MAP, 2027-01-01)

- Tree state: branch `main`, HEAD `0db36c83`, unstaged edits only in `sd1_source/MAP/**`, `docs/style-rules-audit.md`, `notes/map.md`; no index changes.
- Scanner before: `MAP` findings 331 = candidate 103, likely_exempt 227, approved_exception 1 (r1 7, r2 3, r6 82, r7 3, r8 8 candidates). Scanner after: `MAP` candidate 20 (10 `single_letter_name` + 10 `placeholder_name`, all documented exceptions in `docs/style-rules-audit.md` section 8.4); likely_exempt 227 and approved_exception 1 unchanged.
- Fixed 83: rule 1 7 (typed `MESSAGE_CURSOR`/`dword *` cursor reads in `CMainMap::ProcessMessage(LPBYTE)`; `(char *)&source[1]` in `SplitTemplateToken`/`MapSplitToken`), rule 2 3 (`unusedRect1-3` -> `spriteRectA-C`), rule 6 62 (`catch (int e)` -> `catch (int exceptionCode)` in 50 handlers across 9 files; `MAP_EDITBOX_LAYOUT::x1..y3` and `MapCreateTextBox` locals -> `scrollUpX/Y`, `scrollDownX/Y`, `editBoxX/Y`), rule 7 3 (`&source[1]` in both token splitters; `payload += sizeof(dword)` in `MAP::ProcessMessage(LPBYTE)`), rule 8 8 (named decimal constants for reputation/pattern values; `MAP_PATTERN_FIXED_MAX` also used in `LoadPatterns`).
- New constants (`MAP.h`, all decimal UPPER_SNAKE): `MAP_REPUTATION_FLOOR 35`, `MAP_REPUTATION_MUTINY_THRESHOLD 30`, `MAP_MESSAGE_HEAD_DWORD_COUNT 4`; `MAP_PATTERN_FIXED_MAX 20`, `MAP_PATTERN_RANDOM_BASE 21`, `MAP_PATTERN_FLEET_BASE 16`, `MAP_PATTERN_FLEET_VARIANT_COUNT 3`.
- Codegen checks: `MESSAGE_PAYLOAD_CURSOR` methods in `CMainMap::ProcessMessage(LPBYTE)` regressed the row 1.0 -> 0.826347 (frame 0x40 vs 0x30 and extra temporary slots); direct `payload.word.secondWord` assignment in `MAP::ProcessMessage(LPBYTE)` regressed 1.0 -> 0.732824 (prologue/register changes). The final clean typed `dword *cursor`/`sizeof(dword)` forms reproduce the reference bodies exactly, and all MAP rows remain equal to baseline (0 diffs).
- Documented exceptions (20 candidates): reference callback parameter names `CButton *b`/`CEdit *e`/`char *Temp` in `MAP.h:229-232,234` declarations and `10_cmainmap5.cpp:337,430,469,515,562` definitions, proven by reference trace strings `0_data.cpp:51-56` (`g_logButtonCallback`/`g_logEditCallback`/`g_logEditMessagesCallback`/`g_logEditAnchorCallback`/`g_logEditIslandCallback`), `docs/ref-strings-functions.md`, and the naming rechecks above; AGENTS rule 6 real-names exception.
- No new original-engine bug was identified by these style-only changes; no source comments added; MAP headers are not included by external modules, so only MAP was rebuilt. Verification: MAP accepted+analysis `pwsh 7` OK; `build_debug_vc6.py --target MAP --skip-build` parity `.text 0x1912a` bytes; `update_html.py --include-exact MAP` + `index.html`; 210 canonical JSON semantically equal to `baseline-style-audit` (0 row/matching/diff differences; only 3 MAP residue source snippets updated), non-MAP 208 JSON untouched; MAP 199/199, overall 4632/4632, 99.361729%; MAP `datacmp` 0 issues, `verexp` empty, `annotations_lint --strict` clean, pytest 177 passed, `git diff --check` clean, final scan `%TEMP%\opencode\style-audit-after-map.json`.
