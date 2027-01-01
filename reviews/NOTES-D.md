# NOTES-D — синхронизация notes (B16/B17/B18)

- Дата: 2027-01-01
- Задача: закрытие R-009/R-014 в части notes для 18 модулей B16–B18; сверка с текущими `reports/reccmp/<T>.json`, `reccmp/annotations/<T>.cpp`, `notes/<T>.md`, `reviews/B16-WS.md`, `reviews/B17-WS2.md`, `reviews/B18-weather.md`.
- Ограничения соблюдены: изменены только `notes/<T>.md` перечисленных модулей и создан этот файл; `sd1_source/`, `reports/`, `reccmp/`, `docs/`, другие notes, git-индекс не менялись; сборки не запускались. `datacmp`/`marker_audit`/`ref_inventory --check-catalogue` запускались только в режиме чтения.

## Модули

1. B16 (5): `XWINDOWS`, `WSPOPUP`, `WS_BACKGROUND`, `WS_BUTTON`, `WS_EDITSTRING`.
2. B17 (8): `WS_HMENU`, `WS_LIST`, `WS_PROGRESS`, `WS_SLIDER`, `WS_SPIN`, `WS_VCHECK`, `WS_VMENU`, `WS_VRADIO`.
3. B18 (5): `CANCLOUDS`, `SUN`, `Rain`, `Tornado`, `Lightning`.

К текущим каноническим отчётам сходятся все 18 модулей: `Implemented == function_count` (336/336 суммарно), ниже 100% только `XWINDOWS` 2 строки (98.420846%), `WS_BACKGROUND` 1 (97.514620%), `WS_EDITSTRING` 1 (99.907407%), `WS_SLIDER` 3 raw/2 eff (99.310484% eff), `CANCLOUDS` 1 (98.790036%), `SUN` 3 (94.621823%); остальные 12 — 100.00%. `datacmp` live: 0 issues везде; `vtables` 100% везде; `verexp` пуст.

## Что исправлено (файлы)

