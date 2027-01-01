# B08-Boarding — независимое ревью декомпиляции

> **Дата:** 2027-01-01  
> **HEAD:** `901cec5fb5e5c0b6683d63331b333452833a8763`  
> **Рабочая папка:** `D:\sea-dogs-1-reconstructed` (worktree не создавался).  
> **Состояние дерева на входе:** `git status --short` — `?? docs/decompilation-review.md`, `?? reviews/` (файлы координатора/других пачек; не трогались); отслеживаемые файлы чистые, git-индекс не изменялся.  
> **Состав пачки:** `Boarding`, `SQUAD_CONTROL`, `cam_twn` (220 строк канонических `--nolib` отчётов: 115 + 84 + 21).  
> **Проверка:** строго read-only; сборки/линковки не запускались. Единственный созданный файл — этот отчёт.

## Таблица по модулям

Метрики сняты из `reports/reccmp/<T>.json` (канонические `--nolib`) и пересчитаны по строкам `type=1`; эффективная сумма/Progress/Accuracy подтверждена `python tools\recon\project_totals.py --module <T>`.

| Модуль | Accuracy / Progress | Implemented / function_count | Вердикт | Находки (B/M/m/N) | Кратко |
|---|---|---|---|---|---|
| `Boarding` | **99.771392% / 99.771392%** | **115 / 115** | **FINDINGS** | 0 / 2 / 2 / 1 | 113/115 exact; ниже 100%: `IDF::FindName` 81.818182%, `PLAYER::XpForLevel` 91.891892% (обе — доказанные VC6 register/peephole остатки, без пропущенных вызовов/ветвей). `datacmp` 19 vars / 0 issues; 12/12 vtables; `verexp` пуст; аудит чист. Найдены: пропущенный оригинальный баг IDF-копии (`Open`/`LoadIndex`/cache-hit) и codegen--only мёртвые конструкции; плюс недокументированные `#pragma optimize` и устаревшие notes. |
| `SQUAD_CONTROL` | **99.894707% / 99.894707%** | **84 / 84** | **FINDINGS** | 0 / 4 / 2 / 1 | 82/84 exact; ниже 100%: `SQC_ACTION_ICON::Draw` 94.416244%, `SQUAD_CONTROL::CycleCommandNext` 96.739130% (доказанные C2 register/schedule остатки, statements/вызовы совпадают). `datacmp` 26 vars / 0 issues; 3/3 vtables; `verexp` пуст; аудит чист. Найдены несколько пропущенных оригинальных багов (NULL-разыменования `m_playerShip`, неинициализированные `m_font`/`m_api` в деструкторе, утечка/регистрации при неудачном `Init`, non-void fallthrough) и codegen-артефакт `SQC_FindChar`; notes устарели. |
| `cam_twn` | **98.745110% / 98.745110%** (effective; raw 98.510918%) | **21 / 21** | **FINDINGS** | 0 / 1 / 1 / 1 | 17/21 exact; 4 строки raw < 100% / 3 effective < 100%: `CAM_TWN::Execute` 87.198068%, `CAM_TWN::ProcessMessage(BYTE*)` 92.366412%, `CAM_TWN::ProcessMessage(DWORD,DWORD,DWORD)` 94.082840%, `CAM_TWN::CheckZombi` 95.081967% (`effective: true`, effective 100%). Все отличия — frame/stack-displacement/x87/register tie-breaks, без пропущенных вызовов/ветвей/обработчиков. `datacmp` 12 vars / 0 issues; 3/3 vtables; `verexp` пуст; аудит чист. Найден пропущенный оригинальный баг (непроверенные NULL render/sound services в `Init`); notes и цитаты строк устарели. |

## Строки ниже 100% (разбор)

- **`Boarding::IDF::FindName`** (`0x100059a0`, 81.818182%): ref `100059A0` vs наш `0x10006800`; отличия только `mov/test/je` vs `cmp/je` в prologue-guard и выбор регистров (`edx`/`edi`); вызов `BoardingStrHash`, цикл, все ветви и возвраты совпадают; обосновано в `notes/boarding.md:397-422`, `#pragma optimize("s", on)` в `g_idf.cpp:176-191` (см. `B08-Boarding-m1`).
- **`Boarding::PLAYER::XpForLevel`** (`0x10006740`, 91.891892%): ref reload argument stack (`mov edi,[esp+0x14]`/`mov eax,[esp+0x10]`), наш держит `level` в `ebx`; все 20 инструкций/ветви присутствуют; обосновано в `notes/boarding.md:375-396` (compiler-source/probe evidence, `volatile` запрещён).
- **`SQUAD_CONTROL::SQC_ACTION_ICON::Draw`** (`0x10002960`, 94.416244%): ref vs наш — только порядок инициализации нулевых регистров/`mov edi,0x40`/`cmp esi,ebx` vs `test esi,esi` и смещение короткого `jmp`; `SetupEx`/`SetColor`/`SetRect` идентичны; обосновано в `notes/squad_control.md:115,422-433`.
- **`SQUAD_CONTROL::CycleCommandNext`** (`0x10006820`, 96.739130%): 3 отличающиеся инструкции — перестановка `xor ebp,ebp`/`lea edi`/`mov [esp+0x10],ebp`; все 87 ref-инструкций функционально присутствуют; обосновано в `notes/squad_control.md:152-174,434-436`.
- **`cam_twn::CAM_TWN::CheckZombi`** (`0x100014e0`, 95.081967% raw, `effective: true`): отличаются только имена scratch-регистров vtable-указателя в loop 2 (`eax/edx/eax` vs `edx/eax/edx`); effective 100.00%; обосновано в `notes/cam_twn.md:178-261`.
- **`cam_twn::CAM_TWN::Execute`** (`0x10001670`, 87.198068%): diff — 53/53 несовпавших инструкций, одинаковый opcode-multiset (`sub 1, je 2, mov 29, jle 1, fst 4, fstp 3, jne 1, lea 3, fld 7, fadd 1, jmp 1`), все 13 вызовов присутствуют; только frame-size `0xe0` vs `0x94`, stack-displacement, relative jumps и порядок x87-операндов `fadd`; обосновано в `notes/cam_twn.md:262-292` (недостающие 19 dword-слотов — неиспользуемые try-scope locals; добавление dummy запрещено).
- **`cam_twn::CAM_TWN::ProcessMessage(DWORD,DWORD,DWORD)`** (`0x10001f50`, 94.082840%): diff — 10/10 (`sub esp,0x30` vs `0x2c`, 6 mov, 2 fild, 1 lea) — только сдвиг frame/слотов на 4 байта; вызовы/ветви/обработчики совпадают; обосновано в `notes/cam_twn.md:298-355`.
- **`cam_twn::CAM_TWN::ProcessMessage(BYTE*)`** (`0x100025a0`, 92.366412%): diff — 20/20 (`sub esp,0x78` vs `0x34`, 18 mov, 1 lea) — только frame/stack-displacement; все 9 switch-веток, 13 вызовов и catch-обработчики совпадают; обосновано в `notes/cam_twn.md:379-407`.

