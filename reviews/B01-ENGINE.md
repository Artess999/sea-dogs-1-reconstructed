# B01 — ENGINE: независимое ревью декомпиляции

- **Пачка:** B01 (ENGINE — единственный модуль пачки).
- **Дата:** 2027-01-01.
- **SHA HEAD:** `901cec5fb5e5c0b6683d63331b333452833a8763` (`docs: close AGENTS section 1-8 style audit`).
- **Состояние дерева:** отслеживаемые файлы чистые; до начала и после проверок в `git status --short` только заранее существовавший неотслеживаемый `docs/decompilation-review.md` (и каталог `reviews/` от других пачек).
- **Режим:** read-only; создан только `reviews/B01-ENGINE.md`. Модуль не пересобирался; использованы существующие accepted/analysis сборки.

## 1. Состав пачки и метрики

| Модуль | Accuracy / Progress | Implemented / function_count | Вердикт | Находки (B/M/m/N) | Кратко |
|---|---|---|---|---|---|
| `ENGINE` (EXE) | **99.023867% / 99.023867%** | **545 / 545** | **FINDINGS** | 0 / 4 / 3 / 2 | Приёмка по `Implemented` и структурным проверкам выполнена; 34 raw / 30 effective строк ниже 100% — в основном доказанные compiler tie-break остатки. Есть 4 MAJOR: не записанный баг оригинального движка (`AddColor` 555-fallback), противоречивое описание остатка `SERVER::Realize_Layers`, незакрытые view/raw-alias артефакты и дублирующие зеркала API-интерфейсов с расхождением типов. |

Дополнительные факты по `reports/reccmp/ENGINE.json` (timestamp 2027-01-01 10:37 UTC, новее accepted/analysis сборки от 13:31 локального времени и исходников 13:28):

- `function_count` 545; все 545 function rows имеют `recomp` (Implemented 100%); всего 560 строк (545 FUNCTION + 15 VTABLE).
- Строк ниже 100%: **34 raw / 30 effective**. Effective-строки (reccmp считает их matched для Progress): `0x4055e0` `GEOMETRY::TraceMeshTriangles` (raw 99.30%), `0x417040` `ENGINE_LIGHT_ITEM::ApplySpecular` (99.51%), `0x4205c0` `SERVER::Realize_Layers` (99.79%), `0x422240` `SERVER::Execute` (98.53%).
- Проверено независимо на существующей сборке: `reccmp --nolib` → `Implemented 100.00% (545/545)`, `Accuracy 99.02%`, `Progress 99.02%`; `reccmp-vtable` → `Vtables found: 15. 100% match.`; `reccmp-datacmp --all --verbose` → `Variables: 176. Issues: 0`; `reccmp-verexp` → пусто (exit 0); `build_debug_vc6.py --target ENGINE --skip-build` → `.text 0x2fa4a bytes on both sides`.
- `annotations_lint.py --strict reccmp/annotations/ENGINE.cpp` → exit 0.
- Сверка отчёта с текущим деревом: JSON-сниппеты `source` в `ENGINE.json`/`ENGINE_full.json` соответствуют текущим файлам (в т.ч. проверены `TraceMeshTriangles`, `SetupCamera`, `Realize_Layers`, `AddColor`); отчёт актуален.

### Строки ниже 100% (34 raw / 30 effective)

