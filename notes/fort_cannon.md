# FORT_CANNON - first pass record

Status: **IN PROGRESS** (2026-12-26). First pass done: **35/35** catalogued
function rows implemented and matched (`Implemented == function_count`);
`datacmp` **6 variables / 0 issues**; `verexp` empty; all **4 vtables 100%**;
PE structural audit clean in the module range. Thirty-one function rows are
exact; four rows remain below raw 100% (three effective-open) as compiler codegen tie-breaks (register
allocation, stack-slot colouring, address-form/scheduling and constant
reassociation), with every reference call, branch, field offset, event and
handler present.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **98.70%**, Progress **98.70%**, Implemented **100.00% (35 / 35)**; 31 function rows raw 100 + 4 / 4 vtables |
| exact rows | **31 / 35** function rows at 1.0 + **4 / 4** vtables at 100.00%; 3 effective-open rows listed below (`ProcessMessage` is `effective=true`) |
| `reccmp-datacmp --all --verbose` | **6 variables, 0 issues** (`g_iniKeyDelim`, `g_unusedConst64A/B/C`, `g_aimCos`, `g_defaultStrings` MATCH; 39 `STRING` markers cover the module literals) |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **4 tables, 100%**: `GAME_ENTITY` `0x1000a0c0`, `Entity` `0x1000a0ec`, `FORT_CANNON` `0x1000a118`, `FORT_CANNON_GUN` `0x1000a1d4` |
| `.text` | accepted/analysis **`0x87ce`** (ref `0x87bc`); analysis parity `.text 0x87ce bytes on both sides` (`build_debug_vc6.py --target FORT_CANNON --skip-build`) |
| `.rdata` / `.data` | ref virtual `0xb84` / `0x2538`, accepted `0xb74` / `0x2420`, analysis `0xb94` / `0x2420` (debug-directory shift in `.rdata`; module initialized data block byte-identical in `datacmp`, remaining size delta is CRT/library closure) |
| `.reloc` | ref **`0x98a`**, ours **`0x852`** |
| toolchain | VS6 **SP3** (`C2` 12.00.8447, module objects `0x0b/8447` x5) + RTM `VC98\LIB`, `/ML`, `/GX-`; fingerprint `LIB-DIFF`: ref-only Rich entry `0x0c1c7b` (product 12 build 7291 x1); count diffs `0x10000` 49/46, `0xa1fe8` 70/63, `0xe1c83` 21/18, `0x131f62` 5/3 |
| target row | `tools/recon/targets.json`: `libs` `[]`; cflags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`. `/Ow` matches the reference scheduler and closes `Init`/`Execute`; `/Ob2` keeps the inline scalar deleting destructors |
| structure audit | module range `0x10001000..0x100035a0` (first module marker to first `LIBRARY` marker): no `code`/`unclassified` span and no strong structure-only start; all `span_classes` entries start at `>= 0x10003674` (CRT/library range); `blindspots`: `gap-unexplained: 2 (0 with non-padding bytes)`, 2 outside-IDA starts (**0 strong**), Ghidra 173 procedures / 173 same-start / 52 IDA-only / 0 Ghidra-only |

## Inventory and catalogue

`python tools\recon\ref_inventory.py --target FORT_CANNON`: **225** bodies,
**32 module**, **191 library**, **2 unknown**; export `0x10001160` is
`?CreateEntity@@YAPAVEntity@@PAD@Z`. The catalogue has **35 FUNCTION**
markers, **15 LIBRARY** markers, **6 GLOBAL** markers, **39 STRING** markers
and **4 VTABLE** markers.

- All 32 inventory module bodies are marked. `--check-catalogue` reports no
  missing module body.
- `0x10001150` (15 bytes, `$E2`) is the module's CRT C++ static initializer;
  our PDB exposes it as `$E2` and it matches 100 (it initializes `g_aimCos`
  from `(float)cos(0.6)` via the CRT initializer table).
- `0x10002f10` (`nullsub_1`, 1 byte `ret`) is the empty
  `LOCALIZED_PATH` destructor; inventory puts it in `library`, the module
  calls it. Catalogued `FUNCTION` with symbol `??1LOCALIZED_PATH@@QAE@XZ`,
  100.
- `0x100031e0` (51 bytes) is the `FORT_CANNON_GUN` scalar deleting
  destructor; inventory lists it as unknown. Catalogued `FUNCTION` with
  symbol `??_GFORT_CANNON_GUN@@UAEPAXI@Z`, 100.
- The review list of non-module markers is exactly the empty path destructor,
  the two unknown bodies above and the 15 `LIBRARY` CRT/startup markers
  (including `__DllMainCRTStartup@12` / `_DllMain@12`).

### Function map

| ref address | body | catalogue symbol | row |
|---|---|---|---:|
| 0x10001000 | `GAME_ENTITY` ctor | `??0GAME_ENTITY@@QAE@XZ` | 100 |
| 0x10001050 | folded Entity `ProcessMessage(dword, dword, dword)` | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x10001060 | Entity `Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x10001070 | folded Entity `Realize` (`xor eax,eax; ret 8`) | `?CreateState@Entity@@UAEKKK@Z` | 100 |
| 0x10001080 | folded Entity `ProcessMessage(unsigned long)` | `?LoadState@Entity@@UAEKK@Z` | 100 |
| 0x10001090 | scalar deleting dtor folded body | `??_EGAME_ENTITY@@UAEPAXI@Z` | 100 |
| 0x100010b0 | base `Init`: `m_flags=0x11` | `?Init@GAME_ENTITY@@UAEHPAX@Z` | 100 |
| 0x100010c0 | base `SetAllValues` | `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z` | 100 |
| 0x10001110 | base `SetValue` | `?SetValue@GAME_ENTITY@@UAEKKM@Z` | 100 |
| 0x10001130 | base `ProcessMessage` | `?ProcessMessage@GAME_ENTITY@@UAEJPAE@Z` | 100 |
| 0x10001140 | base `Realize` (`mov eax,1; ret 8`) | `?Realize@GAME_ENTITY@@UAEJKJ@Z` | 100 |
| 0x10001150 | C++ static initializer `$E2` | `$E2` | 100 |
| 0x10001160 | export `CreateEntity` (`new FORT_CANNON`) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x100011c0 | `FORT_CANNON` scalar deleting dtor | `??_EFORT_CANNON@@UAEPAXI@Z` | 100 |
| 0x10001220 | `FORT_CANNON::Init` (services, path, gun slots, event 3013) | `?Init@FORT_CANNON@@UAEHPAX@Z` | 100 |
| 0x100014d0 | `FORT_CANNON::Execute` (shot timers, target/fire) | `?Execute@FORT_CANNON@@UAEJK@Z` | 100 |
| 0x100015d0 | `FORT_CANNON::ProcessMessage` (0e/15/200/7d3/3000/3001/ca00/cacc/ecec) | `?ProcessMessage@FORT_CANNON@@UAEJPAE@Z` | 98.71 raw / effective 1.0 |
| 0x10001970 | `FORT_CANNON::DistributeShots` | `?DistributeShots@FORT_CANNON@@QAEXXZ` | 100 |
| 0x10001a60 | `FORT_CANNON::SpawnShot` (pos/angles + height ray fan) | `?SpawnShot@FORT_CANNON@@QAEKUCVECTOR@@0K@Z` | 100 |
| 0x10001d90 | `FORT_CANNON::FireShot` (ballistic/cloud/gun/fgun events) | `?FireShot@FORT_CANNON@@QAEXHPAM@Z` | 96.90 |
| 0x10002280 | `FORT_CANNON::AddTarget` | `?AddTarget@FORT_CANNON@@QAEKK@Z` | 100 |
| 0x10002320 | `FORT_CANNON::SelectTarget` (angle/height/score select) | `?SelectTarget@FORT_CANNON@@QAEHHPAM@Z` | 63.79 |
| 0x10002870 | `FORT_CANNON::ApplyDamage` (falloff, kill events, fort shot map) | `?ApplyDamage@FORT_CANNON@@QAEXMUCVECTOR@@KK@Z` | 93.87 |
| 0x10002e50 | `FindMarker` (`#`/space scanner) | `FindMarker` | 100 |
| 0x10002f10 | empty `LOCALIZED_PATH` dtor | `??1LOCALIZED_PATH@@QAE@XZ` | 100 |
| 0x10002f20 | `LOCALIZED_PATH` ctor (cwd + slash + dirs + interface.ini) | `??0LOCALIZED_PATH@@QAE@PBD00@Z` | 100 |
| 0x10003000 | `LOCALIZED_PATH::ResolveIni` (`#key#` -> INI lookup) | `?ResolveIni@LOCALIZED_PATH@@QAEXPAD@Z` | 100 |
| 0x10003180 | `LOCALIZED_PATH::GetKey` (`#%s#` + resolve) | `?GetKey@LOCALIZED_PATH@@QAEPADPBD@Z` | 100 |
| 0x100031c0 | `FORT_CANNON_GUN` ctor | `??0FORT_CANNON_GUN@@QAE@XZ` | 100 |
| 0x100031e0 | `FORT_CANNON_GUN` scalar deleting dtor | `??_GFORT_CANNON_GUN@@UAEPAXI@Z` | 100 |
| 0x10003220 | `FORT_CANNON_GUN` dtor body | `??1FORT_CANNON_GUN@@UAE@XZ` | 100 |
| 0x10003240 | `FORT_CANNON_GUN::Launch` (node allocate/color/pos) | `?Launch@FORT_CANNON_GUN@@QAEXMMMMMM@Z` | 100 |
| 0x10003320 | `FORT_CANNON_GUN::Update` (timer/segment move) | `?Update@FORT_CANNON_GUN@@QAEXK@Z` | 100 |
| 0x100033e0 | `PLAYER::UpdateExperience` (levels/links/bonus) | `?UpdateExperience@PLAYER@@QAEHH@Z` | 100 |
| 0x10003540 | `PLAYER::GetSkill` | `?GetSkill@PLAYER@@QAEHH@Z` | 100 |

