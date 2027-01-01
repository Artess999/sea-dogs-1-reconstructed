# Ревью декомпиляции Sea Dogs 1

> **Status: ACTIVE (2027-01-01).** Рабочий отчёт независимого помодульного ревью
> реконструкции. Он не заменяет `AGENTS.md` и `plan.md`; при разногласиях
> приоритет у `ref/`, затем у `reports/reccmp/`, затем у `AGENTS.md`/`plan.md`.

## 1. Объём и базовое состояние

Объём: 105 целей (`104` DLL из `ref/MODULES/` + `ref/ENGINE.exe`).

Текущее состояние на 2027-01-01 после remediation-батча (источник:
`python tools\recon\project_totals.py` по 105 каноническим `--nolib` отчётам;
`docs/INDEX.md`; baseline-снимок ревью — `reviews/baseline-audits.md` §2):

| measure | value |
|---|---|
| targets | 105 |
| function_count / rows | 4627 / 4627 |
| implemented | 4627 (100%) |
| Accuracy / Progress | 99.362511% / 99.362511% |
| closed | 50 (49 на 100.00% + `PLAYER` структурно, plan.md decision 11) |
| in progress | 55 |
| ниже 100%, все строки (raw / effective) | 193 / 183 |
| style-rules-audit кандидаты | 413, все задокументированы (docs/style-rules-audit.md §9.4/§10) |

Ревью **read-only**: исходники `sd1_source/`, каталоги, `reports/` и git-индекс
не изменяются. Находки фиксируются в отчёте; исправления — по отдельной команде
пользователя.

## 2. Критерии ревью

### A. Приёмка по plan.md

- `reccmp --nolib`: `Accuracy 100.00%`, `Progress 100.00%`,
  `Implemented == function_count`; для `PLAYER` — структурное закрытие по
  decision 11 (0 module body, 0 unknown, datacmp 0, verexp пуст, vtable 100%).
- `datacmp 0`; `verexp` пуст (кроме EXE); все каталожные vtables совпадают
  (`reccmp-vtable`); все реальные функции имеют `FUNCTION`/`LIBRARY`/`STUB`
  маркеры; отчёты `reports/reccmp/<T>.json|html` и `index.html` актуальны.
- Структурное присутствие: `blindspots.py --module <T>` даёт
  `gap-unexplained: 0`, `structure_audit.py --module <T>` не находит сильных
  пропущенных тел (`code`/`unclassified`/`strong structure-only`).
- У каждой строки ниже 100% и у каждого исключения есть разбор в
  `notes/<T>.md`; `docs/unmarked-debt.md` пуст.

### B. Правила AGENTS.md и plan.md

- `ref/` — единственный оракул; допустимый sibling-хит только PotC 1.03
  read-only (`D:\sea-dogs-sources\potc_103_reconstruction`), форма принята
  только если воспроизводится `ref`.
- Нет байтовых патчей; нет комментариев в `sd1_source/` (кроме маркеров
  `reccmp/annotations/`); нет `__FILE__`/`__LINE__` в нашем коде; литералы
  логов/строк совпадают с `ref`; нет cp1251; C/C++ — CRLF, UTF-8.
- Стилевые правила 1–8: без raw pointer arithmetic, dummy/volatile/cast chains,
  неутверждённого asm/intrinsics, goto-спагетти, несемантических имён,
  byte-walking и magic numbers; capacity-константы UPPER_SNAKE в decimal;
  `reinterpret_cast`/typed views вместо `*(T*)((char*)p+N)`.
- Исключения style-rules-audit (`docs/style-rules-audit.md` §8) проверяются
  выборочно: действительно ли форма вынуждена `ref`/компилятором и не является
  ли она хаком ради очков; approvals asm в исходниках совпадают с allowlist
  `AGENTS.md` rule 4 (без расширения allowlist).
- Семантически неверную форму нельзя удерживать ради очков; если корректная
  форма снижает строку — есть запись в `notes/<T>.md` о причине.

### C. Качество декомпиляции

- Семантическая верность `ref`: логика, типы, знаковость, битовые поля,
  разрядность, границы, обработка ошибок, вызовы API; структуры и смещения
  соответствуют заголовкам; нет reconstruction-артефактов (частичные/view-
  структуры, union/raw-view алиасы, дублирующие зеркала типов), если они не
  доказаны `ref`.
- Имена семантичны; `unk_*`/`pad_*` только там, где смысл ещё не доказан;
  исключения rule 6 обоснованы.
- Спорные и не-100% функции проверяются по `ref/rea/ida/<T>/asm/*.asm` и
  pseudocode; отличия объяснены как compiler tie-break, а не как пропущенная
  логика/обработчик.
- Найденные баги оригинального движка внесены в
  `docs/original-engine-bugs.md` (модуль, функция/адрес, путь, доказательство,
  эффект, сохранён/обойдён) и поведение сохранено по умолчанию.
- Аннотации: имена из нашего PDB совпадают с каталожными маркерами, folded
  stubs/ICF учтены, `LIBRARY` — реально CRT/third-party, данные размечены
  (GLOBAL/STRING/VTABLE) настолько, насколько требует diff.
- Актуальность: отчётные числа совпадают с текущим деревом; при сомнении —
  точечная пересборка/замер; заявки в notes/docs не противоречат фактам.
- Документы: `plan.md`/`docs/INDEX.md` без логов проходов; `notes/<T>.md`
  актуальны; `docs/TOOLS.md` и `docs/unmarked-debt.md` соответствуют
  состоянию.

### D. Классификация находок

- **BLOCKER** — нарушение приёмки/жёсткого правила или неверная логика,
  скрытая/недоказанная строка, подмена `ref`-поведения, отсутствующий
  обязательный маркер/аудит, подделанный/устаревший отчёт.
- **MAJOR** — существенное отклонение качества/правила, не доказанное
  исключение, устаревшее/противоречивое объяснение остатка, пропущенный
  оригинальный баг, сомнительная форма без доказательства.
- **MINOR** — мелкие нарушения стиля/именования, неполные доказательства,
  неточности notes/docs, не влияющие на поведение и приёмку.
- **NOTE** — наблюдение/рекомендация, не требующая исправления.

Вердикт по модулю: **CLOSED** (100%, все проверки чисты), **ACCEPTED WITH
RESIDUES** (функционально идентичен, остатки/исключения доказаны), **FINDINGS**
(есть MAJOR/BLOCKER), **INVALID** (нарушена приёмка). Ревью не заменяет
`reccmp`.

## 3. Протокол ревью пачки

Для каждой пачки агент-ревьюер:

1. Фиксирует состояние: `git status --short`, SHA `HEAD`; читает
   `plan.md`, `AGENTS.md`, `docs/INDEX.md`, `notes/<T>.md`,
   `docs/style-rules-audit.md` §§8 (по своим модулям), `docs/original-engine-bugs.md`
   (записи модуля).
2. Снимает метрики из `reports/reccmp/<T>.json`: Accuracy, Progress,
   Implemented/function_count, список строк ниже 100%; сверяет с `notes`.
3. Запускает read-only проверки:
   - `python tools\recon\style_rules_scan.py --module <T> --include-exempt`;
   - `python tools\recon\blindspots.py --module <T>`;
   - `python tools\recon\structure_audit.py --module <T>`;
   - `python tools\recon\ref_inventory.py --target <T> --check-catalogue
     reccmp\annotations\<T>.cpp` (по возможности);
   - при сомнениях в актуальности — `reccmp --nolib`/`datacmp`/`verexp`/
     `vtable` (без изменения исходников; пересборка только по согласованию и
     последовательно).
4. Читает исходники модуля (`sd1_source/<T>/`, заголовки, `COMMON_H` при
   необходимости) и сверяет с `ref/rea/ida/<T>/` (asm/pseudocode) выборочно —
   приоритет: все строки ниже 100%, все документированные исключения,
   недавно изменённые файлы, `uniq`/подозрительные конструкции, asm-блоки,
   raw views.
5. Проверяет жёсткие правила: grep комментариев в `sd1_source/<T>/`, CRLF,
   отсутствие `__FILE__`/`__LINE__`, asm вне allowlist, `(char*)`-арифметику,
   magic numbers и т.п.; выборочно верифицирует список исключений style-audit.
6. Проверяет annotations/catalogue: маркеры, folded names, vtables, data.
7. Пишет отчёт пачки в `reviews/B<nn>-<имя>.md` по шаблону:
   - состав пачки, SHA, дата, объём проверки (сколько функций/файлов/asm
     просмотрено — честно);
   - таблица по модулям: метрики, вердикт, находки;
   - находки: severity, модуль, `файл:строка`, суть, доказательство
     (`ref/rea/...`, `notes/...`, отчёт), предлагаемое действие;
   - что проверено и чисто; что не проверялось/ограничения.
8. Координатор проверяет доказательства находок, при необходимости уточняет
   запросом к агенту, и переносит итоги в этот файл.

## 4. Пачки модулей

Разбиение: 23 пачки, по подсистемам и объёму; `ENGINE` — отдельно (B01).
Столбец «строк» — число строк отчётов (сумма по `function_count` блочных
отчётов; для оценки объёма).

| Пачка | Модули | Строк | Статус |
|---|---|---:|---|
| B01 | ENGINE | 545 | ожидает |
| B02 | CORE, MODULE_LOADER, Linker, TOUCH, PLAYER | 150 | ожидает |
| B03 | MENU, Binokular, ITEM, SPYGLASS | 284 | ожидает |
| B04 | STATUS, ISLAND, coordinator | 293 | ожидает |
| B05 | TOWN, twn_fontoms, CAMERA_FOLLOW | 267 | ожидает |
| B06 | MAP, Marker, Make_Light, MODEL | 250 | ожидает |
| B07 | RANSACK, tacticlogic, TARGET | 290 | ожидает |
| B08 | Boarding, SQUAD_CONTROL, cam_twn | 220 | ожидает |
| B09 | NAVIGATOR, PLANE, sea, sea_sector | 178 | ожидает |
| B10 | INTRODUCTION, INTRODUCTION_NEW, Cinema, CinemaSun | 215 | ожидает |
| B11 | SHIP, SAIL, CANNON | 215 | ожидает |
| B12 | nsea, shelf, land_sector, WaterTrail, sky | 182 | ожидает |
| B13 | TOOLS_TACTIC, TOOLS_SHIPEDITOR, TOOLS_LAUNCHER, ACTION_EDITOR, DAMAGE | 179 | ожидает |
| B14 | CHARACTER_EDITOR, QUEST_EDITOR, DIALOG_EDITOR, ADDRESS_MAKER, DIALOG_TERMINAL | 180 | ожидает |
| B15 | ABORDAGE_LOADER, AlphaBlender, VideoCamera, MESSAGE_TERMINAL, DemoLogic | 159 | ожидает |
| B16 | XWINDOWS, WSPOPUP, WS_BACKGROUND, WS_BUTTON, WS_EDITSTRING | 130 | ожидает |
| B17 | WS_HMENU, WS_LIST, WS_PROGRESS, WS_SLIDER, WS_SPIN, WS_VCHECK, WS_VMENU, WS_VRADIO | 120 | ожидает |
| B18 | CANCLOUDS, SUN, Rain, Tornado, Lightning | 88 | ожидает |
| B19 | FANTOMS, Smoke, l_flare, Shadow, SHADER, SKIP_TIME | 158 | ожидает |
| B20 | FIRE, FIRE1, Fire2, Fire_Candle2, FirePlace2, FOUNTAIN | 108 | ожидает |
| B21 | Fakel, Fakel2, Fakels_Group, Fly, Fish, animal | 110 | ожидает |
| B22 | zombi, MAN, drunkard, Blood, FALL | 136 | ожидает |
| B23 | BALLISTIC, EXPLOSION, EXPLOSION_X, exp_piece, FORT, FORT_CANNON, FLAG | 175 | ожидает |

Порядок ревью: сначала приоритетные (B01 ENGINE, B12 nsea/terrain, B09
NAVIGATOR/sea, B11 SHIP/SAIL/CANNON, B08 Boarding/SQUAD/cam_twn, B02
CORE/PLAYER), затем остальные пачки; пачки независимы и могут идти параллельно,
но запись результатов — через per-batch md-файлы без конкурентной правки
общих файлов.

## 5. Результаты по пачкам

Все 23 пачки закрыты отчётами `reviews/B*.md` (снимок `HEAD 901cec5f` /
2027-01-01; отчёты read-only, метрики из `reports/reccmp/<T>.json` и
перепроверок `reccmp --nolib`/`datacmp`/`verexp`/`vtable` там, где они
выполнялись). В колонке «Находки» — число **уникальных** находок пачки
(`B/M/m/N`) по id в отчёте; общие для нескольких модулей находки считаются
один раз (в таблицах самих отчётов одна и та же находка может быть отнесена к
нескольким модулям, поэтому суммы по строкам модулей местами больше).

