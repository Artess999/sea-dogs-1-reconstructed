# Аудит остаточных расхождений reccmp

Каталог содержит 193 карточки функций с `matching < 1.0` по 57 модулям. Аудит выполнен свежим взглядом по трём источникам: `ref/` (дизассемблер `ref/rea/ida/<T>/asm/*.asm` и данные бинарников), актуальному исходнику `sd1_source/` и текущему diff из `reports/reccmp/<T>.json` / `reports/reccmp/<T>_full.json`. Прошлые заметки и отчёты не использовались.

Для каждой функции сверены адрес и имя из отчёта, процент совпадения, все вызовы, ветви, константы, смещения полей и записи. Проверены полнота (193 строки `matching < 1.0` = 193 карточки), отсутствие дублей и существование указанных путей к исходникам и ref-доказательствам.

## Правила классификации вердиктов

- **TIE-BREAK** — логика, вызовы, ветви, константы, поля и записываемые значения совпадают; отличия сводятся к codegen VC6 (раскладка кадра и stack-слотов, выбор регистров, порядок x87-операций и загрузок, scheduling, смещения переходов, невидимая копия или dead store) и не меняют наблюдаемое поведение. Исходник оставить без изменений.
- **НЕ TIE-BREAK** — подтверждено расхождение исходника с ref: отсутствует или лишняя инструкция-следствие statement, ветвь, константа либо меняется поведение на достижимом или краевом входе. Нужен фикс-план.
- **GOG-ПАТЧ** — расхождение с ref вызвано документированным пост-билд патчем GOG в эталонном бинарнике (`docs/gog-binary-patches.md`), а не оригинальным кодом движка. Исходник сохраняет функциональное поведение GOG без байт-патчей и безопасные pre-patch guard'ы; правка не требуется.
- **НЕ ПОДТВЕРЖДЕНО** — доказательств недостаточно для отнесения к перечисленным категориям. В текущем аудите таких карточек нет.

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

| Группа | Модулей | Функций | TIE-BREAK | НЕ TIE-BREAK | GOG-ПАТЧ | НЕ ПОДТВЕРЖДЕНО |
|---|---:|---:|---:|---:|---:|---:|
| G1 | 1 | 33 | 31 | 2 | 0 | 0 |
| G2 | 6 | 23 | 23 | 0 | 0 | 0 |
| G3 | 7 | 23 | 21 | 1 | 1 | 0 |
| G4 | 8 | 23 | 23 | 0 | 0 | 0 |
| G5 | 9 | 23 | 23 | 0 | 0 | 0 |
| G6 | 9 | 23 | 22 | 1 | 0 | 0 |
| G7 | 9 | 23 | 23 | 0 | 0 | 0 |
| G8 | 8 | 22 | 22 | 0 | 0 | 0 |
| **Итого** | **57** | **193** | **188** | **4** | **1** | **0** |

## Сводная таблица по модулям

