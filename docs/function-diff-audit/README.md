# Аудит остаточных расхождений reccmp

Каталог содержит 193 карточки функций с `matching < 1.0` по 57 модулям. Аудит выполнен свежим взглядом по трём источникам: `ref/` (дизассемблер `ref/rea/ida/<T>/asm/*.asm` и данные бинарников), актуальному исходнику `sd1_source/` и текущему diff из `reports/reccmp/<T>.json` / `reports/reccmp/<T>_full.json`. Прошлые заметки и отчёты не использовались.

Для каждой функции сверены адрес и имя из отчёта, процент совпадения, все вызовы, ветви, константы, смещения полей и записи. Проверены полнота (193 строки `matching < 1.0` = 193 карточки), отсутствие дублей и существование указанных путей к исходникам и ref-доказательствам.

## Правила классификации вердиктов

- **TIE-BREAK** — логика, вызовы, ветви, константы, поля и записываемые значения совпадают; отличия сводятся к codegen VC6 (раскладка кадра и stack-слотов, выбор регистров, порядок x87-операций и загрузок, scheduling, смещения переходов, невидимая копия или dead store) и не меняют наблюдаемое поведение. Исходник оставить без изменений.
- **НЕ TIE-BREAK** — подтверждено расхождение исходника с ref: отсутствует или лишняя инструкция-следствие statement, ветвь, константа либо меняется поведение на достижимом или краевом входе. Нужен фикс-план.
- **НЕ ПОДТВЕРЖДЕНО** — доказательств недостаточно для отнесения к первым двум категориям. В текущем аудите таких карточек нет.

## Структура каталога

```
docs/function-diff-audit/
├── README.md
└── <T>/
    └── <address>_<slug>.md
```

- `<T>` — модуль (57 каталогов).
- `<address>_<slug>.md` — карточка функции: адрес в нижнем регистре и slug имени.
- Карточка содержит поля: **Модуль**, **Функция / адрес**, **Совпадение**, **Вердикт**, **Краткий итог**, **Наш исходник**, **Ref-доказательство**, **Разбор различий**, **Эквивалентность поведения**, **Рекомендуемое действие / фикс-план**.

## Итоги по группам

| Группа | Модулей | Функций | TIE-BREAK | НЕ TIE-BREAK | НЕ ПОДТВЕРЖДЕНО |
|---|---:|---:|---:|---:|---:|
| G1 | 1 | 33 | 31 | 2 | 0 |
| G2 | 6 | 23 | 23 | 0 | 0 |
| G3 | 7 | 23 | 21 | 2 | 0 |
| G4 | 8 | 23 | 23 | 0 | 0 |
| G5 | 9 | 23 | 23 | 0 | 0 |
| G6 | 9 | 23 | 22 | 1 | 0 |
| G7 | 9 | 23 | 23 | 0 | 0 |
| G8 | 8 | 22 | 22 | 0 | 0 |
| **Итого** | **57** | **193** | **188** | **5** | **0** |

## Сводная таблица по модулям

