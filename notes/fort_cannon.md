# FORT_CANNON - first pass record

Status: **IN PROGRESS** (2026-12-16). First pass done: **35/35** catalogued
function rows implemented and matched (`Implemented == function_count`);
`datacmp` **45 variables / 0 issues**; `verexp` empty; all **4 vtables 100%**;
PE structural audit clean in the module range. Twenty function rows are exact;
fifteen rows are open compiler codegen tie-breaks (register allocation,
stack-slot colouring, address-form/scheduling and constant reassociation), with
every reference call, branch, field offset, event and handler present.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **89.13%**, Progress **89.13%**, Implemented **100.00% (35 / 35)**; 20 rows aligned (57.14% incl. vtables) |
| exact rows | **20 / 35** function rows at 1.0 + **4 / 4** vtables at 100.00%; 15 open rows listed below |
| `reccmp-datacmp --all --verbose` | **45 variables, 0 issues** (all module globals/strings MATCH, including dead parser format tables and `g_default`) |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **4 tables, 100%**: `FORT_CANNON_BASE` `0x1000a0c0`, `Entity` `0x1000a0ec`, `FORT_CANNON` `0x1000a118`, `FORT_CANNON_GUN` `0x1000a1d4` |
| `.text` | accepted/analysis **`0x86f6`**; analysis parity `.text 0x86f6 bytes on both sides` (`build_debug_vc6.py --target FORT_CANNON --skip-build`) |
| `.rdata` / `.data` | ref virtual `0xb84` / `0x2538`, accepted `0xb74` / `0x2480`, analysis `0xb94` / `0x2480` (debug-directory shift in `.rdata`; module initialized data block byte-identical in `datacmp`, remaining size delta is CRT/library closure) |
| `.reloc` | ref **`0x98a`**, ours **`0x852`** |
| toolchain | VS6 **SP3** (`C2` 12.00.8447, module objects `0x0b/8447` x5) + RTM `VC98\LIB`, `/ML`, `/GX-`; fingerprint `LIB-DIFF`: ref-only Rich entry `0x0c1c7b` (product 12 build 7291 x1); count diffs `0x10000` 49/46, `0xa1fe8` 70/63, `0xe1c83` 21/18, `0x131f62` 5/3 |
| target row | `tools/recon/targets.json`: `libs` `[]`; cflags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy`. Omitting `/Ow` keeps the path helper at the same ISLAND-family residues; `/Ob2` keeps the inline scalar deleting destructors |
| structure audit | module range `0x10001000..0x100035a0` (first module marker to first `LIBRARY` marker): no `code`/`unclassified` span and no strong structure-only start; all `span_classes` entries start at `>= 0x10003674` (CRT/library range); `blindspots`: `gap-unexplained: 2 (0 with non-padding bytes)`, 2 outside-IDA starts (**0 strong**), Ghidra 173 procedures / 173 same-start / 52 IDA-only / 0 Ghidra-only |

## Inventory and catalogue

`python tools\recon\ref_inventory.py --target FORT_CANNON`: **225** bodies,
**32 module**, **191 library**, **2 unknown**; export `0x10001160` is
`?CreateEntity@@YAPAVEntity@@PAD@Z`. The catalogue has **35 FUNCTION**
markers, **15 LIBRARY** markers, **45 GLOBAL** markers and **4 VTABLE**
markers.

- All 32 inventory module bodies are marked. `--check-catalogue` reports no
  missing module body.
- `0x10001150` (15 bytes, `$E2`) is the module's CRT C++ static initializer;
  our PDB exposes it as `$E2` and it matches 100 (it initializes `g_aimCos`
  from `(float)cos(0.6)` via the CRT initializer table).
- `0x10002f10` (`nullsub_1`, 1 byte `ret`) is the empty
  `FORT_CANNON_PATH` destructor; inventory puts it in `library`, the module
  calls it. Catalogued `FUNCTION` with symbol `??1FORT_CANNON_PATH@@QAE@XZ`,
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
| 0x10001000 | `FORT_CANNON_BASE` ctor | `??0FORT_CANNON_BASE@@QAE@XZ` | 100 |
| 0x10001050 | folded Entity `ret 16; eax=0` | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x10001060 | Entity `Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x10001070 | folded `xor eax,eax; ret 8` | `?f4@Entity@@UAEKKK@Z` | 100 |
| 0x10001080 | folded `xor eax,eax; ret 8` | `?Realize@Entity@@UAEKK@Z` | 100 |
| 0x10001090 | scalar deleting dtor folded body | `??_GFORT_CANNON_BASE@@UAEPAXI@Z` | 100 |
| 0x100010b0 | base `Init`: `m_flags=0x11` | `?Init@FORT_CANNON_BASE@@UAEKPAX@Z` | 100 |
| 0x100010c0 | base `Set6` | `?Set6@FORT_CANNON_BASE@@UAEKMMMMMM@Z` | 100 |
| 0x10001110 | base `SetValue` | `?SetValue@FORT_CANNON_BASE@@UAEKKM@Z` | 100 |
| 0x10001130 | base `ProcessMessage` (`return 0`) | `?ProcessMessage@FORT_CANNON_BASE@@UAEKPAUMESSAGE@@@Z` | 100 |
| 0x10001140 | base `f4` (`mov eax,1; ret 8`) | `?f4@FORT_CANNON_BASE@@UAEKKK@Z` | 100 |
| 0x10001150 | C++ static initializer `$E2` | `$E2` | 100 |
| 0x10001160 | export `CreateEntity` (`new FORT_CANNON`) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x100011c0 | `FORT_CANNON` scalar deleting dtor | `??_EFORT_CANNON@@UAEPAXI@Z` | 100 |
| 0x10001220 | `FORT_CANNON::Init` (services, path, gun slots, event 3013) | `?Init@FORT_CANNON@@UAEKPAX@Z` | 96.67 |
| 0x100014d0 | `FORT_CANNON::Realize` (shot timers, target/fire) | `?Realize@FORT_CANNON@@UAEKK@Z` | 100 |
| 0x100015d0 | `FORT_CANNON::ProcessMessage` (0e/15/200/7d3/3000/3001/ca00/cacc/ecec) | `?ProcessMessage@FORT_CANNON@@UAEKPAUMESSAGE@@@Z` | 75.32 |
| 0x10001970 | `FORT_CANNON::DistributeShots` | `?DistributeShots@FORT_CANNON@@QAEXXZ` | 54.55 |
| 0x10001a60 | `FORT_CANNON::SpawnShot` (pos/angles + height ray fan) | `?SpawnShot@FORT_CANNON@@QAEKUVEC3@@0K@Z` | 90.82 |
| 0x10001d90 | `FORT_CANNON::FireShot` (ballistic/cloud/gun/fgun events) | `?FireShot@FORT_CANNON@@QAEXHPAM@Z` | 61.24 |
| 0x10002280 | `FORT_CANNON::AddTarget` | `?AddTarget@FORT_CANNON@@QAEKK@Z` | 84.40 |
| 0x10002320 | `FORT_CANNON::SelectTarget` (angle/height/score select) | `?SelectTarget@FORT_CANNON@@QAEHHPAM@Z` | 47.25 |
| 0x10002870 | `FORT_CANNON::ApplyDamage` (falloff, kill events, fort shot map) | `?ApplyDamage@FORT_CANNON@@QAEXMUVEC3@@KK@Z` | 84.18 |
| 0x10002e50 | `FindMarker` (`#`/space scanner) | `FindMarker` | 52.76 |
| 0x10002f10 | empty `FORT_CANNON_PATH` dtor | `??1FORT_CANNON_PATH@@QAE@XZ` | 100 |
| 0x10002f20 | `FORT_CANNON_PATH` ctor (cwd + slash + dirs + interface.ini) | `??0FORT_CANNON_PATH@@QAE@PBD00@Z` | 96.63 |
| 0x10003000 | `FORT_CANNON_PATH::ResolveIni` (`#key#` -> INI lookup) | `?ResolveIni@FORT_CANNON_PATH@@QAEHPAD@Z` | 62.94 |
| 0x10003180 | `FORT_CANNON_PATH::GetKey` (`#%s#` + resolve) | `?GetKey@FORT_CANNON_PATH@@QAEPADPBD@Z` | 100 |
| 0x100031c0 | `FORT_CANNON_GUN` ctor | `??0FORT_CANNON_GUN@@QAE@XZ` | 100 |
| 0x100031e0 | `FORT_CANNON_GUN` scalar deleting dtor | `??_GFORT_CANNON_GUN@@UAEPAXI@Z` | 100 |
| 0x10003220 | `FORT_CANNON_GUN` dtor body | `??1FORT_CANNON_GUN@@UAE@XZ` | 100 |
| 0x10003240 | `FORT_CANNON_GUN::Launch` (node allocate/color/pos) | `?Launch@FORT_CANNON_GUN@@QAEXMMMMMM@Z` | 85.45 |
| 0x10003320 | `FORT_CANNON_GUN::Update` (timer/segment move) | `?Update@FORT_CANNON_GUN@@QAEXK@Z` | 90.74 |
| 0x100033e0 | `FORT_CANNON_DATA::UpdateExperience` (levels/links/bonus) | `?UpdateExperience@FORT_CANNON_DATA@@QAEHH@Z` | 56.73 |
| 0x10003540 | `FORT_CANNON_DATA::GetSkill` | `?GetSkill@FORT_CANNON_DATA@@QAEHH@Z` | 80.00 |

