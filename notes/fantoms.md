# FANTOMS - world/cargo entity reconstruction

Status: **IN PROGRESS** (2026-12-26, fifth pass). First pass complete:
**41 / 41** reccmp function rows implemented and matched
(`Implemented == function_count`, `function_count` 41); `datacmp` **7 variables / 0 issues**;
`verexp` empty; all five vtables **100%**; PE structural missed-method audit
clean in the module code range. **39 / 41** function rows are exact 100%;
the remaining 2 rows are compiler/layout residues with every reference
call, branch, field offset, string and store present. The CRT startup
`0x10005422` is an explicit `LIBRARY` row and is excluded by `--nolib`.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **99.55%**, Progress **99.55%**, Implemented **41 / 41** (`function_count` 41) |
| exact rows | **39 / 41** function rows at 100%; 5 / 5 vtables 100%; 2 open rows listed below |
| `reccmp-datacmp --all --verbose` | **7 variables, 0 issues**, all MATCH: `g_defaultFieldValue`, `__adjust_fdiv`, `__pRawDllMain`, `g_lightGoodsWeightFactor`, `g_maxTraitValue`, `g_baseTraitValue`, `g_traitClassFactor`; 200 `STRING` markers cover the module literals |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **5 tables, 100%**: `Entity`, `FANTOMS`, `IDF`, `GAME_DATE`, `PLAYER` |
| `build_debug_vc6.py` | `.text 0xabb0 bytes on both sides` (accepted vs analysis) |
| `.text` | ref **0xabcc**, accepted **0xabb0** (-0x1c); module code range ref `0x10001000..0x10005070`; ProcessMessage PDB extent 0x1a67 vs ref IDA 0x1a6b (-4 bytes, see residues) |
| `.rdata` | ref **0xa30**, accepted **0xa30** (exact size), analysis **0xa50** (debug directory +0x20) |
| `.data` | ref **0x29b8**, accepted/analysis **0x29b8**; module data block `0x1000d030..0x1000d86f` byte-identical; first data diff is CRT at `0x1000d870` |
| `.reloc` | ref **0xaac**, ours **0xa50** (-0x5c) |
| toolchain | VS6 **SP3** (`C2` 12.00.8447, `C1`/`C1XX` 12.00.8472, `CL` 12.00.8168, `LINK` 6.00.8447) + RTM `VC98\LIB`, `/ML`; **5** module objects `0x0b/8447` matching ref x5; Rich **LIB-DIFF**: ref-only `0x0c1c7b` x2 (LNK 5.12), count diffs `0x10000` 50/49, `0xa1fe8` 78/74, no other differences |
| target flags | `["/Od", "/Og", "/Oi", "/Ot", "/Oy", "/Ob2", "/Gs", "/Gy", "/Ow"]` in `tools/recon/targets.json`; `/Gf` string pooling not used; `/Ob1` tested and rejected (accuracy 79.84) |
| structure audit | module range `0x10001000..0x10005070`: **0** unexplained spans; `structure_only_strong` empty; 2 outside-IDA weak starts `0x10006688`, `0x1000a4d7` (0 strong, CRT); 38 unexplained spans (1305 B: padding 1198/23, data 31/1, code 27/1, unclassified 49/13) all start at or above `0x10008b57` (CRT) |
| `blindspots` | 207 reference procedures, 58 annotated at start, 0 interior-only, 0 documented-unannotated, 149 blind (26342 B, all CRT/startup); `gap-unexplained: 2 (0 with non-padding bytes)`; Ghidra 184 procedures / 183 same-start / 24 IDA-only / 0 Ghidra-only; 920 structure starts, 204 IDA starts reached, 203 confirmed, 2 outside-IDA (0 strong) |
| marker audit | `ref_inventory --check-catalogue` reports `module bodies: 44, marked: 59`, no missing module body; `annotations_lint.py` clean; review list is 15 LIBRARY markers (including `__CRT_INIT@12`, `__DllMainCRTStartup@12`, `_DllMain@12`) |

## Inventory, catalogue and source

`ref_inventory.py`: **208** bodies, **44 module**, **163 library**, **1
unknown** (`0x100014e3`, Ghidra-only interior procedure inside
`0x100014D0` `FANTOMS::CalcWeight`, not a separate function). The 44 module
bodies include the three CRT functions classified as module by inventory
(`_srand`, `__fsopen`, `_fopen`); the 41 catalogued module functions are
implemented across five translation units matching the reference Rich
module-object count `0x0b/8447 x5`:

