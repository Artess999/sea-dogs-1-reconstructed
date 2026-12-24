# Fish - shark school entity

Status: **CLOSED** (2026-12-24). `reccmp --nolib` is **100.00% / 100.00%**,
Implemented 27/27, `datacmp` 1 variable / 0 issues (`__pRawDllMain`), `verexp`
empty, all four vtables 100%, Rich `COMPILER-MATCH`, audit clean in the module
range. The former `CreateEntity` residue was a catalogue split: the reference
has an out-of-line `FISH::FISH` constructor at `0x10001290`, tail-jumped from
`CreateEntity`; IDA/Ghidra had merged it into `CreateEntity`. With the
constructor emitted after `CreateEntity` (non-inline) both bodies match the
reference bytes exactly. `FISH_UNIT::Update` (raw 96.81) and
`FISH_GROUP::Update` (raw 99.61) are effective 100 compiler tie-breaks with
every reference statement, call, field update and branch present.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented **27/27** (2 raw tie-break rows, both effective 100) |
| `datacmp --all` | 1 variable, 0 issues (`__pRawDllMain` MATCH) |
| `verexp` | empty |
| `vtable` | 4 tables, 100% |
| `.text` | ref `0x4da2`, accepted/analysis `0x4da2` (equal) |
| `.rdata` | ref `0x90d`, accepted `0x90d` (same size) |
| `.data` | ref `0xd20`, accepted `0xd20` (same size; module literals same bytes, order differs - see Gotchas) |
| `.reloc` | ref `0x5e8`, ours `0x5e8` (equal) |
| toolchain | VS6 **SP3** (`0x0b/8447` module objects, **three** TUs) + RTM `VC98\LIB`, `/ML`, `/GX-`; target flag `/Ow`; Rich identical including counts, `COMPILER-MATCH` |
| analysis parity | `.text` `0x4da2` on both accepted and analysis builds |
| structure audit | every unexplained span starts at `0x100034a7` or above (CRT range); the single `code` span is the CRT jump table at `0x10005ab1`. `blindspots`: `gap-unexplained` 2 (0 non-padding bytes), 0 strong structure-only starts, 1 outside-IDA start (0 strong) |

## Inventory

`ref_inventory`: 136 bodies, **24 module**, 110 library, **2 unknown**; export
`0x10001270` (`?CreateEntity@@YAPAVEntity@@PAD@Z`). The two unknowns are the
virtual deleting destructors of the unit and group classes; together with the
CRT `_srand` body at `0x10001d79` (IDA left it as `sub_10001D79`, and the
reachability scan therefore classes it as module) and the flow-discovered
out-of-line `FISH::FISH` constructor at `0x10001290` (inside the body IDA
merged into `CreateEntity`; the reference has 5 bytes of `0x90` alignment pad
after `CreateEntity`'s `ret` at `0x1000128a`, and the flow start is visible to
`structure_audit`), they give the 27 catalogued rows.

