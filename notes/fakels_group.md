# Fakels_Group — animated billboard group record

Status: **CLOSED** (2026-12-25). All 18 module bodies implemented and matched
at 100%; `datacmp` 0 issues (no module data globals), `verexp` empty, all three
vtables 100, `.text` parity exact, PE audit clean.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented 18/18 |
| `datacmp --all` | 0 variables, 0 issues |
| `verexp` | empty |
| `vtable` | 3 tables, 100% |
| `.text` | `0x48a2` on both sides |
| `.rdata` | accepted `0x892` on both sides; analysis `0x8b2` (debug directory) |
| `.data` | `0xd20` on both sides |
| `.reloc` | `0x560` on both sides |
| toolchain | VS6 **SP3** (`0x0b/8447` module objects, **two** TUs) + RTM `VC98\LIB`, `/ML`, `/GX-`, target flag `/Ow`; Rich identical including counts, `COMPILER-MATCH` |

The target row carries `/Ow`; the initializer loop for `m_handles` is converted
by VC6's block-fill optimizer to `rep stosd`, reproducing the reference's
instruction order in `Init`.

## Inventory

`ref_inventory`: 127 bodies, **18 module**, 109 library, 0 unknown; export
`0x10001150` (`?CreateEntity@@YAPAVEntity@@XZ`, no argument). The module's own
code is the prefix `0x10001000..0x1000181b`; `0x10001820` is `??3`
(operator delete).

| ref address | body | our symbol | row |
|---|---|---|---|
| 0x10001000 | `GAME_ENTITY` ctor (69 B) | `??0GAME_ENTITY@@QAE@XZ` (`GAME_ENTITY::GAME_ENTITY`) | 100 |
| 0x10001050 | `mov eax,1; ret 4` | `?Init@Entity@@UAEHPAX@Z` (`Entity::Init`) | 100 |
| 0x10001060 | folded `ret 4` return-0 group | `?Execute@Entity@@UAEJK@Z` (`Entity::ProcessMessage(unsigned long)`) | 100 |
| 0x10001070 | folded `ret 8` return-0 group | `?Realize@Entity@@UAEJKJ@Z` (`Entity::Realize`) | 100 |
| 0x10001080 | `ret 0C` return 0 | `?ProcessMessage@Entity@@UAEJKKK@Z` (`Entity::ProcessMessage(unsigned long, unsigned long, unsigned long)`) | 100 |
| 0x10001090 | shared Entity scalar deleting destructor | `??_EGAME_ENTITY@@UAEPAXI@Z` (`Entity::\`scalar deleting destructor'`) | 100 |
| 0x100010b0 | base `Init` — `m_0C = 0x10; return 1` | `?Init@GAME_ENTITY@@UAEHPAX@Z` (`GAME_ENTITY::Init`) | 100 |
| 0x100010c0 | base `ProcessMessage` folded | `?Execute@GAME_ENTITY@@UAEJK@Z` (`GAME_ENTITY::ProcessMessage`) | 100 |
| 0x100010d0 | base `SetAllValues` — 6 dwords at +0x140 | `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z` (`GAME_ENTITY::SetAllValues`) | 100 |
| 0x10001120 | base `SetValue` — `m_pos[index] = value` | `?SetValue@GAME_ENTITY@@UAEKKM@Z` (`GAME_ENTITY::SetValue`) | 100 |
| 0x10001140 | base `Realize` — `mov eax,1; ret 8` | `?Realize@GAME_ENTITY@@UAEJKJ@Z` (`GAME_ENTITY::Realize`) | 100 |
| 0x10001150 | `CreateEntity` — `new FAKELS_GROUP` (0x600) | `?CreateEntity@@YAPAVEntity@@XZ` | 100 |
| 0x10001180 | derived scalar deleting destructor | `??_GFAKELS_GROUP@@UAEPAXI@Z` (`FAKELS_GROUP::\`scalar deleting destructor'`) | 100 |
| 0x100011a0 | `Init(api)` (143 B) | `?Init@FAKELS_GROUP@@UAEHPAX@Z` (`FAKELS_GROUP::Init`) | 100 |
| 0x10001230 | `~FAKELS_GROUP` (59 B) | `??1FAKELS_GROUP@@UAE@XZ` (`FAKELS_GROUP::~FAKELS_GROUP`) | 100 |
| 0x10001270 | `ProcessMessage` — parse/populate (802 B) | `?ProcessMessage@FAKELS_GROUP@@UAEJPAE@Z` (`FAKELS_GROUP::ProcessMessage`) | 100 |
| 0x100015a0 | `Execute(delta)` — clock + transform (393 B) | `?Execute@FAKELS_GROUP@@UAEJK@Z` (`FAKELS_GROUP::Execute`) | 100 |
| 0x10001730 | `Realize` — draw pass (235 B) | `?Realize@FAKELS_GROUP@@UAEJKJ@Z` (`FAKELS_GROUP::Realize`) | 100 |

