# NOTES-B — синхронизация notes (B07–B10)

- **Дата:** 2027-01-01
- **Роль:** fixer (NOTES-B)
- **Область:** только `notes/<T>.md` для `RANSACK`, `tacticlogic`, `TARGET`,
  `Boarding`, `SQUAD_CONTROL`, `cam_twn`, `NAVIGATOR`, `PLANE`, `sea`,
  `sea_sector`, `INTRODUCTION`, `INTRODUCTION_NEW`, `Cinema`, `CinemaSun`;
  создан этот отчёт.
- **Не изменялись:** `sd1_source/`, `reports/`, `reccmp/`, `docs/`, другие
  `notes/`, git-индекс; сборки и коммиты не запускались. Read-only проверки:
  `reccmp-datacmp --target <T> --all --verbose`, `blindspots.py --module
  Cinema`, `ref_inventory.build`/`check_catalogue` в памяти (без записи
  `reports/inventory/`), подсчёт маркеров `reccmp/annotations/<T>.cpp`,
  разбор `reports/reccmp/<T>.json`.

## Актуальные метрики (источник: `reports/reccmp/<T>.json` + live read-only)

| Модуль | Accuracy / Progress | Impl/fn | Строк < 100% | datacmp | FUNCTION/LIBRARY/VTABLE/GLOBAL/STRING markers |
|---|---:|---:|---|---:|---|
| RANSACK | 99.873787% / 99.873787% | 196/196 | 2 | 102 / 0 | 195/177/10/102/609 (+ auto entry = 196 rows) |
| tacticlogic | 99.732766% / 99.732766% | 38/38 | 1 | 20 / 0 | 38/24/5/20/140 |
| TARGET | 99.499704% / 99.499704% | 56/56 | 3 | 14 / 0 | 56/171/4/14/192 |
| Boarding | 99.771392% / 99.771392% | 115/115 | 2 | 19 / 0 | 115/201/12/19/124 |
| SQUAD_CONTROL | 99.894707% / 99.894707% | 84/84 | 2 | 26 / 0 | 84/12/3/26/131 |
| cam_twn | 98.510918% raw / 98.745110% eff | 21/21 | 4 raw / 3 eff | 12 / 0 | 21/11/3/12/16 |
| NAVIGATOR | 96.346148% / 96.346148% | 97/97 | 16 | 22 / 0 | 97/180/6/22/342 |
| PLANE | 100.000000% / 100.000000% (raw 99.908801%) | 43/43 | 0 eff (1 raw) | 2 / 0 | 43/19/4/2/50 |
| sea | 98.063380% / 98.063380% | 24/24 | 1 | 12 / 0 | 24/12/3/12/3 |
| sea_sector | 99.716553% / 99.716553% | 14/14 | 1 | 0 / 0 | 14/9/2/0/43 |
| INTRODUCTION | 99.891335% / 99.891335% | 81/81 | 2 | 32 / 0 | 81/163/5/33/195 |
| INTRODUCTION_NEW | 99.921962% / 99.921962% | 78/78 | 1 | 27 / 0 | 78/163/5/28/197 |
| Cinema | 100.000000% / 100.000000% | 39/39 | 0 | 6 / 0 | 39/220/4/6/98 |
| CinemaSun | 99.844793% / 99.844793% | 17/17 | 1 | 3 / 0 | 17/10/2/3/10 |

Все строки ниже 100% по этим модулям имеют разбор в соответствующих
`notes/<T>.md` (списки и ссылки на разделы/адреса сохранены; при
редактировании ничего доказательного не удалялось).

## Что исправлено по файлам

### `notes/ransack.md`
- Верхний блок «Measured state» приведён к текущему отчёту: Accuracy/Progress
  **99.873787%**, exact rows **194/196**, datacmp **102 variables / 0 issues**
  (102 GLOBAL + 609 STRING), `.text` parity `0x1553a`.
- Таблица остатков: `RansackPath::ResolveApp` **83.60%** (83.5955%), а не
  82.85%; добавлено пояснение copy-equivalence `segment = next`.
- Inventory: `ref_inventory` сейчас **374 bodies = module 1 + library 347 +
  unknown 26** (4 switch-table pseudo-body отфильтрованы); в диапазоне
  `0x10001000..0x1000f180` — **196** тел, выше — 178 CRT/library.
- Снято неверное утверждение «no `goto` remains»: отмечены reference-idiom
  `goto fail`/`goto found` и dead-path `spilledLength` в `RansackFindToken`,
  не зарегистрированные в §8.18 (открытый style-audit пункт, B07-F10).
- Устаревшие имена `INTRO_FONT::BlendSurfaces` заменены на
  `FONT::BlendSurfaces`.

