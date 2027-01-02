# Boarding (`Boarding.dll`) reconstruction notes

## Summary

| item | value |
|---|---|
| target | `Boarding` (`Boarding.dll`, 105-target family) |
| toolchain | VS6 SP3 (`C2` 12.00.8447, module objects `0x0b/8447`; 11 module TUs) + RTM `VC98\LIB` (`0x0a/8168`); `/ML`, `/GX-` |
| target flags | `libs: ["winmm.lib"]`, `cflags: ["/Od", "/Og", "/Oi", "/Ot", "/Oy", "/Ob1", "/Gs", "/Gy", "/Ow"]` |
| fingerprint | `LIB-DIFF`: module objects match `0x000b20ff x11`; reference-only `0x000c1c7b x1` (product 12 build 7291); CRT count diffs `0x10000 55/53`, `0xa1fe8 82/74`. No compiler mismatch. |
| reccmp (`--nolib`) | **99.77% Accuracy / 99.77% Progress**, **115 / 115 Implemented** (100.00%); 2 rows below 100 |
| `.text` | `0xdbea` accepted/analysis on both sides; reference `.text` `0xdbfa` |
| datacmp | **19 variables, 0 issues** (all `MATCH`) |
| vtables | **12 found, 100% match** |
| verexp | **empty (0 differences)** |
| inventory | 114 module bodies + 1 compiler-generated camera scalar deleting destructor (`0x100051c0`, inventory `unknown`); `--check-catalogue` reports no missing module body |
| blind-spot audit | `blind: 0`, `documented-unannotated: 15`, `gap-unexplained: 0`; `structure: 8 outside-IDA (0 strong)`; in the module range `0x10001000..0x10007890` every structural span is `padding` (`0x10006576`, `0x10006b3a`, `0x10007269`) |
| source | `sd1_source/Boarding/{Boarding.h,0_data.cpp,a_base.cpp,b_actor.cpp,c_player.cpp,d_fighter.cpp,e_boarding.cpp,e_init.cpp,f_loading.cpp,g_idf.cpp,h_hud.cpp,j_player.cpp}` (11 TUs; matches the reference Rich `0xb20ff x11` module-object count) |
| catalogue | `reccmp/annotations/Boarding.cpp` |

The second pass removed the review-flagged style violations and improved the
low source-shape rows without losing functional identity: every reference
module body still has a recompiled counterpart, all vtables and data match,
and the blind-spot audit is clean. Accuracy is not 100% closure; remaining
rows are compiler/source-shape residues (no missing statement, handler, or
body). The target remains IN PROGRESS in `plan.md`.

### Second-pass changes

- `CBOARDING_CAMERA::Update` (`0x100052f0`) is now 100%: each locked-button
  branch keeps a separate `elevationAngle` local for the `sin` y update and
  `elevationZ = m_target->elevation` for the `cos` z update alongside `yawCos`.
  The reference allocates the z elevation local to the memory home (`mov
  ecx,[target+0xc]; mov [esp+0x14],ecx` then `fld [esp+0x14]; fcos`), keeps
  the y local's value on the x87 stack for `fsin`, and stores `yawCos` in the
  frame slot (`fstp [esp+0xc]`, `push ecx`/`pop ecx`). With the single shared
  elevation local the compiler kept it in x87 across both `sin` and `cos` and
  emitted an extra `fld st(0)`; the two-local shape reproduces all 152
  reference instructions.
- `CBoarding::ProcessMessage(unsigned long, unsigned long, unsigned long)`
  (`0x100027d0`) is now 100%: assigning the looked-up key back to `wParam`
  reuses the argument slot (`mov [ebp+arg_4], edi`), writing the `0x101` case
  as `if (!m_battleOn)` with the key-release branch first flips the inner
  branch to the reference `jnz` layout, and passing direct `(float)`
  conversions of the cursor-delta expressions to `m_camera.AddDelta` produces
  the reference `0x20` frame, `point` slot and interleaved `fild`/`push`/`fstp`.
- `CBoarding::OnActorHit` (`0x10004b20`) is now 100%: the actor branch is
  written as `actor != m_actorLeft` with `g_strLll` for the won path and
  `g_strLll_2` for the lost path, producing the reference non-equal-first block
  layout and per-branch string pushes. The rounding pass stores the rounded
  turn count in a float local and tests the raw `angle` before scaling so VC6
  keeps `angle` in `x87` across the duplicated `__ftol` branches. Copying the
  remainder base before subtracting (`remainder = remainder - ...`) and storing
  `m_cameraDirection = (remainder >= 0.0f)` followed by `m_orbitSpeed = 0.0f`
  reproduces the reference `fsubp`, `mov eax,1`/`xor eax,eax` and store order.
- `CBoarding::LoadDecoration` (`0x10003c80`) is now 100%: its locals follow
  the `/Od` name-hash frame order (`nationName`, `bName` -> `endName`,
  `entityPtr`, second-block `field`/`rec`), `idf.Close()` belongs inside the
  successful `Open` branch, the "none" tests use the reference 4-byte tag
  compare, `m_fort` drives the Kayuta fallback (`if (!m_fort)`), and the
  trailing returns after the catch throws reproduce the two extra reference
  return-temp frame slots. The reference `0x10007b80` CRT alias is catalogued
  by our PDB survivor name `__chkstk` (the same `CHKSTK.OBJ` address also
  exports `__alloca_probe`), closing the call-target comparison.
- `CBoarding::ProcessMessage(LPBYTE data)` (`0x100026f0`) is now 100%: the
  `/Od` block-scope name-hash order places `head` (bucket 2) before
  `initialized` (bucket 3), the shared `return 0` block follows the main
  epilogue, and the payload pointer advances through `MESSAGE_CURSOR::payload`.
- `CreateEntity` now uses the clean secondary-base conversion
  `static_cast<Entity *>(obj)` instead of `(char *)obj + 4`; it reaches 100%
  and produces the reference `add eax,4` conversion.
- `f_loading.cpp` reads the three `"none"` 4-byte prefixes through the typed
  dword view `*reinterpret_cast<const dword *>(nationName/field) ==/!=
  0x656e6f6eUL`, preserving the reference `cmp dword ptr [reg], 656E6F6Eh`
  4-byte prefix semantics without a C-style cast dereference.
