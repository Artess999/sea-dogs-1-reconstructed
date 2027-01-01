# B22-characters — независимое ревью: zombi, MAN, drunkard, Blood, FALL

- Дата ревью: 2027-01-01
- HEAD: `901cec5fb5e5c0b6683d63331b333452833a8763`
- Рабочая папка: `D:\sea-dogs-1-reconstructed` (worktree не создавался)
- Режим: read-only. Ревьюер не менял `sd1_source/`, `reports/` (кроме git-ignored
  `reports/inventory/{zombi,MAN,drunkard,Blood,FALL}.json`, перезаписанных
  `ref_inventory.py --check-catalogue`), `notes/`, `docs/`, `reccmp/`, `tools/`,
  git-индекс. Единственный созданный файл — `reviews/B22-characters.md`.
- Замечание о дереве: во время ревью другие воркеры параллельно изменили
  `docs/original-engine-bugs.md` (новые записи 390–405, не по модулям B22) и
  создали untracked `docs/blind-spots.*`, `docs/structure-spans.csv`. Это не
  действия ревьюера B22.

## Состав пачки и метрики

Метрики сняты из `reports/reccmp/<T>.json` (формат 1, `data[]`, поле
`matching`) по той же accounting, что `tools/recon/project_totals.py`
(`function_rows` = rows type 1/10, `matching < 1` = ниже 100%). Дополнительно
выполнены live read-only проверки: `reccmp-datacmp --all --verbose`,
`reccmp-vtable`, `reccmp-verexp`, `annotations_lint --strict`,
`style_rules_scan --include-exempt`, `blindspots`, `structure_audit`,
`ref_inventory --check-catalogue`. Сборки/линковки не запускались.

| Модуль | Accuracy / Progress | Implemented / function_count | Ниже 100% | Вердикт | Находки (B/M/m/N) | Кратко |
|---|---|---:|---|---|---|---|
| `zombi` | 99.060962% / 99.060962% | 42 / 42 | 5 | **FINDINGS** | 0 / 2 / 1 / 1 | Функционально полон; не заведены в bug-log дефекты IDF, Init/LoadActions, overflow sab/m_points, `% m_id`; stale notes |
| `MAN` | 98.996839% / 98.996839% | 32 / 32 | 1 | **FINDINGS** | 0 / 2 / 1 / 0 | Функционально полон; не заведены дефекты IDF, NULL FindField/LoadActions, overflow sab; stale notes |
| `drunkard` | 99.843301% / 99.843301% | 28 / 28 | 1 | **FINDINGS** | 0 / 2 / 2 / 0 | Функционально полон; не заведены дефекты IDF, Init/LoadAnimSet, div0, `m_modelPath`; stale notes; LF-only `c_load.cpp` |
| `Blood` | 99.125085% / 99.125085% | 19 / 19 | 2 | **FINDINGS** | 0 / 1 / 1 / 0 | Не заведён `m_free &=` (слоты/частицы никогда не освобождаются); stale notes |
| `FALL` | 97.107692% / 97.107692% | 15 / 15 | 1 | **FINDINGS** | 0 / 1 / 1 / 1 | Не заведены uninitialized-поля Execute и unchecked `GetTrack`; stale notes; NOTE по style-ledger |

Строки ниже 100% и сверка с `notes/<T>.md`:

| Модуль | Строки ниже 100% (matching) | Сверка с notes |
|---|---|---|
| `zombi` | `ZOMBI::Init` 0.977099; `ZOMBI::ProcessMessage(LPBYTE)` 0.984916; `ZOMBI::AvoidCollisions` 0.672655; `ZOMBI::Execute` 0.989311; `ZOMBI::LoadActions` 0.981623 | Все 5 разобраны в `notes/zombi.md`; учтена и §8.36. Но `notes/zombi.md:110` ошибочно держит `Realize 72.28` (в отчёте 1.000000). |
| `MAN` | `MAN::CheckCollision` 0.678988 | Разобран в `notes/man.md` и §8.35 (stack-colouring/x87; исключение rule-7 подтверждено как false positive). |
| `drunkard` | `DRUNKARD::LoadAnimSet` 0.956124 | Разобран в `notes/drunkard.md` (текст про 95.43 устарел; фактически 95.61) и §8.49 (кандидаты только `f2`). |
| `Blood` | `BLOOD::Spawn` 0.909524; `BLOOD_ITEM::Update` 0.924242 | Оба разобраны в `notes/blood.md`; §8.65 кандидатов 0. |
| `FALL` | `FALL::Execute` 0.566154 | Разобран в `notes/fall.md`: 56.62%, 14/15 exact, 3 vtable 100%. |

Live-проверки (совпали с canonical-отчётами и ожиданиями):

| Модуль | datacmp vars/issues | vtable | verexp | annotations_lint --strict |
|---|---|---|---|---|
| `zombi` | 2 / 0 | 5 таблиц, 100% | пуст | rc 0 |
| `MAN` | 2 / 0 | 5 таблиц, 100% | пуст | rc 0 |
| `drunkard` | 0 / 0 | 5 таблиц, 100% | пуст | rc 0 |
| `Blood` | 1 / 0 (`s_texture = -1`) | 3 таблицы, 100% | пуст | rc 0 |
| `FALL` | 0 / 0 | 3 таблицы, 100% | пуст | rc 0 |

`reports/reccmp/index.html` содержит все 5 целей со значениями, совпадающими с
JSON (`zombi` 99.06096, `MAN` 98.99684, `drunkard` 99.84330, `Blood` 99.12509,
`FALL` 97.10769).

## Находки — подтверждённые

### MAJOR

#### Z-M1. `zombi`: дефекты `IDF` (Open/Close/LoadIndex/LoadRecord/FindField) не заведены в `docs/original-engine-bugs.md`
- Модуль: `zombi`
- Файл: `sd1_source/zombi/b_idf.cpp:26-61, 73-87, 97-145, 150-165`; класс `IDF`
  (в notes назван `ZOMBI_IDF`, фактически текущий символ — `?Open@IDF@@...`).