### `notes/tacticlogic.md`
- datacmp **160 → 20 variables**; аннотация **20 GLOBAL + 140 STRING**
  (вместо 160 GLOBAL).
- Vtables и function map приведены к текущим PDB/каталогу: `GAME_DATE`,
  `PLAYER` вместо `TACTIC_SHIP_TIME`/`TACTIC_SHIP`, обновлены символы
  `??0GAME_DATE`, `??_GGAME_DATE`, `??0PLAYER`, `??_EPLAYER`,
  `?SetTables@PLAYER`, `?AddLink@PLAYER`, а также строки
  `Entity`/`TACTICLOGIC` (`f2`, `Execute`, `ProcessMessage` перегрузки,
  `Realize`, `Init`, `Create*Control`), `$CRT_CPP_Initializer(1/2)`.
- Раздел Source/data layout переименован на `GAME_DATE` и `PLAYER`.

### `notes/target.md`
- datacmp **13 → 14 variables**; **14 GLOBAL + 192 STRING** (было
  13 GLOBAL / 193 STRING); формулировка про 190 строк + два разделителя
  сохранена и согласована с 192 STRING.
- `TARGET_PATH` → `LOCALIZED_PATH` во всех разделах и символах
  (`?ResolveIni@LOCALIZED_PATH@@QAEXPAD@Z`).
- Function map и layout приведены к текущим именам: `GAME_ENTITY`, `PANEL`,
  `LOCALIZED_PATH`, `WORLD_DATA::*` (на `TARGET_WORLD_DATA`),
  `FindGoodsType`/`FindItemType`, `TARGET_MATRIX::Build`; исправлено
  «other 52 function rows» → **53**.
- Отмечен open style-audit пункт B07-F10 для `FindMarker`
  (`goto fail`/`goto found` и dead-path local `n`, не в §8.21).

### `notes/boarding.md`
- Toolchain: **11 module TUs** (было 10; соответствует Rich `x11` и списку
  файлов).
- Каталог: **124 STRING / 19 GLOBAL** (было 122/8), добавлены счётчики
  маркеров `115 FUNCTION / 201 LIBRARY / 12 VTABLE`; `.text 0xdbea` уже
  соответствовал.
- Устранено противоречие «no `#pragma` … remain»: указаны фактические
  `#pragma optimize` вокруг `CBOARDING_ACTOR::StartAction`
  (`b_actor.cpp:105,157`) и `CBOARDING_IDF::FindName`
  (`g_idf.cpp:176,191`) и отмечено, что они ещё не внесены в §8.19
  (B08-Boarding-m1, style-audit owner).
- Устаревшие `f4`/`f5` в описании MI-иерархии заменены на `Execute` и
  `ProcessMessage`.

### `notes/squad_control.md`
- datacmp **139 → 26 variables**; в Source layout **26 GLOBAL + 131 STRING**
  (вместо 139 GLOBAL); `.text` parity accepted/analysis **0xc42a на обеих
  сторонах** (убрано старое 0xc42a/0xc41a).
- В записи о `SQC_FindChar` отмечено, что dead-path `spilledLength` и
  `goto fail`/`goto found` ещё не внесены в §8.34 (B08-SQUAD_CONTROL-m1);
  исторический снимок datacmp 138 помечен «at that pass».

### `notes/cam_twn.md`
- datacmp **27/28 → 12 variables**; список данных приведён к фактическим
  12 GLOBAL (9 function-name массивов + `g_log`, `g_controls`, `_TI1H`) и
  16 STRING.
- Каталог: **63 маркера** (`21 FUNCTION, 11 LIBRARY, 12 GLOBAL, 16 STRING,
  3 VTABLE`), при сохранении `ref_inventory` `module bodies: 21, marked: 32`.
- Analysis parity `.text 0x714a` → **0x715a** (совпадает с текущим отчётом
  и style-audit).
- Function map и PDB folded-имена приведены к текущим (`?Realize@Entity`,
  `?ProcessMessage@Entity`, `?Execute@GAME_ENTITY`, `KEY_TABLE::Find`,
  `GAME_ENTITY` вместо `CAM_TWN_BASE`, `KEY_TABLE` вместо
  `CAM_TWN_CONTROLS`); `datacmp` в тексте layout обновлён на 12 variables.

### `notes/navigator.md`
- Раздел «Kept string globals» переписан: текущие **22 GLOBAL** — это
  числовые/указательные/табличные глобалы (перечислены все 22), 342 STRING;
  пять старых строковых глобалов (`g_keyLeftCharge`, `g_keyBackCharge`,
  `g_keyRightCharge`, `g_sunEntityName`, `g_eventFormatFfl`) в исходниках и
  каталоге отсутствуют.
