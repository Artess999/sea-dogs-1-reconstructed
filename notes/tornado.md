# Tornado - wind-driven particle veil and smoke mesh entity

Status: **CLOSED** (2026-12-17). **27/27** catalogued module bodies implemented
and matched, `reccmp --nolib` Accuracy **100.00%** / Progress **100.00%**,
`datacmp` 2 variables / 0 issues (`g_tornadoTex`, `g_smokeTex`), `verexp`
empty, all four vtables 100%, Rich `COMPILER-MATCH`, PE audit clean in the
module range. All 27 rows are raw exact (including
`TORNADO_SMOKE::TORNADO_SMOKE`, `TORNADO_SMOKE::Update`, and `TORNADO::Init`),
so the raw and effective scores are both 100.00 / 100.00.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented 27/27 (raw sum 27.000000; effective sum 27.000000; 0 rows below 100) |
| `datacmp --all` | 2 variables, 0 issues (`g_tornadoTex`, `g_smokeTex` MATCH) |
| `verexp` | empty |
| `vtable` | 4 tables, 100% (`0x100090a0`, `0x100090cc`, `0x100090f0`, `0x100091a8`) |
| `.text` | ref `0x7002`, accepted/analysis `0x7002` (equal; `.text` parity between accepted and analysis confirmed) |
| `.rdata` | ref `0xa8d`, accepted `0xa7d` (0x10 short) |
| `.data` | ref `0x1080`, accepted `0x1080` (same size; module strings and globals in the reference order and bytes) |
| `.reloc` | ref `0x7fc`, ours `0x7fc` (equal) |
| toolchain | VS6 **SP3** (`0x0b/8447` module objects, **four** TUs) + RTM `VC98\LIB`, `/ML`, `/GX-`; `CL.EXE` **12.00.8168**, `C1`/`C1XX` **12.00.8472**, `C2` **12.00.8447**, `LINK` **6.00.8447**; target flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow`; Rich identical including counts, `COMPILER-MATCH` |
| analysis parity | `.text` `0x7002` on both accepted and analysis builds |
| structure audit | no unexplained span in the module range `0x10001000..0x10001ff5`; every unexplained span starts at `0x100020c9` or above (CRT range). `blindspots`: `gap-unexplained` 3 (0 non-padding bytes), 0 strong structure-only starts, 1 outside-IDA start (0 strong) |

## Inventory

`ref_inventory`: 235 bodies, **26 module**, 209 library, **0 unknown**; export
`0x100019e0` (`?CreateEntity@@YAPAVEntity@@XZ`). The real module code is the
prefix `0x10001000..0x10001ff5`; `0x10002000` is `??3` (operator delete). IDA
merged `CreateEntity` (0x100019e0) with the out-of-line constructor body at
`0x10001a00` (a `jmp` over the null-return path and five alignment NOPs), so
the catalogue splits the body into two `FUNCTION` rows; with that split there
are **27** real module functions. The `_srand` body at `0x1000205b` is also a
module row (IDA left it as `sub_1000205B`, like `Fish`'s `_srand`).

| ref address | size | body (report row) | catalogue symbol | row |
|---|---:|---|---|---:|
| 0x10001000 | 69 | `GAME_ENTITY::GAME_ENTITY` - zero quad/values, `m_18=1`, `m_10=-1` | `??0GAME_ENTITY@@QAE@XZ` | 100 |
| 0x10001050 | 8 | `Entity::Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x10001060 | 5 | `Entity::Realize`, folded `ret 8` zero body | `?CreateState@Entity@@UAEKKK@Z` | 100 |
| 0x10001070 | 5 | `Entity::ProcessMessage(unsigned char *)`, folded `ret 4` zero body | `?ProcessMessage@Entity@@UAEJPAE@Z` | 100 |
| 0x10001080 | 5 | `Entity::ProcessMessage(dword,dword,dword)` (`xor eax,eax; ret 0Ch`) | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x10001090 | 32 | shared `Entity` scalar deleting destructor | `??_EGAME_ENTITY@@UAEPAXI@Z` | 100 |
| 0x100010b0 | 15 | `GAME_ENTITY::Init`: `m_0C = 0x10; return 1` | `?Init@GAME_ENTITY@@UAEHPAX@Z` | 100 |
| 0x100010c0 | 68 | `GAME_ENTITY::SetAllValues` (`Set6`): six stores to `+0x140` | `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z` | 100 |
| 0x10001110 | 23 | `GAME_ENTITY::SetValue`: `m_value[index] = value` | `?SetValue@GAME_ENTITY@@UAEKKM@Z` | 100 |
| 0x10001130 | 5 | `GAME_ENTITY::ProcessMessage` (folded `ret 4`, zero body) | `?Execute@GAME_ENTITY@@UAEJK@Z` | 100 |
| 0x10001140 | 8 | `GAME_ENTITY::Realize`: `mov eax,1; ret 8` | `?Realize@GAME_ENTITY@@UAEJKJ@Z` | 100 |
| 0x10001150 | 44 | `TORNADO_PARTICLES::TORNADO_PARTICLES` - vptr, 256 ages `3.0`, timer `16.0` | `??0TORNADO_PARTICLES@@QAE@XZ` | 100 |
| 0x10001180 | 30 | particle scalar deleting destructor | `??_GTORNADO_PARTICLES@@UAEPAXI@Z` | 100 |
| 0x100011a0 | 7 | particle destructor (vptr store) | `??1TORNADO_PARTICLES@@UAE@XZ` | 100 |
| 0x100011b0 | 545 | `TORNADO_PARTICLES::Update` - integrate/reset 256 records, emit 0x20-byte draw records | `?Update@TORNADO_PARTICLES@@QAEXMMM@Z` | 100 |
| 0x100013e0 | 604 | `TORNADO_SMOKE::TORNADO_SMOKE` - 17 rings, 24 radials, 23x16 cell mesh, descriptor, 7 randoms | `??0TORNADO_SMOKE@@QAE@H@Z` | 100 |
| 0x10001640 | 925 | `TORNADO_SMOKE::Update` - scroll/angle state, 17 ring scales, 24x17 vertices | `?Update@TORNADO_SMOKE@@QAEXM@Z` | 100 |
| 0x100019e0 | 27 | `CreateEntity`: `new 0x3D88`, null check, tail-jump to ctor | `?CreateEntity@@YAPAVEntity@@XZ` | 100 |
| 0x10001a00 | 28 | `TORNADO::TORNADO`: base ctor, particle ctor, derived vptr | `??0TORNADO@@QAE@XZ` | 100 |
| 0x10001a20 | 30 | Tornado scalar deleting destructor | `??_ETORNADO@@UAEPAXI@Z` | 100 |
| 0x10001a40 | 28 | `TORNADO::~TORNADO` - own vptr, particle vptr, Entity vptr | `??1TORNADO@@UAE@XZ` | 100 |
| 0x10001a60 | 379 | `TORNADO::Init` - contexts 2/3, coordinator, two textures, smoke object, wind, position | `?Init@TORNADO@@UAEHPAX@Z` | 100 |
| 0x10001be0 | 119 | `TORNADO::ResetWind` - random angle/speed, timer 100..355 | `?ResetWind@TORNADO@@QAEXXZ` | 100 |
| 0x10001c60 | 79 | `TORNADO::ProcessMessage` - type 0x0E sets smoke angles from coordinator 4 | `?ProcessMessage@TORNADO@@UAEJPAE@Z` | 100 |
| 0x10001cb0 | 614 | `TORNADO::Execute` - wind drift, smoke/particle update, ship proximity event, coordinator positions | `?Execute@TORNADO@@UAEJK@Z` | 100 |
| 0x10001f20 | 213 | `TORNADO::Realize` - states, smoke mesh, particle draw, restore states | `?Realize@TORNADO@@UAEJKJ@Z` | 100 |
| 0x1000205b | 10 | CRT `_srand` wrapper | `_srand` | 100 |

