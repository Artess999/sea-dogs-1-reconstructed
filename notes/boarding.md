# Boarding (`Boarding.dll`) reconstruction notes

## Summary

| item | value |
|---|---|
| target | `Boarding` (`Boarding.dll`, 105-target family) |
| toolchain | VS6 SP3 (`C2` 12.00.8447, module objects `0x0b/8447`; 10 module TUs) + RTM `VC98\LIB` (`0x0a/8168`); `/ML`, `/GX-` |
| target flags | `libs: ["winmm.lib"]`, `cflags: ["/Od", "/Og", "/Oi", "/Ot", "/Oy", "/Ob1", "/Gs", "/Gy", "/Ow"]` |
| fingerprint | `LIB-DIFF`: module objects match `0x000b20ff x10` (reference has 11 module objects); reference-only `0x000c1c7b x1` (product 12 build 7291); CRT count diffs `0x10000 55/53`, `0xa1fe8 82/74`, `0xe1c83 17/16`. No compiler mismatch. |
| reccmp (`--nolib`) | **87.88% Accuracy / 87.88% Progress**, **115 / 115 Implemented** (100.00%); 6 rows aligned |
| `.text` | `0xd7ba` accepted/analysis on both sides; reference `.text` `0xdbfa` |
| datacmp | **129 variables, 0 issues** (all `MATCH`) |
| vtables | **12 found, 100% match** |
| verexp | **empty (0 differences)** |
| inventory | 114 module bodies + 1 compiler-generated camera scalar deleting destructor (`0x100051c0`, inventory `unknown`); `--check-catalogue` reports no missing module body |
| blind-spot audit | `blind: 0`, `documented-unannotated: 15`, `gap-unexplained: 0`; `structure: 8 outside-IDA (0 strong)`; in the module range `0x10001000..0x10007890` every structural span is `padding` (`0x10006576`, `0x10006b3a`, `0x10007269`) |
| source | `sd1_source/Boarding/{Boarding.h,0_data.cpp,a_base.cpp,b_actor.cpp,c_player.cpp,d_fighter.cpp,e_boarding.cpp,f_loading.cpp,g_idf.cpp,h_hud.cpp,j_player.cpp}` (10 TUs; reference Rich has 11 module objects) |
| catalogue | `reccmp/annotations/Boarding.cpp` |

The first pass reaches functional identity: every reference module body has a
recompiled counterpart, all vtables and data match, and the blind-spot audit is
clean. Accuracy is not 100% closure; remaining rows are compiler/source-shape
residues (no missing statement, handler, or body). The target remains IN
PROGRESS in `plan.md`.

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
  matches the reference's `Init`, `Realize`, `f4`, `f5` and `ProcessMessage`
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
- `PLAYER` (engine object) helpers reconstructed in `j_player.cpp`:
  `GetStat` (0x100067e0), `UpdateExperience` (0x10006650), `XpForLevel`
  (0x10006740), `CalcLevel` (0x100067a0). The `PLAYER` struct names the
  fields touched through these and `EndBoarding`.

## Function map highlights

All 114 reference module bodies plus the camera scalar deleting destructor
`0x100051c0` are in the catalogue. Key bodies:

- `CBoarding`: ctor `0x100023d0`, scalar dtor `0x100024f0`, dtor `0x10002520`,
  `Init` `0x10002570`, `ProcessMessage` `0x100026f0`, `f5` `0x100027d0`,
  `f4` `0x10002970`, `Realize` `0x10002a40`, `InitPlayers` `0x10003000`,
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
- All module strings are marked as named `GLOBAL` character arrays at their
  reference addresses (129 variables compared, 0 issues); the catalogue uses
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
  `@@YA...` form. `CBOARDING_ACTOR::Update`, `OnKeyDown` and
  `OnKeyUp` fold under ICF to one `ret 4` stub; the catalogue maps the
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

## Residues (compiler/source-shape, not missing logic)

