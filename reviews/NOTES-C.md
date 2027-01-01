# NOTES-C — синхронизация notes (B11–B14)

- **Дата:** 2027-01-01
- **Исполнитель:** NOTES-C (fixer)
- **Область:** только `notes/<T>.md` перечисленных модулей и этот файл.
- **Что не менялось:** `sd1_source/`, `reports/`, `reccmp/`, `docs/`, другие `notes/`, git-индекс; сборки/перезамеры не запускались.
- **Источник чисел:** существующие канонические `reports/reccmp/<T>.json` и `reports/reccmp/<T>_full.json`; счётчики маркеров — `reccmp/annotations/<T>.cpp`; `ref_inventory` проверен in-memory (`build()`/`check_catalogue()`), без записи `reports/inventory/`.

## Модули и текущие метрики

| Модуль | Accuracy / Progress | Implemented / fc | ниже 100% | datacmp | Маркеры каталога (FUNCTION / LIBRARY / GLOBAL / STRING / VTABLE) |
|---|---:|---:|---:|---:|---|
| `SHIP` | 96.223783% | 59 / 59 | 7 raw / 6 eff | 26/0 | 59 / 330 / 26 / 172 / 5 |
| `SAIL` | 99.992862% | 86 / 86 | 1 | 14/0 | 86 / 258 / 14 / 20 / 9 |
| `CANNON` | 98.908463% | 70 / 70 | 6 | 32/0 | 70 / 145 / 32 / 207 / 5 |
| `nsea` | 93.724272% | 69 / 69 | 11 | 5/0 | 69 / 110 / 5 / 1 / 4 |
| `shelf` | 93.348680% | 13 / 13 | 2 | 2/0 | 13 / 10 / 2 / 2 / 2 |
| `land_sector` | 98.535183% | 41 / 41 | 7 | 29/0 | 41 / 156 / 29 / 175 / 3 |
| `WaterTrail` | 98.898165% | 48 / 48 | 3 | 31/0 | 48 / 7 / 31 / 5 / 6 |
| `sky` | 99.336161% | 11 / 11 | 1 | 0/0 | 11 / 12 / 0 / 0 / 2 |
| `TOOLS_TACTIC` | 99.537183% | 41 / 41 | 2 | 37/0 | 41 / 166 / 37 / 315 / 3 |
| `TOOLS_SHIPEDITOR` | 100.000000% | 53 / 53 | 0 | 16/0 | 53 / 268 / 16 / 310 / 5 |
| `TOOLS_LAUNCHER` | 99.033876% | 13 / 13 | 2 | 1/0 | 13 / 12 / 1 / 28 / 2 |
| `ACTION_EDITOR` | 99.858156% | 47 / 47 | 1 | 7/0 | 47 / 111 / 7 / 286 / 3 |
| `DAMAGE` | 100.000000% | 25 / 25 | 0 | 14/0 | 25 / 9 / 14 / 1 / 3 |
| `CHARACTER_EDITOR` | 99.815725% | 44 / 44 | 1 | 7/0 | 44 / 20 / 7 / 178 / 5 |
| `QUEST_EDITOR` | 99.280565% | 49 / 49 | 5 | 15/0 | 49 / 117 / 15 / 300 / 3 |
| `DIALOG_EDITOR` | 100.000000% | 13 / 13 | 0 | 3/0 | 13 / 12 / 3 / 28 / 2 |
| `ADDRESS_MAKER` | 100.000000% | 24 / 24 | 0 | 2/0 | 24 / 15 / 2 / 32 / 3 |
| `DIALOG_TERMINAL` | 99.497930% | 50 / 50 | 4 | 12/0 | 50 / 20 / 12 / 72 / 4 |

Все строки ниже 100% по каждому из 18 модулей присутствуют в notes с разбором (проверено скриптом по адресам/именам и вручную по таблицам остатков).

## Что исправлено по файлам