## Подтверждённые находки

### B08-Boarding-M1 — MAJOR — `Boarding`: пропущен оригинальный баг IDF-копии (`Open`/`LoadIndex`/`Close`/`LoadRecord`)

- **Модуль:** `Boarding`
- **Файлы:** `sd1_source/Boarding/g_idf.cpp:26-39` (`Open`), `:52-65` (`Close`), `:67-91` (`LoadIndex`), `:103-113` (`LoadRecord` cache hit); записи в `docs/original-engine-bugs.md` для `Boarding`/`IDF` отсутствуют (есть только `#38`, `#120`, `#294–#299`).
- **Суть:** та же копия `IDF`, что уже задокументирована для `ENGINE` `#81`, `CANNON` `#170`, `TWN_FONTOMS` `#200`, `SQUAD_CONTROL` `#222`, `NAVIGATOR` `#344`, `FANTOMS` `#373`:
  1. `Open` при неудачном `ReadHeader`/`LoadIndex` возвращает 0 без `CloseHandle`/освобождения массивов; при `CreateFileA == INVALID_HANDLE_VALUE` сохраняет `m_hFile = -1` и возвращает 0, после чего деструктор/`Close` вызывает `CloseHandle(-1)` (`if (m_hFile)` истинно для `-1`).
  2. `LoadIndex` освобождает `m_offsets`/`m_keys` без обнуления указателей; при отказе первого/второго `malloc` в поле остаётся висячий указатель (или выделенный `m_offsets`), что даёт double-free/утечку в `Close`.
  3. `LoadRecord` при попадании в cache возвращается без записи `m_currentRecord` (поле обновляется только на miss-пути, `g_idf.cpp:125`).
- **Доказательство (`ref`):** `ref/rea/ida/Boarding/asm/10005580.asm` (`Open`, `0x100055a4` сохраняет результат `CreateFileA`; возвраты 0 на `0x100055c0` после `ReadHeader` и `0x100055d0` после `LoadIndex` без `CloseHandle`/free); `ref/rea/ida/Boarding/asm/10005680.asm` (`LoadIndex`: `_free` на `0x1000568e`/`0x100056a1`, сохранение результатов `malloc` на `0x100056b8`/`0x100056d3`, ранние возвраты на `0x100056c3`/`0x100056de`); `ref/rea/ida/Boarding/asm/10005790.asm` (cache-hit `0x10005833..0x10005877` возвращает результат без записи `[ebx+221A4h]`; на miss запись есть на `0x100058be`). Текущий исходник сохраняет поведение (строки 100%).
- **Эффект:** утечка handle/памяти и возможный double-free при ошибке чтения/аллокации IDF; неактуальный `m_currentRecord` при cache-hit. Поведение сохранено для соответствия `ref/`.
- **Рекомендуемое действие:** добавить factual-запись в `docs/original-engine-bugs.md` для `Boarding` `IDF::Open`/`LoadIndex`/`Close`/`LoadRecord` (`0x10005580`/`0x10005680`/`0x10005620`/`0x10005790`) со ссылкой на ref-asm и статусом preserved verbatim; исходники не менять.

### B08-Boarding-M2 — MAJOR — `Boarding`: codegen-only мёртвые конструкции ради frame/stack layout

- **Модуль:** `Boarding`
- **Файлы:** `sd1_source/Boarding/b_actor.cpp:511-513` (`if (eventFlags) return; return;` внутри `case BRD_EVENT_HIT` блока HIT_2/HIT_4); `sd1_source/Boarding/f_loading.cpp:284,290,415` — недостижимые `return 0;`/`return -1;` после `throw 0;` в `catch`-блоках `LoadDecoration`/`LoadMan`.
- **Суть:** это не логика игры, а искусственные мёртвые операторы, добавленные только для воспроизведения раскладки стека/слотов VC6. `notes/boarding.md:121-125` прямо говорит, что `if (eventFlags) return; return;` удаляется компилятором, но удерживает параметр `eventFlags` живым для `/Og` frame packing; `notes/boarding.md:80-83` и `:60-62` прямо называют trailing `return` после `throw` средством получить reference slots/frame. Правило AGENTS rule 2 запрещает dummy/искусственные конструкции «just to shift register allocation»; критерий ревью C запрещает reconstruction-артефакты/хаки ради очков. Форма семантически нейтральна (оба ветви `return`, код после `throw` не исполняется), но противоречит требованию clean/idiomatic C++.
- **Доказательство:**
  - `sd1_source/Boarding/b_actor.cpp:511-513`: два подряд `return` с пустым `if (eventFlags)`; ref-поведение в этой точке — возврат из обработчика; `notes/boarding.md:121-125` подтверждает искусственность.
  - `sd1_source/Boarding/f_loading.cpp:283-290,414-415`: `throw 0; return ...;` / `throw; return ...;`; `notes/boarding.md:60-62,80-83` подтверждает назначение.
- **Эффект:** поведение игры не меняется, но исходник содержит фиктивные операторы/недостижимый код, заточенные под очки reccmp; это затрудняет чтение и нарушает стилевой контракт.
- **Рекомендуемое действие:** убрать искусственные `if (eventFlags) return;` и trailing `return` после `throw`, принять возможное снижение строки как residue и описать его в `notes/boarding.md`, либо получить явное решение пользователя и внести отдельное доказанное исключение в `docs/style-rules-audit.md` §8.19.

### B08-Boarding-m1 — MINOR — `Boarding`: недокументированные `#pragma optimize` и противоречащие notes

