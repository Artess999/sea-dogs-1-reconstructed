# BALLISTIC - cannonball projectile entity

Status: **CLOSED** (2026-12-27). **24/24** catalogued module bodies implemented
and matched at Accuracy **100.00%**, Progress **100.00%**, `datacmp` 2 variables
/ 0 issues (`g_textures`, `g_resource` both MATCH), `verexp` empty, all four
vtables 100%, Rich `LIB-DIFF` (five module objects match), PE audit clean in the
module range. All 24 function rows are 100.00%; the payload copy in
`BALLISTIC::ProcessMessage` is a five-float loop (`for (int i = 0; i < 5; ++i)
m_value[i] = *cursor.floats++;`), which `/Oi` lowers to `rep movsd` with the
reference instruction schedule (a `memcpy` call left a three-instruction
scheduler tie-break). `BALLISTIC::Execute` uses the shared `CVECTOR` operators for the
position/collision/normal vectors, `out = normal` for the trace output update,
and a direct `m_maxRange` numerator in the range clamp.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented 24/24 (raw sum 24.000000, effective sum 24.000000; 0 rows below 100) |
| `datacmp --all` | 2 variables, 0 issues (`g_textures` MATCH, `g_resource` MATCH) |
| `verexp` | empty |
| `vtable` | 4 tables, 100% (`0x10007098`, `0x100070c4`, `0x100070e8`, `0x100070fc`) |
| `.text` | ref `0x578c`, accepted/analysis `0x5770` (0x1c short; accepted and analysis equal) |
| `.rdata` | ref `0x8e2`, accepted `0x8e2` (same size), analysis `0x902` (debug-directory shift) |
| `.data` | ref `0xdf8`, accepted/analysis `0xdc0` (0x38 short; module string block matches bytes and order) |
| `.reloc` | ref `0x676`, ours `0x62e` (0x48 short) |
| toolchain | VS6 **SP3** (`0x0b/8447` module objects, **five** TUs) + RTM `VC98\LIB`, `/ML`, `/GX-`; `CL.EXE` 12.00.8168, `C1`/`C1XX` 12.00.8472, `C2` 12.00.8447, `LINK` 6.00.8447; target flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`; Rich `LIB-DIFF` |
| analysis parity | `.text` `0x5770` on both accepted and analysis builds |
| structure audit | only span in module range `0x10001000..0x1000215f` is `0x100018e9` 3 B `padding` (`8d 49 00`); no `code`/`unclassified` span in range, 0 strong structure-only starts; `blindspots`: `gap-unexplained` 2 (0 with non-padding bytes), 0 strong structure-only starts |

## Inventory

`ref_inventory`: 142 bodies, **21 module**, 119 library, **2 unknown**; export
`0x10001290` (`?CreateEntity@@YAPAVEntity@@PAD@Z`, takes a `char *` argument and
ignores it). The module code is the prefix `0x10001000..0x1000215f`;
`0x10002160` is `??3` (operator delete). Two more real module bodies are hidden
by IDA's classification: `0x10001150` is the `BALLISTIC_TRAIL` constructor
(IDA names it `??0DNameNode@@IAE@XZ` and classes it library by the `?` prefix),
and the two unknowns `0x10001300` / `0x10001320` are the compiler-generated
static initializer and atexit destructor thunk for the module-global
`g_resource`. They are catalogued as `FUNCTION` (the two initializer bodies
without `SYMBOL`, matched by their PDB friendly names), giving **24** real
module bodies. `--check-catalogue` reports no missing module body; its extra
list is exactly these three non-module-classified bodies plus the six LIBRARY
CRT markers.

| ref address | size | body | catalogue symbol | row |
|---|---:|---|---|---:|
| 0x10001000 | 69 | `GAME_ENTITY::GAME_ENTITY` - zero quad/104/value, `m_18=1`, `m_handle=-1` | `??0GAME_ENTITY@@QAE@XZ` (`GAME_ENTITY::GAME_ENTITY`) | 100 |
| 0x10001050 | 8 | Entity `Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEHPAX@Z` (`Entity::Init`) | 100 |
| 0x10001060 | 5 | folded `ret 8` return-0 body | `?Realize@Entity@@UAEJKJ@Z` (`Entity::Realize`) | 100 |
| 0x10001070 | 5 | folded `ret 4` return-0 body | `?ProcessMessage@Entity@@UAEJPAE@Z` (`Entity::ProcessMessage(unsigned char *)`) | 100 |
| 0x10001080 | 5 | Entity `ProcessMessage(dword, dword, dword)` (`xor eax,eax; ret 0Ch`) | `?ProcessMessage@Entity@@UAEJKKK@Z` (`Entity::ProcessMessage(unsigned long, unsigned long, unsigned long)`) | 100 |
| 0x10001090 | 32 | shared Entity/GAME_ENTITY scalar deleting destructor | `??_EGAME_ENTITY@@UAEPAXI@Z` (`Entity::\`scalar deleting destructor'`) | 100 |
| 0x100010b0 | 15 | base `Init`: `m_flags = 0x10; return 1` | `?Init@GAME_ENTITY@@UAEHPAX@Z` (`GAME_ENTITY::Init`) | 100 |
| 0x100010c0 | 68 | base `SetAllValues`: six dwords into `+0x140` | `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z` (`GAME_ENTITY::SetAllValues`) | 100 |
| 0x10001110 | 23 | base `SetValue`: `m_value[index] = value` | `?SetValue@GAME_ENTITY@@UAEKKM@Z` (`GAME_ENTITY::SetValue`) | 100 |
| 0x10001130 | 5 | folded `ret 4` return-0 body (base ProcessMessage/Execute) | `?Execute@GAME_ENTITY@@UAEJK@Z` (`GAME_ENTITY::ProcessMessage`) | 100 |
| 0x10001140 | 8 | base `Realize`: `mov eax,1; ret 8` | `?Realize@GAME_ENTITY@@UAEJKJ@Z` (`GAME_ENTITY::Realize`) | 100 |
| 0x10001150 | 16 | `BALLISTIC_TRAIL::BALLISTIC_TRAIL` - vptr + `m_accum=0` | `??0BALLISTIC_TRAIL@@QAE@XZ` | 100 |
| 0x10001160 | 32 | trail scalar deleting destructor | `??_EBALLISTIC_TRAIL@@UAEPAXI@Z` | 100 |
| 0x10001180 | 7 | trail destructor (vptr store) | `??1BALLISTIC_TRAIL@@UAE@XZ` | 100 |
| 0x10001190 | 255 | `BALLISTIC_TRAIL::Add` - accumulate 50 ms, parity `(total/100)&1`, normalise segment, 4 points | `?Add@BALLISTIC_TRAIL@@QAEXHMMM@Z` | 100 |
| 0x10001290 | 98 | `CreateEntity` - `new 0x2B8`, base/trail/cloud ctors, derived vptr, zero flags | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001300 | 22 | static initializer: zero `g_resource.m_api`, `_atexit($E2)` | compiler initializer (`$E4` module symbol, no `SYMBOL`) | 100 |
| 0x10001320 | 36 | atexit thunk: release `g_textures[4]` through `VAPI::v08`, reset `-1` | `$E2` (name-matched, no `SYMBOL`) | 100 |
| 0x10001350 | 49 | `BALLISTIC` scalar deleting destructor - derived vptr, trail dtor, Entity vptr, delete | `??_GBALLISTIC@@UAEPAXI@Z` | 100 |
| 0x10001390 | 282 | `BALLISTIC::Init` - context 2 service, six cached texture/gantel handles, flags | `?Init@BALLISTIC@@UAEHPAX@Z` (`BALLISTIC::Init`) | 100 |
| 0x100014b0 | 1081 | `BALLISTIC::ProcessMessage` - type 0x0E payload, coordinator/ship queries, ballistic time, switch type | `?ProcessMessage@BALLISTIC@@UAEJPAE@Z` (`BALLISTIC::ProcessMessage`) | 100 |
| 0x10001900 | 961 | `BALLISTIC::Execute` - flight integration, trace, collision event/ground fountain, trail | `?Execute@BALLISTIC@@UAEJK@Z` (`BALLISTIC::Execute`) | 100 |
| 0x10001cd0 | 818 | `BALLISTIC::Realize` - sprite/trail/cloud draw batches and render states | `?Realize@BALLISTIC@@UAEJKJ@Z` (`BALLISTIC::Realize`) | 100 |
| 0x10002010 | 330 | `BALLISTIC_CLOUD::BALLISTIC_CLOUD` - 4 random cloud records (position + 3x3 matrix) | `??0BALLISTIC_CLOUD@@QAE@XZ` | 100 |

