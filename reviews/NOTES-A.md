# NOTES-A — синхронизация notes (B01, B03–B06)

- **Дата:** 2027-01-01
- **Область:** только `notes/<T>.md` для `ENGINE`, `MENU`, `Binokular`, `ITEM`, `SPYGLASS`, `ISLAND`, `coordinator`, `TOWN`, `twn_fontoms`, `CAMERA_FOLLOW`, `MAP`, `Marker`, `Make_Light`, `MODEL`; создан `reviews/NOTES-A.md`.
- **Не изменялись:** `sd1_source/`, `reports/`, `reccmp/`, `docs/`, другие `notes/`, git-индекс; сборки не запускались.

## Сверенные числа (канонические `reports/reccmp/<T>.json`, effective)

| Модуль | Accuracy / Progress | Implemented / function_count | Ниже 100% (raw/eff) | Маркеры каталога |
|---|---|---|---|---|
| ENGINE | 99.023867% | 545 / 545 | 34 / 30 | 545 FUNCTION, 395 LIBRARY, 179 GLOBAL, 327 STRING, 15 VTABLE |
| MENU | 99.891771% | 241 / 241 | 3 / 3 | 241 FUNCTION, 178 LIBRARY, 133 GLOBAL, 688 STRING, 14 VTABLE |
| Binokular | 100.00% | 9 / 9 | 0 | 9 FUNCTION, 4 LIBRARY, 0 GLOBAL, 1 STRING, 2 VTABLE |
| ITEM | 100.00% | 16 / 16 | 0 | 16 FUNCTION, 6 LIBRARY, 0 GLOBAL, 15 STRING, 3 VTABLE |
| SPYGLASS | 100.00% | 18 / 18 | 0 | 18 FUNCTION, 6 LIBRARY, 0 GLOBAL, 6 STRING, 3 VTABLE |
| ISLAND | 100.00% | 40 / 40 | 0 | 40 FUNCTION, 13 LIBRARY, 5 GLOBAL, 46 STRING, 6 VTABLE |
| coordinator | 100.00% | 24 / 24 | 0 | 24 FUNCTION, 11 LIBRARY, 10 GLOBAL, 4 STRING, 2 VTABLE |
| TOWN | 99.920157% | 210 / 210 | 3 / 3 | 209 FUNCTION, 178 LIBRARY, 112 GLOBAL, 749 STRING, 10 VTABLE |
| twn_fontoms | 100.00% | 36 / 36 | 0 | 36 FUNCTION, 17 LIBRARY, 12 GLOBAL, 51 STRING, 4 VTABLE |
| CAMERA_FOLLOW | 98.940187% | 21 / 21 | 2 / 2 | 21 FUNCTION, 13 LIBRARY, 9 GLOBAL, 20 STRING, 3 VTABLE |
| MAP | 99.893185% | 198 / 198 | 4 / 4 | 198 FUNCTION, 217 LIBRARY, 197 GLOBAL, 553 STRING, 9 VTABLE |
| Marker | 100.00% | 21 / 21 | 0 | 21 FUNCTION, 6 LIBRARY, 1 GLOBAL, 1 STRING, 3 VTABLE |
| Make_Light | 100.00% | 15 / 15 | 0 | 15 FUNCTION, 6 LIBRARY, 1 GLOBAL, 5 STRING, 3 VTABLE |
| MODEL | 100.00% | 15 / 15 | 0 | 15 FUNCTION, 4 LIBRARY, 0 GLOBAL, 0 STRING, 3 VTABLE |

Примечание: `TOWN` имеет 210 строк типа 1 (`function_count` 210): 209 `FUNCTION`-маркеров и автоматическую строку `0x100129ea __DllMainCRTStartup@12`; `MAP` после `LIBRARY`-маркера `0x100128dc` имеет `function_count` 198 (198 FUNCTION-маркеров).

## Что исправлено по модулям