## Object and data layout

- `GAME_ENTITY : Entity` (0x158 bytes) follows the standard v1 entity
  shape: `+0x04 m_id, +0x0c m_flags, +0x10 m_handle, +0x18, +0x28, +0x34,
  +0x40, +0x50 m_owner (PLAYER*), +0x84 matrix[16], +0x104[3],
  +0x140 value[6]`.
- `FORT_CANNON : GAME_ENTITY` extends to `0x4A64`: `+0x158 gravity
  half, +0x15c m_startEventSent flag, +0x160 m_api (VAPI*), +0x164 m_renderService (SERVICE*),
  +0x168 m_soundService (SOUND_API*), +0x16c explosion_x id, +0x170 m_worldFort (PLAYER*), +0x174 guns[4]
  (0x2c each), +0x224 LOCALIZED_PATH*, +0x228 started, +0x22c shots[128]
  (0x68 each, 104-byte stride), +0x362c shotCount, +0x3630 name[0x20],
  +0x3650 targets[256] (0x10 each), +0x4650 targetCount, +0x4654
  candidates[256], +0x4a54/+0x4a58 timers, +0x4a5c destroyed, +0x4a60
  falloff scale`.
- `FORT_CANNON_SHOT` (0x68 bytes): `+0 pos (CVECTOR), +0x0c/+0x10/+0x14 angles,
  +0x18 sin(m_10), +0x1c cos(m_10), +0x20 timer, +0x24 health,
  +0x28 heights[16]`.