- Shared `IDF` reader definition lives in `COMMON_H/idf_reader.h` (shared
  with `MAP`); `b_idf.cpp` keeps the FANTOMS-specific implementation.
- `FANTOMS.h` - complete `FANTOMS`, `FantomsData` (contains `IDF m_idf` at
  offset 0, no `FantomsData` vtable), `IDF` and record layouts; the ship and
  calendar records are the shared `PLAYER` and `GAME_DATE` types.
- `a_fantoms.cpp` - `FANTOMS` methods (`Init`, `Realize`, `ProcessMessage`,
  `LoadShipNames`, `GetShipName`, `LoadGoods`, `CalcWeight`, inline
  `AddCargo`, destructor).
- `b_idf.cpp` - `IDF` implementation, dead month pointer table/strings,
  `FormatFantomsDate`, float constant definitions.
- `c_ship.cpp` - `GAME_DATE`/`PLAYER` ctor/dtor, `FantomsData` ctor/dtor and
  goods/special/name methods.
- `d_data.cpp` - `SetString`, `CheckShips`, `CheckCannons`, `CheckNations`,
  `CheckOfficers` and dead data helpers.
- `e_data2.cpp` - `g_zero`, `SetString`, `CheckItems`, `CheckSkills`,
  `CheckIslands`, `LoadAll`.

The reference vtable block order is `Entity` (0x1000c0c8) then `FANTOMS`
(0x1000c0ec), while ours emits those two tables in the opposite order;
contents of all five tables match 100% by name/slot mapping and the .data
module block is byte-identical. Module `.rdata` size `0xa30`
matches the reference exactly. Dead month, shell, crew and format strings
in `.data` are retained (the dead functions are removed by the linker, but
their literals remain in source order, preserving the byte-identical
module data block).

Folded/ICF catalogue names use our PDB survivors: `??_E...` for
`FANTOMS`/`GAME_DATE`/`PLAYER` deleting destructors and `??_G...`
for `Entity`/`IDF`; ref `0x10001000` uses `?CreateState@Entity@@UAEKKK@Z`;
`GetShipName` uses `?GetShipName@FANTOMS@@QAEKHPAD@Z` (dword return);
`__chkstk` is catalogued for `__alloca_probe`; all called CRT functions
are `LIBRARY` markers. `g_defaultFieldValue` at `0x1000d680`,
`__adjust_fdiv` at `0x1000e408`, `__pRawDllMain` at `0x1000f9b4` and the
four `.rdata` trait factors (`g_lightGoodsWeightFactor`, `g_maxTraitValue`,
`g_baseTraitValue`, `g_traitClassFactor`) are the seven `GLOBAL` markers;
`LIBRARY` markers for `__CRT_INIT@12`, `__DllMainCRTStartup@12`
(`0x10005422`) and `_DllMain@12` fix the CRT symbolisation on the original
side and exclude the startup row from `--nolib`.

## Second-pass changes (29cd888 -> this commit)

- **Loaders**: rewrote all seven with the shared `ABORDAGE_LOADER` /
  `TARGET` loader idiom: file-static `__fastcall SetString(dst, src)`,
  the inline `Field(index, name)` scratch helper, `while (1)` loops with
  local `i` counters for items/skills/islands, member counts for
  ships/cannons/nations/officers, field string scratch fallback, and
  direct `++ship->m_cannonDeckCount` in the small deck-cannon loop. All
  seven `Check*` rows moved from 39-75% to **100.00%**. `g_zero` is
  defined `char g_zero[] = "0"` and catalogued as a global at
  `0x1000d680` (matching our PDB symbol).
- **Style / dead code**: removed the unused `int v6 = 640 * nation;` and
  `(void)v6` from `GetShipName`, removed `(void)name`/`(void)delta`
  parameter suppressions, and verified no dummy locals, volatile, inline
  asm or raw pointer arithmetic remain. `IDF::Open` uses the standard
  `goto fail` cleanup shape (allowed C error-exit pattern), fixing its
  branch layout; row **94.44 -> 100.00%**.
- **LoadShipNames**: found the reference source shape with a local `char *`
  name pointer only for the post-`fgets` trim loop and direct expressions
  for `name[0]`, `fgets`, `used = 0` and the count increment; frame now
  matches `0x10c` and the loop/register allocation matches reference.
  **49.03 -> 100.00%**.