## Object and data layout

- `FORT_CANNON_BASE : Entity` (0x158 bytes) follows the standard v1 entity
  shape: `+0x04 m_id, +0x0c m_flags, +0x10 m_handle, +0x18, +0x28, +0x34,
  +0x40, +0x50 m_fort (FORT_CANNON_DATA*), +0x84 matrix[16], +0x104[3],
  +0x140 value[6]`.
- `FORT_CANNON : FORT_CANNON_BASE` extends to `0x4A64`: `+0x158 gravity
  half, +0x15c m_startEventSent flag, +0x160 m_api (VAPI*), +0x164 m_renderService (SERVICE*),
  +0x168 m_soundService (SOUND_API*), +0x16c explosion_x id, +0x170 m_worldFort (FORT_CANNON_DATA*), +0x174 guns[4]
  (0x2c each), +0x224 FORT_CANNON_PATH*, +0x228 started, +0x22c shots[128]
  (0x68 each, 104-byte stride), +0x362c shotCount, +0x3630 name[0x20],
  +0x3650 targets[256] (0x10 each), +0x4650 targetCount, +0x4654
  candidates[256], +0x4a54/+0x4a58 timers, +0x4a5c destroyed, +0x4a60
  falloff scale`.
- `FORT_CANNON_SHOT` (0x68 bytes): `+0 pos (VEC3), +0x0c/+0x10/+0x14 angles,
  +0x18 sin(m_10), +0x1c cos(m_10), +0x20 timer, +0x24 health,
  +0x28 heights[16]`.