- `FORT_CANNON_GUN` (0x2c bytes): vptr + `+0x10 velocity (CVECTOR), +0x1c handle,
  +0x20 timer, +0x24 node, +0x28 m_service (SERVICE*)`.
- `PLAYER` (attached fort data, 0xa60 bytes) matches the
  ISLAND fort data shape at the same field offsets: `+0x84 level-sum,
  +0x90 *m_90 type array, +0xac flags, +0x128 link, +0x14c 2-bit health
  bytes, +0x198 name, +0x1c4 fort kind, +0x1c8 owner index, +0x1cc level,
  +0x1d0 accumulated value, +0x3e0 bonus, +0x520 strength, +0x7c0 penalty,
  +0x7c4 last shot index, +0x7fc targets[16], +0x83c values[9], +0x860
  displayed value, +0x864 flags, +0xa40 links[6]`.
- `LOCALIZED_PATH` (0x700 bytes): `+0 m_dir[0x100], +0x100 m_key[0x400],
  +0x500 m_ini[0x100], +0x600 m_language[0x100]`.
- The shared `VAPI` interface is used for engine calls; variadic events are
  emitted as cdecl this-pushed calls. Used engine slots include v31 `+0x7c`
  game info, v32/v37 context-2 service, v35 `+0x8c` create entity,
  v38/v39/v40 context-2 node service, v42 `+0xa8` entity id lookup, v46
  `+0xb8` event and `m_soundService` `PlaySoundByName` at `+0x04`.