- `CBoarding::LoadMan` (`0x100040d0`) is now 100%: the reference try-scope
  locals (`model`, `manFile`, `field`, `index`, `nameLen`) reproduce the `/Od`
  name-hash frame slots, each model-record match branch repeats the inline
  `strcpy` and jumps to the single send/cleanup exit (`goto send`), the `%i`
  and `.cff` literals are `STRING` catalogue entries, and one unreachable
  trailing `return -1` after the `catch (int e)` throw reproduces the reference
  `this`/compiler-temp stack layout (frame `0x222fc`); the `throw 0` descriptor
  push matches through the `_TI1H` GLOBAL marker at `0x1000fb20`. The
  unreachable `return -1;` is retained as the documented B08-Boarding-M2
  exception in `docs/style-rules-audit.md` §8.19 (clean removal was measured
  at 97.49%).
- `CBOARDING_ACTOR::m_34` was corrected from a 16-bit field to `dword`
  (reference reads/writes `[esi+34h]` as a dword), and `StartAction`'s `flags`
  parameter is `dword`. `StartAction` rose from 58.20% to 74.40%.
- `CBOARDING_ACTOR::Advance` (`0x10001930`) is now 100%. The action-position
  and power updates are factored into `MoveActionPos`/`ReverseActionPos` and
  `SpendActionPower` inline helpers (the inline boundaries reproduce the
  reference `fstp` position store and reload under `/Ow`), the power expression
  keeps the `(power * speed) * stepTime` grouping, the forward-fallthrough
  `flags & 0x10000` tests match the reference branch order, the clamp stores
  order `m_actionPos` before setting `m_actionFlags`, the event-7 action id is
  read through `m_actions[m_currentAction]`, and the reverse-direction event
  resets `m_eventPos` to `-1000000.0f` (the reference stores `0xc9742400`).
  The health branch is written `m_health > 0.0f` so regeneration is the
  fallthrough path.
- `CBOARDING_PLAYER::OnKeyUp` cases were reordered to 30..33, 34, 28, 29 and
  now match 100%.
- `CBOARDING_PLAYER::OnKeyDown` is now 100%: splitting the start gate into
  `if (GetCurrentActionId() < BRD_ACTION_HIT_2) canStart = true; else { ... if
  (ratio < 0.8) canStart = false; else canStart = true; }` keeps `canStart` in
  `al` and the zero constant in `bl` (matching the reference `cmp cl, bl`,
  `test ah, 1` and shared `bl` zero stores), and reading
  `m_opponent->GetCurrentActionId()` separately in both block cases' `< || >`
  test reproduces the reference three-call sequence.
- `CBOARDING_HUD::SetHealth` is now 100%: each `m_isLeft` branch stores
  `m_healthFaces[2].x`/`[3].x` and returns (reproducing the duplicated
  epilogues), and the else branch uses `panelRight` directly so VC6 emits the
  shared `fsubr [esp+4]` memory operand instead of reloading it.
- `CBOARDING_ACTOR::OnEvent` (`0x100014d0`) is now 100%: the switch fall-through
  for ids 102/103 into 101/104 and case 130 first match the reference jump
  table; `deathId = (rand() & 1) ? 0x29 : 0x2A` produces the `and al,bl; neg
  al; sbb eax,eax; add eax,0x2a` sequence; `if (!m_dying)` places the rand
  branches before the death block, and the leaf `return` exits duplicate the
  reference epilogues. The local `float ratio` is shared between the case 6
  ratio computation and the case 3 `SetActionPos` choice so both use the id
  parameter's stack slot. `CBOARDING_ACTOR *opponent = m_opponent` around the
  ratio expression gives the two callee-saved registers (id `ebx`, opponent
  `edi`) and forces the constant-1 byte register `bl`. Finally, the redundant
  `if (eventFlags) return;` guard before the case 6 final return is removed by the
  compiler, but keeps the `eventFlags` parameter stack object live on the case 6 path
  during `/Og` frame packing, so the shared float local is packed into the id
  argument slot `[esp+0x18]` instead of the eventFlags slot `[esp+0x1c]`; this is the
  reference frame layout. The guard/returns are retained as the documented
  B08-Boarding-M2 exception in `docs/style-rules-audit.md` §8.19 (clean
  removal measured 97.17%).
- `CBoarding::EndBoarding` is now 100%: it uses nested `if`/`else` leaves
  with a single `m_ended = 1` at the end of the `try` block (so VC6 duplicates
  the leaf epilogues), block-scope `PLAYER *`/`char *` locals for the
  reference stack slots, literal `"_"` arguments for the inline `strcat`
  shape, and `STRING` catalogue markers for the two underscore literals.
- `CBOARDING_ACTOR::LoadActionFile` (`0x10001e60`) is now 100%: it returns
  `byte` with `return 0;`, iterates `g_actionDefs[i]` directly (strength-reduced
  to the reference pointer slot), indexes `m_actions[m_actionCount]` per access
  instead of caching an entry pointer, initializes `cap` at function scope,
  tests the four power bounds in the reference positive (`> 0.0f`) form, and
  splits the two `Open` checks through a `BOOL opened` local so VC6 emits
  `cmp eax, ebp` at both calls. The filename strings are reference string
  literals (`"resource\\worlds\\characters\\"`, `"_b.idf"`) with `STRING`
  markers; their obsolete global arrays were removed from `0_data.cpp`.
- `CBoarding::LoadActions` now returns explicitly at the end of its try block;
  VC6 suppresses the full EH state reset (`mov [ebp-4], -1`) on that return
  path, matching the reference epilogue and raising the row from 94.02% to
  100%.
