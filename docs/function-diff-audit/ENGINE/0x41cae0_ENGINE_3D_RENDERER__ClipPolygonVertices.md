# ENGINE — `ENGINE_3D_RENDERER::ClipPolygonVertices` (`0x41cae0`)

- **Модуль:** ENGINE
- **Функция / адрес:** `ENGINE_3D_RENDERER::ClipPolygonVertices`, `0x41cae0`
- **Совпадение:** 88.785047% (`reports/reccmp/ENGINE.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Семь hunk'ов — перераспределение регистров/stack-слотов, адресная арифметика вершин (stride 0x20), x87-перестановки и порядок вычисления каналов в LerpColor с теми же масками; все ветви и `__ftol` совпадают.
- **Наш исходник:** `sd1_source/ENGINE/g12_math.cpp:374-488`
- **Ref-доказательство:** `ref/rea/ida/ENGINE/asm/41CAE0.asm` — ref и recomp работают с массивом `ENGINE_TL_VERTEX` stride 0x20 (`add edx,0x20` на 0x41CB24, `add ebp,0x20` на 0x41CBAF, `shl reg,5`), поля: x+0/y+4/z+8/rhw+0xc/color0+0x10/color1+0x14/u+0x18/v+0x1c; `LerpColor` маски 0xFF/0xFF00/0xFF0000/0xFF000000 (ref: alpha, blue, red, green; recomp: alpha, green, blue, red — каждая компонента использует свою маску и endpoint); две формулы `blend = curDist/(curDist-prevDist)` (0x41CBD4/0x41CBCA) и `blend2 = nextDistance/(nextDistance-secondPrevDistance)`; условия `curDist > g_d_zero`, `prevDist <= g_d_zero`, `nextDist <= g_d_zero`, циклы сдвига вершин, `i+=2`/`i+=1`, возврат `vertexCount`.
- **Разбор различий:** Hunk 0–2: `prevIndex`/`firstIndex` в разных регистрах, `poly`/плоскости/vertex arrays по другим stack-слотам; в первом hunk `fld`/`st` для `curDist/prevDist` те же; LerpColor меняет порядок каналов, но итоговый color-slot собирается из тех же компонент. Hunk 3–5: перестановки `fsubr/fdivp` при вычислении `blend2` дают ту же формулу; цветовые каналы снова идут в другом порядке с теми же масками; все `__ftol` и записи `m_clipU/V/color` совпадают. Hunk 6: условие `curDist > 0` и смещение `i`/`j` имеют те же цели.
- **Эквивалентность поведения:** да — проверить математику/ветви/возврат: семантика отсечения полигона и интерполяции идентична; отличия — раскладка locals/регистров и порядок независимых компонент.
- **Рекомендуемое действие / фикс-план:** Оставить как residue.
