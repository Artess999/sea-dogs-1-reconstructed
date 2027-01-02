# EXPLOSION_X - first round record

Status: **DONE** (2026-12-22): `reccmp --nolib` Accuracy **100.00%**,
Progress **100.00%**, Implemented **46 / 46**. All 46 module bodies are exact;
`datacmp` **4 variables / 0 issues**; `verexp` empty; all
seven vtables 100%; Rich set identical (`COMPILER-MATCH`, 7 module objects);
PE structural audit clean in the module range.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented **46 / 46** (all rows exact/effective 100) |
| `datacmp --all --verbose` | **4 variables, 0 issues**: `g_fireTexture`, `s_particleTextureNames`, `g_manager`, `g_registry` — all MATCH; `particle0.cff..particle4.cff` are direct literals with `STRING` markers |
| `verexp` | empty (exit 0) |
| `vtable` | **7 tables, 100%** (`0x10007098`, `0x100070c4`, `0x100070e8`, `0x100070ec`, `0x1000711c`, `0x10007158`, `0x10007160`) |
| `.text` | ref **0x5682**, accepted/analysis **0x5682** (equal) |
| `.rdata` | ref **0x904**, accepted **0x904**, analysis **0x924** (debug-directory shift) |
| `.data` | ref/accepted/analysis **0xe18**; the 4 `GLOBAL` markers are `g_fireTexture`, `s_particleTextureNames`, `g_manager`, `g_registry`; `g_particle0..g_particle4` are direct literal `STRING` markers; `datacmp` 4/4 MATCH |
| `.reloc` | ref **0x650**, accepted/analysis **0x644** |
| toolchain | VS6 **SP3** (`0x0b/8447` module objects, **7** TUs) + RTM `VC98\LIB`, `/ML`, `/GX-`; `CL.EXE` 12.00.8168, `C1`/`C1XX` 12.00.8472, `C2` 12.00.8447, `LINK` 6.00.8447; target flags **`/Ob2`** added to the default `/O2`, plus per-file **`/Ow`** for `b_group.cpp`; Rich `COMPILER-MATCH` (all 7 entries and counts identical: 39 / 1 / 43 / 3 / 7 / 10 / 3) |
| analysis parity | `.text 0x5682 bytes on both sides` (`build_debug_vc6.py --skip-build`) |
| structure audit | module range `0x10001000..0x100020ff`: **0** unexplained spans, no `code`/`unclassified` span, no strong structure-only start; all 33 audit spans are CRT/library at or above `0x100037fc`; `blindspots`: `gap-unexplained: 0 (0 with non-padding bytes)`, outside-IDA 1 **weak** (`0x10005f18`), 0 strong |

The `/Ob2` flag is reference-required: without it the default build emits
four call/jump wrappers per global initializer and non-inlined scalar deleting
destructors, and `.text` is `0x5612`; with `/Ob2` the four static initializer
bodies, the two plain/duplicate deleting destructors, and `.text` (`0x5682`)
match the reference. It is recorded in
`tools/recon/targets.json` for EXPLOSION_X only.

`b_group.cpp` carries a per-file **`/Ow`** in `file_cflags`. The reference
`EXPLOSION_X_GROUP::Activate` schedules the `m_active = 1` store between the
virtual-call receiver load (`mov eax,[edi]; mov ecx,edi`) and
`call [eax+0xa8]`; without `/Ow` the compiler's alias edges keep the store
before the receiver load, and with `/Ow` the body matches 37/37 instructions
(all three group methods stay exact). The flag is file-local: compiling
`d_item.cpp` with `/Ow` changes `EXPLOSION_X_ITEM::Init` loop/register
generation away from the reference, so the other TUs keep the default
aliasing model.

## Inventory and catalogue

`python tools/recon/ref_inventory.py --target EXPLOSION_X`: **153** bodies,
**13 module**, **116 library**, **24 unknown**; export `0x10001260` is
`?CreateEntity@@YAPAVEntity@@PAD@Z` (takes the ignored `char *`). The module
prefix is `0x10001000..0x100020ff`; the first CRT body is `0x10002100` (`??3`).

