# STYLE — закрытие R-013 (style-audit-ledger)

- Дата: 2027-01-01
- Роль: fixer (STYLE)
- Область: только `docs/style-rules-audit.md` и `reviews/STYLE.md`
- Ограничения соблюдены: `sd1_source/`, `reccmp/`, `reports/`, `notes/`,
  `tools/`, git-индекс и другие docs не менялись; сборки/коммиты не выполнялись.

## Что сделано

В `docs/style-rules-audit.md` добавлены/уточнены ref-backed исключения
(правила 1, 2, 5, 6, 7, 8; allowlist rule 4 не расширялся), исправлены
устаревшие ссылки и добавлен раздел §10 (`R-013 remediation ledger`) с
разбором всех пунктов R-013 из `docs/decompilation-review.md` §6.4/§7.

Новые модульные записи в §8:

- **§8.3 ENGINE (B01 F6/F7):** `g01_entry.cpp:78` float-typed zero store
  (`417C80.asm` `0x417d74`; register-allocation quirk, `notes/ENGINE.md:2872-2878`);
  `g07_parse.cpp:33-41` `BspNodeAtByteOffset`/`BspNodeFromWordCursor`
  (packed-BSP boundary view, ref regression evidence `notes/ENGINE.md:3934-3935`).
- **§8.47 ACTION_EDITOR (B13-21):** `ACTION_EDITOR.cpp:708-712` `m_buffer + 6`;
  ref `100032D0.asm` `0x10003408 cmp byte ptr [ebx+639h],0Fh` и
  `0x10003415 lea edi,[ebx+63Eh]` (`m_buffer` = `+0x638`, +6 = `+0x63E`).
- **§8.83 ADDRESS_MAKER (B14-m07, новая секция):** `a_address_maker.cpp:8-9,72-79`
  таблица из 9 указателей и `(long)`-сравнение; ref `10001100.asm`
  `0x1000126e mov ebp,offset off_10007030` / `0x100012ae cmp ebp,offset aVoid`.
- **§8.46 CANNON (CANNON-06):** `d_actions.cpp:441` `ammoIndex` — reference
  dead-store (`10003E20.asm` `0x10003ea2 mov [ebp+var_14],eax`);
  `d_actions.cpp:60-73` локальные метки параметров `BearingRaw`;
  `c_cannon.cpp:148,263` `#pragma optimize("p", on)` (ref/notes
  `notes/cannon.md:56-62,400-403`).
- **§8.23 SAIL (SAIL-04):** `a_sail.cpp:27-33` литерал `6`
  (`10001250.asm` `0x1000127c mov ebx,6`, `PLAYER_SLOT_CAPACITY` = 6) и
  `a_sail.cpp:315,350,371,454,775,797` `bitCount = 32`
  (`10002A70.asm` `0x10002a99 mov edi,20h`), reference-shape литералы.
- **§8.31 CAMERA_FOLLOW (B05-F07):** `c_move.cpp:13-15`
  `#pragma inline_depth(0)`; ref `100046C0.asm` `0x10004b77 call sub_10005260`
  (`CVECTOR::CVECTOR`), `notes/camera_follow.md:84-86`; уточнены строки
  `c_move.cpp:6,11` в описании rule 6.
- **§8.19 Boarding (B08-Boarding-m1):** `b_actor.cpp:105,157`
  `#pragma optimize("aw", off)/(“”,on)` (`StartAction` `0x10001280`, 100%) и
  `g_idf.cpp:176,191` `#pragma optimize("s", on)/("t", on)` (`FindName`
  `0x100059a0`, 81.82% residue), `notes/boarding.md:217-227,407-427`.
- **§8.34 SQUAD_CONTROL (B08-SQUAD-CONTROL-m1):** `a_helpers.cpp:21,32,56-57`
  write-only `spilledLength`/недостижимая ветка; ref `100032B0.asm`
  `0x100032f1`, `0x10003322`, `0x10003338-0x1000333e`; C4700 принят как
  reference-shape дефект.
- **§8.42 ABORDAGE_LOADER (B15-m02):** запись `d_path.cpp:9-59` уже была;
  правило уточнено на `2, 5` (dead `spilledLength` + reference `goto found`/`fail`,
  `10003190.asm`).
- **§8.54 FORT_CANNON (B23-m03):** `c_path.cpp:12-62` `spilledLength`/dead branch
  + `goto found`/`fail`; ref `10002E50.asm` `0x10002ed4-0x10002ede`;
  `FindMarker` 100.00%.
