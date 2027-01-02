# FIRE1 — two-triangle flame record

Status: **CLOSED** (2026-12-24). 17/17 module bodies implemented and matched,
`datacmp` 0 issues (0 variables), `verexp` empty, all three vtables 100, PE
audit clean. `reccmp --nolib` reads effective Accuracy **100.00%**, Progress **100.00%**,
Implemented 17/17; raw Accuracy is **99.935002%**. Sixteen of 17 function rows
and all three vtables are raw 100.00; `FIRE1::ProcessMessage` is raw
0.988950 (`effective=true`, compiler spill-order tie-break described under
Residues).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | effective Accuracy **100.00%**, Progress **100.00%**, Implemented 17/17; raw Accuracy **99.935002%** (`FIRE1::ProcessMessage` raw 0.988950, `effective=true`) |
| `datacmp --all` | 0 variables, 0 issues |
| `verexp` | empty |
| `vtable` | 3 tables, 100% |
| `.text` | `0x49b2` on both sides |
| `.rdata` | accepted `0x8ab` on both sides; analysis `0x8cb` (debug directory) |
| `.data` | `0xd20` on both sides |
| `.reloc` | ref `0x58c`, ours `0x588` |
| toolchain | VS6 **SP3** (`0x0b/8447` module objects, **two** TUs) + RTM `VC98\LIB`, `/ML`, `/GX-`, `/Ow` in `targets.json` cflags; Rich identical including counts, `COMPILER-MATCH` |

## Inventory

`ref_inventory`: 126 bodies, **17 module**, 109 library, 0 unknown; export
`0x10001150` (`?CreateEntity@@YAPAVEntity@@XZ`, no argument). The module's own
code is the prefix `0x10001000..0x10001946`; `0x10001950` is `??3`
(operator delete).

