# SQUAD_CONTROL

Status: **IN PROGRESS** (functional identity + third/final review pass complete;
reccmp closure not reached).

## Numbers (latest build)

| item | result |
|---|---|
| module bodies | 84 (`ref_inventory --check-catalogue`: 84 module bodies; no missing module body) |
| reccmp (`--nolib`) | **Accuracy 99.89%**, **Progress 99.89%**, **Implemented 100.00% (84 / 84)** |
| exact rows | 82 / 84 at 100.00% |
| `datacmp --all --verbose` | **26 variables, 0 issues** |
| `verexp` | empty |
| vtables | **3 / 3, 100%** (`SQC_IDF`, `Entity`, `SQUAD_CONTROL`) |
| `.text` parity | object code sections identical; linked `.text` accepted/analysis **0xc42a** on both sides (`build_debug_vc6.py`) |
| toolchain | VS6 SP3 `C2` 12.00.8447 (`0x0b/8447` module objects 11/11); CRT RTM `0x0a/8168`; `/ML`; fingerprint **LIB-DIFF** (benign CRT closure, ref-only product 12 build 7291) |
| target flags | `["/Od","/Og","/Oi","/Ot","/Oy","/Ob2","/Gs","/Gy","/Ow"]` in `tools/recon/targets.json` |

The current report records `Accuracy 99.89%`, `Progress 99.89%`, with
**84 / 84 implemented**, **82 / 84 exact module rows**, and **3 / 3 vtables at
100%**.

## SQC_SHIP_DATA::Draw closure (2026-12-26)

`SQC_SHIP_DATA::Draw` **85.92 -> 100.00** (`0x100030a0`, 500 bytes, 142 / 142
instructions). The reference frame is a 16-byte `RECT` plus a 16-byte `RECT_F`
local (`sub esp, 0x20`): `RECT_F pos` places `pos.left` at `-0x10` and
`pos.top` at `-0x04` (the two unused `RECT_F` fields account for the 8-byte
gap), matching the reference loads `fld [esp+0x20]`/`fld [esp+0x2c]`.
`RECT rcFlag; memset(&rcFlag, 0, sizeof(rcFlag));` followed by
`rcFlag.right = 19; rcFlag.bottom = 17;` reproduces the reference four zero
stores and their schedule. Setting `pos.left`/`pos.top` before the clip call,
then `pos.left += 6.0f; pos.top += 27.0f;` after `SetFontCacheClipRect(0)`,
reproduces the reference x87 evaluation order (`fld x/fadd 6.0; fld y/fadd
27.0`) and the two `__ftol` argument pushes; this mirrors the existing
`SQC_COMMAND::Draw` idiom. `datacmp` 138 variables / 0 issues, `verexp` empty,
3 / 3 vtables 100%.

## Sea-save interface input fix (2026-12-22)

`SQUAD_CONTROL::Init` now registers the entity as an input watcher with the
reference arguments `m_api->SetWatcher(1, m_id, 1)`; the previous
`SetWatcher(0, m_id, 0)` removed the watcher, so the sea HUD entity never
received `WM_KEYDOWN`/`WM_KEYUP` after loading a save. It also calls
`m_commandIcons[0].SetActive(1)` (reference `ecx = &m_commandIcons[0]`), not
`m_actionIcons[0]`, so the initial `Карта` command icon renders with the active
texture/white color instead of the dimmed normal one. Verified live against
`backup/MODULES`: Enter opens the command bar (with the NAVIGATOR distance-init
fix below, the initial command is `Карта` with bright map/town/chase icons).
Row `SQUAD_CONTROL::Init` is now **100.00%** and module `reccmp --nolib`
Accuracy/Progress is **89.43%**, `Implemented 100.00% (84/84)`, `datacmp` 137
variables / 0 issues, `verexp` empty, 3/3 vtables 100%, `.text` parity
`0xc20a`.

## SQUAD_CONTROL::Init closure (2026-12-23)

`SQUAD_CONTROL::Init` matches the reference instruction-for-instruction
(`0x10003ed0`, 100.00%). The concrete source shapes that closed it:

- `m_quadTime.SetupEx(m_renderService->LoadTextureResource(...), ...)` keeps the
  texture lookup inline, matching the reference right-to-left argument schedule.
- One shared loop index `i` declared in the `try` scope is reused by the glass
  scan and both text-table loops; `shipPtr` holds the player ship across the
  scan; `SQC_PATH::~SQC_PATH` is an empty out-of-line destructor before the
  constructor in `g_path.cpp`, matching the reference `0x100033d0` body and the
  `delete resolver` null check/destructor call. `0x100033d0` is catalogued as a
  `LIBRARY` symbol `??1SQC_PATH@@QAE@XZ`.
- At `/Od` VC6 orders frame slots by scope and VS6 name-hash buckets. The
  semantic locals `infoBuf`, `configData`, `rect`, `imageRect`, `resolver`,
  `sourceArea`, `shipPtr`, `i` were named so their buckets reproduce the
  reference slots `-0x110`, `-0x114`, `-0x124`, `-0x134`, `-0x138`, `-0x148`,
  `-0x14c`, `-0x150`; `sourceArea` holds the 64x50 source rect and `imageRect`
  the 64x64 texture rect.
- The reference reassigns `sourceArea` (30x16) and `imageRect` (32x16) after
  the second `OffsetRect`; those stores are present in the reference body, so
  the reconstructed source keeps them.
- The folded Entity stub at `0x10003bc0` is catalogued with the public name our
  PDB actually exposes, `?f2@Entity@@UAEKK@Z`; this restores 84/84
  implemented and `Entity` vtable 100%. The explicit empty destructor
  `~SQUAD_CONTROL() {}` in `SQUAD_CONTROL.h` is what makes VC6 emit the
  reference scalar deleting destructor body (derived vftable store before
  `~SQC_COMMAND`, `esi` for `this`, `edi` for the `SQC_ENTRY` loop) and also
  changes the folded ret-4 Entity stub's surviving public name from
  `?Execute@Entity@@UAEKK@Z` to `?f2@Entity@@UAEKK@Z`.