- Module `.data` `GLOBAL` markers are `g_iniKeyDelim` (`0x1000b174`),
  `g_unusedConst64A/B/C` (`0x1000b194/198/19c`), `g_aimCos` at `0x1000bf90`
  (computed by `$E2`) and zero-filled `g_defaultStrings[28]` at `0x1000bf94`;
  the event/entity name strings, path/INI parser block and dead format tables
  are covered by 39 `STRING` markers. All 6 variables MATCH in
  `datacmp`; the module initialized block layout matches the reference
  (`.data` total is smaller only by CRT/library closure).
- Reference source forms recovered during matching: `SpawnShot(CVECTOR pos,
  CVECTOR angles, dword extra)`, `ApplyDamage(float damage, CVECTOR pos, dword a6,
  dword a7)` and `Launch(float x, float y, float z, float vx, float vy, float
  vz)`; `FireShot` velocity is `{cos(m_0C)*sin(m_10), sin(m_0C),
  cos(m_10)*cos(m_0C)}` with no `*0.1`/`y+0.1`, while `ApplyDamage`'s
  gun Launch uses `*0.1` on x/z and `y+0.1`. `m_4A60` is `13.5f`
  (`0x41580000`). `FORT_CANNON_GUN::Launch` assigns the node to `m_node`
  directly from `GetLight` and writes all node fields through `m_node` (no
  local `node` pointer); that source shape reproduces the reference
  instruction scheduling exactly. `PLAYER::GetSkill`'s negative
  clamp is `if (skillValue < 0) skillValue = 0; return skillValue;`; the two-return form
  compiles to `sets cl; dec ecx; and eax,ecx` instead of the reference
  `sub eax,edx; jns; xor eax,eax`. The SpawnShot health bitfield uses `char bitShift =
  (char)((m_shotCount & 3) << 1)` and `char healthLevel = (char)(~(... >> bitShift) & 3)`,
  which reproduces the reference 8-bit `sar al,cl`/`movsx` path; ApplyDamage
  uses the same `char bitShift = (char)((shotIndex & 3) << 1)` form with
  `(*cell & ~(3 << bitShift)) | (((healthLevel ^ 3) & 0xFF) << bitShift)`
  (`cell` at `m_fort->m_shotHealthBits[shotIndex >> 2]`) and local
  `shotX`/`shotZ`/`launchY`/`velocityX` values before the gun loop.
  `DistributeShots` keeps the count-zero loop as `while (1)` with explicit
  `if (!shots) break;` at the top, a `char occupied` boolean reused for both
  `any |= occupied` and the `if (occupied)` arm, an inner
  `while (shotIndex < m_shotCount) { if (!shots) break; ... }`, and the rand
  arm ordered `m_health = 1.0f; *cell &= ~(3 << bitShift); --shots;`; that
  source shape reproduces the reference register layout and instruction order
  byte-for-byte (100%).
  `SelectTarget` keeps higher score (`<` comparison updates best) and sorts
  candidates by the reference's own-index/type predicate; the candidate limit
  guards `candidateCount >= 256` (not `targetIndex`), the score modifier is
  `if (minDist > target->dist) * 1.3f else * 0.8f`, and the best-target output
  stores x/z before the interpolated y. The source shape now yields the
  reference frame `0x28`, `targetData` in EAX, direct `m_targets[targetIndex]`
  entity field accesses, dot computed with the cast-less double `sqrt` and the
  acceptance order `++candidateCount` before the candidate-slot store. `AddTarget` references
  `m_targetCount` directly in the duplicate-scan bound and both target-slot
  stores (no local count copy), which reproduces the reference register swap,
  `add edx, 0x365` / `shl edx, 4` address form and the reloads for the second
  store and increment. `PLAYER::UpdateExperience`'s level loop is
  `do { remaining -= threshold; threshold = (int)((float)threshold * 1.92f);
  if (remaining > 0) ++level; else break; } while (1);` with the level check
  after the loop; the threshold-sum loop initializes `thresholdStep = 3000`
  before the loop, `thresholdTotal = 0` for index 0 and `thresholdTotal = 3000`
  for index 1, then grows the step in the remaining iterations. That keeps
  `gained` in `ebp`, `thresholdTotal` at `[esp+0x10]` and
  `threshold`/`thresholdStep` at `[esp+0x14]`, matching the reference exactly
  (100%). `FindMarker` is the exact 177-byte reference shape: the `while (1)`
  match loop uses post-increment loads, `goto found`/`goto fail` share the
  space-skip and zero-return tails, and the dead `textLength <= 0` path reads
  `spilledLength` assigned in the loop guard (VC6 emits the reference `mov
  eax, [esp+4]; test eax, eax; jz` tail and warning C4700, matching the
  identical helper in ABORDAGE_LOADER); the 177-byte body now matches 100%.

