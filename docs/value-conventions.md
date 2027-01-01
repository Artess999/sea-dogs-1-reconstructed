# Value and sentinel conventions

> **Status: ACTIVE (2026-12-28).** One convention for all-ones/sentinel values
> in `sd1_source/`. Sentinel literals use `-1` for 32-bit values regardless of
> signedness; WinAPI and file-size APIs keep their named constants. The
> remaining `0xFFFFFFFF` sentinels are migrated and the clear IDF, sound,
> texture, and font domain constants are introduced; the ENGINE GDI texture
> handle and geometry vertex-count field candidates and the five signed
> `GetFileSize` locals are audited (see below), and the broad field-type
> consistency audit is complete (see Completed value-convention work and
> Remaining exceptions).

## Rule

1. **32-bit sentinel values (`int` / `long` / `dword` / `DWORD`)** use `-1`.
   On the 32-bit target, `-1` converted to an unsigned 32-bit type has the same
   `0xFFFFFFFF` bit pattern, and the reference itself uses `-1` for many
   `dword` sentinels. Keep `< 0` comparisons signed; for `dword` equality and
   inequality checks `-1` converts consistently, but verify generated code
   when touching a row. Do not spell sentinel values as `0xFFFFFFFF` or
   `0xFFFFFFFFu`.
2. **WinAPI `HANDLE`** uses `INVALID_HANDLE_VALUE`, never `(HANDLE)-1`, `-1`,
   or `0xFFFFFFFF`.
3. **`GetFileSize` result stored in `DWORD`/`dword`** is checked with
   `INVALID_FILE_SIZE`, never `0xFFFFFFFF`, `0xFFFFFFFFu`, or `-1`.
   Deliberately signed `int` locals that perform signed size arithmetic or
   bounds (`int size = (int)GetFileSize(...)`) keep `-1`; the five such locals
   are audited below, and `INVALID_FILE_SIZE` is not cast into an `int`
   comparison.
4. **Floating point**: `-1.0f` for `float`, `-1.0` for `double`.
5. **Pointer failure sentinel**: `NULL` when the API accepts it; otherwise an
   explicit cast or named constant. Do not spell a pointer failure as bare
   `-1` or `0xFFFFFFFF`.
6. **Narrower widths and masks**: `0xFFu` / `0xFFFFu` for unsigned masks,
   `0xFF`/`0xFFFF`/`0xFFFFFF` for byte fills, 16-bit colors and RGB masks.
   These are not 32-bit sentinels and must not be replaced by one.
7. **API signature decides the call-site literal**. `Send_Message`,
   `Send_Command`, `Send_Event_For_Reply` source and `GetCoreInterface`
   handle parameters are `long`: use `-1`. `ControlSound`/`ReleaseSound`
   all-sounds ids use `SOUND_ID_ALL` (in `COMMON_H/sound_api.h`).
   `SetWatcherLimit`, `CreateEntityDefault`, `SetWorldState`, and dword
   resource APIs (`SetAnimIndex`, `DrawProjectedTriangles`, `GetBounds`,
   `GetTextureDesc`, `LockSprite`, `UnlockSprite`) also use `-1`; the implicit
   conversion to the parameter type preserves the sentinel bit pattern.
8. Avoid casted sentinels `(unsigned int)-1` and `(HANDLE)-1`. A documented
   pointer sentinel stays explicit and named/documented, using the C++ form
   `reinterpret_cast<void *>(-1)` rather than a plain integer literal.
9. Do not introduce `~0`, `UINT_MAX`, `DWORD_MAX`, `LONG_MAX`, decimal
   `4294967295`, or `0xFFFFFFFFUL`; none are current codebase idioms.
10. **Named domain constants** are the enumerators in the owning shared header:
    `IDF_INVALID_RECORD` (`COMMON_H/idf_reader.h`), `SOUND_ID_ALL`
    (`COMMON_H/sound_api.h`), and `INVALID_TEXTURE`/`INVALID_FONT`
    (`COMMON_H/d_types.h`). Use them at clear domain sites instead of bare `-1`.

## Applied migration (2026-12-28)

444 sentinel occurrences in 120 files across the 63 touched canonical reccmp
targets plus the standalone `sd1_source/PROBE` probe fixture were migrated.
Comments and string literals were not edited. The initial typed pass used
`0xFFFFFFFFu` for dword sentinels; a follow-up replaced all 118 intermediate
`0xFFFFFFFFu` sentinels in 53 files (39 canonical targets plus `PROBE`) with
`-1`, leaving zero `0xFFFFFFFFu` occurrences in the tree.