- **Модуль:** `Boarding`
- **Файлы:** `sd1_source/Boarding/b_actor.cpp:105,157` (`#pragma optimize("aw", off)` / `#pragma optimize("", on)` вокруг `CActorController::StartAction`); `sd1_source/Boarding/g_idf.cpp:176,191` (`#pragma optimize("s", on)` / `#pragma optimize("t", on)` вокруг `IDF::FindName`); `notes/boarding.md:144-151` утверждает «no `#pragma` … remain», тогда как `notes/boarding.md:208-218,400-422` описывают эти pragma/S-режим; в `docs/style-rules-audit.md` §8.19 строки для pragma отсутствуют.
- **Суть:** компиляторные pragma меняют режим оптимизации отдельных функций ради совпадения register allocation (`FindName` при `/Os` даёт нужные регистры, но остаётся 81.82%; `StartAction` при `aw,off` закрыт в 100%). AGENTS явно не запрещает pragma, но это изменение codegen-режима, не отражённое в стилевом реестре исключений; notes содержат взаимоисключающие утверждения.
- **Доказательство:** grep `#pragma` по `sd1_source/Boarding/` (4 строки); `notes/boarding.md:147` vs `:215-218`, `:400-404`; `style-rules-scan --module Boarding --include-exempt` pragma не классифицирует (candidate=6 только r5).
- **Эффект:** документация вводит в заблуждение; формально нарушен принцип «каждое исключение задокументировано».
- **Рекомендуемое действие:** занести pragma в `docs/style-rules-audit.md` §8.19 (или удалить, приняв residue), исправить `notes/boarding.md:147`.

### B08-Boarding-m2 — MINOR — `Boarding`: устаревшие текущие значения в `notes/boarding.md`

- **Модуль:** `Boarding`
- **Файлы:** `notes/boarding.md:8` («10 module TUs» vs фактические 11 TUs, что признаёт и строка 18); `notes/boarding.md:13,298-303` (`datacmp 8 variables`, «122 `STRING` markers; 8 `GLOBAL` variables compared» vs фактические `reccmp-datacmp`: **19 variables / 0 issues**, в `reccmp/annotations/Boarding.cpp`: 115 FUNCTION, 201 LIBRARY, 124 STRING, 19 GLOBAL, 12 VTABLE); `notes/boarding.md:12` (`.text 0xdbca accepted/analysis`) vs `docs/style-rules-audit.md` §8.19 (параграф Verification: `.text 0xdbea` на обеих сторонах).
- **Суть:** текущие счётчики/числа в notes противоречат фактическому каталогу/датакампу и финальному разделу style-audit того же файла.
- **Доказательство:** вывод `reccmp-datacmp.exe --target Boarding --all --verbose` — `Variables: 19. Issues: 0`; подсчёт маркеров `reccmp/annotations/Boarding.cpp`; листинг `sd1_source/Boarding/*.cpp` — 12 файлов (11 `.cpp` + `Boarding.h`); `docs/style-rules-audit.md:1723-1732`.
- **Эффект:** только документация; на приёмку/поведение не влияет.
- **Рекомендуемое действие:** синхронизировать notes с текущими значениями (19 variables, 124 STRING/19 GLOBAL, 11 TUs, актуальный `.text`).

### B08-Boarding-N1 — NOTE — `Boarding`: goto-исключение `LoadMan` проверено и обосновано

- **Модуль:** `Boarding`
- **Файлы:** `sd1_source/Boarding/f_loading.cpp:325,333,341,349,358` (`goto send;`), `:402` (`send:`); `notes/boarding.md:75-82`; `docs/style-rules-audit.md` §8.19.
- **Проверка:** `ref/rea/ida/Boarding/asm/100040D0.asm` действительно имеет пять сравнений `__strcmpi` и пять прямых `jmp loc_1000450D` (`0x10004236`, `0x1000429b`, `0x10004300`, `0x10004365`, `0x100043d1`) в общий send/finalize-блок (`0x1000450D`, строки 335+), минующих nation-fallback switch; заглушка `goto send` точно воспроизводит эту общую точку выхода. Структурная переписка с `modelMatched` без `goto` в notes оценена в 100→77.10% (сам пересборкой не проверял — сборки запрещены). **Действие:** оставить как доказанное исключение; ничего не менять.

## Подтверждённые находки (SQUAD_CONTROL)

### B08-SQUAD_CONTROL-M1 — MAJOR — `SQUAD_CONTROL`: пропущенные оригинальные баги — разыменование `m_playerShip` до NULL-проверки

- **Модуль:** `SQUAD_CONTROL`
- **Файлы:** `sd1_source/SQUAD_CONTROL/e_entity.cpp:332-336` (`SQUAD_CONTROL::ProcessMessage(DWORD,DWORD,DWORD)`, case 19) и `:687-688` (`SQUAD_CONTROL::Realize`); `e_entity.cpp:43-44` (`Init` не проверяет результат `MSG_CORE_GET_PLAYER`); в `docs/original-engine-bugs.md` для `SQUAD_CONTROL` только `#220–#222`.
- **Суть:**
  1. В case 19 `flags = m_viewMode << 8; flags |= ship->m_shipSkills.m_viewState & 0xFFFF00FF; if (ship) ship->m_shipSkills.m_viewState = flags;` — чтение `ship->m_shipSkills.m_viewState` выполняется **до** `if (ship)`.
  2. В `Realize` `playerObj = m_playerShip; stateFlags = playerObj->m_pointers.m_stateFlags;` без проверки; `Init` сохраняет `m_playerShip` из `MSG_CORE_GET_PLAYER` (может быть NULL) и не завершает инициализацию ошибкой.
- **Доказательство (`ref`):**
  - `ref/rea/ida/SQUAD_CONTROL/asm/10004570.asm` (`ProcessMessage` args): `0x10004645 mov eax,[ebx+50h]` (`ship = m_playerShip`); `0x10004657 mov ecx,[eax+4B8h]` (чтение `m_shipSkills.m_viewState`); только затем `0x10004665 cmp eax,edi` / `0x10004667 jz`.
  - `ref/rea/ida/SQUAD_CONTROL/asm/100053D0.asm` (`Realize`): `0x100054b3 mov eax,[esi+50h]`; `0x100054bc mov eax,[eax+94h]` без `test`/`cmp`.
  - `ref/rea/ida/SQUAD_CONTROL/asm/10003ED0.asm` (`Init`): `0x10003fc7 call ...` (`MSG_CORE_GET_PLAYER`) → `0x10003fd0 mov [esi+50h],eax` без проверки результата.
