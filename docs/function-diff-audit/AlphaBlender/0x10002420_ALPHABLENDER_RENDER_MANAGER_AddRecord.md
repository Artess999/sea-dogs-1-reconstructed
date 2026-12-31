# AlphaBlender — `ALPHABLENDER_RENDER_MANAGER::AddRecord` (`0x10002420`)

- **Модуль:** AlphaBlender
- **Функция / адрес:** `ALPHABLENDER_RENDER_MANAGER::AddRecord`, `0x10002420`
- **Совпадение:** 85.9838% (`reports/reccmp/AlphaBlender.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** 3 hunk-блока: полностью совпадают поля/константы/вызовы и результаты; отличия — перестановка операндов x87, порядок суммирования одинаковых слагаемых и scheduling (включая разную расстановку `fld`/`fmul`/`faddp`).
- **Наш исходник:** `sd1_source/AlphaBlender/d_render.cpp:67-141`
- **Ref-доказательство:** ref/rea/ida/AlphaBlender/asm/10002420.asm — проверены формулы `TransformRecordVertex` (out x/y/z из `m_origin` и `matrixA`), выдаваемые 3 вершины, кэш `m_cachedA/m_cachedB`, вычисление `m_cached.m[0..14]` (строки матрицы `0..2`, `4..6`, `8..10`, `12..14`), `TransformRecordVertexCached` для 3 вершин, затем `v0[0..1]` среднее и `m_key = (m_transform[2]+m_transform[1])*v0[1]+v0[0]*m_transform[0]+m_transform[3]`, запись `m_record` и `m_count++`. Все константы и все смещения полей совпадают.
- **Разбор различий:** В hunk 0 (0x10002462-0x100024b0) у `TransformRecordVertex` меняется только порядок операндов `fld [ecx]`/`fld [eax+0x84]` — `origin[0]*matrix[0]` и остальные слагаемые те же. В hunk 1 (0x10002557-0x1000261f) и hunk 2 (0x100025d8-0x1000285f) для каждого `m_cached.m` операнды произведений и порядок трёх слагаемых переставлены (например, `out[1]`: orig `B[5]*A[1] + B[1]*A[0] + B[9]*A[2]`, recomp `B[1]*A[0] + B[9]*A[2] + B[5]*A[1]`; `out[4..6]`, `out[8..10]`, `out[12..14]` и `TransformRecordVertexCached` — тот же набор из трёх произведений и те же смещения). Ни один термин/вызов/запись не пропущены; местами переставлены независимые `mov [esi+0x40]`/`mov [esi+0x44]` (кеш-указатели), порядок `fld [edx+...]`/`fld [ecx+...]` и `faddp`; в конце `lea edx,[eax+0xc]` и запись `m_record/m_count` совпадают.
- **Эквивалентность поведения:** Да. Все поля, коэффициенты и набор слагаемых совпадают; различия — compiler x87 operand/stack scheduling (порядок суммирования одинаковых термов), не новая/не пропущенная логика.
- **Рекомендуемое действие / фикс-план:** Оставить как TIE-BREAK/residue; исходник не менять.
