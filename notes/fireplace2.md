# FirePlace2 — rotated two-triangle flame record

Status: **CLOSED** (2026-12-27). 18/18 module bodies implemented and matched,
`datacmp` 0 issues (0 variables), `verexp` empty, all three vtables 100, PE
audit clean. Every row, including `ProcessMessage`, is at raw 100.00;
`reccmp --nolib` reads Accuracy 100.00%, Progress 100.00%, Implemented 18/18.
`.text` parity is `0x49e2` on both sides.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented 18/18 |
| `datacmp --all` | 0 variables, 0 issues |
| `verexp` | empty |
| `vtable` | 3 tables, 100% |
| `.text` | `0x49e2` on both sides |
| `.rdata` | accepted `0x8b0` on both sides; analysis `0x8d0` (debug directory) |
| `.data` | `0xd20` on both sides |
| `.reloc` | `0x58c` on both sides |
| toolchain | VS6 **SP3** (`0x0b/8447` module objects, **two** TUs) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich identical including counts, `COMPILER-MATCH` |

## Inventory

`ref_inventory`: 127 bodies, **18 module**, 109 library, 0 unknown; export
`0x10001150` (`?CreateEntity@@YAPAVEntity@@XZ`, no argument). The module's own
code is the prefix `0x10001000..0x1000197d`; `0x10001980` is `??3`
(operator delete).

