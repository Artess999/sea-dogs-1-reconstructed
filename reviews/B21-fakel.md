# Ревью декомпиляции — пачка B21-fakel

- **Дата:** 2027-01-01
- **SHA HEAD:** `901cec5fb5e5c0b6683d63331b333452833a8763` (`docs: close AGENTS section 1-8 style audit`)
- **Состав пачки:** `Fakel`, `Fakel2`, `Fakels_Group`, `Fly`, `Fish`, `animal` (110 строк отчётов: 16 + 17 + 18 + 17 + 27 + 15; B21 из `docs/decompilation-review.md` §4)
- **Режим:** строго read-only. Отслеживаемые файлы, `sd1_source/`, `notes/`, `docs/`, `reports/reccmp/`, `reccmp/`, `tools/` и git-индекс не изменялись. В `git status --porcelain` только untracked `docs/decompilation-review.md` и `reviews/`.
  - Оговорка по инструментам: `ref_inventory.py --target Fakel --check-catalogue ...` был один раз запущен через CLI и перезаписал **git-игнорируемый** `reports/inventory/Fakel.json` (детерминированное содержимое по текущему `ref/rea`); для остальных пяти модулей проверка выполнена in-memory, без записи. См. «Покрытие и ограничения».

## 1. Итог по пачке

| Модуль | Accuracy / Progress | Implemented / function_count | Вердикт | Находки (B/M/m/N) | Кратко |
|---|---:|---:|---|---:|---|
| `Fakel` | **100.000000% / 100.000000%** | **16 / 16** | **CLOSED** (с MINOR-замечанием к notes) | 0 / 0 / 1 / 0 | 16/16 строк raw exact; 3/3 vtable 100%; datacmp 0/0; verexp пуст; PE-аудит и style scan чисты. MINOR: `notes/fakel.md` использует устаревшие имена `FAKEL_BASE`/`Set6`/`f4`/`Realize` и путает слоты `Realize`/`Execute`. |
| `Fakel2` | **100.000000% / 100.000000%** | **17 / 17** | **CLOSED** (с MINOR-замечанием к notes) | 0 / 0 / 1 / 0 | 17/17 строк raw exact; 3/3 vtable 100%; datacmp 0/0; verexp пуст; PE-аудит и style scan чисты. MINOR: устаревшие имена `FAKEL2_BASE`/`FIRE2_BASE`/`Set6`/`f4` в `notes/fakel2.md`. |
| `Fakels_Group` | **100.000000% / 100.000000%** | **18 / 18** | **FINDINGS** | 0 / 1 / 1 / 0 | 18/18 raw exact; 3/3 vtable; datacmp 0/0; verexp пуст; PE-аудит и style scan чисты. MAJOR: не занесены в `docs/original-engine-bugs.md` непроверенные `GetTrack`/`GetLight` в `ProcessMessage` и `Execute` (при том что поведение сохранено). MINOR: устаревшие имена в `notes/fakels_group.md`. |
| `Fly` | **100.000000% / 100.000000%** | **17 / 17** | **CLOSED** (с MINOR-замечаниями к notes/buglog) | 0 / 0 / 2 / 0 | 17/17 raw exact; 3/3 vtable; datacmp 0/0; verexp пуст; PE-аудит и style scan чисты; баги #216-#218 залогированы и сохранены. MINOR: устаревшие имена `FLY_BASE`/`Set6`/`f4` в `notes/fly.md`; сдвинуты ссылки на строки в #216-#218. |
| `Fish` | **100.000000% / 100.000000%** | **27 / 27** | **FINDINGS** | 0 / 1 / 1 / 0 | 27/27 raw exact; 4/4 vtable; datacmp 1 var/0 issues (`__pRawDllMain`); verexp пуст; PE-аудит и style scan чисты; #108/#109 сохранены. MAJOR: `FISH_GROUP::Init(x,z)` игнорирует аргументы позиции (ref asm не читает их), спавн групп вокруг origin вместо камеры — не в buglog/notes. MINOR: `notes/fish.md` путает слоты `Realize`/`Execute`/`f4` и неточно описывает разброс детей. |
| `animal` | **100.000000% / 100.000000%** | **15 / 15** | **CLOSED** (с MINOR-замечанием к notes) | 0 / 0 / 1 / 0 | 15/15 raw exact; 3/3 vtable; datacmp 0/0; verexp пуст; PE-аудит и style scan чисты; #277-#279 сохранены. MINOR: устаревшие `ANIMAL_BASE`/`FIRE2_BASE` и неверные folded-имена в `notes/animal.md`. |