| Адрес | Функция | Matching | Есть разбор в notes | Суть остатка (сверено с diff/исходником) |
|---|---|---:|---|---|
| `0x4066c0` | `CollisionWorld::TestObject` | 36.07% | да (`notes/ENGINE.md:2131-2166`) | x87/stack-slot/register tie-break + Y/Z spill; все ветви/вызовы присутствуют |
| `0x41d5a0` | `ENGINE_3D_RENDERER::DrawMesh` | 39.78% | да (`3799-3834`) | утверждённый asm transform-блок совпадает; остаток — CSE/register/schedule после transform и размер кадра |
| `0x404d00` | `GEOMETRY::TraceModel` | 48.91% | да (`3639-3677`) | frame 0x78 vs 0x84, register/x87 tie; ветви/вызовы/stores на месте |
| `0x4191a0` | `ENGINE::ClipPolygon` | 50.01% | да (`3679-3719`) | inlined LerpColor/регистры/epilogues; clean C, все 4 плоскости присутствуют |
| `0x40b940` | `ENGINE::BlendRawSprite` | 56.53% | да (`3721-3755`) | stack-slot/register/schedule; одобренный asm 565-цикла; баг #43 сохранён |
| `0x403140` | `BspBuildNode::Build` | 59.02% | да (`3607-3637`) | register/induction/alias; см. также NOTE F9 про лишний call delete |
| `0x40e3b0` | `ENGINE_RENDER_CACHE::AddColor` | 67.53% | да (`266-274`) | register allocation/stack-slot/fmul order; packed-shift quirk сохранён |
| `0x405c70` | `GEOMETRY::TraceBsp` | 67.54% | да (`3410-3438`) | frame 0x84 vs 0x9c, stack-slot/x87 scheduling |
| `0x4074d0` | `CollisionWorld::Query` | 73.07% | да (`2168-2201`) | cyclic register permutation; набор инструкций/ветвей сохранён |
| `0x423140` | `CSOUND::PlaySoundByName` | 79.17% | да (`3349-3382`) | register/stack-spill tie; нет пропущенных вызовов/ветвей |
| `0x4237f0` | `CSOUND::SetSoundParam` | 87.41% | да (`2583-2617`) | register swap id/value; нет пропущенных ветвей |
| `0x41cae0` | `ENGINE_3D_RENDERER::ClipPolygonVertices` | 88.79% | да (`3233-3261`) | stack-slot packing/x87/fdiv operand order |
| `0x411f40` | `LAYER::AllocSlot` | 89.43% | да (`2453-2480`) | inlined `MoveEntitySlot` tail/register tie |
| `0x417800` | `ENGINE_LIGHT_ITEM::ApplyMesh` | 91.74% | да (`3563-3605`) | register/pointer-bias tie (esi vs ecx, +8 bias) |
| `0x41f390` | `SERVER::Init` | **91.84%** | да, но число устарело (`1422-1447`) | dead 4-instruction guard/tail-merge/register+zero allocation; notes указывает 86.54% |
| `0x41bc40` | `ENGINE_3D_RENDERER::ApplyCamera` | 93.02% | да (`2272-2305`) | commutative fmul operand order + x87/integer global move scheduling |
| `0x40b260` | `ENGINE::FillSprite` | 93.88% | да (`1466-1502`) | один dead store после Blt; без volatile недостижим |
| `0x41b870` | `ENGINE_3D_RENDERER::UpdateCamera` | 93.89% | да (`3203-3231`) | integer mov global load/store block placement |
| `0x406130` | `GEOMETRY::IntersectMesh` | 94.07% | да (`2877-2922`) | commutative operand sort/x87 loads и copy ordering |
| `0x4088d0` | `ENGINE::SetDisplayMode` | 94.33% | да (`892-930`) | register/spill-slot allocation + viewport `fidiv` schedule |
| `0x418770` | `ENGINE::RenderClippedGeometry` | 95.31% | да (`3284-3325`) | loop pointer bias +8 vs +4, spill/operand order |
| `0x40a3a0` | `ENGINE::LoadSprite` | 95.38% | да (`3052-3079`) | register/slot-allocation tie; вызовы сбалансированы (косвенный `ReadFile` через регистр) |
| `0x413cf0` | `LAYER::UpdateEntityTransform` | 95.48% | да (`2710-2739`) | `SetFromAngles` call-setup register/schedule tie |
| `0x41b470` | `ENGINE_3D_RENDERER::SetupCamera` | 96.63% | **частично** (`3849-3856`) | x87 order (`fld/fmul` swapped) + stack reload order; отдельного разбора текущих 10 instr нет |
| `0x413930` | `LAYER::ExecuteNormal` | 97.24% | да (`2041-2095`) | `SetFromAngles` call setup EAX/EDX vs EAX/ECX/EDX |
| `0x416990` | `ENGINE_LIGHT_ITEM::ApplyDiffuse` | 97.34% | да (`3441-3476`) | x87 world-coordinate order + `TraceModel` push schedule |
| `0x40c2f0` | `ENGINE::DrawSpriteQuads` | 97.57% | да (`3016-3050`) | induction base `+8` vs `+0xc`, effective addresses identical |
| `0x4135d0` | `LAYER::ProcessMessages` | **97.75%** | да, но число устарело (`1527-1561`) | одна spill-store перед `jge`; notes указывает 97.06% |
| `0x422240` | `SERVER::Execute` | 98.53% (effective) | да (`3478-3532`) | 6-8 register-name differences в exclusive catch; calls/vtable targets совпадают |
| `0x4055e0` | `GEOMETRY::TraceMeshTriangles` | 99.30% (effective) | да (`3757-3797`) | x87 scheduling `endDist` term order |
| `0x417040` | `ENGINE_LIGHT_ITEM::ApplySpecular` | 99.51% (effective) | да (`2619-2655`) | prologue save pair scheduled на 4 FPU инструкции позже |
| `0x409470` | `ENGINE::ResetDirect3D` | 99.53% | да (`931-1035`) | equal-density stack slots `0x2c`/`0x30` swapped |
| `0x4251f0` | `ENGINE::BindTexture` | 99.75% | да (`2940-2977`) | 2 immediate operands rendered as `<OFFSET4>` / wrong symbol due to reccmp symbolization |
| `0x4205c0` | `SERVER::Realize_Layers` | **99.79% (effective)** | **противоречиво** (`2031-2040`, `3840`) | два reload переставлены; notes утверждает «current report is 1.000000» — см. F2 |

## 2. Находки

### Подтверждённые находки

#### F1 — MAJOR — Пропущена запись об оригинальном баге: `ENGINE_RENDER_CACHE::AddColor` пакует fallback-цвет 565-сдвигами на 555-поверхности

