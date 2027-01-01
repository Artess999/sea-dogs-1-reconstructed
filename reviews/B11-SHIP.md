# B11-SHIP — независимое ревью декомпиляции (`SHIP`, `SAIL`, `CANNON`)

> **Дата:** 2027-01-01  
> **SHA HEAD:** `901cec5fb5e5c0b6683d63331b333452833a8763`  
> **Состав пачки:** `SHIP`, `SAIL`, `CANNON` — 215 строк отчётов (59 + 86 + 70).  
> **Рабочее дерево:** до и после проверок `git status --short` — только `?? docs/decompilation-review.md` и `?? reviews/` (файлы координатора/других пачек); отслеживаемые файлы, исходники, `notes/`, `docs/`, `reccmp/`, `reports/reccmp/`, git-индекс не изменялись. Создан только `reviews/B11-SHIP.md`.  
> **Режим:** read-only. Модули не пересобирались; использованы существующие accepted/analysis сборки. `ref_inventory.py --check-catalogue` перезаписал git-игнорируемые `reports/inventory/{SHIP,SAIL,CANNON}.json` (побочный эффект инструмента; `reports/reccmp/` не тронут).

## 1. Метрики и таблица по модулям

Метрики сняты с канонических `reports/reccmp/<T>.json` (JSON timestamp UTC: SHIP `2027-01-01 12:09:10`, SAIL `12:42:40`, CANNON `13:34:06`; отчёты новее analysis/accepted DLL+PDB и последних коммитов исходников) и пересчитаны по строкам `type=1` с effective-семантикой `project_totals.py`/`regress.py`.

| Модуль | Accuracy / Progress | Implemented / function_count | Вердикт | Находки (B/M/m/N) | Кратко |
|---|---|---|---|---|---|
| `SHIP` | **96.223783% / 96.223783%** (raw 96.180324%) | **59 / 59** | **FINDINGS** | 0 / 2 / 2 / 1 | 59/59 реализованы; 7 raw / 6 effective строк ниже 100% (52 raw exact + 1 effective); все 7 разобраны в `notes/ship.md` и по diff — это compiler/source-shape остатки, не пропущенные ветви. 5/5 vtables 100%, `datacmp` 26 vars / 0 issues, `verexp` пуст, `.text` parity `0x1916a`. Найдены пропущенные записи об оригинальных багах IDF/UpdateSails/Init и style-замечание в `OnWave`, плюс устаревшие числа/имена в notes. |
| `SAIL` | **99.992862% / 99.992862%** | **86 / 86** | **FINDINGS** | 0 / 1 / 3 / 1 | 86/86 реализованы; одна строка ниже 100% — `SAIL_MESH_LOD0::Advance` 99.3862% (только scheduling/register/inc+fild), разобрана в notes; 9/9 vtables 100%, `datacmp` 14 vars / 0 issues, `verexp` пуст, `.text` parity `0xe5be`. Найден пропущенный оригинальный null-deref `GetCamera(0)` в `Realize`, 5 LF-only `.cpp` (нарушение CRLF-правила AGENTS), магическая `6` и устаревшие notes/ссылки. |
| `CANNON` | **98.908463% / 98.908463%** | **70 / 70** | **FINDINGS** | 0 / 4 / 2 / 0 | 70/70 реализованы; 6 строк ниже 100% (64 exact), все разобраны в notes; diff-проверка подтверждает равенство вызовов/ветвей и только frame/register/x87/slot остатки. 5/5 vtables 100%, `datacmp` 32 vars / 0 issues, `verexp` пуст, `.text` parity `0xf12a`. Найдены пропущенные оригинальные баги destructor/Init и IDF, пропуск `CANNON` в `#313` по загрузчикам `WORLD_DATA`, недоказанный partial-view `CANNON_ENTITY`, плюс drift notes/каталога. |

### Строки ниже 100%

| Модуль | Адрес | Функция | Raw matching | Effective | Разбор в notes | Проверка diff |
|---|---|---|---:|---|---|---|
| SHIP | `0x10001e60` | `SHIP::LoadDef` | 93.3723% | нет | `notes/ship.md:281` | 3 call vs 3 call; различия — reload/store-order, case-201/202/203 spills, branch displacement; пропущенных вызовов/ветвей нет |
| SHIP | `0x10004810` | `SHIP::AdvancedExecute` | 97.4359% | **да** | `notes/ship.md:282` | 1 block, 35 both / 15+15 only; те же 3 косвенных call; только eax/ecx/edx rotation в pickup-success |
| SHIP | `0x100051a0` | `SHIP::Move` | 35.6082% | нет | `notes/ship.md:283` | 9 call vs 9 call; frame `0x1078` vs `0x1100`, массовая перестановка stack-slot/offset; набор call/call-target совпадает |
| SHIP | `0x10009400` | `SHIP::ProcessMessage(unsigned char *)` | 71.1174% | нет | `notes/ship.md:284` | 4 vs 3 calls из-за tail-merge `IDF::~IDF`: у нас общий вызов в конце valid-ветки, ref имел отдельный вызов в invalid-ветке; поведение одинаково (destructor вызывается) |
| SHIP | `0x1000b990` | `SHIP::PointMove` | 52.9000% | нет | `notes/ship.md:285` | 0 call/0 call; frame `0x400` совпадает; 471/471 только-различий — spills/operand-order/branch offsets |
| SHIP | `0x1000cb70` | `SHIP::HitEffect` | 92.4115% | нет | `notes/ship.md:286` | 0/0 call; 24/21 отличий — x87 scheduler/`faddp`/`cosAngle` spill |
| SHIP | `0x1000d990` | `SHIP::OnWave` | 31.7938% | нет | `notes/ship.md:287` | ref 7 call vs recomp 11: наши out-of-line `SHIP_MakeRotAxes`/`SHIP_BuildBoundsXZ` (2+2 вызова) заменяют инлайны ref; остальные call targets совпадают; поведение эквивалентно, это shape-остаток |
| SAIL | `0x10003eb0` | `SAIL_MESH_LOD0::Advance` | 99.3862% | нет | `notes/sail.md:261,296-307` | 0/0 call; 12/10 only — hoist `m_render`, `sample0` в edx vs eax, `inc ecx` перед `fild`, общий tail-store `g_noiseIndex`; все ветви/поля/формулы на месте |
| CANNON | `0x10001c90` | `CANNON::Execute` | 96.2457% | нет | `notes/cannon.md:335-360` | 0/0 call; frame `0xf0`; `player` local dead store `[ebp-0x24]` и register tie в `hit`/esi; ветви совпадают |
| CANNON | `0x10003e20` | `CANNON::LoadCannon` | 95.6044% | нет | `notes/cannon.md:394-418` | 0/0 call; frame `0x14` vs `0x18` — один unaccessed dead-local slot; все live инструкции/catch совпадают |
| CANNON | `0x10004080` | `CANNON::isEnemy` | 88.8889% | нет | `notes/cannon.md:276-303` | 0/0 call; frame `0x64` vs `0x68` (unused FE slot), 17/17 operand offsets shifted on 4 bytes; 126 both |
| CANNON | `0x100047b0` | `CANNON::isCanFire` | 78.4394% | нет | `notes/cannon.md:304-334` | 0/0 call; frame `0x8c` vs `0xc4`, 15 unaccessed holes + dead `0.05f` store; ветви/вызовы те же |
| CANNON | `0x10004b40` | `CANNON::CalculateAllSkills` | 91.5825% | нет | `notes/cannon.md:361-393` | 0/0 call; frame `0x24`; только слот-перестановка/extra `coordination` store |
| CANNON | `0x10004d90` | `CANNON::Fire` | 72.8315% | нет | `notes/cannon.md:232-275` | 5 call vs 5 call (те же slot targets); frame `0x344` vs `0x3f8` (32 FE holes), 8 групп register/x87/field-copy отличий; ветви/вызовы/формулы совпадают |

`reports/reccmp/<T>_full.json` содержит те же `type=1` строки плюс vtables; LIBRARY-строки в `--nolib` отсутствуют. Встроенные `source`-сниппеты отчёта сверены с текущими файлами для всех 14 строк ниже 100% — расхождений 0 (отчёт актуален); для exact-строк сниппетов нет, но mtime отчётов новее PDB/DLL и коммитов, `.text` parity подтверждён.

## 2. Находки — подтверждённые

### SHIP

#### SHIP-01 — MAJOR — Пропущены записи об оригинальных багах `SHIP` IDF и `UpdateSails` (handle/free leaks, `CloseHandle(-1)`, отрицательный индекс, cache-hit `m_currentRecord`, отсутствие `Close`)