- **§8.18 RANSACK / §8.21 TARGET (B07-F10):** `RANSACK/d_path.cpp:14-64`
  (`spilledLength`, `goto fail/found`) и `TARGET/b_path.cpp:11-61`
  (`remainingLength`, `goto fail/found`); ref `1000BA60.asm` / `10001450.asm`
  (dead test + shared forward exits), обе строки 100.00%.
- **§8.10 NAVIGATOR (B09-m2):** `h_mapui.cpp:501,505` `links_done` и
  `:1025,1039,1046,1063,1070,1077` `found`; ref `10008260.asm` / `100089D0.asm`,
  обе строки 100.00%.
- **§8.26 XWINDOWS / §8.27 WS_BACKGROUND / §8.50 WS_BUTTON /
  §8.60 WS_EDITSTRING / §8.69 WSPOPUP (B16-m3, B16-N2):**
  `WS_EDITSTRING.cpp:136,294` `visibleText[0x200]` (`100012F0.asm` `sub esp,218h`,
  `10001AE0.asm` `sub esp,208h`); локальные `size[2]`/`screenSize[2]`
  (`b_background.cpp:246`, `c_list.cpp:44,314`, `WS_BACKGROUND.cpp:259`,
  `e_wspopup.cpp:84`) как API-пара `GetScreenSize(void*)` (`COMMON_H/vapi.h:67`);
  offset/opaque-поля `XWINDOWS.h:71,108`, `WS_BUTTON.h:34,41,47,53`,
  `WS_EDITSTRING.h:37` (`10001170.asm` `0x100011cb mov [esi+0Ch],ebp`);
  `likely_exempt` goto (`c_list.cpp:456,538,588`, `d_manager.cpp:98,105`,
  `WS_BUTTON.cpp:324,353,373,377`, `d_idf.cpp:62,67,77`).
- **§8.67 WS_SLIDER (B17-m03):** `WS_SLIDER.cpp:291` `char text[0x100]` и
  preserved bug #56 `:340-344`; ref `100019C0.asm` `sub esp,114h`,
  `0x10001b7a cmp edx,104h`, `0x10001b82 mov edx,103h`,
  `0x10001b92 rep stosd`, `0x10001ba5 rep movsd`.
- **§8.68 WS_HMENU (B17-m04):** `WS_HMENU.h:54,59,64` `m_pad2`/`m_21D0`/`m_21F4`;
  ref `10001200.asm` `0x10001280 mov [esi+21F4h],1`,
  `0x10001292 mov [esi+21D0h],ebx`, `0x10001298 mov [esi+21D4h],ebx`,
  `0x10001262 lea edi,[esi+21D8h]`.
- **§8.45 FANTOMS / §8.48 l_flare / §8.72 SHADER (B19-20):**
  FANTOMS `a_fantoms.cpp:34,166,175,185` локальные буферы (`10001170.asm`
  `sub esp,10Ch`, `10001530.asm` `sub esp,284h`, `_sprintf` 0x100016d4/0x10001784),
  `d_data.cpp:108,158` `name[0x40]`, `c_ship.cpp:60` `0x20`
  (`100036F0.asm` `0x10003713 cmp ebx,20h`); l_flare `L_FLARE.cpp:38`
  `textureName[256]` (`10001190.asm` `sub esp,100h`); SHADER `g_interface[0xE4]`
  (`100011C0.asm` `0x100013b7 mov ecx,39h`, `rep movsd`) и `pad_180[0x0C]`
  (`m_api` `+0x18C` по `0x100011cd`). SKIP_TIME-исключения уже были в §8.61.
- **§8.84 FALL (B22-F-N1, новая секция):** `b_fall.cpp:79` `dword ids[256]`,
  `:196` `long targets[4]`; ref `10001210.asm` `sub esp,558h`,
  `notes/fall.md:120,182`.
- **§8.85 CANCLOUDS (B18-m03, новая секция):** `CANCLOUDS.cpp:61,173`
  `for (long i = 19; i >= 0; --i)`; ref `10001180.asm` `0x100011f6`
  `mov [var_4],14h`/`0x10001265-0x1000126d` и `100013b0.asm` `0x10001602`
  `mov esi,14h`/`0x10001790-0x10001793`.
- **§8.25 sea:** `SEA.cpp:532,964` `#pragma optimize("y", off/on)` вокруг
  `SEA::Realize`; ref `100015C0.asm` `push ebp; mov ebp,esp; sub esp,17Ch`
  и `rdtsc` `0x10001c36`, `notes/sea.md:153-158`.

## Уже решено / не нарушение

