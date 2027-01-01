# Ревью пачки B02 — CORE, MODULE_LOADER, Linker, TOUCH, PLAYER

- **Дата:** 2027-01-01
- **HEAD:** `901cec5fb5e5c0b6683d63331b333452833a8763` (`docs: close AGENTS section 1-8 style audit`)
- **Состав пачки:** `CORE`, `MODULE_LOADER`, `Linker`, `TOUCH`, `PLAYER` (5 целей; 150 строк функций: 114 + 11 + 16 + 9 + 0).
- **Состояние дерева на входе/выходе:** отслеживаемые файлы не изменялись, индекс не трогался; до начала ревью был только untracked `docs/decompilation-review.md`, в `reviews/` писали другие ревьюеры. `ref_inventory.py --check-catalogue` перезаписал git-ignored `reports/inventory/*.json` (побочный эффект инструмента, как в B03). Единственный созданный мной файл — этот отчёт.

## Метрики и вердикты по модулям

Метрики взяты из `reports/reccmp/<T>.json` (канонические `--nolib` отчёты); для CORE дополнительно подтверждены живым запуском `reccmp-reccmp.exe --target CORE --nolib` (`Implemented 100.00% (114/114)`, `Accuracy 98.88%`, `Progress 98.88%`).

| Модуль | Accuracy / Progress | Implemented/function_count | Вердикт | Находки (B/M/m/N) | Кратко |
|---|---|---:|---|---|---|
| `CORE` | 98.88% / 98.88% (точно 98.877374%; 101/114 строк ровно 1.0) | 114 / 114 | **FINDINGS** | 0 / 6 / 2 / 2 | 13 строк ниже 100% разобраны; datacmp 76 переменных / 1 открытый ISSUE `g_eventNames`; найдены пропущенные записи багов оригинала в `docs/original-engine-bugs.md`; notes/core.md местами устарели; vtables 7/7, verexp пуст, структурный аудит чист |
| `MODULE_LOADER` | 100.00% / 100.00% | 11 / 11 | **CLOSED** (есть MINOR по notes) | 0 / 0 / 1 / 1 | Все 11 строк ровно 1.0; datacmp 1/0, vtables 2/2, verexp пуст, структурный аудит чист; в `notes/module_loader.md` перепутаны имена `Execute`/`Realize`/`ProcessMessage` и устарела таблица |
| `Linker` | 100.00% / 100.00% | 16 / 16 | **CLOSED** (есть MINOR по notes) | 0 / 0 / 1 / 0 | Все 16 строк ровно 1.0; datacmp 0 переменных/0, vtables 3/3, verexp пуст, структурный аудит чист; в `notes/linker.md` устарели имена свёрнутых тел (`f4`/`f5` вместо текущих) |
| `TOUCH` | 100.00% / 100.00% | 9 / 9 | **CLOSED** | 0 / 0 / 0 / 0 | Все 9 строк ровно 1.0; datacmp 5/0, vtables 2/2, verexp пуст; исходники/исключения/аннотации чисты |
| `PLAYER` | 0.00% / 0.00% (`0 / 0`) | 0 / 0 | **CLOSED** (структурно, plan.md decision 11) | 0 / 0 / 0 / 0 | `ref_inventory`: 108 bodies, 0 module, 108 library, 0 unknown; datacmp 0/0, verexp пуст, vtable 0/100%, blindspots `gap-unexplained 0`, 0 blind; structural spans только CRT/asm-таблицы |

### CORE: все 13 строк ниже 100%

Все 13 строк объяснены в `notes/core.md` (таблица остатков + профильные разделы) и проверены по `reports/reccmp/CORE_full.json` (все вызовы/ветви на месте, отличия — размещение стека/регистров/хвостов компилятора):

| Адрес | Функция | Matching | Где разобрано в notes/core.md |
|---|---|---:|---|
| `0x1000a430` | `LCORE::SaveGame` | 83.90% | 300–335; баг #282 |
| `0x10007150` | `LCORE::LoadInterface` | 84.19% | 809–876 |
| `0x10004680` | `LCORE::ProcessMessage(3 arg)` | 85.18% | 1474–1505, 1801–1826 |
| `0x1000b0f0` | `LCORE::LoadGame` | 85.40% | 1652–1711; баги #12, #283 |
| `0x100092d0` | `LCORE::CheckQuests` | 88.34% | 350, 1849–1852; баги #2, #60 |
| `0x1000c810` | `LCORE::UpdateLoadingScreen` | 88.57% | 1744–1774; `docs/gog-binary-patches.md` |
| `0x100014a0` | `CORE_ACTION::RunAction` | 89.24% | 347 |
| `0x10004d40` | `LCORE::ProcessMessage(LPBYTE)` | 89.91% | 346, 1713–1742, 1849–1852 |
| `0x10007f00` | `LCORE::LoadSublevel` | 92.90% | 1024–1073; баг #285 |
| `0x10003d80` | `LCORE::Init` | 94.47% | 940–966 |
| `0x100078b0` | `LCORE::LoadMain` | 95.26% | 1075–1117 |
| `0x1000ecb0` | `CORE_SCRIPT::LoadRecordByName` | 95.88% | 1306–1359; §8.6 style-audit |
| `0x10003b50` | `LCORE::~LCORE` | 98.78% | 352, 1234–1282 |

