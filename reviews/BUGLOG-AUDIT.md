# BUGLOG-AUDIT — закрытие R-004/R-005/R-006/R-008

- **Дата:** 2027-01-01
- **Роль:** fixer / squad BUGLOG-AUDIT
- **Рабочая папка:** `D:\sea-dogs-1-reconstructed`
- **Область:** `docs/original-engine-bugs.md`, этот отчёт. Исходники,
  `notes/`, `reccmp/`, `docs/` (кроме `docs/original-engine-bugs.md`) и
  git-индекс не изменялись; сборки/reccmp не запускались (изменены только
  docs, просадок reccmp нет).
- **Вход:** `docs/decompilation-review.md` §6.2–§6.3, §7 (R-004/R-005/R-006/
  R-008), per-batch `reviews/B01..B23*.md`, `reviews/R017-suspicions.md`,
  текущий `docs/original-engine-bugs.md` (записи #1–#509 до аудита,
  #1–#523 после).

## 1. Итог

- Все MAJOR bug-log-находки ревью (§6.3 и соответствующие per-batch отчёты)
  покрыты записями `docs/original-engine-bugs.md` — либо отдельной записью,
  либо расширением существующей записи; у записей есть модуль,
  функция/адрес, путь исходника, `ref/rea/...` ASM/доказательство, эффект и
  статус `preserved verbatim to match ref/`.
- Добавлены 14 записей по подтверждённым (a) находкам R-017:
  **#510–#523**.
- Точечно дополнены существующие записи (без перенумерации):
  #61, #94, #111, #114, #178, #202, #239, #357.
- Ошибочная/устаревшая запись #39 (`MENU`/`MenuPath::ResolveApp`) в
  `docs/original-engine-bugs.md` **отсутствует**: заголовки идут `### 38.` →
  `### 40.`; grep по `MenuPath`/`ResolveApp` находит только легитимную #37
  (`RANSACK` `RansackPath::ResolveApp`, `0x1000BDB0`). Перенумерация не
  выполнялась: сохранены все ссылки (#37, #40–#523), пропуск номера 39
  оставлен намеренно как retired-номер.
- Sibling-охват `INTRODUCTION`/`INTRODUCTION_NEW` (#15/#89/#252/#253/#254)
  проверен: все пять записей уже включают оба модуля с адресами/asm; правок
  не потребовалось.
- Единственное предсуществовавшее незакоммиченное изменение в bug-log
  (`#169`: `CANNON.h:193` → `CANNON.h:171`, от STYLE-REPORT-SYNC) сохранено
  без изменений.

## 2. Покрытие по R-классам

### R-004 — пропущенные/неполные записи bug-log (IDF, loaders, переполнения, leaks)

**Состояние до аудита.** В рабочем дереве уже присутствуют записи #390–#509,
покрывающие все MAJOR bug-log находки §6.3 по пачкам B01–B23:

| Пачка / ID | Запись(и) bug-log |
|---|---|
| B01-F1 ENGINE AddColor | #409 |
| B02 CORE-01..05 | #390–#394 |
| B03-F1 SPYGLASS, B03-F2 MENU TGA | #410, #411 |
| B04 M2–M5 STATUS/ISLAND/coordinator | #412–#415 |
| B06-F01..F03 MAP (IDF/FONT/loaders) | #416–#418; #313 (MAP) |
| B07-F01..F06 RANSACK/tacticlogic/TARGET | #419–#424 |
| B08 Boarding-M1, SQUAD-M1..M4, cam_twn-M1 | #425–#430 |
| B09 M1–M5 NAVIGATOR/PLANE/sea/sea_sector | #431–#435 |
| B10 M1–M3 INTRODUCTION/NEW | #436–#438 |
| B10-M5 CinemaSun | #439; #106/#107 |
| B11 SHIP-01/02, SAIL-01, CANNON-01/02/03 | #440–#443; #170 (CANNON); #313 (CANNON) |
| B12 M01–M09 nsea/shelf/land_sector/WaterTrail | #444–#452 |
| B13-01..04/07..11/16..20/24 | #453–#466; #185 (B13-19) |
| B14 M01–M10 | #467–#475; #255 (M08) |
| B15 M01–M12 | #395–#405; #104 (M05) |
| B16 M1..M13 | #476–#486; #111 (M2/M7); #235 (M7) |
| B17-WS2 M01–M09 | #487–#490; #383 (M06); #110 (M07); #56/#111 (M08); #509 (M09) |
| B18-M01 Rain, M02 SUN | #209 (расширена), #491 |
| B19-02/03/04/05/06/07/08/09 | #373; #492–#497; #313/#345/#370 (M07) |
| B20-M01 Fire2, M03 FirePlace2 | #406–#408 |
| B21-M-01 Fakels_Group, M-02 Fish | #498, #499 |
| B22 Z-M1/M-M1/D-M1/Z-M2/M-M2/D-M2/B-M1/F-M1 | #500–#507 |
| B23-M01 FORT_CANNON | #508 |

**Чего не хватало / что добавлено.**

- Подтверждённые (a) дефекты R-017 не имели записей: добавлены #510–#523
  (см. §3).
- Неполные ссылки/варианты в существующих записях: дополнены #61 (stack
  `key[255]` и `g_surfaceCount`, ссылка на #516), #94/#357 (unchecked
  `GetEntity` в `land_sector`, ссылка на #521), #239 (повторный `AddLight` в
  `Fakel2`, ссылка на #517), #178 (подпути zero-event/`m_tracks`, ссылки на
  #512/#513), #111/#202 (передача 32-bit `textLength` из `WS_SPIN` и
  бесконтрольный `SET_STRING`; ref `WS_SPIN/100015A0.asm`
  `0x100018ed..0x10001918`, `WS_EDITSTRING/100016D0.asm:203-211`).
- Проверены поля каждой записи #390–#523: модуль, функция/addr, `Source:`,
  `Reference:`/`Evidence:` (`ref/rea/ida` или `ghidra`), `Effect:`,
  `Reconstruction status: preserved ... to match ref/`.

**Оставшиеся спорные (не добавлялись как записи).** Из R-017 класс (c)
(недостаточно доказательств): повторные `CINEMA::OpenFile`/`Load` leaks
(B10-n1.3/B10-n1.7), `NSEA::BuildPatch` capacity 8704 (B12-7: root-leaf
8954 недостижим не доказано), `NSEA::Realize` `m_service` после failed Init
(B12-6: удаляется ENGINE), `FISH::Spawn` capacity (B21-N-01.5: достижимо
только через public-метод), `Shelf` одновременная жизнь двух инстансов
(B12-1 — сам дефект глобала добавлен #519, вопрос одновременности остаётся
latent). Класс (b) — не баги/ожидаемо: B17-S2 `g_widget`, B18-N02 RAIN_MESH
tail, B20-N04 FOUNTAIN, B21 failed-Init Fakel/Fly, B22-F-N1 (§8.84),
B07 fallthrough/pointer compare/style/naming, B12-5 уже #450.

### R-005 — dtor/uninitialized после failed Init / unchecked API NULL

**Состояние до аудита.** Покрыто:

- failed Init/uninitialized: #395, #403–#405, #410, #412, #415, #419,
  #424–#439, #443, #447, #451, #465, #467–#470, #479–#482, #487–#490,
  #496, #501, #503, #505, #507.
- unchecked API/GetCamera/GetTrack/GetLight/GetEntity/GetService/config:
  #398–#402, #412, #419, #423, #430–#435, #442, #444–#446, #449, #452,
  #459, #478, #485, #492, #494, #497, #498, #507, #508.

**Добавлено.** #511 (неинициализированная геометрия `WS_HMENU`/`WS_LIST`/
`WS_VCHECK`/`WS_VMENU`/`WS_VRADIO` до `SET_RECT`), #514 (`CINEMA::Init`
`RemoveCamera` по индексам вместо slot-id), #519 (`SHELF` глобальный
`g_height`), #520 (div0 в `SHELF::Realize`), #523 (`nsea` div0 `invDet`),
#510 (утечка `ws_background` child), #512/#513 (Cinema `operator new(0)` /
`memset` до null-check), #515 (переполнение `lineText`), #516 (surface-cache
count/key), #517 (Fakel2 light leak), #518 (dead `m_visible`), #521/#522
(land_sector unchecked GetEntity/FindField→sscanf). Точечно дополнены #114
(первый `GetLight`/non-`0x0E` `m_ready=1`), #111/#202 (`WS_SPIN` forwarding),
#94/#357, #178.

