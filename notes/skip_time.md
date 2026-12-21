# SKIP_TIME - first round record

Status: **IN PROGRESS** (2026-12-17). First pass done: **37/37** catalogued
module bodies implemented and matched (`Implemented == function_count`);
`datacmp` **191 variables / 0 issues**; `verexp` empty; all **3 vtables 100%**;
PE structural audit clean in the module range. Twenty-nine rows are effective
100% (`100.00%*` for the two store-scheduling rows below); eight rows are open
compiler codegen tie-breaks (x87 expression order, store/branch scheduling,
register/stack-slot colouring and pointer-loop shape), with every reference
call, branch, field offset and event present.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **96.90%**, Progress **96.90%**, Implemented **100.00% (37 / 37)** |
| exact rows | **29 / 37** function rows effective 1.0 (two `100.00%*` for store scheduling; raw JSON 0.9643 scalar dtor and 0.9732 `Realize`) + **3 / 3** vtables at 100.00%; 8 open rows listed below |
| `reccmp-datacmp --all` | **191 variables, 0 issues** (174 initialized `.data` globals/strings + 17 `.rdata` constants, all MATCH) |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **3 tables, 100%**: `SKIP_TIME_IDF` `0x1000a0b8`, `Entity` `0x1000a0c4`, `SKIP_TIME` `0x1000a0e8` (catalogue ref addresses) |
| `.text` | ref virtual **`0x8c8c`**, accepted/analysis **`0x8bb4`**; analysis parity `.text 0x8bb4` on both sides |
| `.rdata` | ref virtual **`0xa12`**, accepted **`0x992`**, analysis **`0x9b2`**; module constants block `0x1000a110..0x1000a1b7` is byte-identical to ref; vtable region bytes differ because our function addresses/order differ (all 3 tables 100% by symbol); remainder is CRT closure |
| `.data` | ref virtual **`0x29b8`**, accepted/analysis **`0x2978`**; module initialized block `0x1000b030..0x1000b883` (**0x854 bytes**) is byte-identical to ref, including all strings and dead date/month tables; remaining size difference is CRT/library closure |
| `.reloc` | ref **`0xa12`**, ours **`0x902`** |
| toolchain | VS6 **SP3** (`C2` 12.00.8447; module objects `0x0b/8447` x6) + RTM `VC98\LIB`, `/ML`; Rich **`LIB-DIFF`** (ref-only `0x0c1c7b` product 12 build 7291 x2; count diffs `0x10000` 48/47, `0xa1fe8` 69/60, `0xb20ff` 4/6, `0xe1c83` 15/13, `0x131f62` 5/3) |
| target row | `tools/recon/targets.json`: `cflags` `["/Ob2"]`; `/Ob2` is reference-required so the `SKIP_TIME_IDF` scalar deleting destructor inlines the destructor body (100% instead of a call) |
| analysis parity | `.text 0x8bb4 bytes on both sides` (`build_debug_vc6.py --target SKIP_TIME --skip-build`) |
| structure audit | module range `0x10001000..0x10004485`: no `code`/`unclassified` span and no strong structure-only start; all 37 unexplained spans are CRT/library at `0x1000690c..0x10009c8c`; `blindspots`: `gap-unexplained: 2 (0 with non-padding bytes)` (alignment gaps `0x10001043..0x100010d0` and `0x10002e03..0x10002e80` before scalar destructors), 1 outside-IDA weak start `0x100075bb` (0 strong, CRT region), Ghidra 155 procedures / 155 same-start / 26 IDA-only / 0 Ghidra-only |

## Inventory and catalogue

`python tools\recon\ref_inventory.py --target SKIP_TIME`: **181** bodies,
**37 module**, **144 library**, **0 unknown**; export `0x10002dd0` is
`?CreateEntity@@YAPAVEntity@@PAD@Z`. The catalogue has **37 FUNCTION**
markers, **114 LIBRARY** markers, **191 GLOBAL** markers and **3 VTABLE**
markers; `--check-catalogue` reports `module bodies: 37` with no missing
module body and only `_srand` in the non-module review list.

### Function map