- `FORT_CANNON_GUN` (0x2c bytes): vptr + `+0x10 velocity (VEC3), +0x1c handle,
  +0x20 timer, +0x24 node, +0x28 m_service (SERVICE*)`.
- `FORT_CANNON_DATA` (`FORT_CANNON_DATA : Entity`, 0xa60 bytes) matches the
  ISLAND fort data shape at the same field offsets: `+0x84 level-sum,
  +0x90 *m_90 type array, +0xac flags, +0x128 link, +0x14c 2-bit health
  bytes, +0x198 name, +0x1c4 fort kind, +0x1c8 owner index, +0x1cc level,
  +0x1d0 accumulated value, +0x3e0 bonus, +0x520 strength, +0x7c0 penalty,
  +0x7c4 last shot index, +0x7fc targets[16], +0x83c values[9], +0x860
  displayed value, +0x864 flags, +0xa40 links[6]`.
- `FORT_CANNON_PATH` (0x700 bytes): `+0 m_dir[0x100], +0x100 m_key[0x400],
  +0x500 m_ini[0x100], +0x600 m_language[0x100]`.
- The shared `VAPI` interface is used for engine calls; variadic events are
  emitted as cdecl this-pushed calls. Used engine slots include v31 `+0x7c`
  game info, v32/v37 context-2 service, v35 `+0x8c` create entity,
  v38/v39/v40 context-2 node service, v42 `+0xa8` entity id lookup, v46
  `+0xb8` event and `m_soundService` `PlaySoundByName` at `+0x04`.
- Module `.data` globals are all annotated `GLOBAL`: event/entity name strings
  `0x1000b030..0x1000b14b`, path/INI parser block and dead format tables
  `0x1000b14c..0x1000b1dd`, `g_aimCos` at `0x1000bf90` (computed by `$E2`)
  and zero-filled `g_default[28]` at `0x1000bf94`. All 45 variables MATCH in
  `datacmp`; the module initialized block layout matches the reference
  (`.data` total is smaller only by CRT/library closure).