The second translation unit (`Fakels_Group_TU2.cpp`) is an empty object, the
same pattern as `Fakel`/`Fakel2`; it reproduces the two `0x0b/8447` Rich
entries without adding code or data.

## Object layout (0x600)

Base prefix (0x158 bytes, identical to the FIRE/FAKEL family):

```
+0x004  m_04    +0x008 m_08    +0x00C m_flags (0x10 base Init, 0x13 derived)
+0x010  m_handle (ctor -1)     +0x014 m_14   +0x018 m_18 (ctor 1)
+0x084  m_84[0x40 bytes], zeroed by the ctor
+0x104  m_104[3], zeroed by the ctor
+0x140  m_pos[3] + m_dir[3] (six floats, SetAllValues/SetValue and zeroed by ctor)
```

Derived fields:

```
+0x158  m_api (VAPI*)
+0x15C  m_renderer (SERVICE*, context 2)
+0x160  m_points[64]      (stride 0x0C: x,y,z)       -> +0x45F
+0x460  m_handles[64]     (long, init -1)            -> +0x55F
+0x560  m_model           (long, init -1; animation handle from the message)
+0x564  m_animated        (dword animated flag, set by the 0x0E message)
+0x568  m_pointFrames[64] (word frame index per point) -> +0x5E7
+0x5E8  m_alive           (dword alive flag, set when count > 0)
+0x5EC  m_pointCount      (long point count, up to 64)
+0x5F0  m_texture         (long texture handle from SERVICE::v06)
+0x5F4  m_frame           (long frame 0..15)
+0x5F8  m_time            (long 100 ms clock)
+0x5FC  m_verticalOffset  (float vertical offset, 0.2 default)
```

## Interface slots this module proves

| offset | slot | use |
|---|---|---|
| 0x18 | v06 | renderer: load a texture by name (payload text buffer) |
| 0x2C | v11 | renderer: 9-argument billboard draw |
| 0x50 | v20 | renderer: frame count for the animation handle |
| 0x54 | v21 | renderer: frame record `(out1, out2, model, index)`; out1 is a `float*` transform source pointer, frame matrix at +0x54 |
| 0x6C | v27 | renderer: render-state pair |
| 0x98 | v38 | renderer: allocate a node handle |
| 0x9C | v39 | renderer: release a node handle (destructor) |
| 0xA0 | v40 | renderer: resolve a node handle to the node pointer |
| 0xC8 | v50 | context kind (`2` = renderer, via api) |
| 0xEC | v59 | context object (via api) |

## Message payload (type 0x0E)

```
+0x14  char tag[3]              frame name prefix compared with strncmp(...,3)
+0x17  dword len                 (unaligned) text length for SERVICE::v06
+0x1B  char name[len]           zero-padded into a 64-byte stack buffer
+0x1B+len  dword A
+0x1F+len  dword B
+0x23+len  dword C
+0x27+len  dword D
+0x2B+len  dword E
+0x2F+len  dword model          -> m_model
+0x33+len  float vertical offset -> m_5FC
```

Node payload written for each accepted frame:
`node+0x0C..0x14 = points[count]`; `node+0x34 = A`, `node+0x30 = B`,
`node+0x24 = C`, `node+0x28 = D`, `node+0x2C = E`.

## Behaviour

- `Init`: resets the counters (`m_alive = m_pointCount = 0`), `m_model = -1`, the
  vertical offset `m_verticalOffset = 0.2f`, clock/frame flags; stores `m_api` and takes
  `m_renderer = v59(v50(2))` without null checks; sets `m_flags = 0x13`;
  fills `m_handles` with -1 in a loop and clears the 64 frame words
  (`memset(m_pointFrames, 0, 0x80)`).
- `~FAKELS_GROUP`: walks all 64 handle slots and releases every non-negative
  handle through `m_renderer->v39`; the deleting destructor calls it and then
  `operator delete` when the low flag bit is set.