- Суть: в модуле воспроизведён исходный `IDF`, но ни один его дефект не внесён
  в bug-log (есть аналогичные записи для ENGINE #81, CANNON #170, TWN_FONTOMS
  #200, SQUAD_CONTROL #222, NAVIGATOR #344, FANTOMS #373, CORE #390):
  1. `Open` при `CreateFileA == INVALID_HANDLE_VALUE` возвращает 0, оставляя
     `m_hFile == -1`; последующие `Close`/`~IDF` делают
     `if (m_hFile) CloseHandle(m_hFile)` → `CloseHandle(-1)`. При отказе
     `ReadHeader()`/`LoadIndex()` `Open` возвращает 0 без закрытия handle и без
     освобождения частичных аллокаций; `strcpy(m_filename, filename)` без
     границы.
  2. `LoadIndex`: при отказе `malloc` под `m_keys` возвращает 0, оставив
     выделенный `m_offsets` (утечка); результат `LoadRecord` не проверяется, а
     `m_keys[record] = m_fields[0].id` читается даже при неудачном `LoadRecord`.
  3. `LoadRecord`: отрицательный `recordIndex` проходит проверку
     `if (recordIndex >= m_recordCount)` (нет проверки `< 0`) → чтение
     `m_offsets[negative]` за пределы массива; при попадании в кэш
     `m_currentRecord` не обновляется (обновление только на файловой ветке).
  4. `FindField` вызывает `LoadRecord` без проверки результата и сканирует
     устаревшие `m_fieldCount`/`m_fields` после ошибки чтения.
- Доказательство: `ref/rea/ida/zombi/asm/100011C0.asm` — `0x100011eb call
  CreateFileA`, `0x100011f1 cmp eax,0FFFFFFFFh`, `0x10001205 call sub_100013A0`
  (отказ → `ret 4` без Close), `0x10001276-0x10001281` `if (m_hFile)
  CloseHandle` в `Close`; `ref/rea/ida/zombi/asm/100012D0.asm` —
  `0x1000131b call _malloc` (keys), отказ `0x1000132d ret` без `_free`,
  `0x10001361 call sub_100013E0`, `0x1000136c mov edx,[esi+14h]`;
  `ref/rea/ida/zombi/asm/100013E0.asm` — `0x10001402 cmp esi,[ebx+8]; jl`
  (нет проверки отрицательного индекса), `0x10001483..0x100014c7` ветка кэша
  возвращает 1 до записи `m_currentRecord` (`0x1000150e` только в файловой
  ветке); `ref/rea/ida/zombi/asm/100015C0.asm` `0x100015d6` игнорирует результат
  `LoadRecord`. Отчёт: `reports/reccmp/zombi.json` эти строки 100%.
- Действие: добавить запись (или расширить общую запись по IDF) с указанием
  модуля, адресов, источника, эффекта и статуса «сохранено для соответствия
  ref/». Исходники не менять.

#### Z-M2. `zombi`: не заведены прочие оригинальные дефекты (Init/LoadActions/overflow/div0)
- Модуль: `zombi`
- Файлы/строки:
  - `sd1_source/zombi/c_logic.cpp:41-42` — `ZOMBI::Init` читает
    `m_actions[0].start_action/.end_action` до инициализации `m_actions`
    (`m_actions` не инициализирован ни конструктором, ни Init; `memset` только
    в `LoadActions` после успешного `Open`). Аналог записи #256 для MAN, но для
    zombi не записан.
  - `sd1_source/zombi/d_ai.cpp:978-1030` — `LoadActions`: цикл
    `for (recordIndex = 0; recordIndex <= m_idf.m_recordCount; ...)` включает
    `recordIndex == m_recordCount`, где `FindField` возвращает NULL, а результат
    сразу идёт в `_strcmpi` (строка 980); при отсутствии sentinel/записи
    `strlen(FindField(...))` (строка 1001) и `strcmp` (1007) получают NULL;
    все четыре `sscanf(FindField(...))` (1021–1024) без NULL-проверки; локальный
    `animFileName[100]` (961) не инициализирован, но используется в 989/991 при
    отсутствии совпадения. Запись #64 покрывает только `speed`.
  - `sd1_source/zombi/c_logic.cpp:227,229` — `m_sab1[m_sab1Count++]` /
    `m_sab2[m_sab2Count++]` без проверки ёмкости `ZOMBI_SABER_GROUP_CAPACITY = 2`
    (`ZOMBI.h:40`); при более чем 2 группах с тегом `sab1`/`sab2` — запись за
    пределы массивов в соседние поля объекта (аналог #105 drunkard, но для
    zombi/MAN не заведён).
  - `sd1_source/zombi/d_ai.cpp:524-530` — `AddTrajectoryPoint` пишет
    `m_points[m_pointCount]` и инкрементирует счётчик без ограничения
    `ZOMBI_POINT_CAPACITY = 100`; >100 точек переполняют `m_points[100]` /
    соседний `m_filtered`. `SelectPathPoint` затем копирует до `m_pointCount`
    элементов в `m_filtered[100]`.
  - `sd1_source/zombi/d_ai.cpp:402` — `srand((dword)rand() * GetTickCount() %
    m_id)`: при `m_id == 0` деление на ноль (`GetTickCount() % 0`).
  - Дополнительно к существующим записям: #87 не упоминает переполнение
    `sprintf(m_actionsPath, "RESOURCE\\WORLDS\\%s", m_modelFileName)` в
    `m_actionsPath[60]` (`c_logic.cpp:162`; префикс 16 + имя до 60 байт); #90
    (zombi-часть) не упоминает переполнение локального `fileName[80]` в
    `LoadSounds` (`d_ai.cpp:1034..`).
- Доказательство:
  - Init: `ref/rea/ida/zombi/asm/100016F0.asm` `0x100017c4 fild dword ptr
    [esi+224E0h]`, `0x100017d5 mov eax,[esi+224E4h]` (поля `m_actions[0]`;
    запись в `m_actions` начинается только в `LoadActions`, `rep stosd` в
    10004300.asm `0x10004cd3`).
  - LoadActions: `ref/rea/ida/zombi/asm/10004300.asm` `0x10004ba1 call
    sub_100015C0` (FindField) → `push eax` → `0x10004ba7 call __strcmpi` без
    `test eax`; `0x10004ce8 call sub_100015C0` → `0x10004cef..0x10004cf4
    repne scasb` (strlen по NULL); `0x10004d11 call sub_100015C0` → `__strcmpi`;
    `0x10004d5e/80/a2/c4 call sub_100015C0` → `push eax` в `_sscanf`
    (`0x10004d64/86/a8/ca`).
  - sab: `ref/rea/ida/zombi/asm/10001930.asm` `0x10001cdf..0x10001cf3`
    (`mov [ebp+ecx*4+22494h]`, `inc [ebp+224A4h]`), `0x10001d0f..0x10001d29`
    (`mov [ebp+eax*4+2249Ch]`, `inc [ebp+224A8h]`) — сравнения с 2 нет.
  - points: `ref/rea/ida/zombi/asm/10004DF0.asm` `0x10004df0 mov
    eax,[ecx+23800h]`, запись по `eax` со stride 12, `0x10004e33 inc eax` без
    сверки с 100.
  - div0: `ref/rea/ida/zombi/asm/10002FA0.asm` `0x10002ffd div dword ptr
    [esi+4]`.
- Действие: внести отдельные записи в `docs/original-engine-bugs.md` (или
  расширить #64/#87/#90), поведение сохранить как есть.

#### M-M1. `MAN`: дефекты `IDF` (Open/Close/LoadIndex/LoadRecord/FindField) не заведены в bug-log
- Модуль: `MAN`
- Файл: `sd1_source/MAN/b_idf.cpp:47-64, 88-109, 112-148, 151-165`
  (`IDF` в `COMMON_H/idf_reader.h`, реализация в TU MAN).
- Суть: тот же набор дефектов, что Z-M1: `Open` оставляет `m_hFile == -1` при
  `INVALID_HANDLE_VALUE` и не закрывает/не освобождает при отказе
  `ReadFile`/`LoadIndex`; `strcpy(m_filename, filename)` без границы; `LoadIndex`
  теряет `m_offsets` при отказе malloc `m_keys`, игнорирует `LoadRecord` и
  читает `m_fields[0].id`; `LoadRecord` принимает отрицательный индекс и при
  кэш-хите не обновляет `m_currentRecord`; `FindField` сканирует устаревшие
  поля после ошибки `LoadRecord`.
- Доказательство: `ref/rea/ida/MAN/asm/100012A0.asm` `0x100012bb call
  CreateFileA`, `0x100012c1 cmp eax,0FFFFFFFFh`, `0x100012f8 call ReadFile`,
  `0x1000130b call sub_100013D0` (LoadIndex), отказы возвращают 0 без Close;
  `ref/rea/ida/MAN/asm/100014A0.asm` `0x100014c2 cmp esi,eax; jl` (нет проверки
  `< 0`), ветка кэша до `0x1000159?` не пишет `m_currentRecord`, запись
  `0x100015ce mov [ebx+221A4h],edx` только в файловой ветке. Строки MAN в
  `reports/reccmp/MAN.json` — 100%.
- Действие: добавить запись в bug-log (аналогично #81/#170/#200/#222/#344/#373/
  #390) с адресами и эффектом; исходники не менять.

#### M-M2. `MAN`: не заведены NULL/границы в `LoadActions` и overflow `sab1`/`sab2`
- Модуль: `MAN`
- Файлы/строки:
  - `sd1_source/MAN/d_logic.cpp:752-755, 756-782` — `LoadActions` очищает
    `m_actions` (`memset 0x578`) только внутри успешного `if (m_idf.Open(...))`;
    при отказе Open массив остаётся неинициализированным; `while (1)` не
    ограничен числом записей IDF; результат `FindField("name")` подставляется в
    `strlen` (758) и `strcmp` (764), а результаты `FindField(...)` для
    `name`/`start_action`/`end_action`/`speed` — прямо в `_sscanf` (778–781) без
    NULL-проверки. #64 покрывает только `speed`; аналог #196 (TWN_FONTOMS) и
    #197 (TWN_FONTOMS Init продолжает с неинициализированным `m_actions`).
  - `sd1_source/MAN/c_man.cpp:195,197` — `m_sab1[m_sab1Count++]` /
    `m_sab2[m_sab2Count++]` без проверки `MAN_SABER_GROUP_CAPACITY = 2`
    (`MAN.h:39`).
- Доказательство: `ref/rea/ida/MAN/asm/10003F00.asm` `0x10004836 call
  sub_10001680` (FindField) → `mov edi,eax; repne scasb` без `test eax` (NULL);
  `0x10004868 call sub_10001680` → `mov dl,[eax]` (сравнение имён); `0x100048e8/
  d0e/d32/d54 call sub_10001680` → `push eax` → `0x100048ee/916/938/95a call
  _sscanf`; `ref/rea/ida/MAN/asm/10001A80.asm` `0x10001dc7..0x10001ddb`
  (`mov [ebx+ecx*4+224A4h]`, `inc [ebx+22E44h]`), `0x10001df7..0x10001e11`
  (`mov [ebx+eax*4+224ACh]`, `inc [ebx+22E48h]`) без проверки границы 2.
- Действие: внести записи в bug-log (для LoadActions — NULL FindField/нет
  ограничителя записей/неинициализированные `m_actions` при отказе Open; для
  `sab` — overflow массивов объектов). Поведение сохранить.

#### D-M1. `drunkard`: дефекты `DRUNKARD_IDF` (Open/Close/LoadIndex/LoadRecord/FindField) не заведены в bug-log
- Модуль: `drunkard`
- Файл: `sd1_source/drunkard/d_file.cpp:51-67, 81-96, 105-145, 154-166`
  (класс `DRUNKARD_IDF` в `drunkard.h`).
- Суть: те же дефекты IDF, что Z-M1/M-M1: при `INVALID_HANDLE_VALUE` поле
  `m_hFile` остаётся `-1`, `~DRUNKARD_IDF`/`Close` делают `if (m_hFile)
  CloseHandle(m_hFile)` → `CloseHandle(-1)`; отказ `ReadFile`/`LoadIndex`
  возвращает 0 без Close/free; `strcpy(m_filename, filename)` без границы;
  `LoadIndex` теряет `m_offsets` при отказе malloc `m_keys`, игнорирует
  `LoadRecord`, читает `m_fields[0].id`; `LoadRecord` принимает отрицательный
  `index` и кэш-хит не обновляет `m_currentRecord`; `FindField` не проверяет
  результат `LoadRecord`.
- Доказательство: `ref/rea/ida/drunkard/asm/10002570.asm` `0x1000258b call
  CreateFileA`, `0x10002591 cmp eax,0FFFFFFFFh`, `0x100025c8 call ReadFile`,
  `0x100025db call sub_100026A0` (LoadIndex), отказы — `ret` без Close;
  `ref/rea/ida/drunkard/asm/10002770.asm` `0x10002792 cmp esi,eax; jl` (нет
  `<0`), кэш-возврат до записи `m_currentRecord` (`0x1000289e mov
  [ebx+221A4h],edx` только на файловой ветке). Строки `DRUNKARD_IDF::*` в
  `reports/reccmp/drunkard.json` — 100%.
- Действие: добавить запись в bug-log по `DRUNKARD_IDF`; исходники не менять.

#### D-M2. `drunkard`: не заведены Init/LoadAnimSet uninit+NULL, div0 в Execute, `m_modelPath` overflow
- Модуль: `drunkard`
- Файлы/строки:
  - `sd1_source/drunkard/b_drunkard.cpp:33-34` — `DRUNKARD::Init` читает
    `m_anims[0].start_action/.end_action` до инициализации `m_anims`; `m_anims`
    обнуляется только внутри `LoadAnimSet` при успешном Open (343). Аналог #256
    MAN; при отказе Open/до LoadAnimSet `m_anims` остаётся uninitialized (Execute
    затем читает `m_anims[22]`, `m_anims[8]`, `m_anims[m_queue[...]]`).
  - `sd1_source/drunkard/b_drunkard.cpp:326-358` — `LoadAnimSet`:
    `while (record <= m_file.m_recordCount)` (326) включает `record ==
    recordCount`, где `FindField` возвращает NULL → `_strcmpi(NULL, path)` (328);
    `strcat(selectedPath, FindField(record,"anim_file"))` (331) без NULL-проверки;
    `while (1)` (344) без ограничения записей IDF; `strlen(FindField(animRecord,
    "name"))` (346), `strcmp(matchValue, ...)` (353) и четыре `sscanf` (355–358)
    получают результат `FindField` без NULL-проверки.
  - `sd1_source/drunkard/b_drunkard.cpp:186-194, 218-223` — `Execute`: при
    `m_totalWeight == 0` показывается `MessageBoxA("max_prior=0")`, но выполнение
    продолжается в `rand() % m_totalWeight` (194) → деление на ноль; во второй
    ветке (`m_mode != 0`) сумма `m_totalWeight` вообще не проверяется (223 →
    `rand() % m_totalWeight`).
  - `sd1_source/drunkard/b_drunkard.cpp:193,222` — `GetTickCount() % m_id` при
    `m_id == 0` → деление на ноль (аналогично Z-M2 для zombi).
  - `sd1_source/drunkard/b_drunkard.cpp:74,77` — `memcpy(m_modelName, ...,
    nameLength)` без границы и `sprintf(m_modelPath, "RESOURCE\\WORLDS\\%s",
    m_modelName)` в `m_modelPath[80]`: #87 описывает только переполнение
    `m_modelName[80]`, но не переполнение `m_modelPath[80]` от 16-байтного
    префикса + имени.
- Доказательство:
  - Init: `ref/rea/ida/drunkard/asm/100011D0.asm` `0x1000127b mov
    eax,[esi+22524h]`, `0x10001281 mov ecx,[esi+22528h]` — чтение
    `m_anims[0]` (`+224EC + 0x38/0x3C`) до любых записей в `m_anims`; `memset`
    в `LoadAnimSet` `ref/rea/ida/drunkard/asm/10001BC0.asm` `0x1000228d..99`.
  - LoadAnimSet: `ref/rea/ida/drunkard/asm/10001BC0.asm` `0x100021b8..c1
    cmp esi,eax; jle` (включает `recordCount`), `0x100021a6 call
    sub_10002950` → `0x100021ac call __strcmpi` без `test eax`; `0x10002202
    call sub_10002950` → `0x10002207 mov edi,eax; 0x10002209..15 repne scasb`
    без NULL-теста; `0x100022a4 call sub_10002950` → `0x100022a9 mov edi,eax;
    repne scasb`; `0x100022d4 call sub_10002950` → `0x100022d9 mov dl,[eax]`;
    `0x10002357/82/a4/c6 call sub_10002950` → `push eax` в `_sscanf`
    (`0x1000235d/388/3aa/3cc`).
  - Execute: `ref/rea/ida/drunkard/asm/100016F0.asm` `0x10001791 call
    MessageBoxA` затем сразу `0x100017be idiv dword ptr [esi+230CCh]` (нет
    проверки нуля); вторая ветка `0x100018af idiv dword ptr [esi+230CCh]` без
    проверки; `0x100017aa div dword ptr [esi+4]` и `0x1000189b div dword ptr
    [esi+4]` (`% m_id`).
  - m_modelPath: `ref/rea/ida/drunkard/asm/100012F0.asm` `0x10001369 lea
    edi,[ebp+23194h]` + `0x10001373..84 rep movsd/movsb` (m_modelName[80]),
    `0x10001386 lea esi,[ebp+231E4h]` (m_modelPath[80]), `0x1000138c` формат
    `"RESOURCE\\WORLDS\\%s"`, `0x10001392 call _sprintf`.
- Действие: внести записи в bug-log (включая расширение #87 для
  `m_modelPath`), поведение сохранить.

#### B-M1. `Blood`: `BLOOD_ITEM::Update` не может выставить `m_free` в 1 — слоты не переиспользуются, мёртвые частицы остаются «живыми»
- Модуль: `Blood`
- Файл: `sd1_source/Blood/BLOOD_ITEM.cpp:9, 45, 50, 71`;
  `sd1_source/Blood/BLOOD.cpp:75`.
- Суть: конструктор ставит `m_free = 1` (свободен), `BLOOD_ITEM::Spawn`
  ставит `m_free = 0` (занят/активен). `Update` выполняет тело только при
  `if (!m_free)` (т.е. `m_free == 0`) и внутри делает
  `m_free &= (vertex.y < 0.0f)`. `0 & x` всегда 0, поэтому после Spawn флаг
  никогда не становится 1: `BLOOD::ProcessMessage` никогда не находит свободный
  слот (его ветка `if (m_items[itemIndex]->m_free)` мертва), `m_items` растёт
  через `realloc` при каждом `MSG_BLOOD_SPAWN`, а все старые частицы продолжают
  обновляться/рисоваться (цвет 0) бесконечно до удаления `BLOOD`.
- Доказательство: `ref/rea/ida/Blood/asm/10001760.asm` — `0x10001766 mov
  al,[ebx+4]; test al,al; jnz` (выход при `m_free != 0`), `0x10001806..0x1000181a`
  вычисление `al = (y < 0)`, `0x1000181c and [ebx+4], al` — именно побитовое
  `&=`, сохраняющее 0; `CreateEntity`/ctor `0x100015c0` (10001600/10001760
  строки 100%) задают `m_free=1/0`. В `docs/original-engine-bugs.md` записей по
  `m_free`/`BLOOD_ITEM::Update` нет (есть #33, #52, #120, #211 — они про другое).
- Действие: добавить запись в bug-log (`BLOOD_ITEM::Update`, `0x10001760`,
  `and [ebx+4],al`; эффект и статус «сохранено»). Поведение не менять.

#### F-M1. `FALL`: `Execute` читает неинициализированные поля `m_state`/`m_mass`/`m_velocity`/`m_angularVelocity`; unchecked `GetTrack`
- Модуль: `FALL`
- Файлы/строки:
  - `sd1_source/FALL/FALL.h:61-64` (`m_state`, `m_mass`, `m_velocity`,
    `m_angularVelocity`), `sd1_source/FALL/b_fall.cpp:83-88, 122, 132, 160, 166,
    194` (чтение до каких-либо записей в модуле); единственный писатель —
    `FALL::ProcessMessage` (`b_fall.cpp:56-70`) при `MSG_ENGINE_SET_DATA (0x0E)`.
    Конструктор модуля — `GAME_ENTITY::GAME_ENTITY` (`a_base.cpp:6-13`) — не
    инициализирует эти поля; `FALL::Init` (`b_fall.cpp:29-44`) — тоже. Если
    `Execute` вызван до `ProcessMessage(0x0E)`, чтение uninitialized UB (аналог
    #91/#48/#172 и др.).
  - `sd1_source/FALL/b_fall.cpp:231-233` — `m_service->GetTrack(...)` результат
    `group` сразу разыменовывается в `group->m_vertexCount` без NULL-проверки;
    запись #274 покрывает только `BuildChainList`/`GetEntity`.
- Доказательство: `ref/rea/ida/FALL/asm/10001000.asm` (ctor) обнуляет только
  блоки `+0x84` (16 dwords), `+0x104` (3 dwords), `+0x140` (6 dwords), пишет
  `+0x18=1`, `+0x10=-1`; `ref/rea/ida/FALL/asm/10001180.asm` (Init) пишет
  `+0x184` (api), `+0x188` (service), `+0xC` (0x11), `+0x178..+0x17F`
  (unk_vec3); записей в `+0x158/+0x15C/+0x160/+0x16C` нет. `ref/rea/ida/FALL/
  asm/10001210.asm` читает `[ebp+158h]` (`0x100012d1 test ah,1`), `+0x160`/
  `+0x16C` (`0x10001264 fmul [ebp+16Ch]` и далее), `m_mass`; до этого записей
  в них нет. `GetTrack`: `0x10001e0c call dword ptr [edx+54h]`, сразу
  `0x10001e0f mov edx,[eax+8]` без `test eax`. Записи по этим дефектам в
  bug-log отсутствуют (#41/#274 — другие).
- Действие: добавить запись (или две) в bug-log; поведение сохранить.

### MINOR

#### Z-m1. `zombi`: `notes/zombi.md` устарел по метрикам, данным и именам классов
- Модуль: `zombi`
- Файл: `notes/zombi.md:5, 19, 21, 61, 73-92, 110, 118-127, 305` vs текущие
  `reports/reccmp/zombi.json`, `reccmp/annotations/zombi.cpp`,
  `sd1_source/zombi/ZOMBI.h`.
- Суть: notes заявляет `datacmp` 14 variables / 96 STRING / 14 GLOBAL, фактически
  live `datacmp` 2 variables (2 GLOBAL: `g_months`, `g_deadOne`), а аннотации
  содержат 108 STRING; notes использует удалённые классы/символы `ZOMBI_BASE`,
  `ZOMBI_IDF`, `??0ZOMBI_BASE...` (фактически `GAME_ENTITY`, `IDF`,
  `??0GAME_ENTITY...`); строка карты `0x10003f10 Realize` указана как 72.28, в
  отчёте — 100.00. Часть сдвига вызвана коммитами 29a45ccc/09e80ab2/b01d7a69
  (inline STRING, GAME_ENTITY), notes не обновлены.
- Доказательство: вывод `reccmp-datacmp --target zombi --all --verbose`
  (`Variables: 2. Issues: 0`), подсчёт маркеров `reccmp/annotations/zombi.cpp`
  (`FUNCTION 42, LIBRARY 166, GLOBAL 2, STRING 108, VTABLE 5`), строка
  `reports/reccmp/zombi.json` `0x10003f10 matching 1.0`, `reccmp/annotations/
  zombi.cpp` символы `??0GAME_ENTITY@@QAE@XZ`, `?Open@IDF@@...` (все FUNCTION-
  символы присутствуют в текущем PDB).
- Действие: актуализировать notes (числа, имена, строку Realize); поведение и
  приёмка не затронуты.

#### Z-N1. `zombi`: `#pragma optimize("w", off/on)` в `c_logic.cpp` не отражён в ledger §8.36
- Модуль: `zombi`
- Файл: `sd1_source/zombi/c_logic.cpp:1, 103`; `notes/zombi.md` (Residues п.1),
  `docs/style-rules-audit.md` §8.36.
- Суть: pragma используется для сохранения alias-schedule `ZOMBI::Init` и
  описана в notes, но не упомянута в исключениях §8.36 (в отличие от практики
  B20/FIREPLACE2 и замечания B09 по `sea`).
- Доказательство: `style_rules_scan` её не относит к allowlist asm (кандидатов
  rule 4 нет), но `Select-String` находит pragma; notes Residues п.1 объясняет
  причину. Не нарушение hard rules, только неполный ledger.
- Действие: по желанию добавить строку в §8.36/notes о документированном
  pragma-исключении.

#### M-m1. `MAN`: `notes/man.md` устарел по данным/именам и расходится с §8.35 по `.text`
- Модуль: `MAN`
- Файл: `notes/man.md:5, 18, 20-21, 27-28, 72-81, 107-108, 143, 315, 376`
  vs `reports/reccmp/MAN.json`, `reccmp/annotations/MAN.cpp`,
  `reports/reccmp/...`/`docs/style-rules-audit.md:2444`.
- Суть: notes заявляет `datacmp` 20 variables / 87 STRING / 20 GLOBAL, фактически
  2 variables (2 GLOBAL: `g_deadControlCount`, `g_months` — live `datacmp
  --target MAN` даёт `Variables: 2`), аннотации 105 STRING / 2 GLOBAL; используются устаревшие
  `MAN_BASE`/`MAN_CONTROLS::Find` символы вместо `GAME_ENTITY`/`KEY_TABLE`;
  одновременно notes указывает `.text` accepted/analysis `0xa588` (стр. 21),
  parity `0xa578` (стр. 28) и `0xa598` (стр. 376), а §8.35 — `0xa598`.
- Доказательство: live `reccmp-datacmp --target MAN --all --verbose` (`Variables:
  2. Issues: 0`), подсчёт маркеров `reccmp/annotations/MAN.cpp` (`FUNCTION 32,
  LIBRARY 166, GLOBAL 2, STRING 105, VTABLE 5`); текущие FUNCTION-символы в
  аннотациях — `??0GAME_ENTITY@@QAE@XZ`, `?Find@KEY_TABLE@@...`.
- Действие: актуализировать notes (числа/символы/.text); метрики функций и
  приёмка не затронуты.

#### D-m1. `drunkard`: `notes/drunkard.md` устарел по данным/c_load и проценту LoadAnimSet
- Модуль: `drunkard`
- Файл: `notes/drunkard.md:5, 10, 18, 54, 76-90, 144, 173, 239, 259`;
  `reccmp/annotations/drunkard.cpp`; `sd1_source/drunkard/c_load.cpp`.
- Суть: notes заявляет `datacmp` 17 variables / 25 GLOBAL markers и что
  `c_load.cpp` содержит 17 строковых массивов; фактически `c_load.cpp` — только
  `#include "drunkard.h"` (22 байта), в аннотациях 0 GLOBAL и 25 STRING
  (коммит 29a45ccc «inline module string constants with STRING annotations»),
  live `datacmp`: `Variables: 0. Issues: 0`; класс в notes назван
  `DRUNKARD_FILE` вместо фактического `DRUNKARD_IDF`; `LoadAnimSet` в notes
  95.43, в отчёте 95.6124.
- Доказательство: live `reccmp-datacmp --target drunkard --all --verbose`
  (`Variables: 0. Issues: 0`), подсчёт маркеров (`FUNCTION 28, LIBRARY 13,
  GLOBAL 0, STRING 25, VTABLE 5`), `reports/reccmp/drunkard.json` `0x10001bc0
  matching 0.956124`.
- Действие: актуализировать notes; приёмка (datacmp 0 issues) не нарушена.

#### D-m2. `drunkard`: `sd1_source/drunkard/c_load.cpp` — LF-only C++ файл
- Модуль: `drunkard`
- Файл: `sd1_source/drunkard/c_load.cpp:1` (22 байта, 0 CRLF / 1 LF).
- Суть: отслеживаемый C++ файл имеет LF-only, тогда как правило проекта — CRLF
  у C/C++; файл был LF-only и до 29a45ccc (проверено по `git show
  29a45ccc^:sd1_source/drunkard/c_load.cpp`: 0 CRLF / 19 LF), notes §8.49
  честно помечают его как pre-existing LF; тем не менее это отклонение от
  hard-rule EOL.
- Доказательство: `git show 29a45ccc:...`/`29a45ccc^:...`; текущий файл 22
  байта, CRLF=0; остальные 22 C/C++ файла пачки — CRLF.
- Действие: при следующей правке привести к CRLF согласно правилу (не в рамках
  read-only ревью).

#### B-m1. `Blood`: `notes/blood.md` использует устаревшие имена folded-функций
- Модуль: `Blood`
- Файл: `notes/blood.md:68, 258` vs `reccmp/annotations/Blood.cpp:13-24`.
- Суть: notes утверждает, что каталог использует PDB-имена `Entity::f4` для
  ret-8 stub `0x10001050` и `Entity::ProcessMessage` для ret-4 `0x10001100`;
  фактически в каталоге `0x10001050` — `?CreateState@Entity@@UAEKKK@Z`, а
  `0x10001100` — `?f2@Entity@@UAEKK@Z` (при этом report row names —
  `Entity::Realize` / `Entity::ProcessMessage`); все FUNCTION-символы
  присутствуют в PDB, lint clean.
- Доказательство: `reccmp/annotations/Blood.cpp:15-16,23-24`; проверка наличия
  FUNCTION-символов в `sd1_source/BUILD/Blood/analysis/Blood.pdb` — 0 missing.
- Действие: поправить notes; приёмка vtable/row не страдает.

#### F-m1. `FALL`: `notes/fall.md` устарел по именам классов/символов и vtable
- Модуль: `FALL`
- Файл: `notes/fall.md:22, 65-75, 81, 88, 95` vs
  `reccmp/annotations/FALL.cpp`, `sd1_source/FALL/FALL.h`, `a_base.cpp`.
- Суть: notes описывает `FALL_BASE`/`??0FALL_BASE...`/`?Init@FALL_BASE...`/
  `?Set6@FALL_BASE...` и vtable `FALL_BASE` `0x100090a0`, тогда как актуальный
  общий базовый класс — `GAME_ENTITY` (`??0GAME_ENTITY@@QAE@XZ`,
  `?SetAllValues@GAME_ENTITY@@...`, `?Init@GAME_ENTITY@@...`), что отражено в
  аннотациях и `reports/reccmp/FALL.json`; также в Behaviour `Execute` местами
  назван `Realize(delta)`. Записи Batch G в notes — следствие регрессий, на
  приёмку не влияют.
- Доказательство: `reccmp/annotations/FALL.cpp:7-36`, отчёт строки
  `0x10001000 GAME_ENTITY::GAME_ENTITY`, `0x100010b0 GAME_ENTITY::Init`,
  `0x100010d0 GAME_ENTITY::SetAllValues`; FUNCTION-символы в PDB — 0 missing.
- Действие: актуализировать notes/имена классов; код и приёмка не затронуты.

### NOTE

#### F-N1. `FALL`: нет §8-ledger, локальные массивы `ids[256]`/`targets[4]` — literal extents
- Модуль: `FALL`
- Файл: `sd1_source/FALL/b_fall.cpp:79, 196`; `docs/style-rules-audit.md` §8
  (секции FOR FALL отсутствует).
- Суть: `style_rules_scan --module FALL --include-exempt` даёт `candidate=0`,
  `likely_exempt=15`; среди них `dword ids[256]` и `long targets[4]` —
  фиксированные локальные массивы с литеральной ёмкостью, при этом §8 не имеет
  ledger-секции для FALL (для 58 модулей с нулём кандидатов секции нет по §9.3).
  Это не кандидат и не нарушение §9, но для полноты стоит либо назвать
  capacity-константы (как witness #274), либо зафиксировать решение в notes.
- Доказательство: вывод `style_rules_scan.py --module FALL --include-exempt`
  (FALL candidate=0, local_scratch_array для `ids[256]`/`targets[4]`),
  отсутствие `### 8.* FALL` в `docs/style-rules-audit.md`.
- Действие: рекомендация/наблюдение, не блокер.

## Непроверенные подозрения (не включены в подтверждённые находки)

1. `BLOOD::~BLOOD` (`sd1_source/Blood/BLOOD.cpp:47`) освобождает `m_items`
   через `operator delete`, хотя массив выделяется `realloc` (`:82`). В VC6
   `operator delete` обычно идёт в CRT heap, поэтому практический эффект не
   доказан; в bug-log это не отражено. Проверка парности аллокатора/деаллокатора
   и runtime-поведения не выполнялась.
2. `FALL::Execute` читает `m_boundsB` (`+0x11C`) для сетки сил и collision
   extent; конструктор/Init/ProcessMessage его не инициализируют, но
   `GAME_ENTITY` — общий базовый класс, и ENGINE потенциально может заполнять
   bounds снаружи. Внешний writer не проверялся; в bug-log не заведено.
3. `ZOMBI::ProcessMessage` (ветки `MSG_CHARACTER_START_TALK`/`MSG_ENGINE_REFRESH_ENTITY`,
   `c_logic.cpp:146,150,283-285`) разыменовывает `m_model` до/без
   `MSG_CHARACTER_CONFIGURE`; `m_model` (`+0x2247C`) не инициализируется
   конструктором/Init. Триггер зависит от порядка сообщений ENGINE и не
   продемонстрирован; #93 покрывает только null-ветку внутри configure.
4. `MAN`/`ZOMBI`/`DRUNKARD` `sscanf("%s", name)` в фиксированные буфера имён
   действий (`MAN_ACTION_NAME_CAPACITY 24`, `DRUNKARD_ANIM_NAME_CAPACITY 56`)
   без ширины формата: на штатных IDF-файлах имена короче; триггер на
   повреждённом/подменённом IDF не проверялся.
5. `FALL::Execute` нормализует векторы скорости/отражения делением на
   `velocityLength`/`reflectedLength` (`b_fall.cpp:269-280`); при нулевой
   скорости возможны NaN/деление на ноль, но штатный сценарий с нулевой
   скоростью и попаданием не проверялся.

## Проверено и чисто

- **Жёсткие правила:** все 23 C/C++ файла пачки (5 zombi, 6 MAN, 5 drunkard,
  4 Blood, 3 FALL) — ASCII (0 non-ASCII), без комментариев (`//`, `/* */` —
  0), без `__FILE__`/`__LINE__`, без `__asm`/intrinsics, без byte patches;
  все CRLF, кроме pre-existing LF-only `sd1_source/drunkard/c_load.cpp`
  (D-m2). `#pragma optimize("w", off/on)` только в `zombi/c_logic.cpp`
  (Z-N1).
- **Style-сканирование:** `style_rules_scan --include-exempt`:
  `zombi` candidate=3 (`ZOMBI.h:67`/`d_ai.cpp:12` f2, `d_ai.cpp:998` 0x578),
  `MAN` candidate=5 (`MAN.h:88`/`c_man.cpp:13` f2, `d_logic.cpp:106,114` rule-7
  scalar arithmetic fp, `d_logic.cpp:755` 0x578), `drunkard` candidate=2
  (`drunkard.h:86`/`b_drunkard.cpp:49` f2), `Blood` candidate=0, `FALL`
  candidate=0. Все кандидаты соответствуют §8.35/§8.36/§8.49/§8.65; проверил
  обоснованность: `f2` — реальные virtual-slot PDB/vtable имена (FUNCTION-
  символы в PDB присутствуют); `probeRadius + projectedOffset` — действительно
  скалярные float, не array offset; `0x578` — реальный witness #55
  (`rep stosd` 0x15E dwords = 35×40 = 0x578, проверено по asm
  `MAN/10003F00.asm:0x1000481f..2c`, `zombi/10004300.asm:0x10004cd3..de`);
  правило 4 asm-блоков в пачке нет.
- **Аннотации:** `annotations_lint.py --strict` rc 0 для всех 5; маркеры:
  zombi 42 FUNCTION/166 LIBRARY/2 GLOBAL/108 STRING/5 VTABLE; MAN 32/166/2/105/5;
  drunkard 28/13/0/25/5; Blood 19/11/1/2/3; FALL 15/9/0/6/3. Все FUNCTION-
  символы присутствуют в текущих analysis PDB; vtable 100% live; каталожные
  vtables совпадают; `ref_inventory --check-catalogue` — no missing module body
  для всех 5 (208/198/41/30/24 marked; review-списки соответствуют
  задокументированным unknown/misclassified library строкам). Непокрытых
  `FUNCTION`/`STUB` нет.
- **Структурный аудит:** `blindspots --module <T>`: `zombi` 203 annotated start /
  1 documented-unannotated / 0 blind / gap-unexplained 2 (0 non-padding) /
  0 strong; `MAN` 194 start / 2 interior-only / 2 documented-unannotated /
  0 blind / gap-unexplained 0 / 0 strong; `drunkard` 41 start / 0 blind / gap 2
  (0 non-padding) / 0 strong; `Blood` 29 start / 0 blind / gap 2 (0 non-padding)
  / 0 strong; `FALL` 24 start / 0 blind / gap 1 (0 non-padding) / 0 strong.
  `structure_audit`: `structure_only_strong: []` у всех; в диапазоне модулей
  нет span класса `code`; у MAN два 1-байтовых `unclassified` span
  (`0x100020d3`, `0x10002503`), оба объяснены в notes как последние байты
  switch-таблиц (`MAN::ProcessMessage`), не тела; у zombi/Blood/FALL span'ы в
  диапазоне — только padding/data/CRT. Границы диапазонов сверены с первым
  FUNCTION/первым LIBRARY в аннотациях.
- **Отчётность/актуальность:** все 5 JSON/HTML новее исходников и аннотаций
  (mtime: zombi 16:22 > 16:10; MAN 16:02 > 15:51; drunkard 16:34 > 16:25;
  Blood 16:51 > 16:38; FALL 13:34 > 11:57); все 10 source-сниппетов в JSON
  (zombi 5, MAN 1, drunkard 1, Blood 2, FALL 1) побайтово совпали с текущими
  файлами; `index.html` содержит все 5 целей с теми же Accuracy. `datacmp`
  0 issues у всех; `verexp` пуст; vtable 100%.
- **Разбор строк ниже 100% по diff/asm:** для всех 10 строк (ZOMBI Init/
  ProcessMessage/AvoidCollisions/Execute/LoadActions, MAN CheckCollision,
  DRUNKARD LoadAnimSet, BLOOD Spawn/BLOOD_ITEM Update, FALL Execute) diff
  содержит только перестановки/регистры/stack-frame/x87-displacement:
  непарных вызовов/обработчиков/веток нет (проверены unmatched orig/recomp
  инструкции; у FALL единственный unmatched jmp 0x4 присутствует с обеих
  сторон; у MAN единственный `call [eax+0x80]` присутствует с обеих сторон);
  объяснения notes соответствуют diff (кроме устаревшего процента 95.43 у
  drunkard). Ни одна строка не является пропущенной логикой.
- **Записи bug-log по своим модулям:** #33/#52/#120/#211 (Blood), #41/#274
  (FALL), #48/#55/#64/#87/#90/#256/#257 (MAN), #49/#55/#64/#87/#90/#91/#92/
  #93/#94 (zombi), #87/#93/#105 (drunkard) — все перечисленные поведения
  присутствуют в текущих исходниках и соответствуют `ref/`; вопросы только к
  неполноте списка (находки MAJOR выше).
- **Чистота git:** до начала ревью `git status --short` показывал только
  `?? docs/decompilation-review.md`, `?? reviews/`; ревьюер не менял
  отслеживаемые файлы и индекс. Во время ревью другими воркерами изменены
  `docs/original-engine-bugs.md` и созданы `docs/blind-spots.*`/
  `docs/structure-spans.csv` (не действия B22). `reports/inventory/<T>.json`
  (git-ignored) перезаписаны моим `ref_inventory --check-catalogue`.

## Покрытие и ограничения

- Прочитаны полностью все 23 C/C++ файла пачки (исходники + локальные
  заголовки) и 5 каталогов `reccmp/annotations/<T>.cpp`; прочитаны
  `notes/zombi.md`, `notes/man.md`, `notes/drunkard.md`, `notes/blood.md`,
  `notes/fall.md`, `docs/style-rules-audit.md` §§8.35, 8.36, 8.49, 8.65, 9,
  `docs/original-engine-bugs.md` (все записи, упоминающие модули B22), §2–4
  `docs/decompilation-review.md`, `plan.md`, `docs/INDEX.md`,
  `docs/unmarked-debt.md`, `docs/TOOLS.md` (по необходимости).
- Просмотрено ~22 файлов `ref/rea/ida/<T>/asm/*.asm` (полностью или целевые
  фрагменты): zombi `100011C0`, `100012D0`, `100013E0`, `100015C0`, `100016F0`,
  `10001930`, `10002FA0`, `10004300`, `10004DF0`; MAN `100012A0`, `100014A0`,
  `10001A80`, `10003F00`; drunkard `100011D0`, `100012F0`, `100016F0`,
  `10001BC0`, `10002570`, `10002770`; Blood `10001760`; FALL `10001000`,
  `10001180`, `10001210`. Плюс все 10 diff-пayload из JSON (ниже 100%)
  разобраны программно (unmatched инструкции/вызовы).
- Не выполнялись: пересборка VC6, `build_debug_vc6.py`, `reccmp` заново (по
  условию ревью — только существующие отчёты; их актуальность подтверждена
  mtime/сниппетами), полная дизассемблерная проверка всех остальных 100%-строк
  (выборочно проверены ключевые функции/баги и все 100% строки, упомянутые в
  находках). Не проверялись исходники других пачек и ENGINE-сторона вызовов
  (для триггеров uninitialized/файловых дефектов).
- Выводы о «непроявлении» багов в рантайме ограничены: статический анализ
  `ref/` + исходников; запуск игры не выполнялся.

## Открытые вопросы

1. Подтверждённые missing bug-log записи (8 MAJOR) требуют решения владельца:
   добавить ли их в `docs/original-engine-bugs.md` (аналогично #390/#395–405)
   или считать частью существующих общих IDF-записей; во втором случае
   расширить общие записи списком модулей/адресов.
2. Уточнить, требуется ли `FALL`/`zombi` ledger-секция §8 при нуле кандидатов
   (NOTE F-N1 / Z-N1) — на приёмку не влияет.
3. Если владелец планирует отдельную правку notes по всем пачкам, stale-блоки
   z/m/D-m1/B-m1/F-m1 можно закрыть одним docs-коммитом.