| Пачка | Модули (вердикт) | Находки (B/M/m/N) | Кратко | Отчёт |
|---|---|---:|---|---|
| B01 | ENGINE — FINDINGS | 0/4/3/2 | 99.023867% / 545/545 (34 raw / 30 eff < 100%); 15/15 vtables, datacmp 0, verexp пуст, structural clean; 4 MAJOR: пропущен bug-log `AddColor` 555→565 fallback, notes противоречат отчёту по `SERVER::Realize_Layers` 99.79%, deferred view/overlay-артефакты, дубли API-интерфейсов с type drift против `COMMON_H`. | [B01-ENGINE.md](../reviews/B01-ENGINE.md) |
| B02 | CORE — FINDINGS; MODULE_LOADER, Linker, TOUCH, PLAYER — CLOSED | 0/6/4/3 | CORE 98.88% / 114/114 (13 < 100), datacmp 76 vars / **1 issue** `g_eventNames`; 5 пропущенных bug-log CORE (IDF/leaks/statusmsg/compress) + открытый datacmp; PLAYER 0/0 структурно (decision 11); минусы notes у MODULE_LOADER/Linker. | [B02-CORE.md](../reviews/B02-CORE.md) |
| B03 | MENU, SPYGLASS — FINDINGS; Binokular, ITEM — CLOSED | 0/3/3/1 | MENU 99.891771% / 241/241 (3 < 100), datacmp 132/0, 14/14 vtables; SPYGLASS 18/18; MAJOR: пропущены bug-log SPYGLASS dtor/Init и MENU `SaveSurfaceAsTga`, запись #39 `ResolveApp` устарела/ошибочно классифицирована. | [B03-MENU.md](../reviews/B03-MENU.md) |
| B04 | STATUS, ISLAND, coordinator — FINDINGS | 1/5/4/1 | STATUS 99.965528% / 229/229 (2 < 100); ISLAND 40/40; coordinator 24/24; **BLOCKER** B04-B1: нет маркера 0x1001471d `__DllMainCRTStartup@12` при `function_count=229`; MAJOR: ResolveIni 93.19% закрываем формой ISLAND, 4 пропущенных bug-log (GetLog/IDF×2/dtor). | [B04-STATUS.md](../reviews/B04-STATUS.md) |
| B05 | TOWN — FINDINGS; twn_fontoms — CLOSED; CAMERA_FOLLOW — ACCEPTED WITH RESIDUES | 0/1/4/2 | TOWN 99.92% / 210/210 (3 < 100), 35 CRT LIBRARY без пары в full; twn_fontoms 36/36; CAMERA_FOLLOW 98.94% / 21/21 (2 доказанных residue); MAJOR только устаревшая/противоречивая сводка notes TOWN (93.51% vs 99.92%, 37 vs 3 остатка, 112 vs 111 datacmp). | [B05-TOWN.md](../reviews/B05-TOWN.md) |
| B06 | MAP — FINDINGS; Marker, Make_Light, MODEL — CLOSED | 0/5/4/1 | MAP 99.893722% / 199/199 (4 < 100), datacmp 197/0, 9/9 vtables; 3 пропущенных bug-log (IDF, FONT ctor/256-glyph, loaders capacity), write-only locals rule 2 и устаревшая «final» сводка notes (80.99% vs 99.89%); MAP entry 0x100128dc не помечен (MINOR). | [B06-MAP.md](../reviews/B06-MAP.md) |
| B07 | RANSACK, tacticlogic, TARGET — FINDINGS | 0/6/4/1 | RANSACK 99.873787% / 196/196 (2 < 100), tacticlogic 99.732766% / 38/38 (1), TARGET 99.499704% / 56/56 (3), datacmp 102/20/14 (0 issues); MAJOR: пропущенные bug-log Init/dtor, IDF, LoadShips/LoadNames, WORLD_DATA capacity, TARGET unchecked/dtor. | [B07-RANSACK.md](../reviews/B07-RANSACK.md) |
| B08 | Boarding, SQUAD_CONTROL, cam_twn — FINDINGS | 0/7/5/3 | Boarding 99.771392% / 115/115 (2 < 100), SQUAD_CONTROL 99.894707% / 84/84 (2), cam_twn 98.745110% eff / 21/21 (4 raw/3 eff); 6 MAJOR bug-log (IDF, dtor/uninit, failed Init, GetService NULL) + MAJOR codegen-мёртвые конструкции Boarding. | [B08-Boarding.md](../reviews/B08-Boarding.md) |
| B09 | NAVIGATOR, PLANE, sea, sea_sector — FINDINGS | 0/5/6/2 | NAVIGATOR 96.346148% / 97/97 (16 < 100), PLANE 43/43, sea 98.063380% / 24/24 (1), sea_sector 99.716553% / 14/14 (1); 5 пропущенных bug-log (NAVIGATOR dtor/ProcessMessage, PLANE m_command, sea GetCamera, sea_sector dtor). | [B09-NAVIGATOR.md](../reviews/B09-NAVIGATOR.md) |
| B10 | INTRODUCTION, INTRODUCTION_NEW, CinemaSun — FINDINGS; Cinema — ACCEPTED WITH RESIDUES | 0/6/3/1 | INTRODUCTION 99.891335% / 81/81 (2 < 100), INTRODUCTION_NEW 99.921962% / 78/78 (1), CinemaSun 99.844793% / 17/17 (1), Cinema 100% / 39/39; 6 MAJOR: 256-glyph OOB, vsprintf, GetFont bounds, sibling coverage #15/#89/#252–#254, CinemaSun uninit m_count, notes ResolveAt. | [B10-INTRODUCTION.md](../reviews/B10-INTRODUCTION.md) |
| B11 | SHIP, SAIL, CANNON — FINDINGS | 0/7/7/2 | SHIP 96.223783% eff / 59/59 (7 raw/6 eff), SAIL 99.992862% / 86/86 (1), CANNON 98.908463% / 70/70 (6); 6 пропущенных bug-log (SHIP IDF/GetLog, SAIL GetCamera, CANNON dtor/IDF/loaders) + CANNON_ENTITY partial-view; SAIL 5 LF-only файлов. | [B11-SHIP.md](../reviews/B11-SHIP.md) |
| B12 | nsea, shelf, land_sector, WaterTrail — FINDINGS; sky — ACCEPTED WITH RESIDUES | 0/9/5/2 | nsea 93.724272% / 69/69 (11 < 100), shelf 93.348680% / 13/13 (2), land_sector 98.535183% / 41/41 (7), WaterTrail 98.898165% / 48/48 (3), sky 99.336161% / 11/11 (1); 9 пропущенных bug-log (GetCamera, _API, dtor, IDF, loaders, m_coordinator). | [B12-nsea.md](../reviews/B12-nsea.md) |
| B13 | TOOLS_TACTIC, TOOLS_SHIPEDITOR, ACTION_EDITOR, DAMAGE — FINDINGS; TOOLS_LAUNCHER — ACCEPTED WITH RESIDUES | 0/15/8/3 | TOOLS_TACTIC 99.537183% / 41/41 (2), TOOLS_SHIPEDITOR 100% / 53/53, TOOLS_LAUNCHER 99.033876% / 13/13 (2), ACTION_EDITOR 99.858156% / 47/47 (1), DAMAGE 100% / 25/25; 15 MAJOR bug-log (IDF, переполнения, unchecked, индексы, div0). | [B13-TOOLS.md](../reviews/B13-TOOLS.md) |
| B14 | CHARACTER_EDITOR, QUEST_EDITOR, ADDRESS_MAKER, DIALOG_TERMINAL — FINDINGS; DIALOG_EDITOR — CLOSED | 0/10/7/2 | CHARACTER_EDITOR 99.815725% / 44/44 (1), QUEST_EDITOR 99.280565% / 49/49 (5), DIALOG_EDITOR 100% / 13/13, ADDRESS_MAKER 100% / 24/24, DIALOG_TERMINAL 99.497930% / 50/50 (4); 10 MAJOR bug-log (IDF, dtor, переполнения, GetCamera). | [B14-EDITORS.md](../reviews/B14-EDITORS.md) |
| B15 | ABORDAGE_LOADER, AlphaBlender, VideoCamera, MESSAGE_TERMINAL, DemoLogic — FINDINGS | 0/12/8/1 | ABORDAGE_LOADER 100% / 50/50, AlphaBlender 99.433102% / 37/37 (3), VideoCamera 99.778179% / 32/32 (2), MESSAGE_TERMINAL 100% / 20/20, DemoLogic 99.8% / 20/20 (1); 12 MAJOR bug-log (dtor/uninit, IDF, WORLD_DATA, GetCamera/GetTrack, realloc, OOM new PLAYER). | [B15-ABORDAGE.md](../reviews/B15-ABORDAGE.md) |
| B16 | XWINDOWS, WSPOPUP, WS_BACKGROUND, WS_BUTTON, WS_EDITSTRING — FINDINGS | 0/13/3/4 | XWINDOWS 98.420846% / 38/38 (2 < 100), WSPOPUP 100% / 39/39, WS_BACKGROUND 97.645429% / 19/19 (1), WS_BUTTON 100% / 16/16, WS_EDITSTRING 99.907407% / 18/18 (1); 13 MAJOR bug-log (IDF, unchecked, uninit, dtor, negative length, GetCamera, InitResources); startup-маркеры — MINOR. | [B16-WS.md](../reviews/B16-WS.md) |
| B17 | WS_HMENU, WS_LIST, WS_PROGRESS, WS_SLIDER, WS_SPIN, WS_VCHECK, WS_VRADIO — FINDINGS; WS_VMENU — ACCEPTED WITH RESIDUES | 0/9/4/2 | WS_HMENU 100% / 15/15, WS_LIST 100% / 18/18, WS_PROGRESS 100% / 16/16, WS_SLIDER 99.310484% eff / 19/19 (3 raw/2 eff), WS_SPIN 100% / 13/13, WS_VCHECK 100% / 13/13, WS_VMENU 100% / 13/13, WS_VRADIO 100% / 13/13; 8 bug-log MAJOR + MAJOR `WS_SLIDER::SetValue` UB (нет return при NULL owner). | [B17-WS2.md](../reviews/B17-WS2.md) |
| B18 | SUN, Rain — FINDINGS; CANCLOUDS, Tornado, Lightning — ACCEPTED WITH RESIDUES | 0/2/6/2 | CANCLOUDS 98.790036% / 10/10 (1), SUN 94.621823% / 13/13 (3), Rain 100% / 18/18, Tornado 100% / 27/27, Lightning 100% / 20/20; MAJOR: Rain Init возвращает -1 (truthy) без sea, SUN LoadWeatherIni бесконечный цикл на неизвестном ключе/пробеле; notes/sun неверны. | [B18-weather.md](../reviews/B18-weather.md) |
| B19 | FANTOMS, Smoke, SHADER, SKIP_TIME — FINDINGS; l_flare, Shadow — ACCEPTED WITH RESIDUES | 1/9/10/0 | FANTOMS 99.559582% / 42/42*, Smoke 99.266153% / 35/35 (2), l_flare 98.009619% / 17/17 (1), Shadow 100% / 10/10, SHADER 100% / 17/17, SKIP_TIME 99.993534% / 37/37 (1); **BLOCKER** B19-01: CRT 0x10005422 не LIBRARY → 42-я функция; 9 MAJOR (bug-log IDF/loaders/dtor/Execute/GetGameConfig/div0 + partial view SKIP_ENTITY). | [B19-ambient.md](../reviews/B19-ambient.md) |
| B20 | FIRE1, Fire2, FirePlace2 — FINDINGS; FIRE, Fire_Candle2, FOUNTAIN — CLOSED | 0/3/7/4 | FIRE 100% / 16/16, FIRE1 100% eff / 17/17 (1 raw 98.895%), Fire2 100% / 16/16, Fire_Candle2 100% / 18/18, FirePlace2 100% / 18/18, FOUNTAIN 100% / 23/23; MAJOR: Fire2 bug-log (Init/GetTrack), FIRE1 устаревшее/ложное объяснение остатка, FirePlace2 unchecked GetLight. | [B20-fire.md](../reviews/B20-fire.md) |
| B21 | Fakels_Group, Fish — FINDINGS; Fakel, Fakel2, Fly, animal — CLOSED | 0/2/7/0 | Все 6 модулей 100% (16/17/18/17/27/15), vtables 100%, datacmp 0 issues; MAJOR: Fakels_Group unchecked GetTrack/GetLight, Fish FISH_GROUP::Init игнорирует x/z (спавн у origin). | [B21-fakel.md](../reviews/B21-fakel.md) |
| B22 | zombi, MAN, drunkard, Blood, FALL — FINDINGS | 0/8/6/2 | zombi 99.060962% / 42/42 (5 < 100), MAN 98.996839% / 32/32 (1), drunkard 99.843301% / 28/28 (1), Blood 99.125085% / 19/19 (1), FALL 97.107692% / 15/15 (1); 8 MAJOR bug-log (IDF×3, Init/LoadActions/LoadAnimSet, sab/points/div0, `m_free &=`, FALL uninit/GetTrack). | [B22-characters.md](../reviews/B22-characters.md) |
| B23 | FORT_CANNON — FINDINGS; EXPLOSION — CLOSED; BALLISTIC, EXPLOSION_X, exp_piece, FORT, FLAG — ACCEPTED WITH RESIDUES | 0/1/9/0 | BALLISTIC 100% / 24/24, EXPLOSION 100% / 10/10, EXPLOSION_X 100% / 46/46, exp_piece 97.481032% / 15/15 (1), FORT 99.036982% / 21/21 (2), FORT_CANNON 98.701744% / 35/35 (4 raw/3 eff), FLAG 97.579694% / 24/24 (2); MAJOR: FORT_CANNON GET_SHOTS пишет через payload-указатель без проверки. | [B23-effects.md](../reviews/B23-effects.md) |

Итого по 23 отчётам: **2 BLOCKER / 148 MAJOR / 127 MINOR / 41 NOTE**
(318 уникальных записей находок; корневые причины вроде пропущенных
bug-log-записей IDF повторяются в разных пачках и здесь не дедуплицированы).
Сводный baseline-аудит всех 105 целей и расхождения с ним — в
`reviews/baseline-audits.md` (§2–§5) и §6.7 ниже.

## 6. Итоговая сводка

### 6.1 Статистика по 105 модулям

Классификация по вердиктам per-batch отчётов (`reviews/B*.md`, сводные
таблицы пачек; определение §2 D):

| Вердикт | Модулей | Комментарий |
|---|---:|---|
| CLOSED | 19 | MODULE_LOADER, Linker, TOUCH, PLAYER (структурно, decision 11), Binokular, ITEM, twn_fontoms, Marker, Make_Light, MODEL, DIALOG_EDITOR, FIRE, Fire_Candle2, FOUNTAIN, Fakel, Fakel2, Fly, animal, EXPLOSION. У части из них есть только MINOR/NOTE по notes/bug-log. |
| ACCEPTED WITH RESIDUES | 15 | CAMERA_FOLLOW, Cinema, sky, TOOLS_LAUNCHER, WS_VMENU, CANCLOUDS, Tornado, Lightning, l_flare, Shadow, BALLISTIC, EXPLOSION_X, exp_piece, FORT, FLAG. |
| FINDINGS | 71 | Все модули с хотя бы одним MAJOR/BLOCKER (включая 2 модуля с BLOCKER: STATUS и FANTOMS; формально приёмка по маркерам у них нарушена). |
| INVALID | 0 | Вердикт INVALID пачками не выставлялся; для STATUS/FANTOMS BLOCKER-находка требует исправления маркера и перезамера. |
| **Всего** | **105** | 104 DLL + `ENGINE.exe`; `PLAYER` — пустая цель, закрыта структурно. |

Примечание к расхождению с baseline: в `reviews/baseline-audits.md` §2
«closed targets = 50» — это **метрическое** закрытие (49 целей на
100.00% effective + `PLAYER`), тогда как вердикт ревью `CLOSED` (19) требует
ещё и отсутствия MAJOR/BLOCKER (в первую очередь пропущенных bug-log-записей
и замечаний к каталогу); 100%-точной цели с MAJOR-находкой получают
`FINDINGS`.

Текущая метрика проекта (`project_totals.py` по 105 каноническим
`reports/reccmp/<T>.json`; baseline-снимок ревью `reviews/baseline-audits.md`
§2 фиксировал 4632/4632, 99.361729%, 194 raw / 184 effective): 4627/4627
implemented, Accuracy = Progress = 99.362511%, raw sum 4597.326406 / effective
sum 4597.503399, 193 raw / 183 effective строк ниже 100%, 50 closed / 55 in
progress. Строки ниже 100% разобраны в per-batch таблицах `reviews/B*.md`
(источник — `reports/reccmp/<T>.json` и `notes/<T>.md`); крупнейшие остатки:
ENGINE 34 raw/30 eff, NAVIGATOR 16, nsea 11, SHIP 7/6, land_sector 7, CANNON 6,
zombi 5, QUEST_EDITOR 5 (все — см. таблицу §3 `reviews/baseline-audits.md`).

### 6.2 Полный перечень BLOCKER-находок

| ID | Модуль | Файл:строка | Суть и доказательство | Действие / статус |
|---|---|---|---|---|
| B04-B1 | STATUS | `reccmp/annotations/STATUS.cpp:3069`; `reports/reccmp/STATUS.json`; `notes/status.md:22-23` | В каноническом отчёте был row `0x1001471d __DllMainCRTStartup@12` (`type=1`, matching 1.0), `function_count=229`; в аннотациях не было маркера на `0x1001471d` (`ref_inventory` class=library, `ref/rea/ida/STATUS/asm/1001471D.asm` 157 B `DllEntryPoint`). Нарушение приёмки «каждая реальная функция имеет FUNCTION/LIBRARY/STUB». | **Закрыто:** добавлен `// LIBRARY: STATUS 0x1001471d SYMBOL` (`__DllMainCRTStartup@12`), отчёты перегенерированы (`function_count` 228, 228/228, 99.995246%), notes/INDEX синхронизированы. |
| B19-01 | FANTOMS | `reccmp/annotations/FANTOMS.cpp:91`; `reports/reccmp/FANTOMS.json`; `notes/fantoms.md` | `DllEntryPoint` `0x10005422` (157 B) в `reports/inventory/FANTOMS.json` — class=library; маркера LIBRARY не было (41 FUNCTION + 17 LIBRARY); row `0x10005422 __DllMainCRTStartup@12` `type=1` входил в `function_count=42`. | **Закрыто:** добавлен `// LIBRARY: FANTOMS 0x10005422 SYMBOL`, отчёты перегенерированы (`function_count` 41, 41/41, 99.548840%), notes синхронизированы. |

Тот же класс для MAP (`0x100128dc`), WS_BACKGROUND (`0x10002400`) и
WS_BUTTON (`0x10001d06`) также закрыт: `LIBRARY`-маркеры добавлены
(`MAP.cpp:2316`, `WS_BACKGROUND.cpp:50`, `WS_BUTTON.cpp:49`), `function_count`
198/18/15, отчёты и notes согласованы.

### 6.3 Полный перечень MAJOR-находок