- **Модуль:** `SHIP`.
- **Файлы/строки:**
  - `sd1_source/SHIP/a_core.cpp:133-169` — `IDF::Open`/`IDF::Close`;
  - `sd1_source/SHIP/a_core.cpp:171-196` — `IDF::LoadIndex`;
  - `sd1_source/SHIP/a_core.cpp:198-244` — `IDF::LoadRecord`;
  - `sd1_source/SHIP/z_vec.cpp:40-53` — `IDF::~IDF`;
  - `sd1_source/SHIP/c_ship.cpp:887-892` — `UpdateSails` открывает `m_idf` и не вызывает `m_idf.Close()`.
- **Суть:** это не reconstruction-ошибки — тела совпадают с `ref` (строки `IDF::Open`/`Close`/`LoadIndex`/`LoadRecord`/dtor в отчёте 100%), но в `docs/original-engine-bugs.md` нет записи по `SHIP` IDF (есть только общий по `CANNON` `#170`, `CORE`, `STATUS`/`ISLAND`, `RANSACK`/`tacticlogic`/`TARGET` и т.п.). Поведение:
  1. `IDF::Open` при отказе `ReadFile`/`LoadIndex` возвращает 0, не закрывая уже открытый `HANDLE` и не освобождая `m_offsets`/`m_keys` (`a_core.cpp:135-146`); `strcpy(m_filename, fileName)` без ограничения (`:147`).
  2. `IDF::Close` и `IDF::~IDF` проверяют `if (m_hFile)` вместо `!= INVALID_HANDLE_VALUE`, поэтому после неуспешного `Open` (`m_hFile = -1`) вызывают `CloseHandle(-1)` (`a_core.cpp:158-159`, `z_vec.cpp:42-43`).
  3. `IDF::LoadIndex` при отказе второго `malloc` возвращает 0, оставляя `m_offsets` выделенным (`a_core.cpp:177-182`).
  4. `IDF::LoadRecord` проверяет только `recordIndex >= m_recordCount`; отрицательный `recordIndex` проходит и читает `m_offsets[recordIndex]` до массива (`a_core.cpp:202-222`). При cache-hit (`:207-219`) функция возвращает 1, не обновляя `m_currentRecord` (в отличие от miss-пути `:231`).
  5. `UpdateSails` вызывает `m_idf.Open("resource\\worlds\\nations.idf")` при каждом вызове, но `m_idf.Close()` в функции отсутствует; повторные вызовы перекрывают `m_hFile`/`m_offsets`/`m_keys` без `CloseHandle/free` (до следующего `LoadDef`/destructor).
- **Доказательство (`ref`):**
  - `ref/rea/ida/SHIP/asm/100030C0.asm` (`Open`): `0x100030db call CreateFileA`; fail `ReadFile` → `0x10003122 pop edi; xor eax,eax; retn 4` без `CloseHandle`; fail `LoadIndex` → `0x10003134..36 retn 4` без `CloseHandle`; `0x1000313e..60` unbounded `rep movs` в `m_filename`.
  - `ref/rea/ida/SHIP/asm/10003190.asm` (`Close`): `0x1000319c cmp eax,edi` (edi=0), затем `0x100031a1 call CloseHandle` — для `-1` ветка `CloseHandle(-1)` достижима.
  - `ref/rea/ida/SHIP/asm/100031F0.asm` (`LoadIndex`): `0x10003225 mov [esi+222B0h],eax; test eax,eax; jnz ...`; второй `malloc` `0x1000323b`; при `test eax,eax` fail `0x1000324d pop esi; retn` без `free` первого массива.
  - `ref/rea/ida/SHIP/asm/100032C0.asm` (`LoadRecord`): `0x100032e2 cmp esi,eax; jl short loc_100032F0` — signed-проверка пропускает отрицательный индекс; cache path `0x10003363..` копирует поля и выходит `retn 4` без записи `m_currentRecord` (`+221A4h` пишется только в miss-пути).
  - `ref/rea/ida/SHIP/asm/1000D7E0.asm` (`UpdateSails`): `0x1000d801 call [eax+4]` (виртуальный `IDF::Open`), и во всех 10 вызовах функции нет вызова `IDF::Close` (`sub_10003190`); `Close` отсутствует и в исходнике.
  - Текущий исходник точно сохраняет это поведение.
- **Эффект:** утечки handle/памяти и `CloseHandle(-1)` при сбоях; OOB-чтение при отрицательном индексе записи; устаревший `m_currentRecord` при cache-hit; утечка IDF-ресурсов на каждом `UpdateSails` до следующего `LoadDef`/destructor. Это класс багов, уже записанных в `docs/original-engine-bugs.md` (`#170` CANNON, `#313` и др.).
- **Рекомендуемое действие:** добавить factual-запись (или расширить семейство `#170`) для `SHIP` IDF (`0x100030c0`/`0x10003190`/`0x100031f0`/`0x100032c0`/`z_vec.cpp:40-53`) и отдельно `UpdateSails` (`0x1000d7e0`) с evidence/эффектом и статусом «preserved»; исходники не менять.

#### SHIP-02 — MAJOR — Пропущен оригинальный баг: `SHIP::Init` вызывает `api->GetLog()` до проверки `api` на NULL

- **Модуль:** `SHIP`.
- **Файл/строка:** `sd1_source/SHIP/c_ship.cpp:24-29` (`VAPI *api = (VAPI *)apiPtr; g_log = (LOG *)api->GetLog(); m_api = api; if (!api) return 0;`).
- **Суть:** при `Init(NULL)` разыменование NULL происходит на строке 26 до проверки в строке 28. Это не reconstruction-ошибка: ref делает тот же вызов до теста.
- **Доказательство (`ref`):** `ref/rea/ida/SHIP/asm/10003BC0.asm` (`SHIP::Init`): `0x10003bd7 mov ecx,edi; 0x10003bd9 mov eax,[edi]; 0x10003bdb call dword ptr [eax+30h]` (`GetLog`) — и только затем `0x10003be5 cmp edi,ebx; mov [esi+26E00h],edi; 0x10003bed jnz ...`, где `ebx=0`; при `edi==0` вызов уже выполнен. В `docs/original-engine-bugs.md` записей `SHIP::Init`/`GetLog` нет (ср. уже записанные аналогичные `STATUS::Init` `GetLog` до null-check).
- **Эффект:** падение при `Init` с нулевым API; также после раннего возврата часть полей (`m_soundHandle`, `m_soundService` и др.) остаётся неинициализированной — destructor `~SHIP` читает `m_soundHandle` (`#45` уже записан отдельно).
- **Рекомендуемое действие:** добавить запись в `docs/original-engine-bugs.md` с адресом `0x10003bc0`, evidence, эффектом и «preserved»; поведение сохранить.

#### SHIP-03 — MINOR — `SHIP::OnWave` использует сырой `unsigned short *` и литеральный stride `3 * triangleIndex` (rule 7/8), хотя аналогичный `HitEffect` уже переведён на pointer-to-array

- **Модуль:** `SHIP`.
- **Файл/строки:** `sd1_source/SHIP/e_giants_nav.cpp:635-639`:
  `unsigned short *indices = (unsigned short *)tris;` и `indices[3 * triangleIndex]`, `indices[3 * triangleIndex + 1]`, `indices[3 * triangleIndex + 2]`.
- **Суть:** правило 7 AGENTS требует typed pointer-to-array/семантические имена вместо ручного stride; правило 8 — не использовать magic number для stride. В `SHIP::HitEffect` (`c_ship.cpp:818,849`) уже сделано `unsigned short (*indices)[3] = reinterpret_cast<unsigned short (*)[3]>(tris); ++indices; (*indices)[k]` (Batch P3/A30), а `OnWave` (строка ниже-100% остатка) осталась на старом виде. Сканер `style_rules_scan` этот случай не отметил (candidate по SHIP = 5 и все 5 документированы §8.12), поэтому он не попал в `docs/style-rules-audit.md`.
- **Доказательство:** исходник `e_giants_nav.cpp:635-639`; сравнение с `c_ship.cpp:818-849` и `notes/ship.md:425-433` (там зафиксирован только `HitEffect`); `style_rules_scan.py --module SHIP --include-exempt` не содержит этой строки.
- **Рекомендуемое действие:** при следующем касании `OnWave` привести к typed pointer-to-array `[3]`/именованному stride (проверить строку/байты отдельной сборкой) либо зарегистрировать осознанное исключение; на поведение не влияет (семантика индексации та же).