| ref address | body | catalogue symbol | row |
|---|---|---|---|
| 0x10001000 | `FISH_UNIT::FISH_UNIT` (42 B) - zero unit fields, speed 0.25 | `??0FISH_UNIT@@QAE@XZ` | 100 |
| 0x10001030 | `FISH_UNIT` scalar deleting destructor | `??_EFISH_UNIT@@UAEPAXI@Z` | 100 |
| 0x10001050 | `FISH_UNIT::~FISH_UNIT` (vptr store) | `??1FISH_UNIT@@UAE@XZ` | 100 |
| 0x10001060 | `FISH_UNIT::Update` (301 B) - heading/pitch integration, water clamp | `?Update@FISH_UNIT@@QAEXM@Z` | 96.81 effective 100 |
| 0x10001190 | `FISH_UNIT::MakeMatrix` (224 B) - 4x4 rotation/translation matrix | `?MakeMatrix@FISH_UNIT@@QAEXPAM@Z` | 100 |
| 0x10001270 | `CreateEntity` (32 B) - `new 0x6A4`, null check, tail-jump to `FISH::FISH` | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001290 | `FISH::FISH` (128 B) - Entity vtable, 16 group + 16 unit ctors, FISH vtable, seed | `??0FISH@@QAE@XZ` | 100 |
| 0x10001310 | Entity `Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x10001320 | Entity `f5` (`ret 0Ch`, 0) | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x10001330 | folded `ret 4` zero body | `?LoadState@Entity@@UAEKK@Z` (PDB friendly `Entity::LoadState`) | 100 |
| 0x10001340 | folded `ret 8` zero body | `?CreateState@Entity@@UAEKKK@Z` | 100 |
| 0x10001350 | Entity scalar deleting destructor | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x10001370 | `FISH` scalar deleting destructor | `??_GFISH@@UAEPAXI@Z` | 100 |
| 0x10001390 | `FISH::~FISH` (92 B) - release `shark.cff`, destroy arrays | `??1FISH@@UAE@XZ` | 100 |
| 0x100013f0 | `FISH::Init` (110 B) - renderer, flags `|=1`, `"shark.cff"` | `?Init@FISH@@UAEKPAX@Z` | 100 |
| 0x10001460 | `FISH::Spawn` (187 B) - random 1..16 groups, add/init units | `?Spawn@FISH@@QAE_NXZ` | 100 |
| 0x10001520 | `FISH::Realize` (542 B) - spawn timer, group/unit updates | `?Realize@FISH@@UAEKK@Z` | 100 |
| 0x10001740 | `FISH::f4` (161 B) - unit matrix, sea height, render, model handle | `?f4@FISH@@UAEKKK@Z` | 100 |
| 0x100017f0 | `FISH_GROUP::FISH_GROUP` (29 B) | `??0FISH_GROUP@@QAE@XZ` | 100 |
| 0x10001810 | `FISH_GROUP` scalar deleting destructor | `??_GFISH_GROUP@@UAEPAXI@Z` | 100 |
| 0x10001830 | `FISH_GROUP::~FISH_GROUP` (vptr store) | `??1FISH_GROUP@@UAE@XZ` | 100 |
| 0x10001840 | `FISH_GROUP::Add` (26 B) - store at most one unit | `?Add@FISH_GROUP@@QAEXPAVFISH_UNIT@@@Z` | 100 |
| 0x10001860 | `FISH_GROUP::Init` (195 B) - random centre, distribute unit | `?Init@FISH_GROUP@@QAEXMM@Z` | 100 |
| 0x10001930 | `FISH_GROUP::Clear` (9 B) - zero force accumulators | `?Clear@FISH_GROUP@@QAEXXZ` | 100 |
| 0x10001940 | `FISH_GROUP::AddForce` (79 B) - inverse-square pair force | `?AddForce@FISH_GROUP@@QAEXPAV1@@Z` | 100 |
| 0x10001990 | `FISH_GROUP::Update` (891 B) - steering, clamp, child orbit | `?Update@FISH_GROUP@@QAEXMMM@Z` | 99.61 effective 100 |
| 0x10001d79 | CRT `_srand` wrapper (10 B) | `_srand` | 100 |

Three module translation units (`0x0b/8447` x3): `a_fish_unit.cpp`
(`0x10001000..0x10001190`), `b_fish.cpp` (export, `FISH`, and the inlined
constructor), and `c_fish_group.cpp` (`0x100017f0..0x10001990`). The six Entity
base bodies are folded stubs and the deleting destructors share one ICF body
per class.

Four tables, all 100%:

- `0x10006098` **FISH_UNIT** (1 slot: scalar deleting destructor).
- `0x100060d0` **FISH** (9 slots; overrides destructor, `Init`, `Realize`,
  `f4`; the other slots are the Entity stubs).
- `0x100060f4` **Entity** (9 slots).
- `0x1000612c` **FISH_GROUP** (1 slot: scalar deleting destructor).

## Object layout (0x6A4)

`FISH` derives from `Entity`:

```
+0x004  dword m_04, m_08, m_0C (m_0C |= 1 in Init)
+0x010  pad to +0x084
+0x084  VAPI *m_api
+0x088  SERVICE *m_renderer          v59(v50(2))
+0x08C  SEA_API *m_sea              v40(v42("sea", 0))
+0x090  long m_handle               v06(1, "shark.cff")
+0x094  dword m_94                   spawn delay, ctor 20
+0x098  byte m_98                    active flag, ctor 0
+0x09C  FISH_GROUP m_groups[16]     16 * 0x34
+0x3DC  FISH_UNIT m_units[16]       16 * 0x2C
+0x69C  dword m_69C                  group count spawned (1..16)
+0x6A0  dword m_6A0                  unit count created
```

`FISH_UNIT` (0x2C): vptr, `m_04` byte (updated by group/orbit update), `m_x/y/z`
at +8/+C/+10, `m_roll` at +14, `m_yaw` at +18, `m_pitch` at +1C, `m_yawVel` at
+20, `m_pitchVel` at +24, `m_speed` at +28 (ctor 0.25).

`FISH_GROUP` (0x34): vptr, `m_count` at +4, one child pointer slot at +8,
centre `m_x` at +C, `m_y` at +10, `m_z` at +14, velocity `m_vx/m_vz` at
+18/+1C, random steering `m_20/m_24` at +20/+24, `m_28` at +28, force
accumulators `m_forceX/m_forceZ` at +2C/+30.

## Interface slots

| callsite | offset | use |
|---|---|---|
| VAPI 0x18 | v06 | `v06(1, "shark.cff")` model handle |
| VAPI 0x20 | v08 | `v08(m_handle)` in `FISH::~FISH` |
| VAPI 0xA0 | v40 | resolve entity handle (`coordinator`, `sea`) |
| VAPI 0xA8 | v42 | lookup by name (`island`, `coordinator`, `sea`) |
| VAPI 0xC8 | v50 | context 2 |
| VAPI 0xEC | v59 | context 2 -> renderer `SERVICE *` |
| VAPI 0x12C | v75 | `v75(0)` -> view/camera descriptor |
| SERVICE 0x38 | v14 | `v14(m_handle)` model submit (signature gained the handle param in `service.h`) |
| SERVICE 0x8C | v35 | `v35(matrix)` transform before model submit |
| SEA_API 0x2C | `GetHeight(x, z)` | water height; added to matrix y |
| COORDINATOR_API 0x2C | `GetFloat(index)` | indices 7 and 8 (<= 0.00006, <= 800.0) |

## Behaviour

- **CreateEntity**: `operator new(0x6A4)`, null check, then `mov ecx,eax` and
  tail-jump to the out-of-line `FISH::FISH` constructor; the null path returns
  0. Defining the constructor non-inline after `CreateEntity` reproduces the
  reference split, NOP pad and both bodies byte-for-byte.
- **FISH::FISH**: sets the `Entity` vptr, constructs the 16 `FISH_GROUP` and
  16 `FISH_UNIT` members, sets the `FISH` vptr, `m_94 = 20`, clears
  `m_98`/`m_6A0` with a shared zero register, seeds the CRT RNG with
  `GetTickCount() ^ (unsigned int)this`, sets `m_handle = -1`, `m_sea = 0`,
  and returns `this`. The target flag `/Ow` was required for the exact FPU
  codegen of the update routines; the module body set is otherwise the
  default `/O2`.
- **Init**: stores the api and rejects null; `m_renderer = v59(v50(2))`, rejects
  null; sets bit 0 in `m_0C`; loads `"shark.cff"` with `v06(1, ...)`; returns
  the signed `handle >= 0`.
- **Spawn**: `r = rand() / 32767.0f`, `m_69C = (int)(r*r*16.0f)` clamped to at
  least 1; resolves the view (`v75(0)`) and returns false if null; for each
  group adds the next unit (`m_6A0++`), then calls `group.Init(view->x,
  view->z)`; returns true.
- **Realize**: while `m_94` is non-zero it decrements it and, only when it hits
  zero, tests `(rand() & 7) == 0` and `v42("island", 0) < 0`; then reads the
  coordinator and checks `GetFloat(7) <= 0.00006f && GetFloat(8) <= 800.0f`,
  resolves `"sea"`, and sets `m_98 = Spawn()`. With the delay expired and
  `m_98` set, computes `dt = (float)delta * 0.001f`, resolves the view, runs
  three group passes (Clear, all-pairs AddForce, Update(view->x, view->z, dt))
  when the view exists, then updates every unit with `dt`. Returns 0.
- **f4**: returns 0 when inactive or `m_handle == -1`; otherwise for every unit
  builds a 16-float matrix, adds `m_sea->GetHeight(matrix[12], matrix[14])` to
  `matrix[13]`, submits it with `m_renderer->v35(matrix)`, then calls
  `m_renderer->v14(m_handle)`.
- **Unit Update**: integrates pitch by `delta*m_pitchVel*10` clamped to
  +/-0.31415927, yaw by `delta*m_yawVel*10` wrapped to +/-2pi, decays
  `m_yawVel` by `delta*m_yawVel*0.3` and `m_pitchVel` by
  `delta*m_pitchVel*0.1`, zeroes downward pitch velocity when `m_y > -0.1`,
  sets `m_roll = m_yawVel*8`, advances x/y/z along sin/cos with
  `step = delta*m_speed`, clamps y to <= 0 and clears the `m_04` flag.
- **MakeMatrix**: 4x4 matrix from yaw+pi/2, roll and pitch: three zero
  right-column entries, translation (m_x, m_y, m_z), [15] = 1, and the rotation
  rows computed as in the reference (ca/sa, cr/sr, cp/sp). The rotation rows
  are assigned before the zero/translation fill; that statement order makes
  the frame allocator reuse the argument slot for the `cosPitch*sinRoll`
  temporary and emit the reference `fst [esp+4]` instead of `fstp`/`fld`.
- **Group Init**: `dist = rand()*(15/32767)+5`, `angle = rand()*(2pi/32767)`;
  clears `m_y`, stores `m_x = cos(angle)*dist`, `m_z = sin(angle)*dist`; for
  each child sets x/z near the centre (+/-2.5/32767 over `rand`) and
  y = 1 + rand/32767.
- **Group Clear/AddForce/Add**: Clear zeroes both force accumulators; AddForce
  adds `(dx,dz)/dist2` from another group; Add stores a unit only while
  `m_count < 1` and leaves the post-increment count in eax.
- **Group Update**: repels within radius 2 (inverse-square scaling for d2<4),
  sets vertical offset -0.2/-1.0 at 400, computes `visible = d2 < 900`, adds
  inverse-distance steering from the force accumulators, randomises wobble,
  integrates velocity with damping 0.0001 and clamp +/-0.5, moves centre,
  then updates the child: `m_04 = visible`, orbit direction/force using child
  yaw, speed tending toward 0.1..0.4, and yaw/pitch velocity impulses.

## Residues

1. **`FISH_UNIT::Update` raw 96.81 / effective 100.** The reference uses
   `fmul st(1)` where our build loads/multiplies in two steps for the yaw
   product, and uses `fchs; fmul; fadd` where ours folds the negation of pitch
   into `fsubr`; same values and order of updates, reccmp scores the row
   effective because the result is indistinguishable.
2. **`FISH_GROUP::Update` raw 99.61 / effective 100.** The matching source form
   reuses `offsetX`/`offsetZ` for the combined force (so the two temporaries
   share the reference `[esp+0x18]` / `[esp+0x20]` slots and the `_rand` int
   scratch takes `[esp+0x24]`) and declares the function-scope
   `float inverseDistance = 0.0f;` with an initializer (this drives the child
   normalisation to `fld unitDx; fmul st(1)` / `fld unitDz; fmul st(1)`; a
   block-scope variable or an uninitialised declaration regresses it). The only
   remaining difference is scheduler placement: our build puts the single
   `mov byte ptr [ecx+4], bl` (the `m_visible` store, which is a `bool` field
   storing directly from `bl`) after the first `fsin` instead of before the
   `fld [ecx+0x18]`. Moving that statement anywhere in the loop, changing the
   pointer expression/visible type, and `/Oa`/`/G5`/`/Ob2`/`/Ox` all leave
   that one store placement unchanged; all other instructions, branches,
   constants, field updates and calls match.

## Gotchas

- **Folded Entity stub survivor can flip.** With the constructor defined
  non-inline after `CreateEntity`, the surviving public at the folded `ret 4`
  body is `?LoadState@Entity@@UAEKK@Z` (the report displays `Entity::LoadState`),
  so the catalogue marker on reference `0x10001330` must name that symbol. An
  earlier inline-constructor build left `?ProcessMessage@Entity@@UAEKPAE@Z`
  as the last public and dropped the row; when editing `b_fish.cpp`, re-check
  the PDB public and point the marker at the surviving name, or both `FISH`
  and `Entity` vtables drop to 66.67/55.56.
- **`FISH::FISH` is a real reference function.** IDA/Ghidra merged
  `0x10001290` into `CreateEntity` because it is reached only by a tail-jump.
  The reference bytes have a 16-byte-aligned start (5 `0x90` pad bytes after
  `CreateEntity`'s `ret`) and the body is a separate catalogued FUNCTION row;
  splitting the catalogue raised Fish from 98.51% to 100.00%.
- **The deleting destructors are inventory "unknown" bodies.**
  `0x10001030` and `0x10001810` are real module bodies (the virtual deleting
  destructors of `FISH_UNIT` and `FISH_GROUP`); both are catalogued as
  FUNCTION rows. `reccmp` picks the last public alias at each address as the
  symbol (`??_EFISH_UNIT` here, `??_GFISH_GROUP` here).
- **`_srand` is a CRT body classified as module.** `0x10001d79` is the static
  CRT `_srand` (10 bytes); IDA left it unnamed and the reachability walk from
  the export kept it in the module set because it starts with `sub_`. It is
  catalogued as `FUNCTION ... _srand` and matches our linked CRT copy exactly.
- **Data strings have different order.** `.data` has the same size and bytes,
  but our string pool order is `shark.cff`, `sea`, `coordinator`, `island`
  against the reference `shark.cff`, `island`, `coordinator`, `sea`; no module
  GLOBAL/STRING markers are affected and `datacmp` reports 0 issues (only
  `__pRawDllMain` is annotated as a GLOBAL). Adding `__pRawDllMain` at
  `0x10007d1c` lifted `__DllMainCRTStartup@12` to 100 before that library row
  was excluded by `--nolib`.
- **`service.h` gained a handle parameter on `v14`.** The model-submit call in
  `FISH::f4` is `renderer->v14(m_handle)` (offset 0x38), which the shared
  header now declares as `virtual void v14(dword handle)`; no other module
  calls that slot.
