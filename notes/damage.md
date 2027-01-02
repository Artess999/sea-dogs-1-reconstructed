# DAMAGE - rework record

Status: **CLOSED** (2027-01-01). First pass plus review rework complete:
**25/25** catalogued module bodies implemented and matched
(`Implemented == function_count`); `reccmp --nolib` reports Accuracy
**100.00%**, Progress **100.00%**, Implemented **100.00% (25 / 25)**;
`datacmp` **14 variables / 0 issues**; `verexp` empty; all **3 vtables
100%**; PE structural audit clean in the module code range. All twenty-five
function rows are exact. Original-engine bugs recorded: #139, #140, #466
(behavior preserved). `CreateEntity` matches exactly through the
positive-branch form `if (damage) { ... return damage; } return 0;`, which
makes VC6 place the `push edi` save before the `GAME_ENTITY` constructor call.
`SetStain` matches exactly through the merged `aSize` variable
(squared length then `sqrt`), the direct duplicate `.v` writes without a
temporary, the single pre-loop loop-index zero store, and the `/Od`
name-hash bucket slot layout for all 28 locals (`ty` at `-0x14` through
`damageModelPointer` at `-0xF8`, `queryBuf` at `-0xB0..-0x34`). `RestoreStain` matches exactly: the `/Od` name-hash frame slots,
merged reference slot reuse (`lenA` and the total/stain accumulator), `vv`
removal, and the `aSize * tx` common subexpression in the `t` formula reproduce
the reference `fst`/`fxch` sequence and all 263 instructions. `Realize` matches the
reference exactly
through `sqrtf` expression form, a single `vertexColor`/loop `i`, and
slot-aligned `viewInfo`/`vertexBase` names. `MoveByNormal` matches through the
inline `MakeEdge`/`MakeCross`/`Normalize`/`AddNormal` helper form.
`ProcessMessage` now matches exactly: the typed `DAMAGE_MESSAGE_CURSOR` union
emits the reference sequential `add esi,4`/cursor-spill pattern, and the
early-return type-14 tail (`if (!ownerEntity) return 0; ... if (!ownerEntity)
return 1; ... return 1;`) reproduces the reference separate zero-return and
one-return epilogues and name-hash `/Od` frame slots. `FreeStain` matches
exactly: it selects the maximum active group (`m_stains[best].m_group <
m_stains[k].m_group`), copies that group's three vertices into the freed
group's slot, and uses the early-return guard (`if (!(m_stains[i].m_state &
0x80000000)) return;`) plus `k = 0` before `best = i` so the reference
`je` target, `edx`/`esi` loop/index registers and `/Od` frame slots match.
`FindFreeStain` matches: the `/Od` frame is name-hash ordered, so
`freeSlot`/`longest`/`maxElapsed`/`j` buckets align the reference
`i`/`best` stack slots; `SetStain`/`RestoreStain` use matching `for` loops and
base-index vertex addressing, and `RestoreStain` closes exactly. No raw
pointer arithmetic, dummy variables,
volatility, inline assembly, cast chains or `COMMON_H` hacks were added.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented **100.00% (25 / 25)** |
| exact rows | **25 / 25** function rows at 1.0 + **3 / 3** vtables at 100.00% (28 / 28 JSON rows); no open rows |
| `reccmp-datacmp --all --verbose` | **14 variables, 0 issues**: 12 exception strings + `_TI1H` + `g_log` (`hole.tf` at `0x1000a030` is a `STRING` marker, not a variable) |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **3 tables, 100%**: `GAME_ENTITY` `0x100080b0`, `Entity` `0x100080dc`, `DAMAGE` `0x10008358` |
| `.text` | ref **`0x6f0a`**, accepted/analysis **`0x6f0a`** (exact; analysis parity `.text 0x6f0a bytes on both sides`) |
| `.rdata` | ref **`0x11bf`**, accepted **`0x11bf`** (analysis **`0x11df`**, +`0x20` debug-directory shift) |
| `.data` | ref **`0xda0`**, accepted/analysis **`0xda0`**; module `hole.tf` at `0x1000a030` matches bytes, module initialized string/constant block in `.rdata` matches ref bytes at the same addresses; `g_log` BSS is at `0x1000a810` vs ref `0x1000a820` (`0x10` CRT/BSS closure shift) and matches by name |
| `.reloc` | ref **`0x8bc`**, ours **`0x8b6`** |
| toolchain | VS6 **SP3** (`C2` 12.00.8447, module objects `0x0b/8447` x2) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich **`COMPILER-MATCH`** (all 7 entries identical, 0 ref-only/ours-only) |
| target row | `tools/recon/targets.json`: `libs` `[]`, cflags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`; `/GX-` default emits the reference SEH/catch funclets with the expected C4530 warning (same pattern as FORT) |
| analysis parity | `.text 0x6f0a bytes on both sides` (`python tools\reccmp\build_debug_vc6.py --target DAMAGE`) |
| structure audit | module range `0x10001000..0x10002ea0` (first module `FUNCTION` to first `LIBRARY`): **0** spans; all 33 audit spans are CRT/library above the module range (`padding=315B/23s`, `data=93B/3s`, `code=27B/1s`, `unclassified=26B/6s`); `structure_only_strong` empty, weak outside `0x10007738`; `blindspots`: `gap-unexplained: 1 (0 with non-padding bytes)`, 0 strong outside-IDA, Ghidra 178 procedures / 153 same-start / 33 IDA-only / 0 Ghidra-only |
| catalogue | `ref_inventory --check-catalogue`: **25 module bodies, marked, no missing body**; annotation has **25 FUNCTION**, **9 LIBRARY**, **14 GLOBAL**, **1 STRING**, **3 VTABLE** markers; `GLOBAL 0x100088a0 void * _TI1H` names the MSVC6 `__TI1H` ThrowInfo pushed by every `try/catch` handler; `annotations_lint.py` clean (exit 0) |