The rows below remain below 100% but are functionally implemented. The
dominant causes are source-shape/tie-break differences rather than absent
statements or bodies:

- `CBOARDING_PLAYER::OnKeyDown` `26.55%`: reference keeps the `can` flag in
  `al` with a different jump-table block order; our `/Od /Ow` register choice
  puts it in `bl` and lays the switch blocks in a different order. Behavior
  (block/attack key handling, `g_attackKey`/`g_blockKey`, `m_74..m_7B`) is
  identical.
- `CBoarding::LoadMan` `42.02%`: reference constructs the IDF local in a
  0x14-byte smaller stack frame and keeps the cleanup at the common label;
  our version explicitly removes extra `Close` calls (leaving the automatic
  destructor) but local ordering and the duplicated literal `.cff`/model
  scans still shift the frame and block layout.
- `CBOARDING_ACTOR::Advance` `49.45%`: the full four-way flag state machine
  (`m_34` bits 1/2/4/0x10000/0x20000, action position/power/hit events 6/7)
  is reconstructed; the remaining delta is the reference's single-action
  pointer reuse and branch block placement. Earlier passes corrected the
  `flags&2 && flags&1 && !0x10000` stop-at-start branch and the `rand()&7`
  pause selection (tests `!= 0` chooses action 62).
- `CBOARDING_ACTOR::OnEvent` `51.24%`: behavior matches the switch cases 3/6/7
  (including the merged 101..104 body and 130 side call); source shape uses
  a combined case with an `if (id == 102 || id == 103)` instead of IDA's
  fall-through labels, and the `end`/`block` event order differs in block
  layout.
- `CBOARDING_HUD::SetPosition` `52.46%`: exact field assignment order follows
  the reference pseudocode, but VC6 scheduled the `x+64`/`y+50` FP stack
  differently around the `facesE` stores; all 16 field writes are present.
- `CBOARDING_PLAYER::OnKeyUp` `53.33%`: all switch cases are present; the
  compiler emits the zeroing through a different register/order.
- `CBoarding::EndBoarding` `55.02%`: event strings now use the per-branch
  globals (`aS_0`/`aS_1`, `aLl`/`aLl_0`/`aLl_1`/`aLl_2`,
  `aUnderscore`/`aUnderscore_0`, `aRansack`/`aRansack_0`) and the literal
  `"_"` strcat; remaining differences are register roles (`ebx`/`esi` swap
  for `this` vs dispatch) and local pointer spills.
- `CBOARDING_FIGHTER::Update` `55.44%`: formula/weights/attack selection are
  reconstructed (including maximum-weight choice for `m_94` and the
  `m_D0` cooldown); source has an added `if (m_95)` wrapper and `float*`
  walk instead of the reference's exact loop shape.
- `CBoarding::Realize` `57.06%`: all branches and constants match the
  pseudocode (including the 0.005 timed-substep actor advance, hit check and
  camera update); frame is `0x5c` vs reference `0x70` because reference keeps
  additional dead/live temporaries from the original scalar/vector
  expressions, changing local ordering.