#### SHIP-04 — MINOR — Устаревшие/противоречивые числа и folded-имена в `notes/ship.md`, строки в `notes/ship.md`/`docs/original-engine-bugs.md`

- **Модуль:** `SHIP`.
- **Файлы/строки:**
  - `notes/ship.md:16` — `datacmp 13 variables / 0 issues`; фактически `reccmp-datacmp --all --verbose` → **26 variables / 0 issues** (и это же число в `docs/style-rules-audit.md:1349`); в самом `notes/ship.md:126` указано 174, в `:311` 170, в `:488` 26.
  - `notes/ship.md:30` — `13 GLOBAL, 163 STRING`; фактический каталог (`reccmp/annotations/SHIP.cpp`): **59 FUNCTION, 330 LIBRARY, 26 GLOBAL, 172 STRING, 5 VTABLE**. (`notes/ship.md:37` также говорит о 161 converted module strings.)
  - `notes/ship.md:45` — inventory **417 bodies, 58 module, 330 library, 29 unknown**; текущий `ref_inventory.py --target SHIP --check-catalogue` → **416 bodies, 58 module, 330 library, 28 unknown** (нет недостающих module body, но число/список устарели).
  - `notes/ship.md:66-70` — описание folded-имён противоречит текущим аннотациям/PDB: в §6 указано `?Realize@Entity@@UAEJKJ@Z` на `0x10001050`, тогда как маркер каталога на `0x10001050` — `?CreateState@Entity@@UAEKKK@Z`, а в analysis PDB публичные имена: `0x10001050 ?ProcessMessage@Entity@@UAEJKKK@Z`, `0x10001060 ?LoadState@Entity@@UAEKK@Z`, `0x10001070 ?CreateState@Entity@@UAEKKK@Z`, `0x10001080 ?Init@Entity@@UAEHPAX@Z`; сами `SYMBOL`-имена каталога в PDB присутствуют и матчятся в report recomp-адреса (проверено для всех 59 FUNCTION).
  - `notes/ship.md:281-287` строки/проценты в таблице остатков в основном совпадают, но часть старых разделов (`:311` 81.67%, `:379` 94.67%, `:389` 94.85% и др.) оставлена как исторические записи и путает текущее состояние; это не ломает приёмку, но противоречит правилу «current only»/затрудняет чтение.
  - `docs/original-engine-bugs.md` `#45`: ссылки `SHIP/a_core.cpp:565-566` и `ship_entity.h:125` устарели: текущий destructor — `sd1_source/SHIP/a_core.cpp:507-508` (файл 518 строк), `m_soundHandle` — `COMMON_H/ship_entity.h:133`; сам факт бага подтверждён (`SHIP::SHIP` не инициализирует `m_soundHandle`, `~SHIP` проверяет `>=0`).
- **Доказательство:** `reports/reccmp/SHIP.json`, вывод `reccmp-datacmp.exe --target SHIP --all --verbose` (`SHIP.dll - Variables: 26. Issues: 0`), подсчёт маркеров `reccmp/annotations/SHIP.cpp`, `ref_inventory.py --target SHIP --check-catalogue`, дамп `Cvdump(...).publics()` по `sd1_source/BUILD/SHIP/analysis/SHIP.pdb`, `notes/ship.md`, `docs/original-engine-bugs.md:850-856`.
- **Рекомендуемое действие:** обновить текущие блоки notes/каталога (числа, counts, folded names, inventory), починить ссылки `#45`; исторические pass-разделы не использовать как состояние.

#### SHIP-05 — NOTE — Codegen-ориентированные shape-макросы `cvector.h` и out-of-line helper-функции `OnWave`

- **Модуль:** `SHIP`.
- **Файлы/строки:** `sd1_source/SHIP/a_core.cpp:6`, `b_physics.cpp:6-8`, `c_ship.cpp:2,9`, `e_giants.cpp:6`, `z_process.cpp:7` (`CVECTOR_FLOAT_REVERSE`, `CVECTOR_CONST_REF_DOT`, `CVECTOR_UPDATE_NORMALIZE_LOCALS`, `CVECTOR_PAREN_LENGTH`, `CVECTOR_INLINE_CTOR`); `COMMON_H/cvector.h:24-32,123-127,139-148,208-213`; `sd1_source/SHIP/e_giants_nav.cpp:216-280` (`SHIP_MakeRotAxes`, `SHIP_BuildBoundsXZ`) и вызовы `:284,287,318,669`.
- **Суть:** макросы меняют порядок одинаковых stores/scalar constructor/`operator~`/`operator|` (поведение побитово/математически эквивалентно) ради codegen; `CVECTOR_INLINE_CTOR` нигде в `cvector.h` не используется (orphan define). Вынесенные из инлайна `SHIP_MakeRotAxes`/`SHIP_BuildBoundsXZ` дают в `OnWave` 4 дополнительных вызова относительно ref (см. diff-анализ), выбранные ради строки reccmp (`notes/ship.md:232-233`). Всё это документировано/объяснено в notes, но не отражено в `style-rules-audit §8.12` как отдельные исключения; на приёмку и семантику не влияет, но усиливает связанность модуля с codegen-формой.
- **Рекомендуемое действие:** не обязательно исправлять сейчас; при консолидации стиля либо убрать orphan `CVECTOR_INLINE_CTOR`, либо явно зафиксировать эти shape-макросы/helper-ы в notes/style-audit.

### SAIL

#### SAIL-01 — MAJOR — Пропущен оригинальный баг: `SAIL::Realize` разыменовывает `GetCamera(0)` без NULL-проверки

- **Модуль:** `SAIL`.
- **Файл/строка:** `sd1_source/SAIL/a_sail.cpp:633-637`:
  `ENGINE_CAMERA_RECORD *view = (ENGINE_CAMERA_RECORD *)m_api->GetCamera(0); float dz = view->m_vecA.z - ...; float dx = view->m_vecA.x - ...;`
- **Суть:** `GetCamera(0)` может вернуть NULL (нет камеры/слот не инициализирован), но результат сразу разыменовывается (`view->m_vecA.z`, `view->m_vecA.x`, `view->width`, `view->m_tan`) без проверки. В `docs/original-engine-bugs.md` по `SAIL` есть только `#247-#251`; аналогичные баги по `GetCamera()` уже записаны для `FOUNTAIN` `#325`, `l_flare`/`sky` `#327/#328` (и `SAIL::Init` unchecked `GetCoreInterface(-1)` — `#249`).
- **Доказательство (`ref`):** `ref/rea/ida/SAIL/asm/10001AC0.asm` (`SAIL::Realize`): `0x10001ad1 call dword ptr [eax+124h]` (`GetCameraSlotByIndex`), `0x10001b02 test edi,edi; jnz ...` (ветка при `viewportId != 0`), затем `0x10001b23..2d` `mov ecx,[esi+1E8h]; push 0; mov eax,[ecx]; call dword ptr [eax+12Ch]` (`GetCamera`), и сразу `0x10001b33 fld dword ptr [eax+20h]` / `0x10001b3c fld dword ptr [eax+18h]` — никакого `test eax,eax`/`jz` нет. Текущий исходник сохраняет это поведение (`a_sail.cpp:620-637`).
- **Эффект:** access violation/чтение мусора в `Realize` при отсутствии камеры (нулевой viewport); при штатной инициализации камеры маскируется. Дополнительно в том же модуле `SAIL::ProcessMessage` (`a_sail.cpp:405-409`) сразу разыменовывает `pData` без нулевой проверки (`10001510.asm` `0x10001513..20` читает `[edx]` без test) — если считать контракт сообщения допускающим NULL, это тот же класс; основной подтверждённый случай — `GetCamera(0)`.
- **Рекомендуемое действие:** добавить factual-запись в `docs/original-engine-bugs.md` для `SAIL::Realize` (`0x10001ac0`, `a_sail.cpp:633-637`, asm evidence, эффект, preserved); при желании включить туда же `ProcessMessage` NULL `pData`. Исходник не менять (сохранение поведения по умолчанию).

#### SAIL-02 — MINOR — Пять C/C++ файлов модуля имеют LF-окончания строк вместо CRLF (нарушение AGENTS hard rules)