- **Эффект:** ACCESS VIOLATION при `m_playerShip == NULL` (например, игрок не найден/`Init` продолжил работу); поведение сохранено в текущем коде (строки 100%).
- **Рекомендуемое действие:** добавить запись(и) в `docs/original-engine-bugs.md` (`SQUAD_CONTROL::ProcessMessage` case 19 `0x10004570`, `SQUAD_CONTROL::Realize` `0x100053D0`, `Init` `0x10003ED0`) с evidence и статусом preserved verbatim.

### B08-SQUAD_CONTROL-M2 — MAJOR — `SQUAD_CONTROL`: пропущенный оригинальный баг — деструктор читает неинициализированные `m_font`/`m_api` 256 записей

- **Модуль:** `SQUAD_CONTROL`
- **Файлы:** `sd1_source/SQUAD_CONTROL/f_shipdata.cpp:6-10` (`SQC_SHIP_DATA` ctor: только `m_selected=0`, `m_ship=0`; `m_api`/`m_font` не инициализированы), `:12-16` (`~SQC_SHIP_DATA`: `if (m_font > 0) m_api->ReleaseFontPage(m_font)`), `:18-47` (`Init` выставляет `m_api`/`m_font` только при успешном прохождении проверок и загрузке); `d_shipinfo.cpp:6-10` (`~SQC_SHIP_INFO`), `e_action.cpp:77-81` (`~SQC_COMMAND`); `SQUAD_CONTROL.h:245-304`.
- **Суть:** `SQUAD_CONTROL::~SQUAD_CONTROL` (inline пустой) заставляет компилятор сгенерировать в scalar deleting destructor цикл по **256** `SQC_ENTRY` с вызовом `SQC_SHIP_DATA::~SQC_SHIP_DATA`; для всех записей, которые никогда не проходили `m_entries[i].m_data.Init()` (в `Execute` цикл идёт только до `m_shipCount`), поля `m_font`/`m_api` содержат мусор кучи `new SQUAD_CONTROL`. Если случайное `m_font > 0`, деструктор вызывает `m_api->ReleaseFontPage(...)` через мусорный/нулевой указатель. Аналогично `m_shipInfo`/`m_command` при раннем отказе `SQUAD_CONTROL::Init` до вызова `m_shipInfo.Init`/`m_command.Setup` (строки 31-41 vs 56-58) оставляют `m_font` неинициализированным для деструкторов `0x100021D0`/`0x10001410`.
- **Доказательство (`ref`):**
  - `ref/rea/ida/SQUAD_CONTROL/asm/10003E70.asm` (scalar deleting destructor): `0x10003e7b mov [esi],off_1000E338`; `0x10003e81 call sub_10001410` (`~SQC_COMMAND`); `0x10003e8c call sub_100021D0` (`~SQC_SHIP_INFO`); `0x10003e91 lea edi,[esi+65BB4h]`; `0x10003e97 mov ebx,100h`; `0x10003ea4 call sub_10002AB0`; `0x10003ea9 dec ebx`; `0x10003eaa jnz` — 256 итераций.
  - `ref/rea/ida/SQUAD_CONTROL/asm/10002AB0.asm` (`~SQC_SHIP_DATA`): `0x10002ab0 mov eax,[ecx+308h]` (`m_font`), `test eax,eax; jle ret`; `0x10002aba mov ecx,[ecx+4]` (`m_api`), `call [edx+164h]` (`ReleaseFontPage`).
  - `ref/rea/ida/SQUAD_CONTROL/asm/10002A80.asm` (ctor): пишет только `+304h` (`m_selected`), `+8` (`m_ship`) и конструирует три `SQC_QUAD`; `+4` (`m_api`) и `+308h` (`m_font`) не пишутся.
  - `ref/rea/ida/SQUAD_CONTROL/asm/100021D0.asm` (`~SQC_SHIP_INFO`) читает `[ecx+208h]` и `[ecx]`; `10001410.asm` (`~SQC_COMMAND`) читает `[ecx+10Ch]` и `[ecx]` — без инициализации при раннем отказе `Init`.
- **Эффект:** при удалении сущности `SQUAD_CONTROL` (в т.ч. при выходе из боя/перезагрузке) возможны вызовы `ReleaseFontPage` по мусорным handle/указателям и падение; поведение сохранено для соответствия `ref/`.
- **Рекомендуемое действие:** добавить запись в `docs/original-engine-bugs.md` (`SQUAD_CONTROL::~SQUAD_CONTROL`/`SQC_SHIP_DATA::~SQC_SHIP_DATA`/`~SQC_SHIP_INFO`/`~SQC_COMMAND`, адреса `0x10003e70`, `0x10002ab0`, `0x100021d0`, `0x10001410`) с effect/evidence; исходники не менять.

### B08-SQUAD_CONTROL-M3 — MAJOR — `SQUAD_CONTROL`: пропущенный оригинальный баг — откат `Init` после создания marker/подписки watcher/events

- **Модуль:** `SQUAD_CONTROL`
- **Файлы:** `sd1_source/SQUAD_CONTROL/e_entity.cpp:51-55` (`SetEvent` ×4, `SetWatcher(1,m_id,1)`), `:121` (`m_markerHandle = CreateEntityDefault("marker",128,0)`), `:122-128` (`GetGameConfig` NULL → `return 0`; `new LOCALIZED_PATH` NULL → `return 0`).
- **Суть:** при отказе `GetGameConfig()` или аллокации `LOCALIZED_PATH` `Init` возвращает 0, уже создав дочернюю сущность `"marker"` и зарегистрировав 4 event-подписки и watcher; cleanup/`DeleteEntity(m_markerHandle)`/снятия watcher нет. `SQUAD_CONTROL::~SQUAD_CONTROL` пуст (не снимает watcher/events, не удаляет marker).
- **Доказательство (`ref`):** `ref/rea/ida/SQUAD_CONTROL/asm/10003ED0.asm`: `0x1000400f`, `0x10004028`, `0x10004040`, `0x10004059` — четыре `call [edx+100h]` (`SetEvent`); `0x1000405f..0x1000406d` — `call [edx+0F8h]` (`SetWatcher`); `0x1000438d..0x100043a6` — `CreateEntityDefault("marker",...)` и сохранение в `[esi+6683Ch]`; `0x100043b4 call [edx+7Ch]` (`GetGameConfig`), `0x100043bf cmp edi,ebx`, `0x100043c1 jz loc_10004552` (эпилог `xor eax,eax; retn 4` на `0x10004552`); аналогично отказ `operator new` на `0x100043da..0x10004413` → `0x10004552` без удаления marker.
- **Эффект:** утечка сущности `"marker"` (лишний HUD-маркер/объект) и оставшиеся подписки на id сущности после неудачного `Init`; при удалении сущности engine события/watcher могут сохранять висячий id.
- **Рекомендуемое действие:** добавить запись в `docs/original-engine-bugs.md` (`SQUAD_CONTROL::Init` `0x10003ed0`, `e_entity.cpp:51-55,121-128`) со статусом preserved verbatim.