| ref address | body | catalogue symbol / report row | row |
|---|---|---|---|
| 0x10001000 | `GAME_ENTITY` ctor (69 B) | `??0GAME_ENTITY@@QAE@XZ` (`GAME_ENTITY::GAME_ENTITY`) | 100 |
| 0x10001050 | `mov eax,1; ret 4` | `?Init@Entity@@UAEHPAX@Z` (`Entity::Init`) | 100 |
| 0x10001060 | folded `ret 8` return-0 group | `?Realize@Entity@@UAEJKJ@Z` (`Entity::Realize`) | 100 |
| 0x10001070 | folded `ret 4` return-0 group | `?Execute@Entity@@UAEJK@Z` (`Entity::ProcessMessage(unsigned long)`) | 100 |
| 0x10001080 | `ret 0C`, returns 0 | `?ProcessMessage@Entity@@UAEJKKK@Z` (`Entity::ProcessMessage(unsigned long, unsigned long, unsigned long)`) | 100 |
| 0x10001090 | shared scalar deleting destructor | `??_EGAME_ENTITY@@UAEPAXI@Z` (report ``Entity::`scalar deleting destructor'``) | 100 |
| 0x100010b0 | base `Init` — `m_0C = 0x10; return 1` | `?Init@GAME_ENTITY@@UAEHPAX@Z` (`GAME_ENTITY::Init`) | 100 |
| 0x100010c0 | base `Execute`/`ProcessMessage` folded | `?ProcessMessage@GAME_ENTITY@@UAEJPAE@Z` (`GAME_ENTITY::ProcessMessage`) | 100 |
| 0x100010d0 | base `SetAllValues` — 6 dwords at +0x140 | `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z` (`GAME_ENTITY::SetAllValues`) | 100 |
| 0x10001120 | base `SetValue` — `m_pos[index] = value` | `?SetValue@GAME_ENTITY@@UAEKKM@Z` (`GAME_ENTITY::SetValue`) | 100 |
| 0x10001140 | base `Realize` — `mov eax,1; ret 8` | `?Realize@GAME_ENTITY@@UAEJKJ@Z` (`GAME_ENTITY::Realize`) | 100 |
| 0x10001150 | `CreateEntity` — `new FIREPLACE2` (0x1A4) | `?CreateEntity@@YAPAVEntity@@XZ` (`CreateEntity`) | 100 |
| 0x10001180 | derived scalar deleting destructor | `??_EFIREPLACE2@@UAEPAXI@Z` (report ``FIREPLACE2::`scalar deleting destructor'``) | 100 |
| 0x100011a0 | derived `~FIREPLACE2` (91 B, out-of-line) | `??1FIREPLACE2@@UAE@XZ` (`FIREPLACE2::~FIREPLACE2`) | 100 |
| 0x10001200 | derived `Init(api)` (232 B) | `?Init@FIREPLACE2@@UAEHPAX@Z` (`FIREPLACE2::Init`) | 100 |
| 0x100012f0 | derived `Realize(delta, long)` - animation + rotated triangles (793 B) | `?Realize@FIREPLACE2@@UAEJKJ@Z` (`FIREPLACE2::Realize`) | 100 |
| 0x10001610 | derived `ProcessMessage` (620 B) | `?ProcessMessage@FIREPLACE2@@UAEJPAE@Z` (`FIREPLACE2::ProcessMessage`) | 100 |
| 0x10001880 | derived `Execute(delta)` (253 B) | `?Execute@FIREPLACE2@@UAEJK@Z` (`FIREPLACE2::Execute`) | 100 |

Vtables: **0x10006098** `GAME_ENTITY` (11 slots), **0x100060c4** `Entity`
(9 slots), **0x100060e8** `FIREPLACE2` (11 slots), all 100.

The second translation unit (`FIREPLACE2_TU2.cpp`) is an empty object, the same
pattern as `FIRE`, `FIRE1` and `Fakels_Group`; it reproduces the two
`0x0b/8447` Rich entries without adding code or data.

## Object layout (0x1A4)

Base prefix (0x158 bytes, identical to the FIRE/FIRE1 family):

```
+0x004  m_04    +0x008 m_08    +0x00C m_flags (0x10 base Init, 0x19 derived)
+0x010  m_handle (ctor -1)     +0x014 m_14   +0x018 m_18 (ctor 1)
+0x084  m_84[0x40 bytes], zeroed by the ctor
+0x104  m_104[3], zeroed by the ctor
+0x140  m_pos[3] + m_dir[3] (six floats, SetAllValues/SetValue and zeroed by ctor)
```

`m_dir.y` at +0x150 is the rotation angle: message type 0x0E writes it from the
fourth payload dword and `Realize` takes its `cos`/`sin`.

Derived fields:

```
+0x158  pad (4 bytes, untouched)
+0x15C  long m_15C            "fire2.tf" texture handle
+0x160  long m_160            texture frame 0..15
+0x164  long m_164            first handle, init -1 (never allocated here)
+0x168  long m_168            v38 node handle allocated by ProcessMessage
+0x16C  long m_16C            sound service handle; Init does NOT initialise it,
                              destructor releases it with v03 if >= 0
+0x170  long m_170            50 ms animation clock
+0x174  long m_174            fade frame count from message type 0x0D
+0x178  float m_178           remaining x offset (payload0 - m_18C)
+0x17C  float m_17C           remaining z offset (payload1 - m_190)
+0x180  byte m_180            ready flag (set by ProcessMessage)
+0x181  byte m_181            Execute toggle (first call returns 0)
+0x184  float m_184           horizontal texture offset, steps 0.25
+0x188  float m_188           vertical texture offset, steps 0.25
+0x18C  float m_18C           radius
+0x190  float m_190           height
+0x194  RENDER_NODE_UNION * m_node  node pointer (from v40, animated in Execute)
+0x198  VAPI * m_api
+0x19C  SERVICE * m_renderer  context 2 (via v50/v59)
+0x1A0  SOUND_API * m_soundService  context 3 (via v50/v59)
```

`RENDER_NODE_UNION` is the same node shape as FIRE1/FAKEL2: kind at `+0x08`,
position at `+0x0C`, colour at `+0x24`, and the two floats at `+0x30`/`+0x34`.

## Interface slots this module proves

| offset | slot | use |
|---|---|---|
| VAPI 0xC8 | v50 | context kind (`2` = renderer, `3` = second service) |
| VAPI 0xEC | v59 | context object |
| SERVICE 0x18 | v06 | renderer: load `"fire2.tf"`; must be `> 0` |
| SERVICE 0x28 | v10 | renderer: `v10(texture, &face[0], 0)` — draws a 3-vertex face |
| SERVICE 0x6C | v27 | renderer: render-state pair |
| SERVICE 0x74 | v29 | renderer: acquire the mutable state record |
| SERVICE 0x78 | v30 | renderer: commit the state record |
| SERVICE 0x98 | v38 | renderer: allocate a mesh-node handle |
| SERVICE 0x9C | v39 | renderer: release a mesh-node handle |
| SERVICE 0xA0 | v40 | renderer: resolve a mesh-node handle |
| SOUND_API 0x0C | v03 | m_soundService: `v03(handle, 0)` in the destructor |

## Behaviour

- `Init`: stores `m_api`, takes `m_renderer` (context 2) and `m_soundService` (context 3),
  bails on a null api/service, sets `m_flags = 0x19`, loads `"fire2.tf"`
  through renderer `v06` (must be `> 0`), clears `m_160`, `m_170`, `m_188`,
  `m_184`, `m_18C`, `m_181`, `m_180`, `m_174`, and sets `m_168 = m_164 = -1`.
  `m_16C` is left untouched.
- `~FIREPLACE2` (out-of-line): if `m_16C >= 0`, calls `m_soundService->v03(m_16C, 0)`;
  releases `m_164` and `m_168` through `m_renderer->v39` when non-negative.
  The scalar deleting destructor calls it and deletes when the low flag bit is
  set.
- `Realize`: returns 0 until `m_180`; advances the 50 ms clock and 16-frame selector
  (`m_160`), steps `m_184`/`m_188` by 0.25 in the unit square (wrapping
  `m_188`); computes `ca = cos(m_dir.y)`, `sa = sin(m_dir.y)`; sets render
  states `0F/0, 1B/1, 13/0A, 14/2, 0E/0`; builds two triangles of 3 vertices
  from `(x,y,z)=m_pos`, radius `r=m_18C`, height `h=m_190`:
  - triangle 1: `(d*ca+x, h+y, z-d*sa)`, `(d*ca+x, y, z-d*sa)`,
    `(e*ca+x, y, z-e*sa)` with `d = r * -0.5f`, `e = r * 0.5f`; all `u=0.5f`,
    `color=0xFFFFFF`, `back=0xFF000000`; texture coords `(m_184, m_188)`,
    `(m_184, m_188+0.25)`, `(m_184+0.25, m_188+0.25)`;
  - draws `v10(m_15C, &face[0], 0)`;
  - triangle 2 reuses face0 and updates face1 to `(e*ca+x, y, z-e*sa)` with
    `(m_184+0.25, m_188+0.25)` and face2 to `(e*ca+x, h+y, z-e*sa)` with
    `(m_184+0.25, m_188)`; draws the same call; restores `0E/1, 1B/0`.
- `ProcessMessage`: null returns -1; copies the 16-byte head; `values` starts
  at `&message->reserved` (`+0x10`). Type `0x0D`: `m_178 = payload0 - m_18C`,
  `m_17C = payload1 - m_190`, `m_174 = payload2`. Type `0x0E`: `m_pos` x/y/z
  from payload 0/1/2, angle `m_dir.y` from 3, radius `m_18C` from 4, height
  `m_190` from 5; zero radius or height returns 0; base node position
  `px = radius*0.5 + m_pos.x + 0.06`, `py = height*0.5 + m_pos.y + 0.09`,
  `pz = m_pos.z - 0.15`; renderer `v29` state `+0 = 0`, `+8 = 0`, `+0xC = 0.33f`,
  colour `(1.0, 1.0, 1.0)` at `+0x10..+0x18`, committed via `v30`; one `v38`
  handle is stored in `m_168`; if non-negative, `pz2 = pz + 0.7`, the `v40`
  node is stored in `m_node` with kind 2, position `(px, py, pz2)`,
  colour `(1.0, 0.46, 0.2)`, `m_30 = 0.0f`, `m_34 = 3.0f`. Every non-error path
  sets `m_180 = 1` and returns 1.
- `Execute`: returns -1 until `m_180`; first call (`m_181 == 0`) sets `m_181 = 1`
  and returns 0; otherwise calls `rand()` (result discarded), clears `m_181`,
  and if `m_174 > 0` with `frames = m_174`: `float ratio =
  (float)((double)delta / (double)frames)`, `dx = ratio * m_178`,
  `dz = ratio * m_17C`, subtracts them from `m_178`/`m_17C`, adds them to
  `m_18C`/`m_190`; when `m_node->m_30 < 0.75f`
  moves it toward 0.75 by `(0.75f - m_30) * (double)delta / (double)frames`;
  then `m_174 = frames - delta`. Returns 1.

## Residues

1. **`Init` raw 100 (closed 2026-12-26).** The reference schedules the
   `m_flags = 0x19` store between the `"fire2.tf"` push and the virtual `v06`
   call; a per-function `#pragma optimize("w", on)` around `Init`, followed by
   `#pragma optimize("", on)`, reproduces that ordering while leaving `Realize`
   and `Execute` on the module's command-line options.
2. **`Realize` raw 100 (closed 2026-12-23).** Each vertex's half-extent is a
   scoped local (`m_radius * -0.5f` / `m_radius * 0.5f`) so C2 does not merge
   the rotated products, and the two height-based y values start at `m_height`
   before the x computation and add `pos.y` afterwards; the face field order
   keeps constants first and `u` after the coordinates. The generated stream is
   202/202 instructions with 0 diff and no missing vertex, field or draw call.
2. **`ProcessMessage` raw 100 (closed 2026-12-27).** The reference schedules
   this function with `/Ow` while the rest of the module remains on the
   command-line options: the file primes function pragmas with a top-level
   `#pragma optimize("w", on)`, enables `"w"` around `Init` and
   `ProcessMessage`, and restores `#pragma optimize("", on)` after each so
   `Realize` and `Execute` keep the command-line options. The 0x0E body builds
   `CVECTOR posValue(...); pos = posValue;` so VC6 keeps the computed x/y in
   callee-saved `edi`/`ebx` and uses the reference `0x28` frame;
   `radiusPtr`/`heightPtr` force the radius/height field stores before the zero
   checks, and `m_node` is written directly (no local `node` pointer) so the
   renderer node field order, colour-base advance and epilogue match
   instruction-for-instruction. In type 0x0D the payload reads assign
   `m_remainingX`/`m_remainingZ` directly, then typed field pointers perform
   the two subtractions; this keeps the reference store/reload order and makes
   the whole row raw 100.
3. **`Execute` raw 100 (closed 2026-12-26).** Declaring `long remainingFrames
   = m_fadeFrames;` before the branch and computing/updating `deltaX` before
   `deltaZ` restores the reference's register roles (ecx = frames, edx = node
   pointer), stack spill of frames and instruction order. Declaring the shared
   quotient as `float ratio` selects the reference's x87 multiply form
   (`fld st(0); fmul [m_178]`) instead of the double-ratio tie-break (`fld
   [m_178]; fmul st(1)`). Compiler-source reading
   (`c2/lower/lower_x87_binary_op.c`, `c2/x87/x87_arith_peephole.c`) confirms
   the two commutative-multiply stack forms; the float-typed ratio matches the
   reference stream at 100%.