`j_entity.cpp` was renamed to `e_entity.cpp` (and `i2_system_names.cpp` kept
at its original name) so the object sorts between `e_action.obj` and
`f_shipdata.obj` under both PowerShell object-order conventions. No
`#pragma optimize` and no `/GX`.

## Source layout

18 TUs under `sd1_source/SQUAD_CONTROL/` plus `SQUAD_CONTROL.h` and
`reccmp/annotations/SQUAD_CONTROL.cpp` (84 FUNCTION, 12 LIBRARY [including
`??1SQC_PATH@@QAE@XZ` at `0x100033d0`, `_sprintf` at `0x10006f00`, `__ftol`
at `0x10006fa4`, `__CxxThrowException@8` at `0x100073ce`, `__chkstk` at
`0x10007410`, `_strncat`
at `0x10007440`, `??3@YAXPAX@Z` at `0x10007563`, `_free` at `0x1000756e`,
`_malloc` at `0x1000759d`, `??2@YAPAXI@Z` at `0x10007611`,
`__DllMainCRTStartup@12` at `0x100076d7` and `__strcmpi` at `0x1000d2e0`],
26 GLOBAL, 131 STRING, 3 VTABLE markers, plus audit notes). The main
entity TU is `e_entity.cpp` (formerly `j_entity.cpp`); the other split pairs
are unchanged. Small functions
are split into separate TUs (`b_quad`/`b2_quad_draw`, `g_path`/`g2_path2`,
`h_idf`/`h_idg_header`, `i_system`/`i2_system_names`, `k2_helpers`/
`k4_helpers`) both to match the reference's object split and to stop `/Ob2`
from folding/removing the small reference bodies. `k2_helpers` holds
`FindPlayerIndex`/`CountInactive`/`SetSquadActive`; `k4_helpers` holds the
selection/cycle helpers so `CycleCommandNext`/`UpdateCommandState` call
`CountInactive` externally as in the reference.

## Latest improvements

- `SQC_ACTION_ICON::Draw` **90.72 -> 94.42**: rebuilt the local RECT setup as `texRect` through `memset` plus right/bottom stores and `srcRect` through explicit field stores (`left`/`top`/`right`/`bottom`), which reproduces the reference register schedule (`mov eax, esi`, `mov edx, esi`, `xor ebx, ebx`) and compiles to a 98-instruction body. The remaining difference is the VC6 C2 prologue register-allocation / scheduling tie-break (`test esi, esi` vs `cmp esi, ebx`, the delayed `mov [esp+0x14], ebx`, and the branch displacement); exhaustive statement-order, memset/aggregate/field, alias, condition, name, and optimization-switch variants in a scratch TU did not reproduce that allocation. Accuracy/Progress **99.68 -> 99.73**, 81 / 84 exact module rows, `datacmp` 138 variables / 0 issues, `verexp` empty, 3/3 vtables 100%. Object code sections are identical between accepted and analysis builds; linked `.text` is `0xc42a` accepted vs `0xc41a` analysis from COMDAT layout/padding.

- `SQC_COMMAND::Draw` **91.28 -> 100.00**: built the `texRect` argument as `RECT texRect; memset(&texRect, 0, sizeof(texRect)); texRect.right = 128; texRect.bottom = 32;` while keeping `RECT srcRect = {0, 0, 128, 20};`. The inlined `memset` makes VC6 retain the reference two dead zero stores in the shared local slot and the derived zero-register schedule, and restores the reference final `fld y`/`mov ebx` order before `push esi`; the 99-instruction body now has 0 diff. Accuracy/Progress **99.58 -> 99.68**, 81 / 84 exact module rows, `.text` parity `0xc41a`.

- `ICON_HP::Update` **45.29 -> 100.00**: split the two owner/service guards; assign `m_faces[6..11].x` before `int width` and compute `du` from `(m_rect.right - m_rect.left)` so VC6 keeps the reference `0xc` frame (`du` at `-0xc`, shared temp at `-0x8`, width at `-0x4`) and emits `fild`/`fdivr`; iterate `m_bars[i]` directly with repeated independent face expressions so the loop uses the reference `edi`/`ebp` countdown and recomputes each x/y product; bind `crewCur`/`crewMax` as float locals for `fild`/`fild`/`fdivp`; and make `SQC_ICON_BAR` offsets and crew counts signed `int` so conversions emit `fild dword`. Body is instruction-identical (0 diff). Accuracy/Progress **95.95 -> 96.60**, 75 / 84 exact rows, `.text` parity `0xc33a`.

- `SQUAD_CONTROL::Execute` **45.32 -> 100.00**: moved the three local RECTs to function scope so VC6's `/Od` name-hash frame order reproduces the reference slots (`targetRect`/`imageRegion`/`imageSourceRegion` before the for-scope `entryNumber`, then loop-scope `entityInfo`/`ownerShip`); used `memset(&rect, 0, sizeof(rect))` followed by `right`/`bottom` assignments for the three RECTs; inlined the `LoadTextureResource` texture argument in `SetupEx`; added the `ownerShip = m_playerShip` local and used the reference `FindSquadMember(...) < 0` branch layout; and wrapped the loop in `if (m_rebuildList) { ... } return 0;` so the shared return epilogue omits the try-end state reset. The 652-byte body is instruction-identical (0 diff). Accuracy/Progress **95.65 -> 95.95**, 74 / 84 exact module rows, `.text` parity `0xc32a`.

- `SQC_SkipToChar` **47.42 -> 100.00**: the reference scans from the
  parameter `text` directly, uses the post-decrement loop condition
  `while (count--)` with `*stop` dereferenced in the body (VC6 hoists the
  delimiter load after the loop guard), and returns
  `count > 0 ? text + 1 : text` so the tail merges with the null-argument
  epilogue. The 90-byte body is instruction-identical. Accuracy/Progress
  **94.67 -> 95.29**, 73 / 84 exact rows, `.text` parity `0xc32a`.

