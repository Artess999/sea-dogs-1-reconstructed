# SKIP_TIME - first round record

Status: **IN PROGRESS** (2026-12-26). First pass done: **37/37** catalogued
module bodies implemented and matched (`Implemented == function_count`);
`datacmp` **9 variables / 0 issues**; `verexp` empty; all **3 vtables 100%**;
PE structural audit clean in the module range. Thirty-six of 37 rows are raw
exact 100%; one row is open at 99.76 (`SKIP_TIME::SelectBehavior8`, single
store/push scheduling placement), with every reference call, branch, field
offset and event present. The target's reference
`/Ow` alias flag is in `targets.json`; the reference `3.0f` constant and
Execute's nine float constants are emitted as compiler float literals rather
than named globals. `CalcAngle` keeps its normalized value in a `float` local
(reference float×double x87 promotion), which reproduces the reference
`fld st(0)`/`fxch` sequence and closes `SelectBehavior7`.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **99.99%**, Progress **99.99%**, Implemented **100.00% (37 / 37)** |
| exact rows | **36 / 37** function rows raw 1.0 + **3 / 3** vtables at 100.00%; 1 open row listed below (`SelectBehavior8` 99.76) |
| `reccmp-datacmp --all` | **9 variables, 0 issues** (`g_defaultFieldValue`, `g_monthTable`, `g_zeroF`, `g_pi`, `g_inv2Pi`, `g_twoPi`, `g_threePiHalf`, `g_piHalf`, `g_seven` MATCH; 172 `STRING` markers cover the module literals; Execute's nine compiler float literals and `3.0f` auto-match as FLOAT) |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **3 tables, 100%**: `IDF` `0x1000a0b8`, `Entity` `0x1000a0c4`, `SKIP_TIME` `0x1000a0e8` (catalogue ref addresses) |
| `.text` | ref virtual **`0x8c8c`**, accepted/analysis **`0x8c74`**; analysis parity `.text 0x8c74` on both sides |
| `.rdata` | ref virtual **`0xa12`**, accepted **`0x992`**, analysis **`0x9b2`**; the `3.0f` literal and Execute's nine float constants are compiler float constants (accepted `0x1000a10c`.. vs ref `0x1000a138`..) and shift the following named constants; the nine GLOBAL variables match by name/value in datacmp (the string literals are `STRING` markers); vtable region bytes differ because our function addresses/order differ (all 3 tables 100% by symbol); remainder is CRT closure |
| `.data` | ref virtual **`0x29b8`**, accepted/analysis **`0x2878`**; module initialized block `0x1000b030..0x1000b883` (**0x854 bytes**) preserves the reference string/date/month layout and values; remaining size difference is CRT/library closure |
| `.reloc` | ref **`0xa12`**, ours **`0x900`** |
| toolchain | VS6 **SP3** (`C2` 12.00.8447; module objects `0x0b/8447` x6) + RTM `VC98\LIB`, `/ML`; Rich **`LIB-DIFF`** (ref-only `0x0c1c7b` product 12 build 7291 x2; count diffs `0x10000` 48/47, `0xa1fe8` 69/60, `0xb20ff` 4/6, `0xe1c83` 15/13, `0x131f62` 5/3) |
| target row | `tools/recon/targets.json`: `cflags` `["/Ob2", "/Ow"]`; `/Ob2` inlines the `IDF` scalar deleting destructor body and `/Ow` reproduces the reference alias assumption (fixes `ProcessMessage` to 100.00%) |
| analysis parity | `.text 0x8c74 bytes on both sides` (`build_debug_vc6.py --target SKIP_TIME --skip-build`) |
| structure audit | module range `0x10001000..0x10004485`: no `code`/`unclassified` span and no strong structure-only start; all 37 unexplained spans are CRT/library at `0x1000690c..0x10009c8c`; `blindspots`: `gap-unexplained: 2 (0 with non-padding bytes)` (alignment gaps `0x10001043..0x100010d0` and `0x10002e03..0x10002e80` before scalar destructors), 1 outside-IDA weak start `0x100075bb` (0 strong, CRT region), Ghidra 155 procedures / 155 same-start / 26 IDA-only / 0 Ghidra-only |

## Inventory and catalogue

`python tools\recon\ref_inventory.py --target SKIP_TIME`: **181** bodies,
**37 module**, **144 library**, **0 unknown**; export `0x10002dd0` is
`?CreateEntity@@YAPAVEntity@@PAD@Z`. The catalogue has **37 FUNCTION**
markers, **114 LIBRARY** markers, **9 GLOBAL** markers, **172 STRING** markers
and **3 VTABLE** markers; `--check-catalogue` reports `module bodies: 37` with no missing
module body and only `_srand` in the non-module review list.

### Function map

| ref address | body | catalogue symbol | row |
|---|---|---|---:|
| 0x10001000 | `IDF` ctor | `??0IDF@@QAE@XZ` | 100 |
| 0x10001050 | `IDF` scalar deleting dtor | `??_GIDF@@UAEPAXI@Z` | 100 |
| 0x100010d0 | `IDF` dtor body | `??1IDF@@UAE@XZ` | 100 |
| 0x10001140 | `IDF::Open` | `?Open@IDF@@UAEHPBD@Z` | 100 |
| 0x10001210 | `IDF::Close` | `?Close@IDF@@QAEXXZ` | 100 |
| 0x10001270 | `IDF::LoadIndex` | `?LoadIndex@IDF@@QAEHXZ` | 100 |
| 0x10001340 | `IDF::LoadRecord` | `?LoadRecord@IDF@@QAEHH@Z` | 100 |
| 0x10001520 | `IDF::FindField` | `?FindField@IDF@@QAEPBDHPBD@Z` | 100 |
| 0x10001590 | Entity `Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEHPAX@Z` (`Entity::Init`) | 100 |
| 0x100015a0 | folded Entity 3-arg `ProcessMessage` (`xor eax,eax; ret 0c`) | `?ProcessMessage@Entity@@UAEJKKK@Z` (`Entity::ProcessMessage(unsigned long, unsigned long, unsigned long)`) | 100 |
| 0x100015b0 | folded Entity `LoadState` (`ret 4`) | `?Execute@Entity@@UAEJK@Z` (`Entity::LoadState`) | 100 |
| 0x100015c0 | folded Entity `CreateState` (`ret 8`) | `?CreateState@Entity@@UAEKKK@Z` (`Entity::CreateState`) | 100 |
| 0x100015d0 | Entity scalar deleting dtor | `??_GEntity@@UAEPAXI@Z` (`Entity::\`scalar deleting destructor'`) | 100 |
| 0x100015f0 | `WORLD_DATA` ctor | `??0WORLD_DATA@@QAE@XZ` | 100 |
| 0x10001630 | `WORLD_DATA` dtor | `??1WORLD_DATA@@QAE@XZ` | 100 |
| 0x10001640 | `WORLD_DATA::LoadShips` | `?LoadShips@WORLD_DATA@@QAEHXZ` | 100 |
| 0x10001da0 | `WORLD_DATA::LoadCannons` | `?LoadCannons@WORLD_DATA@@QAEHXZ` | 100 |
| 0x10002100 | `WORLD_DATA::LoadNations` | `?LoadNations@WORLD_DATA@@QAEHXZ` | 100 |
| 0x10002280 | `WORLD_DATA::LoadOfficers` | `?LoadOfficers@WORLD_DATA@@QAEHXZ` | 100 |
| 0x10002600 | `WORLD_DATA::LoadItems` | `?LoadItems@WORLD_DATA@@QAEHXZ` | 100 |
| 0x10002770 | `WORLD_DATA::FindShipIndex` | `?FindShipIndex@WORLD_DATA@@QAEHPBD@Z` | 100 |
| 0x100027d0 | `WORLD_DATA::LoadSkills` | `?LoadSkills@WORLD_DATA@@QAEHXZ` | 100 |
| 0x10002a10 | `WORLD_DATA::LoadIslands` | `?LoadIslands@WORLD_DATA@@QAEHXZ` | 100 |
| 0x10002d40 | `WORLD_DATA::LoadAll` | `?LoadAll@WORLD_DATA@@QAEXXZ` | 100 |
| 0x10002dd0 | export `CreateEntity` (`new SKIP_TIME`) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10002e10 | `SKIP_TIME` scalar deleting dtor | `??_ESKIP_TIME@@UAEPAXI@Z` | 100 |
| 0x10002e80 | `SKIP_TIME::Init` | `?Init@SKIP_TIME@@UAEHPAX@Z` | 100 |
| 0x100032a0 | `SKIP_TIME::Execute` | `?Execute@SKIP_TIME@@UAEKK@Z` | 100 |
| 0x10003650 | `SKIP_TIME::Realize` | `?Realize@SKIP_TIME@@UAEJKJ@Z` | 100 |
| 0x100037c0 | `SKIP_TIME::ProcessMessage` | `?ProcessMessage@SKIP_TIME@@UAEKPAE@Z` | 100 |
| 0x10003870 | `SKIP_TIME::IsOwnShip` | `?IsOwnShip@SKIP_TIME@@QAEHH@Z` | 100 |
| 0x100038e0 | `SKIP_TIME::SelectBehavior8` | `?SelectBehavior8@SKIP_TIME@@QAEXXZ` | 99.76 |
| 0x10003ed0 | `SKIP_TIME::SelectBehaviorDefault` | `?SelectBehaviorDefault@SKIP_TIME@@QAEXXZ` | 100 |
| 0x10004000 | `SKIP_TIME::SelectBehavior7` | `?SelectBehavior7@SKIP_TIME@@QAEXXZ` | 100 |
| 0x10004270 | `SKIP_TIME::AddShip` | `?AddShip@SKIP_TIME@@QAEHH@Z` | 100 |
| 0x10004310 | `SKIP_TIME::ProcessMessage(dword, dword, dword)` | `?ProcessMessage@SKIP_TIME@@UAEJKKK@Z` | 100 |
| 0x1000447b | CRT `_srand` body called from `Init` | `_srand` | 100 |

## Object and data layout

- `SKIP_TIME : Entity, ENTITY_BASE_FIELDS` (frame at `E+0x25C`, `SKIP_TIME_WORLD`;
  shared base prefix +0x004..+0x083, sprite handle `m_spriteHandle` at +0x084):
  world holds shared `IDF` (`COMMON_H/idf_reader.h`) at `E+0x25C` (IDF object `0x222C0` bytes:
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
  `Init`), timer/shade/faces/alpha/fov/baseFov/state/texture/viewportTop/viewportBottom
  `E+0x35540..35618`, width3/height3 `E+0x35684/88`, navigator id/event
  `E+0x3568C/90`, target id/ship `E+0x35694/98`, timerInt `E+0x3569C`,
  selection arg/selection `E+0x356A4/A0`).