| Группа | Модуль | Функций `matching < 1.0` | TIE-BREAK | НЕ TIE-BREAK | GOG-ПАТЧ | НЕ ПОДТВЕРЖДЕНО | Карточки |
|---|---|---:|---:|---:|---:|---:|---|
| G1 | `ENGINE` | 33 | 31 | 2 | 0 | 0 | [`ENGINE/`](ENGINE/) |
| G2 | `CANCLOUDS` | 1 | 1 | 0 | 0 | 0 | [`CANCLOUDS/`](CANCLOUDS/) |
| G2 | `FANTOMS` | 2 | 2 | 0 | 0 | 0 | [`FANTOMS/`](FANTOMS/) |
| G2 | `MAN` | 1 | 1 | 0 | 0 | 0 | [`MAN/`](MAN/) |
| G2 | `NAVIGATOR` | 16 | 16 | 0 | 0 | 0 | [`NAVIGATOR/`](NAVIGATOR/) |
| G2 | `Smoke` | 2 | 2 | 0 | 0 | 0 | [`Smoke/`](Smoke/) |
| G2 | `exp_piece` | 1 | 1 | 0 | 0 | 0 | [`exp_piece/`](exp_piece/) |
| G3 | `CHARACTER_EDITOR` | 1 | 1 | 0 | 0 | 0 | [`CHARACTER_EDITOR/`](CHARACTER_EDITOR/) |
| G3 | `CORE` | 13 | 12 | 0 | 1 | 0 | [`CORE/`](CORE/) |
| G3 | `FLAG` | 2 | 1 | 1 | 0 | 0 | [`FLAG/`](FLAG/) |
| G3 | `PLANE` | 1 | 1 | 0 | 0 | 0 | [`PLANE/`](PLANE/) |
| G3 | `TOOLS_LAUNCHER` | 2 | 2 | 0 | 0 | 0 | [`TOOLS_LAUNCHER/`](TOOLS_LAUNCHER/) |
| G3 | `TOWN` | 3 | 3 | 0 | 0 | 0 | [`TOWN/`](TOWN/) |
| G3 | `l_flare` | 1 | 1 | 0 | 0 | 0 | [`l_flare/`](l_flare/) |
| G4 | `ACTION_EDITOR` | 1 | 1 | 0 | 0 | 0 | [`ACTION_EDITOR/`](ACTION_EDITOR/) |
| G4 | `CinemaSun` | 1 | 1 | 0 | 0 | 0 | [`CinemaSun/`](CinemaSun/) |
| G4 | `MENU` | 3 | 3 | 0 | 0 | 0 | [`MENU/`](MENU/) |
| G4 | `SAIL` | 1 | 1 | 0 | 0 | 0 | [`SAIL/`](SAIL/) |
| G4 | `STATUS` | 2 | 2 | 0 | 0 | 0 | [`STATUS/`](STATUS/) |
| G4 | `WaterTrail` | 3 | 3 | 0 | 0 | 0 | [`WaterTrail/`](WaterTrail/) |
| G4 | `nsea` | 11 | 11 | 0 | 0 | 0 | [`nsea/`](nsea/) |
| G4 | `sea` | 1 | 1 | 0 | 0 | 0 | [`sea/`](sea/) |
| G5 | `Blood` | 2 | 2 | 0 | 0 | 0 | [`Blood/`](Blood/) |
| G5 | `DemoLogic` | 1 | 1 | 0 | 0 | 0 | [`DemoLogic/`](DemoLogic/) |
| G5 | `FORT` | 2 | 2 | 0 | 0 | 0 | [`FORT/`](FORT/) |
| G5 | `FORT_CANNON` | 4 | 4 | 0 | 0 | 0 | [`FORT_CANNON/`](FORT_CANNON/) |
| G5 | `SHIP` | 7 | 7 | 0 | 0 | 0 | [`SHIP/`](SHIP/) |
| G5 | `SKIP_TIME` | 1 | 1 | 0 | 0 | 0 | [`SKIP_TIME/`](SKIP_TIME/) |
| G5 | `SUN` | 3 | 3 | 0 | 0 | 0 | [`SUN/`](SUN/) |
| G5 | `TOOLS_TACTIC` | 2 | 2 | 0 | 0 | 0 | [`TOOLS_TACTIC/`](TOOLS_TACTIC/) |
| G5 | `sea_sector` | 1 | 1 | 0 | 0 | 0 | [`sea_sector/`](sea_sector/) |
| G6 | `Boarding` | 2 | 2 | 0 | 0 | 0 | [`Boarding/`](Boarding/) |
| G6 | `FALL` | 1 | 1 | 0 | 0 | 0 | [`FALL/`](FALL/) |
| G6 | `INTRODUCTION` | 2 | 1 | 1 | 0 | 0 | [`INTRODUCTION/`](INTRODUCTION/) |
| G6 | `MAP` | 4 | 4 | 0 | 0 | 0 | [`MAP/`](MAP/) |
| G6 | `TARGET` | 3 | 3 | 0 | 0 | 0 | [`TARGET/`](TARGET/) |
| G6 | `VideoCamera` | 2 | 2 | 0 | 0 | 0 | [`VideoCamera/`](VideoCamera/) |
| G6 | `WS_BACKGROUND` | 1 | 1 | 0 | 0 | 0 | [`WS_BACKGROUND/`](WS_BACKGROUND/) |
| G6 | `land_sector` | 7 | 7 | 0 | 0 | 0 | [`land_sector/`](land_sector/) |
| G6 | `sky` | 1 | 1 | 0 | 0 | 0 | [`sky/`](sky/) |
| G7 | `CAMERA_FOLLOW` | 2 | 2 | 0 | 0 | 0 | [`CAMERA_FOLLOW/`](CAMERA_FOLLOW/) |
| G7 | `CANNON` | 6 | 6 | 0 | 0 | 0 | [`CANNON/`](CANNON/) |
| G7 | `DIALOG_TERMINAL` | 4 | 4 | 0 | 0 | 0 | [`DIALOG_TERMINAL/`](DIALOG_TERMINAL/) |
| G7 | `FIRE1` | 1 | 1 | 0 | 0 | 0 | [`FIRE1/`](FIRE1/) |
| G7 | `RANSACK` | 2 | 2 | 0 | 0 | 0 | [`RANSACK/`](RANSACK/) |
| G7 | `WS_EDITSTRING` | 1 | 1 | 0 | 0 | 0 | [`WS_EDITSTRING/`](WS_EDITSTRING/) |
| G7 | `XWINDOWS` | 2 | 2 | 0 | 0 | 0 | [`XWINDOWS/`](XWINDOWS/) |
| G7 | `cam_twn` | 4 | 4 | 0 | 0 | 0 | [`cam_twn/`](cam_twn/) |
| G7 | `tacticlogic` | 1 | 1 | 0 | 0 | 0 | [`tacticlogic/`](tacticlogic/) |
| G8 | `AlphaBlender` | 3 | 3 | 0 | 0 | 0 | [`AlphaBlender/`](AlphaBlender/) |
| G8 | `INTRODUCTION_NEW` | 1 | 1 | 0 | 0 | 0 | [`INTRODUCTION_NEW/`](INTRODUCTION_NEW/) |
| G8 | `QUEST_EDITOR` | 5 | 5 | 0 | 0 | 0 | [`QUEST_EDITOR/`](QUEST_EDITOR/) |
| G8 | `SQUAD_CONTROL` | 2 | 2 | 0 | 0 | 0 | [`SQUAD_CONTROL/`](SQUAD_CONTROL/) |
| G8 | `WS_SLIDER` | 3 | 3 | 0 | 0 | 0 | [`WS_SLIDER/`](WS_SLIDER/) |
| G8 | `drunkard` | 1 | 1 | 0 | 0 | 0 | [`drunkard/`](drunkard/) |
| G8 | `shelf` | 2 | 2 | 0 | 0 | 0 | [`shelf/`](shelf/) |
| G8 | `zombi` | 5 | 5 | 0 | 0 | 0 | [`zombi/`](zombi/) |
| | **Итого** | **193** | **188** | **4** | **1** | **0** | **57 модулей** |