- `CBOARDING_ACTOR::StartAction` `58.20%`, `CBoarding::InitPlayers` `59.01%`,
  `CBOARDING_ACTOR::CalcDamage` `62.37%`, `PLAYER::XpForLevel` `62.86%`,
  `CBoarding::f5` `63.81%`, `CBoarding::OnActorHit` `64.75%`,
  `CBOARDING_HOOK::ToggleSwords` `66.12%`, `CBOARDING_CAMERA::SetAngles`
  `66.67%`, `CBOARDING_PLAYER::CheckAction` `66.67%`, `PLAYER::GetStat`
  `67.65%`, `CBOARDING_HUD::SetPower` `68.53%`,
  `CBOARDING_CAMERA::UpdateOrbit` `69.09%`, `CreateEntity` `69.23%`,
  `PLAYER::CalcLevel` `70.00%`, `CBOARDING_CAMERA::Update` `70.79%`,
  `CBOARDING_HUD::Setup` `73.63%`, `CBoarding::CBoarding` `75.00%`,
  `CBoarding::LoadDecoration` `75.36%`, `CBOARDING_BASE::CBOARDING_BASE`
  `75.68%`, `CBOARDING_PLAYER::CBOARDING_PLAYER` `75.76%`,
  `CBOARDING_ACTOR::GetActionPos` `76.92%`,
  `CBoarding::ProcessMessage` `78.43%`: mostly identical logic with
  register/local/branch-layout tie-breaks. Most other rows are >= 80%,
  including 100% rows such as `Init`, `ProcessMessage` base stubs,
  `OnInvoke`, `IsFort`, `CreateLight` (96%), `Release` (99.24%),
  `LoadActions` (94.02%), camera `AddDelta` 100%, hook ctor/v0 100%,
  HUD ctor/dtor 100%, `AdjustWeights`/`ClampWeights` 100%,
  `CBOARDING_FIGHTER::OnHit` 100%, `_srand` 100%, and all 12 vtables 100%.

One important honest note: `CBoarding::f5` and several functions use a
switch/branch order that produces a valid recompilation but a different basic
block layout under `/Ow`; the screen-picked `CBoarding::Realize` and
`EndBoarding` rows still contain every reference call and branch. No
`goto` is used outside the small shared-body cleanup in `LoadMan` (the two
`goto useOriginal` labels are standard single-return cleanup exits); no pointer
arithmetic, no dummy variables, no inline asm, no compiler pragmas and no
per-TU ODR macros were used.

## Review concerns

1. **MI `this` assumption**: the reconstruction relies on VC6 compiling
   secondary-base overrides with the secondary-base pointer (verified with a
   probe and by matching reference displacements). If the class declaration
   order in `Boarding.h` is changed, the `CBOARDING_BASE` dispatches will
   shift; keep `CBOARDING_IFACE` first and `CBOARDING_BASE` second.
2. **API declaration duplication**: `BRD_API` in `Boarding.h` mirrors the
   common `VAPI` slot layout, while event dispatch uses `VAPI_EVENT_OF` from
   `COMMON_H/vapi.h`; this works with the reference ABI, but a future cleanup
   should unify the two headers. The `a46` slot is only a placeholder and is
   never called as a thiscall; all event calls go through the cdecl dispatch
   table.
3. **11 vs 10 module objects**: the reference Rich set has 11 module objects
   (`0xb20ff x11`) while our split has 10; the missing TU is the main Rich
   count difference (`LIB-DIFF`). Source grouping also explains why methods
   such as `HitCheck`/`UpdateOrbit` had to be kept in their own TU-safe
   symbols; `/Ob1` is required (with `/Ob2` VC6 inlined several small methods
   and dropped their public symbols, dropping Implemented below 100%).
4. **String arrays vs literals**: `0_data.cpp` declares named `char[]`
   arrays for every reference string (needed for the PDB/data markers); some
   reference functions used literal folding (`strcat(..., "_")`,
   `strcat(..., ".cff")`). Replacing only the calls with literals would alter
   data addresses, so only `strcat(..., "_")` in `EndBoarding` was switched to
   the literal; the remaining DATA-vs-STRING label differences are part of
   the residue.
5. **Unknown camera scalar dtor**: `0x100051c0` is marked as `FUNCTION`
   despite inventory class `unknown`; it is the compiler-generated scalar
   deleting destructor for `CBOARDING_CAMERA` and matches our PDB
   `??_ECBOARDING_CAMERA` alias. The 26 catch funclets / 13 SEH thunks /
   switch table / 2-byte tail are documented only, not marked.
6. **`targets.json`** changed only the `Boarding` row (`winmm.lib`; cflags
   with `/Ob1` and `/Ow`). `reports/toolchain.md` was not edited by hand;
   the pre-commit hook may refresh generated reports.