**Итого по пачке:** **0 BLOCKER / 2 MAJOR / 7 MINOR / 1 NOTE** (NOTE — непроверенные подозрения).
Оба MAJOR — пропущенные записи о багах оригинального движка в `docs/original-engine-bugs.md`; исходники во всех случаях сохраняют поведение `ref/`, приёмка 100% выполнена.

## 2. Метрики из `reports/reccmp/*.json` и сверка с notes

Метрики сняты из канонических `reports/reccmp/<T>.json` (timestamp отчётов `2027-01-01 13:31-16:51`; mtime отчётов новее максимального mtime исходников по каждому модулю: Fakel/Fakel2/Fakels_Group/Fly `13:34` > `11:57`, Fish `16:51` > `16:38`, animal `13:34` > `12:23`). `reports/reccmp/index.html` обновлён `2027-01-01 16:51:26`, содержит все шесть строк с `data-nolib="100.0"`.

| Модуль | function_count | rows type=1 | Implemented | Accuracy = Progress | строк ниже 100% | vtable | datacmp (live) | verexp (live) |
|---|---:|---:|---:|---:|---|---|---|---|
| `Fakel` | 16 | 16 | 16/16 | **100.000000%** | 0 | 3/3 100% | 0 vars, 0 issues | пуст |
| `Fakel2` | 17 | 17 | 17/17 | **100.000000%** | 0 | 3/3 100% | 0 vars, 0 issues | пуст |
| `Fakels_Group` | 18 | 18 | 18/18 | **100.000000%** | 0 | 3/3 100% | 0 vars, 0 issues | пуст |
| `Fly` | 17 | 17 | 17/17 | **100.000000%** | 0 | 3/3 100% | 0 vars, 0 issues | пуст |
| `Fish` | 27 | 27 | 27/27 | **100.000000%** | 0 | 4/4 100% | 1 var, 0 issues (`__pRawDllMain` MATCH) | пуст |
| `animal` | 15 | 15 | 15/15 | **100.000000%** | 0 | 3/3 100% | 0 vars, 0 issues | пуст |

- Строк ниже 100% нет ни в одном модуле; все `matching == 1.0`, включая vtable-строки (всего 19 таблиц). Соответствие `Implemented == function_count` выполнено; `docs/unmarked-debt.md` — «Current debt: None».
- Live-проверки `reccmp-datacmp --all`, `reccmp-verexp`, `reccmp-vtable` (2027-01-01) совпали с notes по всем шести целям.
- `notes/<T>.md` по числам 100%/Implemented/vtable/datacmp в целом соответствуют отчётам; расхождения — в именах классов/слотов/старых `f4`/`Set6` и частично в описании поведения (см. MINOR-находки).

### Read-only проверки

| Модуль | style_rules_scan (`--include-exempt`) | blindspots | structure_audit | ref_inventory `--check-catalogue` |
|---|---|---|---|---|
| `Fakel` | candidate=0; likely=1 (`unk_158`, rule 6) | gap-unexplained 0; strong 0 | module range чист; code-span только CRT jump table `0x100051b1`; unexplained начинается с `0x100033f7` | 125 bodies, 16 module, 109 library, 0 unknown; module bodies 16, marked 22; missing нет (rc 0) |
| `Fakel2` | candidate=0; likely=4 (`i`, `pad_16D`, `unk_170/174`) | gap-unexplained 1 (0 non-padding); strong 0 | module range чист; code-span CRT `0x10005451`; unexplained с `0x10003697` | 125 bodies, 17 module, 108 library, 0 unknown; 17/21; rc 0 |
| `Fakels_Group` | candidate=0; likely=13 (i/x/y/z/tag/colour/textureName) | gap-unexplained 1 (0 non-padding); strong 0 | module range `0x10001000..0x1000181f` чист; code-span CRT `0x100055b1`; unexplained с `0x100037f7` | 127 bodies, 18 module, 109 library, 0 unknown; 18/26; rc 0 |
| `Fly` | candidate=0; likely=6 (x/y/z) | gap-unexplained 0; strong 0 | module range `0x10001000..0x100016a0` чист; code-span CRT `0x10005411`; unexplained с `0x10003657` | 126 bodies, 17 module, 109 library, 0 unknown; 17/23; rc 0 |
| `Fish` | candidate=0; likely=18 (координаты/индексы/`pad_*`/local matrix) | gap-unexplained 2 (0 non-padding); strong 0; 1 outside-IDA weak | unexplained с `0x100034a7`; code-span CRT `0x10005ab1` | 136 bodies, 24 module, 110 library, 2 unknown (`0x10001030`, `0x10001810` — виртуальные deleting destructors, размечены); 24/34; rc 0 |
| `animal` | candidate=0; likely=14 (координаты/unk_*) | gap-unexplained 0; strong 0 | module range `0x10001000..0x10001610` чист; code-span CRT `0x10005381`; unexplained с `0x100035c7` | 124 bodies, 15 module, 109 library, 0 unknown; 15/20; rc 0 |