- Inventory: `ref_inventory` — 278 bodies (90 module, 181 library, 7 unknown),
  `check_catalogue`: module bodies 90, marked 277 (было 91/278).
- `INTRO_IDF::FindRecord` → `IDF::FindRecord`.
- Добавлен открытый style-audit пункт B09-m2: forward-goto
  `links_done`/`found` в `h_mapui.cpp` (строки 501/505 и 1025/1039/1046/1063/
  1070/1077) не cleanup/error-exit и отсутствуют в §8.10.

### `notes/plane.md`
- datacmp **26 → 2 variables**; каталог **43 FUNCTION / 19 LIBRARY /
  50 STRING / 2 GLOBAL / 4 VTABLE** (вместо 26 STRING/26 GLOBAL).
- Vtables и folded-имена приведены к текущим: `GAME_ENTITY`, `IDF`,
  `?Init@Entity`/`?CreateState@Entity`/`?LoadState@Entity`/
  `?ProcessMessage@Entity`, `??1IDF`, `PLAYER::GetSlot` вместо
  `PLANE_BASE`/`PLANE_IDF`/`PLANE_SHIP::GetSlot`.
- Добавлена заметка B09-N1 по `PLANE::UpdateTactics`:
  `int result = (int)m_currentShip;` соответствует ref `10003150.asm`;
  чистая форма не пересобиралась/не перемерялась.

### `notes/sea.md`
- datacmp **15 → 12 variables**; каталог **24 FUNCTION / 12 LIBRARY /
  12 GLOBAL / 3 STRING / 3 VTABLE**; vtable-список и function map
  приведены к текущим именам (`GAME_ENTITY` вместо `SEA_BASE`,
  `SetAllValues` вместо `Set6`, `ProcessMessage(unsigned char *)`, точные
  символы PDB); `SEA::f4` → `SEA::Realize`.
- Добавлена заметка B09-N2: `#pragma optimize("y", off/on)` вокруг
  `SEA::Realize` (`SEA.cpp:532`/`:964`) не документирован в §8.25;
  necessity в этом notes-only проходе не перемерялась.

### `notes/sea_sector.md`
- Верхний статус и числа приведены к отчёту: **99.716553%**, 14/14,
  datacmp 0, 13/14 строк raw-exact; единственная ниже 100% — `Init` 96.03%;
  `~SEA_SECTOR` и оба `ProcessMessage` теперь raw 1.0.
- Inventory: 167 bodies (1 module, 157 library, 9 unknown),
  `--check-catalogue`: module bodies 1, marked 23; обновлены имена
  library/unknown/folded тел.
- Таблица функций, слоты vtable, Behaviour и Residues переписаны под текущие
  символы/слоты: `0x10001510 f2`, `0x10001530 Execute`, `0x100015a0
  ProcessMessage(dword,dword,dword)`, `0x100015b0 ProcessMessage(LPBYTE)`,
  `0x100019c0 Realize`; folded-имена `?CreateState@Entity`, `?Init@Entity`,
  `?f2@Entity`, `?ProcessMessage@Entity`.
- `.text` `0x6702` → **`0x67b4`** (0x28 short vs ref `0x67dc`); Residues
  перенумерованы, старые effective-only остатки помечены закрытыми,
  сохранён разбор `Init` (96.03).
- В layout-строке `m_0C` обновлено «set to 1 by Init and f2».

### `notes/introduction.md`
- Устаревшие folded-имена исправлены на текущие PDB/каталог:
  `0x10001050 ?LoadState@Entity`, `0x10001060 ?ProcessMessage@Entity`,
  `0x10001070 ?CreateState@Entity`; обновлён текст про `0x100022fe` и
  `ProcessMessage(unsigned long, unsigned long, unsigned long)`.
- Имена в списке `a_intro.cpp` и описании `ProcessMessage` заменены с
  `f4`/`f5` на `Execute`/перегрузки `ProcessMessage`.
