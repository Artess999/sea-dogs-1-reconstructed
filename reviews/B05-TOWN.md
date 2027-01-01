# Ревью декомпиляции — пачка B05-TOWN

- **Дата:** 2027-01-01
- **SHA HEAD:** `901cec5fb5e5c0b6683d63331b333452833a8763` (`docs: close AGENTS section 1-8 style audit`)
- **Состав пачки:** `TOWN`, `twn_fontoms`, `CAMERA_FOLLOW` (B05 по `docs/decompilation-review.md` §4)
- **Режим:** read-only, без пересборки/линковки. В `git status --porcelain` до начала ревью и после него только
  ранее существовавший untracked `docs/decompilation-review.md`; tracked-файлы и git-индекс не изменялись.
  Единственный созданный файл — `reviews/B05-TOWN.md`.

## 1. Сводка по модулям

| Модуль | Accuracy / Progress | Implemented / function_count | Вердикт | Находки (B/M/m/N) | Кратко |
|---|---|---|---:|---:|---|
| `TOWN` | **99.92% / 99.92%** (99.920157%) | **210 / 210** | **FINDINGS** (функционально ACCEPTED WITH RESIDUES; только MAJOR-находка в документации) | 0 / 1 / 1 / 1 | 207/210 строк точные; 3 строки ниже 100% (`UpdateInfo` 97.29, `GenerateGoods` 94.28, `BlitBackground` 91.67) — доказанные compiler tie-break / source-shape остатки, вызовы и ветви совпадают; rule 3 фиксы и write-only parse sinks проверены по `ref`; главная проблема — устаревшая сводка остатков в `notes/town.md` и 35 CRT `LIBRARY` маркеров без пары в full-отчёте. |
| `twn_fontoms` | **100.00% / 100.00%** | **36 / 36** | **CLOSED** (с MINOR/NOTE-замечаниями к notes) | 0 / 0 / 1 / 1 | Все 36 строк raw 100%, 4/4 vtable, 12/12 data, 53/53 FUNCTION/LIBRARY-символа каталога присутствуют в PDB; исключение `f2` подтверждено PDB/vtable; баги оригинала #64, #196–#200 сохранены. Замечания только к устаревшей терминологии в `notes/twn_fontoms.md` и дублирующему `#include`. |
| `CAMERA_FOLLOW` | **98.94% / 98.94%** (98.9402%) | **21 / 21** | **ACCEPTED WITH RESIDUES** | 0 / 0 / 2 / 0 | 19/21 точные; `Camera::Execute` 81.67% и `Camera::Move` 96.07% — доказанные остатки (совпадают 40/40 и 13/13 вызовов, 79/79 и 8/8 ветвей; Move diff — только перестановка операндов `fld`/`fmul`). Исключение `params[1]` и asm-сканер чисты; баги оригинала #22, #360–#366 сохранены и задокументированы; замечания — устаревшие числа в notes и недокументированный `#pragma inline_depth(0)`. |

Итог по пачке: **0 BLOCKER / 1 MAJOR / 4 MINOR / 2 NOTE**.

## 2. Метрики из `reports/reccmp/*.json` и строки ниже 100%

Отчёты сняты после последних правок исходников (TOWN: build 14:29:22, report 14:29:29;
twn_fontoms: build 15:51:22, report 16:03:22; CAMERA_FOLLOW: build 15:51:28, report 16:02:54).
Встроенные в JSON source-сниппеты всех 5 строк ниже 100% побайтно (после нормализации EOL)
совпадают с текущими файлами.

### TOWN (`reports/reccmp/TOWN.json`)

- `function_count` = 210; Implemented 210/210; Accuracy = Progress = **99.920157%**;
  точных строк 207/210; vtable-строк 10/10 (все `matching = 1.0`).
- `datacmp --all --verbose`: **111 variables, 0 issues** (exit 0).
- `reccmp-verexp`: пусто (exit 0). `annotations_lint.py --strict`: clean (exit 0).
- `style_rules_scan --module TOWN --include-exempt`: candidate=4 (rule 6: 3 — `b_layout.cpp:9-11`
  write-only parse sinks; rule 8: 1 — `TOWN.h:74` `entries[1]`), likely_exempt=192,
  approved_exception=2 (`TOWN::Realize`, `TWN_FONT::BlendSurfaces`), rule 1/2/3/4(candidate)/7 = 0.