- **Модуль:** `SAIL`.
- **Файлы:** `sd1_source/SAIL/c0_noise.cpp`, `c1_noiseIndex.cpp`, `c2_colorScale.cpp`, `c4_colorScaleLod1.cpp`, `c5_scaleReadyLod1.cpp` — все 5 файлов имеют только `\n` (CRLF отсутствует), в отличие от остальных C/C++ файлов модуля и правила AGENTS «Keep each file's line endings (C/C++ sources use CRLF)».
- **Доказательство:** побайтовая проверка `\r\n`/`\n` (файлы 3-4 строки, ASCII, содержимое — BSS-определения `g_noise`, `g_noiseIndex`, `g_colorScale`/`g_scaleReady`, `g_colorScaleLod1`, `g_scaleReadyLod1`); `docs/style-rules-audit.md:4008-4010` фиксирует, что «pre-existing LF-only C/C++ files were left untouched», но AGENTS не делает для них исключения.
- **Эффект:** только гигиена репозитория/инструментов (diff/formatting), на поведение и приёмку reccmp не влияет; формально violates hard rule о CRLF.
- **Рекомендуемое действие:** перевести 5 файлов на CRLF при следующем касании модуля (пересобрать/проверить `.text` при необходимости, поскольку EOL в C-исходнике на VC6 обычно не влияет на код).

#### SAIL-03 — MINOR — Устаревшие текущие числа/ссылки в `notes/sail.md` и `docs/original-engine-bugs.md`

- **Модуль:** `SAIL`.
- **Файлы/строки:**
  - `notes/sail.md:5,18,25` — `datacmp 34 variables / 0 issues`, каталог `34 GLOBAL`; фактически `reccmp-datacmp --all --verbose` → **14 variables / 0 issues**, текущий каталог: **86 FUNCTION, 258 LIBRARY, 14 GLOBAL, 20 STRING, 9 VTABLE** (это же число 14 в `docs/style-rules-audit.md:1948`, но в notes верхний блок не обновлён; STRING=20 в notes не указан).
  - `notes/sail.md:16,20,27` — `Accuracy/Progress 99.99%`, 85/86 exact, 9 vtables — соответствуют отчёту; `notes/sail.md:261` `0x10003eb0` 99.39% соответствует `matching=0.993862` (99.3862%, округление), но `:3` статус `2026-12-26` и старые фрагменты `:342-351` (99.99→99.75→99.99) оставлены как история.
  - `docs/original-engine-bugs.md` `#247` ссылается на `SAIL.h:73-89` (текущий `SAIL_DESC_VERTEX` — `SAIL.h:84-100`); `#249` — `a_sail.cpp:192-193` (текущее `GetCoreInterface` — `:188-189`); `#250` — `a_sail.cpp:216-232,428-442` (текущее — `:215-227,427-442`); `#251` — `a_sail.cpp:223-271,338,396,428-450,819` (текущие `LoadResource` UV — `:227-266`, `ReleaseCloth` rigDamage — `:334`, `BlockRandom` — `:365,392`, `ProcessMessage` rigDamage — `:435-470`, `Execute` — `:815`; также в записи указано `:338` для `ReleaseCloth`, реально `m_cloth->m_mask` там на `:334`).
- **Доказательство:** `reports/reccmp/SAIL.json` (86/86, 1 ниже 100%), `reccmp-datacmp.exe --target SAIL --all --verbose` (`SAIL.dll - Variables: 14. Issues: 0`), подсчёт маркеров `reccmp/annotations/SAIL.cpp`, `notes/sail.md`, `docs/original-engine-bugs.md:2843-2872`.
- **Рекомендуемое действие:** обновить верхние текущие блоки notes и ссылки в bug-записях; исторические pass-заметки не считать состоянием.

#### SAIL-04 — MINOR — Магическая `6` для `PLAYER_SLOT_CAPACITY` в `PLAYER::GetStat` (rule 8, не покрыто §8.23)

- **Модуль:** `SAIL`.
- **Файл/строка:** `sd1_source/SAIL/a_sail.cpp:27-33`: `int count = 6; do { ... } while (--count);` над `m_slotBlock.m_slots` (емкость `PLAYER_SLOT_CAPACITY` = 6, `COMMON_H/player_types.h:10`).
- **Суть:** цикл обходит 6 слотов, но использует литерал `6` вместо семантической константы; правило 8 AGENTS запрещает magic numbers для capacity/limits; `notes/sail.md` P5/style-audit §8.23 перечисляют исправленные rule-8 кандидаты, но этот случай сканер не поймал и он остался. Аналогично в `SAIL::ReleaseCloth`/`BlockRandom`/`ProcessMessage`/`Execute` есть `int bitCount = 32` для маски (граница 32-bit mask; менее однозначно, но тоже кандидат на именованную константу).
- **Доказательство:** `a_sail.cpp:27`, `player_types.h:10` (`PLAYER_SLOT_CAPACITY 6`), `style_rules_scan --module SAIL --include-exempt` (candidate=4 только `SAIL.h` u/v); `docs/style-rules-audit.md:1894-1952` не упоминает `a_sail.cpp:27`.
- **Рекомендуемое действие:** заменить `6` на `PLAYER_SLOT_CAPACITY` (и при желании `32` на семантическую константу ширины mask, если не ломает строку/кодогенерацию; проверить сборкой). Зарегистрировать в style-audit при сохранении формы.

#### SAIL-05 — NOTE — `SAIL_DESC_VERTEX` содержит пустой пользовательский конструктор ради codegen `new[]`

- **Модуль:** `SAIL`.
- **Файл/строки:** `sd1_source/SAIL/SAIL.h:84-100` (`SAIL_DESC_VERTEX() { }`), `a_sail.cpp:227` (`new SAIL_DESC_VERTEX[secRec.m_vertCount]`).
- **Суть:** пустой конструктор не несёт семантики и добавлен, чтобы VC6 выдал reference-последовательность `test/dec/mov` для `new[]` (`notes/sail.md:156-159`). Это codegen-artifact, а не ошибка; на поведение не влияет (поля всё равно перезаписываются в `LoadResource`, кроме намеренно не записываемого `.v` из `#247`).
- **Рекомендуемое действие:** оставить как есть или зафиксировать в notes/style-audit как допустимый shape-приём; не удалять без сверки строки `LoadResource`.

### CANNON

#### CANNON-01 — MAJOR — Пропущен оригинальный баг: destructor `~CANNON` вызывает `UnloadCannons()` на неинициализированном `m_ship` после неуспешного `Init`

- **Модуль:** `CANNON`.
- **Файлы/строки:**
  - `sd1_source/CANNON/CANNON.h:141-147` — inline `virtual ~CANNON() { UnloadCannons(); }`;
  - `sd1_source/CANNON/CANNON.h:154-164,189-244` — `m_ship`, `m_flagship`, etc. не имеют инициализаторов; пользовательского конструктора `CANNON` нет (неявный ctor вызывает только конструкторы `GAME_ENTITY`, `WORLD_DATA`, `CANNON_LIGHT[4]`);
  - `sd1_source/CANNON/c_cannon.cpp:41-63` — `CANNON::Init` записывает `m_api = (VAPI *)api` и возвращает 0 при `!api`, `!m_soundService`, `!m_renderService`, `!m_dispatch`, `!m_dispatch2` до инициализации `m_ship` (это происходит в `AcceptStateChanges`/`Execute`, не в `Init`);
  - `sd1_source/CANNON/d_actions.cpp:374-431` — `UnloadCannons` (`:378-380`) первым делом читает `if (!m_ship) return;`, затем `CalculateAllSkills()`; `CalculateAllSkills` (`:738-789`) разыменовывает `m_ship->GetSkill(...)`.
- **Суть:** при отказе `Init` движок удаляет сущность (как в уже записанных багах `SPYGLASS`, `RANSACK`, `TARGET`, `coordinator`, см. `docs/original-engine-bugs.md`); destructor вызывает `UnloadCannons`, который читает неинициализированный `m_ship` (мусор из `operator new`). Если мусор ненулевой — вызов `CalculateAllSkills` разыменовывает случайный указатель; если `m_ship` случайно равен 0 — `UnloadCannons` возвращается, но остальные неинициализированные поля всё равно не безопасны. Это оригинальное поведение: ref `CreateEntity` не обнуляет объект, `Init` имеет ранние возвраты, destructor безусловно зовёт `UnloadCannons`.
- **Доказательство (`ref`):**
  - `ref/rea/ida/CANNON/asm/10001150.asm` (`CreateEntity`): только `call ??2` → `sub_10001000` (`GAME_ENTITY` ctor), `sub_10007130` (`WORLD_DATA` ctor), 4× `sub_10006D00` (`CANNON_LIGHT` ctor), затем `mov [edi], offset off_10011514` (vptr); никакой инициализации `m_ship`/`m_flagship`/... до `Init`.
  - `ref/rea/ida/CANNON/asm/100011a0.asm` (`CANNON` scalar deleting destructor): `0x100011ab call sub_10003C30` (`UnloadCannons`), затем destructor-ы `CANNON_LIGHT` и `WORLD_DATA`.
  - `ref/rea/ida/CANNON/asm/10001200.asm` (`CANNON::Init`): `0x10001226 mov [ebx+33A9Ch],ecx` (`m_api`); `cmp ecx,esi; jz loc_1000161A` (ранний возврат 0) до записи полей `m_ship`/других; аналогичные `jz` на `:10001268`, `:10001293`, `:100012b1`, и т.д. (ранние возвраты при отсутствии сервисов/dispatch).
  - Текущий исходник сохраняет это поведение.
