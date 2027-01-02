# GAME_ENTITY 0x158 world-entity base

Status: **current family note** for the shared `COMMON_H/game_entity.h` base.
All 48 module-local 0x158-byte world-entity bases now derive from the single
`GAME_ENTITY : public Entity` class; the former local type names were deleted
(no aliases or overloads).

## Verification

All 52 touched targets (48 family modules plus the four former
`GAME_ENTITY_VIEW` consumers) were rebuilt and measured against the pre-change
baseline copied to `baseline_phase4a/`:

- per-row `matching` and `effective`/`recomp` values match the baseline exactly
  for every row; the only row-name changes are the expected base-class,
  base-vtable and base-destructor symbol renames;
- no missing or extra rows, Accuracy/Progress/Implemented unchanged;
- `reccmp-datacmp --all --verbose` reports `Issues: 0`;
- `build_debug_vc6.py --skip-build` reports identical `.text` size;
- final sources are CRLF and `git diff --check` is clean.

## Canonical layout

`GAME_ENTITY` is 0x158 bytes: nine `Entity` virtual slots, then slot 9
`SetValue(dword index, float value)` and slot 10
`SetAllValues(float value0, ..., float value5)`.

| Offset | Field | Type / view notes |
|---|---|---|
| +0x004 | `m_id` | `dword` |
| +0x008 | `m_serviceId` | `dword` engine service id |
| +0x00C | `m_flags` | `dword` |
| +0x010 | `m_handle` | `long` model/light/context handle; pointer use casts in the owning module |
| +0x014 | `m_configId` | `dword` |
| +0x018 | `m_active` | `dword` active flag |
| +0x01C | `unk_1C` | `dword` |
| +0x020 | `m_refId` | `dword` related entity id (owner/attached/previous/target id depending on module) |
| +0x024 | `unk_24` | `dword` |
| +0x028 | `m_level` | `dword` hierarchy level / level offset |
| +0x02C | `pad_02C[8]` | |
| +0x034 | `m_linkId` | `long`; signed because MODEL tests it `< 0` (a dword type changes the generated branch) |
| +0x038 | `pad_038[8]` | |
| +0x040 | `m_categoryFlags` | `dword` |
| +0x044 | `pad_044[0x0C]` | |
| +0x050 | `m_owner` | `PLAYER *`; forward-declared in the header |
| +0x054 | `pad_054[0x28]` | |
| +0x07C | `unk_7C` | `dword` |
| +0x080 | `pad_080[4]` | |
| +0x084 | `m_matrix` | `GAME_MATRIX`: union of `float m[16]`, `float m4[4][4]`, and `m00..m33` row/column names |
| +0x0C4 | `pad_0C4[0x20]` | |
| +0x0E4 | `unk_E4` | `float` |
| +0x0E8 | `pad_0E8[0x1C]` | |
| +0x104 | `m_angles` | `GAME_VECTOR` orientation/view angles (x/y/z, v[3], bits[3]) |
| +0x110 | `m_boundsA` | `CVECTOR` bounds/offset vector |
| +0x11C | `m_boundsB` | `CVECTOR` bounds/size vector |
| +0x128 | `unk_128` | `CVECTOR` bounds tail |
| +0x134 | `m_radius` / `m_syncState` | union: `float m_radius`; `dword m_syncState` raw state word (DAMAGE) |
| +0x138 | `m_secondHandle` | `dword`; secondary resource handle (ReleaseLoadedResource) |
| +0x13C | `unk_13C` | `dword` |
| +0x140 | value block | union: `float m_value[6]`, `dword m_bits[6]`, and `GAME_VECTOR m_pos` + `GAME_VECTOR m_dir`; `GAME_VECTOR` exposes x/y/z, v[3] and bits[3] |

The +0xB4 translation/origin triple used by several effects is the matrix
translation row (`m_matrix.m30`..`m32`). No extra fields exist past +0x158.

## Signature probe (float vs dword `SetAllValues`)

The nine modules that previously declared six `dword` parameters were
`drunkard`, `Fakels_Group`, `FALL`, `Fire_Candle2`, `Fly`, `PLANE`, `Rain`,
`Smoke` and `VideoCamera`. Reference assembly for every module's
`SetAllValues` (e.g. `ref/rea/ida/drunkard/asm/100010D0.asm`, `FALL`,
`Fire_Candle2`, `Fly`, `PLANE`, `Rain`, `Smoke`, `VideoCamera`, and the 39 float
modules at the equivalent addresses) is the same plain sequence: six dword
`mov` stores into `+0x140..+0x154`, `mov eax,1; ret 18h`; there is no `fld` /
`fstp` or dword/float conversion. The reference has no PDB signature names, and
VC6 emits the same plain moves for canonical float stores into the union.
Changing the nine declarations/bodies to the canonical
`SetAllValues(float, ..., float)` therefore preserves exact codegen and all
nine rows still match; their annotated symbol is
`?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z`. A second virtual overload was not
added (it would shift slots).

## Exceptions and module-local handling

- **MODEL**: its former base carried `m_api` (+0x158) and `m_service` (+0x15C);
  those two fields moved to the concrete `MODEL` class, keeping the 0x160 object
  size. `m_linkId` remains signed as above.