| Адрес | Функция | Match | Объяснение в notes | Проверка |
|---|---|---:|---|---|
| `0x10006120` | `TWN_SHIPYARD::UpdateInfo` | 97.2875% | `notes/town.md:2534-2566` (один hunk, register-colouring/scheduling tie-break; 24 порядка присваивания RECT проверены) | `ref/rea/ida/TOWN/asm/10006120.asm` (1793 B; 25 вызовов, 11 ветвей) и текущий `shipyard.cpp:836-946`: совпадают 25/25 вызовов и 11/11 ветвей; diff — перестановка регистров/слотов и порядка store, без пропущенной логики. |
| `0x1000B2E0` | `TWN_TRADE::GenerateGoods` | 94.2788% | `notes/town.md:1611-1651` (6 hunks: stack-slot permutation, `lea edi` vs `stockOffset`, register swaps, compare reload) | `ref/rea/ida/TOWN/asm/1000B2E0.asm` (2173 B): 46/46 вызовов и 57/57 ветвей совпадают с нашей сборкой; diff-операции — только MOV/LEA/слоты/регистры, логика/вызовы/ветви не отсутствуют. |
| `0x100110B0` | `TWN_BlitBackground` | 91.6667% | `notes/town.md:920-956` (shrink-wrap load scheduling: 4 instr) | `ref/rea/ida/TOWN/asm/100110B0.asm` (142 B): 4/4 вызова, 1/1 ветвь; diff — те же 4 переставленные инструкции (`fld/loads` + `mov eax,[ecx]`), 48 инструкций в ref против 50 в нашей сборке при том же `sub esp,0x20`; семантика идентична. |

### twn_fontoms (`reports/reccmp/twn_fontoms.json`)

- `function_count` = 36; Implemented 36/36; Accuracy = Progress = **100.00%**; 36/36 строк raw 100%;
  vtable-строк 4/4 (100%).
- `datacmp`: **12 variables, 0 issues**; `reccmp-verexp`: пусто (exit 0);
  `annotations_lint --strict`: clean (exit 0).
- `style_rules_scan`: candidate=2 — документированное исключение `f2` (`TWN_FONTOMS.h:50`,
  `c_twn.cpp:393`); rule 8 candidate=0, likely_exempt=7; rule 1–5/7 = 0.
- Строк ниже 100% нет.

### CAMERA_FOLLOW (`reports/reccmp/CAMERA_FOLLOW.json`)

- `function_count` = 21; Implemented 21/21; Accuracy = Progress = **98.9402%**; точных строк 19/21;
  vtable-строк 3/3 (100%).
- `datacmp`: **9 variables, 0 issues**; `reccmp-verexp`: пусто (exit 0);
  `annotations_lint --strict`: clean (exit 0).
- `style_rules_scan --module CAMERA_FOLLOW --include-exempt`: candidate=1 — документированное
  исключение `CAMERA_FOLLOW.h:42` `params[1]`; rule 1–7 = 0, approved_exception=0.

