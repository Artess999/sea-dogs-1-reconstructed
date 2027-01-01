# B19-ambient — независимое ревью декомпиляции

- Дата: 2027-01-01
- HEAD: `901cec5fb5e5c0b6683d63331b333452833a8763`
- Состав пачки: `FANTOMS`, `Smoke`, `l_flare`, `Shadow`, `SHADER`, `SKIP_TIME` (6 модулей, 158 строк функций).
- Режим: read-only. `sd1_source/`, `notes/`, `docs/`, `reccmp/`, `plan.md`, `tools/`, git-индекс и коммиты не изменялись. Единственный созданный файл — этот отчёт. Команда `ref_inventory.py --target <T> --check-catalogue` переименовала только git-ignored `reports/inventory/<T>.json` для шести целей; отслеживаемые файлы и индекс не тронуты.
- Оракул: `ref/` и `reports/reccmp/`; PotC 1.03 не использовался (не потребовался).

## Сводка по модулям

| Модуль | Accuracy / Progress | Implemented / function_count | Вердикт | Находки (B/M/m/N) | Кратко |
|---|---:|---:|---|---|---|
| FANTOMS | 99.559582% / 99.559582% | 42 / 42* | **FINDINGS** | 1 / 1 / 2 / 0 | 2 строки ниже 100% объяснены (GetShipName 89.66%, ProcessMessage 91.85%); CRT-entry `0x10005422` не размечен LIBRARY и посчитан 42-й функцией; неполный bug-log по IDF; устаревшие имена в notes. |
| Smoke | 99.266153% / 99.266153% | 35 / 35 | **FINDINGS** | 0 / 2 / 2 / 0 | 2 строки ниже 100% объяснены (CSmoke::Init 93.75%, CSmokeContainer::ProcessMessage 80.57%); не занесены в bug-log NULL sound service и деление на 0 при duration==0; stale notes/`_API`. |
| l_flare | 98.009619% / 98.009619% | 17 / 17 | **ACCEPTED WITH RESIDUES** | 0 / 0 / 2 / 0 | Realize 66.16% — доказанный compiler tie-break (сверено по diff и `100012A0.asm`), поведение соответствует ref; stale notes и hex/literal extents. |
| Shadow | 100.000000% / 100.000000% | 10 / 10 | **ACCEPTED WITH RESIDUES** | 0 / 0 / 2 / 0 | Все строки 100%; документированное исключение §8.71 (`SHADOW_FACE::u`) проверено и обосновано; локальный дубль `TEXTURED_VERTEX3` и stale notes. |
| SHADER | 100.000000% / 100.000000% | 17 / 17 | **FINDINGS** | 0 / 1 / 3 / 0 | Все строки 100%; не занесён в bug-log NULL `GetGameConfig()`; `m_material` фактически sound service; stale notes/hex extent. |
| SKIP_TIME | 99.993534% / 99.993534% | 37 / 37 | **FINDINGS** | 0 / 5 / 2 / 0 | SelectBehavior8 99.76% — одна перестановка store/push; не занесены в bug-log IDF, loaders, деструктор и Execute; partial-view `SKIP_ENTITY`; stale notes. |

\* FANTOMS: в отчёте 42 строки `type=1`, но `FUNCTION`-маркеров 41; 42-я строка `__DllMainCRTStartup@12` (`0x10005422`) — CRT body без `LIBRARY`-маркера (см. B19-01).

Уникальные находки пачки: **1 BLOCKER / 9 MAJOR / 10 MINOR / 0 NOTE** (B19-20 общая для четырёх модулей и в таблице отнесена к каждому из них).

Строки ниже 100% (live `reports/reccmp/<T>.json`):

| Модуль | Адрес | Строка | Matching |
|---|---|---|---:|
| FANTOMS | 0x100012f0 | `FANTOMS::GetShipName` | 89.655172% |
| FANTOMS | 0x10001530 | `FANTOMS::ProcessMessage` | 91.847265% |
| Smoke | 0x10001970 | `CSmoke::Init` | 93.750000% |
| Smoke | 0x10002220 | `CSmokeContainer::ProcessMessage` | 80.565371% |
| l_flare | 0x100012a0 | `L_FLARE::Realize` | 66.163522% |
| SKIP_TIME | 0x100038e0 | `SKIP_TIME::SelectBehavior8` | 99.760766% |

## Подтверждённые находки

### B19-01 — BLOCKER — FANTOMS — CRT body `0x10005422` без LIBRARY-маркера посчитан как module function (хайковое завышение accuracy)

- Файл: `reccmp/annotations/FANTOMS.cpp:84-120` (41 `FUNCTION` + 17 `LIBRARY`, маркера на `0x10005422` нет); `notes/fantoms.md:183-186`.
- Суть: `DllEntryPoint` (`0x10005422`, 157 B) в `reports/inventory/FANTOMS.json` классифицирован `class=library`, но в каталоге не размечен `LIBRARY`. В `reports/reccmp/FANTOMS.json` он присутствует как `type=1` строка `__DllMainCRTStartup@12` (100%, recomp `0x100054b4`), из-за чего `function_count` = 42 при 41 `FUNCTION`-маркере. `notes/fantoms.md:185-186` прямо говорит: «the reference row is a LIBRARY row and the `--nolib` total still counts it here, so this is worth +0.03 overall» — то есть пропуск маркера удерживается ради очков.
- Доказательство: `reports/inventory/FANTOMS.json` (`DllEntryPoint`, `class=library`, address `0x10005422`); `reports/reccmp/FANTOMS.json` строка `0x10005422` `type=1`; для сравнения в `reccmp/annotations/SHADER.cpp` и `Shadow.cpp`/`l_flare.cpp` `DllEntryPoint`/`__DllMainCRTStartup@12` размечены `LIBRARY` (`SHADER.cpp:20-24` и др.); `git grep 10005422 reccmp/annotations` — совпадений нет.
- Действие: добавить `// LIBRARY: FANTOMS 0x10005422 SYMBOL` / `// __DllMainCRTStartup@12`; пересобрать отчёты (`function_count` станет 41, Accuracy ≈99.55% — модуль остаётся принятым с остатками); убрать формулировку про «+0.03 overall» из notes. По критерию D это отсутствующий обязательный маркер/приёмка; исправление локальное.

