# NAVIGATOR - first pass complete, reccmp IN PROGRESS

Status: **IN PROGRESS**. All reference module bodies now have recompiled
counterparts and the structural/data checks pass, but reccmp is **not closed**
(`Accuracy 67.22%`, `Progress 67.22%`, `Implemented 100.00% (96/96)`). The
remaining difference is not limited to instruction scheduling: several large
bodies still use rough source shapes/approximations and must be brought to
logical/instruction identity before this target can be considered finished.
Previous committed WIP baseline: `1cb34ca` / `7d6f7d1`; current work is the
post-WIP fill of `Init`, `Realize`, `f4`, `ProcessMessage`, the map helpers and
the clock globals, in the final `recon(NAVIGATOR)` commit.

## Build and toolchain

* Reference module objects are RTM Rich `0x0a/0x0b/8168`; build with
  `$env:SD1_TC='rtm'; .\tools\recon\build.ps1 -Target NAVIGATOR`.
* `tools/recon/targets.json` is unmodified. Accepted and analysis builds both
  produce `.text 0x12360` bytes; no compiler warnings.
* Toolchain fingerprint: `LIB-DIFF` only (link 8447 vs reference 8168; CRT
  product 12/7291 missing); compiler products match (`0x0a/0x0b/8168`).

## Current verification (from the final RTM build)

* `reccmp --target NAVIGATOR --nolib`: `Implemented 100.00% (96/96)`,
  `Accuracy 67.22%`, `Progress 67.22%`, 5 functions aligned. The 96 rows are
  91 module bodies (including `_atoi`/`_srand`), the three clock
  constructor/destructor helper rows, and the two compiler static-initializer
  rows.
* `datacmp --target NAVIGATOR --all --verbose`: `Variables: 363. Issues: 0`.
* `verexp --target NAVIGATOR`: empty, exit 0.
* `vtable --target NAVIGATOR`: `Vtables found: 6`, `100% match`.
* `ref_inventory.py --check-catalogue`: 91 module bodies all marked.
* `annotations_lint.py --strict --refs ref/MODULES`: clean.
* `blindspots.py --module NAVIGATOR`: `blind: 0 procedures, 0 bytes`,
  `gap-unexplained: 0 (0 with non-padding bytes)`, `0 strong` outside-IDA.
* `structure_audit.py --module NAVIGATOR`: in the module code range
  (`0x10001000..0x1000c84f`) the only unexplained span is the 3-byte padding
  `0x100076d1`; outside-IDA starts 5, **strong 0**; unmarked RTTI none.

## Implemented / repaired in this pass

* `e_entity.cpp`: real `NAVIGATOR::Init`, `Realize`, `f4`, `f5`,
  `ProcessMessage` (in `j_process.cpp`), destructor, and implicit
  construction of the full `NAVIGATOR` object in `CreateEntity`; all
  placeholders removed.
* `h_mapui.cpp`: `UpdateCompass`, `DrawMap`, `LoadMap`, `BuildMapData`,
  `BuildMapMask`, `SelectAmmo`, `ReduceMip`, `InitMapTexture`, target helpers,
  `FindNearbyPoint`, `UpdateGame`, `CheckTargets`.
* `g_helpers.cpp`: exact-intent parse/quad/compass helpers reworked from the
  pseudocode; `UpdateModeText` cleanup.
* `d_map.cpp`: pathfinding bodies wired so all 16 reference map bodies are
  linked; `Offscreen` rewritten without `goto`; `BuildPath` used by
  `BuildMapMask`; `FindPath2` used by `Realize`.
* `i_clock.cpp`: `NAV_CLOCK` / `NAV_CLOCK_MANAGER` constructors and global
  `g_clockManager`; `NAVIGATOR_SHIP_DATA::GetItemCount`/`GetSkill`.
* `b_idf.cpp`, `c_world.cpp`, `a_base.cpp`, `z_misc.cpp`, `0_data.cpp`:
  existing WIP bodies audited, typed, and linked; `.data` definition order
  corrected so `aResourceIniCon` starts at `0x10015040` and the string block
  matches the reference through `0x10015c4c`; the 0x50-byte compiler-generated
  RTTI/exception block at reference `0x10015c58..0x10015cc0` is not emitted in
  our `.data`, so later globals are name-matched by datacmp (363 variables,
  0 issues) rather than laid out at identical absolute addresses.
* `reccmp/annotations/NAVIGATOR.cpp`: catalogue with all 91 module bodies,
  181 library bodies (`FUNCTION` for `_atoi`/`_srand`), 6 vtables, 363
  globals and the switch-table/unknown helper rows. `0x10007755` is the real
  `InitMapTexture` body (IDA mis-split its 0x10007750 start; 0x100076fc is the
  embedded switch table).

