# B16-WS — ревью декомпиляции пачки UI-виджетов (XWINDOWS, WSPOPUP, WS_BACKGROUND, WS_BUTTON, WS_EDITSTRING)

- **Дата:** 2027-01-01
- **HEAD:** `901cec5fb5e5c0b6683d63331b333452833a8763` (`docs: close AGENTS section 1-8 style audit`); рабочее дерево до ревью — только untracked `docs/decompilation-review.md` и `reviews/`
- **Режим:** строго read-only; сборки/линковка не запускались; единственный созданный файл — `reviews/B16-WS.md`; git-индекс не изменялся. `ref_inventory` запускался через импорт `build()`/`check_catalogue()` в памяти, без записи `reports/inventory/*.json`.
- **Пачка B16:** `XWINDOWS`, `WSPOPUP`, `WS_BACKGROUND`, `WS_BUTTON`, `WS_EDITSTRING`.

## 1. Сводная таблица по модулям

Метрики сняты из `reports/reccmp/<T>.json` (канонические `--nolib`, timestamp 16:03–16:51; исходники изменены не позднее 16:38) и сверены с `notes/<T>.md`; `datacmp`/`verexp`/`vtable` перепроверены live (read-only) на существующих analysis-сборках.

| Модуль | Accuracy / Progress | Implemented / function_count | Ниже 100% (raw row) | Вердикт | Находки (B/M/m/N) | Кратко |
|---|---:|---:|---|---|---|---|
| `XWINDOWS` | 98.420846% / 98.420846% | 38 / 38 | `WS_BACKGROUND::QuadBand` `0x10001b40` 53.10%; `XWINDOWS::ProcessMessage(uchar*)` `0x10003980` 86.89% | **FINDINGS** | 0 / 4 / 2 / 2 | Остатки — доказанные compiler tie-break; 4 пропущенных записи original-engine-bugs; drift notes |
| `WSPOPUP` | 100.000000% / 100.000000% | 39 / 39 | — | **FINDINGS** | 0 / 4 / 2 / 2 | Код и приёмка чистые; 4 пропущенных записи original-engine-bugs (IDF, GetCamera, InitResources); drift notes |
| `WS_BACKGROUND` | 97.645429% / 97.645429% | 19 / 19 | `WS_BACKGROUND::QuadBand` `0x10001bf0` 55.26% | **FINDINGS** | 0 / 1 / 3 / 1 | Остаток доказан; пропущен баг `m_flags`; нет LIBRARY-маркера startup; drift notes |
| `WS_BUTTON` | 100.000000% / 100.000000% | 16 / 16 | — | **FINDINGS** | 0 / 2 / 3 / 2 | Пропущены баги destructor/failed Init и отрицательная длина SET_TEXT; нет маркера startup; drift notes/стиль |
| `WS_EDITSTRING` | 99.907407% / 99.907407% | 18 / 18 | `WS_EDITSTRING::Realize` `0x100012f0` 98.33% | **FINDINGS** | 0 / 2 / 2 / 1 | Остаток доказан; пропущены баги destructor/failed Init и неинициализированные `m_rect/m_clip/m_caretOn`; drift notes/стиль |

Дополнительные live-проверки (read-only):
- `reccmp-datacmp --target <T> --all`: `XWINDOWS` 2 vars / 0 issues; `WSPOPUP` 15 / 0; `WS_BACKGROUND` 5 / 0; `WS_BUTTON` 3 / 0; `WS_EDITSTRING` 2 / 0.
- `reccmp-verexp`: пусто во всех пяти.
- `reccmp-vtable`: 4/4, 4/4, 2/2, 2/2, 2/2 — 100% во всех пяти.
- `annotations_lint.py --strict` на пяти каталогах — clean (rc 0).
- `style_rules_scan.py --module <T> --include-exempt`: `candidate=0` во всех пяти; `likely_exempt` 25/35/4/9/15.
- `blindspots.py --module <T>`: `0 strong` везде; `gap-unexplained` = 3 (1 non-padding) XWINDOWS, 1 (0) WSPOPUP, 0 WS_BACKGROUND, 0 WS_BUTTON, 2 (2) WS_EDITSTRING (см. N1). **AUDIT-GAPS-P0:** оба non-padding gap-класса — non-code switch-таблицы, не пропущенные тела: XWINDOWS `0x10002d21..0x10003480` = 3 B `8d 49 00` pad + 9-dword jump `jpt_10002899` `0x10002d24..0x10002d48` + 20-byte index `0x10002d48..0x10002d5c` + 4 B `0x90` + `WS_LIST::ProcessMessage(dword,dword,dword)` body `0x10002d60..0x10003472` (row 100%) + 14 B `0x90`; WS_EDITSTRING `0x10001ab5..0x10001bc0` = 3 B pad + 6-dword jump `jpt_100019B7` `0x10001ab8..0x10001ad0` + 15-byte index `0x10001ad0..0x10001adf` + 1 B `0x90` + `AdjustScroll` body `0x10001ae0..0x10001bb5` (row 100%) + 11 B `0x90`; `0x10001ed9..0x10002010` = 3 B pad + 9-dword jump `jpt_10001CDD` `0x10001edc..0x10001f00` + 39-byte index `0x10001f00..0x10001f27` + 9 B `0x90` + `ProcessMessage(dword,dword,dword)` body `0x10001f30..0x10002002` (row 100%) + 14 B `0x90`. Адреса внесены в comment каталогов и notes; повторный `blindspots`: XWINDOWS `2 (0 non-padding)` (остались padding-перед-известным-стартом), WS_EDITSTRING `0 (0)`.
- `structure_audit.py --module <T>`: `structure_only_strong` пуст везде; в модульных диапазонах только padding/табличные байты (см. N1).
- `ref_inventory` in-memory `--check-catalogue` аналог: rc 0; отсутствующих module bodies нет во всех пяти.
- `reports/reccmp/<T>.json` source-сниппеты всех 4 строк ниже 100% совпадают с текущими файлами; полные (`_full`) сниппеты также совпадают с текущим текстом.

## 2. Подтверждённые находки

### MAJOR