**Оставшиеся спорные.** R-017 B17-S2 (`g_widget` static после failed Init) —
не баг: Engine удаляет entity при `Init==0`; B21 failed-Init `Fakel`/`Fly` —
уже удаляются, `#216` покрывает `Fly`; B20 FOUNTAIN — не дефект;
B22-F-N1 — style-ledger §8.84.

### R-006 — неполный sibling-охват INTRODUCTION/INTRODUCTION_NEW

Проверено по текущему bug-log:

| Запись | Sibling-покрытие | Доказательство в тексте |
|---|---|---|
| #15 | `STATUS` + `INTRODUCTION` (`0x100044a0`) + `INTRODUCTION_NEW` (`0x10004520`) | ref `1000F4F0.asm`, `100044A0.asm`, `10004520.asm` |
| #89 | `INTRODUCTION` (`0x10001110`) + `INTRODUCTION_NEW` (`0x10001120`) | ref `10001110.asm`, `10001120.asm` (`0x100014b7 call` без test) |
| #252 | `INTRODUCTION_NEW` (`0x10001120`) + `INTRODUCTION` (`0x10001110`) | ref `10001120.asm` `0x1000116F/192..1A7`, `10001110.asm` `0x1000115f/116c` |
| #253 | `INTRODUCTION_NEW` (`0x100010A0`) + `INTRODUCTION` (`0x100010A0`) | ref `100010A0.asm` обоих, ранние return `Init` |
| #254 | `INTRODUCTION_NEW` (`0x100065C0`/`0x10006650`) + `INTRODUCTION` (`0x100067E0`/`0x100068E0`/`0x10006870`) | ref обоих модулей, epilogue без EAX |

