# Ревью декомпиляции — пачка B04-STATUS (STATUS, ISLAND, coordinator)

- **Дата:** 2027-01-01
- **Рабочая папка:** `D:\sea-dogs-1-reconstructed` (worktree не создавался)
- **SHA HEAD:** `901cec5fb5e5c0b6683d63331b333452833a8763`
- **Состояние дерева на входе/выходе:** `?? docs/decompilation-review.md`; новый файл этого ревью — `reviews/B04-STATUS.md`. Отслеживаемые файлы, `sd1_source/`, `reccmp/`, git-индекс не изменялись. Read-only проверки `ref_inventory --check-catalogue` по побочному эффекту переписали git-ignored `reports/inventory/<T>.json` (содержимое — детерминированный вывод инструмента).
- **Состав пачки (docs/decompilation-review.md §4):** `STATUS` (229 строк отчёта), `ISLAND` (40), `coordinator` (24); всего 293 строки.
- **Режим:** строго read-only; сборки/линковки не запускались. Для проверки актуальности использованы существующие accepted/analysis сборки и read-only запуски `reccmp-reccmp --nolib`, `reccmp-datacmp`, `reccmp-verexp`, `reccmp-vtable`.

## Сводка по модулям

| Модуль | Accuracy / Progress | Implemented / function_count | Вердикт | Находки (B/M/m/N) | Кратко |
|---|---|---|---|---|---|
| `STATUS` | 99.965528% / 99.965528% (99.97% в отчёте) | 229 / 229 | **FINDINGS** | 1 / 3 / 2 / 0 | 2 строки ниже 100%: `STATUS::Execute` 98.92% — обоснованный residue; `LOCALIZED_PATH::ResolveIni` 93.19% — residue объяснён неверно, закрывается формой из ISLAND. Нет маркера для 0x1001471d при строке в каноническом отчёте. Не записаны два оригинальных бага (GetLog до null-check, IDF leak). Notes устарели в счётчиках/именах. |
| `ISLAND` | 100.00% / 100.00% | 40 / 40 | **FINDINGS** | 0 / 1 / 2 / 1 | Все 40 строк и 6 vtables 100%, стилевые исключения (1) доказаны, PE-аудит чист. Не записан оригинальный баг `IDF::Open`/`LoadIndex` (утечки/неограниченный `strcpy`). Notes устарели (счётчики datacmp/маркеров, старые имена классов). |
| `coordinator` | 100.00% / 100.00% | 24 / 24 | **FINDINGS** | 0 / 1 / 1 / 0 | Все 24 строки и 2 vtables 100%, стилевое исключение (1) доказано, PE-аудит чист. Не записан оригинальный баг: деструктор разыменовывает `m_service`/`m_api` при неудачном `Init` (engine удаляет сущность). Notes содержат устаревшие имена симфолов. |

Примечание к метрикам: значения взяты из `reports/reccmp/<T>.json` (`function_count`, сумма `matching` по `type=1`; `STATUS` — 228.921059533/229 = 99.965528180%, `ISLAND` — 40/40, `coordinator` — 24/24) и подтверждены live-запуском `reccmp-reccmp --nolib` (`STATUS`: 229/229, 99.97%; `ISLAND`: 40/40, 100.00%; `coordinator`: 24/24, 100.00%). `reccmp-datacmp`: `STATUS` 212 variables / 0 issues, `ISLAND` 5 / 0, `coordinator` 10 / 0; `reccmp-verexp` пуст; `reccmp-vtable`: 12/6/2 таблиц, 100%.

### Строки ниже 100% (STATUS)

| Адрес | Строка | Matching | Разбор |
|---|---|---:|---|
| 0x10004ae0 | `STATUS::Execute` | 0.98915989 (98.92%) | **Подтверждённый residue**, обоснован в `notes/status.md:1846-1873`: в `notes` и diff ровно 2 участка перестановки вычисления `g_playerCrewPtr`/`g_playerRankNumPtr` относительно `strcpy` + 1-байтное смещение ветки; обработчики SEH, вызовы и ветвления совпадают. |
| 0x10010090 | `LOCALIZED_PATH::ResolveIni` | 0.93189964 (93.19%) | **Residue не обоснован как VC6 tie** — см. находку B04-M1; ref-тело инструкционно идентично ISLAND 0x10001300, который закрыт в 100% чистой формой. |

## Подтверждённые находки

