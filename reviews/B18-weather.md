# Ревью декомпиляции — пачка B18-weather

- **Дата:** 2027-01-01
- **SHA HEAD:** `901cec5fb5e5c0b6683d63331b333452833a8763` (`docs: close AGENTS section 1-8 style audit`)
- **Состав пачки:** `CANCLOUDS`, `SUN`, `Rain`, `Tornado`, `Lightning` (88 строк отчётов: 10 + 13 + 18 + 27 + 20; B18 из `docs/decompilation-review.md` §4)
- **Режим:** строго read-only. Начальный `git status --short`: только untracked `docs/decompilation-review.md` и `reviews/`; отслеживаемые файлы и git-индекс не менялись. Единственный созданный файл — `reviews/B18-weather.md`. Модули не пересобирались. `ref_inventory` и `--check-catalogue` выполнялись in-memory (без перезаписи `reports/inventory/*.json`).

## 1. Итог по пачке

| Модуль | Accuracy / Progress | Implemented / function_count | Вердикт | Находки (B/M/m/N) | Кратко |
|---|---|---:|---|---:|---|
| `CANCLOUDS` | **98.790036% / 98.790036%** | **10 / 10** | **ACCEPTED WITH RESIDUES** (IN PROGRESS) | 0 / 0 / 1 / 0 | 9/10 строк exact; одна строка ниже 100% (`Execute` 87.9004%) — доказанный compiler tie-break без пропущенной логики. MINOR: литерал `19` в обратных циклах и устаревшие имена в `notes/canclouds.md`. |
| `SUN` | **94.621823% / 94.621823%** | **13 / 13** | **FINDINGS** (функционально ACCEPTED WITH RESIDUES; IN PROGRESS) | 0 / 1 / 2 / 1 | 10/13 exact; три остатка (`Realize` 69.2264%, `LoadWeatherIni` 86.4698%, `ProcessMessage` 74.3875%) разобраны и подтверждены по `ref`. MAJOR: не записан в `docs/original-engine-bugs.md` бесконечный цикл парсера `LoadWeatherIni` на неизвестном ключе/пробеле; `notes/sun.md` описывает это неверно. MINOR: неполное доказательство #106 и устаревшая таблица/имена в notes. NOTE: 1 unclassified байт в jump table внутри module range. |
| `Rain` | **100.000000% / 100.000000%** | **18 / 18** | **FINDINGS** (приёмка 100% чистая; IN PROGRESS/CLOSED по notes) | 0 / 1 / 1 / 1 | Все 18 строк exact, datacmp/vtable/verexp/PE-аудит чисты. MAJOR: пропущенный original-engine bug — `RAIN::Init` возвращает `-1` (true для `BOOL`/`dword ok`) при отсутствии сущности `sea`, инициализация считается успешной при неинициализированных `m_sea`/текстурах. MINOR: устаревшие имена/классы в notes. NOTE: неинициализированные хвостовые поля `RAIN_MESH` в `DrawMesh` фактически не читаются движком. |
| `Tornado` | **100.000000% / 100.000000%** | **27 / 27** | **ACCEPTED WITH RESIDUES** (код 100%, MINOR docs drift) | 0 / 0 / 1 / 0 | Все 27 строк exact, datacmp 2/0, vtable 4/4 100%, verexp пуст, PE-аудит чист в module range. MINOR: `notes/tornado.md` использует устаревшие имена и перепутывает `Execute`/`Realize`/`f4` в таблице и описании поведения. |
| `Lightning` | **100.000000% / 100.000000%** | **20 / 20** | **ACCEPTED WITH RESIDUES** (код 100%, MINOR docs drift) | 0 / 0 / 1 / 0 | Все 20 строк exact, datacmp 0/0, vtable 3/3 100%, verexp пуст, PE-аудит чист в module range. MINOR: `notes/Lightning.md` использует устаревшие имена базовых/folded-символов (`LIGHTNING_BASE`, `f4`/`f5`, `Set6`). |

**Итог по пачке:** 0 BLOCKER / **2 MAJOR** / **6 MINOR** / **2 NOTE**. Обе MAJOR — пропущенные записи в `docs/original-engine-bugs.md` (поведение в исходниках сохранено как в `ref/`), с сильными доказательствами по исходнику, `ref/rea` и вызову из ENGINE. Критерии приёмки по строкам (`Implemented == function_count`, `datacmp 0`, `verexp` пуст, все vtables 100%, `annotations_lint --strict`, `ref_inventory` без missing module body) выполнены для всех пяти модулей.

