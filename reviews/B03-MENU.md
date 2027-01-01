# B03-MENU — независимое ревью декомпиляции

> **Дата:** 2027-01-01  
> **HEAD:** `901cec5fb5e5c0b6683d63331b333452833a8763`  
> **Рабочее дерево на начало ревью:** `git status --short` — только `?? docs/decompilation-review.md` (файл координатора, не трогался); отслеживаемые файлы чистые, индекс не изменялся.  
> **Состав пачки:** `MENU`, `Binokular`, `ITEM`, `SPYGLASS` (284 строки отчётов: 241 + 9 + 16 + 18).

Проверка выполнена строго read-only по исходникам и отчётам; единственный созданный файл — этот отчёт. Сборки/линковки не запускались. `ref_inventory.py --target <T> --check-catalogue` при запуске перезаписал git-игнорируемые `reports/inventory/<T>.json` (побочный эффект инструмента); канонические `reports/reccmp/*.json|html` не менялись.

## Таблица по модулям

Метрики сняты из `reports/reccmp/<T>.json` (канонические `--nolib` отчёты), пересчитаны по строкам (`type=1`, среднее `matching`) и сверены с notes.

| Модуль | Accuracy / Progress | Implemented / function_count | Вердикт | Находки (B/M/m/N) | Кратко |
|---|---|---|---|---|---|
| `MENU` | **99.891771% / 99.891771%** | **241 / 241** | **FINDINGS** | 0 / 3 / 1 / 1 | 3 строки ниже 100% (все разобраны в notes/§8.11): `OptionsWindow::Create` 99.104143%, `LOCALIZED_PATH::ResolveApp` 83.146067%, `DrawDraggedImage` 91.666667%; 238/241 exact; 14/14 vtables; `datacmp` 132 vars / 0 issues; `verexp` пуст; но найдены 2 пропущенных оригинальных бага (`SaveSurfaceAsTga`) и ошибочная запись `#39`, плюс устаревшие notes. |
| `Binokular` | **100.00% / 100.00%** | **9 / 9** | **CLOSED** | 0 / 0 / 1 / 1 | 9/9 exact; 2/2 vtables; `datacmp` 0/0; `verexp` пуст; аудит чист. MINOR — устаревшие имена folded-символов в `notes/binokular.md` (код и каталог корректны). |
| `ITEM` | **100.00% / 100.00%** | **16 / 16** | **CLOSED** | 0 / 0 / 1 / 1 | 16/16 exact; 3/3 vtables; `datacmp` 0/0; `verexp` пуст; аудит чист. MINOR — в `notes/item.md` метод `0x10001230` назван `Realize` вместо текущего `Execute`. |
| `SPYGLASS` | **100.00% / 100.00%** | **18 / 18** | **FINDINGS** | 0 / 1 / 0 / 1 | 18/18 exact; 3/3 vtables; `datacmp` 0/0; `verexp` пуст; логика 100%, но пропущен оригинальный баг destructor/Init (uninitialized `m_viewId`/NULL `m_api`). |

Строки ниже 100% у `MENU` — только compiler tie-break остатки; пропущенной логики, вызовов, строк или ветвей в них нет:
- `LOCALIZED_PATH::ResolveApp` (0x1000F1A0, 83.146067%): ref `1000F1A0.asm`; отличаются prologue/`__alloca_probe` vs `__chkstk`, copy-propagation/register-colour spill (`this` vs `next`/`segment`), но CFG, вызовы и строки совпадают; разбор в `notes/menu.md:292-322` (с устаревшей формулировкой возврата — см. F3).
- `DrawDraggedImage` (0x100118D0, 91.666667%): ref `100118D0.asm`; наш код читает `g_dragOffsetY`/`g_dragOffsetX` до `test esi,esi`/`jl`, ref — после; аргументы `GetSpriteRect`/`OffsetRect`/`ClipRectToScreen`/`DrawSpriteBlend` идентичны; residual в `notes/menu.md:116-118`.
- `OptionsWindow::Create` (0x10008E00, 99.104143%): ref `10008E00.asm`; 4 hunk — перестановка загрузки `polsunImage` относительно pushes и выбор stack-слотов `0x10`/`0x14` для `selected`/базы слота в языковом цикле; все вызовы, поля, строки и ветви совпадают; residual в `notes/menu.md:277`.

