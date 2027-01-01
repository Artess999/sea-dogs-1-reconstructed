# B13-TOOLS — независимое ревью декомпиляции

- **Дата:** 2027-01-01
- **SHA HEAD:** `901cec5fb5e5c0b6683d63331b333452833a8763`
- **Пачка:** B13-TOOLS — `TOOLS_TACTIC`, `TOOLS_SHIPEDITOR`, `TOOLS_LAUNCHER`, `ACTION_EDITOR`, `DAMAGE` (179 строк функций: 41 + 53 + 13 + 47 + 25)
- **Режим:** read-only. Исходники, `reports/reccmp`, `notes`, `plan.md`, `AGENTS.md`, `docs/`, `reccmp/`, `tools/` и git-индекс не изменялись; создан только этот файл. Вызов `ref_inventory.py --check-catalogue` штатно перезаписал git-ignored `reports/inventory/<T>.json` (в staged/tracked diff этого нет).
- **Состояние git при ревью:** `HEAD 901cec5…`; до работы были только untracked `docs/decompilation-review.md` и `reviews/`; `git diff`/`git diff --cached` пусты.

## 1. Сводная таблица по модулям

Метрики сняты из `reports/reccmp/<T>.json` (все отчёты новее последних правок исходников и analysis-сборок). Строки ниже 100%: `matching < 1.0`.

| Модуль | Accuracy / Progress | Implemented / function_count | Вердикт | Находки (B/M/m/N) | Кратко |
|---|---:|---:|---|---|---|
| TOOLS_TACTIC | 99.537183% / 99.537183% | 41 / 41 | **FINDINGS** | 0 / 4 / 1 / 1 | Ниже 100% только `TACTIC::DrawShips` 90.663058% и `TACTIC::Realize` 90.361446% (x87/register tie-breaks, разобраны); 4 непокрытых записи в bug-log по IDF, SaveTactic/BuildSaveBlock, LoadIslands/LoadNations и ProcessMessage(LPBYTE); 1 MINOR — устаревшие notes. |
| TOOLS_SHIPEDITOR | 100.000000% / 100.000000% | 53 / 53 | **FINDINGS** | 0 / 5 / 2 / 0 | Reccmp-закрытие 100%, 53/53 exact; 5 непокрытых bug-log дефектов (IDF, LoadNameTables, LoadGoods, OnControlChanged, ProcessMessage list activate), 1 MINOR — мёртвая empty-name проверка, 1 MINOR — устаревшие notes. |
| TOOLS_LAUNCHER | 99.033876% / 99.033876% | 13 / 13 | **ACCEPTED WITH RESIDUES** | 0 / 0 / 1 / 1 | Ниже 100% `BuildMenu` 95.675676% и `Load` 91.764706% — доказанные scheduler/register tie-breaks; `#330` сохранён; MINOR — устаревшие notes (числа и перепутанные имена строк), NOTE — подтверждение остатков. |
| ACTION_EDITOR | 99.858156% / 99.858156% | 47 / 47 | **FINDINGS** | 0 / 5 / 3 / 0 | Ниже 100% только `QUEST_FILE::ReadHeader` 93.333333% (block-placement, инструкции те же); 5 непокрытых bug-log дефектов (IDF, Build* stack copies, .dlg header/records, path buffers, uninit `m_building`), 3 MINOR (magic offset `m_buffer+6`, неверный source-snippet в отчёте, устаревшие notes/ссылки). |
| DAMAGE | 100.000000% / 100.000000% | 25 / 25 | **FINDINGS** | 0 / 1 / 1 / 1 | Reccmp-закрытие 100%, 25/25 exact; 1 непокрытый bug-log дефект (`MoveByNormal`/`Normalize` деление на нуль при вырожденном треугольнике); 1 MINOR — устаревшие/противоречивые notes; 1 NOTE — локальные view-структуры геометрии. |

Итого: **0 BLOCKER / 15 MAJOR / 8 MINOR / 3 NOTE**.

## 2. Находки

Классификация: **MAJOR** — существенное отклонение качества/правила или пропущенный оригинальный баг (в этом ревью все MAJOR — это отсутствующие записи в `docs/original-engine-bugs.md`; поведение в исходниках сохранено как в `ref`); **MINOR** — неточности docs/style без влияния на приёмку; **NOTE** — наблюдение.

### 2.1. Подтверждённые находки

#### TOOLS_TACTIC

**B13-01 (MAJOR, TOOLS_TACTIC) — не зафиксированы баги IDF-класса**  
- Файл: `sd1_source/TOOLS_TACTIC/c_idf.cpp:25-136` (`IDF::Open` 25-48, `Close` 50-63, `LoadIndex` 65-90, `LoadRecord` 92-136), `IDF::~IDF` 20-23.  
- Суть: `Open` при сбое `ReadFile`/`LoadIndex` возвращает 0, оставляя открытый `m_hFile` и частичные `m_offsets`/`m_keys` (повторный `Open` перезаписывает handle без закрытия); `Close`/деструктор проверяют только `if (m_hFile)` и вызывают `CloseHandle(-1)` после неудачного `CreateFileA`; `LoadRecord` проверяет только `recordIndex >= m_recordCount` (отрицательный индекс читает `m_offsets[-1]`), а cache-hit возвращает 1 без записи `m_currentRecord`; `strcpy(m_filename, filename)` без ограничения `MAX_PATH`.  
- Доказательство: `ref/rea/ida/TOOLS_TACTIC/asm/10001C00.asm` — early return 0 на `0x10001c62` и `0x10001c74` без `CloseHandle`/`free`; `0x10001c79..0x10001ca0` `rep movs` в `m_filename` без границы; `10001CD0.asm` `0x10001cd6..0x10001ce1` — `cmp eax,0; jz` и сразу `CloseHandle` (нет сравнения с `-1`); `10001D30.asm` `0x10001d7b..0x10001d8e` — сбой второго `malloc` возвращает без освобождения `m_offsets`; `10001E00.asm` `0x10001e22` только `jl` (нет проверки `<0`), `0x10001e6c` `[edi+esi*4]`; cache-hit `0x10001ea3..0x10001ee7` не пишет `+0x221A4` (`m_currentRecord`), не-кэш пишет на `0x10001f2e`. Отчёт: `TOOLS_TACTIC::IDF::*` строки 1.0 (100%).  
- Рекомендуемое действие: добавить запись в `docs/original-engine-bugs.md` по образцу #81/#200/#222/#344/#373 (поведение уже сохранено).