| Адрес | Функция | Match | Объяснение в notes | Проверка |
|---|---|---:|---|---|
| `0x10001410` | `Camera::Execute` | 81.6714% | `notes/camera_follow.md:128-142` (CVECTOR temp-copy/frame layout, +4-byte frame, два отсутствующих dead `fst`, scheduling look-query) | `ref/rea/ida/CAMERA_FOLLOW/asm/10001410.asm` (7627 B, frame 0x640, 1580 ins) vs наша analysis DLL (recomp `0x10001420`, frame 0x644, 1588 ins): совпадают **40/40 вызовов** (включая два `Camera::trace`, `GetTrack`, `QueryCollision`), **79/79 ветвей**; 9 diff-hunks состоят из сдвигов stack-slot/временных CVECTOR, перестановок `fld/fstp/fmul/faddp/fsub` и двух dead `fst [ebp-S]`; `bestPoint` остаётся неинициализированным как в ref (#22). Пропущенных вызовов/ветвей/обработчиков нет. |
| `0x100046C0` | `Camera::Move` | 96.0725% | `notes/camera_follow.md:143-152` (26 инструкций — коммутативные `fld`/`fmul` operand swaps) | `ref/rea/ida/CAMERA_FOLLOW/asm/100046C0.asm` (2964 B, frame 0x310) vs наша DLL (frame 0x310): **13/13 вызовов**, **8/8 ветвей**; единственный hunk содержит только 13 `fld` + 13 `fmul` с переставленными коммутативными операндами; семантика идентична. |

## 3. Подтверждённые находки

### B05-F01 — MAJOR — TOWN — устаревшая и противоречивая сводка метрик/остатков в `notes/town.md`

- **Файл/строки:** `notes/town.md:49-91` («Measured state (final analysis build…)»),
  `notes/town.md:177-245` («Remaining residues»), `notes/town.md:1644-1645` (GenerateGoods 95.57%),
  `notes/town.md:6-11` (число module objects); также `notes/town.md:2679,2688-2689` (ссылки на строки `trade.cpp`).
- **Суть:** верхний «текущий» блок notes описывает состояние, которого нет уже несколько проходов:
  Accuracy/Progress 93.51% (строка 72–73), 173/210 точных и 37 ниже 100% / 25 ниже 70% (строка 76),
  `datacmp` 112 переменных (строка 78), «171 rows exact, 30 rows below 70%, 9 between 70 and 100%» (строка 180)
  и таблица из 24 функций ниже 70% (строки 217–242), хотя все они уже 100%. Текущий отчёт даёт
  99.920157% / 207 точных / 3 строки ниже 100% (`UpdateInfo`, `GenerateGoods`, `BlitBackground`), `datacmp` 111.
  Отдельно строка 1644 заявляет GenerateGoods 95.57%, тогда как в текущем отчёте 94.2788%.
  Нижние датированные секции (920–956, 1611–1651, 2534–2566, 2668–2707) актуальны и объясняют 3 текущих
  остатка, но противоречат верхней сводке. `toolchain_fingerprint.py --target TOWN` сейчас показывает
  ours `0x0b20ff x20` (20 module objects), а notes строки 6–11 говорят 19.
- **Доказательство:** `reports/reccmp/TOWN.json`: 207 строк `matching == 1.0`, 3 ниже 100%
  (`0x10006120` 0.972875, `0x1000b2e0` 0.942788, `0x100110b0` 0.916667), среднее 0.999201571;
  `reccmp-datacmp --target TOWN --all --verbose` → `TOWN.dll - Variables: 111. Issues: 0`;
  `toolchain_fingerprint.py --target TOWN` → ours `0xb20ff x20`.
- **Рекомендуемое действие:** привести `notes/town.md:49-91,177-245` к текущему состоянию
  (99.92%, 207/210, 3 остатка, 111 данных, 20 TU) и обновить/убрать устаревшую таблицу «rows below 70%»;
  в секции GenerateGoods указать актуальные 94.28% и текущий diff. History-детали оставить в git.

### B05-F02 — MINOR — TOWN — сдвинутые ссылки на строки `trade.cpp` в style-audit и notes

- **Файл/строки:** `docs/style-rules-audit.md:1066-1071,1077-1079` и `notes/town.md:2679,2688-2689`.
- **Суть:** перечислены «exact lines» `trade.cpp:381` (`priceDelta`), `:383` (`buyPrice`),
  `:384-386` (`sellPrice`), `:569-570`/`:577` (`CalcShipWeight`), `:806` (`wheel`), но фактически
  в текущем `sd1_source/TOWN/trade.cpp` это строки **379**, **380**, **381–383**, **566–567**, **574**, **803**
  (сдвиг на 2–3 строки). Строки 308 и 345 совпадают. Исключения `b_layout.cpp:9-11`, `TOWN.h:74`,
  `TOWN.cpp:291`, `f_font.cpp:178` указаны верно.
- **Доказательство:** `sd1_source/TOWN/trade.cpp:379` = `float priceDelta = static_cast<int>(g_priceModifier + g_tradeSkillBonus);`,
  `:380` = присваивание `m_buyPrice`, `:381-383` = `m_sellPrice`, `:566-567` = ветка ammunition в `CalcShipWeight`,
  `:574` = `m_selectedRow`, `:803` = `int wheel = static_cast<short>((wParam + 0u) >> 16) * 0.0083333338f;`.
- **Рекомендуемое действие:** обновить номера строк в §8.9 и в notes (после следующего форматирования/правок
  делать это автоматически/сверять).

### B05-F03 — NOTE — TOWN — 35 CRT `LIBRARY` маркеров отсутствуют в `TOWN_full.json` (34 символа нет в PDB)

- **Файл/строки:** `reccmp/annotations/TOWN.cpp` (178 `LIBRARY`-маркеров), `reports/reccmp/TOWN_full.json`
  (353 function rows = 210 module + 143 library).
- **Суть:** 35 `LIBRARY`-маркеров не попадают в full-отчёт, т.к. соответствующего символа нет в нашем PDB/сборке:
  например `0x10012172 nullsub_5`, `0x100125b0 found_bx`, `0x10012eae __cftoe_g`, `0x10014707 _fgetc`,
  `0x100154a9 _doexit`, `0x100156fa sub_100156FA`, `0x10016172 _parse_cmdline`, `0x10016f20 _memcpy_0`,
  `0x100183e8 _getSystemCP`, `0x10018d5c __unwind_handler`, `0x10019440 RtlUnwind` (у 34 из 35 сырой поиск
  имени в `sd1_source/BUILD/TOWN/analysis/TOWN.pdb` даёт 0 совпадений; это CRT/IDA-имена, не module code).
  Все 209 `FUNCTION`-маркеров и все 10 `VTABLE` присутствуют и спарены (210/210, 10/10 100%).
- **Доказательство:** сравнение адресов `LIBRARY`-маркеров каталога с адресами `TOWN_full.json`; для примера
  `0x100156fa` и `0x10012172` отсутствуют в `TOWN_full.json`; `--nolib` их не считает (canonical 210 rows).
  Вердикт toolchain для TOWN — `LIB-DIFF` (ref-only `0xc1c7b` x3, count diffs), т.е. это CRT/link closure,
  а не пропущенный код игры.
- **Рекомендуемое действие:** не блокер; при желании задокументировать в `notes/town.md`, что 35 CRT-only
  маркеров исключены из full-отчёта по CRT closure (или отметить `UNCOVERED`/library-заметкой), чтобы
  `unmarked-debt.md` и notes не расходились с фактическим full-отчётом.

### B05-F04 — MINOR — twn_fontoms — устаревшие имена базовых типов в `notes/twn_fontoms.md`

- **Файл/строки:** `notes/twn_fontoms.md:47,53-100,142-145` (упоминания `TWN_FONTOMS_BASE`, `TWN_IDF`,
  `TWN_VECTOR` и таблица символов `??0TWN_FONTOMS_BASE…`, `?Execute@TWN_FONTOMS_BASE…`).
- **Суть:** исходники, каталог и отчёт уже используют канонические `COMMON_H`-типы `GAME_ENTITY`, `IDF`, `CVECTOR`
  (например `TWN_FONTOMS.h:43` `class TWN_FONTOMS : public GAME_ENTITY`, `TWN_FONTOMS.h:62` `IDF m_file`,
  `TWN_FONTOMS.h:88` `CVECTOR m_tracePoints[...]`), а notes всё ещё называют базовый класс `TWN_FONTOMS_BASE` и перечисляют
  несуществующие в PDB символы. Код и приёмка 100% корректны; расходится только документация.
- **Доказательство:** `reports/reccmp/twn_fontoms.json` vtable-имена `GAME_ENTITY::\`vftable'`,
  `Entity`, `IDF`, `TWN_FONTOMS`; все 53 FUNCTION/LIBRARY-символа `reccmp/annotations/twn_fontoms.cpp`
  присутствуют в `sd1_source/BUILD/twn_fontoms/analysis/twn_fontoms.pdb` (0 missing); в исходниках
  `TWN_FONTOMS_BASE`/`TWN_IDF`/`TWN_VECTOR` не встречаются.
- **Рекомендуемое действие:** обновить терминологию и таблицу символов в `notes/twn_fontoms.md` под
  канонические `GAME_ENTITY`/`IDF`/`CVECTOR`.

### B05-F05 — NOTE — twn_fontoms — дублирующийся `#include` и literal extent локальной таблицы

- **Файл/строки:** `sd1_source/twn_fontoms/TWN_FONTOMS.h:9,28` (`#include "idf_reader.h"` дважды),
  `sd1_source/twn_fontoms/c_twn.cpp:400` (`char names[TWN_FONTOMS_ACTIONS][35] = {...}`).
- **Суть:** повторный include безвреден (header guard), но является мусором; второй размер локальной таблицы
  имён задан литералом `35`, который style-audit относит к heuristic `local_scratch_array` (не candidate).
  Это не хак ради очков и не меняет layout/код; отмечено как наблюдение.
- **Доказательство:** `TWN_FONTOMS.h:9` и `:28`; `style_rules_scan --module twn_fontoms --include-exempt`
  показывает `c_twn.cpp:400 likely_exempt local_scratch_array`; строка 400 содержит 35-строчную таблицу
  имён действий.
- **Рекомендуемое действие:** опционально удалить дублирующий include; для таблицы имён при желании ввести
  `TWN_FONTOMS_ACTION_NAME_LENGTH`/аналогичную decimal-константу при следующей правке (без изменения кодогенерации).

### B05-F06 — MINOR — CAMERA_FOLLOW — противоречивые/устаревшие числа в `notes/camera_follow.md`

- **Файл/строки:** `notes/camera_follow.md:7,19,128-129,143,194`.
- **Суть:** строка 143 указывает `Camera::Move` **95.94%**, тогда как шапка notes (строка 18) и отчёт дают
  **96.07%** (96.0725%). Строка 128–129 указывает нашу сборку `Execute` как «1593 ins», тогда как линейный
  дизассемблер текущей analysis DLL даёт **1588** инструкций (frame 0x644 указан верно; ref 1580/frame 0x640).
  Строки 7 и 19 перечисляют `datacmp` **4 variables** (`g_log`, `g_eventData`, `_TI1H`, `_TI2PAD`), а
  фактический `datacmp` — **9 variables** (добавлены 5 `GLOBAL` строковых массивов `g_func*Name`), что
  ниже в строке 194 указано верно.
- **Доказательство:** `reports/reccmp/CAMERA_FOLLOW.json` (`Camera::Move` 0.960725; 19 точных из 21);
  `reccmp-datacmp --target CAMERA_FOLLOW --all --verbose` → `CAMERA_FOLLOW.dll - Variables: 9. Issues: 0`;
  `reccmp/annotations/CAMERA_FOLLOW.cpp` содержит 5 `GLOBAL` строк; capstone по
  `sd1_source/BUILD/CAMERA_FOLLOW/analysis/CAMERA_FOLLOW.dll` (`0x10001420`, frame `sub esp,0x644`) даёт 1588 ins.
- **Рекомендуемое действие:** заменить 95.94→96.07, 1593→1588 (или убрать второстепенные счётчики),
  4→9 и полный список `datacmp`-переменных в шапке notes.

### B05-F07 — MINOR — CAMERA_FOLLOW — недокументированный `#pragma inline_depth(0)` в `c_move.cpp`

- **Файл/строки:** `sd1_source/CAMERA_FOLLOW/c_move.cpp:13-15`.
- **Суть:** внутри `NormalizeVector` стоит `#pragma inline_depth(0)` / `#pragma inline_depth()`
  (управление кодогенерацией/inlining). Это не запрещённый AGENTS правилом 1–8 приём и не меняет семантику,
  но в `notes/camera_follow.md` (строка 84–86 говорит лишь об inline-хелперах и out-of-line `CVECTOR(...)`)
  и в `docs/style-rules-audit.md` §8.31 этот pragma не упомянут; без пересборки не проверено, обязателен ли
  он для совпадения или является мёртвым. Другие модули (STATUS/nsea/WaterTrail) такие pragma-приёмы
  документируют в notes, здесь — нет.
- **Доказательство:** `sd1_source/CAMERA_FOLLOW/c_move.cpp:11-16`; grep `inline_depth` по
  `notes/camera_follow.md` пуст; `style_rules_scan --module CAMERA_FOLLOW --include-exempt` pragma не видит.
- **Рекомендуемое действие:** подтвердить необходимость pragma (сравнительной сборкой, когда это разрешено)
  и зафиксировать в `notes/camera_follow.md`/§8.31, либо убрать, если он не влияет на matching.

## 4. Проверено и чисто

### TOWN

- **Метрики и приёмка:** `reports/reccmp/TOWN.json`: 210/210 implemented, Accuracy/Progress 99.920157%,
  207/210 raw perfect, vtables 10/10 `matching=1.0`; `datacmp` 111 variables / 0 issues; `verexp` exit 0;
  `annotations_lint.py --strict` exit 0. `ref_inventory --check-catalogue` сообщает `module bodies: 182,
  marked: 387` и отсутствие missing module body; `blindspots`: 0 blind procedures/bytes, `gap-unexplained: 0`,
  7 outside-IDA starts 0 strong; `structure_audit`: module range 0x10001000..0x10012150 — только
  документированные padding/table-edge спаны; сильных structure-only стартов нет.
- **Rule 3 фиксы (проверены семантически и сканером):** `shipyard.cpp:512` (`classModifier * 0.5f`),
  `:1056` (`static_cast<short>((wParam + 0u) >> 16)` — соответствует ref `shr; movsx`, одна семантическая
  каст-операция), `:1086` (`m_hullTarget * (float)m_hullMax * 0.01f`); `trade.cpp:308` (два одиночных
  float-каста в делении), `:345-346` (`signed char`), `:379` (int-сложение `dword` с приведением к
  `int` перед неявным int→float, соответствие ref `add; fild`), `:380-383` (float→int через один
  `static_cast<int>`), `:566-567,574` (одиночный float-каст на втором int-операнде), `:803`
  (`static_cast<short>((wParam + 0u) >> 16)` + неявное float→int). Стеков/цепочечных `static_cast` нет,
  `style_rules_scan` rule 3 = 0; все 11 правились как одиночная каст-операция или неявное повышение.
- **Write-only parse sinks:** `b_layout.cpp:9-14` (`x2`, `y1`, `x1`, `entryId`) — сверено с
  `ref/rea/ida/TOWN/asm/10008220.asm`: `sscanf` получает 4 живых стековых слота `var_3C/38/34/40`,
  после вызова читается только `var_40` (`entryId`, трижды `mov eax,[esp+44h+var_40]`);
  `entryId` используется для индексации `g_decorImages[entryId][0/3/2]`, три координаты write-only.
  Имена соответствуют соседнему `TWN_LoadLayoutRect` и не являются dummy-переменными (адреса передаются
  в API `sscanf`); исключение §8.9 обосновано, не хак.
- **Flexible-tail `entries[1]`:** `TOWN.h:74`; `ref/rea/ida/TOWN/asm/10008460.asm` подтверждает
  `lea ebx,[edi+4]`, шаг `add ebx,314h` и индексацию `lea eax,[edi+ecx*4+4]` — исключение §8.9 обосновано.
- **Жёсткие правила:** в 25 исходниках TOWN нет `//`/`/*` комментариев, `__FILE__`/`__LINE__`, NUL-байтов;
  все файлы ASCII (0 non-ASCII) и CRLF; byte patches отсутствуют; `__asm` только в
  `TOWN.cpp:291` (`TOWN::Realize`, allowlist AGENTS rule 4) и `f_font.cpp:178` (`TWN_FONT::BlendSurfaces`,
  allowlist); intrinsics/`__declspec` вне стандартных dllexport/типов не найдены; raw pointer arithmetic,
  dummy/volatile, cast chains, byte-walking сканером и выборочно глазами — чисто; `goto` только cleanup
  (`a_idf.cpp`, `d_path.cpp`, classify scanner likely_exempt).
- **Аннотации/данные:** 209 `FUNCTION`-маркеров (210-я строка — автоматический `DllEntryPoint`) и 10
  `VTABLE`; все `FUNCTION`-символы присутствуют в `TOWN.pdb`; folded-маркеры `0x10001010/0x10001020/0x10001030`
  (`CreateState/LoadState/ProcessMessage`), `0x1000E9D0` (`??1UI_MANAGER`), `0x10010DF0` (`SetEnabled`)
  проверены по PDB/отчёту; vtable-имена и адреса совпадают с отчётом (10/10 100%).
- **Оригинальные баги:** записи #31, #61, #65, #153–#160 присутствуют в `docs/original-engine-bugs.md`;
  выборочно сверены с текущими строками (`b_layout` parse, `e_2d.cpp:397-418` `TWN_LoadImage` путь/кэш,
  `trade.cpp:196-198,223-233` unbounded `.gst` списки, `trade.cpp:257-259` пять `%d`, `TOWN.cpp:359-372`
  fall-off non-void, `f_font.cpp:347` vsprintf) — поведение сохранено.
- **Строки ниже 100%:** все 3 объяснены в notes (см. таблицу выше) и подтверждены по вызовам/ветвям и
  `ref` asm; не являются пропущенной логикой.

### twn_fontoms

- **Метрики/структура:** 36/36 implemented, 100.00% Accuracy/Progress, 36/36 raw 100%, 4/4 vtable 100%,
  12/12 data 0 issues, `verexp` exit 0, `annotations_lint` clean; `blindspots`: 173 procedures,
  48 annotated at start, 125 blind (все CRT/library), `gap-unexplained: 1 (0 with non-padding bytes)`;
  `structure_audit`: module range `0x10001000..0x10002e00` — **0** spans, `structure_only_strong: []`;
  unexplained spans only CRT region (>=0x10005977). `ref_inventory --check-catalogue`: module bodies 18,
  marked 53, no missing module body.
- **Исключение `f2`:** `TWN_FONTOMS.h:50`/`c_twn.cpp:393`; PDB содержит `?f2@TWN_FONTOMS@@UAEKK@Z`,
  vtable `TWN_FONTOMS` 0x10009110 100%; исключение §8.28 обосновано (vtable/PDB identity).
- **Жёсткие правила:** 4 исходника + заголовок: нет комментариев, нет `__FILE__`/`__LINE__`, ASCII/CRLF,
  нет `__asm`/intrinsics, нет raw pointer arithmetic (rule1=0), dummy/volatile (rule2=0), cast chains
  (rule3=0), goto (rule5=0), byte-walking (rule7=0), magic — только документированные exceptions/local scratch;
  `TWN_WORD_FLOAT` — естественный bit-pun union, соответствует ref spill/reload; `TWN_ACTION` `unk_20`
  и `pad_*` — допустимые layout placeholders.
- **Аннотации/данные:** 36 `FUNCTION`, 17 `LIBRARY`, 4 `VTABLE`, 12 `GLOBAL`, 51 `STRING`; все 53
  FUNCTION/LIBRARY-символа присутствуют в `sd1_source/BUILD/twn_fontoms/analysis/twn_fontoms.pdb`;
  vtable-имена/адреса совпадают с отчётом (4/4); `LoadActions`/`ProcessMessage` размечены верно.
- **Оригинальные баги:** #64 (`sscanf` NULL `speed` в `c_twn.cpp:468`), #196 (`strlen(FindField("name"))`
  без NULL в `c_twn.cpp:443`), #197 (Init продолжает с неинициализированным `m_actions` после `LoadActions`,
  `c_twn.cpp:43-90,437-473`), #198 (`ProcessMessage` не проверяет `m_target`, `c_twn.cpp:108-115`),
  #199 (`CheckZombi/CheckMan` не проверяют `GetEntity`, `c_twn.cpp:137,180`), #200 (`IDF::Open` не
  закрывает handle на ошибках `ReadHeader`/`LoadIndex`, `a_base.cpp:71-86`) — все записи есть и
  поведение сохранено. Новых подтверждённых багов не найдено.