## Inventory and catalogue

`python tools\recon\ref_inventory.py --target DAMAGE`: **211** bodies, **25
module**, **150 library**, **36 unknown**; export `0x10001150` is
`?CreateEntity@@YAPAVEntity@@PAD@Z`.

All 25 inventory module bodies are catalogued `FUNCTION` with our PDB symbol
names. The 36 unknown entries are EH plumbing, not separate game bodies: 24
interior catch funclets (`52`/`25` bytes, Ghidra-only) of the twelve
try/catch methods, and 12 ten-byte `SEH_...` thunks at `0x10007e50..0x10007f00`
above the module code range. The catalogue also has 9 `LIBRARY` boundary/EH
markers (`??3`, `__fpmath`, `__cfltcvt_init`, `??2`, `_rand`,
`__CxxThrowException@8`, `__ftol`, `__CRT_INIT@12`,
`__DllMainCRTStartup@12` at ref `0x1000344f`, which IDA inventory names
`DllEntryPoint`).

Two virtual slots have different names in our reconstructed `entity.h`:
reference slot 3 is the body whose catch string is
`long DAMAGE::Execute(DWORD DeltaTime)` and reference slot 4 is the body whose
catch string is `long DAMAGE::Realize(DWORD DeltaTime, long vp_ind)`. They are
implemented as the overrides `DAMAGE::Execute` (slot 3) and
`DAMAGE::Realize` (slot 4); the catch string literals are byte-identical to
the reference.