Вывод: B10-M4 закрыт; записи полные, новых правок не требуется. Новые
#515/#516 относятся к подтверждённым R-017 дефектам `INTRODUCTION` и не
являются sibling-дублями (в `INTRODUCTION_NEW` этих функций нет / иной
layout).

### R-008 — устаревшая/ошибочная #39 (MENU ResolveApp)

- Записи #39 в `docs/original-engine-bugs.md` нет; после #38 сразу #40.
- Grep по `MenuPath`/`ResolveApp` в bug-log: только #37
  (`RANSACK` `RansackPath::ResolveApp`, `0x1000BDB0`, no success-path return)
  — отдельный подтверждённый дефект, сохранён.
- Заголовки пронумерованы 1..523, дублей нет, отсутствует только 39;
  перенумерация не выполнялась (сохранены все ссылки на #40–#523).
- В `notes/menu.md:305` уже зафиксировано, что ошибочная запись #39 удалена и
  `LOCALIZED_PATH::ResolveApp` — `void`-функция (reconstruction-residue, не
  original bug). Исторические упоминания #39 остаются в read-only отчётах
  `reviews/B03-MENU.md`, `reviews/B14-EDITORS.md`, `reviews/NOTES-A.md`; они
  не правились по ограничению области.

## 3. Новые записи (R-017, класс (a))

| Новая запись | R-017 пункт | Модуль(и) | Суть |
|---|---|---|---|
| #510 | R017-01 | `WS_VCHECK`, `WS_VMENU`, `WS_VRADIO` | `ws_background` child не удаляется при удалении виджета |
| #511 | R017-02 | `WS_HMENU`, `WS_LIST`, `WS_VCHECK`, `WS_VMENU`, `WS_VRADIO` | чтение неинициализированной геометрии/`m_area` до `SET_RECT` |
| #512 | R017-03 | `Cinema` | `ParseRecords` deref `operator new(0)` при `eventCount == 0` |
| #513 | R017-04 | `Cinema` | `OpenFile` `memset(m_tracks)` до null-check |
| #514 | R017-05 | `Cinema` | `Init` вызывает `RemoveCamera(0..count-1)` вместо slot-id |
| #515 | R017-06 | `INTRODUCTION` | `LoadRecord` `strncpy`/terminator в `lineText[1024]` без границы |
| #516 | R017-07 | `INTRODUCTION` | surface-cache `g_surfaceCount` без cap 1024 и stack `key[255]` |
| #517 | R017-08 | `Fakel2` | повторный `0x0E` перезаписывает `m_spawnHandle` без `RemoveLight` |
| #518 | R017-09 | `Fish` | `FISH_UNIT::m_visible` пишется, но нигде не читается |
| #519 | R017-10 | `shelf` | глобальный `g_height` перезаписывается/двойное освобождение |
| #520 | R017-11 | `shelf` | деление на 0 `distance`/`cameraDeltaY` в `Realize`/`MakeEdgeVertex` |
| #521 | R017-12 | `land_sector` | unchecked `GetEntity` при сканировании `zombi` в `Execute` |
| #522 | R017-13 | `land_sector` | unchecked `FindField("capacity")` → `sscanf` |
| #523 | R017-14 | `nsea` | деление на 0/NaN детерминант в `UpdateTransform` |

Все 14 записей оформлены в стиле файла (CRLF сохранён; `Source`,
`Reference` с адресами `ref/rea/...asm`, `Effect`, `Reconstruction status:
preserved verbatim to match ref/`).

## 4. Точечные дополнения существующих записей

- **#61:** ссылка на #516 (`g_surfaceCount`/stack `key[255]` в
  `INTRODUCTION`).