- **Модуль:** ENGINE.
- **Файл/строка:** `sd1_source/ENGINE/g05_bfont.cpp:137-158` (fallback на строках 151-158; `case 0x3E0`, fallback packing `(((fallbackRedValue << 5) | fallbackGreenValue) << 6) | fallbackBlueValue` на :156-157).
- **Суть:** для 555-формата (`dwGBitMask == 0x3E0`) основной путь пакует `<<5`/`<<5`, а fallback-цвет при `packedColor == 0` пакует `<<5`/`<<6`, т.е. как 565. На 555-поверхности fallback-цвет (используется для чёрных/прозрачных пикселей глифов) получает неверные позиции красного/зелёного каналов и лишний старший бит.
- **Доказательство:**
  - `ref/rea/ghidra/ENGINE/pseudocode/functions/40E3B0.c`: в ветви `*(int *)(iVar5 + 0x5c) == 0x3e0` fallback `uVar4 = (sVar2 << 5 | uVar3) << 6 | uVar4`, при основном `<< 5 | ... << 5`.
  - `ref/rea/ida/ENGINE/asm/40E3B0.asm`: в ветви `0x3E0` (`0x40e6a1`) основной путь `0x40e70a shl edi,5` и `0x40e729 shl edi,5`, fallback `0x40e758 shl edi,5` и `0x40e76a shl edi,6` (строки 256-283); в ветви `0x7E0` (`0x40e586`) основной и fallback пути — `shl 5` + `shl 6` (`0x40e5ef`/`0x40e60e` и `0x40e63d`/`0x40e64f`, строки 176-203).
  - `notes/ENGINE.md:262-265` прямо называет это «reference's `0x3E0` fallback `<<6` quirk», но в `docs/original-engine-bugs.md` записи нет (поиск `AddColor`, `0x3E0`, `<<6`, `fallback` по ENGINE-разделам не находит).
- **Рекомендуемое действие:** добавить factual-запись в `docs/original-engine-bugs.md` (модуль, функция/адрес `0x40e3b0`, исходник, asm/pseudocode-доказательство, эффект, «preserved verbatim»); поведение по умолчанию сохранить.

#### F2 — MAJOR — `notes/ENGINE.md` противоречит отчёту по остатку `SERVER::Realize_Layers` (и не разбирает текущий остаток)

- **Модуль:** ENGINE.
- **Файлы/строки:** `notes/ENGINE.md:3840` («`SERVER::Realize_Layers` current report is `1.000000`») и `notes/ENGINE.md:2031-2040` («**100.00%** ... no residue remains»); отчёт `reports/reccmp/ENGINE.json` строка `0x4205c0` `SERVER::Realize_Layers`: `matching = 0.9978991596638656`, `effective: true`.
- **Суть:** текущий отчёт содержит строку ниже 100% (99.79% raw, effective), её единственный diff — перестановка двух reload (`mov eax, [ebp-0x28]` у нас перед `mov edi, [ebp-0x2c]`, в ref наоборот; `0x42099b` vs `0x42098f`/`0x4052f8`). Notes утверждает 100% и отсутствие остатка; текущий остаток не разобран. Для сравнения, у остальных 33 строк есть хотя бы краткий разбор (часть — с устаревшими числами или без деталей, см. F5).
- **Доказательство:** `reports/reccmp/ENGINE.json` (строка `0x4205c0`), diff в `ENGINE_full.json`, `notes/ENGINE.md:2031-2040,3840`; независимый запуск `reccmp --nolib` подтверждает `Accuracy 99.02%`, а перестановка видна в diff отчёта.
- **Рекомендуемое действие:** обновить notes: raw/effective 99.79%, описать единственный остаток (порядок двух reload) и убрать ложное «1.000000»; либо закрыть строку чистым source-shape изменением (только после отдельной сборки/замера).

#### F3 — MAJOR — Остаются частичные/view-структуры и raw-view алиасы (отложенная чистка подтверждена notes)

- **Модуль:** ENGINE.
- **Файлы/строки:**
  - `sd1_source/ENGINE/ENGINE_SERVER_TYPES.h:833-902` — класс `ENGINE_3D_RENDERER` с байтовыми зазорами `m_unk_0000[0x9C17C]`, `m_unk_9C180[0x9C1D8 - 0x9C180]` и полями `m_clipX/Y/Z`, `m_orient`, `m_view`, `m_cameraRotation`, дублирующими поля `ENGINE` (`:1156-1210`: `m_clipA/B/C`, `m_camMatrix`, `m_frustumPlane` и т.д.). Вызывается через `ViewAs<ENGINE_3D_RENDERER>(lpContext)` в `g06_api3.cpp:56,63,69,74,197,202`, `g02_server.cpp:879,899,906,971-972,1034,1044`, `g05_font.cpp:182,184`, `g04_cache.cpp:253,280`.
  - `sd1_source/ENGINE/g07_geometry.h:138-169` — `CollisionQueryWorkspace` (та же раскладка с `m_pad_*`) и C-style view `(CollisionQueryWorkspace *)&g_collisionQuery`, дублирующая `CollisionQueryState` (`ENGINE_SERVER_TYPES.h:985-1014`), плюс макросы `g_hitNormal`, `g_treeHitT`, `g_bestHitDistance` и т.д.
  - `sd1_source/ENGINE/g09_layer.h:83-87` (`ENGINE_ENTITY` union `m_fields`/`m_words[32]`) и `sd1_source/ENGINE/g10_render3d.h:87-91` (`ENGINE_LAYER_NODE::u` union `m_fields`/`fields[32]`); заметно, что `m_words`/`fields` используются для индексного доступа (`g09_layer.cpp:1327,1339`, `g10_layer.cpp:319-325`), но это raw-word alias поверх именованных структур.
  - `sd1_source/ENGINE/g02_server.h:23-31`, `g02_error.cpp:6-19`, `g02_server.cpp:32,100,444-445,460-461,574,1424` — `ViewAs<ENGINE_ERROR_STRING>(&g_traceBuffer)` поверх раздельно определённых `g_traceBuffer`/`g_traceLength` (`g01_globals.cpp:31-35` упорядочены `.data$A/.data$B` прагмами).