- **`notes/engine.md`**
  - Top status и `Measured state`: 99.023867% / 545/545, 15/15 vtables, `datacmp` 176 variables / 0 issues, 34 raw / 30 effective ниже 100%, `.text` parity `0x2fa4a`; убраны старые 83.36% / 541/541 / 13 vtables / 504 variables.
  - `Reference inventory and catalogue`: 545 FUNCTION, 179 GLOBAL, 327 STRING, 15 VTABLE (добавлены `IDF`, `SERVER_MOVIE_API`, `SERVER_MOVIE_API_BASE`); 395 LIBRARY упомянуты.
  - Folded-маркеры: список приведён к текущим `SYMBOL`-маркерам каталога (`?GetResourceNames@IEngineApi...`, `?GetEntityCount@IEngineApi...`, `?Send_Command@IEngineApi...`, `?GetMusicProgress@ISoundApi...`, `?DrawSpriteQuads@ICoreApi...` и др. вместо устаревших `GetLayerId`/`BeginFrame`/`SetSoundParams`/`GetAnimTime` и старых имён 0x411a20/40/0x411c10).
  - `SERVER::Init`: текущая строка 91.84% (описан остаток), историческая запись 86.54% помечена как значение того прохода.
  - `LAYER::ProcessMessages`: текущая строка 97.75%, историческое 97.06% помечено как снимок сборки 2026-12-26.
  - `BspBuildNode::Build`: добавлено примечание F9 о трёх вызовах `operator delete` против двух в ref (несмёрженный tail, семантика идентична).
  - `ENGINE_3D_RENDERER::SetupCamera`: добавлен разбор текущего остатка 0.9663299663 (96.63%): порядок x87-операндов `fld`/`fmul` и порядок stack reload/store фрустум-векторов.
  - `EngineGeometry` → `GEOMETRY`, `EngineRenderDevice` → `ENGINE` по текущим PDB/каталогу; `AddColor` quirk связан с bug-log #409; ссылка `entry 43` → `#43`, `entry 18` → `#18`.
- **`notes/menu.md`**
  - Top status/numbers: 99.891771%, 238/241 exact, 3 остатка (`OptionsWindow::Create` 99.104143%, `LOCALIZED_PATH::ResolveApp` 83.146067%, `DrawDraggedImage` 91.666667%), `datacmp` 132 variables / 0 issues, 14/14 vtables; catalogue 241 FUNCTION, 178 LIBRARY, 14 VTABLE, 133 GLOBAL, 688 STRING; 31 TU (не 29/30).
  - Классы/символы приведены к текущим: `MenuPath` → `LOCALIZED_PATH`, `Menu2D` → `UI_2D`, `MenuFont` → `FONT`, `MenuUiManager` → `UI_MANAGER`, `MenuWorld` → `WORLD_DATA`, `MenuIdf` → `IDF`, `MenuTextPanel` → `CEdit`, `MenuEditBox` → `CScrollBar`, `MenuControl` → `CControl`, `MenuButton` → `CButton`, `MenuWindowBase` → `UI_WINDOW_BASE`; vtable-имена (`IDF`, `CControl`, `CButton`, `CEdit`, `CScrollBar` и т.д.) соответствуют отчёту.
  - `ResolveApp` уже был обновлён до `void LOCALIZED_PATH::ResolveApp`; проверено, что #39 в `docs/original-engine-bugs.md` отсутствует; ссылка notes на снятие #39 корректна.
  - Раздел open residues переписан под текущие 3 строки; в историческом блоке `datacmp` исправлено 818 → 132.
- **`notes/binokular.md`**
  - Таблица и report-display строка приведены к текущим PDB/каталогу: `?ProcessMessage@Entity@@UAEJKKK@Z`, `?f2@Entity@@UAEKK@Z`, `?CreateState@Entity@@UAEKKK@Z`, `?Init@Entity@@UAEHPAX@Z`, `?Realize@BINOKULAR@@UAEJKJ@Z`; `f4` в тексте → `Realize`.
- **`notes/item.md`**
  - `ITEM_BASE` → `GAME_ENTITY`, `Set6` → `SetAllValues`, `Realize` (0x10001230) → `Execute` / `?Execute@ITEM@@UAEJK@Z`; таблица символов и report-строк приведена к каталогу; поля `m_158/m_160/m_164` → `m_itemIndex/m_elapsedTime/m_fallHandle`; отмечены 15 `STRING`-маркеров.
- **`notes/spyglass.md`**
  - `SPYGLASS_BASE` → `GAME_ENTITY`, `Set6` → `SetAllValues`, `f4` → `Realize`, `f5` → `ProcessMessage(dword,dword,dword)` в таблице/тексте; поля `m_min/m_max/m_skip/m_view/m_camera` → `m_minZoom/m_maxZoom/m_skipFrame/m_viewId/m_cameraId`; отмечены 6 `STRING`-маркеров. CRLF сохранён.
- **`notes/island.md`**
  - Счётчики: `datacmp` 49 → 5 variables / 0 issues; каталог 5 GLOBAL + 46 STRING вместо 49 GLOBAL + 2 STRING; vtable-имена `GAME_ENTITY`, `Entity`, `ISLAND`, `IDF`, `GAME_DATE`, `PLAYER`.
  - Таблица функций и раскладка объектов приведены к текущим PDB-символам/классам (`GAME_ENTITY`, `LOCALIZED_PATH`, `IDF`, `GAME_DATE`, `PLAYER`, `ISLAND::Execute`, `ISLAND::ProcessMessage` overloads); раздел данных переписан под 5 GLOBAL и 46 STRING.