- **#94:** ссылка на #521 (тот же unchecked `GetEntity` при live enumeration
  в `land_sector`).
- **#111/#202:** `WS_SPIN` передаёт 32-bit `textLength` в
  `WS_EDITSTRING::SET_STRING` без clamp (`100015A0.asm`
  `0x100018ed..0x10001918`; `100016D0.asm:203-211`).
- **#114:** добавлены ref первого `AddLight`→`GetLight` (`0x10001766`,
  `0x1000177f`) и non-`0x0E` путь `m_ready=1` (`0x1000189f`) с последующим
  deref `m_secondNode` (`0x10001924`/`0x1000193a`).
- **#178:** ссылки на #512/#513 (zero-event и `m_tracks` подпути).
- **#239:** ссылка на #517 (тот же повторный `AddLight` в `Fakel2`).
- **#357:** ссылка на #521 (unchecked `GetEntity` в том же scan loop).

## 5. Верификация

- Заголовки bug-log: 522 записи (`1..523` без 39), дублей нет.
- Line endings `docs/original-engine-bugs.md`: только CRLF (4857 CRLF, 0 LF)
  после правок.
- Изменены только `docs/original-engine-bugs.md` и создан
  `reviews/BUGLOG-AUDIT.md`; `git status` остальных файлов — от других
  воркеров, индекс не трогался, коммитов нет.
- Сборка/reccmp не требуются: изменения только в docs; существующие
  `reports/reccmp/*` и метрики не затронуты.

## 6. Открытые спорные вопросы (для владельца)

1. `#39` оставлен пропущенным номером (не перенумеровывать по условию);
   исторические упоминания в `reviews/B03-MENU.md`/`B14-EDITORS.md`/
   `NOTES-A.md` не правились.
2. R-017 класс (c) остаётся открытым (см. §2 R-004): `CINEMA` repeated
   `OpenFile`/`Load` leaks, `NSEA::BuildPatch` cap 8704, `NSEA::Realize`
   failed-Init `m_service`, `Fish::Spawn` capacity; требуют runtime-трассы/
   достижимости, а не записи bug-log.
3. `#169` line ref `CANNON.h:171` — предсуществовавшая незакоммиченная
   правка STYLE-REPORT-SYNC, сохранена как есть.