- `SKIP_SHIP_LINK` remains a local link record (`dword id; PLAYER *data;`) in
  `sd1_source/SKIP_TIME/SKIP_TIME.h`; the former local `SKIP_ENTITY` partial
  view was removed in the 2027-01-01 decision-artifact pass. `d_main.cpp` now
  uses the canonical `SHIP *` from `COMMON_H/ship_entity.h` (inherited
  `GAME_ENTITY::m_owner`/`m_pos`/`m_dir.y`), reading the `+0x19C` word as
  `m_state.m_speed.z` (reference `SHIP/asm/10009400.asm:1233`,
  `SKIP_TIME/asm/10003ED0.asm:41`). The world object derives from the shared
  `WORLD_DATA` (`SKIP_TIME_WORLD_DATA : public WORLD_DATA`), game info uses
  shared `ENGINE_CONFIG`, `spriteRect` is `RECT`, camera nodes use shared
  `ENGINE_CAMERA_RECORD`, and `TEXTURED_SPRITE_FACE` is shared from `face.h`;
  no raw pointer arithmetic. The four unaccessed opaque layout gaps that
  preserved original reference offsets (`unk_340A8[0x14]`,
  `unk_34340[0x1130]`, `unk_35558[0x10]`, `unk_35578[0x10C]`) were removed in
  the 2027-01-02 develop cleanup: `SKIP_TIME_WORLD_DATA` is internal to this
  module, its layout is not exposed to other modules, and all accesses go
  through named fields. The compact layout is covered by
  `test/unit/test_skip_time_layout.cpp`; `AddShip`, `IsOwnShip`,
  `SelectBehaviorDefault` and `ProcessMessage` are covered by
  `test/behavior/test_skip_time_world.cpp`. Reference offsets before/after the
  former gaps (`E+0x342F0`, `E+0x35540..35618`, `E+0x35684..356A4`) remain
  recorded above as historical reconstruction evidence.
  `CalcAngle` is a single inline helper in `d_main.cpp` with the reference
  normalization order and `g_zeroF` comparison.