- **`notes/coordinator.md`**
  - Mangled folded-имена приведены к текущим: `?Init@Entity@@UAEHPAX@Z`, `?Realize@Entity@@UAEJKJ@Z`, `?ProcessMessage@Entity@@UAEJPAE@Z`, `?ProcessMessage@Entity@@UAEJKKK@Z`, `?Init@COORDINATOR@@UAEHPAX@Z`, `?Execute@COORDINATOR@@UAEJK@Z`, `?ProcessMessage@COORDINATOR@@UAEJPAE/JKKK@Z`; строка `0x10001200` описана как `f2` (`?f2@COORDINATOR@@UAEKK@Z`), `0x10001210` — `Execute`.
- **`notes/town.md`**
  - Top-блоки/остатки уже содержали актуальные 99.920157%, 207/210, 3 остатка, 111 datacmp, 20 module objects; inventory/каталог уточнён: 209 FUNCTION, 178 LIBRARY, 10 VTABLE, 112 GLOBAL, 749 STRING; `DllEntryPoint` 0x100129ea — автоматическая 210-я строка; 35 CRT `LIBRARY`-маркеров без строк в `TOWN_full.json` (353 function rows = 210 + 143) задокументированы.
  - Классы/символы приведены к текущим: `TWN_PATH` → `LOCALIZED_PATH`, `TWN_IDF` → `IDF`, `TWN_DATA` → `WORLD_DATA`, `TWN_FONT` → `FONT`, `TWN_2D` → `UI_2D`, `TWN_UI_MANAGER` → `UI_MANAGER`, `TWN_WINDOW` → `UI_DIALOG_WINDOW`, `TWN_CONTROL` → `CControl`, `TWN_BUTTON` → `CButton`, `TWN_TEXTPANEL` → `CEdit`, `TWN_EDITBOX` → `CScrollBar`, `TWN_GAME_SHIP` → `PLAYER`; обновлены соответствующие декорированные символы; `item 31` → `#31`.
  - Ссылки `trade.cpp:379,380,381-383,566,574,803` в notes уже соответствуют текущим строкам (F02 в части notes закрыто).
- **`notes/twn_fontoms.md`**
  - `TWN_FONTOMS_BASE` → `GAME_ENTITY`, `TWN_IDF` → `IDF`, `TWN_VECTOR` → `CVECTOR`; vtable-имена и вся таблица символов приведены к текущим PDB-именам (`?Execute@GAME_ENTITY@@UAEJK@Z`, `?Realize@Entity@@UAEJKJ@Z`, `?ProcessMessage@Entity@@UAEJKKK@Z`, `??_EGAME_ENTITY...`, `??_GIDF...`, `?ProcessMessage@TWN_FONTOMS@@UAEJKKK@Z`, `?f2@TWN_FONTOMS@@UAEKK@Z`, и т.д.).
- **`notes/camera_follow.md`**
  - `datacmp` 4 → 9 variables (перечислены пять `g_func*Name` + `g_log`, `g_eventData`, `_TI1H`, `_TI2PAD`), каталог 9 GLOBAL / 20 STRING / 13 LIBRARY / 21 FUNCTION / 3 VTABLE; `CAMERA_FOLLOW_BASE` → `GAME_ENTITY`; `Camera::Move` 95.94% → 96.07%; `Execute` ins 1593 → 1588; frame scale уточнён (ref `0x640`, ours `0x644`); `gap-unexplained` в таблице приведён к 2 (0 non-padding); отмечен `#pragma inline_depth(0)` в `c_move.cpp` как ожидающий source/style-audit (§8.31).
- **`notes/map.md`**
  - Текущая сводка/остатки уже были синхронизированы на 99.893185% / 198/198 / 194 exact / 4 остатка / 197 variables / 9 vtables / 198 FUNCTION, 217 LIBRARY, 197 GLOBAL, 553 STRING; устранены оставшиеся противоречия: `667 variables` → 197, `datacmp 193` → 197, `MAP current report 199/199` → 198/198 (99.893185%, 197 datacmp), style-audit snapshot помечен как исторический (199/199, 4632/4632 на момент снапшота).
  - Классы/символы приведены к текущим: `MAP_PATH` → `LOCALIZED_PATH`, `MAP_FONT` → `FONT`, `MAP_2D` → `UI_2D`, `MAP_UI_MANAGER` → `UI_MANAGER`, `MAP_WINDOW_BASE` → `UI_PANEL`, `MAP_PLAYER` → `PLAYER`, `MAP_FONT_GLYPH` → `FONT_GLYPH`; `entry 19/21` → `#19/#21`.
  - Добавлены сведения о `MAP_full.json` (361 function rows = 198 module + 163 library) и 54 CRT-only `LIBRARY`-маркерах, отсутствующих в full; запись о write-only locals в notes уже ссылается на `docs/style-rules-audit.md` §8.4.
