# Union UNCLEAR decisions (P4)

Date: 2026-12-31. Scope: the four union UNCLEAR rows and two cast UNCLEAR
rows from `union-audit.md`, plus the remaining `FIRE_CANDLE2_POS` and
`GeometryObject` checks. Read-only evidence from `ref/rea/ida`, `notes/`,
and the current tree; baseline is `baseline-batchH6` (all 105 targets).

## 1. `PLAYER_PROFILE` dialog buffer (`COMMON_H/player_types.h`)

RESOLVED in Batch E (`6f03e7b8`): the former
`union { char m_dialog[0x40]; struct { m_dialogFile[0x20]; m_speech[0x20]; }; }`
is removed and the profile has two plain fields `m_dialogFile[0x20]` and
`m_speech[0x20]`. `CHARACTER_EDITOR` writes/reads both at profile
`+0x2B0`/`+0x2D0`; CORE `OpenDialogTerminal` (`0x10008C00`) and
`CORE_ACTION_ARG_DIALOG` use only `+0x2B0`; no game module reads `+0x2D0`.
The two strings are separate fields, not a variant of one 0x40 buffer.

## 2. `PLAYER_SLOT_BLOCK` prize ship (`COMMON_H/player_types.h`)

RESOLVED in Batch E (`6f03e7b8`): `PLAYER_SLOT_BLOCK` keeps only
`int m_slot; PLAYER *m_slots[6];`. RANSACK `0x10007BC0` reads `+0xA40`, which
is `m_slotBlock.m_slots[0]`, and writes `m_slotBlock.m_slot = 0` at `+0xA3C`;
`RANSACK/j_ship.cpp` uses `m_slotBlock.m_slots[0]` for the prize. There is no
separate prize field.

## 3. `PLAYER_BORT m_borts[5]` block (`COMMON_H/player_types.h`)

RESOLVED in Batch E (`6f03e7b8`): the `PLAYER_SHIP_EXTRAS` /
`m_shipExtras` / `m_fortCannonCount` / `m_lastShotIndex` aliases over the
same `+0x7C4` block are gone; `PLAYER` and `PLAYER_SAVE` use
`PLAYER_BORT m_borts[5]`. RANSACK `0x10007800` swaps the 0x28-byte block,
FORT_CANNON `0x10001A60` writes `+0x7C4`, TARGET reads `+0x7C4`, and Fort
sites use `m_borts[0].m_count`. `PLAYER` remains 0xA60 bytes.

## 4. `UI_FORMAT_BLOCK::head` (`COMMON_H/ui_types.h`)

KEPT as a natural variant union; no source change. Reference evidence:

- `TWN_ParseFormat` (`0x10008C20`) parses `txt:"..."` into the block base
  (`[esi]`), using the full 0x100-byte text area for titles.
- `TWN_CreateButton` (`0x10009880`) parses `txt1:"..."` into `[ebx+0x80]`
  (`caption2`) and `txt:"..."` into `[ebx]` (`caption`), i.e. two 0x80-byte
  button captions over the same 0x100-byte head area. Both paths share the
  same post-head fields (`run` at `+0x100`, `x`/`y`, `type`, `surfaces`,
  `widget`) and the same 0x1D0 block size.
- MAP, MENU and RANSACK siblings have the same parse/create offsets
  (`head.text` in format parsing; `head.button.caption` at +0,
  `head.button.caption2` at +0x80 in button creation).
- `UI_FORMAT` is already a separate text-only format type used by the
  `*_ParseFormatEx` paths, so the block does not conflate unrelated layouts.

The union members already have explicit names (`head.text` and
`head.button.caption`/`caption2`); keep.

## 5. `g04_cache.cpp` mesh cast (`ENGINE/g04_cache.cpp`)

LEFT as a documented boundary cast. In `GEOMETRY::DrawInstance`
(`0x4106B0`) and `GEOMETRY::DrawInstanceSimple` (`0x410860`) the reference
loads the instance dword at `+0x10` into `esi` and, after `test al, 40h`,
pushes that raw value to `ENGINE_G12_RENDERER::DrawMesh` (`0x41D5A0`).
`DrawMesh` dereferences the argument as `ENGINE_G12_MESH`
(`flags/verts/tris/vertCount/triCount`; it checks `triCount > 0` and
`vertCount >= 3`). The instance `+0x0C` word is `m_flags`; `+0x10` is the
discriminated geometry handle (`GAME_ENTITY::m_handle` slot, and the same
slot is the natural `m_geometry { int m_cacheIndex; GeometryMesh *m_mesh; }`
union in `GeometryObject`): flag `0x40` selects a mesh pointer, otherwise the
value is a record/cache index. The `reinterpret_cast` stays at the call
boundary as the faithful original raw-handle idiom; no new union or layout
change was introduced. Both functions remain 100.00%.

