# FINAL-SYNC — закрытие реестра §7 и финальная проверка

- **Дата:** 2027-01-01
- **Роль:** fixer / интегратор
- **Область:** `docs/decompilation-review.md` (§1, §6.1–§6.7, §7) и этот отчёт.
  `docs/INDEX.md` не менялся — текущие значения уже совпадают с метриками
  (`4627 / 4627`, `99.36% / 99.36%`, `50 closed`, `55 in progress`).
- **Ограничения соблюдены:** исходники, `reports/`, `notes/`, `reccmp/`,
  `tools/`, другие docs не менялись; сборки/коммиты не выполнялись;
  git-индекс не трогался (пуст).

## 1. Прочитанные входы

Отчёты: `reviews/NOTES-A..E.md`, `reviews/STYLE.md`, `reviews/EOL.md`,
`reviews/R017-suspicions.md`, `reviews/BUGLOG-AUDIT.md`,
`reviews/R015-catalogue.md`; `docs/decompilation-review.md` §1–§7;
`docs/INDEX.md`, `plan.md`, `README.md`, `docs/unmarked-debt.md`.

## 2. Итоговая таблица статусов R-001..R-018

| R-id | Итоговый статус | Основание / остаток |
|---|---|---|
| R-001 | **closed** | Все 5 `LIBRARY`-маркеров CRT startup добавлены (`STATUS` 0x1001471d, `FANTOMS` 0x10005422, `MAP` 0x100128dc, `WS_BACKGROUND` 0x10002400, `WS_BUTTON` 0x10001d06); `function_count` 228/41/198/18/15; отчёты перегенерированы, notes/INDEX согласованы. |
| R-002 | **closed** | Живой `reccmp-datacmp --target CORE --all --verbose`: `Variables: 76. Issues: 0`, exit 0; CORE 114/114, 98.877374%; notes/core синхронизированы. |
| R-003 | **closed** | AUDIT-GAPS-P0: все 7 non-padding gap-строк — padding/switch-таблицы или размеченные тела; `blindspots` 94 gap-строки / 0 non-padding; `structure_only_strong: []`. |
| R-004 | **closed** | BUGLOG-AUDIT: все MAJOR bug-log-находки покрыты записями/расширениями `docs/original-engine-bugs.md` #390–#523 (522 записи #1..#523 с намеренным пропуском retired #39); поведение preserved. |
| R-005 | **closed** | BUGLOG-AUDIT: dtor/uninitialized после failed Init и unchecked API NULL покрыты #395–#523 (включая R-017 #510–#523). |
| R-006 | **closed** | Sibling-охват #15/#89/#252–#254 проверен: все пять записей включают `INTRODUCTION` и `INTRODUCTION_NEW` с адресами/asm; правок не требовалось. |
| R-007 | **closed** | STATUS `LOCALIZED_PATH::ResolveIni` теперь 100.00% после пересборки формой ISLAND (ниже 100% остаётся только документированный `STATUS::Execute` 98.92%, notes/status.md); `notes/ENGINE.md` `Realize_Layers` приведён к фактическим 99.79%; `notes/fire1.md` описывает фактические 98.895% eff и spill-order. |
| R-008 | **closed** | Ошибочная запись #39 отсутствует (заголовки 38→40; номер retired, без перенумерации), #37 (`RANSACK` `RansackPath::ResolveApp`) сохранена; notes/menu согласованы. |
| R-009 | **closed-residual** | Notes синхронизированы (NOTES-A..E + ранее STATUS/CORE/B15), TOWN/MAP/INTRODUCTION актуальны, исторические pass-блоки помечены. Остаток: хвостовой пробел `notes/map.md:2154` (`git diff --check`), на reccmp не влияет. |
| R-010 | **closed** | DECISION-ARTIFACTS: CANNON_ENTITY/CANNON → `GAME_ENTITY` (70/70, 98.91%), SKIP_ENTITY → `SHIP`/`m_state.m_speed.z` (37/37, 99.99%); ENGINE overlays/API mirrors и SKIP_TIME_WORLD_DATA gaps — доказанные ref-backed исключения (style-audit §8.3/§8.61). |
| R-011 | **closed** | DECISION-ARTIFACTS: Boarding dead-code guard/returns, UB `WS_SLIDER::SetValue` (#509), write-only locals MAP — ref-backed исключения style-audit §8.19/§8.4/§8.67; потерь строк reccmp нет. |
| R-012 | **closed** | EOL: 8 LF-only файлов переведены в CRLF без изменения содержимого; `SAIL`, `DIALOG_TERMINAL`, `drunkard`, `FORT_CANNON` пересобраны последовательно, `.text` parity OK (0xe5be/0xa482/0x7d3c/0x87ce), живой `reccmp --nolib` построчно 0 отличий от baseline, datacmp 0 issues. |
| R-013 | **closed** | STYLE: `docs/style-rules-audit.md` §10 + §8.83/§8.84/§8.85 и записи §8; `#pragma` (SEA §8.25, в остальных модулях отсутствуют), `FOUNTAIN`, B13-22 (ACTION_EDITOR report исправлен), notes-ссылки boarding/sea, #169 (`CANNON.h:171`) закрыты. Отложенные косметические константы/имена — зарегистрированные ref-backed исключения. |
| R-014 | **closed-residual** | Notes-счётчики/folded-имена/line refs синхронизированы (NOTES-A..E), #169 исправлен. Остаток: исторические `DT_PATH`/классификация #36 и часть старых `файл:строка` в `docs/original-engine-bugs.md` — принятый документационный долг (на поведение/reccmp не влияет). |
| R-015 | **closed** | R015: `docs/unmarked-debt.md` обновлён (10,368/10,266/102; ref_inventory 105/105 exit 0; blindspots 20,669/17,174/0 Ghidra-only, 94 gaps/0 non-padding); TOWN 35/178 и MAP 54/217 CRT-only `LIBRARY` drift доказанно — link-closure ограничение full-отчёта (`LIB-DIFF`, ref-only 0xc1c7b); WS_LIST 15 STRING/0 vars/datacmp 0; B13-12/B12-m01 в notes; B13-22 исправлен; аннотации/исходники не менялись, `--nolib` строки без изменений. |
| R-016 | **accepted** | 193 raw / 183 effective строк ниже 100% (55 in-progress: 191 raw / 183 eff; 2 raw-строки — FIRE1/PLANE с effective 100%), 33 approved asm, 413 style candidates; остатки — compiler/source-shape residue с разбором в notes. |
| R-017 | **closed-residual** | R017: все 37 подозрений разобраны (17 a, 4 a-уже, 13 b, 3 c); (a) внесены в bug-log #510–#523 и дополнения #61/#94/#111/#114/#178/#202/#239/#357. Класс (c) остаётся принятым ограничением: повторные OpenFile/Load Cinema, NSEA BuildPatch cap 8704, NSEA failed-Init m_service, Fish Spawn capacity, shelf simultaneous instances — нужны runtime-трассы/доказательство достижимости. |
| R-018 | **closed** | Правки поглощены и проверены remediation-батчем (bug-log #390–#523, style-audit §10, notes sync, EOL 4 цели пересобраны/отчёты обновлены); рабочее дерево uncommitted, git-индекс пуст; коммит/пуш — по явной команде владельца. |

Открытых `open`/`decision` пунктов в реестре нет: всё либо закрыто, либо
явно оформлено как принятый остаток/ограничение (`closed-residual`/`accepted`).

## 3. Что изменено в docs/decompilation-review.md

- **§1:** текущие метрики 4627/4627, 99.362511%/99.362511%, 193 raw/183 eff;
  closed 50 / in progress 55 сохранены; style candidates 413.
- **§6.1:** текущая метрика проекта (4627/4627, 99.362511%, raw sum
  4597.326406 / eff 4597.503399, 193/183) с явным указанием baseline-снимка
  (4632/4632, 99.361729%, 194/184).
- **§6.2:** статусы BLOCKER B04-B1/B19-01 переведены в «закрыто» с
  фактическими аннотациями/`function_count`; добавлено примечание о MAP/WS_*.
- **§6.3:** добавлен статус remediation (все MAJOR покрыты #390–#523,
  формулировки таблиц — снимок ревью).
- **§6.4:** добавлены статусы закрытия (NOTES/EOL/STYLE/R015/R-017); убраны
  устаревшие утверждения про LF-only, некаталогизированные `#pragma`, B13-22,
  stale unmarked-debt counts; остаточный документационный долг bug-log
  отмечен явно.
- **§6.5:** все P0/P1/P2 переведены в статус «закрыто», перечислены только
  принятые остатки.
- **§6.6:** обновлены числа (193/183) и статус закрытых исключений B04-M1/
  B01-F2/B20-M02; обновлён статус style-исключений.
- **§6.7:** обновлены ограничения ревью (remеdiация пересобрала 4 EOL-цели и
  закрыла B04-M1), R-017, startup-маркеры (закрыто), unmarked-debt (закрыто),
  baseline-vs-текущие метрики, финальное состояние рабочего дерева.
- **§7:** обновлена легенда статусов и все 18 строк R-001..R-018 фактические
  статусы/доказательства.

## 4. Финальные проверки (read-only)

| Проверка | Результат |
|---|---|
| `python tools\recon\project_totals.py` | 105 targets, function_count/rows 4627/4627, implemented 4627 (100%), raw sum 4597.326406, effective sum 4597.503399, Accuracy/Progress **99.362511%**, below 100 raw/eff **193/183**, closed 50 / in progress 55. README не изменился (`git diff -- README.md` пуст). |
| `git diff --name-only` | 97 файлов: 3 docs (`original-engine-bugs.md`, `style-rules-audit.md`, `unmarked-debt.md`), 85 `notes/*.md`, 8 `sd1_source/` EOL-файлов (`SAIL/*` 5, `DIALOG_TERMINAL/f_link.cpp`, `drunkard/c_load.cpp`, `FORT_CANNON/d_gun.cpp`), `tools/reccmp/add_source.py`; неожиданных путей нет. Untracked: только `reviews/*.md` (10 входных отчётов + этот). |
| git-индекс | пуст (`git diff --cached --name-only` пусто); коммитов/пушей не было. |
| `python tools\reccmp\annotations_lint.py --strict` | exit 0, замечаний нет. |
| `git diff --check` | exit 2: единственное замечание — хвостовой пробел в `notes/map.md:2154` (добавлен NOTES-A; `notes/` вне области FINAL-SYNC). У `docs/decompilation-review.md` и `reviews/FINAL-SYNC.md` замечаний нет. |
| R015 / EOL reccmp | R015 не менял аннотации/исходники; отчёт `ACTION_EDITOR.json` перегенерирован с `action_quest.cpp:123-147`, accuracy 99.858156%, 47/47 без потерь. EOL: 4 цели пересобраны, `.text` parity OK, `--nolib` построчно совпадает с baseline (SAIL 86/86 99.99%, DIALOG_TERMINAL 50/50 99.50%, drunkard 28/28 99.84%, FORT_CANNON 35/35 98.70%). `project_totals.py` подтверждает отсутствие просадок. |
| `docs/INDEX.md` / `plan.md` | `INDEX.md`: 4627/4627, closed 50, in progress 55, Accuracy/Progress 99.36%/99.36% — совпадает с `project_totals.py`; `plan.md` per-target метрик не содержит, противоречий нет. `INDEX.md` не редактировался. |
| bug-log | 522 записи, `1..523` без #39 (намеренный пропуск), дублей нет; #169 → `CANNON.h:171`. |
| marker_audit (read-only) | 10,368 code markers / 10,266 on start / 102 off-start; 0 data-side в чужой секции — совпадает с `docs/unmarked-debt.md`. |

## 5. Открытые/принятые остатки и наблюдения

1. **R-017 класс (c)** — недостаточно доказательств достижимости (повторные
   `CINEMA::OpenFile`/`Load`, `NSEA::BuildPatch` capacity 8704, `NSEA::Realize`
   failed-Init `m_service`, `FISH::Spawn` capacity, `shelf` simultaneous
   instances); нужны runtime-трассы/статический cap-анализ. В bug-log не
   вносились (осознанно).
2. **Документационный долг bug-log (R-014 residual)** — в нескольких
   исторических записях `docs/original-engine-bugs.md` остались старые имена
   классов/line refs: #35 (`DT_PATH` вместо `LOCALIZED_PATH`), #36 (устаревшая
   классификация `ResolveAt` как non-void UB), часть `файл:строка` в #3/#45/
   #50/#182/#188/#189/#247–#251/#300–#302/#355. На поведение/reccmp не влияют;
   правились бы в отдельной bug-log задаче.
3. **TOWN/MAP full-report CRT-only `LIBRARY` маркеры** (35/178 и 54/217) —
   доказанное link-closure ограничение (`LIB-DIFF`, ref-only `0xc1c7b`), не
   долг; `--nolib` метрики (TOWN 210/210, MAP 198/198) не затронуты.
4. **`land_sector` `g_unusedConst*`** — сохранённая reference data-shape форма
   (`datacmp` 29/0); переименование в `unk_*` при желании — source+annotation
   rename с пересборкой.
5. **Отложенные косметические константы/имена** — ref-backed исключения
   style-audit; замена возможна при следующей правке модулей с пересборкой.
6. **`notes/map.md:2154`** — хвостовой пробел (git diff --check); вне области
   FINAL-SYNC, рекомендуется убрать владельцу notes.
7. **Коммит/пуш** — не выполнялись; все remediation-правки uncommitted,
   git-индекс пуст. Требуется review/commit по явной команде владельца
   (правила репозитория требуют независимого review батча — организует owner).