- **`notes/marker.md`**
  - Folded-имена и report-строки: `0x10001060 ?ProcessMessage@Entity@@UAEJKKK@Z`, `0x10001070 ?f2@Entity@@UAEKK@Z` (row `Entity::LoadState`), `0x10001080 ?Realize@Entity@@UAEJKJ@Z` (row `Entity::CreateState`), `0x10001260 MARKER::Realize` / `?Realize@MARKER@@UAEJKJ@Z`, `0x10001350 MARKER::Execute` / `?Execute@MARKER@@UAEJK@Z`; устаревшее предупреждение про единственный survivor `?Realize@Entity` заменено на фактическую пару f2/Realize (21/21 = 100%). CRLF сохранён.
- **`notes/make_light.md`**
  - `MAKE_LIGHT_BASE` → `GAME_ENTITY`, `Set6` → `SetAllValues`, `f4` → `Realize`; таблица и report-строки приведены к текущим символам (`?ProcessMessage@Entity@@UAEJKKK/JPAE@Z`, `?Realize@Entity@@UAEJKJ@Z`, `?SetAllValues@GAME_ENTITY...`, `?Execute@GAME_ENTITY...`, `?Init@MAKE_LIGHT@@UAEHPAX@Z`, `?ProcessMessage@MAKE_LIGHT@@UAEJPAE@Z`); поля `m_160/m_164` → `m_active/m_entryIndex`; отмечены 5 `STRING`-маркеров.
- **`notes/model.md`**
  - `MODEL_BASE` → `GAME_ENTITY`, `Set6` → `SetAllValues`, `m_targetId` → `m_linkId`, `m_state = state` → `m_api = state` (CreateState); таблица и report-строки приведены к текущим символам (`?Realize@Entity@@UAEJKJ@Z`, `?Execute@Entity@@UAEJK@Z`, `?ProcessMessage@Entity@@UAEJKKK@Z`, `?ProcessMessage@GAME_ENTITY@@UAEJPAE@Z`, `??_EGAME_ENTITY...` и т.д.); раздел ICF naming обновлён под текущие PDB/public-имена.

## Что осталось / передано другим областям

- **`AGENTS.md` rule 4 allowlist**: всё ещё называет `MenuFont::BlendSurfaces` (и других старых siblings), тогда как текущий класс — `FONT` (`FONT::BlendSurfaces`). Notes/MENU обновлены; `AGENTS.md` не моя область — владельцу/документации (B03-F4).
- **`docs/original-engine-bugs.md`**: проверил, что #39 отсутствует, #409 (AddColor) и #410/#411 (SPYGLASS/MENU TGA) присутствуют; notes ссылаются на #409/#43/#18/#19/#21/#31/#9. Устаревшие `файл:строка`/имена внутри старых записей (B04-m4, #7/#9/#17/#46/#87/#101/#290–#293 и др.) — BUGLOG-AUDIT, не менял.
- **Исходники/style-audit**: B01-F6 (`EngineWndProc` type-pun), B01-F7 (`BspNodeAtByteOffset` pointer-to-integer), B03-F4 (`AGENTS` allowlist), B05-F05 (`twn_fontoms` дублирующий `#include` и literal extent), B05-F07 (`CAMERA_FOLLOW` `#pragma inline_depth(0)` — зафиксирован в notes, но подтверждение/§8.31 за source/style-audit), B05-F02 (`docs/style-rules-audit.md` §8.9 line refs `trade.cpp` — notes уже верны), B06-F04 (MAP write-only locals уже запись в §8.4, notes ссылается), B06-F06 (формат 4 `$CRT_CPP_Initializer` FUNCTION-маркеров — каталог), B01-F3/F4 (view/API mirrors ENGINE — source/style-audit) — не менял; адресовано STYLE/BUGLOG-AUDIT/каталожным воркерам.
- **Спорное/непроверенное**: `TOWN` строка `0x1000e9d0` в отчёте отображается как `LOCALIZED_PATH::~LOCALIZED_PATH`, тогда как `SYMBOL`-маркер каталога — `??1UI_MANAGER@@QAE@XZ` (folded-группа; notes описывает marker/PDB, не report-display); это не влияет на 210/210 и 10/10 vtables, но при следующей правке каталога стоит сверить folded-display. `ref_inventory` для TOWN: notes сохраняет вывод 392/182/180/30, тогда как текущий `reports/inventory/TOWN.json` содержит 388/182/180/26 (git-ignored, генерируется заново) — зафиксировал оба числа в notes. `notes/camera_follow.md` pragma `inline_depth(0)` подтверждена только по исходнику/ревью, не сборкой.
