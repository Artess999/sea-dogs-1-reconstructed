# Ревью декомпиляции — пачка B06-MAP

- **Дата:** 2027-01-01
- **SHA HEAD:** `901cec5fb5e5c0b6683d63331b333452833a8763` (`docs: close AGENTS section 1-8 style audit`)
- **Состав пачки:** `MAP`, `Marker`, `Make_Light`, `MODEL` (B06 по `docs/decompilation-review.md` §4)
- **Режим:** read-only, без пересборки/линковки. В `git status --porcelain` до и после ревью только ранее
  существовавший untracked `docs/decompilation-review.md` и `reviews/`; tracked-файлы, `sd1_source/`,
  `notes/`, `docs/`, `reccmp/`, `tools/` и git-индекс не изменялись. Единственный созданный файл —
  `reviews/B06-MAP.md`. `ref_inventory.py --check-catalogue` штатно перезаписал git-игнорируемые
  `reports/inventory/{MAP,Marker,Make_Light,MODEL}.json` (см. «Ограничения»).

## 1. Сводка по модулям

| Модуль | Accuracy / Progress | Implemented / function_count | Вердикт | Находки (B/M/m/N) | Кратко |
|---|---:|---:|---|---:|---|
| `MAP` | **99.893722% / 99.893722%** | **199 / 199** | **FINDINGS** | 0 / 5 / 1 / 1 | 195/199 строк точные; 4 строки ниже 100% (`MapSailAndEvent` 99.14%, `ProcessButtonYes` 92.62%, `ButtonCallback` 95.43%, `MapBlitBackground` 91.67%) — доказанные compiler/source-shape остатки, вызовы и ветви сохранены. Typed cursor формы, hard rules, asm и callbacks-исключения чисты; главные находки — пропущенные записи об оригинальных багах (IDF, FONT/ctor, loader bounds), недокументированные write-only locals (rule 2) и устаревшая текущая сводка в `notes/map.md`. |
| `Marker` | **100.00% / 100.00%** | **21 / 21** | **CLOSED** (с MINOR-замечанием к notes) | 0 / 0 / 1 / 0 | Все 21 строки raw 100%, 3/3 vtable, 1/1 переменная `datacmp` (`g_texture=-1`), `verexp` пуст; `blindspots`/`structure_audit` чистые в module range; `__asm`/intrinsics нет (локальный `#pragma optimize("w")` документирован). Оригинальные баги #120 и #387 сохранены. Замечание только к устаревшим folded-именам в `notes/marker.md`. |
| `Make_Light` | **100.00% / 100.00%** | **15 / 15** | **CLOSED** (с MINOR-замечанием к notes) | 0 / 0 / 1 / 0 | Все 15 строк raw 100%, 3/3 vtable, 1/1 `datacmp` (`g_eventData=0`), `verexp` пуст; `blindspots` gap-unexplained 0, `structure_audit` module range чист; style scan candidate=0; баги #331–#333 сохранены. Замечание — устаревшие имена `MAKE_LIGHT_BASE`/`Set6`/`f4` в `notes/make_light.md`. |
| `MODEL` | **100.00% / 100.00%** | **15 / 15** | **CLOSED** (с MINOR-замечанием к notes) | 0 / 0 / 1 / 0 | Все 15 строк raw 100%, 3/3 vtable, `datacmp` 0 переменных / 0 issues, `verexp` пуст; `blindspots` gap-unexplained 0, `structure_audit` module range чист; style scan total=0; баг #152 сохранён. Замечание — устаревшие имена `MODEL_BASE`/`m_targetId` в `notes/model.md`. |

Итог по пачке: **0 BLOCKER / 5 MAJOR / 4 MINOR / 1 NOTE**.

## 2. Метрики из `reports/reccmp/*.json` и строки ниже 100%

Отчёты актуальны относительно исходников и PDB: MAP report `2027-01-01 13:48:23` (source max mtime
`13:41:51`, PDB `13:45:54`); Marker/MODEL report `13:33:13/19` (source `11:57:04`, PDB
`13:29:46/55`); Make_Light report `16:51:12` (source `16:38:40`, PDB `16:39:37`). Встроенные в
`MAP.json` source-сниппеты 4 строк ниже 100% побайтно (после нормализации EOL) совпадают с текущими
файлами; иных source-сниппетов в canonical-отчётах этих модулей нет.

### MAP (`reports/reccmp/MAP.json`)

- `function_count` = 199; Implemented 199/199; Accuracy = Progress = **99.893721702%** (сумма
  matching 198.788506188 / 199); точных строк 195/199; vtable-строк 9/9 (все `matching=1.0`).
- `reccmp-datacmp --all --verbose`: **197 variables, 0 issues** (exit 0).
- `reccmp-verexp`: пусто (exit 0). `reccmp-vtable`: **9/9, 100% match**.
  `annotations_lint.py --strict`: clean (exit 0).
- `style_rules_scan --module MAP --include-exempt`: candidate=20 (rule 6: 20 — 10 `placeholder_name`
  `Temp` + 10 `single_letter_name` `b`/`e`), likely_exempt=227, approved_exception=1
  (`MAP_FONT::BlendSurfaces`), rule 1/2/3/5/7/8 candidate=0. Все 20 candidates совпадают с
  исключениями `docs/style-rules-audit.md` §8.4 (строки `MAP.h:229-234`, `10_cmainmap5.cpp:337,430,469,515,562`;
  обоснование reference trace strings `0_data.cpp:51-56` проверено).
- `ref_inventory --check-catalogue reccmp/annotations/MAP.cpp`: 565 bodies (180 module, 220 library,
  165 unknown), module bodies 180, marked 414; missing module body нет. `docs/unmarked-debt.md`
  пуст. (В `notes/map.md:2064` ещё старое 567/180/220/167 — см. B06-F05.)