- Module data: the `.data` block at `0x1000b030..0x1000b883` holds shared ship
  fields, event/navigator strings, dead loader strings, month names and the
  `g_monthTable[13][32]` date table with empty leading row at `0x1000b678`;
  the `GLOBAL` variables are `g_defaultFieldValue` (`0x1000b488`) and
  `g_monthTable` (`0x1000b678`), the rest of the 172 data markers are `STRING`.
  The seven `.rdata` constants (`g_zeroF`, `g_pi`, `g_inv2Pi`, `g_twoPi`,
  `g_threePiHalf`, `g_piHalf`, `g_seven`) are `GLOBAL` as well; all nine match
  in `datacmp`. The reference `3.0f` at
  `0x1000a138` and Execute's nine float constants at `0x1000a13c..0x1000a15c`
  are emitted as compiler literals with no `GLOBAL` marker and match as
  auto-detected FLOATs on both sides.
- Source is split into six translation units (`a_data.cpp`, `b_idf.cpp`,
  `b_zero.cpp`, `c_world.cpp`, `d_main.cpp`, `e_const.cpp`) to pin `.data`
  order and `.rdata` constant order; `a_data.cpp` reproduces the reference
  block byte-for-byte.

## Residues (compiler codegen, all statements present)

1. **`SKIP_TIME::SelectBehavior8` 99.76**: the two loop preconditions now
   match after expressing the loops as `for (linkIndex = 0; ...)` with
   `SKIP_SHIP_LINK *shipLink = &m_world.shipLinks[linkIndex]` (the reference
   emits `jle` before the loop-base `lea`; the old `while` emitted the `lea`
   first). The only remaining difference is one scheduler placement:
   `eventPosition[0] = ...; eventPosition[1] = 0.0f; eventPosition[2] = ...;`
   schedules the zero store before the four `Send_Message(2016, ...)` argument
   pushes (ours `mov [esp+0x30],0`; reference `mov [esp+0x40],0` after the
   pushes). Every branch, call, field offset and event (`2016`/`2032`/`1639`)
   is present. The VC6 scheduler sources (`sched_ready_insert`,
   `sched_compute_priorities`, `sched_break_dep_by_displacement`) show this is
   a ready-list/index tie; assignment-order, temporary, struct, scalar,
   memset, helper, literal-type, declaration-order, CPU-target (`/G4`/`/G5`)
   and alias-flag variants were compiled and did not flip it without breaking
   other matched instructions.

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