## Подтверждённые находки

### CORE

#### CORE-01 — MAJOR — дефекты `IDF::Open`/`LoadIndex`/`LoadRecord`/деструктора CORE не внесены в `docs/original-engine-bugs.md`
- **Файл:** `sd1_source/CORE/c_idf.cpp:167-201` (`~IDF`, `Open`), `:204-217` (`Close`), `:219-245` (`LoadIndex`), `:247-293` (`LoadRecord`); буфер `m_filename` копируется `strcpy` в `:195`.
- **Суть:** подтверждены те же классы дефектов, что уже записаны для других копий IDF (`#81` ENGINE, `#170` CANNON, `#222` SQUAD_CONTROL, `#344` NAVIGATOR, `#373` FANTOMS), но записи для CORE нет:
  - `Open` при ошибке `ReadFile` заголовка (`:191-192`) и при отказе `LoadIndex` (`:193-194`) возвращает 0 без `CloseHandle(m_hFile)`; при ошибке `CreateFileA` (`:184-186`) оставляет `m_hFile = INVALID_HANDLE_VALUE`, а `~IDF`/`Close` проверяют `if (m_hFile)` и вызывают `CloseHandle(-1)`;
  - `LoadIndex` при отказе `malloc` для `m_keys` (`:228-230`) оставляет `m_offsets` выделенным; `Open` при отказе `LoadIndex` не закрывает handle;
  - `LoadRecord` в ветке попадания в кэш (`:256-268`) возвращает 1, **не обновляя** `m_currentRecord` (на дисковом пути он пишется в `:280`);
  - `strcpy(m_filename, fileName)` (`:195`) без ограничения длины.
- **Доказательство:** `ref/rea/ida/CORE/asm/1000D8B0.asm`: `0x1000d8d1 cmp eax,-1`, `0x1000d8dc..d8e0` возврат 0; `0x1000d90e test eax,eax`, `0x1000d912..d916` возврат 0 без `CloseHandle`; `0x1000d920 test eax,eax`, `0x1000d924..d926` возврат 0; `0x1000d92e..d950` `repne scasb` + `rep movsd/movsb` в `[ebx+221ACh]`. `1000D9E0.asm`: `0x1000da1e..da23` / `0x1000da39..da3e` — возвраты при отказе `malloc` без освобождения. `1000D840.asm`: `0x1000d846..d857` проверяет только `cmp eax,edi; jz` и вызывает `CloseHandle(eax)` без проверки `-1`. `1000DAB0.asm`: `0x1000db53..db97` — ветка кэша делает `rep movsd` и `retn 4`, не записывая `[ebx+221A4h]` (`m_currentRecord`), тогда как дисковый путь пишет его в `0x1000dbde`.
- **Рекомендуемое действие:** добавить запись в `docs/original-engine-bugs.md` (модуль CORE, `0x1000D8B0`/`0x1000D840`/`0x1000D9E0`/`0x1000DAB0`, source, evidence, effect, «preserved verbatim»). Поведение сохранить по умолчанию.

#### CORE-02 — MAJOR — утечки handle в `LCORE::SaveDialogFiles` и `LCORE::WriteChunk` не внесены в `docs/original-engine-bugs.md`
- **Файлы:** `sd1_source/CORE/i_save.cpp:223-251` (`SaveDialogFiles`), `sd1_source/CORE/i_save.cpp:13-39` (`WriteChunk`, конкретно `:21-23` и `:31`).
- **Суть:**
  - `SaveDialogFiles` дважды открывает поиск `FindFirstFileA` (`:228`, `:240`) и не вызывает `FindClose` ни для одного handle (первый цикл подсчёта — `:236-237`, второй — `:245-249`);
  - `WriteChunk` при `GetFileSize == INVALID_FILE_SIZE` (`:21-23`) возвращает 0 без `CloseHandle(fileHandle)`; результат `ReadFile` (`:31`) не проверяется, а буфер далее пишется в файл.
- **Доказательство:** `ref/rea/ida/CORE/asm/1000BE30.asm`: `0x1000be6b` и `0x1000bf04` — два `FindFirstFileA`, вызовы `FindNextFileA` (`0x1000beb4`, `0x1000bec9`, `0x1000bf45`, `0x1000bf74`), **ни одного** `FindClose` в теле; утечка уже отмечена в `notes/core.md:466-477`, но записи в `docs/original-engine-bugs.md` нет. `1000AEB0.asm`: `0x1000af07 GetFileSize`, `0x1000af0d cmp eax,-1`, путь отказа `0x1000af1c add esp,8; 0x1000af1f retn 8` без `CloseHandle`.
- **Рекомендуемое действие:** внести оба дефекта в `docs/original-engine-bugs.md` (CORE `0x1000BE30`, `0x1000AEB0`), пометить preserved.

