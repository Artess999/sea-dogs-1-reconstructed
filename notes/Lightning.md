# Lightning - procedural lightning strike entity

Status: **IN PROGRESS** (2026-12-15). First pass done: **20/20** catalogued
module bodies implemented and matched, `datacmp` 0 variables / 0 issues,
`verexp` empty, all three vtables 100%, Rich `COMPILER-MATCH` (identical
entries and counts), PE audit clean in the module range. Sixteen functions and
all three tables are exact; the four open rows are compiler scheduling /
stack-slot / register tie-breaks (`LIGHTNING::f4` 91.72,
`LIGHTNING::GenerateStrike` 43.32, `LIGHTNING::AddSegment` 44.48,
`LIGHTNING::DrawThunder` 84.75), with every reference call, field store,
constant, loop and branch present.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **93.21%**, Progress **93.21%**, Implemented 20/20 (effective sum 18.642578; 4 rows below 100) |
| `datacmp --all` | 0 variables, 0 issues (no module globals; the two `.data` literals match bytes and offsets) |
| `verexp` | empty |
| `vtable` | 3 tables, 100% (`0x10007098`, `0x100070c4`, `0x100070e8`) |
| `.text` | ref `0x52e2`, accepted/analysis `0x5272` (0x70 short; accepted and analysis equal) |
| `.rdata` | ref `0x8df`, accepted `0x8df` (same size), analysis `0x8ff` (debug directory) |
| `.data` | ref/accepted/analysis `0xd20` (same size; module literal block matches) |
| `.reloc` | ref `0x5c0`, ours `0x5c2` |
| toolchain | VS6 **SP3** (`C2` 12.00.8447, `C1`/`C1XX` 12.00.8472, `CL` 12.00.8168, `LINK` 6.00.8447) + RTM `VC98\LIB`, `/ML /GX-`; 2 TUs (`0x0b/8447` x2); target flag `/Ow`; Rich `COMPILER-MATCH` (all 7 entries and counts identical) |
| analysis parity | `.text` `0x5272` bytes on both sides (`build_debug_vc6.py`) |
| structure audit | module range `0x10001000..0x1000224f`: no `code`/`unclassified` span and no strong structure-only start; first audit span is CRT `0x10004237`; `structure_only_outside` is only weak CRT `0x10005b78`; `blindspots`: `gap-unexplained` 1 (0 with non-padding bytes), 0 strong |

## Inventory

`ref_inventory.py`: 131 bodies, **21 module**, 110 library, **0 unknown**;
export `0x10001150` (`?CreateEntity@@YAPAVEntity@@XZ`, takes no argument and
returns `new LIGHTNING`). The module code prefix is
`0x10001000..0x1000224f`; the two module objects' own code ends at
`0x10002242` and the CRT starts at `0x10002250` (`??3`).

One of the inventory's 21 "module" bodies, `0x100022b9` (10 B), is the CRT
`_srand` body (stores its argument in the CRT `_holdrand` global at
`0x1000805c`, plain `retn` cdecl), reached from `LIGHTNING::Realize`'s
`srand(GetTickCount())`. IDA named it `sub_100022B9` and the reachability walk
classified it module, but it is the CRT library object beside `_rand`
(`0x100022c3`, 30 B). Our PDB emits `_srand` at its matching CRT position; the
catalogue marks `0x100022b9` **LIBRARY** `_srand` (full `reccmp` row 100%) and
marks `_rand`, `__ftol`, `??3`, `??2`, `__fpmath`, `__CRT_INIT@12`,
`__DllMainCRTStartup@12` as LIBRARY too. `--check-catalogue` reports no missing
module body (`module bodies: 21, marked: 28`; its extra list is the seven
library bodies at `0x10002250`, `0x1000225b`, `0x100022ab`, `0x100022c3`,
`0x100022e4`, `0x1000230b`, `0x100023c3`, with `0x100022b9` counted as marked
because it is in the module class).