All 24 `unknown` rows are real game code, not CRT: the group class methods,
the derived class, sprite/effect class, manager, registry and 0x6C spark
particle, plus the two static-initializer helpers. IDA additionally merged
`0x100012c0..0x10001d1f` into one 2655-byte `unknown_libname_1`; Ghidra split
most of that range into separate functions. The catalogue marks **46**
`FUNCTION` entries (13 inventory-module + 24 unknown rows, with the interior
0x100012d0/0x100012f0/0x100013e0/0x100014e0/0x10001560/0x100016a0/0x10001720/
0x100019c0.. etc. split out), 10 `LIBRARY` markers, **4 `GLOBAL`**, **8
`STRING`** and 7 `VTABLE` markers. `ref_inventory --check-catalogue` reports no missing module body; its
review list is exactly the 24 unknown rows now marked `FUNCTION` plus the 10
CRT `LIBRARY` markers.

| ref address | body | catalogue symbol / row name | row |
|---|---|---:|
| 0x10001000 | `GAME_ENTITY` ctor | `??0GAME_ENTITY@@QAE@XZ` (`GAME_ENTITY::GAME_ENTITY`) | 100 |
| 0x10001050 | folded `xor eax,eax; ret 8` | `?CreateState@Entity@@UAEKKK@Z` (`Entity::Realize`) | 100 |
| 0x10001060 | shared Entity/GAME_ENTITY scalar deleting dtor | `??_EGAME_ENTITY@@UAEPAXI@Z` (`Entity::\`scalar deleting destructor'`) | 100 |
| 0x10001080 | Entity `Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEHPAX@Z` (`Entity::Init`) | 100 |
| 0x10001090 | folded `xor eax,eax; ret 4` | `?Execute@Entity@@UAEJK@Z` (`Entity::ProcessMessage(unsigned long)`) | 100 |
| 0x100010a0 | folded `xor eax,eax; ret 0Ch` | `?ProcessMessage@Entity@@UAEJKKK@Z` (`Entity::ProcessMessage(unsigned long, unsigned long, unsigned long)`) | 100 |
| 0x100010b0 | base `Init`: `m_flags = 0x10` | `?Init@GAME_ENTITY@@UAEHPAX@Z` (`GAME_ENTITY::Init`) | 100 |
| 0x100010c0 | base folded `ret 4` return 0 | `?Execute@GAME_ENTITY@@UAEJK@Z` (`GAME_ENTITY::ProcessMessage`) | 100 |
| 0x100010d0 | base `SetAllValues` (6 stores at +0x140) | `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z` (`GAME_ENTITY::SetAllValues`) | 100 |
| 0x10001120 | base `SetValue` | `?SetValue@GAME_ENTITY@@UAEKKM@Z` (`GAME_ENTITY::SetValue`) | 100 |
| 0x10001140 | base `Realize` (`mov eax,1; ret 8`) | `?Realize@GAME_ENTITY@@UAEJKJ@Z` (`GAME_ENTITY::Realize`) | 100 |
| 0x10001150 | `EXPLOSION_X_GROUP` ctor (vptr + active=0) | `??0EXPLOSION_X_GROUP@@QAE@XZ` | 100 |
| 0x10001160 | group scalar deleting dtor | `??_EEXPLOSION_X_GROUP@@UAEPAXI@Z` | 100 |
| 0x10001180 | group `Activate` (64 sparks, `"fountain"`, random registry texture) | `?Activate@EXPLOSION_X_GROUP@@QAEXPAVVAPI@@PAVEXPLOSION_X_REGISTRY@@PAUCVECTOR@@@Z` | 100 |
| 0x100011e0 | group `Update(dt)` over 64 sparks | `?Update@EXPLOSION_X_GROUP@@QAEXM@Z` | 100 |
| 0x10001230 | group `Draw()` over 64 sparks | `?Draw@EXPLOSION_X_GROUP@@QAEXXZ` | 100 |
| 0x10001260 | `CreateEntity` - `new 0x168`, base ctor, derived vptr, zero array/count | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x100012a0 | `g_registry` static init (`REGISTRY::REGISTRY` + `atexit`) | `$CRT_CPP_Initializer(1)` (`$E9`) | 100 |
| 0x100012c0 | `g_registry` atexit thunk (`jmp ??1REGISTRY`) | `$CRT_CPP_Initializer(2)` (`$E7`) | 100 |
| 0x100012d0 | `g_manager` static init (`MANAGER::MANAGER` + `atexit`) | `$CRT_CPP_Initializer(3)` (`$E4`) | 100 |
| 0x100012f0 | `g_manager` atexit thunk (`jmp ??1MANAGER`) | `$CRT_CPP_Initializer(4)` (`$E2`) | 100 |
| 0x10001300 | `EXPLOSION_X` scalar deleting dtor (deletes groups + array) | `??_EEXPLOSION_X@@UAEPAXI@Z` | 100 |
| 0x10001370 | `EXPLOSION_X::Init` (api, service context 2, registry, flags `0x11`) | `?Init@EXPLOSION_X@@UAEHPAX@Z` | 100 |
| 0x100013e0 | `EXPLOSION_X::ProcessMessage` (msg 0x0E / reserved 0x0C -> find/add group, Activate) | `?ProcessMessage@EXPLOSION_X@@UAEJPAE@Z` | 100 |
| 0x100014e0 | `EXPLOSION_X::Execute(delta)` (group updates + `g_manager.Update(delta*0.001)`) | `?Execute@EXPLOSION_X@@UAEJK@Z` | 100 |
| 0x10001560 | `EXPLOSION_X::Realize` (group draws + `g_manager.Render(service)`) | `?Realize@EXPLOSION_X@@UAEJKJ@Z` | 100 |
| 0x100015b0 | `EXPLOSION_X_ITEM` ctor (owner + parent=0) | `??0EXPLOSION_X_ITEM@@QAE@PAVEXPLOSION_X_MANAGER@@@Z` | 100 |
| 0x100015d0 | item scalar deleting dtor (owner->Remove(this), delete) | `??_EEXPLOSION_X_ITEM@@UAEPAXI@Z` | 100 |
| 0x10001600 | item `Init` (api/service, 64 records, 5.0s timer, `"fire.tf"`, parent) | `?Init@EXPLOSION_X_ITEM@@UAEKPAX0@Z` | 100 |
| 0x100016a0 | item `Draw` (64 records, ratio*12 frames, service v11) | `?Draw@EXPLOSION_X_ITEM@@UAEKXZ` | 100 |
| 0x10001720 | item `Realize(dt)` (spawn count/accum, 64 sprite spawn, integration, alive check, delete this) | `?Realize@EXPLOSION_X_ITEM@@UAEKM@Z` | 100 |
| 0x100019c0 | `EXPLOSION_X_MANAGER` ctor (16 slots, identity matrix) | `??0EXPLOSION_X_MANAGER@@QAE@XZ` | 100 |
| 0x10001a20 | manager scalar deleting dtor | `??_EEXPLOSION_X_MANAGER@@UAEPAXI@Z` | 100 |
| 0x10001a70 | manager plain dtor (called by CRTs atexit) | `??1EXPLOSION_X_MANAGER@@UAE@XZ` | 100 |
| 0x10001ab0 | manager `Add` (find free slot/realloc/grow, new item, Init(api,parent)) | `?Add@EXPLOSION_X_MANAGER@@QAEXPAVVAPI@@PAX@Z` | 100 |
| 0x10001b40 | manager virtual `Remove` (null matching slot) | `?Remove@EXPLOSION_X_MANAGER@@UAEXPAVEXPLOSION_X_ITEM@@@Z` | 100 |
| 0x10001b80 | manager `Update(dt)` (each item Realize) | `?Update@EXPLOSION_X_MANAGER@@QAEXM@Z` | 100 |
| 0x10001bb0 | manager `Render(service)` (v35 matrix, states, each item Draw, restore) | `?Render@EXPLOSION_X_MANAGER@@QAEXPAVSERVICE@@@Z` | 100 |
| 0x10001c30 | manager `RemoveByParent(parent)` (matching item delete) | `?RemoveByParent@EXPLOSION_X_MANAGER@@QAEXPAX@Z` | 100 |
| 0x10001c70 | `EXPLOSION_X_REGISTRY` ctor (5 handles -1, api=0) | `??0EXPLOSION_X_REGISTRY@@QAE@XZ` | 100 |
| 0x10001ca0 | registry scalar deleting dtor (release handles via v08) | `??_GEXPLOSION_X_REGISTRY@@UAEPAXI@Z` | 100 |
| 0x10001cf0 | registry plain dtor (atexit target) | `??1EXPLOSION_X_REGISTRY@@UAE@XZ` | 100 |
| 0x10001d20 | registry `EnsureTextures(api)` (five `particleN.cff` via v06, release rollback) | `?EnsureTextures@EXPLOSION_X_REGISTRY@@QAEDPAVVAPI@@@Z` | 100 |
| 0x10001da0 | spark `Init` (position jitter, launch velocity, optional manager Add, 0..8s timer) | `?Init@EXPLOSION_X_SPARK@@QAEKPAVVAPI@@JJPAUCVECTOR@@K@Z` | 100 |
| 0x10001f70 | spark `Update(dt)` (gravity integration, expiry event/cleanup) | `?Update@EXPLOSION_X_SPARK@@QAEXM@Z` | 100 |
| 0x100020d0 | spark `Draw()` (service v36 pos/angles + v14 texture) | `?Draw@EXPLOSION_X_SPARK@@QAEXXZ` | 100 |

