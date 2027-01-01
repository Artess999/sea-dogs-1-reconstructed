# R-015 — catalogue / full-report / data drift

- **Date:** 2027-01-01
- **Role:** fixer
- **Scope:** R-015 (`docs/decompilation-review.md` §6.4, §7): B05-F03, B06-F07,
  B06-F06/stale names, B13-12, B13-22, B14-m01..m05, B17-m01, B12-m01,
  `docs/unmarked-debt.md`.
- **Constraints kept:** no `sd1_source/` changes, no builds, no git-index or
  commit operations, `docs/decompilation-review.md` untouched (FINAL-SYNC owns
  it), no report hand-editing.

## 1. Files changed

- `docs/unmarked-debt.md` — verified 2027-01-01 counters and full-report CRT
  coverage limitation.
- `notes/town.md` — current `ref_inventory` counts (388/182/180/26) and
  explicit B05-F03 cause/limits.
- `notes/map.md` — explicit B06-F07 cause/limits (counts already current).
- `notes/tools_shipeditor.md` — B13-12 dead empty-name guard documented as
  preserved reference shape.
- `notes/land_sector.md` — B12-m01 `g_unusedConst*` documented as preserved
  reference data-shape slots.
- `notes/action_editor.md` — B13-22 snippet sync verified and recorded.
- `notes/marker.md` — one stale `f4` override name corrected to `Execute`.
- `reviews/R015-catalogue.md` — this report.

`reccmp/annotations/`, `sd1_source/`, `tools/` were not edited by this task.
`tools/reccmp/add_source.py` and the regenerated `ACTION_EDITOR` reports are
the concurrent report-sync work (verified below, not attributed to R015).

## 2. Unmarked debt, marker audit and catalogue coverage

`python tools\recon\marker_audit.py` (system Python, 2027-01-01):

- **10,368** code markers in **105** modules;
- **10,266** on IDA procedure starts;
- **102** inside IDA procedure bodies (IDA-merged / unsplit adjacent bodies);
- **0** data-side markers in the wrong section.

`docs/unmarked-debt.md` was updated from the stale 10,354 / 10,260 / 94 to
these verified values and dated 2027-01-01.

`ref_inventory.py --check-catalogue reccmp\annotations\<T>.cpp` for all **105**
annotation targets: **105/105 exit 0, 0 failures**, no missing module body
(`Current debt: None`). TOWN currently reports **388** bodies
(182 module / 180 library / 26 unknown) in `reports/inventory/TOWN.json`;
`notes/town.md` was corrected from the stale 392/30 wording.

Presence audits also re-run on 2027-01-01:

- `blindspots.py --all`: 20,669 IDA procedures; 17,174 Ghidra procedures
  (16,553 `same_start`, 3,748 IDA-only, **0 Ghidra-only**); 10,246 blind
  procedures in 85 modules (unmarked CRT/library bodies or non-code fragments);
  94 literal gap rows, **0 with non-padding bytes**.
- `structure_audit.py --all` (via `reports/reccmp/structure-audit.json`):
  249 starts outside every IDA interval, **0 strong / 249 weak**, no strong
  missed module body; 3,973 unexplained `.text` spans (306,651 bytes).

## 3. TOWN / MAP full-report `LIBRARY` drift (B05-F03, B06-F07)

Verified against current `reports/reccmp/*_full.json` and catalogues:

| target | catalogue `LIBRARY` | full function rows | absent from full | address range | canonical `--nolib` |
|---|---:|---:|---:|---|---|
| `TOWN` | 178 | 353 = 210 module + 143 library (+10 vtables) | **35** | `0x10012172..0x10019440` | 210/210, 99.920157% |
| `MAP` | 217 | 361 = 198 module + 163 library (+9 vtables) | **54** | `0x10011a72..0x10019ce0` | 198/198, 99.893185% |

