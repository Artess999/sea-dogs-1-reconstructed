# Lightning - procedural lightning strike entity

Status: **CLOSED** (2026-12-25). All **20/20** catalogued module bodies are
implemented and exact at 100.00%, `datacmp` 0 variables / 0 issues, `verexp`
empty, all three vtables 100%, Rich `COMPILER-MATCH` (identical entries and
counts), and the PE audit is clean in the module range.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented 20/20 |
| `datacmp --all` | 0 variables, 0 issues (no module globals; the two `.data` literals match bytes and offsets) |
| `verexp` | empty |
| `vtable` | 3 tables, 100% (`0x10007098`, `0x100070c4`, `0x100070e8`) |
| `.text` | ref `0x52e2`, accepted/analysis `0x52e2` (same size and bytes) |
| `.rdata` | ref `0x8df`, accepted `0x8df` (same size), analysis `0x8ff` (debug directory) |
| `.data` | ref/accepted/analysis `0xd20` (same size; module literal block matches) |
| `.reloc` | ref `0x5c0`, ours `0x5c0` |
| toolchain | VS6 **SP3** (`C2` 12.00.8447, `C1`/`C1XX` 12.00.8472, `CL` 12.00.8168, `LINK` 6.00.8447) + RTM `VC98\LIB`, `/ML /GX-`; 2 TUs (`0x0b/8447` x2); target flag `/Ow`; Rich `COMPILER-MATCH` (all 7 entries and counts identical) |
| analysis parity | `.text` `0x52e2` bytes on both sides (`build_debug_vc6.py`) |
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

| ref address | size | body (report row) | catalogue symbol | row |
|---|---:|---|---|---:|
| 0x10001000 | 69 | `GAME_ENTITY::GAME_ENTITY` - vptr, zero quad/104/value, `m_18=1`, `m_handle=-1` | `??0GAME_ENTITY@@QAE@XZ` | 100 |
| 0x10001050 | 5 | `Entity::ProcessMessage(unsigned char *)`, folded `ret 4` return-0 group | `?ProcessMessage@Entity@@UAEJPAE@Z` | 100 |
| 0x10001060 | 32 | `Entity` scalar deleting destructor (stores Entity vtable) | `??_EGAME_ENTITY@@UAEPAXI@Z` | 100 |
| 0x10001080 | 5 | `Entity::Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x10001090 | 5 | `Entity::Realize`, folded `ret 8` return-0 group | `?Realize@Entity@@UAEJKJ@Z` | 100 |
| 0x100010a0 | 5 | `Entity::ProcessMessage(dword,dword,dword)` (`xor eax,eax; ret 0Ch`) | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x100010b0 | 15 | `GAME_ENTITY::Init`: `m_flags=0x10; return 1` | `?Init@GAME_ENTITY@@UAEHPAX@Z` | 100 |
| 0x100010c0 | 5 | `GAME_ENTITY::ProcessMessage` (folded `ret 4`, return-0) | `?Execute@GAME_ENTITY@@UAEJK@Z` | 100 |
| 0x100010d0 | 68 | `GAME_ENTITY::SetAllValues` (`Set6`): six floats into `+0x140` | `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z` | 100 |
| 0x10001120 | 23 | `GAME_ENTITY::SetValue`: `m_value[index]=value` | `?SetValue@GAME_ENTITY@@UAEKKM@Z` | 100 |
| 0x10001140 | 8 | `GAME_ENTITY::Realize`: `mov eax,1; ret 8` | `?Realize@GAME_ENTITY@@UAEJKJ@Z` | 100 |
| 0x10001150 | 41 | `CreateEntity`: `new 0xC7AC`, base ctor, derived vptr | `?CreateEntity@@YAPAVEntity@@XZ` | 100 |
| 0x10001180 | 30 | `LIGHTNING` scalar deleting destructor (calls `~LIGHTNING`, deletes if bit 1) | `??_GLIGHTNING@@UAEPAXI@Z` | 100 |
| 0x100011a0 | 42 | `LIGHTNING::~LIGHTNING`: release `m_handle` through service v39 | `??1LIGHTNING@@UAE@XZ` | 100 |
| 0x100011d0 | 329 | `LIGHTNING::Init`: two services (context 2/3), two view lookups, `lightning.tf`, quad reset, fields | `?Init@LIGHTNING@@UAEHPAX@Z` | 100 |
| 0x10001320 | 220 | `LIGHTNING::Execute`: 5-10 s timer, `srand(GetTickCount())`, reset, `GenerateStrike`, activate | `?Execute@LIGHTNING@@UAEJK@Z` | 100 |
| 0x10001400 | 598 | `LIGHTNING::Realize`: boss/thunder timer, progress/life, quad handle/position/scale, mesh/state draws | `?Realize@LIGHTNING@@UAEJKJ@Z` | 100 |
| 0x10001660 | 896 | `LIGHTNING::GenerateStrike`: main bolt chain + 2-5 x 2-5 branch chains through `AddSegment` | `?GenerateStrike@LIGHTNING@@QAEXXZ` | 100 |
| 0x100019e0 | 1575 | `LIGHTNING::AddSegment`: clamp, 8 vertices / 4 texture triangles, cursors, path point | `?AddSegment@LIGHTNING@@QAEXUCVECTOR@@0@Z` | 100 |
| 0x10002010 | 562 | `LIGHTNING::DrawThunder`: four render states, two 3-vertex flash triangles via v12, restore states | `?DrawThunder@LIGHTNING@@QAEXK@Z` | 100 |

Two translation units: `a_base.cpp` (GAME_ENTITY ctor/base methods; Entity
inline stubs) and `b_lightning.cpp` (CreateEntity, destructor, LIGHTNING
methods and helpers). Folded Entity/GAME_ENTITY stub names are the current
report/PDB survivors listed above; `??_GLIGHTNING@@UAEPAXI@Z` and
`??_ELIGHTNING@@UAEPAXI@Z` are ICF aliases at the same address, and the shared
Entity destructor is `??_EGAME_ENTITY@@UAEPAXI@Z` in the catalogue.

## Object layout (0xC7AC)

Base prefix (0x158 bytes, the same shape as GAME_ENTITY):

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
+0x170 int   m_progress         +2 per nonzero Realize delta; clamps to pointCount
+0x174 int   m_triangleCursor   0..512, +4 per AddSegment
+0x178 int   m_vertexCursor     0..1024, +8 per AddSegment
+0x17C byte  m_active           set at end of Realize trigger
+0x17D byte  m_quadVisible      sprite quad position copied once per bolt
+0x17E byte  m_thunder          1 after bolt ends; thunder sound path in Realize
+0x17F byte  pad
+0x180 CVECTOR m_points[128]         12 B each (0x600)
+0x780 LIGHTNING_VERTEX m_vertices[1024]    40 B each (0xA000)
+0xA780 LIGHTNING_TRIANGLE m_triangles[512] 16 B each (0x2000)
+0xC780 LIGHTNING_MESH m_mesh              7 dwords: mode, vertices, triangles,
       vertexCount, triangleCount, 1, -1
+0xC79C ENGINE_CAMERA_RECORD *m_view
+0xC7A0 VAPI *m_api              (Init arg; +0xC7A0)
+0xC7A4 SERVICE *m_service       context 2 (renderer)
+0xC7A8 SERVICE *m_sound         context 3 (sound service, "thunder")
```