- `SQUAD_CONTROL::ProcessMessage(LPBYTE)` **48.18 -> 100.00**: restored the
  reference message-cursor shape (`SQC_MESSAGE_CURSOR cursor` with
  `cursor.words = &((MESSAGE_CURSOR *)pMData)->head.id; head = ...->head;
  cursor.words += 4;`), switched on `head.type`/`head.command` with explicit
  `return 0` in each branch, and read the two payload words with repeated
  `*cursor.words++` into `entityId`. The name-hash buckets of `entityId` (0),
  `head` (2) and `cursor` (3) place the locals at reference slots
  `-0x14`, `-0x24` and `-0x28`; direct returns move the shared epilogue into
  the reference position before the out-of-line ADD/0E blocks and keep the
  initial `je` short. Row is instruction-identical (0 diff); Accuracy/Progress
  **94.42 -> 94.67**, 72 / 84 exact rows, `.text` parity `0xc32a`.

- `SQC_ACTION_ICON::Setup` **49.26 -> 100.00**: switched the two
  `LoadTextureResource` calls and the `SetupEx` service argument to
  `m_service`, and built `rect`, `texRect`, `srcRect` in declaration order with
  `memset(&rect, 0, sizeof(rect))` followed by `right`/`bottom` stores (the
  same `SQC_COMMAND::Setup` idiom). This reproduces the reference frame
  `0x124`, zeroed RECT slots, argument-pack copy schedule and `wsprintfA`
  call/register shape instruction-for-instruction. Accuracy/Progress
  **93.45 -> 94.05**, 71 / 84 exact rows.

- `SQUAD_CONTROL::CycleCommandNext` **49.44 -> 96.74**: clamped the wrapped
  index through the member (`if (m_commandIndex >= 5) m_commandIndex = 0;`)
  instead of the local `nextCommand`, which restores the reference
  `edx`/`eax`/`ecx` register schedule, and initialized `attempts` before the
  icon-reset loop so VC6 keeps zero in `ebp` and spills `attempts` to the
  `push ecx` slot. All 87 reference instructions are present and functional
  identity is reached. The remaining 3-instruction diff is a VC6 spill-store
  tie-break: our clean `int attempts = 0;` source emits `xor ebp,ebp` and the
  stack store in the preheader before `lea edi`/`mov ebx,5`, while the
  reference schedules loop setup first and places `mov [esp+0x10], ebp` after
  the icon loop. Initializing after the loop drops the zero-constant `ebp`
  candidate entirely (`82` instructions, attempts in `ebp`); forcing the
  candidate with an extra zero memory store switches the schedule to the
  reference but adds that store. Accuracy/Progress **92.88 -> 93.45**,
  `.text` parity `0xc2ea`. A further compiler-source recheck
  (`c2/regalloc/promote_immediates_to_candidates`, `global_color_registers`:
  the live zero candidate only exists while a zero definition precedes the
  icon loop) confirmed that moving `attempts = 0` after the loop always makes
  `attempts` the `ebp` candidate and leaves `push 0` immediate (82
  instructions) across declaration, type, loop-form and condition
  permutations; making `commandEnabled` byte-sized flips `attempts` to the
  stack but changes the tail to `bl`/`test bl,bl` and moves `ship` to `edi`, so
  it is not a valid form. The 96.74% form remains the cleanest match.

- `SQUAD_CONTROL::ADD_sco` **55.74 -> 100.00**: the reference body returns no
  value (`void`; the catalogue symbol is now
  `?ADD_sco@SQUAD_CONTROL@@QAEXJ@Z`) and guards the occupant table with an early
  `if (m_shipCount >= 256) return;` inside the `try`, which reproduces the
  `jge` past the try-end state reset. Restoring the first local
  (`shipServiceId = 0; if (shipEntity) shipServiceId = shipEntity->unk_08;`)
  before the `GetEntity` call, indexing `m_entries[m_shipCount]` directly for
  each field, and replacing the three `unk_00C` stores with
  `memset(m_entries[m_shipCount].unk_00C, 0, sizeof(...))` reproduces the
  reference body instruction-for-instruction. Accuracy/Progress
  **92.36 -> 92.88**, 70 / 84 exact rows, `.text` parity `0xc2da`.

- `SQC_SHIP_INFO::Draw` **56.28 -> 100.00**: restored the reference frame
  layout by declaring `RECT texRect; memset(&texRect, 0, sizeof(texRect));`
  with `right`/`bottom` assigned to 256 (the zeroed frame RECT is shared with
  the later `RECT_F box` slots), keeping the weapon in a signed `char`, and
  assigning all four `srcRect` fields in the switch cases (no default case) so
  the reference's default stack-slot path is preserved. Removed the separate
  `x`/`y` locals and reused the dead `RECT_F box` fields for the text origin;
  reordered the box assignments to `left, right, top, bottom` and the ammo
  coordinates to `top` then `left`. Annotated the reference `__ftol` library
  body at `0x10006fa4` so both sides resolve the eight `__ftol` calls; the
  method is now instruction-identical at 348/348 instructions. Accuracy/Progress
  **91.80 -> 92.36**, 69 / 84 exact rows.

- `SQC_COMMAND::Setup` **56.36 -> 100.00**: switched to the reference's
  `m_api`/`m_service` member accesses and built the three local RECTs in
  declaration order `rect`, `texRect`, `srcRect` with
  `memset(&rect, 0, sizeof(rect))` followed by the `right`/`bottom` field
  stores. That preserves the reference's zeroed frame slots and argument-pack
  copy schedule instruction-for-instruction. Accuracy/Progress **91.28 ->
  91.80**, 68 / 84 exact rows, `.text` parity `0xc27a`.