Four translation units (`0x0b/8447` x4): `BASE.cpp` (GAME_ENTITY),
`PARTICLE.cpp` (TORNADO_PARTICLES), `SMOKE.cpp` (TORNADO_SMOKE) and
`TORNADO.cpp` (derived TORNADO, export and the two globals). The four tables:

- `0x100090a0` **GAME_ENTITY**, 11 slots (Entity's 9 plus SetValue/SetAllValues).
- `0x100090cc` **Entity**, 9 slots.
- `0x100090f0` **TORNADO_PARTICLES**, 1 slot (scalar deleting destructor).
- `0x100091a8` **TORNADO**, 11 slots.

## Object layouts

`GAME_ENTITY` is the same 0x158-byte base as SHADER/L_FLARE/SPYGLASS:
`+0x004..+0x020` fields, `+0x084` `m_quad[16]`, `+0x104` `m_104[3]`,
`+0x140` `m_value[6]` (the SetValue/Set6 array; `m_value[0..2]` hold the
Tornado position x/y/z).

`TORNADO` (0x3D88 bytes):

```
+0x000  vptr (GAME_ENTITY before the derived ctor)
+0x004  GAME_ENTITY fields, including m_value[6] at +0x140 (position x,y,z)
+0x158  VAPI *m_api
+0x15C  SERVICE *m_renderer          context 2: v59(v50(2))
+0x160  SOUND_API *m_soundService          context 3: v59(v50(3))
+0x164  COORDINATOR *m_coordinator       v40(v42("coordinator", "coordinator"))
+0x168  TORNADO_SMOKE *m_smoke       new 0x83B0
+0x16C  TORNADO_PARTICLES m_particles 0x3C0C bytes
+0x3D78 float m_windX
+0x3D7C float m_windZ
+0x3D80 dword m_accumMs
+0x3D84 float m_windTimer
```

`TORNADO_PARTICLES` (0x3C0C bytes): vptr at +0; 256 render records of 0x20
at +0x004 (`f00`, x, f08, z, size, f14, color=0xFFFFFF, index); 256 state
records of 0x1C at +0x2004 (`a..g`, where `g` is the age initialized to 3.0 by
the constructor); timer `+0x3C04` (16.0); active count `+0x3C08`.

`TORNADO_SMOKE` (0x83B0 bytes, no vptr): 17 ring records of 0x10 at +0x000;
24 radial records of 0x1C at +0x110; 0x1200 gap to +0x15B0; 24 blocks of 17
0x28-byte vertices at +0x15B0; 23x16 cells of 0x20 at +0x5570; mesh descriptor
of 0x1C at +0x8370 (`0, &m_vertices[0][0], m_cells, 0x198, 0x2E0, 0, 0`);
nine floats `m_838C..m_83AC` at +0x838C..+0x83AC (the last two hold the
wind offset x/z read by Tornado::Realize).

## Interface slots

| offset | slot | use |
|---|---|---|
| VAPI 0xA0 | v40 | resolve entity handle |
| VAPI 0xA8 | v42 | lookup by name (`"coordinator"`, `"ship"`) |
| VAPI 0xAC | v43 | next ship id in the 500 ms proximity loop |
| VAPI 0xB8 | event | cdecl variadic event: `(api, 0x100, shipId, 0, "f", double)` |
| VAPI 0xC8 | v50 | context kind 2 and 3 |
| VAPI 0xEC | v59 | context object -> `SERVICE *` |
| SERVICE 0x18 | v06 | load `"tornado.tf"` / `"smoke.tf"` |
| SERVICE 0x34 | v13 | submit smoke mesh descriptor (`m_smoke+0x8370`) |
| SERVICE 0x6C | v27 | render state pair |
| SERVICE 0x8C | v35 | set matrix `m_quad` at Tornado+0x84 |
| SERVICE 0xB0 | v44 | draw particles `(0, smokeTex, 4, 4, count, m_vertices)` |
| COORDINATOR 0x3C | GetVec3 | `(index, CVECTOR *)`; Init uses index 3, ProcessMessage index 4 |
| COORDINATOR 0x40 | SetVec3 | `(index, const CVECTOR *)`; Realize ends with indices 3 and 4 |

The event interface at VAPI offset 0xB8 is a cdecl function pointer taking the
api pointer as its first stack argument (same shape as ADDRESS_MAKER/SHADER);
the `f` format receives the squared falloff factor.

## Behaviour

- **GAME_ENTITY**: the standard 11-slot base; ctor zeroes quad/values and
  sets `m_18=1`, `m_10=-1`; Init sets `m_0C=0x10`; SetValue/SetAllValues fill
  `m_value`; base ProcessMessage/Realize return 0 (folded), base Realize
  returns 1.
- **TORNADO_PARTICLES**: ctor sets each state `g=3.0` and timer 16.0. Update
  advances the timer by `delta*3`, clears the active count, and for each of
  256 states integrates `a+=delta*b`, `c+=delta*d`, `e+=delta*f`, `g+=delta`
  while `g<3`; when `g>=3` and timer>=1 it re-seeds `g,a,b,c,d,e,f` from
  `rand()` (constants 4.5777764e-5, 2.7466658e-5, 1.5259255e-5/0.8,
  0.00019175345, 1.5259255e-5/1.5, 3.0518511e-6, and `2*t*t` with
  `t=rand*2.4414809e-5+0.2`). Active states (`g<3`) emit a draw record:
  `v=g/3`, record `0` field=0, x=`sin(c)*a+x`, field8=`e`, z=`cos(c)*a+z`,
  size=`2*sqrt(v)`, f14=0, color=0xFFFFFF, index=`(int)(v*15)`.
- **TORNADO_SMOKE ctor**: builds 17 `{sin(i*0.39269909), cos(...), i*0.0625,
  sin*0.1+1}` rings and copies ring 0's scale into ring 16; 24 radials from
  `t=i*0.043478262` (`pow(t,6)` and `pow(t,0.5)` from `__CIpow`), with radius,
  `(0.25-(t-0.3)^2)*4`, `t*100`, `(1-sqrt(t))*76.5`; 23 rows x 16 cells of
  `{idx-1, idx, idx+16, tex, idx+16, idx, idx+17, tex}` (row starts 1+17k);
  fill the mesh descriptor (`0x198` vertices, `0x2E0` cells) and seven random
  phase fields `rand()*0.00019175345`.
- **TORNADO_SMOKE Update**: wraps the 7 state floats (1.9/s wrap 1, 0.4/s wrap
  20, 0.005/s and 0.0023/s wrap 2pi, cos-driven 0.09/0.073 wrap 2pi,
  `(0.4-rand*2.1362956e-5)*2.1/s` wrap 2pi); sets each ring scale from
  `sin(i*0.39269909 + m_8394*4.05)*0.1+1`; for each radial computes wind
  offsets `sin(t*3.6+m_8394)*c*8` and `sin(t*2.92+m_8398)*c*8` (saved to
  `m_83A8/m_83AC` at i=0) and fills 17 vertices with radial/ring geometry,
  brightness-packed grey colour, back 0xFF000000, tw/th and vertical offsets.
  The colour square uses `fmulp` (written as a float cast of the double
  product) to match the reference x87 stack shape.
- **TORNADO Init**: seeds `srand(GetTickCount() ^ this)`; stores api and
  rejects null; resolves contexts 2 and 3; resolves the coordinator with two
  `"coordinator"` arguments (kept as two separate literals); caches
  `"tornado.tf"` / `"smoke.tf"` in the two globals when still -1; allocates
  `new TORNADO_SMOKE(g_tornadoTex)`; calls ResetWind; clears `m_accumMs`;
  copies coordinator index 3 into `m_value[0..2]`; sets `m_0C=0x11`.
- **ResetWind**: `angle=rand()*0.00019175345`,
  `speed=rand()*0.000018311106+0.4`; wind x/z `sin/cos(angle)*speed`;
  timer `(rand()&0xFF)+100.0`.
- **ProcessMessage**: only type 0x0E: coordinator index 4 writes
  `m_smoke->m_8394`, `m_8398`, `m_83A4`; returns 0.
- **Execute**: `dt=delta*0.001`; advances `m_windTimer` and resets wind when
  negative; integrates `m_value[0]`/`m_value[2]` by wind; updates smoke; updates
  particles at `smoke wind + position`; accumulates ms and every >500 ms walks
  `"ship"` entities via v42/v43/v40, computes horizontal distance to
  ship-smoke-tornado, radius `(ship[0x124]+ship[0x11C])/2`, and if inside
  radius+40 sends event `(0x100, id, 0, "f", pow(factor,2))` with the falloff
  factor; finally copies position into a local and calls coordinator slots
  0x40 with indices 3 and 4. Returns 0.
- **Realize**: sets matrix via renderer v35, states `0x16/1, 0x0E/0, 0x1B/1,
  0x13/2, 0x14/2`, submits `&smoke->mesh` via v13, draws particles via v44
  with smoke texture, restores `0x1B/0`, `0x16/3`, `0x0E/1`; returns 0.
- **CreateEntity/TORNADO ctor/destructor**: `new 0x3D88`, base ctor, particle
  ctor, Tornado vtable; destructor writes Tornado vtable, destroys the
  particle member (vptr store), then writes the Entity vtable; scalar deleting
  destructor calls the destructor and deletes when bit 0 is set.

## Flags, toolchain and string pooling

The reference `.data` contains **two separate** `"coordinator"` string blocks
(then `"tornado.tf"`, `"smoke.tf"`, `"ship"`, `"f"`), followed by the two
static texture-handle globals at `0x1000a030`/`0x1000a034`. `/O2` on the
installed compiler enables `/Gf` string pooling and collapses the two
`"coordinator"` literals, shrinking `.data` by 0x20. The target therefore uses
`/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` (the explicit no-`/Gf` set with the
cross-function aliasing flag used by sibling modules), which keeps the
duplicate literal and reproduces `.data` `0x1080` bytes and the reference
order/bytes exactly.

`/Ow` also closes the raw `TORNADO::Init` schedule: with the flag, VC6
schedules the `m_accumMs = 0` store after the coordinator call's argument
pushes and vtable load (`push eax; push 3; mov edx,[ecx]; mov [esi+3D80h],0;
call [edx+3Ch]`), exactly as the reference. Without it the store is placed
before the pushes while every other instruction in the function and all other
module rows remain unchanged.

The reference toolchain is SP3: `CL.EXE` 12.00.8168, `C1`/`C1XX` 12.00.8472,
`C2` 12.00.8447 and LINK 6.00.8447, with the RTM `VC98\LIB` and `/ML /GX-`.
The local `VC98\BIN\CL.EXE` was 12.00.8804; pointing the environment at the
`vc6-sp3/VC98/BIN` copy restores the reference front end (CL 12.00.8168).
Rich is identical including counts (`COMPILER-MATCH`), 4 module objects
(`0x0b/8447` x4). The `fmulp` shape in the smoke update came from the
double-cast expression shape described above; the CL 8168 front end is the
reference one regardless.

## Residues

No open rows. All 27 module bodies are raw exact; `TORNADO::Init`'s
store/call schedule is reproduced by `/Ow` (see "Flags, toolchain and string
pooling").

`TORNADO_SMOKE::TORNADO_SMOKE` closed at 100.00 (2026-12-17, 604-byte
reference body): expressing the inner cells as a normal nested
`for (int j = 0; j < 16; j++, k++)` loop with `row + j` expressions (instead
of a `do/while` over a combined `idx` counter) gives VC6 distinct source
terms for the cell fields, so it emits the reference-exact
`lea edx,[ecx+0x11]` for `f18` instead of folding to `inc edx`. The flat cell
index `m_cells[k]` and `p = m_cells` alias for the descriptor preserve the
reference nested row/vertex pointers, `ebx`/`esi` roles, descriptor tail and
all 8 fields. No artificial reference/address-taken local is used.

`TORNADO_SMOKE::Update` closed at 100.00 (2026-12-17, 925 bytes): it uses a
flat vertex index `k` into `m_vertices` (`m_vertices[24 * 17]`, same flat
layout pattern as `m_cells[23 * 16]`) with `k++` in the inner loop header,
and keeps `float radius = m_radial[i].radius;` before the `z` store. That
reproduces the reference's nested row/vertex pointer split (outer row pointer
biased to `this+0x15D4` / field `back`, outer stride `0x2A8`, inner stride
`0x28`), the `add ebx,0x10` / `add esi,0x28` order, and the `fld [eax];
fmul [ebx-0x10]` operand order for `z`.

## Audit

`blindspots --module Tornado`: 233 reference procedures, 33 annotated at start
(0 interior only), `gap-unexplained` 3 (0 with non-padding bytes), 0 strong
structure-only starts, 1 outside-IDA start (0 strong), Ghidra 144 / 142
same-start. `structure_audit --module Tornado`: no unexplained span in the
module range `0x10001000..0x10001ff5`; the first unexplained span is
`0x100020c9` (CRT) and the four `code` spans are all in the CRT range. The
`0x10001a00` constructor start is catalogued explicitly (IDA merged it into
`CreateEntity` via the tail `jmp`).

## Gotchas

- **IDA merged the constructor into `CreateEntity`.** The tail `jmp` over the
  null-return path lands on `0x10001a00`; with the constructor defined
  out-of-line the compiler emits the same 27-byte `CreateEntity` and the
  separate `??0TORNADO@@QAE@XZ` body. The catalogue has both rows (27 instead
  of the inventory's 26 module bodies).
- **Target flags must avoid `/Gf`** to keep the two `"coordinator"` literals
  separate (see above); `datacmp` then reports both globals MATCH and `.data`
  equals `0x1080` in size and bytes.
- **`_srand` is catalogued as a module row** at `0x1000205b`; `srand(...)`
  in `TORNADO::Init` links the CRT helper there.
- **Entity/GAME_ENTITY stub names** in the current report/PDB are
  `Entity::ProcessMessage(unsigned char *)` (`?ProcessMessage@Entity@@UAEJPAE@Z`)
  at 0x10001070, `Entity::ProcessMessage(dword,dword,dword)`
  (`?ProcessMessage@Entity@@UAEJKKK@Z`) at 0x10001080, `Entity::Realize`
  (`?CreateState@Entity@@UAEKKK@Z` marker) at 0x10001060, `Entity::Init`
  (`?Init@Entity@@UAEHPAX@Z`) at 0x10001050, and
  `?Execute@GAME_ENTITY@@UAEJK@Z` / `?Realize@GAME_ENTITY@@UAEJKJ@Z` for the
  base stubs. The catalogue must name those PDB publics; renaming them drops
  the corresponding rows and vtable slots.

- The coordinator position locals use the original common `CVECTOR`
  (`COMMON_H/cvector.h`) and pass `&pos` directly to GetVec3/SetVec3.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `PARTICLE.cpp`, `SMOKE.cpp`, `TORNADO.h`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Style-rule audit (Tornado)

- Tree state: branch `main`, HEAD `5d6164e5`; unstaged batch S-4 edits (SM-09).
- Scanner: `python tools\recon\style_rules_scan.py --module Tornado --include-exempt --json %TEMP%\opencode\style-audit-after-s4.json`
- Summary: before candidate=1 (r6 1) -> after candidate=1 (r6 1); fixed 0, retained documented exception 1. Final global scan candidate 413; Tornado candidate 1.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-5 | 0 | 0 | - | - |
| 6 names | 1 | 1 | exception 1 | `TORNADO.h:71` `TORNADO_RING::u` ring texture U coordinate (`SMOKE.cpp:16,134`; `notes/tornado.md:106-109`; same class as 8.43) |
| 7-8 | 0 | 0 | - | - |

- Retained exceptions (documented in 8.70): `TORNADO.h:71` `TORNADO_RING::u` texture coordinate.
- Original-engine bug references: none new; GOG patches: none.
- Cross-module checks: `TORNADO.h` unchanged and included only by Tornado sources; only Tornado rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x7002` bytes on both sides.
  - reccmp --nolib: 27/27 implemented, Accuracy/Progress 100.00% (all rows exact; equal baseline).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 4/4 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: none.

## Original bug fixes (2027-01-02)

- #120: every listed ProcessMessage guards NULL pData before dereferencing it; Shadow also guards missing api, Tornado guards missing coordinator/smoke, FOUNTAIN guards missing sound service.
- #144: constructor clears pointers, destructor deletes m_smoke, repeated Init deletes the previous smoke before allocating a new one.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