- `notes/xwindows.md`: `datacmp` 3→2 variables; inventory 167/34/127/6→165/34/127/4 unknown (уточнены 4 unknown-тела и не-функциональные таблицы `0x1000189c`/`0x10002d48`); `.text` accepted/analysis `0x77a2`→`0x77b2`; устаревшие folded/методы (`f4`/`f5`, `?Delete`, старые `Entity::*`) заменены текущими report-именами; точные Accuracy/Progress 98.420846%.
- `notes/wspopup.md`: `datacmp` 44→15 variables (15 GLOBAL, 30 STRING); marker audit 56→57 (57/212); `check-catalogue marked` 56→57; таблица и проза: `WSPOPUP_PANEL/IDF/PATH`→`PANEL`/`IDF`/`LOCALIZED_PATH`, `WSPOPUP::f4/Realize`→`WSPOPUP::Realize/Execute`, актуальные folded-символы Entity/IDF.
- `notes/ws_background.md`: статус/Numbers уже 18/18, 97.514620% (LIBRARY startup `0x10002400`); доведены имена строк (`Entity::ProcessMessage(unsigned long)`, `Entity::Realize`, `Entity::ProcessMessage(dword,dword,dword)`, `Entity::scalar deleting destructor`, `WS_BACKGROUND::Realize`, `?Init@...HPAX`, `?ProcessMessage@...JPAE/JKKK`); историческая запись 19/19/96.63% помечена как историческая.
- `notes/ws_button.md`: строка `0x10001140` исправлена с «unlisted LIBRARY-style» на `Entity::Init` (`?Init@Entity@@UAEHPAX@Z`) FUNCTION 1.0; символ `??_GWS_BUTTON`→`??_EWS_BUTTON@@UAEPAXI@Z`; таблица/проза переведены на `Execute` (slot 3), `Realize` (slot 4), `ProcessMessage(dword,dword,dword)` (slot 5), `ProcessMessage(unsigned char *)`, актуальные folded Entity-имена; исторический `16/16` помечен как исторический.
- `notes/ws_editstring.md`: 17→16 module functions + 2 RECT_F (18/18); inventory 146/8/127/11→144/8/127/9 unknown; уточнено, что switch-таблицы — non-function data, а 9 unknown — реальные тела; таблица приведена к отчёту/аннотациям (`?LoadState@Entity` на `0x100010e0`, `?ProcessMessage@Entity@@UAEJKKK`, `?Init@Entity/WS_EDITSTRING@@UAEHPAX`, `?Execute@...UAEJK`, `?ProcessMessage@...JPAE/JKKK`); точные 99.907407%.
- `notes/ws_hmenu.md`: таблица/проза приведены к `Entity::Init/Realize/ProcessMessage(...)`, `WS_HMENU::Init/Execute/Realize/ProcessMessage(...)`, актуальные `HPAX`/`JK`-сигнатуры; снят устаревший `f5` в закрытии Realize.
- `notes/ws_list.md`: `datacmp` 15 GLOBAL/15 vars→0 variables (15 STRING, 0 GLOBAL; datacmp 0/0); inventory 146/8/128/10→145/8/128/9; в список unknown добавлен `0x10001dd0`; таблица/проза переведены на `Realize`, `ProcessMessage(unsigned char *)`, `ProcessMessage(dword,dword,dword)`, актуальные folded Entity-символы; раздел Data переписан под 15 STRING-маркеров; исторические 15-variable упоминания исправлены.
- `notes/ws_progress.md`: таблица/проза переведены на `Entity::Realize/Init/ProcessMessage(...)`, `WS_PROGRESS::Execute` (`?Execute@...UAEJK`), `WS_PROGRESS::Realize`, `ProcessMessage(unsigned char *)`/`(dword,dword,dword)`, актуальные сигнатуры `HPAX`/`JPAE`.
- `notes/ws_slider.md`: точные 99.310484%; таблица/проза приведены к `Entity::Init/Realize/ProcessMessage(...)`, `WS_SLIDER::Execute` (`UAEJK`), `ProcessMessage(unsigned char *)`/`(dword,dword,dword)`, актуальные folded-имена; исправлено ошибочное `top + 12` в `SetText` на `fontHeight + m_rect.top` (флаг 2 `m_height*0.0054+8`, флаг 4 `2*fontHeight+4`) с asm-ссылкой `10001900.asm`.
- `notes/ws_spin.md`: таблица/проза и «Folded symbol names» приведены к текущим `Entity::Realize/Init/ProcessMessage(...)`, `WS_SPIN::Execute/Realize/ProcessMessage(...)`; `m_unusedChild` помечен bug #487.
- `notes/ws_vcheck.md`: противоречие `.text 0x4622`→`0x5582`; таблица/проза и folded-раздел приведены к `Entity::ProcessMessage(unsigned char *)/Realize/Init/ProcessMessage(dword,dword,dword)`, `Entity::scalar deleting destructor`, `WS_VCHECK::Realize/ProcessMessage(...)`, `?Init@...HPAX`.
- `notes/ws_vmenu.md`: inventory 140/6/126/8→139/6/126/7 unknown (перечислены 7); «6 CRT globals»→6 variables (`g_widget` + 5 CRT); таблица/проза переведены на `Entity::ProcessMessage(...)/Realize/Init`, `WS_VMENU::Realize/Init/ProcessMessage(...)`.
- `notes/ws_vradio.md`: `datacmp` 1→6 variables (`g_widget` + 5 CRT); таблица/проза переведены на `Entity::ProcessMessage(...)/Realize/Init`, `WS_VRADIO::Realize/Init/ProcessMessage(...)`; раздел CRT rows отражает, что `__CRT_INIT@12` теперь помечен LIBRARY и исключён `--nolib` (полный отчёт 0.7333).
- `notes/canclouds.md`: точные 98.790036%; таблица/проза приведены к `Entity::ProcessMessage(...)/Realize/Init`, `CANCLOUDS::Realize/ProcessMessage(...)/Execute`; утверждение о замене литеральных границ исправлено — отмечено, что литерал `19` в `CANCLOUDS.cpp:61,173` остаётся (B18-m03 адресовано исходникам).
- `notes/sun.md`: точные 94.621823%; таблица строки `Realize` 51.30→69.23; имена приведены к `Entity::ProcessMessage(...)/Realize/Init`, `SUN::Init/Execute/ProcessMessage`; добавлены ссылки на bug-log #491/#106 в описании парсера; отмечена сохранённая UB-форма `lineCursor = inputBuffer - 1`; исправлены `f4`/`LoadState/CreateState` в описании vtable/m_fade.
- `notes/rain.md`: 7→8 LIBRARY markers (добавлен `_atexit`, 26 markers = 18 FUNCTION + 8 LIBRARY); таблица/проза переведены с `RAIN_BASE` на `GAME_ENTITY` (`??0GAME_ENTITY`, `?Init@GAME_ENTITY`, `?SetAllValues`, `?SetValue`, `?Realize@GAME_ENTITY`), актуальные `Entity::*`, `??_GEntity`, `??_GRAIN`, `?Init@RAIN@@UAEHPAX`, `?Execute@RAIN@@UAEJK`; vtable `GAME_ENTITY`; layout/проза используют `CVECTOR` вместо удалённого `RAIN_DROP`; добавлена ссылка на bug #209 (truthy `-1`).
- `notes/tornado.md`: таблица/проза переведены с `TORNADO_BASE` на `GAME_ENTITY`/`Entity` (`??0GAME_ENTITY`, `??_EGAME_ENTITY`, `?Init@GAME_ENTITY`, `?SetAllValues`, `?SetValue`, `?Execute/Realize@GAME_ENTITY`), `TORNADO::Execute`/`TORNADO::Realize` (исправлена перепутанная пара `Realize`/`f4`), описания поведения `Execute`/`Realize` разделены по фактическому отчёту/ref.
- `notes/Lightning.md`: `.text` parity `0x52d2`→`0x52e2`; таблица/проза переведены с `LIGHTNING_BASE` на `GAME_ENTITY`/`Entity` (`??0GAME_ENTITY`, `??_EGAME_ENTITY`, `?ProcessMessage@Entity@@UAEJPAE`, `?Realize@Entity`, `?ProcessMessage@Entity@@UAEJKKK`, `?Init/Execute/SetAllValues/SetValue/Realize@GAME_ENTITY`, `?AddSegment@...UCVECTOR...`, актуальные `HPAX`/`JK`); `f4`→`LIGHTNING::Realize` в layout-примечаниях.