### B19-02 — MAJOR — FANTOMS — неполный bug-log по `IDF::LoadIndex`/`LoadRecord` (negative index, cache-hit без `m_currentRecord`, утечки/игнор ошибок)

- Файлы: `sd1_source/FANTOMS/b_idf.cpp:70-95` (`LoadIndex`), `:97-141` (`LoadRecord`); `docs/original-engine-bugs.md:3717-3722` (#373 покрывает только `Open` и `CloseHandle(-1)`).
- Суть: `LoadRecord` проверяет только `recordIndex >= m_recordCount` (`b_idf.cpp:101`), отрицательный индекс проходит; cache-hit (`:110-115`) делает `return 1` без записи `m_currentRecord`; `LoadIndex` не проверяет результат `LoadRecord` (`:89`) и при ошибке второго `malloc` (`:80-82`) оставляет `m_offsets` выделенным.
- Доказательство: `ref/rea/ida/FANTOMS/asm/100032E0.asm`: `0x100032ff..0x10003304` `cmp esi, eax; jl loc_10003310` (negative passes), `0x1000334c` `mov eax,[edi+esi*4]`; cache-hit `0x10003383..0x100033c7` возвращает 1 без записи `[ebx+221A4h]`; disk-путь пишет `m_currentRecord` в `0x1000340e`; `10003210.asm`: `0x10003250..0x1000326e` возврат после неудачного `malloc(m_keys)` без `free(m_offsets)`, `0x100032a1` вызов `sub_100032E0` без проверки результата.
- Действие: расширить #373 (или добавить запись) для FANTOMS: negative index OOB read, cache-hit stale `m_currentRecord`, частичная утечка `m_offsets`, игнор `LoadRecord` в `LoadIndex`. Поведение сохранено в коде — только документация bug-log.

### B19-03 — MAJOR — Smoke — не занесён в bug-log NULL sound service (`g_soundService`) в `CSmokeContainer::Init` и его использовании

- Файлы: `sd1_source/Smoke/d_container.cpp:29-30` (GetService(3) без проверки), `sd1_source/Smoke/b_fire.cpp:23-27,49-54,61-66,72-100` (разыменование `g_soundService`), `docs/original-engine-bugs.md:2732-2744` (#231/#232 не покрывают sound service).
- Суть: `CSmokeContainer::Init` получает контекст-3 (SOUND_API) в `g_soundService` без проверки на NULL (в отличие от `m_service`); `CFireFort::Init/Reset/Update/~CFireFort` вызывают `ReleaseSound`/`PlaySoundByName`/`SetSoundParam` через `g_soundService`; при недоступном sound service — NULL deref.
- Доказательство: `ref/rea/ida/Smoke/asm/10002160.asm` `0x100021d1 mov dword_10009860, eax` (результат `GetService(...,3)`) без `test eax,eax`; `100012D0.asm` `0x100012ee/0x1000134d/0x1000138f` загружают `dword_10009860` и вызывают `[edx+20h]`/`[eax+4]`/`[eax+8]` без проверки; `100011C0.asm` `0x100011d3` то же в деструкторе. Аналогичный дефект SHADER занесён как #148 (`docs/original-engine-bugs.md:2142-2147`).
- Действие: добавить запись в `docs/original-engine-bugs.md` (модуль Smoke, Init `0x10002160`, Update `0x100012D0`, деструктор `0x100011C0`/`0x10001290`), поведение оставить как в ref.

### B19-04 — MAJOR — Smoke — `CSmoke::Init`: деление на ноль/NaN при `duration == 0` не занесено в bug-log

- Файлы: `sd1_source/Smoke/c_smoke.cpp:52-53` (`m_duration = (float)duration; m_invDuration = 1.0f / m_duration;`), `:75-77,130` (использование), `docs/original-engine-bugs.md:2732-2744` (нет записи).
- Суть: `duration` приходит из payload `MSG_ENGINE_SET_DATA` (`d_container.cpp:56,79`) без проверки; при `duration==0` `m_invDuration` становится `inf`, а при `delta==0` `elapsedFraction = inf * 0 = NaN`, что ломает fade/size частиц; при `delta>0` объект сразу деактивируется. В `CFireFort::Init` защита `if (duration != 0.0f)` есть (`b_fire.cpp:46-47`), в `CSmoke::Init` — нет.
- Доказательство: `ref/rea/ida/Smoke/asm/10001970.asm` `0x10001a05 fild [esp+4+arg_C]`, `0x10001a09 fst [ecx+8]`, `0x10001a0c fld ds:flt_1000810C` (`1.0f`), `0x10001a12 fdiv st, st(1)`, `0x10001a14 fstp [ecx+0Ch]` — без сравнения с нулём; `10002220.asm` передаёт `duration` из сообщения без валидации.
- Действие: добавить запись в bug-log (деление на ноль/NaN при нулевой длительности сообщения); поведение сохранить.

### B19-05 — MAJOR — SHADER — `SHADER::Init` разыменовывает NULL `GetGameConfig()` (не занесено в bug-log)

- Файл: `sd1_source/SHADER/SHADER.cpp:77`: `memcpy(g_interface, m_api->GetGameConfig(), sizeof(g_interface));`; `docs/original-engine-bugs.md:2135-2147` (#147/#148 не покрывают).
- Суть: результат `GetGameConfig()` передаётся в `memcpy` как источник без проверки; при NULL — access violation.
- Доказательство: `ref/rea/ida/SHADER/asm/100011C0.asm` `0x100013b2 mov edx,[ecx]`, `0x100013b4 call dword ptr [edx+7Ch]` (GetGameConfig), `0x100013bc mov esi,eax`, `0x100013c5 rep movsd` — между возвратом и `rep movsd` нет `test eax,eax`/ветви; аналогичный класс дефекта занесён для TACTICLOGIC #318 (`docs/original-engine-bugs.md:3315-3319`).
- Действие: добавить запись в bug-log (Init `0x100011C0`), поведение сохранить.

### B19-06 — MAJOR — SKIP_TIME — не занесены в bug-log дефекты `IDF` (`Open`/`LoadIndex`/`LoadRecord`/`Close`/деструктор)

- Файлы: `sd1_source/SKIP_TIME/b_idf.cpp:19-72` (деструктор/Open/Close), `:74-100` (LoadIndex), `:102-146` (LoadRecord); `docs/original-engine-bugs.md:2058-2078` (для SKIP_TIME только #136–#138; общей записи IDF для SKIP_TIME нет).
- Суть: (1) `Open` при ошибке `ReadFile` (`:44-45`) и `LoadIndex` (`:46-47`) возвращает 0 без `CloseHandle`/освобождения; (2) `LoadIndex` при ошибке `malloc(m_keys)` (`:84-86`) оставляет `m_offsets`; игнорирует результат `LoadRecord` (`:93`); (3) `LoadRecord` принимает отрицательный `recordIndex` (проверка только `>=`, `:106`), cache-hit (`:111-121`) не пишет `m_currentRecord`; (4) `Close` (`:59-72`) и деструктор (`:19-32`) проверяют `if (m_hFile)` и вызывают `CloseHandle(-1)` для `INVALID_HANDLE_VALUE`.
- Доказательство: `ref/rea/ida/SKIP_TIME/asm/10001140.asm` `0x1000119e test eax,eax` → `0x100011a2` возврат без `CloseHandle`; `0x100011b0 test eax,eax` → `0x100011b4` возврат без cleanup; `10001270.asm` `0x100012c9 test eax,eax` → `0x100012cd` возврат без `free(m_offsets)`; `0x10001301 call sub_10001340` без проверки; `10001340.asm` `0x10001362 cmp esi,eax; jl` (negative passes), `0x100013ac mov eax,[edi+esi*4]`; cache-hit `0x100013e3..0x10001427` без записи `m_currentRecord`, disk-путь пишет `0x1000146e mov [ebx+221A4h],edx`; `10001210.asm` `0x10001216..0x10001221` `cmp eax,edi; jz` + `CloseHandle(eax)` (для -1 вызов); `100010D0.asm` деструктор `0x100010e2..0x100010e7` то же.
- Действие: добавить запись(и) в bug-log для SKIP_TIME (можно со ссылкой на #373/#344 как родственные, но с адресами SKIP_TIME); поведение сохранить.

### B19-07 — MAJOR — SKIP_TIME — не занесены в bug-log дефекты `WORLD_DATA::Load*` (те же, что у FANTOMS/NAVIGATOR, но SKIP_TIME не указан)

- Файлы: `sd1_source/SKIP_TIME/c_world.cpp:55-305` (`LoadShips`…`LoadAll`), `sd1_source/SKIP_TIME/SKIP_TIME.h:52-101` (поля/ёмкости); `docs/original-engine-bugs.md:3271-3285` (#313) и `:3504-3526` (#345) перечисляют TOOLS_SHIPEDITOR/TARGET/FANTOMS/NAVIGATOR, но не SKIP_TIME; `:3696-3701` (#370) тоже без SKIP_TIME.
- Суть: те же дефекты: переполнение фиксированных массивов `m_ships`/`m_cannons`/`m_nations`/`m_officers`/`m_items`/`m_skills`/`m_islands` без проверки ёмкости; `LoadCannons` парсит `firerange` `%d` в `int` (дробное 12.5 обрезается) и заполняет 5 `%d` в `m_params`; `LoadSkills`/`LoadItems`/`LoadIslands` оставляют незаполненные поля (при пустом `filename`/`map_cell` из трёх компонент читается один int); `LoadOfficers` делает `memset` записи до `FindField` (`:179-183`), т.е. лишнюю запись при завершающем поиске.
- Доказательство: `ref/rea/ida/SKIP_TIME/asm/10001640.asm` (цикл `LoadShips` без сравнения `m_shipCount` с 64, `0x10001679..`), `10001DA0.asm` `0x10001ed9` `offset aD ; "%d"` для `firerange`, `0x1000207e` `"%d,%d,%d,%d,%d"`; `10002280.asm` `0x100022c9 rep stosd` до поиска `name`; `100027D0.asm` `0x1000288e` `sscanf("%s")` для `filename`; `10002A10.asm` `0x10002b3b` `sscanf("%d")` для `map_cell` (одна компонента).
- Действие: добавить SKIP_TIME в #313/#345/#370 либо отдельные записи с адресами; поведение сохранено.

### B19-08 — MAJOR — SKIP_TIME — не занесён в bug-log NULL/неинициализированный деструктор после неудачного `Init`

- Файлы: `sd1_source/SKIP_TIME/SKIP_TIME.h:106-112` (inline `~SKIP_TIME`), `sd1_source/SKIP_TIME/d_main.cpp:56-81` (`Init`: `m_world.api = api` до проверки; `nodeApi` и `m_spriteHandle` не инициализируются до ранних `return 0`); `docs/original-engine-bugs.md:2058-2078` (нет записи).
- Суть: `CreateEntity` (`new SKIP_TIME`, `d_main.cpp:51-54`) не обнуляет поля объекта; при `Init(NULL)` `m_world.api` = 0 и возврат 0; деструктор всегда вызывает `m_world.api->GetSetTimeScale(1.0f, 0)` и при неинициализированном/положительном `m_spriteHandle` — `m_world.nodeApi->ReleaseSprite(...)`. Ранний сбой `GetCoreInterface`/sound до строки 81 оставляет `nodeApi`/`m_spriteHandle` неинициализированными.
- Доказательство: `ref/rea/ida/SKIP_TIME/asm/10002E10.asm`: `0x10002e13 mov eax,[esi+84h]`; `0x10002e1f test eax,eax`; `0x10002e23 mov ecx,[esi+342F8h]`; `0x10002e2a mov edx,[ecx]`; `0x10002e2c call [edx+20h]`; `0x10002e2f mov ecx,[esi+342F0h]`; `0x10002e46 mov eax,[ecx]`; `0x10002e48 call [eax+84h]` — нигде нет проверки указателей/валидности handle; `10002DD0.asm` (`CreateEntity`) не обнуляет поля.
- Действие: добавить запись в bug-log (SKIP_TIME destructor `0x10002E10`, Init `0x10002E80`); поведение сохранить.

### B19-09 — MAJOR — SKIP_TIME — `SKIP_TIME::Execute` разыменовывает NULL `GetCamera(0)` и `GetGameConfig()` (не занесено в bug-log)

- Файлы: `sd1_source/SKIP_TIME/d_main.cpp:397` (`GetCamera(0)`), `:405-443` (использование `node`, например `:436 node->m_rect.top`), `:456-458` (`GetGameConfig()` → `gameInfo->antialiasMode`); `docs/original-engine-bugs.md:2058-2078` (нет записи).
- Доказательство: `ref/rea/ida/SKIP_TIME/asm/100032A0.asm` `0x100032c1..0x100032d6` вызывает `[edx+12Ch]` (GetCamera), результат `eax` → `edi`, без `test`; в ветви fade `0x1000343a mov [edi+34h],eax`; `0x100034fa..0x10003505` вызывает `GetGameConfig` (`[edx+7Ch]`) и сразу `test byte ptr [eax+14h],1` без проверки `eax`. `#138` покрывает только Init render/node, не Execute.
- Действие: добавить запись в bug-log (Execute `0x100032A0`), поведение сохранить.

### B19-10 — MAJOR — SKIP_TIME — partial/view-структуры как reconstruction-артефакт (`SKIP_ENTITY`, layout-заглушки `SKIP_TIME_WORLD_DATA`)

- Файлы: `sd1_source/SKIP_TIME/SKIP_TIME.h:34-38` (`SKIP_ENTITY : GAME_ENTITY { byte pad_158[0x44]; float m_forwardSpeed; }`), `:52-101` (`SKIP_TIME_WORLD_DATA` с `unk_340A8[0x14]`, `unk_34340[0x1130]`, `unk_35558[0x10]`, `unk_35578[0x10C]`); C-касты к `SKIP_ENTITY *` в `d_main.cpp:159,189,221,222,239,288,325,351,368,575`; `notes/skip_time.md:104-110` прямо признаёт «`SKIP_SHIP_DATA` и `SKIP_SHIP_LINK` remain local partial views» (при этом `SKIP_SHIP_DATA`/`SKIP_GAME_OBJ` в текущем заголовке отсутствуют).
- Суть: `SKIP_ENTITY` — локальный частичный view, добавляющий 0x44 байта padding ради одного поля `m_forwardSpeed` (+0x19C) и применяемый cast-ом к `GAME_ENTITY*`; `SKIP_TIME_WORLD_DATA` содержит крупные неисследованные `unk_`/`pad_` блоки, выставленные только ради offsets. AGENTS.md §«Matching decompilation rules» требует удалять partial/view-структуры и дублирующие view-артефакты и добавлять поля в канонические структуры (или явно `unk_XX` в правильном классе); styles-audit §8.61 не содержит обоснования для этих `likely_exempt` layout-исключений.
- Доказательство: `sd1_source/COMMON_H/game_entity.h:10-72` (нет `m_forwardSpeed`); `sd1_source/COMMON_H/face.h`/`game_entity.h` — канонические типы; `notes/skip_time.md:104-110`; стилевой сканер помечает `SKIP_TIME.h:36,65,73,86,91` только `layout_placeholder_array` `likely_exempt` (не candidate и не документировано в §8.61).
- Действие: заменить `SKIP_ENTITY` на канонический тип/поле (`GAME_ENTITY`/`SHIP`/общий ship layout) либо обосновать layout-keep документированно в §8.61 с доказательством ref; для `unk_`-блоков дать семантические имена/подтверждённые размеры или зафиксировать как layout-исключение; убрать C-касты partial-view.

### B19-11 — MINOR — Shadow — `SHADOW_FACE` дублирует общий `TEXTURED_VERTEX3` (duplicate type mirror)

- Файл: `sd1_source/Shadow/Shadow.h:12-20` против `sd1_source/COMMON_H/face.h:30-39`.
- Суть: оба 32-байтовых struct с одинаковым layout (x,y,z,u,color,back,texU/texV vs tw/th), различаются только имена; `Shadow` использует локальный дубль вместо общего типа. Исключение §8.71 для `SHADOW_FACE::u` проверено и по существу обосновано (conventional coordinate), но после перехода на `TEXTURED_VERTEX3` оно уже покрыто §8.1 (face.h:37).
- Доказательство: `Shadow.h:12-20`; `face.h:30-39`; `Shadow.cpp:91-125` заполняет поля в том же порядке; `reports/reccmp/Shadow.json` 10/10 100%.
- Действие: заменить `SHADOW_FACE` на `TEXTURED_VERTEX3` (сохранив layout/семантику и проверив строки), либо документировать дубль как намеренный; severity MINOR (поведение не затронуто).

### B19-12 — MINOR — SHADER — поле `m_material` фактически является sound service; notes описывают неверный API-контракт

- Файлы: `sd1_source/SHADER/SHADER.h:38` (`SOUND_API *m_material`), `sd1_source/SHADER/SHADER.cpp:23` (`GetService(...,3)`), `:133,143,176,188` (`SetMasterVolume`); `sd1_source/COMMON_H/sound_api.h:18-31`; `notes/shader.md:91,99,115-116`.
- Суть: контекст 3 во всех модулях — `SOUND_API` (Smoke `d_container.cpp:29`, SKIP_TIME `d_main.cpp:67`, ABORDAGE/CINEMA/etc.); `SetMasterVolume` — метод `SOUND_API`, а не `SERVICE::v09`. Поле/комментарии/notes называют его `m_material`/«material: v09(float) alpha» и утверждают, что `service.h gained v09(float) alpha` — фактически неверно (в `service.h` нет такого слота; это `SOUND_API::SetMasterVolume`). Тип и вызовы в коде корректны, но имя поля нарушает rule 6, а notes вводят в заблуждение по API.
- Доказательство: `SHADER.h:38`, `SHADER.cpp:23,133,143,176,188`; `COMMON_H/sound_api.h` (SetMasterVolume); `COMMON_H/service.h` (нет `v09`/`SetMasterVolume`); `d_container.cpp:29`, `d_main.cpp:67`; `docs/original-engine-bugs.md:2144-2146` (сам #148 называет сервис sound service); `notes/shader.md:91,99,115-116`.
- Действие: переименовать `m_material`→`m_soundService`/`m_sound` (и локальные/notes), исправить notes/shader.md (slot 0x24 — `SOUND_API::SetMasterVolume`, контекст 3 — sound) и заголовок #148 при желании; поведение не меняется.

### B19-13 — MINOR — FANTOMS — устаревшие текущие разделы notes (имена/датакомп)

- Файл: `notes/fantoms.md:17,19,43-52,367,381-389`.
- Суть: текущая сводка/таблица называют `g_fantoms_005`/`g_fantoms_9`/`g_fantoms_12`/`g_fantoms_1p5`/`g_zero` и vtables `FantomTime`/`FantomShip`; live `reports/reccmp/FANTOMS.json` и `reccmp/annotations/FANTOMS.cpp:520-548` дают `GAME_DATE`, `PLAYER`, `FANTOMS::Execute` (0x10001160), `WORLD_DATA::Check*` и GLOBAL-имена `g_lightGoodsWeightFactor`, `g_maxTraitValue`, `g_baseTraitValue`, `g_traitClassFactor`, `g_defaultFieldValue`, `__adjust_fdiv`, `__pRawDllMain`; datacmp live 7 имён совпадает по значению/количеству, но не по старым именам. Датированный раздел про canonicalization есть ниже, но верхняя сводка/таблица не обновлены.
- Действие: обновить текущую сводку/таблицу notes/fantoms.md (без логов проходов в plan/INDEX), убрать старые имена из текущих таблиц.

### B19-14 — MINOR — Smoke — notes сохраняют `SMOKE_BASE` вместо текущего `GAME_ENTITY`

- Файл: `notes/smoke.md:76-86,114`.
- Суть: таблица и layout описывают `SMOKE_BASE`/`??0SMOKE_BASE@@QAE@XZ` и базовые методы; live report/annotations (`reports/reccmp/Smoke.json`, `reccmp/annotations/Smoke.cpp:10-31`, `sd1_source/Smoke/a_base.cpp`) используют `GAME_ENTITY`/`??0GAME_ENTITY@@QAE@XZ`, `SetAllValues`, `??_EGAME_ENTITY`. Приёмка 35/35 100% строк не затронута.
- Действие: привести notes/smoke.md к текущим PDB/каталожным именам.

### B19-15 — MINOR — Smoke — параметр `void *_API` в `CSmokeContainer::Init` не семантический (и зарезервированное имя)

- Файл: `sd1_source/Smoke/d_container.cpp:17,19`.
- Суть: `BOOL CSmokeContainer::Init(void *_API)` использует `_API` только как промежуточное имя для `VAPI *api = (VAPI *)_API`; правило 6 требует семантических имён, а идентификатор с `_` + заглавной буквой в глобальном пространстве зарезервирован стандартом C++. Сканер `style_rules_scan.py` этого не поймал.
- Доказательство: `d_container.cpp:17-21`; `VAPI *api = (VAPI *)_API; m_api = api; if (!api)`.
- Действие: переименовать параметр в `api` (локальную переменную — в `apiPtr`/переиспользовать) и проверить, что строка не меняется (или зафиксировать микро-остаток).

### B19-16 — MINOR — l_flare — устаревшие notes: `L_FLARE_BASE` и несуществующий raw-pointer `p[-1]` в остатке

- Файл: `notes/l_flare.md:45-54,226-242`.
- Суть: таблица называет базу `L_FLARE_BASE`/`??0L_FLARE_BASE@@QAE@XZ`; live report/annotations (`reports/reccmp/l_flare.json`, `reccmp/annotations/l_flare.cpp:8-31`, `sd1_source/l_flare/BASE.cpp`) — `GAME_ENTITY`/`??0GAME_ENTITY@@QAE@XZ`, `SetAllValues`. В описании остатка `Realize` (notes:231-233) сказано, что источник использует «pointer into the record's size field (`p[-1]` pos, `p[0]` size, `p[1..3]` rgb, `((dword *)p)[-2]` texture)»; текущий `L_FLARE.cpp:140-162` использует `LFLARE_RECORD *record` и именованные поля, raw-pointer формы нет (и текущий diff/source-snippet это подтверждает).
- Действие: обновить notes/l_flare.md (имена и описание остатка), иначе документ противоречит коду и стилевому аудиту.

### B19-17 — MINOR — Shadow — stale notes: `.data`/копии строк/folded-имена

- Файл: `notes/shadow.md:23,27-32,43-46`.
- Суть: (1) notes говорит our `.data` `0xd20` и одну копию `"coordinator"`; live accepted `sd1_source/BUILD/Shadow/accepted/Shadow.dll` имеет `.data` VirtualSize `0xd40` и **две** копии `"coordinator"` (как и ref `ref/MODULES/Shadow.dll`), `.reloc` ours `0x564` vs ref `0x568`. (2) Таблица notes (43-46) использует `?ProcessMessage@Entity@@UAEKKKK@Z`, `?Realize@Entity@@UAEJKJ@Z`, `?f2@Entity@@UAEKK@Z`, тогда как report/annotations показывают строки `Entity::ProcessMessage(unsigned long, unsigned long, unsigned long)`, `Entity::Realize`, `Entity::ProcessMessage(unsigned long)` (folded-имена в PDB/каталоге уже другие).
- Доказательство: `pefile`/raw bytes: `.data` VSize 0xd40, count `coordinator\0` = 2 в ref и accepted; `reports/reccmp/Shadow.json`; `reccmp/annotations/Shadow.cpp:8-23`.
- Действие: обновить notes/shadow.md (текущие PE sizes/строки/folded-имена).

### B19-18 — MINOR — SHADER — stale notes: неверная привязка `0x10001420/0x10001430`, `SHADER_BASE`, `v09` alpha

- Файл: `notes/shader.md:31-47,91,99,115-116,145-163`.
- Суть: notes называет базу `SHADER_BASE`/`?Realize@SHADER_BASE`, а `0x10001420` — `Realize(delta)`/`0x10001430` — `f4` (420 B); live report/annotations/source: `GAME_ENTITY`, `0x10001420 SHADER::Execute`, `0x10001430 SHADER::Realize` (420 B). Строки 99/115-116 описывают «material: v09(float)» и «service.h gained the v09(float) alpha» — в `service.h` такого слота нет, реально вызывается `SOUND_API::SetMasterVolume` через контекст 3 (см. B19-12). Остаток `f4` (line 154) теперь относится к `Realize`.
- Действие: обновить notes/shader.md под текущие имена/роли и исправить API-контракт; после исправления кода/доков — перепроверить §8.72.

### B19-19 — MINOR — SKIP_TIME — stale notes: datacmp 181 vs 9, GLOBAL/STRING, `.data` и имена `SKIP_TIME_WORLD`

- Файл: `notes/skip_time.md:5,22-27,39-40,60-70,104-110,117,183`.
- Суть: live `reccmp-datacmp --target SKIP_TIME --all` — **9 variables / 0 issues** (`g_seven`, `g_defaultFieldValue`, `g_monthTable` и др.), а notes заявляет 181 variable; live `reccmp/annotations/SKIP_TIME.cpp` — 9 `GLOBAL` + 172 `STRING`, а notes — 191 `GLOBAL`/«all 181 annotated GLOBAL»; live accepted `.data` VirtualSize `0x2878` (notes `0x2978`); report/annotations методы — `WORLD_DATA::LoadShips`… (notes — `SKIP_TIME_WORLD::*`); `SKIP_SHIP_DATA`/`SKIP_GAME_OBJ` в текущем `SKIP_TIME.h` отсутствуют (есть `SKIP_ENTITY`, `SKIP_SHIP_LINK`, `SKIP_TIME_WORLD_DATA`).
- Действие: обновить текущие числа/имена notes/skip_time.md; датированные разделы истории оставить как историю.

### B19-20 — MINOR — FANTOMS / l_flare / SHADER / SKIP_TIME — непомеченные literal/hex extents фиксированных массивов (rule 8; scanner likely_exempt)

- Файлы: `FANTOMS/a_fantoms.cpp:34,166,175,185` (`filePath[256]`, `shipName[64]`, `nameBuffer[256]`, `prefixedName[256]`), `FANTOMS/d_data.cpp:108,158` (`char name[0x40]`), `FANTOMS/c_ship.cpp:60` (лимит `0x20` вместо `sizeof(m_profile.m_name)`/`PLAYER_PROFILE_NAME_CAPACITY`); `l_flare/L_FLARE.cpp:38` (`textureName[256]`); `SHADER/SHADER.cpp:12` (`g_interface[0xE4]`), `SHADER/SHADER.h:35` (`pad_180[0x0C]`); `SKIP_TIME/SKIP_TIME.h:36,65,73,86,91` (`pad_158[0x44]`, `unk_340A8[0x14]`, `unk_34340[0x1130]`, `unk_35558[0x10]`, `unk_35578[0x10C]`).
- Суть: `python tools\recon\style_rules_scan.py --module <T> --include-exempt` помечает их `likely_exempt` (local_scratch/geometry/layout), но AGENTS rule 8 требует для fixed-array extents именованные decimal-константы (hex — только masks/flags/offsets), а §8.45/§8.48/§8.61/§8.72 не содержат документированных исключений для этих строк; §8.2 документирует только shared `unk_*` buffers. `c_ship.cpp:60` — magic `0x20` при наличии `PLAYER_PROFILE_NAME_CAPACITY`/`sizeof`.
- Действие: вынести capacity-константы в decimal UPPER_SNAKE (или использовать `sizeof`/доменные константы), для layout-заглушек `SKIP_TIME.h`/`SHADER.h` зафиксировать явные layout-KEEP исключения в §8 с ref-доказательством.

## Непроверенные подозрения

1. **Smoke**: catch-обработчики `CSmokeContainer::ProcessMessage` разыменовывают `g_log->AppendTrace(...)` (`d_container.cpp:95-104`); `g_log` берётся из `api->GetLog()` (`d_container.cpp:20`) без проверки на NULL, а при `Init(NULL)` падение происходит раньше (#231). Возможен NULL/неинициализированный `g_log` в catch при сбое до/во время Init или если `GetLog()` вернёт NULL; отдельного доказательства достижимости в движке не проверял.
2. **l_flare**: `L_FLARE::Realize` делит на `viewDepth` (`L_FLARE.cpp:81`) и на `distance` (`:103-104`) без проверки нуля; в `ref/rea/ida/l_flare/asm/100012A0.asm` есть `fdiv`/`fdivr` без guard; возможны inf/NaN при sun в плоскости/совпадении с камерой. Не проверял, достижимо ли это в игре и является ли отдельным bug-логом.
3. **SHADER**: `SHADER::Realize` при `m_currentFrame < m_endFrame` делит на `(float)m_endFrame` (`SHADER.cpp:105-107,126`; `10001430.asm` `0x1000149f fdiv st, st(1)`); если через `MSG_SHADER_SET_FRAME` приходит отрицательный `m_currentFrame` при `m_endFrame == 0`, возможно деление на ноль. Достижимость сообщением не проверял.
4. **FANTOMS**: `LoadShipNames` делает `sprintf(filePath, ... m_data.m_nations[nation].m_name)` в `char filePath[256]` (`a_fantoms.cpp:41`) — при длинном имени из IDF возможен overflow; `CheckNations` (`d_data.cpp:131-154`) не заполняет остальные поля `GAME_NATION` (в FANTOMS они не читаются). Не подтверждал отдельным ref-экспериментом/сценарием.

## Проверено и чисто

- Метрики сняты из live `reports/reccmp/<T>.json` (timestamp 2027-01-01 16:03–16:51; все новее исходников): Accuracy/Progress/Implemented совпадают с таблицей; `function_count` и число строк `type=1` сверены; ниже 100% — только 6 строк выше, все разобраны в notes и проверены по diff + `ref/rea/ida/<T>/asm`.
- `reccmp-datacmp --all`: FANTOMS 7 vars / 0 issues; Smoke 6 / 0; l_flare 1 / 0; Shadow 1 / 0; SHADER 3 / 0; SKIP_TIME 9 / 0. `reccmp-verexp`: пусто у всех. `reccmp-vtable`: 5/5, 5/5, 3/3, 2/2, 3/3, 3/3 — 100% у всех.
- Diff ниже 100%: FANTOMS `GetShipName` (только register/branch-offset и `mov ecx/eax` colouring; все вызовы/поля/копии на месте), FANTOMS `ProcessMessage` (13 diff-блоков: scheduling/register/stack-slot, `fantom %d` push order, суммы/циклы совпадают; вызовы `_sprintf`, `PLAYER::*`, `AddGood/RemoveGood` присутствуют), Smoke `CSmoke::Init` (5/5 scheduling/register: `mov dl,bl`, `mov [ecx+8b8h]`, early `mov edx,0x20`), Smoke `CSmokeContainer::ProcessMessage` (frame 0x48 vs 0x4c, stack-slot home/loop rotation, оба catch handler на месте; `10002220.asm`), l_flare `Realize` (66.16%: frame 0x84 vs 0x8c, тот же набор вызовов/FPU-операций/полей, разница — scheduling/stack-slot/register; `100012A0.asm`), SKIP_TIME `SelectBehavior8` (один перенос zero-store `mov [esp+0x30],0` vs ref `mov [esp+0x40],0`; `100038E0.asm:0x10003a45`). Ни в одной строке не найден отсутствующий вызов/ветвь/обработчик/поле.
- Жёсткие правила по 26 `.cpp/.h` файлам пачки (FANTOMS 6, Smoke 5, l_flare 3, Shadow 2, SHADER 3, SKIP_TIME 7): 0 комментариев в `sd1_source` (проверено по `//`/`/*`), 0 `__FILE__`/`__LINE__`, 0 `__asm`/intrinsics, только ASCII, все C/C++ — CRLF (0 LF-only); `vc60.idb/pdb` в `FANTOMS`/`Smoke` — build artifacts, не исходники. Байтовых патчей нет; log/string-литералы совпадают по отчётам/asm; `cp1251` отсутствует.
- `style_rules_scan.py --include-exempt`: FANTOMS candidate=0 (likely_exempt 9), Smoke 0 (26), l_flare 0 (12), Shadow candidate=1 (4), SHADER 0 (4), SKIP_TIME 0 (22). Единственный candidate Shadow `Shadow.h:15 SHADOW_FACE::u` документирован в §8.71, обоснование проверено (conventional texture/quad coordinate, тот же `u` есть в §8.1 `face.h:37`; фактическое использование `Shadow.cpp:93,102,111,120`). Исключение Smoke `reinterpret_cast` byte-cursor (`d_container.cpp:56-68`, §8.33/§8.1) проверено: соответствует ref `add eax,0x10/4; mov [ebp+8],eax` (`10002220.asm:0x10002287-0x100022d1`) и documented boundary view; `goto fail` в FANTOMS/SKIP_TIME — стандартный cleanup (rule 5 разрешён); aproved `__asm` в пачке нет; `#pragma optimize` в Smoke (`b_fire.cpp:69,113`, `d_container.cpp:15,36`) и Shadow (`Shadow.cpp:42,59`) описаны в notes и не запрещены.
- Аннотации: `annotations_lint.py --strict` — rc0 по всем шести; `ref_inventory.py --target <T> --check-catalogue reccmp\annotations\<T>.cpp` — no missing module body (кроме отмеченного B19-01 unmarked library entry); FUNCTION-маркеры совпадают с report rows у Smoke/l_flare/Shadow/SHADER/SKIP_TIME (35/35, 17/17, 10/10, 17/17, 37/37); FANTOMS — 41/42 из-за B19-01. VTABLE-маркеры во всех шести совпадают с `type=5` адресами отчётов; GLOBAL/STRING-маркеры и datacmp-имена сверены; folded names/SHADOW `??_E`/`??_G` соответствуют текущему PDB/report.
- Структурные проверки: `blindspots.py --module <T>` — `gap-unexplained` FANTOMS 2 (0 non-padding), Smoke 3 (0), l_flare 0, Shadow 0, SHADER 1 (0), SKIP_TIME 2 (0); 0 strong structure-only starts у всех. `structure_audit.py` — в модульных code ranges нет unexplained spans: FANTOMS `[0x10001000,0x10005070)` 0, Smoke `[0x10001000,0x10002490)` только `0x10001722` 2 B padding, l_flare `[0x10001000,0x10001c50)` 0, Shadow `[0x10001000,0x100014c0)` 0, SHADER `[0x10001000,0x10001730)` 0, SKIP_TIME `[0x10001000,0x10004485)` 0; все остальные spans — CRT (`>=0x10003c07`/`0x100034b7`/`0x1000690c` и т.п.), `structure_only_strong` пуст.
- Актуальность отчётов: `reports/reccmp/<T>.json/html` новее исходников; встроенные source-сниппеты (FANTOMS 2, Smoke 2, l_flare 1, Shadow 0, SHADER 0, SKIP_TIME 1) побайтово сверены с текущими файлами — 6/6 совпадений, 0 mismatches.
- Sibling PotC 1.03 не использовался; `ref/` — единственный оракул; `reports/inventory/<T>.json` пересчитаны командой ревью (git-ignored), tracked-файлы/index не изменены (`git status --short` показывает только untracked `docs/decompilation-review.md` и `reviews/`, как до ревью).

## Покрытие и ограничения

- Прочитаны все 26 `.cpp/.h` файлов пачки (`FANTOMS` 6, `Smoke` 5, `l_flare` 3, `Shadow` 2, `SHADER` 3, `SKIP_TIME` 7), все 6 notes (`fantoms.md`, `smoke.md`, `l_flare.md`, `shadow.md`, `shader.md`, `skip_time.md`), `docs/style-rules-audit.md` §8.33/8.45/8.48/8.61/8.71/8.72 и §9, `docs/original-engine-bugs.md` записи по модулям (#34/#62/#120/#136–#138/#147–#148/#231–#232/#243/#313/#326–#327/#345/#367–#374), `docs/unmarked-debt.md`, релевантные `COMMON_H` (`face.h`, `game_entity.h`, `entity.h`, `entity_base.h`, `sound_api.h`, `service.h`, `message_cursor.h`, `layer_data.h`, `player_types.h`, `ship_entity.h`, `coordinator.cpp`).
- Просмотрено 158/158 строк отчётов (метрики/имена/адреса), все 6 ниже-100% diff-блоков целиком, ~31 файл `ref/rea/ida/<T>/asm` (100012F0/10001530/100030E0/10003210/100032E0/100040A0 partial; Smoke 100011C0/10001290/100012D0/10001970/10002160; l_flare 10001190/100012A0/10001BB0; Shadow 10001160/100011C0; SHADER 10001180/100011C0/10001430/100015E0; SKIP_TIME 100010D0/10001140/10001210/10001270/10001340/10001640/10001DA0/10002280/100027D0/10002A10/10002E10/100032A0/10003650/100038E0), плюс ключевые участки pseudocode/asm для bug-log. Все 158 тел функций по asm не сверялись: 152 строки на 100% в отчёте не перепроверялись построчно по asm; для них использованы live-отчёт, исходники, структурные аудиты и выборочная сверка заголовков/записей.
- Сборки, линковка, `reccmp --nolib` и `datacmp/verexp/vtable` заново не запускались (только существующие PDB/отчёты; read-only ограничение ревью). Пересборка не требуется для выводов B19; при исправлении B19-01 потребуется пересобрать/обновить FANTOMS-отчёт.
- При выполнении `ref_inventory.py --check-catalogue` инструмент перезаписал git-ignored `reports/inventory/<T>.json` шести целей; содержимое отслеживаемых `reports/` и исходников не менялось.

## Открытые вопросы

1. FANTOMS: после добавления `LIBRARY`-маркера на `0x10005422` подтвердить пересчётом `reccmp --nolib`, что `function_count`/`Implemented` станут 41/41, а Accuracy/Progress ≈99.55% и что строки/исключения в notes/fantoms.md остаются согласованными.
2. SKIP_TIME: решение по partial-view `SKIP_ENTITY`/`SKIP_TIME_WORLD_DATA` — заменить на канонический тип/поля или оформить layout-KEEP исключением в §8.61 с ref-доказательством; то же для hex-extents в §8.61/§8.72/§8.45/§8.48 (B19-20).
3. Smoke/SHADER/others: решение, считать ли подозрения S1–S4 отдельными оригинальными багами (нужен ли bug-log), или оставить только отмеченные подтверждённые записи B19-03/04/05/06/07/08/09.