## Residues (compiler codegen, all statements present)

`LOCALIZED_PATH::ResolveIni` is exact after restoring the MAP
`ResolveTemplate` source shape: the file-local `__inline ExtractIniToken`
helper (`if (!source || !out || !delim) return 0;` plus the `remaining--`
loop and `remaining > 0 ? source + 1 : source` result), `cursor = source`
initialized after the clear and before `FindMarker`, and `const char *next`
holding the helper result before `cursor = next`. That yields the reference
`0xc04` frame with `this` spilled to `[esp+4]`, direct
`call dword ptr [GetPrivateProfileStringA]`, and EBX for the inline `strcat`
length. Canonical symbol `?ResolveIni@LOCALIZED_PATH@@QAEXPAD@Z` confirms
`void ResolveIni(char *source)`; no reference string mentions the method or
helper, so the semantic names are kept.

1. **`FORT_CANNON::ProcessMessage` 98.71**: the message payload now uses the
   reference's typed cursor (`FORT_CANNON_MESSAGE_CURSOR`, `eax=message+0x10`
   with `add eax,..`/cursor increments), a signed `switch ((int)head.type)`,
   the local `id`/`lastTarget` command-2 form, the `0xCA00` double-pointer
   slot (`**cursor.outSlot = &m_shots[0]`) and the direct `m_shotCount`
   0xECEC loop. Frame `0x18`, switch tree, all payload offsets, event/API
   calls (`a31`, `a35`, `a40`, `a42`, `a46`), target-removal
   copy-then-`id=-1` rule and return values match. The 0x7D3 arm uses
   `m_started = 1; break;` (falling through to the function-end `return 1`)
   rather than an explicit `return 1`; that emits the reference
   `mov dword ptr [esi+0x228], 1` then `mov eax, 1` sequence and restores all
   branch displacements. One register-coloring tie-break remains: in the
   0x200 arm the reference keeps `pos.y` in `ebp` and `pos.z` in `ebx`, while
   ours colors them `ebx`/`ebp` (the load pair and the call-copy stores are
   swapped). `CVECTOR pos = *cursor.vectors++;` pre-scheduled member
   definitions drive C2's colour queue tie-break; tried declaration order,
   assignment/copy-construction, pointer-temp, indexed/post-increment reads
   and function-scope declaration without changing the pair. All statements
   are present.
2. **`FORT_CANNON::FireShot` 96.90**: recovered source forms now match the
   reference frame `0x44` and stack-slot layout: three `CVECTOR` locals
   (`shotPos`, `pos` and `CVECTOR jitter` whose `.x`/`.y` hold the two
   jittered angles), `float velocityZ = cosYaw * cosPitch;` before the gun
   loop, `CVECTOR pos` copied before the sin/cos block and re-copied before
   the `fgun` sound call, `atan(...)` (the `fld1`/`fpatan` form, not
   `atan2(...,1.0)` which pulls a double constant), and `speed = (speed*0.1f
   + 1.0f) * 15.0f` before `float spread = 0.1f`. All branches,
   discriminant, clamp, random rolls, events (`0xBABA`, `0x0E`
   ballistic/cloud, `0x0E` cannon cloud), gun Launch and fgun service call are
   present and ordered as reference. Remaining differences are compiler
   tie-breaks: the C2 optimizer caches `m_shotSpread` in `ebx`/`[esp+0x20]`
   for the timer expression while the reference keeps two direct
   `[esi+0x4A58]` memory operands; the x87 allocator keeps `cosPitch` in a
   register across the gun loop where the reference spills/reloads it via the
   dead yawOffset stack slot (`fst`/`fld [esp+0x1c]`); and `or ecx,-1`
   schedules one instruction earlier, leaving branch displacements off by the
   four-byte code-size difference.