## Что осталось / адресовано другим ролям

- **Исходники / style-audit (не менялись):**
  - B16-m3: `WS_EDITSTRING.cpp` локальные `visibleText[0x200]`, `WS_EDITSTRING.h`/`WS_BUTTON.h` offset-имена (`m_10C0`/`m_10E4`/`m_unused08`), `XWINDOWS.h` `m_unused25C`/`m_unknown88C`, локальные `size[2]` — капасити-константы/переименование полей + `style-rules-audit §8` (owner: source/style-audit worker).
  - B17-m03: `WS_SLIDER.cpp:291` `char text[0x100]` без `WS_SLIDER_TEXT_CAPACITY`, `0x104/0x103` вне ledger §8.67 (source/style-audit worker).
  - B17-m04: `WS_HMENU.h:54,59,64` `m_pad2`/`m_21D0`/`m_21F4` — переименование в `unk_*`/семантические (source worker).
  - B18-m03: `CANCLOUDS.cpp:61,173` литерал `19` вместо `CANCLOUDS_PARTICLE_COUNT - 1` (source worker; notes теперь не утверждают обратное).
  - B16-N2: `likely_exempt` goto (`goto done`/`goto found`/`goto fail`) в §8 как retained (style-audit worker).
- **Bug-log (не менялся):**
  - B18-m01: #106 в `docs/original-engine-bugs.md` остаётся неполным по перечисленным B18-m01 путям (value-loop/`strcat`/первый `ReadFile`/`m_presetIndex`); #491 уже добавлен. B18-m02 #491 присутствует; #209 уже включает truthy `-1`. (owner: BUGLOG-AUDIT)
  - B16-m2: устаревшие `файл:строка`-ссылки в `docs/original-engine-bugs.md` (#111, #201–#204, #225/#226/#235/#236/#262/#264) — BUGLOG-AUDIT.
- **Открытые вопросы/спорное:**
  - B16-N3: `WSPOPUP::UpdateScroll` деление на `m_timePos`/`m_timeNeg` без zero-check — не занесено в bug-log; нужно решение координатора/владельца (латентный дефект без доказанного stock-триггера).
  - B17-m01: `WS_LIST` 15 строковых литералов размечены `STRING` (datacmp 0 vars, 0 issues); notes приведены к этому факту. Если нужен байтовый `datacmp`-контроль `.data`, требуется решение о переразметке в `GLOBAL` (каталог).
  - Расхождение отображаемого имени строки отчёта и SYMBOL-маркера у ICF-стабов (напр. `WS_EDITSTRING 0x100010e0`: report `Entity::ProcessMessage(unsigned long)` vs маркер `?LoadState@Entity@@UAEKK@Z`; `Rain 0x100010c0`: report `GAME_ENTITY::ProcessMessage` vs маркер `?Execute@GAME_ENTITY@@UAEJK@Z`): notes фиксируют оба имени; каталогу/PDB-сверке стоит подтвердить, что маркеры — актуальные survivor-имена (R-015).
  - `WS_LIST` notes: байтовое равенство `.data`-блока теперь не приписывается `datacmp` (STRING-маркеры им не сравниваются); при необходимости отдельной проверки — инструментом вне notes.