- `notes/ship.md` — верхние числа приведены к 96.223783% (raw 96.180324%), 7 raw / 6 effective ниже 100%, datacmp 26/0, маркеры 59/330/26/172/5, inventory 416/58/330/28; обновлены folded/ICF-имена стабов по текущим `SYMBOL`-маркерам (`?CreateState@Entity`, `?ProcessMessage@Entity`, `?Init@Entity`, `?LoadState@Entity`, `GAME_ENTITY`-слоты); исправлены имена классов (`GAME_ENTITY`, `IDF`, `LOCALIZED_PATH`, `PLAYER_SHIP`), остаток `SHIP::ProcessMessage` 71.12%, устаревшие `datacmp`/`.text`-утверждения в текущих разделах; старые pass-разделы помечены как исторические; добавлены ссылки на bug-log #440/#441 и #45/#348–#353.
- `notes/sail.md` — 99.992862%, datacmp 14/0, маркеры 86/258/14/20/9; исправлены `34 GLOBAL`/`34 variables`, устаревшее «8 TUs → 4», текущий статус `LoadResource` 100%, `Set6`→`SetAllValues`, `SAIL_BASE`→`GAME_ENTITY`; исторические pass-блоки помечены; явно отмечены 5 LF-only BSS-файлов (SAIL-02) вместо ложного «C/C++ CRLF»; добавлены bug-log #247–#251/#442.
- `notes/cannon.md` — 98.908463%, datacmp 32/0, маркеры 70/145/32/207/5, inventory 349/70/201/78; добавлены blind 81/6019 и пояснение `gap-unexplained: 3` (0 non-padding, CRT/library); исправлены `.rdata/.data/.reloc`, проценты остатков (`Fire` 72.83, `CalculateAllSkills` 91.58, `LoadCannon` 95.60); классы `CANNON_IDF/CANNON_WORLD/CANNON_SHIP/CANNON_BASE` заменены на `IDF/WORLD_DATA/PLAYER/GAME_ENTITY`; уточнены `BearingRaw`/`ammoIndex` (CANNON-06); исторический second pass помечен; bug-log #161–#170/#313/#443.
- `notes/nsea.md` — 93.724272%, 5 GLOBAL + 1 STRING (вместо «6 GLOBAL»), исправлены промежуточные результаты 74.94/31.31/25.66, `NSEA_BASE`→`GAME_ENTITY`, `Set6`→`SetAllValues`; bug-log #128/#129/#444.
- `notes/shelf.md` — 93.348680%, 43.2203%/70.3125%, исправлены устаревшие 92.56/92.50/40.93/«current baseline», `.text` 0x5302→0x52c2, `-0xb0`→`-0xf0`, `f4`→`Realize`; status без «needs-decision», bug-log #445.
- `notes/land_sector.md` — 98.535183%, datacmp 29/0, маркеры 41/156/29/175/3, `.rdata` accepted 0x1524 и `.data` 0x2838; исправлены проценты (`LoadLocation` 95.44, `LoadGoodsWeight` 96.26, `Check_dlg` 88.89, `Execute` 92.38, `setzombie` 91.00, `ProcessMessage(LPBYTE)` 89.97, 3-arg 86.00); устаревший `f5`-пункт пояснён как старый ярлык текущего `ProcessMessage(dword,dword,dword)`; `LAND_SECTOR_IDF`→`IDF`, `LAND_SECTOR_PATH`→`LOCALIZED_PATH`, `14`→`29`; bug-log #50/#354–#357/#446–#450.
- `notes/watertrail.md` — 98.898165%, datacmp 31/0, маркеры 48/7/31/5/6, `.text` parity 0x8de2→0x8dd2, `WATER_TRAIL_BASE`→`GAME_ENTITY`, `Set6`→`SetAllValues`, обновлены ICF-имена (`??_EGAME_ENTITY`, `?ProcessMessage@Entity@@UAEJPAE@Z`); bug-log #6/#58/#120/#130/#131/#451/#452.
- `notes/sky.md` — 99.336161%, исправлены folded-имена (`?ProcessMessage@Entity@@UAEJKKK/JPAE`, `?Init@Entity@@UAEHPAX`), таблица vtable; bug-log #328/#329.
- `notes/tools_tactic.md` — 99.537183%, 37 variables/315 STRING, устаревшие 0.9960/0.9971 для `BuildSaveBlock`/`LoadTactic` помечены superseded (сейчас 1.0), `Entity` slot 0 — виртуальный деструктор и текущие folded-имена; `f4`→`Realize`, актуализирован состав TU; bug-log #223/#224/#453–#456.
- `notes/tools_shipeditor.md` — datacmp 16/0, маркеры 53/268/16/310/5, `.data` accepted 0x391b8; function map приведён к текущим `IDF`/`GAME_DATE`/`PLAYER`/`WORLD_DATA` и методам `Execute`/`ProcessMessage`/`Realize`; исправлены `??_GIDF`, `??_GGAME_DATE`, `??_EPLAYER`, `$CRT_CPP_Initializer` примечание; bug-log #310–#313/#457–#461.
- `notes/tools_launcher.md` — 99.033876%, `BuildMenu` 95.675676%, `Load` 91.764706%; исправлены имена строк `Execute`/`ProcessMessage`/`Realize`, `.data` 0xea0, `Init` 100; bug-log #330.
- `notes/action_editor.md` — 99.858156%, классы `QUEST_FILE`/`QUEST_RECORD`/`IDF`, function map `Execute`/`ProcessMessage`/`Realize`, historical pass-блок помечен; bug-log #3/#179–#185/#462–#465.
- `notes/damage.md` — datacmp 14/0 (12 строк + `_TI1H` + `g_log`), маркеры 14 GLOBAL + 1 STRING, `hole.tf` — `STRING`, `DAMAGE_BASE`→`GAME_ENTITY`, `DAMAGE_VIEW`→`ENGINE_CAMERA_RECORD`, `Set6`→`SetAllValues`, `f4`→`Realize`/`Execute`, symbols/таблица RestoreStain 100%; bug-log #139/#140/#466.
- `notes/character_editor.md` — datacmp 7/0, маркеры 44/20/7/178/5, `CHARACTER_IDF/TIME/DATA`→`IDF/GAME_DATE/PLAYER`, function map и symbols (`Realize`/`Execute`/`ProcessMessage`/`FindField`), `g_strDelete` как `STRING`, `AREA_INFO m_islandInfo`; bug-log #186–#191/#469.
- `notes/quest_editor.md` — 99.280565%, datacmp 15/0, маркеры 15 GLOBAL + 300 STRING, `.data` 0x1ef8, 6 TUs включая `data2.cpp`, function map `Execute`/`Realize`/`ProcessMessage`/`FindField`, folded-имена, актуальное состояние `g_questTypes`/`"NO CONDITION"` STRING, self-copy без комментария; bug-log #3/#182/#305–#309/#470/#473.
- `notes/dialog_editor.md` — `.data` 0xf18, folded-имена Entity, map `Execute`/`Realize`/`ProcessMessage`, поля `m_captainName`/`m_overlordName`, поведение `Execute`/`Realize`; bug-log #240.
- `notes/address_maker.md` — `.text` accepted/analysis 0x4e1e (+2 к ref), `IDF_FILE`→`IDF` и методы `Open`/`LoadIndex`/`LoadRecord`/`FindField`, folded-имена Entity; bug-log #145/#467/#471. CRLF файла сохранён.
- `notes/dialog_terminal.md` — 99.497930%, datacmp 12/0, маркеры 12 GLOBAL + 72 STRING, 6 TUs включая `f_link.cpp`, `DT_PATH`→`LOCALIZED_PATH`, `DT_IDF`→`IDF`, folded-имена Entity, актуальный `.text` 0xa482, EOL-оговорка про `f_link.cpp` (LF-only), bug-log #35/#36/#255/#300–#304/#468/#472/#474/#475; отмечена ошибочная классификация #36 и старое имя класса в #35 как долг bug-log.