### B04-B1 — BLOCKER: отсутствует обязательный маркер для 0x1001471d (`__DllMainCRTStartup@12`)

- **Модуль:** `STATUS`
- **Файл:** `reccmp/annotations/STATUS.cpp:3066-3069` (маркеров `0x10014665`/`0x100147ba` подряд, маркера `0x1001471d` нет во всём файле); `reports/reccmp/STATUS.json` (строка 0x1001471d); `notes/status.md:22,30`.
- **Суть:** В каноническом отчёте `STATUS` присутствует строка `0x1001471d __DllMainCRTStartup@12` (`type=1`, matching 1.0), и она входит в `function_count = 229`. При этом в каталоге нет ни одного маркера `FUNCTION`/`LIBRARY`/`STUB` на этот адрес; `FUNCTION`-маркеров в файле 228 (а не 229, как написано в `notes/status.md:22`; строка 30 того же файла уже говорит 228). `ref_inventory` классифицирует тело 0x1001471d как `library` (`reports/inventory/STATUS.json`: `DllEntryPoint`, size 157, class library). У аналогов в других модулях пачки этот же CRT-startup помечен `LIBRARY`: `reccmp/annotations/ISLAND.cpp:110-111` (`0x10003438 __DllMainCRTStartup@12`), `reccmp/annotations/coordinator.cpp:75-76` (`0x10001ce5 __DllMainCRTStartup@12`).
- **Доказательство:** `ref/rea/ida/STATUS/asm/1001471D.asm` (157 байт, `DllEntryPoint`); `reports/reccmp/STATUS.json` (row 0x1001471d, type 1); `reports/reccmp/STATUS_full.json` (row есть, 229 function rows); подсчёт маркеров `reccmp/annotations/STATUS.cpp`: FUNCTION 228, LIBRARY 217, VTABLE 12; `ref_inventory --target STATUS --check-catalogue` проходит только потому, что проверяет лишь `class == module` (`tools/recon/ref_inventory.py:230-245`). Это нарушает план (acceptance: «every real reference function carries a FUNCTION/LIBRARY/STUB marker») и утверждение `docs/unmarked-debt.md` об отсутствии незамаркированных тел; строка CRT-стартапа фактически считается модульной строкой.
- **Рекомендуемое действие:** добавить `// LIBRARY: STATUS 0x1001471d SYMBOL` и `// __DllMainCRTStartup@12` (если владелец не решит иначе), перегенерировать `STATUS`-отчёты и синхронизировать `notes/status.md`/`plan.md`/`docs/INDEX.md` (ожидаемо `function_count` станет 228 и 228/228; проверить, что `--nolib` и `unmarked-debt` остаются чистыми).

### B04-M1 — MAJOR: `LOCALIZED_PATH::ResolveIni` (STATUS) — устаревшее/противоречивое объяснение остатка; строка закрываема формой из ISLAND

- **Модуль:** `STATUS`
- **Файл:** `sd1_source/STATUS/u_path.cpp:84-125`; сравнить `sd1_source/ISLAND/b_path.cpp:87-127`; `notes/status.md:198-229`.
- **Суть:** В `notes/status.md:221-229` остаток 93.19% объявлен VC6 scheduling/register tie (`mov ebp`/`mov edx` до `rep stosd`, `GetPrivateProfileStringA` IAT-hoist в `ebx`). Однако ref-тело `STATUS` 0x10010090 (384 байта) после нормализации адресов и строковых смещений **инструкционно совпадает строка-в-строку** с `ISLAND` `LOCALIZED_PATH::ResolveIni` 0x10001300 (384 байта, 139/139 нормализованных инструкций; diff только адреса целей переходов и смещения строк `"#"`, `"main"`). В `ISLAND` этот же ряд закрыт в 100.00% формой с файловым `static __inline char *ExtractIniToken(...)` (`sd1_source/ISLAND/b_path.cpp:87-101`) и раздельными `strncat`/`next` (`:103-127`), при том же `/Ob2` и `/Gy` на `b_path.cpp`. В `STATUS` используется ручное встраивание извлечения ключа и другой порядок объявлений (`mark`/`cursor` после `memset`), что и даёт лишние проходы/hoist. Утверждение notes о неустранимом компиляторном tie противоречит существующему в этом же дереве 100%-решению для идентичного ref-тела.
- **Доказательство:** `ref/rea/ida/STATUS/asm/10010090.asm` vs `ref/rea/ida/ISLAND/asm/10001300.asm` (нормализованный diff: 139 строк, только адреса/строки); `reports/reccmp/ISLAND.json` 40/40 100.00%; `reports/reccmp/STATUS.json` (0x10010090, 0.93189964); diff в `reports/reccmp/STATUS_full.json` (CHUNK 0/1 показывает ровно prologue hoist и `call ebx`).
- **Рекомендуемое действие:** перенести в `STATUS/u_path.cpp` чистую форму `ExtractIniToken`/`ResolveIni` из `ISLAND/b_path.cpp` (сохранив `extern char g_iniKeyDelim` STATUS), пересобрать `STATUS` и перемерить; обновить `notes/status.md` (закрыть residue вместо объяснения tie). Это не read-only правка и требует отдельной команды владельца.