- `SQC_FindChar` **61.08 -> 97.62**: restored the reference loop shape
  (`while (textLen > 0)` with `if (pos >= textLen) break;` and post-loop
  `if (textLen <= 0)`), which reproduces the reference register allocation
  (`textLen` spilled to `[esp+0x18]`, `matchStart` in `eax`, `bl`/`cl` char
  temporaries), loop-bottom order (`inc esi; inc eax; cmp; mov [esp+0x10];
  jge return0; jmp loop`), and block layout byte-for-byte in all but the
  eight-byte post-loop test. The source condition `if (((unsigned)textLen + 2)
  == 2)` is the exact zero test (`x + 2 == 2` modulo 2^32 iff `x == 0`) chosen
  to stop VC6 from folding `textLen == 0` into the loop-guard flags; plain
  `if (textLen == 0)` compiles to a flag-reused `je` and loses the spill/layout
  (169 bytes), while the reference emits `mov eax,[esp+0x18]; test eax,eax;
  je`. Only those two reference instructions differ (`add ebx,2; cmp ebx,2`
  instead, same byte/instruction count and identical offsets); reproducing
  them exactly would require artificial `volatile`/address-taking (forbidden
  by the style rules), so this remains a documented 2/84 residue. Module
  Accuracy/Progress **90.84 -> 91.28**, 67 / 84 exact rows, datacmp 137/0,
  `.text` parity `0xc25a`.

- `SQC_SHIP_DATA::Draw` **64.36 -> 84.51**: wrapped the body in `if (m_ship) { ... return m_api->DrawCurrentPageText(...); }` (the reference guard is a single `je` to the shared callee-save tail with `eax` still zero, not a duplicated `return 0` epilogue), restored the reference branch layout with `else if (!m_selected)` for the colour selection and `if (!m_selected) m_quad2.SetRect(rect); else m_quad1.SetRect(rect)` (so `ebp` holds `rect` after the join). All logic, calls, branches and string/data references are instruction-identical; 120 / 142 instructions match. The residual is the VC6 `/Og` frame layout (`sub esp,0x20` with `rcFlag` at `-0x20`, `x` at `-0x10`, `y` at `-0x4` and an 8-byte unaccessed gap) versus our `sub esp,0x14` (`rcFlag -0x10`, `x -0x14`, `y` reusing the `rect` argument slot), plus the resulting x87 load/add schedule after `SetFontCacheClipRect` (reference `fld x/fadd 6; fld y/fadd 27` before the two `__ftol` calls; ours loads and converts `y` before loading `x`). Tried declaration order/scope, `{0}` vs initializer list, `double`/`__int64` casts, temp locals, and compound expressions in a scratch TU: the slot layout and x87 schedule are C2 frame-packing/scheduling tie-breaks over the same statements; adding unreferenced locals to force the frame is forbidden by the AGENTS style rule.

- `ICON_HP::Setup` **67.13 -> 100.00**: the second `LoadTextureResource` call goes through `m_service` (the reference reloads `[esi]` into `ecx`), both the bar-offset stores and the face 0..5 coordinate stores use the canonical grouped order, and `du`/`barDu` divide the direct `(m_rect.right - m_rect.left)` expression instead of a local `width` (VC6 CSEs it into the same `eax`/argument-slot temp). The canonical `du`/`du2` 0..5 store order then matches the reference x87 stack/spill schedule and `push 0`/`SetState` call placement instruction-for-instruction. Accuracy/Progress **89.80 -> 90.19**, 66 / 84 exact rows. The split destructor TU is `h_idg_header.cpp` so the link order under both PowerShell `Get-ChildItem` orderings keeps `h_idf` (out-of-line destructor call); after the explicit empty `~SQUAD_CONTROL` the folded `Entity` stub public is `?f2@Entity@@UAEKK@Z` and the catalogue uses that name.

- `SQC_QUAD::Setup` **68.93 -> 100.00**: restored the canonical face 0..5 coordinate and UV assignment order with direct `(float)m_rect.*` casts (no local float temporaries), same source shape as `SQC_QUAD::SetRect`; VC6 now emits the reference loop-invariant constant register (`esi`), x87 spill/bit-copy sequence and UV store schedule exactly. Accuracy/Progress **89.43 -> 89.80**, 65 / 84 exact rows.

- `SQUAD_CONTROL::DEL_sco` **73.14 -> 100.00**: moved the `return index` after the catch blocks (reference try-end state reset `mov [ebp-4], -1`), used an `if`/`else` assignment for `oldShip` so the reference merges both paths into one `edx -> [ebp-0x14]` store, laid out the first scan with `continue` so the miss block stays inline, and kept the function-scope locals in the front-end name-hash order `oldShip` (9), `j` (10), `index` (12) giving slots `-0x14/-0x18/-0x1c`. Accuracy/Progress **88.78 -> 89.10**, 63 / 84 exact rows.

- `ICON_HP::SetupEx` **73.39 -> 100.00**: assigned `m_owner` before computing `width`/`w` and wrote the 12 UV sums in canonical face 0..5 order (each `.a` then `.b`), reproducing the reference register allocation (`edx` width, `ecx` owner) and FPU/store schedule exactly. Accuracy/Progress **88.46 -> 88.78**, 62 / 84 exact rows.

- `ICON_HP::SetRect` **74.73 -> 100.00**: replaced the interleaved local float temporaries with the natural face 0..5 order and direct `(float)m_rect.*` assignments, matching the reference `push ecx` spill slot and MOV bit-copies for `bottom`/`right` exactly (same shape as `SQC_QUAD::SetRect`). Accuracy/Progress **88.16 -> 88.46**, 61 / 84 exact rows.

- `SQC_QUAD::SetRect` **76.32 -> 100.00**: restored the reference's natural face 0..5 order with direct `(float)m_rect.*` assignments instead of interleaved local temporaries; VC6 now emits the reference stack spill slots and MOV bit-copies for `bottom`/`right` exactly. Accuracy/Progress **87.88 -> 88.16**, 60 / 84 exact rows.

- `SQUAD_CONTROL::CycleCommandPrev` **76.47 -> 100.00**: hoisted `ship = m_playerShip` after the icon reset loop and decremented `m_commandIndex` directly before the `< 0` clamp, matching the reference register choice and load schedule; Accuracy/Progress **87.60 -> 87.88**, 59 / 84 exact rows.