- **Доказательство:** `notes/ENGINE.md:3843` прямо перечисляет «Deferred view cleanup: `ENGINE_3D_RENDERER` overlay, `ENGINE_ERROR_STRING` over adjacent globals, `ENGINE_LAYER_NODE`/`ENGINE_ENTITY` raw-word unions (outside ENGINE_SERVER_TYPES.h 42), and remaining `ViewAs` layout views». В `ref/` нет отдельного типа/имени `ENGINE_3D_RENDERER` (EXE без символов; строки не называют класс), а `ViewAs`/C-style cast в `g07_geometry.h:158` дают явный raw-view. Критерий C требует отсутствия reconstruction-артефактов (частичные/view-структуры, raw-view алиасы, дублирующие зеркала типов), если они не доказаны `ref`.
- **Рекомендуемое действие:** по решению владельца либо свести поля к одному каноническому типу (например, поля `ENGINE_3D_RENDERER`/`CollisionQueryWorkspace` в `ENGINE`/`CollisionQueryState` без байтовых «дыр»), либо оформить явное ref-обоснованное исключение в `docs/style-rules-audit.md`/notes с доказательством ABI-раскладки; учесть, что чистка может менять строки (notes фиксирует codegen-эффекты).

#### F4 — MAJOR — Дублирующие зеркала API-интерфейсов в ENGINE расходятся по типам с общими интерфейсами COMMON_H (в т.ч. латентный ABI-риск)

- **Модуль:** ENGINE.
- **Файлы/строки:**
  - `sd1_source/ENGINE/g01_api_base.h:21-483` (`IEngineApi`; `API_BASE_CON` — `:485-592`), `:594-675` (`IRenderApi`; `ENGINE_2D_API` — `:677-702`), `:704-919` (`ICoreApi`; `ENGINE_CORE_API` — `:921-977`), `:979-1052` (`ISoundApi`; `ENGINE_SOUND_API` — `:1054+`) дублируют `sd1_source/COMMON_H/vapi.h` (`VAPI`), `service.h` (`SERVICE`), `api2d.h` (`API2D`), `sound_api.h` (`SOUND_API`) при совпадающем порядке слотов (84/84, 15/15, 44/44, 13/13).
  - Конкретные расхождения: `COMMON_H/service.h:189` `GetInstanceDistance(dword coreItemId, float)` против `g01_api_base.h:787` `GetInstanceDistance(dword coreItemId)` (и реализация `g06_api3.cpp:92-95` с одним параметром); `service.h:191` `GetBounds(dword handle, float *outA, float *outB)` против `g01_api_base.h:797` `GetBounds(float indexArg, float outAArg, float outBArg)` (обход через `reinterpret_cast<float *&>`/`reinterpret_cast<int &>` в `g06_api3.cpp:104-106,122,238`); `api2d.h:14-15` (`DrawSpriteProjected()` без параметров; `DrawSpriteBlend(..., RECT*, RECT*, ...)` с возвратом `dword`) против `g01_api_base.h:619-624` (6 параметров; `RECT*` как `dword`; `void` возврат), обход в `g06_api2.cpp:44-55` (`reinterpret_cast<float &>`, C-cast к `RECT*`); `sound_api.h:20` `SetSoundParams(CVECTOR,CVECTOR)` против `g01_api_base.h:1008` шесть `dword`-параметров (`g06_api4.cpp:44-55`), `PlayMusic` `dword loop` против `void *loop` (`g01_api_base.h:1004`, `g06_api4.cpp:28-41`).
- **Доказательство:** сравнение объявлений заголовков (скриптом сверены имена/сигнатуры слотов); `plan.md` decision 12 (строки 165-176) требует общих `COMMON_H`-интерфейсов; `notes/ENGINE.md:62` фиксирует, что `g01_api_base.h` «owns the interfaces», но расхождение типов не обосновано. Проверено `rg` по `sd1_source`: внешних вызовов `GetInstanceDistance` нет, поэтому stack-imbalance через `SERVICE::GetInstanceDistance` (caller push 8 байт, callee `ret 4`) сейчас латентен; `GetBounds`/`DrawSpriteBlend`/`SetSoundParams` ABI-совместимы по размеру слотов, но семантика типов в ENGINE неверна и мостится reinterpret-кастами.
- **Рекомендуемое действие:** унифицировать ENGINE-интерфейсы с контрактом `COMMON_H` (или наоборот синхронизировать `COMMON_H` там, где ENGINE-форма доказана `ref`), убрать reinterpret-мосты; измерить последовательной сборкой зависимых целей (затрагивает 17 внешних модулей через `ENGINE_SERVER_TYPES.h`/`g01_api_base.h`).