## Осталось / спорно (в пределах notes)

- Старые pass-логи в `ship.md`, `sail.md`, `cannon.md`, `action_editor.md`, `tools_tactic.md` сохранены как доказательный материал, но явно помечены как исторические (не текущее состояние). Внутри них остались датированные измерения того времени.
- В `reports/reccmp/<T>.json` отображаемые имена части ICF/Entity-стабов отличаются от `SYMBOL`-маркеров каталога (аналогично находке NOTES-D); notes перечисляют текущие имена каталога/PDB, а не воспроизводят все display-имена отчёта построчно.
- Пересборка и live-замеры не выполнялись по условиям задачи; все числа взяты из существующих canonical JSON, маркеров и in-memory inventory.

## Замечания вне области notes (кому адресовано)

- **BUGLOG-AUDIT / владелец `docs/original-engine-bugs.md`:**
  - устаревшие `файл:строка`/классы/классификация: #35 (`DT_PATH`→`LOCALIZED_PATH`), #36 (ложная классификация `ResolveAt` как non-void UB; снять/переформулировать), #45 (строки `SHIP/a_core.cpp`/`ship_entity.h`), #169 (`CANNON.h:193`→`204`), #50/#355 (`land_sector` строки), #3/#182 (`QUEST_EDITOR` строки), #188/#189 (`CHARACTER_EDITOR` строки), #247–#251 (`SAIL` строки), #300–#302 (`DIALOG_TERMINAL` строки).
  - проверить полноту и ссылки уже добавленных записей #440–#475 (B11–B14); notes на них ссылаются.