## Init queue recheck (2026-12-24)

REA IDA `0x10002e80` (`sub_10002E80`, 1056 bytes) confirms the earlier
functional identity and naming recheck: the body initializes the VAPI, core
interface, renderer/API2D/sound services, watcher, screen size, texture,
faces, sprite rect, scale, world data, cursor, viewport/fade/fov, srand/ticks,
navigator, ship links, config copies and tail state as documented above. The
canonical decorated symbol remains `?Init@SKIP_TIME@@UAEHPAX@Z`; no reference
SKIP_TIME DLL string contains `Init` or `api`.

A fresh VS6 SP3 build reports `SKIP_TIME::Init (0x10002e80) is 100.00%
similar to the original` (raw exact match); ordering the `InitFace` fields as
`x, y, u, tw, th, v, color, back` reproduces the reference scheduled stores.
Current build: Accuracy **99.99%**, Progress **99.99%**, Implemented **37 / 37**,
datacmp 9 variables / 0 issues, vtables 3/3 100%, `verexp` empty, annotation
lint clean, `.text` parity `0x8c74` on both sides; `method_queue.py refresh
--matching` keeps only `SelectBehavior8` (99.76) below 100.

## Parser boundary audit (2026-12-26)

The independent boundary audit (`docs/parser-boundary-audit-2026-12-26.md`; full per-project report `reports/reccmp/parser-boundary-audit-2026-12-26.md`) confirms **2** repaired function boundary/instruction-set row(s) in this target; all now match the independent oracle (`ok`, or adjudicated `eh_outside_limit` warning only).