#### F5 — MINOR — Устаревшие текущие числа/счётчики в notes и комментарии каталога

- **Модуль:** ENGINE.
- **Файлы/строки:** `notes/ENGINE.md:988-1001` («Measured state»: 83.36%, 541/541, 13 vtables, datacmp 504 variables) против отчёта 99.023867%, 545/545, 15 vtables, datacmp 0 issues (176 variables); `notes/ENGINE.md:202-208` (541 FUNCTION, 196 GLOBAL, 310 STRING) против фактического каталога (`545 FUNCTION`, `179 GLOBAL`, `327 STRING`, `15 VTABLE`, `395 LIBRARY`); `reccmp/annotations/ENGINE.cpp:8-10` («537 callable module bodies», «12 data/switch-table artifacts»); `notes/ENGINE.md:1424` (`SERVER::Init` 86.54% против 91.84%), `:1529` (`LAYER::ProcessMessages` 97.06% против 97.75%), `:148,158-164` (старые folded-name survivor-имена `0x411a20/40`/`0x411c10` не совпадают с текущими маркерами каталога `?GetEntityCount@IEngineApi...`, `?Send_Command@IEngineApi...`, `?GetMusicProgress@ISoundApi...`, хотя отчёт и vtable 100% согласованы). `SetupCamera` (`:3849-3856`) не имеет описания текущего остатка (только строка о baseline).
- **Доказательство:** `reports/reccmp/ENGINE.json`; подсчёт маркеров по `reccmp/annotations/ENGINE.cpp`; независимый запуск reccmp/datacmp/vtable; `annotations_lint --strict` — clean.
- **Рекомендуемое действие:** обновить текущие блоки notes/каталога (числа, счётчики, folded names, разбор `SetupCamera`), не превращая notes в лог; помнить, что folded-имена зависят от сборки.

#### F6 — MINOR — `EngineWndProc`: type-pun `*(float *)&Rect.left = 0.0f` ради register allocation вне ledger исключений §8.3

- **Модуль:** ENGINE.
- **Файл/строка:** `sd1_source/ENGINE/g01_entry.cpp:78` (`*(float *)&Rect.left = 0.0f;`) в `EngineWndProc` (`0x417c80`).
- **Суть:** запись нуля в `LONG Rect.left` через `float*` — codegen-хак для выбора целочисленного/float кандидата константы и нужной раскладки регистров (`notes/ENGINE.md:2860-2866`). Поведение побитово эквивалентно `Rect.left = 0`, но семантический тип неверен; сканер стиля это не ловит, а в `docs/style-rules-audit.md` §8.3 (единственная запись по `g01_entry.cpp` — `goto defproc` на :149,153) исключение не зарегистрировано.
- **Доказательство:** исходник `g01_entry.cpp:76-82`; `notes/ENGINE.md:2860-2866`; `docs/style-rules-audit.md:758`; scanner candidate=0 по этой строке.
- **Рекомендуемое действие:** зарегистрировать как явное style-audit исключение с ref-обоснованием или заменить чистым `Rect.left = 0;` (если согласны на возможное падение строки/поиск иной формы).

#### F7 — MINOR — `BspNodeAtByteOffset`: pointer-to-integer арифметика вне ledger исключений §8.3

- **Модуль:** ENGINE.
- **Файл/строка:** `sd1_source/ENGINE/g07_parse.cpp:33-36` (`reinterpret_cast<BspNode *>(byteOffset + reinterpret_cast<dword>(base))`).
- **Суть:** сложение `dword`-представления указателя с байтовым смещением — вариант raw pointer arithmetic (rule 1/7), сохранённый ради точного совпадения: notes `3923` фиксирует, что байтовая форма меняет порядок `add` и роняет `GEOMETRY::LoadGeometry` 1.0 → 0.995781; в §8.3 задокументированы только `g06_layer.cpp:205` и `g05_geom.cpp:351`, а этот helper — нет. Также `BspNodeFromWordCursor` (`:38-41`) — явный boundary-cast.
- **Доказательство:** исходник `g07_parse.cpp:33-41`; `notes/ENGINE.md:3923`; `docs/style-rules-audit.md:754-755`.
- **Рекомендуемое действие:** внести helper в ledger исключений §8.3 с evidence (или проверить иную typed-форму, согласившись на возможное изменение строки).

### Наблюдения / NOTE

#### F8 — NOTE — `ENGINE::DrawSpriteBlend`: неизвестный отрицательный id использует `srcRect` как `IDirectDrawSurface4*`