### B08-SQUAD_CONTROL-M4 — MAJOR — `SQUAD_CONTROL`: прочие пропущенные/неполные оригинальные баги

- **Модуль:** `SQUAD_CONTROL`
- **Файлы/суть:**
  1. `sd1_source/SQUAD_CONTROL/f_shipdata.cpp:121-174`: `int SQC_SHIP_DATA::Draw(RECT*)` не имеет `return` на ветви `if (m_ship)` == false (fallthrough non-void). Ref: `ref/rea/ida/SQUAD_CONTROL/asm/100030A0.asm` `0x100030b8 mov eax,[esi+8]; 0x100030bd jz loc_1000328D`; эпилог `0x1000328d..0x10003291` возвращает управление, оставляя `EAX = 0` (от `m_ship == 0`). Аналогичные fallthrough уже в `docs/original-engine-bugs.md` `#32/#37/#124/#160/#245/#254`, но `SQC_SHIP_DATA::Draw` не внесён.
  2. `sd1_source/SQUAD_CONTROL/h_idf.cpp:21-23,35-38`: при `CreateFileA == INVALID_HANDLE_VALUE` `m_hFile = -1` сохраняется, `Open` возвращает 0, а `Close()`/деструктор вызывает `CloseHandle(-1)` (`if (m_hFile)` истинно для `-1`). `#222` описывает только утечки `Open`/`LoadIndex` и этот момент не покрывает.
  3. `sd1_source/SQUAD_CONTROL/h_idf.cpp:84-95`: cache-hit `LoadRecord` возвращает результат, не обновляя `m_currentRecord`; в `ref/rea/ida/SQUAD_CONTROL/asm/100038E0.asm` cache-hit-путь `0x10003933..0x100039c7` не пишет `[ebx+221A4h]`, тогда как miss-путь пишет на `0x10003a0e` (ср. `#222`/`#344`). Поле в модуле только присваивается, но контракт IDF нарушен.
- **Эффект:** неопределённый EAX/UB при отсутствии `m_ship`; лишний `CloseHandle(-1)`; неактуальный `m_currentRecord` (для данного модуля поле не читается, эффект низкий).
- **Рекомендуемое действие:** дополнить `docs/original-engine-bugs.md` записью для `SQC_SHIP_DATA::Draw` и расширить `#222` (или добавить отдельные пункты) на `CloseHandle(-1)` и cache-hit `m_currentRecord`.

### B08-SQUAD_CONTROL-m1 — MINOR — `SQUAD_CONTROL`: codegen-артефакт `SQC_FindChar` (`spilledLength` + мёртвая ветка)

- **Модуль:** `SQUAD_CONTROL`
- **Файлы:** `sd1_source/SQUAD_CONTROL/a_helpers.cpp:21` (`int spilledLength;` неинициализирован), `:30-32` (`spilledLength = textLen` внутри `if (textLen > 0)`), `:56-57` (`if (spilledLength == 0) goto fail;`); `notes/squad_control.md:437-444`.
- **Суть:** `spilledLength` читается в ветке, достижимой только при `textLen <= 0`, но выше стоит `if (!strlen(text)) goto fail;` (`textLen > 0`), поэтому ветка мертва; компилятор предупреждает C4700 (неинициализированная переменная), что признано в notes. Ref действительно содержит недостижимый тест `0x10003338 mov eax,[var_4]; 0x1000333c test eax,eax; 0x1000333e jz fail` (`ref/rea/ida/SQUAD_CONTROL/asm/100032B0.asm`), но в нашем исходнике он воспроизведён искусственной неинициализированной переменной ради codegen. Поведение в runtime не меняется (ветка недостижима), но чистая форма предпочтительна.
- **Рекомендуемое действие:** заменить на корректную форму без C4700 (или задокументировать как исключение в `docs/style-rules-audit.md` §8.34/notes).

### B08-SQUAD_CONTROL-m2 — MINOR — `SQUAD_CONTROL`: устаревшие текущие значения и цитата строки

- **Модуль:** `SQUAD_CONTROL`
- **Файлы:** `notes/squad_control.md:13` (`datacmp 139 variables` vs live **26 variables / 0 issues**), `:95-102` (`84 FUNCTION, 12 LIBRARY, 139 GLOBAL, 3 VTABLE` vs фактически 84 FUNCTION, 12 LIBRARY, **26 GLOBAL, 131 STRING**, 3 VTABLE), `:16,115` (`.text 0xc42a accepted vs 0xc41a analysis`) vs `:2403` (`.text 0xc42a bytes on both sides`); `docs/original-engine-bugs.md` `#221` ссылается на `SQUAD_CONTROL.h:186`, тогда как `m_text[SQUAD_CONTROL_TEXT_CAPACITY]` находится на строке 202 (`SQUAD_CONTROL.h:185-204`).
- **Доказательство:** вывод `reccmp-datacmp.exe --target SQUAD_CONTROL --all --verbose` — `Variables: 26. Issues: 0`; подсчёт маркеров `reccmp/annotations/SQUAD_CONTROL.cpp`; `sd1_source/SQUAD_CONTROL/h_idf.cpp`, `e_entity.cpp`.
- **Рекомендуемое действие:** синхронизировать notes/цитату с текущими значениями и строками.

### B08-SQUAD_CONTROL-N1 — NOTE — `SQUAD_CONTROL`: остатки 2 строк доказаны

