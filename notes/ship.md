# SHIP - reconstruction record

Status: **IN PROGRESS** (2026-12-19, first catalogue pass, not yet closure).
All **58/58** reccmp function rows are implemented/matched at row level
(`Implemented 100.00%`); reccmp `--nolib` Accuracy/Progress is **70.99%**,
`datacmp` **171 variables / 0 issues**, empty `verexp`, all **5 vtables
100%**, and a clean PE missed-method audit (0 blind, 0 unexplained gaps,
0 strong structure-only starts). 23 rows are exact; the
remaining rows are open reconstruction work/residues documented below.
The target remains IN PROGRESS until reccmp closure and until the large
routines reach branch/field parity.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **70.99%**, Progress **70.99%**, Implemented **100.00% (58 / 58)** |
| exact/inspected rows | 100% rows include the Entity/SHIP_BASE stubs, controls lookup, CVECTOR ctor/LengthSq, SHIP_IDF lifecycle/load index, SHIP Execute/f4, Entity/SHIP destructors, CRT `_fopen`/`__fsopen`; 23 rows raw 100% |
| `reccmp-datacmp --all --verbose` | **171 variables, 0 issues** (all module strings, mutable globals, BSS buffers and `flt_1001E844[16]`) |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **5 tables, 100%**: `SHIP_BASE` `0x1001b0e0`, `Entity` `0x1001b10c`, `SHIP_IDF` `0x1001b21c`, `SHIP` `0x1001b338`, `SHIP_MID` `0x1001b378` |
| `.text` | analysis parity `.text 0x107e0 bytes on both sides` (`build_debug_vc6.py --target SHIP`) |
| toolchain | VS6 **SP3** `C2` 12.00.**8447**, `CL` 12.00.8168, `C1`/`C1XX` 12.00.8472, `LINK` 6.00.8447 + RTM `VC98\LIB`, `/ML`; ref Rich 8 entries (module objects `0x0b/8447` x9), ours 7 entries (`0x0b/8447` x7); verdict **LIB-DIFF** (ref-only `0xc1c7b`, count diffs `0x10000` 57/56, `0xa1fe8` 92/90, `0xb1fe8` 10/8, `0xb20ff` 9/7, `0xc1c7b` 2/0, `0xe1c83` 26/25) |
| target row | `tools/recon/targets.json` SHIP unchanged (`kind:dll`, standard `SHIP_EXPORTS`, empty cflags/libs/ldflags) |
| source layout | `sd1_source/SHIP/`: `SHIP.h` (types/interfaces/layouts), `SHIP_data.h` + `0_data.cpp` (157 module strings + 14 BSS/mutable globals and `flt_1001E844[16]`), `a_core.cpp` (path/IDF, PLAYER helpers, factory/destructor), `a_base.cpp` (SHIP_BASE/controls/f5 helpers), `b_physics.cpp` (UpdateState/WaveMotion), `c_ship.cpp` (Init, Realize, AdvancedExecute, f5, CriticalHit, Sink, HitEffect, UpdateSails, LoadDef), `e_giants.cpp` (Move, PointMove, ProcessMessage, OnWave), `z_vec.cpp` (CVECTOR, VecDivide) |
| catalogue | `reccmp/annotations/SHIP.cpp`: 58 FUNCTION, 330 LIBRARY, 171 GLOBAL, 5 VTABLE markers; `ref_inventory --check-catalogue`: 58 module bodies, no missing body |
| annotations lint | `tools\reccmp\annotations_lint.py reccmp\annotations\SHIP.cpp --strict` clean (exit 0) |
| `blindspots` | 396 IDA procedures; 387 annotated at start / 0 interior-only / 9 documented-unannotated, **0 blind**, **`gap-unexplained: 0` (0 with non-padding bytes)**; Ghidra 296 procedures / 275 same-start / 121 IDA-only / 0 Ghidra-only |
| structure audit | module code range `0x10001000..0x10002ce0` (first module FUNCTION to first LIBRARY `nullsub_1`): only span `0x10002bd9` (3 B padding); no `code` or `unclassified` span; `structure_only_strong` empty; 6 outside-IDA starts (0 strong) are library-region CRT decimal helpers |
| `update_html.py SHIP` | wrote `reports/reccmp/SHIP.html`, `SHIP_full.html`, refreshed `reports/reccmp/index.html` |

