# Rain - first pass record

Status: **IN PROGRESS** (2026-12-16). First pass done: **18/18** catalogued
module bodies implemented and matched (`Implemented == function_count`);
`datacmp` **1 variable / 0 issues**; `verexp` empty; all three vtables 100%;
PE structural audit clean in the module range. Fourteen function rows and all
three tables are exact, one (`RAIN::Init`) is raw 99.21% / effective 100.00%*;
the remaining three rows are register/scheduling/stack-layout residues with
every reference operation present (`RAIN::f4` 82.76, `RAIN::DrawDrops` 34.22,
`RAIN::Realize` 79.68).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **94.26%**, Progress **94.26%**, Implemented **18 / 18** (`function_count` 18) |
| `reccmp-datacmp --all --verbose` | **1 variable, 0 issues** (`?$S1@?1??DrawDrops@RAIN@@QAEXXZ@4EA` at `0x1004a1e8` MATCH) |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **3 tables, 100%** (`0x10007098`, `0x100070c4`, `0x100070e8`) |
| `.text` | ref **0x5382**, accepted/analysis **0x5352** (-0x30) |
| `.rdata` | ref **0x8ca**, accepted **0x8ca**, analysis **0x8ea** (+0x20 debug directory) |
| `.data` | ref/accepted/analysis **0x42740** (identical size; module BSS arrays/guard at the reference offsets) |
| `.reloc` | ref **0x888**, accepted/analysis **0x882** (-0x6) |
| toolchain | VS6 **SP3** (`0x0b/8447` module objects x2) + RTM `VC98\LIB`, `/ML /GX-`; **default target flags** (`[]`); Rich **COMPILER-MATCH**, all 7 entries and counts identical |
| analysis parity | `.text` `0x5352` bytes on both sides (`build_debug_vc6.py --target Rain`) |
| structure audit | module range `0x10001000..0x10001e2f`: no `code`/`unclassified` span and no strong structure-only start; every unexplained span starts at `0x100042d7` or above (CRT). `blindspots`: `gap-unexplained: 1` (0 with non-padding bytes), 0 strong structure-only starts, Ghidra 108 same-start / 0 Ghidra-only, 485 starts, 1 outside-IDA start (0 strong); span classes padding 3315 B / 21, data 62 B / 2, code 27 B / 1, unclassified 36 B / 6, all in CRT |

## Inventory and catalogue

`ref_inventory.py`: **133** bodies, **17 module**, **116 library**, **0 unknown**;
export `0x10001150` (`?CreateEntity@@YAPAVEntity@@XZ`, no argument, returns
`new RAIN`). The module code prefix is `0x10001000..0x10001e2f`; the first CRT
body is `??3` at `0x10001e30`.

The catalogue marks the 17 module bodies plus the compiler-generated local
static destructor `$E2` at `0x10001b40` (1-byte `ret`, classified `nullsub_1`
by IDA; it is module code, marked `FUNCTION` by name like FOUNTAIN), and 7
LIBRARY markers (`??3`, `__fpmath`, `??2`, `_rand`, `__CRT_INIT@12`,
`__DllMainCRTStartup@12`, `_DllMain@12`). `ref_inventory --check-catalogue`
reports no missing module body (17 module, 25 markers). The folded Entity/base
names are the survivors in our PDB: `??_ERAIN_BASE@@UAEPAXI@Z` (also at the
Entity/base destructor address), `?ProcessMessage@RAIN_BASE@@UAEKPAUMESSAGE@@@Z`
for the shared `ret 4` base body; all referenced symbols resolve.

Data markers: the reference's `RAIN_DRAW_BUFFER buffer` lives at `0x100087e0`
(size `0x41A08`, vertices 0x36B00 + unreferenced 8-byte slot + triangles
0xAF00) followed by the compiler guard byte at `0x1004a1e8`. The catalogue
carries both a `GLOBAL` at `0x100087e0` (`RAIN_DRAW_BUFFER buffer`) and a
`GLOBAL` at `0x1004a1e8` for the PDB-visible guard symbol
`?$S1@?1??DrawDrops@RAIN@@QAEXXZ@4EA` (written as a comment line so the
parser preserves the decorated name). VC6 does not emit function-local
statics as PDB `S_LDATA32`/`S_GDATA32` records (verified with the same
compiler on a minimal local static: only the guard `$S1` appears), so the
original-side `buffer` marker has no recomp-side PDB name to pair with and
`datacmp` would print `Variables: 0` if only `buffer` were marked; adding the
guard makes the only PDB-visible module DATA symbol match, giving `Variables:
1` with the `buffer` marker retained at the exact reference address and size.
`gap[2]` in `RAIN_DRAW_BUFFER` was renamed `unk_36B00[2]` with the
`+0x36B00 .. +0x36B07` offset comment (it is an unreferenced slot, not a
synthetic variable; `~RAIN_DRAW_BUFFER` stays inline so `$E2` folds as in the
reference).