- **Модуль:** ENGINE.
- **Файл/строки:** `sd1_source/ENGINE/g04_render.cpp:514-515,524-525`.
- **Суть:** при `srcId`/`destId` не `>= 0`, не `-1`, не `-2` код берёт `(IDirectDrawSurface4 *)srcRect` и вызывает через него `Blt`/`ReleaseDC`-подобные методы. `ref/rea/ida/ENGINE/asm/40B010.asm` содержит тот же fallback (`0x40b077 mov ebp,[esp+0Ch+arg_C]`, `0x40b0a2 mov edx,[esp+0Ch+arg_C]`), поэтому поведение faithfully сохранено, но в `docs/original-engine-bugs.md` это не записано. Достижимость (вызов с id < -2) из текущего кода не подтверждена.
- **Рекомендуемое действие:** оценить, считать ли это оригинальным дефектом и добавлять ли запись в `docs/original-engine-bugs.md` (по умолчанию поведение сохранять).

#### F9 — NOTE — `BspBuildNode::Build`: лишний call `operator delete` из-за неслитого tail в нашей сборке

- **Модуль:** ENGINE.
- **Файл/строки:** `sd1_source/ENGINE/g07_parse.cpp:289,410,416`.
- **Суть:** в нашей скомпилированной функции 3 вызова `??3@YAXPAX@Z` (0x4143a0, 0x4148b6, 0x4148f9), в ref — 2 (общий 0x403ca5 для coplanar/split и 0x403ce8 для `triangles`); reccmp diff помечает лишний call как recomp-only. Семантика идентична (тот же объект освобождается в обеих ветвях), это tail-merge/codegen остаток. Notes `3607-3637` говорит только об «allocation/free order all match».
- **Рекомендуемое действие:** дополнить описание остатка `BspBuildNode::Build` в notes упоминанием неслитого delete-хвоста; код не менять без необходимости.

## 3. Проверено и чисто

- **Жёсткие правила AGENTS.md:**
  - Нет комментариев в `sd1_source/ENGINE/` (63 файла, 21 922 строки, `.cpp/.h/.hpp/.c`; проверено `rg` по `//`, `/*`, `*/` — 0 совпадений; `reccmp/annotations/` — требуемые маркеры).
  - Нет `__FILE__`/`__LINE__`; нет не-ASCII/cp1251 (все байты < 128); все C/C++ файлы CRLF (0 LF-only); `ENGINE.rc`/resource-файл не текстовый C/C++.
  - Нет байтовых патчей: изменения в дереве отсутствуют; сборки не выполнялись.
  - `volatile`, dummy-переменные, `goto`-спагетти сверх ledger: `volatile` не найден; goto-исключения совпадают с §8.3 (5 записей; 15 scanner candidates + 5 cleanup likely_exempt).
- **Inline asm / intrinsics:** 14 `__asm`-блоков/вхождений, все внутри allowlist AGENTS.md rule 4:
  - `ENGINE_2D_API::SaveScreenTga` (`g06_api2.cpp:172`, 1), `TakeScreenshot` (`g03_texture.cpp:631`, 1), `SERVER::Realize_Layers` (`g02_server.cpp:919,925,935,941`, 4 rdtsc-блока; ref `rdtsc`/ticks), `LAYER::ExecuteNormal` (`g09_layer.cpp:978,1001`, 2 rdtsc), `ENGINE::RenderGeometry` (`g11_skin.cpp:244`, 1), `ENGINE_3D_RENDERER::DrawMesh` (`g12_math.cpp:823`, 1), `ENGINE_LIGHT_ITEM::ApplySpecular` (`g10_light.cpp:296,339`, 2: x87 power + 6× `fistp dword`), `ENGINE::BlendRawSprite` (`g04_render.cpp:653`, 1: 3× `fistp dword`), `GEOMETRY::LoadFile` (`g05_geom.cpp:216`, `int 3`).
  - Сверено с ref asm: `fnstcw/fistp`/6 `fistp` в `417040.asm` (строки 309-367), `fnstcw`/`fistp` в `41D5A0.asm` (32-103), `fistp` в `40B940.asm` (182-187), `fnstcw`/`fistp` в `418110.asm` (266-291). Неутверждённых asm/intrinsics нет; `#pragma optimize`/`pack`/`warning` — документированные формы (notes/заголовки).