The `.data` globals are the 4 `GLOBAL` markers `g_fireTexture`,
`s_particleTextureNames`, `g_manager`, `g_registry`; the eight literals
`fountain`, `fire.tf`, `particle0.cff..particle4.cff` and `ff` are annotated
as `STRING` markers (including `g_particle0` at `0x1000805c`); `datacmp` is
4 variables / 0 issues.

## Interface slots

| offset | slot | use |
|---|---|---|
| API 0x18 | v06 | `v06(1, "particleN.cff")` returns model handle |
| API 0x20 | v08 | release texture/model handle (registry dtor / failure rollback) |
| API 0xA8 | v42 | `("fountain", 0)` handle for spark expiry effect |
| API 0xB8 | event (cdecl) | `(api, 0x0E, spark_handle, 0, "ff", double x, double z)` |
| API 0xC8 | v50 | context kind 2 (renderer) |
| API 0xEC | v59 | context object -> `SERVICE *` |
| SERVICE 0x18 | v06 | `"fire.tf"` texture handle (`g_texture`) |
| SERVICE 0x2C | v11 | sprite draw `(x,y,z,0.07f,texture,1.0f,4,4,frame)` |
| SERVICE 0x38 | v14 | release/select handle (spark texture) |
| SERVICE 0x6C | v27 | render states `(0x1B,0x13,0x14,0x0E)` |
| SERVICE 0x8C | v35 | manager matrix (`float m_matrix[16]` at `+0x0C`) |
| SERVICE 0x90 | v36 | spark projection call `(&x, &m_58)` |