| ref address | size | body | catalogue symbol | row |
|---|---:|---|---|---:|
| 0x10001000 | 69 | `RAIN_BASE` ctor: vptr, zero 0x84/0x104/0x140 blocks, `m_18=1`, `m_handle0=-1` | `??0RAIN_BASE@@QAE@XZ` | 100 |
| 0x10001050 | 8 | Entity `Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x10001060 | 5 | folded `ret 8` zero group | `?f4@Entity@@UAEKKK@Z` (survivor) | 100 |
| 0x10001070 | 5 | folded `ret 4` zero group | `?ProcessMessage@Entity@@UAEKPAUMESSAGE@@@Z` (survivor) | 100 |
| 0x10001080 | 5 | folded `ret 0C` zero group | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x10001090 | 32 | shared Entity/RAIN_BASE scalar deleting destructor | `??_ERAIN_BASE@@UAEPAXI@Z` (PDB last-public survivor) | 100 |
| 0x100010b0 | 15 | `RAIN_BASE::Init`: `m_flags=0x10; return 1` | `?Init@RAIN_BASE@@UAEKPAX@Z` | 100 |
| 0x100010c0 | 5 | folded base `Realize`/`ProcessMessage` (`ret 4`, 0) | `?ProcessMessage@RAIN_BASE@@UAEKPAUMESSAGE@@@Z` | 100 |
| 0x100010d0 | 68 | `RAIN_BASE::Set6`: six dwords into `m_values.u[0..5]` | `?Set6@RAIN_BASE@@UAEKKKKKKK@Z` | 100 |
| 0x10001120 | 23 | `RAIN_BASE::SetValue`: `m_values.f[index]=value` | `?SetValue@RAIN_BASE@@UAEKKM@Z` | 100 |
| 0x10001140 | 8 | `RAIN_BASE::f4`: `mov eax,1; ret 8` | `?f4@RAIN_BASE@@UAEKKK@Z` | 100 |
| 0x10001150 | 81 | `CreateEntity`: `new RAIN` (`0x60D4`), inlined ctor stores | `?CreateEntity@@YAPAVEntity@@XZ` | 100 |
| 0x100011b0 | 63 | `RAIN` scalar deleting destructor (handle release via service v03(handle,0)) | `??_GRAIN@@UAEPAXI@Z` (also `??_ERAIN`) | 100 |
| 0x100011f0 | 395 | `RAIN::Init` (contexts 2/3, view, sea, `spl_rain.tf`/`cloud.tf`, 100 drops, sound `"rain"`) | `?Init@RAIN@@UAEKPAX@Z` | **99.21** (100.00*) |
| 0x10001380 | 266 | `RAIN::f4`: draw drops, five render states, splash billboards via v11, restore states | `?f4@RAIN@@UAEKKK@Z` | **82.76** |
| 0x10001490 | 1701 | `RAIN::DrawDrops`: guard/atexit, build 8 verts + 4 tris per drop into static buffers, submit mesh | `?DrawDrops@RAIN@@QAEXXZ` | **34.22** |
| 0x10001b40 | 1 | `$E2` local static `RAIN_DRAW_BUFFER` destructor | `$E2` (no SYMBOL) | 100 |
| 0x10001b50 | 728 | `RAIN::Realize`: splash timers, 50 drops, 400 splashes (rand, view, sea height), drop/splash compaction | `?Realize@RAIN@@UAEKK@Z` | **79.68** |
| 0x10007098 | - | vtable `RAIN_BASE` (11 slots) | VTABLE | 100 |
| 0x100070c4 | - | vtable `Entity` (9 slots) | VTABLE | 100 |
| 0x100070e8 | - | vtable `RAIN` (11 slots) | VTABLE | 100 |

Two module TUs: `a_base.cpp` (RAIN_BASE ctor/methods; shared Entity inline stubs
as COMDAT) and `b_rain.cpp` (CreateEntity, derived Init/f4/DrawDrops/Realize
and the local static `RAIN_DRAW_BUFFER` in DrawDrops). `DrawDrops` contains the
module-local static buffers (`vertices[700*8]`, unreferenced 8-byte slot
`unk_36B00[2]`, `triangles[700*4]`); the object size `0x36B00 + 8 + 0xAF00 =
0x41A08` plus compiler guard lands exactly at the reference `.data` guard byte
`0x1004A1E8`, so `.data` is `0x42740` on both sides.

## Object layout (0x60D4)

Base prefix (0x158, same family as Lightning/Smoke):

```
+0x004 m_04  +0x008 m_08  +0x00C m_flags  +0x010 m_handle0 (ctor -1)
+0x014 m_14  +0x018 m_18 (ctor 1)  +0x01C pad[0x68]
+0x084 float m_quad[16] (zeroed by ctor)  +0x0C4 pad[0x40]
+0x104 dword m_104[3] (zeroed)  +0x110 pad[0x30]
+0x140 union {float f[6]; dword u[6];} m_values (zeroed)
```

Derived fields:

```
+0x158 long  m_texture158   "cloud.tf" handle (drop mesh triangles)
+0x15C long  m_texture15C   "spl_rain.tf" handle (splash billboards)
+0x160 RAIN_DROP m_drops[700]       12 B each {x,y,z}           -> +0x222F
+0x2230 int m_dropCount (Init sets 100; max 700)
+0x2234 RAIN_SPLASH m_splashes[1000] 16 B each {x,y,z,timer}   -> +0x60B3
+0x60B4 int m_splashCount (max 1000)
+0x60B8 RAIN_VIEW *m_view           view+0x18 {x,y,z} (VAPI v75(0))
+0x60BC long m_handle               sound handle, ctor -1, Init v01("rain",0,1)
+0x60C0 float m_60C0                ctor 1.0f
+0x60C4 RAIN_SEA *m_sea             VAPI v40(v42("sea",0)); vtable +0x2C GetHeight(x,z)
+0x60C8 VAPI *m_api  +0x60CC SERVICE *m_service (ctx 2)  +0x60D0 SERVICE *m_sound (ctx 3)
```

`RAIN_VERTEX` is the 40-byte face record: `RAIN_VEC3 pos` at `+0x00`, three
untouched pad words at `+0x0C/+0x10/+0x14`, `u,v` at `+0x18/+0x1C`,
`color=0x00555555`, `color2=0xFF000000`; `RAIN_TRI` is
`{v0,v1,v2,texture}`; `RAIN_MESH` is the 5-dword descriptor `{0, verts, tris,
count*8, count*4}` passed to SERVICE::v13.

## Behaviour

- **Init**: stores api; if null returns 0; `m_flags=0x51`; resolves context 2
  (`m_service`, checked) and context 3 (`m_sound`, but the reference repeats
  the `m_service` null check, reproduced verbatim); resolves `v75(0)` view;
  `v42("sea",0)` returns -1 -> returns -1; `v40` -> `m_sea`; loads
  `"spl_rain.tf"` into +0x15C and `"cloud.tf"` into +0x158 (each must be >=0);
  sets `m_dropCount=100` and copies an uninitialised local `RAIN_DROP origin`
  into all 100 drops (the reference reads three uninitialised stack slots
  there; reproduced with the same local type, warning C4700); creates sound
  `"rain"` via `m_sound->v01("rain", 0, 1)`. Returns 1.
- **Realize(delta)**: copies view position; `dt=(float)delta*0.001f`; adds
  delta to every splash timer; up to 50 iterations add a drop while count<700
  (`x/z = rand()/32767*0.8-0.4`, `y=1.5`, constructed through a local
  `RAIN_DROP drop`); up to 400 iterations add a splash while count<1000 (`dx,dz
  = rand()/32767*8-4`, fields written directly as
  `m_splashes[m_splashCount].x/y/z = ...` without a copy, then `y =
  m_sea->GetHeight(x,z)`, `timer=0`); integrates `drop.y -= 2*dt` (compiler
  hoists `2*dt` in ST0) and compacts drops whose y<0 by moving the last drop
  in; compacts splashes with timer>400 the same way. Returns 1.
- **f4(delta, unused)**: calls DrawDrops; sets render states 0x0F=1, 0x1B=1,
  0x13=2, 0x14=2, 0x0E=0; for each splash reads `m_splashes[i].timer/x/y/z`
  directly (no `RAIN_SPLASH` local copy) and draws via `m_service->v11(x,
  y+0.01, z, 0.015f, m_texture15C, 0.0f, 4, 4, frame)` where `frame =
  (timer*15)/400` clamped to 15; restores 0x1B=0, 0x0E=1; returns 1.
- **DrawDrops**: local static `RAIN_DRAW_BUFFER` with guard + `atexit($E2)`;
  loads view position; for each drop copies `m_drops[i]` to local
  `RAIN_DROP drop`, builds each corner by chained vector addition
  `drop + view + MakeVec3(dx,dy,dz)` (local inline `operator+` returning
  `MakeVec3(a.x+b.x, ...)`, with `MakeVec3` an inline three-scalar builder
  stored field-by-field), assigns the 12-byte `RAIN_VEC3` result to
  `verts[k].pos`, fills u/v/color pair, builds 4 triangles (0,1,2 / 0,2,3 /
  4,5,6 / 4,6,7, texture `cloud.tf`), copies with inlined `rep movsd`, then
  submits the 5-dword mesh descriptor with states 0x0F/1, 0x1B/1, 0x13/2,
  0x14/2, v13, 0x1B/0, 0x0E/1. The loop count is captured in a local `count =
  m_dropCount` (as in the reference's decrement/jnz loop).
- **Destructor**: sets RAIN vtable, if `m_handle != -1` calls `m_sound->v03(handle,0)`,
  sets Entity vtable, deletes when flag bit 0 is set.

## Residues (all statements/calls/branches present)

1. **`RAIN::Init` raw 99.21 / effective 100.00*.** Only the scheduling of the
   `m_flags = 0x51` store differs: reference emits `mov [esi+0x0C],0x51`
   between `push 2` and the `v50` call; ours emits it immediately before
   `mov edi,[ecx]`. Same instruction count (126), same frame, all calls/checks
   exact; only relative branch displacements follow the moved store.
2. **`RAIN::f4` 82.76 (raw), 82 instructions vs 92, frame 0x24 vs 0x2C.** Direct
   `m_splashes[i]` field access removes the `RAIN_SPLASH` copy and raises the
   row from 81.52 to 82.76. Remaining difference is register/spill scheduling:
   reference loads and caches `y/z` into two stack words and keeps `x` in
   `ebp`, then uses that cached pair for the frame computation and call;
   ours computes the frame first and loads `x/y/z` from `m_splashes[i]`
   directly at the call, using `edx` as the computed frame and `edi` as the
   loop pointer (frame 0x24, no spills). Also tested: local `RAIN_SPLASH
   splash = m_splashes[i]` (81.52, extra 16-byte frame), `RAIN_SPLASH &`
   reference (82.76, same code as direct), and three named `float x/y/z`
   locals (80.00, frame 0x8, loads sunk differently). The reference's
   `y/z` stack copies are compiler spill materialisation of the direct form;
   our direct form has the same call, states, frame clamp and arithmetic.
3. **`RAIN::DrawDrops` 34.22 (raw), 318 instructions vs 319.** Found the
   reference's source form: a local `RAIN_DROP drop = m_drops[i]` copy
   (12-byte stack copy, 3 `mov`s) and per-corner chained vector expressions
   `drop + view + MakeVec3(dx,dy,dz)` through inline non-mutating
   `operator+` returning a `RAIN_VEC3` temporary, assigned as the full
   `verts[k].pos` sub-object (12-byte struct copy). This reproduces the
   reference instruction multiset: **fld 26 = 26, fstp 26 = 26, fst 2 = 2,
   fadd 11 = 11, fsub 8 = 8, rep movsd 2 = 2, dec 1 = 1, call 8 = 8,
   push/pop/test/or/shl/jle/ret identical**. Remaining differences are
   register/spill tie-breaks only: ref adds `esi += 0x160` (`add` 8 vs ours
   7) while ours uses `lea edx,[ebx+0x160]` (`lea` 12 vs 11); ref saves
   `this` in `esi` into `[esp+0x4c]` and reloads it after the loop (`mov`
   185 vs 184), ours keeps `this` in `ebx`; ref frame is `0x290` vs ours
   `0x284` (12 bytes: the `this` spill plus a differently placed 8-byte gap
   around the 20-byte `mesh` descriptor between `verts` and `tris`). Every
   reference statement, call, FP operation, copy and branch has an analog;
   no statement/handler/body is missing. Many source shapes were tried and
   rejected (all kept the statements but gave different temporary
   materialisation): direct scalar `wx/wy/wz` expressions (217 instr, 11
   fld, CSE collapses all repeated offsets); local `RAIN_VEC3`/`CVECTOR`
   union+constructors+operator+ with a shared base (CSE fadd 6 / fsub 3);
   eight named `RAIN_VEC3` locals with constructor or reference variants;
   `RAIN_VERTEX` fieldwise assignments (`verts[k].x/y/z` instead of `.pos`,
   only 159 movs — compiler scalar-replaces the result triangle); local
   `RAIN_VEC3[8]`/`RAIN_VERTEX[8]` arrays; `.pos` assignment with member
   constructors (external COMDAT sections in `b_rain.obj` change `/OPT:ICF`
   survivor order and break the three folded Entity stub rows/vtables, so
   constructors stay out of the shared header and `makeVec`/`operator+` are
   static inline helpers); non-mutating vs mutating `operator+`; by-value vs
   const-ref parameters (const-ref needed to keep the 26 fld / 2 fst / 11
   fadd / 8 fsub schedule; by-value doubles the FP count); local drop copy vs
   direct `m_drops[i]` (drop copy is required: without it 3 fewer movs and a
   16-byte smaller frame); `count` loop local vs reloading `m_dropCount`
   (local `count` gives the reference `dec/jne` loop; reloading gives
   `inc/cmp/jl` and 2 fewer instructions); mesh declaration before/after
   loop and verts/tris declaration order (no code change). The remaining
   stack-frame/`this`-spill tie is not reachable through a further clean
   source change without dummy locals; the reference materialises the same
   temporary objects and schedule with a different register assignment.
4. **`RAIN::Realize` 79.68 (raw), frame 0x24 vs 0x2C, 188 vs 191
   instructions.** Direct field writes to `m_splashes[m_splashCount]`
   remove the local `RAIN_SPLASH` copy and its two extra instructions (timer
   copy + store 0). The `dx` value is stored before the second `_rand` and
   `view.x + dx` is computed after it, matching the reference ordering; frame
   is 0x24 vs 0x2C (view at `+0x24..0x2C` vs `+0x18..0x20`, local drop/splash
   slots shifted). The remaining difference is register/address
   recomputation: reference caches `&m_splashes[count]` in `edx` for the
   x/y/z stores and recomputes the count for the sea call/timer, while ours
   reloads/shifts `m_splashCount` for each field store. Tested alternatives:
   `RAIN_SPLASH &splash = m_splashes[m_splashCount]` (69.57), a local
   `RAIN_VEC3 pos` holding x/y/z then field copies (80.84, but hoists
   `view.x+dx` before the second `_rand`, so rejected), and keeping a local
   `RAIN_SPLASH` copy (75.52 with the two extra timer instructions). Same
   rand expression decomposition (`fmul 1/32767`, `fmul 8/0.8`, `fsub
   4/0.4`) and all loops/compaction identical.

## Gotchas / review notes

- The reference's `Init` copies three uninitialised stack dwords into the 100
  initial drops; we reproduce that exactly with a local `RAIN_DROP origin`
  (warning C4700). This is reference behaviour, not a dummy variable.
- `RAIN::Init` bug: context 3 lookup is followed by a second null check on
  `m_service` (not `m_sound`); reproduced verbatim.
- `RAIN_VERTEX` is modelled as `RAIN_VEC3 pos` + pads/uv/color; the
  reference's per-corner 12-byte struct copy (`verts[k].pos = p`) is what
  produces the 3 field copies into the vertex array, while pads
  (+0x0C..+0x14) are never written by either side.
- VC6 PDB limitation: function-local statics (including `buffer`) are not
  emitted as DATA symbols. The annotation carries `GLOBAL` for `buffer` at
  `0x100087e0` and for the PDB-visible guard `?$S1@?1??DrawDrops@RAIN@@QAEXXZ@4EA`
  at `0x1004a1e8`; `datacmp` matches the guard, 1 variable / 0 issues.
- Adding `RAIN_VEC3` constructors to the shared `RAIN.h` changes COMDAT
  section order and the `/OPT:ICF` survivor names for the folded Entity
  stubs (vtable rows drop below 100 and three function rows disappear).
  Keep `RAIN_VEC3`/`RAIN_VERTEX` POD in the header and use the static inline
  `MakeVec3`/`operator+` helpers in `b_rain.cpp`.
- Target flags: default `[]` is best; `/Op` breaks `RAIN_BASE::SetValue`
  (FIld/FSTP order) and was reverted. `/Ow`, `/Od/Og/.../Ob2` produced the
  same code for this source.
- The source files are `sd1_source/Rain/RAIN.h`, `a_base.cpp`, `b_rain.cpp`;
  `tools/recon/targets.json` needs no Rain `cflags` change (Rich already
  `COMPILER-MATCH` on the default build).