- **Модуль:** `SQUAD_CONTROL`
- **Проверка:** обе строки ниже 100% (`SQC_ACTION_ICON::Draw`, `CycleCommandNext`) разобраны в `notes/squad_control.md` и `docs/style-rules-audit.md` §8.34; diff в `reports/reccmp/SQUAD_CONTROL_full.json` не содержит пропущенных вызовов/ветвей/обработчиков (только register/schedule перестановки); style-rules-scan candidate=0. **Действие:** ничего, считать ACCEPTED-остатками.

## Подтверждённые находки (cam_twn)

### B08-cam_twn-M1 — MAJOR — `cam_twn`: пропущенный оригинальный баг — `Init` не проверяет NULL render/sound services

- **Модуль:** `cam_twn`
- **Файлы:** `sd1_source/cam_twn/b_cam_twn.cpp:54-55` (`m_renderService = GetService(id,2); m_soundService = GetService(id,3);` — без проверки NULL); места разыменования без проверки: `b_cam_twn.cpp:248,340` (`m_soundService->SetSoundParams`), `:271,311,529-537` (`m_renderService->TraceModel`).
- **Суть:** в отличие от `SQUAD_CONTROL::Init` (проверяет оба сервиса) `CAM_TWN::Init` сохраняет результаты `GetService(2)`/`GetService(3)` без проверки и возвращает 1 даже при NULL; последующий `Execute`/`chaek_free_pos` разыменовывает их. В `docs/original-engine-bugs.md` есть `#375–#379` по `cam_twn` (`chaek_free_pos` OOB `probeAngles[6]`, unchecked `GetEntity` в `chaek_free_pos`/`CheckZombi`/`Execute`, `Init` `_API` deref before null check), но этот сервисный дефект не записан.
- **Доказательство (`ref`):** `ref/rea/ida/cam_twn/asm/10001180.asm` (`Init`): `0x100011e8 call [edi+0ECh]` (`GetService(2)`) → `0x100011ee mov [esi+380h],eax` без `test`; `0x10001211 call [edi+0ECh]` (`GetService(3)`) → `0x10001211 mov [esi+3F4h],eax` без `test`; далее `Init` доходит до `0x1000141d mov eax,1; retn 4`. Ветка ошибок только для `m_api`/`GetCoreInterface`/`g_controls` (`0x100011be`, `0x1000122c`, `0x1000124e`).
- **Эффект:** при отказе `GetService` `Init` считается успешным; первый `Execute`/`chaek_free_pos` вызывает `TraceModel`/`SetSoundParams` через NULL → access violation. Поведение сохранено для соответствия `ref/`.
- **Рекомендуемое действие:** добавить запись в `docs/original-engine-bugs.md` (`cam_twn::Init` `0x10001180`, `sd1_source/cam_twn/b_cam_twn.cpp:54-55`, `Execute`/`chaek_free_pos`) со статусом preserved verbatim.

### B08-cam_twn-m1 — MINOR — `cam_twn`: устаревшие счётчики в notes и цитаты строк в `docs/original-engine-bugs.md`

- **Модуль:** `cam_twn`
- **Файлы:** `notes/cam_twn.md:6,23` (`datacmp 27 variables` / список 28) и `:57-59` (`32 markers: ..., 27 GLOBAL, 3 VTABLE`) vs фактические **12 GLOBAL, 16 STRING, 21 FUNCTION, 11 LIBRARY, 3 VTABLE** (всего 63 маркера), live `datacmp`: **Variables: 12. Issues: 0** (строка 461 notes уже говорит 12); `notes/cam_twn.md:26` (`.text 0x715a`) vs `:31` (`analysis parity .text 0x714a`) vs `:502` (`0x715a` на обеих сторонах); `docs/original-engine-bugs.md` `#375` ссылается на `b_cam_twn.cpp:477` для `probeAngles[6]` (фактически объявление на строке 482, `:523-552` — цикл/возврат), `#376` — на `:492-497` для `GetEntity` (фактически вызовы на `:498-499`, разыменование `:501-502`), `#379` — на «line 40» для `GetLog` (фактически строка 43).
- **Доказательство:** `reccmp-datacmp.exe --target cam_twn --all --verbose` (`Variables: 12. Issues: 0`); подсчёт маркеров `reccmp/annotations/cam_twn.cpp`; текущие строки `sd1_source/cam_twn/b_cam_twn.cpp`.
- **Рекомендуемое действие:** синхронизировать notes и цитаты строк в `docs/original-engine-bugs.md`.

### B08-cam_twn-N1 — NOTE — `cam_twn`: остатки/эффективность `CheckZombi` доказаны

- **Модуль:** `cam_twn`
- **Проверка:** `reports/reccmp/cam_twn.json`: 21/21 implemented, raw sum 20.687293, effective sum 20.736473 (`CheckZombi` `effective: true`), Accuracy/Progress 98.745110%; diff всех 4 raw-низких строк — только stack/frame displacements, register swap и x87-операнды, без отсутствующих вызовов/ветвей/обработчиков; все причины описаны в `notes/cam_twn.md:172-407`; style-rules-scan candidate=11 совпадает с §8.24 (10 `numbered_name` реальных reference-параметров `x1/y1/z1`, `id1/id2` + `params[1]` flexible tail). **Действие:** ничего.

## Непроверенные подозрения (не подтверждены, в счёт findings не входят)