`m_points` are written by `AddSegment` at `[count]` (base `+0x180`, 12*count)
and read by `LIGHTNING::Realize` at `m_points[m_progress + 2]` (reference byte offset
`12*(progress + 34)`); both offsets are reproduced. `LIGHTNING_VERTEX` has
position at `+0x00`, the untouched normal tail `m_normalX/Y/Z` at
`+0x0C..+0x17`, `u/v` at `+0x18/+0x1C`, colours
`0x00555555`/`0xFF606060` at `+0x20/+0x24`. `LIGHTNING_TRIANGLE` is
`{v0,v1,v2,texture}`. `LIGHTNING_QUAD` has `m_kind=2`, position at `+0x0C`,
colour `{1.0,0.8,0.8}` at `+0x24`, `m_scale=3.0f` at `+0x30`, `m_exponent=0` at `+0x34`.

## Behaviour

- **Init**: stores `m_api`; null fails. Gets `v50(2)` -> `v59` service
  (`m_service`), `v75(0)` view (`m_view`), `v50(3)` -> `v59` (`m_sound`), each
  checked non-null. Sets `m_flags=9`, loads `"lightning.tf"` via service v06
  (must be > 0), reloads `v75(0)`, resets `m_quad` (identity upper 3x3) and
  zeroes cursors/counters/flags, `m_handle=-1`. Returns 1.
- **Execute**: if inactive, `m_timer += delta`; when `m_timer >
  rand()*3000/32767 + 5000`, calls `srand(GetTickCount())`, resets quad and
  all storm state (including `m_life=5`), calls `GenerateStrike()` and sets
  `m_active=1`. Returns 0.
- **Realize**: if inactive returns -1. If `m_thunder`: timer path at `>=`
  threshold emits `m_sound->v01("thunder", 0, 0)` and clears visible/thunder/
  active/timer, returns 1. Otherwise on nonzero delta advances progress by 2;
  at `>= pointCount` clamps and decrements life, calling `DrawThunder(1)`
  while new life > 2 and `DrawThunder(0)` for new life 1-2, then on life <= 0
  releases `m_handle` via m_service v39, sets `m_handle=-1` and `m_thunder=1`.
  Stores `4*progress`/`8*progress` into mesh descriptor counts; if
  `m_handle==-1` creates it via service v38; if handle >= 0 and quad not yet
  visible, obtains the quad via v40 and fills `m_kind=2`, `m_exponent=0`,
  `m_scale=3.0`, copies `m_points[m_progress+2]`, colour `{1.0,0.8,0.8}`, sets visible; then
  always calls service v35(`m_quad`), v27(0x0E,0), v27(0x0F,0), v27(0x1B,0),
  v13(`m_mesh`), v27(0x0E,1); returns 0.