### CAMERA_FOLLOW

- **Метрики/структура:** 21/21 implemented, 98.9402% Accuracy/Progress, 19/21 raw perfect, 3/3 vtable 100%,
  9/9 data 0 issues, `verexp` exit 0, `annotations_lint` clean; `blindspots`: 238 procedures, 34 annotated,
  204 blind (CRT/library at/after 0x10005940), `gap-unexplained: 3 (1 with non-padding bytes)`;
  `structure_audit`: module range 0x10001000..0x10005940 — только 1-байтовый documented edge
  `0x10003cdb` (trailing high byte `0x10` jump-table dword, проверено сырыми байтами `10 8b 37 00 10 6b 37 00 10`),
  code-спанов и strong structure-only стартов в module range нет; code-спаны 0x10007245/0x10009385 — CRT.
- **AUDIT-GAPS-P0 (сверка с baseline §4C):** non-padding gap `0x10003cc0..0x10003d40`
  (128 B) — это две switch-таблицы `Camera::ProcessMessage(dword,dword,dword)`:
  jump `jpt_10003717` `0x10003cc0..0x10003cdc` (7 dwords, диспетчер `0x10003711`/`0x10003717`)
  + index `loc_10003CDC` `0x10003cdc..0x10003cf8` (28 B); jump `jpt_10003BAC`
  `0x10003cf8..0x10003d18` (8 dwords, диспетчер `0x10003ba6`/`0x10003bac`) + index
  `sub_10003D18` `0x10003d18..0x10003d37` (31 B) + 9 B `0x90` padding. Пропущенного тела
  нет; `0x10003cdb` — старший байт dword `0x1000376b`. Адрес `0x10003cc0` внесён в
  comment каталога и notes; повторный `blindspots`: `gap-unexplained: 2 (0 non-padding)`.
