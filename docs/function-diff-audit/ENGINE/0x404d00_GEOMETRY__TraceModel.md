# ENGINE — `GEOMETRY::TraceModel` (`0x404d00`)

- **Модуль:** ENGINE
- **Функция / адрес:** `GEOMETRY::TraceModel`, `0x404d00`
- **Совпадение:** 48.913043% (`reports/reccmp/ENGINE.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Два больших hunk'а — кадр 0x84 против 0x78, перестановка stack-слотов locals/аргументов, регистровое распределение и x87-планировка; все вызовы и проверки фильтров/флагов совпадают.
- **Наш исходник:** `sd1_source/ENGINE/g07_query.cpp:408-677`
- **Ref-доказательство:** `ref/rea/ida/ENGINE/asm/404D00.asm` — вызовы `SERVER::GetCoreIndex` (0x404d17), `LAYER::GetEntity` (0x404dbc), `GEOMETRY::TraceBsp` (0x405033, 0x4054A1), `GEOMETRY::TraceMeshTriangles` (0x4050BF, 0x405519), `GEOMETRY::IntersectMesh` (0x4050E3, 0x405543); фильтры: `m_serviceId` +8 / `m_id` +4 / `m_linkId` +0x34; биты flags 8/0x10/0x18; константа 999.9990234375f в начале/возврате; `m_useTriangleScan` +4 у `GeometryModelData`.
- **Разбор различий:** Hunk 0: меньший frame и другие слоты под `modelSlot`, `flags`, `idList`, `filterCount`, `extraFilter`, `startLocal/endLocal`; точки ветвления 0x404E75/0x404E89/0x404E99/0x404FA6/0x405101 совпадают с 0x416801/0x416815/0x416825/0x41692D/0x416A6D по смыслу. Hunk 1: та же последовательность проверок фильтра (0x405153/0x405176), switch 8/0x10/0x18 (0x4051AB–0x40521E), проверка флагов useCache/useMesh (0x4052E6–0x405301), вызовы TraceBsp/TraceMeshTriangles/IntersectMesh и запись `*objectIdOut`. Отличия — выбор регистров (eax/ebx/edx/edi/esi), x87-порядок скалярных произведений и повторные загрузки `tri->index`/указателей; смещения полей и константы не изменились.
- **Эквивалентность поведения:** да — проверены все условия фильтрации, порядок ветвей BSP/треугольного сканирования и все 8 call target'ов; поведение идентично.
- **Рекомендуемое действие / фикс-план:** Оставить как residue.