## Находки — подтверждённые

### F1 — MAJOR — `SPYGLASS`: пропущен оригинальный баг `Init`/`destructor` (uninitialized `m_viewId` / NULL `m_api`)

- **Модуль:** `SPYGLASS`  
- **Файлы:** `sd1_source/SPYGLASS/SPYGLASS.cpp:9-27` (`Init`), `sd1_source/SPYGLASS/SPYGLASS.h:19-24` (inline destructor); `docs/original-engine-bugs.md` (записей `SPYGLASS` нет — 0 вхождений).
- **Суть:** `Init` записывает `m_api = api`, затем при `api == NULL` возвращает 0, оставляя `m_api == NULL`; при `GetService(...) == NULL` возвращает 0 **до** инициализации `m_viewId = -1` (строка 25). Движок при `Init(...) == 0` удаляет сущность (`sd1_source/ENGINE/g09_layer.cpp:636-639`, `_DeleteEntity(...)`). Destructor без проверок разыменовывает `m_api` (`m_api->SetWatcher(0, m_id, 0)`) и читает `m_viewId`, проверяя только `>= 0`.
- **Доказательство (`ref`):**
  - `ref/rea/ida/SPYGLASS/asm/100011E0.asm`: `0x100011f1 test ecx,ecx` / `mov [esi+158h],ecx` / ранний `retn 4` при 0; для null service — `0x1000121f test eax,eax`, `mov [esi+15Ch],eax`, ранний `retn 4` при `0x10001231`; запись `m_viewId = -1` происходит только позже (`0x10001272 or edi,-1`; `0x10001278 mov [esi+160h],edi`).
  - `ref/rea/ida/SPYGLASS/asm/10001180.asm`: `0x10001185 mov ecx,[esi+158h]`, `0x10001191 mov eax,[ecx]` (без `test`), затем `0x1000119f mov eax,[esi+160h]`, `0x100011a5 test eax,eax`, только `jl`; при `>=0` вызов `[edx+114h]` (`RemoveCamera`) с мусорным значением.
  - Текущий исходник сохраняет это поведение (`SPYGLASS.cpp:11-12,16-17,25-27`; `SPYGLASS.h:21-23`).
- **Эффект:** при отказе `GetService` (или вызове `Init` без API) destructor читает неинициализированное поле `+0x160` и может вызвать `RemoveCamera` с мусорным handle; при `api == NULL` — разыменование NULL в `SetWatcher`. Аналогичные случаи в `docs/original-engine-bugs.md` уже записаны как оригинальные баги (`#112`, `#207`, `#216`, `#386`, `#388`), `SPYGLASS` пропущен.
- **Рекомендуемое действие:** добавить factual-запись в `docs/original-engine-bugs.md` (модуль, адреса `0x10001180`/`0x100011E0`, evidence, эффект, статус «поведение сохранено»); исходники не менять.

### F2 — MAJOR — `MENU`: пропущен оригинальный баг `SaveSurfaceAsTga` (проверка адреса функции вместо вызова; мёртвый `memcpy`; утечка `FILE*`)