| Change | Count |
|---|---:|
| Send_Message/Send_Command/Send_Event_For_Reply source `0xFFFFFFFF` -> `-1` | 205 |
| `GetCoreInterface(0xFFFFFFFF)` -> `GetCoreInterface(-1)` | 40 |
| `return 0xFFFFFFFF` in `long` functions -> `return -1` | 36 |
| `return 0xFFFFFFFF` in `dword` functions -> `return -1` | 8 |
| `(HANDLE)-1` -> `INVALID_HANDLE_VALUE` | 33 |
| GetFileSize checks on DWORD/dword locals -> `INVALID_FILE_SIZE` | 9 |
| `(unsigned int)-1` in CSOUND -> `-1` | 3 |
| lowercase `0xffffffffu` -> `-1` (ENGINE) | 18 |
| `ControlSound` / `ReleaseSound` dword id -> `-1` | 6 |
| Other dword API args (SetAnimIndex, DrawProjectedTriangles, GetBounds, GetTextureDesc, LockSprite, UnlockSprite) -> `-1` | 8 |
| `CreateEntityDefault` type arg -> `-1` | 2 |
| `SetWatcherLimit` dword arg -> `-1` | 1 |
| `SetWorldState` long mode arg -> `-1` | 1 |
| FOUNTAIN table literals -> `-1` | 6 |
| `IDF::m_currentRecord` (`int`) assignments -> `-1` (54 from `0xFFFFFFFF`, 14 from `-1`) | 68 |

`CORE_SCRIPT::m_currentRecord` is a separate `int` field in `CORE/CORE.h` and
keeps `-1`.

### Remaining sentinel literals (completed 2026-12-28)

The remaining 143 masked code occurrences of `0xFFFFFFFF`/`0xffffffff` in 74
files across 53 canonical targets were migrated to `-1`, including their paired
comparison sites (`m_font`, `m_texBg`, `filterList`, `m_refId`, `scanId`,
`targetId`, `m_islandHandle`, `m_tailIds`, `itemId`, `entityId`, and
`filterIds`). Comments and string literals were not edited; no `PROBE`
occurrence remained. `CORE/i_save.cpp:62` was verified as already
`fileSize == -1` on the record-size `dword` (data sentinel, not
`INVALID_FILE_SIZE`). Inspection found no non-sentinel 32-bit mask or colour
exception; the full-width `SUN::m_flags` all-bits default became `-1` with its
bit tests unchanged. A masked scan now reports zero `0xFFFFFFFF`/`0xffffffff`
code occurrences in `sd1_source`.

## Reccmp gate and rollback policy

Each migrated target is rebuilt (accepted + analysis), its `.text` parity is
checked, and its `reccmp --nolib` report is compared row-by-row with a report
rebuilt from the pre-migration source in the same environment using
`tools/recon/regress.py --check-json`. Any target whose score or row drops is
rolled back and listed here; style never overrides reconstruction numbers.

## Reccmp verification (2026-12-28)

- Initial pass: all 63 touched canonical targets rebuilt, `.text` parity
  passed, and pre-migration vs migrated `--nolib` reports were identical
  (`score_delta` `0.000000000`, no `up`/`down`/`new`/`lost`/`renamed`/
  `unmatched` rows). **63 / 63 passed; no rollback required.**
- Follow-up `-1` pass: all 39 affected canonical targets (including
  `ENGINE`, `NAVIGATOR`, and `RANSACK` built with `SD1_TC=rtm`) rebuilt,
  `.text` parity passed, and pre/post `--nolib` reports were identical
  (`score_delta` `0.000000000`, zero changed rows). **39 / 39 passed; no
  rollback required.** `PROBE/pm.cpp` also compiles with `pm.ps1`.
- `PROBE` is not one of the 105 canonical targets; it is a standalone probe
  fixture with no canonical reccmp report.
- The canonical reports for `CORE`, `MAP`, and `NAVIGATOR` were stale relative
  to their pre-migration source builds; their rebuilt scores are `CORE`
  `0.988805`, `MAP` `0.983862`, `NAVIGATOR` `0.932523`. Sentinel migration
  changed none of them.