## 2. Метрики из `reports/reccmp/*.json` и сверка с notes

Снято из канонических `reports/reccmp/<T>.json` (timestamp внутри отчётов: CANCLOUDS `2027-01-01 13:31:58`, SUN `13:34:01`, Lightning `16:34:15`, Rain `16:40:32`, Tornado `16:40:41`; mtime исходников раньше отчётов). Дополнительно read-only запущены `reccmp-datacmp --all --verbose`, `reccmp-verexp`, `reccmp-vtable`, `annotations_lint.py --strict` (по 5 каталогам — чисто, exit 0).

| Модуль | Accuracy / Progress | fc / rows | Implemented | Строки ниже 100% (raw matching) | datacmp | vtables | verexp |
|---|---|---:|---:|---|---|---|---|
| `CANCLOUDS` | 98.790036% / 98.790036% | 10 / 10 | 10/10 | `Execute` 0x100013b0 — 87.9004% | 3 vars, 0 issues | 2/2 100% | пуст |
| `SUN` | 94.621823% / 94.621823% | 13 / 13 | 13/13 | `Realize` 0x100011e0 — 69.2264%; `LoadWeatherIni` 0x10001fc0 — 86.4698%; `ProcessMessage` 0x10003300 — 74.3875% | 2 vars, 0 issues | 2/2 100% | пуст |
| `Rain` | 100.000000% / 100.000000% | 18 / 18 | 18/18 | — | 1 var, 0 issues | 3/3 100% | пуст |
| `Tornado` | 100.000000% / 100.000000% | 27 / 27 | 27/27 | — | 2 vars, 0 issues | 4/4 100% | пуст |
| `Lightning` | 100.000000% / 100.000000% | 20 / 20 | 20/20 | — | 0 vars, 0 issues | 3/3 100% | пуст |

Сверка с notes:
- `notes/canclouds.md` — 98.79%, 10/10, `Execute` 87.90 совпадают; остаток и разбор `ProcessMessage` (закрыт через `CLOUDS_ORIENTATION` + `MESSAGE_PAYLOAD_CURSOR`) соответствуют текущему исходнику.
- `notes/sun.md` — 94.62%, 13/13, три открытые строки совпадают; есть устаревшая ячейка таблицы `Realize 51.30` (см. B18-m02). Разборы остатков (`Realize` 69.23, `LoadWeatherIni` 86.47, `ProcessMessage` 74.39) проверены по `ref` (см. §4).
- `notes/rain.md`, `notes/tornado.md`, `notes/Lightning.md` — 100% и все счётчики совпадают, но таблицы/имена символов частично устарели (B18-m04..m06).

Актуальность отчётов: 4 встроенных source-сниппета (`CANCLOUDS::Execute`, `SUN::Realize`, `SUN::LoadWeatherIni`, `SUN::ProcessMessage`) побайтно/построчно совпали с текущими файлами (0 расхождений); у 100%-модулей сниппетов нет. Отчёты новее исходников, `reports/reccmp/index.html` содержит все пять целей с текущими значениями.

## 3. Находки

### Подтверждённые находки

#### MAJOR

**B18-M01 — `Rain`: `RAIN::Init` возвращает `-1` (истина) при отсутствии `sea`, движок считает Init успешным; баг не записан в `docs/original-engine-bugs.md`** (MAJOR, missing original-engine bug)
- Файл/строка: `sd1_source/Rain/b_rain.cpp:44-46` (`if (seaId == -1) return -1;`), последующее использование `m_sea->WaveHeight(...)` в `sd1_source/Rain/b_rain.cpp:240-242`.
- Суть: `Init` объявлен как `BOOL`. При `FindEntityByName("sea", 0) == -1` он возвращает `-1`, что в `BOOL`/`dword` истинно. ENGINE вызывает `ok = entity->Init(&m_baseApi)` в `dword ok` и проверяет `if (!ok)` (`sd1_source/ENGINE/g09_layer.cpp:618,621,636`), поэтому `0xFFFFFFFF` принимается за успех. После этого `m_sea` (а также `m_dropTexture`/`m_splashTexture`, т.к. `Init` вернулся до их загрузки) остаются неинициализированными; первый `Execute` в цикле спавна всплесков (`b_rain.cpp:227-246`) обращается к `m_sea->WaveHeight` через неинициализированный указатель.
- Доказательство: `ref/rea/ida/Rain/asm/100011F0.asm:65-71`: `0x100012ad cmp eax,0FFFFFFFFh`; `0x100012b0 jnz loc_100012BC`; `0x100012b2 or eax,eax` (eax остаётся `-1`); `0x100012b9 retn 4`. В `docs/original-engine-bugs.md:2579-2584` запись #209 описывает только отсутствие проверки `GetEntity(seaId)` на NULL, но не truthy-возврат `-1` и не неинициализированные текстуры/`m_sea` на этом пути. В `notes/rain.md:127` факт `returns -1` упомянут без квалификации как баг.
- Рекомендуемое действие: добавить отдельную запись в `docs/original-engine-bugs.md` (модуль `Rain`, `RAIN::Init`, `0x100011F0`, `b_rain.cpp:44-46,240-242`, asm-выдержка, эффект, статус «preserved to match ref»); при желании расширить #209 перекрёстной ссылкой. Исходник не менять (сохранение `ref`).