## Missed-method audit

`blindspots --module FirePlace2`: 127 procedures, annotated 23 at start, 0
interior-only, `gap-unexplained: 1` (**0 with non-padding bytes**), 0 strong
structure-only starts, 1 outside-IDA start (CRT, not game code).
`structure_audit`: no unexplained span lies in the module range
`0x10001000..0x1000197d`; all unexplained spans and the one outside-IDA start
are CRT code above `0x10003937`. All 18 module bodies carry markers on their
real starts.

- The base position/direction fields, local position and method vectors use
  the original common `CVECTOR` (`COMMON_H/cvector.h`); `SetAllValues` takes
  float parameters with direct x/y/z stores.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `FIREPLACE2.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Style-rule audit (FirePlace2)

- Scanner `style_rules_scan.py --module FirePlace2 --include-exempt`: candidate=0; only standard `likely_exempt` categories (loop index `i`, coordinates, local scratch/layout placeholders; §4/§9.3).
- Retained exceptions: none; `#pragma optimize` uses are documented under Residues.
- Original-engine bug references: #237-#239 and #408 preserved; GOG patches: none.
- No code/data-form exceptions remain; acceptance stays 18/18 at 100.00%.

## Original bug fixes (2027-01-02)

- #237: Added `FIREPLACE2` constructor initializing sound/light handles, pointers, and fields; destructor now checks service pointers before calls.
- #238: `m_node` is initialized, cleared when no light is created, and `Execute` only updates `m_node->m_scale` when `m_node` is non-null.
- #239: Repeated `MSG_ENGINE_SET_DATA (0x0E)` now removes the previous second light handle before allocating a new one.
- #408: `GetLight` result is checked before writing light node fields in `ProcessMessage(0x0E)`.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
