# Rain - first pass record

Status: **IN PROGRESS** (2026-12-16). First pass done: **18/18** catalogued
module bodies implemented and matched (`Implemented == function_count`);
`datacmp` **0 variables / 0 issues**; `verexp` empty; all three vtables 100%;
PE structural audit clean in the module range. Fourteen function rows and all
three tables are exact, one (`RAIN::Init`) is raw 99.21% / effective 100.00%*;
the remaining four rows mix exact-code/tie-break differences and one large
compiler-materialisation residue (`RAIN::DrawDrops`).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **93.09%**, Progress **93.09%**, Implemented **18 / 18** (`function_count` 18) |
| `reccmp-datacmp --all --verbose` | **0 variables, 0 issues** |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **3 tables, 100%** (`0x10007098`, `0x100070c4`, `0x100070e8`) |
| `.text` | ref **0x5382**, accepted/analysis **0x5112** (-0x270) |
| `.rdata` | ref **0x8ca**, accepted **0x8ca**, analysis **0x8ea** (+0x20 debug directory) |
| `.data` | ref/accepted/analysis **0x42740** (identical size; module BSS arrays/guard at the reference offsets) |
| `.reloc` | ref **0x888**, accepted/analysis **0x86e** (-0x1a) |
| toolchain | VS6 **SP3** (`0x0b/8447` module objects x2) + RTM `VC98\LIB`, `/ML /GX-`; **default target flags** (`[]`); Rich **COMPILER-MATCH**, all 7 entries and counts identical |
| analysis parity | `.text` `0x5112` bytes on both sides (`build_debug_vc6.py --skip-build`) |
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
reports no missing module body (17 module, 25 markers; the review list notes
`0x10001b40` plus the 7 library bodies). The folded Entity/base names are the
survivors in our PDB: `??_ERAIN_BASE@@UAEPAXI@Z` (also at the Entity/base
destructor address), `?ProcessMessage@RAIN_BASE@@UAEKPAUMESSAGE@@@Z` for the
shared `ret 4` base body; all referenced symbols resolve.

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
| 0x10001380 | 266 | `RAIN::f4`: draw drops, five render states, splash billboards via v11, restore states | `?f4@RAIN@@UAEKKK@Z` | **81.52** |
| 0x10001490 | 1701 | `RAIN::DrawDrops`: guard/atexit, build 8 verts + 4 tris per drop into static buffers, submit mesh | `?DrawDrops@RAIN@@QAEXXZ` | **18.66** |
| 0x10001b40 | 1 | `$E2` local static `RAIN_DRAW_BUFFER` destructor | `$E2` (no SYMBOL) | 100 |
| 0x10001b50 | 728 | `RAIN::Realize`: splash timers, 50 drops, 400 splashes (rand, view, sea height), drop/splash compaction | `?Realize@RAIN@@UAEKK@Z` | **75.52** |
| 0x10007098 | - | vtable `RAIN_BASE` (11 slots) | VTABLE | 100 |
| 0x100070c4 | - | vtable `Entity` (9 slots) | VTABLE | 100 |
| 0x100070e8 | - | vtable `RAIN` (11 slots) | VTABLE | 100 |