- EH funclets: 2

Changed rows: `0x10006be5` ___crtGetStringTypeA, `0x1000908c` ___crtLCMapStringA.

Canonical `--nolib` and `_full` reports were regenerated after the parser boundary fix.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `b_idf.cpp`, `d_main.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Style-rule audit (SKIP_TIME)

- Tree state: branch `main`, HEAD `5d6164e5`; unstaged batch S-4 edits (SM-07).
- Scanner: `python tools\recon\style_rules_scan.py --module SKIP_TIME --include-exempt --json %TEMP%\opencode\style-audit-after-s4.json`
- Summary: before candidate=2 (r6 2) -> after candidate=0; fixed 2, retained documented exceptions 0. Final global scan candidate 413; SKIP_TIME candidate 0.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-5 | 0 | 0 | - | - |
| 6 names | 2 | 2 | fixed 2 | `d_main.cpp:38,43,46` `InitFace` parameters `u`/`v` -> `texU`/`texV` for `TEXTURED_SPRITE_FACE` fields; `x`/`y` stay conventional coordinates |
| 7-8 | 0 | 0 | - | - |

- Retained exceptions: none.
- Original-engine bug references: none new; GOG patches: none.
- Cross-module checks: `SKIP_TIME.h` unchanged and included only by SKIP_TIME sources; only SKIP_TIME rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x8c74` bytes on both sides.
  - reccmp --nolib: 37/37 implemented, Accuracy/Progress 99.99% (baseline `SKIP_TIME::SelectBehavior8` 99.76 residue unchanged).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 3/3 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Original-engine bug references: #136-#138, #313/#345/#370 and #495-#497
  (IDF LoadIndex/LoadRecord/Close, failed-Init destructor, Execute unchecked
  camera/config) preserved.
- Open questions/residues: none new.

## Original bug fixes (2027-01-02)

- #136: `SelectBehavior8` checks `FindShipIndex` results against -1 before indexing `m_ships`, using zero speed for unknown models.
- #137: Initialized `scaleX`/`scaleY` in constructor and before computing `width3`/`height3` in `Init`, removing the uninitialized read.
- #138: `Init` now rejects missing render and node services and only checks the sound service once.
- #370: Officer loaders check the record/name before zeroing and bound loops to `WORLD_OFFICER_CAPACITY`, so the terminating lookup no longer zeroes an extra record or `m_officerCount`/following fields.
- #495: SKIP_TIME `IDF` closes/frees on failures, avoids `CloseHandle(-1)`, bounds filename copy, rejects negative indices, updates `m_currentRecord` on cache hits, and frees partial index allocations.
- #496: Added `SKIP_TIME` constructor initializing world api/node/service pointers and sprite handle; destructor checks node API and world API before calls.
- #497: `Execute` checks camera record and game config results before dereferencing them.
- `WORLD_DATA` loaders zero records, bound arrays, parse fractional `firerange` and full `map_cell`, clear nation filename (#62/#65/#313/#345).