- `ICON_HP::Realize` **78.38 -> 100.00**: early return for `!m_owner || !m_service` inside the `try` reproduces the reference jumps past the try-end state reset; masking `m_state & 2` into the flag local removes the owner temp slot, and duplicating the two `DrawProjectedTriangles` calls per `m_state` branch matches the reference reload/merge shape and `0x18` frame. Accuracy/Progress **87.34 -> 87.60**, 58 / 84 exact rows.

- `SQC_COMMAND::Draw` **78.53 -> 89.23**: the reference keeps the text origin in
  a 16-byte local frame with float slots at +0 (`x`) and +0xC (`y`), which is
  the existing `RECT_F` layout (`left`/`top`). Using a named `RECT_F pos` and
  `pos.left`/`pos.top` preserves the reference x87 evaluation order (`fild
  rect->left`, `fild rect->top`, width calculation, `fadd st(1)`) without the
  artificial `float pos[4]` index trick (later closed at 100.00%; see the
  latest improvements entry).
- `SQUAD_CONTROL::SelectOtherPrev` **82.81 -> 100.00**: moved the loop counter
  `i` and final return outside the `try`, made the second scan use
  `if (active) continue;`, and read the ship id through the inline
  `SQC_SHIP_OBJECT::GetId()` accessor. That reproduces the reference EH state
  reset, the second-loop indexed active check, and the two inlined-getter
  temporaries (`[ebp-0x24]`/`[ebp-0x28]`); Accuracy/Progress **87.01 ->
  87.21**, 57 / 84 exact rows.

- `SQUAD_CONTROL::FindPlayerIndex` **88.24 -> 100.00**: dropped the redundant
  `m_shipCount <= 0` guard before the loop; the loop's own `i < m_shipCount`
  test reproduces the reference single initial `test edx, edx` and shared
  `or eax, -1` exit.

- `SQC_PATH::ResolveIni` **88.89 -> 100.00** and `SQC_PATH::GetString`
  **81.82 -> 100.00**: the reference returns no value on these paths (callers
  ignore EAX; the tail leaves EAX from the inlined `strcpy(source, destination)`
  or the lookup call). Changed both methods to `void` and updated the catalogue
  symbols to `?ResolveIni@SQC_PATH@@QAEXPAD@Z` /
  `?GetString@SQC_PATH@@QAEXPADPBD@Z`; ordered `cursor = source` before
  `SQC_FindChar` as in the reference, used `strcpy(source, destination)` for
  the tail, and dropped the explicit return paths in `GetString`.

## Third-pass improvements

- `SQC_IDF::LoadRecord` **91.53 -> 100.00**: removed the redundant
  `cacheCount > 0` guard around the cache lookup loop and referenced
  `m_cache[m_cacheNext]`/`m_cacheIds[m_cacheNext]` directly instead of a
  local `slot`, so VC6 emits the reference branch/lookup and repeated
  `m_cacheNext` reload/addressing shape.
- `SQC_IDF::FindField` **93.48 -> 100.00**: dropped the `(int)` cast in the
  `m_fieldCount` loop condition so VC6 emits the reference unsigned
  `jbe`/`jb` comparisons, and added the `__strcmpi` `LIBRARY` marker at
  `0x1000d2e0` so the reference call resolves (also `FindRecord` **86.49 ->
  90.09**).
- `SQC_IDF::FindRecord` **90.09 -> 100.00**: removed the redundant
  `m_recordCount` guard, used `dword` loop counters so VC6 emits the
  reference unsigned `jbe`/`jb` comparisons, and swapped the second
  `_stricmp` arguments (`m_fields[i].value`, `value`) to match the
  reference push order.
- `SQUAD_CONTROL::ActivateSelection` **88.64 -> 100.00**: corrected the
  signature to `void` (the only caller discards the result, and a `void`
  epilogue leaves the reference's `m_shipCount`-in-`eax` return path
  without a reload), converted the two entry scans to `for` loops, and
  made the current-ship flag assignment conditional; the 935-byte body is
  byte-identical to the reference.
- `SQUAD_CONTROL::f4` **3.33 -> 37.31**: rewrote to the reference shape with
  one shared function-scope `v32`/`v35`/`rect`/`v40`, shared loop index `i`,
  `size[2]` output for `m_api->v29`, unconditional `player->m_94`, reference
  `v38` flag tests, shared `m_entries[i]` accesses (no reference locals),
  `{ 0 }` + right/bottom RECT resets, and the `m_65898` 1/4/5/3 blocks and tail
  restore loop in reference order.
- `ICON_HP::ICON_HP` **57.14 -> 100.00** (`memset(&m_rect, 0, sizeof(m_rect))`);
  `ICON_HP::Update` **35.99 -> 45.29** (compute `du` early, reload `m_owner`
  across `Flash` calls instead of keeping a local `ship`).
- `SQC_SHIP_DATA::Init` **33.78 -> 38.22**: `{ 0 }` + field RECT init,
  RECT declarations before `m_font`, matching frame `0x223f8`.
- `SQC_ACTION_ICON::Setup` **41.79 -> 49.26** and `SQC_COMMAND::Setup`
  **53.88 -> 56.36** (RECT declaration order gives reference frame sizes).
- `SQC_SHIP_INFO::Init` **40.23 -> 42.29** (RECT declaration order);
  `SQC_SHIP_DATA::Draw` **60.78 -> 64.36** (zero-init `rcFlag`, compute
  `x`/`y` before `v22`); `SQC_SHIP_INFO::Draw` **53.08 -> 56.53**.
- `SQUAD_CONTROL::SelectNextShip` **83.40 -> 100.00**: both scans are plain
  `for` loops over `m_shipCount` with the inactive-ship return block inside
  the loop body; this reproduces the reference rotated loop tests, shared
  epilogues and block layout.