#### M1 — XWINDOWS: `WS_LIST::ProcessMessage(NOTIFY_ACTION)` индексирует `m_items` непроверенным `m_selected`
- **Модуль:** `XWINDOWS`
- **Файл:** `sd1_source/XWINDOWS/c_list.cpp:287-298` (строка 289 — `m_selected = (long)cursor.PeekWord();`, строка 293 — `char *text = m_items[m_selected];`)
- **Суть:** payload-слово `m_selected` сохраняется без проверки диапазона; при `m_hover >= 0 && m_owner` оно используется как индекс `m_items[256][64]` и передаётся в `strlen(text)+1` без ограничения. Отрицательный или `>=256` индекс даёт OOB-чтение/AV и чтение `strlen` за пределами массива.
- **Доказательство:** `ref/rea/ida/XWINDOWS/asm/10002840.asm` case `0x38D` (`0x10002927..0x10002982`): после сохранения `m_selected` (`[ebp+90h]`) нет сравнения с границами; `0x10002950 shl eax,6`, `0x10002955 lea edi,[eax+ebp+22Ch]`, `0x1000295f repne scasb` (strlen) непосредственно по `m_items[m_selected]`. В `docs/original-engine-bugs.md` записей XWINDOWS только #225/#226; этот дефект не занесён.
- **Действие:** добавить запись в `docs/original-engine-bugs.md` (модуль XWINDOWS, `0x10002840`, `c_list.cpp:287-298`, asm `0x10002927..0x10002982`, эффект OOB/AV; поведение сохранено).

#### M2 — XWINDOWS: отрицательные длины `SET_TEXT`/`SET_STRING` в локальных `WS_BACKGROUND`/`WS_LIST` не покрыты #111
- **Модуль:** `XWINDOWS`
- **Файлы:** `sd1_source/XWINDOWS/b_background.cpp:259-269` (SET_TEXT), `sd1_source/XWINDOWS/c_list.cpp:360-373` (SET_TEXT), `sd1_source/XWINDOWS/c_list.cpp:376-390` (SET_STRING)
- **Суть:** `long length = (long)cursor.PeekWord();` с проверкой только верхней границы (`if (length >= sizeof...) length = sizeof-1;`) затем `memcpy(..., length)`. Отрицательная длина (бит 31) проходит signed-сравнение и превращается в огромный `size_t`, переполняя стек/объект.
- **Доказательство:** `ref/rea/ida/XWINDOWS/asm/100016B0.asm:124-140` — `cmp ebp,104h; jl` (signed, без проверки `<0`) и `rep movsd/movsb` с `ecx=ebp`; `10002840.asm:298-314` (`SET_TEXT`): `cmp edx,104h; jl` и `rep movsd/movsb`; `10002840.asm:351-364` (`SET_STRING`): `cmp ebx,40h; jl` и `rep movsd/movsb`. Запись #111 в `docs/original-engine-bugs.md:1828-1849` перечисляет только standalone `WS_BACKGROUND` (`0x100016F0`) и standalone `WS_LIST` (`0x100018A0`), но не XWINDOWS-копии.
- **Действие:** дополнить #111 (или добавить отдельную запись) для XWINDOWS `0x100016b0`/`0x10002840`; поведение сохранено.

#### M3 — XWINDOWS: локальные `WS_BACKGROUND`/`WS_LIST` читают неинициализированные поля до прихода сообщений
- **Модуль:** `XWINDOWS`
- **Файлы:** `sd1_source/XWINDOWS/b_background.cpp:8-19,21-127,194-204`; `sd1_source/XWINDOWS/c_list.cpp:7-14,16-139,146,175,236,246,289-291,338-355,449,546,557`
- **Суть:** `WS_BACKGROUND` ctor/`Init` не пишут `m_flags` (+0xA04); `Realize` проверяет `m_flags & 1/2/4`. `WS_LIST` ctor/`Init` не пишут `m_flags` (+0x5254), `m_hover` (+0x5220), `m_visibleRows` (+0x5224); они читаются в `Draw`/`Realize`/`SET_RECT` до `SET_FLAGS`/`SET_RECT`. Часть из этих полей (например `m_flags` фонового виджета, созданного в `WS_LIST::Init`, и `m_visibleRows` до `SET_RECT`) может читаться до первого соответствующего сообщения.
- **Доказательство:** `ref/rea/ida/XWINDOWS/asm/10001080.asm` (ctor WS_BACKGROUND) и `10001130.asm` (Init) — нет store в `+0A04h`; `10002130.asm` (ctor WS_LIST) пишет только vptr, `+21C`, `+5264`, `+5250`, `+5424`, `+542C`; `100021B0.asm` (Init) среди всех store-ов нет `+5254h`, `+5220h`, `+5224h`; чтения `+0A04h` в `10001660.asm` (`Realize`) и `+5224h/+5220h` в `10002730.asm`/`10002500.asm`. В `docs/original-engine-bugs.md` отсутствует.
- **Действие:** записать в original-engine-bugs (XWINDOWS, оба локальных класса, с перечнем смещений и asm), поведение сохранить.

#### M4 — XWINDOWS: игнорирование результата `Init` и unchecked `new` в создании виджетов
- **Модуль:** `XWINDOWS`
- **Файлы:** `sd1_source/XWINDOWS/d_manager.cpp:236-239` (`item->Init(m_api);` результат не проверяется), `sd1_source/XWINDOWS/c_list.cpp:50-51` (`m_bgChild = new WS_BACKGROUND; m_bgChild->Init(m_api);` — ни результат `new`, ни результат `Init` не проверяются)
- **Суть:** при отказе `Init` (NULL `m_api`/`m_service`/`m_widget`) `CreateWidget` всё равно возвращает объект, `XWINDOWS::ProcessMessage(CREATE_WIDGET)` сохраняет его в `m_items` и далее вызывает методы через повреждённый объект (NULL `m_service`/`m_widget` в `WS_LIST::Init`/`SET_RECT`, NULL `m_api` и т.п.). При отказе `operator new` в `WS_LIST::Init` asm разыменовывает NULL vtable.
- **Доказательство:** `ref/rea/ida/XWINDOWS/asm/10003CB0.asm:79-91`: `call dword ptr [eax+4]` (`Init`), `0x10003D6C mov eax,esi` — результат не тестируется; `100021B0.asm:80-90`: при NULL `new` ветка `0x100022AA xor eax,eax`, затем `0x100022B2 mov edx,[eax]` — NULL-разыменование; `Init` вызывается без проверки. В bug-log нет.
- **Действие:** занести в `docs/original-engine-bugs.md` (XWINDOWS, `0x10003CB0`/`0x100021B0`, эффект NULL-deref/невалидные виджеты при отказе инициализации/аллокации), поведение сохранить.