| ref address | size | body | catalogue symbol | row |
|---|---:|---|---|---:|
| 0x10001000 | 69 | `LIGHTNING_BASE::LIGHTNING_BASE` - vptr, zero quad/104/value, `m_18=1`, `m_handle=-1` | `??0LIGHTNING_BASE@@QAE@XZ` | 100 |
| 0x10001050 | 5 | Entity folded `ret 4` return-0 group | `?Execute@Entity@@UAEKK@Z` (PDB survivor) | 100 |
| 0x10001060 | 32 | Entity scalar deleting destructor (stores Entity vtable) | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x10001080 | 5 | Entity `Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x10001090 | 5 | Entity folded `ret 8` return-0 group | `?f4@Entity@@UAEKKK@Z` (PDB survivor) | 100 |
| 0x100010a0 | 5 | Entity `f5` (`xor eax,eax; ret 0Ch`) | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x100010b0 | 15 | base `Init`: `m_flags=0x10; return 1` | `?Init@LIGHTNING_BASE@@UAEKPAX@Z` | 100 |
| 0x100010c0 | 5 | base folded `ret 4` return-0 (Realize/ProcessMessage) | `?Realize@LIGHTNING_BASE@@UAEKK@Z` (PDB survivor) | 100 |
| 0x100010d0 | 68 | base `Set6`: six floats into `+0x140` | `?Set6@LIGHTNING_BASE@@UAEKMMMMMM@Z` | 100 |
| 0x10001120 | 23 | base `SetValue`: `m_value[index]=value` | `?SetValue@LIGHTNING_BASE@@UAEKKM@Z` | 100 |
| 0x10001140 | 8 | base `f4`: `mov eax,1; ret 8` | `?f4@LIGHTNING_BASE@@UAEKKK@Z` | 100 |
| 0x10001150 | 41 | `CreateEntity`: `new 0xC7AC`, base ctor, derived vptr | `?CreateEntity@@YAPAVEntity@@XZ` | 100 |
| 0x10001180 | 30 | derived scalar deleting destructor (calls `~LIGHTNING`, deletes if bit 1) | `??_GLIGHTNING@@UAEPAXI@Z` | 100 |
| 0x100011a0 | 42 | `LIGHTNING::~LIGHTNING`: release `m_handle` through service v39 | `??1LIGHTNING@@UAE@XZ` | 100 |
| 0x100011d0 | 329 | `LIGHTNING::Init`: two services (context 2/3), two view lookups, `lightning.tf`, quad reset, fields | `?Init@LIGHTNING@@UAEKPAX@Z` | 100 |
| 0x10001320 | 220 | `LIGHTNING::Realize`: 5-10 s timer, `srand(GetTickCount())`, reset, `GenerateStrike`, activate | `?Realize@LIGHTNING@@UAEKK@Z` | 100 |
| 0x10001400 | 598 | `LIGHTNING::f4`: boss/thunder timer, progress/life, quad handle/position/scale, mesh/state draws | `?f4@LIGHTNING@@UAEKKK@Z` | 91.72 |
| 0x10001660 | 896 | `LIGHTNING::GenerateStrike`: main bolt chain + 2-5 x 2-5 branch chains through `AddSegment` | `?GenerateStrike@LIGHTNING@@QAEXXZ` | 43.32 |
| 0x100019e0 | 1575 | `LIGHTNING::AddSegment`: clamp, 8 vertices / 4 texture triangles, cursors, path point | `?AddSegment@LIGHTNING@@QAEXULIGHTNING_VEC3@@0@Z` | 44.48 |
| 0x10002010 | 562 | `LIGHTNING::DrawThunder`: four render states, two 3-vertex flash triangles via v12, restore states | `?DrawThunder@LIGHTNING@@QAEKK@Z` | 84.75 |

Two translation units: `a_base.cpp` (LIGHTNING_BASE ctor/base methods; Entity
inline stubs) and `b_lightning.cpp` (CreateEntity, destructor, LIGHTNING
methods and helpers). Folded Entity/base stub names are the PDB survivors
listed above; `??_GLIGHTNING@@UAEPAXI@Z` and `??_ELIGHTNING@@UAEPAXI@Z` are
ICF aliases at the same address, as are `??_GEntity` and `??_EEntity`.

## Object layout (0xC7AC)

Base prefix (0x158 bytes, the same shape as BALLISTIC_BASE):

```
+0x004 m_id  +0x008 m_8  +0x00C m_flags  +0x010 m_handle0 (ctor -1)
+0x014 m_14  +0x018 m_18 (ctor 1)        +0x034 m_34  +0x050 m_50
+0x084 m_quad[4][4] (0x40): zeroed by ctor; Init/trigger zero then write
      m_quad[0][0], m_quad[1][1], m_quad[2][2] = 1.0f (loop 3, stride 0x14)