| Группа | Модуль | Функций `matching < 1.0` | TIE-BREAK | НЕ TIE-BREAK | НЕ ПОДТВЕРЖДЕНО | Карточки |
|---|---|---:|---:|---:|---:|---|
| G1 | `ENGINE` | 33 | 31 | 2 | 0 | [`ENGINE/`](ENGINE/) |
| G2 | `CANCLOUDS` | 1 | 1 | 0 | 0 | [`CANCLOUDS/`](CANCLOUDS/) |
| G2 | `FANTOMS` | 2 | 2 | 0 | 0 | [`FANTOMS/`](FANTOMS/) |
| G2 | `MAN` | 1 | 1 | 0 | 0 | [`MAN/`](MAN/) |
| G2 | `NAVIGATOR` | 16 | 16 | 0 | 0 | [`NAVIGATOR/`](NAVIGATOR/) |
| G2 | `Smoke` | 2 | 2 | 0 | 0 | [`Smoke/`](Smoke/) |
| G2 | `exp_piece` | 1 | 1 | 0 | 0 | [`exp_piece/`](exp_piece/) |
| G3 | `CHARACTER_EDITOR` | 1 | 1 | 0 | 0 | [`CHARACTER_EDITOR/`](CHARACTER_EDITOR/) |
| G3 | `CORE` | 13 | 12 | 1 | 0 | [`CORE/`](CORE/) |
| G3 | `FLAG` | 2 | 1 | 1 | 0 | [`FLAG/`](FLAG/) |
| G3 | `PLANE` | 1 | 1 | 0 | 0 | [`PLANE/`](PLANE/) |
| G3 | `TOOLS_LAUNCHER` | 2 | 2 | 0 | 0 | [`TOOLS_LAUNCHER/`](TOOLS_LAUNCHER/) |
| G3 | `TOWN` | 3 | 3 | 0 | 0 | [`TOWN/`](TOWN/) |
| G3 | `l_flare` | 1 | 1 | 0 | 0 | [`l_flare/`](l_flare/) |
| G4 | `ACTION_EDITOR` | 1 | 1 | 0 | 0 | [`ACTION_EDITOR/`](ACTION_EDITOR/) |
| G4 | `CinemaSun` | 1 | 1 | 0 | 0 | [`CinemaSun/`](CinemaSun/) |
| G4 | `MENU` | 3 | 3 | 0 | 0 | [`MENU/`](MENU/) |
| G4 | `SAIL` | 1 | 1 | 0 | 0 | [`SAIL/`](SAIL/) |
| G4 | `STATUS` | 2 | 2 | 0 | 0 | [`STATUS/`](STATUS/) |
| G4 | `WaterTrail` | 3 | 3 | 0 | 0 | [`WaterTrail/`](WaterTrail/) |
| G4 | `nsea` | 11 | 11 | 0 | 0 | [`nsea/`](nsea/) |
| G4 | `sea` | 1 | 1 | 0 | 0 | [`sea/`](sea/) |
| G5 | `Blood` | 2 | 2 | 0 | 0 | [`Blood/`](Blood/) |
| G5 | `DemoLogic` | 1 | 1 | 0 | 0 | [`DemoLogic/`](DemoLogic/) |
| G5 | `FORT` | 2 | 2 | 0 | 0 | [`FORT/`](FORT/) |
| G5 | `FORT_CANNON` | 4 | 4 | 0 | 0 | [`FORT_CANNON/`](FORT_CANNON/) |
| G5 | `SHIP` | 7 | 7 | 0 | 0 | [`SHIP/`](SHIP/) |
| G5 | `SKIP_TIME` | 1 | 1 | 0 | 0 | [`SKIP_TIME/`](SKIP_TIME/) |
| G5 | `SUN` | 3 | 3 | 0 | 0 | [`SUN/`](SUN/) |
| G5 | `TOOLS_TACTIC` | 2 | 2 | 0 | 0 | [`TOOLS_TACTIC/`](TOOLS_TACTIC/) |
| G5 | `sea_sector` | 1 | 1 | 0 | 0 | [`sea_sector/`](sea_sector/) |
| G6 | `Boarding` | 2 | 2 | 0 | 0 | [`Boarding/`](Boarding/) |
| G6 | `FALL` | 1 | 1 | 0 | 0 | [`FALL/`](FALL/) |
| G6 | `INTRODUCTION` | 2 | 1 | 1 | 0 | [`INTRODUCTION/`](INTRODUCTION/) |
| G6 | `MAP` | 4 | 4 | 0 | 0 | [`MAP/`](MAP/) |
| G6 | `TARGET` | 3 | 3 | 0 | 0 | [`TARGET/`](TARGET/) |
| G6 | `VideoCamera` | 2 | 2 | 0 | 0 | [`VideoCamera/`](VideoCamera/) |
| G6 | `WS_BACKGROUND` | 1 | 1 | 0 | 0 | [`WS_BACKGROUND/`](WS_BACKGROUND/) |
| G6 | `land_sector` | 7 | 7 | 0 | 0 | [`land_sector/`](land_sector/) |
| G6 | `sky` | 1 | 1 | 0 | 0 | [`sky/`](sky/) |
| G7 | `CAMERA_FOLLOW` | 2 | 2 | 0 | 0 | [`CAMERA_FOLLOW/`](CAMERA_FOLLOW/) |
| G7 | `CANNON` | 6 | 6 | 0 | 0 | [`CANNON/`](CANNON/) |
| G7 | `DIALOG_TERMINAL` | 4 | 4 | 0 | 0 | [`DIALOG_TERMINAL/`](DIALOG_TERMINAL/) |
| G7 | `FIRE1` | 1 | 1 | 0 | 0 | [`FIRE1/`](FIRE1/) |
| G7 | `RANSACK` | 2 | 2 | 0 | 0 | [`RANSACK/`](RANSACK/) |
| G7 | `WS_EDITSTRING` | 1 | 1 | 0 | 0 | [`WS_EDITSTRING/`](WS_EDITSTRING/) |
| G7 | `XWINDOWS` | 2 | 2 | 0 | 0 | [`XWINDOWS/`](XWINDOWS/) |
| G7 | `cam_twn` | 4 | 4 | 0 | 0 | [`cam_twn/`](cam_twn/) |
| G7 | `tacticlogic` | 1 | 1 | 0 | 0 | [`tacticlogic/`](tacticlogic/) |
| G8 | `AlphaBlender` | 3 | 3 | 0 | 0 | [`AlphaBlender/`](AlphaBlender/) |
| G8 | `INTRODUCTION_NEW` | 1 | 1 | 0 | 0 | [`INTRODUCTION_NEW/`](INTRODUCTION_NEW/) |
| G8 | `QUEST_EDITOR` | 5 | 5 | 0 | 0 | [`QUEST_EDITOR/`](QUEST_EDITOR/) |
| G8 | `SQUAD_CONTROL` | 2 | 2 | 0 | 0 | [`SQUAD_CONTROL/`](SQUAD_CONTROL/) |
| G8 | `WS_SLIDER` | 3 | 3 | 0 | 0 | [`WS_SLIDER/`](WS_SLIDER/) |
| G8 | `drunkard` | 1 | 1 | 0 | 0 | [`drunkard/`](drunkard/) |
| G8 | `shelf` | 2 | 2 | 0 | 0 | [`shelf/`](shelf/) |
| G8 | `zombi` | 5 | 5 | 0 | 0 | [`zombi/`](zombi/) |
| | **Итого** | **193** | **188** | **5** | **0** | **57 модулей** |