- Reference source forms recovered during matching: `SpawnShot(VEC3 pos,
  VEC3 angles, dword extra)`, `ApplyDamage(float damage, VEC3 pos, dword a6,
  dword a7)` and `Launch(float x, float y, float z, float vx, float vy, float
  vz)`; `FireShot` velocity is `{cos(m_0C)*sin(m_10), sin(m_0C),
  cos(m_10)*cos(m_0C)}` with no `*0.1`/`y+0.1`, while `ApplyDamage`'s
  gun Launch uses `*0.1` on x/z and `y+0.1`. `m_4A60` is `13.5f`
  (`0x41580000`). The SpawnShot/ApplyDamage health bitfield encoding is
  `(~((signed char)cell >> shift)) & 3` (`cell` at `m_fort->m_shotHealthBits[shot>>2]`).
  `SelectTarget` keeps higher score (`<` comparison updates best) and sorts
  candidates by the reference's own-index/type predicate; score comparisons
  were corrected against the reference during this pass.

## Residues (compiler codegen, all statements present)

1. **`FindMarker` 52.76**: same ISLAND helper source and codegen residue;
   register/stack-slot allocation (frame `0x0c` vs `0x10`), early-exit block
   coalescing and pointer-role permutation in the nested scan; every
   `strlen`/marker compare/reset/space-skip path is present.
2. **`FORT_CANNON_PATH::FORT_CANNON_PATH` 96.63**: same ISLAND ctor residue;
   slash copy uses `mov word ptr [ecx+ebx], ax` instead of ref
   `mov word ptr [edi-1], ax` and the following `strcat` register roles
   differ; all fields/INI path fill identical.
3. **`FORT_CANNON_PATH::ResolveIni` 62.94**: same ISLAND residue; frame
   `0xc04` on both sides, but `esi` push/copy-loop scheduling and
   `GetPrivateProfileStringA`/`strncat` argument/register roles differ; every
   `#` split, key extraction, INI lookup and append is present.
4. **`FORT_CANNON_DATA::GetSkill` 80.00**: same ISLAND residue; signed clamp
   compiled as `sets cl; dec ecx; and eax,ecx` instead of ref
   `sub; jns; xor eax,eax`; same 6-link sum and `0x83c/+0x860` offsets.
5. **`FORT_CANNON::Init` 96.67**: pure store scheduling: reference places
   `m_flags=0x11`, `m_228/m_shotCount` zeroing around the `strcpy(g_name)` rep
   movs and `m_4A58/m_15C` stores interleaved with the event/`a31` argument
   pushes; ours moves the same stores a few instructions earlier/later. Every
   service/API call, path allocation, gun init, field store and constant
   (`0x11`, `13.5f`, `0.2f`, `0x1388`) matches.
6. **`FORT_CANNON::ProcessMessage` 75.32**: typed payload union views
   (`FORT_CANNON_PAYLOAD_*`) vs the reference payload-pointer cursor
   (`eax=message+0x10` with `add eax,..` loads) change frame `0x10` vs `0x18`
   and local/register assignment in the 0x200/0x0E arms; all switch arms,
   event/API calls (`a31`, `a35`, `a40`, `a42`, `a46`), payload offsets,
   target-removal copy-then-`id=-1` rule and return values are present.
7. **`FORT_CANNON::DistributeShots` 54.55**: register/stack colouring: our
   compiler keeps `data`/this in `edi` and spills `shots`/index into
   different slots; reference keeps `shots` in `ebp`, health pointer in `edi`
   and spills `this`/`m_50`. The byte shift also compiles as `and al,3;
   setne dl` vs ref `test al,3; setne al`; all zero-count, shot-count, rand
   and cell-clear paths are present.
8. **`FORT_CANNON::SpawnShot` 90.82**: signed-char health extraction compiles
   as `movsx eax, byte`/int `sar eax,cl` instead of ref `mov al,byte;
   sar al,cl` (same shift/value, different width/registers), and the
   `pointA = m_shots[shotCount].pos` copy uses a slightly different address
   form in the ray loop; all matrix/angle/sin/cos, height fan, target pair,
   service call and health/`m_7c4` stores match.