Обозначения: «bug-log» — подтверждённый дефект оригинала, отсутствующий или
неполный в `docs/original-engine-bugs.md`; действие по умолчанию — добавить
фактическую запись с адресом/asm-доказательством/эффектом/«preserved verbatim»,
поведение исходника сохранить. Формулировки таблиц ниже — снимок находок ревью.
После remediation-батча (2027-01-01) все перечисленные MAJOR bug-log-находки
покрыты записями `docs/original-engine-bugs.md` (#390–#523, всего 522 записи
#1..#523 с намеренным пропуском retired #39; см. `reviews/BUGLOG-AUDIT.md`),
поведение сохранено, notes синхронизированы (`reviews/NOTES-A..E.md`). Правки
остаются uncommitted (git-индекс пуст) — проверка/коммит за владельцем.

#### B01 — ENGINE

| ID | Модуль | Файл:строка | Суть и доказательство | Действие |
|---|---|---|---|---|
| B01-F1 | ENGINE | `sd1_source/ENGINE/g05_bfont.cpp:137-158` (fallback :151-158) | `ENGINE_RENDER_CACHE::AddColor` (`0x40e3b0`): на 555 (`case 0x3E0`) fallback пакует `<<5`/`<<6` (как 565); `ref/rea/ida/ENGINE/asm/40E3B0.asm` 0x40e758/0x40e76a (main 0x40e70a/0x40e729 `shl 5`), Ghidra `40E3B0.c`; `notes/ENGINE.md:262-265` называет quirk, но в bug-log записи `AddColor`/`0x40e3b0` нет. | bug-log; открыто. |
| B01-F2 | ENGINE | `notes/ENGINE.md:3840,2031-2040`; `reports/reccmp/ENGINE.json` row `0x4205c0` | Notes утверждают «current report is 1.000000» / 100% без остатка, но row `SERVER::Realize_Layers` = `0.9978991597` (effective); diff — перестановка двух reload (`0x42099b mov eax,[ebp-0x28]` vs наш `0x4052f8` перед `mov edi,[ebp-0x2c]` 0x42098f/0x4052fb). | Исправить notes (99.79% raw/eff, описать остаток) или закрыть форму, перемерить; открыто. |
| B01-F3 | ENGINE | `ENGINE_SERVER_TYPES.h:833-902` vs `:1156-1210`; `g07_geometry.h:138-169`; `g09_layer.h:83-87`; `g10_render3d.h:87-91`; `g02_server.h:23-31`; `g02_server.cpp:32,100,444-445,460-461,574,1424` | Deferred reconstruction-артефакты: overlay `ENGINE_3D_RENDERER` с дырами `m_unk_0000[0x9C17C]`/`m_unk_9C180[...]` и дублирующими полями `ENGINE`, `CollisionQueryWorkspace` C-cast view поверх `g_collisionQuery`, raw-word union'ы `ENGINE_ENTITY`/`ENGINE_LAYER_NODE`, `ENGINE_ERROR_STRING` поверх `g_traceBuffer`/`g_traceLength`; `notes/ENGINE.md:3843` сам помечает «Deferred view cleanup»; критерий C запрещает view/raw-view без доказательства `ref`. | Свести к каноническим типам/полям без дыр либо оформить доказанное исключение и перемерить; открыто. |
| B01-F4 | ENGINE | `g01_api_base.h:21-1052`; `COMMON_H/vapi.h`, `service.h:189,191`, `api2d.h:14-15`, `sound_api.h:20`; `g06_api3.cpp:104-106,122,238`; `g06_api2.cpp:44-55`; `g06_api4.cpp:28-55` | Дублирующие зеркала API-интерфейсов расходятся типами с `COMMON_H`: `GetInstanceDistance(dword)` vs `(dword,float)` (латентный stack imbalance, внешних вызовов нет), `GetBounds(float,float,float)` vs `(dword,float*,float*)` с reinterpret-мостами, `DrawSpriteBlend`/`Projected` (6 args/`dword` vs 0 args/`RECT*`), `SetSoundParams` 6 dwords vs `CVECTOR,CVECTOR`, `PlayMusic` `void*` vs `dword`; `plan.md` decision 12 требует общих интерфейсов. | Унифицировать интерфейсы, убрать reinterpret-мосты, последовательно пересобрать зависимые цели; открыто. |

#### B02 — CORE

| ID | Модуль | Файл:строка | Суть и доказательство | Действие |
|---|---|---|---|---|
| CORE-01 | CORE | `c_idf.cpp:167-201,204-245,247-293` | IDF `Open`/`LoadIndex`/`LoadRecord`/`~IDF`: утечки handle/памяти на ошибках, `CloseHandle(-1)`, cache-hit не пишет `m_currentRecord`, неограниченный `strcpy(m_filename)`; `ref/rea/ida/CORE/asm/1000D8B0,1000D840,1000D9E0,1000DAB0.asm`. | bug-log — **закрыто в рабочем дереве #390**; открыто для проверки/коммита. |
| CORE-02 | CORE | `i_save.cpp:223-251,13-39` | `SaveDialogFiles` — два `FindFirstFileA` без `FindClose` (ref `1000BE30.asm`); `WriteChunk` при `GetFileSize==-1` возвращает 0 без `CloseHandle`, `ReadFile` не проверен (ref `1000AEB0.asm` 0x1000af0d..af1f). | bug-log — **закрыто #391**; проверка/коммит. |
| CORE-03 | CORE | `d_player.cpp:283-297` | `PLAYER::LoadRecord` читает неинициализированный `rankXp` при `m_rankNum <= -1`; `ref 1000E6A0.asm` 0x1000e71c mov [arg_0],0BB8h, 0x1000e7c3 test edi,edi/jle, 0x1000e7fb mov [ebx+84h],ebp (аналог #191/#23). | bug-log — **закрыто #392**; проверка/коммит. |
| CORE-04 | CORE | `f_lcore.cpp:234-251` | `LCORE::SetStatusMessage`: после clear `flags&1` проваливается в `strcpy(m_pendingMessage,text)` без null/empty-check и повторно пишет flags/timer; `ref 10004270.asm` 0x100042d0..e2 → 0x100042f4 repne scasb/rep movsd, 0x1000432e..34. | bug-log — **закрыто #393**; проверка/коммит. |
| CORE-05 | CORE | `i_save.cpp:113-144,174-203` | `CORE_CompressFile` читает `cursor[k+1]`/`cursor[j+1]` за `malloc(size)`; `CORE_DecompressFile` без границ и с `outSize+16` overflow; `ref 1000C000.asm` 0x1000c128, `1000C210.asm` 0x1000c2cf/0x1000c30d-397. | bug-log — **закрыто #394**; проверка/коммит. |
| CORE-06 | CORE | `reports/reccmp/CORE.json`; `notes/core.md:36-37,82` | Живой `reccmp-datacmp --target CORE --all` (проверено повторно 2027-01-01): `Variables: 76. Issues: 1`, `g_eventNames` DIFF индексы 21..26 (`street/tavern/store/shipyard/townhall/fort`), exit 1; notes в верхних разделах всё ещё заявляют 0 issues / 168/133/460/462 переменных. Приёмка требует datacmp 0. | Исправить данные/каталог `g_eventNames` и актуализировать notes; открыто. |

#### B03 — MENU, SPYGLASS

| ID | Модуль | Файл:строка | Суть и доказательство | Действие |
|---|---|---|---|---|
| B03-F1 | SPYGLASS | `SPYGLASS.cpp:9-27`; `SPYGLASS.h:19-24` | `Init` возвращает 0 до записи `m_viewId=-1` (`ref 100011E0.asm` early returns 0x100011ff/0x10001231, store на 0x10001278); деструктор `10001180.asm` 0x10001185/91 разыменовывает `m_api`, 0x1000119f читает неинициализированный `+0x160`; ENGINE `g09_layer.cpp:636-639` удаляет сущность при `Init==0`. В bug-log 0 записей SPYGLASS. | bug-log; открыто. |
| B03-F2 | MENU | `ui_helpers.cpp:320-372` | `SaveSurfaceAsTga`: `ref 10012320.asm` 0x100123f1 `mov ecx,offset sub_10012490; test; jnz` всегда идёт в конверсию (`sub_10012490` — thunk `IsScreenFlipped`), ветка `memcpy` мертва; при отказе `LockSprite` 0x100123a6-a8 прыгает в эпилог 0x10012487 без `fclose` (утечка FILE/обрезанный TGA). Записан только ENGINE #68. | bug-log; открыто. |
| B03-F3 | MENU | `docs/original-engine-bugs.md:735-746`; `notes/menu.md:92,292-322` | Запись #39 (`MenuPath::ResolveApp` возвращает `const char*` и «утекает» EAX) устарела/ошибочна: текущий символ `void LOCALIZED_PATH::ResolveApp(?ResolveApp@LOCALIZED_PATH@@QAEXPBDPAD@Z)`, все ref-вызовы игнорируют EAX (напр. `1000F410.asm` 0x1000f450 call, 0x1000f455 xor esi,esi); это reconstruction-остаток, а не баг движка. | Исправить/снять #39 и notes как ошибочную классификацию; открыто. |

#### B04 — STATUS, ISLAND, coordinator

| ID | Модуль | Файл:строка | Суть и доказательство | Действие |
|---|---|---|---|---|
| B04-M1 | STATUS | `u_path.cpp:84-125`; `ISLAND/b_path.cpp:87-127`; `notes/status.md:198-229` | `LOCALIZED_PATH::ResolveIni` (93.19%): notes называют это неустранимым VC6 tie, но `ref/rea/ida/STATUS/asm/10010090.asm` и `ISLAND/asm/10001300.asm` после нормализации адресов/строк совпадают 139/139 инструкций; ISLAND закрыт 100% формой с `ExtractIniToken` (`b_path.cpp:87-101`). | Портировать чистую форму из ISLAND, пересобрать/перемерить; открыто. |
| B04-M2 | STATUS | `s_status.cpp:47,52` | `STATUS::Init` вызывает `api->GetLog()` до `if (!api)`; `ref 10004500.asm` 0x10004528 `call [eax+30h]` до 0x10004540 `test esi,esi`. | bug-log; открыто. |
| B04-M3 | STATUS | `a_idf.cpp:25-70` | `IDF::Open`/`LoadIndex`: возвраты 0 без `CloseHandle`/free при ошибках, неограниченный `strcpy`; `ref 100011A0.asm` возвраты 0x10001206/0x10001216, `100012D0.asm` 0x10001313/0x1000132e. | bug-log; открыто. |
| B04-M4 | ISLAND | `d_idf.cpp:34-99` | IDf `Open`/`LoadIndex` те же дефекты; `ref 10002A20.asm` возвраты 0x10002a82/0x10002a94, 0x10002a99 inline strcpy; `10002B50.asm` возврат 0x10002bad без free `m_offsets`. | bug-log; открыто. |
| B04-M5 | coordinator | `COMMON_H/coordinator.h:26-30`; `coordinator.cpp:38-68` | Деструктор вызывает `m_service->RemoveLight`/`m_api->SetWatcher` без проверок; ctor не инициализирует, `Init` пишет `m_api` до null-check и оставляет `m_service=0`/мусор; `ref 10001080.asm` 0x10001083 mov ecx,[esi+8Ch]/0x10001096 call [eax+9Ch], `10001180.asm` возврат 0 на 0x100011bb; ENGINE `g09_layer.cpp:636-638` удаляет при отказе Init. | bug-log; открыто. |

#### B05 — TOWN

| ID | Модуль | Файл:строка | Суть и доказательство | Действие |
|---|---|---|---|---|
| B05-F01 | TOWN | `notes/town.md:49-91,177-245,1644-1645,6-11`; `reports/reccmp/TOWN.json` | Верхние «current/final» блоки описывают 93.51%, 173/210, 37 < 100/25 < 70, datacmp 112, 19 TUs, GenerateGoods 95.57%; фактически `99.920157%`, 207/210 exact, 3 строки < 100, live datacmp 111/0, toolchain 20 module objects, GenerateGoods 94.2788%. | Обновить notes текущими значениями; открыто. |

#### B06 — MAP

| ID | Модуль | Файл:строка | Суть и доказательство | Действие |
|---|---|---|---|---|
| B06-F01 | MAP | `8_idf_world.cpp:20-125`; `10_cmainmap1.cpp:7-20` | IDF-копия MAP: leaks/`CloseHandle(-1)`/negative index/cache-hit без `m_currentRecord`; `ref 10001190.asm` early returns 0x100011bc/0x100011f2/0x10001204, `100012C0.asm`, `10001390.asm` signed `jl` (0x100013af..bd), cache без записи `+221A4h`, `10001120/10001260.asm` `CloseHandle` без `-1`. | bug-log; открыто. |
| B06-F02 | MAP | `4_font.cpp:21-53,55-110`; `COMMON_H/font.h:9,38` | `FONT::FONT` дереф `m_api` до null-check (`ref 1000FC50.asm` 0x1000fc73 до cmp 0x1000fc8d); `~FONT` читает мусор/вызывает `m_api2d` без проверок (`1000FD40.asm`); `GetFont` цикл `ch<256` пишет `glyphs[ch]` при `FONT_GLYPH_COUNT=251` (`1000FDC0.asm` cmp eax,100h, stride 0xD0C), `m_fonts[index]` без cap 196. | bug-log; открыто. |
| B06-F03 | MAP | `10_cmainmap1.cpp:365-435,449-466`; `8b_worlddata.cpp:33-245` | `LoadIslands`/`LoadAnchors` и `WORLD_DATA::Load*` без проверки ёмкостей (64/10/`WORLD_*`), `strcpy`/`sscanf` без NULL-проверок; `ref 100033B0.asm`/`100037E0.asm` (0x1000386d sscanf, условие только `[edi+321E8h]`), строки `WORLD_DATA::*` 100%; #313 MAP не перечисляет. | bug-log / расширить #313; открыто. |
| B06-F04 | MAP | `10_cmainmap4.cpp:111,120,157`; `10_cmainmap5.cpp:438,478`; `10_cmainmap6.cpp:180`; `10_cmainmap3.cpp:377-385` | Write-only locals `argument`, `sourceText`, `initial`, `roll` + пустой цикл `rand()` — dead stores для codegen; `ref 10007980.asm` 0x10007a20/22, `10009270.asm` 0x100092f1, `10009480.asm` 0x10009523, `10005640.asm` 0x1000590e/13, `100048B0.asm` 0x10004bae..be0; rule 2 исключение не задокументировано (scanner candidate=0). | Оформить исключение с asm-доказательством или переписать чисто; открыто. |
| B06-F05 | MAP | `notes/map.md:2030-2066,2173-2257,2268,1986-1988,2053,2058-2064` | «Final analysis build» блоки дают 80.99%/80.18%, 197/199, 84 строки < 100, 8 vtables, 667 GLOBAL, datacmp 667, cflags без `/Gy`, parity 0x1903a; текущий отчёт: 99.893722%, 199/199, 195/199 exact, 4 строки < 100, 9/9 vtables, datacmp 197, 197 GLOBAL+553 STRING, targets.json с `/Gy`, parity 0x1912a. | Обновить notes, убрать устаревшую 84-строчную таблицу; открыто. |

#### B07 — RANSACK, tacticlogic, TARGET

| ID | Модуль | Файл:строка | Суть и доказательство | Действие |
|---|---|---|---|---|
| B07-F01 | RANSACK | `i_entity.cpp:29-45,49-50,91,102` | `RansackEntity::Init` не проверяет `GetGameConfig()` и сразу deref `g_gameInfo->language`; `g_api` становится NULL при `Init(NULL)`, деструктор зовёт `g_api->RemoveCamera`; `ref 10002410.asm` 0x1000241e..27/0x1000242f..3b (g_api=0), 0x100025c4/0x100025d1/0x10002616..20; `10002340.asm` 0x100023eb..fa без test. | bug-log; открыто. |
| B07-F02 | RANSACK, tacticlogic, TARGET | `RANSACK/a_idf.cpp:31-93`; `tacticlogic/idf.cpp:37-100`; `TARGET/c_idf.cpp:34-98` | IDF `Open`/`LoadIndex`/`Close`: утечки/`CloseHandle(-1)`/повторный Open; `ref` RANSACK 10001140/10001210/10001270, tacticlogic 100014E0/100015B0/10001610 (0x10001538 ReadFile fail → retn без Close; 0x10001640 malloc fail без free), TARGET 100018C0/10001990/100019F0; записей для этих трёх модулей нет. | Расширить #81/#222/#373 или отдельные записи; открыто. |
| B07-F03 | tacticlogic | `tacticlogic.cpp:468-470,513-515,401-442` | `LoadShips` вызывает `SetTables` через NULL `new PLAYER` до null-check (`ref 10002D70.asm` 0x10002dca ??2, 0x10002dd2 test/jz 0x10002ddf, 0x10002df0 SetTables с ecx=0, затем test); `LoadNames` копирует `recordCount` без cap (`10002C30.asm` 0x10002c6d..d1). | bug-log; открыто. |
| B07-F04 | RANSACK | `b_data.cpp:44-293` | 7 `WORLD_DATA::Load*` индексируют массивы без проверки capacity, `LoadOfficers` memset до `FindField`; ref asm `10004D30`, `10005490`, `100057F0`, `10005970`, `10005CF0`, `10005EC0`, `10006100` (loop без cmp 64 и т.д.); #313 RANSACK не перечисляет. | Расширить #313 / отдельная запись; открыто. |
| B07-F05 | TARGET | `g_ui.cpp:228-229`; `f_target.cpp:224-226` | `TARGET::Realize` deref `GetEntity(hitId)` (`m_owner`) без test; `UpdateGeometry` deref `GetCamera(0)` до чтения `m_rect`; `ref 10004530.asm` 0x10004bde call [eax+0A0h], 0x10004be4 mov esi,[eax+50h] без test; `10004030.asm` 0x10004050 call [eax+12Ch], 0x10004056 fild [eax+34h]. | bug-log; открыто. |
| B07-F06 | TARGET | `h_misc.cpp:4-13`; `TARGET.h:149`; `f_target.cpp:36-45,167` | Деструктор `m_api->SetWatcher`/`delete m_path` после failed Init (`m_path` не инициализирован, `m_api==NULL`); `ref 10003630.asm` ctor не пишет `+1C70` (0x1000366c/72 только vptr/1F98), `10003850.asm` ранние возвраты 0x1000386b/0x10003899, `100037F0.asm` dtor 0x10003813/0x1000381f/0x10003829..3b. | bug-log; открыто. |

#### B08 — Boarding, SQUAD_CONTROL, cam_twn

| ID | Модуль | Файл:строка | Суть и доказательство | Действие |
|---|---|---|---|---|
| B08-Boarding-M1 | Boarding | `g_idf.cpp:26-39,52-65,67-91,103-113` | IDF-копия Boarding: Open/LoadIndex leaks, dangling `m_keys`/`m_offsets`, `CloseHandle(-1)`, cache-hit без `m_currentRecord`; `ref 10005580.asm` возвраты 0x100055c0/0x100055d0, `10005680.asm` 0x1000568e/a1/b8/c3/d3/de, `10005790.asm` cache 0x10005833..77 vs miss запись 0x100058be. | bug-log; открыто. |
| B08-Boarding-M2 | Boarding | `b_actor.cpp:511-513`; `f_loading.cpp:284,290,415` | Codegen-only мёртвые конструкции: `if (eventFlags) return; return;` и недостижимые `return` после `throw`; `notes/boarding.md:121-125,60-62,80-83` подтверждают искусственность; rule 2 / критерий C запрещают хак ради очков. | Убрать мёртвый код и принять возможное снижение строки как residue или оформить явное решение/исключение; открыто. |
| B08-SQUAD_CONTROL-M1 | SQUAD_CONTROL | `e_entity.cpp:332-336,687-688,43-44` | `m_playerShip` deref до null-check в ProcessMessage case 19 и Realize; Init не проверяет `MSG_CORE_GET_PLAYER`; `ref 10004570.asm` 0x10004645/0x10004657/0x10004665, `100053D0.asm` 0x100054b3/0x100054bc, `10003ED0.asm` 0x10003fc7/0x10003fd0. | bug-log; открыто. |
| B08-SQUAD_CONTROL-M2 | SQUAD_CONTROL | `f_shipdata.cpp:6-16,18-47`; `d_shipinfo.cpp:6-10`; `e_action.cpp:77-81` | Деструктор читает неинициализированные `m_font`/`m_api` 256 записей `SQC_SHIP_DATA` и `SQC_SHIP_INFO`/`SQC_COMMAND`; `ref 10003E70.asm` цикл 256 (0x10003e91..ea), `10002AB0.asm` 0x10002ab0/08/aba, `100021D0.asm`, `10001410.asm`. | bug-log; открыто. |
| B08-SQUAD_CONTROL-M3 | SQUAD_CONTROL | `e_entity.cpp:51-55,121-128` | Откат Init после создания marker и подписок: 4 `SetEvent` + `SetWatcher` + `CreateEntityDefault("marker")`; при отказе `GetGameConfig`/`new LOCALIZED_PATH` возврат 0 без cleanup; `ref 10003ED0.asm` 0x1000400f..59, 0x1000405f..6d, 0x1000438d..a6, 0x100043b4..c1 → 0x10004552. | bug-log; открыто. |
| B08-SQUAD_CONTROL-M4 | SQUAD_CONTROL | `f_shipdata.cpp:121-174`; `h_idf.cpp:21-23,35-38,84-95` | `SQC_SHIP_DATA::Draw` non-void fallthrough без return (`ref 100030A0.asm` 0x100030b8/0x100030bd jz 0x1000328D, EAX=0); `CloseHandle(-1)` и cache-hit без `m_currentRecord` в IDF (`ref 100038E0.asm` 0x10003933..c7 vs miss 0x10003a0e); #222 неполон. | bug-log + расширить #222; открыто. |
| B08-cam_twn-M1 | cam_twn | `b_cam_twn.cpp:54-55,248,271,311,340,529-537` | `Init` не проверяет `GetService(2/3)` (m_renderService/m_soundService) и возвращает 1; последующие вызовы дереф NULL; `ref 10001180.asm` 0x100011e8/0x100011ee, 0x10001211 без test, до 0x1000141d mov eax,1; #375–#379 этот дефект не покрывают. | bug-log; открыто. |

#### B09 — NAVIGATOR, PLANE, sea, sea_sector

| ID | Модуль | Файл:строка | Суть и доказательство | Действие |
|---|---|---|---|---|
| B09-M1 | NAVIGATOR | `z_misc.cpp:4-10`; `d_map.cpp:7-13`; `e_entity.cpp:27-42,195-228,524` | Деструктор после неудачного Init дереф NULL/мусорные `m_api`/`m_renderService`/`m_mapTextureId`/`m_font`; `ref 10001A50.asm` 0x10001a55/0x10001a61/0x10001a6f/0x10001a79/0x10001a85 без проверок; ENGINE `g09_layer.cpp:636-639`. | bug-log; открыто. |
| B09-M2 | NAVIGATOR | `e_entity.cpp:43,1250-1273`; `CORE/h_lcore.cpp:91-92,106-107` | `g_keyTable` (результат `MSG_CORE_GET_CONTROLS`) и `m_ui.m_currentShip` используются без NULL-check; `ref 10001AD0.asm` (mov dword_10017AA8,eax без test) и `10007470.asm` lines 72-75/105-107/128-133; аналог MAN #257. | bug-log; открыто. |
| B09-M3 | PLANE | `PLANE.h:103`; `c_plane.cpp:28-139,817,848,875,898-901,908`; `a_base.cpp:5-12` | `m_command` (`+0x33A8`) не инициализируется ctor/Init; `ref 10001740.asm` new 34A4 без zero, `10001770.asm` rep stosd только 0xC00 dword записей/поля, `10003150.asm` читает `[esi+33A8h]`; #132 покрывает только cannons/ammo. | bug-log; открыто. |
| B09-M4 | sea | `SEA.cpp:534-539` | `SEA::Realize` deref `GetCamera(viewportId)` (`view->m_fov`) до проверки; `ref 100015C0.asm` 0x100015fd call [eax+12Ch], 0x10001603 fld [eax+10h] без test (поздняя проверка 0x100017ca). | bug-log; открыто. |
| B09-M5 | sea_sector | `SEA_SECTOR.cpp:14-30,9-12` | Деструктор дереф `m_api` (NULL после `Init(NULL)` или без Init); `ref 10001080.asm` 0x10001086 mov ecx,[esi+84h], 0x10001097 mov edi,[ecx] без test; `10001180.asm` 0x10001191/93/99; ENGINE `g09_layer.cpp:636-639`. | bug-log; открыто. |

#### B10 — INTRODUCTION, INTRODUCTION_NEW, CinemaSun

| ID | Модуль | Файл:строка | Суть и доказательство | Действие |
|---|---|---|---|---|
| B10-M1 | INTRODUCTION, INTRODUCTION_NEW | `INTRODUCTION/g_font.cpp:128-138`; `INTRODUCTION_NEW/g_font.cpp:128-135`; `COMMON_H/font.h:9,38` | `GetFont` цикл charCode<256 пишет `glyphs[ch].cx` при `FONT_GLYPH_COUNT=251` (OOB в wrap/следующую запись, для 195 — `FONT_TAIL`); `ref 10005A20.asm` lines 157-178 cmp eax,100h, `10005B60.asm` lines 157-176/181-182. | bug-log (оба модуля); открыто. |
| B10-M2 | INTRODUCTION, INTRODUCTION_NEW | `INTRODUCTION/i_drawtext.cpp:32,38`; `INTRODUCTION_NEW/i_drawtext.cpp:32,38` | `IntroDrawText`: неограниченный `vsprintf` в стековый `formattedText[2048]`, без проверки fmt/font; `ref 10005C80.asm` lines 6-20 sub esp,884h/vsprintf, `10005DC0.asm` lines 6-20. | bug-log (оба); открыто. |
| B10-M3 | INTRODUCTION, INTRODUCTION_NEW | `INTRODUCTION/g_font.cpp:95,100-101,105-118,156-186`; `INTRODUCTION_NEW/g_font.cpp:95,100-101,105-122,153-183` | Нет проверки `fontIndex < FONT_CAPACITY` (196) и `m_fontCount`; неограниченные `strcpy`/`sscanf` имён в `char[256]`; `MeasureText`/`MeasureFont` индексируют `m_fonts[-1]` при `INVALID_FONT`; `ref 10005A20/10005B60.asm`. | bug-log; открыто. |
| B10-M4 | INTRODUCTION, INTRODUCTION_NEW | `INTRODUCTION/a_intro.cpp:32-38,50-54,66,77`; `INTRODUCTION/h_util.cpp:97-124,185-195`; `INTRODUCTION_NEW/a_intro.cpp:99`; `INTRODUCTION_NEW/e_textbox.cpp:54-147` | Sibling-покрытие уже записанных багов: #15 не включает INTRODUCTION_NEW (`10004520.asm`/`e_textbox.cpp:54-147`), #252 не включает INTRODUCTION (`10001110.asm` 0x1000115f/6c), #253 не включает INTRODUCTION (`100010A0.asm`), #254 не включает INTRODUCTION (`0x100067e0/0x100068e0/0x10006870`), #89 не включает INTRODUCTION_NEW (`10001120.asm` 0x100014b7 call без test). | Расширить #15/#89/#252/#253/#254; открыто. |
| B10-M5 | CinemaSun | `CINEMASUN.cpp:41-55,270-511`; `notes/cinemasun.md:147` | При отсутствии/неоткрытии `weather.ini` `m_count` остаётся неинициализированным; `ref 10001070.asm` Init не пишет `+7338h`; `100019F0.asm` lines 424-428 `CreateFileA fail jz loc_10002B05`, запись `mov [ebx+7338h],ebp` только на 0x10002af9. Дальше ProcessMessage читает `m_count - 1`/`m_presets[index]`. | bug-log / расширить #106/#107; открыто. |
| B10-M6 | INTRODUCTION | `notes/introduction.md:190-203`; `f_path.cpp:127-190`; `reports/reccmp/INTRODUCTION.json` | Notes утверждают guard `if (source)`, 96.63%, класс `INTRO_PATH::ResolveAt`; в дереве безусловный `strcpy(source, Destination)` (`f_path.cpp:189`), `LOCALIZED_PATH::ResolveAt` 97.285068% (row 0x10005000 = 0.9728506787), #389 уже применён; `ref 10005000.asm` 0x1000520f/0x1000523b..62. | Обновить notes (убрать устаревший guard/числа/имена); открыто. |

#### B11 — SHIP, SAIL, CANNON

| ID | Модуль | Файл:строка | Суть и доказательство | Действие |
|---|---|---|---|---|
| SHIP-01 | SHIP | `a_core.cpp:133-244`; `z_vec.cpp:40-53`; `c_ship.cpp:887-892` | IDF-копия SHIP: leaks/`CloseHandle(-1)`/negative index/cache-hit без `m_currentRecord`/unbounded strcpy; `UpdateSails` открывает `m_idf` и не вызывает Close; `ref 100030C0.asm` fail returns 0x10003122/0x10003134..36, `10003190.asm` CloseHandle(-1) 0x1000319c/a1, `100031F0.asm` 0x10003225/3b/4d, `100032C0.asm` 0x100032e2..33, 0x10003363 cache, `1000D7E0.asm` 0x1000d801 virtual Open без Close. | bug-log / расширить #170; открыто. |
| SHIP-02 | SHIP | `c_ship.cpp:24-29` | `SHIP::Init` вызывает `api->GetLog()` до `if (!api)`; `ref 10003BC0.asm` 0x10003bd7/3bd9 call [eax+30h] до 0x10003be5 cmp edi,ebx. | bug-log; открыто. |
| SAIL-01 | SAIL | `a_sail.cpp:633-637` | `SAIL::Realize` deref `GetCamera(0)` без проверки (`view->m_vecA.z/x/width/m_tan`); `ref 10001AC0.asm` 0x10001b23..2d call [eax+12Ch], 0x10001b33 fld [eax+20h], 0x10001b3c fld [eax+18h] без test; также unchecked `pData` в ProcessMessage (`a_sail.cpp:405-409`, 10001510.asm 0x10001513..20). | bug-log; открыто. |
| CANNON-01 | CANNON | `CANNON.h:141-164,189-244`; `c_cannon.cpp:41-63`; `d_actions.cpp:374-431,738-789` | `~CANNON` вызывает `UnloadCannons()` на неинициализированном `m_ship` после failed Init; `ref 10001150.asm` CreateEntity без init `m_ship`, `100011A0.asm` dtor 0x100011ab call 10003C30, `10001200.asm` early returns 0x10001226/68/93/b1 до записи полей. | bug-log; открыто. |
| CANNON-02 | CANNON | `a_idf.cpp:71-151` | #170 покрывает только Open; также `LoadIndex` leak `m_offsets` (`ref 10006960.asm` 0x10006990/ab), `LoadRecord` negative index/cache (`10006A30.asm` 0x10006a52 jl, 0x10006a92 cache, 0x10006ac9 miss write), `Close`/`~IDF` `CloseHandle(-1)` (`100067C0.asm` 0x100067d2, `10006830.asm` 0x10006851). | Расширить #170; открыто. |
| CANNON-03 | CANNON | `b_world.cpp:43-250` | 7 `WORLD_DATA::Load*` заполняют фиксированные массивы без проверки capacity (`world_data.h:7-13`); #313 CANNON не перечисляет; все строки 100% в отчёте. | Расширить #313 / отдельная запись; открыто. |
| CANNON-04 | CANNON | `CANNON.h:60-97`; `c_cannon.cpp:351,404,421`; `d_actions.cpp:80,113,307,467,512,698`; `e_fire.cpp:225,232,239,297,327,337,381,427,476` | Reconstruction-артефакт `CANNON_ENTITY` — частичная view-копия `Entity`/`GAME_ENTITY` с raw-padding и неканоническими именами (`m_flags` +0x40 byte vs `m_categoryFlags`, `m_ship` +0x50 vs `m_owner`, `m_axisX/Y/Z` +0x104.. vs `m_angles`, `m_pitch/yaw/roll` +0x14C.. vs `m_dir`, `m_posX/Y/Z` +0x140.. vs `m_pos`), C-casts; `CANNON_TARGET_RECORD` с `pad_008[0x100]`. AGENTS требует удаления partial/view structs и duplicate type mirrors; в SHIP/SAIL аналогичные view уже удалены. | Заменить на канонический `GAME_ENTITY`/типы (или документированный shared view) и перемерить; открыто. |

#### B12 — nsea, shelf, land_sector, WaterTrail

| ID | Модуль | Файл:строка | Суть и доказательство | Действие |
|---|---|---|---|---|
| B12-M01 | nsea | `b_nsea.cpp:157-161` | `NSEA::Realize` deref `GetCamera(0)` (`view->m_height`) без проверки; `ref 10001900.asm` 0x10001911 call [eax+12Ch], 0x10001917 fild [eax+58h] без test; #128/#129 только другие дефекты. | bug-log; открыто. |
| B12-M02 | shelf | `SHELF.cpp:117-118,125,141,206-207` | `SHELF::Realize` deref `GetCamera(0)` (`cameraView->m_vecA/B`) без null-check; `ref 10001310.asm` 0x10001324 call [eax+12Ch], 0x1000132c mov ebp,eax, 0x10001338 mov edx,[ebp+18h] без test; записей shelf в bug-log нет. | bug-log; открыто. |
| B12-M03 | land_sector | `c_entity.cpp:32,36` | `Init` вызывает `((VAPI*)_API)->GetLog()` до `if (!_API)`; `ref 10001B20.asm` 0x10001b46 call [eax+30h] до 0x10001b5e cmp ebx,edi / 0x10001b60 jz. | bug-log; открыто. |
| B12-M04 | land_sector | `c_entity.cpp:18-28`; `LAND_SECTOR.h:231-239`; `c_entity.cpp:36-51,87-92` | Деструктор использует неинициализированные `m_alphaBlenderId`/`m_effectIdA/B`/`m_renderService` после failed Init; `ref 10001A10.asm` ctor пишет только vptr/+98h/popup, `10001A80.asm` dtor 0x10001a84/1aa4/1abd/1ad6, `10001B20.asm` early returns 0x10001b8d/bb8/c0c. | bug-log; открыто. |
| B12-M05 | land_sector | `b_idf.cpp:19-145` | IDF: Open/LoadIndex leaks, `CloseHandle(-1)`, unbounded strcpy, negative index/cache-hit m_currentRecord; `ref 10001540.asm` 0x1000159e/15b0/15c4..e0, `10001670.asm` 0x1000169f..ce, `10001610.asm`, `10001450/100014D0.asm` cmp/-1, `10001740.asm` 0x10001762 jl/17ac/17e3..27 vs 0x1000186e. | bug-log; открыто. |
| B12-M06 | land_sector | `d_loaders.cpp:646-664,681-704` | `LoadGoodsWeight` пишет `m_types/m_weights[recordIndex]` без cap 128 и `FindField` без NULL → `sscanf`; `CheckModelType` `strlen(FindField)`/strcpy без null/размера; `ref 10005290.asm` 0x100052c0..da, цикл 0x10005317..8e без cmp esi,80h, 0x10005331..5e sscanf; `10005050.asm`; #356 не покрывает. | bug-log; открыто. |
| B12-M07 | land_sector | `d_loaders.cpp:304-309,325,344,542-543` | `LoadLocation` deref unchecked `locationModel->m_id` (после `if (locationModel)`), `m_owner`, `alphaBlender`/`myPlayer`; `ref/rea/ghidra/land_sector/asm/10003FF0.asm` 0x10004111/117/11e jz 0x10004277, fire-loop 0x10004277..d1 `mov esi,[esi+4]`, coordinator 0x10004206/213..16 `[ebx+50h]`/`[eax+0xec]`. | bug-log (проверить alphaBlender/myPlayer); открыто. |
| B12-M08 | WaterTrail | `WATER_TRAIL.h:251-263`; `e_entity.cpp:36-38,117-121` | `m_coordinator` не инициализируется ctor; Init пишет только внутри `if (coordId >= 0)`, Realize проверяет `if (m_coordinator)` и вызывает виртуальные методы через мусор; `ref 10003140.asm` ctor без `[esi+160h]`, `10003240.asm` 0x10003297 test/jl, запись 0x100032AA пропускается, `100034D0.asm` 0x10003551/5f test; #131 только ship/emitter. | bug-log; открыто. |
| B12-M09 | WaterTrail | `e_entity.cpp:105-109` | `WATER_TRAIL::Realize` deref `GetCamera(viewId)` (`view->m_vecA.z/x/width/tan`) без проверки; `ref 100034D0.asm` 0x1000350c call [edx+12Ch], 0x10003512 fld [eax+20h] без test. | bug-log; открыто. |

#### B13 — TOOLS_TACTIC, TOOLS_SHIPEDITOR, ACTION_EDITOR, DAMAGE

| ID | Модуль | Файл:строка | Суть и доказательство | Действие |
|---|---|---|---|---|
| B13-01 | TOOLS_TACTIC | `c_idf.cpp:20-136` | IDF bugs (Open/Close/LoadIndex/LoadRecord/`~IDF`); `ref 10001C00.asm` early return 0x10001c62/1c74, `10001C79..ca0` rep movs filename, `10001CD0.asm` 0x10001cd6..ce1 CloseHandle без `-1`, `10001D30.asm` 0x10001d7b..d8e malloc fail без free, `10001E00.asm` 0x10001e22 jl/1e6c. | bug-log; открыто. |
| B13-02 | TOOLS_TACTIC | `d_entity.cpp:300-304,309-338` | `BuildSaveBlock`/`SaveTactic`: копии имён 256→64, `sprintf(pathBuffer[256], ...)`, `m_tacticName` без длины; `ref 10002C70.asm` 0x10002ccb/2d2d/2d7f..89; `10002910.asm`; #224 только LoadTactic. | bug-log; открыто. |
| B13-03 | TOOLS_TACTIC | `e_draw.cpp:9-32,261-278` | `LoadIslands`/`LoadNationsInto`: `m_forts[islandCount]` без cap 64, `m_nations[nationIndex]` без cap 16, unchecked `FindField("class"/"nation")` в strcpy/sscanf; `ref 10003B50.asm` 0x10003b8e..c32 без cmp, 0x10003bf7/3c2c; `10003C70.asm`. | bug-log; открыто. |
| B13-04 | TOOLS_TACTIC | `d_entity.cpp:465-663` | `ProcessMessage(LPBYTE)` индексирует `m_ourShipNames/m_enemyShipNames/g_strWeatherNames/m_forts/m_nations/...` значениями payload без границ (ref 10004BB0.asm, row 1.0); OOB read/write по сообщению. | bug-log; открыто. |
| B13-07 | TOOLS_SHIPEDITOR | `b_idf.cpp:22-148` | IDF bugs; `ref 100016E0.asm` CreateFile 0x100016fb/ReadFile 0x10001738/LoadIndex 0x1000174b/rep movs 0x10001774/80, `100017B0.asm` 0x100017c1, `10001810.asm` 0x10001840/185b malloc fail, `100018E0.asm` jl/cache. | bug-log; открыто. |
| B13-08 | TOOLS_SHIPEDITOR | `f_main.cpp:15-46` | `LoadNameTables`: циклы по `recordCount` пишут в `g_goods[128][32]`/`g_items` без cap 128 и `strcpy` имён IDF до 64 байт; `ref 10003620.asm` 0x10003672..ae без cmp 128, `rep movsd/movsb` 0x1000369b/a2, второй цикл 0x100036f4..730. | bug-log; открыто. |
| B13-09 | TOOLS_SHIPEDITOR | `f_main.cpp:60-69` | `LoadGoods`: `FindField("filename"/"type"/"weight")` без NULL передаётся в `sprintf`/`sscanf`; `ref 10003800.asm` 0x100038a3/a8/ae, 0x100038e3/e8, 0x10003907/90c. | bug-log; открыто. |
| B13-10 | TOOLS_SHIPEDITOR | `f_main.cpp:238-331` | `OnControlChanged`: `g_world.m_ships[value]` без проверки диапазона; в ветке weaponSpin при value вне 0..3 `textBuffer` не инициализируется, затем `strlen`/отправка; `ref 10004260.asm` 0x10004292..9e, 0x100044fd..557, 0x10004564. | bug-log; открыто. |
| B13-11 | TOOLS_SHIPEDITOR | `f_main.cpp:524-543` (529) | `ProcessMessage` list activate: `sprintf(pathBuffer[256], "RESOURCE\\SHIPS\\%s", cursor.PeekText())` без ограничения; `ref 10005020.asm` 0x10005077/507a..88; #311 покрывает только UpdateFromControls/SaveShip. | bug-log; открыто. |
| B13-16 | ACTION_EDITOR | `action_idf.cpp:19-164` | IDF bugs; `ref 100042C0.asm` CreateFile 0x100042db/ReadFile 0x10004318/LoadIndex 0x1000432b/rep movs 0x10004354/60, `10004390.asm` 0x100043a1, `100043F0.asm` 0x10004420/443b, `100044C0.asm` jl/cache. | bug-log; открыто. |
| B13-17 | ACTION_EDITOR | `ACTION_EDITOR.cpp:671,712,745,750,792,797,803` | Unbounded `strcpy` из `m_buffer[0x4097]` в stack-буферы `folderName[256]`/`questFileName[256]`/`dialogFile[256]`/`linkName[256]` в `BuildDialogs`/`BuildQuests`/`BuildDialogNodes`/`BuildDialogLinks`; `ref 100032D0.asm` 0x10003438/3441, `100034F0.asm` 0x1000365c/63/6a1/aa, `100037C0.asm` 0x1000392c/33/76/7f/d9/e0, `10002FD0.asm`. | bug-log; открыто. |
| B13-18 | ACTION_EDITOR | `ACTION_EDITOR.cpp:753-783,805-858` | `BuildDialogNodes`/`BuildDialogLinks`: `ReadFile` header/record без проверки результата, цикл по невалидированному `headerData[0]`, сканирование `recordData+4` без границ; `ref 100034F0.asm` 0x10003722/28/4a/57..6a/94..9e, `100037C0.asm` 0x10003a3c/6b/ab4..b24. | bug-log; открыто. |
| B13-19 | ACTION_EDITOR | `ACTION_EDITOR.cpp:394,955-956,977-978` (+BuildActionContent/LoadActionRecord) | Переполнения path-буферов вне #185: `wsprintfA(g_fileName[260], " [ %s ] ", m_name[260])` даёт +6 байт; `SaveAction`/`DeleteActionRecord` `wsprintfA` в `fileName[MAX_PATH]`; `ref 10001C30.asm` 0x10001d14, `10003D00.asm` 0x10003d71, `10003E50.asm` 0x10003e6f, `10002160.asm` 0x10002299, `100023B0.asm` 0x100023da. | bug-log / расширить #185; открыто. |
| B13-20 | ACTION_EDITOR | `ACTION_EDITOR.cpp:101,154` | `ProcessMessage` читает неинициализированный `m_building` до первого `Execute`; `ref 10001000.asm` ctor не пишет `+46D4h`, `100010E0.asm` Init без записи `+46D4h`, `10001340.asm` Execute пишет 0, `10001390.asm` 0x1000139c читает `[ebp+46D4h]`; UB/пропуск сообщений. | bug-log; открыто. |
| B13-24 | DAMAGE | `b_damage.cpp:717-724,733-745` | `Normalize`/`MoveByNormal`: `1.0f / sqrt(...)` без проверки нуля/вырожденного треугольника → деление на 0/NaN; `ref 10002B00.asm` 0x10002c94 fsqrt, 0x10002ca2 fdiv [ebp+var_A8] без проверки, затем fadd/fstp вершин 0x10002cf9..d02. | bug-log; открыто. |

#### B14 — CHARACTER_EDITOR, QUEST_EDITOR, ADDRESS_MAKER, DIALOG_TERMINAL

| ID | Модуль | Файл:строка | Суть и доказательство | Действие |
|---|---|---|---|---|
| B14-M01 | ADDRESS_MAKER | `ADDRESS_MAKER.h:23-31`; `a_address_maker.cpp:13-70` | Деструктор читает `m_api`/`m_listHandle` после failed Init (`+0A0h` не пишется ctor, `m_api` пишется в Init до ранних return); `ref 10001000.asm` new 0xFC пишет только +0A4/+0AC=-1, `10001100.asm` 0x10001117/1135/119d early, +0A0h на 0x10001259/1268, `10001090.asm` 0x100010b6/cd deref. | bug-log; открыто. |
| B14-M02 | DIALOG_TERMINAL | `a_main.cpp:102-115,180-324` | Деструктор использует `m_api`/`m_font`/`m_fontShadow`/`m_popup`/`m_savedCursorMode` после ранних return Init; `ref/rea/ghidra/DIALOG_TERMINAL/asm/100010F0.asm` 0x100010f4/1107/1115/1124/1165/116b без проверок, `ref/rea/ida/DIALOG_TERMINAL/asm/100017C0.asm` ранние ret. | bug-log; открыто. |
| B14-M03 | CHARACTER_EDITOR | `idf.cpp:50-73,75-100` (+LoadRecord/Close/FindField) | IDF `Open`/`LoadIndex`/`LoadRecord`/`Close`/`FindField`: leaks, `CloseHandle(-1)`, unbounded strcpy, negative index, cache-hit; `ref 100036F0.asm`, 10003820/100038F0/100037C0/10003600/10003B50; оригинал 100% воспроизведён. | bug-log; открыто. |
| B14-M04 | QUEST_EDITOR | `quest_idf.cpp:19-164` | IDF `Open`/`LoadIndex`/`LoadRecord`/`Close`/`FindField`: leaks/`CloseHandle(-1)`/strcpy/negative/cache; `ref 10001140.asm`, 10001270/10001340/10001050/100010D0; строки 100%. | bug-log; открыто. |
| B14-M05 | ADDRESS_MAKER | `c_idf.cpp:37-65,85-124,121-164,180-197` | IDF leaks/`CloseHandle(-1)`/strcpy/negative index/cache-hit/FindField; `ref 100018B0.asm`, 100019E0/10001AB0/100017C0/10001840/10001980; строки IDF 100%. | bug-log; открыто. |
| B14-M06 | DIALOG_TERMINAL | `d_idf.cpp:19-185` | IDF `Open`/`LoadIndex`/`LoadRecord`/`Close`/`FindField`/`FindRecord`: leaks/`CloseHandle(-1)`/strcpy/negative/cache-hit; `ref 10004A50.asm` Open без Close, `10004B80.asm` LoadIndex, `10004C50.asm` LoadRecord, `100049E0.asm` Close/`10004960.asm` dtor; строки 0x10004910..0x10004e90 = 100%. | bug-log; открыто. |
| B14-M07 | QUEST_EDITOR | `quest_ui.cpp:361-385`; `QUEST_EDITOR.h:47-64`; `QUEST_EDITOR.cpp:211,228,296-297,370-371,420-421` | `BuildDialogs` `strcpy(folderName, m_buffer + 6)` в `[256]` без гарантии NUL/размера; `AppendDword`/`AppendBytes`/`m_buffer[m_used]` без cap `EDITOR_FILE_BUFFER_CAPACITY`; `ref 100039E0.asm` 0x10003b4f/58 rep movs, `10001950.asm` rep movs в `[ebx+1F0h]` без cmp 0x4097; #308/#309 не покрывают. | bug-log; открыто. |
| B14-M08 | DIALOG_TERMINAL | `b_path.cpp:66-83,85-126,140-219` | `LOCALIZED_PATH`: ctor `strcat` в `m_dir[256]`, `strcpy(m_language)`, `sprintf(m_ini[256])`; `ResolveIni`/`ResolveAt`/`GetString` конкатенации/`strcpy` в `destination[1024]` без границ; `ref 100042F0.asm` rep movsd/movsb + sprintf 0x100043b5, `100043D0.asm`/`10004580.asm` strncat 0x10004414/45d2 + rep movs, `100047F0.asm` rep movs, `10004550.asm` sprintf. | bug-log / расширить #255; открыто. |
| B14-M09 | DIALOG_TERMINAL | `a_main.cpp:283,371-384,412-431,942,961` | Неограниченные копии в `ProcessMessage(LPBYTE)`, `LoadDialog`, `SelectLink`, `DT_TEXT::LoadFile`, `Init`: `strcpy(recordName[256], message)`, `fileName[MAX_PATH]`, `m_messageText[260]`, `wsprintfA(g_dialogPath[MAX_PATH], ...)`, `sprintf(entryBuffer[260], ...)`, `strcpy(actionText[256], ...)`; `ref 10002130.asm` rep movs/wsprintfA 0x100023ae, `10003190.asm` 0x100031e1/ea, `10002F70.asm` sprintf 0x100030cf, `10003A70.asm` 0x10003aa5/abd, `100017C0.asm`. | bug-log; открыто. |
| B14-M10 | DIALOG_TERMINAL | `a_main.cpp:611-614,615-627` | `UpdateSlide` deref unchecked `GetCamera(0)` через `memcpy(surfaceDesc, surfaceData, sizeof(ENGINE_CAMERA_RECORD))`; `ref 10002C50.asm` 0x10002d34 m_api, 0x10002d3d call [eax+12Ch], 0x10002d4e mov esi,eax, 0x10002d50..60 rep movsd/movsb без test; вызывается из Execute каждый кадр. | bug-log; открыто. |

#### B15 — ABORDAGE_LOADER, AlphaBlender, VideoCamera, MESSAGE_TERMINAL, DemoLogic

| ID | Модуль | Файл:строка | Суть и доказательство | Действие / статус |
|---|---|---|---|---|
| B15-M01 | ABORDAGE_LOADER | `a_main.cpp:15-21`; `ABORDAGE_LOADER.h:62,99-116`; `b_2_init.cpp:26-53` | Деструктор удаляет неинициализированный `m_world.path` после раннего выхода Init; `ref 10001000.asm` ctor без `+33B58h`, `100011F0.asm` 0x100011ff/1205/1207/1209/120b/1210/1211, `10001230.asm` early Init. | bug-log — **закрыто в рабочем дереве #395**; проверка/коммит. |
| B15-M02 | ABORDAGE_LOADER | `b_idf.cpp:24-42,44-60,73-107,109-166` | IDF Open/LoadIndex/Close/LoadRecord: leaks/dangling/`CloseHandle(-1)`/negative/cache-hit/unbounded strcpy; `ref 10002090.asm` 0x100020bb/c1/c4/d5/dc/de/e5/ea/ee/f3..1a; `10002140`, `100021A0`, `100022B0`. | bug-log — **закрыто #396**; проверка/коммит. |
| B15-M03 | ABORDAGE_LOADER | `c_world.cpp:57,110,142,167-173,208,243,274` | `WORLD_DATA::Load*` без capacity, `LoadOfficers` memset до FindField; `ref 10002590.asm`, 10002940/10002AE0/10002BC0 (0x10002c06 rep stosd)/10002DE0/10002EB0/10002FC0. | bug-log / расширить #313 — **закрыто #397**; проверка/коммит. |
| B15-M04 | ABORDAGE_LOADER | `b_3_execute.cpp:20,50-51`; `b_4_realize.cpp:68-69` | Execute/Realize deref unchecked `GetCamera(0)`; `ref 10001670.asm` 0x100016c6 call [edx+12Ch]/cc mov edi,eax без test, `10001AB0.asm` 0x10001d74 call/7a/80/81 [eax+3Ch] без test. | bug-log — **закрыто #398**; проверка/коммит. |
| B15-M05 | AlphaBlender | `b_alphablender.cpp:79-90`; `AlphaBlender.h:135-147` | `#104` не покрывает `realloc` в `ProcessMessage`/`EnsureItemCapacity`: результат сразу в `m_items` без NULL-проверки; `ref 100012D0.asm` 4 вызова realloc 0x10001397/13ca/14a0/14d3 без test. | Расширить #104 — **закрыто в рабочем дереве (поправка #104)**; проверка/коммит. |
| B15-M06 | AlphaBlender | `b_alphablender.cpp:173-175`; `c_item.cpp:71-75,138-145` | Unchecked `GetCamera` в Realize, `GetTrack`/`m_geometry` в AddSegment/Load; `ref 10001720.asm` 0x10001740 call [edi+12Ch], 0x10001746 fld [eax+24h]; `10001BB0.asm` 0x10001be8 GetTrack/0x10001c02 [ebp+4]; `10001EC0.asm` 0x10001f78/1f81/1f83. | bug-log — **закрыто #399**; проверка/коммит. |
| B15-M07 | VideoCamera | `b_camera.cpp:120,156-160,185-187` | Init не проверяет `GetService(...,1)` (`m_api2d`) и `GetTextureDesc(-1)`; `ref 10001190.asm` 0x10001211..2e mov [esi+424h],eax без test, 0x1000138a call [edx+20h]/0x1000138f mov ecx,[eax+10h]. | bug-log — **закрыто #400**; проверка/коммит. |
| B15-M08 | VideoCamera | `b_camera.cpp:31-32,278-280,359-373` | Unchecked `GetTrack` в Collide/Execute и `GetEntity->m_serviceId`; `ref 100034B0.asm` 0x100034d1 call [eax+54h]/d4 [eax+0Ch], `10001470.asm` 0x10001841/44, 0x10001cc9/ccf/1d00/1d06/1d34/1d3a. | bug-log — **закрыто #401**; проверка/коммит. |
| B15-M09 | VideoCamera | `b_camera.cpp:677-679,687-689` | ProcessMessage('s'/'t') deref unchecked `GetCoreInterface(-1)`; `ref 100023B0.asm` 0x10002bd3 call [edx+0F0h]/2bd9 mov ecx,[eax], 0x10002c15/2c1b. | bug-log — **закрыто #402**; проверка/коммит. |
| B15-M10 | MESSAGE_TERMINAL | `MESSAGE_TERMINAL.cpp:20-30,36-58,110`; `MESSAGE_TERMINAL.h:50-54` | Деструктор читает неинициализированный `m_font` и дереф `m_api` после раннего выхода Init; `ref 100013C0.asm` CreateEntity пишет только vptr/подобъекты без +84/+94, `10001460.asm` 0x10001483/91/93/95/9e, `100014C0.asm` early returns. | bug-log — **закрыто #403**; проверка/коммит. |
| B15-M11 | MESSAGE_TERMINAL | `MESSAGE_TERMINAL.cpp:39,48,141-147,300-306,325,331,339-345,395-401` | Unchecked `g_keytable` в ProcessMessage и `g_log` в catch-обработчиках; `ref 100014C0.asm` 0x100014fb/1533, `10001990.asm` 0x100019ca/19d3, funclets 0x10001a3d/1a4c/1a71, `10001A90`/`10001C70`. | bug-log — **закрыто #404**; проверка/коммит. |
| B15-M12 | DemoLogic | `DEMOLOGIC.cpp:250-253` | `Load` не проверяет `new PLAYER` (NULL deref при OOM); `ref 10001400.asm` 0x10001883 call ??2, 0x1000188b test/8d jz 0x1000189A, 0x1000189a xor edx,edx, 0x100018a9 mov [edx+1BCh],esi без ветки отказа, 0x100018bc/18e5. | bug-log — **закрыто #405**; проверка/коммит. |

#### B16 — XWINDOWS, WSPOPUP, WS_BACKGROUND, WS_BUTTON, WS_EDITSTRING

| ID | Модуль | Файл:строка | Суть и доказательство | Действие |
|---|---|---|---|---|
| B16-M1 | XWINDOWS | `c_list.cpp:287-298` (289,293) | `WS_LIST::ProcessMessage(NOTIFY_ACTION)` индексирует `m_items[m_selected]` без границ; `ref 10002840.asm` case 0x38D 0x10002927..982, 0x10002950 shl/lea/0x1000295f repne scasb без cmp. | bug-log; открыто. |
| B16-M2 | XWINDOWS | `b_background.cpp:259-269`; `c_list.cpp:360-373,376-390` | Отрицательные длины SET_TEXT/SET_STRING проходят signed `cmp ...; jl` в локальных WS_BACKGROUND/WS_LIST (не покрыты #111); `ref 100016B0.asm` lines 124-140, `10002840.asm` lines 298-314/351-364. | Расширить #111; открыто. |
| B16-M3 | XWINDOWS | `b_background.cpp:8-19,21-127,194-204`; `c_list.cpp:7-14,16-139,146,175,236,246,289-291,338-355,449,546,557` | Неинициализированные поля локальных WS_BACKGROUND/WS_LIST до прихода сообщений; `ref 10001080/10001130.asm` нет store `+0A04h`, `100016A0` читает; `10002130.asm` ctor/`100021B0.asm` Init без `+5254/+5220/+5224`, чтения в `10002730`. | bug-log; открыто. |
| B16-M4 | XWINDOWS | `d_manager.cpp:236-239`; `c_list.cpp:50-51` | Игнорирование результата `Init` и unchecked `new` при создании виджетов; `ref 10003CB0.asm` lines 79-91 call Init без test/0x10003D6C mov eax,esi; `100021B0.asm` lines 80-90 при NULL new ветка 0x100022AA xor eax,eax/0x100022B2 mov edx,[eax]. | bug-log; открыто. |
| B16-M5 | WS_BACKGROUND | `WS_BACKGROUND.cpp:8-127,202-218` | `m_flags` (`+0A04h`) не инициализируется CreateEntity/Init, читается в Realize; `ref 10001080/10001160.asm` без store `+0A04h`, чтение `100016A0.asm`. | bug-log; открыто. |
| B16-M6 | WS_BUTTON | `WS_BUTTON.h:18-23`; `WS_BUTTON.cpp:69-110` | Деструктор после неуспешного Init читает неинициализированный `m_bg` (`+10ECh`) и вызывает `m_api`; `ref 100011A0.asm` lines 8-19 0x100011A3/11B3/11C3 без проверок, `100011F0.asm` early ret 0x100011FD/1226/12A6 до store 0x100012E2. | bug-log; открыто. |
| B16-M7 | WS_BUTTON | `WS_BUTTON.cpp:355-364` | SET_TEXT принимает отрицательную длину (`if (length >= sizeof)` signed clamp без `<0`), не покрыто #111/#235; `ref 10001720.asm` lines 109-126 0x100017.. cmp edx,104h/jl, mov edx,103h, rep movsd/movsb. | Расширить #111/#235; открыто. |
| B16-M8 | WS_EDITSTRING | `WS_EDITSTRING.h:19-23`; `WS_EDITSTRING.cpp:25-75` | Деструктор после failed Init читает `m_bg`/`m_api`; `ref 10001120.asm` lines 8-19 0x10001123/1133/1143; `10001170.asm` early ret 0x10001183/11AC до store 0x1000128B. | bug-log; открыто. |
| B16-M9 | WS_EDITSTRING | `WS_EDITSTRING.cpp:25-75,126,151-177,200-205,221-237` | Init не инициализирует `m_rect`, `m_clip`, `m_caretOn`; Layout читает `m_rect.top/left` и публикует неинициализированный `m_clip`; `ref 10001170.asm` store list без `+10A0h`/`+10B4h..10C3h`/`+10E0h..10EFh`, `100015A0.asm`. | bug-log; открыто. |
| B16-M10 | WSPOPUP | `d_idf.cpp:26-79,81-106` | IDF Open/LoadIndex/Close: leaks/`CloseHandle(-1)`/dangling `m_keys`; `ref 10001600.asm` lines 17-26 0x10001640-66/69-76; `100016D0.asm` lines 10-14; `10001730.asm`. | bug-log; открыто. |
| B16-M11 | WSPOPUP | `d_idf.cpp:108-152` | `LoadRecord` принимает отрицательный индекс и cache-hit не обновляет `m_currentRecord`; `ref 10001800.asm` lines 22-25 (cmp/jl), 0x1000186c mov eax,[edi+esi*4], cache 0x100018a3..e7 vs запись 0x1000192e. | bug-log; открыто. |
| B16-M12 | WSPOPUP | `e_wspopup.cpp:125,139` | `Draw` дереф unchecked `GetCamera(0)` через `SetFontCacheClipRect(&cameraView->m_rect)`; `ref 10002000.asm` lines 10-14 call [eax+12Ch]/mov edi,eax без test, 0x100020dd/e3; вызов из `10002430.asm`. | bug-log; открыто. |
| B16-M13 | WSPOPUP | `f_wspopup2.cpp:19,37` | `WSPOPUP2::Init` игнорирует результат `InitResources()` и возвращает 1; `ref 100028E0.asm` 0x1000294D call sub_10001CA0 без test, 0x100029C3 mov eax,1. | bug-log; открыто. |

#### B17 — WS_HMENU, WS_LIST, WS_PROGRESS, WS_SLIDER, WS_SPIN, WS_VCHECK, WS_VRADIO

| ID | Модуль | Файл:строка | Суть и доказательство | Действие |
|---|---|---|---|---|
| B17-WS2-M01 | WS_SPIN | `WS_SPIN.h:18-19,73`; `WS_SPIN.cpp:54` | `m_unusedChild` (+0xFC) нигде не присваивается, но используется в Init (`SET_FLAGS`) и destructor (`DELETE_ENTITY`); `ref 10001000.asm` нет записи +0FCh, `10001120.asm` 0x1000124a mov ecx,[esi+0FCh]/5f/66, `10001090.asm` 0x10001093/9f/a1/b3. | bug-log; открыто. |
| B17-WS2-M02 | WS_SPIN | `WS_SPIN.cpp:21-33,46-54`; `WS_SPIN.h:16-24` | Деструктор после failed Init читает неинициализированные `m_btnLeft/m_btnRight/m_unusedChild/m_api`; `ref 10001120.asm` early ret 0x1000113a/1163, `10001090.asm` 0x10001093/10bc/10df/10a3. | bug-log (можно объединить с M01); открыто. |
| B17-WS2-M03 | WS_HMENU | `WS_HMENU.h:28-32`; `WS_HMENU.cpp:67-104` | Деструктор после failed Init читает `m_bg` (+0x21FC) и вызывает `m_api`; `ref 10001050.asm` без +21FCh, `10001200.asm` early 0x1000121a/1243 до 0x10001303 store, `10001150.asm` 0x10001153/5f/63/73. | bug-log; открыто. |
| B17-WS2-M04 | WS_PROGRESS | `WS_PROGRESS.h:18-22`; `WS_PROGRESS.cpp:70-101` | Деструктор после failed Init читает `m_child` (+0x190) и вызывает `m_api`; `ref 10001050.asm` без +190, `10001210.asm` early 0x10001225/124e до 0x100012fb, `100011C0.asm` 0x100011c3/1cf/1d3/1e3. | bug-log; открыто. |
| B17-WS2-M05 | WS_SLIDER | `WS_SLIDER.h:17-21`; `WS_SLIDER.cpp:26-62` | Деструктор после failed Init читает `m_child` (+0x104) и вызывает `m_api`; `ref 10001090.asm` без +104, `10001170.asm` early 0x10001185/11ae, `10001120.asm` 0x10001123/2f/33/43. | bug-log; открыто. |
| B17-WS2-M06 | WS_VCHECK | `WS_VCHECK.cpp:68-70` | Init трижды перезаписывает `m_texture` (`cloud843.tf`→`medium_fon.tf`→`sline.tf`), теряя первые загрузки; `ref 100010F0.asm` 0x100012c0/12ce, 12d6/12df, 12ec/12f2; #383 покрывает только WS_VRADIO. | Расширить #383; открыто. |
| B17-WS2-M07 | WS_VCHECK, WS_VRADIO, WS_LIST | `WS_VCHECK.cpp:298,306,310,317`; `WS_VRADIO.cpp:270,278,282,289`; `WS_LIST.cpp:668,681` | `m_flags` (+0x15C4/+0x1584/+0x28254) не инициализируется и читается в SET_STRING/SET_RECT до SET_FLAGS; `ref 10001050/100010F0.asm` без store, `100014D0.asm` 0x10001871/18ba/192c etc, `WS_LIST 100018A0.asm` 0x10001b71/1c32; #110 только WS_VMENU. | Расширить #110; открыто. |
| B17-WS2-M08 | WS_HMENU, WS_VCHECK, WS_VRADIO | `WS_HMENU.cpp:264-273,226-241`; `WS_VCHECK.cpp:260-269,280-288`; `WS_VRADIO.cpp:232-241,252-260` | Отрицательная длина обходит signed clamp (`cmp edx,104h; jl`) перед `memcpy`/`rep movs`/`strncpy`; `ref 100016D0.asm` 0x1000184f..87f, `100014D0.asm` 0x10001708..7d8 (VCHECK)/0x1000169c..76c (VRADIO); #111 не перечисляет HMENU/VCHECK/VRADIO, #56 не отмечает negative path. | Расширить #111/#56; открыто. |
| B17-WS2-M09 | WS_SLIDER | `WS_SLIDER.cpp:203-225` (222-224); `notes/ws_slider.md:114-122` | `WS_SLIDER::SetValue` (dword) не возвращает значение на ветке `owner == NULL` (UB C4715), форма удержана ради 100% строки; `ref 10001710.asm` 0x10001783/1789/178b/17b0/17b2 возвращает eax=0; AGENTS: правильная форма важнее очков. | Восстановить `return 0;` (зафиксировать возможное снижение как residue) или явное решение пользователя/исключение; открыто. |

#### B18 — Rain, SUN

| ID | Модуль | Файл:строка | Суть и доказательство | Действие |
|---|---|---|---|---|
| B18-M01 | Rain | `b_rain.cpp:44-46,240-242`; `ENGINE/g09_layer.cpp:618,621,636` | `RAIN::Init` возвращает `-1` при отсутствии `sea` (BOOL/dword truthy), ENGINE считает Init успешным; `m_sea`/текстуры не инициализированы, Execute Deref `m_sea->WaveHeight`; `ref 100011F0.asm` lines 65-71 0x100012ad cmp -1/b0 jnz/b2 or eax,eax/b9 retn; #209 только про GetEntity null. | bug-log / расширить #209; открыто. |
| B18-M02 | SUN | `SUN.cpp:419-443`; `notes/sun.md:142-143` | `LoadWeatherIni` на неизвестном ключе/строке с ведущим пробелом зацикливается: `SetFilePointer(-1)` откатывает файл, `continue` возвращается к пробелу без продвижения; `ref 10001FC0.asm` 0x1000295d, 0x1000296d..87, 0x1000298d jmp def_10002A8A → 0x100028f4; notes неверно говорят «skip to the next key». | bug-log + исправить notes; открыто. |

#### B19 — FANTOMS, Smoke, SHADER, SKIP_TIME

| ID | Модуль | Файл:строка | Суть и доказательство | Действие |
|---|---|---|---|---|
| B19-02 | FANTOMS | `b_idf.cpp:70-95,97-141` | `IDF::LoadIndex` не проверяет LoadRecord/не освобождает `m_offsets` при отказе `m_keys`; `LoadRecord` принимает negative index, cache-hit без `m_currentRecord`; `ref 100032E0.asm` 0x100032ff..04 signed cmp, 0x1000334c, cache 0x10003383..c7 vs miss 0x1000340e; `10003210.asm` 0x10003250..6e/0x100032a1; #373 только Open/CloseHandle. | Расширить #373; открыто. |
| B19-03 | Smoke | `d_container.cpp:29-30`; `b_fire.cpp:23-27,49-54,61-66,72-100` | `CSmokeContainer::Init` сохраняет `GetService(...,3)` в `g_soundService` без проверки; CFireFort вызывает через NULL; `ref 10002160.asm` 0x100021d1 mov dword_10009860,eax без test, `100012D0.asm` 0x100012ee/134d/138f, `100011C0.asm` 0x100011d3. | bug-log; открыто. |
| B19-04 | Smoke | `c_smoke.cpp:52-53,75-77,130`; `d_container.cpp:56,79` | `CSmoke::Init`: `1.0f / duration` при `duration==0` даёт inf/NaN (elapsedFraction inf*0); `ref 10001970.asm` 0x10001a05 fild/1a09 fst/1a0c fld 1.0/1a12 fdiv st,st(1) без cmp, `10002220.asm` передаёт duration без валидации. | bug-log; открыто. |
| B19-05 | SHADER | `SHADER.cpp:77` | `SHADER::Init`: `memcpy(g_interface, m_api->GetGameConfig(), sizeof(g_interface))` без проверки NULL; `ref 100011C0.asm` 0x100013b2/13b4 call [edx+7Ch], 0x100013bc mov esi,eax, 0x100013c5 rep movsd без test; аналог TACTICLOGIC #318. | bug-log; открыто. |
| B19-06 | SKIP_TIME | `b_idf.cpp:19-72,74-100,102-146` | IDF Open/LoadIndex/LoadRecord/Close/dtor: leaks/`CloseHandle(-1)`/`m_offsets`/negative/cache-hit/ignored LoadRecord; `ref 10001140.asm` 0x1000119e/11a2, 0x100011b0/11b4; `10001270.asm` 0x100012c9/cd; `10001340.asm` 0x10001362/13ac/cache 0x100013e3..1427 vs disk 0x1000146e; `10001210.asm` 0x10001216..21; `100010D0.asm` dtor. | bug-log; открыто. |
| B19-07 | SKIP_TIME | `c_world.cpp:55-305`; `SKIP_TIME.h:52-101` | `WORLD_DATA::Load*` без capacity; `LoadCannons` `%d` в int для firerange/5 params; неполные поля; `LoadOfficers` memset до FindField; `ref 10001640.asm` цикл без cmp 64, `10001DA0.asm` 0x10001ed9/207e, `10002280.asm` 0x100022c9, `100027D0.asm` 0x1000288e, `10002A10.asm` 0x10002b3b; #313/#345/#370 без SKIP_TIME. | Расширить #313/#345/#370; открыто. |
| B19-08 | SKIP_TIME | `SKIP_TIME.h:106-112`; `d_main.cpp:51-54,56-81` | Деструктор после failed Init вызывает `m_world.api->GetSetTimeScale`/`nodeApi->ReleaseSprite` на NULL/неинициализированных; `ref 10002E10.asm` 0x10002e13/1f/23/2a/2c/2f/46/48 без проверок, `10002DD0.asm` CreateEntity без обнуления. | bug-log; открыто. |
| B19-09 | SKIP_TIME | `d_main.cpp:397,405-443,456-458` | `Execute` дереф unchecked `GetCamera(0)` и `GetGameConfig()`; `ref 100032A0.asm` 0x100032c1..d6 call [edx+12Ch] → edi без test, 0x1000343a mov [edi+34h]; 0x100034fa..505 call GetGameConfig → `test byte ptr [eax+14h],1` без test; #138 только Init. | bug-log; открыто. |
| B19-10 | SKIP_TIME | `SKIP_TIME.h:34-38,52-101`; `d_main.cpp:159,189,221,222,239,288,325,351,368,575`; `notes/skip_time.md:104-110` | Partial/view-артефакты: `SKIP_ENTITY : GAME_ENTITY` с `pad_158[0x44]` и полем `m_forwardSpeed` (+0x19C) + C-касты; `SKIP_TIME_WORLD_DATA` с крупными `unk_340A8[0x14]`/`unk_34340[0x1130]`/`unk_35558[0x10]`/`unk_35578[0x10C]`; AGENTS требует удалять partial/view без ref-обоснования, §8.61 его не содержит. | Заменить каноническим типом/полями либо документировать layout-исключение с ref-доказательством; открыто. |

#### B20 — Fire2, FIRE1, FirePlace2

| ID | Модуль | Файл:строка | Суть и доказательство | Действие / статус |
|---|---|---|---|---|
| B20-M01 | Fire2 | `FIRE2.cpp:81-86,154-165` | Bug-log: (1) `ProcessMessage` не проверяет `GetTrack(...)` перед `strcmp(group->m_name,"up")` (`ref 10001410.asm` 0x100014b4 call [edx+54h], 0x100014b7..c6 без test); (2) `Init` игнорирует отказ `LoadResourceByName("svecha%d.cff")` и возвращает 1 при `m_handle=-1` (`10001180.asm` 0x10001234/c3a/c3c/c3f/ed..f9). | bug-log — **закрыто в рабочем дереве #406/#407**; проверка/коммит. |
| B20-M02 | FIRE1 | `notes/fire1.md:5-7,154-159,197`; `FIRE1.cpp:234`; `reports/reccmp/FIRE1.json` row 0x100015f0; `docs/style-rules-audit.md:3802-3803` | Notes заявляют «raw similarity 100.00%», «Residues: None» и описывают несуществующее поле `m_colour`/порядок z-y-x; фактически row `0x100015f0` = 0.988950276 effective=True, diff — порядок двух spill-инструкций `[esp+0x18]`/`[esp+0x1c]` (`edi=0`) для `m_lightColor = CVECTOR(1,1,1)`. | Обновить notes/§8.76 точным разбором; открыто. |
| B20-M03 | FirePlace2 | `FIREPLACE2.cpp:275-285` (280); `docs/original-engine-bugs.md` #238 | `ProcessMessage` (0x0E): после `AddLight` результат `GetLight` дереф без проверки (`m_node->kind=2`); `ref 10001610.asm` 0x100017a9 call [edx+0A0h], 0x100017b3 lea ecx,[eax+0Ch], 0x100017b6 mov [eax+8],2 без test; #238 покрывает только uninit `m_node` в Execute. | Расширить #238 — **закрыто в рабочем дереве #408**; проверка/коммит. |

#### B21 — Fakels_Group, Fish

| ID | Модуль | Файл:строка | Суть и доказательство | Действие |
|---|---|---|---|---|
| B21-M-01 | Fakels_Group | `Fakels_Group.cpp:138,139,182-187,221-223,245-246` | Unchecked `GetTrack`/`GetLight` в ProcessMessage/Execute; `ref 10001270.asm` 0x100013a0 call [edx+54h]/13a3 mov esi,eax/13ac..b0 strncmp без test, 0x100014f2 call [edx+0A0h]/14fe lea esi,[eax+0Ch]/1501 add eax,24h + записи; `100015A0.asm` 0x10001653/56/5a, 0x100016df/e5/e7; #384–#386 не покрывают. | bug-log; открыто. |
| B21-M-02 | Fish | `c_fish_group.cpp:26-40`; `b_fish.cpp:59`; `FISH.h:49` | `FISH_GROUP::Init(float x, float z)` не читает аргументы — группа спавнится вокруг origin `(m_x=cos*dist,m_z=sin*dist)` вместо координат камеры, передаваемых Spawn; Update сравнивает с x/z камеры; `ref 10001860.asm` (195 B) читает только rand/sin/cos, не читает arg_0/arg_4; `10001460.asm` 0x100014ef/f2/f6 передаёт view coords, `10001520/100016e8` и `10001990.asm` используют их; строки 100%. | bug-log + notes; открыто. |

#### B22 — zombi, MAN, drunkard, Blood, FALL

| ID | Модуль | Файл:строка | Суть и доказательство | Действие |
|---|---|---|---|---|
| B22-Z-M1 | zombi | `b_idf.cpp:26-61,73-87,97-145,150-165` | IDF Open/Close/LoadIndex/LoadRecord/FindField: `CloseHandle(-1)`, leaks, unbounded strcpy, `m_offsets` leak, ignored LoadRecord, negative index/cache-hit без `m_currentRecord`, FindField сканирует stale fields; `ref 100011C0.asm` 0x100011eb/f1/1205/1276..81, `100012D0.asm` 0x1000131b/132d/1361/136c, `100013E0.asm` 0x10001402/1483..c7/150e, `100015C0.asm` 0x100015d6; строки 100%. | bug-log; открыто. |
| B22-Z-M2 | zombi | `c_logic.cpp:41-42,162,227,229`; `d_ai.cpp:402,524-530,978-1030,1034` | Init читает `m_actions[0]` до memset (`ref 100016F0.asm` 0x100017c4/d5); LoadActions цикл включает `recordCount`, NULL FindField в strcmpi/strlen/sscanf, uninit `animFileName`, `sab1/sab2` без cap 2, `m_points` без cap 100, `% m_id` div0, overflow `m_actionsPath[60]`/`fileName[80]`; `ref 10004300.asm` 0x10004ba1/ba7/ce8/d5e..ca, `10001930.asm` 0x10001cdf..d29, `10004DF0.asm`, `10002FA0.asm` 0x10002ffd. | bug-log / расширить #64/#87/#90; открыто. |
| B22-M-M1 | MAN | `b_idf.cpp:47-64,88-109,112-148,151-165` | IDF те же дефекты; `ref 100012A0.asm` 0x100012bb/c1/12f8/130b, `100014A0.asm` 0x100014c2/15ce; строки 100%. | bug-log; открыто. |
| B22-M-M2 | MAN | `d_logic.cpp:752-782`; `c_man.cpp:195,197` | LoadActions: `memset(m_actions)` только при успешном Open, неограниченный `while(1)`, NULL FindField в strlen/strcmp/sscanf; `sab1/sab2` без cap 2; `ref 10003F00.asm` 0x10004836/4868/48e8..54, `10001A80.asm` 0x10001dc7..e11; #64 только speed. | bug-log; открыто. |
| B22-D-M1 | drunkard | `d_file.cpp:51-67,81-96,105-145,154-166` | `DRUNKARD_IDF` те же дефекты; `ref 10002570.asm` 0x1000258b/2591/25c8/25db, `10002770.asm` 0x10002792/289e; строки 100%. | bug-log; открыто. |
| B22-D-M2 | drunkard | `b_drunkard.cpp:33-34,74,77,186-194,218-223,326-358,193,222` | Init читает `m_anims[0]` до init; LoadAnimSet включает `recordCount`, NULL FindField в strcmpi/strcat/strlen/sscanf, `while(1)` без cap; Execute div0 при `m_totalWeight==0` (продолжает после MessageBox) и `% m_id` при 0; `m_modelPath[80]` overflow; `ref 100011D0.asm` 0x1000127b/1281, `10001BC0.asm` 0x100021b8..c1/21a6/21ac/2202/2207/22a4/22a9/22d4/22d9/2357..c6, `100016F0.asm` 0x10001791/17be/18af/17aa/189b, `100012F0.asm` 0x10001369..92; #87 не покрывает m_modelPath. | bug-log / расширить #87; открыто. |
| B22-B-M1 | Blood | `BLOOD_ITEM.cpp:9,45,50,71`; `BLOOD.cpp:75` | `BLOOD_ITEM::Update` при `m_free==0` делает `m_free &= (y < 0)` — `0 & x` всегда 0, `m_free` никогда не становится 1: слоты не переиспользуются, частицы остаются активными/растёт `realloc`; `ref 10001760.asm` 0x10001766 test al/al jnz, 0x10001806..1a, 0x1000181c `and [ebx+4],al`; записей нет. | bug-log; открыто. |
| B22-F-M1 | FALL | `FALL.h:61-64`; `b_fall.cpp:29-44,56-70,83-88,122,132,160,166,194,231-233` | Execute читает неинициализированные `m_state/m_mass/m_velocity/m_angularVelocity` до `ProcessMessage(0x0E)`; unchecked `GetTrack` → `group->m_vertexCount`; `ref 10001000.asm` ctor обнуляет только +84/+104/+140, `10001180.asm` Init пишет +184/+188/+C/+178..17F, `10001210.asm` читает +158/+160/+16C, `10001e0c call [edx+54h]`/0x10001e0f mov edx,[eax+8] без test; #274 только BuildChainList/GetEntity. | bug-log; открыто. |

#### B23 — FORT_CANNON

| ID | Модуль | Файл:строка | Суть и доказательство | Действие |
|---|---|---|---|---|
| B23-M01 | FORT_CANNON | `b_cannon.cpp:233-238` | `MSG_FORT_CANNON_GET_SHOTS` (0xCA00) берёт первый dword payload как выходной указатель и пишет `*shotOut = &m_shots[0]` без NULL/длины; `ref 100015D0.asm` lines 217-227: 0x10001845 cmp ecx,0CA00h, 0x10001851 mov eax,[eax], 0x10001853 lea edx,[esi+22Ch], 0x10001859 mov [eax],edx без test; в bug-log только #227/#228. | bug-log; открыто. |

### 6.4 Сводно MINOR и NOTE

**MINOR — 127 записей.** Основные классы (детали — в per-batch отчётах
`reviews/B*.md`). Статус после remediation-батча (2027-01-01): MINOR-дрейф
notes закрыт (`reviews/NOTES-A..E.md`), EOL закрыт (`reviews/EOL.md`),
style-audit закрыт (`reviews/STYLE.md`, `docs/style-rules-audit.md` §10),
каталог/данные закрыты или оформлены как принятое ограничение
(`reviews/R015-catalogue.md`); незакрытых BLOCKER/MAJOR нет, остаточные
пункты перечислены в §6.5 п.6 и §7.

- **Дрейф документации и счётчиков** — доминирующий класс: устаревшие
  Accuracy/числа строк ниже 100%, счётчики `datacmp`/`GLOBAL`/`STRING`/inventory,
  старые folded/ICF-имена и имена классов (`*_BASE`, `Execute`/`Realize`/`f4`),
  исторические pass-блоки в `notes/<T>.md` (MODULE_LOADER, Linker, MENU, ITEM,
  Binokular, STATUS, ISLAND, coordinator, TOWN, twn_fontoms, CAMERA_FOLLOW,
  MAP, Marker, Make_Light, MODEL, RANSACK, tacticlogic, TARGET, Boarding,
  SQUAD_CONTROL, cam_twn, NAVIGATOR, PLANE, sea, sea_sector, INTRODUCTION,
  INTRODUCTION_NEW, Cinema, CinemaSun, SHIP, SAIL, CANNON, nsea, shelf,
  land_sector, WaterTrail, TOOLS_TACTIC, TOOLS_SHIPEDITOR, TOOLS_LAUNCHER,
  ACTION_EDITOR, DAMAGE, CHARACTER_EDITOR, QUEST_EDITOR, DIALOG_EDITOR,
  ADDRESS_MAKER, DIALOG_TERMINAL, ABORDAGE_LOADER, AlphaBlender, VideoCamera,
  MESSAGE_TERMINAL, DemoLogic, XWINDOWS, WSPOPUP, WS_BACKGROUND, WS_BUTTON,
  WS_EDITSTRING, все 8 WS2-модулей, SUN/Rain/CANCLOUDS/Tornado/Lightning,
  FANTOMS/Smoke/l_flare/Shadow/SHADER/SKIP_TIME, FIRE/FIRE1/Fire2/Fire_Candle2/
  FirePlace2/FOUNTAIN, Fakel/Fakel2/Fakels_Group/Fly/Fish/animal, zombi/MAN/
  drunkard/Blood/FALL, BALLISTIC/EXPLOSION_X/exp_piece/FORT/FLAG/FORT_CANNON) и
  устаревшие `файл:строка` в `docs/original-engine-bugs.md`.
  **Статус:** notes синхронизированы (NOTES-A..E), `#169` исправлен
  (`CANNON.h:171`); остаточные исторические `файл:строка`/имена классов в
  отдельных старых записях bug-log (#35 `DT_PATH`, #36, часть line refs)
  остаются принятым документационным долгом (не влияет на поведение/reccmp;
  см. `reviews/NOTES-C.md`, `reviews/BUGLOG-AUDIT.md`).
- **EOL/жёсткие правила:** LF-only C/C++ файлы: `SAIL` — 5 BSS-файлов
  (`c0_noise.cpp`, `c1_noiseIndex.cpp`, `c2_colorScale.cpp`,
  `c4_colorScaleLod1.cpp`, `c5_scaleReadyLod1.cpp`, B11-SAIL-02);
  `ABORDAGE_LOADER/b_0_norm.cpp`, `b_1_calc.cpp` (B15-m03);
  `DIALOG_TERMINAL/f_link.cpp` (B14-m06); `drunkard/c_load.cpp` (B22-D-m2);
  `FORT_CANNON/d_gun.cpp` (B23-m01).
  **Статус (R-012, закрыто):** все 8 файлов переведены в CRLF без изменения
  байтов; `SAIL`, `DIALOG_TERMINAL`, `drunkard`, `FORT_CANNON` последовательно
  пересобраны, `.text` parity OK, живой `reccmp --nolib` построчно совпадает с
  baseline, `datacmp` 0 issues (`reviews/EOL.md`).
- **Style-audit/исключения/именование:** ENGINE `g01_entry.cpp:78`
  `*(float *)&Rect.left = 0.0f` и `g07_parse.cpp:35`
  `reinterpret_cast<dword>(base)+byteOffset` вне §8.3 (B01-F6/F7); MAP
  write-only locals — MAJOR B06-F04; `ACTION_EDITOR` magic `m_buffer + 6`
  (B13-21); `ADDRESS_MAKER` magic `9`/pointer-to-long (B14-m07); `CANNON`
  `ammoIndex`/`BearingRaw`/`#pragma optimize` (CANNON-05/06); `SAIL` magic `6`
  vs `PLAYER_SLOT_CAPACITY` (SAIL-04); `CAMERA_FOLLOW` `#pragma inline_depth(0)`
  (B05-F07); `Boarding` `#pragma optimize` и противоречащие notes
  (B08-Boarding-m1); `SQUAD_CONTROL` `spilledLength`/C4700 (B08-SQUAD_CONTROL-m1);
  `ABORDAGE_LOADER`/`FORT_CANNON` `goto found` + dead `spilledLength`
  (B15-m02, B23-m03); `FORT_CANNON`/`WSPOPUP`/`DEMOLOGIC`/`SEA`/`WS_*`
  `#pragma optimize` некаталогизированы в §8; `WS_SLIDER` `text[0x100]`
  без capacity (B17-m03); `WS_HMENU` `m_pad2`/`m_21D0`/`m_21F4` (B17-m04);
  `FOUNTAIN` rule-8 magic numbers/`m_matrix[16]` вне §8.56 (B20-m07);
  B16-m3 literal extents/offset-имена; B19-20 literal/hex extents;
  B22-F-N1/B07-F10/B09-m2 goto/ledger; `B05-F02` сдвинутые строки trade.cpp;
  `B13-22` неверный source-snippet ACTION_EDITOR в отчёте.
  **Статус (R-013, закрыто):** все пункты разобраны в
  `docs/style-rules-audit.md` §10; новые §8.83 (`ADDRESS_MAKER`), §8.84
  (`FALL`), §8.85 (`CANCLOUDS`), записи §8.3/§8.10/§8.18/§8.19/§8.21/§8.23/
  §8.25/§8.26/§8.27/§8.31/§8.34/§8.42/§8.45/§8.46/§8.47/§8.48/§8.50/§8.54/
  §8.60/§8.67/§8.68/§8.69/§8.72; `SEA.cpp:532,964` — §8.25 (в остальных
  перечисленных модулях `#pragma` отсутствуют); `FOUNTAIN` уже на named
  константах; `B13-22` исправлен (`ACTION_EDITOR.json` → `action_quest.cpp:123-147`);
  notes-перекрёстные ссылки (`boarding`/`sea`) синхронизированы; отложенные
  косметические константы/имена зарегистрированы как ref-backed исключения
  (`reviews/STYLE.md`).
- **Каталог/данные:** B05-F03 TOWN 35 CRT LIBRARY-маркеров отсутствуют в
  `TOWN_full.json` (34 имени нет в PDB); B06-F07 MAP 54/216 LIBRARY-маркеров
  отсутствуют в `MAP_full.json`; B16-m1 `WS_BACKGROUND`/`WS_BUTTON` — нет
  LIBRARY-маркера startup (см. §6.7); B13-12 TOOLS_SHIPEDITOR мёртвая
  empty-name проверка; B17-m01 WS_LIST notes обещают 15 GLOBAL/datacmp 15,
  фактически 15 STRING/0 variables; B12-m01 `g_unusedConst*`; B14/B06 etc
  stale folded-имена.
  **Статус (R-015, закрыто):** TOWN 35/178 и MAP 54/217 CRT-only `LIBRARY`
  маркеров доказанно отсутствуют в full-отчётах из-за link-closure
  (`LIB-DIFF`, ref-only `0xc1c7b`) и задокументированы в `docs/unmarked-debt.md`
  и notes как ограничение full-отчёта, не долг (метрики `--nolib` не задеты);
  `WS_LIST` подтверждён как 15 STRING/0 variables/datacmp 0; B13-12 и
  B12-m01 оформлены в notes как сохранённые reference-формы; B13-22 исправлен;
  marker_audit 10,368/10,266/102 обновлён в `docs/unmarked-debt.md`
  (`reviews/R015-catalogue.md`).

**NOTE — 41 записей.** В основном наблюдения без требования исправления:
подтверждённые compiler/source-shape остатки строк ниже 100% (см. per-batch
таблицы), `local_scratch_array`/`likely_exempt` соглашения (B03-N1, B17,
B20-N01), compiler `#pragma` (B12-N02, B15-N01), покрытие CRT-каталога и
`gap-unexplained` с 0 non-padding (B02-CORE-N1, B07-N01, B16-N1/N2),
folded/switch-table особенности (B06-F07, B08-N1, B09-N1/N2, B18-N01, B20-N02/
N04, B22-F-N1), подтверждённые residue-строки (B08 Boarding-N1,
SQUAD-N1, cam_twn-N1, B13-06/15, B15-05/SAIL-05), синтетические dead-TU
(DIALOG_EDITOR_TU2, WS_SPIN_TU2), реальные reference-данные под
именами-заглушками (B04-N1, B12-N01 pointer-sentinel), blend/непроверенные
подозрения (B02-CORE-N2 tail merge `RunAction`, B08 комментарии, B10-n1,
B17 S1–S4, B18-N02, B20-N02, B21 N-01, B22 F-N1). **Статус R-017:** все 37
подавленных подозрений разобраны по `ref` (`reviews/R017-suspicions.md`):
17 (a) новых/расширяемых, 4 a-уже, 13 (b) не баг, 3 (c) недостаточно данных;
подтверждённые (a) внесены в bug-log #510–#523 и точечные дополнения
#61/#94/#111/#114/#178/#202/#239/#357 (`reviews/BUGLOG-AUDIT.md`); класс (c)
остаётся принятым ограничением (нужны runtime-трассы/доказательство
достижимости, §7 R-017).

### 6.5 Что требует исправления в первую очередь

Статус на 2027-01-01 после remediation-батча: все P0/P1 закрыты, открытых
BLOCKER/MAJOR нет; остаются только принятые ограничения/остатки (п.6).

1. **P0 — BLOCKER приёмки (маркеры/function_count) — закрыто.**
   B04-B1 (`STATUS` 0x1001471d) и B19-01 (`FANTOMS` 0x10005422): `LIBRARY`-
   маркеры добавлены, отчёты перегенерированы (228/41 функция), notes/INDEX
   синхронизированы. Тот же класс закрыт для B06-F06 (`MAP` 0x100128dc) и
   B16-m1 (`WS_BACKGROUND` 0x10002400, `WS_BUTTON` 0x10001d06): `LIBRARY`-
   маркеры добавлены, `function_count` 198/18/15; отчёты `--nolib` и notes
   согласованы (§6.2, §6.7).
2. **P0 — CORE datacmp ISSUE — закрыто.** B02-CORE-06: живой
   `reccmp-datacmp --target CORE --all` даёт `Variables: 76. Issues: 0`,
   exit 0; `g_eventNames` синхронизирован, notes/core актуализированы.
3. **P0 — 7 non-padding coverage gaps (baseline §4C) — закрыто (AUDIT-GAPS-P0).**
   `XWINDOWS` `0x10002d21` (1887 B), `VideoCamera` `0x10002e84` (1548 B),
   `land_sector` `0x10003fd0` (1248 B), `DIALOG_TERMINAL` `0x100036c1` (735 B),
   `WS_EDITSTRING` `0x10001ab5` (267 B) и `0x10001ed9` (311 B), `CAMERA_FOLLOW`
   `0x10003cc0` (128 B): все семь — alignment padding + jump/byte-index таблицы
   switch (плюс уже размеченные тела), не пропущенный код; evidence в
   `notes/<T>.md` и комментариях каталогов, разбор — §6.7.
4. **P1 — оставшиеся MAJOR bug-log — закрыто.** Все MAJOR bug-log-находки
   §6.3 покрыты `docs/original-engine-bugs.md` (#390–#523; 522 записи #1..#523
   с намеренным пропуском retired #39; R-017 (a) — #510–#523 и дополнения
   #61/#94/#111/#114/#178/#202/#239/#357). Ссылки/полнота проверены
   (`reviews/BUGLOG-AUDIT.md`), sibling-охват #15/#89/#252–#254 подтверждён,
   неверная #39 снята.
5. **P1 — противоречивые/устаревшие объяснения остатков и артефакты — закрыто.**
   STATUS `ResolveIni` закрыт портированной формой ISLAND и пересборкой
   (100.00%, B04-M1; остаётся документированный резиде `STATUS::Execute`
   98.92%); `notes/ENGINE.md` `Realize_Layers` (99.79%, B01-F2) и
   `notes/fire1.md` (98.895% eff, B20-M02) описывают фактические остатки;
   notes TOWN/MAP/INTRODUCTION синхронизированы; CANNON_ENTITY и SKIP_ENTITY
   удалены (R-010), ENGINE overlays/API mirrors, codegen-мёртвый код Boarding,
   UB `WS_SLIDER::SetValue` и write-only locals MAP оформлены как ref-backed
   исключения (R-010/R-011, style-audit).
6. **P2 — MINOR/техдолг — закрыто, кроме принятых остатков.** Notes/folded-
   имена/счётчики синхронизированы (NOTES-A..E); EOL LF-only файлов закрыт
   (8 файлов CRLF, 4 цели пересобраны с неизменным reccmp, R-012); стилевые
   исключения и `#pragma` зарегистрированы (§10/style-audit, R-013);
   `docs/unmarked-debt.md` обновлён (10,368/10,266/102, `ref_inventory` 105/105);
   source-snippet ACTION_EDITOR исправлен (R-015). Принятые остатки:
   R-017 класс (c) (нужны runtime-трассы/доказательство достижимости),
   исторические `файл:строка`/имена классов в отдельных старых записях bug-log
   (#35/#36 и др.), TOWN/MAP CRT-only `LIBRARY` маркеры как ограничение
   full-отчёта, опциональное переименование `land_sector` `g_unusedConst*`,
   отложенные косметические константы/имена (ref-backed исключения);
   `notes/map.md:2154` содержит хвостовой пробел (`git diff --check`).

### 6.6 Что является допустимым остатком

- **Строки ниже 100% как compiler/source-shape residue.** По проекту
  193 raw / 183 effective строки ниже 100% (в 55 in-progress целях — 191 raw /
  183 effective; 2 raw-строки приходятся на FIRE1/PLANE с effective 100%;
  baseline §2 фиксировал 194/184). По отчётам пачек все проверенные diff-срезы
  показывают совпадение вызовов, целей вызовов, ветвей/обработчиков и семантики;
  отличия — порядок инструкций, распределение регистров/stack-слотов, x87
  scheduling, frame size, tail-merge или декомпозиция хелперов (примеры:
  ENGINE 34/30, SHIP 7/6, CANNON 6, NAVIGATOR 16, nsea 11, SUN 3,
  CAMERA_FOLLOW 2, TOWN 3, MAP 4). Приёмка не требует байтовой идентичности;
  такие строки допустимы при наличии разбора в `notes/<T>.md`. Исключения,
  которые нельзя было оставлять как «residue» без исправления/перепроверки,
  закрыты: B04-M1 (STATUS ResolveIni — 100.00% после пересборки формой ISLAND),
  B01-F2 (ENGINE Realize_Layers — notes приведены к фактическим 99.79%),
  B20-M02 (FIRE1 — notes описывают фактические 98.895% eff и spill-order).
  Если строка пропускает вызов/ветвь/обработчик — это незавершённая работа, а
  не остаток (в просмотренных отчётах таких подтверждённых случаев нет).
- **Одобренные asm-исключения.** 33 `approved_exception` baseline §4A
  совпадают с allowlist `AGENTS.md` rule 4 (включая `fninit`, 4 блока
  `VIDEO_AVI::Frame`, `int 3` `WaterTrail::BuildStrip`, `rdtsc`-блоки,
  `BlendSurfaces`, `RenderGeometry`, `DrawMesh`/`ApplySpecular`/`BlendRawSprite`
  и др.); новых неутверждённых asm-блоков пачки не нашли (кроме отмеченных
  style-audit MINOR).
- **Style-исключения.** 413 кандидатов `style_rules_scan` задокументированы в
  `docs/style-rules-audit.md` §8/§9.4 (baseline §4A); замечания ревью о
  недокументированных формах закрыты §10 и новыми секциями §8 (R-013,
  `reviews/STYLE.md`); отложенные косметические константы/имена остаются
  зарегистрированными ref-backed исключениями, а не хаком ради очков.
- **Структурные пропуски без не-padding байт.** `gap-unexplained` с 0
  non-padding байтами (switch/jump-table хвосты, padding, CRT/library вне
  module range) при `structure_only_strong: []` и `0 strong` допустимы и
  задокументированы в notes/каталоге; **7 non-padding gaps** §6.5 п.3
  проверены и закрыты в §6.7 (padding/switch-таблицы и размеченные тела, не
  пропущенный код).
- **100%-ные модули с отсутствием/неполнотой только документации/каталога.**
  Для CLOSED/AWR-модулей (19+15) код, vtables/datacmp/verexp и структурный
  аудит чист; их MINOR-замечания — только notes/folded-имена/CRT-маркеры.

### 6.7 Ограничения ревью и расхождения

- **Read-only без пересборок.** Ни одна пачка не пересобирала `sd1_source/` и
  не запускала `build.ps1`; использованы существующие accepted/analysis сборки
  и канонические `reports/reccmp/<T>.json`/`*_full.json`. Live-запуски
  `reccmp --nolib`, `datacmp`, `verexp`, `vtable` выполнялись выборочно (не
  все пачки/модули); отчёты `reports/inventory/*.json` в части пачек
  перезаписывались штатным `ref_inventory.py` (git-ignored), tracked-файлы
  ревью не меняли. После ревью remediation-батч пересобрал только 4 EOL-цели
  (`SAIL`, `DIALOG_TERMINAL`, `drunkard`, `FORT_CANNON`; `.text` parity OK,
  reccmp построчно без отличий от baseline) и закрыл B04-M1 пересборкой
  (`STATUS` `ResolveIni` 100.00%); `ENGINE` `Realize_Layers` (99.79%) и
  `FIRE1` (98.895% eff) остаются описанными резидентами с синхронизированными
  notes.
- **Покрытие выборочное.** Ревьюеры не читали построчно все 105 модулей и все
  100%-строки: приоритет — строки ниже 100%, исключения, asm-блоки, raw views,
  недавние изменения; для 100%-строк опора на reccmp + выборочные asm/diff.
  Поэтому находки — подтверждённые случаи, а не доказательство отсутствия
  других дефектов. «Непроверенные подозрения» в отчётах пачек (S1–S4 B17,
  B10-n1, B18-N02, B20-N04, B21 N-01, B22 F-N1, B07/B12 flagged) разобраны
  R-017 (`reviews/R017-suspicions.md`); подтверждённые (a) внесены в bug-log
  #510–#523, класс (c) (3 пункта) остаётся принятым ограничением — нужны
  runtime-трассы/доказательство достижимости.
- **Coverage gaps baseline §4C — расхождения устранены (AUDIT-GAPS-P0).**
  Проверены сырые байты PE, диспетчеры switch и отчёты reccmp: все 7
  non-padding gap-строк baseline §4C — non-code (alignment padding +
  jump/byte-index switch-таблицы) и/или уже размеченные тела; пропущенных
  функций нет (`structure_only_strong: []`, `0 strong`). Классификация:
  - `XWINDOWS 0x10002d21..0x10003480`: 3 B `8d 49 00` pad + 9-dword jump
    `jpt_10002899` `0x10002d24..0x10002d48` (диспетчер `0x10002893`/`0x10002899`)
    + 20-byte index `0x10002d48..0x10002d5c` + 4 B `0x90` + размеченное тело
    `WS_LIST::ProcessMessage(dword,dword,dword)` `0x10002d60..0x10003472`
    (row 100%) + 14 B `0x90`.
  - `VideoCamera 0x10002e84..0x10003490`: две switch-таблицы
    `ProcessMessage(dword,dword,dword)` (`0x100023b0`): jump `jpt_10002408`
    `0x10002e84..0x10002e9c` + index `loc_10002E9C` `0x10002e9c..0x10002ef4`,
    jump `jpt_100024AE` `0x10002ef4..0x10002f24` + index `sub_10002F24`
    `0x10002f24..0x10002f88` (100 B + 8 B `0x90`) + размеченное тело
    `ProcessMessage(unsigned char *)` `0x10002f90..0x1000348e` (row 100%) + 2 B
    `0x90`.
  - `land_sector 0x10003fd0..0x100044b0`: 5-dword jump `jpt_10003C5A`
    `0x10003fd0..0x10003fe4` + 11-byte index `0x10003fe4..0x10003fef`
    (`00 01 04 02 02 02 04 01 01 03 03`) + 1 B `0x90` + `LoadLocation`
    `0x10003ff0..0x10004454` (1125 B, row 95.44%) + EH funclets
    `0x10004455..0x100044a2` + 14 B `0x90`.
  - `DIALOG_TERMINAL 0x100036c1..0x100039a0`: 3 B pad + 6-dword jump
    `jpt_1000334E` `0x100036c4..0x100036dc` + 28-byte index `sub_100036DC`
    `0x100036dc..0x100036f8` + 8 B `0x90` + `WrapText` body
    `0x10003700..0x10003997` (row 100%) + 9 B `0x90`.
  - `WS_EDITSTRING 0x10001ab5..0x10001bc0`: 3 B pad + 6-dword jump
    `jpt_100019B7` `0x10001ab8..0x10001ad0` + 15-byte index `0x10001ad0..0x10001adf`
    + 1 B `0x90` + `AdjustScroll` body `0x10001ae0..0x10001bb5` (row 100%) +
    11 B `0x90`.
  - `WS_EDITSTRING 0x10001ed9..0x10002010`: 3 B pad + 9-dword jump
    `jpt_10001CDD` `0x10001edc..0x10001f00` + 39-byte index `0x10001f00..0x10001f27`
    + 9 B `0x90` + `ProcessMessage(dword,dword,dword)` body
    `0x10001f30..0x10002002` (row 100%) + 14 B `0x90`.
  - `CAMERA_FOLLOW 0x10003cc0..0x10003d40`: jump `jpt_10003717`
    `0x10003cc0..0x10003cdc` + index `loc_10003CDC` `0x10003cdc..0x10003cf8` +
    jump `jpt_10003BAC` `0x10003cf8..0x10003d18` + index `sub_10003D18`
    `0x10003d18..0x10003d37` + 9 B `0x90` (`0x10003cdb` — старший байт dword
    `0x1000376b`).
  Адреса стартов gap-ов и таблиц внесены в `// Not functions`-комментарии
  каталогов и `notes/<T>.md`; повторный `blindspots.py --all` даёт **94
  gap-строки (0 с non-padding bytes)** вместо 101/7. Per-batch отчёты
  B05/B12/B14/B15/B16 дополнены разделами AUDIT-GAPS-P0 (B05 не отмечал
  `0x10003cc0`; B14 ошибочно относил non-padding gap к CRT; B15 не разбирал
  VideoCamera; B16 не указывал старты gap-ов; B12 — частично), baseline §4C —
  примечанием о resolution.
- **Расхождение severity для незамаркированного CRT-startup — закрыто.**
  `B04-B1` (STATUS) и `B19-01` (FANTOMS) были BLOCKER, эквивалентные
  `B06-F06` (MAP 0x100128dc) и `B16-m1` (WS_BACKGROUND 0x10002400,
  WS_BUTTON 0x10001d06) — MINOR; принято единое правило (маркер LIBRARY
  обязателен), все пять `LIBRARY`-маркеров добавлены, `function_count`
  228/41/198/18/15, отчёты перегенерированы, notes согласованы.
- **`docs/unmarked-debt.md` — счётчики актуализированы (R-015).** Файл
  обновлён на 2027-01-01: 10,368 code markers / 10,266 on start / 102
  off-start, 0 data-side в чужой секции; `ref_inventory` 105/105 exit 0,
  «Current debt: None»; TOWN/MAP full-report CRT-only `LIBRARY` drift
  задокументирован как link-closure ограничение (`reviews/R015-catalogue.md`).
- **Baseline vs вердикты ревью.** `reviews/baseline-audits.md` — снимок
  метрик/аудитов на момент ревью (`50 closed / 55 in progress`, 194/184 ниже
  100%; текущие — 193/183 и 99.362511%, §6.1), он не выставляет вердикты
  ревью; расхождение с 19 CLOSED / 15 AWR / 71 FINDINGS объясняется разными
  определениями (§6.1). Baseline §3 содержит полную per-target таблицу
  метрик; при синтезе использованы её значения и таблицы `reviews/B*.md`.
- **Рабочее дерево после remediation-батча.** Все изменения remediation
  остаются uncommitted и unstaged, git-индекс пуст: `docs/original-engine-bugs.md`
  (#390–#523), `docs/style-rules-audit.md` (§10), `docs/unmarked-debt.md`,
  `tools/reccmp/add_source.py`, синхронизированные `notes/*.md`, 8 EOL-файлов
  `sd1_source/`; untracked `reviews/*.md` (включая этот отчёт и
  `reviews/FINAL-SYNC.md`). Канонические отчёты перегенерированы только для
  4 пересобранных EOL-целей и `ACTION_EDITOR` (report-sync: source-snippet);
  правки docs/notes не меняют reccmp-строки (project_totals: 4627/4627,
  99.362511%). Коммит/пуш — только по явной команде пользователя.
- **Мелкие расхождения в путях per-batch сводок.** В B04 summary указан
  `reports/reviews/B04-STATUS.md`, в B09 — `reports/B09-NAVIGATOR.md`;
  фактически отчёты лежат в `reviews/B04-STATUS.md` и
  `reviews/B09-NAVIGATOR.md` (использованы они). В таблицах модулей B07/B10/
  B16/B17/B19 суммы находок по строкам модулей больше уникальных (общие
  находки отнесены к нескольким модулям); в §5 и §6 использованы уникальные id
  отчётов.

## 7. Реестр находок (remediation registry)

Сквозные корневые классы находок; id `R-xxx` — для отслеживания исправлений,
ссылками на Per-batch id из §6.2–§6.3. Статус на 2027-01-01 после
remediation-батча (FINAL-SYNC, read-only проверка):
`closed` — исправлено и проверено (изменения uncommitted, git-индекс пуст);
`closed-residual` — закрыто с явно документированным принятым остатком;
`accepted` — принятый остаток/исключение без открытого действия.
Открытых `open`/`decision` пунктов нет; коммит/пуш — по явной команде
владельца.

| R-id | Severity | Класс | Модули / находки | Доказательство | Статус |
|---|---|---|---|---|---|
| R-001 | BLOCKER | Отсутствует LIBRARY-маркер CRT startup, завышен `function_count` | STATUS B04-B1; FANTOMS B19-01; тот же класс MAP B06-F06, WS_BACKGROUND/WS_BUTTON B16-m1 | `reccmp/annotations/{STATUS,FANTOMS,MAP,WS_BACKGROUND,WS_BUTTON}.cpp` (`0x1001471d`/`0x10005422`/`0x100128dc`/`0x10002400`/`0x10001d06` — `LIBRARY`); `reports/reccmp/*.json` `function_count` 228/41/198/18/15; `project_totals.py` 4627/4627 | **closed**: все 5 `LIBRARY`-маркеров добавлены, отчёты перегенерированы, notes/INDEX согласованы (§6.2/§6.7) |
| R-002 | BLOCKER/MAJOR | Открытый `datacmp` ISSUE `g_eventNames` (CORE) | CORE-06 | live `reccmp-datacmp --target CORE --all`: Variables 76, Issues 0, exit 0; `reports/reccmp/CORE.json` 114/114 98.877374%; notes/core.md | **closed**: ISSUE устранён, notes актуализированы |
| R-003 | BLOCKER-risk | 7 non-padding coverage gaps не классифицированы в отчётах пачек | XWINDOWS, VideoCamera, land_sector, DIALOG_TERMINAL, WS_EDITSTRING, CAMERA_FOLLOW (§6.7) | baseline §4C/§5.2 (starts/sizes), `docs/blind-spots.*`; против: B05/B12/B14/B15/B16 | **closed** (AUDIT-GAPS-P0: все 7 = padding/switch-таблицы или размеченные тела; comments каталогов + notes + отчёты B05/B12/B14/B15/B16; повторный blindspots 94 gaps / 0 non-padding) |
| R-004 | MAJOR | Пропущенные/неполные записи bug-log (IDF-семейство) | B02 CORE-01..02/04; B04 M3/M4; B06-F01; B07-F02; B08-Boarding-M1, SQUAD-M4; B09 M1/M2/M4/M5; B11 SHIP-01, CANNON-02; B12 M05/M08/M09; B13-01/07/16; B14 M03-M06; B15-M02; B16-M10/M11/M12/M13; B17-M01..M08; B19-02/06/08/09; B21-M-01; B22 Z-M1/M-M1/D-M1; B23-M01 | ref asm в §6.3; `docs/original-engine-bugs.md` #390–#523; `reviews/BUGLOG-AUDIT.md` | **closed**: все MAJOR bug-log-находки покрыты записями/расширениями (#390–#523, 522 записи #1..#523 без retired #39) |
| R-005 | MAJOR | Пропущенные bug-log: dtor/uninitialized после failed Init / unchecked API NULL | B04-M2/M5; B07-F01/F05/F06; B08 SQUAD-M1/M2/M3, cam_twn-M1; B09-M3; B10-M1/M2/M3/M5; B11 SHIP-02, SAIL-01, CANNON-01; B12 M01-M04/M07; B13-09/10/11/17/18/19/20/24; B14-M01/M02/M07-M10; B15-M06/M07/M08/M09/M10/M11/M12; B16-M1..M9/M12; B18-M01/M02; B19-M03/M04/M05/M07/M10; B20-M01/M03; B21-M-02; B22 Z-M2/M-M2/D-M2/B-M1/F-M1 | ref asm §6.3; `docs/original-engine-bugs.md`; notes; `reviews/BUGLOG-AUDIT.md` | **closed**: все перечисленные классы покрыты #395–#523 (включая R-017 #510–#523); поведение preserved |
| R-006 | MAJOR | Неполный/устаревший охват sibling-модулей в bug-log | INTRODUCTION/INTRODUCTION_NEW B10-M4 (#15/#89/#252–#254) | `ref 10004520/10001110/100010A0/100067E0/100068E0/10006870/10001120`; `docs/original-engine-bugs.md` #15/#89/#252–#254; `reviews/BUGLOG-AUDIT.md` | **closed**: все пять записей включают оба модуля с адресами/asm (проверено); правок не требовалось |
| R-007 | MAJOR | Противоречивое/устаревшее объяснение residue | ENGINE B01-F2 (notes vs report 99.79%); STATUS B04-M1 (ResolveIni 93.19% ↔ ISLAND form); FIRE1 B20-M02 (notes raw 100% vs 98.895% effective) | `reports/reccmp/{ENGINE,STATUS,FIRE1}.json`; `notes/{ENGINE,status,fire1}.md`; `ref/rea/ida/{ISLAND/10001300,STATUS/10010090,FIRE1/100015F0}` | **closed**: STATUS `ResolveIni` 100.00% (пересобрано формой ISLAND; ниже 100% только документированный `STATUS::Execute` 98.92%); notes ENGINE/FIRE1 описывают фактические резиденты |
| R-008 | MAJOR | Устаревшая/ошибочная запись bug-log #39 (MENU ResolveApp) | MENU B03-F3 | `docs/original-engine-bugs.md` (нумерация 38→40, #39 отсутствует); current `?ResolveApp@LOCALIZED_PATH@@QAEXPBDPAD@Z`; `1000F410.asm` 0x1000f455 xor esi,esi; `notes/menu.md` | **closed**: ошибочная #39 снята (пропуск номера сохранён намеренно), #37 оставлена; notes согласованы |
| R-009 | MAJOR | Stale/contradictory current-state notes | TOWN B05-F01; MAP B06-F05; INTRODUCTION B10-M6; (+ MINOR drift across ~60 модулей) | `reports/reccmp/{TOWN,MAP,INTRODUCTION}.json`; notes; `reviews/NOTES-A.md`..`NOTES-E.md` | **closed**: notes синхронизированы (NOTES-A..E + ранее STATUS/CORE/B15), исторические pass-блоки помечены как исторические; хвостовой пробел `notes/map.md:2154` исправлен (`git diff --check` чист) |
| R-010 | MAJOR | Reconstruction artifacts: partial/view/overlay/raw-alias/API mirrors | ENGINE B01-F3/F4; CANNON-04; SKIP_TIME B19-10 | headers/sources §6.3; `notes/ENGINE.md`; AGENTS «Remove reconstruction artifacts» | **closed** (develop cleanup): `CANNON_ENTITY`/`SKIP_ENTITY` were removed earlier; ENGINE `ENGINE_3D_RENDERER`/`ENGINE_RENDER_DEVICE` overlay merged into `ENGINE` with layout offsets preserved (`test/unit/test_engine_layout.cpp`), `CollisionQueryWorkspace` folded into `CollisionQueryState`, raw-word view unions retained as the indexed field contract with compile-time size guards and layout tests, `CollisionQueryState` unions removed, `GeometryObject` replaced by `ENGINE_ENTITY`, and API mirrors aligned with `COMMON_H`. The remaining SKIP_TIME opaque world-data gaps were removed in the 2027-01-02 develop cleanup: internal-only `SKIP_TIME_WORLD_DATA` is compact, covered by `test/unit/test_skip_time_layout.cpp` and `test/behavior/test_skip_time_world.cpp`; SKIP_TIME rebuilt. |
| R-011 | MAJOR | Codegen-only dead code / UB / write-only locals under rule 2/C | Boarding B08-Boarding-M2; MAP B06-F04; WS_SLIDER B17-WS2-M09 | исходники/ref asm/notes (см. §6.3) | **closed** (develop cleanup): Boarding dead guards/unreachable returns removed; `WS_SLIDER::SetValue` now has explicit `return 0` matching the reference `eax=0` path; MAP write-only locals were removed, except the RNG-consuming `StartNewSector` block, whose original `roll`/`rand()` form was kept verbatim to preserve the random stream; WS_SLIDER/WS_PROGRESS #56 stack-overflow and sibling negative-length SET_TEXT/SET_STRING clamps were fixed in develop with `COMMON_H/message_text.h` (`CopyMessageText`). |
| R-012 | MINOR | LF-only C/C++ files | SAIL 5× (SAIL-02); ABORDAGE_LOADER 2× (B15-m03); DIALOG_TERMINAL f_link.cpp (B14-m06); drunkard c_load.cpp (B22-D-m2); FORT_CANNON d_gun.cpp (B23-m01) | побайтовая проверка/git (`git ls-files --eol`: w/crlf), AGENTS CRLF; `reviews/EOL.md` | **closed**: 8 файлов переведены в CRLF; SAIL/DIALOG_TERMINAL/drunkard/FORT_CANNON пересобраны, `.text` parity OK, reccmp --nolib построчно 0 отличий от baseline, datacmp 0 issues |
| R-013 | MINOR | Undocumented style-audit entries / naming / magic numbers | ENGINE F6/F7; ACTION_EDITOR B13-21; CANNON-05/06; SAIL-04; B05-F07; B08-Boarding-m1; B08-SQUAD-m1; B15-m02; B16-m3; B17-m03/m04; B19-20; B20-m07; B23-m03; B14-m07 | `style_rules_scan`, `docs/style-rules-audit.md` §8/§10, исходники; `reviews/STYLE.md` | **closed** (develop cleanup): all scoped ref-backed exceptions were fixed (named constants/fields, dead locals, helper labels, API-pair sizes, literal buffers, shared BSP/token/bearing helpers), all `#pragma optimize`/`inline_depth`/`auto_inline` directives removed, and remaining goto exceptions (`reload`/`restart`/`subdivide`/`send`) rewritten with equivalent control flow; virtual-slot names (`f2`/`v8`) and opaque layout placeholders remain documented naming exceptions. |
| R-014 | MINOR | Stale counts/folded names/line refs in notes & bug-log | почти все пачки (см. §6.4) | reports/reccmp, annotations, notes; `reviews/NOTES-A..E.md`, `reviews/R015-catalogue.md` | **closed-residual**: счётчики/folded-имена/line refs в notes синхронизированы (NOTES-A..E), #169 исправлен; остаточные исторические `DT_PATH`/классификация #36 и часть старых `файл:строка` в bug-log — принятый документационный долг (не влияет на поведение/reccmp; `reviews/BUGLOG-AUDIT.md`) |
| R-015 | MINOR | Catalogue/full-report/data drift (CRT markers not in full; WS_LIST STRING/GLOBAL; source snippet; marker audit) | B05-F03; B06-F07; B13-22; B16-m2; B17-m01; B12-m01; B06-F06/B16-m1 | `reports/reccmp/*_full.json`, `reccmp/annotations`, `docs/unmarked-debt.md`, `reviews/R015-catalogue.md` | **closed**: unmarked-debt обновлён (10368/10266/102, ref_inventory 105/105); TOWN 35/178 и MAP 54/217 CRT-only LIBRARY drift — доказанное link-closure ограничение full-отчёта; WS_LIST 15 STRING/datacmp 0; B13-12/B12-m01 в notes; B13-22 source-snippet исправлен; --nolib строки без изменений |
| R-016 | NOTE | Allowed residues/exception ledger | 193 raw/183 eff ниже 100%; 33 approved asm; 413 style candidates | reports/reccmp, `docs/style-rules-audit.md` §9.4/§10, per-batch residue tables; `test/behavior/`, `test/unit/test_r016_helpers.cpp`, `sd1_source/COMMON_H/*.h` | **closed** (develop 2027-01-02): все 33 approved inline-asm блока заменены эквивалентным C/C++ с behavior-тестами; 12 затронутых targets пересобраны; 193/183 reccmp-строки и 413 style-кандидатов — исторический baseline удалённых инструментов reccmp/style-scan (в develop не воспроизводятся); оставшиеся naming/opaque-layout исключения — `docs/style-rules-audit.md` §11 |
| R-017 | NOTE | Suppressed suspicions / coverage limits | B17 S1–S4; B10-n1; B18-N02; B20-N04; B21 N-01; B22 F-N1; B07/B12 flagged suspicions | `reviews/R017-suspicions.md` §6; `reviews/BUGLOG-AUDIT.md`; bug-log #510–#523 и дополнения #61/#94/#111/#114/#178/#202/#239/#357 | **closed**: все 37 строк классифицированы (17 a, 4 a-уже, 16 b, 0 c); 3 бывших (c) закрыты статическим анализом (Cinema OpenFile/Load — недостижимо в штатном потоке и shipped ANI; nsea BuildPatch — доказанный максимум 8704/4485 = capacity); подтверждённые дефекты внесены в bug-log #510–#523 |
| R-018 | NOTE | Concurrent post-review edits in working tree | docs/original-engine-bugs.md #390–#408, docs/style-rules-audit.md, 8 notes, EOL files | `git status --short`; `git diff --stat`; `project_totals.py`; `reviews/FINAL-SYNC.md` | **closed**: правки поглощены и проверены remediation-батчем (bug-log #390–#523, style-audit §10, notes sync, EOL 4 цели пересобраны/отчёты обновлены); рабочее дерево uncommitted, git-индекс пуст; коммит/пуш — по команде владельца |

**Develop cleanup (2027-01-02):** строки R-010/R-011/R-013 обновлены под фактическое состояние develop. Разделы §6.5–§6.6 — снимок ревью; актуальный перечень оставшихся naming/opaque-layout исключений — в `docs/style-rules-audit.md` §11. Исходные баги #56 и #509 исправлены и отмечены в `docs/original-engine-bugs.md`. R-016 закрыт следующим шагом: 33 inline-asm исключения заменены C/C++ под тестами `test/behavior` и `test/unit/test_r016_helpers.cpp`; также исправлены оригинальные баги в затронутых функциях #6/#43/#68/#72/#73/#79/#95/#96/#401/#411/#434 (статусы обновлены в `docs/original-engine-bugs.md`).