3. **`FORT_CANNON::SelectTarget` 63.79**: frame `0x28` matches, as do the
   candidate loop acceptance order, `targetData` register use, distance/score
   branch orientation and output store order. Restructuring the post-filter
   selection to the reference's count-1 early branch, `kept == 0` fallback
   before the main `else` path and duplicated x/y/z output removed the
   previous block-layout and shared-output mismatch (60.81 -> 63.79). Remaining
   differences are C2 register-allocation/stack-colouring and scheduling
   tie-breaks: `shotIndex` and the target pointer swap EBX/EDI (the entity
   induction pointer ESI is aligned); the three early float temps use reversed
   slots (`dz`,`dx`,`distanceSq` at `0x10/0x14/0x18` vs ref `0x18/0x14/0x10`)
   and later targetX/targetZ/filter-loop temporaries colour to different
   slots/registers; the candidate cap test is merged into the loop latch with
   a memory compare instead of the reference top `cmp edx,0x100` with the
   bottom EDX reload; and the two penalty score stores stay fused in x87
   instead of the reference's separate `fstp`/reload pair. Every condition
   (`m_4A5C`, health, m_50/m_1C8, targetCount, 256 cap, entity/logic, m_170
   capture, `m_AC & 2`, range 225, non-zero, aim cos, height interpolation,
   candidate predicate, score modifiers, min distance/penalty, nearest-4
   fallback and final y offset) is present and ordered as ref.
4. **`FORT_CANNON::ApplyDamage` 93.87**: frame `0x34` matches and the stack
    slots line up (including `shotX`/`shotZ`/`launchY`, `velocityX`,
    `velocityZ`, `sinPitch`, `cosPitch` slot reuse). Passing the first
    `Send_Message(14, ..., &m_shots[shotIndex].pos.x)` argument as a pointer
    directly (no `(dword)` cast) restores the reference `lea edi,[ebx-0x10]`
    CSE and `[edi]` pos.x loads across the two message calls. Remaining
    difference: reference keeps `cosPitch` in a stack slot (`fst`/reload around
    the gun selection loop) and computes the X velocity inside the `best >= 0`
    branch, while our compiler computes `velocityX` before that loop into the
    same slot and keeps `cosPitch` in the x87 stack; putting the X velocity
    inline in the branch lets the x87 allocator keep both `sinYaw` and
    `cosPitch` in registers and shifts every later stack slot by 4 bytes
    (86.24%), so the outer `velocityX` form is kept. Source-order, operand-order,
    declaration-scope and flag experiments (`/Oa`, `/Op`, `/Ob1`, `/Ox`,
    `/O2`, `-Zi`, `-G*`) did not reproduce the reference `cosPitch` spill and
    changed the wider module report instead. The `dz`-then-`dx` falloff order
    and the `char bitShift` form of the 2-bit health map match; all event IDs
    (`14`, `61610`, `513`, `a46` message strings), falloff math, gun launch
    variants, health-total/shot-count ratio, `m_fort->m_strength`/
    `m_shotHealthBits` and `UpdateExperience` thresholds are present.

## Audit

`blindspots --module FORT_CANNON`: 225 reference procedures, 50 annotated at
start, 0 interior-only, 0 documented-unannotated; `gap-unexplained: 2` with
**0 non-padding bytes**; Ghidra 173 procedures / 173 same-start / 52 IDA-only
/ 0 Ghidra-only; outside-IDA 2 starts, **0 strong**. The two
gap-unexplained/code-span entries are CRT/library code at
`0x10004395` and `0x100091e9`, outside the module range.

`structure_audit --module FORT_CANNON`: in the module range
`0x10001000..0x100035a0` there are no `code`/`unclassified` spans and no
strong structure-only starts; all listed spans start at `>= 0x10003674`
(CRT/library). Module bodies are covered by the inventory/catalogue.

## Source files