Two module TUs: `a_base.cpp` (RAIN_BASE ctor/methods; shared Entity inline stubs
as COMDAT) and `b_rain.cpp` (CreateEntity, derived Init/f4/DrawDrops/Realize
and the local static `RAIN_DRAW_BUFFER` in DrawDrops). `DrawDrops` contains the
module-local static buffers (`vertices[700*8]`, unreferenced 8-byte
`gap[2]`, `triangles[700*4]`); the object size `0x36B00 + 8 + 0xAF00 =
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

`RAIN_VERTEX` is the 40-byte face record (`x,y,z`, three untouched pad words,
`u,v` at +0x18/+0x1C, `color=0x00555555`, `color2=0xFF000000`); `RAIN_TRI` is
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
  (`x/z = rand()/32767*0.8-0.4`, `y=1.5`, constructed in a local `RAIN_DROP`);
  up to 400 iterations add a splash while count<1000 (`dx,dz =
  rand()/32767*8-4`, position `view+dx, view.y+2, view+dz`, then `y =
  m_sea->GetHeight(x,z)`, `timer=0`, copied through a local `RAIN_SPLASH`);
  integrates `drop.y -= 2*dt` (compiler hoists `2*dt` in ST0) and compacts
  drops whose y<0 by moving the last drop in; compacts splashes with timer>400
  the same way. Returns 1.
- **f4(delta, unused)**: calls DrawDrops; sets render states 0x0F=1, 0x1B=1,
  0x13=2, 0x14=2, 0x0E=0; for each splash draws via `m_service->v11(x,
  y+0.01, z, 0.015f, m_texture15C, 0.0f, 4, 4, frame)` where `frame =
  (timer*15)/400` clamped to 15; restores 0x1B=0, 0x0E=1; returns 1.
- **DrawDrops**: local static `RAIN_DRAW_BUFFER` with guard + `atexit($E2)`;
  loads view position; for each drop builds 8 vertices (two crossed vertical
  quads: YZ at x +-0.0003, XY at z +-0.0003, y +-0.007, UVs 0/1, colour pair)
  and 4 triangles (0,1,2 / 0,2,3 / 4,5,6 / 4,6,7, texture `cloud.tf`), copies
  them into the static arrays with inlined `rep movsd`, then submits the
  5-dword mesh descriptor with states 0x0F/1, 0x1B/1, 0x13/2, 0x14/2, v13,
  0x1B/0, 0x0E/1.
- **Destructor**: sets RAIN vtable, if `m_handle != -1` calls `m_sound->v03(handle,0)`,
  sets Entity vtable, deletes when flag bit 0 is set.

## Residues (all statements/calls/branches present)

1. **`RAIN::Init` raw 99.21 / effective 100.00*.** Only the scheduling of the
   `m_flags = 0x51` store differs: reference emits `mov [esi+0x0C],0x51`
   between `push 2` and the `v50` call; ours emits it immediately before
   `mov edi,[ecx]`. Same instruction count (126), same frame, all calls/checks
   exact; only relative branch displacements follow the moved store.
2. **`RAIN::f4` 81.52 (raw), 92 instructions vs 92.** Same statements, 9 calls
   and all v11 arguments/state calls. Remaining difference is register-role +
   prologue layout: reference pushes `ebx,esi` outside and `ebp,edi` inside
   the loop, uses `ebx` counter / `edi` pointer based at `splash.timer` /
   `ebp` for x, and frame `0xC`; ours pushes `esi,edi` outside and `ebx,ebp`
   inside, counter in `edi`, pointer based at `splash.x`, frame `0x10`, and
   selects the same values through a `RAIN_SPLASH` local copy. Every field
   load/store and call argument is present.
3. **`RAIN::DrawDrops` 18.66 (raw), 217 instructions vs 319.** Every
   source-level operation is present and order-equivalent: view copy, the
   loop over drops, 8 vertices x (x,y,z,u,v,color,color2), 4 triangles with
   texture, two `rep movsd` copies (0x140 B and 0x40 B), mesh descriptor and
   the 7 render-state/submit calls. The difference is compiler
   materialisation of per-vertex FP intermediates: the reference keeps a
   distinct copy of the world y/z pair and a 12-byte (x,y,z) result
   temporary per vertex (26 `fld`/26 `fstp`, frame `0x290`, 185 movs),
   while VC6 collapses the same clean scalar expressions in our TU
   (11 `fld`/11 `fstp`, frame `0x1B8`, 115 movs). Tried source shapes:
   direct scalar expressions, 8 named `RAIN_VEC3` locals (with and without
   inline `operator+`/constructors), local `RAIN_VERTEX` temporaries, explicit
   per-vertex base copies, aggregate-constructor form, local `VEC3[8]` array,
   and `CVECTOR`-style union/operator form; none reproduced the reference's
   duplicated stack temporaries (best instruction count was 238 in an array
   form, still 11 `fld`). The runtime behaviour is identical; `.text` is
   `0x270` shorter, `.data` exact. This is the one large compiler stack-temp
   materialisation residue rather than a missing statement/handler.
4. **`RAIN::Realize` 75.52 (raw), 193 instructions vs 191.** Same 5 `_rand`
   calls, sea `GetHeight` call, all loops/conditions, drop/splash struct copies
   and compaction. Differences: frame `0x28` vs `0x2C` (view coords at
   `+0x2C..0x34` vs `+0x24..0x2C`; dt at `+0x14` vs `+0x10`; local
   drop/splash slots shifted by 4), and the splash spawn schedules
   `view.x + dx` before the second `_rand` call in ours (reference stores dx
   at `+0x30` across the call and adds x afterwards); the local `RAIN_SPLASH`
   copy emits the timer copy `[edx+0xC]=edi` and later `timer=0`, the two
   extra instructions over the reference (which writes x/y/z individually and
   timer after GetHeight). Same rand expression decomposition (`fmul 1/32767`,
   `fmul 8/0.8`, `fsub 4/0.4`) — using a local `r` for the quotient was
   required to keep the reference's two multiplies instead of a folded
   constant.

## Gotchas / review notes

- The reference's `Init` copies three uninitialised stack dwords into the 100
  initial drops; we reproduce that exactly with a local `RAIN_DROP origin`
  (warning C4700). This is reference behaviour, not a dummy variable.
- `RAIN::Init` bug: context 3 lookup is followed by a second null check on
  `m_service` (not `m_sound`); reproduced verbatim.
- `RAIN_VERTEX` pads (+0x0C..+0x14) are never written by reference; our code
  likewise leaves them untouched (the local `verts` array is copied whole).
- Target flags: default `[]` is best; `/Op` breaks `RAIN_BASE::SetValue`
  (FIld/FSTP order) and was reverted. `/Ow`, `/Od/Og/.../Ob2` produced the
  same code for this source.
- The source files are `sd1_source/Rain/RAIN.h`, `a_base.cpp`, `b_rain.cpp`;
  `tools/recon/targets.json` needs no Rain `cflags` change (Rich already
  `COMPILER-MATCH` on the default build).