## Итоги

- Всего функций с `matching < 1.0` в 57 модулях: **193**.
- **TIE-BREAK:** **188**.
- **НЕ TIE-BREAK:** **4** (все исправлены).
- **GOG-ПАТЧ:** **1** (известное исключение, правка не требуется).
- **НЕ ПОДТВЕРЖДЕНО:** **0**.

## Исправлено

1. **`ENGINE::SERVER::Init` (`0x41f390`) — catch-блоки и `m_savedState`.** [Карточка](ENGINE/0x41f390_SERVER__Init.md). Статус: **ИСПРАВЛЕНО**; matching 69.033856% → 91.838291% (`reports/reccmp/ENGINE.json`). Catch-блоки переведены на безусловный inline `AppendErrorMessage`, `m_savedState = m_frameFlags` безусловно; остаток — codegen/раскладка и смещения переходов.
2. **`ENGINE::FillSprite` (`0x40b260`) — результат `Blt` в `color`.** [Карточка](ENGINE/0x40b260_ENGINE__FillSprite.md). Статус: **ИСПРАВЛЕНО** (clean assignment; store оптимизирован VC6 `/Od /Og`, matching без изменения: 93.877551% → 93.877551%). В источнике `color = surface->Blt(0, 0, 0, 0x1000400, &fx);`; остаток — удалённый DSE store `mov [esp+64h+arg_4], eax` и смещение `jge`.
3. **`FLAG::Render` (`0x100018f0`) — точность `waveSide`.** [Карточка](FLAG/0x100018f0_FLAG_Render.md). Статус: **ИСПРАВЛЕНО**; matching 52.42% → 52.478686% (`reports/reccmp/FLAG.json`). `waveSide` использует `0.1f` (double float `0.1f`); `waveUp` проверен (значение совпадает); остаток — x87/stack layout, frame и невидимая копия `operator=`.
4. **`INTRODUCTION::LOCALIZED_PATH::ResolveAt` (`0x10005000`) — лишний `if (source)`.** [Карточка](INTRODUCTION/0x10005000_LOCALIZED_PATH__ResolveAt.md). Статус: **ИСПРАВЛЕНО**; matching 96.63% → 97.285068% (`reports/reccmp/INTRODUCTION.json`). Guard удалён, `strcpy(source, Destination)` безусловен; поведение при `source == 0` сохранено, запись в `docs/original-engine-bugs.md` #389; остаток — перестановка reload/регистров и смещения переходов.

## Известные исключения (GOG-патч)

1. **`CORE::LCORE::UpdateLoadingScreen` (`0x1000c810`) — GOG no-CD patch.** [Карточка](CORE/0x1000c810_LCORE_UpdateLoadingScreen.md). Статус: **известное исключение (GOG binary patch), правка не требуется** (`reports/reccmp/CORE.json`, matching 88.571429% без изменений; `docs/gog-binary-patches.md`, `notes/core.md`). Три байтовых патча GOG в CD-проверке (`0F 8E …`→6 NOP, `75 11`→`EB 11`, `75 2C`→`EB 2C` — no-CD bypass) — пост-билд правка эталонного GOG-бинарника, а не оригинальный код; чистый C их не эмитирует. Исходник сохраняет безопасные pre-patch guard'ы и функциональное поведение GOG без байт-патчей; запись в `original-engine-bugs` не добавляется. Ранее ошибочная классификация «НЕ TIE-BREAK / фикс отложен» исправлена.