## Object layouts

- `GAME_ENTITY` (0x158): standard 11-slot base, same as the BALLISTIC /
  Lightning base; ctor zeroes `+0x84` (0x40), `+0x104` (0x0C), `+0x140`
  (0x18), sets `m_18=1`, `m_handle=-1`.
- `EXPLOSION_X` (0x168): base + `+0x158 VAPI*`, `+0x15C SERVICE*`,
  `+0x160 EXPLOSION_X_GROUP **`, `+0x164 dword groupCount`; derived ctor zeros
  the last two.
- `EXPLOSION_X_GROUP` (0x1B08): vptr, `EXPLOSION_X_SPARK m_particles[64]`
  (stride 0x6C at +0x04), `byte m_active` at +0x1B04.
- `EXPLOSION_X_SPARK` (0x6C): +0 active byte, +4/+8/+0C velocity, +0x38
  long=-1, +0x3C timer, +0x40 fountain handle, +0x44 texture handle,
  +0x48 a1(-1), +0x4C/+0x50/+0x54 pos, +0x58/+0x5C/+0x60 launch angles,
  +0x64 VAPI*, +0x68 SERVICE*.
- `EXPLOSION_X_ITEM` (0x92C): +0 vptr, +4 owner, +0x18 timer (5.0s), +0x1C
  accumulator, +0x20 64 sprite records (`{x,y,z,limit,counter,ratio,vx,vy,vz}`
  stride 0x24), +0x920 VAPI*, +0x924 SERVICE*, +0x928 parent pointer.
- `EXPLOSION_X_MANAGER` (0x50): +0 vptr, +4 slot array (initial 16,
  reallocated in +16 chunks), +8 slot count, +0x0C 4x4 identity matrix.
- `EXPLOSION_X_REGISTRY` (0x1C): +0 vptr, +4 five long texture handles
  (init -1), +0x18 VAPI* (0 until EnsureTextures succeeds).

## Behaviour notes

- `EXPLOSION_X::Init`: stores api, checks null, gets context-2 service,
  ensures the five registry textures, sets `m_flags=0x11`, returns 1.