- **Модуль:** `MENU`  
- **Файлы:** `sd1_source/MENU/ui_helpers.cpp:320-372` (строки 327-328 — ранний `return` без `fclose`; строка 338 — `if (QueryDisplayMode == 0)`); `docs/original-engine-bugs.md` — записан только `ENGINE`-аналог `#68` (`ENGINE_2D_API::SaveScreenTga`, 0x401450), про `MENU`/`SaveSurfaceAsTga`/`0x10012320` записей нет.
- **Суть:** `if (QueryDisplayMode == 0)` сравнивает адрес функции `QueryDisplayMode` (`0x10012490`) с 0, а не вызывает её; адрес ненулевой, поэтому ветка `memcpy` недостижима, и 565→555 inline-asm конверсия выполняется всегда. Кроме того, после `fopen`/`fwrite` заголовка при `LockSprite(...) == NULL` функция делает `return` без `fclose(stream)` (и без `UnlockSprite`), оставляя файл открытым и TGA недописанным.
- **Доказательство (`ref`):**
  - `ref/rea/ida/MENU/asm/10012320.asm`: `0x100123f1 mov ecx, offset sub_10012490`; `0x100123f6 test ecx,ecx`; `0x100123fb jnz short loc_10012414` — переход на конвертацию всегда; `memcpy`-ветка `0x100123fd..0x10012412` мертва.
  - `ref/rea/ida/MENU/asm/10012490.asm` — 5-байтовый thunk `mov eax,[ecx]; jmp dword ptr [eax+38h]` (вызов `IsScreenFlipped`), единственная xref-строка во всём `ref/rea/ida/MENU/asm` — `10012320.asm` (`mov ecx, offset sub_10012490`), то есть функция никогда не вызывается.
  - `ref/rea/ida/MENU/asm/10012320.asm`: `fopen` `0x10012363` → `fwrite` заголовка `0x10012378..0x10012382` → `LockSprite` `0x100123a1`, `test esi,esi` `0x100123a6`, `jz loc_10012487` `0x100123a8`; `loc_10012487` — epilogue (`pop edi; pop esi; pop ebx; mov esp,ebp; pop ebp; retn`) без `_fclose`.
  - Текущий код точно воспроизводит ref: `ui_helpers.cpp:327-328`, `338`, `364-371`.
- **Эффект:** скриншоты на 555-режиме (`IsScreenFlipped() == 0`) всегда перепаковываются как 565→555 (искажение цветов TGA); при сбое `LockSprite` — утечка `FILE*` и обрезанный TGA (у `ENGINE`-аналога утечка `HANDLE`). Это не reconstruction-ошибка: поведение совпадает с `ref` и должно быть задокументировано.
- **Рекомендуемое действие:** расширить запись `#68` на `MENU` `SaveSurfaceAsTga` (`0x10012320`, `ui_helpers.cpp:320-372`) либо добавить отдельную запись; поведение сохранить.

### F3 — MAJOR — `MENU`: запись `docs/original-engine-bugs.md #39` (`ResolveApp`) устарела/ошибочно классифицирует reconstruction-артефакт как баг оригинала

- **Модуль:** `MENU`  
- **Файлы:** `docs/original-engine-bugs.md:735-746`; `notes/menu.md:92,292-322`; `sd1_source/MENU/path_2d.cpp:89-141`; `sd1_source/COMMON_H/path.h:23`; `reccmp/annotations/MENU.cpp:347-348`.
- **Суть:** запись `#39` утверждает, что `MenuPath::ResolveApp` «returns `const char *`» и на normal path «returns the stale EAX ... as if it were a pointer», и что это оригинальный баг с сохранённым `stale EAX`. В текущем дереве и каталоге сигнатура — **`void`** и класс — **`LOCALIZED_PATH`**: `void LOCALIZED_PATH::ResolveApp(const char *app, char *source)` (`path_2d.cpp:89`), `void ResolveApp(...)` (`COMMON_H/path.h:23`), символ каталога `?ResolveApp@LOCALIZED_PATH@@QAEXPBDPAD@Z` (`annotations/MENU.cpp:347-348`; этот же void-символ есть в `sd1_source/BUILD/MENU/analysis/MENU.pdb`). Отчётная строка — `LOCALIZED_PATH::ResolveApp` 83.146067%.
- **Доказательство:**
  - `ref/rea/ida/MENU/asm/1000F1A0.asm:208-226`: на normal path EAX остаётся от inlined `strcpy` (`xor eax,eax` в `0x1000f3e5`, затем `mov eax,ecx` в `0x1000f3ed`), общий epilogue `0x1000f404..0x1000f40d retn 8`.
  - Все xref-вызовы (`ref/rea/ida/MENU/asm/1000F410.asm`, `1000F520.asm`, `1000F640.asm`, `1000F860.asm`, `1000F990.asm`, `1000FAE0.asm`, `1000FC80.asm`) не читают EAX после вызова; например `1000F410.asm`: `0x1000f450 call sub_1000F1A0`, сразу `0x1000f455 xor esi,esi`, без `test eax`/использования. Для `void`-функции произвольное значение EAX — обычная ABI-неопределённость, а не «bogus pointer».
  - Запись также ссылается на несуществующий теперь класс `MenuPath` и `notes/menu.md:92,294-299` повторяет старую формулировку «returns const char * ... `if (!cursor) return 0`», тогда как исходник имеет `void` и `if (cursor) { ... }`.
