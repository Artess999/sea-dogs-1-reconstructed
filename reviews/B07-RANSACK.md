# Ревью декомпиляции — пачка B07-RANSACK

- **Дата:** 2027-01-01
- **SHA HEAD:** `901cec5fb5e5c0b6683d63331b333452833a8763` (`docs: close AGENTS section 1-8 style audit`)
- **Состав пачки:** `RANSACK`, `tacticlogic`, `TARGET` (290 строк отчётов: 196 + 38 + 56; B07 по `docs/decompilation-review.md` §4)
- **Режим:** read-only, без пересборки/линковки. Единственный созданный файл — `reviews/B07-RANSACK.md`;
  tracked-файлы, `sd1_source/`, `reports/`, `notes/`, `docs/`, `reccmp/` и git-индекс не изменялись.
  `ref_inventory --check-catalogue` выполнен через импорт `ref_inventory.build`/`check_catalogue` без записи
  `reports/inventory/*.json`; `reccmp-datacmp`/`reccmp-vtable`/`reccmp-verexp` запускались без `--json`/вывода в файлы.

## 1. Сводка по модулям

| Модуль | Accuracy / Progress | Implemented / function_count | Вердикт | Находки (B/M/m/N) | Кратко |
|---|---|---:|---|---:|---|
| `RANSACK` | **99.873787% / 99.873787%** | **196 / 196** | **FINDINGS** (функционально ACCEPTED WITH RESIDUES; IN PROGRESS) | 0 / 3 / 2 / 1 | 194/196 exact; 2 строки ниже 100% (`RansackPath::ResolveApp` 83.5955%, `RansackBlitBackground` 91.6667%) — доказанные compiler residue (вызовы/ветви совпадают); 10/10 vtables, datacmp 102/0, verexp пуст. MAJOR — пропущенные записи original-engine bugs (`RansackEntity::Init` null `GetGameConfig`/destructor null `g_api`; IDF leaks; `WORLD_DATA::Load*` без capacity-проверок). |
| `tacticlogic` | **99.732766% / 99.732766%** | **38 / 38** | **FINDINGS** (функционально ACCEPTED WITH RESIDUES; IN PROGRESS) | 0 / 2 / 1 / 1 | 37/38 exact; 1 строка ниже 100% (`TACTICLOGIC::LoadShips` 89.8451%) — доказанный compiler residue; 5/5 vtables, datacmp 20/0, verexp пуст. MAJOR — пропущенные original-engine bugs (`LoadShips` разыменовывает `new PLAYER` до null-check; `LoadNames` без bound; IDF leaks); MINOR — устаревшие notes (классы/счётчики). |
| `TARGET` | **99.499704% / 99.499704%** | **56 / 56** | **FINDINGS** (функционально ACCEPTED WITH RESIDUES; IN PROGRESS) | 0 / 3 / 2 / 1 | 53/56 exact; 3 строки ниже 100% (`LOCALIZED_PATH::ResolveIni` 93.19%, `TARGET::UpdateGeometry` 95.18%, `TARGET::Realize` 83.62%) — доказанные compiler residue; 4/4 vtables, datacmp 14/0, verexp пуст. MAJOR — пропущенные original-engine bugs (`Realize` unchecked `hitEntity`; `UpdateGeometry` unchecked `GetCamera(0)`; destructor после failed `Init`; IDF leaks); MINOR — устаревшие notes. |

Итог по пачке (уникальные находки): **0 BLOCKER / 6 MAJOR / 4 MINOR / 1 NOTE**
(F02/F10/N1 относятся к нескольким модулям). Приёмка по `plan.md` выполнена по метрикам, структуре и данным
(Implemented == function_count у всех трёх; datacmp/verexp/vtables/annotations_lint чисты); вердикт `FINDINGS`
обусловлен пропущенными записями багов оригинала и устаревшей документацией, а не расхождением кода с `ref/`.

## 2. Метрики из `reports/reccmp/*.json` и строки ниже 100%

Отчёты актуальны: timestamp отчётов позже последних правок исходников —
RANSACK: report `2027-01-01 12:31:16 UTC` > latest source `12:21:11 UTC` (`k_trans.cpp`);
tacticlogic: report `12:31:19 UTC` > latest source `12:22:56 UTC` (`widgets.cpp`/`tacticlogic.h`/`data.cpp`);
TARGET: report `12:42:42 UTC` > latest source `12:34:38 UTC` (`TARGET.h`/`f_target.cpp`/`a_base.cpp`).
Встроенные в `*_full.json` source-сниппеты всех 6 строк ниже 100% (2+1+3) после нормализации EOL совпадают
с текущими файлами. `reccmp-datacmp`, `reccmp-vtable`, `reccmp-verexp` перепроверены read-only запуском;
`annotations_lint.py --strict` — exit 0.

### RANSACK (`reports/reccmp/RANSACK.json`)

- `function_count` = 196; Implemented 196/196; Accuracy = Progress = **99.873787%**; точных строк 194/196;
  vtable-строк 10/10 (`matching = 1.0`).
- `reccmp-datacmp --all --verbose`: **102 variables, 0 issues** (exit 0). `verexp`: пусто (exit 0).
  `reccmp-vtable`: `Vtables found: 10. 100% match.`
- `style_rules_scan --module RANSACK --include-exempt`: candidate=3 (rule 6 — `b_layout.cpp:9-11`
  `x2`/`y2`/`x1`, документированное исключение §8.18), likely_exempt=174, approved_exception=2
  (`f_font.cpp:179` `FONT::BlendSurfaces`/allowlist `RansackFont::BlendSurfaces`, `i_entity.cpp:269`
  `RansackEntity::Realize`); rule 1/2/3/4(candidate)/5/7/8(candidate) = 0.
- `blindspots`: inventory 378, annotated 371 +1 interior, blind 0/0, gap-unexplained 0, Ghidra 300 same-start,
  0 Ghidra-only. `structure_audit`: module range `0x10001000..0x1000f180` — только padding (3+3+3 B) и
  2 документированных 1-байтовых хвоста jump-table (`0x10001bb7`, `0x1000b82b`); `structure_only_strong: 0`;
  code/unclassified спаны вне модуля — CRT (`0x10015835`).
- `ref_inventory --check-catalogue`: `module bodies: 1, marked: 372`, missing нет (известный quirk: export
  vtable внутри merged-диапазона; все 200 тел диапазона `0x10001000..0x1000f180` размечены как
  FUNCTION/не-тела по `notes/ransack.md`).