- `annotations_lint.py --strict` по шести каталогам: rc 0, вывод пуст.
- `ref_inventory` marker audit по модулям: `unknown`-строки Fish `0x10001030`/`0x10001810` — реальные модульные deleting destructors `FISH_UNIT`/`FISH_GROUP`; маркеры `??_EFISH_UNIT`/`??_GFISH_GROUP` на них есть. Дополнительные маркеры на library-телах (`??3`, `??2`, `_rand`, `__CRT_INIT@12`, `__DllMainCRTStartup@12`, `_DllMain@12`, у Fakels_Group также `__fpmath`/`__cfltcvt_init`/`_strncmp`) — ожидаемые LIBRARY-маркеры, не module debt.
- Жёсткие правила: все 19 файлов `sd1_source/<T>/` — ASCII, CRLF (0 LF-only, 0 CR-only), без комментариев, без `__FILE__`/`__LINE__`, без `__asm`/intrinsics/`#pragma`, без байтовых патчей; `reinterpret_cast`/raw pointer arithmetic отсутствуют, кроме типизированных cast-вызовов API (`(dword)` строк/адресов в существующих сигнатурах `SERVICE`/`SOUND_API` и `(byte *)&payload.word.secondWord` в `Fakels_Group::ProcessMessage`).
- Style-audit: своих кандидатов сверх `likely_exempt` нет; §8.74 Fish — правка `FISH_GROUP_UNIT_CAPACITY 1` проверена по `FISH.h:18,55` и `c_fish_group.cpp:22`, соответствует ref `10001840.asm` (`cmp eax,1; jge ret`) и фиксированному 0x34-байтному `FISH_GROUP` (один слот ребёнка `+8`). §8.1 COMMON_H `#define null 0` действительно используется только `Fakel2/FAKEL2.cpp:83` (`m_node = null;`). Других записей §8.* по пяти модулям нет (они были fixed/0 candidates). §9.4 (413 кандидатов, 0 недокументированных) не противоречит нашим модулям.

## 3. Находки

### Подтверждённые находки

#### MAJOR

**M-01 (Fakels_Group) — не занесены в bug-log непроверенные результаты `GetTrack`/`GetLight` в `ProcessMessage` и `Execute`.**
- **Файлы/строки:** `sd1_source/Fakels_Group/Fakels_Group.cpp:138,139,182-187,221-223,245-246`.
- **Суть:** модуль повторяет паттерн `FIRE_CANDLE2`/`FAKEL2`, для которых уже есть записи `#116`, `#117`, `#118`: результат `GetTrack` сразу используется для чтения `group->m_name`/матрицы без `test eax,eax`, результат `GetLight` сразу разыменовывается для записи полей узла. В `docs/original-engine-bugs.md` для `Fakels_Group` есть только `#384` (переполнение `textureName`), `#385` (frame 0 sentinel), `#386` (null API/service и неинициализированные поля до Init); этих трёх мест нет.
- **Доказательство:**
  - `ref/rea/ida/Fakels_Group/asm/10001270.asm`: `0x100013a0 call dword ptr [edx+54h]` (`GetTrack`), `0x100013a3 mov esi,eax`, `0x100013ac lea edx,[esi+24h]`, `0x100013b0 call _strncmp` — проверки `eax` нет; `0x100014f2 call dword ptr [edx+0A0h]` (`GetLight`), `0x100014fe lea esi,[eax+0Ch]`, `0x10001501 add eax,24h`, далее безусловные записи `[eax+10h]`, `[eax+0Ch]`, `[eax]..[eax+8]` — проверки нет.
  - `ref/rea/ida/Fakels_Group/asm/100015A0.asm`: `0x10001653 call dword ptr [edx+54h]` (`GetTrack`), `0x10001656 mov ecx,[esp+24h+var_14]`, `0x1000165a add eax,54h`, далее чтение матрицы без проверки; `0x100016df call dword ptr [eax+0A0h]` (`GetLight`), `0x100016e5 mov ecx,edi`, `0x100016e7 add eax,0Ch`, записи `[eax]..[eax+8]` без проверки.
  - Дополнительно: если `AddLight` вернул отрицательный handle, `m_handles[i]` сохраняется отрицательным, `m_pointFrames[i]`/`m_pointCount` всё равно заполняются, и в `Execute` `GetLight` вызывается с отрицательным handle (тот же незащищённый путь).
  - Прецеденты в `docs/original-engine-bugs.md`: `#116` (Fire_Candle2: те же `GetTrack`/`GetLight`), `#117`/`#118` (Fakel2: `m_target`/`group`/`GetLight`).