1. `SQUAD_CONTROL::SQC_SHIP_INFO::Draw` (`d_shipinfo.cpp:52-80`): локальный `RECT srcRect` не инициализируется при `weapon` не из `C/G/K/B` (switch без default), затем передаётся в `SetupEx`; ref `10002320.asm` также не имеет default-ветви. Нужна проверка игровых данных `ammoName`; возможен оригинальный дефект, но не доказан.
2. `SQUAD_CONTROL::SQC_SHIP_INFO::Init` (`d_shipinfo.cpp:23,36`) игнорирует отрицательный результат `LoadTextureResource`; `SQUAD_CONTROL::Init` игнорирует NULL `g_keyTable` (`e_entity.cpp:35`) и результаты `LoadFontPage`/`Setup`/`SetupEx`. Ref ведёт себя так же; сценарий проявления не доказан.
3. `SQUAD_CONTROL::SelectOtherPrev` (`k4_helpers.cpp:321-322,335-336`) вызывает `GetShipId(m_entries[i].m_ship)` без проверки NULL (возможно при неотстроенном списке до `Execute`); ref также без проверки (`1000C?`/notes), требует отдельного сценария.
4. `Boarding::LoadActionFile`/`LoadActions` (`f_loading.cpp:17-19,129`): `strcpy`/`strcat` в `filename[MAX_PATH]`/`baseName[MAX_PATH]` без ограничения длины `name`; ref также не ограничивает; требуется длинное имя из внешних данных.
5. `cam_twn::xyztoaxay` (`b_cam_twn.cpp:366-377`): два вызова `heading = !heading` (`COMMON_H/cvector.h`) без защиты от нулевого горизонтального вектора; при совпадении точек возможно деление 0/0 (NaN). Ref не проверяет; игровой путь с совпадением не продемонстрирован.
6. `cam_twn::ProcessMessage(DWORD,DWORD,DWORD)` (`b_cam_twn.cpp:424`) разыменовывает `g_controls` без NULL-проверки (Init возвращает 0 при NULL `g_controls`, но engine мог вызвать сообщение после неудачного Init); зависит от поведения ENGINE.
7. `Boarding::CBOARDING_FIGHTER::CBOARDING_FIGHTER` (`d_fighter.cpp:12`) содержит неиспользуемый вызов `player->GetStat(7)`; ref, вероятно, сохраняет этот вызов, вреда нет, но это мёртвый вызов.

## Проверено и чисто

- **Метрики/отчётность:** `reports/reccmp/{Boarding,SQUAD_CONTROL,cam_twn}.json` (и `_full.json`) прочитаны; строки `type=1` пересчитаны; `project_totals.py --module ...` подтверждает:
  - `Boarding`: raw/effective 99.771392%, 115/115, ниже 100% 2/2;
  - `SQUAD_CONTROL`: 99.894707%, 84/84, 2/2;
  - `cam_twn`: raw 98.510918%, effective 98.745110%, 21/21, below raw/effective 4/3.
  Времена отчётов: `Boarding` 12:31:14–15 UTC, `SQUAD_CONTROL` 13:03:02–04 UTC, `cam_twn` 12:42:44–45 UTC (2027-01-01); все исходники модулей старше отчётов; встроенные source-сниппеты `_full.json` сверены с текущими файлами — **0 расхождений** у всех трёх модулей. HEAD `901cec5...` — docs-only коммит 14:02 UTC, на исходники не влияет.
- **Read-only инструменты:**
  - `style_rules_scan.py --module <T> --include-exempt`: `Boarding` candidate=6 (только rule 5: 5 `goto send` + `send:` — документировано §8.19), likely_exempt=60; `SQUAD_CONTROL` candidate=0, likely_exempt=58; `cam_twn` candidate=11 (10 rule 6 `x1/y1/z1/id1/id2` + 1 rule 8 `params[1]` — документировано §8.24), likely_exempt=61. Все candidate соответствуют style-audit §8.19/§8.24/§8.34; rule 4 (asm/intrinsics) = 0 у всех.
  - `blindspots.py --module <T>`: `Boarding` annotated 315/330, documented-unannotated 15, blind 0, **gap-unexplained 0**; `SQUAD_CONTROL` gap-unexplained 0 (blind 184 — CRT/library), Ghidra-only 0; `cam_twn` gap-unexplained 2 (0 with non-padding bytes), Ghidra-only 0; strong structure-only/0 — во всех трёх.
  - `structure_audit.py --module <T>`: `Boarding` 0 strong, 8 weak outside-IDA (документированы notes), в модульном диапазоне `0x10001000..0x10007890` только 3 padding-спана (`0x10006576`, `0x10006b3a`, `0x10007269`); `SQUAD_CONTROL` 0 strong, 9 weak, в диапазоне `0x10001000..0x10006efc` 1-байтный `unclassified` `0x100027ab` (хвост switch-таблицы `SQC_SHIP_INFO::Draw`, документирован notes) + 4 padding; `cam_twn` 0 strong, 1 weak outside-IDA, в диапазоне `0x10001000..0x1000291f` **0** span.
  - `ref_inventory.py`: через импорт `build()`/`check_catalogue()` без записи в репозиторий (OUT не вызывался): `Boarding` 356 bodies: 114 module, 201 library, 41 unknown; `module bodies: 114, marked: 316`, MISSING нет; `SQUAD_CONTROL` 308: 84/185/39, `84/96`, MISSING нет; `cam_twn` 211: 21/169/21, `21/32`, MISSING нет. Сгенерированные inventory совпадают с существующими `reports/inventory/<T>.json`. Лишние маркеры на не-модульных телах соответствуют notes (Boarding `0x100051c0` camera scalar dtor documented; SQUAD `0x100033d0` `??1LOCALIZED_PATH@@QAE@XZ`, CRT; cam_twn 11 LIBRARY).
  - `annotations_lint.py --strict`: exit 0. Маркеры: `Boarding` FUNCTION 115, LIBRARY 201, STRING 124, GLOBAL 19, VTABLE 12; `SQUAD_CONTROL` FUNCTION 84, LIBRARY 12, STRING 131, GLOBAL 26, VTABLE 3; `cam_twn` FUNCTION 21, LIBRARY 11, STRING 16, GLOBAL 12, VTABLE 3. Множество адресов FUNCTION-маркеров точно равно множеству function-строк канонических отчётов у всех трёх (115/115, 84/84, 21/21). Все декорированные `SYMBOL`-имена `SQUAD_CONTROL` (87) и `cam_twn` (23) найдены в analysis PDB; у `Boarding` отсутствуют в PDB только 10 LIBRARY-имён CRT EH-хелперов (`CatchGuardHandler`, `TranslatorGuardHandler`, `FindHandler`, `FindHandlerForForeignException`, `TypeMatch`, `CatchIt`, `CallCatchBlock`, `ExFilterRethrow`, `BuildCatchObject`, `AdjustPointer`) — это LIBRARY-строки, не модульный код.
  - `reccmp-datacmp.exe --target <T> --all --verbose`: `Boarding` **19 vars / 0 issues**; `SQUAD_CONTROL` **26 / 0**; `cam_twn` **12 / 0**.
  - `reccmp-verexp.exe`: пусто у всех трёх.
  - `reccmp-vtable.exe`: `Boarding` **12 таблиц, 100%**; `SQUAD_CONTROL` **3, 100%**; `cam_twn` **3, 100%**.