Five translation units (`0x0b/8447` x5): `a_base.cpp` (`GAME_ENTITY`),
`b_trail.cpp` (`BALLISTIC_TRAIL`), `c_ballistic.cpp` (`BALLISTIC`, export,
globals and static resource), `d_cloud.cpp` (`BALLISTIC_CLOUD`) and
`e_extra.cpp` (empty; keeps the module-object count at five).

Four tables (all 100%), marked on their real starts although IDA merges the first
three into a 21-slot super-table:

- `0x10007098` **GAME_ENTITY**, 11 slots (Entity's 9 plus SetValue/SetAllValues).
- `0x100070c4` **Entity**, 9 slots.
- `0x100070e8` **BALLISTIC_TRAIL**, 1 slot (scalar deleting destructor).
- `0x100070fc` **BALLISTIC**, 11 slots.

## Object layout (0x2B8)

`GAME_ENTITY` (0x158 bytes, same shape as the other 11-slot bases):

```
+0x004 m_id / +0x008 m_8 / +0x00C m_flags / +0x010 m_handle
+0x014 m_14 / +0x018 m_18 / +0x034 m_34 / +0x050 m_50 (ship logic pointer)
+0x084 m_quad[16] (0x40), +0x104 m_104[3], +0x110 m_110[3], +0x11C m_11C[3]
+0x134 m_134 (float model scale)
+0x140 m_value[6] (0x18): engine SetAllValues/SetValue array; ProcessMessage copies
       payload floats into [0..4], Realize advances angles [3..5]
```

`BALLISTIC` adds after the base:

```
+0x158 VAPI *m_api
+0x15C SERVICE *m_service              context 2: v59(v50(2))
+0x160 long m_160                      trail/shrapnel texture (init -1)
+0x164 long m_164                      base cannonball/cloud texture
+0x168 byte m_168                      draw base sprite
+0x169 byte m_169                      call v26(m_id)
+0x16A byte m_16A                      draw four cloud records
+0x16B byte m_16B                      draw trail and advance trail
+0x16C dword m_16C                     projectile kind 0..3 (or 0xBABA raw)
+0x170 m_170 = power*cos(angle1)       +0x174 = power*sin(angle1)
+0x178 cos(angle2)                     +0x17C sin(angle2)
+0x180 float time accumulator          +0x184 float half-gravity (-4.9 default)
+0x188/0x18C/0x190 initial x/y/z       +0x194 flight time limit
+0x198 float payload +0x2C
+0x19C BALLISTIC_TRAIL m_trail (0x58)  +0x1F4 BALLISTIC_CLOUD m_cloud (0xC0)
+0x2B4 byte m_2B4                      coordinator bit-1 / special texture flag
```

`BALLISTIC_TRAIL` (0x58): `+0 vptr`, `+0x04 int m_accum`, `+0x08 int m_total`,
`+0x0C/10/14 prev x/y/z`, `+0x18/1C/20 normalized delta`, `+0x24..0x50` four
`CVECTOR` points (`m_points[4]`), `+0x54 int m_frameParity`.

`BALLISTIC_CLOUD` (0xC0): four `BALLISTIC_CLOUD_RECORD` (0x30 each):
`pos[3]` at `+0x00` and `matrix[9]` at `+0x0C` (the module draws only `pos`;
the matrix is initialised by the ctor and not read by the module).

## Interface slots

| offset | slot | use |
|---|---|---|
| API 0x18 | v06 | `v06(1, "gantel.cff")` model handle |
| API 0x20 | v08 | release texture handle at atexit (`g_resource` dtor) |
| API 0x8C | v35? | not used; Realize uses SERVICE 0x6C |
| API 0xA0 | v40 | resolve handle to entity |
| API 0xA8 | v42 | lookup by name: `("coordinator","coordinator")`, `("fountain",0)` |
| API 0xB4 | event (cdecl) | `(api, 0x0C, 0, (word)m_id, 0)` cleanup/remove |
| API 0xB8 | event (cdecl) | `(api, cmd, target, id, fmt, ...)` collision and fountain events |
| API 0xC8 | v50 | context kind 2 |
| API 0xEC | v59 | context object -> `SERVICE *` |
| SERVICE 0x18 | v06 | texture handles: cannonball.tf, bl_plsm.tf, shrapnel.tf, bl_shrp.tf, fire.tf |
| SERVICE 0x2C | v11 | sprite `(x, y, z, alpha, texture, 1.0f, a, b, frame)` |
| SERVICE 0x4C | v19 | `(handle, m_11C, m_110)` returns double -> `m_134` |
| SERVICE 0x68 | v26 | `v26(m_id)` when `m_169` |
| SERVICE 0x6C | v27 | `v27(state, value)` render states |
| SERVICE 0x80 | v32 | trace `(oldPos, pos, &hitId, &hitFlag, &hitParam, out, 0x1B, {m_34,-1})`, returns fraction in ST0; `out[0..2]` normal |
| COORD 0x2C | GetFloat(5) | half-gravity `* -0.5f` (default `-4.9f`) |
| COORD 0x34 | GetInt(13) | bit1 -> `m_2B4`; bit 0x40 -> `m_198 = 0` |

Ship logic reached from `v40(head.command)` at entity `+0x50` (`GAME_ENTITY::m_owner`,
typed `PLAYER *`): `m_profile.m_isPlayer` (`+0x1C4`) == 1 gates the coordinator
bit-1 query; `m_ship.m_cannonType` (`+0x534`, the first dword of
`PLAYER_SHIP::m_ammoName`) is a 4-char code compared as a dword
(`0x6E6E6143 "Cann"` -> kind 0, `0x70617247 "Grap"` -> 1, `0x70696E4B "Knip"`
-> 2, `0x626D6F42 "Bomb"` -> 3).

## Behaviour

- **Base**: standard 11-slot base; ctor zeroes quad/104/value, sets `m_18=1`
  and `m_handle=-1`; `Init` sets `m_flags=0x10`; `SetAllValues`/`SetValue` fill
  `m_value`; `ProcessMessage`/`Execute` return 0 (folded); `Realize` returns 1.
- **Trail**: ctor sets vptr and `m_accum=0`; destructor empty vptr store;
  `Add(delta,x,y,z)` adds delta to `m_total`, sets
  `m_frameParity = (m_total / 100) & 1`, adds delta to `m_accum`; when
  `m_accum >= 50` it stores the old-current delta and position, clears the
  accumulator, computes `len2 = dx*dx+dy*dy+dz*dz`, returns early if `len2 == 0`,
  else scales the delta by `1/sqrt(len2)`. Then fills four points at
  `0.01 + 0.005*i` times the delta added to `(x,y,z)`.
- **Cloud ctor**: four records; per record:
  `r = (rand()*0.000021362304f + 0.3f) * 0.01f`, angles
  `a = rand()*0.0001917476f`, `b = rand()*0.0001917476f`,
  `pos = (cos(a)*r*cos(b), sin(b)*r, sin(a)*r*cos(b))`; then
  `flags = rand()`, `a1 = rand()*0.000028762142f + 0.1f`,
  `a2 = rand()*0.000028762142f + 0.1f`, negated by flags bits 1/2; matrix
  `[c2*c1, 0, s2*c1, -c2*s1, 0, -s2*s1, 0, 0, 0]`. Source form:
  records accessed directly as `m_records[i]` (a local record pointer hoists
  the zero stores before `add esi,0x30`), and the dead spherical azimuth local
  is reused for the first rotation angle; both are needed for the reference
  stack-slot order and store interleaving.
- **Init**: stores `m_api`, null returns 0; gets context-2 `SERVICE`; sets
  `m_flags=0x13`, `m_18=0`, `m_160=-1`, `m_16C=0`; caches `g_textures[0..3]`
  through the service (`cannonball.tf`, `bl_plsm.tf`, `shrapnel.tf`,
  `bl_shrp.tf`), `g_textures[4]` through `m_api->v06(1,"gantel.cff")` and
  records `g_resource.m_api = m_api` when first loaded, and `g_textures[5]`
  (`fire.tf`). No null checks on the service/handles. Returns 1.
- **Static resource**: `g_textures` is `long[6]` initialised to -1 at
  `0x10008030`; `g_resource` is a one-pointer object at `0x10008874`. Its inline
  ctor/dtor are inlined by `/Ob2` into the compiler's static initializer
  (`0x10001300`) and atexit thunk (`0x10001320`); the thunk releases
  `g_textures[4]` with `VAPI::v08` and resets it to -1.
- **CreateEntity**: `new 0x2B8`; base ctor, trail ctor at `+0x19C`, cloud ctor
  at `+0x1F4`, stores BALLISTIC vtable, zeroes `+0x168,+0x169,+0x16B,+0x16A,
  +0x2B4` in that reference order. Null returns 0.
- **Destructor**: scalar deleting destructor sets BALLISTIC vtable, destroys
  the trail member (sets trail vtable), sets Entity vtable, deletes when bit 0.
- **ProcessMessage**: null returns 0; copies the head. For type `0x0E`:
  `m_34 = reserved`; copies five floats from `+0x14` into `m_value[0..4]`;
  `power = *(float*)(+0x28)`, `m_198 = *(float*)(+0x2C)`, `m_180=0`; resolves
  coordinator via `v42("coordinator","coordinator")`/`v40`; `m_184 =
  coord ? GetFloat(5)*-0.5f : -4.9f`; snapshots `m_188/18C/190 = m_value[0..2]`;
  stores `m_178=cos(m_value[4])`, `m_17C=sin(...)`, `m_170=cos(m_value[3])`,
  `m_174=sin(...)`. Resolves `v40(head.command)`, stores `m_50=0` then
  `entity->m_50`; maps the ship code to `m_16C`; if `ship->m_1C4==1 && coord`
  sets `m_2B4 = (GetInt(13)>>1)&1`; if `coord && (GetInt(13)&0x40)` sets
  `m_198=0`; computes the flight-time limit
  `m_194 = (sqrt(-m_184*m_18C*m_170*m_170*4/(power*power) +
  (m_174*m_170)^2) + m_174*m_170) / ((-m_184 + -m_184)/(power*power))` and
  scales `m_170 *= power`, `m_174 *= power`. Switch `m_16C`:
  0 -> `m_168=1`, texture `g_textures[0]` or (if `m_2B4`) `g_textures[1]`,
  `m_2B4=1`, `m_198*=100`, `m_10=-1`;
  1 -> `m_16A=1`, `m_160 = g_textures[2]` or `g_textures[3]` with
  `m_2B4=1/m_198*=100`, `m_10=-1`;
  2 -> `m_169=1`, `m_handle=g_textures[4]` (no -1 reset);
  3 -> `m_168=m_16B=1`, `g_textures[0]` (or if `m_2B4`: `m_198*=100`,
  `m_164=m_service->v06("bl_plsm.tf")`, `m_2B4=1`), `m_160=g_textures[5]`,
  `m_10=-1`; default returns 0. Then if `m_handle != -1` calls
  `m_service->v19(m_handle,m_11C,m_110)` into `m_134`, else `m_134=0.4f`;
  if `m_16B` calls `m_trail.Add(1000,m_value[0..2])` twice; `m_18=1`; returns
  1. Type `0xBABA`: `m_16C = reserved`, returns 1; other types return 1.
- **Execute**: `dt = delta * 0.0005f`; `m_180 += dt`; `m_value[3] += dt*10`,
  `[4] += dt*13`, `[5] += dt*19`; `v4 = m_180*m_170` clamped to `m_194`
  (clamp also stores `m_180 = v4/m_170`); new position
  `x = v4*m_17C + m_188`, `y = (m_184*m_180 + m_174)*m_180 + m_18C`,
  `z = v4*m_178 + m_190`; old position is `m_value[0..2]`. Calls
  `v32(&oldPos,&pos,&hitId,&hitFlag,&hitParam,out,0x1B,{m_34,-1})`. If
  `frac <= 1`: resolve hit via `v40(hitId)`, if byte `+0x0C & 0x40` set
  `hitFlag=-1`; computes collision point `(pos-old)*frac+old` and normal
  `(old-pos)/len`; emits event 0xB8 `(api, 25, hitId, m_id,
  "l_fff_l_ff_fff_l_lf", hitFlag, double col x/y/z, hitParam, 0.0, 0.0, double
  normal x/y/z, m_16C, m_id, double m_198)`; if it returns 0 sets
  `m_handle=-1`, emits 0xB4 cleanup event and returns 1. Then if
  `pos.y <= 0.001f`: `m_18=0`, emits nested event 0xB8
  `(api,0x0E, v42("fountain",0), 0, "ff", double pos.x, double pos.z)` (the
  nested `v42` is evaluated inside the event argument list, reproducing the
  reference push order and `.data` string order `"ff"` before `"fountain"`),
  sets `m_handle=-1`, emits 0xB4 cleanup and returns 1; otherwise stores
  `pos` to `m_value[0..2]`, calls `m_trail.Add(delta,pos)` when `m_16B` and
  returns 1.
- **Realize**: exact reference states/calls. When `m_168`: states
  `(0x0F,0)/(0x1B,1)/(0x13,2)/(0x14,4)` if `m_2B4` else `(0x0F,1)/(0x1B,0)`,
  then `(0x0E,0)/(0x07,1)`, `v11(m_value[0..2],0.015f,m_164,1.0f,1,1,0)`,
  restore `(0x0F,0)/(0x1B,0)/(0x0E,1)/(0x07,1)`. If `m_169`:
  `v26(m_id)`. If `m_16B`: states `(0x0F,0)/(0x1B,1)/(0x13,5)/(0x14,2)/
  (0x0E,0)/(0x07,1)`, four points `v11(point, alpha=0.028f-0.0056*i,
  m_160,1.0f,4,4,m_frameParity+i+5)` (constant `0.0056000003f` is the reference
  ULP), restore `(0x1B,0)/(0x0E,1)/(0x07,1)`. If `m_16A`: same initial state
  selection, then four cloud records `v11(m_value+record.pos,0.03f,m_160,
  1.0f,1,1,0)`, restore `(0x0F,0)/(0x1B,0)/(0x0E,1)/(0x07,1)`. Returns 0.

## Data and toolchain

Reference `.data` module string block at `0x10008030`: 24 bytes of six `-1`
handles then `cannonball.tf`, `bl_plsm.tf`, `shrapnel.tf`, `bl_shrp.tf`,
`gantel.cff`, `fire.tf`, `coordinator` x2, `bl_plsm.tf`, the event format
`l_fff_l_ff_fff_l_lf`, `ff`, `fountain`. Our accepted `.data` reproduces that
block/order and all duplicates (target flags avoid `/Gf` string pooling); total
`.data` is `0xdc0` against reference `0xdf8` (0x38 shorter from missing CRT
objects). `GLOBAL` markers are `long g_textures[6]` at `0x10008030` and
`BALLISTIC_RESOURCE g_resource` at `0x10008874`; both MATCH. `.rdata` accepted
size equals reference (`0x8e2`); analysis is `0x902` due the debug directory.
Rich is `LIB-DIFF`: our five module objects `0x0b/8447` match the reference's
five (`0x0b/8447` x5), and the reference-only entry is product 12 build 7291
x1 (`0x0c1c7b`), with the same CRT-closure count differences seen on other
targets (`0x10000` 43/39, `0x0a1fe8` 46/43, `0x0e1c83` 11/9). The fingerprint
is `LIB-DIFF`, not `MISMATCH`. Toolchain: CL 12.00.8168, C1/C1XX 12.00.8472,
C2 12.00.8447, LINK 6.00.8447, RTM `VC98\LIB`, `/ML /GX-`; target flags
`/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`.

## Residues

1. **No open acceptance rows.** `BALLISTIC::ProcessMessage` (1081-byte
   reference body) matches at 100.00%: the five payload floats are copied
   with a loop over `*cursor.floats++`, which VC6 `/Oi` expands to the
   reference `rep movsd` sequence and schedule. Expressing the same copy as a
   `memcpy` produced a three-instruction scheduler tie-break in the
   `0x1503..0x154c` block (`m_flightTime = 0`, the power stack spill and the
   first `FindEntityByName` push); the loop form reproduces the reference
   ordering exactly.
2. **Diagnostics outside acceptance.** `.text` is `0x5770` against reference
   `0x578c` (0x1c short), `.reloc` `0x62e` against `0x676`, and `.data`
   `0xdc0` against `0xdf8`; `.rdata` accepted size matches (`0x8e2`). The
   `LIB-DIFF` Rich closure (missing product 12 build 7291 object and fewer CRT
   objects) is the usual library-closure residue; all five module objects
   match. Folded Entity stub names for this link order are
   `?Realize@Entity@@UAEJKJ@Z` (0x10001060), `?ProcessMessage@Entity@@UAEJPAE@Z`
   (0x10001070), `?ProcessMessage@Entity@@UAEJKKK@Z` (0x10001080),
   `??_EGAME_ENTITY@@UAEPAXI@Z` (0x10001090, shared scalar deleting destructor),
   `?Execute@GAME_ENTITY@@UAEJK@Z` (0x10001130) and
   `?Realize@GAME_ENTITY@@UAEJKJ@Z` (0x10001140); the catalogue uses
   those PDB names. Explicit `virtual ~BALLISTIC()` adds the reference's
   derived-vptr store to the 49-byte scalar deleting destructor while the
   outlined destructor body is dropped by `/OPT:REF`, and changes the folded
   survivor names as listed.

## Audit

`blindspots --module BALLISTIC`: 142 reference procedures, 30 annotated at
start, 0 interior-only, 0 documented-unannotated, 112 blind (all CRT/library at
or after `0x10002160`), `gap-unexplained` 2 (**0 with non-padding bytes**),
0 strong structure-only starts, 1 outside-IDA start (0 strong, CRT
`0x1000561f`), Ghidra 112 procedures / 112 same-start / 30 IDA-only / 0
Ghidra-only. `structure_audit --module BALLISTIC`: module range
`0x10001000..0x1000215f` contains only the 3-byte `padding` span at
`0x100018e9` (`8d 49 00`); no `code` or `unclassified` span and no strong
structure-only start. Outside-IDA starts are `0x100018ec` (the ProcessMessage
jump table, data/reloc), `0x1000561f` (CRT); the only `code` span is CRT
`0x100063f9` (27 B). Global class totals: `padding=125B/23s`, `data=62B/2s`,
`code=27B/1s`, `unclassified=2392B/8s` (all outside the module range). All 24
module bodies carry markers on their real starts; `0x100018ec` is the
ProcessMessage jump table, not a body.

## Missing CRT code closure restored (2026-12-18)

The reference's discarded closure member(s) `__allmul` (`llmul.obj`), `__stricmp` (`stricmp.obj`) were missing from our
`.text`. `tools/recon/targets.json` now passes the corresponding
`/INCLUDE:` linker flag(s), so LINK pulls the exact `LIBC.LIB` members without
changing module code. `.text` is now `0x5770` accepted/analysis vs ref
`0x578c`; the missing-member scan reports no reference code member absent from
ours; imports are unchanged.
ICF folded survivor names shifted with the new library members; catalogue marker 0x10001070 `?ProcessMessage@Entity` -> `?LoadState@Entity`; reccmp row counts/accuracy and vtable match are restored.

- The trail points and local point pointer use the original common
  `CVECTOR` (`COMMON_H/cvector.h`).

## Style-rule audit (BALLISTIC)

- Tree state: branch `main`, HEAD `5d6164e5`; unstaged batch S-4 edits (SM-10).
- Scanner: `python tools\recon\style_rules_scan.py --module BALLISTIC --include-exempt --json %TEMP%\opencode\style-audit-after-s4.json`
- Summary: before candidate=1 (r8 1) -> after candidate=0; fixed 1, retained documented exceptions 0. Final global scan candidate 413; BALLISTIC candidate 0.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-7 | 0 | 0 | - | - |
| 8 magic/capacity | 1 | 1 | fixed 1 | `BALLISTIC.h:15` `BALLISTIC_CLOUD_POSITION_AXIS_COUNT 3`; `:48` `pos[...]`; `matrix[9]` at `:49` confirmed fixed 3x3 rotation layout (`notes/BALLISTIC.md:126`) unchanged |

- Retained exceptions: none.
- Original-engine bug references: #267-#269 preserved; GOG patches: none.
- Cross-module checks: `BALLISTIC.h` changed, included only by BALLISTIC sources; only BALLISTIC rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x5770` bytes on both sides.
  - reccmp --nolib: 24/24 implemented, Accuracy/Progress 100.00% (all rows exact; equal baseline).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 4/4 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: none.

## Original bug fixes (2027-01-02)

- #267: `BALLISTIC_TRAIL` constructor now initializes total, previous position, delta, points, and frame parity.
- #268: `Init` checks layer-2 service for null before dereferencing it and returns failure.
- #269: `ProcessMessage` guards zero `power * power` before the range formula and yields zero range/speeds instead of inf/NaN.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