- **Рекомендуемое действие:** добавить запись (или объединить с существующей #116-подобной) в `docs/original-engine-bugs.md` для `Fakels_Group` с адресами `0x10001270`/`0x100015A0` и точными строками; поведение сохранить (как в `ref/`). Исходники не менять.

**M-02 (Fish) — `FISH_GROUP::Init(float x, float z)` полностью игнорирует аргументы позиции; баг оригинала не залогирован.**
- **Файлы/строки:** `sd1_source/Fish/c_fish_group.cpp:26-40` (сигнатура и тело), вызов `sd1_source/Fish/b_fish.cpp:59`, объявление `sd1_source/Fish/FISH.h:49`.
- **Суть:** `FISH::Spawn` передаёт в `Init` координаты камеры `view->m_vecA.x, view->m_vecA.z`, но `FISH_GROUP::Init` не читает `x`/`z`: центр группы считается от `(0,0)` (`m_x = cos(angle)*dist`, `m_z = sin(angle)*dist`), дети смещаются только относительно этого центра. `FISH_GROUP::Update` при этом считает дистанцию/видимость относительно переданных `x,z` камеры (`distanceSq = (x-m_x)^2 + (z-m_z)^2`, `visible = distanceSq < 900`, порог `y` при `400`), т.е. при камере далеко от начала координат группа рождается невидимой/далеко и вынуждена долго подтягиваться скоростью ≤ 0.5. В `docs/original-engine-bugs.md` по `Fish` только `#108` (одноразовый таймер спавна) и `#109` (неинициализированный `m_flags`); в `notes/fish.md:176-179` параметры `x,z` вообще не упомянуты; `docs/style-rules-audit.md` §8.74 прямо утверждает «No new original-engine bug was identified».
- **Доказательство:**
  - `ref/rea/ida/Fish/asm/10001860.asm` (195 байт): `sub esp,8`, далее только `_rand`, `fild/fmul/fadd`, `fsin/fcos`, записи `[esi+0Ch]`, `[esi+14h]`, `[esi+10h]`, `[esi+8]` и `retn 8`; ни одного чтения `arg_0`/`arg_4` со стека. Значит, оба параметра в оригинале не используются.
  - `ref/rea/ida/Fish/asm/10001460.asm` `0x100014ef mov ecx,[ebx+20h]` (`view->m_vecA.z`), `0x100014f2 mov edx,[ebx+18h]` (`view->m_vecA.x`), `0x100014f6 push ecx; push edx; call sub_10001860` — вызывающий явно передаёт координаты вида.
  - `ref/rea/ida/Fish/asm/10001520.asm` `0x100016e8 mov ecx,[ebx+20h]; mov edx,[ebx+18h]; push eax; push ecx; push edx; call sub_10001990` — `Update` получает те же координаты вида и использует их (`10001990.asm` `0x10001993 fld [esp+arg_0]; fsub [esi+0Ch]`, `0x100019a5 ... [arg_4] - [esi+14h]`, порог видимости `0x10001a0d fcom flt_1000617C`).
  - Код `c_fish_group.cpp:26-40` воспроизводит ref побайтно (100% row), т.е. баг сохранён — отсутствует только запись в bug-log.
- **Рекомендуемое действие:** добавить запись в `docs/original-engine-bugs.md` (`Fish`, `0x10001860`/вызов `0x10001460`, источник `c_fish_group.cpp:26-40`, `b_fish.cpp:59`, доказательство по asm), отразить в `notes/fish.md`; поведение сохранить. При желании отметить, что параметры `x,z` — неиспользуемые параметры оригинала, а не reconstruction-артефакт.

#### MINOR

**m-01 (Fakel) — устаревшие имена классов/слотов в `notes/fakel.md`.**
- `notes/fakel.md:39-54,58-60,77-97`: таблица и «Contract facts» называют базовый класс `FAKEL_BASE`, метод `Set6`, слоты `f4`/«`Init`/`Realize`/`f4`»; фактический отчёт/PDB и исходник (`sd1_source/Fakel/Fakel.h:12`, `Fakel.cpp`) используют `GAME_ENTITY`, `SetAllValues`, `FAKEL::Realize` (0x10001250 — отрисовка, проверяет `m_active` и рисует `DrawGridSprite`), `FAKEL::Execute` (0x100013e0 — часы 100 мс/кадр). В отчёте `reports/reccmp/Fakel.json` строки `GAME_ENTITY::GAME_ENTITY`, `GAME_ENTITY::SetAllValues`, `FAKEL::Realize`, `FAKEL::Execute`; PDB-публики `?CreateState@Entity`/`?f2@Entity` лежат по другим RVA (`Fakel.pdb`: `?CreateState@Entity` RVA 0x70, `?f2@Entity` 0x50), а не там, как описано в старой таблице.
- **Действие:** обновить таблицу/термины `notes/fakel.md` под текущие имена и слоты; приёмка не затронута.

**m-02 (Fakel2) — устаревшие имена `FAKEL2_BASE`/`FIRE2_BASE`/`Set6`/`f4` в `notes/fakel2.md`.**
- `notes/fakel2.md:62-85,105`: «base class ... `FIRE2_BASE` prefix», `FAKEL2_BASE`, `Set6`, `f4` (draw) / `Realize` (clock), «up vector `m_angle`». В исходнике/отчёте: `GAME_ENTITY`, `FAKEL2::Realize` = 0x100012c0 (draw), `FAKEL2::Execute` = 0x100016b0 (100 ms clock), `m_dir` (не `m_angle`). Также в таблице 0x10001050-0x100010a0 перечислены старые folded-имена; отчёт показывает `Entity::scalar deleting destructor`, `Entity::Init`, `Entity::ProcessMessage(unsigned char *)`, `Entity::ProcessMessage(3)`.
- **Действие:** обновить `notes/fakel2.md` под текущие имена/PDB.

**m-03 (Fakels_Group) — устаревшие имена базы/полей/folded в `notes/fakels_group.md`.**
- `notes/fakels_group.md:34-44,59-85,89-100`: `FAKELS_GROUP_BASE`, `Set6`, `f4`, поля `m_5E8`/`m_5EC`/`m_5F0`/`m_5F4`/`m_5F8`/`m_5FC`; в исходнике/отчёте база — `GAME_ENTITY`, `SetAllValues`, `Realize` (0x10001730 draw), `Execute` (0x100015a0 clock+transform), поля `m_alive`, `m_pointCount`, `m_texture`, `m_frame`, `m_time`, `m_verticalOffset`, `m_pointFrames`; в отчёте 0x100010c0 — `GAME_ENTITY::ProcessMessage` (PDB `?Execute@GAME_ENTITY` RVA 0x0C0, `?Realize@GAME_ENTITY` RVA 0x140), а не `Execute@FAKELS_GROUP_BASE`.
- **Действие:** обновить `notes/fakels_group.md`; приёмка не затронута.

**m-04 (Fly) — устаревшие имена и перепутанные слоты в `notes/fly.md`.**
- `notes/fly.md:42-58,60-100`: `FLY_BASE`, `Set6`, `f4`/`Realize`/`f5`; фактически `FLY` наследует `GAME_ENTITY` (`Fly.h:24`), `FLY::Realize` = 0x100012a0 — отрисовка (`m_count`/`m_drawAllowed`, `DrawGridSprite`), `FLY::Execute` = 0x100014c0 — обновление роя/частиц; в отчёте строки `GAME_ENTITY::*`, `FLY::Realize`, `FLY::Execute`. Поле `m_drawAllowed` в notes названо «flag byte +0x158», это верно по смещению, но имена старых методов/класса не соответствуют текущему PDB/отчёту.
- **Действие:** обновить `notes/fly.md`.

**m-05 (Fish) — устаревшие имена слотов и неточность описания `FISH_GROUP::Init` в `notes/fish.md`.**
- `notes/fish.md:63-64,157-165`: 0x10001520 назван `FISH::Realize` (spawn timer), 0x10001740 — `FISH::f4` (draw); фактически отчёт/исходник: `FISH::Execute` = 0x10001520 (таймер/спавн/обновление), `FISH::Realize` = 0x10001740 (матрицы/`AnimateInstance`). `notes/fish.md:176-179`: «x/z near the centre (+/-2.5/32767 over rand)» — в коде/asm смещение только положительное `[0, +2.5)` (`fmul 0.000076296...; fadd m_x`), и не отмечено, что `x,z`-параметры `Init` не используются (M-02).
- **Действие:** обновить `notes/fish.md` (имена, разброс, неиспользуемые параметры/баг M-02).

**m-06 (animal) — устаревшие `ANIMAL_BASE`/`FIRE2_BASE` и неверные folded-имена в `notes/animal.md`.**
- `notes/animal.md:37-56,62-83,139-153`: класс базы назван `ANIMAL_BASE`/`FIRE2_BASE`, таблица и Gotcha пишут, что «our PDB keeps f5 0x50, Init 0x60, Realize 0x70, f4 0x80» и что ref-порядок 0x60 `f4`/0x70 `Execute`. Фактически `ANIMAL : public GAME_ENTITY` (`ANIMAL.h:19`), отчёт: 0x10001000 `GAME_ENTITY::GAME_ENTITY`, 0x10001050 `Entity::Init`, 0x10001060 `Entity::Realize`, 0x10001070 `Entity::ProcessMessage(unsigned long)`, 0x10001080 `Entity::ProcessMessage(3)`, 0x100010c0 `GAME_ENTITY::SetAllValues`, 0x10001140 `GAME_ENTITY::Realize`; PDB-публики `?ProcessMessage@Entity@@UAEJKKK@Z` RVA 0x50, `?Init@Entity` 0x60, `?Execute@Entity` 0x70, `?Realize@Entity` 0x80 (`animal.pdb`). В исходнике методы называются `GAME_ENTITY::SetAllValues/SetValue/Execute/ProcessMessage/Realize`.
- **Действие:** обновить `notes/animal.md`.

**m-07 (Fly) — сдвинуты ссылки на строки в `docs/original-engine-bugs.md` #216-#218.**
- `#216` (`docs/original-engine-bugs.md:2630`): указано `Fly.h:25-29`, деструктор сейчас `Fly.h:27-31`; `#217` (`:2637`): `Fly.cpp:136-138`, сейчас назначения частиц `Fly.cpp:135-137`; `#218` (`:2644`): `Fly.cpp:148,179`, сейчас `Fly.cpp:147,178`. Сами evidence-адреса asm (`10001380.asm` 0x100013fe/1407/140f; 0x10001472/147c/1490; `100014C0.asm` 0x1000155b/1565/1579) верны, поведение сохранено, поэтому это только устаревание ссылок.
- **Действие:** поправить номера строк в записях #216-#218 (или после следующего редактирования `Fly.h`/`Fly.cpp` актуализировать их).

#### NOTE (непроверенные подозрения)

**N-01 — подозрения, не подтверждённые достижимостью/контрактом движка (не считать findings приёмки):**
- **Fakel:** `FAKEL::Init` (`Fakel.cpp:59-86`, ref `10001180.asm`) при отказе `LoadTextureResource` (`m_texture == INVALID_TEXTURE`) возвращает 0, не записав `+158/+160/+164/+168/+16C` (`unk_158`, `m_active`, `m_frame`, `m_time`, `m_verticalOffset`); `FAKEL::Realize`/`Execute` читают `+160/+164/+168` без инициализации. Если движок удаляет сущность после неуспешного `Init` (как в предпосылках #216/#112), эффект недостижим, а деструктор `FAKEL` поля не читает; в bug-log не заносил. Проверить контракт загрузчика сущностей при желании.
- **Fly:** `FLY::Execute` (`Fly.cpp:154-157`, ref `100014C0.asm` 0x100014c6) читает `m_node` (+0x478) без null-проверки; при `Init`, не дошедшем до `GetCamera`, поле неинициализировано. Аналогично `Realize`/`ProcessMessage` после неуспешного `Init` читают `m_drawAllowed`/`m_count`/`m_particleService` (частично покрыто #216 только для деструктора). Если движок гарантирует удаление после `Init==0`, достижимость не доказана.
- **Fakel2:** повторный `FAKEL2::ProcessMessage` с типом 0x0E каждый раз делает `AddLight` (`Fakel2.cpp:178`) и перезаписывает `m_spawnHandle`/`m_node` без `RemoveLight` предыдущего; возможна утечка хэндлов/устаревший `m_node` при повторных сообщениях. Не известно, приходит ли сообщение позиции повторно; в bug-log не заносил.
- **Fish:** флаг `FISH_UNIT::m_visible` (+4) записывается в `FISH_GROUP::Update` и сбрасывается в `FISH_UNIT::Update`, но нигде в модуле не читается (`FISH::Realize` `10001740.asm` не проверяет его, рисует все `m_unitCount` юнитов); возможно, задуманное отсечение по дистанции не работает. Считать ли это багом оригинала — вопрос к владельцу (`FISH_UNIT` не используется вне `Fish`). Также `FISH::Spawn` (`b_fish.cpp:55-60`) не проверяет `m_unitCount < FISH_UNIT_CAPACITY`; из-за одноразового таймера #108 `Spawn` штатно вызывается один раз, повторный вызов (метод публичный) переполнит `m_units[16]`.

## 4. Проверено и чисто

- **Исходники/заголовки (19 файлов) прочитаны полностью:** `Fakel/{Fakel.cpp,Fakel.h,Fakel_TU2.cpp}`, `Fakel2/{FAKEL2.cpp,FAKEL2.h,FAKEL2_TU2.cpp}`, `Fakels_Group/{Fakels_Group.cpp,Fakels_Group.h,Fakels_Group_TU2.cpp}`, `Fly/{Fly.cpp,Fly.h,Fly_TU2.cpp}`, `Fish/{a_fish_unit.cpp,b_fish.cpp,c_fish_group.cpp,FISH.h}`, `animal/{ANIMAL.cpp,ANIMAL.h,ANIMAL_TU2.cpp}`; при необходимости сверены `COMMON_H`: `cvector.h`, `game_entity.h`, `game_vector.h`, `entity.h`, `entity_base.h`, `message.h`, `message_cursor.h`, `g04_track.h`, `engine_views.h`, `vapi.h`, `service.h`, `sound_api.h`.
- **Функциональная семантика:** все 110 строк функций имеют `matching == 1.0` в отчётах (raw exact); специально сверены с `ref/rea/ida/<T>/asm/*.asm`:
  - `Fakel`: `10001000`, `10001180`, `10001250`, `10001340`, `100013E0` — конструктор, Init, отрисовка, ProcessMessage (порядок полей/записи `m_pos`/`m_dir`, `+0x10` payload), Execute (порог 0x64, `m_frame >= 0x10 -> 0`); подтверждено #244 (`SetValue` без границ).
  - `Fakel2`: `10001180` (деструктор, #112), `100012C0` (частично: проверка `m_alive`, ветка node/матрицы), `100014C0` (частично: GetEntity/GetTrack/GetLight, #117/#118, `strcmp("fkl")` -> 4-байтный `repe cmpsb`), `100011E0` (по notes/диффу; Init и `m_fireHandle=-1` только в конце) — поведение совпадает с ref и записями #112/#113/#117/#118.
  - `Fakels_Group`: `100011A0` (null API/service без проверок, #386), `10001270` (полный разбор payload, `strncmp` 3 байта, `nameLength` без границы #384, frame 0 #385, unchecked `GetTrack`/`GetLight` -> M-01), `100015A0` (часы/трансформация, frame 0 skip #385, unchecked `GetTrack`/`GetLight` -> M-01), `10001730` (`lea eax,[esi+160h]; test eax,eax` — бессмысленная проверка адреса массива, соответствует исходнику `if (!m_points)`, DrawGridSprite/state-вызовы чисты).
  - `Fly`: `10001180` (#216, деструктор), `100011C0` (порядок service2/GetCamera/service3, `fly.tf`, инициализация `m_count=0/m_drawAllowed=1/m_elapsedTime=0`), `100012A0` (draw: `m_count`/`m_drawAllowed`, 32 частицы, state-вызовы), `10001380` (`m_pos.x` в x/y/z #217, `CVECTOR(x,z,z)` #218, две `fmul` константы фазы), `100014C0` (сравнение дистанции 12/1, `ControlSound`/`PlaySoundByName`, порядок y/z/x и `0.1f`), `100012C0` — замечаний к семантике нет.
  - `Fish`: `10001270` (CreateEntity + tail-jump `FISH::FISH`, отдельный конструктор), `10001390` (деструктор: ReleaseGeometryRecord при `handle != -1`, вызовы 16+16 деструкторов), `100013F0` (`m_flags |= 1` #109, `LoadResourceByName(1,"shark.cff")`, возврат `handle >= 0`), `10001460` (Spawn: `r*r*16` clamp>=1, Add/unitCount/Init с координатами камеры), `10001520` (Execute: таймер, одноразовый спавн #108, coordinator/sea, циклы групп/юнитов), `10001740` (Realize: `m_schoolActive && m_handle != -1`, MakeMatrix, WaveHeight, ApplyTransform, AnimateInstance), `10001840` (Add: `cmp eax,1; jge` — capacity 1 подтверждена), `100017F0` (конструктор группы: count/vx/vz/wanderX/Z/yOffset=0), `10001860` (Init: аргументы x,z не читаются -> M-02), `10001990` (частично/полностью: steering, пороги 4/400/900, rand-маски 0x7F/0x3F, damping 0.0001, clamp 0.5, child loop, m_visible/скорость 0.1..0.4, yaw/pitch impulses), `10001060` (FISH_UNIT::Update, первые 80 строк: clamp pitch ±0.31415927, yaw wrap ±2π, затухания, y clamp) — семантика совпадает; отмеченные #108/#109 сохранены.
  - `animal`: `10001000` (база GAME_ENTITY), `100010C0` (`SetAllValues`: 6 float-параметров), `10001150` (new 0x1C0 + base ctor + ANIMAL vtable), `10001180` (Init: `m_flags=0x12`, GetService 2/3, повторная проверка `m_renderService` #277, `albatros.cff`, GetBounds, фиксированный блок, 4 rand-вызова, второе перезаписывание `m_turnRate` #279; `+0x158 m_frameCount` не пишется #278), `10001360` (Execute: clock 100 мс, wrap по `m_frameCount` #278, seal 1/4096, drift interval/heading/height, sin/cos double product, clamp к дому ±10, heading update), `100015B0` (ProcessMessage: null->-1, type 0x0E читает +0x10/+0x14 во float через `ANIMAL_POSITION_MESSAGE`, порядок home/current) — семантика совпадает, #277-#279 сохранены.
- **Аннотации:** все 6 файлов `reccmp/annotations/<T>.cpp` прочитаны; FUNCTION/LIBRARY/STRING/VTABLE маркеры на месте; folded/ICF имена сверены с PDB (`reccmp-cvdump -p`) для `Fakel`, `animal`, `Fish` (например, `animal.pdb`: `?ProcessMessage@Entity@@UAEJKKK@Z` RVA 0x50, `?Init@Entity` 0x60, `?Execute@Entity` 0x70, `?Realize@Entity` 0x80; `Fakel.pdb`: `?CreateState@Entity` RVA 0x70, `?f2@Entity` 0x50; `Fish.pdb`: `?LoadState@Entity` 0x330, `?CreateState@Entity` 0x340) — каталожные символы разрешаются в PDB, все строки matched; 19 vtables совпадают 100%; data-маркеры: Fish `GLOBAL __pRawDllMain` (1 var, MATCH), строки/литералы у остальных не требуют GLOBAL/STRING-строк по diff.
- **Отчёты/актуальность:** отчёты `reports/reccmp/<T>.json|html` и `index.html` новее исходников; метрики совпадают с notes в числовой части; live datacmp/verexp/vtable/annotations_lint подтверждают.
- **`plan.md`/`docs/INDEX.md`:** отдельных строк по этим модулям не содержат (актуальная сводка через `project_totals.py`/отчёты), устаревших per-module значений нет.
- **`docs/unmarked-debt.md`:** пусто; все module body размечены.

## 5. Покрытие и ограничения

- **Покрытие функций:** все 110 модульных строк (16+17+18+17+27+15) прочитаны в исходниках и сверены с отчётами по именам/адресам/100% matching; все 6 модульных тел с 0% отличий от ref по reccmp. По asm точечно/полностью просмотрено ~20 файлов `ref/rea/ida/<T>/asm/*.asm` (Fakel 5, Fakel2 3, Fakels_Group 4, Fly 5, Fish 10 (часть частично: `10001060` первые 80 строк, `10001990` 261 строка), animal 5) — приоритетно все места ниже 100% (их нет), все исключения/остатки notes, asm-блоки (их нет), подозрительные места и места багов. Остальные 100%-строки не разбирались построчно по asm; их идентичность опирается на raw-exact отчёт и чтение исходников.
- **Не пересобирались** VC6-модули (сериализованные сборки для ревью не требуются); актуальность отчётов проверена по mtime исходников/отчётов и живыми read-only утилитами (datacmp/verexp/vtable/annotations_lint). Сниппетов исходников в JSON-отчётах нет (HTML не парсился построчно), поэтому «актуальность source-сниппетов» проверена через mtime + live-сравнения, не через встроенные HTML-сниппеты.
- **`ref_inventory`:** для `Fakel` CLI-запуск перезаписал git-игнорируемый `reports/inventory/Fakel.json` (содержимое детерминированное, входные `ref/rea` не менялись); для остальных 5 модулей использован in-memory вызов `build()`/`check_catalogue()`. Отслеживаемые `reports/reccmp/*` не перегенерировались; git-индекс/исходники не тронуты.
- **Sibling-дерево PotC 1.03 не использовалось** (ref был достаточен).
- **Не проверялось:** поведение в реальном рантайме игры (только статическая сверка с `ref/`); обоснованность всех `likely_exempt` записей style-rules-audit вне §8.1/§8.74 (наши модули имеют только conventional-исключения координат/`unk_`/`pad_` и `FISH_GROUP_UNIT_CAPACITY`; проверены выборочно); остальные 99 целей проекта.

## 6. Открытые вопросы

1. **M-02 (Fish):** подтвердить, что игнорирование `x,z` в `FISH_GROUP::Init` считается багом оригинального движка (не намеренным «мировым» спавном около origin); если да — занести в `docs/original-engine-bugs.md` и `notes/fish.md`. Поведение сохранено.
2. **M-01 (Fakels_Group):** уточнить, объединять ли `GetTrack`/`GetLight` в одну запись bug-log (по образцу #116) или отдельные для `ProcessMessage`/`Execute`.
3. **N-01:** нужны ли записи bug-log для `m_visible`-неиспользуемого флага Fish, повторного `Spawn`/переполнения `m_units` и failed-Init полей Fakel/Fly? Пока это подозрения без доказанной достижимости; в bug-log не включал.
4. **`reports/inventory/Fakel.json`:** при требовании полной неизменности даже git-игнорируемых отчётов координатору достаточно перегенерировать/оставить файл как есть (содержимое совпадает с детерминированным выводом инструмента).