- **GetShipName**: restored the reference early-invalid/retry structure:
  `if (shipName)` guard, merged bounds/count guard using the original
  `nation >= 0 || nation < 5` condition (a logical guard in the shipped
  code), retry loop with 1024 cap, `strlen+1`/`strcpy` success copy and
  dword return. Removed dummy `v6`. **55.37 -> 85.87%**; remaining diff is
  only the `eax` vs `ecx` retry temporary and success-block address
  register order.
- **CalcWeight**: now exact 100% (early `if (!ship) return total;`, 128
  iteration while loop with int/float branches, explicit `(int)` cast).
- **ProcessMessage**: moved loop-index declaration out of the `for` init
  in `CalcWeight` and expanded natural intermediate locals in
  `ProcessMessage` (stats scales, per-branch money components, glass
  rolls/results) to restore the C1 inline budget. The 22 `AddCargo` sites
  now produce the reference **21 inlined `CalcWeight` copies + 23 calls**
  (44 call/loop occurrences) and ProcessMessage row rose **67.52 ->
  85.63%**. Function is `0x1a60` vs ref `0x1a70` (-0x10): the remaining
  6-instruction deficit is entirely in the event-message/pointer setup;
  our clean `&message->reserved` subobject view lets VC2 fold base
  offsets, while the reference materialises the `&reserved` pointer
  (`lea esi,[eax+0x10]`, `add esi,4` twice). No raw pointer arithmetic
  was introduced to force it, so this is recorded as a -0x10 residue.
  Tried: local `FantomShip *ship` (dropped inlining to 10 sites), moving
  `AddCargo` out-of-line (ICF/vtable symbol breakage), removing the
  `(int)` cast in CalcWeight (row fell to 80.56%), direct `tries++`
  without a local (GetShipName fell to 50%), and C1 IL-decreasing loop
  forms (`do/while` changed CalcWeight asm to 88.57%).
- **CreateEntity**: `memset(m_event.m_ships, 0xFF, sizeof(m_event.m_ships))`
  reproduces the reference `0x30`-dword `rep stosd` schedule exactly;
  **97.44 -> 100.00%**.
- **FantomTime ctor**: block-permutation search of constant assignment
  order (`BECD` best) improved to **81.48%**; remaining difference is
  `eax`/`ecx` constant-register choice and store scheduling, all values
  and memsets match.
- **AddGood/RemoveGood/AddSpecial**: added local `offset`/`index` loop
  counters (AddGood 75.00%) and kept early-return bounds/update logic;
  RemoveGood 94.34%, AddSpecial 93.48%; remaining diff is the
  `esi`/`edi` offset/index register swap.
- **CRT startup**: `__DllMainCRTStartup@12` **91.78 -> 98.63%** via
  catalogue LIBRARY/GLOBAL markers; one remaining operand differs because
  CRT data `__adjust_fdiv` sits at `0x1000e410` in our CRT layout vs
  `0x1000e40c` in reference (4-byte CRT data placement difference).

## Third-pass changes (dafff05 -> this commit)

- **AddGood / RemoveGood / AddSpecial**: rewrote all three with explicit
  `int i` / `int offset` counters (`while (offset < 0x1000)`) and the
  pointer expression `(char *)m_tableA/B + offset` written directly in both
  the null guard and `_strcmpi` argument (no `char * entry` local). VC6 CSEs
  the pointer into `eax`, emits `mov eax,[table]; add eax,esi; test eax,eax`
  and keeps `esi`=offset / `edi`=index; every instruction now matches the
  reference. **AddGood 75.00 -> 100.00%**, **RemoveGood 94.34 -> 100.00%**,
  **AddSpecial 93.48 -> 100.00%**.
- **FantomTime ctor**: restored the reference assignment order:
  `m_block04.m_04 = 60000`, `m_4C = 1.0f`, `m_block04` 60/24/31/12, then
  `m_block1C` in field order (0,1,0,1,1,0), then `m_block04.m_18 = -1`,
  `m_50 = -1`, `m_54 = 0`, `m_58 = 0`. That interleaving makes VC6 keep
  the 0/1/-1 constant groups in `eax`/`ecx` with the reference schedule;
  the function is now 40 instructions, **81.48 -> 100.00%**.
- **GetShipName**: found the reference success block is a single inlined
  `strcpy` with the function's success path falling through (one `scasb`,
  leaving `eax = strlen+1`), not a separate `strcpy` + `strlen` pair. The
  source now uses the reference `if (shipName)` / retry loop / success
  `strcpy` + `break` shape, 87 instructions (exact reference length),
  **85.87 -> 89.66%**. The C4715 fall-through warning is expected: the
  reference success path has no explicit return either and leaves the
  inline `strcpy` length in `eax`. Remaining 8-row differential is pure VC6
  register allocation (`cnt` temp `eax` vs `ecx`, success address/length
  temps `eax`/`edx` swapped) and the null-path epilogue branch target (-1
  byte from the `cmp` width trade); every call, branch, field and store
  matches.