+0x104 m_104[3]  +0x110 m_110[3]  +0x11C m_11C[3]  +0x128 m_128[3]
+0x134 m_134  +0x138 m_138  +0x13C m_13C
+0x140 m_value[6] (Set6/SetValue)
```

Derived fields:

```
+0x158 dword m_timer            5-10 s storm/reset accumulator (unsigned compare)
+0x15C long  m_handle           active sprite handle (init -1; released on life end/dtor)
+0x160 long  m_texture          "lightning.tf" handle
+0x164 dword unused
+0x168 int   m_pointCount       0..128; path points stored in m_points
+0x16C int   m_life             starts 5; decremented when progress reaches pointCount
+0x170 int   m_progress         +2 per nonzero f4 delta; clamps to pointCount
+0x174 int   m_triangleCursor   0..512, +4 per AddSegment
+0x178 int   m_vertexCursor     0..1024, +8 per AddSegment
+0x17C byte  m_active           set at end of Realize trigger
+0x17D byte  m_quadVisible      sprite quad position copied once per bolt
+0x17E byte  m_thunder          1 after bolt ends; thunder sound path in f4
+0x17F byte  pad
+0x180 LIGHTNING_VEC3 m_points[128]         12 B each (0x600)
+0x780 LIGHTNING_VERTEX m_vertices[1024]    40 B each (0xA000)
+0xA780 LIGHTNING_TRIANGLE m_triangles[512] 16 B each (0x2000)
+0xC780 LIGHTNING_MESH m_mesh              7 dwords: mode, vertices, triangles,
       vertexCount, triangleCount, 1, -1