**B18-M02 — `SUN`: бесконечный цикл `SUN::LoadWeatherIni` на неизвестном ключе/ведущем пробеле не записан в bug-log; notes описывают поведение неверно** (MAJOR, missing original-engine bug)
- Файл/строка: `sd1_source/SUN/SUN.cpp:419-443` (ключевой цикл `ReadFile` 424-431, `SetFilePointer(-1)` 433, поиск ключа 435-441, `if (keyIndex >= SUN_KEY_NAME_COUNT) continue;` 442-443); неверное описание в `notes/sun.md:142-143`.
- Суть: после чтения ключа файл откатывается на разделитель (`SetFilePointer(-1)`), а при отсутствии совпадения `continue` возвращает в начало внешнего цикла без продвижения файла. Следующая итерация читает тот же пробел/табуляцию, сразу выходит из цикла ключа (`inputChar == ' ' || '\t'`), обнуляет `inputBuffer[0]`, снова откатывает файл на тот же символ, не находит пустую строку среди 31 ключа и повторяет вечно. То же происходит на любой строке ключа, начинающейся с пробела/таба. Замечание notes «Unknown keys skip to the next key without consuming the value» неверно: значение не пропускается, а парсер зависает на разделителе.
- Доказательство: `ref/rea/ida/SUN/asm/10001FC0.asm`: `0x1000295d call SetFilePointer` (откат -1), поиск `0x1000296d..0x10002987` (`inc esi; ... jl 0x1000296D`), при промахе `0x1000298d jmp def_10002A8A`; `def_10002A8A` — метка внешнего цикла на `0x100028f4` (в asm: `0x100028f4: xor esi,esi ; jumptable 10002A8A default case`), далее `0x10002906..0x10002944` читает тот же символ и выходит на пробеле/табе, `0x10002946..0x1000295d` снова откатывает файл. В `docs/original-engine-bugs.md:1785-1798` (#106) этот дефект не упомянут. Штатный `RESOURCE\weather.ini` содержит только известные ключи (это отмечено в #106), поэтому игра на нём не зависает.
- Рекомендуемое действие: добавить запись в `docs/original-engine-bugs.md` (`SUN`, `LoadWeatherIni`, `0x10001FC0`, `SUN.cpp:424-443`, asm-выдержки, эффект «hang on unknown key/leading whitespace», preserved); исправить `notes/sun.md:142-143`. Исходник не менять.

#### MINOR

**B18-m01 — `SUN`: запись #106 неполна по переполнениям/индексам `LoadWeatherIni`; `lineCursor = inputBuffer - 1` — pointer-before-array UB** (MINOR, неполные доказательства/документация)
- Файл/строка: `sd1_source/SUN/SUN.cpp:404,416,421,455-473,571-580,64`; `docs/original-engine-bugs.md:1785-1798`; `notes/sun.md:134-143,261-264`.
- Суть: #106 фиксирует переполнение `indexBuffer[31]` на первой строке, `inputBuffer[256]` в ключевом цикле, неконтролируемый `periodIndex` и `m_presets[-1]` при отсутствии файла, но не перечисляет:
  1. цикл значения (`lineCursor[++lineIndex]`/`ReadFile` в `&lineCursor[lineIndex+1]`, `SUN.cpp:455-473`) пишет в `inputBuffer[256]` без верхней границы (ref asm `0x100029f1..0x10002a30`);
  2. `strcat` четырёх текстурных буферов `m_presets[periodIndex].m_texture*[256]` (`SUN.cpp:571-580`) без контроля длины — в асме инлайн-копии `repne scasb`/`rep movsd`/`movsb` в смещения `+0x100/+0x200/+0x300/+0x400` без ограничения (`ref/rea/ida/SUN/asm/10001FC0.asm` cases 26-29, `0x10002fd9..0x10003118`);
  3. результат первого `ReadFile` игнорируется (`SUN.cpp:404`), при пустом/непрочитанном файле `indexBuffer[0]` неинициализирован;
  4. `m_presetIndex` из первой строки (`SUN.cpp:416`) не проверяется на диапазон до `m_presets[m_presetIndex]` в `Init` (`SUN.cpp:64`) — #106 упоминает неконтролируемый `periodIndex`/`m_presetIndex` в целом, но не эту конкретную точку чтения;
  5. `lineCursor = inputBuffer - 1` (`SUN.cpp:421`) формирует указатель на элемент перед массивом (формально UB C/C++), затем используется только как база для `[lineIndex+1]`; ref asm делает то же (`0x10002946 lea eax,[String1]; dec eax`, `var_588`).
- Доказательство: исходник, `ref/rea/ida/SUN/asm/10001FC0.asm` (адреса выше), запись #106.
- Рекомендуемое действие: расширить запись #106 перечисленными путями и asm-адресами; в notes зафиксировать UB `inputBuffer - 1` как сохранённую форму; исходник не менять.

**B18-m02 — `SUN`: устаревшая таблица/имена в `notes/sun.md`** (MINOR, docs drift)
- Файл/строка: `notes/sun.md:48` (`SUN::Realize` 51.30) против фактических 69.2264% (`reports/reccmp/SUN.json`, `notes/sun.md:18,202,212`); `notes/sun.md:42-43` (`?f5@Entity...`, `?f4@Entity...`) против текущих аннотаций/отчёта (`?ProcessMessage@Entity@@UAEJKKK@Z`, `?Realize@Entity@@UAEJKJ@Z`); `notes/sun.md:142-143` — неверное описание неизвестного ключа (см. B18-M02).
- Доказательство: `notes/sun.md`, `reports/reccmp/SUN.json`, `reccmp/annotations/SUN.cpp:9-18`.
- Рекомендуемое действие: обновить значение `69.23`, актуализировать имена folded-символов и описание парсера.

**B18-m03 — `CANCLOUDS`: литерал `19` в обратных циклах и противоречащая заметка о замене литералов; устаревшие имена в notes** (MINOR, стиль/документация)
- Файл/строка: `sd1_source/CANCLOUDS/CANCLOUDS.cpp:61` и `:173` — `for (long i = 19; i >= 0; --i)` при наличии `CANCLOUDS_PARTICLE_COUNT 20`; `notes/canclouds.md:198-201` утверждает «Replaced literal loop bounds and fixed-array capacities with sizeof(array)/sizeof(array[0]) and named capacities»; `notes/canclouds.md:33,37` указывают `?f5@Entity@@UAEKKKK@Z`/`?f4@Entity@@UAEKKK@Z`, тогда как текущие аннотации/отчёт — `?ProcessMessage@Entity@@UAEJKKK@Z`/`?Realize@Entity@@UAEJKJ@Z` (0x10001020/0x10001070).
- Доказательство: исходник, `notes/canclouds.md`, `reccmp/annotations/CANCLOUDS.cpp:9-18`, `reports/reccmp/CANCLOUDS.json`.
- Рекомендуемое действие: заменить `19` на `CANCLOUDS_PARTICLE_COUNT - 1` (константное выражение, кодогенерация не должна измениться — проверить сборкой), исправить notes.

**B18-m04 — `Rain`: устаревшие имена классов/folded-символов в `notes/rain.md`** (MINOR, docs drift)
- Файл/строка: `notes/rain.md:36-37,56-67,74-78` используют `RAIN_BASE`, `??0RAIN_BASE@@QAE@XZ`, `??_ERAIN_BASE@@UAEPAXI@Z`, `?Init@RAIN_BASE`, `?Set6@RAIN_BASE`, `?f4@RAIN_BASE`, а для 0x10001090 — `??_ERAIN_BASE`; текущие отчёт/аннотации: `GAME_ENTITY::GAME_ENTITY` / `GAME_ENTITY::Init` / `GAME_ENTITY::SetAllValues` / `GAME_ENTITY::Realize`, `??_GEntity@@UAEPAXI@Z` (0x10001090), `?ProcessMessage@GAME_ENTITY@@UAEJPAE@Z`; таблица `RAIN_BASE` vtable против `GAME_ENTITY::vftable` в отчёте.
- Доказательство: `notes/rain.md`, `reports/reccmp/Rain.json`, `reccmp/annotations/Rain.cpp:9-30,74-78`.
- Рекомендуемое действие: актуализировать таблицу/имена в notes (код, аннотации и 100% приёмка корректны).

**B18-m05 — `Tornado`: `notes/tornado.md` перепутывает `Execute`/`Realize`/`f4` и использует устаревшие имена** (MINOR, docs drift)
- Файл/строка: `notes/tornado.md:64-65` — 0x10001cb0 назван `TORNADO::Realize`/`?Realize@TORNADO@@UAEKK@Z`, 0x10001f20 — `TORNADO::f4`/`?f4@TORNADO@@UAEKKK@Z`; фактически в отчёте/аннотациях: 0x10001cb0 `TORNADO::Execute` (`?Execute@TORNADO@@UAEJK@Z`), 0x10001f20 `TORNADO::Realize` (`?Realize@TORNADO@@UAEJKJ@Z`). Соответственно перепутаны описания поведения `notes/tornado.md:176-186` (блок `Realize` описывает обновление/wind/ship-event, т.е. `Execute`; блок `f4` описывает отрисовку, т.е. `Realize`). Также устарели `TORNADO_BASE`/`??_GTORNADO_BASE`/`?Set6@TORNADO_BASE`/`?f4` в `notes/tornado.md:40-50,68-79,137,269-272` против `GAME_ENTITY`/`Entity` в отчёте и аннотациях.
- Доказательство: `reports/reccmp/Tornado.json`, `reccmp/annotations/Tornado.cpp:7-58`, исходник `TORNADO.cpp:88-159`.
- Рекомендуемое действие: исправить таблицу, имена и описания поведения в notes.

**B18-m06 — `Lightning`: устаревшие base/folded-имена в `notes/Lightning.md`** (MINOR, docs drift)
- Файл/строка: `notes/Lightning.md:48-58,69,191` — `LIGHTNING_BASE`, `??0LIGHTNING_BASE`, `?Init@LIGHTNING_BASE`, `?Set6@LIGHTNING_BASE`, `?f4@LIGHTNING_BASE`, а в строке 49 для 0x10001050 указан `?Execute@Entity@@UAEKK@Z`; по текущим отчёту/аннотациям класс базы — `GAME_ENTITY` (`??0GAME_ENTITY@@QAE@XZ`, `?Init@GAME_ENTITY@@UAEHPAX@Z`, `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z`), для 0x10001050 — `?ProcessMessage@Entity@@UAEJPAE@Z`; 0x10001060 — `??_EGAME_ENTITY@@UAEPAXI@Z` / `Entity::scalar deleting destructor`; 0x100010c0 — `?Realize@LIGHTNING_BASE...`/`?ProcessMessage@GAME_ENTITY...` (в отчёте `GAME_ENTITY::ProcessMessage`).
- Доказательство: `reports/reccmp/Lightning.json`, `reccmp/annotations/Lightning.cpp:9-48`.
- Рекомендуемое действие: актуализировать имена в notes.

#### NOTE

**B18-N01 — `SUN`: один unclassified байт `0x100031d3` внутри module range — данные jump table, не пропущенное тело** (NOTE)
- `structure_audit --module SUN` возвращает span `0x100031d3` size 1 class `unclassified` (плюс вне module range code `0x100095b5` CRT). Проверка байтов `ref/MODULES/SUN.dll`: `0x100031d3 = 0x10` — старший байт dword-записи `0x10002fca` по адресу `0x100031d0` (entry 25 switch-таблицы `0x1000316c..0x100031e7`, LoadWeatherIni). Это данные, не код; `notes/sun.md:331-341` уже это объясняет, `blindspots` даёт `gap-unexplained: 0`, strong starts 0. Действий не требуется.

**B18-N02 — `Rain`: `RAIN_MESH::unk_14/unk_18` не инициализируются в `DrawDrops`, но потребитель их не читает** (NOTE)
- `sd1_source/Rain/b_rain.cpp:187-192` заполняет `m_flags`, `m_triangles`, `m_vertices`, `m_triangleCount`, `m_vertexCount`, оставляя `unk_14`/`unk_18` стека неинициализированными (так же в `ref`, `notes/rain.md:117-120,173-175`). Проверено по `sd1_source/ENGINE/g12_math.cpp:811` (`ENGINE_3D_RENDERER::DrawMesh`): читаются только `triCount`, `vertCount`, `flags`, `verts`, `tris` (первые пять dword дескриптора); хвостовые dword не используются. Вреда в текущем движке нет; поле оставлено для размера кадра/раскладки. Действий не требуется, если только `DrawMesh` не начнёт читать хвост.

### Непроверенные подозрения (не подтверждены как баги)

- **`Tornado`:** `TORNADO::Init` не проверяет результаты `LoadTextureResource` (может вернуть `-1`) и `new TORNADO_SMOKE`; возможное поведение при отказе загрузки текстуры не прослежено до рендерера. Кроме того, `TORNADO_PARTICLES::TORNADO_PARTICLES` не инициализирует `m_vertexCount` (его выставляет первый `Update`); если ENGINE вызовет `Realize` до первого `Execute`, `DrawSpriteQuads` получит неинициализированное число. Порядок вызовов ENGINE для newly-created сущности не трассировался, триггер не доказан.
- **`Lightning`:** `LIGHTNING::Init`/`Execute`/`GenerateStrike` не проверяют `m_view` после повторного `GetCamera(0)`? (в `Init` проверка есть), а `LIGHTNING::Init` «reload» камеры после загрузки текстуры проверен — подозрений нет; отдельно не проверял поведение `AddSegment` при исчерпании ёмкости за пределами 128 сегментов (гард `vertexCursor < 1024 && triangleCursor < 512` не даёт переполнения массивов; `m_pointCount` не превышает 128).
- **`SUN`:** `m_api->GetEntity(m_api->FindEntityByName(...))` при `-1` безопасно: `LAYER::GetEntity` (`sd1_source/ENGINE/g09_layer.cpp:318`) проверяет `IsValidEntity(handle)` и возвращает 0; результат в `SUN::Realize` проверяется для `sky`/`sea` (null-safe). Не баг.

## 4. Проверено и чисто

- **Метрики/приёмка:** все 5 канонических отчётов прочитаны; `function_count` 10/13/18/27/20 = 88 строк; `Implemented == function_count` у всех; `datacmp` 8 переменных суммарно, 0 issues; vtables 2/2, 2/2, 3/3, 4/4, 3/3 = 100%; `verexp` пуст у всех; `annotations_lint.py --strict` по 5 файлам — exit 0; `ref_inventory.build` + `check_catalogue` in-memory — rc 0, «missing module body» 0 у всех (CANCLOUDS 10/120, SUN 13/177, Rain 17/133 + `$E2`, Tornado 26/235 + split ctor, Lightning 21/131 + `_srand` LIBRARY — все расхождения объяснены notes).
- **Структурный аудит:** `blindspots.py --module <T>`: `gap-unexplained` = 0/0/1/3/1, из них с non-padding bytes 0 у всех; strong structure-only starts 0 у всех. `structure_audit.py`: в module range нет `code`/`unclassified` кроме объяснённого 1-байтного data-span у SUN (B18-N01) и нет strong starts; `code`-spans в Tornado/Rain/Lightning/CANCLOUDS лежат в CRT-диапазоне выше module range.
- **Строки ниже 100% и diff:** проверены все 4 payload'а (`CANCLOUDS::Execute`, `SUN::Realize`, `SUN::LoadWeatherIni`, `SUN::ProcessMessage`) и соответствующий `ref/rea` asm.
  - `CANCLOUDS::Execute` 87.9004%: 188 matched-инструкций; orig-only/rec-only — регистровые/стековые/FPU-перестановки; все `call`/ветвления/циклы присутствуют (включая `rand`/sqrt/clamp/event `MSG_ENGINE_DELETE_ENTITY`); семантика spawn-цикла `if (spawned++ >= spawnTarget) break;` сверена с `ref/rea/ida/CANCLOUDS/asm/100013B0.asm` (`0x10001595 cmp eax,ecx; jge ...; inc eax` и `0x10001422`..`0x100015e6`): reference тоже инициализирует частицу и затем сравнивает счётчик, т.е. число спавнов/поведение совпадает; `spawned` мёртв после цикла.
  - `SUN::Realize` 69.2264%: все вызовы виртуальных слотов/импортов совпадают по количеству и смещениям (кроме 3 намеренно отсутствующих `__ftol`: reference пересобирает `fogColor` побайтно через `(int)(float)` — проверено по `100011e0.asm 0x10001240..0x1000128d`, результат тождественен `preset->m_fogColor & 0xFFFFFF` для 24-битного цвета; dead-чтения `nextPreset->m_fogColor/m_skyColor` по `0x1000122a..123c`/`0x1000170b..1722` перезаписываются до использования (`0x1000176a` затирает слот `var_17C` vtable-указателем), поэтому их отсутствие не меняет поведение; остальное — stack-slot/x87/register scheduling).
  - `SUN::LoadWeatherIni` 86.4698%: 50 jumps/50 jumps, все 31 case, вызовы `_strtoul`/`_strtod`/`_strtoxl`/ReadFile/SetFilePointer/CloseHandle/lstrcmpiA присутствуют; единственный rec-only `lstrcmpiA` — результат peeling первого сравнения цикла компилятором (ref имеет один общий блок `0x1000296d..9987`); семантика/счётчики сохранены.
  - `SUN::ProcessMessage` 74.3875%: 1 call/1 call (`GetCoreInterface` слот `+0xF0`), 5 jumps/5 jumps, типы 14/13 и `UpdateWeather` только в type 14; различие — распределение `pData`/zero по регистрам (`edi` vs `eax`) и рематериализация констант; FIELD offsets `+0xE8/+0xEC` совпадают с `PLAYER`/`GAME_DATE_TIME` accessors (`GetMinute`/`GetHour`).
- **Исходники:** прочитаны все 15 файлов (`.cpp`/`.h`) пяти модулей и необходимые `COMMON_H`: `entity.h`, `game_entity.h`, `message.h`, `message_cursor.h`, `messages.h`, `weather.h`, `d_types.h`, `game_date_time.h`/player types (фрагменты). Логика, типы, знаковость, границы, API-смещения и обработка ошибок сверены с `ref/rea/ida` (частично: `CANCLOUDS/10001080,100012C0,100013B0`; `SUN/100011e0,10001fc0,10003300`; `Rain/100011F0`; `Lightning/10002010`, плюс заголовки/адреса из отчётов). Исключения style-audit по своим модулям проверены:
  - `Rain` §8.62 (`RAIN.h:36-37` `RAIN_VERTEX::u/v`): подтверждено — D3D UV в фиксированном 0x28-byte vertex, записываются в `DrawDrops` (`b_rain.cpp:113-114` и далее), layout сохранён;
  - `Tornado` §8.70 (`TORNADO.h:71` `TORNADO_RING::u`): подтверждено — U-координата кольца, `SMOKE.cpp:16,134`, фиксированный 0x10-byte descriptor;
  - `Lightning` §8.53 (`LIGHTNING.h:26-27` `LIGHTNING_VERTEX::u/v` + rule 7 `LIGHTNING_SEGMENT_*`): подтверждено — UV в 0x28-byte vertex, записываются в `AddSegment`, счётчики 8/4 вынесены в константы и используются в `b_lightning.cpp:307-308`;
  - `CANCLOUDS` и `SUN`: `style_rules_scan --module ... --include-exempt` даёт candidate=0 (у SUN только `likely_exempt`: cleanup-`goto`/`done`, локальные scratch-массивы, `unk_*`/`pad_*`), поэтому отдельных §8-секций нет; вероятные исключения проверены по смыслу, хакеров ради очков не найдено.
- **Жёсткие правила:** все 15 C/C++/H файлов — ASCII, CRLF (0 bare CR/LF-only), 0 комментариев в `sd1_source/<T>/`, 0 `__FILE__`/`__LINE__`, нет `__asm`/intrinsics (в B18 нет утверждённых asm-блоков), нет `goto`-спагетти (SUN использует только forward cleanup `goto done`), нет byte patches, cp1251 не используется. `style_rules_scan` не выявил запрещённых приёмов сверх задокументированных исключений; raw pointer arithmetic/view-артефактов в проверенных файлах не найдено (кроме отмеченного `inputBuffer - 1` и `SUN_MESSAGE_FIELD` как обычного union для float/dword payload; `CLOUDS_ORIENTATION` — семантическая структура, не raw-view).
- **Аннотации:** все 5 `reccmp/annotations/<T>.cpp` прочитаны; маркеры FUNCTION/LIBRARY/VTABLE/GLOBAL/STRING на месте, folded/ICF-имена соответствуют отчётным строкам и `annotations_lint --strict` чист; vtables 100% у всех; `Rain` 0x10001b40 `$E2` помечен FUNCTION без SYMBOL (модульный local-static dtor, объяснено notes), `Lightning` `_srand` помечен LIBRARY (CRT-библиотека, объяснено notes); данные/строки соответствуют `datacmp` MATCH.
- **Bug-log (существующие записи):** проверено присутствие и содержание записей по модулям: #5 (Rain Init wrong check + uninit origin), #106 (частично, см. B18-m01), #120 (Tornado ProcessMessage null), #144 (Tornado leak m_smoke), #205-208 (Lightning swap/m_points OOB/init dtor/GetLight), #209-210 (Rain m_sea null/compaction), #241-242 (CANCLOUDS m_node/wind uninit), #265-266 (SUN fallback pData/div-zero). Поведение в исходниках для них сохранено.
- **Отсутствие изменений:** `git status --short` после проверки не изменил отслеживаемые файлы/индекс; `reports/` и `notes/` не переписывались; `reports/inventory` не изменялся (in-memory).

## 5. Покрытие и ограничения

- **Функции/файлы:** 88 функциональных строк в 5 модулях; прочитаны все 15 исходных/заголовочных файлов модулей, 5 аннотационных каталогов, 5 канонических и 5 `_full` JSON-отчётов, 4 source-сниппета (совпали 4/4), все 4 diff-нагрузки строк ниже 100%.
- **`ref/rea` asm:** просмотрены частично/целево: `ref/rea/ida/CANCLOUDS/asm/100013B0.asm` (spawn/update/tail), `SUN/asm/100011e0.asm` (prologue, coordinator/sky, moon block/tail), `SUN/asm/10001FC0.asm` (ключевой/значение циклы, cases 26-29, jump table/tail), `SUN/asm/10003300.asm` (type-14 payload/tail), `Rain/asm/100011F0.asm` (Init error path), `Lightning/asm/10002010.asm` (prologue/arg use). `CANCLOUDS/10001080.asm`, `CANCLOUDS/100012C0.asm`, `SUN/10003300.asm` — по адресам/выборочно через diff; полные тела 100%-строк по asm не перечитывались (для них relied on 100% instruction match + чтение исходников).
- **Не проверялось:** полная построчная сверка всех `ref/rea` asm 100%-функций (Tornado `PARTICLE/SMOKE/TORNADO`, CANCLOUDS Init/ProcessMessage, Lightning GenerateStrike/AddSegment, Rain Execute/DrawDrops/Realize и т.п.); не пересобирались модули (по ограничению задания); не проверялись `_full.html`, `pytest`, `marker_audit` и другие цели. `ref_inventory` вызывался in-memory, поэтому `reports/inventory/*.json` не обновлялись (в рабочем дереве они git-ignored; на вывод не влияет).
- **Артефакт:** в каталоге `sd1_source/Lightning/` присутствует локальный git-ignored `vc60.idb` (не отслеживается git; к приёмке/коду отношения не имеет).

## 6. Открытые вопросы

1. Считать ли `RAIN::Init`, возвращающий `-1` при отсутствии `sea` (B18-M01), отдельным багом (рекомендация — да, отдельная запись/ссылка на #209); нужно решение владельца по формулировке записи в `docs/original-engine-bugs.md`.
2. Нужно ли исправлять `notes/sun.md:142-143` и добавлять запись о бесконечном цикле `LoadWeatherIni` (B18-M02) как отдельный оригинальный баг; при этом штатный `weather.ini` не затронут.
3. Нужно ли документально закрепить `lineCursor = inputBuffer - 1` (SUN) как сохранённую UB-форму и оформить ли `CANCLOUDS.cpp:61,173` замену `19` → `CANCLOUDS_PARTICLE_COUNT - 1` с перепроверкой `reccmp` (ожидается отсутствие изменения строк).
4. Нужно ли обновлять устаревшие table/имена в notes всех пяти модулей (B18-m02..m06) или оставить их как исторический контекст с оговоркой в notes.