- Style audit: no raw pointer arithmetic and no C-style cast dereferences remain
  in `sd1_source/Boarding`; the three `"none"` prefix tests use the typed
  `*reinterpret_cast<const dword *>(...)` view matching the reference
  `cmp dword` form, and no `volatile`, inline asm or dummy locals remain.
  `#pragma optimize` is present around `CBOARDING_ACTOR::StartAction`
  (`b_actor.cpp:105,157`) and `CBOARDING_IDF::FindName` (`g_idf.cpp:176,191`)
  (see the pragma notes below); these directives are documented in
  `docs/style-rules-audit.md` §8.19 (B08-Boarding-m1).
  `LoadDecoration` retains the reference `(char *)` string-pointer
  conversion (`nationName = (char *)idf.FindField(rec, nationName)`); event
  null pointers and log-string casts are unchanged. `LoadMan` retains the
  reference shared-exit `goto send`/`send:` control flow (documented in the
  Style-rule audit section). `mi.obj` was the old MI probe object and was
  deleted.
- `CBoarding::Release` now uses the reference catch shape (`catch (char *e)`
  passing `e` to `AppendTrace`, then `throw 0`) verified from the xdata catch
  descriptor (`.PAD`, flags 0, offset `-0x18`) and the typed `__TI1H` rethrow.
  This restores the reference `0x34` frame size and the row to 100%.
- `CBOARDING_PLAYER::Update` (`0x10006b60`) is now 100%: REA IDA/Ghidra shows
  each block-request branch calls `m_opponent->GetCurrentActionId()` three
  times (`< 0x65`, then `> 0x6C` after the first test) rather than reusing a
  cached local. Restoring the repeated calls removes every instruction/branch
  difference; `.text` parity remains `0xd97a` accepted/analysis.
- `CBOARDING_FIGHTER::AttackHit` (`0x100075d0`) is now 100%: using
  `m_opponent` directly for the null check and the action-flags test instead of
  caching it in a local reloads the pointer after the action calls, matching
  the reference `mov eax, [esi+0Ch]` / `test byte ptr [eax+34h], bl` shape and
  the later `ClampWeights` register selection.
- `CBOARDING_ACTOR::GetActionPos` (`0x10001480`) is now 100%: returning
  `fabs(start_action - m_actionPos)` directly emits the reference `fsub` + `fabs`
  sequence instead of the compare/branch/negate form.
- `PLAYER::CalcLevel` (`0x100067a0`) is now 100%: keeping `remaining = xp`,
  declaring `level` before `step`, and using a `while (true)` loop with
  `remaining -= step` directly avoids VC6's first-iteration constant peeling
  and reproduces the reference's 55-byte loop and register allocation.
- `CBOARDING_ACTOR::CalcDamage` (`0x100022e0`) is now 100%: using
  `m_opponent` directly for both reads instead of caching it in a local removes
  the extra callee-saved register (`edi`) and reproduces the reference frame,
  reload order around `rand()`, and FPU comparison/store sequence.
- `CBOARDING_HOOK::ToggleSwords` (`0x10005bb0`) is now 100%: the two out
  parameters are function-scope uninitialized dwords (`sub esp,8`, no zero
  stores), and each condition reads `item->tag` directly instead of a local
  copy. VC6 CSE keeps the tag in `ecx`, promotes the `~2u` mask to `ebx`,
  reloads `side` into `cl` after the call, and tail-merges only the final
  `item->flags` store, matching the reference bytes.
- `CBoarding::Init(PLAYER *, PLAYER *)` (`0x10003000`) is reconstructed in its
  own translation unit `e_init.cpp` (the 11th module object; `targets.json`
  gives that file `/Oy-`, matching the reference's repeated epilogues while
  the other `e_boarding.cpp` methods keep the module's `/Oy` codegen).
  REA IDA lists the function as `0x10003000` size `0xc79` (3193 bytes); the
  argument names `RealPlayer`/`RivalPlayer` are confirmed by the reference
  log string at `0x1000f25c`
  (`"CBoarding::Init(PLAYER * RealPlayer, PLAYER * RivalPlayer)"`). Its outer
  frame locals use the `/Od` name-hash order (`rivalPower`, `rightName`,
  `realPower`, `layerPtr`/`minCrew`, `mansPos`,
  `cameraDesc`/`currentNode`/`leftName`, `highestCrew`, `lightEnt`), the view
  descriptor is the canonical `ENGINE_CAMERA_RECORD`, the view fields restore
  0.6f (`0x3f19999a`), the CVECTOR light arguments are inline temporaries,
  `InitActorState` is an inline helper, and the min/max crew comparisons load
  both real values before comparing. The `!m_api` check is structured so the
  LoadDecoration call sits in its `m_api` branch and shares the reference tail
  epilogue. All 1568 real reference instructions match; the row reports
  99.56% only because reccmp's reference window extends from the `0x10003000`
  marker to the next marker `0x10003c80` and includes the seven trailing
  alignment `90` NOP bytes after the final
  `call __CxxThrowException@8` at `0x10003c74`. The PDB extent of our function
  is the same `0xc79` bytes (IDA size), so those bytes are linker alignment
  padding, not function code.
- `CBOARDING_ACTOR::StartAction` is now 100%: the condition uses `fabs`
  directly, `m_actionFlags ^= 2` follows the `m_hitPos` assignment in the
  reverse branch, and `m_actionPos` is a nested conditional expression.
  VC6's `/Ow` implies `/Oa` (`c2/ilread/apply_function_optimize_flags.c` sets
  `g_opt_assume_no_alias` when `g_opt_assume_no_alias_across_calls` is set), so
  the alias refinement treated the `m_actions` entry pointer as disjoint from
  `this` fields and the scheduler hoisted the condition/branch x87 loads above
  the `[esi+0x34]`/`[esi+0x24]`/`[esi+0x28]` stores. Wrapping the function in
  `#pragma optimize("aw", off)` / `#pragma optimize("", on)` restores the
  conservative alias order and matches all 123 reference instructions; the
  pragma is scoped to the function and leaves the rest of the TU unchanged.

## Structure and layout

- `CBOARDING_BASE : Entity` (`0x158` bytes, vtable `0x1000f0d8`, `Entity` base
  vtable `0x1000f104`) carries the shared `m_values` block at `+0x140` and
  implements the `Entity` overrides plus `SetValue` and `Set6`.