| Адрес | Функция | Match | Объяснение в notes | Проверка |
|---|---|---:|---|---|
| `0x1000bdb0` | `RansackPath::ResolveApp` | 83.5955% | `notes/ransack.md:2900-2948` (copy-equivalence `segment=next` + register colour/spill; no return value — original bug #37) | `ref/rea/ida/RANSACK/asm/1000BDB0.asm` (624 B): 4 diff-hunk, 73 unique-side insn; все `call`/`jmp`/`je`/`jne`/`jle`/`jb` парные/сдвинуты (те же вызовы `RansackFindToken`, `GetPrivateProfileStringA`, `ResolveTemplate`, рекурсивный `ResolveApp`, `strcat`/`strcpy`); отличия — `ebx/esi/ebp/esp`-слоты и copy-propagation, не пропущенная логика. |
| `0x1000e160` | `RansackBlitBackground` | 91.6667% | `notes/ransack.md:1130-1210` (shrink-wrap load scheduling, 4 insn) | `ref/rea/ida/RANSACK/asm/1000E160.asm` (142 B): 1 hunk, 8 unique-side insn; `jl` и 4 пары load/register перемещены (`g_backgroundOffsetY`/`X`, `test esi,esi`, `mov eax,[ecx]`); вызовы `GetSpriteRect`/`OffsetRect`/`RansackClipScreenRects`/`DrawSpriteBlend` идентичны, семантика та же. |

### tacticlogic (`reports/reccmp/tacticlogic.json`)

- `function_count` = 38; Implemented 38/38; Accuracy = Progress = **99.732766%**; точных строк 37/38;
  vtable-строк 5/5 (100%).
- `reccmp-datacmp --all --verbose`: **20 variables, 0 issues** (exit 0). `verexp`: пусто (exit 0).
  `reccmp-vtable`: `Vtables found: 5. 100% match.`
- `style_rules_scan --module tacticlogic --include-exempt`: candidate=2 (rule 6 — `tacticlogic.h:69`/
  `tacticlogic.cpp:56` `f2`, документированное исключение §8.20), likely_exempt=51, approved_exception=0;
  rule 1/2/3/4/5/7/8(candidate) = 0.
- `blindspots`: inventory 199, annotated 62, documented 0, blind 137 procedures/22851 B (все CRT/startup
  вне module range), gap-unexplained 3 (**0 with non-padding bytes**), Ghidra 167 same-start, 0 Ghidra-only.
  `structure_audit`: module range `0x10001000..0x10003140` чист (нет code/unclassified/strong); все
  unexplained спаны начинаются с CRT `0x10003240`; `structure_only_strong: 0`.
- `ref_inventory --check-catalogue`: `module bodies: 36, marked: 62`, missing нет; 2 unknown-тела
  (`0x10001c20`/`0x10001c40`, `$E4`/`$E2`) помечены FUNCTION. 24 LIBRARY-маркера покрывают все CRT-строки
  full-отчёта (`62` non-vtable rows = 38 + 24); остальные 137 inventory-library тел не размечены (та же
  конвенция, что у TOUCH/MAP/STATUS/FANTOMS — см. N1).

| Адрес | Функция | Match | Объяснение в notes | Проверка |
|---|---|---:|---|---|
| `0x10002d70` | `TACTICLOGIC::LoadShips` | 89.8451% | `notes/tacticlogic.md:156-169` (copy-address scheduling, `fclose` spill, register roles/push schedule; все операторы/вызовы/ветви есть) | `ref/rea/ida/tacticlogic/asm/10002D70.asm` (971 B): 4 diff-hunk, 59 unique-side insn; все ветви `je`/`jl` парные; единственный call-diff — `call [ecx+0xb8]` vs `call [esi+0xb8]` (тот же виртуальный слот `Send_Message`, другой базовый регистр); остальное — `rep movsb`/stack-slot/регистры; пропущенной логики нет. |

### TARGET (`reports/reccmp/TARGET.json`)

- `function_count` = 56; Implemented 56/56; Accuracy = Progress = **99.499704%**; точных строк 53/56;
  vtable-строк 4/4 (100%).
- `reccmp-datacmp --all --verbose`: **14 variables, 0 issues** (exit 0). `verexp`: пусто (exit 0).
  `reccmp-vtable`: `Vtables found: 4. 100% match.`
- `style_rules_scan --module TARGET --include-exempt`: candidate=1 (rule 6 — `TARGET.h:64` `TARGET_MATRIX::m`,
  документированное исключение §8.21), likely_exempt=35, approved_exception=0; rule 1/2/3/4/5/7/8(candidate)=0.
- `blindspots`: inventory 227, annotated 227, documented 0, blind 0/0, gap-unexplained 2 (0 with non-padding
  bytes), Ghidra 193 same-start, 0 Ghidra-only. `structure_audit`: module range `0x10001000..0x10005130` —
  padding/data, кроме документированного 1-байтового хвоста jump-table `0x10004fcf` (внутри dword
  `0x10004fcc`); `structure_only_strong: 0`.
- `ref_inventory --check-catalogue`: `module bodies: 53, marked: 227`, missing нет; 4 unknown-тела
  (`0x10001df0`, `0x10001e30`, `0x100036b0`, `0x100036d0`) помечены FUNCTION; 171 LIBRARY-маркер, 36 из них
  отсутствуют в full-отчёте (CRT closure — см. N1).

| Адрес | Функция | Match | Объяснение в notes | Проверка |
|---|---|---:|---|---|
| `0x10001600` | `LOCALIZED_PATH::ResolveIni` | 93.1900% | `notes/target.md:132-154,195-210` (C2 local-register tie: `this` stack vs `ebx`, `edx` vs `ebx` в inline `strcat`, `cache_loop_memory_base` для `GetPrivateProfileStringA` IAT) | `ref/rea/ida/TARGET/asm/10001600.asm`: 2 hunk, 19 unique-side insn; 2 call-diff — прямой `call [IAT]` vs `call ebx` (тот же импорт); остальное — `ebp/edx/ebx` и сдвиг `je/jne`; все `FindMarker`/`strncat`/`strcat`/`strcpy` присутствуют. |
| `0x10004030` | `TARGET::UpdateGeometry` | 95.1768% | `notes/target.md:211-235` (x87 live-range split `bandHeight`: два `fst/fstp` vs один) | `ref/rea/ida/TARGET/asm/10004030.asm`: 1 hunk, 15 unique-side insn, только `fst/fstp [esp+0x10/14]`/slot-перестановки; ни одного отличного вызова/ветви; все `Default.m_faces[*]` stores присутствуют. |
| `0x10004530` | `TARGET::Realize` | 83.6166% | `notes/target.md:248-273` (pack_stack_locals/density, text spill, quad x87 split, ray temp scheduling, jump-table offsets) | `ref/rea/ida/TARGET/asm/10004530.asm` (3001 B): 9 hunk, 241 unique-side insn; все `call` парные (включая `__ftol`, `sprintf`, `TraceModel`, `GetEntity`, `ResolveIni`, `DrawProjectedTriangles`); branch-diff — только сдвиги целей; пропущенных вызовов/кейсов/строк нет. |

## 3. Подтверждённые находки

### B07-F01 — MAJOR — RANSACK — пропущены оригинальные баги `RansackEntity::Init`/`~RansackEntity` (unchecked `GetGameConfig`, null `g_api` после failed Init)

- **Файл/строки:** `sd1_source/RANSACK/i_entity.cpp:29-45` (`~RansackEntity`, `g_api->RemoveCamera(m_viewId)` :44),
  `:49-50` (`g_api = api; if (!api) return 0;`), `:91` (`g_gameInfo = ... GetGameConfig()`), `:102`
  (`new RansackPath(..., g_gameInfo->language)`); `docs/original-engine-bugs.md` — записи #44 есть только
  про неинициализированный `m_viewId`, про null `GetGameConfig`/failed-Init destructor записей нет.
- **Суть:** `RansackEntity::Init` сохраняет результат `GetGameConfig()` в `g_gameInfo` и сразу разыменовывает
  `g_gameInfo->language` без проверки на NULL. Отдельно: при `Init(NULL)` глобал `g_api` получает NULL, `Init`
  возвращает 0, а деструктор без проверки вызывает `g_api->RemoveCamera(...)`.
- **Доказательство (`ref`):**
  - `ref/rea/ida/RANSACK/asm/10002410.asm`: `0x1000241e..27` `mov ecx,[arg]; cmp ecx,ebp; mov dword_1001C038,ecx`;
    `0x1000242d jnz` / `0x1000242f..3b` ранний `xor eax,eax; retn 4` (при NULL `g_api=0`).
  - там же: `0x100025c4 call dword ptr [eax+7Ch]` (`GetGameConfig`), `0x100025d1 mov dword_1001BE74,eax`
    (`g_gameInfo`), `0x10002616 mov edx,dword_1001BE74; 0x10002620 add edx,74h; push edx` — без `test edx,edx`
    перед чтением `language` (`+0x74`).
  - `ref/rea/ida/RANSACK/asm/10002340.asm`: `0x100023eb mov ecx,dword_1001C038; 0x100023f8 mov eax,[ecx];
    0x100023fa call [eax+114h]` — без `test ecx,ecx`.
- **Эффект:** NULL-разыменование `g_gameInfo` при недоступном game config; NULL-разыменование `g_api` в
  деструкторе при `Init(NULL)`. Поведение в текущем коде сохранено.
- **Рекомендуемое действие:** добавить factual-запись в `docs/original-engine-bugs.md` (модуль, адреса
  `0x10002410`/`0x10002340`, evidence, эффект, статус «сохранено»); исходники не менять.

### B07-F02 — MAJOR — RANSACK, tacticlogic, TARGET — пропущены записи original-engine bugs для `IDF::Open`/`IDF::LoadIndex` (утечки handle/`m_offsets` на failure paths, `CloseHandle(INVALID_HANDLE_VALUE)`)

- **Файлы/строки:**
  - `RANSACK/a_idf.cpp:31-54` (`Open`), `:56-68` (`Close`), `:71-93` (`LoadIndex`);
  - `tacticlogic/idf.cpp:37-55` (`Open`), `:57-69` (`Close`), `:77-100` (`LoadIndex`);
  - `TARGET/c_idf.cpp:34-52` (`Open`), `:54-66` (`Close`), `:74-98` (`LoadIndex`).
- **Суть:** во всех трёх копиях `IDF::Open` при `ReadFile`-ошибке (`goto fail`) или `LoadIndex()==0` (`return 0`)
  не закрывает `m_hFile` и не освобождает уже выделенные массивы; `LoadIndex` при неудачном `malloc(m_keys)`
  оставляет выделенный `m_offsets`; `CreateFileA` fail пишет `INVALID_HANDLE_VALUE` (-1) в `m_hFile`, а
  `Close()`/`~IDF()` проверяют `if (m_hFile)` и вызывают `CloseHandle(-1)`. Повторный `Open` перезаписывает
  `m_hFile` без закрытия предыдущего handle. Это тот же класс, что уже задокументированные #81 (ENGINE),
  #170 (CANNON), #200 (twn_fontoms), #222 (SQUAD_CONTROL), #344 (NAVIGATOR), #373 (FANTOMS), но для этих трёх
  модулей таких записей нет.
- **Доказательство (`ref`):** строки рейтинга 100% совпадают с ref: RANSACK `10001140`/`10001210`/`10001270`;
  tacticlogic `100014E0` (`0x10001501 cmp eax,-1; mov [ebx+221A0h],eax; jnz`; `0x10001538 ReadFile; test eax,eax;
  jnz 0x10001549; 0x10001542 pop edi; xor eax,eax; retn 4` — без `CloseHandle`), `100015B0`, `10001610`
  (`0x10001640 malloc -> mov [esi+222B0h],eax; test; jz retn`; `0x1000165b malloc -> mov [esi+222B4h],eax;
  test; jz retn` — без `free(m_offsets)`); TARGET `100018C0`/`10001990`/`100019F0`; RANSACK
  `ref/rea/ida/RANSACK/asm/10001140.asm`/`10001210.asm`/`10001270.asm`. Дополнительно `reccmp-datacmp` 0 issues
  подтверждает совпадение глобалов/данных; фиксы не вносились.
- **Эффект:** утечка handle/памяти IDF при ошибках чтения/индексации; `CloseHandle(-1)` на неоткрытом IDF.
  Поведение сохранено как в `ref`.
- **Рекомендуемое действие:** расширить существующие записи #81/#222/#373 (или добавить отдельные) на
  RANSACK/tacticlogic/TARGET с адресами и путями; поведение сохранить.

### B07-F03 — MAJOR — tacticlogic — пропущены оригинальные баги `LoadShips` (разыменование `new PLAYER` до null-check) и `LoadNames` (запись без ограничения по capacity)

- **Файл/строки:** `sd1_source/tacticlogic/tacticlogic.cpp:468-470` и `:513-515`
  (`*shipSlot = new PLAYER; (*shipSlot)->SetTables(...); if (!*shipSlot) return 0;`);
  `:401-442` (`LoadNames`: `count = m_idf.m_recordCount` :413/:430, `g_goods[i]`/`g_items[j]` :419/:436
  без сравнения с `PLAYER_GOODS_CAPACITY`); `docs/original-engine-bugs.md` — записей про это нет
  (есть #315/#316 про AddLink/leaks, #47/#314/#317/#318).
- **Суть:** при неудачном `new PLAYER` (`operator new` возвращает 0 в `ref` при `test eax,eax; jz -> xor eax,eax`)
  код всё равно вызывает member `SetTables` через нулевой `this` (запись `m_goodsNames`/`m_itemNames`) до
  проверки `if (!*shipSlot)`. `LoadNames` копирует все `recordCount` записей `goods.idf`/`items.idf` в
  фиксированные `g_goods`/`g_items` без upper-bound; при большем IDF — OOB.
- **Доказательство (`ref`):** `ref/rea/ida/tacticlogic/asm/10002D70.asm` `0x10002dca call ??2; 0x10002dd2 test eax,eax;
  0x10002dd4 jz 0x10002ddf xor eax,eax; 0x10002ded mov [ebp+0],eax; 0x10002df0 call sub_10001AD0 (SetTables)`
  (ecx=eax=0); `0x10002df5 mov eax,[ebp+0]; 0x10002df8 test eax,eax; 0x10002dfa jz 0x10003131` — порядок
  сохранён в текущем коде; то же во втором цикле `0x10002f8f..0x10002fc3`.
  `ref/rea/ida/tacticlogic/asm/10002C30.asm`: `0x10002c6d mov edi,[ebp+98h]` (recordCount), `0x10002c81..0x10002cd1`
  цикл `inc ebx; add ecx,20h; cmp ebx,edi; jl` без сравнения с размером `g_goods`; текущая строка 100%.
- **Эффект:** crash при нехватке памяти в `LoadShips`; переполнение `g_goods`/`g_items` при IDF с числом строк
  больше `PLAYER_GOODS_CAPACITY`. Поведение в текущем коде сохранено.
- **Рекомендуемое действие:** добавить factual-записи в `docs/original-engine-bugs.md` с адресами
  `0x10002d70`/`0x10002c30`, evidence, эффектом и статусом «сохранено»; исходники не менять.

### B07-F04 — MAJOR — RANSACK — пропущена запись original-engine bug `WORLD_DATA::Load*` без capacity-проверок (класс #313, но RANSACK в #313 не указан)

- **Файл/строки:** `sd1_source/RANSACK/b_data.cpp:44-95` (`LoadShips`), `:91-117` (`LoadCannons`),
  `:119-139` (`LoadNations`), `:141-167` (`LoadOfficers`), `:169-195` (`LoadItems`), `:197-221` (`LoadSkills`),
  `:223-293` (`LoadIslands`); `docs/original-engine-bugs.md` #313 перечисляет `TOOLS_SHIPEDITOR`, `TARGET`,
  `FANTOMS`, но не RANSACK.
- **Суть:** все семь загрузчиков `WORLD_DATA` в RANSACK индексируют `m_ships/m_cannons/m_nations/m_officers/
  m_items/m_skills/m_islands` по `m_*Count`/локальному `index` без сравнения с вместимостью структур
  `COMMON_H/world_data.h`; `LoadOfficers` также делает `memset` записи до проверки `FindField`. Штатные IDF
  укладываются в лимиты, при модифицированных IDF — OOB-запись (включая перезапись `m_*Count`/следующих
  полей).
- **Доказательство (`ref`):** строки `WORLD_DATA::LoadShips` (`0x10004D30`), `LoadCannons` (`0x10005490`),
  `LoadNations` (`0x100057F0`), `LoadOfficers` (`0x10005970`), `LoadItems` (`0x10005CF0`), `LoadSkills`
  (`0x10005EC0`), `LoadIslands` (`0x10006100`) имеют `matching=1.0` в `reports/reccmp/RANSACK.json`;
  `ref/rea/ida/RANSACK/asm/10004D30.asm` `0x10004d69..0x10004da1` берёт `m_shipCount` и сразу считает
  `&m_ships[count]` (loop без сравнения с 64). Поведение в `b_data.cpp` совпадает с `ref`.
- **Эффект:** OOB-запись при oversized IDF, как у TARGET/TOOLS_SHIPEDITOR (#313); в штатных данных не
  проявляется. Поведение сохранено.
- **Рекомендуемое действие:** добавить RANSACK (адреса и `b_data.cpp`) в запись #313 либо отдельную запись;
  исходники не менять.

### B07-F05 — MAJOR — TARGET — пропущены оригинальные баги unchecked-указателей (`TARGET::Realize` `hitEntity`; `TARGET::UpdateGeometry` `GetCamera(0)`)

- **Файл/строки:** `sd1_source/TARGET/g_ui.cpp:228-229` (`GAME_ENTITY *hitEntity = ...GetEntity(hitId);
  TARGET_SYSTEMDATA *systemData = (TARGET_SYSTEMDATA *)hitEntity->m_owner;`),
  `sd1_source/TARGET/f_target.cpp:224-226` (`ENGINE_CAMERA_RECORD *view = (ENGINE_CAMERA_RECORD *)m_api->GetCamera(0);
  top = (float)view->m_rect.top;`); `docs/original-engine-bugs.md` — есть #358 (FindShip -1), #359
  (Init `GetGameConfig` null/endless loop), но этих двух нет (#360 — аналог для CAMERA_FOLLOW `Camera::Move`).
- **Суть:** `TARGET::Realize` после `TraceModel` при `hitFraction <= 1.0` вызывает `GetEntity(hitId)` и сразу
  читает `[eax+0x50]` (`m_owner`) без `test eax,eax`; `TARGET::UpdateGeometry` вызывает `m_api->GetCamera(0)`
  (в objdump-стиле виртуальный слот `+0x12C`) и сразу читает `[eax+0x30..0x3C]` (`m_rect`) без проверки.
- **Доказательство (`ref`):**
  - `ref/rea/ida/TARGET/asm/10004530.asm`: `0x10004bde call dword ptr [eax+0A0h]` (`GetEntity`),
    `0x10004be4 mov esi,[eax+50h]` (`hitEntity->m_owner`) — без `test eax,eax`; далее `0x10004be7 test esi,esi`
    проверяет уже `m_owner`.
  - `ref/rea/ida/TARGET/asm/10004030.asm`: `0x10004050 call dword ptr [eax+12Ch]` (`GetCamera`),
    `0x10004056 fild dword ptr [eax+34h]` — без `test eax,eax` (также читает `+0x30/+0x38/+0x3C`).
- **Эффект:** NULL-разыменование при протухшем/удалённом `hitId` или отсутствии камеры 0. Поведение в
  текущем коде сохранено.
- **Рекомендуемое действие:** добавить обе записи (или расширить #358/#360) в `docs/original-engine-bugs.md`
  с адресами `0x10004530`/`0x10004030` и evidence; исходники не менять.

### B07-F06 — MAJOR — TARGET — пропущен оригинальный баг destructor после failed `Init` (`m_api == NULL` / неинициализированный `m_path`)

- **Файл/строки:** `sd1_source/TARGET/h_misc.cpp:4-13` (`TARGET::~TARGET`: `m_api->SetWatcher(0, m_id, 0)` :9,
  `if (m_path) delete m_path;` :12), `sd1_source/TARGET/TARGET.h:149` (`LOCALIZED_PATH *m_path;`),
  `sd1_source/TARGET/f_target.cpp:36-45` (`Init` возвращает 0 при `api == NULL` после `m_api = api`, и при
  `GetService(...) == NULL`), `f_target.cpp:167` (`m_path = new LOCALIZED_PATH(...)` только позже).
- **Суть:** конструктор `TARGET` (в `CreateEntity` `0x10003630`) инициализирует только vptr и
  `m_font = -1`; поле `m_path` (`+0x1C70`) не инициализируется. При `Init(NULL)` `m_api` (`+0x158`) остаётся
  NULL, и деструктор разыменовывает его в `SetWatcher`; при раннем отказе `Init` (NULL service) удаляется
  неинициализированный `m_path`. Это тот же класс, что уже задокументированные #98 (VideoCamera), #112
  (FIRE1/Fakel2), #253 (INTRODUCTION_NEW), #386 (Fakels_Group), но для TARGET записи нет.
- **Доказательство (`ref`):**
  - `ref/rea/ida/TARGET/asm/10003630.asm`: `0x10003646 call sub_10001000` (базовый ctor `10001000.asm` zeroes
    только `+0x84..`, `+0x104..0x140`), `0x1000366c mov dword ptr [esi], off_1000D134;
    0x10003672 mov dword ptr [esi+1F98h],0FFFFFFFFh` — записи `+1C70` (`m_path`) нет.
  - `ref/rea/ida/TARGET/asm/10003850.asm`: `0x1000386b mov [ebx+158h],ecx; 0x10003871 jnz; 0x10003873 xor eax,eax;
    retn 4` (NULL api); `0x10003899 cmp eax,ebp; mov [ebx+15Ch],eax; 0x100038a1 jnz; 0x100038a3 xor eax,eax;
    retn 4` (NULL service); запись `[ebx+1C70h]` происходит только на `0x10003d3e`.
  - `ref/rea/ida/TARGET/asm/100037F0.asm`: `0x10003813 mov ecx,[esi+158h]; 0x1000381f mov eax,[ecx];
    0x10003823 call [eax+0F8h]` (без `test ecx,ecx`); `0x10003829 mov edi,[esi+1C70h]; test edi,edi;
    0x10003833..0x1000383b nullsub_1 + operator delete` (удаление мусорного указателя, если `m_path != 0`).
- **Эффект:** crash NULL в destructor при `Init(NULL)`; `delete` случайного указателя при `Init` с NULL
  service (и вызов `SetWatcher` с неинициализированным `m_id`/`m_api`). Поведение в текущем коде сохранено.
- **Рекомендуемое действие:** добавить factual-запись в `docs/original-engine-bugs.md` (адреса
  `0x10003630`/`0x10003850`/`0x100037F0`, evidence, эффект, статус «сохранено»); исходники не менять.

### B07-F07 — MINOR — RANSACK — устаревшие/противоречивые текущие значения в `notes/ransack.md` и ссылки в bug-doc

- **Файл/строки:** `notes/ransack.md:48-55` (`0x1552a`, Accuracy/Progress **99.82%**, perfect 193/196,
  datacmp **103**), `:235-248` (`ResolveApp` **82.85%**), `:182` (inventory `378 bodies`, `library=351`),
  `:177` («no `goto` … remains»), vs нижние актуальные секции `:2924-2947` (83.60%, 99.87%) и `:3038`
  (102 variables); `docs/original-engine-bugs.md:239` (`SetSize(60)`), `:837` (`RANSACK_entity.h:39`),
  `:1607` (`notes/RANSACK.md:72`).
- **Суть:** верхний блок «Measured state» и «Remaining residues» расходится с текущим отчётом и нижними
  секциями: report `RANSACK.json` даёт **99.873787%**, 194/196 exact, `ResolveApp` 0.835955 (83.60%),
  `RansackBlitBackground` 91.67%; `reccmp-datacmp` — **102 variables**, annotation — 102 GLOBAL + 609 STRING;
  `ref_inventory.build` сейчас даёт 374 тела (`module=1, library=347, unknown=26`) — 4 switch-table
  pseudo-body отфильтрованы; в `sd1_source/RANSACK/d_path.cpp:23-57` есть `goto fail`/`goto found`
  (`FindToken`), так что строка 177 неверна. В bug-doc: `docs/original-engine-bugs.md:239` называет
  `SetSize(60)`, а `e_2d.cpp:127,152` — `SetWidth(60)` (ref `call [eax+18h]`); `m_viewId` находится в
  `RANSACK_entity.h:19`, не `:39`; ссылка на notes — вероятно регистр `notes/ransack.md`.
- **Доказательство:** `reports/reccmp/RANSACK.json` (194×1.0 + 0.835955 + 0.916667 → 99.873787%),
  `reccmp-datacmp --target RANSACK` → `Variables: 102. Issues: 0`, подсчёт маркеров annotations, read-only
  `ref_inventory.build("RANSACK")` → `374/1/347/26`, `sd1_source/RANSACK/d_path.cpp:23-57`,
  `sd1_source/RANSACK/e_2d.cpp:127,152`, `sd1_source/RANSACK/RANSACK_entity.h:19`.
- **Рекомендуемое действие:** обновить верхние блоки notes под текущие значения (99.87%, 194/196,
  83.60%, 102 variables, inventory 374/347/26) и поправить три ссылки в `docs/original-engine-bugs.md`;
  исторические датированные секции можно оставить.

### B07-F08 — MINOR — tacticlogic — устаревшие имена классов и счётчики в `notes/tacticlogic.md`

- **Файл/строки:** `notes/tacticlogic.md:5,17,28` (`datacmp` **160 variables**, annotation **160 GLOBAL**),
  `:19` (vtable `TACTIC_SHIP_TIME`/`TACTIC_SHIP`), `:65-70` (`??0TACTIC_SHIP_TIME`/`??0TACTIC_SHIP`/
  `?SetTables@TACTIC_SHIP`/`?AddLink@TACTIC_SHIP`), `:92,113-121` (`TACTIC_SHIP_TIME`/`TACTIC_SHIP : Entity`).
- **Суть:** текущий `reccmp-datacmp` даёт **20 variables / 0 issues**, annotation содержит **20 GLOBAL +
  140 STRING** (не 160 GLOBAL), а исходники/каталог/PDB используют канонические `GAME_DATE`/`PLAYER`:
  `ship.cpp` определяет `GAME_DATE::GAME_DATE`/`PLAYER::PLAYER`/`PLAYER::SetTables`/`PLAYER::AddLink`;
  `reccmp/annotations/tacticlogic.cpp` — `??0GAME_DATE@@QAE@XZ`, `??_GGAME_DATE@@UAEPAXI@Z`,
  `??0PLAYER@@QAE@XZ`, `??_EPLAYER@@UAEPAXI@Z`, `?SetTables@PLAYER@@QAEXPAX0@Z`, `?AddLink@PLAYER@@QAEHPAV1@@Z`;
  vtables в отчёте — `GAME_DATE` и `PLAYER` (5/5 100%). Нижняя строка notes `:237` уже говорит 20 variables.
- **Доказательство:** вывод `reccmp-datacmp.exe --target tacticlogic --all --verbose` (`Variables: 20.
  Issues: 0`), подсчёт `^// GLOBAL:` = 20 и `^// STRING:` = 140 в `reccmp/annotations/tacticlogic.cpp`,
  `reports/reccmp/tacticlogic.json` vtable rows, `sd1_source/tacticlogic/ship.cpp:5-103`.
- **Рекомендуемое действие:** обновить notes: `160 variables/160 GLOBAL` → `20 variables` и
  `20 GLOBAL + 140 STRING`; заменить `TACTIC_SHIP_TIME`/`TACTIC_SHIP` на `GAME_DATE`/`PLAYER` в function map
  и layout (оставив упоминание исторического переименования, если нужно).

### B07-F09 — MINOR — TARGET — устаревшие счётчики и имя класса `TARGET_PATH` в `notes/target.md`

- **Файл/строки:** `notes/target.md:6,16,33,38,41` (`datacmp` **13 variables**, **13 GLOBAL**, **193 STRING**),
  `:79,81,110,115,120,134,165,195` (`TARGET_PATH::ResolveIni` / `TARGET_PATH::TARGET_PATH`).
- **Суть:** фактический `reccmp-datacmp` — **14 variables / 0 issues**, annotation — **14 GLOBAL + 192
  STRING**; нижняя строка notes `:365` уже указывает 14 variables. В отчёте/каталоге/PDB класс называется
  `LOCALIZED_PATH`: `reports/reccmp/TARGET.json` строка `0x10001600 LOCALIZED_PATH::ResolveIni`, символ
  `?ResolveIni@LOCALIZED_PATH@@QAEXPAD@Z`; `TARGET_PATH` в текущем коде/PDB отсутствует.
- **Доказательство:** `reccmp-datacmp --target TARGET --all --verbose` (`Variables: 14. Issues: 0`),
  подсчёт маркеров `reccmp/annotations/TARGET.cpp` (14 GLOBAL, 192 STRING), `reports/reccmp/TARGET.json`
  (`0x10001600 LOCALIZED_PATH::ResolveIni`), `sd1_source/TARGET/b_path.cpp` (`LOCALIZED_PATH::ResolveIni`).
- **Рекомендуемое действие:** обновить notes: 13→14 variables/GLOBAL, 193→192 STRING; переименовать
  `TARGET_PATH` в `LOCALIZED_PATH` в function map и residue-секциях.

### B07-F10 — MINOR — RANSACK, TARGET — dead-path локальные переменные и `goto found`/`fail` в `RansackFindToken`/`FindMarker` не оформлены как исключение style-audit (rules 2/5)

- **Файл/строки:**
  - `sd1_source/RANSACK/d_path.cpp:21,32,56` (`int spilledLength;` присваивается только внутри
    `if (textLength > 0)` :32, читается только в `if (spilledLength == 0)` :56 уже после безусловного
    `goto fail` :54; ветка недостижима); `:23,26,40,46,54,57` `goto fail`/`goto found`;
  - `sd1_source/TARGET/b_path.cpp:18,29,53` (`remainingLength` — та же dead-path конструкция;
    `:20,23,37,43,51,54` `goto fail`/`goto found`).
- **Суть:** обе функции используют не только `goto fail` (error-exit), но и `goto found` (успешный выход
  поиска — не cleanup/error-exit), а также dead-path переменную, единственная цель которой — развести
  проверки длины для VC6 (это прямо сказано в `notes/ransack.md:2594,2880-2881` и
  `notes/target.md:67-69`: «reference-idiom dead-path local»). AGENTS rule 2 запрещает dead/dummy переменные
  ради кодогенерации, rule 5 ограничивает `goto` cleanup/error-exit; `docs/style-rules-audit.md` §8.18/§8.21
  перечисляют только другие исключения (`x2/y2/x1`, `f2`, `TARGET_MATRIX::m`), а scanner эти goto/dead-local
  не помечает (`rule 2 candidate=0`, goto `likely_exempt`). Тот же idiom встречается в других модулях
  (`CORE/c_idf.cpp:58-93`, `ABORDAGE_LOADER/d_path.cpp:16-51`, `ISLAND/b_path.cpp:19-54`, `FORT_CANNON/c_path.cpp:19-54`).
- **Доказательство:** код и номера строк выше; `ref/rea/ida/RANSACK/asm/1000BA60.asm` /
  `ref/rea/ida/TARGET/asm/10001450.asm` (обе строки 100%); `style_rules_scan` rule 2 = 0, rule 5 = 15/11
  `likely_exempt`; в §8.18/§8.21 таких исключений нет.
- **Эффект:** поведение не меняется (dead-path ветка недостижима; goto-структура компилируется в ref-подобный
  CFG), но это подтверждённый style-артефакт без записи в style-audit и с риском для будущих проверок
  rule 2/5. Не хак ради очков в смысле подмены семантики, но требует явного оформления/проверки.
- **Рекомендуемое действие:** либо задокументировать общий `FindToken/FindMarker` idiom и оба dead-path
  локаля как явное исключение rule 2/5 в `docs/style-rules-audit.md` §8.18/§8.21 (с ref-доказательством
  необходимости), либо попытаться получить чистую структуру без dead-path/`goto found` (с пересборкой и
  замером — вне read-only ревью).

### B07-N01 — NOTE — RANSACK, tacticlogic, TARGET — покрытие CRT-каталога и `gap-unexplained` не равны буквальным нулям, но не относятся к коду игры

- **Файлы/строки:** `reccmp/annotations/{RANSACK,tacticlogic,TARGET}.cpp`; `docs/unmarked-debt.md:8-24`;
  `reports/reccmp/*_full.json`; выводы `blindspots.py`/`structure_audit.py`.
- **Суть:** `blindspots`: RANSACK gap=0/blind=0; tacticlogic gap=3 (0 non-padding)/blind=137 (22851 B);
  TARGET gap=2 (0 non-padding)/blind=0. `structure_audit`: у tacticlogic/TARGET module range чист
  (у TARGET документирован 1-байтовый table edge `0x10004fcf`; у RANSACK — 2 таких edge). Полные отчёты
  содержат меньше LIBRARY-строк, чем LIBRARY-маркеров: RANSACK 177 маркеров / 142 library row (35
  отсутствуют в PDB/full), TARGET 171 / 135 (36 отсутствуют); tacticlogic 24 маркера = 24 library row,
  но 137 inventory-library тел не размечены (как у TOUCH 20/117, MAP 414/565, STATUS 445/657, FANTOMS
  58/208). Это CRT closure/конвенция, а не пропущенный module code; `--nolib`/`Implemented` не затронуты.
- **Доказательство:** выводы `blindspots.py --module ...`, `structure_audit.py --module ...`,
  подсчёт маркеров annotations vs type-строк `*_full.json`, `ref_inventory --check-catalogue` (missing
  module bodies = 0 у всех трёх).
- **Рекомендуемое действие:** не блокер; при желании уточнить формулировку `docs/unmarked-debt.md`
  («все реальные функции» → «все module bodies + выбранные CRT-маркеры») или отметить CRT-closure в notes,
  чтобы ожидания `gap-unexplained: 0`/«every function marked» не расходились с фактическими выводами.

### Непроверенные подозрения

Нет. Все перечисленные находки подтверждены текущим кодом, `ref/rea/ida/*/asm/*.asm` и отчётами/живыми
read-only утилитами. Проверенные и отклонённые гипотезы:
- `TARGET::Realize` fall-through в `switch (glassLevel)` (`g_ui.cpp:255-292,309-346`) — не reconstruction-ошибка:
  это накопительное построение строк уровней стекла, совпадает с ref-раскладкой (TARGET::Realize 83.62%,
  все `sprintf`/`case` присутствуют); в bug-doc не требуется.
- `RansackPath::ResolveApp` отсутствие `return` на normal path — оригинальный баг #37, запись есть,
  поведение сохранено (проверено по `1000BDB0.asm`).
- `TACTICLOGIC::LoadShips` `if ((int)shipSlot > (int)g_allShips)` — сравнение указателей через `int`,
  совпадает с ref (`10002D70.asm` `cmp ebp, offset dword_1000ED20` + `jle`) и с #315; отдельная запись
  не требуется сверх уже имеющихся.
- `TARGET.h:64 TARGET_MATRIX::m[16]`, `tacticlogic.h:69 f2`, `RANSACK b_layout.cpp:9-11`
  (`x2`/`y2`/`x1`) — исключения §8.18/§8.20/§8.21 проверены по PDB/vtable/ref asm; обоснованы.
- `RansackFont::BlendSurfaces` (`AGENTS.md`/`style-rules-audit`), фактически `FONT::BlendSurfaces`
  (`f_font.cpp:149`, symbol `?BlendSurfaces@FONT@@QAEXHH@Z`, ref `0x1000d090`) — scanner сопоставляет
  allowlist `RansackFont::BlendSurfaces (`FONT::BlendSurfaces`)`; расширения allowlist нет. Это только
  именование (как `MenuFont`/`FONT` в B03); не считается новым нарушением.

## 4. Проверено и чисто

### Общее для пачки

- **Метрики/приёмка:** метрики сняты из `reports/reccmp/{RANSACK,tacticlogic,TARGET}.json`, пересчитаны
  по строкам `type=1` (RANSACK 196/196 99.873787%; tacticlogic 38/38 99.732766%; TARGET 56/56 99.499704%),
  сверены с `*_full.json` source-сниппетами и notes; `datacmp`/`vtable`/`verexp`/`annotations_lint` —
  живые read-only прогоны (см. §2). `reports/reccmp/index.html` присутствует, содержит три цели.
- **Жёсткие правила (все файлы `sd1_source/<T>/*.{cpp,h}`):** нет `//`/`/*` комментариев, нет
  `__FILE__`/`__LINE__`, нет NUL/не-ASCII, все файлы ASCII и CRLF (проверено байтово), нет байтовых патчей
  (git status tracked-файлы чист). `__asm`/intrinsics только в RANSACK: `f_font.cpp:149-280`
  (`FONT::BlendSurfaces`, ref-цикл `setz cl; neg cx; mov ch,al; ...`) и `i_entity.cpp:264-270` (`rdtsc` в
  `RansackEntity::Realize`) — оба в allowlist AGENTS rule 4; в tacticlogic/TARGET asm/intrinsics нет.
- **Стиль:** `style_rules_scan --include-exempt` по всем трём: rule 1=0, rule 2=0 (но см. F10 про
  dead-path locals), rule 3=0, rule 4 только 2 approved RANSACK, rule 7=0, rule 8 candidate=0 (остальные
  `likely_exempt` layout/scratch), rule 6 candidates = только документированные исключения (RANSACK 3,
  tacticlogic 2, TARGET 1). Raw pointer arithmetic/cast chains/volatile/dummy не найдены; `reinterpret_cast`
  в RANSACK — типизированные interface/descriptor/message views; `RANSACK_path.h` overloads — тонкие
  `GetRectKey/GetIntList` обёртки. `TARGET_PATH`/`RansackEntity` нет дублирующих view-структур; `PLAYER`
  shared `PLAYER_PROFILE`/`PLAYER_SHIP` используется в RANSACK (`RANSACK_trans.h` `TransferShipPlayer`
  в `k_trans.cpp`), `GAME_GOODS` в `RANSACK_trans.h`, `GAME_DATE`/`PLAYER` в tacticlogic, `GAME_ENTITY`/
  `GAME_SHIP`/`ENGINE_CAMERA_RECORD` в TARGET — reconstruction-артефактов (`RANSACK_TRANSFER_*_OVERLAY`
  удалены) не обнаружено.
- **Исключения style-audit:** RANSACK `b_layout.cpp:9-11` — сверено с `10002980.asm` (4 stack slot,
  читается только `var_40` = `entryId`); tacticlogic `f2` — `?f2@TACTICLOGIC@@UAEKK@Z` и vtable
  `0x1000a11c`; TARGET `TARGET_MATRIX::m[16]` — `GAME_MATRIX::m` layout, `g_ui.cpp:137-138`; обоснованы.
- **Оригинальные баги, уже записанные и сохранённые:** RANSACK #13/#14/#37/#44/#61/#65/#85/#245/#246
  проверены выборочно по исходникам и ref asm (например `AttachEditBoxButtons` `e_2d.cpp:112-152` —
  `up/down` null deref; `ResolveApp` missing return; `RansackLoadImage` `strcpy` без clamp;
  `g_uifw.cpp:5-40` uninitialized `centerX/Y`; `RansackWindowButtonNotify` без return). tacticlogic
  #47/#314/#315/#316/#317/#318 — `StartBattle` `m_worldStateHandle`/`m_playerContext`/`m_overlayService`/
  `GetGameConfig`; `LoadShips` AddLink/leaks/counters; `ShowResult` `messages[index]` без проверки; всё
  сохранено. TARGET #313/#358/#359 — `e_loaders.cpp` без bound, `FindShip` -1 индекс, `info->language`/
  infinite goods loop; сохранено.
- **Аннотации/данные:** RANSACK 195 FUNCTION + авто entry = 196 строк, 10 VTABLE, 102 GLOBAL, 609 STRING;
  tacticlogic 38 FUNCTION, 24 LIBRARY, 5 VTABLE, 20 GLOBAL, 140 STRING; TARGET 56 FUNCTION, 171 LIBRARY,
  4 VTABLE, 14 GLOBAL, 192 STRING. `annotations_lint.py --strict` exit 0; PDB-имена/folded survivors
  RANSACK (`0x10001680 ?Noop`, `0x10002180 ?Realize@Entity`, `0x1000a7a0 ??1RansackPath`; `/Gy` для
  `d_path/e_2d/e_editbox/k_trans`), tacticlogic (`?ProcessMessage@Entity`, `?Realize@Entity`, `??0GAME_DATE`,
  `??0PLAYER`, `$E4`/`$E2`), TARGET (`?Init@Entity`, `??0GAME_ENTITY`, `??0IDF`, `??_G*` и 4 vtable)
  соответствуют каталогу/отчёту; vtable 10/10, 5/5, 4/4 100%; data `datacmp` 102/20/14 vars, 0 issues.
- **Структурный аудит:** `blindspots`/`structure_audit` прогнаны по всем трём; module-range спаны
  соответствуют notes (padding/table edges), `structure_only_strong: 0`, Ghidra-only 0; see N1 про CRT.

### Покрытие чтения (честно)

- **RANSACK:** прочитаны все заголовки (`RANSACK*.h`) и ключевые источники целиком/крупными блоками:
  `a_idf.cpp`, `b_layout.cpp`, `b_data.cpp` (LoadShips..LoadIslands, Find/CheckAll), `d_path.cpp` (все
  методы), `e_2d.cpp` (весь до `RansackClipScreenRects` и `RansackBlitBackground`/load/split), `f_font.cpp`
  (`FONT` ctor/dtor/GetFont/BlendSurfaces/ClipBlit/DrawText), `i_entity.cpp` (ctor/dtor/Init/Execute/
  Realize/ProcessMessage), `c_win.cpp` (`RansackWindowButtonNotify`/`EditNotify`), `g_uifw.cpp`
  (`RansackLayoutPositions`), `k_trans.cpp` (проверены вызовы/строки), `RANSACK_trans.h`/`RANSACK_ship.h`.
  Сверено с `ref/rea/ida/RANSACK/asm/`: `1000BDB0` (ResolveApp, полностью/выборка diff), `1000E160`
  (BlitBackground полностью), `10002340` (dtor), `10002410` (Init/config), `10002980` (b_layout),
  `1000C9B0` (AttachEditBoxButtons), `10001140`/`10001210`/`10001270` (IDF), `10004D30` (LoadShips).
  Не строились все 196 функций построчно; 100% строки выборочно (как выше) и по diff-отчёту.
- **tacticlogic:** прочитаны все 5 `.cpp` (+ `tacticlogic.h`) целиком: `tacticlogic.cpp` (ShowResult/
  Execute/Realize/ProcessMessage/StartBattle/LoadNames/LoadShips), `idf.cpp`, `ship.cpp`, `widgets.cpp`,
  `data.cpp`. Сверено с ref asm: `10002D70` (LoadShips, весь), `10002C30` (LoadNames начало), `100014E0`/
  `10001610` (IDF Open/LoadIndex), `10002880`/`10002970` (StartBattle config, по notes #318). Остальные
  37 строк — 100% и проверены выборочно по notes/каталогу/vtable; все строки ниже 100% разобраны.
- **TARGET:** прочитаны все 8 `.cpp` и заголовки (`TARGET.h`, `TARGET_strings.h`): `a_base.cpp`, `b_path.cpp`,
  `c_idf.cpp`, `d_strings.cpp`, `e_loaders.cpp`, `f_target.cpp`, `g_ui.cpp`, `h_misc.cpp`. Сверено с ref asm:
  `10001000` (base ctor), `10003630` (CreateEntity), `100037F0` (dtor), `10003850` (Init начало/config),
  `10004030` (UpdateGeometry начало), `10004530` (Realize hit/switch/section), `10001600` (ResolveIni diff).
  Все 3 строки ниже 100% разобраны по diff; 100% строки выборочно.
- **Не запускалось:** пересборка/линковка/VC6; `reccmp-reccmp --nolib` повторно не запускался (отчёты
  актуальны по timestamp и source-сниппетам; метрики пересчитаны из JSON). `reccmp-datacmp/vtable/verexp`
  и `annotations_lint --strict`, `style_rules_scan`, `blindspots`, `structure_audit` запускались read-only.
  `ref_inventory --check-catalogue` выполнен через Python API без записи inventory-JSON.
- **Ограничения:** заметки/каталог LIBRARY для CRT-тел проверялись выборочно (полный перечень 137/35/36
  CRT-строк не сопоставлялся с PDB поимённо; `--nolib` их исключает). `ref` pseudocode Ghidra не
  использовался, кроме asm/notes; sibling-дерево PotC не открывалось. Не проверена инструментально
  необходимость dead-path локальных переменных/`goto` (F10) в изоляции без пересборки.

## 5. Открытые вопросы

1. **RANSACK/tacticlogic/TARGET:** добавить в `docs/original-engine-bugs.md` пропущенные записи
   F01–F06 (или расширить уже существующие однотипные записи #81/#222/#313/#360) — решение владельца,
   исходники не менялись.
2. **RANSACK/TARGET:** оформить dead-path `spilledLength`/`remainingLength` и `goto found/fail` как
   общее исключение §8 (свидетельство в notes уже есть) либо пересобрать/замерить чистый structured
   вариант (F10).
3. **Документация:** обновить устаревшие верхние блоки `notes/ransack.md`, `notes/tacticlogic.md`,
   `notes/target.md` и ссылки bug-doc (F07–F09); при желании уточнить N1 в `docs/unmarked-debt.md`/notes.