## Inventory and layout

`python tools\recon\ref_inventory.py --target SHIP`: **417 bodies, 58 module,
330 library, 29 unknown**; export `0x100038e0` is
`?CreateEntity@@YAPAVEntity@@PAD@Z`. The 58 module addresses are marked 1:1
in the catalogue. The 29 unknown bodies are interior exception/cleanup
fragments (61-byte/52-byte EH regions and 25-byte tails) plus
`0x100093a0` (a 48-byte jump table in the CRT library region) and the 8
SEH funclets `0x1001a670..0x1001a6e0`; the 9 IDA procedures are documented
in the catalogue header, the remaining fragments are inside already-marked
bodies.

Reverse-engineered layout:

- `Entity` base vtable (9 slots, `COMMON_H/entity.h`); `SHIP_BASE : Entity`
  vtable `0x1001b0e0` (11 slots; adds `SetValue`/`Set6`, overrides
  `Realize`/`ProcessMessage` with the zero-return stub at `0x100010a0`);
  `SHIP_MID : SHIP_BASE` vtable `0x1001b378` (12 slots; adds slot 11
  `OnWave(float)`, base stub `0x10003a50`); `SHIP : SHIP_MID` final vtable
  `0x1001b338` (16 slots: destructor, Init, Execute, Realize, f4, f5,
  ProcessMessage, base LoadState/CreateState/SetValue/Set6, Move, PointMove,
  WaveMotion, Sink, slot 11 `OnWave`). Object size `0x26EA0`.
- `SHIP_IDF` vtable `0x1001b21c` (2 slots: scalar deleting destructor,
  `Open`), size `0x222C0` (header at `SHIP+0x4AE0`; 32-field inline record
  + 32-entry cache + file name/offsets/query fields).
- `SHIP_STATE` is the `0xD8` block at `SHIP+0x158`: flags `+0x00`, enemy id
  `+0x04`, dynamics constants `+0x08..+0x1C`, accumulator `+0x20`,
  position/angles/velocity/angular velocity `+0x24..+0x53`, sail ratio
  `+0x54`, heading/steer `+0x58/+0x5C`, two double remainders
  `+0x60/+0x68`, sail level `+0x70`, cargo capacity `+0x74`, target
  `+0x88..+0x93`, entity id `+0x94`, names `+0x98`/`+0xB8`.
- `SHIP` tail fields: wave samples `m_waveSamples[20]` at `0x26DA4`,
  `m_26DF4/8/C` at `0x26DF4..`, API pointers at `0x26E00/04/08/0C`, model
  id at `0x26E1C`, 32 tracked item ids at `0x26E20`.
- `PLAYER` mirrors `CORE_PLAYER`: date at `+0xB0..+0x10B`, profile at
  `+0x178..+0x4AF`, ship data `+0x4D4..+0x7C3` (model string at `+0x4F8`,
  hull max/cur/ratio `+0x518/+0x51C/+0x520`, crew max/cur/ratio
  `+0x524/+0x52C/+0x530`, goods `+0x560[128]`), rig at `+0x7EC..+0x83B`,
  block stats/level/flags at `+0x83C..+0x867`, slots at `+0xA40[6]`.
- `SHIP_ENTITY` world object model: position is the matrix translation
  `+0xB4/+0xB8/+0xBC`, orientation/axis `+0x104..+0x10C`, dimensions
  `+0x110..+0x124`, radius `+0x134`, fall/destination block
  `+0x140..+0x154`.
- Engine interfaces are local typed virtual classes in `SHIP.h` using the
  exact vtable offsets (API slots `0x18/0x8C/0xA0/0xA8/0xAC/0xB4/0xB8/0xBC/0xF0/0xF8/0x144/0x148/0x154`,
  service2 `0x18/0x4C/0x50/0x54/0x64/0x94`, service3 `0x04/0x0C/0x34`,
  coordinator slot `0x2C/0x34/0x38`).