- **ProcessMessage**: unchanged at **85.63%** (21 inline `CalcWeight` +
  23 calls). Tried coalescing `hpScale`/`crewScale` into one `scale` local:
  that does shrink the frame from `0x288` to the reference `0x284` and
  aligns the early stack slots, but VC6 then reallocates registers and
  reccmp falls to 77.26%; reverted. The row remains a pointer-setup/stack
  layout residue (frame `0x288` vs ref `0x284`, -0x10 instructions).
- **CRT startup annotation**: `__DllMainCRTStartup@12` **98.63 -> 100.00%**.
  The `cmp dword ptr [x], 0` operand at reference `0x1000e40c` is actually
  the dllcrt0 `.bss` static `___proc_attached`, not `__adjust_fdiv`. The
  real reference `__adjust_fdiv` is `0x1000e408` (proved by `__fpmath` at
  `0x10005085` writing there; `fpinit.obj` relocation `__adjust_fdiv`),
  while our CRT `.bss` layout places `__adjust_fdiv` at `0x1000e40c` and
  `___proc_attached` at `0x1000e410` (4-byte different CRT `.bss` order).
  Moving the `GLOBAL __adjust_fdiv` marker from `0x1000e40c` to its real
  reference address `0x1000e408` and leaving the unexposed static
  `___proc_attached` unannotated makes both sides render the operand as
  `<OFFSET1>`. `0x10005422` is explicitly marked
  `// LIBRARY: FANTOMS 0x10005422 SYMBOL` / `__DllMainCRTStartup@12`, so
  `--nolib` excludes it and `function_count` is 41. `datacmp` remains
  **7 variables / 0 issues**.
- Verification at that pass (before the `0x10005422` LIBRARY marker): reccmp **99.41 / 99.41**, 42/42; `datacmp`
  **7 variables / 0 issues**; `verexp` empty; all 5 vtables **100%**;
  `build_debug_vc6.py` `.text 0xaba0` on both sides; blindspots
  `gap-unexplained: 2 (0 with non-padding bytes)`, 0 strong structure-only
  starts; structure audit module range clean (0 unexplained spans inside
  game code).

## GetShipName REA identity and naming recheck (2026-12-22)

REA IDA `analyze_function` at `0x100012f0` (`ev_60b1837c3de6bc93d490d0377305fdb39d15af40c758e60f761c2603823be4a8`,
87 instructions / `0xef` bytes) confirms the reference body: the
`if (shipName)` null guard, the tautological
`!(nation >= 0 || nation < FANTOMS_NATION_LIMIT)` bounds test followed by the
`m_nameCounts[nation] <= 0` invalid path (`*shipName = 0`, return the result
pointer), `attempts = 1`, the `rand() % m_nameCounts[nation]` loop, the `used`
check, post-increment retry cap at 1024, the retry `strcpy` that returns 0,
and the success `used = 1; strcpy(...)` path whose stale EAX is the inlined
`strcpy` length. All calls, branches, field offsets, copy blocks and handlers
are present in our source.

Naming recheck: no reference string contains `GetShipName` or its parameter
names (the module literals only carry `FANTOMS.dll`, IDF paths and data
strings). The canonical name `GetShipName` and semantic parameters
`nation` (nation-table index) / `shipName` (output buffer) are semantic parameter
names.

The remaining 89.66% is a VC6 register-allocation / epilogue tie-break, not a
missing statement. `c2/regalloc/build_live_ranges.c` (`web->tie =
tuple_ordinal`), `insert_live_range_by_priority.c`,
`choose_register_for_live_range.c`, `score_live_ranges.c`,
`add_register_preference.c` and `force_best_preference.c` show the live-range
colour network: the reference colours the retry temporary `attempt` in
`ecx`, ours in `eax`; the following `cmp`/`jl` length trade then shifts the
retry block by one byte and the success copy temps (`edx`/`eax` vs
`eax`/`edx`). The reference null branch also targets the retry return
epilogue (`0x10001396`) while ours targets the function-end epilogue
(`0x100013d7`); `c2/lower/pass_merge_return_tails.c` and
`c2/flowgraph/duplicate_exit_block_into_predecessors.c` explain the shared
tail copies. Every instruction, field access, branch and both duplicated
inlined `strcpy` blocks match apart from those colour roles.