- Remaining-sentinel cleanup: all 53 affected canonical targets (including
  `ENGINE`, `NAVIGATOR`, and `RANSACK` under `SD1_TC=rtm`) rebuilt, `.text`
  parity passed, `datacmp` reported 0 issues, and pre/post `--nolib` reports
  were row-identical (no score or row changes). **53 / 53 passed; no rollback
  required.**
- Named-constant pass: all 57 affected canonical targets (including `ENGINE`,
  `NAVIGATOR`, and `RANSACK` under `SD1_TC=rtm`) rebuilt, `.text` parity
  passed, `datacmp` reported 0 issues, and the compared `--nolib` fields/diff
  text matched the saved baseline (trailing whitespace normalized). The only
  change was `CANNON::Fire` matching `0.712486` -> `0.713249` (Accuracy/Progress
  98.886941), because its saved baseline report predated the rebuilt current
  HEAD analysis object; no row regressed. **57 / 57 passed; no rollback
  required.**

## Signed `GetFileSize` verification (2026-12-28)

The five deliberate signed `GetFileSize` locals were audited against the
reference asm and remain `int` with `-1`:

- `ACTION_EDITOR::BuildActionContent` (`0x10002160`) and
  `ACTION_EDITOR::LoadActionRecord` (`0x100023B0`): the reference compares the
  result with `-1`, uses signed `jle`/`jg` loop tests, and performs signed
  `-4 - m_used` arithmetic (`mov eax, 0FFFFFFFCh; sub eax, m_used; add ebp,
  eax`).
- `CORE_ACTION::LoadAction` (`0x10001150`): the reference stores the result in
  the signed local and uses signed `jle`/`jl` rotation and line loops whose
  bounds and `malloc`/`ReadFile` sizes derive from it.
- `CORE_ACTION::GetGoodsText` (`0x100037B0`): the reference compares the result
  with `-1` and clamps with signed `cmp esi, 104h; jl`.
- `LCORE::GetLocationText` (`0x1000C420`): the reference compares the result
  with `-1` and clamps with signed `cmp esi, 0FAh; jl`.

No source or code change was needed; `ACTION_EDITOR` and `CORE` reports remain
at their baseline rows.

## Completed value-convention work

### Named domain constants (introduced 2026-12-28)

The four deferred domain names are compile-time `enum` values (no macros or
typedef aliases) that preserve the compiled `-1` value:

- `IDF_INVALID_RECORD` in `COMMON_H/idf_reader.h`: all 68 `IDF`/`DRUNKARD_IDF`
  `m_currentRecord = -1` assignments, all 25 not-found `return -1` sites in the
  `IDF::FindRecord` / `FindKey` / `FindName` / `HashLookup` implementations
  that return record indexes, and the two explicit record-not-found call-site
  checks (`Boarding/f_loading.cpp`, `SHIP/z_process.cpp`). The `IDF_INVALID_RECORD`
  constant is not used for unrelated negative returns. `CORE_SCRIPT::m_currentRecord`
  remains bare `-1` because it is the separate quest-script record field, not
  the IDF record index.
- `SOUND_ID_ALL` in `COMMON_H/sound_api.h`: the six `ControlSound`/`ReleaseSound`
  all-sounds call sites (`CORE/g_lcore.cpp`, `MENU/window_options.cpp`,
  `Cinema/CINEMA.cpp`) and the two internal `id == -1` checks in
  `ENGINE/g03_sound.cpp` (`CSOUND::ControlSound` / `ReleaseSound`).
- `INVALID_TEXTURE` and `INVALID_FONT` in `COMMON_H/d_types.h` (the shared
  header included by all users; there is no dedicated shared texture header):
  applied to clear named texture/font handle fields, arrays, globals,
  initialization/comparison sites, and matching handle-returning engine/font
  functions. This covers the named `m_texture` / `m_textureHandle` /
  `m_textureBuffer` / `m_textureStages` / `m_tex*` / `*Texture*` fields and
  globals, `m_font` fields, `FONT::GetFont` invalid-face returns,
  `ENGINE_FONT_MANAGER::LoadFont`, `FontTextureCache::LoadPage`/`m_current`,
  engine texture-slot creation/binding returns, and the matching interface stubs
  in `ENGINE/g01_api_base.h`.

### High-confidence field-type fixes