#### M5 — WS_BACKGROUND: `m_flags` не инициализируется до `MSG_XWINDOWS_SET_FLAGS`
- **Модуль:** `WS_BACKGROUND`
- **Файлы:** `sd1_source/WS_BACKGROUND/WS_BACKGROUND.cpp:8-127` (`CreateEntity` 8-27 и `Init` 29-127), чтение `202-218` (`Realize`)
- **Суть:** ни `CreateEntity`, ни `Init` не пишут `m_flags` (+0xA04); `Realize` читает биты `m_flags & 1/2/4` и вызывает `DrawBorders`/`DrawFrame`/`DrawQuads`. До прихода `SET_FLAGS` поведение зависит от мусора heap (в т.ч. отрисовка случайных пассов по частично инициализированным `m_face3.x/y`, которые заполняются только в `QuadBand`).
- **Доказательство:** `ref/rea/ida/WS_BACKGROUND/asm/10001080.asm` (CreateEntity) и `10001160.asm` (Init) — нет store в `+0A04h` (есть только `+0A00`, `+0A08`, `+0A14`, `+9FCh`, `+94..+9C`, `+0C`, `+1C`); чтение `+0A04h` в `100016a0.asm` (`Realize`). В `docs/original-engine-bugs.md` по WS_BACKGROUND есть только #111; дефекта `m_flags` нет.
- **Действие:** добавить запись в original-engine-bugs (WS_BACKGROUND, `0x10001080`/`0x10001160`/`0x100016a0`, `WS_BACKGROUND.cpp:8-127,202-218`), поведение сохранить.

#### M6 — WS_BUTTON: destructor после неуспешного `Init` читает неинициализированный `m_bg` и потенциально NULL `m_api`
- **Модуль:** `WS_BUTTON`
- **Файлы:** `sd1_source/WS_BUTTON/WS_BUTTON.h:18-23` (destructor: `if ((long)m_bg > 0) ... m_api ... MSG_ENGINE_DELETE_ENTITY`), `sd1_source/WS_BUTTON/WS_BUTTON.cpp:69-110` (`Init`)
- **Суть:** `Init` записывает `m_api` (+0x84) до проверок, но `m_bg` (+0x10EC) — только в конце успешного пути (строка 100). При ранних отказах (`!api`, `!m_service`, `!g_widget`) `m_bg` остаётся мусором; engine удаляет сущность при `Init==0` и вызывает destructor: при `m_bg > 0` идёт вызов через `m_api` (для `api==NULL` — NULL-deref; для `GetService==NULL` — отправка delete сущности с мусорным id).
- **Доказательство:** `ref/rea/ida/WS_BUTTON/asm/100011A0.asm:8-19`: `0x100011A3 mov ecx,[esi+10ECh]`, `0x100011B3 mov eax,[esi+84h]`, `0x100011C3 call [edx+0B4h]` без инициализации/проверки; `100011F0.asm`: ранние `retn 4` при `0x100011FD` (`!api`), `0x10001226` (`!service`), `0x100012A6` (`!g_widget`) до единственного store `m_bg` `0x100012E2`. В bug-log только #235/#236.
- **Действие:** добавить запись в `docs/original-engine-bugs.md` (WS_BUTTON, `0x100011A0`/`0x100011F0`, `WS_BUTTON.h:18-23`, `WS_BUTTON.cpp:69-110`), поведение сохранить.

#### M7 — WS_BUTTON: `ProcessMessage(SET_TEXT)` принимает отрицательную длину (не покрыто #111/#235)
- **Модуль:** `WS_BUTTON`
- **Файл:** `sd1_source/WS_BUTTON/WS_BUTTON.cpp:355-364` (`if (length >= (long)sizeof(text)) length = sizeof(text)-1; ... memcpy(text, cursor.PeekText(), length);`)
- **Суть:** та же схема signed upper-bound-only, что в #111: отрицательная `long length` проходит проверку и даёт огромный `size_t` в `memcpy` в стековый `text[UI_WIDGET_TEXT_CAPACITY]` (переполнение стека/чтение за payload).
- **Доказательство:** `ref/rea/ida/WS_BUTTON/asm/10001720.asm:109-126`: case `0x388` `cmp edx,104h` / `jl` (signed, без `<0`), `mov edx,103h`, `rep stosd`, `rep movsd/movsb` с `ecx=edx`. Запись #235 в `docs/original-engine-bugs.md:2760-2765` описывает только `SET_STRING` и ошибочно противопоставляет ему «Only SET_TEXT clamps», не отмечая отрицательную длину; запись #111 WS_BUTTON не перечисляет.
- **Действие:** дополнить #111 и/или #235 (WS_BUTTON, `0x10001720` case 0x388), поведение сохранить.

#### M8 — WS_EDITSTRING: destructor после неуспешного `Init` читает неинициализированный `m_bg` и NULL `m_api`
- **Модуль:** `WS_EDITSTRING`
- **Файлы:** `sd1_source/WS_EDITSTRING/WS_EDITSTRING.h:19-23`, `sd1_source/WS_EDITSTRING/WS_EDITSTRING.cpp:25-75` (`Init`)
- **Суть:** destructor читает `m_bg` (+0x10F8) и при `m_bg > 0` вызывает `m_api` (+0x84) vtable `+0xB4`; `Init` записывает `m_api` до проверок, а `m_bg` — только строкой 64 после проверки `m_service`. При `!api`/`!m_service` engine удаляет сущность -> destructor читает мусорный `m_bg`, затем NULL/валидный `m_api` (NULL-deref либо delete с мусорным id).
- **Доказательство:** `ref/rea/ida/WS_EDITSTRING/asm/10001120.asm:8-19`: `0x10001123 mov ecx,[esi+10F8h]`, `0x10001133 mov eax,[esi+84h]`, `0x10001143 call [edx+0B4h]`; `10001170.asm`: ранние `retn 4` при `0x10001183` (`!api`) и `0x100011AC` (`!service`) до единственного store `m_bg` `0x1000128B`. В bug-log #201–#204 этого нет.
- **Действие:** добавить запись original-engine-bugs (WS_EDITSTRING, `0x10001120`/`0x10001170`), поведение сохранить.