## 6. `MT_WIDGET_STATE` (`MESSAGE_TERMINAL`)

CHANGED: identified as a `PLAYER` view; the partial struct is removed.
Event `0xBC5` is `MSG_CORE_GET_PLAYER` (3013), whose `CORE` handler returns
`PLAYER *m_players[m_selectedPlayer]`. `PLAYER_POINTERS::m_stateFlags` is at
`+0x08` inside `PLAYER_POINTERS` (`+0x94` absolute in `PLAYER`; probe:
`m_pointers=0x8C`), exactly the `clipState` offset read by `Realize`. The flags `2`/`4`/`0x10`/`0x40` are the
same ship-state flags `NAVIGATOR::Realize` uses for the city, boarding and
assault map buttons; `MESSAGE_TERMINAL::Realize` shifts its panel when those
buttons are shown.

`MESSAGE_TERMINAL.h` now stores `PLAYER *m_player` at `+0x50` and
`PLAYER *m_statePlayer` at `+0x7A0`; `Init` performs the reference's single
`GetPlayer` call and two stores, and `Realize` reads
`m_statePlayer->m_pointers.m_stateFlags`. Layout probe:
`sizeof(MESSAGE_TERMINAL)=0x7AC`, `m_player=0x50`, `m_statePlayer=0x7A0`,
`m_keyDown=0x7A4`, `m_textHeight=0x7A8`. Reccmp `--nolib`: 20/20 rows
unchanged at 100.00%.

## 7. Remaining audit items

- `FIRE_CANDLE2_POS` (`Fire_Candle2/Fire_Candle2.h`): removed; it duplicated
  the canonical 12-byte `GAME_VECTOR` (`x/y/z`, `v[3]`, `bits[3]`).
  `FIRE_CANDLE2_OBJ::scale`, `FIRE_CANDLE2::m_points[64]`,
  `MakeFireCandlePos`, `nodeScale` and `spawnOffset` now use `GAME_VECTOR`;
  the reference-shaping local is `const GAME_VECTOR &origin = m_pos;`.
  Layout probe: `sizeof(FIRE_CANDLE2)=0x670`, `m_points=0x160`, `m_state=0x460`,
  `sizeof(FIRE_CANDLE2_OBJ)=56`, `scale=0x24`. Reccmp `--nolib`: 18/18 rows
  unchanged at 100.00%.
- `GeometryObject` (`ENGINE/g07_geometry.h`): local duplicate of the
  `GAME_ENTITY` prefix/tail with its own names (ARTIFACT by the audit); its
  `m_geometry` field is a natural discriminated union (ORIGINAL by the audit).
  The `g07_query.cpp` casts are ENGINE-internal layer-entity views; full
  unification with `GAME_ENTITY` is deferred to the ENGINE duplicate pass
  (Batch D), not a union UNCLEAR. No ENGINE rows changed.

No confirmed original-engine bug or UB was added to
`docs/original-engine-bugs.md` by these decisions.

## Verification

- Full sequential 105-target analysis rebuild (`pwsh`, RTM for
  `ENGINE`/`NAVIGATOR`/`RANSACK`) + `reccmp --nolib` JSON/HTML: 105/105 built,
  `ALL_OK` against `baseline-batchH6`; `compare_reports.py`: 0 problems,
  0 other changes, 0 missing reports; project totals unchanged
  (Accuracy/Progress 99.356629%, 4632 rows).
- Modified targets: `MESSAGE_TERMINAL` 20/20 and `Fire_Candle2` 18/18, both
  including exact 100.00% rows; `datacmp --all --verbose` 0 issues on both.
- `annotations_lint.py --strict` exit 0; `git diff --check` clean (only the
  expected LF notice for LF-only `notes/engine.md`); C++ files and other notes
  CRLF.