Source-shape experiments all reproduce the same IL/x86 colour result:
declaration order/scope/types (`int`/`long`/`unsigned`/`BOOL`, flat or 2D
`m_names`, pointer/reference aliases, locals for count/used/name/row), guard
and loop branch spellings, conditional/comma/assignment forms, casts,
initializers, dead/storage expressions, compiler flags (`/Og`, `/Od`, `/Os`,
`/Ot`, `/Ow`, `/Ob*`, `/Oa`, `/Oy`, `/G3`-`/G6`), function/TU order and the
RTM backend. A `void` return type makes VC6 tail-merge the two `strcpy`
blocks (the reference keeps both copies and leaves stale EAX), so the
declaration stays non-void `dword` with the reference's C4715 fall-through;
callers ignore the return value.

A follow-up identity/closure pass (2026-12-22) rechecked the same REA body and
the naming (no reference string carries the method or parameter names; the
canonical `GetShipName(int nation, char *shipName)` signature stays). Additional
source and compiler checks all kept either the same residue or a worse
allocation: mixed SP3/RTM front-end/back-end pairings, individual flag
toggles, early-return/`else`/`goto` return-block shapes, success-after-loop
and inverted-`if` loop shapes, `strcpy` return-value/intrinsic forms,
`strlen`/`memcpy` forms, row/array aliases and hoisted offsets, and direct
`attempts++` without a named old-value local (which spills `attempts`). No
clean source form reached the reference colouring; the row stays **89.66%**
with functional identity complete.

## GetShipName compiler-source recheck (2026-12-26)

Rechecked against REA IDA `0x100012f0` (`87` instructions / `0xef` bytes) and
`ref/rea/ida/FANTOMS/pseudocode/functions/100012F0.c`: the body is functionally
identical (null return, tautological bounds check plus count guard,
`*shipName = 0` invalid path, retry loop with `attempts = 1` / post-increment
1024 cap, retry `strcpy` returning 0, success `used = 1` + inlined `strcpy`
whose stale EAX is the inline length). No reference literal contains
`GetShipName` or its parameter names; canonical semantic naming is retained.

Compiler-source recheck: `c2/regalloc/build_live_ranges.c` assigns live-range
`web->tie = tuple_ordinal` walking each block backwards; `build_colour_queue.c`
inserts by priority/tie and `choose_register_for_live_range.c` picks the lowest
cost in `g_class_register_order` after neighbour/preference costs. The residue
is exactly those colour decisions: our retry temporary is `eax` vs reference
`ecx`, and in the success address/copy chain our `lea` temp is `eax` and the
inlined `strcpy` count temp `edx` vs reference `edx`/`eax`. Re-tried clean
forms: else-return puts the null branch on the retry epilogue (matching the
`je` target) but materialises the else value with `xor eax,eax` (row 89.14%,
worse); void tail-merges the two `strcpy` copies; flat/pointer/reference row
indexing, local `rand`/row/name/shipName aliases, inline accessors, const /
register qualifiers, declaration orders/scopes, guard and loop spellings,
casts, comparisons and no-op identities all normalise to the same IL and 87
instructions; `/Os` changes the frame/loop shape, `/G6` changes scheduling,
and the RTM toolchain gives the same colour choice. The clean baseline source
(outer `if (shipName)`, no else) remains the best form at **89.66%**; branch
target/register colouring is recorded as a VC6 tie-break residue, and the two
original defects (broken bounds guard and missing success return) are recorded
in `docs/original-engine-bugs.md`.

## ProcessMessage REA identity and source-shape pass (2026-12-22)

REA IDA `0x10001530` (`ref/rea/ida/FANTOMS/asm/10001530.asm` and
`pseudocode/functions/10001530.c`) was rechecked against our source: the
`0x0E` message type check, `GetTickCount`/`srand`, `LoadShipNames`,
`LoadGoods`, owner/payload-size checks, `memcpy` into `m_event`, the two
`group`/24-`slot` loops, `GetShipName`/`new FantomShip`/`SetName` setup,
record lookup and class fields, hp/crew rolls, `AddCargo`/`CalcWeight` 21
inline + 23 call occurrences, all cargo/money/glass/trait stores and the
final `sea_sector` message 2001 are present in order with the same field
offsets and literals. No reference string mentions `ProcessMessage` or its
parameter name; the canonical symbol `ProcessMessage(unsigned char *)`
(`PAE`) and semantic parameter `pData` are kept.