#### M9 — WS_EDITSTRING: `Init` не инициализирует `m_rect`, `m_clip`, `m_caretOn`; `Layout` публикует неинициализированный `m_clip`
- **Модуль:** `WS_EDITSTRING`
- **Файлы:** `sd1_source/WS_EDITSTRING/WS_EDITSTRING.cpp:25-75` (`Init`), `151-177` (`Layout`: читает `m_rect.top/left`, пишет только `bottom/right`, отправляет весь `RECT_F m_clip` через `MSG_XWINDOWS_SET_RECT`), `200-205` (`SET_FLAGS` вызывает `Layout`), `221-237` (`SET_TEXT` вызывает `Layout`), `126` (`Realize`: `long blink = m_caretOn;`)
- **Суть:** ни ctor, ни `Init`, ни `CreateEntity` не пишут `m_rect` (+0x10E0..+0x10EF), `m_clip` (+0x10B4..+0x10C3), `m_caretOn` (+0x10A0). `SET_FLAGS`/`SET_TEXT`, пришедшие до `SET_RECT`, вызывают `Layout`, который читает неинициализированные `m_rect.top/left`, вычисляет `m_clip.bottom/right` и отправляет 16-байтный `m_clip`, включая мусорные `top/left`, в фоновый виджет; `Realize` формально читает неинициализированный `m_caretOn` (наблюдаемо маскируется `m_editActive==0`, но UB).
- **Доказательство:** `ref/rea/ida/WS_EDITSTRING/asm/10001170.asm` — store-ы Init: `+0Ch,+8Ch,+84h,+88h,+1094h,+1098h,+109Ch,+10A4h,+10A8h,+10ACh,+10B0h,+10C4h,+10C8h,+10CCh,+10D0h,+10D4h,+10D8h,+10DCh,+10F0h,+10F8h,+10FCh` (чтение `m_type` `+28h`) — отсутствуют `+10A0h`, диапазон `+10B4h..+10C3h`, `+10E0h..+10EFh`; `10001090.asm` CreateEntity пишет только vptr, `+10DCh`, `+10F4h`; `100015A0.asm` (`Layout`) и `100016D0.asm` (`ProcessMessage`) — 100% совпадение с ref. В bug-log #201–#204 этого нет.
- **Действие:** добавить запись original-engine-bugs (WS_EDITSTRING, `0x10001170`/`0x100015A0`, `WS_EDITSTRING.cpp:25-75,151-177,200-237`), поведение сохранить.