- **STYLE / SOURCE (style-rules-audit и исходники):**
  - `CANNON-06`: `d_actions.cpp:441` `ammoIndex`, имена параметров `BearingRaw` (`d_actions.cpp:60`), `#pragma optimize` (`c_cannon.cpp:148,263`) — не зарегистрированы в §8.46;
  - `SAIL-04`: `6` вместо `PLAYER_SLOT_CAPACITY` в `a_sail.cpp:27`;
  - `SHIP-03`: `OnWave` stride `3 * triangleIndex` в `e_giants_nav.cpp:635-639`;
  - `ACTION_EDITOR` B13-21: `m_buffer + 6` в `ACTION_EDITOR.cpp:712`;
  - `ADDRESS_MAKER` B14-m07: magic `9` и pointer-to-long в `a_address_maker.cpp:10-11,74`;
  - `land_sector` B12-m01: `g_unusedConst*` в `d_strings.cpp`/`LAND_SECTOR_strings.h`/каталоге;
  - `TOOLS_SHIPEDITOR` B13-12: мёртвая empty-name проверка в `d_state.cpp`;
  - `DIALOG_EDITOR`/`ADDRESS_MAKER` B14-N02: отсутствуют per-module записи style-audit §8.
- **EOL / SOURCE:** `SAIL` пять LF-only BSS-файлов (SAIL-02) и `DIALOG_TERMINAL/f_link.cpp` (B14-m06) — файлы не менялись; notes больше не утверждают, что они CRLF.
- **RECCMP / TOOLS:** B13-22 — неверный source-snippet в `reports/reccmp/ACTION_EDITOR.json` из-за приоритета `find_source_by_name` в `tools/reccmp/add_source.py`; исправить и перегенерировать отчёт.
- **CATALOGUE:** CANNON-05 — 81 blind CRT/library-процедур (`>=0x10008910`) не помечены/не перечислены в шапке каталога (на `--nolib` не влияет); при необходимости — отдельная задача каталога.