- **Эффект:** `docs/original-engine-bugs.md` содержит неверную классификацию: ошибка реконструкции (неверный ранее возвращаемый тип/имя класса) выдаётся за дефект оригинального движка; фактического наблюдаемого дефекта нет (callers игнорируют EAX, функция void). Нарушает правило «не вносить в original-engine-bugs ошибку реконструкции, если в `ref` нет дефекта» и создаёт противоречие с notes/residue-объяснением.
- **Рекомендуемое действие:** удалить/переклассифицировать `#39` (убрать из `original-engine-bugs.md` или переписать как reconstruction note без статуса engine bug); обновить `notes/menu.md:92,292-322` под `void LOCALIZED_PATH::ResolveApp`, оставив только реальный compiler-residue (copy-propagation/register colour). Запись `#124` («non-void functions fall off ... different functions from #39») также стоит поправить, убрав ссылку на #39 как на non-void.

### F4 — MINOR — `MENU`: устаревшие текущие данные в `notes/menu.md` (метрики, имена классов/vtables, счётчики, TU, сигнатура `ResolveApp`)

- **Модуль:** `MENU`  
- **Файлы:** `notes/menu.md:3-27,37-49,124` (и исторические вставки `:92,128,275` и т.п.); `AGENTS.md` allowlist rule 4 (имя `MenuFont::BlendSurfaces`).
- **Суть:** текущий статус/таблица «Numbers» и «Source layout» противоречат актуальному `reports/reccmp/MENU.json` и текущим исходникам/каталогу:
  - указано `Accuracy/Progress 99.83%`, `236/241` exact, «remaining 5 rows», `datacmp 818 variables`, `819 GLOBAL + 2 STRING`, `30 TUs`, `MenuPath`/`MenuFont`/`MenuUiManager`, vtables `MenuIdf`/`MenuControl`/`MenuButton`/`MenuTextPanel`/`MenuEditBox`;
  - фактически: **99.891771%** (238/241 exact; ниже 100% ровно 3 строки: `OptionsWindow::Create`, `LOCALIZED_PATH::ResolveApp`, `DrawDraggedImage`), `reccmp-datacmp` — **Variables: 132, Issues: 0**, маркеры каталога — **241 FUNCTION, 178 LIBRARY, 14 VTABLE, 688 STRING, 133 GLOBAL** (всего 821 data-маркер), **31** `.cpp` файл, классы/vtables в отчёте — `LOCALIZED_PATH`, `FONT`, `UI_MANAGER`, `IDF`, `CControl`, `CButton`, `CEdit`, `CScrollBar`; исходник `ResolveApp` — `void` (см. F3). AGENTS rule 4 всё ещё называет `MenuFont::BlendSurfaces`, тогда как текущая функция — `FONT::BlendSurfaces` (`font_text.cpp:152`, 0x10010800; тот же approved body — расширения allowlist нет).
- **Доказательство:** `reports/reccmp/MENU.json` (rows/names/matching), вывод `reccmp-datacmp.exe --target MENU --all --verbose` (`Variables: 132. Issues: 0`), `reccmp-vtable.exe --target MENU` (`Vtables found: 14. 100% match.`), подсчёт маркеров `reccmp/annotations/MENU.cpp`, `sd1_source/MENU/path_2d.cpp:89`, `sd1_source/BUILD/MENU/analysis/MENU.pdb` (void-символ), листинг `sd1_source/MENU/*.cpp` (31).
- **Эффект:** не влияет на поведение/приёмку (все 3 реальных остатка в notes всё же разобраны, а хвостовой раздел `style-rule audit` `notes/menu.md:411-413` уже содержит актуальные 3 строки и 99.891771%), но вводит в заблуждение при чтении статуса и имён.  
- **Рекомендуемое действие:** обновить текущий header/Numbers/Source layout в `notes/menu.md` под фактические значения и имена; исторические pass-записи можно оставить как evidence-лог.

### F5 — MINOR — `ITEM`: `notes/item.md` называет метод `0x10001230` `Realize`, тогда как текущий код/каталог/отчёт — `Execute`

- **Модуль:** `ITEM`  
- **Файлы:** `notes/item.md:47,113` vs `sd1_source/ITEM/ITEM.h:16`, `sd1_source/ITEM/ITEM.cpp:21-25`, `sd1_source/ITEM/ITEM.cpp` (строка 21 `long ITEM::Execute(dword delta)`), `reccmp/annotations/ITEM.cpp:36-39` (`?Execute@ITEM@@UAEJK@Z`), `reports/reccmp/ITEM.json` (строка `0x10001230 ITEM::Execute`).
- **Суть:** таблица и раздел Behaviour в notes всё ещё используют имя `Realize(delta)` / `?Realize@ITEM@@UAEKK@Z`; в текущем PDB/каталоге символ `?Execute@ITEM@@UAEJK@Z` (есть в `ITEM.pdb`), а `Realize` в `ITEM` отсутствует.
- **Доказательство:** `reports/reccmp/ITEM.json` (row 0x10001230 `ITEM::Execute` 1.0, recomp 0x10001230), `reccmp/annotations/ITEM.cpp:36-39`, поиск в `sd1_source/BUILD/ITEM/analysis/ITEM.pdb`: `?Execute@ITEM` присутствует, `?Realize@ITEM` отсутствует; `ITEM.h:16` объявляет `Execute`.
- **Эффект:** только документация; приёмка/поведение не затрагиваются (16/16 exact, 100%).  
- **Рекомендуемое действие:** заменить `Realize`/`?Realize@ITEM` на `Execute`/`?Execute@ITEM` в `notes/item.md:47,113`.

### F6 — MINOR — `Binokular`: `notes/binokular.md` содержит устаревшие имена folded-символов Entity

- **Модуль:** `Binokular`  
- **Файлы:** `notes/binokular.md:37-45` vs `reccmp/annotations/Binokular.cpp:19-28`, `reports/reccmp/Binokular.json`, `sd1_source/BUILD/Binokular/analysis/Binokular.pdb`.
- **Суть:** notes перечисляет «our symbol» как `?f5@Entity@@UAEKKKK@Z` (0x10001020), `?Execute@Entity@@UAEKK@Z` (0x10001030), `?CreateState@Entity@@UAEKKK@Z` (0x10001040). В текущем analysis PDB `?f5@Entity` и `?Execute@Entity` отсутствуют, а каталог (`annotations/Binokular.cpp:19-28`) использует `?ProcessMessage@Entity@@UAEJKKK@Z` (0x10001020), `?f2@Entity@@UAEKK@Z` (0x10001030), `?CreateState@Entity@@UAEKKK@Z` (0x10001040), `?Init@Entity@@UAEHPAX@Z` (0x10001070) — все эти символы в PDB присутствуют; отчётные строки — `Entity::ProcessMessage` / `Entity::LoadState` / `Entity::Realize` (reccmp display), строки 9/9 = 100%.
- **Доказательство:** поиск байтов в `Binokular.pdb`: `?f5@Entity`=0, `?Execute@Entity`=0, `?LoadState@Entity`=0, `?f2@Entity`=1, `?ProcessMessage@Entity`=1, `?CreateState@Entity`=1; `annotations/Binokular.cpp` символы все найдены в PDB; `reports/reccmp/Binokular.json`.
- **Эффект:** только документация; на приёмку не влияет (100.00%, 9/9).  
- **Рекомендуемое действие:** обновить таблицу `notes/binokular.md:37-45` под текущие PDB-имена/каталог.

### N1 — NOTE — общий класс `local_scratch_array` (`likely_exempt`) для локальных массивов с литеральными размерами

- **Модули:** `MENU`, `Binokular`, `ITEM`, `SPYGLASS` (примеры: `MENU/ui_helpers.cpp:92,104` `char path[256]`; `MENU/path_2d.cpp:49-51` `char ...[1024]`; `ITEM/ITEM.cpp:34` `const char *names[19]`; `Binokular/BINOKULAR.cpp:27` `long size[2]`; `SPYGLASS/SPYGLASS.cpp:31` `long screenSize[2]`).
- **Суть:** `style_rules_scan.py --module <T> --include-exempt` относит все такие объявления к `likely_exempt local_scratch_array` (не candidate); это соответствует общему исключению §4/§8.11 (локальный scratch/API-буфер), но индивидуальных обоснований в §8 для них нет. Для `ITEM/ITEM.cpp:34` `names[19]` — доменная таблица имён предметов (19 записей, связано с багом `#150`), а не scratch-буфер; при желании её можно назвать константой `..._COUNT 19` без изменения кода.
- **Доказательство:** вывод `style_rules_scan.py --include-exempt` для четырёх модулей (candidate=0 для `Binokular`/`ITEM`/`SPYGLASS`; candidate=1 у `MENU` — только `MENU_helpers.h:13`).
- **Действие:** опционально — принять осознанно как существующую конвенцию или вынести обоснования для доменных локальных таблиц; на вердикт/приёмку не влияет.

### Непроверенные подозрения

Нет: все перечисленные находки подтверждены кодом/`ref`/отчётами. Проверенная и отклонённая гипотеза: частичная инициализация `ENGINE_CAMERA_RECORD desc` в `SPYGLASS::Init`/`ProcessMessage` — не баг: `LAYER::AddCamera`/`UpdateCamera` (`ENGINE/g09_layer.cpp:1380-1464,1511-1575`) читают только поля, соответствующие `m_flags` (`0x2D`/`0x8`/`0x20`/`0x28`), а остальные обнуляют; все читаемые поля в `SPYGLASS` заданы.

## Проверено и чисто

- **Метрики и отчёты:** `reports/reccmp/<T>.json` (MENU 241/241, 238 exact, 3 ниже 100%; Binokular 9/9; ITEM 16/16; SPYGLASS 18/18) сверены с `_full` (разница только в LIBRARY-строках, как и должно быть для `--nolib`) и notes; времена отчётов позже последних правок исходников (`MENU` 14:50:41 > 14:45:01; `Binokular` 16:22:07 > 16:09:40; `ITEM` 13:32:59 > 11:57:04; `SPYGLASS` 13:33:55 > 04:11:04; `COMMON_H` последний раз менялся 12:23:20). Для MENU 3 встроенных source-сниппета отчёта (все 3 не-100% строки) совпадают с текущими файлами байт-в-байт.
- **Read-only инструменты:**
  - `style_rules_scan.py --module <T> --include-exempt`: `MENU` candidate=1 (только `MENU_helpers.h:13 colorMapSpec[5]`, документированное исключение), `Binokular`/`ITEM`/`SPYGLASS` candidate=0; правило 4 — только 3 `approved_exception` в MENU.
  - `blindspots.py --module <T>`: `MENU` blind 0/0, gap-unexplained 0; `Binokular` gap-unexplained 0, `ITEM`/`SPYGLASS` gap-unexplained 1 (0 с non-padding байтами); strong structure-only 0 у всех; Ghidra 0 Ghidra-only.
  - `structure_audit.py --module <T>`: `MENU` 535 B/44 spans (padding 434B/31, data 31B/1 = CRT `0x10016131`, code 27B/1 = CRT `__seh_longjmp_unwind@4 0x10019939`, unclassified 43B/11 = 4 модульных хвоста jump-table + 7 CRT) — совпадает с `notes/menu.md:51-62`; `Binokular`/`ITEM`/`SPYGLASS` code-спаны только в CRT-регионе (`0x10005091`/`0x10005211`/`0x100057a1`), в модульном диапазоне только padding/data, strong=0.
  - `ref_inventory.py --target <T> --check-catalogue reccmp/annotations/<T>.cpp`: все модульные тела имеют маркеры (`Binokular` 9/9, `ITEM` 16/16, `SPYGLASS` 18/18; `MENU` — известный quirk инструмента, 419 marked/1 module, но все 241 адреса отчёта присутствуют в каталоге и `annotations_lint --strict` exit 0).
  - `annotations_lint.py --strict`: exit 0.
  - `reccmp-datacmp --all --verbose`: `MENU` 132 vars / 0 issues; `Binokular`/`ITEM`/`SPYGLASS` 0 vars / 0 issues.
  - `reccmp-verexp`: пусто у всех четырёх.
  - `reccmp-vtable`: `MENU` 14/14, `Binokular` 2/2, `ITEM` 3/3, `SPYGLASS` 3/3 — 100%.
- **Жёсткие правила:** в `sd1_source/<T>/` (включая local headers) нет комментариев (`//`/`/*`), нет `__FILE__`/`__LINE__`, нет не-ASCII/cp1251, все C/C++ — CRLF; нет байтовых патчей (git status чист). `__asm` только в `MENU`: `entity.cpp:240` (`MenuEntity::Realize`, `rdtsc`+`mov viewIndex,eax`), `font_text.cpp:182` (`FONT/MenuFont::BlendSurfaces`), `ui_helpers.cpp:344` (`SaveSurfaceAsTga`) — все три соответствуют allowlist AGENTS.md rule 4 по файлу/функции/адресам `0x10006280`, `0x10010800`, `0x10012320`, новых asm/intrinsics нет; в остальных модулях asm нет. Формы asm сверены с ref (`10006280.asm` полный; `10012320.asm` цикл `movzx/and 1Fh/shr/and 7FE0h/or` совпадает; `10010800.asm` — `setz cl/neg cx/mov ch,al/mov cl,...`). `reinterpret_cast` в MENU — только типизированные интерфейсные/описательные приведения (`entity.cpp`, `font_text.cpp`, `menu_ui.cpp:912`, `window_options.cpp:83-84`), raw pointer arithmetic/cast chains/byte-walking/volatile/dummy не найдены; `#pragma warning(push/disable 4716/pop)` в `path_2d.cpp` — только warning-подавление, не оптимизация.
- **Исключение style-audit `MENU_helpers.h:13 colorMapSpec[5]`:** проверено по `data_helpers.cpp` (18-байтовый инициализатор `{0,0,2,{0,0,0,0,0},...}`) и `ui_helpers.cpp:324` (`fwrite(&g_tgaHeader, sizeof(g_tgaHeader), 1, stream)`); `ref/rea/ida/MENU/asm/10012320.asm` `0x10012378..82` пишет 18 байт из `unk_1001CF88`. Поле — часть on-disk TGA-заголовка, не capacity; исключение обосновано.
- **Аннотации/каталог:** маркеры `FUNCTION/LIBRARY/VTABLE/STRING/GLOBAL` на месте; все декорированные (`?…`) `SYMBOL`-имена каталога MENU (407 SYMBOL-записей всего, 0 отсутствующих среди `?…`) и все `SYMBOL`-символы Binokular/ITEM/SPYGLASS найдены в соответствующих analysis PDB; folded-имена каталога (`?ProcessMessage@Entity`, `?f2@Entity`, `?CreateState@Entity`, `?Init@Entity`, `??_GEntity`, `??_EITEM`, `??_ESPYGLASS`, `??_EGAME_ENTITY`) присутствуют в PDB; vtable классы аннотаций (`IDF`, `CControl`, `CButton`, `CEdit`, `CScrollBar`, …) совпадают с отчётными (`men_idf`, `ui_controls`); `UNCOVERED`-комментарии MENU перечисляют data-артефакты и CRT-хвосты (11 weak structure-only, 0 strong).
- **Исходники/reference точечно:** полностью прочитаны `Binokular` (2 файла), `ITEM` (3), `SPYGLASS` (3); для `MENU` — `path_2d.cpp` (1-170), `MENU_path.h`, `MENU_font.h`, `path_2d_widgets.cpp` (1-22), `window_options.cpp` (68-270), `menu_ui.cpp` (45-105, 899-930), `ui_helpers.cpp` (88-130, 300-390), `window_loadgame.cpp` (104-160, 240-260, 325-335, 538-570), `window_savegame.cpp` (124-195, 585-600, 628-672), `entity.cpp` (220-255), `font_text.cpp` (150-240), `data_helpers.cpp`, `MENU_helpers.h`, `MENU.h`, `COMMON_H/path.h`, `camera.h`, `game_entity.h`, `entity.h`; сверены ref asm: `1000F1A0` (полный), `1000F410` (окно вокруг вызова), `10008E00` (3 diff-окна), `100118D0` (полный), `10006280` (полный), `10012320` (полный), `10010800` (выборка fingerprint-инструкций), `10012490` (полный), `10006400` (по notes bug #85), `10001180/100011E0/100011A0` SPYGLASS, `10001000/10001080/100010E0` Binokular, `10001180/10001270` ITEM; `ENGINE/g09_layer.cpp:534-650,1380-1464,1511-1575`.
- **Bug-preservation spot-check:** `#61` (`ui_helpers.cpp:102-124` `strcpy` в 128-байтовый cache без clamp), `#85` (`menu_ui.cpp:64-65,80,93` чтение `centerX`/`centerY` до записи), `#121` (`menu_ui.cpp:913` `%d`×8 / 4 указателя), `#122` (`window_loadgame.cpp:250,329...` `sprintf(Buffer, name)`), `#123` (`window_loadgame.cpp:550-551`, `window_savegame.cpp:634-635,667-668` `MenuDrawText(..., Destination)`), `#124` (`menu_ui.cpp:48-57` non-void fallthrough; `window_loadgame.cpp:539-569`), `#125-#127` (`window_savegame.cpp:135-160,162-187` `lastWrite` не заполняется; `fread` без NUL; запись `m_files[m_count]` при 256), `#150-#151` (`ITEM.cpp:34-79` `names[m_itemIndex]` OOB; `ITEM.cpp`/`BASE.cpp` неинициализированные поля и destructor `m_fallHandle`/`m_api`), `#388` (`BINOKULAR.cpp:11-20` NULL api/service deref, unchecked texture) — поведение сохранено в текущих исходниках. `Binokular::Init` `m_flags |= 1` не является uninitialized-read в игровом пути: `LAYER::CreateEntity` (`ENGINE/g09_layer.cpp:557`) обнуляет `m_fields.m_flags` до `Init`.

## Покрытие и ограничения

- **Покрыто:** все 4 модуля пачки, все 284 функции/строки по отчётам и каталогу; все строки ниже 100% (`MENU` — 3) — разобраны по ref и notes; все задокументированные исключения/остатки своих модулей (`MENU` §8.11 + TGA-исключение; у остальных кандидатов нет); все asm-блоки; все записи `docs/original-engine-bugs.md` по `MENU`/`Binokular`/`ITEM` + отсутствие записей `SPYGLASS`; полные исходники трёх малых модулей; точечные участки MENU; аннотации/маркеры/vtables; жёсткие правила и EOL/ASCII; свежесть отчётов по mtime/сниппетам.
- **Не проверялось (честно):** не пересобирались модули и не перепроверялись Rich-header/toolchain fingerprint/размеры секций (доверяем notes и текущим отчётам; сборки запрещены ограничениями ревью); не проводилась построчная ревизия всех 241 функции `MENU` (~72 КБ своего кода, 31 TU) и всех 176 функций трёх малых модулей по полному asm — проверены приоритетные/изменённые/подозрительные места, ниже-100% строки, asm, исключения и баги; CRT-тела (LIBRARY) не аудировались; полный поиск оригинальных багов эвристикой не исчерпывающий (найдены подтверждённые F1/F2, но возможны и другие вне охвата); PotC 1.03 не использовался; `docs/TOOLS.md` не требовался.
- **Побочные эффекты read-only команд:** `ref_inventory.py --check-catalogue` перезаписал git-игнорируемые `reports/inventory/<T>.json` (не отслеживаются git; `reports/reccmp/` не затронуты); `reccmp-reccmp --target Binokular --nolib --no-daemon` запускался без `--json/--html` (только stdout). Отслеживаемые файлы, `sd1_source/`, `notes/`, `docs/`, `reccmp/`, `reports/reccmp/` и git-индекс не изменялись; создан только `reviews/B03-MENU.md`.

## Открытые вопросы

1. Как оформить `docs/original-engine-bugs.md`: удалить `#39` или переписать как reconstruction note без «original engine bug»; расширить `#68` на `MENU::SaveSurfaceAsTga` (и, возможно, аналогичные TGA-функции других модулей) или завести отдельную запись; завести отдельную запись `SPYGLASS` для failed-Init destructor (`0x10001180`/`0x100011E0`).
2. Обновлять ли устаревшие notes (`notes/menu.md`, `notes/item.md`, `notes/binokular.md`) и формулировку allowlist `MenuFont::BlendSurfaces` в `AGENTS.md` (текущее имя `FONT::BlendSurfaces`); решение за владельцем/координатором.
3. Нужно ли переносить `ITEM/ITEM.cpp:34` `names[19]` (и/или иные локальные буферы) из общего `local_scratch_array` в именованную константу — стилевое, на приёмку не влияет.