- **Residues:** см. таблицу выше; `Execute` — 9 hunks, 40/40 calls, 79/79 branches, документированные
  CVECTOR temp/frame/dead-fst/scheduling отличия; `Move` — 1 hunk, 13/13 calls, 8/8 branches, только
  коммутативные `fld/fmul` operand swaps (26 ref instr). Ни один вызов/ветвь/обработчик не пропущен.
- **Исключение `params[1]`:** `CAMERA_FOLLOW.h:42`; payload после `MESSAGE_HEAD` читается курсором
  `payloadPtr += CAMERA_FOLLOW_MESSAGE_HEAD_WORD_COUNT` (`b_camera.cpp:788-930`), все 6 case-веток
  ProcessMessage(pData) 100%; §8.31 обосновано (гибкий payload message).
- **Жёсткие правила:** 4 `.cpp` + `.h`: комментариев нет, `__FILE__`/`__LINE__` нет, ASCII/CRLF, нет
  `__asm`/intrinsics, нет byte patches; scanner rule1–7 = 0; `#pragma inline_depth(0)` — см. F07;
  `#pragma inline_depth(0)` не запрещён правилами, но недокументирован. `CAMERA_FOLLOW_WORD` union —
  natural bit-pun, `params[1]` — flexible-tail, `pad_*` — layout.
