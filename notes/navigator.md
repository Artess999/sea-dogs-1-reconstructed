# NAVIGATOR — WIP (unfinished first pass)

Status: **IN PROGRESS**. Not at functional identity, not measured with reccmp.
Partial reconstruction committed at `1cb34ca` (`wip(NAVIGATOR): partial first-pass
reconstruction (unfinished)`); no reccmp closure, no catalogue, no report update.

## Build

* Reference module objects are RTM Rich `0x0b/8168`; build with
  `$env:SD1_TC='rtm'; .\tools\recon\build.ps1 -Target NAVIGATOR`.
* `tools/recon/targets.json` is unmodified; the temporary `/OPT:NOREF` was
  reverted.
* Current source set compiles and links cleanly (7 TUs):
  `0_data.cpp`, `a_base.cpp`, `b_idf.cpp`, `c_world.cpp`, `d_map.cpp`,
  `e_entity.cpp`, `g_helpers.cpp`, `z_misc.cpp`.
* Toolchain fingerprint is `LIB-DIFF` only (link 8447 vs ref 8168; CRT product
  12/7291 missing); compiler product matches (`0x0a/0x0b/8168`).

## Implemented so far

* Ref `.data` blob (`0x10015040..0x10016314`) reproduced byte-for-byte in
  `0_data.cpp`; `g_dirs[8][2]` at `0x10016318`.
* `NAVIGATOR_BASE` (ctor/Init/Realize/f4/ProcessMessage/SetValue/Set6,
  `KEYTABLE::Find`), `NAVIGATOR_IDF` (all methods), `NAVIGATOR_WORLD`
  (ctor/dtor, Load* methods, RandomShip, LoadAll), `NAVIGATOR_MAP` constructor
  and pathfinding methods (rough translation; needs verification against
  pseudocode/asm), `NAVIGATOR_UI` ctor + empty out-of-line dtor,
  `NAVIGATOR` ctor/dtor and `CreateEntity`.
* `g_helpers.cpp`: quad builders (`0x10002F60..0x10003740`), compass UV
  helpers, `UpdateModeText` (rough; needs verification). These were written
  immediately before the context limit and have NOT yet been matched.

## Placeholders / known wrong or unverified code

* `e_entity.cpp`: `NAVIGATOR::Init`, `Realize`, `f4`, `f5`,
  `ProcessMessage` are temporary return-0 placeholders. Because they do not
  reference most methods, the linker currently strips many COMDAT bodies from
  the analysis PDB. Replace them before judging PDB symbols or writing the
  catalogue.
* `d_map.cpp` (`StepDir`, `FindPath3`, `PrunePath`, etc.) and
  `g_helpers.cpp` need line-by-line comparison with
  `ref/rea/ida/NAVIGATOR/pseudocode/functions/*.c` and `.asm`. Several shapes
  there were approximated; do not treat them as verified.
* `g_helpers.cpp` `UpdateModeText` is speculative and references service/API
  slots that may still have wrong signatures.
* Global clock object (0x10009A60/0x10009AF0/0x10009BB0/0x10001970/0x10001990)
  and CRT wrappers `0x1000CA5F`/`0x1000CB73` are not implemented.
* `NAVIGATOR.h` API/service declarations were partially adjusted from
  pseudo-code; verify each slot/arg count while implementing callers.

## Remaining work (all reference bodies)

Not implemented: `0x10001AD0` Init, `0x100037E0` ProcessMessage, `0x100048E0`
Realize, `0x10005700` f4, `0x10006510`, `0x10006910`, `0x10006D80`,
`0x100072D0`, `0x10007470` f5, `0x10007750`, `0x100078D0`, `0x100081B0`,
`0x10008260`, `0x10008330`, `0x100083C0`, `0x10008650`, `0x10008710`,
`0x10008780`, `0x100088B0`, `0x100089D0`, `0x10008E20`, `0x10009BE0`,
`0x10009C50`, plus the global clock object and CRT wrappers above.

Then:

1. Rebuild, run `build_debug_vc6.py --target NAVIGATOR`, dump the analysis PDB
   and create `reccmp/annotations/NAVIGATOR.cpp` using exact PDB decorated names
   (watch `/OPT:ICF` folded stubs), `LIBRARY` markers for CRT/third-party,
   `VTABLE` markers for the 5 vtables (`0x100140D8`, `0x10014104`, `0x10014128`,
   `0x10014130`, `0x10014134`), and `GLOBAL` markers for all `.data` objects.
2. `ref_inventory.py --target NAVIGATOR --check-catalogue`, annotation lint,
   reccmp/datacmp/verexp/vtable, `update_html.py NAVIGATOR`.
3. Fix rows with real logic/missing bodies; leave only genuine VC6
   tie-breaks as documented residues.
4. Run `blindspots.py --module NAVIGATOR` and `structure_audit.py --module
   NAVIGATOR`.
5. Replace this WIP note with final numbers/evidence and commit
   `recon(NAVIGATOR): Accuracy A -> B, Progress A -> B`.

## Layout notes

* `NAVIGATOR` total size `0x7F438`: base `0x158`, outer pointers
  `+0x158..+0x168`, `m_idf` outer `0x16C` (`0x222C0`), `m_world` outer
  `0x2242C` (`0x442DC`), `m_map` outer `0x66708` (`0x17A90`), `m_ui` outer
  `0x7E198` (`0x12A0`).
* Map arrays: compass verts 5 @ outer `0x7B548`, `m_compassA[84]` @ `0x7C070`,
  `m_compassB[84]` @ `0x7CAF0`, `m_compassSrc[84]` @ `0x7D570`, targets 256
  (stride `0x84`) @ `0x73134`, waypoints 32 @ `0x728A8`, routes 64 @ `0x72C2C`.