9. **`FORT_CANNON::FireShot` 61.24**: frame `0x4c` vs `0x44` (one extra local
    temp slot), local pos/velocity stack copies and FPU schedule differ; the
    compiler reassociates `1.5258789e-5f * 0.1f` into one
    `1.5258789e-6f` multiply (ref keeps two multiplies), and `s0/s1/c0/c1`
    local order/recording differs; every branch, discriminant, clamp, random
    roll, event (`0xBABA`, `0x0E` ballistic/cloud, `0x0E` cannon cloud),
    gun Launch and fgun service call is present.
10. **`FORT_CANNON::AddTarget` 84.40**: count/index register swap (`count` in
    `ecx` and loop index in `edx` vs ref `edx`/`ecx`) and `lea` address form
    for the new target slot; all early returns, duplicate scan, 256 limit and
    store/increment logic present.
11. **`FORT_CANNON::SelectTarget` 47.25**: frame `0x2c` vs `0x28` (one extra
    stack temp from `dot`/dist spill colouring), index/register roles and
    address/loop expansion differ; every condition (`m_4A5C`, health, m_50/
    m_1C8, targetCount, 256 cap, entity/logic, m_170 capture, `m_AC & 2`,
    range 225, non-zero, aim cos, height interpolation, candidate predicate,
    score modifiers, min distance/penalty, nearest-4 fallback and final y
    offset) is present and ordered as ref.
12. **`FORT_CANNON::ApplyDamage` 84.18**: frame `0x1c` vs `0x34` (reference
    keeps more temporaries/shot-pointer spills), FPU/pointer scheduling in
    the falloff and destroy blocks differs; all event IDs (`14`, `61610`,
    `513`, `a46` message strings), falloff math, gun launch variants,
    health-total/shot-count ratio, 2-bit health map, `m_fort->m_strength`/`m_shotHealthBits`
    and `UpdateExperience` thresholds are present.
13. **`FORT_CANNON_GUN::Launch` 85.45**: assignment/store scheduling and local
    VEC3 `pos` stack-temp copy differ; color/nodes/velocity/timer offsets,
    color constants (`1.0`, `0.7`, `0.5`), node kind 2, `0.01/4.0` fields,
    velocity `*0.001f` and timer 500 all match.
14. **`FORT_CANNON_GUN::Update` 90.74**: expired arm register/push/store
    ordering differs (reference loads handle into `eax`, pushes before
    `m_timer=0` and loads vtable into `edx`; ours uses `edx`/`eax` ordering
    and stores `m_timer=0` earlier), plus the timer local/m_timer store order
    is reversed; the `fild qword` unsigned-delta conversion, local
    `VEC3 velocity` copy, segment add and `timer*2e-5f` all match.
15. **`FORT_CANNON_DATA::UpdateExperience` 56.73**: register/stack colouring: the
    reference keeps `gained` in `ebp` and spills `sum`/`step` to
    `[esp+0x10]/[esp+0x14]`; ours spills `gained` and keeps `sum` in `ebp`
    (swapping `ebx/ebp` roles and stack slots). The level loop, gained check,
    `sum` geometric loop, flag bonus (`5/4/3 * gained`), result clamp and
    `m_128` recursion with `amount/=2` are all present.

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
(`FORT_CANNON_DATA::GetSkill`/`UpdateExperience`). `tools/recon/targets.json`
FORT_CANNON row carries the SP3 release-equivalent flags above (no `/Ow`,
same as ISLAND).

## Missing CRT code closure restored (2026-12-18)

The reference's discarded closure member(s) `__allmul` (`llmul.obj`), `__allshl` (`llshl.obj`), `__stricmp` (`stricmp.obj`) were missing from our
`.text`. `tools/recon/targets.json` now passes the corresponding
`/INCLUDE:` linker flag(s), so LINK pulls the exact `LIBC.LIB` members without
changing module code. `.text` is now `0x87be` accepted/analysis vs ref
`0x87bc`; the missing-member scan reports no reference code member absent from
ours; imports are unchanged.
ICF folded survivor names shifted with the new library members; catalogue markers 0x10001070 `?f4` -> `?CreateState`, 0x10001080 `?Realize` -> `?LoadState`; reccmp row counts/accuracy and vtable match are restored.