| ref address | body | catalogue symbol / report row | row |
|---|---|---|---|
| 0x10001000 | `GAME_ENTITY` ctor (69 B) | `??0GAME_ENTITY@@QAE@XZ` (`GAME_ENTITY::GAME_ENTITY`) | 100 |
| 0x10001050 | shared scalar deleting destructor | `??_EGAME_ENTITY@@UAEPAXI@Z` (report ``Entity::`scalar deleting destructor'``) | 100 |
| 0x10001070 | `mov eax,1; ret 4` | `?Init@Entity@@UAEHPAX@Z` (`Entity::Init`) | 100 |
| 0x10001080 | folded `ret 8` return-0 group | `?Realize@Entity@@UAEJKJ@Z` (`Entity::Realize`) | 100 |
| 0x10001090 | folded `ret 4` return-0 group | `?Execute@Entity@@UAEJK@Z` (`Entity::ProcessMessage(unsigned long)`) | 100 |
| 0x100010a0 | `ret 0C`, returns 0 | `?ProcessMessage@Entity@@UAEJKKK@Z` (`Entity::ProcessMessage(unsigned long, unsigned long, unsigned long)`) | 100 |
| 0x100010b0 | base `Init` — `m_0C = 0x10; return 1` | `?Init@GAME_ENTITY@@UAEHPAX@Z` (`GAME_ENTITY::Init`) | 100 |
| 0x100010c0 | base `Execute`/`ProcessMessage` folded | `?Execute@GAME_ENTITY@@UAEJK@Z` (`GAME_ENTITY::ProcessMessage`) | 100 |
| 0x100010d0 | base `SetAllValues` — 6 dwords at +0x140 | `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z` (`GAME_ENTITY::SetAllValues`) | 100 |
| 0x10001120 | base `SetValue` — `m_pos[index] = value` | `?SetValue@GAME_ENTITY@@UAEKKM@Z` (`GAME_ENTITY::SetValue`) | 100 |
| 0x10001140 | base `Realize` — `mov eax,1; ret 8` | `?Realize@GAME_ENTITY@@UAEJKJ@Z` (`GAME_ENTITY::Realize`) | 100 |
| 0x10001150 | `CreateEntity` — `new FIRE1` (0x1A0) | `?CreateEntity@@YAPAVEntity@@XZ` (`CreateEntity`) | 100 |
| 0x10001180 | derived scalar deleting destructor | `??_EFIRE1@@UAEPAXI@Z` (report ``FIRE1::`scalar deleting destructor'``) | 100 |
| 0x100011f0 | derived `Init(api)` (211 B) | `?Init@FIRE1@@UAEHPAX@Z` (`FIRE1::Init`) | 100 |
| 0x100012d0 | derived `Realize(delta, long)` - animation + two triangles (794 B) | `?Realize@FIRE1@@UAEJKJ@Z` (`FIRE1::Realize`) | 100 |
| 0x100015f0 | derived `ProcessMessage` (717 B) | `?ProcessMessage@FIRE1@@UAEJPAE@Z` (`FIRE1::ProcessMessage`, raw 0.988950, effective true) | 100 |
| 0x100018c0 | derived `Execute(delta)` (134 B) | `?Execute@FIRE1@@UAEJK@Z` (`FIRE1::Execute`) | 100 |

The second translation unit (`FIRE1_TU2.cpp`) is an empty object, the same
pattern as `FIRE`, `Fakel2` and `Fakels_Group`; it reproduces the two
`0x0b/8447` Rich entries without adding code or data.

## Object layout (0x1A0)

Base prefix (0x158 bytes, identical to the FIRE/FAKEL family):

```
+0x004  m_04    +0x008 m_08    +0x00C m_flags (0x10 base Init, 0x19 derived)
+0x010  m_handle (ctor -1)     +0x014 m_14   +0x018 m_18 (ctor 1)
+0x084  m_84[0x40 bytes], zeroed by the ctor
+0x104  m_104[3], zeroed by the ctor
+0x140  m_pos[3] + m_dir[3] (six floats, SetAllValues/SetValue and zeroed by ctor)
```

Derived fields:

```
+0x158  pad (4 bytes, untouched; reserved gap before the derived fields, no reference access)
+0x15C  long m_15C            "fire2.tf" texture handle
+0x160  long m_160            texture frame 0..15
+0x164  long m_164            first mesh-node handle
+0x168  long m_168            second mesh-node handle
+0x16C  long m_16C            "fire_tn" sound handle
+0x170  long m_170            50 ms animation clock
+0x174  dword m_174           delta accumulator for the node flash
+0x178  byte m_178            ready flag (set by ProcessMessage)
+0x17C  float m_17C           horizontal texture offset, steps 0.25
+0x180  float m_180           vertical texture offset, steps 0.25
+0x184  float m_184           height from message payload
+0x188  float m_188           x offset = cos(angle) * radius
+0x18C  float m_18C           z offset = sin(angle) * radius
+0x190  RENDER_NODE_UNION * m_secondNode    second node pointer (animated in Realize)
+0x194  VAPI * m_api
+0x198  SERVICE * m_renderer  context 2 (via v50/v59)
+0x19C  SOUND_API * m_soundService  context 3 (via v50/v59)
```

The vertex `TEXTURED_VERTEX3` (0x20 bytes) is the same shape the other billboard
modules use: `x,y,z, u, color, back, tw, th`. Three of them form the triangle
passed to `SERVICE::v10`.

## Interface slots this module proves

| offset | slot | use |
|---|---|---|
| VAPI 0xC8 | v50 | context kind (`2` = renderer, `3` = sound/event service) |
| VAPI 0xEC | v59 | context object |
| SERVICE 0x18 | v06 | renderer: load a texture by name — `"fire2.tf"`; must be `> 0` |
| SERVICE 0x28 | v10 | renderer: `v10(texture, &face[0], 0)` — draws a 3-vertex face |
| SERVICE 0x6C | v27 | renderer: render-state pair |
| SERVICE 0x74 | v29 | renderer: acquire a mutable state record |
| SERVICE 0x78 | v30 | renderer: commit the state record |
| SERVICE 0x98 | v38 | renderer: allocate a mesh-node handle |
| SERVICE 0x9C | v39 | renderer: release a mesh-node handle |
| SERVICE 0xA0 | v40 | renderer: resolve a mesh-node handle to the node pointer |
| SOUND_API 0x04 | v01 | m_soundService: `v01("fire_tn", &pos, 1)` - start a sound/effect |
| SOUND_API 0x0C | v03 | m_soundService: `v03(handle, 0)` - release it in the destructor |

The mesh node layout is the same `RENDER_NODE_UNION` / `FAKEL2_NODE` shape: kind at
`+0x08`, position at `+0x0C..+0x14`, colour at `+0x24..+0x2C` (`1.0, 0.46,
0.2`), then two floats at `+0x30` and `+0x34`.

## Behaviour

- `Init`: stores `m_api`, takes `m_renderer = v59(v50(2))` and
  `m_soundService = v59(v50(3))` (null checks all three), sets `m_flags = 0x19`,
  loads `"fire2.tf"` through `m_renderer->v06` (returns 0 unless `> 0`), then
  clears `m_160`, `m_174`, `m_170`, `m_180`, `m_17C`, `m_184` and the ready
  byte `m_178`.
- Destructor (inline in the class, so only the scalar deleting destructor is
  emitted): if `m_16C >= 0`, calls `m_soundService->v03(m_16C, 0)`; if `m_164 >= 0`
  or `m_168 >= 0`, releases the two handles through `m_renderer->v39`.
- `Realize`: returns 0 until `m_178`; advances the 50 ms clock `m_170`, wraps the
  16-frame selector `m_160`, and advances `m_17C`/`m_180` by 0.25 in the unit
  square (wrapping `m_180`); sets render states `0F/0, 1B/1, 13/0A, 14/2, 0E/0`;
  builds two triangles from `(x, y, z) = m_pos` with height `m_184` and offset
  `(m_188, m_18C)`:
  - triangle 1: `(x, y+h, z)`, `(x, y, z)`, `(x+ox, y, z+oz)`;
  - triangle 2: `(x, y+h, z)`, `(x+ox, y, z+oz)`, `(x+ox, y+h, z+oz)`;
  all vertices use `u = 0.5f`, `color = 0xFFFFFF`, `back = 0xFF000000`, and
  `(tw, th)` are `(m_17C, m_180)` or plus 0.25 as appropriate;
  each triangle calls `m_renderer->v10(m_15C, &face[0], 0)`; finally restores
  `0E/1, 1B/0` and returns 1.
- `ProcessMessage`: null returns -1. Copies the 16-byte head; for type `0x0E`
  reads dwords from `&message->reserved` (`+0x10`): position x/y/z into `m_pos`,
  `radius` (`+0x1C`), `m_184` height (`+0x20`), `angle` (`+0x24`). Zero radius
  or zero height returns 0. Otherwise `m_188 = cos(angle) * radius`,
  `m_18C = sin(angle) * radius`, and the base node position is
  `(m_pos.x + 0.5*radius + 0.06, m_pos.y + 0.5*height + 0.09, m_pos.z - 0.15)`.
  The renderer state record is written as `+0 = 0`, `+8 = 0`, `+0xC = 0.33f`,
  `+0x10/+0x14/+0x18 = 1.0f`, then committed through `v30`. First handle:
  `v38`/`v40`, kind 1, base position, colour `(1.0, 0.46, 0.2)`, `+0x30 = 3.0f`,
  `+0x34 = 1.0f`. Second handle: `v38`, `pos.z += 0.7f`, `v40`, save the node in
  `m_190`, kind 2, same colour, `+0x30 = 0.8f`, `+0x34 = 1.0f`. Every path
  (including non-`0x0E` types) then sets `m_dir = (0, 1, 0)`, starts the sound
  with `m_soundService->v01("fire_tn", &pos, 1)`, sets `m_178 = 1` and returns 1.
- `Execute`: returns -1 until `m_178`; accumulates `m_174 += delta`; when it
  reaches `(dword)rand() * 100 / 32767 + 100`, resets it and writes
  `m_190->m_30 = (float)rand() * 0.0000076296274f + 0.75f`; returns 1.

## Residues

- **`FIRE1::ProcessMessage` raw 0.988950, effective 100 (closed effective
  2026-12-24).** The only diff hunk is at `0x1000171b` (`both=21`,
  `orig-only=2`, `recomp-only=2`): all instructions, calls, branches and field
  stores match; the only difference is the spill order of two identical
  `CVECTOR(1.0f, 1.0f, 1.0f)` temporary stores assigned to
  `state->m_lightColor` (`FIRE1.cpp:234`). The reference writes the three
  temporary stack slots in the order `+0x20`, `+0x1c`, `+0x18`; our build
  writes them `+0x18`, `+0x1c`, `+0x20`. All three store `edi = 0x3F800000`
  (`1.0f`), so reccmp aligns the middle store (`+0x1c`) and counts the two
  outer stores as moved; this is a VC6 spill-scheduling tie-break, not a
  missing instruction or behaviour change.
- The FIRE1 build uses `/Ow` to match the reference's early payload-load
  scheduling and the removed `Init` `m_flags` store-slot ordering. The local
  `float *heightPtr = &m_height; *heightPtr = ...;` (`FIRE1.cpp:217-218`)
  preserves the reference store/reload order for the height field. In the
  second node block, writing fields through `m_secondNode` keeps the two store
  instructions (`m_exponent`/`m_scale`) after the final `pos.z` store as in the
  reference.

## Missed-method audit

`blindspots --module FIRE1`: 126 procedures, annotated 22 at start, 0
interior-only, `gap-unexplained: 1` (**0 with non-padding bytes**), 0 strong
structure-only starts, 1 outside-IDA start (CRT, not game code).
`structure_audit`: no unexplained span lies in the module range
`0x10001000..0x10001946`; all unexplained spans and the one outside-IDA start
are CRT code above `0x10003907`. All 17 module bodies carry markers on their
real starts.

- All vector fields and locals use the original common `CVECTOR`
  (`COMMON_H/cvector.h`); `SetAllValues` takes float parameters with direct
  `x/y/z` stores and `SetValue` indexes `v[3]`.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `FIRE1.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Style-rule audit (FIRE1)

- Tree state: branch `main`, HEAD `5d6164e5`; unstaged batch S-4 edits (SM-10).
- Scanner: `python tools\recon\style_rules_scan.py --module FIRE1 --include-exempt --json %TEMP%\opencode\style-audit-after-s4.json`
- Summary: before candidate=1 (r6 1) -> after candidate=1 (r6 1); fixed 0, retained documented exception 1. Final global scan candidate 413; FIRE1 candidate 1.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-5 | 0 | 0 | - | - |
| 6 names | 1 | 1 | exception 1 | `FIRE1.h:14` `class FIRE1` is kept as the module/domain identity name; the reference binary has no class symbols/RTTI/debug names (only `FIRE1.dll` module identity and `CreateEntity` export), while project annotations/PDB use the reconstructed `FIRE1` decorated names (`annotations/FIRE1.cpp:32-41`, vtable `0x100060e8`) |
| 7-8 | 0 | 0 | - | - |

- Retained exceptions (documented in 8.76): `FIRE1.h:14` class name `FIRE1` module/domain identity (project annotations/PDB identity).
- Original-engine bug references: #112, #113 and #114 preserved; GOG patches: none.
- Cross-module checks: `FIRE1.h` unchanged and included only by FIRE1 sources; only FIRE1 rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x49b2` bytes on both sides.
  - reccmp --nolib: 17/17 implemented, effective Accuracy/Progress 100.00% (raw 99.935002%; `FIRE1::ProcessMessage` raw 0.988950 is the two-store spill-order tie-break documented in Residues).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 3/3 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: none new.

## Original bug fixes (2027-01-02)

- #112: Initialize handles/service pointers in constructors and guard destructor releases against NULL services.
- #113: Initialize the sound-position CVECTOR from m_pos before message dispatch so non-SET_DATA messages do not use stack garbage.
- #114: Check both GetLight results for NULL, clear m_secondNode on failed second AddLight, and guard Execute m_secondNode dereference.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