- `CreateEntity` **98.08 -> 100.00**: marked the CRT bodies `??3@YAXPAX@Z`
  (`0x10007563`) and `??2@YAPAXI@Z` (`0x10007611`) as `LIBRARY`, so the
  operator-new/delete call targets resolve on both sides across the module;
  `SQUAD_CONTROL::Init` **70.46 -> 70.70**, Accuracy **84.83 -> 85.10**.
- `SQC_SHIP_OBJECT::FindItemIndex` **91.89 -> 100.00**: eliminated the local
  `entry` pointer and used `m_itemNames[i]` directly, so VC6 emits the
  reference `mov eax, [ebx+0xa5c]; add eax, esi` sequence.
- `SQC_QUAD::SetupEx` **91.80 -> 100.00**: assigning the 12 UV sums in
  canonical face order (faces 0..5, each `.a` then `.b`) makes VC6 emit the
  reference x87 spill/reload pattern and `mov eax, 1` placement exactly.
- Pass2 kept: `ICON_HP::SetState 96.15`, `ICON_HP::Flash 96.88`,
  `DelAllShips 97.44`,
  `ICON_HP::SetupEx 73.39`, `SQC_FindChar 61.08`,
  `Realize 44.71`, `ProcessMessage 46.72`, `AddShip 57.38`, `DelShip 74.29`,
  `AddAllShips 94.64`.

## SQC_SHIP_INFO::Init closure (2026-12-25)

`SQC_SHIP_INFO::Init` **42.29 -> 100.00** (instruction-identical,
`0x100021f0`, 280 bytes). The reference RECT schedule closes when `rect`,
`texRect` and `srcRect` all use the `memset`-then-field idiom in declaration
order `rect`, `texRect`, `srcRect`, and the `SetupEx`/`LoadFontPage` calls read
`m_service`/`m_api` instead of keeping the parameters live across the call,
which frees `ebx`/`edi` for VC6's zero-register rematerialization. Module
Accuracy/Progress **96.60 -> 97.28**, 76 / 84 exact rows, `.text` parity
`0xc36a`.

## SQC_SHIP_DATA::Init closure (2026-12-25)

`SQC_SHIP_DATA::Init` **38.22 -> 100.00** (465 / 465 instructions,
`0x10002ad0`). The reference shape is closed by using `m_service`/`m_ship`
through the object (freeing `ebx` for `this`), reusing the three existing
`rect`/`texRect`/`srcRect` locals for the flag setup, and keeping the fallback
paths as negative checks with `LoadTextureResource` inlined as the `SetupEx`
texture argument. RECT setup uses the `memset`-then-field idiom; the flag
branch reuses the locals in order `rect`, `texRect`, `srcRect` (all three reset
before `flagIcon`). Added the `__chkstk` `LIBRARY` symbol at `0x10007410` so
the stack-probe call resolves on both sides. Module Accuracy/Progress
**97.28 -> 98.02**, 77 / 84 exact rows, `datacmp` 137 variables / 0 issues,
`verexp` empty, `.text` parity `0xc45a`.

## Audit evidence

- `blindspots.py --module SQUAD_CONTROL`: 282 reference procedures; 93 annotated
  at start, 0 interior-only; `documented-unannotated: 2`; **`gap-unexplained: 0
  (0 with non-padding bytes)`**; 187 blind procedures (all CRT/library/startup);
  Ghidra 274 procedures / 247 same-start / 35 IDA-only / 0 Ghidra-only;
  structure 961 starts, 276 IDA starts reached, 262 confirmed, 9 outside-IDA
  starts **0 strong**.
- `structure_audit.py --module SQUAD_CONTROL`: whole-image unexplained spans
  `padding=3114B/27s, data=62B/2s, code=27B/1s, unclassified=131B/14s`; in the
  module code range `0x10001000..0x10007029` the only non-padding span is the
  1-byte `unclassified` tail `0x100027ab` of the `SQC_SHIP_INFO::Draw` switch
  byte table (documented in the catalogue; not code). Other in-range spans at
  `0x10004ff5`, `0x1000691e`, `0x10006a0d`, `0x10006a9a` are padding after
  walked bodies/NOP fill; the 27-byte `code` span `0x1000b4b5` and all other
  unclassified spans are CRT `>= 0x10007029` or the 13 `SEH_*` scope
  descriptors at `0x1000d370..0x1000d430`.
- Gap documentation (in `reccmp/annotations/SQUAD_CONTROL.cpp` comments):
  `0x10002797` alignment + `SQC_SHIP_INFO::Draw` switch tables; `0x10003693`
  alignment before the `SQC_IDF` scalar deleting destructor; `0x10004f87`
  alignment + `f5` key-handler switch tables (IDA `coverage.before` does not
  split `ProcessMessage` at `0x10005020`); `0x1000d36c` padding + `__ehhandler`
  tail thunks before `0x1000d370` in the CRT/library region.
- 13 EH functions carry 13 pairs of catch funclets and 13 `SEH_*` descriptors;
  these are compiler-generated EH parts, not separate module bodies.

## Remaining residues (functional identity reached)

Every reference module body has an implementation, including both catch
handlers on all 13 EH functions. All 84 module rows are matched; the 2
non-exact rows in the current report are `SQC_ACTION_ICON::Draw` 94.42% and
`CycleCommandNext` 96.74%. The other 13 previously non-exact EH rows
(`ICON_HP::Realize`/`SetState`/`Flash`, `Init`, `ProcessMessage` both
overloads, `Execute`, `Realize`, `ADD_sco`, `ADDALL_sco`, `DELALL_sco`,
`DEL_sco`, `SelectOtherPrev`) were only unresolved symbol labels on the
`throw 0` descriptor push and `__CxxThrowException@8` calls; marking the
reference `_TI1H` at `0x1000e8b0` (GLOBAL) and `__CxxThrowException@8` at
`0x100073ce` (LIBRARY) resolves them and moves all 13 rows to 100.00%.

