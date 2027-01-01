# R-012: перевод LF-only C/C++ файлов в CRLF

## Изменённые файлы

Переведены в CRLF (`\n` -> `\r\n`, без изменения иных байтов, BOM не было, кодировка/порядок строк сохранены):

| Файл | Было | Стало | LF/CRLF |
|---|---|---|---|
| `sd1_source/SAIL/c0_noise.cpp` | LF (65 B) | CRLF (68 B) | 3 |
| `sd1_source/SAIL/c1_noiseIndex.cpp` | LF (39 B) | CRLF (42 B) | 3 |
| `sd1_source/SAIL/c2_colorScale.cpp` | LF (82 B) | CRLF (86 B) | 4 |
| `sd1_source/SAIL/c4_colorScaleLod1.cpp` | LF (72 B) | CRLF (75 B) | 3 |
| `sd1_source/SAIL/c5_scaleReadyLod1.cpp` | LF (42 B) | CRLF (45 B) | 3 |
| `sd1_source/DIALOG_TERMINAL/f_link.cpp` | LF (591 B) | CRLF (615 B) | 24 |
| `sd1_source/drunkard/c_load.cpp` | LF (22 B) | CRLF (23 B) | 1 |
| `sd1_source/FORT_CANNON/d_gun.cpp` | LF (1687 B) | CRLF (1759 B) | 72 |

Проверка: `git ls-files --eol` показывает `w/crlf` для всех 8 файлов, голых LF нет; `git diff --ignore-space-at-eol` по затронутым каталогам пуст (изменён только EOL).

## Сборка и parity

Все цели пересобраны последовательно через `pwsh 7` (`.\tools\recon\build.ps1 -Target <T>`), затем `python tools\reccmp\build_debug_vc6.py --target <T> --skip-build`:

| Цель | Сборка | `.text` parity |
|---|---|---|
| SAIL | ок | `0xe5be` байт на обеих сторонах |
| DIALOG_TERMINAL | ок | `0xa482` байт на обеих сторонах |
| drunkard | ок | `0x7d3c` байт на обеих сторонах |
| FORT_CANNON | ок | `0x87ce` байт на обеих сторонах |

## reccmp --nolib и сравнение с baseline

Живой `reccmp --nolib` для каждой цели; `reports/reccmp/<T>.json` сопоставлен построчно с `%TEMP%\opencode\baseline-style-audit\<T>.json` по полям `address`, `name`, `matching`, `recomp`, `type` и `diff`:

| Цель | Implemented | Accuracy | Progress | Отличия от baseline |
|---|---|---|---|---|
| SAIL | 100.00% (86/86) | 99.99% | 99.99% | 0 |
| DIALOG_TERMINAL | 100.00% (50/50) | 99.50% | 99.50% | 0 |
| drunkard | 100.00% (28/28) | 99.84% | 99.84% | 0 |
| FORT_CANNON | 100.00% (35/35) | 98.70% | 98.70% | 0 |

`reccmp-datacmp --all --verbose`: Issues 0 во всех четырёх целях (SAIL 14 variables, DIALOG_TERMINAL 12, drunkard 0, FORT_CANNON 6).

## Отчёты и линт

- `.\.venv-reccmp\Scripts\python.exe tools\reccmp\update_html.py <T>` выполнен для всех 4 целей (`nolib ok`, `full ok`, обновлены `reports/reccmp/*.html` и `reports/reccmp/index.html`).
- `python tools\reccmp\annotations_lint.py --strict` — без замечаний (exit 0).
- Git-индекс не изменялся, коммитов/пушей нет; другие исходники не тронуты.