| ref address | body | catalogue symbol | row |
|---|---|---:|---:|
| 0x10001000 | `GAME_ENTITY` ctor (zero matrix/104/value, `m_18=1`, `m_handle=-1`) | `??0GAME_ENTITY@@QAE@XZ` | 100 |
| 0x10001050 | folded Entity `ret 4` stub | `?f2@Entity@@UAEKK@Z` | 100 |
| 0x10001060 | folded Entity `xor eax,eax; ret 8` stub | `?CreateState@Entity@@UAEKKK@Z` | 100 |
| 0x10001070 | shared Entity/GAME_ENTITY scalar deleting destructor | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x10001090 | Entity `Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x100010a0 | folded Entity `ret 0Ch` stub | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x100010b0 | base `Init`: `m_flags=0x10; return 1` | `?Init@GAME_ENTITY@@UAEHPAX@Z` | 100 |
| 0x100010c0 | base `SetAllValues`: six dwords into `m_value` | `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z` | 100 |
| 0x10001110 | base `SetValue`: `m_value[index]=value` | `?SetValue@GAME_ENTITY@@UAEKKM@Z` | 100 |
| 0x10001130 | folded base `ProcessMessage`/`Realize` `ret 4` stub | `?ProcessMessage@GAME_ENTITY@@UAEJPAE@Z` | 100 |
| 0x10001140 | base `Realize`: `mov eax,1; ret 8` | `?Realize@GAME_ENTITY@@UAEJKJ@Z` | 100 |
| 0x10001150 | export `CreateEntity`: `srand(GetTickCount()); new DAMAGE` + field init | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x100011e0 | `DAMAGE::Init`: log, context 2/3 services, flags `0x51`, `hole.tf`, 16 sets, ramp | `?Init@DAMAGE@@UAEHPAX@Z` | 100 |
| 0x10001370 | `DAMAGE::ProcessMessage(unsigned char *)`: type 14 restore loop / type 25 stain | `?ProcessMessage@DAMAGE@@UAEJPAE@Z` | 100 |
| 0x10001570 | slot3 `Execute`: per-stain elapsed/FreeStain loop | `?Execute@DAMAGE@@UAEJK@Z` | 100 |
| 0x10001660 | slot4 `Realize`: service state, distance ramp, vertex colour/fade, submit | `?Realize@DAMAGE@@UAEJKJ@Z` | 100 |
| 0x10001b70 | `CodeDamageState` static `__fastcall` | `?CodeDamageState@DAMAGE@@SIKHMM@Z` | 100 |
| 0x10001cc0 | `DecodeDamageState` static `__fastcall` | `?DecodeDamageState@DAMAGE@@SI_NKAAHAAM1@Z` | 100 |
| 0x10001db0 | `SetStain`: segment search, query, CopyVertex x3, UV/random, state/owner | `?SetStain@DAMAGE@@QAEXJJJMMM@Z` | 100 |
| 0x10002400 | `FreeStain`: max-group compaction, state clear/counters | `?FreeStain@DAMAGE@@QAEXI@Z` | 100 |
| 0x100025b0 | `FindFreeStain`: free search / full oldest-stain reuse | `?FindFreeStain@DAMAGE@@QAEHXZ` | 100 |
| 0x10002710 | `RestoreStain`: Decode, segment search, CopyVertex x3, random, UV, state | `?RestoreStain@DAMAGE@@QAEXJK@Z` | 100 |
| 0x10002b00 | `MoveByNormal`: cross product, normalize *1e-4, add to 3 vertices | `?MoveByNormal@DAMAGE@@QAEXI@Z` | 100 |
| 0x10002dc0 | `CopyVertex`: copy position/uv/normals, init colour pair | `?CopyVertex@DAMAGE@@QAEXAAUTSET_VERTEX@@AAUVertex3DF@@@Z` | 100 |
| 0x10002f09 | CRT `_srand` (called from CreateEntity) | `_srand` | 100 |

## Source and data layout

Two translation units match the reference Rich `0x0b/8447` x2 module objects:
`a_base.cpp` (`GAME_ENTITY` ctor, `Init`, `Execute`, `Realize`,
`ProcessMessage`, `SetValue`, `SetAllValues`) and `b_damage.cpp` (module
strings/data, `CreateEntity`, all `DAMAGE` methods, `CodeDamageState`,
`DecodeDamageState`, the inline `ScaleColor` helper used by `Realize`).
`DAMAGE.h` is the local object/interface
header; no `COMMON_H` header was changed.

Key layouts:

- `GAME_ENTITY : Entity` (0x158 bytes): `+0x004 id, +0x00c flags, +0x010 handle,
  +0x018=1, +0x020 owner/command id, +0x050 PLAYER *m_owner, +0x084 matrix[16],
  +0x104[3], +0x134 synced state, +0x140 value[6]`.
- `DAMAGE : GAME_ENTITY` (0xB48 bytes): `+0x158 VAPI *m_api, +0x15c
  SERVICE *m_service, +0x160 SOUND_API *m_soundService` (context 2/3), `+0x164 target entity, +0x168 render info
  (type 2, vertex/set pointers, counts), +0x184 TSET_VERTEX[48] (0x28 stride),
  +0x904 DAMAGE_SET[16] (v0=3i, v1=3i+1, v2=3i+2, texture),
  +0xA04 ramp byte*, +0xA08 DAMAGE_STAIN[16] (0x14 stride: elapsed, duration,
  invDuration, state, group)`.
- `TSET_VERTEX` 0x28: x,y,z, nx,ny,nz, u,v, color, color2. `Vertex3DF` 0x28:
  x,y,z, u,v, unk_14/18, nx,ny,nz. `DAMAGE_SET` 0x10; `DAMAGE_STAIN` 0x14;
  owner `PLAYER_SHIP::m_hullDamage[16]` at +0x780; the `GAME_ENTITY` view uses
  `m_handle` (+0x10), `m_syncState` (+0x134), `m_pos.x` (+0x140) and `m_pos.z`
  (+0x148); `ENGINE_CAMERA_RECORD` +0x18/+0x20; `DAMAGE_QUERY` 0x7C
  with result at +0x64; `DAMAGE_GEOMETRY_VTABLE` query at +0x58 (`__stdcall`).
- Shared `VAPI` interface slots: +0x30 (`v12` log), +0xA0 (`v40`
  entity), +0xC8 (`v50` context id), +0xEC (`v59` service), +0x124 (`v73`),
  +0x12C (`v75`), +0x158 (`v86`).
- Shared `SERVICE` interface: +0x18 texture load, +0x1C model object, +0x34 submit
  render info, +0x54 segment lookup, +0x6C render state, +0x74 ramp owner,
  +0x8C matrix.
- `CVECTOR` (`COMMON_H/cvector.h`) is the shared 12-byte union of
  `{float x,y,z}` and `float v[3]` with constructors and inline operators,
  including the scalar `operator *=` used by `MoveByNormal`. The former local
  `DAMAGE_VEC3` helper and `MakeVec3` wrapper are removed.
- `DAMAGE_MESSAGE_CURSOR` replaces the old untyped payload/message structs:
  a union of `dword *words`, `float *floats` and `byte *bytes` over the
  type-25 payload starting at `message->reserved` (+0x10).

Module data:

- Twelve exception strings in `.rdata` at `0x10008100..0x10008358` (reference
  order) are global `const char[]` objects in `b_damage.cpp` and annotated
  `GLOBAL`; they match `datacmp` and the accepted `.rdata` bytes are identical
  to the reference at the same addresses.
- `hole.tf` at `0x1000a030` is a string literal catalogued as a `STRING` marker and matches the reference bytes.
- `g_log` (BSS pointer) matches by name; its address differs by `0x10` due to
  CRT/BSS closure placement.
- The 15 floats at `0x10008384..0x100083bc` are **compiler literal-pool
  constants** from the source literals (`0.001f`, `0.0f`, ...), not named
  source globals: IDA/globals does not list them as module symbols and the
  reference code loads them as `flt_...`. They are emitted by our compiler at
  the same relative `.rdata` addresses and their bytes are identical; they are
  deliberately not `GLOBAL`-annotated because inventing named globals in
  source changes VC6's x87 operand order (global const loads before the other
  operand) and would lower function matching while duplicating the constant
  pool. `datacmp` therefore verifies the 15 real named module variables
  (including `_TI1H`).
- Vtables: `GAME_ENTITY` and `Entity` are emitted by `a_base.cpp`, `DAMAGE` by
  `b_damage.cpp`; accepted `.rdata` has the same 3-table layout (`0x100080b0`,
  `0x100080dc`, `0x10008358`) and all vtable rows are 100%.

## Residues (codegen/stack-allocation/source-form, all statements present)

1. **`CreateEntity` 100.00 (resolved, was 97.22).** No residue: structuring
   the null check as `if (damage) { ... return damage; } return 0;` makes VC6
   place the `push edi` callee-save before the `GAME_ENTITY` constructor call,
   matching the reference; allocation, ctor call, field initialization
   (`m_164`, stains, value, render info) and return paths are otherwise
   unchanged.
2. **`DAMAGE::ProcessMessage` 100.00 (resolved, was 79.73).** No residue: the
   typed `DAMAGE_MESSAGE_CURSOR` union emits the reference sequential
   `add esi,4`/cursor-spill pattern, and the early-return type-14 tail
   reproduces the reference's separate zero-return and one-return epilogues,
   frame `0x44` slots and loop-index slot exactly.
3. **`DAMAGE::SetStain` 100.00 (resolved, was 63.12).** Matches the
   reference instruction-for-instruction after: reusing `aSize` for the
   squared edge-A length then `sqrt` (removing the separate `lenA`), writing
   both `v` values directly from the identical expression (removing `vv`),
   using `for (; segIdx < sobj; ++segIdx)` with only the pre-loop zero store,
   and choosing semantic local names whose CV6 `/Od` name-hash buckets
   (`ident_key & 0xf`) place all 28 locals in the reference frame slots
   (`ty -0x14` through `damageModelPointer -0xF8`, `queryBuf -0xB0..-0x34`; declaring
   them bottom-to-top resolves same-bucket order). All calls, segment checks,
   query, three `CopyVertex` calls, random duration/inverse,
   matrix/Gram-Schmidt/UV math, `MoveByNormal`, state/owner save and counters
   match; no residue remains.
4. **`DAMAGE::FreeStain` 100.00 (resolved, was 74.59).** Functional identity
   fix plus exact codegen: the active-slot scan selects the maximum group
   (`m_stains[best].m_group < m_stains[k].m_group`), and the three 40-byte
   vertex copies move the maximum group's vertices into the freed group's slot
   (`m_vertices[3 * m_stains[i].m_group] = m_vertices[3 * m_stains[best].m_group]`
   for the three vertices) before reassigning `m_stains[best].m_group =
   m_stains[i].m_group`. An early-return guard (`if (!(m_stains[i].m_state &
   0x80000000)) return;`) reproduces the reference `je` to the epilogue, and
   declaring/initializing `k = 0` before `best = i` aligns the `edx`/`esi`
   loop/index registers and `/Od` stack slots. The 342-byte body matches the
   reference instruction-for-instruction (only the EH handler pointer literal
   differs); no residue remains.
5. **`DAMAGE::RestoreStain` 100.00 (resolved, was 66.54).** Declared the 23
   try-scope locals in the `/Od` name-hash bucket order with semantic names
   (`ty`, `bxDelta`, `pVerts`, `byDelta`, `bzDelta`, `targetPos`, `bProj`,
   `lenBsq`, `aSize`, `hgt`, `firstVertex`, `indexValues`, `accum`, `i`,
   `projAResult`, `seg`, `tParam`, `invA`, `axDelta`, `ayDelta`, `azDelta`,
   `tx`, `localIndex`), matching every reference frame slot. Reused one
   variable for the squared/length A value and one accumulator for the vertex
   total and free-stain index (reference slot `-0x44` and `-0x34` are each
   shared), removed the named `vv` local (the repeated `0.5f - tParam * 30.0f`
   store leaves `fst`/`fstp`), removed the duplicate `i = 0` initialization,
   and kept `projAResult = aSize * tx` while using `aSize * tx` in the `t`
   formula. That common-subexpression form makes fold_x87 keep the projection
   in ST0 (`fst [projAResult]`, `fxch st(1)`, `fsub st(1)`) and matches all
   263 instructions and every stack slot exactly.
6. **`DAMAGE::MoveByNormal` 100.00 (resolved, was 33.33).** Reworked to the
   clean inline helper form: `MakeEdge` returns a `CVECTOR` difference for
   two vertices, `MakeCross` fills a local `CVECTOR crossProduct` component-by-
   component (which gives the reference's left-to-right cross evaluation and
   register copy chain), `Normalize` scales by `1.0f / magnitude` via a local `inv`,
   and `AddNormal` adds the resulting vector to a `TSET_VERTEX`. This matches
   the reference's value-copy chains, stack/register coloring, FPU operand
   scheduling and all 168 instructions / 41 stack slots slot-for-slot; no
   residue remains.
7. **`GAME_ENTITY`/Entity stubs, `Init`, slot3 `Execute`, slot4 `Realize`, `CodeDamageState`,
   `DecodeDamageState`, `CopyVertex`, `_srand` and vtables**: all exact
   (100.00%). `CreateEntity` is exact as well after the positive-branch fix.

### Diagnostics outside acceptance

- `.text` is `0x6f0a`, exactly matching ref (`0x6f0a`); `ProcessMessage`,
  `FreeStain` and `RestoreStain` match the reference sizes at the same
  addresses (`0x10001370..0x10001570`, `0x10002400..0x10002556`,
  `0x10002710..0x10002b00`).
- `.rdata` accepted size equals ref (`0x11bf`) and module strings/constants/
  vtable layout matches at the same addresses; only code-pointer values in the
  vtables differ because our functions are at slightly different addresses.
- `.data` virtual size equals ref (`0xda0`); module `hole.tf` bytes match,
  `g_log` address is `0x10` below ref due to CRT/BSS closure.
- `.reloc` `0x8b6` vs `0x8bc`.
- Rich table is `COMPILER-MATCH` (7/7 entries identical).

## Audit

`blindspots --module DAMAGE`: 186 reference procedures, 34 annotated at start,
0 interior-only, 0 documented-unannotated, 152 blind (all CRT/library at/after
`0x10002ea0`), `gap-unexplained: 1` (**0 with non-padding bytes**),
outside-IDA 1 (**0 strong**), Ghidra 178 procedures / 153 same-start / 33
IDA-only / 0 Ghidra-only. `structure_audit --module DAMAGE`: module range
`0x10001000..0x10002ea0` contains **0** spans; `structure_only_strong` empty;
one weak structure-only start at `0x10007738` (CRT, outside module range). All
structural spans are padding/data/unclassified/code in CRT/library code or EH
metadata above the module range (`padding=315B/23s`, `data=93B/3s`,
`code=27B/1s`, `unclassified=26B/6s`). `annotations_lint.py` clean (exit 0);
`ref_inventory --check-catalogue` reports the 25 module bodies all marked and
no missing body; review list is exactly the 9 library markers above.

## Review questions for the lead

- `ProcessMessage` is exact (100.00) with typed cursor, sequential
  increment/spill and the early-return type-14 tail; `SetStain` is exact
  (100.00) after the `aSize` merge and name-hash slot pass; `RestoreStain`
  is exact (100.00) after the name-hash slot pass and CSE-form fix;
  `MoveByNormal` is exact (100.00) through the inline
  edge/cross/normalize/update helpers. `CreateEntity` is exact (100.00)
  through the positive-branch null check; no row is below reccmp closure.
- The 15 float constants in `.rdata` are emitted as literal-pool constants
  and left unannotated as `GLOBAL` to keep the codegen matching; `datacmp`
  therefore reports 14 named variables, all 0 issues, while accepted `.rdata`
  bytes for those constants match the reference exactly. Flag if the lead
  prefers them annotated as named globals instead (that would change the
  table count to 29 but lower codegen matching due VC6 x87 operand ordering).
- `g_log` is at `0x1000a810` vs reference `0x1000a820` (`0x10` CRT/BSS
  placement); it matches by name/bytes. `plan.md` and `docs/INDEX.md` carry
  the updated current numbers.

- The normal-computation helpers and locals use the original common `CVECTOR`
  (`COMMON_H/cvector.h`); `MakeEdge`/`MakeCross` return and store `CVECTOR`,
  `MakeVec3` returns `CVECTOR`, and `MoveByNormal` scales in place with the
  shared scalar `operator*=`.

## Parser boundary audit (2026-12-26)

The independent boundary audit (`docs/parser-boundary-audit-2026-12-26.md`; full per-project report `reports/reccmp/parser-boundary-audit-2026-12-26.md`) confirms **12** repaired function boundary/instruction-set row(s) in this target; all now match the independent oracle (`ok`, or adjudicated `eh_outside_limit` warning only).

- EH funclets: 12

Changed rows: `0x100011e0` DAMAGE::Init, `0x10001370` DAMAGE::ProcessMessage, `0x10001570` DAMAGE::Execute, `0x10001660` DAMAGE::Realize, `0x10001b70` DAMAGE::CodeDamageState, `0x10001cc0` DAMAGE::DecodeDamageState, `0x10001db0` DAMAGE::SetStain, `0x10002400` DAMAGE::FreeStain (+4 more; see report).

Canonical `--nolib` and `_full` reports were regenerated after the parser boundary fix.

## Current string-global state

- The 12 function-name strings at `0x10008100..0x1000831c` are restored as
  `const char[]` `GLOBAL` arrays (reference `.rdata` placement). `datacmp` 14
  variables / 0 issues (12 exception strings + `_TI1H` + `g_log`); rows and
  `.text 0x6f0a` parity unchanged.

## Batch G message cursor / codegen cleanup (2026-12-30)

Reccmp --nolib: DAMAGE: acc 100.00->99.57 (d=-0.43) rows=28->28 fc=25->25 changed=1
Changed rows (compiler scheduling / register / stack-frame tie-breaks from the typed cursor or field API; bodies verified functionally identical):
- 0x10001370 match DAMAGE::ProcessMessage:1.0000->DAMAGE::ProcessMessage:0.8914

## Batch G regression closure (2026-12-30)

Reccmp --nolib: Accuracy **100.00%**, Progress **100.00%**, Implemented **25/25**; rows vs `baseline-batchG`: no score regression.
- `DAMAGE::ProcessMessage` restored by reference-returning `PeekWord` and the typed cursor pointer forms; the 4-byte temporary EH spill disappears. Row matches baseline.

## P5 named constants

- Touched files: `b_damage.cpp`.
- Replaced literal loop bounds and fixed-array capacities with `sizeof(array)/sizeof(array[0])` and named capacities where applicable; no layout or behavior change and all 105 reccmp rows remain at baseline.

## Style-rule audit (DAMAGE)

- Tree state: branch `main`, HEAD `c70accee`; style-audit edits unstaged, index untouched.
- Scanner before (`%TEMP%\opencode\style-audit-before-m4.json`): candidate=19, likely_exempt=29, approved_exception=0 (r6 19).
- Scanner after (`%TEMP%\opencode\style-audit-after-m4.json`): candidate=2, likely_exempt=29, approved_exception=0 (r6 2, documented exception).
- Triaged: 17 fixed (r6 17), 2 retained exception findings.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1 raw pointer | 0 | 0 | - | - |
| 2 dummy/volatile | 0 | 0 | - | - |
| 3 cast chains | 0 | 0 | - | - |
| 4 asm/intrinsics | 0 | 0 | - | - |
| 5 goto | 0 | 0 | - | - |
| 6 names | 19 | 19 | fixed 17: 12 `catch (int e)` -> `catch (int errorValue)` with `AppendTrace((void *)errorValue)` (`b_damage.cpp:86,167,195,276,308,333,490,532,577,690,746,774` and next lines); RGB locals `r`/`g`/`b` -> `redColorPart`/`greenChannel`/`blueScaledValue` (`b_damage.cpp:30-33`); `Normalize` parameter `v` -> `vec` (`:717-723`); `AddNormal` parameter `v` -> `vertex` (`:726-730`); exception 2: `TSET_VERTEX::u/v` | `errorValue` bucket 5 = `e` bucket 5 preserves `/Od` slots; RGB names keep buckets 2/7/2 (`red`/`green`/`blue` trial shifted slots and dropped `DAMAGE::Realize` 100.00% -> 96.57%); same class as `SHIP_DEF_VALUE`/`TSET_VERTEX` UV §8.1/§8.7/§8.12; all rows stay 100.00% |
| 7 byte-walking | 0 | 0 | - | - |
| 8 magic/capacity | 0 | 0 | - | - |

- Retained exception (documented in `docs/style-rules-audit.md` §8.22):
  - `DAMAGE.h:32-33` `TSET_VERTEX::u/v` conventional texture-coordinate fields (same class as §8.1/§8.7/§8.12).
- New constants: none.
- Renames: `r`/`g`/`b` -> `redColorPart`/`greenChannel`/`blueScaledValue`; `Normalize` parameter `v` -> `vec`; `AddNormal` parameter `v` -> `vertex`; 12 `catch (int e)` -> `catch (int errorValue)`.
- Original-engine bug references: existing #139/#140 and review entry #466 preserved; no new original-engine bug identified by this style-only batch. GOG patches: none.
- Cross-module checks: no DAMAGE header is included by an external module; only DAMAGE rebuilt.
- Mandatory checks:
  - `build.ps1 -Target DAMAGE`: accepted+analysis OK (`pwsh 7`).
  - `build_debug_vc6.py --target DAMAGE --skip-build`: `.text 0x6f0a` on both sides.
  - reccmp --nolib: 25/25 implemented, Accuracy/Progress 100.00%, all report rows equal baseline (0 row/matching/diff/recomp differences).
  - datacmp: 14 variables, 0 issues; verexp: empty; reccmp-vtable: 3/3 100%; annotations lint: clean; git diff --check: clean; pytest: 177 passed; EOL: C/C++ CRLF, docs/notes LF.
- Open questions/residues: none new; module remains closed at 100.00%.

## Original bug fixes (2027-01-02)

- #139: Guard RestoreStain `tParam` division when `ty`, `bProj` or denominator is degenerate, and clamp negative sqrt radicands; no NaN/inf stain coordinates.
- #140: Check `GetLayerData()` in Init and `GetCamera(...)` in Realize for null before dereferencing.
- #466: Guard Normalize against zero magnitude so degenerate damage triangles keep finite vertices/normals.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