`SQUAD_CONTROL::ProcessMessage(dword,dword,dword)` is **100.00%**
(`0x10004570`, instruction-identical, 0 diff). The entity-lookup block closes
when the `GetEntity` argument reads the member element directly,
`m_entries[m_selectedIndex].m_data.m_target->m_id`, instead of through the
`targetObj` local. VC6 then CSEs the load into `esi` while keeping the
assignment home store/check in `eax` (`mov esi,[...]; mov eax,esi;
mov [ebp-0x68],eax; cmp eax,edi`), matching the reference register allocation
through the entity sends and eliminating the downstream tail-merge
difference. All statements, calls, branches, handlers and data references
match the reference; the catch handler's `throw 0` descriptor push resolves
through the `_TI1H` GLOBAL marker and its `__CxxThrowException@8` calls
through the LIBRARY marker.

Notable structural causes:

- `f4`/`f5`: the reference uses a compact LIFO local frame (`0xb0`/`0x78`)
  with shared function-scope RECTs and one `int eventBuf[18]`; our f4 frame is
  `0xb0` and instruction order now follows the reference, but VC6 assigns the
  local variable slots in a different permutation (matching stack-slot
  allocation requires the reference's exact statement/liveness shape; declaration
  permutations do not change it). `f5` keeps its committed block-scoped form
  with equivalent logic/EH handlers.
- `SQC_SHIP_DATA::Draw` is closed at 100.00% (see the 2026-12-26 closure
  section); the earlier `0x14` frame gap was the missing 16-byte `RECT_F`
  `pos` local whose `.left`/`.top` fields occupy `-0x10`/`-0x04`.
- `SQC_ACTION_ICON::Draw` (94.42%): both `SetupEx` branches, the merged
  `SetColor` constant push and the trailing `SetRect` are instruction-identical
  and the body is 98 instructions. The residual is the VC6 C2 prologue
  register-allocation / scheduling tie-break: the reference places
  `mov edi, 0x40` between the zero stores, tests with `cmp esi, ebx`, and keeps
  `mov [esp+0x14], ebx` before the branch, while the reconstructed source emits
  `test esi, esi` and the rearranged zero-register setup/branch displacement.
  Tried RECT declaration order, aggregate/memset/field initializers, statement
  interleavings, local aliases/caches, local/parameter names, conditions,
  redundant field writes, and optimization-flag/pragma variants in a scratch
  TU: the reference shape is a C2 allocator/scheduler tie-break over the same
  statements, not a missing statement or handler.
- `CycleCommandNext` (96.74%): register-allocation / scheduling tie-break over
  the same statements; all reference branches, calls, event format globals and
  string/table data are present and `datacmp` is clean.
- `SQC_FindChar` **97.62 -> 100.00**: closed by porting the shared scanner
  idiom already verified in `ABORDAGE_LOADER`/`MENU`/`SHIP`/`ISLAND`:
  `goto fail`/`goto found`, `if (textLen > 0)` with `spilledLength = textLen`
  inside the guard, `do/while (pos < textLen)` + `goto fail`, and the dead-path
  `if (spilledLength == 0) goto fail;` tail. VC6 hoists the length store and
  emits the reference `mov eax,[esp+0x18]; test eax,eax; je` (177 bytes, 84/84
  instructions exact), with the same C4700 dead-path warning as the sibling
  modules. The dead-path `spilledLength` local and `goto fail`/`goto found`
  search idiom are not yet listed in `docs/style-rules-audit.md` §8.34 (open
  style-audit item, B08-SQUAD_CONTROL-m1). Module Accuracy/Progress
  **99.27 -> 99.54%**, 79/84 exact rows,
  `datacmp` 138 variables / 0 issues (at that pass).
  `GetString`: branch/register tie-breaks and the original
  fall-through/missing-return epilogue shape; semantically identical for
  normal callers.
- `AddShip`: reference has a dead `ent->m_08` read into an unused local; our
  clean source omits it. The remaining differences are address recomputation
  and `SQC_ENTRY &` shape.
- `SQC_IDF` scalar deleting destructor is exact at 100.00%: the reference at
  `0x100036a0` calls the out-of-line destructor `0x100036c0` (which sets the
  vftable and jumps to `Close`), and the selected `??_ESQC_IDF` COMDAT comes
  from `h_idf.obj` (destructor declared only), not the inlined copy emitted in
  `h_idg_header.obj`; the latter name was chosen so both PowerShell
  `Get-ChildItem` orderings put `h_idf.obj` first and keep `h_idf` plus the
  folded `Entity` `Execute` stub as the link representatives.

Catalogue review note: `ref_inventory --check-catalogue` reports one extra
marker on a library body, `0x100076d7` (`DllEntryPoint` / our
`__DllMainCRTStartup@12`), matching the CRT startup marker convention used by
other modules; `--nolib` excludes it, so `function_count` is the reference 84.

## Missing LIBC members closed (2026-12-19)

`tools/recon/targets.json` adds `/INCLUDE:__allmul` and `/INCLUDE:__allshl`, restoring the reference `LIBC.LIB` members `llmul.obj` and `llshl.obj`. The missing-code scan is clean (no ref-only or ours-only code members), imports are identical to the reference, and `.text` parity is `0xc0ea` accepted/analysis (reference `.text` `0xc43a`). Metrics: `reccmp --nolib` 85.95% with 84/84 Implemented, `datacmp` 137 variables / 0 issues, all 3 vtables 100%, `verexp` empty. Remaining Rich differences are `0xc1c7b` AliasObj and closure counts (`0x10000 55/54`, `0xa1fe8 69/59`, `0xb20ff 11/18`); no missing library code remains.

## Parser boundary audit (2026-12-26)

The independent boundary audit (`docs/parser-boundary-audit-2026-12-26.md`; full per-project report `reports/reccmp/parser-boundary-audit-2026-12-26.md`) confirms **13** repaired function boundary/instruction-set row(s) in this target; all now match the independent oracle (`ok`, or adjudicated `eh_outside_limit` warning only).

- EH funclets: 13