- **Аннотации/данные:** 21 `FUNCTION`, 13 `LIBRARY`, 3 `VTABLE`, 4 `GLOBAL`, 25 `STRING`; все
  FUNCTION-символы (и LIBRARY кроме автоматического `DllEntryPoint`) присутствуют в `CAMERA_FOLLOW.pdb`;
  folded-маркеры (`0x10001070 LoadState`, `0x100013D0 ??_GCamera`, `0x100046B0 GAME_ENTITY::Realize`)
  проверены по PDB/отчёту; vtable 3/3 100% (`GAME_ENTITY`, `Entity`, `Camera`).
- **Оригинальные баги:** #22 (`bestPoint` неинициализирован, `b_camera.cpp:162,257-266`) и #360–#366
  (`c_move.cpp:63-67` unchecked `hitEntity`; `b_camera.cpp:224-260` unchecked `GetTrack`; `d_trace.cpp:26-29`;
  `b_camera.cpp:504-519` `entity->m_owner` до проверки; `b_camera.cpp:647-665` `attachedEntity`;
  `b_camera.cpp:674-687,846-855` `GetTrack`; `b_camera.cpp:26-31` `api->GetLog` до `!m_api`) присутствуют
  в `docs/original-engine-bugs.md` (строки 383–400, 3626–3673) и сохранены в коде. Отдельно проверена
  формула `Camera::trace` (`d_trace.cpp:65-66`, `ref/rea/ida/CAMERA_FOLLOW/asm/10005280.asm:329-355`):
  `(signedDelta*2)/(signedDelta-mirrorDelta)-1` алгебраически даёт высоту плоскости в точке (x,z), т.е.
  не пропущенный баг, а исходный расчёт; в `original-engine-bugs.md` не требует новой записи.