## Итоги

- Всего функций с `matching < 1.0` в 57 модулях: **193**.
- **TIE-BREAK:** **188**.
- **НЕ TIE-BREAK:** **5**.
- **НЕ ПОДТВЕРЖДЕНО:** **0**.

## Очередь исправлений (после батчей M4/M4b и capacity)

1. **`ENGINE::SERVER::Init` (`0x41f390`, 69.033856%) — catch-блоки и `m_savedState`.** [Карточка](ENGINE/0x41f390_SERVER__Init.md). В обоих `catch` заменить условную перезапись или освобождение trace-буфера на безусловный inline `AppendErrorMessage`: при непустом `text` дописать `text`, затем безусловно `"\n"`; в `catch (...)` дописать `"SERVER::Init()"`, затем `"\n"`. Внутри `if (m_config.systemMonitor)` оставить безусловную запись `m_savedState = m_frameFlags` без проверки `if (m_frameFlags != 1)`. Ветвь `module < 0` не трогать — там условная запись в ref есть.
2. **`ENGINE::FillSprite` (`0x40b260`, 93.877551%) — результат `Blt` в `color`.** [Карточка](ENGINE/0x40b260_ENGINE__FillSprite.md). Заменить вызов без присваивания на `color = surface->Blt(0, 0, 0, 0x1000400, &fx);`, сохранив `return 0;`. Это восстановит отсутствующий store результата в by-value параметр `color` (ref 0x40B2A7); возврат и остальные вызовы не меняются.
3. **`FLAG::Render` (`0x100018f0`, 52.42%) — точность `waveSide`.** [Карточка](FLAG/0x100018f0_FLAG_Render.md). В `sd1_source/FLAG/a_core.cpp:644` заменить double-литерал `0.1` на `0.1f`: в ref используется double `0.10000000149011612` (расширенный float `0.1f`). При необходимости отдельно выровнять форму константы `waveUp` в строке 645 — её значение уже совпадает.
4. **`INTRODUCTION::LOCALIZED_PATH::ResolveAt` (`0x10005000`, 96.63%) — лишний `if (source)`.** [Карточка](INTRODUCTION/0x10005000_LOCALIZED_PATH__ResolveAt.md). В `sd1_source/INTRODUCTION/f_path.cpp:189-190` убрать guard `if (source)` и оставить безусловное `strcpy(source, Destination);` по ref. Это сохраняет исходное поведение при `source == 0` (запись по нулевому адресу), поэтому потребуется запись в `original-engine-bugs` (#389+).
5. **`CORE::LCORE::UpdateLoadingScreen` (`0x1000c810`, 88.57%) — guard'ы и краевые ветви.** [Карточка](CORE/0x1000c810_LCORE_UpdateLoadingScreen.md). Согласовать поток с ref: убрать ранний выход при `length <= 0` и цикл пропуска нулей до первого `GetDriveTypeA` (вызывать `GetDriveTypeA(&driveBuf[0])` безусловно), перенести пропуск нулей после проверки типа диска, после `CreateFileA` оставить безусловный успешный путь. Потребуется запись в `original-engine-bugs` (#389+). Отдельно решить вопрос о 6 `NOP` (0x1000c84b–0x1000c850) и безусловных `jmp` (0x1000c857, 0x1000c8ed): чистый C их не генерирует, поэтому нужен отдельный выбор — принять как остаток ref или согласовать исключение; самовольно asm и патчи не добавлять.
