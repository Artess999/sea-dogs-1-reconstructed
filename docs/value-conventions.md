# Value and sentinel conventions

> **Status: ACTIVE (2026-12-28).** One convention for all-ones/sentinel values
> in `sd1_source/`. Sentinel literals use `-1` for 32-bit values regardless of
> signedness; WinAPI and file-size APIs keep their named constants. The rest of
> the field-level migration is deferred until reconstruction closes.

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
   handle parameters are `long`: use `-1`. `ControlSound`/`ReleaseSound` ids,
   `SetWatcherLimit`, `CreateEntityDefault`, `SetWorldState`, and dword
   resource APIs (`SetAnimIndex`, `DrawProjectedTriangles`, `GetBounds`,
   `GetTextureDesc`, `LockSprite`, `UnlockSprite`) also use `-1`; the implicit
   conversion to the parameter type preserves the sentinel bit pattern.
8. Avoid casted sentinels `(unsigned int)-1` and `(HANDLE)-1`. A documented
   pointer sentinel such as `(void *)-1` stays explicit and named/documented,
   not replaced with a plain integer literal.
9. Do not introduce `~0`, `UINT_MAX`, `DWORD_MAX`, `LONG_MAX`, decimal
   `4294967295`, or `0xFFFFFFFFUL`; none are current codebase idioms.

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

## Deferred to post-reconstruction development

These items are intentionally outside the mechanical sentinel migration. They
need domain or type analysis and are to be handled one target/domain at a time
after reconstruction closes.

### Remaining `0xFFFFFFFF` sentinels (181 occurrences in 92 files)

Most are field/global initializers, assignments, and equality checks whose
field is already a 32-bit sentinel. Typical groups:

- **Resource / texture / font / surface slots:** `m_texture`, `m_textureHandle`,
  `m_textureHandle[]`, `m_cursorTexture`, `m_font`, `m_texBg`, `m_texBlood`,
  `m_texLight`, `m_texShader`, `m_modelId`, `m_geoId`, `m_surfaceA`,
  `m_backgroundSurface`, `m_screenSurface`, `g_surfaceDefault`, `g_curSurface`.
- **Entity / target / record / event ids and flags:** `m_targets[].id`,
  `targetPair[1]`, `m_indices[].m_recordId`, `m_unk_04[5]`, `m_unk_50`,
  `m_slotBlock.m_slot`, `m_nodeId`, `m_frameIndex`, `m_handle`, `m_refId`,
  `m_addressType`, `m_selectedType`, `m_state`, `m_lastEvent`,
  `m_layerFlags[]`, `m_cameraIndexMap[]`.
- **Locals and scratch arrays:** `info[1]`, `refs[1]`, `context[1]`,
  `traceContext[1]`, `filterList[...]`, `hitFlag`, `key`, `unk_344`,
  `unk_348`, `unk_34C`, `unk_35C`, `unk_360`, `unk_224DC`, `unk_224E0`.

All of these are sentinels and should become `-1` (not `0xFFFFFFFFu`). The
cleanup must:

1. Search masked source (comments/strings ignored) and inspect the declared
   type in the owning header; fix assignment and all comparison sites together
   so a field does not mix `0xFFFFFFFF` and `-1`.
2. Convert equality/inequality checks such as `m_font == 0xFFFFFFFF`,
   `filterList[i] != 0xFFFFFFFF`, and `while (scanId != 0xFFFFFFFF)` carefully.
   `-1` preserves the sentinel bit pattern, but `dword` comparisons can emit
   C4018 signed/unsigned warnings; check the generated body rather than adding
   casts.
3. Special case: `CORE/i_save.cpp:62` checks `fileSize == 0xFFFFFFFF` on a value
   read from a save/file record, not the result of `GetFileSize`. It is a data
   sentinel, not `INVALID_FILE_SIZE`; classify the record field before changing
   it.
4. Rebuild each touched target, run `build_debug_vc6.py --target <T>`, and
   compare `reccmp --nolib` with the pre-change report. No target may lose a
   row or percentage.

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

### Named domain constants (not introduced in the mechanical pass)

The repeated meanings above can later get domain names instead of bare `-1`:

- `IDF_INVALID_RECORD` for `IDF::m_currentRecord` / record-not-found checks.
- `INVALID_TEXTURE` for texture/handle slots.
- `INVALID_FONT` for font handles.
- `SOUND_ID_ALL` for `ControlSound` / `ReleaseSound` (`-1` means all sounds).

Add them when each domain is touched, keeping the same compiled constants and
rechecking the affected targets.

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