- **Эффект:** UB/возможный access violation в destructor при `Init(...) == 0` и последующем `_DeleteEntity`; аналогичные пропуски в других модулях уже заведены как original-engine-bugs (B03/B04/B07), `CANNON` отсутствует.
- **Рекомендуемое действие:** добавить factual-запись в `docs/original-engine-bugs.md` (`CANNON::Init` `0x10001200`, `~CANNON`/scalar deleting destructor `0x100011a0`, `UnloadCannons` `0x10003c30`, source refs, asm evidence, effect, preserved). Исходники не менять.

#### CANNON-02 — MAJOR — Пропущены/неполны записи об оригинальных багах IDF: `LoadIndex` leak, отрицательный индекс `LoadRecord`, cache-hit без `m_currentRecord`, `CloseHandle(-1)` в `Close`

- **Модуль:** `CANNON`.
- **Файлы/строки:**
  - `sd1_source/CANNON/a_idf.cpp:71-84` — `IDF::Close` (`if (m_hFile) CloseHandle(m_hFile);`);
  - `sd1_source/CANNON/a_idf.cpp:86-109` — `IDF::LoadIndex`;
  - `sd1_source/CANNON/a_idf.cpp:111-151` — `IDF::LoadRecord`;
  - `sd1_source/CANNON/a_idf.cpp:46-69` — `IDF::Open` (частично покрыта `#170`).
- **Суть:** запись `#170` описывает только `Open` (не закрывает/не освобождает при ошибке и делает неограниченный `strcpy` в `m_filename`). Тот же класс дефектов в `CANNON` включает:
  1. `LoadIndex` (`a_idf.cpp:92-97`): при отказе второго `malloc` (`m_keys`) возвращает 0, не освобождая уже выделенный `m_offsets`; `Open` при этом не закрывает handle (`#170` упоминает частично, но конкретный второй malloc не назван).
  2. `LoadRecord` (`:115`): проверяет только `recordIndex >= m_recordCount` (signed `jl` в ref), отрицательный индекс проходит и читает `m_offsets[recordIndex]` до массива; cache-hit (`:119-129`) возвращает 1 без записи `m_currentRecord` (`:139` только на miss-пути).
  3. `Close` (`:73-74`): проверяет `if (m_hFile)` вместо `!= INVALID_HANDLE_VALUE`, поэтому после неуспешного `Open` (`m_hFile == -1`) вызывает `CloseHandle(-1)`; `IDF::~IDF` (`:31-34`) делает то же.
- **Доказательство (`ref`):**
  - `ref/rea/ida/CANNON/asm/10006960.asm` (`LoadIndex`): первый `malloc` `0x10006990` → `mov [esi+222B0h],eax; test eax,eax; jnz loc_100069A4`; второй `malloc` `0x100069ab` → `mov [esi+222B4h],eax; test eax,eax; jnz loc_100069BF`; при провале `0x100069bd pop esi; retn` без `free` первого.
  - `ref/rea/ida/CANNON/asm/10006A30.asm` (`LoadRecord`): `0x10006a52 cmp esi,eax; jl short loc_10006A60` (negative passes); cache-hit `0x10006a92 jz short loc_10006AD3`, затем копирование полей и возврат без записи `m_currentRecord` (`+221A4h` пишется только на miss-пути после `0x10006ac9`); `m_offsets[recordIndex]` читается `0x10006a9c`.
  - `ref/rea/ida/CANNON/asm/100067C0.asm` (`IDF::~IDF`) и `10006830.asm` (`Open`): `0x10006851 cmp eax,-1` → ранний возврат; далее `cmp eax,edi`/`test` и `CloseHandle` — при `m_hFile=-1` destructor/Close вызывают `CloseHandle(-1)` (в `100067C0.asm` `0x100067d2 cmp eax,edi; jz` при `edi=0` не пропускает `-1`).
  - Текущий исходник точно сохраняет эти тела (строки `IDF::*` в отчёте 100%).
- **Эффект:** утечка `m_offsets` при OOM; OOB-чтение по отрицательному индексу записи; устаревший `m_currentRecord` после cache-hit; `CloseHandle(-1)` при destroy/close после неудачного open. Уже записано для `CANNON` только `#170` (Open).
- **Рекомендуемое действие:** расширить `#170` (или добавить отдельную factual-запись) на `LoadIndex`/`LoadRecord`/`Close`/`~IDF` с адресами `0x10006960`, `0x10006a30`, `0x100067c0`, `0x10006830`, evidence/effect/preserved.

#### CANNON-03 — MAJOR — Пропущен оригинальный баг: `WORLD_DATA::Load*` в `CANNON` заполняет фиксированные массивы без проверки ёмкости (не включён в `#313`)

- **Модуль:** `CANNON`.
- **Файлы/строки:** `sd1_source/CANNON/b_world.cpp:43-88` (`LoadShips`, `m_ships[m_shipCount]`), `:90-116` (`LoadCannons`, `m_cannons[m_cannonCount]`), `:118-137` (`LoadNations`, `m_nations[m_nationCount]`), `:139-165` (`LoadOfficers`, `m_officers[m_officerCount]`), `:167-193` (`LoadItems`, `m_items[index]`), `:195-219` (`LoadSkills`, `m_skills[index]`), `:221-250` (`LoadIslands`, `m_islands[index]`); ёмкости `COMMON_H/world_data.h:7-13` (`WORLD_SHIP_CAPACITY 64`, `WORLD_CANNON_CAPACITY 32`, `WORLD_NATION_CAPACITY 5`, `WORLD_ISLAND_CAPACITY 48`, `WORLD_OFFICER_CAPACITY 16`, `WORLD_ITEM_CAPACITY 128`, `WORLD_SKILL_CAPACITY 32`).
- **Суть:** циклы `while (1)` в каждом загрузчике берут `m_idf.FindField(index, ...)` (или `FindField(m_shipCount, ...)`) и инкрементируют счётчик/индекс без сравнения с ёмкостью массива; единственное условие остановки — `FindField` вернул NULL (т.е. `index >= m_recordCount` в IDF). Для IDF с числом записей больше ёмкости массива происходит OOB-запись в `m_ships/m_cannons/m_nations/m_officers/m_items/m_skills/m_islands`. Это тот же дефект, что зафиксирован в `docs/original-engine-bugs.md #313` для `TOOLS_SHIPEDITOR`/`TARGET`/`FANTOMS`, но `CANNON` (как и `RANSACK`, отмеченный B07) в `#313` не перечислен. Стоковые IDF-файлы укладываются в ёмкости, поэтому баг латентный.
- **Доказательство:** исходник `b_world.cpp` (все 7 функций отчёта — raw 100%, т.е. совпадают с `ref`); `world_data.h:7-13`; `docs/original-engine-bugs.md:3271-3285` (`#313` перечисляет только `TOOLS_SHIPEDITOR`, `TARGET`, `FANTOMS`, `CANNON` отсутствует); при этом `notes/cannon.md:172-180` описывает семантику загрузчиков и не упоминает отсутствие capacity-проверок.
- **Эффект:** переполнение массивов `WORLD_DATA` при расширенном/изменённом IDF (в т.ч. nations ровно 5/5 в стоке — первая же лишняя запись выходит за массив); preserved в исходнике.
- **Рекомендуемое действие:** расширить `#313` упоминанием `CANNON` (`b_world.cpp:43-250`, `0x10004??` адреса загрузчиков из отчёта) или добавить отдельную запись; поведение сохранить.

#### CANNON-04 — MAJOR — Reconstruction-артефакт: `CANNON_ENTITY` — отдельная частичная view-копия `Entity`/`GAME_ENTITY` с raw-padding и не-каноническими именами полей; `CANNON_TARGET_RECORD` — частичная запись с `pad_008[0x100]`

