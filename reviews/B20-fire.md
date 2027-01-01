# B20 — огневые эффекты (`FIRE`, `FIRE1`, `Fire2`, `Fire_Candle2`, `FirePlace2`, `FOUNTAIN`)

- **Дата:** 2027-01-01
- **HEAD:** `901cec5fb5e5c0b6683d63331b333452833a8763`
- **Состав пачки:** `FIRE`, `FIRE1`, `Fire2` (каталог `FIRE2`), `Fire_Candle2`, `FirePlace2`, `FOUNTAIN` — 6 целей, 108 модульных функций, 17 vtable-строк.
- **Состояние дерева до ревью:** отслеживаемые файлы и git-индекс не изменены; в `git status --porcelain` были только untracked `docs/decompilation-review.md` и каталог `reviews/`.
- **Режим:** read-only ревью; единственный созданный файл — `reviews/B20-fire.md`. `ref_inventory.py --check-catalogue` переписал только git-ignored `reports/inventory/<T>.json`.

## Таблица по модулям

| Модуль | Accuracy / Progress | Implemented / function_count | Вердикт | Находки (B/M/m/N) | Кратко |
|---|---|---|---|---|---|
| `FIRE` | 100.000000% / 100.000000% (все 16 строк raw 1.0) | 16 / 16 | **CLOSED** | 0 / 0 / 1 / 1 | Приёмка и метрики чистые; только устаревшие folded/base-имена в `notes/fire.md` (B20-m01) и отсутствие style-audit секции в notes (B20-N01). |
| `FIRE1` | 100.000000% / 100.000000% effective; raw 99.935002% (1 строка: `FIRE1::ProcessMessage` 0.988950, `effective=true`) | 17 / 17 | **FINDINGS** | 0 / 1 / 1 / 0 | Строка ниже 100% — только перестановка двух spill-инструкций (compiler tie-break), но `notes/fire1.md` противоречит отчёту и не объясняет актуальный остаток (B20-M02); устаревшие folded-имена и неполная ссылка на bug #114 (B20-m02). |
| `Fire2` | 100.000000% / 100.000000% (все 16 строк raw 1.0) | 16 / 16 | **FINDINGS** | 0 / 1 / 1 / 1 | Нет ни одной записи в `docs/original-engine-bugs.md` для подтверждённых дефектов `Init`/`ProcessMessage` (B20-M01); устаревшие/противоречивые имена и неверные bounds-имена в `notes/fire2.md` (B20-m03); непроверенное влияние отказа загрузки geometry (B20-N04). |
| `Fire_Candle2` | 100.000000% / 100.000000% (все 18 строк raw 1.0) | 18 / 18 | **CLOSED** | 0 / 0 / 1 / 2 | Поведение и приёмка чистые; `notes/fire_candle2.md` перепутывает `Execute`/`Realize`/`f4` и старые base-имена (B20-m04); dead-проверка `m_points`, `m_value[]` и отсутствие style-audit секции — NOTE (B20-N01, B20-N03). |
| `FirePlace2` | 100.000000% / 100.000000% (все 18 строк raw 1.0) | 18 / 18 | **FINDINGS** | 0 / 1 / 1 / 1 | Подтверждённый пропуск в bug-log: unchecked `GetLight` в `ProcessMessage` (B20-M03); устаревшие base/folded-имена в `notes/fireplace2.md` (B20-m05); style-audit секция не записана (B20-N01). |
| `FOUNTAIN` | 100.000000% / 100.000000% (все 23 строки raw 1.0) | 23 / 23 | **CLOSED** | 0 / 0 / 2 / 2 | `docs/fountain-alpha-state-bug.md` проверен: исходники сохраняют исходное поведение без фикса (bug #1), приёмка чистая; `notes/fountain.md` содержит устаревшие имена/vtable-порядок (B20-m06); rule-8 magic numbers и `m_matrix[16]` без исключения в §8.56 (B20-m07); NOTE по type-pun и непроверенным подозрениям (B20-N02, B20-N04). |

Итого по пачке: **0 BLOCKER / 3 MAJOR / 7 MINOR / 4 NOTE** (уникальные находки; NOTE B20-N01 и часть B20-N04 относятся к нескольким модулям).

## Находки

### Подтверждённые

#### B20-M01 — MAJOR — `Fire2`: подтверждённые дефекты не внесены в `docs/original-engine-bugs.md`

- **Модуль:** `Fire2` (`sd1_source/Fire2/FIRE2.cpp`).
- **Файл/строки:** `sd1_source/Fire2/FIRE2.cpp:81-86` (`Init`), `:154-165` (`ProcessMessage`).
- **Суть:** в bug-log нет ни одной записи для `Fire2`, хотя есть два подтверждённых `ref/` дефекта:
  1. `FIRE2::ProcessMessage` (0x10001410) не проверяет результат `m_service->GetTrack(...)` перед `strcmp(group->m_name, "up")` (`FIRE2.cpp:156-165`).
  2. `FIRE2::Init` (0x10001180) игнорирует неуспешную загрузку geometry `svecha%d.cff` через `LoadResourceByName`: при `m_handle < 0` пропускает `GetBounds`/обнуление `unk_128`, но продолжает загрузку текстур и возвращает `1` (`FIRE2.cpp:81-86`).
- **Доказательство:**
  - `ref/rea/ida/Fire2/asm/10001410.asm`: `0x100014b4 call dword ptr [edx+54h]` (`GetTrack`), `0x100014b7 mov edi, offset aUp`, `0x100014bc lea esi, [eax+24h]`, `0x100014c6 repe cmpsb` — `test eax,eax` отсутствует; `GetTrack` возвращает 0 при `index<0`, `index>=m_cacheLimit` или `subIndex` вне LOD (`sd1_source/ENGINE/g04_cache.cpp:31-43`).
  - `ref/rea/ida/Fire2/asm/10001180.asm`: `0x10001234 call dword ptr [edx+18h]` (`LoadResourceByName`), `0x1000123a cmp eax, ebx`, `0x1000123c mov [esi+10h], eax`, `0x1000123f jl short loc_10001271` (пропуск bounds), затем безусловная загрузка `fire3.tf`/`fire4.tf` и `mov eax, 1` на `0x100012ed..0x100012f9`. `GEOMETRY::GetFrameCount(-1)` возвращает `-1` (`g04_cache.cpp:24-27`), поэтому `ProcessMessage` не обновит `m_height`.
  - В `docs/original-engine-bugs.md` записей `Fire2`/`FIRE2` нет (проверено поиском по файлу); аналогичные unchecked `GetTrack`/`GetLight` записаны для `Fire_Candle2` (#116), `Make_Light` (#332/#333), `Fakel2` (#117/#118).
- **Рекомендуемое действие:** добавить записи в `docs/original-engine-bugs.md` (модуль, адрес, путь/строки, asm-доказательство, эффект, «preserved to match ref/»). Поведение исходников сохранять.

#### B20-M02 — MAJOR — `FIRE1`: противоречивое/устаревшее объяснение остатка `ProcessMessage`

- **Модуль:** `FIRE1` (`sd1_source/FIRE1/FIRE1.cpp`).
- **Файл/строки:** `reports/reccmp/FIRE1.json` (строка `0x100015f0`), `notes/fire1.md:5-7,154-159,197`, `sd1_source/FIRE1/FIRE1.cpp:234`, `docs/style-rules-audit.md:3802-3803`.
- **Суть:** единственная строка ниже raw 100% — `FIRE1::ProcessMessage` (`matching=0.988950276243094`, `effective=true`, единственный diff-hunk `@@ -0x1000171b,23 +0x1000171b,23 @@`: две инструкции `mov dword ptr [esp+0x18/0x1c], edi` идут в обратном порядке; `both=21`, `orig-only=2`, `recomp-only=2`, мнемоника/операнды совпадают — compiler tie-break). При этом:
  - `notes/fire1.md:5-7` заявляет «All 17 rows, including `ProcessMessage`, match at raw similarity 100.00% as well» и `Residues: None` (`:152-153`);
  - `notes/fire1.md:154-159` объясняет `/Ow` и «`state->m_colour` is filled with z/y/x field order so its three stack temp stores match the reference order», но поля `m_colour` в текущем исходнике нет; в `FIRE1.cpp:234` используется `state->m_lightColor = CVECTOR(1.0f, 1.0f, 1.0f)`, и актуальный diff — порядок spill-сохранений именно этого `CVECTOR(1,1,1)` на стек;
  - `notes/fire1.md:197` и `style-rules-audit.md:3802-3803` лишь упоминают «raw 98.90 baseline residue unchanged» без разбора, какой именно остаток и почему он tie-break.
- **Рекомендуемое действие:** привести `notes/fire1.md` в соответствие отчёту: исправить заявление о raw 100%, описать актуальный двух-инструкционный spill-порядок (`[esp+0x18]`/`[esp+0x1c]`, `edi=0`) для `m_lightColor`/`CVECTOR(1,1,1)`, убрать несуществующий `m_colour`/z-y-x; в §8.76 дать ссылку на точное объяснение остатка. Поведение не меняется.

#### B20-M03 — MAJOR — `FirePlace2`: пропущенный bug-log для unchecked `GetLight` в `ProcessMessage`

- **Модуль:** `FirePlace2` (`sd1_source/FirePlace2/FIREPLACE2.cpp`).
- **Файл/строки:** `sd1_source/FirePlace2/FIREPLACE2.cpp:275-285` (обращение к `m_node` — строка 280), `docs/original-engine-bugs.md` запись #238.
- **Суть:** в ветке `MSG_ENGINE_SET_DATA (0x0E)` после успешного `AddLight()` результат `GetLight()` разыменовывается без проверки (`m_node = ...; m_node->kind = 2; ...`). Запись #238 описывает только неинициализированный `m_node` и его разыменование в `Execute` (`0x10001880`), но не unchecked `GetLight` в `ProcessMessage`; отдельной записи для `FirePlace2::GetLight` нет.
- **Доказательство:** `ref/rea/ida/FirePlace2/asm/10001610.asm`: `0x100017a9 call dword ptr [edx+0A0h]` (`GetLight`), `0x100017af mov edx, [esp+34h+var_8]`, `0x100017b3 lea ecx, [eax+0Ch]`, `0x100017b6 mov dword ptr [eax+8], 2` — `test eax,eax` отсутствует. Тот же класс записан в #116 (`Fire_Candle2`), #208 (`Lightning`), #333 (`Make_Light`).
- **Рекомендуемое действие:** расширить #238 или добавить отдельную запись в `docs/original-engine-bugs.md` с `FIREPLACE2.cpp:275-285`, asm 10001610 и эффектом «null dereference при неудачном `GetLight` после успешного `AddLight`; preserved to match `ref/`».

#### B20-m01 — MINOR — `FIRE`: устаревшие base/folded-имена в `notes/fire.md`

- **Модуль:** `FIRE`; `notes/fire.md:37-47,54,58,63`.
- **Суть:** таблица инвентаря и vtable описывают классы/символы как `FIRE_BASE` (`??0FIRE_BASE`, `??_EFIRE_BASE`, `SetAllValues@FIRE_BASE`, `Execute@FIRE_BASE`, `Realize@FIRE_BASE`), тогда как текущие `reccmp/annotations/FIRE.cpp:9-40` и `reports/reccmp/FIRE.json` используют `GAME_ENTITY`/`FIRE` (`GAME_ENTITY::GAME_ENTITY`, `??_EGAME_ENTITY`, `GAME_ENTITY::SetAllValues`, `GAME_ENTITY::SetValue`, `GAME_ENTITY::ProcessMessage`/`Realize`, vtable `GAME_ENTITY`). Строка 58 ссылается на `??_EFIRE_BASE` как «fresh PDB name», что не соответствует аннотации/отчёту.
- **Рекомендуемое действие:** обновить таблицу и vtable-имена в `notes/fire.md` до текущих PDB/каталожных имён.

#### B20-m02 — MINOR — `FIRE1`: устаревшие base/folded-имена и неполные ссылки на bug-log

- **Модуль:** `FIRE1`; `notes/fire1.md:32-42,63,193`.
- **Суть:** заметки используют `FIRE1_BASE`, `??_GFIRE1_BASE`, `Set6`, `f4`, `?Execute@FIRE1_BASE`, `?Realize@FIRE1_BASE`; текущие аннотации/отчёт (`reccmp/annotations/FIRE1.cpp:8-41`, `reports/reccmp/FIRE1.json`) — `GAME_ENTITY`, `SetAllValues`, `Execute`, `Realize`, `Entity::scalar deleting destructor`. Строка 193 перечисляет только #112/#113, хотя релевантная запись #114 (`FIRE1::Execute`/`m_secondNode`) также существует. Локальный `float *heightPtr = &m_height; *heightPtr = ...` (`FIRE1.cpp:217-218`) в notes как shaping-приём не отмечен.
- **Рекомендуемое действие:** синхронизировать notes с аннотациями/отчётом; дополнить ссылки `#112/#113/#114` и, при желании, отметить `heightPtr`.

#### B20-m03 — MINOR — `Fire2`: устаревшие/противоречивые имена и неверные bounds-имена в `notes/fire2.md`

- **Модуль:** `Fire2`; `notes/fire2.md:39-54,81-84`.
- **Суть:**
  - таблица инвентаря использует `FIRE2_BASE`, `Set6`, `f4` и меняет местами имена derived-методов (`0x10001300` назван `f4`, `0x10001500` — `Realize`), тогда как отчёт/аннотации и контрактный текст ниже (`notes/fire2.md:89,107`) дают `FIRE2::Realize` (0x10001300) и `FIRE2::Execute` (0x10001500); `reports/reccmp/Fire2.json` и `reccmp/annotations/FIRE2.cpp:8-40` используют `GAME_ENTITY`/`SetAllValues`/`Realize`/`Execute`;
  - строки 81-84 утверждают `GetBounds(m_handle, m_boundsA, m_boundsB)` и «`m_boundsB` is +0x110 (`outB`) and `m_boundsA` is +0x11C (`outA`)», но `sd1_source/COMMON_H/game_entity.h:48-49` объявляет `m_boundsA` по +0x110 и `m_boundsB` по +0x11C, а `FIRE2.cpp:84` вызывает `GetBounds(m_handle, m_boundsB.v, m_boundsA.v)` (asm 10001180 `0x10001247 lea edi,[esi+110h]` / `0x1000124e lea edi,[esi+11Ch]` соответствует этому вызову).
- **Рекомендуемое действие:** исправить таблицу/имена и описание bounds в `notes/fire2.md`, указав реальные имена полей `GAME_ENTITY`.

#### B20-m04 — MINOR — `Fire_Candle2`: перепутанные `Execute`/`Realize`/`f4` и устаревшая строка bug #115

- **Модуль:** `Fire_Candle2`; `notes/fire_candle2.md:36-53,108-121`; `docs/original-engine-bugs.md` запись #115.
- **Суть:** таблица notes называет `0x100014f0` `Realize` (113 B), а `0x10001570` — `f4` (250 B); текущие `reports/reccmp/Fire_Candle2.json` и `reccmp/annotations/Fire_Candle2.cpp:40-43` — `0x100014f0 FIRE_CANDLE2::Execute`, `0x10001570 FIRE_CANDLE2::Realize`. Контрактные факты `notes/fire_candle2.md:108-121` описывают тело `Execute` под именем `Realize`, а тело `Realize` — под именем `f4`; базовые имена `FIRE_CANDLE2_BASE`/`??_GFIRE_CANDLE2_BASE` также устарели относительно `GAME_ENTITY`/`??_EGAME_ENTITY`. В bug #115 поле `m_nodeHandles` указано как `Fire_Candle2.h:43`, фактически оно на `sd1_source/Fire_Candle2/Fire_Candle2.h:48` (строка 43 — объявление `ProcessMessage`).
- **Рекомендуемое действие:** исправить имена/строки в notes и ссылку `Fire_Candle2.h:48` в bug-log.

#### B20-m05 — MINOR — `FirePlace2`: устаревшие base/folded-имена в `notes/fireplace2.md`

- **Модуль:** `FirePlace2`; `notes/fireplace2.md:32-42`.
- **Суть:** таблица использует `FIREPLACE2_BASE`, `??_GFIREPLACE2_BASE`, `?Realize@FIREPLACE2_BASE`, `?Execute@FIREPLACE2_BASE`, `?ProcessMessage@FIREPLACE2_BASE`, `?SetAllValues@FIREPLACE2_BASE`, `?Init@FIREPLACE2_BASE`; текущие `reccmp/annotations/FirePlace2.cpp:8-43` и `reports/reccmp/FirePlace2.json` — `GAME_ENTITY`, `??_EGAME_ENTITY`, `GAME_ENTITY::ProcessMessage`, `GAME_ENTITY::SetAllValues`, `GAME_ENTITY::Realize`, `Entity::scalar deleting destructor`. Для `0x10001060/0x10001070/0x10001080` таблица notes не совпадает с текущими ICF-именами отчёта.
- **Рекомендуемое действие:** привести таблицу и vtable-имена notes к текущим аннотациям/отчёту.

#### B20-m06 — MINOR — `FOUNTAIN`: устаревшие имена методов/vtable в `notes/fountain.md` и комментарии каталога

- **Модуль:** `FOUNTAIN`; `notes/fountain.md:48-50,57-62,68-72,187`; `reccmp/annotations/FOUNTAIN.cpp:6-7,33-54`.
- **Суть:** notes называют `0x10001740` `?f5@Entity`, `0x10001750` `?LoadState@Entity` (ICF survivor), `0x10001760` `?CreateState@Entity`, `0x10001a20` `FOUNTAIN::Realize` (5 B), `0x10001a30` `FOUNTAIN::f4` (387 B), а порядок vtable FOUNTAIN — «destructor, Init, Entity::ProcessMessage stub, FOUNTAIN::Realize, FOUNTAIN::f4, Entity::f5, FOUNTAIN::ProcessMessage, ...». Текущие `reports/reccmp/FOUNTAIN.json` и `reccmp/annotations/FOUNTAIN.cpp:33-54` дают `0x10001740 Entity::ProcessMessage(3 args)`, `0x10001750 Entity::ProcessMessage(unsigned long)` (`?f2@Entity`), `0x10001760 Entity::Realize` (аннотация `?CreateState@Entity`), `0x10001a20 FOUNTAIN::Execute`, `0x10001a30 FOUNTAIN::Realize`; vtable соответствует 9-слотовому `Entity` (`f2`, `Execute`, `Realize`, `ProcessMessage`, ...). Комментарий `reccmp/annotations/FOUNTAIN.cpp:6-7` также упоминает `Realize, f4`, хотя маркеры ниже используют `Execute`/`Realize`.
- **Рекомендуемое действие:** обновить имена/порядок в notes и комментарии каталога (комментарии каталога не являются маркерами и на матчинг не влияют).

#### B20-m07 — MINOR — `FOUNTAIN`: rule-8 magic numbers и литеральный `m_matrix[16]` без исключения в §8.56

- **Модуль:** `FOUNTAIN`; `sd1_source/FOUNTAIN/FOUNTAIN.h:135`; `sd1_source/FOUNTAIN/b_mesh.cpp:79,86-90,142,152,154,162-168`.
- **Суть:** `FOUNTAIN::m_matrix[16]` объявлен литеральной размерностью; scanner классифицирует его как `likely_exempt geometry_format_api_array`, но §8.56 (`docs/style-rules-audit.md:3166-3198`) документирует только `FOUNTAIN_VERTEX::u/v`, а в других заголовках матрицы используют именованные capacity-константы (`SEA_MATRIX_ELEMENT_COUNT`, `TARGET_MATRIX_ELEMENT_COUNT`). В `b_mesh.cpp` жёстко зашиты размеры/индексы разметки вершин: `16` вершин splash (`:142`), `9` вершин fan (`:152,155`), центр `m_template[24]` (`:79,90`), `tri[8 + ...]` (`:88`), `16 + fanVertexIndex`/`20 + fanVertexIndex` (`:54,60`), `16` в формуле sheet/frame (`:132-133`), а также `8` в циклах (`:86,163,167`), хотя `FOUNTAIN_SPLASH_TRIANGLE_COUNT 8` уже введена. P5-запись `notes/fountain.md:257-260` и §8.56 описывают только замену шага `vertexCursor`; остальные размеры/индексы не названы и не задокументированы как исключение (напр., в §8.56 их нет).
- **Доказательство:** вывод `style_rules_scan.py --module FOUNTAIN --include-exempt`: candidate только `u/v`, `m_matrix[16]` — `likely_exempt geometry_format_api_array`; `notes/fountain.md:257-260` и `docs/style-rules-audit.md:3166-3198` не содержат этих имён/исключений; ref `ref/rea/ida/FOUNTAIN/asm/100014E0.asm` подтверждает те же константы раскладки (16/9/4x4 atlas).
- **Рекомендуемое действие:** ввести десятичные UPPER_SNAKE константы для вершин/индексов/матрицы (например `FOUNTAIN_MATRIX_ELEMENT_COUNT 16`, `FOUNTAIN_SPLASH_VERTEX_COUNT 16`, `FOUNTAIN_FAN_VERTEX_COUNT 8`, `FOUNTAIN_FAN_VERTEX_WITH_CENTER_COUNT 9`, `FOUNTAIN_CENTER_VERTEX_INDEX 24`) и использовать их в циклах/индексах, либо явно задокументировать layout-исключение в §8.56 и notes; после правки проверить сохранение 23/23 и 100% (изменение только литералов на константы не должно менять код).

#### B20-N01 — NOTE — `FIRE`/`Fire_Candle2`/`FirePlace2`: отсутствие style-audit секций в notes и §8

- **Модули:** `FIRE`, `Fire_Candle2`, `FirePlace2`; `notes/fire.md`, `notes/fire_candle2.md`, `notes/fireplace2.md`; `docs/style-rules-audit.md:3953-3957`.
- **Суть:** у этих трёх модулей сканер даёт `candidate=0` (только `likely_exempt`: координаты `x/y/z`, счётчики `i`, локальные массивы `face[3]`/`transformOut[3]`, `pad_*`, `rand()-0x3FFF`, `m_matrix[16]`), и в §8 нет их отдельных секций; в отличие от `FIRE1`/`FIRE2`/`FOUNTAIN`, в notes этих трёх модулей нет раздела «Style-rule audit» с фиксацией triage `likely_exempt`. Это не нарушает приёмку (кандидатов нет), но §9 декларирует per-module evidence в notes/§8.
- **Рекомендуемое действие:** при желании добавить краткий style-audit раздел с перечнем `likely_exempt`/исключений (или ссылку на §8); на поведение и метрики не влияет.

#### B20-N02 — NOTE — `FOUNTAIN`: прямой C-cast type-pun в `ProcessMessage`

- **Модуль:** `FOUNTAIN`; `sd1_source/FOUNTAIN/c_fountain.cpp:56,58`; `notes/fountain.md:227-232`.
- **Суть:** `position.x = *(float *)&((MESSAGE_PAYLOAD_WORD *)pData)->firstWord;` и аналогично `secondWord` — прямой type-pun через C-cast; в проекте есть типизированный `MESSAGE_PAYLOAD_CURSOR::PeekFloat` (`COMMON_H/message_cursor.h:45-48`) и `MessagePayloadView`. Формально это не raw pointer arithmetic и scanner её не помечает; notes объясняют, что `pData = (LPBYTE)&message->payload` до проверки типа нужен для точного пролога/чтения `[eax]`/`[eax+4]`, и код даёт 100%.
- **Рекомендуемое действие:** необязательно; при следующей правке можно заменить на типизированное чтение payload через `MESSAGE_PAYLOAD_CURSOR`/`reinterpret_cast<const float &>` при сохранении 100% строки.

#### B20-N03 — NOTE — `Fire_Candle2`: мёртвая проверка `m_points` и `m_value[]`; shaping-указатели `FIRE1`/`FirePlace2`

- **Модули:** `Fire_Candle2`, `FIRE1`, `FirePlace2`.
- **Суть:** `Fire_Candle2.cpp:221` `if (!m_points) return 0;` — проверка адреса встроенного массива, всегда ложна (ref `10001570.asm` `0x10001583 lea eax,[esi+160h]; test eax,eax; jnz` сохраняет эту мёртвую проверку; эффекта нет). `Fire_Candle2.cpp:43-54` использует `m_value[0..5]` (union-алиас `m_pos`/`m_dir`) вместо `m_pos`/`m_dir`/`m_pos.v`, как в соседних модулях; семантически эквивалентно, ref-код совпадает. В `FIRE1.cpp:217-218` (`heightPtr`) и `FIREPLACE2.cpp:239-241,256-260` (`remainingX/Z`, `radiusPtr`, `heightPtr`) используются указатели на поля для порядка store/reload; для `FirePlace2` это описано в `notes/fireplace2.md:181-187`, для `FIRE1` — нет.
- **Рекомендуемое действие:** замечание/наблюдение; при обновлении notes можно упомянуть `heightPtr` и мёртвую проверку; поведение сохранять.

#### B20-N04 — NOTE — непроверенные подозрения (не подтверждены рантайм-тестом)

- **`FOUNTAIN`:** `FOUNTAIN_MESH::LoadTextures` (`sd1_source/FOUNTAIN/b_mesh.cpp:110-122`) не проверяет результаты `LoadTextureResource`; при отсутствии `.tf` в `handles` останется `INVALID_TEXTURE` (`-1`), который `Render` (`b_mesh.cpp:162-168`) записывает в треугольники и передаёт `DrawMesh`. Эффект зависит от обработки невалидной текстуры в рендерере; отдельной записи bug-log нет.
- **`FOUNTAIN_MESH::Render`:** `sheetIndex = (int)(scaledAge * 0.0625f)` при `AgeClamped() <= 0.999f` и `frames = 16` всегда равен 0 (`b_mesh.cpp:131-136`, ref `100014E0.asm` `fimul`, `fmul 0.0625`, `__ftol`), т.е. `handles[1..3]`/лишние варианты `g_tex` не используются; выглядит как оставшаяся обобщённая логика/не баг, так как атлас 4x4 = 16 кадров.
- **`Fire2`:** видимый эффект отказа `LoadResourceByName` в `Init` (B20-M01) зависит от того, использует ли `SERVICE::RenderCoreItem(m_id)`/`GetFrameCount` именно `m_handle` для геометрии; подтверждено, что `Init` возвращает 1 с `m_handle=-1`, `GetBounds`/`unk_128` пропускаются, а `GetFrameCount(-1)` даёт `-1`; полный визуальный эффект не проверялся.
- **`FirePlace2`/`FIRE1`:** первый `GetLight` в `FIRE1.cpp:240` и не-`0x0E` ветка `ProcessMessage` (устанавливает `m_ready=1` без `m_secondNode`) не описаны в #114 явно; эффект тот же (разыменование неинициализированного/нулевого `m_secondNode`), можно расширить запись.

## Проверено и чисто

- **Метрики (живые, из `reports/reccmp/<T>.json`):**
  - `FIRE`: function_count 16, rows type=1: 16, все matching 1.0; vtable rows 3 × 1.0; ниже 100% нет.
  - `FIRE1`: function_count 17; 16 строк matching 1.0, одна `0x100015f0 FIRE1::ProcessMessage` matching `0.988950276243094`, `effective=true`; vtable rows 3 × 1.0; raw accuracy 99.935002%, effective 100.000000%.
  - `Fire2`: function_count 16, 16 строк 1.0; vtable 3 × 1.0; ниже 100% нет.
  - `Fire_Candle2`: function_count 18, 18 строк 1.0; vtable 3 × 1.0; ниже 100% нет.
  - `FirePlace2`: function_count 18, 18 строк 1.0; vtable 3 × 1.0; ниже 100% нет.
  - `FOUNTAIN`: function_count 23, 23 строки 1.0; vtable 2 × 1.0; ниже 100% нет.
- **Диффы ниже 100%:** проверен единственный diff-hunk `FIRE1::ProcessMessage` (`0x1000171b`): только перестановка двух `mov dword ptr [esp+0x18/0x1c], edi` (то же значение `edi=0`, 21 совпадающая инструкция, 2 orig-only / 2 recomp-only, пропущенных вызовов/ветвей/тел нет) — compiler tie-break.
- **Данные/экспорты:** живой `reccmp-datacmp --all`: `FIRE`, `FIRE1`, `Fire2`, `Fire_Candle2`, `FirePlace2` — 0 переменных / 0 issues; `FOUNTAIN` — 3 переменные (`g_tex1`, `g_tex2`, `g_mesh`) MATCH / 0 issues. Живой `reccmp-verexp`: вывод пуст для всех шести; vtable-строки отчётов 100%.
- **Read-only проверки:**
  - `style_rules_scan.py --module ... --include-exempt`: `candidate=4` (FIRE1 class `FIRE1`, Fire2 class `FIRE2`, FOUNTAIN `u/v` — все три документированы в §8.76/§8.75/§8.56); `FIRE`/`Fire_Candle2`/`FirePlace2` candidate=0; `likely_exempt=44`, `approved_exception=0`; rule 1–5/7 candidates 0.
  - `blindspots.py --module <T>`: `gap-unexplained` 0 или 1 (во всех случаях `0 with non-padding bytes`), `strong structure-only` 0, outside-IDA 0 strong; 126/126/125/128/127/140 procedures.
  - `structure_audit.py --module <T>`: `structure_only_strong=[]`; unexplained spans только вне диапазона модуля (CRT/padding), `code_span_starts` только CRT (0x100055f1/0x100056c1/0x10005301/0x10005421/0x100056f1/0x10005e51).
  - `ref_inventory.py --target <T> --check-catalogue reccmp/annotations/<T>.cpp`: без missing module body; `module bodies`: 16/17/16/18/18/19 (для FOUNTAIN 3 unknown + library `nullsub_1` 0x10001440 дополнительно покрыты FUNCTION-маркерами, всего 23 annotated body); `0 unknown` у первых пяти.
  - `annotations_lint.py --strict` на 6 файлах: без ошибок/предупреждений.
  - Сверка SYMBOL-аннотаций с PDB: все 16/17/16/18/18 SYMBOL-имён найдены в PDB; у `FOUNTAIN` 20 из 21 полных строк найдены байтовым поиском, `?Realize@FOUNTAIN@@UAEJKJ@Z` хранится в PDB в сжатом виде (в отчёте строка `FOUNTAIN::Realize` совпала, 23/23).
- **Жёсткие правила:** все 19 C/C++ файлов (включая пустые `*_TU2.cpp` 0 байт для FIRE/FIRE1/FIRE2/Fire_Candle2/FirePlace2) — ASCII, без комментариев, без `__FILE__`/`__LINE__`, без `__asm`/intrinsics, все непустые — CRLF; `__forceinline` в `Fire_Candle2.cpp:7` — не asm/intrinsic; `#pragma optimize` в `FIREPLACE2.cpp:1,74,108,216,294` документирован в notes (Residues FirePlace2). Байтовых патчей нет. `(char*)`-арифметики нет; raw-view/reinterpret: `*(float *)&` в FOUNTAIN ProcessMessage отмечен B20-N02; `(const ENGINE_FLOAT3 *)&pos/transformOut` в `FIRE.cpp:144,175` — приведение к 3-float API типу того же размера, документировано notes FIRE.
- **Исключения style-audit (выборочная проверка):**
  - `FIRE1.h:14 class FIRE1` / `FIRE2.h:14 class FIRE2` (rule 6) — реальные имена классов не найдены в ref (только имя модуля/экспорт), но это идентификатор PDB/каталога/vtable; обоснование §8.76/§8.75 подтверждено отчётом и аннотациями;
  - `FOUNTAIN.h:58-59 FOUNTAIN_VERTEX::u/v` — стандартные D3D texture coordinates фиксированного 0x28-byte layout; обоснование §8.56 подтверждено `FOUNTAIN_MESH::Render`/конструктором и asm;
  - `FIRE.cpp:220-223` pointer walk `velocity.v` через `float *vel` — не byte-walking, документирован в `notes/fire.md:111-120` как необходимый для anchor/100%; `FIRE.h:31 pad_158[0x10]`, `Fire_Candle2.h:27,29 pad0/pad1`, `FIRE1.h:32,41`, `FIRE2.h:23`, `FirePlace2.h:23,35` — layout placeholders;
  - `FIRE/FIRE_Candle2/FirePlace2` likely_exempt (i, x/y/z, local scratch, `-0x3FFF`) — стандартные категории §4; `FOUNTAIN.h:135 m_matrix[16]` — не задокументирован, вынесен в B20-m07.
- **Исходники/report-актуальность:** все аннотации и исходники старше своих отчётов (проверены mtime: отчёты `13:34:52`/`16:40:50`/`16:34:14` 2027-01-01); HTML/JSON пары существуют. Единственный встроенный `source`-сниппет (ниже-100% строка `FIRE1::ProcessMessage`, `sd1_source/FIRE1/FIRE1.cpp:194-269`) сверен с текущим файлом — точное совпадение (0 расхождений). У 100%-строк встроенных source-сниппетов нет.
- **Оригинальные баги (проверка сохранения поведения):**
  - `docs/fountain-alpha-state-bug.md` и bug #1: `FOUNTAIN::Realize` (`c_fountain.cpp:90-120`) не содержит proposed `SetTextureStageState(ALPHAARG1, ...)`; исходники соответствуют разделу State (фикс намеренно не закоммичен); `NAVIGATOR` вне пачки.
  - `FIRE` #215: `m_handle` = -1 из `GAME_ENTITY` ctor, `Init` (`FIRE.cpp:60-72`) проверяет `m_handle == -1` и возвращает 0, загрузки handle нет; `CreateEntity` new FIRE; поведение сохранено.
  - `FIRE1` #112/#113/#114: деструктор читает `m_soundHandle`/`m_firstNodeHandle`/`m_secondNodeHandle` и сервисы без инициализации при раннем отказе; `ProcessMessage` использует uninit `pos` в `PlaySoundByName`; `Execute` разыменовывает `m_secondNode` без проверки (`FIRE1.cpp:266,271-281`); asm 10001180/100015F0/100018C0 подтверждает; сохранено.
  - `Fire_Candle2` #115/#116: `Init` без проверок `api`/`m_renderer`, ранний возврат до инициализации `m_nodeHandles`; деструктор проходит 64 handle и вызывает `RemoveLight`; `ProcessMessage` без проверок `GetTrack`/`GetLight`; asm 100011A0/10001250/10001290 подтверждает; сохранено.
  - `FirePlace2` #237/#238/#239: деструктор читает неинициализированный `m_soundHandle` (+0x16C не пишется в Init), `m_node` (+0x194 не пишется), `ProcessMessage` перезаписывает `m_secondNodeHandle` без `RemoveLight`; asm 100011A0/10001200/10001610/10001880 подтверждает; сохранено. Дополнительный unchecked `GetLight` — B20-M03.
  - `FOUNTAIN` #120 (NULL pData), #324 (unchecked `realloc` в `Spawn`), #325 (NULL `GetCamera` в `Realize`): `c_fountain.cpp:48-83,102-109` и asm 100018F0/10001950/10001A30 подтверждают; сохранено.

## Покрытие и ограничения

- **Исходники:** прочитаны все 19 файлов в `sd1_source/{FIRE,FIRE1,FIRE2,Fire_Candle2,FirePlace2,FOUNTAIN}` (6 заголовков, 9 `.cpp` + 4 пустых `*_TU2.cpp`; фактически 19 C/C++ файлов), 6 файлов `reccmp/annotations/`, 6 `notes/<T>.md`, профильные разделы `docs/style-rules-audit.md` (§8.56, §8.75, §8.76, §9), записи `docs/original-engine-bugs.md` (#1, #112–#116, #120, #215, #237–#239, #244, #324–#325), `docs/fountain-alpha-state-bug.md`, `docs/unmarked-debt.md`.
- **Функции/ASM:** все 108 модульных строк (16+17+16+18+18+23) и 17 vtable-строк сверены с `reports/reccmp/*.json`; вручную по `ref/rea/ida/<T>/asm/` просмотрены 32 тела (полностью или ключевые фрагменты): FIRE 10001180/10001220/10001350/10001500; FIRE1 10001180/100011F0/100012D0/100015F0/100018C0; Fire2 10001180/10001300/10001410/10001500; Fire_Candle2 10001180/100011A0/10001250/10001290/100014F0/10001570; FirePlace2 10001180/100011A0/10001200/100012F0/10001610/10001880; FOUNTAIN 10001000/100010F0/100014E0/100018F0/10001950/10001A20/10001A30. Для остальных 100%-строк asm построчно не пересматривался (метрика 100% и отсутствие diff-hunk).
- **Ограничения:**
  - VC6-пересборка и повторный замер не выполнялись (ревью read-only; сборки сериализованы и для ревью не требуются); метрики взяты из актуальных `reports/reccmp/*.json`, проверено, что отчёты новее исходников/аннотаций, а единственный source-сниппет совпадает с файлом.
  - `reccmp-datacmp`/`reccmp-verexp` запускались на готовых analysis-сборках; `reccmp-vtable` отдельно не запускался (vtable-строки в --nolib отчётах 100% и annotations_lint --strict чист).
  - `ref_inventory.py --check-catalogue` обновил только git-ignored `reports/inventory/<T>.json`; отслеживаемые файлы и индекс нашими командами не изменялись. Во время ревью другой исполнитель (B02-CORE-BUGLOG) изменил `docs/original-engine-bugs.md` (записи 390–394 и правка #57); это не наша правка, ссылки на bug-log в отчёте даны по номерам записей.
  - Соседнее дерево PotC 1.03 не использовалось; `ref/` был оракулом.
  - Не проверялись бинарная идентичность `.text/.rdata/.data/.reloc`, Rich-заголовок и рантайм-поведение (визуальные эффекты/краши), кроме подтверждения по asm/исходникам; не проверялись CRT-тела за пределами модульных диапазонов.

## Открытые вопросы

1. `Fire2`: подтверждены оба дефекта по `ref/`, но видимый эффект отказа загрузки `svecha%d.cff` (`Init` возвращает 1 с `m_handle=-1`) не проверялся в рантайме и зависит от обработки `RenderCoreItem(m_id)`/`GetFrameCount(-1)` в ENGINE; достаточно ли добавить bug-log запись без изменения поведения? (По правилам AGENTS — да, сохранять `ref/`.)
2. `FOUNTAIN`: влияние `INVALID_TEXTURE` из `LoadTextures` на `DrawMesh` (B20-N04) не проверено; нужно ли заводить отдельную bug-log запись, если рендерер корректно игнорирует невалидный handle?
3. Нужно ли унифицировать notes-имена (`FIRE_BASE` → `GAME_ENTITY`, `f4` → `Realize`, swapped `Execute`/`Realize` в Fire_Candle2/Fire2/FOUNTAIN) и добавить style-audit секции для `FIRE`/`Fire_Candle2`/`FirePlace2` (B20-N01), или это вне текущей задачи?