- Раздел `ResolveAt`/`LOCALIZED_PATH` уже соответствовал текущему дереву
  (97.285068%, безусловный `strcpy`, #389) и не переписывался.

### `notes/introduction_new.md`
- Inventory: **242 bodies** (78 module, 162 library, **2 unknown**) вместо
  243/3.
- Счётчики каталога уточнены: **78 FUNCTION / 163 LIBRARY / 5 VTABLE /
  28 GLOBAL / 197 STRING** (вместо расплывчатого «200 string/data GLOBAL»).
- `docs/original-engine-bugs.md` `entry 32` → **`#32`**.
- Остальные числа/`.text 0xbd30`/имена уже были синхронизированы
  предыдущей правкой и сверены с отчётом.

### `notes/cinema.md`
- Inventory/blindspots приведены к текущим live-значениям: `ref_inventory`
  **268 bodies** (38 module, 222 library, **8 unknown**), module bodies
  marked **259**; `blindspots`: annotated **258** at start, **9** blind
  (119 B = `0x1000165f` `_DllMain@12_1` + 8 CRT/library helpers).
- Убран неверный текст «unknown `0x100022e8`»: все 8 unknown — CRT/library
  хелперы, а `0x100022e8` — documented-unannotated switch-table byte.
- Устаревшее `CINEMA::f5` заменено на `CINEMA::ProcessMessage(unsigned long,
  unsigned long, unsigned long)`; таблица уже содержала 39 строк включая
  `0x10004636 ??_Eifstream@@UAEPAXI@Z`.

### `notes/cinemasun.md`
- Таблица, folded-имена, Rich `COMPILER-MATCH` и datacmp 3 variables уже
  были актуальны после предыдущей правки; сверены с отчётом/каталогом.
- В Behaviour `f4` заменено на `Realize`.

## Осталось / спорно / адресовано другим ролям

1. **BUGLOG-AUDIT / owner (docs/original-engine-bugs.md):** в notes
   ссылки на записи переведены/сохранены в формате `#NNN` (`#54`, `#32`,
   `#389`, `#106/#107` и др.). Не исправлялись (вне разрешённой области)
   пропущенные записи и устаревшие файл:строка из отчётов B07–B10:
   - B07: RANSACK `Init`/dtor (F01), IDF для RANSACK/tacticlogic/TARGET
     (F02), tacticlogic `LoadShips`/`LoadNames` (F03), RANSACK
     `WORLD_DATA::Load*` (F04), TARGET `Realize`/`UpdateGeometry` (F05),
     TARGET dtor/`m_path` (F06); устаревшие ссылки F07 (`SetSize(60)` vs
     `SetWidth(60)`, `RANSACK_entity.h:39` vs `:19`, регистр
     `notes/RANSACK.md`).
   - B08: Boarding IDF (M1), SQUAD_CONTROL `m_playerShip` (M1), dtor/uninit
     (M2), failed Init cleanup (M3), `SQC_SHIP_DATA::Draw`/IDF extras (M4),
     cam_twn services (M1); устаревшие ссылки B08-m2/m1 (`#221`,
     `#375`/`#376`/`#379`).
   - B09: NAVIGATOR dtor/`ProcessMessage` (M1/M2), PLANE `m_command` (M3),
     sea `GetCamera` (M4), sea_sector dtor (M5); устаревшие файл:строка
     B09-m6 (#134/#135/#335/#338–#343/#164/#229/#230).
   - B10: INTRODUCTION/NEW 256-glyph/vsprintf/GetFont/OOB и sibling-охват
     #15/#89/#252–#254 (M1–M4), CinemaSun `m_count` (M5), #173 дополнить
     NULL `m_tracks` (m3).
2. **STYLE / owner (docs/style-rules-audit.md):** заметки не могут закрыть
   регистрацию исключений; открытые пункты отмечены в notes:
   Boarding `#pragma optimize` (§8.19, B08-Boarding-m1);
   SQUAD_CONTROL `spilledLength`/`goto` (§8.34, B08-SQUAD_CONTROL-m1);
   NAVIGATOR `h_mapui.cpp` `links_done`/`found` (§8.10, B09-m2);
   sea `#pragma optimize("y", off/on)` (§8.25, B09-N2);
   RANSACK/TARGET dead-path local + `goto fail/found` (§8.18/§8.21, B07-F10).
3. **Source/COMMON_H (не notes):** B10-m2 — `COMMON_H/introduction_types.h`
   всё ещё объявляет `IntroDrawText` с `char flags, char flags2` вместо
   `int` (нужен отдельный fixer с пересборкой); B09-N1 (PLANE
   pointer-to-int) и B09-N2 (sea pragma) требуют пересборки/замера для
   смены формы — в этом задании не запускались.
4. **Исторические датированные секции notes** (pass-2/3/4, старые snapshot
   numbers в RANSACK, SQUAD_CONTROL, sea_sector, introduction и т.п.)
   сохранены как доказательная история; текущие/итоговые блоки и таблицы
   синхронизированы. Если требуется удалить исторические числа полностью —
   это отдельное решение владельца.
5. **Пересборка не выполнялась:** отчёты `reports/reccmp/<T>.json` не
   перегенерировались; все числа взяты из текущих JSON и live read-only
   `datacmp`/`blindspots`/in-memory `ref_inventory`. Требуется ли
   пересборка для каких-либо notes-only правок — нет; для source/style
   пунктов выше — да, отдельным исполнителем.