- **Модуль:** `CANNON`.
- **Файлы/строки:** `sd1_source/CANNON/CANNON.h:60-90` (`class CANNON_ENTITY` — 9 виртуальных слотов, скопированных из `Entity`, поля `m_flags`/`pad_041`/`m_ship`/`pad_054`/`m_axisX/Y/Z`/`pad_110`/`m_maxY`/`pad_124`/`m_posX/Y/Z`/`m_pitch/yaw/roll`), `:92-97` (`struct CANNON_TARGET_RECORD { int id; PLAYER *ship; byte pad_008[0x100]; }`); использование через C-casts в `c_cannon.cpp:351,404,421`, `d_actions.cpp:80,113,307,467,512,698`, `e_fire.cpp:225,232,239,297,327,337,381,427,476`.
- **Суть:** `CANNON` уже наследует канонический `GAME_ENTITY` (`CANNON.h:141`, `COMMON_H/game_entity.h:12-72`), а `CANNON_ENTITY` — независимый view-класс с полным дублированием виртуального контракта `Entity` и байтовыми зазорами. Его поля не совпадают с каноническими именами/типами: `m_axisX/Y/Z` лежат на `+0x104/+0x108/+0x10C` (совпадает с `GAME_ENTITY::m_angles`), `m_pitch/yaw/roll` — на `+0x14C/+0x150/+0x154` (совпадает с `GAME_ENTITY::m_dir`), `m_flags` — байт на `+0x40` (low byte `GAME_ENTITY::m_categoryFlags`), `m_ship` — на `+0x50` (`GAME_ENTITY::m_owner`), `m_posX/Y/Z` — на `+0x140/+0x144/+0x148` (`GAME_ENTITY::m_pos`). Это именно «частичная/view-структура + дублирующее зеркало типов», запрещённые разделом AGENTS «Remove reconstruction artifacts (partial/view structs, union/raw-view aliases, duplicate type mirrors)». `notes/cannon.md` не обосновывает `CANNON_ENTITY` (только `CANNON_OBJECT/interface` layout), `docs/style-rules-audit.md §8.46` упоминает лишь имя виртуального слота `f2` (`CANNON.h:65`), но не весь view-класс. В `SHIP` аналогичные локальные `SHIP_ENTITY`/`SHIP_PLAYER_HOLDER` были удалены и заменены на `GAME_ENTITY` (`notes/ship.md:108-121`), в `SAIL` удалён `SAIL_TARGET` (`notes/sail.md:74-76`).
- **Доказательство:** `CANNON.h:60-97` и `CANNON.h:141` (+ `COMMON_H/game_entity.h:12-72`: `m_owner +0x50`, `m_matrix +0x84`, `m_angles +0x104`, `m_boundsA +0x110`, `m_boundsB +0x11C`, `m_pos +0x140`, `m_dir +0x14C`); сравнение с `notes/ship.md:108-121` и `notes/sail.md:74-76`; grep по использованиям `CANNON_ENTITY` в `sd1_source/CANNON`.
- **Эффект:** формально нарушает требование убрать reconstruction-артефакты и создаёт риск семантического расхождения имён/типов (например, чтение `m_flags & 8` как byte vs `GAME_ENTITY::m_categoryFlags` dword; `m_roll` как `m_dir.z`); поведение при текущих данных совпадает с `ref`, приёмка reccmp не страдает.
- **Рекомендуемое действие:** заменить `CANNON_ENTITY` на канонический `GAME_ENTITY` (или единый документированный shared entity-view в `COMMON_H`, как это сделано для `SHIP`/`SAIL`), использовать `m_owner`, `m_pos`, `m_dir`/`m_angles`, `m_categoryFlags` (с проверкой, что байтовое чтение `+0x40` воспроизводится эквивалентным полем/bitfield); `CANNON_TARGET_RECORD` либо привести к канонической структуре, либо обосновать в style-audit/notes. Менять только после отдельной последовательной сборки/замера.

#### CANNON-05 — MINOR — Устаревшие счётчики/метрики `notes/cannon.md` и неполное описание `blindspots`/`gap-unexplained`

- **Модуль:** `CANNON`.
- **Файлы/строки:** `notes/cannon.md:5,29,31,38`:
  - `datacmp` **213 variables / 0 issues** и каталог **213 GLOBAL** — фактически `reccmp-datacmp --all --verbose` → **`CANNON.dll - Variables: 32. Issues: 0`**; в `reccmp/annotations/CANNON.cpp` — **70 FUNCTION, 145 LIBRARY, 32 GLOBAL, 207 STRING, 5 VTABLE** (213 — устаревшее число GLOBAL до перевода строк в STRING; см. `docs/style-rules-audit.md §9.4`/`refactor` 29.12).
  - `notes/cannon.md:40` перечисляет `blindspots`: `296 reference procedures; 215 annotated at start, 0 interior-only; 0 documented-unannotated; gap-unexplained: 3 (0 with non-padding bytes); 2 outside-IDA starts (0 strong)`. Текущий `blindspots.py --module CANNON` дополнительно даёт **`blind: 81 procedures, 6019 bytes`** (все 81 — в CRT/library-регионе `>= 0x10008910`; в модульном диапазоне `0x10001000..0x10008910` blind=0/strong=0). Эти 81 процедуры не отмечены `LIBRARY`-маркерами и не перечислены как documented-unannotated (в отличие от `SHIP`/`SAIL`, где такие строки перечислены в шапке каталога). Кроме того, формальный критерий ревью §2A «`gap-unexplained: 0`» для CANNON не выполняется буквально (3 gap-строки), хотя все 3 — с 0 non-padding байтами (не game body).
  - `docs/original-engine-bugs.md` `#169` ссылается на `CANNON.h:193` (`m_weaponTypes[32]`), актуальная строка — `CANNON.h:204`; `#164`/`#161`/`#166`/`#167`/`#170` line refs в основном актуальны.
- **Доказательство:** `reports/reccmp/CANNON.json` (70 function rows, 5 vtable rows, 64 exact), `reccmp-datacmp.exe --target CANNON --all --verbose` (`Variables: 32. Issues: 0`), подсчёт маркеров `reccmp/annotations/CANNON.cpp`, `blindspots.py --module CANNON` (296 procedures, 215 annotated, 0 documented-unannotated, 81 blind, gap-unexplained 3), `ref_inventory.py --target CANNON --check-catalogue` (349 bodies, 70 module, 201 library, 78 unknown), `structure_audit.py --module CANNON` (module range clean; 34 spans start `>= 0x10008a1f`; `structure_only_strong []`).
- **Эффект:** документация вводит в заблуждение по числу сравниваемых данных и полноте library-каталога; на `--nolib`-приёмку (70/70, datacmp 32/0) не влияет. `81 blind` — не пропущенные game-функции (все CRT/library, strong=0), но их отсутствие в notes/каталоге — долг полноты маркировки/документации, а не скрытая строка.
- **Рекомендуемое действие:** обновить текущие числа notes (`32 variables`, `70/145/32/207/5`), явно указать 81 blind CRT/library-процедур (или пометить/задокументировать их в шапке каталога, как в SHIP/SAIL) и пояснить 3 gap-строки с 0 non-padding; поправить `CANNON.h:193→204` в `#169`.

#### CANNON-06 — MINOR — Source-shape/семантические мелочи: неиспользуемый `ammoIndex` в `LoadCannon`, перевёрнутые имена параметров `BearingRaw` в `d_actions.cpp`, `#pragma optimize` вне §8

- **Модуль:** `CANNON`.
- **Файлы/строки:**
  - `sd1_source/CANNON/d_actions.cpp:441` — `int ammoIndex = m_ship->FindItemIndex(m_ship->m_ship.m_ammoName);` далее нигде не используется; notes (`notes/cannon.md:394-403`) прямо говорит, что локаль возвращён для сохранения dead-store в кадре `-0x14`; правило 2 AGENTS запрещает неиспользуемые/dummy-локальные ради codegen, а `docs/style-rules-audit.md §8.46` этот случай не регистрирует. (Вызов `FindItemIndex` имеет побочных эффектов? он только ищет по `m_goodsNames`; dead-store — оригинальный ref-паттерн.)
  - `sd1_source/CANNON/d_actions.cpp:60` — `static inline float BearingRaw(float fromX, float fromZ, float toZ, float toX)`; вызовы `d_actions.cpp:704` и др. передают `(targetX, targetZ, shipZ, shipX)` — т.е. формально `toZ`/`toX` являются координатами `from` (источника), а `fromX/fromZ` — координатами цели; в `e_fire.cpp:30` та же функция объявлена как `(toX, toZ, fromX, fromZ)` и вызывается в том же порядке. Имена в `d_actions.cpp` вводят в заблуждение (семантическое правило 6), хотя поведение/код совпадает с ref (строка 100%).
  - `sd1_source/CANNON/c_cannon.cpp:148,263` — `#pragma optimize("p", on)` / `#pragma optimize("", on)` вокруг `ProcessMessage(LPBYTE)`; используется для float-consistency в VC6 (документировано `notes/cannon.md:53-59`), но не зарегистрировано в `docs/style-rules-audit.md §8.46`; это не asm/intrinsic, правило 4 не нарушает.