Cause (proven): the 35/54 names are reference-only CRT/link-closure bodies
(for example `nullsub_5`, `found_bx`, `__cftoe_g`, `_fgetc`, `RtlUnwind`,
`__unwind_handler`, `__DllMainCRTStartup@12` on MAP). None of the absent names
or addresses exists in our analysis PDB / `*_full.json`; toolchain fingerprint
is `LIB-DIFF` with ref-only Rich entry `0xc1c7b` and differing closure counts
for both targets. These are not module bodies and are excluded from `--nolib`.

Annotation repair is not possible without source/PDB changes: the markers are
already reference-accurate and no corresponding build symbol exists. They were
kept for reference coverage; the limitation is documented in
`docs/unmarked-debt.md`, `notes/town.md` and `notes/map.md`.
No `FUNCTION`/`--nolib` row is affected. MAP entry `0x100128dc` is now a
`LIBRARY` marker (`MAP` `function_count` 198); notes already match.

## 4. WS_LIST (B17-m01)

Re-verified current state:

- `reccmp/annotations/WS_LIST.cpp`: 18 FUNCTION, 10 LIBRARY, 2 VTABLE,
  **0 GLOBAL, 15 STRING**.
- `reports/reccmp/WS_LIST.json`: `function_count` 18, 18/18 implemented,
  Accuracy/Progress **100.00%**.
- live `reccmp-datacmp --target WS_LIST --all --verbose`:
  `WS_LIST.dll - Variables: 0. Issues: 0`.
- `notes/ws_list.md` already states 15 `STRING`, 0 variables, datacmp 0/0
  (updated by NOTES-D), including the literal address table and the switch
  table note. No further edit needed.

## 5. TOOLS_SHIPEDITOR B13-12

`PLAYER::GetGoodsCount`/`AddGoodsCount` (`d_state.cpp:64-109`, guards at
`:72,93`) retain `if (!(m_goodsNames[itemIndex])) return 0;`. Because the
expression decays to the row address, the guard is dead and never checks the
first name byte; reference asm `10001CF0.asm` (`0x10001d08..0x10001d12`
`lea/add/test/jz`) and `10001D60.asm` test the computed address. Both rows are
100%; source is untouched and the original reference shape is documented in
`notes/tools_shipeditor.md` as preserved behavior (bug-log #310 covers only the
wrong-array clamp in `AddGoodsCount`). A separate bug-log entry, if desired,
belongs to the bug-log owner.

## 6. land_sector B12-m01

`sd1_source/land_sector/d_strings.cpp:4-8` and `LAND_SECTOR_strings.h:5-9`
define `g_unusedConst64A/B/C` (`0x40`), `g_unusedConst1` (`1`) and
`g_unusedConst13` (`13`), catalogued as `GLOBAL` at
`0x1001008c/90/94/e0/f0`. Values match reference `.data` bytes
(`40 00 00 00` x3, `01 00 00 00`, `0d 00 00 00`), but no module source or
`ref/rea/ida/land_sector/asm/*.asm` body reads them (the only nearby reference
is `g_iniKeyDelim` at `0x1001006c`). Source is unchanged; documented in
`notes/land_sector.md` as preserved reference data-shape slots (rule-6
exception), with `datacmp` still 29 variables / 0 issues. Renaming to `unk_*`
would require source+annotation edits and is left as an open cleanup decision.

## 7. Stale folded names / full-report / source-snippet drift

- **B14-m01 CHARACTER_EDITOR:** current notes use `PLAYER`/`GAME_DATE`/`IDF`/
  `FindField`, 7 `GLOBAL`+178 `STRING`, live counts; old `CHARACTER_*`
  names absent. Bug-log line refs #188/#189 belong to BUGLOG-AUDIT.
- **B14-m02 QUEST_EDITOR:** notes use 15 `GLOBAL`+300 `STRING`, 6 TUs,
  current names/counters; old `five translation units`/`f4`/`f5` map entries
  absent. Bug-log #3/#182 line refs belong to BUGLOG-AUDIT.