| Адрес | Функция | Match | Объяснение в notes | Проверка |
|---|---|---:|---|---|
| `0x10005640` | `CMainMap::MapSailAndEvent` | 99.137931% | `notes/map.md:2830-2896` (3 diff-блока: shared zero в `edi` vs `eax`, `push edi` vs `push 0`, смещения 3 переходов на 1 байт) | Сниппет отчёта совпадает с `10_cmainmap6.cpp:132-395`; diff отчёта содержит только перечисленные 3 блока; все 928 инструкций тела и вызовы/ветви совпадают. |
| `0x10008d30` | `CMainMap::ProcessButtonYes` | 92.617450% | `notes/map.md:52-75` (frame `0x14` vs `0x10`, dead `wait; mov [ebp-0x14],edi`, смещения catch/jump-table) | Сниппет совпадает с `10_cmainmap5.cpp:236-303`; diff отчёта — prologue/fwait+dead slot, сдвиг catch-слотов и jump-table offsets; вызовы/ветви/обработчики совпадают. |
| `0x10008fe0` | `CMainMap::ButtonCallback` | 95.428571% | `notes/map.md:102-141` (frame `0x34` vs `0x28`, три неиспользуемых слота; прочее совпадает) | Сниппет совпадает с `10_cmainmap5.cpp:337-428`; diff отчёта — только `sub esp`, три сдвига слотов `scrollStep`/catch и смещения; логика/вызовы/ветви все на месте. |
| `0x10010950` | `MapBlitBackground` | 91.666667% | `notes/map.md:35-50,628-669` (4 инструкции entry-save/load schedule, 44/48) | Сниппет совпадает с `6_2dhelpers.cpp:36-51`; diff отчёта — только перемещение `mov ebx/edi` к entry и `mov eax,[ecx]`; 48 инструкций, семантика идентична. |

Текущие 4 строки ниже 100% описаны в `notes/map.md` (в разных датированных секциях), но верхняя
«финальная» сводка и таблица «Remaining residues» в notes устарели — см. B06-F05.

### Marker (`reports/reccmp/Marker.json`)

- `function_count` = 21; Implemented 21/21; Accuracy = Progress = **100.00%**; 21/21 строк exact;
  vtable 3/3 (100%).
- `datacmp`: **1 variable, 0 issues** (`g_texture` MATCH, `-1`); `verexp` пуст (exit 0);
  `annotations_lint --strict`: clean (exit 0).
- `style_rules_scan --module Marker --include-exempt`: total=0 (candidate=0, likely_exempt=0,
  approved_exception=0). Строк ниже 100% нет.

### Make_Light (`reports/reccmp/Make_Light.json`)

- `function_count` = 15; Implemented 15/15; Accuracy = Progress = **100.00%**; 15/15 exact;
  vtable 3/3 (100%).
- `datacmp`: **1 variable, 0 issues** (`g_eventData` MATCH, `0`); `verexp` пуст (exit 0);
  `annotations_lint --strict`: clean (exit 0).
- `style_rules_scan --module Make_Light --include-exempt`: candidate=0, likely_exempt=5 (rule 6:
  3 цикла `i`; rule 8: 2 layout `pad_*`), approved_exception=0; §8.73 (SM-09) подтверждает
  единственное исправление `Make_Light.cpp:64` `sizeof("lm")`. Строк ниже 100% нет.

### MODEL (`reports/reccmp/MODEL.json`)

- `function_count` = 15; Implemented 15/15; Accuracy = Progress = **100.00%**; 15/15 exact;
  vtable 3/3 (100%).
- `datacmp`: **0 variables, 0 issues**; `verexp` пуст (exit 0); `annotations_lint --strict`:
  clean (exit 0).
- `style_rules_scan --module MODEL --include-exempt`: total=0. Строк ниже 100% нет.

## 3. Подтверждённые находки

### B06-F01 — MAJOR — MAP — пропущены записи об оригинальных багах `IDF` (leaks, negative index, cache hit, `CloseHandle(-1)`)

- **Файл/строки:** `sd1_source/MAP/8_idf_world.cpp:20-33` (`~IDF`), `:35-58` (`Open`), `:60-84`
  (`LoadIndex`), `:86-125` (`LoadRecord`); `sd1_source/MAP/10_cmainmap1.cpp:7-20` (`IDF::Close`).
