# Value and sentinel conventions

> **Status: ACTIVE (2026-12-28).** One convention for all-ones/sentinel values
> in `sd1_source/`. Sentinel literals use `-1` for 32-bit values regardless of
> signedness; WinAPI and file-size APIs keep their named constants. The
> remaining `0xFFFFFFFF` sentinels are migrated and the clear IDF, sound,
> texture, and font domain constants are introduced; field-type consistency
> remains deferred until reconstruction closes.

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
   Deliberately signed `int` locals that perform signed size arithmetic
   (`int size = (int)GetFileSize(...)`) keep `-1` until their arithmetic is
   audited; do not cast `INVALID_FILE_SIZE` into an `int` comparison.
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
   pointer sentinel such as `(void *)-1` stays explicit and named/documented,
   not replaced with a plain integer literal.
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

## Deferred to post-reconstruction development

These items are intentionally outside the mechanical sentinel migration. The
clear named domain constants have since been introduced (see below); the
remaining items need type or broader domain analysis and are to be handled one
target/domain at a time after reconstruction closes. The remaining
sentinel-literal migration itself is complete (see above).

### Signed `GetFileSize` checks (5 places)

`ACTION_EDITOR` 481/519, `CORE/a_action.cpp` 99/207, and `CORE/i_save.cpp` 1101
cast `GetFileSize` to `int` and keep `-1` because their subsequent size
arithmetic/loop bounds are signed. Revisit only with a size-type audit: decide
whether the local should be `DWORD`/`dword` checked against `INVALID_FILE_SIZE`,
or remain `int` with `-1`, and verify both the arithmetic and the generated
code.

### Explicit pointer failure sentinel (2 places)

`TOOLS_LAUNCHER::Load` returns `(void *)-1` as an explicit pointer failure
value, documented in `notes/tools_launcher.md`. Keep the cast; do not replace
it with bare `-1` or `NULL` unless the reference contract is shown to use that
value.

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

Remaining bare `-1` sites deliberately outside these domains:

- `BALLISTIC` `g_textures[4]` is a geometry record handle
  (`LoadResourceByName`/`ReleaseGeometryRecord`); texture slots 0-3/5 use
  `INVALID_TEXTURE`, while slot 4 and its reset/check remain bare `-1`.
- `EXPLOSION_X_REGISTRY::m_textures[]` and the `EXPLOSION_X_SPARK::Init`
  `texture` argument are `.cff` geometry records, not texture slots.
- `Boarding` `m_texBlood` / `m_texLight` / `m_texShader` are entity handles
  from `CreateEntityDefault` / `DeleteEntity`, not texture slots.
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

### Signed/unsigned field-type consistency

Some shared and per-module structs still declare the same sentinel field with
different types (`long` vs `dword`, `int` vs `DWORD`, for example
`GAME_ENTITY::m_handle`, texture/font/surface fields, `desc.flag`,
`m_selectedType`, `m_slotBlock.m_slot`, `targetPair[1]`). `-1` makes the bit
pattern identical at runtime, but changing a field type can affect overload
resolution, format strings, and VC6 code generation; audit the type per
class/module and verify reccmp after any declaration change.

### Narrow masks, fills and colors

`0xFF` / `0xFFFF` / `0xFFFFFF` byte fills, byte masks, 16-bit colors and RGB
masks are not 32-bit sentinel values and stay untouched. Use `0xFFu` / `0xFFFFu`
only where an unsigned narrower mask is required.