**B13-02 (MAJOR, TOOLS_TACTIC) — не зафиксированы переполнения в `TACTIC::SaveTactic`/`BuildSaveBlock`**  
- Файл: `sd1_source/TOOLS_TACTIC/d_entity.cpp:300-304, 309-338` (`BuildSaveBlock` копии `m_ourShipNames`/`m_enemyShipNames` 256 байт в `m_save.ourNames`/`enemyNames` 64 байта; `SaveTactic` `sprintf(pathBuffer[256], "RESOURCE\\TACTICS\\%s.tct", profileName)`, `sprintf(pathBuffer, "%s.tct", profileName)`, `strcpy(m_tacticName[MAX_PATH], profileName)` с текстом из edit-контрола).  
- Доказательство: `ref/rea/ida/TOOLS_TACTIC/asm/10002C70.asm` — `0x10002ccb call _sprintf` в stack-buffer, `0x10002d2d call _sprintf`, `0x10002d7f..0x10002d89 rep movsd/rep movsb` в `m_tacticName` без длины (ref row `0x10002c70` = 1.0); `10002910.asm` (`BuildSaveBlock`, row 1.0) копирует имена без проверки. `#224` покрывает только `LoadTactic`.  
- Рекомендуемое действие: добавить запись в bug-log.

**B13-03 (MAJOR, TOOLS_TACTIC) — не зафиксированы `LoadIslands`/`LoadNationsInto` (границы и NULL)**  
- Файл: `sd1_source/TOOLS_TACTIC/e_draw.cpp:9-32, 261-278` (`m_forts[islandCount]` без `< TACTIC_FORT_COUNT(64)`, `m_nations[nationIndex]` без `< TACTIC_NATION_CAPACITY(16)`; `idf.FindField(...,"class")` и `"nation"` без проверки NULL передаются в `strcpy`/`sscanf`; `LoadIslands` также не проверяет поле `"class"` перед `strcpy`).  
- Доказательство: `ref/rea/ida/TOOLS_TACTIC/asm/10003B50.asm` — `0x10003b8e..0x10003c32`: цикл по `FindField` без сравнения счетчика с 64, `0x10003bf7 call FindField("class")` → без `test` сразу `repne scasb/rep movs` (`0x10003bfe..0x10003c26`), `0x10003c2c call FindField("nation")` → `push eax; call _sscanf` (`0x10003c31..0x10003c32`); `10003C70.asm` (inlined LoadNations) без ограничения 16. Отчёт: `LoadIslands` 1.0, `BuildUI` 1.0.  
- Рекомендуемое действие: добавить запись в bug-log (с оговоркой, что shipped IDF укладывается в ёмкости).

**B13-04 (MAJOR, TOOLS_TACTIC) — не зафиксированы неограниченные индексы в `TACTIC::ProcessMessage(LPBYTE)`**  
- Файл: `sd1_source/TOOLS_TACTIC/d_entity.cpp:465-663`: `eventValue`/`value` из payload используются как индексы `m_ourShipNames[eventValue]` (500/502), `m_enemyShipNames[eventValue]` (512/514), `g_strWeatherNames[eventValue]` (532), `m_forts[eventValue]` (551-552), `m_nations[eventValue]` (558), `m_ourShipNames[value]`/`m_enemyShipNames[value]` (636/647) с проверкой только `>= 0`; `strcpy(m_selectedName, cursor.PeekText())` (491) без границы `m_selectedName[256]`.  
- Доказательство: `ref/rea/ida/TOOLS_TACTIC/asm/10004BB0.asm` (row 1.0; `ProcessMessage` 0x10004BB0, 1393 байт); сравнение только с нулём/отрицательностью видно в исходной форме; `m_selectedName` / массивы индексируются без сравнения с 8/64/16/4.  
- Рекомендуемое действие: добавить запись в bug-log (OOB read/write по payload-сообщению).

**B13-05 (MINOR, TOOLS_TACTIC) — устаревшие/противоречивые `notes/tools_tactic.md`**  
- Файл: `notes/tools_tactic.md:5-8, 96-98, 102, 180-183, 232-258`.  
- Суть: текущий отчёт 41/41, 99.537183% (39 exact), но notes в историческом блоке пишут raw matching `BuildSaveBlock`/`LoadTactic` 0.9960/0.9971 (сейчас обе строки 1.0), `datacmp 351 variables` (live 37/0), «314 module string globals» (в каталоге 315 `STRING`); описание `Entity` как «slot 0 regular virtual Entity::Delete(dword)» устарело (в `COMMON_H/entity.h` slot 0 — виртуальный деструктор; фактические строки/аннотации: `?Init@Entity`, `?ProcessMessage@Entity`, `?Realize@Entity`, `?ProcessMessage@Entity@@UAEJKKK@Z`, `??_GEntity`).  
- Доказательство: `reports/reccmp/TOOLS_TACTIC.json` (все 39/41 exact), `reccmp/annotations/TOOLS_TACTIC.cpp` (315 STRING), live `reccmp-datacmp` = 37 variables / 0 issues.  
- Рекомендуемое действие: обновить notes до текущего состояния (не влияет на приёмку).