- `ProcessMessage`: null returns -1; copies the 16-byte head; type `0x0E`
  parses the payload with a typed byte cursor: 3-byte tag, unaligned name
  length, zero-padded texture name, two scalar floats, a 3-float colour block
  copied into `float colour[3]`, model dword and vertical offset. It loads the
  texture through `v06(name)` (negative result returns 0), then walks
  `v20(model)` frames through `v21`. Frames whose `name` matches the 3-byte
  tag are appended while `m_pointCount < 64`: a frame with `m_00 == 0` contributes its
  static position at `+0x14..+0x1C` with half the vertical offset added to
  `y`; a nonzero frame is transformed by the frame's 3x4 matrix at `+0x54`
  using the `v21` output pointer, adds half the vertical offset to `y`,
  records its frame index in `m_pointFrames` and sets `m_animated = 1`. Each point gets a
  mesh node (`v38` then `v40`), whose position is copied, whose scale/exponent
  get the two scalar payload values, and whose `CVECTOR` colour is built from
  the colour block. When any point was accepted `m_alive = 1`. Returns 1.
- `Execute`: returns 0 when the alive flag is clear; advances the 100 ms
  clock `m_time` and frame index `m_frame` 0..15 mod 16; when `m_animated` and
  `m_pointCount > 0`, walks the points, and for every nonzero `m_pointFrames` word
  fetches the frame through `v21`, transforms the `v21` output vector through the frame matrix
  (`(m[4]*s1 + m[8]*s2 + m[0]*s0 + m[12])`, y adds `m_verticalOffset * 0.5`), stores
  the new point and copies it into the mesh node position (`v40`). Returns 1.
- `Realize`: returns 0 without the alive flag; otherwise sets render states
  `0F/0, 1B/1, 13/0A, 14/2, 0E/0`, draws every point with
  `v11(x, y, z, m_verticalOffset, m_texture, 1.0f, 4, 4, m_frame)`, then restores `0E/1,
  1B/0` and returns 1.

## Residues

None. `ProcessMessage` matches at 100.00% (802-byte body): the colour payload
block is a `float colour[3]` copied with `memcpy`, the node colour is a
`CVECTOR`, and the animated transform computes `x/y/z` before assigning
`posAnim`, reproducing the reference stack layout and instruction order.

## Missed-method audit

`blindspots --module Fakels_Group`: 127 procedures, annotated 27 at start,
0 interior-only, `gap-unexplained: 1` (**0 with non-padding bytes**; the one
gap is padding only, same as SHADER), 0 strong structure-only starts, 1
outside-IDA start (`0x100055b1`, CRT, not game code). `structure_audit`: no
unexplained span lies in the module range `0x10001000..0x1000181f`; all
unexplained spans and the one outside-IDA start are CRT code above
`0x100037d7`. All 18 module bodies carry markers on their real starts.

- All billboard positions and local points use the original common
  `CVECTOR` (`COMMON_H/cvector.h`); `FGROUP_NODE::pos` and `m_points[64]` are
  `CVECTOR`, and the local point stores use `x`/`y`/`z`.
- Original-engine bug references: #384-#386 and #498 preserved.

## Batch G message cursor / codegen cleanup (2026-12-30)

Reccmp --nolib: Fakels_Group: acc 100.00->99.95 (d=-0.05) rows=21->21 fc=18->18 changed=1
Changed rows (compiler scheduling / register / stack-frame tie-breaks from the typed cursor or field API; bodies verified functionally identical):
- 0x10001270 match FAKELS_GROUP::ProcessMessage:1.0000->FAKELS_GROUP::ProcessMessage:0.9916

## Batch G regression closure (2026-12-30)

Reccmp --nolib: Accuracy **100.00%**, Progress **100.00%**, Implemented **18/18**; rows vs `baseline-batchG`: no score regression.
- `FAKELS_GROUP::ProcessMessage` restored by `cursor.SetPosition(cursor.PeekBytes(3))` in place of `SkipBytes(3)`; row matches baseline.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `Fakels_Group.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Original bug fixes (2027-01-02)

- #384: textureName copy is clamped to sizeof(textureName)-1 with NUL; declared nameLength is validated against head.id payload bounds when head.id is present.
- #385: introduced FAKELS_GROUP_NO_FRAME sentinel (0xFFFF) for static points; animated points with frame index 0 are now updated in Execute.
- #386: added FAKELS_GROUP constructor initialization; Init validates api and renderer; destructor checks renderer before RemoveLight.
- #498: ProcessMessage skips null GetTrack and guards GetLight writes; Execute skips null GetTrack and GetLight; Realize/Execute guard missing renderer.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