- `ProcessMessage`: null returns 0; copies `MESSAGE_HEAD`; only type `0x0E`
  does work; requires `message->reserved == 0x0C`; copies the three floats at
  `+0x14` into a local origin; finds the first inactive group, otherwise grows
  `m_groups` with `_realloc`, allocates a new group with `new` (0x1B08), stores
  it, and calls group `Activate(api, &g_registry, &origin)`; returns 0 for a
  type-0x0E message with wrong reserved, 1 otherwise.
- Group `Activate` calls `v42("fountain",0)`, then for 64 sparks picks
  `rand() % 5` from the five registry handles and initializes each spark
  (position origin jitter ±0.05, random angles, launch velocity with
  `cos(elev)*sin(az)*r`, `-sin(elev)*r`, `cos(elev)*cos(az)*r`; one manager
  effect added on `rand() & 1`, timer `rand() * 8/32767`).
- Spark `Update`: `timer -= dt`; expiry at `y < 0` or `timer <= 0` clears
  active, removes effects parented at `&pos` when `timer <= 0`, emits the
  `"ff"` event `(api,0x0E,handle,0,double x,double z)`. Otherwise chunks `dt`
  in 0.05 s steps (`vy -= 0.025`, x/z by velocity, y by updated vy) and
  finishes a remaining `dt` with `vy -= dt*0.5`, then integrates x/y/z.
- Effect `Realize(dt)`: `timer -= dt`; while timer > 0 spawns
  `(rand()-0x3FFF)*(9/32767)+9` new sprites/sec into first free record,
  parent offset jitter ±0.03, direction normalized `0.1/sqrt(parent[3..5]^2)`,
  limit `(rand()-0x3FFF)*(0.7/32767)+1`; updates active records
  (`pos += vel*dt`, `counter += dt`, `ratio = counter/limit`, alive if
  `ratio < 1.0`); when `alive == 0 && timer < 0` deletes itself through the
  virtual deleting destructor (which removes it from the manager).

## Residues (compiler tie-breaks only; no missing statements/calls/handlers)

No residues remain: all 46 module functions and all seven vtables are exact
(raw 100.00% and effective 100.00%). `EXPLOSION_X_MANAGER::Remove` reaches
100% with the equality operand order `item == m_slots[i]`: VC6 then emits the
reference `cmp edi,[ecx]` instead of `cmp [ecx],edi`.
`EXPLOSION_X_GROUP::Activate` reaches 37/37 with the per-file `/Ow` on
`b_group.cpp` described above. `EXPLOSION_X::ProcessMessage` reaches raw 100
with the local
`groupCount` snapshot and conditional `groups` alias: loading the alias only
for a non-empty array places the `m_groups` load after the `test/jbe` guard
and lets VC6 emit the reference `lea edx,[eax*4]`, reload
`eax=[esi+0x160]`, and shared `Activate` tail with the reference register
roles.

Closed by count-loop source (2026-12-17): `EXPLOSION_X_REGISTRY::EnsureTextures`
reaches 57/57 instructions. Replacing the pointer-bound `while (name <
s_particle_names + 5)` with the index loop `while (count < 5)` and
`s_particle_names[count]` makes VC6 emit the reference signed `jl` loop-end
branch instead of `jb`; all table addresses, loads and rollback sequence are
unchanged.

Closed by unified slot loop (2026-12-17): `EXPLOSION_X_ITEM::Realize` reaches
192/192 instructions. Moving the particle initialization into the `slot < 64`
loop body (`if (ratio >= 1.0f) { ...; break; }`) removes the extra
`cmp ebx,0x40; jge` guard and matches the reference's scan/jump layout.

Closed by `m_api` call/receiver form and sign grouping (2026-12-17):
`EXPLOSION_X_SPARK::Init` reaches 134/134 instructions. Calling
`m_api->v59(m_api->v50(2))` restores the reference's `api`/vtable/zero
register roles (`ecx`/`edi`/`ebx`); parenthesizing `(-sa) * radius` makes VC6
emit `fchs` before `fmul` instead of after it. All constants, RNG calls,
trigonometry, manager Add and timer stores match.

Closed by field-bound loop and memset (2026-12-17):
`EXPLOSION_X_MANAGER::Add` reaches 54/54 instructions. Removing the redundant
local `count` (loop bound `m_count`), testing `if (index >= m_count)`, and
replacing the manual 16-pointer zero loop with
`memset(&m_slots[index], 0, 0x10 * sizeof(EXPLOSION_X_ITEM *))` restores the
reference `jl` branch, the `this`/index `ebx`/`esi` callee-saved roles, the
`mov edx,eax` post-realloc temp and the `rep stosd` fill.