**B13-06 (NOTE, TOOLS_TACTIC) — остатки 90.66%/90.36% подтверждены как tie-breaks**  
- Файлы: `reports/reccmp/TOOLS_TACTIC.json` diff для `0x10003210 TACTIC::DrawShips` и `0x100037a0 TACTIC::Realize`; `notes/tools_tactic.md:50-98`.  
- Наблюдение: в diff присутствуют все вызовы (`InitQuad`, `DrawProjectedTriangles`, `DrawShips` и т. д.), отличия — порядок x87-инструментов, spill/reload, размещение аргумента `InitQuad` по регистрам и branch displacement; пропущенных операторов/вызовов не найдено. Замечание не требует исправлений.

#### TOOLS_SHIPEDITOR

**B13-07 (MAJOR, TOOLS_SHIPEDITOR) — не зафиксированы баги IDF-класса**  
- Файл: `sd1_source/TOOLS_SHIPEDITOR/b_idf.cpp:22-148` (`IDF::Open` 37-60, деструктор 22-35, `Close` 62-75, `LoadIndex` 77-102, `LoadRecord` 104-148).  
- Суть: те же дефекты, что B13-01: Open не закрывает handle/не освобождает массивы при сбое `ReadFile`/`LoadIndex`; деструктор/`Close` вызывают `CloseHandle(-1)`; `LoadIndex` при сбое второго `malloc` оставляет `m_offsets`; `LoadRecord` принимает отрицательный индекс и cache-hit не обновляет `m_currentRecord`; `strcpy(m_filename, filename)` без границы.  
- Доказательство: `ref/rea/ida/TOOLS_SHIPEDITOR/asm/100016E0.asm` (CreateFile `0x100016fb`, ReadFile `0x10001738`, вызов `LoadIndex` `0x1000174b`, `rep movs` filename `0x10001774/1780`), `100017B0.asm` (`0x100017c1 CloseHandle` по ненулевому handle), `10001810.asm` (`_malloc` `0x10001840/185b`, нет free при сбое второго), `100018E0.asm` (`0x100018e0`..: `jl` без проверки отрицательного индекса; cache-hit возврат без записи `m_currentRecord`; в не-кэш ветке запись). Отчёт: `IDF::*` 1.0.  
- Рекомендуемое действие: добавить запись в bug-log.

**B13-08 (MAJOR, TOOLS_SHIPEDITOR) — не зафиксированы переполнения `SHIP_EDITOR::LoadNameTables`**  
- Файл: `sd1_source/TOOLS_SHIPEDITOR/f_main.cpp:15-46`: циклы `goodsIndex < recordCount` и `itemIndex < recordCount` пишут в `g_goods[PLAYER_GOODS_CAPACITY=128][PLAYER_GOODS_NAME_CAPACITY=32]` / `g_items[...]` без ограничения `recordCount` и `strcpy` значения IDF (до 64 байт) в 32-байтную строку.  
- Доказательство: `ref/rea/ida/TOOLS_SHIPEDITOR/asm/10003620.asm` — цикл `0x10003672..0x100036ae` (`ebx < [recordCount]` без сравнения с 128, `add ebp,20h`), `rep movsd/rep movsb` длиной из `strlen(name)` в `0x1000369b/36a2`; второй цикл `0x100036f4..0x10003730`; в конце `Close`/деструктор. Отчёт: `SHIP_EDITOR::LoadNameTables` 1.0.  
- Рекомендуемое действие: добавить запись в bug-log.

**B13-09 (MAJOR, TOOLS_SHIPEDITOR) — не зафиксированы unchecked `FindField` в `SHIP_EDITOR::LoadGoods`**  
- Файл: `sd1_source/TOOLS_SHIPEDITOR/f_main.cpp:60-69`: `filename = idf.FindField(goodIndex,"filename")` без NULL-проверки передаётся в `sprintf(..., "%s", filename)`; результаты `FindField(...,"type")` и `FindField(...,"weight")` без проверки передаются в `sscanf` (NULL input → падение/мусор).  
- Доказательство: `ref/rea/ida/TOOLS_SHIPEDITOR/asm/10003800.asm` — `0x100038a3 call FindField("filename")` → `0x100038a8 mov esi,eax` → `0x100038ae push esi; call _sprintf` без `test`; `0x100038e3 call FindField("type")` → `0x100038e8 push eax; call _sscanf` без `test`; `0x10003907 call FindField("weight")` → `0x1000390c push eax; call _sscanf` без `test`. Отчёт: `LoadGoods` 1.0.  
- Рекомендуемое действие: добавить запись в bug-log.

**B13-10 (MAJOR, TOOLS_SHIPEDITOR) — не зафиксированы OOB/uninitialized в `SHIP_EDITOR::OnControlChanged`**  
- Файл: `sd1_source/TOOLS_SHIPEDITOR/f_main.cpp:238-331`: `GAME_SHIP *ship = &g_world.m_ships[value]` (245) без проверки `value` в `[0, m_shipCount)`; в ветке `m_weaponSpin` (292-303) при `value` вне 0..3 `textBuffer` не инициализируется, но затем `strlen(textBuffer)` и отправка строки.  
- Доказательство: `ref/rea/ida/TOOLS_SHIPEDITOR/asm/10004260.asm` — `0x10004292..0x1000429e` адресация `value*0xE0 + dword_10033E00` без сравнения; `0x100044fd..0x10004557`: ветки для 0/1/2/3, при остальных `jnz 0x1000455E` пропускает установку `edx`/копирование в `Buffer`, а `0x10004564` уже берёт `lea eax,[esp+Buffer]` и делает `strlen`/отправку без инициализации. Отчёт: `OnControlChanged` 1.0.  
- Рекомендуемое действие: добавить запись в bug-log (OOB read по индексу элемента управления; uninitialized stack read при значении вне диапазона).