- **Суть:** исходник и `ref` сохраняют набор дефектов, но в `docs/original-engine-bugs.md` они
  записаны только для других копий IDF (`ENGINE` #81, `CANNON` #170, `twn_fontoms` #200,
  `SQUAD_CONTROL` #222, `NAVIGATOR` #344, `FANTOMS` #373; отдельные находки B02/B04/B07); для MAP
  записи нет.
  - `Open`: при сбое `ReadFile` (`:45-46`) и `LoadIndex` (`:47-48`) возвращает 0 без
    `CloseHandle` и освобождения массивов; повторный `Open` перезаписывает `m_hFile` без закрытия.
  - `LoadIndex`: при сбое второго `malloc` (`:69-71`) возвращает 0, оставляя `m_offsets`.
  - `LoadRecord`: проверяет только `recordIndex >= m_recordCount` (`:90`), отрицательный индекс
    проходит в `m_offsets[recordIndex]` (`:106`); ветка кэша (`:96-104`) копирует поля, но не
    обновляет `m_currentRecord`.
  - `~IDF`/`Close`: `if (m_hFile) CloseHandle(m_hFile)` — после неудачного `Open`
    `m_hFile == INVALID_HANDLE_VALUE == -1` (не 0), поэтому вызывается `CloseHandle(-1)`.
- **Доказательство:** `ref/rea/ida/MAP/asm/10001190.asm` — ранние выходы `0x100011bc`, `0x100011f2`,
  `0x10001204` без `CloseHandle`; `100012C0.asm` — ранние выходы `0x10001302`/`0x1000131d` без
  очистки; `10001390.asm` — только `0x100013af..0x100013bd cmp esi,[ebx+8]; jl`, при cache-hit
  `0x10001433` запись в `+0x221A4` (`m_currentRecord`) отсутствует; `10001120.asm`/`10001260.asm` —
  `cmp eax,edi; jz` и `CloseHandle` без проверки `INVALID_HANDLE_VALUE`. Все строки `IDF::*` в
  `MAP.json` — `matching=1.0` (поведение сохранено).
- **Рекомендуемое действие:** добавить в `docs/original-engine-bugs.md` запись для MAP (или
  расширить общую запись об IDF-копиях) с этими строками/asm-адресами и статусом «сохранено».

### B06-F02 — MAJOR — MAP — пропущены записи об оригинальных багах `FONT`: ctor/dtor и out-of-range glyph slot

- **Файл/строки:** `sd1_source/MAP/4_font.cpp:21-43` (`FONT::FONT`), `:45-53` (`FONT::~FONT`),
  `:55-110` (`FONT::GetFont`, цикл `:98-105`); `sd1_source/COMMON_H/font.h:9,38,48-51,91`.
- **Суть:**
  - Конструктор `FONT::FONT`: `m_api2d = (API2D *)m_api->GetService(m_api->GetLayerId(), 1);`
    (`:25`) разыменовывает `m_api` до проверки `if (m_api && m_api2d)` (`:26`). При `api == 0`
    происходит падение до guard; при `GetService == 0` ветка `else` (`:39-42`) не инициализирует
    `m_path`, `m_surface`, `m_hdc`, `m_tail.m_fontCount`, `m_scale`, `m_hasAvg`, после чего
    деструктор (`:45-53`) читает мусорный `m_tail.m_fontCount`, вызывает
    `m_api2d->ReleaseSpriteDC(...)` (NULL) и `delete` мусорного `m_path`.
  - `GetFont`: цикл `for (int ch = 0; ch < 256; ++ch)` (`:98`) пишет
    `m_fonts[index].glyphs[ch].cx` (`:102`) при `FONT_GLYPH_COUNT == 251` (`font.h:9`): слоты
    251..255 пишут за пределы объявленного массива `glyphs[251]` — в wrap-область следующей
    `FONT_ENTRY` (а для последнего шрифта — в `FONT_TAIL`, включая `m_lastGlyphWidth`). Кроме того,
    `m_tail.m_fontCount` инкрементируется (`:109`) и индексируется `m_fonts[index]` (`:76-85`) без
    проверки `< FONT_CAPACITY` (`font.h:11` = 196).
- **Доказательство:** `ref/rea/ida/MAP/asm/1000FC50.asm`: `0x1000fc73 mov edi,[ecx]` (deref до
  `0x1000fc8d cmp ecx,ebx`), error-путь `0x1000fd20..0x1000fd33` не пишет поля; `1000FD40.asm` —
  `mov eax,[esi+9FD68h]; test; jle`, затем безусловные вызовы `[edx+30h]`/`[edx+20h]` через
  `m_api2d` и `delete m_path` без null-проверок; `1000FDC0.asm` — цикл
  `0x1000ff8f..0x1000ffca` с `cmp eax,100h` (256 итераций), фиксированный stride `0xD0C`
  (`1000FD40.asm` `add ebx,0D0Ch`), проверки `<196`/`m_fontCount` отсутствуют. Тот же класс
  ctor/dtor-дефекта уже описан для `WSPOPUP_FONT` в #264, а 256-итерационный цикл назван
  «pre-existing out-of-range glyph slot quirk» в `docs/style-rules-audit.md:1395`, но отдельной
  записи в `docs/original-engine-bugs.md` для MAP/FONT нет.
- **Рекомендуемое действие:** добавить запись (можно общую для копий FONT в MAP/TOWN/RANSACK/MENU/
  INTRODUCTION_NEW) в `docs/original-engine-bugs.md` с ctor/dtor и glyph-overflow evidence; поведение
  сохранить. `4_font.cpp` при этом не требует изменения кода.

### B06-F03 — MAJOR — MAP — пропущены записи об оригинальных багах загрузчиков без проверки вместимости

- **Файл/строки:** `sd1_source/MAP/10_cmainmap1.cpp:365-435` (`CMainMap::LoadIslands`),
  `:449-466` (`CMainMap::LoadAnchors`); `sd1_source/MAP/8b_worlddata.cpp:33-245`
  (`WORLD_DATA::Load*`); `sd1_source/MAP/MAP.h:53,55,239-240,248`; `COMMON_H/world_data.h:7-14,46-63`.
- **Суть:**
  - `LoadIslands`: `while (true)` с `position` без проверки `< MAP_ISLAND_CAPACITY` (64) пишет
    `m_islands[position]` (`:387-430`) и `m_visibleIslands[m_visibleIslandCount]` (`:412-414`) без
    верхней границы; заодно `strcpy` из `FindField("class"/"town")` (`:396-397`) не проверяет NULL
    поля. На IDF с >64 записями или >64 активными островами — перезапись соседних полей `CMainMap`.
  - `LoadAnchors`: `sscanf(..., "%d", &m_anchorCount)` (`:455`) читает `numanchors` из INI без
    ограничения, затем цикл `anchorReadIndex < m_anchorCount` (`:456-464`) индексирует
    `m_anchors[MAP_ANCHOR_CAPACITY=10]` (`MAP.h:55,248`) без cap.
  - `WORLD_DATA::LoadShips/LoadCannons/LoadNations/LoadOfficers/LoadItems/LoadSkills/LoadIslands`
    (`8b_worlddata.cpp:33-245`) инкрементируют счётчики и индексируют массивы без проверки
    `WORLD_*_CAPACITY` (`world_data.h:7-14,46-63`). Дефект класса уже описан в #313 для
    `TOOLS_SHIPEDITOR`/`TARGET`/`FANTOMS`/«multiple anchors», но MAP в #313 не назван и его
    `8b_worlddata.cpp`/адреса в evidence не входят; `LoadIslands`/`LoadAnchors` — отдельные функции
    MAP, не покрытые #313.
- **Доказательство:** `ref/rea/ida/MAP/asm/100033B0.asm` (`LoadIslands`) — сравнения только
  `0x100033f4 cmp eax,edi` и `0x100035e6 cmp esi,[edi]`; сравнения с 64/`MAP_ISLAND_CAPACITY` или
  cap для `m_visibleIslandCount` нет. `100037E0.asm` (`LoadAnchors`) — `0x1000386d call _sscanf`
  читает `m_anchorCount`, единственное условие цикла `0x1000387b cmp esi,[edi+321E8h]`, сравнения с
  10 нет. Все перечисленные строки `MAP.json` — `matching=1.0`; исходники соответствуют `ref`.
- **Рекомендуемое действие:** добавить запись (или расширить #313) с MAP-специфичными
  `LoadIslands`/`LoadAnchors` и атрибуцией `8b_worlddata.cpp`; пометить, что на штатных данных
  пределы не превышаются (latent), поведение сохранено.

### B06-F04 — MAJOR — MAP — write-only locals для codegen не оформлены как исключения rule 2

- **Файл/строки:** `sd1_source/MAP/10_cmainmap4.cpp:111,120,157` (`dword argument`); 
  `sd1_source/MAP/10_cmainmap5.cpp:438,478` (`sourceText`); `sd1_source/MAP/10_cmainmap6.cpp:180`
  (`int initial = 1`); `sd1_source/MAP/10_cmainmap3.cpp:377-385` (`int roll`, пустой цикл).
- **Суть:** пять локальных переменных записываются/инициализируются, но никогда не читаются
  (плюс пустой цикл с `rand()` в `StartNewSector`). Они сохраняют dead stores/слоты оригинального
  бинарника:
  - `argument` — `argument = *cursor` дважды (`:120`,`:157`), чтений нет;
  - `sourceText` — вычисляется в `EditCallback`/`EditMessagesCallback` (`:438`,`:478`), не
    используется;
  - `initial` — `int initial = 1;` (`:180`), не используется; в `notes/map.md:2848` прямо указан
    среди локальных имён, выбранных для hash placement/frame layout;
  - `roll` — `int roll = rand() % 2;` (`:379`) и `roll = 0` (`:381`), не читается; следующий
    `for (int j = i; j < i + rand() % 4; ++j) {}` (`:383-385`) — пустой цикл.
  AGENTS rule 2 запрещает unused/dummy-переменные; `docs/style-rules-audit.md` §8.4 фиксирует
  «rule 2 3 (unusedRect1-3 -> spriteRectA-C)» и scanner даёт rule 2 candidate=0, §9.3 утверждает
  «every remaining candidate is documented». Сканер не ловит write-only locals (переменная
  встречается >1 раза, но только как LHS), поэтому эти пять не попали в §8 как исключения.
  В notes отдельно упомянуты как reference dead stores/имена (`:679-696`, `:1031`, `:2942-2955`,
  `:2848`), но не как исключение из rule 2.
- **Доказательство:** `ref/rea/ida/MAP/asm/10007980.asm` `0x10007a20 mov edx,[eax]; 0x10007a22
  mov [ebp-0x24],edx` (запись `argument`, чтения `var_24` нет); `10009270.asm` `0x100092f1
  mov [ebp-0x124],eax` и `10009480.asm` `0x10009523 mov [ebp-0x124],eax` (запись `sourceText`,
  чтений `var_124` нет); `10005640.asm` `0x1000590e/13 mov edi,1; mov [ebp-0x55C],edi` (запись
  `initial`, чтений `var_55C` нет); `100048B0.asm` `0x10004bae..0x10004be0` пишет
  `[ebp-0x184]` (`roll`) без чтений, второй цикл `0x10004bef..0x10004c0d` только инкрементирует
  счётчик и вызывает `_rand`. `style_rules_scan --module MAP --include-exempt` показывает
  rule 2 candidate=0.
- **Рекомендуемое действие:** оформить эти формы как rule-2 исключения в `docs/style-rules-audit.md`
  §8.4 (с asm-evidence и указанием, что это оригинальные dead stores/слоты) или переписать на
  чистую форму, если удастся сохранить совпадение; без записи исключения панель rule 2 выглядит
  «чистой» ложно.

### B06-F05 — MAJOR — MAP — устаревшая и противоречивая «финальная» сводка/таблица остатков в `notes/map.md`

- **Файл/строки:** `notes/map.md:2030-2066` (`## Measured state (final analysis build)`),
  `:2173-2257` (таблица «All 84 function rows below 100% (current report)»), `:2268`
  («Accuracy is 77.95%»), `:1986-1988` (cflags), `:2053` (`.text` parity `0x1903a`), `:2064`
  (inventory 567/180/220/167), `:2058,2060` (8 VTABLE / 667 GLOBAL + 1 STRING / 8/8 vtables).
- **Суть:** блоки, прямо названные «final analysis build»/«current report», описывают давнее
  состояние: Accuracy **80.99%**, Progress **80.18%**, Implemented **98.99% (197/199)**, 113/197
  точных, «84 rows below 100%, 66 below 70%», 8/8 vtables, 667 GLOBAL + 1 STRING, datacmp 667,
  inventory 567/180/220/167. Текущий `reports/reccmp/MAP.json`: **99.893722% / 99.893722%**,
  **199/199**, **195/199** точных, **4** строки ниже 100% (`MapSailAndEvent`, `ProcessButtonYes`,
  `ButtonCallback`, `MapBlitBackground`), **9/9** vtables, `datacmp` **197** переменных,
  аннотации **197 GLOBAL + 553 STRING** (197 FUNCTION, 216 LIBRARY, 9 VTABLE), inventory
  **565/180/220/165**. Текущие 4 остатка разобраны в датированных секциях (`:52-75`, `:102-141`,
  `:35-50,628-669`, `:2830-2896`), но верхняя сводка и таблица 84 строк им противоречат. Дополнительно
  `:1986-1988` называет cflags MAP «uncommitted machine configuration» без `/Gy`, тогда как
  `tools/recon/targets.json` (MAP row) содержит `/Gy` и является tracked-файлом; `:2053` даёт
  parity `0x1903a` против фактического/более позднего `0x1912a` (documented `.text` VSIZE).
- **Доказательство:** `reports/reccmp/MAP.json` (199 type1, сумма matching/199, 4 ниже 100%),
  `reports/inventory/MAP.json` summary (`565/180/220/165`), `reccmp/annotations/MAP.cpp`
  (198 FUNCTION, 216 LIBRARY, 9 VTABLE, 197 GLOBAL, 553 STRING), `reccmp-datacmp --target MAP
  --all --verbose` → `MAP.dll - Variables: 197. Issues: 0`, `tools/recon/targets.json` MAP cflags
  `["/Od","/Og","/Oi","/Ot","/Oy","/Ob2","/Gs","/Ow","/Gy"]`, `git log -1 -- tools/recon/targets.json`
  → `09e80ab2 refactor: inline module string constants with STRING annotations`.
- **Рекомендуемое действие:** обновить `notes/map.md:2030-2066` и `:2173-2258` под текущее
  состояние (99.893722%, 195/199, 4 остатка со ссылками на актуальные секции, 197 variables,
  9 vtables, 197 GLOBAL/553 STRING, inventory 565/180/220/165, cflags с `/Gy`), убрать
  «77.95%»/84-row таблицу из текущего блока (историю оставить в git/датированных секциях).

### B06-F06 — MINOR — MAP — entry point `0x100128dc` не имеет маркера `FUNCTION`/`LIBRARY`, из-за чего 198 FUNCTION ≠ function_count 199

- **Файл/строки:** `reccmp/annotations/MAP.cpp:32-34` (`UNCOVERED: 0x100128DC ... deliberately not
  given a LIBRARY marker`), `// FUNCTION:` 198 маркеров; `reports/reccmp/MAP.json` строка
  `0x100128dc __DllMainCRTStartup@12` (type 1, matching 1.0).
- **Суть:** в каноническом `--nolib` отчёте 199 строк, но в каталоге 198 FUNCTION-маркеров;
  199-я строка — CRT entry point `0x100128dc __DllMainCRTStartup@12`, не помеченный ни
  `FUNCTION`, ни `LIBRARY` (есть только `UNCOVERED`-комментарий). `docs/unmarked-debt.md`
  утверждает, что все реальные функции размечены; `notes/map.md:2057` называет это «automatically
  paired DLL entry point». В B04 аналогичный случай STATUS (`228 FUNCTION` vs `function_count=229`,
  unmarked `0x1001471d __DllMainCRTStartup@12`) зафиксирован как находка с рекомендацией
  `LIBRARY`-маркера и ожидаемым изменением canonical count; здесь та же ситуация, хотя
  комментарий в каталоге явно фиксирует решение «deliberately not given a LIBRARY marker».
- **Доказательство:** сравнение адресов FUNCTION-маркеров MAP (198) с type 1 строками
  `MAP.json` (199; единственный адрес без FUNCTION — `0x100128dc`, имя `__DllMainCRTStartup@12`);
  `annotations_lint.py --strict` exit 0; `ref_inventory --check-catalogue` module bodies 180,
  marked 414 (entry point не module body). Также 4 FUNCTION-маркера `0x10009B60/80/90/BB0`
  (`$E4/$E2/$E9/$E7`) не имеют `SYMBOL`-строки (парятся с `$CRT_CPP_Initializer(1..4)` 100%).
- **Рекомендуемое действие:** согласовать с правилом маркеров: либо добавить `LIBRARY`-маркер
  для `0x100128dc` и пересчитать/перегенерировать canonical `MAP.json`/`MAP_full.json`/HTML и
  `index.html` (и ожидаемо `function_count` станет 198), либо явно записать это как принятое
  исключение в `notes/map.md`/`docs/style-rules-audit.md`/`unmarked-debt.md`; также привести
  четыре `$CRT_CPP_Initializer` маркера к единому формату (SYMBOL/STUB/осознанный комментарий).

### B06-F07 — NOTE — MAP — 54 из 216 `LIBRARY`-маркеров отсутствуют в `MAP_full.json`

- **Файл/строки:** `reccmp/annotations/MAP.cpp` (216 `LIBRARY`), `reports/reccmp/MAP_full.json`
  (370 data rows: 361 type1 = 199 module + 162 library, 9 vtable).
- **Суть:** 54 `LIBRARY`-маркера не попадают в full-отчёт, т.к. их символов нет в нашей
  analysis-PDB/сборке; адреса всех 54 лежат в CRT-регионе `0x10011A72..0x10019CE0` (выше
  module range `0x10001000..0x10011A50`), примеры: `0x10011A72 nullsub_5`,
  `0x10011BAC sub_10011BAC`, `0x10011C9A ?CatchGuardHandler...`, `0x100125E0 found_bx`,
  `0x10012DA0 __cftoe_g`, `0x10013CBF ?FindHandler...`. Это CRT/link closure, не игровой код;
  `--nolib` их не считает. Аналогично B05-F03 по TOWN.
- **Доказательство:** множество адресов `LIBRARY`-маркеров минус адреса `MAP_full.json` = 54,
  min `0x10011A72`, max `0x10019CE0`; module range по `structure_audit`/каталогу заканчивается
  `0x10011A50`; `annotations_lint --strict` clean; `verexp` пуст.
- **Рекомендуемое действие:** не блокер; при желании описать в `notes/map.md`/`docs/unmarked-debt.md`,
  что эти CRT-маркеры исключены из full-отчёта по CRT closure, либо проставить им `UNCOVERED`/
  library-пометку.

### B06-F08 — MINOR — Marker — устаревшие folded-имена и утверждения в `notes/marker.md`

- **Файл/строки:** `notes/marker.md:51-53` (таблица: `?Realize@Entity@@UAEKK@Z`/`?f4@Entity`),
  `:141-145` («currently `?Realize@Entity…`», «naming marker after another folded method makes
  row unmatched»), `:59-60` (`MARKER::f4`/`MARKER::Realize`).
- **Суть:** текущие `reccmp/annotations/Marker.cpp` используют для `0x10001070`
  `?f2@Entity@@UAEKK@Z`, для `0x10001080` — `?Realize@Entity@@UAEJKJ@Z`; `reports/reccmp/Marker.json`
  показывает строки `0x10001070 Entity::LoadState`, `0x10001080 Entity::CreateState` (100%), а
  `0x10001260` — `MARKER::Realize`, `0x10001350` — `MARKER::Execute`. PDB содержит и
  `?f2@Entity`, и `?Realize@Entity`; текущая каталоговая пара `f2`/`Realize` матчится на 100%,
  поэтому утверждение notes, что маркер обязан использовать «single S_PUB32 survivor
  `?Realize@Entity`» и иная пара методов якобы даст 20/21, устарело/противоречит текущему
  отчёту. Код, аннотации и приёмка 100% корректны; расходится только документация.
- **Доказательство:** `reports/reccmp/Marker.json` (все 21 type1 row matching=1.0; имена
  `Entity::LoadState`/`Entity::CreateState`/`MARKER::Realize`/`MARKER::Execute`),
  `reccmp/annotations/Marker.cpp` (пары `0x10001070 ?f2@Entity@@UAEKK@Z`, `0x10001080
  ?Realize@Entity@@UAEJKJ@Z`), raw-поиск строк PDB `?f2@Entity`=1/`?Realize@Entity`=1.
- **Рекомендуемое действие:** обновить `notes/marker.md` (таблицу и Gotchas) под текущие
  PDB/каталожные имена и убрать устаревшее предупреждение.

### B06-F09 — MINOR — Make_Light — устаревшие имена классов/методов в `notes/make_light.md`

- **Файл/строки:** `notes/make_light.md:38-55` (таблица: `MAKE_LIGHT_BASE`, `Set6`, `f4`,
  `?Realize@MAKE_LIGHT_BASE`), `:61`, `:103`, `:168-175`, `:217`.
- **Суть:** исходники, `reports/reccmp/Make_Light.json` и `reccmp/annotations/Make_Light.cpp`
  используют канонические `GAME_ENTITY`, `SetAllValues`, `SetValue`, `Realize`, `ProcessMessage`
  (`BASE.cpp:5-50`, `Make_Light.h:24`, `annotations:13-39`), а notes всё ещё описывают базовый
  класс как `MAKE_LIGHT_BASE` и методы `Set6`/`f4`; строки таблицы ссылаются на
  `??0MAKE_LIGHT_BASE`/`?Set6@MAKE_LIGHT_BASE`/`?f4@MAKE_LIGHT_BASE`, которых нет в текущем
  PDB/отчёте. Приёмка 100% и `.text 0x4592` (accepted/analysis/ref) подтверждены; расходится
  только документация.
- **Доказательство:** `reports/reccmp/Make_Light.json` type1 rows `GAME_ENTITY::GAME_ENTITY`,
  `GAME_ENTITY::SetAllValues`, `GAME_ENTITY::Realize`, `GAME_ENTITY::ProcessMessage`,
  `GAME_ENTITY::Execute`; `annotations/Make_Light.cpp` VTABLE `class GAME_ENTITY`; accepted
  vs ref `.text` VirtualSize `0x4592` у обоих, `.data` ref `0xd40`/ours `0xd20` (как в notes).
- **Рекомендуемое действие:** привести `notes/make_light.md` к каноническим `GAME_ENTITY`/
  `SetAllValues`/`Realize`/`ProcessMessage`.

### B06-F10 — MINOR — MODEL — устаревшие имена `MODEL_BASE`/`m_targetId` в `notes/model.md`

- **Файл/строки:** `notes/model.md:31-52` (таблица `MODEL_BASE`, `Set6`, `f4`, `?ProcessMessage@MODEL_BASE`),
  `:77,132` (`m_targetId`), `:144-147` (`?ProcessMessage@MODEL_BASE`,
  `??_GMODEL_BASE`).
- **Суть:** текущий `sd1_source/MODEL/MODEL.cpp` и `MODEL.h:12-21` наследуют `GAME_ENTITY`,
  а поле цели сообщения называется `m_linkId` (`COMMON_H/game_entity.h:35`, `MODEL.cpp:116,119`),
  не `m_targetId`; `reports/reccmp/MODEL.json` и `annotations/MODEL.cpp` используют
  `GAME_ENTITY::GAME_ENTITY`, `GAME_ENTITY::SetAllValues`, `GAME_ENTITY::Realize`,
  `?ProcessMessage@GAME_ENTITY`, `??_EGAME_ENTITY`. Notes также сохраняют старую историю
  `Batch G` с 99.74%, но верхний Status CLOSED 100% актуален.
- **Доказательство:** `reports/reccmp/MODEL.json` type1 rows/имена; `reccmp/annotations/MODEL.cpp`
  VTABLE `class GAME_ENTITY`; `sd1_source/MODEL/MODEL.cpp:116,119` `m_linkId`;
  `sd1_source/COMMON_H/game_entity.h:35` `long m_linkId;`; accepted/ref section sizes
  `.text/.rdata/.data/.reloc` = `0x4382/0x88e/0xd00/0x558` совпадают.
- **Рекомендуемое действие:** обновить `notes/model.md` на `GAME_ENTITY` и `m_linkId` (и
  folded-имена из текущего PDB/отчёта).

## 4. Проверено и чисто

### MAP

- **Метрики/структура:** 199/199 implemented, Accuracy/Progress 99.893722%, 195/199 exact,
  vtable 9/9 100%, `datacmp` 197 variables/0 issues, `verexp` exit 0, `annotations_lint --strict`
  exit 0; `blindspots`: `gap-unexplained: 0`, 0 blind procedures/bytes, 462 Ghidra procedures
  (361 same_start, 0 Ghidra-only); `structure_audit`: `structure_only_strong: []`, module range
  `0x10001000..0x10011a50` имеет только 4 документированных края: padding `0x10007971` (3B,
  хвост jump-table `0x10007954..0x10007973`), unclassified `0x1000d80e` (2B, mid-instruction
  walker artifact в теле), padding `0x1000e19d` (3B, NOP `8d 49 00`), unclassified `0x1000e1b7`
  (1B, high byte jump-table pointer `0x1000dff4`); все 7 outside-IDA стартов weak, strong=0.
  `ref_inventory`: 180 module bodies все размечены; 165 unknown — CRT/SEH-фрагменты.
- **Typed cursor формы (проверены по коду и `ref`):** `10_cmainmap4.cpp:108-122,151-159`
  (`dword *cursor` от `&head.id` + `MAP_MESSAGE_HEAD_DWORD_COUNT=4`, `++cursor`, `(char*)cursor`)
  соответствует `10007980.asm` `add eax,10h`/`add eax,4`; `9_mapentity.cpp:349-359`
  (`payload = (char *)&payload; payload += sizeof(dword)`) соответствует
  `1000A420.asm` `lea edi,[eax+0x10]; add edi,4`; `2_path.cpp:10-24` и `6_2dhelpers.cpp:96-110`
  (`(char *)&source[1]`) соответствуют `10010D80.asm`/`1000E680.asm`; scanner rule 1/7 candidate=0.
- **Строки ниже 100%:** все 4 разобраны в notes и проверены по diff отчёта/asm: пропущенных
  вызовов, ветвей, обработчиков и тел нет; это register/frame/dead-slot/jump-displacement
  tie-breaks.
- **Hard rules:** в 26 `.cpp/.h` MAP нет `//`/`/*` комментариев, `__FILE__`/`__LINE__`, NUL-строк;
  все файлы ASCII (0 non-ASCII) и CRLF; byte patches отсутствуют; `__asm` только в
  `4_font.cpp:185` (`FONT::BlendSurfaces`), имя и файл совпадают с allowlist AGENTS rule 4
  (approval 2026-12-25) — тело проверено по ref; других asm/intrinsics нет; `goto fail` в
  `8_idf_world.cpp:41,46` — стандартный error-exit cleanup, допустим rule 5; raw pointer arithmetic,
  dummy/volatile (кроме B06-F04 write-only locals), cast chains, byte-walking, magic numbers
  scanner-ом и выборочно чисто; `reinterpret_cast` в `10_cmainmap5.cpp` — приведение `char *Temp`
  user-data к `CMainMap *` в callback-ах, `4_font.cpp:67` — `void *GetGameConfig()` к
  `ENGINE_CONFIG *`; это не view-структуры/сырая адресация.
- **Исключения style-audit §8.4:** 20 candidates `b`/`e`/`Temp` в callback-сигнатурах — реальные
  имена из reference trace strings `0_data.cpp:51-56` (`g_logButtonCallback` и др.);
  `MAP.h:229-234` и `10_cmainmap5.cpp:337,430,469,515,562` совпадают с текущими строками;
  `MAP_REPUTATION_FLOOR 35`, `MAP_REPUTATION_MUTINY_THRESHOLD 30`,
  `MAP_MESSAGE_HEAD_DWORD_COUNT 4`, `MAP_PATTERN_FIXED_MAX 20`, `MAP_PATTERN_RANDOM_BASE 21`,
  `MAP_PATTERN_FLEET_BASE 16`, `MAP_PATTERN_FLEET_VARIANT_COUNT 3` — decimal UPPER_SNAKE,
  используются в `10_cmainmap1.cpp:246`, `3.cpp:431-432`, `5.cpp:175-179,209-210`, `6.cpp:239`;
  `rule 4 approved_exception=1` — `FONT::BlendSurfaces`, в allowlist.
- **Оригинальные баги (сохранение):** #19 `LoadIslands` leak (`10_cmainmap1.cpp:373-377`,
  delete только после успешного пути), #20 `DrawIslandsFlags` div0 (`10_cmainmap4.cpp:406-407`),
  #21 transposed loops/stride (`10_cmainmap3.cpp:75-90,142-158`), #23 uninitialized `delay`
  (`9_mapentity.cpp:112-120`), #61 unbounded `MapLoadImage` path (`6_2dhelpers.cpp:156-176`),
  #62 `LoadNations` filename column (`8b_worlddata.cpp:124`), #65 пять `%d` (`8b_worlddata.cpp:102-103`),
  #66 data-only, #219 `GetPoint` scaleX для обеих координат (`2_path.cpp:218-224`) — код
  сохранён; их отсутствие/полнота записей проверены. Новые пропуски — B06-F01–F03.
- **Аннотации/данные:** 198 `FUNCTION` (все адреса присутствуют в `MAP.json`; 194 с `SYMBOL`,
  4 `$CRT_CPP_Initializer` `$E4/$E2/$E9/$E7` — см. B06-F06), 216 `LIBRARY`, 9 `VTABLE`
  (адреса и имена совпадают с отчётом 9/9), 197 `GLOBAL`, 553 `STRING`; vtable-имена совпадают
  с `MAP.json`; `datacmp` 0 issues.

### Marker

- **Метрики/структура:** 21/21 implemented, 100.00%, 21/21 exact, 3/3 vtable 100%, 1 variable/0
  issues, `verexp` exit 0, `annotations_lint --strict` clean; `blindspots`: `gap-unexplained: 0`,
  0 blind module procedures (103 blind — CRT от 0x100015a0), 111 Ghidra procedures/0 Ghidra-only;
  `structure_audit`: module range `0x10001000..0x100015a0` — 0 spans, `structure_only_strong: []`,
  единственный outside-IDA weak `0x10004ea8`; `ref_inventory`: 129 bodies (19 module, 109 library,
  1 unknown `0x10001390`, отмечен как element deleting destructor).
- **Hard rules/исключения:** 4 исходника+заголовка: комментариев/`__FILE__`/`__LINE__` нет,
  ASCII/CRLF, `__asm`/intrinsics нет; локальный `#pragma optimize("w", on/off)` в
  `Marker_Element.cpp:39,71` документирован в `notes/marker.md:128-134` и нужен для exact-match
  `Realize`; scanner total=0; `MARKER_ENTRY_CAPACITY 16`; `m_entries`/`SPRITE_TRAIL_VERTEX`
  layout проверены по asm (`0x8C + 16*0x48 = 0x50C`; `+0x0C` dead byte, `+0x10` target).
- **Asm/логика:** `10001100` Init (null api/service guards, 16 entries, `m_flags |= 1`),
  `10001180` ProcessMessage (type 0x0E, payload +0x10/+0x14, spawn/kill), `10001260` Realize
  (step `fild/1000`, 6 SetRenderState, 16 element Realize, restore states), `10001410`
  Realize (life clamp/angle/sin/color/draw), `100014E0` UpdatePosition, `10001540` GetOffset
  (0.5..3.0 clamp) сверены с исходником — совпадают; `MARKER::ProcessMessage` null `pData`
  deref — #120 сохранён; uninitialized `m_baseY`/vertex при отсутствии target — #387 сохранён.
- **Аннотации:** 21 FUNCTION (все с SYMBOL; имена в PDB найдены), 6 LIBRARY, 3 VTABLE, 1 GLOBAL,
  1 STRING; `VTABLE` имена/адреса совпадают с `Marker.json` 3/3; folded-строки отчёта
  `Entity::LoadState/CreateState` и `MARKER::Realize/Execute` 100%. Документарное расхождение —
  B06-F08.

### Make_Light

- **Метрики/структура:** 15/15 implemented, 100.00%, 15/15 exact, 3/3 vtable 100%, 1 variable/0
  issues, `verexp` exit 0, `annotations_lint --strict` clean; `blindspots`: `gap-unexplained: 0`,
  0 blind module procedures (102 blind — CRT), Ghidra 103/0 Ghidra-only; `structure_audit`:
  module range `0x10001000..0x1000154f` — 0 spans, `structure_only_strong: []`, weak outside
  `0x10004e28`; `ref_inventory`: 123 bodies (15 module, 108 library, 0 unknown), module marked 21.
- **Hard rules/исключения:** 3 исходника+заголовок: комментариев/`__FILE__`/`__LINE__` нет,
  ASCII/CRLF, `__asm`/intrinsics нет; scanner candidate=0, likely_exempt=5 (3 `i`, 2 `pad_*`);
  `MAKE_LIGHT_ENTRY_CAPACITY 64`; `MAKE_LIGHT_ENTRY`/`pad_*` layout; `sizeof("lm")` (3-байтный
  memcpy, dead third byte) соответствует `100012B0.asm` `0x10001358..0x10001373` и §8.73;
  `0x27` — API-спецификация; `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` совпадают с targets.json.
- **Asm/логика:** `10001200` Init (3 null-guard, contexts 2/3, 64 entries `-1`), `100012B0`
  ProcessMessage (null pData→-1, head copy, type 0x0E, GetFrameCount/GetTrack, name copy/strcmp,
  `fakel`/`fly` events, `AddLight`/`GetLight`/node fields, bounds `m_entryIndex`) сверены с asm;
  #331 (dtor scans uninit entries on early Init failure), #332 (GetTrack NULL deref), #333
  (GetLight NULL deref) сохранены и документированы; новых подтверждённых багов нет.
- **Аннотации:** 15 FUNCTION (все с SYMBOL), 6 LIBRARY, 3 VTABLE, 1 GLOBAL, 5 STRING; vtable
  3/3 100%; `reports/reccmp/Make_Light.json` type1 имена соответствуют PDB/аннотациям.

### MODEL

- **Метрики/структура:** 15/15 implemented, 100.00%, 15/15 exact, 3/3 vtable 100%, 0 variables/0
  issues, `verexp` exit 0, `annotations_lint --strict` clean; `blindspots`: `gap-unexplained: 0`,
  0 blind module procedures (104 blind — CRT), Ghidra 101/0 Ghidra-only; `structure_audit`:
  module range `0x10001000..0x10001340` — 0 spans, `structure_only_strong: []`, weak outside
  `0x10004c18`; `ref_inventory`: 123 bodies (15 module, 108 library, 0 unknown), module marked 19.
- **Hard rules:** 3 исходника (включая пустой `MODEL_TU2.cpp`)+заголовок: комментариев/
  `__FILE__`/`__LINE__` нет, ASCII/CRLF, `__asm`/intrinsics нет; scanner total=0; `MODEL_TU2.cpp`
  пустой — соответствует второму `0x0b/8447` object без кода/данных; `m_api/m_service` offsets
  +0x158/+0x15C совпадают с `game_entity.h` (GAME_ENTITY size 0x158).
- **Asm/логика:** `10001000` base ctor (clears +84/+104/+140, `active=1`, `handle=-1`, no
  `m_flags` store), `10001180` Init (`m_api`, null guard, GetLayerId/GetService, `m_flags |= 0x18`
  на неинициализированном поле), `100011D0` ProcessMessage (typed cursor, 0x1A LoadResource/
  ReleaseGeometryRecord/GetBounds boundsB/boundsA/zero `unk_128`, 0x1B two CVECTORs, default
  `m_linkId` guard/GetEntity/forward with head source/command), `10001330` CreateState (`m_api =
  state; return 0`) сверены с asm; #152 сохранён и записан (`MODEL.cpp:5-12,57-68`).
- **Аннотации:** 15 FUNCTION (все с SYMBOL), 4 LIBRARY, 3 VTABLE; vtable 3/3 100%; report type1
  имена — `GAME_ENTITY`, `MODEL`; `MODEL_full.json` 19 type1 (15 module + 4 library).

## 5. Покрытие и ограничения

- **Сборка не запускалась** (по ограничению ревью, VC6 сборки сериализованы): все метрики взяты из
  текущих `reports/reccmp/{MAP,Marker,Make_Light,MODEL}.json` (+ `_full`), проверены их timestamp
  относительно mtime исходников/PDB и совпадение встроенных source-сниппетов MAP для 4 строк ниже
  100% с текущими файлами. `reccmp --nolib`/`reccmp-vtable`/`datacmp`/`verexp` не перезапускались;
  `datacmp`/`verexp`/`vtable`/`annotations_lint`/`style_rules_scan`/`blindspots`/
  `structure_audit`/`ref_inventory` запущены read-only (кроме штатной перезаписи игнорируемых
  inventory JSON).
- **Что реально прочитано:** полностью `Marker` (4 файла), `Make_Light` (3), `MODEL` (3 +
  `MODEL_TU2.cpp` пустой); для MAP — `MAP.h`/`MAP_data.h`/`MAP_ui_manager.h` выборочно/ключевые
  участки, `4_font.cpp` и `8_idf_world.cpp` целиком, значительные участки `10_cmainmap1.cpp`,
  `10_cmainmap3.cpp`, `10_cmainmap4.cpp`, `10_cmainmap5.cpp`, `10_cmainmap6.cpp`,
  `8b_worlddata.cpp`, `6_2dhelpers.cpp`, `2_path.cpp`, `9_mapentity.cpp`; остальные 27 файлов MAP
  проверены сканером/жёсткими правилами и точечно по suspicious-list. Полный построчный просмотр
  всех 199 функций MAP не выполнялся.
- **Ref asm/pseudocode:** просмотрены/сверены конкретные `ref/rea/ida/.../asm/*.asm`:
  MAP — `10007980`, `10009270`, `10009480`, `10001190`, `100012C0`, `10001260`, `10001390`,
  `10001570`, `10001120`, `100048B0`, `100033B0`, `100037E0`, `1000FC50`, `1000FD40`, `1000FDC0`
  (и diff-блоки отчёта для `10005640`, `10008d30`, `10008fe0`, `10010950`); Marker —
  `10001100`, `10001180`, `10001260`, `10001410`, `100014E0`, `10001540`; Make_Light —
  `10001200`, `100012B0`; MODEL — `10001000`, `10001180`, `100011D0`, `10001330`. Другие 190+
  функций модулей проверены по 100%-строкам отчёта и сканеру, не по asm построчно.
- **`ref_inventory.py --target ... --check-catalogue`** штатно перезаписал git-игнорируемые
  `reports/inventory/{MAP,Marker,Make_Light,MODEL}.json`; tracked-файлы, git-индекс, `sd1_source/`,
  `notes/`, `docs/`, `reccmp/` не изменялись.
- **Не проверялись:** полная пересборка/parity (`.text` взяты из accepted/analysis PE и notes),
  построчная сверка каждой из 199 MAP-функций по asm, а также поведенческий запуск игры.
  Соседние деревья (PotC 1.03) не использовались.

## 6. Непроверенные подозрения и открытые вопросы

1. **MAP:** подтвердить/оформить B06-F01 (IDF), B06-F02 (FONT), B06-F03 (loader bounds) — новые
   записи `docs/original-engine-bugs.md` или явное расширение существующих #313/#344/#373/#264.
2. **MAP:** решить по B06-F04 — считать write-only locals `argument`/`sourceText`/`initial`/`roll`
   допустимыми reference-dead-store исключениями с записью в §8.4 (и расширить сканер/правило
   «локальная переменная без чтений») или искать чистую форму. `initial` и `sourceText` уже
   описаны в notes как reference dead/hash-placement, но не как rule-2 исключение.
3. **MAP:** B06-F06 — добавить `LIBRARY`-маркер для `0x100128dc` (может изменить canonical
   `function_count` 199→198) или зафиксировать осознанное исключение в notes/unmarked-debt;
   нормализовать 4 `$CRT_CPP_Initializer` FUNCTION-маркера.
4. **MAP:** обновить первичную сводку/таблицу остатков и cflags в `notes/map.md` (B06-F05);
   B06-F07 (54 CRT LIBRARY без строк в full) — по желанию задокументировать.
5. **Marker/Make_Light/MODEL:** только документационные правки B06-F08–F10; код и приёмка 100%
   корректны.
6. **Непроверенное подозрение (не находка):** `MODEL::CreateState` (`MODEL.cpp:132-136`) пишет
   только `m_api = state`, не обновляя `m_service`; вызовов `CreateState` в реконструированном
   `ENGINE`/модулях не найдено, поэтому наблюдаемый дефект не подтверждён; `Make_Light.h:49`
   `m_secondaryService` имеет тип `SOUND_API *`, хотя в модуле не используется (контекст 3
   совпадает с `CORE/f_lcore.cpp:117`), т.е. не влияет на поведение.