- **B14-m03 DIALOG_EDITOR:** function map uses `?ProcessMessage@Entity@@UAEJPAE@Z`,
  `?Realize@Entity@@UAEJKJ@Z`, `?ProcessMessage@Entity@@UAEJKKK@Z`,
  `??_GEntity@@UAEPAXI@Z`; `0x100012f0` is `Execute` and `0x100014e0` is
  `Realize`; `.data` is `0xf18`; old `m_name1`/`m_name2` absent.
- **B14-m04 ADDRESS_MAKER:** notes use `IDF`/`Open`/`LoadIndex`/`LoadRecord`/
  `FindField`, `?Execute@Entity@@UAEJK@Z` at `0x10001040`,
  `?Realize@Entity@@UAEJKJ@Z` at `0x10001050`, `.text 0x4e1e`; `IDF_FILE`
  absent.
- **B14-m05 DIALOG_TERMINAL:** notes now record 12 `GLOBAL`+72 `STRING`,
  12 vars/0 issues, 6 TUs including `f_link.cpp`, `.text 0xa482`,
  `LOCALIZED_PATH`, and flag #35/#36 as pending bug-log correction; stale
  class/name/`0xef8` variants absent.
- **B06-F08/F09/F10 + B05-F04/F06:** `notes/marker.md`, `make_light.md`,
  `model.md`, `twn_fontoms.md`, `camera_follow.md` no longer contain
  `MARKER_BASE`/`MAKE_LIGHT_BASE`/`MODEL_BASE`/`TWN_FONTOMS_BASE`/`TWN_IDF`/
  `TWN_VECTOR`/`m_targetId`/`Set6`; they use `GAME_ENTITY`/`CVECTOR`/`IDF`/
  `m_linkId`, current counts and folded names. `notes/marker.md` also replaced
  the stale `f4` override mention on line 72 with `Execute`.
- **B13-22 ACTION_EDITOR:** current `reports/reccmp/ACTION_EDITOR.json` and
  `_full.json` carry `// sd1_source/ACTION_EDITOR/action_quest.cpp:123-147`
  with `g_questPathFormatHeader` (not `QUEST_EDITOR/quest_file.cpp` /
  `g_questPathFormatHeaderRead`). `tools/reccmp/add_source.py` now searches
  `module_source_files` before owner-index lookups. Recorded in
  `notes/action_editor.md`; canonical accuracy remains **99.858156%**,
  47/47 rows, one documented below-100 row (`QUEST_FILE::ReadHeader` 93.33%).

## 8. Lint and row stability

- `python tools\reccmp\annotations_lint.py --strict` — all catalogues clean,
  exit 0.
- No annotation or source file was changed by R015; `--nolib` reports for all
  touched targets remain at their prior rows/accuracy:
  `TOWN` 210/210 99.920157%; `MAP` 198/198 99.893185%;
  `WS_LIST` 18/18 100.00%; `TOOLS_SHIPEDITOR` 53/53 100.00%;
  `ACTION_EDITOR` 47/47 99.858156%; `land_sector` 41/41 98.535183%.
  `update_html.py` was not needed for R015 (no annotation change); the
  concurrent ACTION_EDITOR report sync regenerated its pair without row loss.
- `git diff --name-only -- reccmp/annotations sd1_source` by R015 is empty.

## 9. Open items / hand-offs

1. **Bug-log owner (BUGLOG-AUDIT):** #35 class `DT_PATH` -> `LOCALIZED_PATH`,
   erroneous #36 `ResolveAt` return classification, #300-#302 line refs,
   #188/#189, #3/#182; optional TOOLS_SHIPEDITOR dead empty-name entry
   (B13-12) beyond #310. Notes now route these explicitly; no bug-log edit was
   made in R015.
2. **land_sector B12-m01:** if the owner wants semantic `unk_*` names instead
   of the documented preserved shape, that is a source+annotation rename with
   a rebuild/datacmp check outside this no-source/no-build task.
3. **TOWN/MAP CRT-only `LIBRARY` markers:** absent from `*_full.json` by PDB/
   link closure; cannot be paired without changing the CRT closure. Documented
   as a limitation, not game debt.
4. No unresolved errors in R-015 scope; `docs/decompilation-review.md` status
   update is left to FINAL-SYNC.