## Style audit of all NAVIGATOR sources (including WIP `1cb34ca`)

Violations found and fixed:

* `d_map.cpp::Offscreen`: non-standard `goto LABEL_6` loop -> clean nested
  `for` loops.
* `d_map.cpp::MarkPath`: dummy `v8` local plus `(void)v8;` -> removed.
* `a_base.cpp`, `e_entity.cpp`: placeholder `(void)param;` in trivial stubs
  and in `f4` -> unnamed parameters in definitions, no discarded-value casts.
* `e_entity.cpp`: temporary placeholder comment and placeholder
  `NAVIGATOR::NAVIGATOR()` body -> removed; `CreateEntity(char *)` uses
  unnamed parameter and compiler-generated construction.
* `NAVIGATOR.h`: `NAV_API_CALL` "stub placeholder" struct removed; raw offset
  padding replaced with typed `NAV_PANEL_BAR`, `NAV_CHARGE_BAR`, `NAV_UI_ROW`
  and named UI fields; `NAV_API_CALL` and placeholder comments gone.
* `g_helpers.cpp`: WIP raw `NAV_ENTITY_OBJ` float-offset indexing and parse
  gotos rewritten to typed fields and structured loops; old speculative code
  removed.
* `e_entity.cpp` / `j_process.cpp`: source string literals replaced with the
  module's existing `.data` string globals, so no duplicate literals/strings
  are emitted and the reference bytes are used.
* `h_mapui.cpp` line 1390 and `e_entity.cpp` cos/sin expressions: explicit
  `float` casts remove all C4244 warnings.
* `h_mapui.cpp::FindNearbyPoint` retains only the standard `goto found`
  cleanup/search label (allowed by the matching rules); no other `goto`,
  `(void)`, `volatile`, inline asm, `#pragma optimize` or placeholders remain
  in the NAVIGATOR sources.

## Remaining work (reccmp closure)

* Low rows that still need faithful source reconstruction / verification:
  `NAVIGATOR::Init` (52.6%), `ProcessMessage` (41.9%), `f4` (37.2%),
  `UpdateGame` (44.4%), `Realize` (55.2%), `DrawMap` (45.4%),
  `BuildMapData` (42.8%), `FindNearbyPoint` (37.5%), `UpdateCompass` (37.6%),
  `f5` (17.9%), `LoadMap` (46.4%), `FindPath3` (14.5%), pathfinding helpers
  (`Offscreen` 28.8%, `StepDir` 28.8%, `CheckPoint` 21.1%, `FindPath2`
  36.8%, etc.), and the `BuildQuad*` family (8-24%). Some are expected VC6
  schedule/register tie-breaks; several (`UpdateGame`, `FindNearbyPoint`,
  `DrawMap`, map paths, `Init`/`f4`/`ProcessMessage`) still contain
  approximations that need line-by-line checking against the pseudocode/asm.
* `NAVIGATOR_IDF::`scalar deleting destructor`` is 37.5% because our separate
  out-of-line destructor makes the scalar deleting wrapper call it; reference
  inlines the destructor body. Needs source-shape/definition change.
* `$CRT_CPP_Initializer` rows are 60% / 0%: compiler static initializer for
  `g_clockManager` differs in shape; clock constructor itself is 79% and
  manager ctor 97.8%, so this is compiler/layout residue plus ctor ordering.
* `FindKey` (47.1%) and `NavParseInt`/`NavParseFloat` (65.2%) still have
  source-shape differences versus reference; `BuildQuad*` need matching source
  form rather than only semantic equivalence.
* No `plan.md` / `docs/INDEX.md` edits were made; only this target's notes,
  sources and catalogue are staged.

## Layout notes

* `NAVIGATOR` total size `0x7F438`: base `0x158`, outer pointers
  `+0x158..+0x168`, `m_idf` outer `0x16C` (`0x222C0`), `m_world` outer
  `0x2242C` (`0x442DC`), `m_map` outer `0x66708` (`0x17A90`), `m_ui` outer
  `0x7E198` (`0x12A0`).
* Map arrays: compass verts 5 @ outer `0x7B548`, `m_compassA[84]` @ `0x7C070`,
  `m_compassB[84]` @ `0x7CAF0`, `m_compassSrc[84]` @ `0x7D570`, targets 256
  (stride `0x84`) @ `0x73134`, waypoints 32 @ `0x728A8`, routes 64 @ `0x72C2C`.