## Data, vtables and build

- Globals: `static long g_fireTexture = -1;` at `0x1000803C` (item TU),
  `s_particleTextureNames[5]` at `0x10008048` (`char *`), `g_manager` at
  `0x10008838` (0x50), `g_registry` at `0x10008888` (0x1C); these four
  `GLOBAL` markers MATCH `datacmp`. `particle0.cff..particle4.cff` are direct
  literals with `STRING` markers at `0x1000805c/6c/7c/8c/9c`.
- Vtables (all 100): `0x10007098` `GAME_ENTITY` (11), `0x100070c4`
  `Entity` (9), `0x100070e8` `EXPLOSION_X_GROUP` (1), `0x100070ec`
  `EXPLOSION_X` (11), `0x1000711c` `EXPLOSION_X_ITEM` (4), `0x10007158`
  `EXPLOSION_X_MANAGER` (2), `0x10007160` `EXPLOSION_X_REGISTRY` (1).
- Seven TUs: `a_base.cpp`, `b_group.cpp`, `c_explosion_x.cpp` (factory,
  globals, derived), `d_item.cpp`, `e_manager.cpp`, `f_registry.cpp`,
  `g_spark.cpp`; Rich module contribution `0x0b/8447` x7.
- Build config only: `tools/recon/targets.json` EXPLOSION_X `cflags:
  ["/Ob2"]` and `file_cflags: {"b_group.cpp": ["/Ow"]}`; no byte patches, no
  `__FILE__`/`__LINE__`, no Cyrillic, strings match reference bytes.

- The explosion message, spark origin and group activation vectors use the
  original common `CVECTOR` (`COMMON_H/cvector.h`); the closed target stays at
  Accuracy 100.00%, Progress 100.00%, Implemented 46/46.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `b_group.cpp`, `d_item.cpp`, `e_manager.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Batch I review fixes (2026-12-31)

- `EXPLOSION_X/b_group.cpp`: line endings normalized to CRLF to match the rest of the C++ sources; code/content unchanged.

## P5 named constants

- Touched files: `f_registry.cpp`.
- Replaced literal loop bounds and fixed-array capacities with `sizeof(array)/sizeof(array[0])` and named capacities where applicable; no layout or behavior change and all 105 reccmp rows remain at baseline.

## Style-rule audit (EXPLOSION_X)

- Tree state: branch `main`, HEAD `5d6164e5`; unstaged batch S-4 edits (SM-10).
- Scanner: `python tools\recon\style_rules_scan.py --module EXPLOSION_X --include-exempt --json %TEMP%\opencode\style-audit-after-s4.json`
- Summary: before candidate=1 (r8 1) -> after candidate=0; fixed 1, retained documented exceptions 0. Final global scan candidate 413; EXPLOSION_X candidate 0.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-7 | 0 | 0 | - | - |
| 8 magic/capacity | 1 | 1 | fixed 1 | `EXPLOSION_X.h:14` `EXPLOSION_X_SPARK_AXIS_COUNT 3`; `:63` union `dword out[...]` matching the 3-float angle view; `g_spark.cpp:97` uses `out` |

- Retained exceptions: none.
- Original-engine bug references: #141-#143 preserved; the same allocator
  mismatch in `EXPLOSION_X_MANAGER::m_slots` (B23-m09) is tracked separately
  for the bug-log update; GOG patches: none.
- Cross-module checks: `EXPLOSION_X.h` changed, included only by EXPLOSION_X sources; only EXPLOSION_X rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x5682` bytes on both sides.
  - reccmp --nolib: 46/46 implemented, Accuracy/Progress 100.00% (all rows exact; equal baseline).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 7/7 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: none.

## Original bug fixes (2027-01-02)

- #141: Checked new/realloc results when growing groups and manager slots; failed allocations keep the previous buffer/count and failed item construction is not stored.
- #142: Freed realloc-allocated group and slot buffers with free() and allocated manager slots with malloc().
- #143: SPARK::Init clears m_active before early returns, Activate only marks group active on successful Init, ITEM constructor initializes spawn/particle state, Realize guards m_sparkState, and Manager::Add discards items whose Init fails.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