- **Доказательство:** `d_actions.cpp:60-73,441`, `e_fire.cpp:30-43,252-253`, `notes/cannon.md:53-59,394-403`, `docs/style-rules-audit.md:2840-2873`; `style_rules_scan --module CANNON --include-exempt` candidate=5 (только `CANNON.h:65,173`, `d_actions.cpp:249`), эти пункты сканером не отмечены.
- **Эффект:** только читаемость/чистота стиля; на поведение/приёмку не влияет. `ammoIndex` — сознательный ref-dead-local, `BearingRaw` — только имена параметров; `#pragma optimize` — документированный compiler-shape switch.
- **Рекомендуемое действие:** зарегистрировать эти три shape-формы в `notes/cannon.md`/`style-rules-audit §8.46` (или переименовать параметры `BearingRaw`/добавить `(void)ammoIndex;` только если это не меняет строку; с проверкой сборкой). Не менять поведение.

### Непроверенные подозрения (не включены в подтверждённые находки)

- `SHIP::HitEffect` (`sd1_source/SHIP/c_ship.cpp:784-785,803-862`): `GetEntity(m_modelId)` разыменовывается без NULL-check, а при `bestTri == -1`/`bestGroup == -1` возможна индексация `indices[-1]`/`GetTrack(...,-1)`; в `ref` `1000CB70.asm` соответствие не доведено до полного доказательства (строка 92.41%, diff x87), поэтому оставлено подозрением.
- `SHIP::LoadDef` (`sd1_source/SHIP/c_ship.cpp:976-989`): `records[recordIndex].m_parent` используется как индекс `m_entries[...]` без проверки диапазона/цикла; возможен OOB/бесконечный `while (assignedCount < recordCount)` при повреждённом `.def`; ref-поведение не проверено целиком (93.37%, diff в основном scheduling/spill).
- `CANNON_LIGHT::Launch` (`sd1_source/CANNON/a_idf.cpp:207-225`): `m_node = (RENDER_NODE *)m_service->GetLight(...)` разыменовывается без NULL-check (`m_node->kind = 2`); не проверялось, гарантирует ли `GetLight` не-NULL и есть ли это в ref как отдельный дефект.
- `CANNON::Fire` (`sd1_source/CANNON/e_fire.cpp:445-446`): `sprintf(buffer, "FlagShip_%s", ...)` в `char buffer[256]` без ограничения длины имени нации из IDF; возможное переполнение при длинном `m_name`; не проверялось на stock-данных/ref.
- `SAIL::ProcessMessage` (`sd1_source/SAIL/a_sail.cpp:405-409`) — разыменование `pData` без NULL-check (см. SAIL-01); контракт вызова может исключать NULL, отдельно не классифицировано.

## 3. Проверено и чисто

- **Метрики/отчёты:** `reports/reccmp/{SHIP,SAIL,CANNON}.json` — 59/86/70 function rows, 59/86/70 implemented; все 7/1/6 строк ниже 100% перечислены выше, каждая разобрана в `notes/<T>.md`; raw/effective различие SHIP (`AdvancedExecute` effective) сверено с `project_totals.py` (96.223783% vs raw 96.180324%). `reports/reccmp/<T>_full.json` — только `type=1/5`, LIBRARY-строки отсутствуют в `--nolib`; `source`-сниппеты 14 не-100% строк совпадают с текущими файлами (`0 mismatches`); timestamps отчётов новее PDB/DLL и коммитов исходников.
- **Read-only проверки:**
  - `style_rules_scan.py --module <T> --include-exempt`: SHIP `candidate=5` (`SHIP.h:128-129` `u/v`, `a_base.cpp:69` `f2`, `z_process.cpp:246,465` vector scaling — все 5 = §8.12); SAIL `candidate=4` (`SAIL.h:96-97,155-156` `u/v` = §8.23); CANNON `candidate=5` (`CANNON.h:65` `f2`, `CANNON.h:173`/`d_actions.cpp:249` `AddCannon v1/v2` = §8.46). `approved_exception=0` во всех трёх (asm-исключений нет); остальные находки — `likely_exempt` (goto-cleanup, локальные scratch-массивы, `unk_/pad_`, координатные имена).
  - `blindspots.py --module`: SHIP 396 procedures, 387 annotated, 0 blind, `gap-unexplained: 0 (0 non-padding)`, 0 Ghidra-only; SAIL 351, 342 annotated, 0 blind, gap 0; CANNON 296, 215 annotated, 81 blind (все library/CRT вне модульного диапазона), gap 3 (0 non-padding), 0 strong outside-IDA. У всех `structure_only_strong` пуст.
  - `structure_audit.py --module`: SHIP модульный диапазон `0x10001000..0x10002ce0` — только span `0x10002bd9` 3B padding, `code/unclassified` нет, `structure_only_strong []`, code-span starts только CRT (`0x10013a05+`); SAIL диапазон `0x10001000..0x10007fe0` — только padding `0x10001aa9`/`0x10007ff4`, strong пуст; CANNON диапазон `0x10001000..0x10008910` — ни одного span, все 34 span `>=0x10008a1f` (CRT), strong пуст.
  - `ref_inventory.py --target <T> --check-catalogue reccmp/annotations/<T>.cpp`: SHIP `416 bodies, 58 module, 330 library, 28 unknown`, `module bodies: 58, marked: 389` (нет missing, split `CreateEntity`/`SHIP::SHIP` 0x100038e0/0x10003900 поддержан); SAIL `352 bodies, 84 module, 259 library, 9 unknown`, `module bodies: 84, marked: 344`; CANNON `349 bodies, 70 module, 201 library, 78 unknown`, `module bodies: 70, marked: 215`; все module bodies отмечены.
  - `annotations_lint.py reccmp/annotations/<T>.cpp --strict`: `rc=0` для всех трёх.
  - `reccmp-datacmp --all --verbose`: SHIP **26 variables / 0 issues**, SAIL **14 / 0**, CANNON **32 / 0**; `reccmp-verexp`: пусто (exit 0) для всех; `reccmp-vtable`: SHIP 5/5, SAIL 9/9, CANNON 5/5 — `100% match`.
  - `build_debug_vc6.py --target <T> --skip-build`: `.text 0x1916a`, `0xe5be`, `0xf12a` bytes on both sides.