- **Жёсткие правила (grep по `sd1_source/<T>/`):** нет комментариев `//`/`/*` во всех `.cpp`/`.h` трёх модулей; нет `__FILE__`/`__LINE__`; нет не-ASCII/cp1251; все `.cpp`/`.h` — CRLF; нет `__asm`/intrinsics (`style_rules_scan` rule 4 = 0, grep `__asm`/`asm(` пуст); нет байтовых патчей, `git status` показывает только исходные untracked `docs/decompilation-review.md` и `reviews/`, отслеживаемые файлы не изменены, индекс не тронут. `reinterpret_cast` только в `Boarding/f_loading.cpp:199,270,274` (`*reinterpret_cast<const dword *>(...)` против `"none"` 4-байтного префикса) — сверено с `ref/rea/ida/Boarding/asm/10003C80.asm` (`0x10003db2`, `0x10003f9d`, `0x10003ffc` `cmp dword ptr [..], 656E6F6Eh`) и `notes/boarding.md:72-75`, форма типизированная и эквивалентная ref; других raw-view/raw-pointer конструкций нет.
- **Исключения style-audit выборочно:** §8.19 — `TruncToFloat` (`e_boarding.cpp:442,444`) использует `COMMON_H/d_types.h`, ref `OnActorHit 0x10004B20` содержит `__ftol`/`fild`; переименования `catch (int exceptionCode)`/`catch (char *errorText)`/`BoardingStrHash(text)` присутствуют; `goto send` проверен (N1); §8.24 — реальные reference-имена `x1/y1/z1` и `id1/id2` подтверждены строками `docs/strings/cam_twn.json` (`g_funcXyzName`/`g_funcFreePosName`), `params[1]` — flexible-tail layout; §8.34 — candidate=0, исключений нет.
- **Совпадение исходников с ref-описанием:** `Boarding::LoadDecoration` `"none"`-сравнения; `Boarding::LoadMan` общий send-блок; `cam_twn` `CheckZombi`/`Execute`/`ProcessMessage` вызовы/ветви/обработчики (по diff отчётов и выборочному asm); `SQUAD_CONTROL::Init`/`Execute`/`Realize`/`ProcessMessage` вызовы и ветви; `SQUAD_CONTROL::SQC_SHIP_DATA::Draw` — ref `100030A0.asm`.

## Покрытие и ограничения

- **Покрыто:** все 3 модуля пачки (115 + 84 + 21 = 220 строк), все строки ниже 100% (8 raw / 7 effective) разобраны по отчётам, коду и ref-asm/диффам; все документированные исключения/остатки §8.19, §8.24, §8.34 и записи `docs/original-engine-bugs.md` по этим модулям; исходники: полностью прочитаны `sd1_source/cam_twn/*` (4 файла), `sd1_source/Boarding/*` (12 файлов, кроме необязательного хвоста `ToggleSwords`/части `d_fighter`), ключевые файлы `SQUAD_CONTROL` (все файлы прочитаны или выборочно: `e_entity.cpp`, `b_quad.cpp`, `b2_quad_draw.cpp`, `c_icon.cpp`, `d_shipinfo.cpp`, `e_action.cpp`, `f_shipdata.cpp`, `g_path.cpp`, `g2_path2.cpp`, `h_idf.cpp`, `h_idg_header.cpp`, `i_system.cpp`, `k1/k2/k4_helpers.cpp`; `i2_system_names.cpp`/`0_data.cpp` не открывались); заголовки `Boarding.h`, `SQUAD_CONTROL.h`, `CAM_TWN.h`, `COMMON_H/entity.h`, `COMMON_H/cvector` (через notes). Ref asm: `Boarding` `100040D0`, `10003C80` (окна), `10005580`, `10005680`, `10005790`, `100014D0` (хвост); `SQUAD_CONTROL` `10004570` (окна), `10003ED0`, `100053D0`, `10003E70`, `100021D0`, `10002AB0`, `10001410`, `100030A0`, `100038E0`, `100032B0`, `10002A80`; `cam_twn` `10001180`, `10001490`, `100014E0`, `10001670` (вызовы/ветви), `100025A0`, `100021B0`, `10001D70` (выборочно), `10001F50` (через diff). `ref_inventory`/`annotations_lint`/`datacmp`/`verexp`/`vtable`/`blindspots`/`structure_audit`/`style_rules_scan` выполнены read-only.
- **Не проверялось (честно):** пересборка/линковка и `.text`/Rich/toolchain parity не запускались (запрещены ограничениями; `.text` значения из notes/style-audit не перепроверены); не проводилась построчная ревизия всех 220 функций по полному asm (проверены все низкие строки, исключения, баги, asm-фрагменты, недавние изменения и подозрительные места); CRT/LIBRARY-тела не аудировались; полный поиск оригинальных багов эвристикой не исчерпывающий; PotC 1.03 не использовался; `docs/TOOLS.md` не потребовался.
- **Побочные эффекты:** `ref_inventory` не запускался через CLI (во избежание перезаписи `reports/inventory/`), использован импорт `build/check_catalogue`; `reccmp-*` запускались без `--json/--html`. `sd1_source/`, `reports/`, `notes/`, `docs/`, `reccmp/`, `tools/` и git-индекс не изменялись; создан только `reviews/B08-Boarding.md`.

## Открытые вопросы

1. Завести ли в `docs/original-engine-bugs.md` отдельные записи: `Boarding` IDF (`B08-Boarding-M1`), `SQUAD_CONTROL` `m_playerShip`-NULL (`B08-SQUAD_CONTROL-M1`), destructor uninit (`M2`), `Init` cleanup (`M3`), `SQC_SHIP_DATA::Draw`/IDF extras (`M4`), `cam_twn` services (`B08-cam_twn-M1`)?
2. Удалить codegen-only мёртвые операторы/returns (`B08-Boarding-M2`) и `spilledLength`-ветку (`B08-SQUAD_CONTROL-m1`) или оформить их как явные исключения style-audit? Удалять ли/документировать ли `#pragma optimize` (`B08-Boarding-m1`)?
3. Синхронизировать ли устаревшие counts/цитаты в `notes/boarding.md`, `notes/squad_control.md`, `notes/cam_twn.md` и `docs/original-engine-bugs.md` (`#221`, `#375`, `#376`, `#379`) — решение за владельцем/координатором.