#### CORE-03 — MAJOR — `PLAYER::LoadRecord` читает неинициализированный `rankXp` при `m_rankNum <= -1`; записи для CORE нет
- **Файл:** `sd1_source/CORE/d_player.cpp:283-297` (`int rankXp;` и цикл `for (int i = 0; i < m_profile.m_rankNum + 1; ++i)`).
- **Суть:** при `m_profile.m_rankNum <= -1` цикл не выполняется ни разу, и `m_nextRank = rankXp;` (`:297`) читает неинициализированную локальную переменную (C++ UB). Это тот же дефект, что уже записан для `CHARACTER_EDITOR` (#191) и `MAP` (#23), но отдельной записи CORE нет. В бинарнике `ref` значение детерминированно равно 3000.
- **Доказательство:** `ref/rea/ida/CORE/asm/1000E6A0.asm`: `0x1000e71c mov [esp+10h+arg_0], 0BB8h`; `0x1000e7a4 mov ebp, [esp+10h+arg_0]` до `0x1000e7c3 test edi,edi; jle short loc_1000E7FA`; на пропущенном пути `0x1000e7fa..0x1000e7fb` сохраняет `ebp` (3000) в `[ebx+84h]` (`m_nextRank`); на пути цикла `ebp` перезаписывается в `0x1000e7d0`/`0x1000e7d9`/`0x1000e7f3`. В исходнике то же место описано «uninitialized `rankXp`» без записи в bug-log.
- **Рекомендуемое действие:** добавить запись CORE `PLAYER::LoadRecord` (`0x1000E6A0`) в `docs/original-engine-bugs.md` по образцу #191/#23; поведение сохранить.

#### CORE-04 — MAJOR — `LCORE::SetStatusMessage`: при `flags & 1` и пустом/нулевом `text` идёт fall-through в `strcpy` и повторная установка pending-полей; записи нет
- **Файл:** `sd1_source/CORE/f_lcore.cpp:234-251` (`if (flags & 1) { if (!text || !strlen(text)) { ...clear...; } strcpy(m_pendingMessage, text); ... }`).
- **Суть:** после очистки `m_pendingMessage`/`m_pendingMessageFlags`/`m_pendingMessageTimer` нет `return`/`else`: выполняется `strcpy(m_pendingMessage, text)` (при `text == NULL` — разыменование NULL) и затем принудительно выставляются `m_pendingMessageFlags = flags`, `m_pendingMessageTimer = time`, ослабляется `m_messageFlags` и вызывается `ControlMusic(-1)`. Для пустой строки очистка фактически отменяется установкой ненулевого flags/timer.
- **Доказательство:** `ref/rea/ida/CORE/asm/10004270.asm`: `0x100042d0 cmp esi,ebx; jz short 0x100042e2`; блок очистки `0x100042e2..0x100042ee` безусловно проваливается в `0x100042f4 lea eax,[ebp+850h]; mov edi,esi; ... repne scasb; rep movsd/movsb` (при `esi==0` — `repne scasb` по NULL) и далее `0x1000431f..0x1000434e` записывает `[ebp+954h]`, `[ebp+95ch]`, вызывает `[edx+18h]` (`ControlMusic(-1)`). В `docs/original-engine-bugs.md` нет ни `SetStatusMessage`, ни `0x10004270`.
- **Рекомендуемое действие:** внести запись в `docs/original-engine-bugs.md`; сохранить поведение.

#### CORE-05 — MAJOR — `CORE_CompressFile` читает за границей буфера, `CORE_DecompressFile` не проверяет границы распаковки/переполнение `outSize + 16`; записей нет
- **Файл:** `sd1_source/CORE/i_save.cpp:113-144` (сжатие), `:174-203` (распаковка).
- **Суть:**
  - В `CORE_CompressFile` циклы `while (k < 126 && cursor[k] != cursor[k + 1])` и `while (j < 126 && *cursor == cursor[j + 1])` читают `cursor[k+1]`/`cursor[j+1]` до 126 байт за конца `malloc(size)` при `pos` вблизи конца входного буфера; проверка `pos + k < size` отсутствует;
  - В `CORE_DecompressFile` `outSize` берётся из первых 4 байт файла без проверки; `malloc(outSize + CORE_DECOMPRESS_GUARD_BYTES)` (`:176`) может переполниться (32-бит), а запись в `out + outPos` (`:192,199`) и `pos` не ограничены `outSize`/`size`; отсутствует проверка фактического размера распаковки против `outSize` перед `WriteFile(dst, out, outSize, ...)`.
- **Доказательство:** `ref/rea/ida/CORE/asm/1000C000.asm`: `0x1000c125 mov dl,[edi+eax]`, `0x1000c128 cmp dl,[edi+eax+1]` (без проверки `eax` против оставшейся длины), сравнение только с `7Eh` в `0x1000c131`/`0x1000c150`; `1000C210.asm`: `0x1000c2c9 mov eax,[edi]`, `0x1000c2cf add eax,10h`, `0x1000c2d3 call _malloc` (без overflow-проверки), цикл `0x1000c30d..0x1000c397` с `rep stosd/rep movsd` без проверки `outPos` против `outSize + 0x10`; `WriteFile` в `0x1000c3ea` пишет `outSize` байт. Записей ни для одной функции в bug-log нет.
- **Рекомендуемое действие:** внести обе функции в `docs/original-engine-bugs.md` (CORE `0x1000C000`, `0x1000C210`), пометить preserved.

#### CORE-06 — MAJOR — открытый `datacmp` ISSUE `g_eventNames` (1) не отражён в актуальном состоянии notes и противоречит приёмке (`datacmp 0`)
- **Файлы/артефакты:** `sd1_source/CORE/0_data.cpp:55-60`, `reccmp/annotations/CORE.cpp:889-946`, `notes/core.md:33-37, 82, 61-66, 1892`.
- **Суть:** живой `reccmp-datacmp.exe --target CORE --all --verbose` даёт `CORE.dll - Variables: 76. Issues: 1`: `g_eventNames (0x100198f4) ... DIFF`, индексы `21..26` (`street`, `tavern`, `store`, `shipyard`, `townhall`, `fort`); обе стороны показывают указатели на строки с тем же текстом (`Pointer to "street" (STRING) : Pointer to "street" (STRING)`). Приёмка plan.md требует `datacmp` 0 issues; текущий заголовок `notes/core.md` утверждает «168 variables MATCH, 0 issues» / «133 variables / 0 issues» / «460/462 variables / 0 issues», а фактический ISSUE упомянут только одной строкой в конце `notes/core.md:1892` и в `docs/style-rules-audit.md:909,4004`; в «Current state» и в списке остатков причины/решения нет. Причина в `notes/core.md:61-66` описана лишь косвенно (дубли строк `street..fort` сталкиваются с литералами `a_action.cpp`).
- **Доказательство:** вывод datacmp (6 DIFF-строк `g_eventNames[21..26]`, итог `Variables: 76. Issues: 1`), `notes/core.md:36-37` (`0 issues`), `:1892` (`1 pre-existing issue g_eventNames`), `docs/style-rules-audit.md:909` (`76 variables / 1 pre-existing issue`).
- **Рекомендуемое действие:** зафиксировать в `notes/core.md` (актуальный раздел остатков) открытый ISSUE и решение (что это — парный артефакт дубликатов STRING или требует исправления маркеров/таблицы), чтобы `datacmp 0` не считался выполненным; рассмотреть устранение расхождения разметки дубликатов строк.

#### CORE-07 — MINOR — `notes/core.md` содержит устаревшие числа, счётчики и оценки строк
- **Файл:** `notes/core.md:27-37, 82, 863, 1497, 1693, 1729, 1772, 1871-1897`.
- **Суть (сверка с отчётами/аннотациями/живым замером):**
  - `Accuracy 98.89% / Progress 98.89%` (`:33`, `:82`, `:1772`) — фактически `98.877374%` (отчёт и живой reccmp печатают `98.88%`);
  - `datacmp 168 / 133 / 460 / 462 variables, 0 issues` (`:36,82,347,348,536,...`) — фактически `76 variables, 1 issue`;
  - `133 GLOBAL markers, 331 STRING markers` (`:27-28`) — фактически `76 GLOBAL`, `388 STRING`;
  - `.text` parity `0x156aa` в старых разделах (`:35,348,1772`) — текущая проверка стиля (`docs/style-rules-audit.md:902,1890`) даёт `0x1564a`;
  - устаревшие оценки строк: `LCORE::LoadInterface` 85.77% (`:863`) против текущих 84.19%; `LCORE::ProcessMessage(3 arg)` 82.68% (`:1497`) против 85.18%; `LCORE::LoadGame` 85.25% (`:1693`) против 85.40%; `LCORE::ProcessMessage(LPBYTE)` 89.75% / `Accuracy 96.97%` (`:1729`) против 89.91% / 98.88%.
- **Рекомендуемое действие:** заменить устаревшие текущие значения в notes (без удаления доказательной истории, если она нужна), оставить актуальный блок как единственный источник текущих чисел.

#### CORE-08 — MINOR — устаревшие ссылки на строки/имена в `docs/original-engine-bugs.md` для записей CORE
- **Файл:** `docs/original-engine-bugs.md:1034-1044` (#57), `:3103-3108` (#289).
- **Суть:** #57 ссылается на локальную переменную `value[256]`, в текущем `sd1_source/CORE/a_action.cpp:878-884` она называется `iniValue[256]`; #289 ссылается на `CORE/CORE.h:144`, тогда как `m_links[CORE_DIALOG_LINK_CAPACITY]` сейчас в `sd1_source/CORE/CORE.h:184`. Поведение/факты записей верны, ссылки устарели после правок заголовков/имён.
- **Рекомендуемое действие:** обновить ссылки на файл:строку/имя в записях #57/#289.

#### CORE-N1 — NOTE — классификация `ref_inventory` для CORE (343/7/219/117) и 32 непомеченных unknown-тел
- **Суть:** `ref_inventory.py --target CORE --check-catalogue reccmp/annotations/CORE.cpp` печатает `CORE: 343 bodies, 7 module, 219 library, 117 unknown` и `module bodies: 7, marked: 261`, но завершается с кодом 0 (нет `MISSING markers`). Из 117 `unknown` 85 несут маркеры `FUNCTION` (это строки CORE-отчёта, недостижимые обходом от export через vtable/интерфейсы), а 32 без маркеров — 22 Ghidra-only EH-фанкла (`0x10004109/0x1000413d`, `0x10004631/0x10004665`, `0x10004cb8/0x10004cf5`, `0x10006623/0x10006660`, `0x100077e1/0x1000781e`, `0x10007837/0x10007874`, `0x10007e91/0x10007ece`, `0x10008353/0x10008390`, `0x10008baa/0x10008bde`, `0x10009098/0x100090d5`, `0x1000926b/0x100092a8`) и 10 IDA `SEH_10003D80`..`SEH_100090F0` (`0x100166c0..0x10016750`). Это фрагменты EH-обработчиков внутри родительских функций/CRT-хвоста, а не пропущенные игровые тела (`blindspots` gap-unexplained 0, `structure_audit` strong 0, все spans в диапазоне модуля — таблицы/паддинг/данные, перечисленные в `notes/core.md:386-409`). В `notes/core.md` счётчики `7/219/117` и наличие 32 непомеченных `unknown` не отражены.
- **Рекомендуемое действие:** пояснить в `notes/core.md` классификацию inventory (иначе `module bodies: 7` выглядит расхождением с 114 строками); поведение/маркеры не менять.

#### CORE-N2 — NOTE — `RunAction` и ручной payload-курсор `h_lcore` проверены: логика не пропущена
- **Суть:** при сверке полного дизассемблера/ASM `CORE_ACTION::RunAction` (`0x100014a0`) число инструкций `call` в `ref` — 200, в нашем аналитическом образе — 199; различие объясняется слиянием компилятором хвоста вызова `MSG_ENGINE_EVENT(ENGINE_EVENT_GOODS_CHANGED)` для веток ADD/DELETE Goods (`0x10001c33`/`0x10001d22` → общий хвост `0x100026dc..0x100026e3`), тогда как в `ref` два отдельных `call dword ptr [reg+0B8h]` (`0x10001b84` и `0x1000254a`); все 5 семантических вызовов в исходнике (`a_action.cpp:328,371,383,535,547`) присутствуют, ветвление сохранено. В `h_lcore.cpp:94-99,109-479` ручной курсор `payload` с `reinterpret_cast<dword*>` и шагами `sizeof(dword)` соответствует style-audit §8.6 (rule 1/7 зафиксированы как исправленные/типизированные; семантика пакетов и границы сообщений совпадают с ref).
- **Рекомендуемое действие:** действий не требуется; учитывать при сравнении счётчиков инструкций.

### MODULE_LOADER

#### MODULE_LOADER-01 — MINOR — `notes/module_loader.md`: перепутаны `Execute`/`Realize` и устарела таблица строк
- **Файл:** `notes/module_loader.md:29-55, 63-101`.
- **Суть:** текущие `reports/reccmp/MODULE_LOADER.json`, `reccmp/annotations/MODULE_LOADER.cpp:31-38` и `sd1_source/MODULE_LOADER/MODULE_LOADER.cpp:61-119` показывают: `0x10001140` — `MODULE_LOADER::Execute` (тело с `g_pending`), `0x100012f0` — `ProcessMessage(3 arg)`, `0x10001300` — `ProcessMessage(LPBYTE)`, `0x10001310` — `Realize` (заглушка). В notes тело с `g_pending` описано под заголовком «**`Realize`** runs once» (`:78-91`), в таблице `0x10001140` назван `Realize`, `0x100012f0` — `f5@MODULE_LOADER`, `0x10001310` — `f4@MODULE_LOADER`, а в тексте «переопределяет `Init`, `Realize`, `f4`, `f5`, `ProcessMessage`» (`:50-51, 78`), тогда как фактически переопределён `Execute` (заголовок `MODULE_LOADER.h:13-17`, отчёт 11/11).
- **Доказательство:** строки отчёта `0x10001140 MODULE_LOADER::Execute`, `0x100012f0 ProcessMessage(3 arg)`, `0x10001310 Realize`; аннотации `MODULE_LOADER.cpp:31-38`; исходник `MODULE_LOADER.cpp:61-119`.
- **Рекомендуемое действие:** исправить имена/таблицу и прозу notes; функционально модуль закрыт 100%.

#### MODULE_LOADER-N1 — NOTE — `#pragma optimize("w", on)` и unreferenced helper
- **Суть:** файловый `#pragma optimize("w", on)` (`MODULE_LOADER.cpp:8`) и `MODULE_LOADER_TextValue` (`:12-26`, unreferenced) обоснованы в `notes/module_loader.md:62-67,106-124` и не нарушают allowlist (не `__asm`, не dummy-локаль); стилевой сканер даёт `candidate=0`, только `likely_exempt` (локальные массивы). Анти-паттерном не считаю, но `#pragma optimize` стоит держать задокументированным в notes (уже есть).

### Linker

#### LINKER-01 — MINOR — `notes/linker.md`: устаревшие имена свёрнутых тел в таблице
- **Файл:** `notes/linker.md:29-46, 119-124`.
- **Суть:** текущие `reports/reccmp/Linker.json` и `reccmp/annotations/Linker.cpp:10-17` показывают `0x10001060` = `Entity::ProcessMessage(unsigned char *)`, `0x10001070` = `Entity::Realize`, `0x10001080` = `Entity::ProcessMessage(3 arg)`. В таблице notes (`:33-35`) эти строки подписаны `ProcessMessage(K,K,K)`, `f4`, `f5`; соответственно абзац `:121-124` сохраняет верные имена символов (`?ProcessMessage@Entity`/`?f2`), но таблица им противоречит.
- **Доказательство:** строки отчёта `Linker` (`0x10001060..0x10001080`), `reccmp/annotations/Linker.cpp:12-17`.
- **Рекомендуемое действие:** обновить таблицу имён в notes; функционально модуль закрыт 100%.

### TOUCH / PLAYER

Находок нет (подробности — в «Проверено и чисто»). Для PLAYER структурное закрытие по plan.md decision 11 подтверждено всеми обязательными свидетельствами.

## Непроверенные подозрения / открытые вопросы

1. **CORE `CORE_DIALOG::Parse` (`e_dialog.cpp:161-168`)**: при `FindNextAttribute < 0` поле `m_links[m_linkCount].value` не инициализируется (`e_dialog.cpp:163-164`); конструктор `CORE_DIALOG` (`e_dialog.cpp:30-35`) не очищает `m_links`, `CORE_ACTION::m_dialog` — глобальный объект в `.bss`, поэтому первый проход даёт `value=0`, но повторный `Parse` может оставить старое значение. В `ref` условный store подтверждён (`1000CF20.asm` `0x1000d02e test eax; jl 0x1000d045` — store по `0x1000d042` пропускается). Не включил как подтверждённый баг: не доказано, что `value` читается при отсутствующем атрибуте; стоит проверить/внести записью, если потребители используют `m_links[i].value` безусловно.
2. **CORE `LCORE::LoadCharacterFiles` (`f_lcore.cpp:536-630`)**: `fileSize` первого `.mtx` используется как размер `malloc` и `ReadFile` для всех последующих `.mtx` (`:547,553,582`); для файлов другого размера возможны обрезание/чтение за пределами `playerSave` в `LoadFromBuffer`, а при отказе `malloc` `m_players` (`:556-558`) `playerSave` не освобождается; `CreateFileA` (`:546,581`) не проверяется на `INVALID_HANDLE_VALUE`. В `ref` соответствие 100% не проверялось по asm отдельно, поэтому оставляю как подозрение/потенциальную запись в bug-log.
3. **CORE `LCORE::HandlePlayerDeath` (`g_lcore.cpp:1016-1017`)**: в `ENGINE_EVENT_PLAYER_SHIP_DESTROYED` `player` разыменывается без проверки на NULL (`player->m_profile.m_isPlayer`), тогда как соседняя ветка `ENGINE_EVENT_BOARDING_ENDED` проверяет `player &&`. Нужна сверка с `ref/rea/ida/CORE/asm/10009A30.asm` и решение, фиксировать ли как оригинальный баг.
4. **CORE `LCORE::LoadMain`/`LoadSublevel` (`g_lcore.cpp:203-205,313-315`)**: `settings`/`GetGameConfig()` разыменывается без null-проверки после того, как в `LoadMain` ранее (`:180-182`) проверка была; аналогично #318 TARGET. Требует решения о записи в bug-log (в CORE bug-log записи нет).
5. **Открытый вопрос по приёмке CORE:** считать ли `datacmp` ISSUE `g_eventNames` (CORE-06) допустимым остатком незакрытого модуля до исправления разметки дубликатов STRING или требовать `datacmp 0` до перевода CORE в CLOSED; план требует 0. Также открыт вопрос, кто и когда добавляет CORE-01..CORE-05 в `docs/original-engine-bugs.md` (сейчас модуль в статусе IN PROGRESS, но правило требует фиксировать найденные баги оригинала).

## Проверено и чисто

- **Метрики/отчёты:** `reports/reccmp/<T>.json` (CORE 114/114, 98.88/98.88; MODULE_LOADER 11/11, 100/100; Linker 16/16, 100/100; TOUCH 9/9, 100/100; PLAYER 0/0) сверены с `reccmp-reccmp --nolib` (CORE, TOUCH), `reports/reccmp/*_full.json`; встроенные `source`-сниппеты CORE_full (13 строк) совпадают с текущими файлами (`mism 0`); отчёты сгенерированы после последних исходников (CORE 14:04 vs исходники 14:00; остальные 13:34 vs исходники 11:57/29–30.12), отчёты не устарели.
- **`reccmp-datacmp`:** MODULE_LOADER 1 переменная/0 issues (`g_pending MATCH`), Linker 0/0, TOUCH 5/0, PLAYER 0/0; CORE 76/1 (CORE-06).
- **`reccmp-verexp`:** пусто на всех 5.
- **`reccmp-vtable`:** CORE 7/7 100%, MODULE_LOADER 2/2 100%, Linker 3/3 100%, TOUCH 2/2 100%, PLAYER 0 tables 100%.
- **`blindspots.py --module`:** для всех 5 `gap-unexplained: 0`; CORE blind 66 (CRT/SEH) 5532B, MODULE_LOADER 103/15932B, Linker 103/15932B, TOUCH 97/14415B, PLAYER 0/0; outside-IDA strong 0 везде; Ghidra-only 0 везде.
- **`structure_audit.py --module`:** strong structure-only starts 0 везде; CORE unexplained 2479B/42 spans (в диапазоне модуля 8 spans — padding/данные/таблицы, см. `notes/core.md:386-409`, единственный `code` span `0x10014a9d` вне модуля — CRT); MODULE_LOADER/Linker/TOUCH spans — CRT region (диапазон модуля чист); PLAYER 0 module bodies, spans — CRT/asm-таблицы (`__ld12cvt` и др.), не game body.
- **`ref_inventory.py --check-catalogue`:** код выхода 0 на всех 5; MODULE_LOADER 119/11/108/0, Linker 124/16/108/0, TOUCH 117/9/108/0, PLAYER 108/0/108/0; CORE 343/7/219/117 (см. CORE-N1).
- **`annotations_lint.py --strict`:** код 0 (весь проект), маркеры FUNCTION/LIBRARY/VTABLE/GLOBAL/STRING и vtables сверены с отчётами; в CORE 113 FUNCTION + 148 LIBRARY + 7 VTABLE + 76 GLOBAL + 388 STRING + 13 UNCOVERED; `DllMainCRTStartup` — LIBRARY, не FUNCTION; folded-имена аннотаций (`?f2@Entity`, `?Realize@Entity`, `?CreateState@Entity`, `?ProcessMessage@Entity...`) присутствуют в PDB/матчатся reccmp.
- **Стилевые сканеры:** `style_rules_scan.py --module <T> --include-exempt`: MODULE_LOADER/Linker/TOUCH/PLAYER — `candidate=0`; CORE — `candidate=26` (rule 5 — 4 строки `goto check`/`check:` в `d_player.cpp:551,563,568,578`; rule 8 — 22 `sizeof(member)/sizeof(dword)` в `d_player.cpp:223..243,261..281`), все 26 совпадают с `docs/style-rules-audit.md §8.6` (строки и обоснования перепроверены; `attempt` чистого if/else описан в notes; альтернативные typed-cursor helper'ы регрессируют), `approved_exception=1` — `CORE_ACTION::LoadAction` (`a_action.cpp:129`), есть в allowlist AGENTS rule 4; других `__asm`/intrinsics нет.
- **Жёсткие правила:** во всех `.cpp/.h` пачки 0 комментариев, 0 `__FILE__`/`__LINE__`, только ASCII/UTF-8 (0 non-ASCII байт), все непустые файлы CRLF (`crlf == lf`), нет byte patches; a_action `__asm` — только утверждённый блок `LoadAction` (`0x100013fc..0x1000142e`); в h_lcore `reinterpret_cast` payload-чтения и `payload += sizeof(dword)` соответствуют §8.6; на `g_action`/`g_controls` нет raw pointer arithmetic/dummy/volatile/cast chains по сканеру; `docs/unmarked-debt.md` — None.
- **Исходники:** полностью прочитаны `TOUCH.cpp/.h`, `Linker.cpp/.h`, `MODULE_LOADER.cpp/.h`, `PLAYER.cpp`, `CORE/CORE.h`, `CORE_data.h`, `b_run_internal.h`, `0_data.cpp`, `z_globals.cpp`, `zz_globals.cpp`, `z_action_tokens.cpp`, `c_idf.cpp`, `d_player.cpp`, `e_dialog.cpp`, `h_lcore.cpp`, `i_save.cpp` (полностью), `f_lcore.cpp` (полностью), `g_lcore.cpp` (включая `LoadInterface`/`LoadMain`/`LoadSublevel`/`LoadCharacters`/`CheckQuests`/`HandlePlayerDeath`/`CheckMarques`), `a_action.cpp` (LoadAction/ASM, ParseLocation, KEY_TABLE, все Send-вызовы RunAction).
- **Сверено с `ref/rea/ida/CORE/asm`:** `100014A0` (RunAction), `1000A430`/`1000B0F0` (save/load — через notes/диффы), `1000D8B0`, `1000D9E0`, `1000D840`, `1000DAB0`, `1000E6A0`, `10004270`, `1000BE30`, `1000AEB0`, `1000C000`, `1000C210`, `1000D070`, `1000CF20`, `1000D410`, `10003AA0`, `10001150` (фрагмент LoadAction); для MODULE_LOADER/Linker/TOUCH — отчёты 100% + чтение исходников; для PLAYER — `notes/player.md`, `ref_inventory`/blindspots/structure_audit/datacmp/verexp/vtable.
- **Оригинальные баги, которые уже записаны и сохранены:** CORE #2/#60 (`CheckQuests` self-compare/unbounded memcpy), #10 (`LoadRecordAt` leak), #12/#283 (`LoadGame` leaks/buffer reuse), #53 (`GAME_DATE::Format` month 12 OOB), #57 (`KEY_TABLE::Load` 1024/256), #281 (`RunAction` int ratios), #282 (`SaveGame` null player), #284 (`ProcessMessage` targetIndex), #285 (`LoadSublevel` selectedPlayer), #286 (`ParseLocation`/`RunAction` delimiter scans), #287 (`ParseQuotedValue` overflow), #288 (quest handle), #289 (`Parse` m_links overflow); Linker #119 (`Init`/`ProcessMessage` null derefs); TOUCH #280 (`TOUCH::ProcessMessage` m_items unbounded); поведение в исходниках сохранено.

## Покрытие и ограничения

- **Покрыто:** все 5 модулей пачки, 150 строк функций (CORE 114, MODULE_LOADER 11, Linker 16, TOUCH 9, PLAYER 0), все 13 строк CORE ниже 100% (сверка notes + `CORE_full.json` диффов и счётчиков call/ветвей), все 26 CORE-кандидатов style-audit и 1 approved asm, все 5 каталогов `reccmp/annotations/`, все `notes/<T>.md` пачки, записи CORE/TOUCH/Linker в `docs/original-engine-bugs.md`, `docs/unmarked-debt.md`, `docs/style-rules-audit.md §8.6/§9`, `docs/gog-binary-patches.md` (через notes), `docs/decompilation-review.md`.
- **Ограничения:** пересборка не выполнялась (VC6-сборки не запускались); не проверял побайтно `.text` parity и не пересобирал отчёты; не вычитывал каждую из 388 CORE STRING-аннотаций и все 76 CORE GLOBAL построчно (только `g_eventNames`/ключевые таблицы и datacmp); для TOUCH/Linker/MODULE_LOADER не открывал `ref/rea` asm (100% матч + полное чтение исходников); в CORE не открывал asm каждой из 114 функций — только перечисленные выше плюс дифф-сводки по 13 остаточным строкам; `reports/reccmp/index.html` и HTML-страницы не проверялись поштучно; не делал cross-module impact-анализ на остальные 100 целей; не проверял сгенерированные `reports/inventory/*.json` как исходный артефакт (они git-ignored и перезаписаны инструментом).
- **Риск находок:** CORE-01..CORE-05 подтверждены по исходнику и/или asm `ref`; CORE-06 подтверждён живым datacmp; CORE-07/CORE-08/ML-01/LNK-01 подтверждены сверкой файлов. Непроверенные подозрения (раздел выше) не включены в счётчик подтверждённых находок.

## Открытые вопросы к координатору/владельцу

1. Нужно ли внести CORE-01..CORE-05 (и, вероятно, непроверенные подозрения) в `docs/original-engine-bugs.md` силами владельца CORE до дальнейшего закрытия модуля?
2. `g_eventNames` datacmp DIFF: это допустимый инструментальный артефакт дубликатов STRING или обязательный к исправлению дефект разметки/данных (приёмка требует `datacmp 0`)?
3. Обновлять ли устаревшие разделы `notes/core.md`/`notes/module_loader.md`/`notes/linker.md` (и ссылки #57/#289) отдельным docs-проходом; на решения по коду они не влияют.