- **FALL**: the inline `GetPos`/`SetPos`/`GetVel`/`SetVel` helpers moved to the
  concrete `FALL` class; the base ctor/methods stay local.
- **CANNON and NAVIGATOR**: their former explicit empty virtual base
  destructors were removed; the inherited `Entity` virtual destructor produces
  the same vtable bodies and symbols now named for `GAME_ENTITY`.
- **DAMAGE**: the +0x134 slot is `float m_radius` for most modules but a dword
  state word in DAMAGE; the union view preserves both accesses with no branch or
  conversion. `m_owner` is typed `PLAYER *` and cast to the module's owner
  structure at the stain-array accesses.
- **BALLISTIC**: the cached ship pointer is stored/loaded through `m_owner`;
  the trace-filter word is `m_linkId`.
- **TARGET**: `m_owner` is `PLAYER *`; the one assignment to the derived system
  data pointer casts to the module's derived player type. The local
  `TARGET_MATRIX::Build` method and type remain module-local; only the base
  field is `GAME_MATRIX`, and the call passes its address cast to the local
  matrix type. `m_boundsA/B.v` supplies the float pointers for `GetBounds`.
- **FLAG**: the mesh pointer is cast from `m_handle` (the former union slot);
  the size vector is `m_boundsB.v`; `m_radius` is the former +0x134 scalar.
- **SEA**: the module's own derived `m_angles[7]` field keeps its name and
  hides the base's `GAME_VECTOR m_angles` in derived methods; base method
  definitions resolve to `GAME_ENTITY::m_angles`.
- **Boarding**: the orbit-controller pointer is cast from the value block start;
  the obsolete local value-block union was removed. `m_owner` replaces the raw
  player pointer.
- **SHIP**: `m_owner`, `m_level`, `m_boundsA` (mesh offset) and `m_boundsB`
  (box) replace the former field names. The local engine entity structs and
  mesh-vertex helper use `GAME_MATRIX` directly, and all matrix member names are
  shared.
- **CAMERA_FOLLOW / VideoCamera**: the former value unions map to
  `m_value`/`m_bits` and `m_pos`/`m_dir` (pitch/yaw/roll are `m_dir.x/y/z`).
- **Fire_Candle2**: the position/direction views use the shared `GAME_VECTOR`
  x/y/z/bits views; the local position reference alias is kept as a cast to
  preserve the reference stack/register shape.
- **MODEL / Fire_Candle2 / other fixed-form matching**: source-shape changes were
  kept minimal and rebuilt to confirm exact baseline matching; no first-pass
  match regressed.

## Views that use the shared base

`ENGINE_ENTITY`, `ENGINE_ENTITY_FIELDS`, `ENGINE_LAYER_NODE_FIELDS`,
`ENGINE_LAYER_NODE` and `GeometryObject` are local engine views; they now use
the canonical `GAME_ENTITY` prefix/tail field names where their layouts match
(`m_serviceId`, `m_linkId`, `m_categoryFlags`, `m_owner`, `unk_7C`,
`m_boundsA/B`, `unk_128`, `unk_138/unk_13C`; `ENGINE_ENTITY` also carries the
`m_radius`/`m_syncState` union while `ENGINE_LAYER_NODE` keeps its local `radius`)
with exact local layouts and offsets (see `notes/engine.md`).

The former common 0x158 declaration view in `game_views.h` was removed and its
four consumers (`ABORDAGE_LOADER`, `land_sector`, `RANSACK`, `tacticlogic`) now
use `GAME_ENTITY` directly (fields `m_pos.v`, `m_dir.v`, `m_boundsA.v`,
`m_boundsB.v`, `m_matrix.m` adapted). `land_sector` casts the object to
`Entity *` for the three-argument `ProcessMessage` call because
`GAME_ENTITY::ProcessMessage(LPBYTE)` hides the base overload; the virtual slot
is unchanged. `COORDINATOR`, `ALPHABLENDER_ITEM` and `SEA` have full owner
declarations in `COMMON_H/coordinator.h`, `COMMON_H/alphablender_item.h` and
`COMMON_H/sea_entity.h`; `SHIP` now uses its canonical owner declaration in
`COMMON_H/ship_entity.h`.

## Missed-base audit

- All 48 module headers that carried a 0x158-byte, 11-slot entity base were
  migrated; intermediate hierarchy classes (`DRUNKARD_MIDDLE`, `MAN_CORE`,
  `NSEA_MID`, `SHIP_MID`, `CSmokeContainer`, multi-base `CBoarding`) remain
  module-local and derive from `GAME_ENTITY`.
- A layout/virtual-slot scan of the remaining module `Entity` classes found no
  other 0x158 family member: no other module class declares both
  `SetValue` and `SetAllValues`; the only other declaration is the out-of-scope
  `ENGINE_API_OBJECT` (`SHIP` is now the canonical owner class in
  `COMMON_H/ship_entity.h`).
- Remaining `*_BASE` class identifiers are unrelated: `UI_WINDOW_BASE`
  (COMMON_H UI window base), `ENGINE_BASE` and `LOG_BASE` (ENGINE internals).

## Original bug fixes (2027-01-02)

- `GAME_ENTITY::SetValue` bounds `m_pos.v` to 3 and `m_value` to 6 components across all module copies; `ENGINE_API_OBJECT::SetValue` bounds camera params (#244).