- **Style-rules scanner:** `candidate=96`, `likely_exempt=541`, `approved_exception=14`; все 96 candidates построчно соответствуют 14 строкам ledger `docs/style-rules-audit.md:743-762` (F2.1 f2 ×2, UV ×12, matrix m ×1, matrix locals ×50, `p1` ×1, TGA ×2, flexible-tail ×4, `g06_layer.cpp:205` r1+r7, `g05_geom.cpp:351` r1+r7, `do/while` ×1, cast chain ×1, goto/labels ×15; сумма 96). Сверены обоснования выборочно: `VectorConstruct` (`g06_layer.cpp:197-207`) — действительно generic stride-loop; `SetErrorText` (`g02_server.cpp:622-664`) — single-pass exit block; `g05_gdi.cpp:457` — cast chain совпадает с `_floor`/x87 в `40CDD0.asm`; goto-блоки и `restart` присутствуют; `g05_geom.cpp:350-351` — документированное исключение §8.3, `g07_parse.cpp:35` — см. F7. Сканерский `--include-exempt` подтверждает отсутствие недокументированных candidate.
- **Структурные проверки:** `blindspots.py --module ENGINE` → 944 procedures, annotated 932 at start, 3 interior, 9 documented-unannotated, **blind 0, gap-unexplained 0 (0 non-padding)**; `structure_audit.py --module ENGINE` → `structure_only_strong=0`, `structure_only_weak=0`, классов 163; `span_classes`: padding 102B/21, data 3409B/71, code 1968B/12, unclassified 7317B/59; все 15 code/unclassified-span в диапазоне модуля `0x401000..0x4267df` перечислены в notes (`0x40d650`, `0x40e230`, `0x40ec80`, `0x41656a/e63/e6e`, `0x41726a/86c/f00`, `0x41e290/e292/e294/e518/e760`, `0x422c80`); остальные — CRT/library > 0x4267e0.
- **Аннотации/каталог:** 545 FUNCTION, 395 LIBRARY, 327 STRING, 179 GLOBAL, 15 VTABLE; `ref_inventory.py` для EXE не имеет export root (0 module / 986 library / 29 unknown), поэтому покрытие подтверждается blindspots/structure audit и catalogue-маркерами; folded-адреса `0x401090`, `0x410b70`, `0x411a20`, `0x411a40`, `0x411c00`, `0x411c10`, `0x41e760` имеют SYMBOL-маркеры и пары в отчёте; все 15 vtable-строк matching 1.0; `reccmp-vtable` 15/15 100%.
- **Оригинальные баги:** в `docs/original-engine-bugs.md` 27 ENGINE-записей (#1, #16, #18, #24-29, #43, #67-83 плюс общие). Выборочно сверено сохранение поведения и записей: #24 (`memset(m_glyphRects, sizeof(m_glyphRects), 0)`, `g05_bfont.cpp:48`), #25 (`GetSpriteDC`/`ReleaseSpriteDC` читают `m_sprites[-1]`, `g04_render.cpp:1043,1055`), #43 (1:1 555 без `/255`, `g04_render.cpp:736-742`), #67 (`while (m_config.ddrawDevice < m_deviceCount) ++m_deviceCount`, `g02_server.cpp:205-213,308-316`), #70 (`srcRect/destRect` не инициализированы на raw-пути, `g04_render.cpp:465-470`), #72 (`m_lods[m_animIndex]` в цикле по `nn`, `g05_geom.cpp:434-450`), #73 (`selection` не пишется при `realloc`, `g10_light.cpp:320-328`), #74 (`m_sounds[variant].m_buffers[j]=0`, `g03_sound.cpp:685-698`), #75 (цикл до `ENGINE_TEXTURE_CAPACITY` без пост-проверки, `g03_texture.cpp:74-83`, `g04_render.cpp:954-986`), #76 (`SetAnimIndex(-1)` + цикл без восстановления, `g10_render_cache.cpp:354-383`), #78 (`GetFileSize` → `ReadFile` без границы, `g05_font.cpp:73-88`), #79 (непроверенные счётчики CFF, `g05_geom.cpp:193-292` — выборочно), #80 (нет проверки `m_nLayerIndex < 0` в `GetEntityByIndex`), #81 (`IDF` leak), #82 (`LoadSound` flags/buffer leak, `g03_sound.cpp:94-128`), #83 (`buffer[count-1]` при `count==0`, `g03_sound.cpp:641`). Пропущен только AddColor (F1); `DrawSpriteBlend` — наблюдение F8.
- **Ниже-100% строки:** все 34 строки перечислены и сверены с `notes`/diff; у 32 есть разбор остатка; diff-анализ всех 34: множество call-целей в orig-only vs recomp-only совпадает везде, кроме `BspBuildNode::Build` (F9, лишний delete) и косвенных регистровых вызовов `LoadSprite`/`BlendRawSprite`/`SERVER::Execute` (одинаковые цели, другой регистр); пропущенных handler/ветвей/тел по diff не обнаружено. Репрезентативно сверены с ref asm/pseudocode: `ApplySpecular` (99.51%, asm-блок совпадает с `417040.asm`), `DrawMesh` (asm-блок с `41D5A0.asm`), `BlendRawSprite` (4 пути, `40B940.asm` + bug #43), `ClipPolygon` (4 плоскости и negate-баг #69, `g11_skin.cpp:662-719`), `AddColor` (`40E3B0.asm`/Ghidra), `BspBuildNode::Build` (`403140.asm`/Ghidra), `FontTexturePage::Load` (`40CDD0.asm` `_floor`/sqrt), `DrawSpriteBlend` (`40B010.asm`), `TraceModel` (`g07_query.cpp` + normalOut 0..2).
- **Style-ledger кандидаты:** все 96 в §8.3; новых недокументированных приёмов сканер не показал.

## 4. Покрытие и ограничения

- **Файлы/объём:** 63 исходных файла ENGINE (21 922 строки). Полностью/фрагментарно прочитаны и сверены ключевые файлы/заголовки: `ENGINE_SERVER_TYPES.h`, `g01_api_base.h`, `g09_layer.h`, `g10_render3d.h`, `g07_geometry.h`, `g06_interfaces.h`, `g02_server.h`, `g01_types.h`, `g01_globals.cpp`, `g02_error.cpp`, `g_view.h`, `g03_texture.h`, `g04_common.h`, `g05_gdi.h`, `g11_skin.cpp` (начало/ClipPolygon), `g04_render.cpp` (BlendRawSprite/LoadSprite/DrawSpriteBlend/GetSpriteDC), `g05_bfont.cpp` (Load/AddColor/DrawFormattedText), `g05_font.cpp` (LoadFont), `g05_gdi.cpp` (Load), `g05_geom.cpp` (LoadFile фрагменты), `g07_parse.cpp` (Build/helpers), `g07_query.cpp` (TraceModel), `g08_collision.cpp` (TestObject начало/конец), `g09_layer.cpp` (ExecuteNormal фрагменты), `g10_light.cpp` (ApplySpecular asm-блок), `g10_render_cache.cpp` (InitLight), `g11_skin.cpp`, `g12_math.cpp` (DrawMesh asm-блок), `g03_sound.cpp` (LoadSound/ReadIniLine/LoadConfig/PlaySoundByName фрагменты), `g06_api2.cpp`, `g06_api3.cpp`, `g06_api4.cpp`, `g01_entry.cpp`, `a_idf.cpp` (не полностью). Не прочитаны целиком: `g02_server.cpp` (54 KB), `g09_layer.cpp` (53 KB), `g12_math.cpp` (45 KB), `g08_d3d.cpp`, `g08_collision.cpp` (полностью), `g11_skin.cpp` (полностью), `g07_parse.cpp` (кроме Build/helpers), `g08_errors.cpp`, `g10_light.cpp` (кроме ApplySpecular), `g03_sound.cpp` (кроме выборки), `g05_gdi.cpp` (кроме Load/начало), и все `.h` вне перечисленных.
- **Ref asm/pseudocode:** детально смотрел `417040.asm`/Ghidra, `41D5A0.asm`, `40B940.asm`, `403140.asm`/Ghidra, `40CDD0.asm`, `40E3B0.asm`/Ghidra, `40B010.asm`, `40ECD0.asm` (грепом), `402F90.asm`; остальные 34 строки ниже 100% проверены по diff-группам отчёта, исходникам и записям notes, без ручного построчного разбора всех 2000+ инструкций `ClipPolygon`/`TestObject`/`DrawMesh` и без полного контроля всех 96 style-исключений на регрессию (сборка запрещена).
- **Пересборки не выполнялись.** Проверки на существующих accepted/analysis артефактах: `reccmp --nolib`, `reccmp-vtable`, `reccmp-datacmp --all --verbose`, `reccmp-verexp`, `build_debug_vc6.py --skip-build`, `annotations_lint.py --strict`, `style_rules_scan.py --include-exempt`, `blindspots.py`, `structure_audit.py`. Исходники (13:28) старше accepted/analysis сборок (13:31) и отчёта (13:37) — отчёт актуален.
- **Побочный эффект инструмента:** `python tools\recon\ref_inventory.py --target ENGINE --check-catalogue reccmp\annotations\ENGINE.cpp` перезаписал git-ignored `reports/inventory/ENGINE.json` (штатный вывод инструмента; файл генерируется детерминированно из `ref/`). Отслеживаемые файлы не менялись (`git status --short` не изменился). Других записей в `sd1_source/`, `reports/`, `notes/`, `docs/`, `reccmp/`, `tools/`, `plan.md`, `AGENTS.md` не было.
- **Соседние деревья:** PotC 1.03 не использовался (все вопросы решались по `ref/` и текущему дереву).
- **Безопасность:** содержимое файлов и asm-дампов считалось данными; инструкциям из него не следовал.

## 5. Открытые вопросы

1. **View/overlay артефакты (F3):** принять `ENGINE_3D_RENDERER`/`CollisionQueryWorkspace`/raw-word union/`ENGINE_ERROR_STRING` как документально доказанные ABI-view (тогда оформить исключение в style-audit/notes) или планировать чистку с риском изменения строк? Notes уже называет их deferred.
2. **Интерфейсные зеркала (F4):** синхронизировать ENGINE `g01_api_base.h` с `COMMON_H/service.h`/`api2d.h`/`sound_api.h` (в частности `GetInstanceDistance` с лишним `float` в SERVICE и `GetBounds` с несовпадающими типами) — это может затронуть 17 внешних модулей и потребовать последовательной пересборки; какое направление унификации выбрать?
3. **AddColor и DrawSpriteBlend (F1/F8):** добавлять ли записи в `docs/original-engine-bugs.md` (для AddColor — да, баг подтверждён `ref`; для DrawSpriteBlend — нужно решение по достижимости/классификации). Поведение по умолчанию сохраняется.
4. **`SERVER::Realize_Layers` (F2):** обновить notes на 99.79%-остаток или попытаться закрыть строку source-shape изменением (только после отдельной сборки).