#### M10 — WSPOPUP: IDF Open/LoadIndex/Close — утечки handle/памяти, dangling `m_keys`, `CloseHandle(-1)`
- **Модуль:** `WSPOPUP`
- **Файлы:** `sd1_source/WSPOPUP/d_idf.cpp:26-79` (`~IDF`/`Close`/`Open`), `81-106` (`LoadIndex`)
- **Суть:** (a) `Open` при неудачном `ReadFile` (строки 66-67) делает `goto fail; return 0` без `CloseHandle`; при отказе `LoadIndex` (строки 68-69) возвращает 0 без закрытия handle; (b) `LoadIndex` освобождает старые `m_offsets`/`m_keys` (83-86), но не обнуляет их перед `malloc`; при отказе первого `malloc` (88-90) возвращает 0, оставив `m_keys` висячим указателем на освобождённую память -> `Close`/`~IDF` делает повторный `free(m_keys)` (double-free); (c) `Open` сохраняет `INVALID_HANDLE_VALUE` (-1) в `m_hFile` и при отказе возвращает 0, не очистив поле; `Close`/`~IDF` проверяют `if (m_hFile)` (истинно для -1) и вызывают `CloseHandle(-1)`. В `WSPOPUP::ProcessMessage` локальный `IDF idfFile` (строка 304) при отсутствии/битом `wspopup.idf` проходит этот путь на каждом сообщении.
- **Доказательство:** `ref/rea/ida/WSPOPUP/asm/10001600.asm:17-26` (`CreateFileA`, `cmp eax,-1`, `mov [ebx+221A0h],eax`, `jnz`), `0x10001640-0x10001666` (ReadFile fail -> `xor eax,eax; retn 4` без Close), `0x10001669-0x10001676` (LoadIndex fail -> `retn 4` без Close/free); `100016D0.asm:10-14` (`mov eax,[esi+221A0h]; cmp eax,0; jz; call CloseHandle` — -1 проходит); `10001730.asm:8-39` (free без обнуления, `malloc`, ранний `retn` без Close). В `docs/original-engine-bugs.md` IDF-записи есть для ENGINE (#81), twn_fontoms (#200), SQUAD_CONTROL (#222), NAVIGATOR (#344), FANTOMS (#373), CANNON (#170), но не для WSPOPUP.
- **Действие:** добавить запись (или записи) original-engine-bugs для WSPOPUP IDF (`0x10001600`/`0x100016D0`/`0x10001730`), поведение сохранить.

#### M11 — WSPOPUP: IDF `LoadRecord` принимает отрицательный индекс и не обновляет `m_currentRecord` на cache hit
- **Модуль:** `WSPOPUP`
- **Файл:** `sd1_source/WSPOPUP/d_idf.cpp:108-152` (строки 112-115: только `if (recordIndex >= m_recordCount)`, нет `< 0`; строки 117-128 cache hit возвращает 1 без записи `m_currentRecord`)
- **Суть:** отрицательный `recordIndex` проходит signed-сравнение, затем `m_offsets[recordIndex]` читается с OOB-адресом (потенциальный AV/garbage offset в `SetFilePointer`); при попадании в 32-записный кэш `LoadRecord` не обновляет `m_currentRecord`, оставляя предыдущее значение (в самом WSPOPUP `m_currentRecord` не читается, но это тот же IDF-дефект, что уже записан для NAVIGATOR #344).
- **Доказательство:** `ref/rea/ida/WSPOPUP/asm/10001800.asm:22-25` (`cmp esi,eax; jl loc_10001830` — только верхняя граница, signed; при отрицательном идёт `0x1000186c mov eax,[edi+esi*4]`), cache-hit `0x100018a3..0x100018e7` копирует поля и возвращает 1, не записывая `[ebx+221A4h]` (`m_currentRecord` пишется только на дисковом пути `0x1000192e`). В `docs/original-engine-bugs.md` записи для WSPOPUP нет.
- **Действие:** добавить запись original-engine-bugs (WSPOPUP, `0x10001800`, `d_idf.cpp:108-152`), поведение сохранить.

#### M12 — WSPOPUP: `Draw` разыменовывает unchecked результат `GetCamera(0)`
- **Модуль:** `WSPOPUP`
- **Файлы:** `sd1_source/WSPOPUP/e_wspopup.cpp:125` (`ENGINE_CAMERA_RECORD *cameraView = (ENGINE_CAMERA_RECORD *)m_api->GetCamera(0);`), `139` (`m_api->SetFontCacheClipRect(&cameraView->m_rect);`)
- **Суть:** результат `GetCamera(0)` не проверяется на NULL; `Draw` вызывается из `Realize` при `m_ready` и разыменовывает `cameraView->m_rect` (+0x30). При отсутствии активной камеры — NULL-deref.
- **Доказательство:** `ref/rea/ida/WSPOPUP/asm/10002000.asm:10-14` (`push 0; ... call dword ptr [eax+12Ch]; mov edi,eax` — без `test`), `0x100020dd add edi,30h`, `0x100020e3 call [eax+58h]` (SetFontCacheClipRect) с указателем `edi`; вызов из `Realize` `10002430.asm` (100% row). В `docs/original-engine-bugs.md` по WSPOPUP только #111/#262–#264.
- **Действие:** добавить запись original-engine-bugs (WSPOPUP, `0x10002000`, `e_wspopup.cpp:125-139`), поведение сохранить.

#### M13 — WSPOPUP: `WSPOPUP2::Init` игнорирует результат `InitResources()`
- **Модуль:** `WSPOPUP`
- **Файл:** `sd1_source/WSPOPUP/f_wspopup2.cpp:19,37` (`InitResources();` без проверки, затем `return 1;`)
- **Суть:** при отказе `InitResources` (например, NULL `new WSPOPUP_FONT` или ранний возврат 0) `WSPOPUP2::Init` всё равно докладывает успех; сущность остаётся живой с неинициализированными `m_flags`/`m_ready`/`m_rect` (в `WSPOPUP` ctor их нет, их пишет только `InitResources` после успешной ветки). В отличие от `WSPOPUP::Init` (`e_wspopup.cpp:101-102`), здесь возврат проигнорирован.
- **Доказательство:** `ref/rea/ida/WSPOPUP/asm/100028E0.asm`: `0x1000294D call sub_10001CA0` (`InitResources`), далее нет `test eax,eax`/ветвления, в конце `0x100029C3 mov eax,1`; в bug-log отсутствует.
- **Действие:** добавить запись original-engine-bugs (WSPOPUP, `0x100028E0`, `f_wspopup2.cpp:19-37`), поведение сохранить.

### MINOR

#### m1 — Аннотации: отсутствует `LIBRARY`-маркер `__DllMainCRTStartup@12` в WS_BACKGROUND и WS_BUTTON
- **Модули:** `WS_BACKGROUND`, `WS_BUTTON`
- **Файлы:** `reccmp/annotations/WS_BACKGROUND.cpp` (нет маркера `0x10002400`), `reccmp/annotations/WS_BUTTON.cpp` (нет маркера `0x10001d06`)
- **Суть:** acceptance/plan rule 9 требует, чтобы каждая реальная функция имела `FUNCTION`/`LIBRARY`/`STUB` маркер; в этих двух модулях startup-функция auto-matched (есть в canonical/full отчётах с matching 1.0, `function_count` 19/16), но не размечена `LIBRARY`. Это осознанно описано в `notes/ws_background.md:72-74` («auto-matched (no marker) and therefore counts») и упомянуто в `notes/ws_button.md:96-97`, но противоречит правилу маркеров (и отличается от XWINDOWS/WSPOPUP/WS_EDITSTRING, где startup размечен `LIBRARY`).
- **Доказательство:** `reports/reccmp/WS_BACKGROUND.json` и `WS_BUTTON.json` содержат row `0x10002400` / `0x10001d06` `__DllMainCRTStartup@12` (1.0) при `annotations` без соответствующего маркера; `ref_inventory` in-memory: WS_BACKGROUND 18 module bodies / 29 markers, WS_BUTTON 15/25; `docs/decompilation-review.md:38` (A: все реальные функции имеют маркеры).
- **Действие:** добавить `LIBRARY` маркер на `0x10002400`/`0x10001d06` (после пересборки `function_count` станет 18/15 без изменения Accuracy всех строк), либо явно зафиксировать исключение в `plan.md`/notes. Пересборка в этом ревью не выполнялась.

#### m2 — Drift notes и ссылок `docs/original-engine-bugs.md`
- **Модули:** все пять + `docs/original-engine-bugs.md`
- **Суть/доказательство:**
  - `notes/xwindows.md`: строка 7 «datacmp 0 issues (3 variables)» vs live 2 variables (`datacmp` 2 / `style-rules-audit §8.26` 2); строки 31-32 «167 bodies, 34 module / 127 library / 6 unknown» vs live in-memory `ref_inventory`: 165 / 34 / 127 / 4 unknown; строки 19-20 `.text 0x77a2` vs `style-rules-audit.md:2085` и notes:286 `0x77b2`. Остальные метрики/строки совпадают.
  - `notes/wspopup.md`: строки 5, 15, 42 — «44 variables / 44 GLOBAL / 1 STRING» vs live annotations и `datacmp`: 15 GLOBAL, 30 STRING, 15 variables (`style-rules-audit.md:3599`); строка 36 «marked: 56» vs live 57 (39 FUNCTION + 18 LIBRARY).
  - `notes/ws_editstring.md`: строки 3-4 «17 module functions plus the two RECT_F helpers» (итого 19) vs report 18/18 (16 module + 2 RECT_F); строка 29 «146 bodies, 8 module / 127 library / 11 unknown» vs live 144 / 8 / 127 / 9; таблица: строка 41 наш символ `0x100010e0` `?ProcessMessage@Entity@@UAEKPAUMESSAGE@@@Z` vs аннотация `?LoadState@Entity@@UAEKK@Z`, строка 46 `0x100012d0` `?Execute@WS_EDITSTRING@@UAEKK@Z` vs аннотация `?Execute@WS_EDITSTRING@@UAEJK@Z`.
  - `notes/ws_button.md`: строка 36 символ `??_GWS_BUTTON@@UAEPAXI@Z` vs аннотация `??_EWS_BUTTON@@UAEPAXI@Z`; строка 31 `0x10001140` «unlisted (perfect LIBRARY-style row)» — в текущем отчёте это row 1.0 `Entity::Init` (FUNCTION-маркер).
  - `notes/ws_background.md`: метрики 97.65/55.26/5 vars/2 vtables совпадают; исторические разделы оставлены как есть (допустимо для notes).
  - `docs/original-engine-bugs.md` устаревшие ссылки на строки после style-правок: #225 `d_manager.cpp:191-203`/line 203 -> реально `193-205` (строка 205), `d_manager.cpp:8` для `g_windowName` -> строка 10; #226 `d_manager.cpp:80` -> строка 82; #235 `WS_BUTTON.cpp:325-332` -> `326-333`, `WS_BUTTON.h:37` -> `39`; #236 `WS_BUTTON.cpp:68-109,152-167` -> `69-110,153-184`, `WS_BUTTON.h:50` -> `52`, `:44` -> `46`; #262 `WSPOPUP.h:57-66,105` -> destructor `64-71`, `m_fontObj` `110`; #264 `g_font.cpp:23-60` -> `25-62`, `WSPOPUP.h:34-52` -> `34-56`; #201 `135-138,291-306` -> `136-139,294-307`; #202 `249-261` -> `250-263`; #203 `191-197,347-366` -> `192-198,348-367`; #204 `150-162` (line 161) -> line 162 и Init line 61 -> 62; #111 `WSPOPUP.h:93` -> `98`.
- **Действие:** обновить notes/ссылки без изменения кода; при добавлении M1–M13 сразу указывать актуальные строки.

#### m3 — Стиль: локальные fixed-array extents и offset-имена вне named-констант (`likely_exempt` не покрыт §8)
- **Модули:** `WS_EDITSTRING`, `XWINDOWS`, `WS_BACKGROUND`, `WSPOPUP`, `WS_BUTTON`
- **Файлы/строки:** `sd1_source/WS_EDITSTRING/WS_EDITSTRING.cpp:136,294` (`char visibleText[0x200];` дважды); `sd1_source/XWINDOWS/b_background.cpp:246`, `sd1_source/XWINDOWS/c_list.cpp:44,314`, `sd1_source/WS_BACKGROUND/WS_BACKGROUND.cpp:259`, `sd1_source/WSPOPUP/e_wspopup.cpp:84` (`long size[2]`/`long screenSize[2]` — 5 мест); offset-имена полей `m_10C0`/`m_10E4` (`WS_BUTTON.h:47,53`), `m_unused25C` (`XWINDOWS.h:71`), `m_unknown88C` (`XWINDOWS.h:108`), `m_unused08` (`WS_BUTTON.h:34`, `WS_EDITSTRING.h:37`).
- **Суть:** AGENTS rule 8 требует для fixed-size array extent именованную capacity-константу в decimal (исключение scanner `local_scratch_array` — эвристика, не одобренное исключение); для `m_size[2]` в `WS_EDITSTRING.h:11,73` константа `WS_EDITSTRING_SCREEN_SIZE_COMPONENT_COUNT 2` уже введена (§8.60), но `visibleText[0x200]` и `long size[2]` в остальных местах остались литеральными/hex. Rule 6 разрешает только семантические имена или `unk_*`-плейсхолдеры; `m_10C0`/`m_10E4`/`m_unused25C`/`m_unknown88C` — offset/служебные имена, не `unk_*`. Scanner даёт `candidate=0` (классифицирует как `local_scratch_array`/`loop`/`allowed_unk`), поэтому §8.26/8.27/8.50/8.60/8.69 не перечисляют эти места как retained exceptions.
- **Действие:** вынести `WS_EDITSTRING_VISIBLE_TEXT_CAPACITY 512` (значение 0x200, либо сохранить форму, если иначе ломается codegen — проверить пересборкой), `UI_SCREEN_SIZE_COMPONENT_COUNT 2` для `GetScreenSize`-локалов; переименовать offset-поля в `unk_*` (или задокументировать как исключение в style-audit §8). Изменение кода не выполнялось.

### NOTE

#### N1 — Ненулевой `gap-unexplained`/`unclassified` — это доказанные байты switch-таблиц, не тела
- **Модули:** `XWINDOWS`, `WS_EDITSTRING` (и `WS_BACKGROUND` documented-unannotated)
- **Суть/доказательство:** `blindspots`: XWINDOWS `gap-unexplained: 3 (1 non-padding)`, WS_EDITSTRING `2 (2 non-padding)`; `structure_audit` в модульных диапазонах даёт `unclassified` XWINDOWS `0x1000189b` (1 B), `0x10002d45` (3 B); WS_BACKGROUND `0x1000193b` (1 B); WS_EDITSTRING `0x10001acf` (1 B), padding `0x10001ab5` (3 B), `0x10001ed9` (3 B). Все эти байты — хвосты/выравнивание jump/index-таблиц (XWINDOWS: jump `0x10001878` 9 dword до `0x1000189c`, index `0x1000189c`; jump `0x10002d24` 9 dword до `0x10002d48`; WS_BACKGROUND: jump `0x10001914` 12 dword до `0x10001944`; WS_EDITSTRING: jump `0x10001ab8`/index `0x10001ad0`, jump `0x10001edc`/index `0x10001f00`), что совпадает с `notes/xwindows.md:239-244`, `notes/ws_background.md:257-263`, `notes/ws_editstring.md:150-155`. `structure_only_strong` пуст, `code_span_starts` только в CRT-регионе; сильных пропущенных тел нет. Формально §2 критерия A говорит `gap-unexplained: 0`, но AGENTS разрешает документированные не-кодовые кандидаты.
- **Действие:** выполнено в AUDIT-GAPS-P0 — байты классифицированы (jump/index/padding + annotated body), старты gap-ов `0x10002d21`/`0x10001ab5`/`0x10001ed9` и таблицы внесены в comment каталогов и notes с evidence; после правки live `blindspots`: XWINDOWS `2 (0 non-padding)`, WS_EDITSTRING `0 (0)`. Оставшиеся XWINDOWS-rows — только alignment padding перед известными стартами (`0x10001876`, `0x10002161`), не missing body; формулировку критерия A для padding-rows при желании уточнить у координатора.

#### N2 — `likely_exempt` goto в §8 не отмечены как retained
- **Модули:** `XWINDOWS`, `WSPOPUP`, `WS_BUTTON`
- **Суть:** scanner помечает `goto done` (`c_list.cpp:456,538,588`; `WS_BUTTON.cpp:324,353,373,377`), `goto found` (`d_manager.cpp:98,105`), `goto fail` (`d_idf.cpp:62,67,77`) как `goto_cleanup` `likely_exempt`. Notes объясняют необходимость (`notes/xwindows.md:119-121`, `notes/ws_button.md:481-486`, `notes/wspopup.md:168-173`), но §8.26/8.50/8.69 не перечисляют их среди retained exceptions. Это не `candidate` и не нарушение логики; формально rule 5 допускает только cleanup/error-exit goto, а `goto done` — shared-return epilogue. Рекомендуется зафиксировать формулировку/исключение в §8, чтобы не было расхождения «Retained exceptions: none» с фактическим кодом.
- **Действие:** документарное уточнение; код не менять.

#### N3 — WSPOPUP: деление на `m_timePos`/`m_timeNeg` без проверки нуля (подтверждённый путь, нет доказанного stock-триггера)
- **Модуль:** `WSPOPUP`
- **Файл:** `sd1_source/WSPOPUP/e_wspopup.cpp:198-216` (`UIntToFloat(m_timePos)` / `UIntToFloat(m_timeNeg)` как делитель в `UpdateScroll`), значения из `MSG_WSPOPUP_SET_SCROLL` строки 399-405.
- **Доказательство:** `ref/rea/ida/WSPOPUP/asm/100022D0.asm` — четыре `fdiv` (`0x10002321`, `0x10002337`, `0x100023A6`, `0x100023BC`) без zero-check; `m_timePos/m_timeNeg` не инициализируются ctor (asm `10001BE0.asm`), но `UpdateScroll` достигает деления только после `SetScroll` (`m_scrollState != 0`), а `SetScroll` требует `m_scrollMode >= 0` (ставится `SET_SCROLL`, который пишет оба времени). При нулевых значениях из сообщения — деление на ноль/NaN. В `docs/original-engine-bugs.md` не занесено; не доказано, что stock-сообщения могут передавать 0.
- **Действие:** решение координатора: занести как original-engine-bug (по аналогии с #234 WS_SLIDER) или оставить как несрабатывающий на stock-данных латентный дефект.

#### N4 — WS_BUTTON: NULL `g_widget` в `SetText`/`Realize` при флагах `0x80|4` (формально достижимо только после отказа Init)
- **Модуль:** `WS_BUTTON`
- **Файлы:** `sd1_source/WS_BUTTON/WS_BUTTON.cpp:116-133` (ветка `flags & 4` разыменовывает `widget`/`g_widget` без проверки после `if (widget)`), `206-226` (`box.bottom` использует `g_widget->m_fontHeight` в состоянии 1/2 без проверки).
- **Доказательство:** `ref/rea/ida/WS_BUTTON/asm/100015F0.asm:12-32` (`ecx=[g_widget]`; при нуле после `test ecx` ветка `0x1000163C test al,4` всё равно делает `0x10001640 mov ecx,[ecx+1314h]` — NULL-deref). При штатном запуске `Init` возвращает 0 при NULL `g_widget`, и engine удаляет сущность (`g09_layer.cpp:636-639`), поэтому в обычном дереве путь не наблюдался. Вынесено в подозрения, не в подтверждённые находки.

## 3. Проверено и чисто

- **Метрики/приёмка:** `XWINDOWS`, `WS_BACKGROUND`, `WS_EDITSTRING` — `Implemented == function_count`; `WSPOPUP`, `WS_BUTTON` — 100% все строки; все `datacmp` 0 issues; `verexp` пуст; все vtable 100%; `datacmp`/`verexp`/`vtable` перепроверены live.
- **Ниже 100% строки:** все 4 строки разобраны в notes и проверены по diff/ref asm: `WS_BACKGROUND::QuadBand` (обе копии — 53.10% XWINDOWS и 55.26% WS_BACKGROUND) — все 8 band-веток, три блока `Faces`, `RECT_F::Offset`/`_floor` вызовы и tail-записи присутствуют, различие в frame/stack slot/регистрах (xwindows `0x10001B40.asm`/`ws_background 0x10001BF0.asm`); `XWINDOWS::ProcessMessage(uchar*)` 86.89% — все 3 case (`0x0C`,`0x13`,`0x21`), default forwarding, `CreateWidget`/`CreateEntity`, `-1` возвраты, `while/goto found` и `strcpy` present, отличия только register/stack schedule (`10003980.asm`); `WS_EDITSTRING::Realize` 98.33% — только 4 строки загрузки/окраски `m_caretOn`/`m_editActive` вокруг blink, логика и все вызовы совпадают (`100012F0.asm`); в исходнике оставлена чистая форма без idempotent duplicate-store хака (как и требует `notes/ws_editstring.md:140-146`).
- **Жёсткие правила:** все 22 исходных/заголовочных файла пяти модулей — ASCII, CRLF, без комментариев, без `__FILE__`/`__LINE__`, без `__asm`/intrinsics (в этих модулях approved-asm not needed), без byte patches; `reinterpret_cast`/stacked cast chains/dummy/volatile/raw pointer arithmetic не найдены; `style_rules_scan --include-exempt` candidate=0 во всех пяти; единственный `reinterpret`-подобный поиск не дал находок.
- **Аннотации:** 5 файлов прочитаны; маркеры/данные совпадают с отчётами: XWINDOWS 38 FUNCTION/11 LIBRARY/2 GLOBAL/19 STRING/4 VTABLE; WSPOPUP 39/18/15/30/4; WS_BACKGROUND 18/11/5/6/2; WS_BUTTON 15/10/3/8/2; WS_EDITSTRING 18/12/2/11/2; `annotations_lint --strict` clean; выборочно сверены PDB publics для folded/ICF имён (`?f2@Entity`, `?ProcessMessage@Entity`, `??_GWSPOPUP2`/`??_EWSPOPUP2`, `??_EWS_BUTTON`, `?LoadState@Entity`, `??_GWS_EDITSTRING` и др.) — символы присутствуют в наших analysis PDB; обоснованность WSPOPUP `m_unk_tail[0xC04]` (§8.69) проверена по размеру: `0x140 + 195*0xD0C + 0xC04 = 0x9FD68` (offset `m_count`), это реальный layout placeholder.
- **Отчёты/актуальность:** source-сниппеты 4 строк ниже 100% совпадают с текущим деревом; mtime отчётов (16:03–16:51) позже всех изменённых исходников (не позднее 16:38); HEAD-коммит после отчётов меняет только `docs/style-rules-audit.md` и `notes/nsea.md`, исходники/аннотации пяти модулей не затронуты. Отдельные сборки не требовались.
- **Style-audit §8 по своим модулям:** §8.26/8.27/8.50/8.60/8.69 — переименования `areaWidth`/`fontSpan`/render-state locals в DrawQuads сохраняют C1XX bucket и подтверждаются 100% строками `Faces`/`DrawQuads`; `Faces(dword,float)` форма доказана `notes` (VC6 spill без frame); `WS_BUTTON_TEXT_CAPACITY 4096` и `WS_EDITSTRING_SCREEN_SIZE_COMPONENT_COUNT 2`/`TEXT_WIDTH_PADDING 18` соответствуют asm (`0x10001655 add eax,12h` для padding); `m_unk_tail[0xC04]` обоснован.

## 4. Покрытие и ограничения

- **Прочитано полностью:** 22 исходных/заголовочных файла пяти модулей (~3900 строк): XWINDOWS (5 файлов: `a_rect.cpp`, `b_background.cpp`, `c_list.cpp`, `d_manager.cpp`, `XWINDOWS.h`), WSPOPUP (8: `a_rect_f.cpp`, `b_panel.cpp`, `c_path.cpp`, `d_idf.cpp`, `e_wspopup.cpp`, `f_wspopup2.cpp`, `g_font.cpp`, `WSPOPUP.h`), WS_BACKGROUND (3), WS_BUTTON (3), WS_EDITSTRING (3). Прочитаны все 5 annotation-файлов, `notes/` пяти модулей, `docs/style-rules-audit.md` §§8.26/8.27/8.50/8.60/8.69/§9, записи `docs/original-engine-bugs.md` по пяти модулям (и IDF/соседние записи), `plan.md`, `AGENTS.md`, `docs/INDEX.md`, `docs/unmarked-debt.md`.
- **Ref asm:** полностью/частично просмотрено ~24 файла: все 4 строки ниже 100% (`XWINDOWS/10001B40`, `XWINDOWS/10003980`, `WS_BACKGROUND/10001BF0`, `WS_EDITSTRING/100012F0`); выборочно/по ключевым местам `XWINDOWS` `100016B0`, `10002840` (часть), `10003C10`, `10003CB0`, `10001080`, `10001130`, `10002130`, `100021B0`; `WSPOPUP` `10001BE0`, `10001B70`, `10001600`, `100016D0`, `10001730`, `10001800`, `10002560`, `10002000` (начало), `100022D0` (fdiv), `100028E0` (calls), `100029D0`, `10002AC0`; `WS_BACKGROUND` `10001080`/`10001160` (stores), `10001BF0` (начало + calls); `WS_BUTTON` `100011A0`, `100011F0`, `10001330`, `10001720`, `100015F0` (начало); `WS_EDITSTRING` `10001170`, `10001120`, `10001090`. Для 100%-строк семантика принимается по доказанному reccmp-совпадению (источник компилируется в ту же функцию) плюс выборочный разбор ключевых тел.
- **Не проверялось/ограничения:** полный поинструкционный diff каждой 100%-строки не пересматривался (полагался на reccmp 100% и выборочные asm); HTML-отчёты и `reports/reccmp/index.html` не открывались (проверены JSON + timestamps/snippets); `docs/TOOLS.md` не читался (не требовался); PotC 1.03 не использовался; пересборка/повторный `reccmp --nolib`/`build_debug_vc6` не запускались (запрещено ограничениями ревью); `ref_inventory` не запускался как CLI (чтобы не перезаписать `reports/inventory/<T>.json`), проверка каталога выполнена in-memory. `COMMON_H/ws_background_types.h`, `entity.h`, `message.h`, `messages.h`, `entity_base.h` прочитаны частично/полностью по необходимости.

## 5. Открытые вопросы

1. **Формат bug-log для M1–M13:** оформлять новыми записями `original-engine-bugs.md` или расширять существующие #111/#235/#344? Для WSPOPUP `LoadRecord` cache-hit поле `m_currentRecord` внутри модуля не читается — включать в запись (как #344 NAVIGATOR) или ограничиться отрицательным индексом/утечками? Для WSPOPUP `UpdateScroll` (N3) — подтверждать ли оригинальный баг-лог или оставить латентным дефектом без stock-триггера?
2. **Unmarked startup (m1):** считать ли `__DllMainCRTStartup@12` в WS_BACKGROUND/WS_BUTTON обязательным `LIBRARY`-маркером (правило plan 9 / §2 A) или официально закрепить auto-match исключение (как сейчас в notes)? Если добавить маркер, canonical `function_count` станет 18/15, Accuracy строк не изменится; требуется пересборка/обновление отчётов вне этого read-only ревью.
3. **Документированные `unclassified`/`gap-unexplained` (N1):** подтвердить, что байты хвостов switch-таблиц в XWINDOWS/WS_EDITSTRING/WS_BACKGROUND считаются допустимыми по AGENTS (запись в notes с evidence), несмотря на формальную формулировку `gap-unexplained: 0` в §2 A. **Решено в AUDIT-GAPS-P0:** старты gap-ов и таблицы внесены в comments каталогов и `notes/xwindows.md`/`notes/ws_editstring.md`; live `blindspots`: XWINDOWS `2 (0 non-padding)`, WS_EDITSTRING `0 (0)`; пропущенных тел нет, оставшиеся XWINDOWS-rows — padding перед известными стартами.
4. **Style-аудит §8 (N2/m3):** включить ли `visibleText[0x200]`, `long size[2]`, offset-поля `m_10C0`/`m_10E4`/`m_unused25C`/`m_unknown88C` и `likely_exempt` goto в retained exceptions §8 или исправить в отдельной команде с пересборкой и проверкой строк.