- `CBOARDING_IFACE` is the primary pure-virtual interface (5 slots, vtable
  `0x1000f474`). `CBoarding : public CBOARDING_IFACE, public CBOARDING_BASE`
  allocates `0x858` bytes: interface vptr at `+0`, `CBOARDING_BASE`/`Entity`
  at `+4`, and `CBoarding` fields from `+0x15c` (API `+0x15c`, services
  `+0x160/+0x164`, key table `+0x168`, screen size `+0x16c/+0x170`, model and
  texture handles, camera `+0x190`, hooks/actors `+0x1a8..+0x1b4`, HUDs
  `+0x1e4/+0x4d4`, view save `+0x7c8`, timers, movie/end actions, ratio,
  shader, hit state and total time `+0x854`). Primary vtable is `0x1000f434`
  (`{for CBOARDING_IFACE}`), secondary base vtable is `0x1000f448`
  (`{for CBOARDING_BASE}`). `CreateEntity` returns `new CBoarding() + 4`
  (the `Entity*`).
- The VC6 multiple-inheritance code shape was checked with a local probe:
  overrides reached through the secondary `CBOARDING_BASE` vtable are compiled
  with the secondary-base pointer in `ecx` and no thunk, accessing
  `CBoarding` fields with the `-4` displacement seen in the reference (for
  example `m_api` object offset `+0x15c` appears as `[ecx+0x158]`). This
  matches the reference's `Init`, `Realize`, `Execute` and `ProcessMessage`
  bodies and needs no artificial layout macro.
- Actor hierarchy: `CBOARDING_ACTOR` (`0x74`, vtable `0x1000f138`) with
  `CBOARDING_PLAYER` (`0x7c`, `0x1000f560`) and `CBOARDING_FIGHTER` (`0xd4`,
  `0x1000f5a8`). `CBOARDING_ACTOR::OnEvent` uses a switch jump table at
  `0x100017a8` (12 dword entries, not a function).
- `CBOARDING_IDF` (`0x222c0`, vtable `0x1000f4e8`, binary IDF index/field
  reader), `CBOARDING_HOOK` (`0x10`, `0x1000f4f0`, actor callbacks),
  `CBOARDING_CAMERA` (`0x18`, `0x1000f4d0`, orbit controller),
  `CBOARDING_HUD` (`0x2f0`, `0x1000f500`), and `CBOARDING_KEY_TABLE::Find`
  are reconstructed in `g_idf.cpp` / `h_hud.cpp`.
- Shared definitions: `PLAYER` and its date/profile/ship/rig/block records live
  in `COMMON_H/player_types.h` (shared with `SHIP`); `CVECTOR` lives in
  `COMMON_H/cvector.h`.
- `PLAYER` (engine object) helpers reconstructed in `j_player.cpp`:
  `GetStat` (0x100067e0), `UpdateExperience` (0x10006650), `XpForLevel`
  (0x10006740), `CalcLevel` (0x100067a0). The `PLAYER` struct names the
  fields touched through these and `EndBoarding`.

## Function map highlights

All 114 reference module bodies plus the camera scalar deleting destructor
`0x100051c0` are in the catalogue. Key bodies:

- `CBoarding`: ctor `0x100023d0`, scalar dtor `0x100024f0`, dtor `0x10002520`,
  `Init` `0x10002570`, `ProcessMessage(LPBYTE)` `0x100026f0`,
  `ProcessMessage(dword, dword, dword)` `0x100027d0`,
  `Realize` `0x10002970`, `Execute` `0x10002a40`,
  `Init(PLAYER *, PLAYER *)` `0x10003000`,
  `LoadDecoration` `0x10003c80`, `LoadMan` `0x100040d0`, `LoadActions`
  `0x10004610`, `Release` `0x10004720`, `CreateLight` `0x10004930`,
  `OnActorEvent` `0x10004a50`, `OnActorSide` `0x10004ac0`, `OnActorHit`
  `0x10004b20`, `EndBoarding` `0x10004c60`, `OnInvoke` `0x10004fc0`,
  `IsFort` `0x10004fe0`, `PlayMovie` `0x10004ff0`, `HitCheck` `0x100050d0`.
- `CBOARDING_ACTOR`: ctor `0x10001150`, dtor/scalar `0x10001240/1260`,
  `StartAction` `0x10001280`, `SetActionPos` `0x100013d0`, `StopAction`
  `0x100013f0`, `GetCurrentActionId`/`GetActionDuration`/`GetActionPos`/
  `GetActionPos2` `0x10001430..0x100014a0`, `OnEvent` `0x100014d0`, `OnHit`
  `0x100017d0`, folded empty `Update/OnKeyDown/OnKeyUp` `0x100018f0`,
  `FindAction` `0x10001900`, `Advance` `0x10001930`, `PlayHook`
  `0x10001db0`, `UpdateHud` `0x10001dc0`, `LoadActionFile` `0x10001e60`,
  `SetOpponent` `0x10002290`, `CalcDamage` `0x100022e0`.
- `CBOARDING_PLAYER` (`0x10006840..`), `CBOARDING_FIGHTER`
  (`0x10006d50..`), `CBOARDING_HUD` (`0x10005c50..`), `CBOARDING_CAMERA`
  (`0x10005190..`), `CBOARDING_IDF` (`0x10005500..`), `CBOARDING_HOOK`
  (`0x10005ad0..`).
- `0x100078eb` is `_srand`; `0x10007bbd` is `__purecall`; both are in the
  inventory module list and marked as module functions. `CreateEntity`
  (`?CreateEntity@@YAPAVEntity@@XZ`) is the only export.

## Data and catalogue

- `0x10011040` is the 19-entry `g_actionDefs` table (`to_atack_pos`, hits,
  blocks, turns, pauses, deaths, terminator); `0x10011124..0x100116e0` are the
  module strings; `g_boarding` `0x100122d0`, `g_logObject` `0x100122d4`,
  `g_blockKey` `0x100122dc`, `g_attackKey` `0x100122dd`.