## Known gaps / residues (open work)

The following rows are below 100% and are NOT all mere compiler tie-breaks;
the large routines need further branch/field fidelity passes:

| ref address | row | similarity | residue |
|---|---:|---:|---|
| 0x100051a0 | SHIP::Move | 4.80% | sinking branch reconstructed; normal sailing path (wake sampling grid, collision/events, coordinator interactions) is simplified; full branch parity pending |
| 0x1000d990 | SHIP::OnWave | 1.50% | OBB ship-vs-ship collision SAT/response tree not fully reconstructed; simplified collision response retains helper calls |
| 0x10009400 | SHIP::ProcessMessage | 25.26% | main message types 0x0E/0x19/0x100/0x666..0x669/0x7D7/0x7E0/0x7E5/0xBD2/0x7E1/0xBB2.. implemented; some secondary branches/event arguments simplified |
| 0x10004810 | SHIP::AdvancedExecute | 24.64% | item collection/cargo/messages and movement tail present; some stack/loop/event sequences differ |
| 0x10001160 | SHIP::UpdateState | 24.29% | wind/sail physics present; x87/source-shape and some intermediate vector arithmetic still differ |
| 0x100040d0 | SHIP::Realize | 31.50% | player state, repair planks, coordinator flags, 200-step wave loop and 1700-chunk stepping present; source shape/SEH differ |
| 0x1000b990 | SHIP::PointMove | 26.68% | path heading, target speed and cleanup implemented; some local arithmetic/scheduling differs |
| 0x10001990 | SHIP::WaveMotion | 47.64% | wave grid and 11x11 force integration present; intermediate float/stack shape differs |
| 0x10001e60 | SHIP::LoadDef | 47.94% | def parsing, hierarchy, entity creation/events, trim/camera setup present; some call/register layout differs |
| 0x1000d290 | SHIP::CriticalHit | 44.69% | damage/fall pieces/events present; random/event argument packing and stack shape differ |
| 0x1000cb70 | SHIP::HitEffect | 47.41% | mesh lookup/triangle nearest-point/event present; float stack scheduling and some arithmetic differ |
| 0x1000b6f0 | SHIP::f5 | 44.39% | sail key handling/events present; shared loop layout and event literal references differ |
| 0x1000cfc0 | SHIP::Sink | 64.92% | goods drops/items/events present; stack/loop layout differs |
| 0x1000d7e0 | SHIP::UpdateSails | 50.58% | flag/sail texture lookup and events present; field/register shape differs |
| 0x10003bc0 | SHIP::Init | 58.40% | resources, path text, goods files and service setup present; inlined API sequences/object init ordering differ |
| 0x100038e0 | CreateEntity | 39.15% | factory allocates/initializes SHIP; constructor code layout differs from inlined reference sequence |
| 0x10003620 | PLAYER::AdvanceTime | 39.81% | calendar/rank/reputation math present; x87 double/float and branch layout differ |
| 0x10003780 | PLAYER::ApplyDamage | 16.90% | hull/crew damage math present; source shape/register choice differs |
| 0x10003520 | SHIP_IDF::GetField | 41.82% | record/field walk present; loop layout/inlined cache shape differs |
| 0x10002c20 | SHIP_FindDelimiter | 32.70% | search semantics present; rewritten without goto for style, scheduling differs |
| 0x10002dd0 | SHIP_PATH::ResolveIni | 52.14% | INI substitution present; string/loop code shape differs |
| 0x10002fd0 | SHIP_IDF scalar dtor | 37.50% | body matches destructor semantics; compiler call/inline shape differs |
| 0x1000cf80 | SHIP::IsMode | 72.22% | exact branch semantics; register/source shape differs |
| 0x1000d7e0 / 0x1000cf80 etc | remaining | 70-95% | small compiler-shape residues (branch order, register use, inlining, x87 spill) with all fields/calls present |

No byte patches, dummy variables, inline asm, pragmas or raw pointer
arithmetic were used. All source files compile with the SP3 toolchain and
the accepted/recompiled `.text` sizes are identical (`0x107e0`).