## 5. Непроверенные подозрения и ограничения

- **Сборка не запускалась** (по ограничению ревью); все выводы о метриках взяты из существующих
  `reports/reccmp/*.json` и подтверждены анализом текущих исходников/analysis DLL через capstone/pefile.
  `#pragma inline_depth(0)` в `c_move.cpp` (F07) и его влияние на matching инструментально не перепроверены.
- **Не пересматривались** построчно все 25 файлов `sd1_source/TOWN/` (прочитаны полностью малые файлы
  и ключевые участки `TOWN.cpp`, `e_2d.cpp`, `f_font.cpp`, `g_uifw.cpp`, `d_path.cpp`, `shipyard.cpp`,
  `trade.cpp`, `b_layout.cpp`; жёсткие правила и сканер прогнаны по всем файлам). Для `twn_fontoms` и
  `CAMERA_FOLLOW` прочитаны все исходники и заголовки целиком.
- **`ref_inventory.py --target … --check-catalogue`** — штатный запуск инструмента перезаписал
  git-игнорируемые `reports/inventory/{TOWN,twn_fontoms,CAMERA_FOLLOW}.json`; tracked-файлы, git-индекс,
  `sd1_source/`, `notes/`, `docs/`, `reccmp/` не изменялись.
- **Не запускались** повторно `reccmp-reccmp`/`reccmp-vtable`/`build_debug_vc6.py` (пересборка не
  требуется и запрещена условиями ревью); vtable-процент взят из канонических JSON (`10/10`, `4/4`, `3/3`
  `matching=1.0`), `datacmp`/`verexp`/`annotations_lint` проверены фактическим запуском read-only утилит.
- **Ограничение `structure_audit`:** для TOWN в module range остаются документированные
  padding/table-edge спаны (`0x10001c01`, `0x10001c17`, `0x1000dd63`, `0x1000e6bd`), для CAMERA_FOLLOW —
  `0x10003cdb`; сырые байты подтверждают, что это high-byte таблиц переходов/выравнивание, не пропущенный
  код. Для twn_fontoms `gap-unexplained: 1 (0 with non-padding bytes)` относится к CRT-региону.

## 6. Открытые вопросы

1. **TOWN:** обновить `notes/town.md` (F01) и ссылки в style-audit (F02); решить, считать ли 35 CRT
   `LIBRARY`-маркеров без пары в full-отчёте допустимым CRT closure или требующим явной пометки/записи в
   `notes/town.md` (F03).
2. **twn_fontoms:** обновить устаревшую терминологию notes (F04); тривиальный дубль include (F05) —
   по желанию.
3. **CAMERA_FOLLOW:** исправить числа в notes (F06); подтвердить/задокументировать или удалить
   `#pragma inline_depth(0)` в `c_move.cpp` (F07).