- **Аннотации/каталог:** все `FUNCTION`-маркеры (59/86/70) имеют `SYMBOL` и совпадают с `recomp`-адресами отчёта (сверено с `Cvdump.publics()` по analysis PDB; 0 отсутствующих/несовпадающих); `VTABLE`-маркеры (5/9/5) совпадают с отчётными именами/адресами; folded/ICF-имена (`?CreateState@Entity`, `?LoadState@Entity`, `?ProcessMessage@Entity`, `??_ESHIP_MID`, `??_ESAIL`, `?f2@Entity`, `??_EGAME_ENTITY`, …) существуют в PDB; `LIBRARY`-маркеры: SHIP 330, SAIL 258, CANNON 145 (у последнего 81 library-процедур без маркеров — см. CANNON-05). Дубликатов адресов маркеров нет.
- **Жёсткие правила:** в `sd1_source/{SHIP,SAIL,CANNON}/` нет комментариев `//`/`/*`, нет `__FILE__`/`__LINE__`, нет `__asm`/intrinsics, нет байтовых патчей; все текстовые файлы ASCII (не-ASCII только игнорируемый `vc60.idb`); все C/C++ — CRLF, кроме пяти SAIL BSS `.cpp` (SAIL-02); `#pragma pack(push,pop)` в `SAIL.h` только выравнивание packed-структур, `#pragma optimize` — только CANNON `c_cannon.cpp:148/263` (CANNON-06); `__declspec(dllexport)` — только на `CreateEntity` (SHIP/SAIL/CANNON), как в остальных модулях.
- **Исключения style-audit §8 (выборочная перепроверка):** `SHIP.h:128-129` и `SAIL.h:96-97,155-156` — реальные texture coordinates в vertex layout; `a_base.cpp:69` `SHIP::f2` и `CANNON.h:65` `CANNON_ENTITY::f2` — виртуальные слоты с PDB/каталожным именем (в PDB символы `?f2@SHIP`, `?f2@Entity` присутствуют); `z_process.cpp:246,465` — действительно `CVECTOR::operator*`/`operator+` (`CVECTOR` поля), не byte stride; `CANNON.h:173`/`d_actions.cpp:249` `v1/v2` — реальные имена из trace-строки `g_traceCannonAddCannon` (`d_actions.cpp:16-17`). Все 5+4+5 кандидатов подтверждены как не-хаки.
- **Сохранение записанных оригинальных багов:** SHIP `#45` (m_soundHandle не инициализируется в `SHIP::SHIP`, `~SHIP` проверяет `>=0`), `#348` (`fireRanges[3]` не инициализируется в `z_process.cpp:51-83`), `#349` (LoadDef leaks/unchecked ReadFile), `#350` (overcopy `byteSize` в `CVECTOR[byteSize/12]`), `#351` (uninit `factor`/`baseDamage` default), `#352` (unchecked GetEntity owner/m_entries[1]), `#353` (UpdateSails null m_owner/sailBase) — текущие исходники сохраняют эти дефекты; SAIL `#247` (six `.u` writes, `.v` не пишется, `a_sail.cpp:261-266`), `#248` (ChangeColors `m_faces32` вместо lower arrays, `b_mesh.cpp:409-417,1017-1025`), `#249` (Init unchecked `GetCoreInterface(-1)`, `a_sail.cpp:188-189`), `#250` (leak sections/cloth), `#251` (unchecked indices/slot, `a_sail.cpp:227-267,334,365,392,435-470,815`) — сохранены; CANNON `#161`–`#170` (AcceptStateChanges null m_ship, ProcessMessage fall-through, Fire null targetShipData/GetEntity, FindField->strtod NULL, GetFirstCannonIdxFromBort -1, CalculateAngle null ship, AddLight best pointer, LoadWeaponTypes trust IDF, IDF Open leaks) — все проверены по коду и сохранены; `#164`/`#162`/`#167`/`#169`/`#170` line refs актуальны (кроме `#169` `CANNON.h:193→204`).
- **Прочитанные исходники/ref:** `SHIP`: полностью `SHIP.h`, `SHIP_data.h`, `0_data.cpp`, `a_core.cpp`, `a_base.cpp`, `z_vec.cpp`, `b_physics.cpp`; почти полностью `c_ship.cpp` (1-330, 730-1305 + спот-строки 331-729 по `grep`/diff), `z_process.cpp` (1-150, 300-765), `e_giants.cpp` (1-260), `e_giants_nav.cpp` (1-360, 560-819); `SAIL`: полностью `SAIL.h`, `0_data.cpp`, `a_sail.cpp`; `b_mesh.cpp` — 1-120, 397-426, 1002-1031, 1208-1387, 1690-1779 + grep по таблицам/Advance; `CANNON`: полностью `CANNON.h`, `0_data? (нет; CANNON_data.h)`, `a_idf.cpp`, `b_world.cpp`, `c_cannon.cpp`, `d_actions.cpp`, `e_fire.cpp`; сверены ref asm: SHIP `100030C0`, `10003190`, `100031F0`, `100032C0`, `10003BC0`, `1000D7E0` (start/calls), diff-окна `10001E60`, `10004810`, `100051A0`, `10009400`, `1000B990`, `1000CB70`, `1000D990`; SAIL `10001510`, `10001AC0`, `10001430`, diff `10003EB0`; CANNON `10001150`, `100011A0`, `10001200`, `100067C0`, `10006960`, `10006A30`, `10006830` (шапка), diff `10001C90`, `10003E20`, `10004080`, `100047B0`, `10004B40`, `10004D90`. `ref/rea/ghidra` не использовался (достаточно IDA asm); PotC 1.03 не использовался. `docs/TOOLS.md` не потребовался.
- **Документы:** `docs/unmarked-debt.md` — «None»; `plan.md`/`docs/INDEX.md`/`docs/decompilation-review.md` не изменялись (только прочитаны); `docs/style-rules-audit.md` прочитаны §§8.12, 8.23, 8.46, §9 и §1/§2 (контекст); `docs/original-engine-bugs.md` записи `#45`, `#161-#170`, `#247-#251`, `#313`, `#348-#353` прочитаны.

## 4. Покрытие и ограничения

- **Покрыто:** все 3 модуля пачки, все 215 строк отчётов (59 + 86 + 70) и 14 строк ниже 100% (7 + 1 + 6); все записи notes по своим модулям; все задокументированные исключения `style-rules-audit §8` по своим модулям; все `docs/original-engine-bugs.md` записи по SHIP/SAIL/CANNON; жёсткие правила (комментарии, `__FILE__`/`__LINE__`, asm/intrinsics, ASCII/CRLF, pragma, byte patches); аннотации/каталог/vtables/folded names/PDB-сверка; read-only `style_rules_scan`/`blindspots`/`structure_audit`/`ref_inventory --check-catalogue`/`annotations_lint --strict`/`datacmp`/`verexp`/`vtable`/`build_debug_vc6 --skip-build`; source-сниппеты отчётов; часть ref asm.
- **Не проверялось (честно):** модули не пересобирались (ограничение ревью, VC6 сборки сериализованы/запрещены); toolchain fingerprint/Rich-header/размеры секций не перепроверялись; не проводилась построчная ревизия всех тел SHIP `c_ship.cpp:331-729`, `e_giants.cpp:261-660`, `e_giants_nav.cpp:361-559,820-843`, `SAIL/b_mesh.cpp` (вне перечисленных фрагментов, включая `SAIL_MESH_LOD1_LOW::Advance` 1756+ и большую часть `SAIL_MESH_LOD0::Advance` 1388-1689) и не сверялся каждый из 215 ассемблерных файлов; CRT/LIBRARY-тела не аудировались; поиск оригинальных багов эвристический (найдены и подтверждены SHIP-01/02, SAIL-01, CANNON-01/02/03; возможны дополнительные вне охвата); `ref/rea/ghidra`, PotC 1.03, `docs/TOOLS.md` не использовались; не проверялись `reports/reccmp/index.html`/`_full` все LIBRARY-строки, кроме сверки `type=1`/`type=5` и счётчиков.
- **Побочные эффекты read-only команд:** `ref_inventory.py --check-catalogue` перезаписал git-игнорируемые `reports/inventory/SHIP.json`, `SAIL.json`, `CANNON.json` (только эти, как и в других пачках); канонические `reports/reccmp/*.json|html` и git-индекс не изменялись. `reccmp-datacmp`/`verexp`/`vtable`/`build_debug_vc6 --skip-build` выполнялись без записи в отчёты. Создан только `reviews/B11-SHIP.md`.

## 5. Открытые вопросы

1. **Оформление оригинальных багов:** расширять существующие `#170` (CANNON IDF) и `#313` (WORLD_DATA loaders) на SHIP/CANNON или заводить отдельные записи для `SHIP` IDF/UpdateSails (`0x100030c0/0x10003190/0x100031f0/0x100032c0/0x1000d7e0`), `SHIP::Init` GetLog (`0x10003bc0`), `SAIL::Realize` GetCamera (`0x10001ac0`), `CANNON::~CANNON`/`Init` (`0x100011a0/0x10001200`)? Решение за владельцем/координатором; исходники по умолчанию сохраняют поведение ref.
2. **CANNON `CANNON_ENTITY`/`CANNON_TARGET_RECORD`:** рефакторить на канонический `GAME_ENTITY`/общую view-структуру (с отдельной последовательной сборкой и замером строк) или оформить явное освобождение/исключение в `notes/cannon.md`/`style-rules-audit §8.46`?
3. **Style/hygiene:** переводить ли 5 SAIL BSS `.cpp` на CRLF (SAIL-02), исправлять ли `OnWave` stride (SHIP-03)/`a_sail.cpp:27` `6` (SAIL-04)/`ammoIndex`/`BearingRaw` имена (CANNON-06) и обновлять ли устаревшие notes/ссылки (SHIP-04, SAIL-03, CANNON-05); все эти пункты не влияют на текущую reccmp-приёмку, но нужны для соответствия AGENTS/документации.
4. **CANNON blind 81:** считать ли отсутствие 81 `LIBRARY`-маркера/документации в CANNON допустимым (CRT-only, `--nolib` не затронут) или привести к конвенции SHIP/SAIL (перечислить documented-unannotated в шапке каталога/добавить `LIBRARY`-маркеры); формальный `gap-unexplained: 0` в §2A при этом тоже стоит уточнить для строк с 0 non-padding байтами.