- `ACTION_EDITOR`/`QUEST_EDITOR::m_selectedType` -> `int`; `FALL_OBJECT::m_handle`,
  `GAME_ENTITY::m_handle`, `FAKEL2_TARGET::m_texture`
  -> `long`; SHIP class/entity view fields (`m_handle`/`m_linkId` `long`,
  `m_owner` `PLAYER *`, now fully using `GAME_ENTITY`); ENGINE
  `FontTexturePage`/GDI texture handles -> `int`;
  `ENGINE_GEOM_SUBMESH/SUBHDR::m_vertexCount` and
  `GeometryGroup::m_vertexCount` -> `int`.
- All fixes preserve the reference layout and reccmp baseline; compensating
  casts were removed where the declared type was proven by reference asm or
  unambiguous signed branches.

### Broad field-type consistency (completed 2026-12-28)

All remaining mixed signed/unsigned field declarations were audited by
semantic domain; offsets, layout and ABI are unchanged and no function
signature or mangled symbol changed.

- **SERVICE texture/resource handles -> `long`.** Game-module texture fields
  follow `SERVICE::LoadTextureResource`/`LoadTexture` (`long`): `m_texture`,
  `m_textureHandle`, `m_tex*`, `*Texture*`, plain mesh/world descriptor
  `texture` words, `FOUNTAIN_TEXGROUP::handles`, `NSEA_MID::m_material`,
  `SEA_BLOCK::texture` and `SEA::m_textureHandle`. This covers Binokular,
  Blood, `INTRODUCTION`/`INTRODUCTION_NEW`, DAMAGE, EXPLOSION_X, Linker,
  SQUAD_CONTROL, SPYGLASS, TOOLS_TACTIC, Boarding, NAVIGATOR, ABORDAGE_LOADER,
  SKIP_TIME, FOUNTAIN, Rain, nsea, WaterTrail, SAIL, DemoLogic, SEA,
  `WS_BACKGROUND`/`XWINDOWS`, the `WS_*` widgets and PROBE; compensating
  `(dword)`/`(int)` casts on assignments were removed. ENGINE internal
  texture-slot handles are signed `int` instead:
  `ENGINE_GEOM_SUBMESH::m_textureHandle` and local
  `ENGINE_GEOM_SUBRECORD::m_textureIndex` match `CreateTexture` and the local
  `int texTable[]`, and the `(dword)` casts in `g05_geom.cpp` were removed.
- **Font handles -> `long`.** `m_font` and the paired alternate `m_fontDim`
  follow `VAPI::LoadFont`/`LoadFontPage` and `ReleaseFontPage`/
  `SetCurrentFontPage` (`long`) in Boarding, `ws_background_types`,
  tacticlogic, `WS_EDITSTRING`, `WS_LIST`, `WS_VCHECK`/`WS_VMENU`/`WS_VRADIO`,
  XWINDOWS, NAVIGATOR, DIALOG_TERMINAL, MESSAGE_TERMINAL, SQUAD_CONTROL,
  TARGET and WSPOPUP; redundant `(dword)`/`(int)`/`(long)` casts were
  removed. `VideoCamera::m_font` remains WinAPI `HFONT`.
- **Surface/sprite handle fields -> `int`.** Module-facing surface handles
  are signed sentinel values with `-1`/`-1234` sentinels and `int` helpers:
  `FONT::m_surface`, `CEdit::m_surface`, `WSPOPUP_FONT::m_surface`,
  `UI_FORMAT_BLOCK`/`UI_BUTTON_STATE`/`CControl`/`MENU_UI_SLOT`/
  `MENU_OPTION_SLOT_VIEW` surface arrays, `MENU_KEY_GROUP::surface`,
  `KeyControlsWindow::m_overlaySurface`, `MENU_SAVE_ENTRY::surface`,
  `MENU_ICON_SET`/`MENU_UI_SURFACE_SET` surfaces and
  `RANSACK_TITLE_DESC::m_surface` match the existing `int`
  `m_canvasSurface`/`m_backgroundSurface`/`m_screenSurface`/`m_titleSurface`/
  `m_pixelSurface`/`m_goodsSurface`/`m_mapCloseSurface`/`m_screenTexture`
  and `STATUS` descriptor surfaces; the UI parser/surface casts were removed.
  The `API2D` interface itself keeps its `dword` API signatures.