- Module strings are direct string literals catalogued as `STRING` markers at
  their reference addresses (124 `STRING` markers; 19 `GLOBAL` variables
  compared, 0 issues; annotation markers: 115 FUNCTION, 201 LIBRARY, 12 VTABLE).
  The two wood step arrays `g_strWoodStepLeft`
  (`0x100116c8`) and `g_strWoodStepRight` (`0x100116e0`) remain `GLOBAL`
  character arrays: converting either to a literal regresses its controller
  constructor (`CBOARDING_PLAYER::CBOARDING_PLAYER` 1.0 -> 0.9714,
  `CBOARDING_FIGHTER::CBOARDING_FIGHTER` 1.0 -> 0.9916) because the duplicate
  assignment inside the non-fort branch compiles to an immediate literal store
  instead of reusing the loaded `eax`. `g_strStoneStepLeft` and
  `g_strStoneStepRight` converted cleanly with zero row changes;
  the compiler's int throw descriptor `__TI1H` at `0x1000fb20` is marked as
  `_TI1H` (the same convention as `ENGINE`), so every `catch (int e)` `throw 0`
  push resolves to the recompiled descriptor instead of an unnamed offset;
  the catalogue uses
  the wrong-free PDB symbol names for vtables and references, including MI
  `{for CBOARDING_IFACE}` and `{for CBOARDING_BASE}`.
- `0x100051c0` is the compiler-generated scalar deleting destructor for
  `CBOARDING_CAMERA` (the camera destructor is virtual and appears at
  `0x100051e0`). IDA classified `0x100051c0` as `unknown`; I annotated it as
  `FUNCTION` with our PDB alias `??_ECBOARDING_CAMERA@@UAEPAXI@Z` because it
  is real module code generated from the camera destructor. The four other
  scalar-deleting-destructor aliases whose `??_G` symbol collided with the
  folded `??_E` symbol (`CBOARDING_IDF`, `HOOK`, `HUD`, `CAMERA`) use the
  `??_E` name in the catalogue; this is the ICF survivor convention already
  used by accepted modules.
- `BoardingStrHash` is declared `__stdcall` in the source (the reference
  `0x10005970` ends `ret 4`), so its PDB symbol is
  `?BoardingStrHash@@YGHPBD@Z` (`__stdcall` mangling), not the cdecl
  `@@YA...` form. The original loop shape is the `for (int index = 0;
  text[index]; ++index)` accumulator: VC6 emits the reference `[ecx+esi+1]`
  SIB form and `BoardingStrHash` is now 100%. `CBOARDING_ACTOR::Update`,
  `OnKeyDown` and `OnKeyUp` fold under ICF to one `ret 4` stub; the catalogue maps the
  reference `0x100018f0` row to the survivor `OnKeyUp` symbol, and the
  vtable itself points all three slots at the folded address.

## Unknown / blind documentation

These are documented in the catalogue comment block and notes; no extra
markers were invented:

- 26 catch/dispatch funclets (`0x10002684..0x100050aa`) lie inside the
  `try/catch` methods' extents; they are IDA-split catch code, not separate
  module bodies.
- 13 ten-byte `SEH_1000xxxx` thunks at `0x1000eb30..0x1000ebf0` are
  compiler-generated exception handlers in the CRT region.
- `0x100017a8` is a 40-byte switch jump table (data, not a function);
  `0x10007bc4` is a 2-byte `pop ecx; ret` tail after `__purecall`.
- The 15 coverage gap starts (`0x10001232`, `0x10001798`, `0x100024eb`,
  `0x100051b1`, `0x10005543`, `0x10005b17`, `0x10006287`, `0x100068a4`,
  `0x10007126`, `0x10007bc4`, `0x10007c24`, `0x1000837b`, `0x100089bc`,
  `0x1000c47c`, `0x1000eb2c`) are alignment fill / jump-table data and are
  listed in the catalogue text, clearing the blind-spot audit. Eight weak
  PE-structural starts (`0x10001798`, `0x100040a8`, `0x100045fc`, `0x10006578`,
  `0x10006ad0`, `0x1000726c`, `0x1000a120`, `0x1000d5d0`) have no strong
  candidate and are likewise documented.

### `CBoarding::Execute` closure (2026-12-26)

`CBoarding::Execute` (`0x10002a40`, `?Execute@CBoarding@@UAEKK@Z`) is now
100.00%: all 1566 real reference instructions match, frame `0x70`, locals and
C2 temps land on the reference slots (`seconds` at `-0x14` through `leftPower`
at `-0x7C`). The source-shape details recovered against `ref/rea/ida` and
compiler probes are: the inline `GetHealth()`/`GetPower()` actor getters and
`ActivateActor` helper materialize the reference hidden `$T` temps (health,
power and actor-pointer stores); `maxOffset` is the semantic name whose C1XX
hash bucket follows `lightOffset` (`-0x1C` before `-0x20`); the dx conditional
and `(float)rand()` are inlined expressions; the `m_hitActor` stay block belongs
inside `if (m_actorLeft && m_actorRight)`; and the light flicker block's
`unk_18 == 1.0f` test has identical arms in the shipped code (dead compare,
stores `1.0f` then `0.0f` unconditionally), which also drives VC6's constant
allocation of `1.0` into `edi` and `0` into `ecx` across the light check and
reset stores. The dead compare is recorded in `docs/original-engine-bugs.md`.
`method_queue.py refresh` removes the row from the queue.

## Residues (compiler/source-shape, not missing logic)

Current lowest rows:

- `PLAYER::XpForLevel` (0x10006740) 91.89%: functional identity and naming
  rechecked against REA IDA/Ghidra and the 0x10006650 call site (no reference
  string names the helper; the canonical `PLAYER` member with one int argument
  stays). The clean reference-shaped source (`step = 3000`, `i = 0`,
  positive-level block with `int total = level` and the `do`/`while` loop)
  matches every instruction except the two `level` reads; our build keeps
  `level` in `ebx` (`mov edi,ebx` / `mov eax,ebx`) while the reference reloads
  the stack argument (`mov edi,[esp+0x14]` / `mov eax,[esp+0x10]`).
  Compiler-source check (2026-12-26): operand flag `0x40` is set only by
  `c2/ilread/reader_load_value` for IL loads carrying the volatile qualifier
  bit `0x800` (`reader_assign_op` / `il_read_tree` pass
  `rec->qualifiers & 0x800`); `c2/lower/pass_mark_register_candidates` marks
  only kind-2 operands without flag `0x40` as register candidates, and
  `c2/regalloc/compute_block_local_sets` then assigns them candidate homes
  (`ebx` for `level`). Clean probes (local copies, `const`/`register`/struct/
  union/bitfield parameters, pointer/reference and inline helpers, identity/
  ternary/control-flow variants, C front end, and `/Oa`/`/Ow-`/`/Op`/`/Os`/
  `/Oz`/`/O1`/`/O2`/`G3-G6`/`Ob0-2`) all keep `mov edi,ebx` / `mov eax,ebx`;
  only volatile-qualified reads reproduce the reference 37/37, and that
  qualifier is artificial/forbidden. The identical bytes and same C2 residue
  appear in `CHARACTER_DATA::CalcExperience` (`0x10003d60`,
  `notes/character_editor.md`). The clean source stays at 91.89%.
