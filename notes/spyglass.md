# SPYGLASS - spyglass ocean overlay entity

Status: **CLOSED** (2026-12-17). **18/18** module bodies implemented and
matched; `reccmp --nolib` Accuracy **100.00%** / Progress **100.00%**,
Implemented 18/18. All 18 rows are raw 100; `datacmp` 0 variables / 0 issues,
`verexp` empty, all three vtables 100, Rich set identical (`COMPILER-MATCH`),
PE audit clean. `Realize`, `ProcessMessage(dword,dword,dword)` and `~SPYGLASS`
closed to raw 100 when the target flags gained `/Ow`; `Init` closed after the
`view`/zoom-limit assignment order was matched to the reference; `BuildOcean`
closed by indexing `m_ocean[i]` directly instead of through a local `face`
pointer.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented 18/18 (all 18 rows raw 100, raw sum 18.000000) |
| `datacmp --all` | 0 variables, 0 issues |
| `verexp` | empty |
| `vtable` | 3 tables, 100% |
| `.text` | `0x4a92` on both sides |
| `.rdata` | accepted `0x8e1` on both sides (analysis `0x8f1`, debug directory) |
| `.data` | `0xd40` on both sides; module data blocks now in the reference order and bytes |
| `.reloc` | ref `0x584`, ours `0x580` |
| toolchain | VS6 **SP3** (`0x0b/8447` module objects, **two** TUs) + RTM `VC98\LIB`, `/ML`, `/GX-`; target flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` (see Toolchain), Rich identical including counts, `COMPILER-MATCH` |
| analysis parity | `.text` `0x4a92` on both accepted and analysis builds |

## Inventory

`ref_inventory`: 126 bodies, **18 module**, 108 library, **0 unknown**; export
`0x10001150` (`?CreateEntity@@YAPAVEntity@@PAD@Z`). The module's own code is the
prefix `0x10001000..0x10001a4b`; `0x10001a50` is `??3` (operator delete).

| ref address | body | catalogue symbol / our symbol | row |
|---|---|---|---|
| 0x10001000 | `GAME_ENTITY::GAME_ENTITY` (69 B) | `??0GAME_ENTITY@@QAE@XZ` | 100 |
| 0x10001050 | shared Entity scalar deleting destructor | `??_EGAME_ENTITY@@UAEPAXI@Z` | 100 |
| 0x10001070 | `mov eax,1; ret 4` | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x10001080 | folded `ret 8` zero body (Entity Realize) | `?CreateState@Entity@@UAEKKK@Z` (PDB survivor) | 100 |
| 0x10001090 | folded `ret 4` zero body (Entity ProcessMessage) | `?Execute@Entity@@UAEJK@Z` (PDB survivor) | 100 |
| 0x100010a0 | `ret 0Ch`, returns 0 | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x100010b0 | base `Init`: `m_0C = 0x10; return 1` | `?Init@GAME_ENTITY@@UAEHPAX@Z` | 100 |
| 0x100010c0 | six stores to `+0x140` | `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z` | 100 |
| 0x10001110 | `m_value[index] = value` | `?SetValue@GAME_ENTITY@@UAEKKM@Z` | 100 |
| 0x10001130 | `ret 4`, returns 0 (base ProcessMessage) | `?ProcessMessage@GAME_ENTITY@@UAEJPAE@Z` | 100 |
| 0x10001140 | `mov eax,1; ret 8` | `?Realize@GAME_ENTITY@@UAEJKJ@Z` | 100 |
| 0x10001150 | `CreateEntity`: `new 0xE40`, base ctor, derived vptr | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001180 | SPYGLASS scalar deleting destructor (inline dtor) | `??_ESPYGLASS@@UAEPAXI@Z` | 100 |
| 0x100011e0 | `Init` (839 B) | `?Init@SPYGLASS@@UAEHPAX@Z` | 100 |
| 0x10001530 | `Realize` - draw pass (368 B) | `?Realize@SPYGLASS@@UAEJKJ@Z` | 100 |
| 0x100016a0 | `ProcessMessage` (60 B) | `?ProcessMessage@SPYGLASS@@UAEJPAE@Z` | 100 |
| 0x100016e0 | `ProcessMessage(dword,dword,dword)` - key handler (629 B) | `?ProcessMessage@SPYGLASS@@UAEJKKK@Z` | 100 |
| 0x10001960 | `BuildOcean` - 32-segment fan (236 B) | `?BuildOcean@SPYGLASS@@QAEXMMM@Z` | 100 |

The report display rows are `GAME_ENTITY::GAME_ENTITY` (0x10001000),
`Entity::`scalar deleting destructor'` (0x10001050), `Entity::Init` (0x10001070),
`Entity::Realize` (0x10001080), `Entity::ProcessMessage(unsigned long)`
(0x10001090), `Entity::ProcessMessage(unsigned long, unsigned long, unsigned
long)` (0x100010a0), `GAME_ENTITY::Init`/`SetAllValues`/`SetValue`/
`ProcessMessage`/`Realize` (0x100010b0..0x10001140), `SPYGLASS::`scalar
deleting destructor'` (0x10001180), `SPYGLASS::Init` (0x100011e0),
`SPYGLASS::Realize` (0x10001530), `SPYGLASS::ProcessMessage(unsigned char *)`
(0x100016a0), `SPYGLASS::ProcessMessage(unsigned long, unsigned long, unsigned
long)` (0x100016e0) and `SPYGLASS::BuildOcean` (0x10001960).