- **Model/entity/camera/sentinel IDs -> `long`.** Entity model handles and
  sentinel message IDs follow the `long` VAPI/entity-handle convention:
  `m_modelId` in Boarding, Cinema, MAN, ZOMBI and SHIP;
  `ISLAND::m_mainModelId`, LAND_SECTOR `m_activeModelId`/`m_primaryModelId`;
  Linker `m_nodeId`/`m_frameIndex`/`m_texture`; camera/view/entity target
  handles (`m_viewId`, `m_cameraId`, `m_cameraEntityId`, `m_targetEntityId`,
  module `m_targetId`), sound handles (`m_soundHandle` and SHIP's sound/entity
  handles) and the SHIP class handle fields. Compensating `(int)`/`(dword)`
  casts on their assignments were removed. `GAME_ENTITY::m_handle` stays
  `long`; `m_selectedType` and `m_slotBlock.m_slot` stay `int`.
- **Full `SHIP_ENTITY` -> `GAME_ENTITY` migration (SHIP).** The local
  `SHIP_ENTITY` and `SHIP_PLAYER_HOLDER` views were removed; `SHIP/c_ship.cpp`,
  `e_giants_nav.cpp` and `z_process.cpp` use canonical `GAME_ENTITY` fields
  (`m_id`, `m_handle`, `m_refId`, `m_level`, `m_linkId`, `m_owner`,
  `m_angles`, `m_boundsA`/`m_boundsB`, `m_radius`, `m_pos`, `m_dir`) and
  `SHIP::m_modelId`/handle fields are `long`. All other SHIP rows stay at
  baseline; the accepted residue is `SHIP::ProcessMessage(unsigned char *)`
  (`0x10009400`) matching `0.7097537878787878 -> 0.7083333333333334`
  (documented below and in `notes/ship.md`).
- **Verification.** All 55 affected canonical targets were rebuilt
  (ENGINE/NAVIGATOR/RANSACK with `SD1_TC=rtm`): `.text` parity passed,
  `datacmp --all` reported 0 issues for every target, and 54 targets are
  row-identical to the saved baseline; SHIP differs only in the accepted
  `0x10009400` row above. No row regressed elsewhere.

## Remaining exceptions

### Explicit pointer failure sentinel (2 places)

`TOOLS_LAUNCHER::Load` returns `reinterpret_cast<void *>(-1)` as an explicit
pointer failure value, documented in `notes/tools_launcher.md`. Keep the cast;
do not replace it with bare `-1` or `NULL` unless the reference contract is
shown to use that value.

### Named-domain sites intentionally left bare `-1`

- `BALLISTIC` `g_textures[4]` is a geometry record handle
  (`LoadResourceByName`/`ReleaseGeometryRecord`); texture slots 0-3/5 use
  `INVALID_TEXTURE`, while slot 4 and its reset/check remain bare `-1`.
- `EXPLOSION_X_REGISTRY::m_textures[]` and the `EXPLOSION_X_SPARK::Init`
  `texture` argument are `.cff` geometry records, not texture slots.
- `Boarding` `m_texBlood` / `m_texLight` / `m_texShader` are `long` entity
  handles from `CreateEntityDefault` / `DeleteEntity`, not texture slots.
- `Cinema` `m_modelTexA` / `m_modelTexB` come from
  `LoadResourceByName(1, ...)` geometry records, and
  `ENGINE_API_OBJECT::m_texture` / `SERVER::m_api.m_texture` hold cursor
  geometry-cache records (`LoadFile` / `GetBounds` / `DeleteRecord`).
- Valid special `-1`/`-2` API selectors remain literal: `DrawSpriteBlend` `-1`
  (primary surface) / `-2` (render surface), `SpriteLock` / `UnlockSprite` `-1`
  (screen surface), `FillSprite(-1, ...)`, and `GetTextureDesc(-1)`
  (render-surface/video-mode descriptor).
- Non-handle texture-related sentinels remain bare `-1`:
  `m_textureEntries[].m_lastUsedFrame` (frame stamp), `m_maxTextureWidth`/
  `Height`/`Size` (limits), `WSPOPUP` `g_fontFlag` (flag), and the generic
  API2D sprite/image loader failure paths (`ENGINE` `LoadSprite`/`CreateSprite`,
  `STATUS::LoadTextureName`/`LoadCachedImage`) whose return values are generic
  sprite/image surface ids rather than texture/font handles.

### Field-type values intentionally left unchanged

- `CollisionMesh::m_vertexCount` (pointer-offset arithmetic only) and
  `SHIP_MESH_RESULT::m_vertexCount` (the signed test is already on an `int`
  local, with no cast-masked field access) stay `dword`.