- `CBOARDING_IDF::FindName` 81.82%: the plain `/Ot` build allocates the
  loop pointer to `edx` and spills the hash to `edi` (extra `push edi`),
  whereas the reference uses `edx` for the hash and reuses the now-dead
  `this` register (`esi`) for the key pointer. Compiling just this function
  with `#pragma optimize("s", on)` (residue restored to `"t"` after the body)
  reproduces the reference register allocation and the whole loop; only the
  `/Os` prologue peepholes remain (`cmp dword ptr [esi+0x222b4], 0` instead of
  `mov/test`, and `push dword ptr [esp+8]` instead of `mov/push`).
  Compiler-source diagnosis (`c2/regalloc/score_live_ranges.c`): under
  `g_opt_favor_speed` the block weight `local_18 = 1 << loop_depth` scales
  every scored operand in the loop. The hash has one preheader definition use
  plus one loop compare use, while the induction pointer's in-loop `add`
  consumes two scored operands (read/write), so `/Ot` gives the pointer higher
  live-range priority and colours it first (`edx`), forcing the hash to a new
  callee-saved `edi`. With `/Os` the missing loop weight leaves the scores tied
  and the earlier hash definition wins the tie, which is why only the register
  allocation matches. Both reference instruction forms (`mov/test` for the
  keys guard and `mov/push` for the name argument) are produced only by
  `split_memory_operands_g5`, which runs only when `g_opt_global` and
  `g_opt_favor_speed` are both non-zero, so `/Os` cannot emit them. Exhaustive
  source-shape probes under the real Boarding flags (declaration/type/cast
  variants, local key/temp copies, all loop condition/increment and explicit
  pointer forms, inline helpers, redundant/tautological comparisons, and every
  `#pragma optimize` letter) canonicalize to either the `/Ot` (extra `edi`) or
  the `/Os` (two folded memory operands) form; no clean C/C++ shape produces
  the reference `mov/test` + `mov/push` + `edx`-hash/`esi`-pointer combination.
  Rows at 100% now include
  `CBoarding::CBoarding` (the initialization store order lets VC6 emit the
  reference `ecx=-1` / `eax=0` / `ecx=1` constant split, vtable-store placement
  and tail order),
  `CBOARDING_BASE::CBOARDING_BASE` (the 12-byte `unk_104` clear is a
  `memset`, so VC6 emits `lea ecx,[edx+0x104]` with three stores through
  `ecx`),
  `CreateEntity`, `CBoarding::Init(void *)`, `CBOARDING_FIGHTER::CBOARDING_FIGHTER`, `CBOARDING_FIGHTER::ChooseSpecial`,
  `CBOARDING_PLAYER::CBOARDING_PLAYER`,
  `CBOARDING_FIGHTER::OnEvent` (outer `switch (type)` over `case 2` produces the
  reference `mov eax, edi; sub eax, 2; jnz` instead of a `cmp`),
  `CBOARDING_ACTOR::OnKeyUp`, `CBOARDING_PLAYER::OnKeyUp`,
  `CBOARDING_HUD::SetAlpha`, `CBOARDING_HUD::SetPower` (the default color
  `0x9F00` is initialized before the `switch (mode)` so the mode register is
  `edx` and the out-of-range branch skips the case blocks, and each
  `m_isLeft` branch writes `m_powerFaces[2]`/`[3]` and returns to duplicate
  the reference epilogues), `CBOARDING_HUD::Setup` (uses the member fields
  `m_api`/`m_service`/`m_player`/`m_isLeft` and `g_strFormatInt_2`; assigning
  `m_isLeft` before `m_api` reproduces the reference `push esi` prologue),
  `CBoarding::LoadDecoration`, `CBoarding::PlayMovie`, `LoadActions`,
  base `Init`/`ProcessMessage` stubs, `Release`, `OnInvoke`, `IsFort`, hook
  ctor/v0, HUD ctor/dtor, `OnActorEvent`, `OnActorSide`, `AdjustWeights`,
  `ClampWeights`, `CBOARDING_FIGHTER::OnHit`, `CBOARDING_ACTOR::OnHit`,
  `CBoarding::HitCheck`
  (returns the `&&` expression directly, so VC6 keeps the early `return 0`
  separate and emits `eax`-wide boolean results), `_srand`, and all 12 vtables.
  `OnActorSide` and `CBOARDING_HOOK::ToggleSwords` take a `char side`
  parameter: the reference reads the argument as a byte (`test bl, bl`) and
  passes it as a dword to the same-size hook method, which matches VC6's
  char-parameter codegen. Other high rows
  include `CreateLight` 100%, `LoadActions` 100%,
  `CBOARDING_CAMERA::AddDelta` 100%, `CBOARDING_CAMERA::SetAngles` 100%
  (direct `m_target` accesses and the reference zero/field store order keep
  the `fld [target+0c]` reload and `esi` parameter saves),
  `CBOARDING_CAMERA::UpdateOrbit` 100%
  (direct `m_target` accesses keep the reference `fsin`/`fcos` pair and avoid
  VC6 caching `cos(elevation)` across the x/y/z stores),
  `CBOARDING_CAMERA::Update` 100% (the separate `elevationZ` local reproduces
  the reference x87/frame split: the y elevation stays in x87 for `fsin`, the
  z elevation gets the dead-argument home, and `yawCos` gets the frame slot), `CBOARDING_ACTOR::CBOARDING_ACTOR` 98%+,
  `CBOARDING_ACTOR::SetActionPos`/`StopAction`/`GetCurrentActionId`/`FindAction`/
  `PlayHook` 100%, `CBOARDING_PLAYER::CheckAction` 100% (the negated
  `if (!m_attackModifier)` places the modifier action at the reference tail
  block while the normal branch loads the id through `eax`), and
  `CBOARDING_ACTOR::GetActionPos2` ~80%,
  `CBOARDING_ACTOR::Advance` 100%, and
  `CBOARDING_ACTOR::OnHit` reaches 100% with the opening attack-power read
  through a `self = this` base copy, which reproduces VC6's separate ECX load
  and callee-saved EDI opponent across `rand`.