| ref address | body | catalogue symbol | row |
|---|---|---|---:|
| 0x10001000 | `SKIP_TIME_IDF` ctor | `??0SKIP_TIME_IDF@@QAE@XZ` | 100 |
| 0x10001050 | `SKIP_TIME_IDF` scalar deleting dtor | `??_GSKIP_TIME_IDF@@UAEPAXI@Z` | 100 |
| 0x100010d0 | `SKIP_TIME_IDF` dtor body | `??1SKIP_TIME_IDF@@UAE@XZ` | 100 |
| 0x10001140 | `SKIP_TIME_IDF::Open` | `?Open@SKIP_TIME_IDF@@UAEHPBD@Z` | 94.44 |
| 0x10001210 | `SKIP_TIME_IDF::Close` | `?Close@SKIP_TIME_IDF@@QAEXXZ` | 100 |
| 0x10001270 | `SKIP_TIME_IDF::LoadIndex` | `?LoadIndex@SKIP_TIME_IDF@@QAEHXZ` | 97.44 |
| 0x10001340 | `SKIP_TIME_IDF::LoadRecord` | `?LoadRecord@SKIP_TIME_IDF@@QAEHH@Z` | 100 |
| 0x10001520 | `SKIP_TIME_IDF::FindField` | `?FindField@SKIP_TIME_IDF@@QAEPBDHPBD@Z` | 100 |
| 0x10001590 | folded Entity `Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x100015a0 | folded Entity `f5` (`xor eax,eax; ret 0c`) | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x100015b0 | folded Entity `LoadState` (`ret 4`) | `?Realize@Entity@@UAEKK@Z` | 100 |
| 0x100015c0 | folded Entity `CreateState` (`ret 8`) | `?CreateState@Entity@@UAEKKK@Z` | 100 |
| 0x100015d0 | Entity scalar deleting dtor | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x100015f0 | `SKIP_TIME_WORLD` ctor | `??0SKIP_TIME_WORLD@@QAE@XZ` | 100 |
| 0x10001630 | `SKIP_TIME_WORLD` dtor | `??1SKIP_TIME_WORLD@@QAE@XZ` | 100 |
| 0x10001640 | `SKIP_TIME_WORLD::LoadShips` | `?LoadShips@SKIP_TIME_WORLD@@QAEHXZ` | 100 |
| 0x10001da0 | `SKIP_TIME_WORLD::LoadCannons` | `?LoadCannons@SKIP_TIME_WORLD@@QAEHXZ` | 100 |
| 0x10002100 | `SKIP_TIME_WORLD::LoadNations` | `?LoadNations@SKIP_TIME_WORLD@@QAEHXZ` | 100 |
| 0x10002280 | `SKIP_TIME_WORLD::LoadOfficers` | `?LoadOfficers@SKIP_TIME_WORLD@@QAEHXZ` | 100 |
| 0x10002600 | `SKIP_TIME_WORLD::LoadItems` | `?LoadItems@SKIP_TIME_WORLD@@QAEHXZ` | 100 |
| 0x10002770 | `SKIP_TIME_WORLD::FindShipIndex` | `?FindShipIndex@SKIP_TIME_WORLD@@QAEHPBD@Z` | 100 |
| 0x100027d0 | `SKIP_TIME_WORLD::LoadSkills` | `?LoadSkills@SKIP_TIME_WORLD@@QAEHXZ` | 100 |
| 0x10002a10 | `SKIP_TIME_WORLD::LoadIslands` | `?LoadIslands@SKIP_TIME_WORLD@@QAEHXZ` | 100 |
| 0x10002d40 | `SKIP_TIME_WORLD::LoadAll` | `?LoadAll@SKIP_TIME_WORLD@@QAEXXZ` | 100 |
| 0x10002dd0 | export `CreateEntity` (`new SKIP_TIME`) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10002e10 | `SKIP_TIME` scalar deleting dtor | `??_ESKIP_TIME@@UAEPAXI@Z` | 100.00* (raw 0.9643) |
| 0x10002e80 | `SKIP_TIME::Init` | `?Init@SKIP_TIME@@UAEKPAX@Z` | 85.04 |
| 0x100032a0 | `SKIP_TIME::Realize` | `?Realize@SKIP_TIME@@UAEKK@Z` | 71.95 |
| 0x10003650 | `SKIP_TIME::f4` | `?f4@SKIP_TIME@@UAEKKK@Z` | 100.00* (raw 0.9732) |
| 0x100037c0 | `SKIP_TIME::ProcessMessage` | `?ProcessMessage@SKIP_TIME@@UAEKPAUMESSAGE@@@Z` | 94.64 |
| 0x10003870 | `SKIP_TIME::IsOwnShip` | `?IsOwnShip@SKIP_TIME@@QAEHH@Z` | 100 |
| 0x100038e0 | `SKIP_TIME::SelectBehavior8` | `?SelectBehavior8@SKIP_TIME@@QAEXXZ` | 78.32 |
| 0x10003ed0 | `SKIP_TIME::SelectBehaviorDefault` | `?SelectBehaviorDefault@SKIP_TIME@@QAEXXZ` | 96.55 |
| 0x10004000 | `SKIP_TIME::SelectBehavior7` | `?SelectBehavior7@SKIP_TIME@@QAEXXZ` | 67.05 |
| 0x10004270 | `SKIP_TIME::AddShip` | `?AddShip@SKIP_TIME@@QAEHH@Z` | 100 |
| 0x10004310 | `SKIP_TIME::f5` stub | `?f5@SKIP_TIME@@UAEKKKK@Z` | 100 |
| 0x1000447b | CRT `_srand` body called from `Init` | `_srand` | 100 |

## Object and data layout

- `SKIP_TIME : Entity` (frame at `E+0x25C`, `SKIP_TIME_WORLD`):
  world holds `SKIP_TIME_IDF` at `E+0x25C` (IDF object `0x222C0` bytes:
  header `+4/+8/+c`, field count `+0x10`, 32 x 132-byte fields `+0x14`,
  cache control `+0x1094`, cache ids `+0x10a0`, 32 cached blocks `+0x1120`,
  handle `+0x221a0`, filename `+0x221ac`, offset/key tables `+0x222b0/+0x222b4`,
  last field index `+0x222bc`).
- `SKIP_TIME_WORLD` fields at engine offsets: `ships[64]` `E+0x33ADC`-relative
  block per world (`W=E+0x25C`: `ships` `W+0x222C0`, `primaryShip`
  `W+0x33884=E+0x33AE0`, `shipLinks[256]` `W+0x33888=E+0x33AE4`,
  `shipLinkCount` `E+0x342E4`, screen width/height `E+0x342E8/EC`,
  api/service pointers `E+0x342F0..350`, node desc `E+0x34318`, last tick
  `E+0x34328`, scaleX/Y `E+0x34334/38` (preserved uninitialized read in
  `Init`), timer/shade/faces/alpha/offset/state/texture/alpha1/alpha2
  `E+0x35540..35618`, width3/height3 `E+0x35684/88`, navigator id/event
  `E+0x3568C/90`, target id/ship `E+0x35694/98`, timerInt `E+0x3569C`,
  selection arg/selection `E+0x356A4/A0`).
- `SKIP_SHIP_DATA`, `SKIP_SHIP_LINK`, `TEXTURED_SPRITE_FACE`, `SKIP_NODE` and engine API
  slot wrappers are typed in `sd1_source/SKIP_TIME/SKIP_TIME.h`; no raw pointer
  arithmetic. `CalcAngle` is a single inline helper in `d_main.cpp` with the
  reference normalization order and `g_zeroF` comparison.
- Module data: 174 `.data` globals at `0x1000b030..0x1000b883` (shared ship
  fields, event/navigator strings, dead loader strings, month names and the
  `g_monthTable[13][32]` date table with empty leading row at `0x1000b678`)
  plus 17 `.rdata` constants (`g_zeroF` and 16 float/double constants). All
  191 are annotated `GLOBAL` and MATCH in `datacmp`; module `.data` block is
  byte-identical to reference.
- Source is split into six translation units (`a_data.cpp`, `b_idf.cpp`,
  `b_zero.cpp`, `c_world.cpp`, `d_main.cpp`, `e_const.cpp`) to pin `.data`
  order and `.rdata` constant order; `a_data.cpp` reproduces the reference
  block byte-for-byte.

## Residues (compiler codegen, all statements present)

1. **`SKIP_TIME_IDF::Open` 94.44**: one shared return-0 block layout
   difference around the `LoadIndex` failure path (reference duplicates
   `xor eax,eax` after `pop edi`; ours reuses the zero flag/test result).
   Rewriting to the pseudocode's `result = LoadIndex(); if (result) ...`
   shape regressed to 82.96, so the cleaner `if (!LoadIndex()) return 0;`
   form is kept; all CreateFile/SetFilePointer/ReadFile/LoadIndex/strcpy
   paths and field stores are present.
2. **`SKIP_TIME_IDF::LoadIndex` 97.44**: instruction scheduling around
   `SetFilePointer` (reference loads `m_fieldCount` before pushing `0`;
   ours pushes `0` first, then loads `m_fieldCount`); every loop operation,
   offset/key store and `LoadRecord` call is present.
3. **`SKIP_TIME::Init` 85.04**: x87 operand order in
   `scaleX * g_three` / `scaleY * g_three` (reference loads scale first,
   ours loads `g_three` first), face/global field store scheduling and the
   final `m_gameInfo1` copy/prologue block ordering. All service calls,
   events (`2030`, `v77`, `v32`), LoadAll, face initialisation, seeds and
   field stores are present.
4. **`SKIP_TIME::Realize` 71.95**: x87 expression order in timer/alpha/shade
   calculations, tick store scheduling and branch/epilogue layout. The
   source follows the IDA pseudocode statement order; changing the clamp
   assignment to literal `1500.0f` regressed to 69.25, so the annotated
   `g_fadeTime` constant is kept. All API calls, node updates, state
   transitions, events (`17`, `34`, `2030`, `v46`, `v77`) and behavior
   dispatch branches are present.
5. **`SKIP_TIME::ProcessMessage` 94.64**: three load/store ordering moves in
   the `0x7D7` and `0x7EA` arms (reference loads both payload dwords before
   the two stores; `0x7EA` stores `targetId` after `push` of the argument).
   A locals-based rewrite regressed to 79.65 and was reverted; all handlers
   (`0x17`, `0x7D7`, `0x7EA`) and returns are present.
6. **`SKIP_TIME::SelectBehaviorDefault` 96.55**: callee-saved `edi` is pushed
   before the loop in the reference and at the loop entry in ours (jump
   offsets shift by 2); all checks, events (`2016`/`2032`), vector math and
   loop logic match.
7. **`SKIP_TIME::SelectBehavior8` 78.32**: pointer/index register colouring
   and stack-slot assignment across the two loops, x87 operand order in the
   inlined angle normalization, and branch target offsets; every branch
   (primary ship/data checks, own-ship/selection logic, normal vs fast path,
   target angle/event `1639`) is present.
8. **`SKIP_TIME::SelectBehavior7` 67.05**: reference strength-reduces the
   `i=-1` loop with a pointer starting before `shipLinks` and keeps the
   primary entity in a stack slot; ours indexes `m_world.shipLinks[i]` and
   keeps the primary entity in `ebp`, plus x87 normalization operand order.
   All loop filtering (`IsOwnShip`/primary id), events (`2016`/`2032`/`1639`)
   and angle calculations match.
9. **`SKIP_TIME` scalar deleting dtor / `SKIP_TIME::f4` (effective 100.00%)
   **: raw JSON 0.9643 / 0.9732 from one store moved across a load/push
   (`m_handle = -1`, `state = -1`, `timer = 0` store scheduling); console
   reports both as aligned `100.00%*`; no semantic difference.

## Audit notes

- `blindspots.py --module SKIP_TIME`: 181 inventory procedures, 151 annotated
  starts, 0 documented-unannotated, 30 blind (all CRT/library helpers),
  `gap-unexplained: 2 (0 with non-padding bytes)` — the two rows are
  alignment gaps before scalar destructors (`0x10001043..0x100010d0`,
  `0x10002e03..0x10002e80`), not functions. Ghidra 155/155 same-start,
  26 IDA-only, 0 Ghidra-only. One outside-IDA weak start `0x100075bb`
  (0 strong) in the CRT region.
- `structure_audit.py --module SKIP_TIME`: module code range
  `0x10001000..0x10004485` has no structural spans at all; all 37 spans
  (`padding=1013B/21`, `data=93B/3`, `code=27B/1`, `unclassified=276B/12`)
  are in the CRT/library region `0x1000690c..0x10009c8c`; 175/175 IDA
  starts reached/confirmed.

## Missing CRT code closure restored (2026-12-18)

The reference's discarded closure member(s) `__aulldiv` (`ulldiv.obj`), `__aullrem` (`ullrem.obj`) were missing from our
`.text`. `tools/recon/targets.json` now passes the corresponding
`/INCLUDE:` linker flag(s), so LINK pulls the exact `LIBC.LIB` members without
changing module code. `.text` is now `0x8ca4` accepted/analysis vs ref
`0x8c8c`; the missing-member scan reports no reference code member absent from
ours; imports are unchanged.