### B04-M2 — MAJOR: пропущенный оригинальный баг: `STATUS::Init` вызывает `api->GetLog()` до проверки `api` на NULL

- **Модуль:** `STATUS`
- **Файл:** `sd1_source/STATUS/s_status.cpp:47` (`g_log = (LOG *)api->GetLog();`) и `s_status.cpp:52` (`if (!api) return 0;`).
- **Суть:** При `__api == NULL` код сначала разыменовывает `api` через виртуальный `GetLog()` и только затем проверяет NULL. В оригинальном движке это такой же дефект, как уже записанные `FORT::Init` (#322), `CSmokeContainer::Init` (#231), `Camera::Init` (#366) и `cam_twn::Init` (#379), но для `STATUS` записи в `docs/original-engine-bugs.md` нет (поиск по `STATUS::Init`, `0x10004500`, `GetLog` не находит; список STATUS-записей: #7, #15, #17, #46, #61, #65, #84, #85, #86, #87).
- **Доказательство:** `ref/rea/ida/STATUS/asm/10004500.asm`: `0x10004520 mov esi,[ebp+Block]`, `0x10004526 mov ecx,esi`, `0x10004528 mov eax,[esi]`, `0x1000452d call dword ptr [eax+30h]` — до `0x10004540 test esi,esi`. Поведение в нашем коде сохранено (строка `STATUS::Init` 1.0), но дефект не задокументирован.
- **Рекомендуемое действие:** добавить запись в `docs/original-engine-bugs.md` (модуль, `STATUS::Init`, `0x10004500`, путь, эффект — access violation при NULL api, поведение сохранено для соответствия `ref/`).

### B04-M3 — MAJOR: пропущенный оригинальный баг: `STATUS` `IDF::Open`/`LoadIndex` — утечки handle/offsets и неограниченный `strcpy`

- **Модуль:** `STATUS`
- **Файл:** `sd1_source/STATUS/a_idf.cpp:25-47` (`IDF::Open`: `goto fail` на строках 31/36 возвращает 0 без `CloseHandle`; `if (!LoadIndex()) return 0;` на 37-38 тоже без закрытия; `strcpy(m_filename, filename)` на 40 без ограничения), `a_idf.cpp:50-70` (`IDF::LoadIndex`: при отказе `m_keys` на 61-62 оставляет выделенный `m_offsets`).
- **Суть:** Это тот же дефект, который уже зафиксирован для шести других копий IDF (#81 ENGINE, #170 CANNON, #200 TWN_FONTOMS, #222 SQUAD_CONTROL, #344 NAVIGATOR, #373 FANTOMS), но копия `STATUS` в `docs/original-engine-bugs.md` отсутствует (STATUS-записи перечислены выше; `INFO`-поиск `IDF::Open` + STATUS не даёт записи).
- **Доказательство:** `ref/rea/ida/STATUS/asm/100011A0.asm`: возвраты 0 на `0x10001206` (после `ReadFile` fail) и `0x10001216` (после `LoadIndex` fail) без `CloseHandle`; inline `rep movsd/rep movsb` `m_filename` на `0x10001231..0x10001240` без границы. `ref/rea/ida/STATUS/asm/100012D0.asm`: возвраты 0 на `0x10001313`/`0x1000132e` без освобождения ранее выделенного массива. Поведение в исходниках сохранено (строки 100%).
- **Рекомендуемое действие:** добавить запись в `docs/original-engine-bugs.md` с адресами `0x100011a0`/`0x100012d0`, эффектом (утечка handle/offsets, возможное переполнение `m_filename`) и статусом «preserved verbatim».

### B04-M4 — MAJOR: пропущенный оригинальный баг: `ISLAND` `IDF::Open`/`LoadIndex` — те же утечки и неограниченный `strcpy`

- **Модуль:** `ISLAND`
- **Файл:** `sd1_source/ISLAND/d_idf.cpp:34-57` (`Open`: `goto fail` на 40/45, `if (!LoadIndex()) return 0;` на 46-47 без `CloseHandle`; `strcpy(m_filename, filename)` на 49), `d_idf.cpp:74-99` (`LoadIndex`: отказ `m_keys` на 85-86 оставляет `m_offsets`).
- **Суть:** В `docs/original-engine-bugs.md` для `ISLAND` есть только записи #9 (`LoadContext`), #87 (`ProcessMessage` overflow), #100/#101 (`LoadModels`), но нет записи о дефектах IDF-копии `d_idf.cpp`, хотя аналогичные копии в других модулях документированы (#81, #170, #200, #222, #344, #373).
- **Доказательство:** `ref/rea/ida/ISLAND/asm/10002A20.asm`: возвраты 0 на `0x10002a82` (ReadFile fail) и `0x10002a94` (LoadIndex fail) без `CloseHandle`; `0x10002a99..0x10002ac0` — неограниченный inline `strcpy(m_filename, filename)`. `ref/rea/ida/ISLAND/asm/10002B50.asm`: возврат 0 на `0x10002bad` при отказе `m_keys` без освобождения `m_offsets` (выделен на `0x10002b80`). Поведение в исходниках сохранено (строки 100%).
- **Рекомендуемое действие:** добавить запись в `docs/original-engine-bugs.md` (`ISLAND`, `0x10002a20`/`0x10002b50`) и отметить preserved verbatim.

### B04-M5 — MAJOR: пропущенный оригинальный баг: деструктор `COORDINATOR` разыменовывает неинициализированные/NULL `m_service` и `m_api`

- **Модуль:** `coordinator`
- **Файл:** `sd1_source/COMMON_H/coordinator.h:26-30` (inline-деструктор: `m_service->RemoveLight(m_nodeHandle); m_api->SetWatcher(0, m_id, 0);` без проверок), `sd1_source/coordinator/coordinator.cpp:38-57` (конструктор не инициализирует `m_api`/`m_service`), `coordinator.cpp:59-68` (`Init` пишет `m_api = (VAPI *)api;` до `if (!api) return 0;`; при отказе `GetService` возвращает 0 с `m_service == 0`, при `api == 0` `m_service` остаётся мусором).
- **Суть:** ENGINE при неудачном `entity->Init(...)` вызывает `_DeleteEntity(entity->m_fields.m_id, 1)` (`sd1_source/ENGINE/g09_layer.cpp:621,636-638`), то есть вызывает деструктор `COORDINATOR`; деструктор первым действием вызывает `m_service->RemoveLight(...)`. При `GetService(...,2) == NULL` это NULL-deref (а при `api == NULL` — разыменование мусора). В `docs/original-engine-bugs.md` для `coordinator` записаны только #290–#293; этого дефекта нет.
- **Доказательство:** `ref/rea/ida/coordinator/asm/10001080` (деструктор): `0x10001083 mov ecx,[esi+8Ch]`, `0x10001096 mov eax,[ecx]`, `0x10001098 call dword ptr [eax+9Ch]` — без `test ecx,ecx`; далее `0x1000109e mov ecx,[esi+88h]` и вызов `[eax+0F8h]`. Конструктор `0x100010e0..0x10001171` не записывает `+0x88`/`+0x8C` (в `ref/rea/ida/coordinator/asm/10001000.asm`). `Init` `ref/rea/ida/coordinator/asm/10001180.asm`: `0x10001189 mov [esi+88h],ecx` до `test`/`jnz`; `0x100011b1 mov [esi+8Ch],eax` и возврат 0 на `0x100011bb` при NULL. Метрика `coordinator` 24/24 100% — поведение сохранено.
- **Рекомендуемое действие:** добавить запись в `docs/original-engine-bugs.md` (`COORDINATOR::~COORDINATOR`/`Init`, `0x10001080`/`0x10001180`, эффект — падение при удалении сущности после неудачного `Init` или без него).

### B04-m1 — MINOR: `notes/status.md` содержит устаревшие и противоречащие фактам значения

- **Модуль:** `STATUS`
- **Файл:** `notes/status.md:6,22-23,30,73-74,109,504,1060,1928`.
- **Суть:** Счётчики не приведены к текущему состоянию: `datacmp` указан как 121 (строка 6) и 207 (23, 1928 variable list), фактически live `reccmp-datacmp` — 212 variables / 0 issues (и финальный раздел style-audit на строке 2025 уже пишет 212); маркеры каталога указаны как 208 GLOBAL / 873 STRING (30), фактически 213 / 869; в строке 22 сказано «229 FUNCTION markers», в строке 30 — 228, фактически 228 (суть — B04-B1); в строках 73–74/109/504 folded-имя 0x10001000 указано `?LoadState@Entity@@UAEKK@Z`, тогда как текущие каталог/PDB содержат `?f2@Entity@@UAEKK@Z` (отчёт показывает `Entity::ProcessMessage(unsigned long)`; строка 1060 сама упоминает f2).
- **Доказательство:** `reports/reccmp/STATUS.json`; подсчёт маркеров по `reccmp/annotations/STATUS.cpp`; строка `?f2@Entity@@UAEKK@Z` в `sd1_source/BUILD/STATUS/analysis/STATUS.pdb`; вывод `reccmp-datacmp --target STATUS --all --verbose` («Variables: 212. Issues: 0»).
- **Рекомендуемое действие:** заменить устаревшие значения в `notes/status.md` текущими (212 variables, 213 GLOBAL/869 STRING, актуальные folded-имена, 228 FUNCTION / 229 строк после решения по B04-B1).

### B04-m2 — MINOR: `notes/island.md` содержит устаревшие счётчики и имена типов

- **Модуль:** `ISLAND`
- **Файл:** `notes/island.md:5,15,20,32,44,96-128,176`.
- **Суть:** Указано `datacmp 49 variables / 0 issues` и `49 GLOBAL`/`2 STRING` маркеров; фактически live `reccmp-datacmp` — `ISLAND.dll - Variables: 5. Issues: 0`, а в `reccmp/annotations/ISLAND.cpp` 5 GLOBAL и 46 STRING. В таблице функций/описании остались устаревшие имена классов `ISLAND_BASE`, `ISLAND_PATH`, `ISLAND_FORT_DATA`, `ISLAND_FORT_TIME` и символы `??0ISLAND_BASE...`/`??1ISLAND_PATH...`, тогда как текущие исходники/PDB/аннотации используют `GAME_ENTITY`, `LOCALIZED_PATH`, `PLAYER`, `GAME_DATE` (`ISLAND.h:83-134`, `reccmp/annotations/ISLAND.cpp:1-112`).
- **Доказательство:** вывод `reccmp-datacmp` для ISLAND; подсчёт маркеров `reccmp/annotations/ISLAND.cpp` (FUNCTION 40, LIBRARY 13, GLOBAL 5, STRING 46, VTABLE 6); live `reccmp-reccmp --nolib` 40/40 100%.
- **Рекомендуемое действие:** обновить счётчики и имена в `notes/island.md` (поведение и приёмка не затронуты).

### B04-m3 — MINOR: `notes/coordinator.md` содержит устаревшие mangled-имена folded-заглушек

- **Модуль:** `coordinator`
- **Файл:** `notes/coordinator.md:53-54,58,61-62,245-247,273`.
- **Суть:** В notes указаны `?Init@COORDINATOR@@UAEKPAX@Z`, `?ProcessMessage@Entity@@UAEKPAE@Z`, `?ProcessMessage@Entity@@UAEKKKK@Z`, `?ProcessMessage@COORDINATOR@@UAEKPAE@Z`, `?ProcessMessage@COORDINATOR@@UAEKKKK@Z`; текущие `reccmp/annotations/coordinator.cpp` и analysis PDB содержат варианты с возвратом `J`/`H`: `?Init@COORDINATOR@@UAEHPAX@Z`, `?ProcessMessage@Entity@@UAEJPAE@Z`, `?ProcessMessage@Entity@@UAEJKKK@Z`, `?ProcessMessage@COORDINATOR@@UAEJPAE@Z`, `?ProcessMessage@COORDINATOR@@UAEJKKK@Z`. Имена в каталоге/PDB соответствуют отчёту (24/24 100%), устарел именно текст notes.
- **Доказательство:** `reccmp/annotations/coordinator.cpp:11-33`; проверка наличия всех FUNCTION-символов в `sd1_source/BUILD/coordinator/analysis/coordinator.pdb` (все найдены, кроме CRT `nullsub_1`).
- **Рекомендуемое действие:** синхронизировать mangled-имена в `notes/coordinator.md` с текущими PDB/аннотациями.

### B04-m4 — MINOR: `docs/original-engine-bugs.md` — устаревшие ссылки файл:строка/имена в записях B04

- **Модули:** `STATUS`, `ISLAND`, `coordinator`
- **Файл:** `docs/original-engine-bugs.md:113-126` (#7), `138-151` (#9), `298-301` (#17), `866-868` (#46), `1632-1634` (#87), `1750-1755` (#101), `3110-3136` (#290–#293).
- **Суть:** Поведение в исходниках сохранено, но доказательная привязка записей устарела после рефакторингов: #7 — `u_path.cpp:527-560` вместо текущих `530-561`, класс/символ `STATUS_PATH::GetPairScaled` / `?GetPairScaled@STATUS_PATH@@...` вместо текущих `LOCALIZED_PATH::GetPairScaled` / `?GetPairScaled@LOCALIZED_PATH@@...` (`reccmp/annotations/STATUS.cpp:2714`), и упомянутого «source comment in u_path.cpp» нет; #9 — `c_island.cpp:260`/`m_extraState.m_flags` вместо текущих `c_island.cpp:240`/`m_rig.m_unk_7EC`; #17 — ссылка на `0_data.cpp g_strFormatInt8` (`0x10021dc4`), которого в исходниках нет (в `s_chest.cpp:122` используется строковый литерал); #46 — `s_goods.h:62` вместо текущей строки 67; #87 ISLAND — `c_island.cpp:122-132`/`ISLAND.h:116` вместо текущих `c_island.cpp:125-128`/`ISLAND.h:122`; #101 — `CloseHandle(hFile)` на строке 280 вместо 281; #290–#293 — строки `coordinator.cpp` 267-269/288-290/339-359/49 против текущих 270/291/341-361/51.
- **Доказательство:** сверка с текущими файлами `sd1_source/STATUS/u_path.cpp`, `i_create.cpp`, `s_goods.h`, `ISLAND/c_island.cpp`, `ISLAND/ISLAND.h`, `coordinator/coordinator.cpp` и аннотацией `STATUS.cpp`.
- **Рекомендуемое действие:** обновить ссылки и имена в затронутых записях (поведение/выводы записей верны).

### B04-N1 — NOTE: `g_unusedConst64A/B/C` в ISLAND — реальные данные reference, но имена-заглушки

- **Модуль:** `ISLAND`
- **Файл:** `sd1_source/ISLAND/b_path.cpp:7-9`; `reccmp/annotations/ISLAND.cpp:131-136`.
- **Суть:** Три `static int = 0x40` не используются кодом ISLAND, но в `ref/MODULES/ISLAND.dll` в `.data` по `0x1000a07c/0x1000a080/0x1000a084` действительно лежат три dword `0x40 0x00 0x00 0x00` (проверено чтением PE); они помечены `GLOBAL` и входят в datacmp 0 issues. Это не выдуманная заглушка ради кода, а реконструкция реальных неиспользуемых данных; имя `g_unusedConst64*` отражает наблюдение, но не домен. Замечание на усмотрение владельца (можно переименовать в `unk_*` по правилу 6 без смены поведения/раскладки).

## Непроверенные подозрения (в находки не вынесены)

- В `ISLAND::FortYouCanEnter`/`FortAssault` (`c_island.cpp:547-548,589-590`) результат `GetCoreInterface(-1)` не проверяется перед `world->Send_Message(...)`; `STATUS::Execute` использует глобальный `g_tavernInfo` после цикла поиска без явного сброса (`s_status.cpp` ~190-260). Похоже на потенциальные дефекты того же класса, но без отдельного разбора ref asm и проверки достижимости в находки не включались.

## Проверено и чисто

- **Жёсткие правила исходников (все три модуля):** комментариев в `sd1_source/<T>/` нет (только `#pragma` и разрешённый `__asm`); `__FILE__`/`__LINE__` отсутствуют; байтовых патчей не найдено; все C/C++ — ASCII/UTF-8 без cp1251; все C/C++ — CRLF (построчная проверка байтов); `__asm` только один — `STATUS/u_font.cpp:401` `FONT::BlendSurfaces`, входит в allowlist AGENTS rule 4 (`STATUS_FONT::BlendSurfaces`, подтверждено `style_rules_scan` как `approved_exception`); других `__asm`/intrinsics нет.
- **Сканер стилевых правил 1–8 (`style_rules_scan --include-exempt`):**
  - `STATUS`: candidate=63, likely_exempt=222, approved_exception=1. Все 63 кандидата сходятся с `docs/style-rules-audit.md` §8.5: 28 `placeholder_name` (`Temp`) + 32 `single_letter_name` (30 `b/e/s` + 2 `q/t`), все подтверждены строками трассировки в `STATUS/0_data.cpp:11-96`; 1 `dummy_name` `ignored` в `STATUS_GetIniRect` — реальный приёмник первого `%d` в `sscanf` (ref `100049D0.asm:21-33` пушит 5 указателей-приёмников, первый результат не читается; не искусственная переменная); 1 `numbered_name` `UI_PANEL::v8` — виртуальный слот PDB/vtable (`reports/reccmp/STATUS.json`, vtable `CLogBook` содержит `UI_PANEL::v8`); 1 `literal_array_extent` `STATUS_TAVERN_INFO m_entries[1]` — классический flexible-tail после `int m_count` (используется `list->m_entries[i]`, size `0x314`), допустимое исключение §8.5. 
  - `ISLAND`: candidate=1 (`ISLAND_SCRIPT_LIST::records[1]`, flexible-tail, §8.44), likely_exempt=32; других кандидатов нет.
  - `coordinator`: candidate=1 (`COORDINATOR::f2` — виртуальный слот 2, объявление в `COMMON_H/coordinator.h` уже §8.1, переименование ломает каталог/vtable/PDB, §8.55), likely_exempt=2 (`goto fail`/`fail:` — стандартный cleanup).
- **PE-аудит:** `blindspots.py`: `STATUS gap-unexplained: 0`, 0 strong outside-IDA; `ISLAND gap-unexplained: 2 (0 non-padding bytes)`, 0 strong; `coordinator gap-unexplained: 1 (0 non-padding bytes)`, 0 strong. `structure_audit.py`: в модульных диапазонах `STATUS` `0x10001000..0x1000e11c` единственный span `0x1000e11b` size 1 (документированный хвост switch-таблицы); `ISLAND` `0x10001000..0x10003070` — `0x10002239` size 3 padding; `coordinator` `0x10001000..0x10001963` — span нет; `structure_only_strong` пуст у всех трёх.
- **Каталог/аннотации:** `ref_inventory --check-catalogue` для всех трёх — `missing module` нет; `annotations_lint.py --strict` — чисто; число VTABLE-маркеров совпадает с отчётами (12/6/2, все 100%); все FUNCTION-символы (кроме CRT-имён и одиночного inline-формата) присутствуют в analysis PDB; folded-имена в `ISLAND`/`coordinator` соответствуют PDB (`GAME_ENTITY`, `LOCALIZED_PATH`, `GAME_DATE`, `PLAYER`, `?f2@Entity`, `?CreateState@Entity`); в STATUS выявлен только B04-B1 и устаревшие имена в notes.
- **Оригинальные баги (поведение проверено в исходниках):** STATUS #7 (`u_path.cpp:560` оба масштабируются `sx`), #15 (`u_control.cpp` Layout: `line[0]=0`, нет записи символов, чтение `line[charCount-1]`, off-by-one вычитание), #17 (`s_chest.cpp:122` четыре указателя при 8 `%d`), #46 (`s_goods.cpp:324` `m_sampleSpriteId`), #61 (`u_font.cpp` `LoadCachedImage` `strcpy` в 128-байтную строку), #65 (`s_goods.cpp` `sscanf` 5 `%d`), #84 (`i_create.cpp:306,398` `xMarker/yMarker=0` + `sscanf`), #85 (`i_create.cpp:32-97` неинициализированные `centerX/centerY`), #86 (`s_stuff.cpp:394-399` `rowHeight` без проверки `sscanf`), #87 ISLAND (`c_island.cpp:128` неограниченный `memcpy(m_modelsID,...)`); ISLAND #9 (`c_island.cpp:240` `!m_rig.m_unk_7EC & 1`), #100/#101 (`c_island.cpp:289-305`/`269-281`); coordinator #290–#293 (`coordinator.cpp:270,291`, `GetVec3/SetVec3` без проверки out/in, `Execute` без проверки `GetLayerData`/`GetLight`, `new byte[GAMMA_RAMP_BYTES]` без проверки) — поведение сохранено; исключения style-audit проверены выборочно и подтверждены.
- **Актуальность:** `reports/reccmp/STATUS.json` timestamp 2027-01-01 13:56:41, PDB 13:52:11; ISLAND 16:22:18, coordinator 16:34:23 — совпадают с mtime сборок/исходников. Встроенные `source`-сниппеты `STATUS_full.json` (2 шт.) совпадают с текущими файлами; live `reccmp --nolib` подтверждает метрики и имена отчётов.

## Покрытие и ограничения

- **Функций/строк:** метрики и списки ниже 100% сняты по всем 229+40+24 строкам; детально разобраны обе строки ниже 100% STATUS и все исключения/остатки, относящиеся к пачке. Не выполнялось построчное семантическое ревью каждой из 289 оставшихся 100%-строк: 100%-совпадение с `ref` подтверждено reccmp, выборочно проверены исходники заголовков/ключевых функций, документация residue и аудит.
- **Файлов:** `STATUS` — 23 файла (все прогнаны сканером/грепом; прочитаны `STATUS.h`, `STATUS_data.h`, `s_chest.h`, `s_goods.h`, `s_ship.h`, `s_stuff.h`, `0_data.cpp`, `0_globals.cpp`, `z_late.cpp`, `s_status.cpp`, фрагменты `u_path.cpp`, `i_create.cpp`, `s_chest.cpp`, `s_goods.cpp`, `s_stuff.cpp`, `u_font.cpp`, `u_control.cpp`, `a_idf.cpp`, `s_ship.cpp` и др.; не читались целиком `c_logbook.cpp`, `u_ui.cpp`, `u_misc.cpp`, `p_player.cpp`, `s_goods.cpp`, `s_ship.cpp`, `s_stuff.cpp`); `ISLAND` — все 6 исходников + `ISLAND.h` прочитаны полностью; `coordinator` — `coordinator.cpp` и оба заголовка (и `COMMON_H/coordinator.h`) прочитаны полностью.
- **ref asm:** просмотрены/сверены точечно `STATUS`: `10004500`, `100049D0`, `10004AE0`, `100050F0` (выборочно), `10010090`, `100011A0`, `100012D0`, `10001300` (ISLAND-аналог), `10001750` (по notes/док); `ISLAND`: `10001300`, `10002270`, `10002A20`, `10002B50`, `10001000` (см. также `10003070...`); `coordinator`: `10001000` (включая dtor/ctor), `10001180`, `100015D0/10001640/10001770/100017B0/10001210/100010E0` (в объёме, указанном в записях/notes). Остальные ref-тела не открывались; для 100%-строк опора на reccmp-отчёт и notes.
- **Не пересобиралось:** VC6 сборки/линковки не запускались (read-only); выводы о возможности закрыть B04-M1 формулой ISLAND основаны на идентичности ref-asm и существующем 100%-ряде ISLAND, окончательная проверка требует сборки/замера владельцем.
- **Побочный эффект инструмента:** `ref_inventory.py --check-catalogue` перезаписал git-ignored `reports/inventory/STATUS.json`, `ISLAND.json`, `coordinator.json` (штатный вывод инструмента; отслеживаемые отчёты `reports/reccmp/*` не изменялись, live-запуски `reccmp/datacmp/verexp/vtable` выполнялись без `--json`).

## Открытые вопросы

1. Как классифицировать `0x1001471d`: ожидаемо `LIBRARY`-маркер (`__DllMainCRTStartup@12`); после этого `function_count` STATUS, вероятно, станет 228 — нужно согласовать обновление `notes/status.md`, `plan.md`/`docs/INDEX.md` и отчёта.
2. Следует ли внести четыре пропущенных оригинальных бага (B04-M2..M5) в `docs/original-engine-bugs.md` и оставить поведение как есть (по правилу ревью — да, preserve + документировать).
3. Стоит ли поручить отдельному исполнителю перенос формы `ExtractIniToken`/`ResolveIni` из ISLAND в STATUS и повторный замер строки `0x10010090` (B04-M1).
4. Нужна ли отдельная проверка подозрений из раздела «Непроверенные подозрения» по ref asm (без записи в находки до доказательства).