- **GenerateStrike**: angle from `0.6 - rand()/32767*1.2 + view.m_vecB.y`, radius
  from `rand()/32767*150 + 50`, start point from sin/cos around view
  (`view.m_vecA.x`/`view.m_vecA.z`), height `rand()/32767*30 + 70`. Main chain steps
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
  builds two 3-vertex flash triangles from `view.m_rect` (`left/top/right/
  bottom` at +0x30..+0x3C; 0.001/0.5/colours 0x00808080/0xFF000000, uv
  corners), each drawn by service v12 with
  `m_texture`; restores v27(0x0E,1), returns v27(0x1B,0).

## Toolchain and data

Reference `.data` literal block starts at `0x10008030`: `"lightning.tf"`
(13 B) then `"thunder"` (8 B) after the CRT globals; `.data` size is `0xd20`
on both sides and the two literals land at the same offsets. `.rdata`
accepted size equals the reference `0x8df` (three vtables at
`0x10007098/0x100070c4/0x100070e8` plus the 16 float constants
`0x10007114..0x10007153`); analysis is `0x8ff` due to the debug directory.
Target flags are the default `/ML /W3 /O2 /GX-` plus `/Ow`; `/Ow` closed the
effective `Init` row and raised `Realize` 89.35 -> 91.72 (overall 92.59 ->
93.21 before the final source shaping). Rich entries are identical including counts:
`0x10000` x39, `0x420ff` (LNK 5.12 x1), `0xa1fe8` (C 8168 x40), `0xb1fe8` (C++
8168 x3), `0xb20ff` (C++ 8447 x2 = two module TUs), `0xe1c83` (MASM x10),
`0x131f62` (LINK x3).

## Residues

1. No open residues; every module row is 100.00%. `LIGHTNING::GenerateStrike`
   matches exactly with the loop scratch `spread` declared at function scope
   and `negSpreadZ` declared after the x-coordinate computation; this
   reproduces the reference `0x38` frame, the three `-spread` spills
   (`var_34/var_30/var_2C`) and the x/z expression schedule.
2. **`Init` raw 100.00 effective 100**; `GAME_ENTITY::Init` is raw 100.00
   (no `*` marker after `/Ow`), all other base/Entity/destructor rows exact.
   `LIGHTNING::DrawThunder` is 100.00: the reference writes each vertex's
   colour pair before its coordinate loads, and the method is `void` (the
   reference tail leaves `SetRenderState`'s `eax` untouched, with no
   `xor eax,eax`; callers ignore the value). `LIGHTNING::AddSegment` is
   100.00: its corner offsets are the inline `CVECTOR` addition expressions
   (`start + CVECTOR(...)`), which produce the reference `0x14` stack frame
   and x87 spill layout, and each triangle stores its fields from
   `m_vertexCursor` directly.
3. **Diagnostics outside acceptance.** `.text` matches the reference size
   `0x52e2`; `.reloc` matches at `0x5c0`; `.rdata` accepted and `.data` sizes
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

- The lightning path points, quad vectors and `AddSegment` parameters use the
  original common `CVECTOR` (`COMMON_H/cvector.h`).

## Style-rule audit (Lightning)

- Tree state: branch `main`, HEAD `c5999e20`; unstaged batch S-3 edits (SM-05).
- Scanner: `python tools\recon\style_rules_scan.py --module Lightning --include-exempt --json %TEMP%\opencode\style-audit-after-s3.json`
- Summary: before candidate=4 (r6 2, r7 2) -> after candidate=2 (r6 2); fixed 2, retained documented exception 2. Final global scan candidate 432; Lightning candidate 2.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-5 | 0 | 0 | - | - |
| 6 names | 2 | 2 | exception 2 | `LIGHTNING.h:26-27` `LIGHTNING_VERTEX::u/v` conventional D3D texture coordinates in fixed vertex layout |
| 7 byte-walking | 2 | 2 | fixed 2 | `LIGHTNING.h:16-17` `LIGHTNING_SEGMENT_VERTEX_COUNT 8`/`LIGHTNING_SEGMENT_TRIANGLE_COUNT 4`; `b_lightning.cpp:307-308` use them (8 vertices / 4 triangles per segment) |
| 8 | 0 | 0 | - | - |

- Retained exceptions (documented in 8.53):
  - `LIGHTNING.h:26-27` `LIGHTNING_VERTEX::u/v` texture coordinates.
- Original-engine bug references: none new; GOG patches: none.
- Cross-module checks: `LIGHTNING.h` changed, included only by Lightning sources; only Lightning rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x52e2` bytes on both sides.
  - reccmp --nolib: 20/20 implemented, Accuracy/Progress 100.00% (all rows exact; equal baseline).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 3/3 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: none.

## Original bug fixes (2027-01-02)

- #205: Use m_rect.left/m_rect.top (not swapped top/left) for second flash triangle third vertex.
- #206: Clamp the quad point index to the last valid m_points entry and handle zero point count instead of reading m_points[progress+2] out of bounds.
- #207: Add LIGHTNING constructor initializing handle/service/view/sound/state and guard destructor RemoveLight with m_service check.
- #208: Check GetLight result before writing quad fields.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