The remaining rows are honest VC6 source-shape/register-allocation residues,
not missing statements, handlers, or bodies. `LoadMan` preserves the reference
shared-exit `goto send`/`send:` control flow (documented in the Style-rule
audit section). `m_34` is the dword flag word as in the reference; `StartAction` takes
a dword flags argument (symbol `?StartAction@...QAEEHMMK@Z` is annotated).

## Review concerns

1. **MI `this` assumption**: the reconstruction relies on VC6 compiling
   secondary-base overrides with the secondary-base pointer (verified with a
   probe and by matching reference displacements). If the class declaration
   order in `Boarding.h` is changed, the `CBOARDING_BASE` dispatches will
   shift; keep `CBOARDING_IFACE` first and `CBOARDING_BASE` second.
2. **Shared interfaces**: `Boarding.h` uses the shared `COMMON_H` `VAPI`,
   `SERVICE` and `SOUND_API` interfaces, and event dispatch uses the shared
   `VAPI_SEND_MESSAGE_OF` / `VAPI_SEND_COMMAND_OF` macros from
   `COMMON_H/vapi.h`. The `a46` slot placeholder is never called as a thiscall;
   all event calls go through the cdecl dispatch table.
3. **11 module objects**: the reference Rich set has 11 module objects
   (`0xb20ff x11`) and our split now has 11 TUs (`e_init.cpp` carries
   `CBoarding::Init(PLAYER *, PLAYER *)` with `/Oy-`; the Rich count matches
   `11/11`). The remaining Rich difference is the reference-only
   `0xc1c7b` AliasObj entry and CRT counts. Source grouping also explains why
   methods such as `HitCheck`/`UpdateOrbit` had to be kept in their own
   TU-safe symbols; `/Ob1` is required (with `/Ob2` VC6 inlined several small
   methods and dropped their public symbols, dropping Implemented below
   100%).
4. **String arrays vs literals**: module strings are inline literals with
   `STRING` catalogue markers; only `g_strWoodStepLeft` and
   `g_strWoodStepRight` stay `char[]` globals because their converted
   constructors regress (see Data and catalogue). `datacmp` is 19 variables /
   0 issues.
5. **Unknown camera scalar dtor**: `0x100051c0` is marked as `FUNCTION`
   despite inventory class `unknown`; it is the compiler-generated scalar
   deleting destructor for `CBOARDING_CAMERA` and matches our PDB
   `??_ECBOARDING_CAMERA` alias. The 26 catch funclets / 13 SEH thunks /
   switch table / 2-byte tail are documented only, not marked.
6. **`targets.json`** changed only the `Boarding` row (`winmm.lib`; cflags
   with `/Ob1` and `/Ow`). `reports/toolchain.md` was not edited by hand;
   the pre-commit hook may refresh generated reports.

## Missing LIBC member closed (2026-12-19)

`tools/recon/targets.json` adds `/INCLUDE:__allshl` for `Boarding`, restoring the reference `LIBC.LIB` member `llshl.obj` (`__allshl`). The missing-code scan against the VC6 static libraries is clean (no ref-only or ours-only code members), imports are identical to the reference, and the `.text` parity is `0xd8aa` accepted/analysis vs reference `0xdbfa`. Metrics are unchanged: `reccmp --nolib` 89.82% / 89.82%, Implemented 115/115, `datacmp` 129 variables / 0 issues, all 12 vtables 100%, `verexp` empty. Remaining Rich differences are `0xc1c7b` AliasObj and closure counts (`0x10000 55/53`, `0xa1fe8 82/74`, `0xb20ff 11/10`); no missing library code remains.

## Parser boundary audit (2026-12-26)

The independent boundary audit (`docs/parser-boundary-audit-2026-12-26.md`; full per-project report `reports/reccmp/parser-boundary-audit-2026-12-26.md`) confirms **16** repaired function boundary/instruction-set row(s) in this target; all now match the independent oracle (`ok`, or adjudicated `eh_outside_limit` warning only).

- EH funclets: 16

Changed rows: `0x10002570` CBoarding::Init(void *), `0x100026f0` CBoarding::ProcessMessage(unsigned char *), `0x100027d0` CBoarding::ProcessMessage(unsigned long, unsigned long, unsigned long), `0x10002970` CBoarding::Realize, `0x10002a40` CBoarding::Execute, `0x10003000` CBoarding::Init(class PLAYER *, class PLAYER *), `0x10003c80` CBoarding::LoadDecoration, `0x100040d0` CBoarding::LoadMan (+8 more; see report).

Canonical `--nolib` and `_full` reports were regenerated after the parser boundary fix.

## Array-offset cleanup H1 (2026-12-30)

- `CActorController::LoadActionFile` (A17): removed `bytes += 320`; growth realloc uses
  `cap * sizeof(BRD_ACTION_ENTRY)`, final shrink uses
  `m_actionCount * sizeof(BRD_ACTION_ENTRY)`.