Three tables, contiguous at `0x100060a0`, `0x100060cc`, `0x100060f0`:
**GAME_ENTITY** (11 slots: Entity's 9 plus `SetValue`/`SetAllValues`), **Entity**
(9 slots) and **SPYGLASS** (11 slots: derived destructor/Init/Realize/
ProcessMessage overloads, base Execute/Realize/LoadState/CreateState and the
two inherited setters). All three tables are 100%.

The module links two translation units, `BASE.cpp` first (base class and
export) and `SPYGLASS.cpp` second (derived class and `BuildOcean`), giving the
two `0x0b/8447` module objects. The base declares no destructor, so the shared
Entity scalar deleting destructor serves both the base and Entity tables; the
derived destructor body is inline and appears only as the scalar deleting
destructor at `0x10001180`.

## Toolchain and string pooling

The installed CL 12.00.8804 turns on string pooling with `/O2` (`/Gf`), so four
identical `"f"` literals inside `ProcessMessage` collapse to one block and the A/D branches
tail-merge. The reference has four separate `66 00 00 00` string blocks (one per
event call) and unmerged branches. The target flags therefore replace `/O2` by
resetting with `/Od` and re-enabling the same optimization set without `/Gf`:
`/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` (`/Gy` reproduces the reference's COMDAT
folding of the base Execute/ProcessMessage pair and the exact `.text` layout;
`/Ow` enables the alias-free load/vtable scheduling the reference uses in
`Realize` and `ProcessMessage`, closing both rows and the inline destructor to 100). The compiler
prints the expected D4025 override notes and the one C4305 note for the
reference's `m_zoom -= 0.005` double literal. The Rich table stays
`COMPILER-MATCH`, `.text`/`.rdata`/`.data` sizes equal the reference, and the
four `"f"` literals now sit at the reference addresses
`0x1000704c..0x1000705b` after `"camera_follow"` and `"opocean2.tf"`.

## Object layout (0xE40)

`GAME_ENTITY` (0x158 bytes) is the same shape as the SHADER/FIRE1 bases:

```
+0x004  m_04, m_08, m_0C (1 from Init, 0x10 from base Init), m_10 (-1),
        m_14, m_18 (1), m_1C, m_20 (camera handle copy)
+0x084  m_quad[16] (0x40), zeroed by the base ctor
+0x104  m_104[3] (0x0C), zeroed
+0x140  m_value[6] (0x18), the SetValue/SetAllValues array
```

`SPYGLASS` fields after the base:

```
+0x158  VAPI *m_api
+0x15C  SERVICE *m_service             context 2 (v59(v50(2)))
+0x160  long m_viewId                  descriptor handle (v68 result)
+0x164  long m_cameraId                v42("camera_follow", 0)
+0x168  long m_oceanTexture            v06("opocean2.tf")
+0x16C  dword m_active                 G key toggle
+0x170  dword m_skipFrame              one-frame skip after activation
+0x174  float m_zoom                   0.2 initially, step +/-0.005
+0x178  float m_minZoom                0.01
+0x17C  float m_maxZoom                0.2
+0x180  TEXTURED_SPRITE_FACE m_screenFaces[6]        two screen triangles (0xC0)
+0x240  TEXTURED_SPRITE_FACE m_ocean[32][3]   32 fan triangles (0xC00)
```

`TEXTURED_SPRITE_FACE` (0x20): `x`, `y`, `u`, `v`, `color`, `back`, `tw`, `th`.
The canonical 0x61-byte `ENGINE_CAMERA_RECORD` is the view/event descriptor
passed to `v68` and `v71`: `m_flags` at `+0x00`, `m_entityA` at `+0x08`,
`m_entityB` at `+0x0C`, `m_fov` at `+0x10`, `RECT m_rect` at `+0x30..+0x3F`,
`m_enabled` at `+0x5C`. `v75(0)` returns the same record with the integer
centre/size in `m_centerX`/`m_centerY`/`m_width` at `+0x4C`, `+0x50`, `+0x54`.

## Interface slots

| offset | slot | use |
|---|---|---|
| API 0x74 | v29 | screen size out (`long size[2]`) |
| API 0xA8 | v42 | `v42("camera_follow", 0)` |
| API 0xB8 | event | cdecl `(api, cmd, target, id, fmt, ...)`; cmd 0x14, fmt `"f"` |
| API 0xC8 | v50 | context kind 2 (renderer) |
| API 0xEC | v59 | context object -> `SERVICE *` |
| API 0xF8 | v62 | `v62(1, m_04, 2)` in Init, `v62(0, m_04, 0)` in destructor |
| API 0x110 | v68 | create view from `ENGINE_CAMERA_RECORD`; returns handle |
| API 0x114 | v69 | release view handle (destructor, when `m_viewId >= 0`) |
| API 0x11C | v71 | `v71(m_viewId, &desc)` update event |
| API 0x120 | v72 | `v72(m_viewId, 0)` activate view |
| API 0x124 | v73 | query current view for argument b |
| API 0x12C | v75 | `v75(0)` camera object / `v75(view)` in Realize |
| SERVICE 0x18 | v06 | renderer: load `"opocean2.tf"` |
| SERVICE 0x30 | v12 | renderer: draw triangle `(face, texture)` |
| SERVICE 0x6C | v27 | renderer: render-state pair |
| SERVICE 0x94 | v37 | renderer: release/stop id `m_04` |

`vapi.h` gained the real signatures of `v69(dword)`, `v71(dword, void *)` and
`v72(dword, dword)`; no other target calls those slots.

## Behaviour

- **CreateEntity** (`0x10001150`): `operator new(0xE40)`; calls
  `GAME_ENTITY::GAME_ENTITY` then stores the SPYGLASS vtable.
- **`SPYGLASS::~SPYGLASS`** (inline, scalar deleting destructor `0x10001180`):
  `m_api->v62(0, m_04, 0)`; if `m_viewId >= 0`, `m_api->v69(m_viewId)`; restores
  the Entity vtable and deletes when bit 0 of the flag is set.
- **`Init`** (`0x100011e0`): stores `m_api`, rejects null; gets
  `m_service = v59(v50(2))`, rejects null; `m_0C = 1`, `m_value[2] = 0.005f`;
  `m_cameraId = v42("camera_follow", 0)` (also stored at base `+0x20`);
  `m_viewId = -1`, `m_active = 0`, `v62(1, m_04, 2)`. The view rectangle is a
  square of side `30 * focal / 100` (camera object from `v75(0)`, centred on
  its `+0x4C/+0x50` with the half-side subtracted; otherwise from the screen
  size returned by `v29`, centred the same way). Fills six screen faces: `u =
  0.99999`, `color = back = tw = th = 0`, and the two-triangle corners
  `(L,T) (L,B) (R,T) / (R,T) (L,B) (R,B)`. Builds the 32-segment fan with
  `BuildOcean(centre, radius = min(w,h)*0.5)`. Loads `"opocean2.tf"`, fills the
  `ENGINE_CAMERA_RECORD` (m_flags 0x2D, m_entityA camera handle, m_entityB -1,
  m_fov 0.2, m_rect, m_enabled 0), stores `m_viewId = v68(&view)`, calls
  `v72(m_viewId, 0)`, returns 1.
- **`BuildOcean`** (`0x10001960`): for `i = 0..31` fills three faces per segment:
  centre `(cx, cy)` and the two circle points at angles `i*pi/16` and
  `(i+1)*pi/16`, radius `r`; every face has `u = 0, v = 0.5f, color =
  0xFFFFFF, back = 0xFF000000, tw = 1.0f, th = 0`.
- **`Realize`** (`0x10001530`): returns 0 when inactive; consumes one frame when
  `m_skipFrame` is set; queries `v73(b)` and if it equals `m_viewId`, calls
  `v75(view)`, sets flag bit 0x10 and `m_service->v37(m_04)`; otherwise clears
  bit 0x10, sets states `1B/1, 13/1, 14/2, 0E/1, 17/8`, draws the two screen
  triangles with texture arguments 1 and 2, restores `17/7`, `1B/1, 13/2,
  14/2`, draws the 32 ocean triangles with `m_oceanTexture`, and clears `1B/0`.
- **`ProcessMessage(unsigned char *)`** (`0x100016a0`): returns 0 for a null
  message; copies the head and when `head.type == 0x0E` stores `head.command`
  in `m_viewId`; returns 1.
- **`ProcessMessage(dword,dword,dword)`** (`0x100016e0`): on `msg == 0x100` switches on `wparam`:
  `'A'` (zoom in, `+0.005f`, clamp to `m_maxZoom`), `'D'` (zoom out, `-0.005`
  double, clamp to `m_minZoom`), both only while `m_active`, sending the
  `ENGINE_CAMERA_RECORD` descriptor m_flags 8, m_fov `m_zoom` to `v71` and event cmd 0x14 with
  `m_zoom * 0.002f`; `'G'` toggles `m_active`: activating releases `v37(m_04)`,
  sets `m_zoom = m_maxZoom`, `m_skipFrame = 1`, event `m_maxZoom * 0.002f`, descriptor mode
  0x28/scale/byte 1; deactivating sends event constant 0.002f and descriptor
  mode 0x20/byte 0. Always returns 1.

## Data

- `.rdata` constants: `0.5f`, `0.005f`, double `0.005`, `0.002f`,
  `0.1963495463f` (pi/16). Accepted `.rdata` size equals the reference
  (`0x8e1`).
- Module `.data` (total section size equals the reference `0xd40`, with the
  same block order and bytes): `"camera_follow"` at `0x10007030`,
  `"opocean2.tf"` at `0x10007040`, and the four separate 4-byte `"f"` event
  format blocks at `0x1000704c..0x1000705b`. The six module string blocks are
  catalogued as `STRING` markers in reference address order; no `GLOBAL`
  marker is needed (`datacmp` 0).

## Residues

1. **Folded base stubs / `.reloc`.** The five folded Entity base bodies are
   permuted in our link order (the catalogue pairs them by symbol, all rows
   100). `.text` size is equal; `.reloc` is `0x580` against `0x584`.

Closed by target flag `/Ow` (2026-12-17): `SPYGLASS::Realize` reaches 123/123
instructions (the reference hoists the `m_service` load and the Realize equal-branch
vtable load across the `m_0C` store and clears `m_0C` before the first `v27`
call); `ProcessMessage(dword,dword,dword)` reaches raw 100 and the inline
scalar deleting destructor reaches raw 100 under the same alias assumption.

Closed by source statement order (2026-12-17): `SPYGLASS::Init` reaches
235/235 instructions. Grouping `m_maxZoom`/`m_zoom`/`m_minZoom` immediately after
`view.m_flags`, then initializing the rect fields before `view.m_entityA`,
`view.m_fov`, `view.m_enabled` and `view.m_entityB`, makes VC6 allocate `-1`
to `edi` (and the `v29` screen width to `ebx`) and emits the reference
view-descriptor store schedule.

Closed by direct member indexing (2026-12-17): `SPYGLASS::BuildOcean` reaches
74/74 instructions. Writing each field through `m_ocean[i][j].field` instead of
a local `TEXTURED_SPRITE_FACE * face = &m_ocean[i][0]` makes VC6 keep the reference's
store schedule (the `back = 0xFF000000` stores spread per face, `cx`/`cy`
loaded into `ebp` only after the last constants, and the angle store before
`fcos`), matching all 74 reference instructions.

## Missed-method audit

`blindspots --module SPYGLASS`: 126 procedures, annotated 24 at start, 0
interior-only, `gap-unexplained: 1` (0 with non-padding bytes), 0 strong
structure-only starts, 1 outside-IDA start (CRT). `structure_audit`: every span
in the module range `0x10001000..0x10001a4b` is padding/data; the reported
unexplained spans and the single code span start above `0x10001a50` (CRT
range). All 18 module bodies carry markers on their real starts.

## Original bug fixes (2027-01-02)

- #410: Added `SPYGLASS` constructor initializing `m_api`/`m_service` to null and `m_viewId` to -1 (plus other fields), set `m_viewId = -1` at the start of `Init`, and guarded the inline destructor with `if (m_api && m_service)` before calling `SetWatcher`/`RemoveCamera`.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