- **B20-m07 (FOUNTAIN):** текущий `FOUNTAIN.h:24-38` уже содержит decimal
  константы `FOUNTAIN_MATRIX_ELEMENT_COUNT`/`FOUNTAIN_SPLASH_VERTEX_COUNT`/
  `FOUNTAIN_FAN_VERTEX_COUNT`/`FOUNTAIN_CENTER_VERTEX_INDEX`/
  `FOUNTAIN_ATLAS_*`; `FOUNTAIN.h:145` использует
  `m_matrix[FOUNTAIN_MATRIX_ELEMENT_COUNT]`, `b_mesh.cpp` — именованные
  константы (FOUNTAIN 23/23, 100.00%); §8.56 это документирует.
- **TOWN B05-F02:** в §8.9 исправлены устаревшие строки `trade.cpp` на
  текущие `:379,380,381-383,566-567,574,803` (и `:379,803`, `:566,574` в
  пояснении). В `notes/town.md` ссылки уже актуальные.
- **`#pragma optimize` в FORT_CANNON/WSPOPUP/DEMOLOGIC/WS_*/XWINDOWS:**
  grep по текущим исходникам этих модулей не находит ни одного `#pragma`;
  остаётся только SEA (`SEA.cpp:532,964`), оформлено в §8.25.
- **CANNON-05:** текущие `notes/cannon.md:5,32-43` уже содержат актуальные
  32 variables/0 issues, 70/145/32/207/5, 81 blind CRT/library, gap 3
  (0 non-padding); §8.46 согласован. Единственный хвост — устаревшая ссылка
  `CANNON.h:193` в bug-log `#169` (`docs/original-engine-bugs.md:2289`), это
  BUGLOG-AUDIT, не style-audit.
- **B16-N2:** `likely_exempt` goto (`c_list.cpp:456,538,588`,
  `d_manager.cpp:98,105`, `WS_BUTTON.cpp:324,353,373,377`, `d_idf.cpp:62,67,77`)
  теперь перечислены в §8.26/§8.50/§8.69.

## Осталось открытым / вне области STYLE

1. **B13-22 (ACTION_EDITOR source snippet в отчёте):** текущий
   `reports/reccmp/ACTION_EDITOR.json` всё ещё содержит source-snippet
   `sd1_source/QUEST_EDITOR/quest_file.cpp` для `QUEST_FILE::ReadHeader` вместо
   `sd1_source/ACTION_EDITOR/action_quest.cpp:123-147`. Требуется исправить
   приоритет в `tools/reccmp/add_source.py` и перегенерировать JSON/HTML
   отчёты (report/catalog owner); в docs-only STYLE-задаче файлы reports/tools
   не меняются.
2. **Синхронизация notes (владелец notes):**
   - `notes/boarding.md:155-156` ещё говорит «not yet listed in §8.19» —
     после этой правки §8.19 содержит pragma-строку; нужно обновить notes.
   - `notes/sea.md:157-158` ещё говорит «not yet documented in §8.25» —
     §8.25 теперь содержит directive-абзац.
3. **BUGLOG-AUDIT:** `#169` ссылается на `CANNON.h:193`, актуальная строка 204.
4. **Отложенные косметические очистки (исходники не менялись по условию
   задачи):** замена reference-литералов на именованные константы в SAIL,
   FANTOMS `c_ship.cpp:60`, CANCLOUDS `19`, `WS_SLIDER` `text[0x100]`,
   `WS_EDITSTRING`/`WS_BUTTON`/`XWINDOWS`/`WS_HMENU` offset-имена и т.п. — зарегистрированы как ref-backed
   исключения; при следующей правке модулей их можно заменить с пересборкой и
   проверкой reccmp.

## Проверки

- `style_rules_scan.py --module CANCLOUDS FALL ADDRESS_MAKER --include-exempt`
  (read-only): `candidate=0`, `likely_exempt=37` (9/15/13), `approved_exception=0`.
- Изменены только `docs/style-rules-audit.md` (UTF-8, LF) и создан
  `reviews/STYLE.md`; `git status --short -- docs/style-rules-audit.md
  reviews/STYLE.md` показывает только эти файлы; исходники/reports/notes не
  изменялись. Сборки/reccmp не запускались (исходных изменений нет, просадок
  быть не может; текущие строки и ref-адреса сверены с canonical
  `reports/reccmp/*.json` и `ref/rea/ida/<T>/asm`).
- В `docs/style-rules-audit.md` §9.3/§9.4 обновлены только ссылки на диапазон
  секций (`8.1-8.85`) и сделана оговорка, что 8.80-8.85 — manual ledger
  entries с `candidate=0`/`likely_exempt`; исторические числа сканера не
  менялись.