The reference prologue's `lea esi,[pData+0x10]` followed by `add esi,4`
twice and the two sequential loads is the compiler's post-increment word
cursor walk, not a folded struct offset: the source now uses a local typed
word cursor (`dword *cursor = &((MESSAGE_CURSOR *)pData)->payload.word.word0;
owner = (FANTOMS_SHIP_SOURCE *)*cursor++; eventSize = *cursor++; ...
memcpy(&m_event, cursor, eventSize);`). This reproduces the reference
prologue/field-access sequence exactly and is the same cursor idiom used by
the other message handlers. Other restored source shapes matching the
reference AST/IL are: a local `recordIndex` for the `m_data.m_ships[]`
base (`lea ebp,[this+index*0xE0]` with `+0x22344` field displacements),
one `scale` float reused for hp/crew with `if (event->m_eventType == 9)`
overrides (frame `0x284`), `rumBase = bombsBase` with the `!isLarge`
32/class overwrite, and direct money expressions with `classBonus = 7 -
shipClass` assigned in each branch. ProcessMessage moved **85.63 -> 86.92**;
module accuracy **99.41 -> 99.44**.

Remaining 86.92% residue: the PDB local layout still puts `isLarge` in
the `maxHp`/`maxCrew` high-density slot (`-0x284`) where the reference has
`isLarge` at `-0x27c` and `maxHp`/`maxCrew` at `-0x284`; the resulting
global register allocation changes `shipClass`/`isLarge` register choices
and the register/instruction order inside the large-branch inlined
`CalcWeight` copies (and money's `imul` vs `lea` decomposition). All
instructions/calls/branches/fields are present; function extent is
`0x1a66` vs reference `0x1a6b` (-5 bytes). This is a stack-slot
coloring/register-allocation tie-break, not missing logic.

## ProcessMessage source-shape pass (2026-12-26)

Rechecked the REA IDA body (`ref/rea/ida/FANTOMS/asm/10001530.asm`,
`ref/rea/ida/FANTOMS/pseudocode/functions/10001530.c`) and naming: no
reference literal carries `ProcessMessage` or `pData`; canonical
`ProcessMessage(LPBYTE pData)` stays. Three reference source shapes were
restored:

- Money branch polarity: both flag branches now test `if (!m_event.m_flag)`
  with the false-body first. This matches the reference `test; jne` layout and
  lets VC6 strength-reduce the `200`/`100`/`400`/`2000 * classBonus` and
  `500`/`300`/`200`/`2000 * shipClass` multiplications into the reference
  `lea`/`shl` chains instead of `imul`.
- The trait factor (`13 - owner->m_rankNum`, clamped to 1) is declared and
  recomputed inside the 9-iteration trait loop, as the reference does; the loop
  now matches instruction-for-instruction apart from register names.
- Crew setup loads `minCrew` before `maxCrew`; `minCrew` is stored before the
  scale-4 conditional and `maxCrew` after it, matching the reference store
  order.

ProcessMessage rose **86.92 -> 91.85%**; module accuracy/progress
**99.44 -> 99.56%**. Remaining row differences are 13 diff blocks: the
`isLarge`/`maxHp`/`hp`/`crew` stack-slot grouping (`isLarge` at `-0x284` vs
reference `-0x27c`, reference separates `maxHp`/`maxCrew` at `-0x284` from
`hp`/`crew` at `-0x26c`), the resulting `ebp` register choice (`shipClass` vs
`isLarge`), event-setup scheduling around `sprintf`/`fantomNumber`, seven
inlined `CalcWeight` copies whose register order (ecx/edx) differs with the
base cargo variable live across the call, and branch displacements from the
4-byte extent difference. All calls, branches, field offsets, strings and
stores remain present. Verification: `reccmp --nolib` **99.56 / 99.56,
42/42**; `datacmp` **7 variables / 0 issues**; `verexp` empty; vtable **5
tables / 100%**; `.text 0xabb0` on both accepted and analysis sides.

## Row table

| ref address | row name | score | note |
|---|---|---:|---|
| 0x10001000 | `Entity::CreateState` | 100 | |
| 0x10001010 | `Entity::Init` | 100 | |
| 0x10001020 | `Entity::LoadState` | 100 | |
| 0x10001030 | `Entity::ProcessMessage` | 100 | |
| 0x10001040 | `Entity::\`scalar deleting destructor'` | 100 | |
| 0x10001060 | `CreateEntity` | 100 | memset 0xFF for event ships restores ref scheduling |
| 0x100010f0 | `FANTOMS::Init` | 100 | |
| 0x10001120 | `FANTOMS::\`scalar deleting destructor'` | 100 | |
| 0x10001160 | `FANTOMS::Execute` | 100 | |
| 0x10001170 | `FANTOMS::LoadShipNames` | 100 | local trim pointer only; exact |
| 0x100012f0 | `FANTOMS::GetShipName` | 89.66 | single-scan fallthrough `strcpy`; register-allocation/epilogue tie-breaks |
| 0x100013e0 | `FANTOMS::LoadGoods` | 100 | |
| 0x100014d0 | `FANTOMS::CalcWeight` | 100 | |
| 0x10001530 | `FANTOMS::ProcessMessage` | 91.85 | cursor word-walk prologue matches ref; frame 0x284; money branches, trait loop and crew order aligned to ref; 21 inlined CalcWeight + 23 calls (ref 21/23); residual stack-slot grouping/register allocation (see section below) |
| 0x10002fa0 | `IDF::IDF` | 100 | |
| 0x10002ff0 | `IDF::\`scalar deleting destructor'` | 100 | |
| 0x10003070 | `IDF::~IDF` | 100 | |
| 0x100030e0 | `IDF::Open` | 100 | goto fail cleanup shape |
| 0x100031b0 | `IDF::Close` | 100 | |
| 0x10003210 | `IDF::LoadIndex` | 100 | |
| 0x100032e0 | `IDF::LoadRecord` | 100 | |
| 0x100034c0 | `IDF::FindField` | 100 | |
| 0x10003530 | `GAME_DATE::GAME_DATE` | 100 | |
| 0x100035c0 | `GAME_DATE::\`scalar deleting destructor'` | 100 | |
| 0x100035e0 | `PLAYER::PLAYER` | 100 | |
| 0x100036a0 | `PLAYER::\`scalar deleting destructor'` | 100 | |
| 0x100036d0 | `PLAYER::SetTables` | 100 | |
| 0x100036f0 | `PLAYER::SetName` | 100 | |
| 0x10003750 | `PLAYER::AddGood` | 100 | direct table+offset pointer shape; exact |
| 0x100037e0 | `PLAYER::RemoveGood` | 100 | direct table+offset pointer shape; exact |
| 0x10003870 | `PLAYER::AddSpecial` | 100 | direct table+offset pointer shape; exact |
| 0x100038f0 | `WORLD_DATA::WORLD_DATA` | 100 | |
| 0x10003930 | `WORLD_DATA::~WORLD_DATA` | 100 | |
| 0x10003940 | `WORLD_DATA::CheckShips` | 100 | |
| 0x100040a0 | `WORLD_DATA::CheckCannons` | 100 | |
| 0x10004400 | `WORLD_DATA::CheckNations` | 100 | |
| 0x10004580 | `WORLD_DATA::CheckOfficers` | 100 | |
| 0x10004900 | `WORLD_DATA::CheckItems` | 100 | |
| 0x10004a70 | `WORLD_DATA::CheckSkills` | 100 | |
| 0x10004cb0 | `WORLD_DATA::CheckIslands` | 100 | |
| 0x10004fe0 | `WORLD_DATA::LoadAll` | 100 | |
| 0x10005422 | `__DllMainCRTStartup@12` (LIBRARY, excluded from `--nolib`) | 100 | moved `__adjust_fdiv` GLOBAL to real ref `0x1000e408`; unannotated static `___proc_attached` renders `<OFFSET1>` both sides |

All non-exact rows keep the complete reference logic: every reference
handler, branch, string, field offset and called function is represented;
the deltas are VC6 inlining-budget decisions, scheduling/register
allocation and branch-layout tie-breaks. No missing module body or
statement is known.

## Shared 0xA60 PLAYER and GAME_DATE canonicalization (2026-12-28)

`FantomShip` and `FANTOMS_SHIP_SOURCE` were replaced by the canonical
`COMMON_H` `PLAYER` class, and `FantomTime` by the canonical `GAME_DATE`
calendar block inside `PLAYER`. The module still defines `GAME_DATE::GAME_DATE`
and `PLAYER::PLAYER` locally with the same constructor, destructor and vtable
rows as the former `FantomTime`/`FantomShip` classes; generated ships and
`CalcWeight`/`SetTable`/`AddGood`/`RemoveGood`/`AddSpecial` methods preserve
their module-local bodies and reference rows.

## Array-offset cleanup H3 (2026-12-30)

- `FANTOMS_MAP_EVENT::m_ships` (A36): typed `int m_ships[2][24]` (same 48-int layout);
  `ProcessMessage` uses `m_event.m_ships[group][slot]`.
- Build: FANTOMS analysis rebuilt; reccmp --nolib all rows unchanged vs baseline-batchH.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `FANTOMS.h`, `b_idf.cpp`, `d_data.cpp`, `e_data2.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## P5 named constants

- Touched files: `a_fantoms.cpp`.
- Replaced literal loop bounds and fixed-array capacities with `sizeof(array)/sizeof(array[0])` and named capacities where applicable; no layout or behavior change and all 105 reccmp rows remain at baseline.

## Style-rule audit (FANTOMS)

- Tree state: branch `main`, HEAD `fa18cd7f`; unstaged batch S-2 edits (SM-04).
- Scanner: `python tools\recon\style_rules_scan.py --module FANTOMS --include-exempt --json %TEMP%\opencode\style-audit-after-s2.json`
- Summary: before candidate=6 (r8 6) -> after candidate=0; fixed 6, retained 0. Final global scan candidate 468; FANTOMS candidate 0.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-7 | 0 | 0 | - | - |
| 8 magic/capacity | 6 | 6 | fixed 6 | removed unused `FANTOMS_SHIP_LIMIT 64`, `CANNON_LIMIT 32`, `ISLAND_LIMIT 48`, `OFFICER_LIMIT 16`, `ITEM_LIMIT 128`, `SKILL_LIMIT 32` (former `FANTOMS.h:20-26`); full source/notes/annotations/strings/bugs search found no consumer/ABI/string use; `FANTOMS_NATION_LIMIT`/`FANTOMS_GOODS_LIMIT` remain used |

- Retained exceptions: none.
- Original-engine bug references: none new; GOG patches: none.
- Cross-module checks: `FANTOMS.h` included only by FANTOMS sources; only FANTOMS rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0xabb0` bytes on both sides.
  - reccmp --nolib: 41/41 implemented, Accuracy/Progress 99.55% (CRT startup `0x10005422` is `LIBRARY` and excluded; pre-existing `FANTOMS::GetShipName` 89.66% and `FANTOMS::ProcessMessage` 91.85% residues/diffs unchanged).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 5/5 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: pre-existing two residues unchanged; no open questions.

## Original bug fixes (2027-01-02)

- #34: Fixed tautological nation guard to reject nation < 0 and >= `FANTOMS_NATION_LIMIT`; added defined success return.
- #367: `AddCargo` overload path now adds cargo back one unit at a time while capacity permits and stops at the first overweight unit, preserving maximum cargo that fits instead of dropping all cargo.
- #368: `ProcessMessage` rejects event payload size different from `sizeof(m_event)` before `memcpy`, preventing overflow of `m_event`/adjacent fields.
- #369: Bounded name copies in `GetShipName` and `ProcessMessage` to caller/name/model/ship-name capacities, preventing `m_shipName`/`m_model` and stack-buffer overflows.
- #370: Officer loaders check the record/name before zeroing and bound loops to `WORLD_OFFICER_CAPACITY`, so the terminating lookup no longer zeroes an extra record or `m_officerCount`/following fields.
- #371: Event processing checks nation range and ship record index against loaded ship table before accessing `m_names`/`m_ships`.
- #372: `ProcessMessage` resets `m_shipIndex` to 0 at the start of each valid event and bounds/increments it against `FANTOMS_ACTIVE_SHIP_CAPACITY`, now `FANTOMS_EVENT_GROUP_COUNT * FANTOMS_EVENT_SHIP_SLOT_COUNT` = 48 (full 2x24 event); `FANTOMS.h` is module-private with no external size dependence; covered by `fantoms_process_message_checks_ship_and_nation_bounds` (reset/overflow) and `fantoms_process_message_accepts_full_event_ship_count` (48 ships).
- #373: FANTOMS `IDF` closes/frees on `Open`/`LoadIndex` failures, avoids `CloseHandle(-1)`, bounds filename copy, rejects negative indices, updates `m_currentRecord` on cache hits, and frees partial allocations.
- #374: `LoadShipNames` loops while count < `FANTOMS_NAME_ROWS`, checks `fgets`, skips empty lines, and removed the unconditional decrement/off-by-one cap.
- `WORLD_DATA` loaders zero records, bound arrays, parse fractional `firerange` and full `map_cell`, clear nation filename; `LoadGoods` bounds records (#62/#65/#313/#345).
