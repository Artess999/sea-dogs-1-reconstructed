# ENGINE — `ENGINE_LIGHT_ITEM::ApplyDiffuse` (`0x416990`)

- **Модуль:** ENGINE
- **Функция / адрес:** `ENGINE_LIGHT_ITEM::ApplyDiffuse`, `0x416990`
- **Совпадение:** 97.339246% (`reports/reccmp/ENGINE.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Один hunk — перестановка x87-умножений/сложений при вычислении `world` и планировка push'ей вокруг `GEOMETRY::TraceModel`; смещения матрицы и аргументы вызова те же.
- **Наш исходник:** `sd1_source/ENGINE/g10_light.cpp:58-224`
- **Ref-доказательство:** `ref/rea/ida/ENGINE/asm/416990.asm` — ref 0x416C3E–0x416CD8: те же коэффициенты `[edi+0x94/0x84/0xa4/0xa8/0x88/0x98/0xac/0x8c/0x9c]` и `[edi+0xb4/b8/bc]`, push'и `outNormal`, флаг 1, `&scratch`, `&world`, `&x`, `layerSlot`; recomp меняет порядок `fld/fmul/faddp` и переносит `push`/`lea` между x87-инструкциями, но сохраняет те же 6 аргументов и target `GEOMETRY::TraceModel` (0x416CDD). Прочие ветви `flags&1&&mode&1`, `flags&2||mode&2`, циклы submesh/vertex и записи `m_color/m_specular` совпадают.
- **Разбор различий:** Hunk содержит только x87-перестановки (коммутативные множители и порядок суммирования) и сдвиг push'ей; вычисленные `world.x/y/z` и аргументы вызова те же. Лишних/отсутствующих вызовов и констант нет.
- **Эквивалентность поведения:** да — та же формула трансформации, тот же TraceModel и те же ветви освещения; отличия x87/scheduling.
- **Рекомендуемое действие / фикс-план:** Оставить как residue.