`sd1_source/FORT_CANNON/FORT_CANNON.h`, `a_base.cpp` (base class and folded
Entity stubs), `b_cannon.cpp` (FORT_CANNON entity, messages, shot logic,
target selection, damage, path defs), `c_path.cpp` (path/INI helper +
`FindMarker`), `d_gun.cpp` (`FORT_CANNON_GUN`), `e_fort.cpp`
(`PLAYER::GetSkill`/`UpdateExperience`). `tools/recon/targets.json`
FORT_CANNON row carries the SP3 release-equivalent flags above including
`/Ow`.

## Missing CRT code closure restored (2026-12-18)

The reference's discarded closure member(s) `__allmul` (`llmul.obj`), `__allshl` (`llshl.obj`), `__stricmp` (`stricmp.obj`) were missing from our
`.text`. `tools/recon/targets.json` now passes the corresponding
`/INCLUDE:` linker flag(s), so LINK pulls the exact `LIBC.LIB` members without
changing module code. `.text` is now `0x87ce` accepted/analysis vs ref
`0x87bc`; the missing-member scan reports no reference code member absent from
ours; imports are unchanged.
ICF folded survivor names shifted with the new library members; catalogue markers 0x10001070 `?f4` -> `?CreateState`, 0x10001080 `?Realize` -> `?LoadState`; reccmp row counts/accuracy and vtable match are restored.

- All fort shot, gun and method vectors use the original common `CVECTOR`
  (`COMMON_H/cvector.h`). `FORT_CANNON_MESSAGE_CURSOR` is a union of pointer
  types over the payload, so it holds only scalars (VC6 rejects non-trivial
  `CVECTOR` members in a union) and matches the reference's cursor codegen.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `b_cannon.cpp`, `c_path.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## P5 named constants

- Touched files: `b_cannon.cpp`, `e_fort.cpp`.
- Replaced literal loop bounds and fixed-array capacities with `sizeof(array)/sizeof(array[0])` and named capacities where applicable; no layout or behavior change and all 105 reccmp rows remain at baseline.

## Style-rule audit (FORT_CANNON)

- Tree state: branch `main`, HEAD `c5999e20`; unstaged batch S-3 edits (SM-06).
- Scanner: `python tools\recon\style_rules_scan.py --module FORT_CANNON --include-exempt --json %TEMP%\opencode\style-audit-after-s3.json`
- Summary: before candidate=2 (r1 1, r7 1) -> after candidate=0; fixed 2, retained documented exceptions 0. Final global scan candidate 432; FORT_CANNON candidate 0.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1 raw pointer | 1 | 1 | fixed 1 | `c_path.cpp:100` `const_cast<char *>(&source[1])` / `const_cast<char *>(source)` replaces C-style offset cast (same as 8.44 ISLAND) |
| 2-6 | 0 | 0 | - | - |
| 7 byte-walking | 1 | 1 | fixed 1 | Same `&source[1]` typed char indexing |
| 8 | 0 | 0 | - | - |

- Retained exceptions: none.
- Original-engine bug references: #227/#228 and #508 preserved; GOG patches: none.
- Cross-module checks: `FORT_CANNON.h` unchanged and included only by FORT_CANNON sources (plus unchanged `coordinator.h`); only FORT_CANNON rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x87ce` bytes on both sides.
  - reccmp --nolib: 35/35 implemented, Accuracy/Progress 98.70% (4 raw / 3 effective-open rows unchanged; equal baseline).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 4/4 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF (pre-existing LF in untouched `d_gun.cpp` left unchanged).
- Open questions/residues: none new.

## Original bug fixes (2027-01-02)

- #227: Use the selected randomShotIndex consistently for both cloud position and MSG_FORT_FIND_TARGET position/yaw in fort destruction events.
- #228: Guard NULL m_worldFort/m_pMarqueStates and target owner pointers during candidate filtering.
- #508: `MSG_FORT_CANNON_GET_SHOTS` validates the output pointer for NULL before writing and rejects nonzero `head.id` shorter than `sizeof(MESSAGE_HEAD) + sizeof(dword)` before `PeekPointer()` (legacy `id == 0` preserved as in #194/FLAG); covered by `fort_cannon_get_shots_validates_output_pointer` (NULL and short `head.id` cases).
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