Changed rows: `0x10001be0` ICON_HP::Realize, `0x10001fc0` ICON_HP::SetState, `0x100020b0` ICON_HP::Flash, `0x10003ed0` SQUAD_CONTROL::Init, `0x10004570` SQUAD_CONTROL::ProcessMessage(unsigned long, unsigned long, unsigned long), `0x10005020` SQUAD_CONTROL::ProcessMessage(unsigned char *), `0x10005140` SQUAD_CONTROL::Execute, `0x100053d0` SQUAD_CONTROL::Realize (+5 more; see report).

Canonical `--nolib` and `_full` reports were regenerated after the parser boundary fix.


## Shared 0xA60 player/ship canonicalization (2026-12-28)

`SQC_SHIP_OBJECT` (and its `SQC_SYSTEM` typedef) was replaced by the canonical
`COMMON_H` `PLAYER` class; its methods remain in `i_system.cpp` /
`i2_system_names.cpp` as `PLAYER::*` and its `GetId()` accessor is the shared
inline `PLAYER::GetId()`. `SQC_SHIP_DATA` stays module-local: it is a 0x33C-byte
UI panel object (service/api/ship pointer, three `SQC_QUAD`s, font, class text,
action index and target pointer) stored inside `SQC_ENTRY` at +0x31C, not a
0xA60 player/ship record. This is an intentional exception.

## Batch G message cursor / codegen cleanup (2026-12-30)

Reccmp --nolib: SQUAD_CONTROL: acc 99.89->99.75 (d=-0.14) rows=87->87 fc=84->84 changed=1
Changed rows (compiler scheduling / register / stack-frame tie-breaks from the typed cursor or field API; bodies verified functionally identical):
- 0x10005020 match SQUAD_CONTROL::ProcessMessage(unsigned char *):1.0000->SQUAD_CONTROL::ProcessMessage(unsigned char *):0.8788
SQUAD_CONTROL ProcessMessage uses typed cursor Peek+Skip; remaining diff is EH stack-temp/register tie-break.


## Batch G regression closure (2026-12-30)

Reccmp --nolib: Accuracy **99.89%**, Progress **99.89%**, Implemented **84/84**; rows vs `baseline-batchG`: no score regression.
- `SQUAD_CONTROL::ProcessMessage` restored by reference-returning `PeekWord` and typed cursor pointer forms; row matches baseline.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `a_helpers.cpp`, `c_icon.cpp`, `e_entity.cpp`, `g_path.cpp`, `h_idf.cpp`, `h_idg_header.cpp`, `i_system.cpp`, `k1_helpers.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.


## P5 named constants

- Touched files: `0_data.cpp`, `SQUAD_CONTROL.h`, `b_quad.cpp`, `c_icon.cpp`, `e_entity.cpp`.
- Replaced literal loop bounds and fixed-array capacities with `sizeof(array)/sizeof(array[0])` and named capacities where applicable; no layout or behavior change and all 105 reccmp rows remain at baseline.
- `g_actionText`/`g_commandText` use the existing `SQUAD_ACTION_COUNT` (4) and `SQUAD_COMMAND_COUNT` (5) row counts and new `SQUAD_TEXT_CAPACITY = 0x80` in `SQUAD_CONTROL.h`/`0_data.cpp`.

## Style-rule audit (SQUAD_CONTROL)

- Tree state: branch `main`, HEAD `d16d90a1`; unstaged batch S-1 edits (SM-02).
- Scanner: `python tools\recon\style_rules_scan.py --module SQUAD_CONTROL --include-exempt --json %TEMP%\opencode\style-audit-after-s1.json`
- Summary: before candidate=3 (r6 3) -> after candidate=0; fixed 3, retained 0. Final global scan candidate 549; SQUAD_CONTROL candidate 0.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-5, 7-8 | 0 | 0 | - | - |
| 6 names | 3 | 3 | fixed 3 | `b_quad.cpp:57-66`/`c_icon.cpp:66-75` `du2` -> `duFinal` (bucket 14 preserved; `SQC_QUAD::Setup`/`ICON_HP::Setup` stay 100.00%); `c_icon.cpp:104-124` `w` -> `uvIncrement` (bucket 7 preserved; `ICON_HP::SetupEx` 100.00%); §8.34 |

- Retained exceptions: none.
- Original-engine bug references: none new; GOG patches: none.
- Cross-module checks: `SQUAD_CONTROL.h` unchanged; changed `.cpp` locals only; only SQUAD_CONTROL rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0xc42a` bytes on both sides.
  - reccmp --nolib: 84/84 implemented, Accuracy/Progress 99.89% (equal baseline; `SQC_ACTION_ICON::Draw` 94.42%, `SQUAD_CONTROL::CycleCommandNext` 96.74% residues unchanged); canonical JSON matches baseline semantically.
  - datacmp: 26 variables / 0 issues; verexp: empty; reccmp-vtable: 3/3 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: pre-existing residues unchanged; no open questions.

## Original bug fixes (2027-01-02)

- #220: Zero-initialize SQC_QUAD faces in constructor and on failed Setup, and skip Draw when service is missing or texture is invalid.
- #221: Bound SQC_COMMAND::SetText copies to SQUAD_CONTROL_TEXT_CAPACITY with guaranteed NUL terminator.
- #222: Close handles/free allocations on IDF Open/LoadIndex failures, reject invalid handles in Close, bound filename copy, validate header/record reads, reject negative records, update m_currentRecord on cache hits.
- #426: Reject NULL m_playerShip in Init and move/guard player dereferences in ProcessMessage, Boarding command, and Realize state flags.
- #427: Initialize m_api/m_font with INVALID_FONT in SQC_SHIP_DATA/SQC_SHIP_INFO/SQC_COMMAND constructors and guard destructor ReleaseFontPage calls.
- #428: Roll back marker entity deletion, SetEvent registrations, and SetWatcher when Init fails after creating them.
- #429: Add explicit return 0 to SQC_SHIP_DATA::Draw paths and fix IDF Close(-1), cache-hit m_currentRecord, and failure cleanup.