**B13-11 (MAJOR, TOOLS_SHIPEDITOR) — не зафиксировано переполнение stack-буфера в `ProcessMessage` (list activate)**  
- Файл: `sd1_source/TOOLS_SHIPEDITOR/f_main.cpp:524-543` (529): `sprintf(pathBuffer[256], "RESOURCE\\SHIPS\\%s", cursor.PeekText())` с неограниченным текстом payload; `#311` покрывает только `UpdateFromControls`/`SaveShip`.  
- Доказательство: `ref/rea/ida/TOOLS_SHIPEDITOR/asm/10005020.asm` — `0x10005077 add edi,0Ch` (payload), `0x1000507a..0x10005088` `_sprintf` в stack `Buffer` (`RESOURCE\\SHIPS\\%s`) без проверки длины; далее `DeleteFileA`. Отчёт: `ProcessMessage` 1.0.  
- Рекомендуемое действие: добавить запись в bug-log.

**B13-12 (MINOR, TOOLS_SHIPEDITOR) — мёртвая проверка empty-name в `PLAYER::GetGoodsCount`/`AddGoodsCount`**  
- Файл: `sd1_source/TOOLS_SHIPEDITOR/d_state.cpp:64-109` (72, 93): `if (!(m_goodsNames[itemIndex]))` проверяет указатель на строку (`char[32]` decay) — всегда ненулевой, а не первый байт строки; ранний выход на пустой записи не работает (сканируются все 128 записей; поиск пустого имени вернёт `m_ship.m_goods[0]`).  
- Доказательство: `ref/rea/ida/TOOLS_SHIPEDITOR/asm/10001CF0.asm` `0x10001d08..0x10001d12` — `lea eax,[ebx+0A58h]; add eax,esi; test eax,eax; jz` (адрес строки, не байт); аналогично `10001D60.asm`. `#310` описывает только clamp не того массива в `AddGoodsCount`.  
- Рекомендуемое действие: дополнить bug-log (запись/примечание к #310 или новая низкоприоритетная запись).

**B13-13 (MINOR, TOOLS_SHIPEDITOR) — устаревшие `notes/tools_shipeditor.md`**  
- Файл: `notes/tools_shipeditor.md:5, 17-30, 40-41, 135-160`.  
- Суть: notes заявляют `datacmp 13 variables` и `13 GLOBAL`, `313 STRING`; live `reccmp-datacmp` = **16 variables / 0 issues**, в аннотации 16 `GLOBAL` и 310 `STRING`; имена классов `SHIP_EDITOR_IDF`, `SHIP_EDITOR_WORLD`, `SHIP_EDITOR_TIME`, `SHIP_EDITOR_STATE` устарели (текущий report/annotations: `IDF`, `WORLD_DATA`, `GAME_DATE`, `PLAYER`); `$E4/$E2/$E9/$E7` в notes против `$CRT_CPP_Initializer(1..4)` в текущем report.  
- Доказательство: `reports/reccmp/TOOLS_SHIPEDITOR.json` / `_full.json`, `reccmp/annotations/TOOLS_SHIPEDITOR.cpp`, live `reccmp-datacmp`, `notes/tools_shipeditor.md`.  
- Рекомендуемое действие: актуализировать notes.

#### TOOLS_LAUNCHER

**B13-14 (MINOR, TOOLS_LAUNCHER) — устаревшие числа и перепутанные имена в `notes/tools_launcher.md`**  
- Файл: `notes/tools_launcher.md:3-8, 31-45, 127-129, 216`.  
- Суть: notes указывают Accuracy 98.99%, `BuildMenu` 95.14, тогда как live report: 99.033876%, `BuildMenu` 95.675676%, `Load` 91.764706%; таблица строк 39-45 называет `0x10001150` `Realize(delta)` (символ `?Realize@...`), `0x10001240` — `f5`, `0x10001380` — `f4`, а текущие report/annotations: `0x10001150` = `TOOLS_LAUNCHER::Execute`, `0x10001240` = `ProcessMessage(unsigned long,unsigned long,unsigned long)`, `0x10001380` = `TOOLS_LAUNCHER::Realize`. В `docs/style-rules-audit.md:3024` уже указано 95.68, т.е. расхождение только в notes.  
- Доказательство: `reports/reccmp/TOOLS_LAUNCHER.json`, `reccmp/annotations/TOOLS_LAUNCHER.cpp:25-39, 42-52`, notes.  
- Рекомендуемое действие: актуализировать notes (имена строк и проценты); `#330` в bug-log корректен.

**B13-15 (NOTE, TOOLS_LAUNCHER) — остатки 95.68%/91.76% подтверждены как tie-breaks**  
- Доказательство: `reports/reccmp/TOOLS_LAUNCHER.json` diff `0x10001390 BuildMenu` (3 группы: register rotation/hoist `GetScreenSize`/`AddCamera`, все вызовы на месте) и `0x10001600 Load` (register/lea swap, все вызовы и store на месте); `notes/tools_launcher.md:126-161`. Дополнительных оригинальных дефектов, кроме уже записанного `#330`, не найдено.

#### ACTION_EDITOR

**B13-16 (MAJOR, ACTION_EDITOR) — не зафиксированы баги IDF-класса**  
- Файл: `sd1_source/ACTION_EDITOR/action_idf.cpp:19-164` (`Open` 34-56, `Close` 58-71, `LoadIndex` 73-98, `LoadRecord` 100-144, деструктор 19-32).  
- Суть: тот же набор, что B13-01/B13-07: Open failure leak handle/allocations; `CloseHandle(-1)`; `LoadIndex` partial allocation; `LoadRecord` negative index + cache-hit без `m_currentRecord`; `strcpy(m_filename, filename)` unbounded.  
- Доказательство: `ref/rea/ida/ACTION_EDITOR/asm/100042C0.asm` (CreateFile `0x100042db`, ReadFile `0x10004318`, LoadIndex `0x1000432b`, `rep movs` `0x10004354/4360`), `10004390.asm` (`0x100043a1 CloseHandle`), `100043F0.asm` (`_malloc` `0x10004420/443b`), `100044C0.asm` (`jl` без `<0`, cache-hit vs `0x100045e2..0x10004685`); отчёт: `IDF::*` 1.0.  
- Рекомендуемое действие: добавить запись в bug-log.

**B13-17 (MAJOR, ACTION_EDITOR) — не зафиксированы unbounded `strcpy` из `m_buffer` в stack-буферы Build*-функций**  
- Файл: `sd1_source/ACTION_EDITOR/ACTION_EDITOR.cpp`: `BuildDialogs` 671 (`folderName[256]`), `BuildQuests` 712 (`questFileName[256]` из `m_buffer + 6`), `BuildDialogNodes` 745/750 (`folderName[256]`, `dialogFile[256]`), `BuildDialogLinks` 792/797/803 (`folderName`, `dialogFile`, `linkName[256]`). Источник — `m_buffer[0x4097]` (до 16 КБ текста из `.act`).  
- Доказательство: `ref/rea/ida/ACTION_EDITOR/asm/100032D0.asm` (BuildQuests): `0x10003438/3441 rep movsd/rep movsb` копия из `m_buffer+6`; `100034F0.asm` (BuildDialogNodes): `0x1000365c/3663` и `0x100036a1/36aa`; `100037C0.asm` (BuildDialogLinks): `0x1000392c/3933`, `0x10003976/397f`, `0x100039d9/39e0`; `10002FD0.asm` (BuildDialogs) аналогично. Отчёт: все перечисленные строки 1.0.  
- Рекомендуемое действие: добавить запись в bug-log (stack overflow по данным .act).

**B13-18 (MAJOR, ACTION_EDITOR) — не зафиксированы unvalidated `.dlg` counts/records и ignored ReadFile в BuildDialogNodes/BuildDialogLinks**  
- Файл: `sd1_source/ACTION_EDITOR/ACTION_EDITOR.cpp:753-783, 805-858` (код 759-764, 811-823): `ReadFile(file, headerData, sizeof(headerData), &bytesRead, NULL)` и `ReadFile(file, recordData, sizeof(recordData), ...)` без проверки результата; цикл `for (... < headerData[0])` использует непроверенный счётчик из файла; `recordData` может быть частично/полностью неинициализирован при коротком файле, после чего `strlen(nodeName)`/`strcmp` и `*(dword*)recordData` / loop `entryIndex` читают/сканируют непроверенные данные.  
- Доказательство: `ref/rea/ida/ACTION_EDITOR/asm/100034F0.asm` — `0x10003722 call ReadFile` (header 0x108 байт), `0x10003728 mov eax,[Buffer]; test/jle` затем `0x10003794..0x1000379e` цикл по счётчику `[Buffer]`; `0x1000374a call ReadFile` (record 0x894 байт) без `test`; `0x10003757..0x1000376a` `repne scasb` по `recordData+4`; тот же рисунок `100037C0.asm` `0x10003a3c/3a6b`, цикл `0x10003b1e..3b24`, `entryIndex` `0x10003ab4..3b0f`. Отчёт: обе строки 1.0.  
- Рекомендуемое действие: добавить запись в bug-log (OOB/uninitialized read/crash на повреждённом `.dlg`).

**B13-19 (MAJOR, ACTION_EDITOR) — не зафиксированы переполнения path-буферов вне `#185`**  
- Файл: `sd1_source/ACTION_EDITOR/ACTION_EDITOR.cpp`: `BuildMenu` 394 `wsprintfA(g_fileName[260], " [ %s ] ", m_name[260])` (даже при корректном `m_name` из 259 символов выход 6 байт сверх `g_fileName`); `SaveAction` 955-956 и `DeleteActionRecord` 977-978 — `wsprintfA(fileName[MAX_PATH], "RESOURCE\\ACTIONS\\%s", m_name); strcat(fileName, ".act")`; `BuildActionContent` 476 и `LoadActionRecord` 514 — `wsprintfA(fileName[256], "RESOURCE\\ACTIONS\\%s", name)`.  
- Доказательство: `ref/rea/ida/ACTION_EDITOR/asm/10001C30.asm` (BuildMenu) `0x10001d14 call wsprintfA` в глобальный буфер `g_fileName` (`0x1000b3a8`, 260 байт); `10003D00.asm` SaveAction `0x10003d71 wsprintfA`; `10003E50.asm` DeleteActionRecord `0x10003e6f wsprintfA`; `10002160.asm` BuildActionContent `0x10002299 wsprintfA`; `100023B0.asm` LoadActionRecord `0x100023da wsprintfA`. `#185` описывает только `ProcessMessage` (`m_name`/stack `filePath`).  
- Рекомендуемое действие: добавить запись/дополнить #185.

**B13-20 (MAJOR, ACTION_EDITOR) — не зафиксировано чтение неинициализированного `m_building` в `ProcessMessage`**  
- Файл: `sd1_source/ACTION_EDITOR/ACTION_EDITOR.cpp:101` (`if (m_building || !pData) return 0;`); `m_building` записывается только в `Execute` (`:88 m_building = 0`) и позже присваивается 1 в `ProcessMessage` (`:154`); `Init` (`:25-84`) и `CreateEntity` (`:20-23`) его не инициализируют.  
- Доказательство: `ref/rea/ida/ACTION_EDITOR/asm/10001000.asm` (CreateEntity) — `operator new(0x46E0)`, конструктор `QUEST_FILE` по `+0x8C`, установка vtable, поля `m_building` (`+0x46D4`) не пишет; `100010E0.asm` (Init) записи `+46D4h` отсутствуют (ближайшие `+46D8h` и `+46D0h`); `10001340.asm` (Execute) `mov dword ptr [ecx+46D4h],0`; `10001390.asm` (ProcessMessage) `0x1000139c mov eax,[ebp+46D4h]; test eax,eax; jnz` — чтение до первого `Execute`.  
- Рекомендуемое действие: добавить запись в bug-log (UB/пропуск или обработка сообщений по случайному значению до первого Execute).

**B13-21 (MINOR, ACTION_EDITOR) — magic byte offset `m_buffer + 6`**  
- Файл: `sd1_source/ACTION_EDITOR/ACTION_EDITOR.cpp:712`: `strcpy(questFileName, m_buffer + 6);` — сырой байтовый offset 6 (поле типа + dword длины + 1) вместо именованного offset/typed view; `docs/style-rules-audit.md` §8.47 фиксирует candidate=0 после шести правок, но этот литерал остался; ref `100032D0.asm` `0x10003415..0x10003441` копирует из `this+63Eh` (`m_buffer+6`).  
- Доказательство: исходник, `ref/rea/ida/ACTION_EDITOR/asm/100032D0.asm`, style-audit §8.47.  
- Рекомендуемое действие: ввести именованный offset (`sizeof(dword)+2` / константу раскладки) или типизированное представление; перепроверить строку на codegen.

**B13-22 (MINOR, ACTION_EDITOR) — неверный встроенный source-snippet в `reports/reccmp/ACTION_EDITOR.json`**  
- Файл: `reports/reccmp/ACTION_EDITOR.json` (и `ACTION_EDITOR_full.json`) для строки `0x10004a90 QUEST_FILE::ReadHeader`: `// sd1_source/QUEST_EDITOR/quest_file.cpp:471-495`, тело содержит `g_questPathFormatHeaderRead`; текущий исходник — `sd1_source/ACTION_EDITOR/action_quest.cpp:123-147` с `g_questPathFormatHeader`; машинный diff отчёта ссылается на `g_questPathFormatHeader (DATA)` (т.е. строка/байты актуальны, перепутан только источник). Причина в `tools/reccmp/add_source.py`: `find_source_by_name` сначала добавляет файл по эвристике `owner -> quest_file.cpp` (находит `sd1_source/QUEST_EDITOR/quest_file.cpp`), и только потом `module_source_files` своей папки.  
- Доказательство: `reports/reccmp/ACTION_EDITOR.json` source field; сравнение с `sd1_source/ACTION_EDITOR/action_quest.cpp:123-147`; `tools/reccmp/add_source.py:678-710` (`owner = owner_name(name)` → `index.get(f"{owner.lower()}{suffix}")`).  
- Рекомендуемое действие: поправить приоритет `add_source.py` (сначала module files) и перегенерировать snippets; на метрики не влияет.

**B13-23 (MINOR, ACTION_EDITOR) — устаревшие имена/ссылки в `notes/action_editor.md` и bug-log**  
- Файл: `notes/action_editor.md:38-43, 54-102, 179-190, 372-392`; `docs/original-engine-bugs.md:2364-2413`.  
- Суть: notes и function map используют старые имена `ACTION_QUEST_FILE`, `ACTION_QUEST_RECORD`, `ACTION_IDF`, тогда как текущий report/annotations: `QUEST_FILE`, `QUEST_RECORD`, `IDF`; в `notes/action_editor.md` даны номера строк для #179-181/#185, которые сдвинулись на 1-3 строки (например #179: 490-491/524-525 → текущие 491-492/525-526; #181: 862-941 → 863-943; #185: 271-290 → 272-292); сами дефекты и «preserved» статусы верны.  
- Доказательство: `reports/reccmp/ACTION_EDITOR.json`, `reccmp/annotations/ACTION_EDITOR.cpp`, текущий `ACTION_EDITOR.cpp`/`action_quest.cpp`.  
- Рекомендуемое действие: актуализировать notes/ссылки.

#### DAMAGE

**B13-24 (MAJOR, DAMAGE) — не зафиксировано деление на нуль в `DAMAGE::MoveByNormal`/`Normalize`**  
- Файл: `sd1_source/DAMAGE/b_damage.cpp:717-724, 733-745`: `float magnitude = sqrt(vec.x*vec.x + ...); float inv = 1.0f / magnitude;` (без проверки `magnitude == 0`); `MoveByNormal` вызывает `Normalize(faceNormal)` после `MakeCross` (для коллинеарного/вырожденного треугольника cross product = 0 → `inv = +inf`, `0 * inf = NaN` в координатах трёх вершин). `SetStain`/`RestoreStain` проверяют только `aSize != 0`/`lenBsq != 0` (длины рёбер), но не коллинеарность.  
- Доказательство: `ref/rea/ida/DAMAGE/asm/10002B00.asm` — `0x10002c94 fsqrt`, `0x10002c96 fstp [ebp+var_A8]`, `0x10002c9c fld ds:flt_1000838C`, `0x10002ca2 fdiv [ebp+var_A8]` без сравнения/проверки на нуль; далее `0x10002cf9..0x10002d02` `fadd/fstp [eax]/[eax+4]` добавляют результат к вершинам. Отчёт: `MoveByNormal` 1.0 (25/25 exact).  
- Рекомендуемое действие: добавить запись в `docs/original-engine-bugs.md` (деление на нуль/NaN при вырожденном треугольнике; поведение сохранить).

**B13-25 (MINOR, DAMAGE) — устаревшие/противоречивые `notes/damage.md`**  
- Файл: `notes/damage.md:3-8, 41-53, 76-81, 133-149, 151-170, 277-289, 303-305`.  
- Суть: верхние разделы заявляют `15 variables` (в том же файле в style section и current string-global state — `14`; live `reccmp-datacmp` = 14 variables / 0 issues), `hole.tf` как «global `char[8]`» (сейчас в исходнике строковый литерал и `STRING`-маркер `0x1000a030`), имена `DAMAGE_BASE`/`Set6`/`Set6` и «slot3 `Execute` реализован как `DAMAGE::Realize`, slot4 — `f4`» (текущий report/annotations: `GAME_ENTITY`, `GAME_ENTITY::SetAllValues`, `DAMAGE::Execute`, `DAMAGE::Realize`; `?f4@DAMAGE` отсутствует), `DAMAGE_VIEW` (сейчас используется `ENGINE_CAMERA_RECORD` из `camera.h`).  
- Доказательство: `reports/reccmp/DAMAGE.json`, `_full.json`, `reccmp/annotations/DAMAGE.cpp:75-111`, live `reccmp-datacmp`.  
- Рекомендуемое действие: актуализировать notes.

**B13-26 (NOTE, DAMAGE) — локальные view-структуры геометрии**  
- Файл: `sd1_source/DAMAGE/DAMAGE.h:66-91`: `DAMAGE_QUERY` (`unk_04[24]`, `unk_68[5]`), `DAMAGE_GEOMETRY_VTABLE` (`unk_00[22]`), `DAMAGE_MODEL_OBJECT` (`pad_000[0x118]`).  
- Наблюдение: это частичные view-структуры внутренних объектов geometry/model engine; смещения подтверждены вызовами (`m_vtable+0x58`, `m_geometry` на +0x118; ref `10001DB0.asm`/`10002710.asm`, отчёт 1.0), поэтому на приёмку не влияют, но при появлении общих типов ENGINE их стоит заменить/документировать (аналогично замечаниям по view-артефактам в других пачках).

### 2.2. Непроверенные подозрения

- Для `TOOLS_LAUNCHER` других дефектов, кроме `#330`, не подтверждено: частично инициализированный `ENGINE_CAMERA_RECORD` (`m_flags=1`, `m_rect`) копируется в `LAYER::AddCamera`, но `AddCamera` обнуляет/нормализует остальные поля по флагу (m_entityA/B=-1, vecA/B=0, fov=1.22, unk=-0), поэтому влияния не найдено.  
- `ACTION_EDITOR::BuildActionList`/`BuildDialogs`: `fileName[strlen(fileName)-extensionLength] = 0` может дать отрицательный индекс для очень короткого имени файла (например, `*.*` при `extensionLength=2` и имени из 1 символа) — теоретический stack-OOB, но достижимость на shipped-данных не проверялась; отдельно не выделено.

## 3. Проверено и чисто

- **Метрики и строки ниже 100%** (live `reports/reccmp/*.json`):  
  - TOOLS_TACTIC 41/41, 99.537183%, exact 39; ниже 100: `0x10003210 TACTIC::DrawShips` 0.9066305819, `0x100037a0 TACTIC::Realize` 0.9036144578; обе объяснены в `notes/tools_tactic.md:50-94`; diff payloads проверены — все вызовы/операции на месте, отличия compiler tie-break.  
  - TOOLS_SHIPEDITOR 53/53, 100.000000%, exact 53; ниже 100 нет.  
  - TOOLS_LAUNCHER 13/13, 99.033876%, exact 11; ниже 100: `0x10001390 BuildMenu` 0.9567567568, `0x10001600 Load` 0.9176470588; объяснены notes:126-161; diff payloads проверены.  
  - ACTION_EDITOR 47/47, 99.858156%, exact 46; ниже 100: `0x10004a90 QUEST_FILE::ReadHeader` 0.9333333333; объяснено notes:372-392; ref asm `10004A90.asm` показывает тот же набор инструкций, отличие только в размещении/ветвлении блока `return 0`; в отчёте неверный source-snippet (B13-22).  
  - DAMAGE 25/25, 100.000000%, exact 25; ниже 100 нет.  
- **datacmp:** TOOLS_TACTIC 37 vars / 0 issues; TOOLS_SHIPEDITOR 16 / 0; TOOLS_LAUNCHER 1 / 0; ACTION_EDITOR 7 / 0; DAMAGE 14 / 0 (live `reccmp-datacmp --all --verbose`).  
- **verexp:** пуст для всех пяти (`reccmp-verexp`).  
- **vtables:** TOOLS_TACTIC 3/3 100%, TOOLS_SHIPEDITOR 5/5 100%, TOOLS_LAUNCHER 2/2 100%, ACTION_EDITOR 3/3 100%, DAMAGE 3/3 100% (`reccmp-vtable`).  
- **annotations_lint --strict:** exit 0 (весь проект); маркеры FUNCTION/LIBRARY/VTABLE/GLOBAL/STRING присутствуют; все FUNCTION `SYMBOL`-имена присутствуют в наших analysis PDB (41/53/13/47/25); `ref_inventory --check-catalogue` для всех пяти — exit 0, missing module body = 0 (TOOLS_TACTIC 207 bodies/41 module markers; TOOLS_SHIPEDITOR 323/53; TOOLS_LAUNCHER 122/13; ACTION_EDITOR 158/47; DAMAGE 211/25). Замечание: часть LIBRARY-маркеров (34/98/0/22/1 соответственно) отсутствует в наших PDB как CRT/IDA-имена; на `--nolib` и приёмку не влияет.  
- **blindspots.py:** TOOLS_TACTIC gap-unexplained 1 (0 non-padding bytes), blind 0; TOOLS_SHIPEDITOR gap-unexplained 2 (0 non-padding bytes), blind 0; TOOLS_LAUNCHER gap-unexplained 0, 97 blind (все CRT/library); ACTION_EDITOR gap-unexplained 1 (0 non-padding bytes), blind 0; DAMAGE gap-unexplained 1 (0 non-padding bytes), 152 blind (все CRT/library/SEH); Ghidra-only 0 у всех пяти.  
- **structure_audit.py:** `structure_only_strong` 0 у всех пяти; в модульных диапазонах нет span класса `code`/`unclassified`: TOOLS_TACTIC в диапазоне только padding `0x10003781(3)`, `0x10003786(2)`; TOOLS_SHIPEDITOR первый span `0x10005429(9)` уже за первым LIBRARY `0x10005170`; TOOLS_LAUNCHER известный 1-байтовый `0x1000136b` — хвост jump table; ACTION_EDITOR только `0x10001b9d(3)` padding; DAMAGE spans начинаются с `0x10002f8f` (выше `0x10002ea0`).  
- **Стилевые правила/сканер:** `style_rules_scan --module <T> --include-exempt`: TOOLS_TACTIC candidate=0/likely_exempt=77; TOOLS_SHIPEDITOR 0/35; TOOLS_LAUNCHER 0/3; ACTION_EDITOR 0/33; DAMAGE candidate=2 (только документированные `TSET_VERTEX::u/v`, §8.22)/likely_exempt=29. Исключения §8.8, §8.16, §8.22, §8.47, §8.51 сверены с текущими файлами: заявленные переименования/константы/`reinterpret_cast<void*>(-1)` присутствуют, blanket-suppression не добавлялся; DAMAGE `u/v` — естественные D3D texture coordinates, форма не хак; `goto` только cleanup (`c_idf.cpp`, `b_idf.cpp`, `action_idf.cpp`, `action_quest.cpp`), разрешён сканером/правилом 5. Отдельно отмечен пропущенный magic offset `m_buffer + 6` (B13-21).  
- **Жёсткие правила:** все 28 C/C++ файлов пяти модулей — ASCII/UTF-8, CRLF (LF/C R counts совпадают), без комментариев в `sd1_source/` (проверено сканером строк/блоков вне строк), без `__FILE__`/`__LINE__`, без `__asm`/intrinsics/`#pragma`/dirty hacks, без байтовых патчей; `volatile`/dummy нет; raw pointer arithmetic в основном отсутствует (единственное замечание — `m_buffer+6`, B13-21).  
- **Сохранение оригинальных багов:** `ACTION_EDITOR` #3, #179–#185; `TOOLS_TACTIC` #223, #224; `TOOLS_SHIPEDITOR` #310–#313; `TOOLS_LAUNCHER` #330; `DAMAGE` #139, #140 — проверено присутствие в текущем исходнике (с точностью до сдвига номеров строк, отмеченного в B13-23); поведение сохранено.  
- **Актуальность отчётов:** timestamps `reports/reccmp/<T>.json` (2027-01-01 11:19–13:34 UTC) позже последних исходников и analysis-сборок; source-сниппеты TOOLS_TACTIC (2) и TOOLS_LAUNCHER (2) совпадают с текущими файлами; ACTION_EDITOR snippet не совпадает (B13-22); у TOOLS_SHIPEDITOR/DAMAGE source-сниппетов нет (нет строк ниже 100%).  
- **git:** tracked-файлы и индекс не изменены; `git status --short` только ожидаемые untracked `docs/decompilation-review.md`, `reviews/`; `reports/inventory/*.json` переписаны только `ref_inventory --check-catalogue` и git-ignored.

## 4. Покрытие и ограничения

- Прочитаны все 28 C/C++ файлов пяти модулей (7 + 8 + 2 + 8 + 3), все 5 аннотаций, `notes/<T>.md` по всем пяти, `docs/style-rules-audit.md` §8.8/8.16/8.22/8.47/8.51 и §9, записи `docs/original-engine-bugs.md` по своим модулям, `docs/INDEX.md`, `plan.md`, `AGENTS.md`, `docs/decompilation-review.md`, `docs/unmarked-debt.md`.  
- Сняты все метрики из `reports/reccmp/*.json` и `_full.json`; проверены diff payloads всех 5 строк ниже 100% (DrawShips, Realize, BuildMenu, Load, ReadHeader); запущены `style_rules_scan`, `blindspots`, `structure_audit`, `ref_inventory --check-catalogue`, `reccmp-datacmp`, `reccmp-verexp`, `reccmp-vtable`, `annotations_lint --strict`.  
- Сверено с `ref/rea/ida/<T>/asm` выборочно: TOOLS_TACTIC — `10001C00`, `10001CD0`, `10001D30`, `10001E00`, `10002C70`, `10003B50`, `10003C70`, `10004BB0` (частично/графематикой), `10003210`/`100037A0` через diff отчёта; TOOLS_SHIPEDITOR — `100016E0`, `100017B0`, `10001810`, `100018E0`, `10001CF0`, `10001D60`, `10003620`, `10003800`, `10004260`, `10005020`, `10004C40` (по notes); TOOLS_LAUNCHER — `10001080`, `10001390`/`10001600` через diff; ACTION_EDITOR — `10001000`, `100010E0`, `10001340`, `10001390`, `10002FD0`, `100032D0`, `100034F0`, `100037C0`, `10003D00`, `10003E50`, `100042C0`, `10004390`, `100043F0`, `100044C0`, `10004890`, `10004A90`; DAMAGE — `10002B00`, `10001660` (фрагменты), `10002710` (инструкции деления), `100011E0` (по notes/bug-log).  
- **Не делалось:** пересборка VC6, `reccmp --nolib` заново, `datacmp/verexp/vtable` на не-канонических сборках; полная инструкция-за-инструкцией сверка всех 179 строк (для 100%-строк опора на live report 1.0, datacmp/vtable/verexp и выборочное чтение исходников/asm); проверка `.text` parity/PE-размеров по диску; сторонние движки/версии не использовались.  
- Ограничение: `ref_inventory --check-catalogue` перезаписал git-ignored `reports/inventory/<T>.json`; это штатный побочный эффект инструмента, на tracked/reports/reccmp не отражено.

## 5. Открытые вопросы

1. Владельцам модулей добавить в `docs/original-engine-bugs.md` записи по B13-01…B13-04, B13-07…B13-11, B13-16…B13-20, B13-24 (все MAJOR этого ревью) и решить, оформлять ли B13-12 отдельной записью или дополнением к #310.  
2. `tools/reccmp/add_source.py`: приоритет `module_source_files` над owner-filename эвристикой (B13-22); после исправления — перегенерировать JSON/HTML для ACTION_EDITOR.  
3. `docs/style-rules-audit.md` §8.47: отразить оставшийся `m_buffer + 6` (B13-21) или устранить его вместе с пересборкой.  
4. `DAMAGE` view-структуры (B13-26): устраивает ли владельца их локальное определение или лучше вынести общий тип в `COMMON_H`/ENGINE-заголовок.  
5. `notes/tools_launcher.md`, `notes/tools_tactic.md`, `notes/tools_shipeditor.md`, `notes/action_editor.md`, `notes/damage.md`: актуализировать устаревшие числа/имена/ссылки (B13-05, B13-13, B13-14, B13-23, B13-25).