- `STATUS_GOODS_ENTRY::m_image` (inherited from `GAME_GOODS`) is a cached image/sprite handle from
  `LoadCachedImage` (`int`) consumed by `BlitImage`'s `int image` parameter,
  not a SERVICE texture slot; `MAP::m_anchorTexture`/`m_messageTexture` are
  `MapLoadImage` image handles (`int`); `CORE::m_screenTexture` is an API2D
  sprite surface (`int`). `ENGINE` internal `m_textureHandles[0x400]` is a
  `dword` union with `void *m_sprites`/`m_modelPtrs` (pointer-width debug
  view), and `SERVER::m_cursorTexture` is the `dword` cursor value passed
  through `SetCursorValue`/`GetCursorValue` (MAP supplies a sprite surface
  id). Raw `ENGINE_GEOM_*` file-record fields stay `dword`.
- `ALPHABLENDER_SEGMENT::m_modelId` and `DAMAGE_SEGMENT::m_modelId` stay
  `dword`: they are context-slot indices consumed by
  `SERVICE::GetContextSlot(dword)`, not entity handles (the entity/model
  `m_modelId` fields are `long`).
- `SPRITE_TRAIL_VERTEX::m_frameIndex` (`COMMON_H/face.h`) stays `dword`: it
  is a render-vertex frame index with no sentinel or signed operation;
  `Linker::m_frameIndex` is a signed message frame index (`long`).
- `PLAYER_PROFILE::m_nodeHandle` is an `int` ship entity handle in the shared
  player record, while `COORDINATOR::m_nodeHandle` is a `long` render-light
  resource handle; these are unrelated domains. Likewise `m_entityId`,
  `m_ownerId`, `m_serviceId`, `m_recordId` and the `ENGINE` layer message
  `m_targetId` retain their per-module/API words (`dword` entity/message
  words, `int` engine word views or local record indexes, and `long` only for
  handled entity/camera targets listed above); they are not forced together.
- Globals `g_surfaces`/`g_trackedSurfaces`/`g_typeIconSurfaces`/`g_curSurface`
  stay `dword` API2D surface words (with boundary casts where signed checks
  are performed), while module struct surface fields are `int`.
- `targetPair[1]` and trace filter arrays stay `dword`: `TraceModel` exposes
  dword words, call sites explicitly cast the array pointer, and there are no
  signed comparisons/indexing. Byte record/particle flags are not 32-bit
  sentinels. `WS_*::m_handle`/`TOOLS_LAUNCHER::m_handle[]` pointer handles,
  `WSPOPUP_FONT_ENTRY::handle` (`HGDIOBJ`) and `VideoCamera::m_font` (`HFONT`)
  are unrelated handle types and remain as declared.
- The camera and video entity views use canonical `GAME_ENTITY::m_owner`
  (`PLAYER *`) and read the owner state at +0x1C4 through
  `PLAYER_PROFILE::m_isPlayer`.
- Remaining descriptor flag fields were reviewed: `TOOLS_LAUNCHER` uses the
  canonical `ENGINE_CONFIG::clearScreen` dword 0/1 flag; `LAND_SECTOR::m_view.m_camera.m_entityB`
  is an int `-1` sentinel matching `ENGINE_CAMERA_RECORD::m_entityB`.

### Accepted x87 tie-break from the full `SHIP_ENTITY` migration

`SHIP::ProcessMessage(unsigned char *)` (`0x10009400`) drops from baseline
matching `0.7097537878787878` to `0.7083333333333334` after the entity-view
migration: for the commutative `randomPos + dir * 80.0f` components VC6 emits
`fld randomPos; fadd dir*80` instead of `fld dir*80; fadd randomPos` (matched
reference count `1160 -> 1157`; loses `0x1000B108`/`0x1000B11A`/`0x1000B12C`
`fmul 80.0` and `0x1000B1A4` `fstp`, gains `0x1000B084` `fld`). The user
accepted this single-row residue for type/struct uniformity; all other SHIP
rows, all 5 vtables, `datacmp` (174/0), `.text` parity (`0x1916a` both sides)
and all other field/domain changes above remain at baseline.

### Narrow masks, fills and colors

`0xFF` / `0xFFFF` / `0xFFFFFF` byte fills, byte masks, 16-bit colors and RGB
masks are not 32-bit sentinel values and stay untouched. Use `0xFFu` / `0xFFFFu`
only where an unsigned narrower mask is required.

## Blocked

None.