- Build: Boarding analysis rebuilt; reccmp --nolib all rows unchanged vs baseline-batchH.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `b_actor.cpp`, `e_boarding.cpp`, `e_init.cpp`, `g_idf.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## P5 named constants

- Touched files: `b_actor.cpp`, `d_fighter.cpp`, `h_hud.cpp`.
- J2 loops use `sizeof` for attack/block/parry weights, HUD faces and `m_slotBlock.m_slots`.

## Style-rule audit (Boarding)

- Tree state: branch `main`, HEAD `0cb92486`; style-audit edits unstaged, index untouched.
- Scanner before (`%TEMP%\opencode\style-audit-before-m3.json`): candidate=25, likely_exempt=60, approved_exception=0 (r1 3, r3 2, r5 6, r6 14).
- Scanner after (`%TEMP%\opencode\style-audit-after-m3.json`): candidate=6, likely_exempt=60, approved_exception=0 (r5 6, all documented exceptions).
- Triaged: 19 fixed (r1 3, r3 2, r6 14), 6 retained exceptions.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1 raw pointer | 3 | 3 | fixed 3: `*(const dword *)nationName/field` -> typed dword view `*reinterpret_cast<const dword *>(nationName/field)` at `f_loading.cpp:199,270,274`; same reference `cmp dword ptr ..., 656E6F6Eh` (4-byte `"none"` prefix), `LoadDecoration` 100.00% | `ref/rea/ida/Boarding/asm/10003C80.asm` `0x10003db2`, `0x10003f9d`, `0x10003ffc`; `ENGINE/g05_gdi.cpp:319` / CORE / M-2 precedent; `notes/boarding.md:56-60` |
| 2 dummy/volatile | 0 | 0 | - | - |
| 3 cast chains | 2 | 2 | fixed: `(float)(int)(angle * 0.15915494f +/- 0.5f)` -> `TruncToFloat(angle * 0.15915494f +/- 0.5f)` using `COMMON_H/d_types.h:125`; same `__ftol`/`fild` reference sequence, `OnActorHit` 100.00% | `e_boarding.cpp:442,444`; `ref/rea/ida/Boarding/asm/10004B20.asm` |
| 4 asm/intrinsics | 0 | 0 | - | - |
| 5 goto | 6 | 6 | exception 6: five `goto send` at `f_loading.cpp:325,333,341,349,358` plus `send:` at `:402` in `CBoarding::LoadMan`; structured `modelMatched`/`if-else` rewrite trial dropped `LoadMan` 100.00% -> 77.10% | `ref/rea/ida/Boarding/asm/100040D0.asm` five branches `jmp loc_1000450D` to shared send/finalize; `notes/boarding.md:75-82` |
| 6 names | 14 | 14 | fixed 14: `BoardingStrHash` header parameter `s` -> `text` (`Boarding.h:419`, matches `b_actor.cpp:26`); 12 `catch (int e)` -> `catch (int exceptionCode)` (`e_boarding.cpp:87,115,166,190,385,533,620,642`; `e_init.cpp:216`; `f_loading.cpp:144,279,410`); 1 `catch (char *e)` -> `catch (char *errorText)` (`e_boarding.cpp:500`) | all rows equal baseline; `OnActorHit`/`LoadDecoration`/`LoadMan` 100.00% |
| 7 byte-walking | 0 | 0 | - | - |
| 8 magic/capacity | 0 | 0 | - | - |

- Retained exceptions (all documented in `docs/style-rules-audit.md` §8.19):
  - `f_loading.cpp:325,333,341,349,358,402` reference shared-exit `goto send`/`send:` control flow in `LoadMan`; structured rewrite drops it to 77.10%.
- New constants: none.
- Renames: `BoardingStrHash` parameter `s` -> `text`; 12 `catch (int e)` -> `catch (int exceptionCode)`; `catch (char *e)` -> `catch (char *errorText)`; stacked rounding cast -> `TruncToFloat`; 3 C-style dword cast dereferences -> `reinterpret_cast<const dword *>` typed view.
- Original-engine bug references: none new. GOG patches: none.
- Cross-module checks: no Boarding header is included by an external module; only Boarding rebuilt.
- Mandatory checks:
  - `build.ps1 -Target Boarding`: accepted+analysis OK (`pwsh 7`).
  - `build_debug_vc6.py --target Boarding --skip-build`: `.text 0xdbea` on both sides.
  - reccmp --nolib: 115/115 implemented, Accuracy/Progress 99.77% (2 pre-existing open rows unchanged), all report rows equal baseline (0 matching/diff/recomp differences); dead-code guard/returns retained as documented §8.19 exceptions.
  - datacmp: 19 variables, 0 issues; verexp: empty; reccmp-vtable: 12/12 100%; annotations lint: clean; git diff --check: clean; pytest: 177 passed; EOL: C/C++ CRLF, docs/notes LF.
- Open questions/residues: none new; two pre-existing open rows unchanged.

## Develop cleanup (2027-01-02)

- The `#pragma optimize` directives and dead trailing guard/unreachable returns (B08-Boarding-M2) were removed; `CBoarding::LoadMan` `goto send` was rewritten with an equivalent match flag; path helper `FindMarker` delegates to `COMMON_H/token_search.h`. `Boarding` rebuilds clean.

## Original bug fixes (2027-01-02)

- #38: removed the dead `unk_18 == 1.0f` comparison and identical arms; the flicker block now sets `unk_18 = 0.0f` once.
- #120: every listed ProcessMessage guards NULL pData before dereferencing it; Shadow also guards missing api, Tornado guards missing coordinator/smoke, FOUNTAIN guards missing sound service.
- #294: memset the ENGINE_CAMERA_RECORD and set m_entityB = -1 before AddCamera so no stack garbage entity handle is resolved.
- #295: StartAction returns 0 for an unknown action id (index < 0) after stopping the previous action, without indexing m_actions[-1].
- #296: both EndBoarding location suffix appends check remaining capacity before writing '_' and NUL.
- #297: LoadMan deletes the created model entity on IDF-open, nation, missing-field and exception error paths.
- #298: CBOARDING_HUD::Setup returns 0 when GetFont returns null before using fontObj.
- #299: LoadActionFile checks realloc results, preserves old pointer on failure, frees on zero actions, and returns 1 on successful load.
- #425: Boarding IDF Open closes on failure and resets invalid handle; Close guards invalid handle; LoadIndex clears/frees pointers and cleans up on allocation failure; LoadRecord rejects negative indices and updates m_currentRecord on cache hits; NextField rejects negative records; filename copy bounded.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