+0xC79C LIGHTNING_VIEW *m_view
+0xC7A0 VAPI *m_api              (Init arg; +0xC7A0)
+0xC7A4 SERVICE *m_service       context 2 (renderer)
+0xC7A8 SERVICE *m_sound         context 3 (sound service, "thunder")
```

`m_points` are written by `AddSegment` at `[count]` (base `+0x180`, 12*count)
and read by `f4` at `m_points[m_progress + 2]` (reference byte offset
`12*(progress + 34)`); both offsets are reproduced. `LIGHTNING_VERTEX` has
position at `+0x00`, unused pad at `+0x0C`, `u/v` at `+0x18/+0x1C`, colours
`0x00555555`/`0xFF606060` at `+0x20/+0x24`. `LIGHTNING_TRIANGLE` is
`{v0,v1,v2,texture}`. `LIGHTNING_QUAD` has `m_08=2`, position at `+0x0C`,
`m_34=0`, `m_30=3.0f`, scale `{1.0,0.8,0.8}` at `+0x24`.

## Behaviour

- **Init**: stores `m_api`; null fails. Gets `v50(2)` -> `v59` service
  (`m_service`), `v75(0)` view (`m_view`), `v50(3)` -> `v59` (`m_sound`), each
  checked non-null. Sets `m_flags=9`, loads `"lightning.tf"` via service v06
  (must be > 0), reloads `v75(0)`, resets `m_quad` (identity upper 3x3) and
  zeroes cursors/counters/flags, `m_handle=-1`. Returns 1.
- **Realize**: if inactive, `m_timer += delta`; when `m_timer >
  rand()*3000/32767 + 5000`, calls `srand(GetTickCount())`, resets quad and
  all storm state (including `m_life=5`), calls `GenerateStrike()` and sets
  `m_active=1`. Returns 0.
- **f4**: if inactive returns -1. If `m_thunder`: timer path at `>=`
  threshold emits `m_sound->v01("thunder", 0, 0)` and clears visible/thunder/
  active/timer, returns 1. Otherwise on nonzero delta advances progress by 2;
  at `>= pointCount` clamps and decrements life, calling `DrawThunder(1)`
  while new life > 2 and `DrawThunder(0)` for new life 1-2, then on life <= 0
  releases `m_handle` via m_service v39, sets `m_handle=-1` and `m_thunder=1`.
  Stores `4*progress`/`8*progress` into mesh descriptor counts; if
  `m_handle==-1` creates it via service v38; if handle >= 0 and quad not yet
  visible, obtains the quad via v40 and fills `m_08=2`, `m_34=0`, `m_30=3.0`,
  copies `m_points[m_progress+2]`, scale `{1.0,0.8,0.8}`, sets visible; then
  always calls service v35(`m_quad`), v27(0x0E,0), v27(0x0F,0), v27(0x1B,0),
  v13(`m_mesh`), v27(0x0E,1); returns 0.
- **GenerateStrike**: angle from `0.6 - rand()/32767*1.2 + view.f28`, radius
  from `rand()/32767*150 + 50`, start point from sin/cos around view
  (`view.m_18`/`view.m_20`), height `rand()/32767*30 + 70`. Main chain steps
  down by `6..12` in y (random) with `half = ny*8*0.01`, x/z offsets in
  `[-half, +half]` around the current point, calling `AddSegment(current,
  next)` and repeating while `next.y > 0.06`. Then picks outer/inner counts
  `2..6`; each outer iteration selects a random existing path point
  `m_points[rand/32767*(pointCount-2)]` and runs an inner chain of the same
  step builder from it. Finally fills mesh `{1,-1,0,&m_triangles,&m_vertices}`.
- **AddSegment**: if vertexCursor < 1024 and triangleCursor < 512: clamps
  `b.y` to 0.05 if below, writes 8 vertices around the two endpoints with
  `±0.35` offsets (z offsets on vertices 0-3, x offsets on 4-7), u/v corners
  and both colours; writes 4 triangles `{0,1,2}`, `{0,2,3}`, `{4,5,6}`,
  `{4,6,7}` with texture; advances cursors by 8/4; stores `a` into
  `m_points[m_pointCount]` and increments it.
- **DrawThunder**: four v27 states `(0x0F,0)/(0x1B,1)/(0x13,2)/(0x14,2)`;
  builds two 3-vertex flash triangles from `view.m_30..m_3C` (0.001/0.5/
  colours 0x00808080/0xFF000000, uv corners), each drawn by service v12 with
  `m_texture`; restores v27(0x0E,1), returns v27(0x1B,0).

## Toolchain and data

Reference `.data` literal block starts at `0x10008030`: `"lightning.tf"`
(13 B) then `"thunder"` (8 B) after the CRT globals; `.data` size is `0xd20`
on both sides and the two literals land at the same offsets. `.rdata`
accepted size equals the reference `0x8df` (three vtables at
`0x10007098/0x100070c4/0x100070e8` plus the 16 float constants
`0x10007114..0x10007153`); analysis is `0x8ff` due to the debug directory.
Target flags are the default `/ML /W3 /O2 /GX-` plus `/Ow`; `/Ow` closed the
effective `Init` row and raised `f4` 89.35 -> 91.72 (overall 92.59 -> 93.21
before the final source shaping). Rich entries are identical including counts:
`0x10000` x39, `0x420ff` (LNK 5.12 x1), `0xa1fe8` (C 8168 x40), `0xb1fe8` (C++
8168 x3), `0xb20ff` (C++ 8447 x2 = two module TUs), `0xe1c83` (MASM x10),
`0x131f62` (LINK x3).

## Residues

1. **`LIGHTNING::f4` 91.72 (598-byte reference body).** All service calls
   (`v01("thunder")`, v38/v39/v40, v35(`m_quad`), v27 states, v13(`m_mesh`)),
   quad fields, mesh progress stores and life/event branches are present. The
   remaining diff is the `if (delta)` progress/life block: the reference keeps
   the new progress in `ecx` and compares before storing (ours loads
   `pointCount` earlier and uses `eax`), the life branch is laid out with
   `cmp/jle` in the opposite order, and the quad position/scale copy schedule
   around `m_quadVisible` differs by a few instructions. No missing call,
   store or branch.
2. **`LIGHTNING::GenerateStrike` 43.32 (896-byte reference body).** All
   random draws, `sin`/`cos`, the main chain loop, outer/inner branch loops,
   both `AddSegment` call blocks and the final mesh descriptor stores are
   present. Reference keeps three copies of `-half` (`var_34/var_30/var_2C`)
   and recomputes `half - neg` for x and z with a `0x38` stack frame; our
   compiler coalesces the duplicate and uses a `0x34` frame, and schedules
   the negative-temp/subtract order differently. Every reference constant,
   call and store has a counterpart; this is a compiler CSE/stack-slot/
   operand-order residue, not missing logic.
3. **`LIGHTNING::AddSegment` 44.48 (1575-byte reference body).** All eight
   vertex records (7 fields each), four triangle records, both cursor
   increments and the path point store are present and use the same
   repeated `m_vertices[m_vertexCursor]` addressing (the reference reloads
   `[this+0x178]` per store). The reference spills intermediate corner
   values into a `0x14` local frame and reloads them (`a.x/a.y/...`,
   `±0.35` offsets); our /O2 build stores the computed values directly
   without those spills (1488 bytes, 87 bytes shorter), so the remaining
   difference is x87 spill/scheduling and frame shape, not a missing store,
   triangle, constant or cursor update.
4. **`LIGHTNING::DrawThunder` 84.75 (562-byte reference body).** All four
   initial v27 states, both v12 triangle submissions, the two final v27 states
   and the returned `v27(0x1B,0)` value match. The only diff is instruction
   order: the reference writes each vertex's colour pair before its
   `fild`/coordinate loads and schedules the push/texture load around them;
   ours schedules the colour stores two instructions later (same stack
   offsets/values). Register roles and tail match; no missing call or store.
5. **`Init` raw 100.00 effective 100**; `LIGHTNING_BASE::Init` is raw 100.00
   (no `*` marker after `/Ow`), all other base/Entity/destructor rows exact.
6. **Diagnostics outside acceptance.** `.text` is `0x5272` against `0x52e2`
   (0x70 short: f4/f4 helpers/Generate/AddSegment/Draw sizes account for it),
   `.reloc` `0x5c2` against `0x5c0`; `.rdata` accepted and `.data` sizes
   match; analysis `.rdata` is +0x20 from the debug directory. Rich is
   `COMPILER-MATCH`, full 7-entry set and counts identical.

## Audit

`blindspots --module Lightning`: 131 reference procedures, 28 annotated at
start, 0 interior-only, 0 documented-unannotated, 103 blind (all CRT/library
at or after `0x10002250`), `gap-unexplained` 1 (**0 with non-padding bytes**),
0 strong structure-only starts, Ghidra 110 procedures / 110 same-start /
21 IDA-only / 0 Ghidra-only. `structure_audit --module Lightning`:
`span_classes` has 33 spans, all outside the module range (first span
`0x10004237` CRT padding): 21 padding, 4 data, 1 code, 7 unclassified;
module range `0x10001000..0x1000224f` therefore has no `code`/`unclassified`
span and no strong structure-only start. `structure_only_outside` is only
weak `0x10005b78` (CRT, 36 B); `structure_only_strong` is empty. All 20
module bodies carry `FUNCTION` markers on their real starts; `0x100022b9`
is marked `LIBRARY` `_srand` and verified 100% in the full report.
