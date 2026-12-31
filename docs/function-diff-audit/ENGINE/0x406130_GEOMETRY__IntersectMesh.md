# ENGINE — `GEOMETRY::IntersectMesh` (`0x406130`)

- **Модуль:** ENGINE
- **Функция / адрес:** `GEOMETRY::IntersectMesh`, `0x406130`
- **Совпадение:** 94.074074% (`reports/reccmp/ENGINE.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Четыре hunk'а — коммутативные перестановки x87-операндов (`a*b` ↔ `b*a`) и порядок сохранения результата `GeometryVec3::Set`; все условия, константы и вызовы совпадают.
- **Наш исходник:** `sd1_source/ENGINE/g07_query.cpp:303-389`
- **Ref-доказательство:** `ref/rea/ida/ENGINE/asm/406130.asm` — константы `-9.999999974752427e-07`/`9.999999974752427e-07` (0x406299), вызовы `GeometryVec3::Set` (0x4062EC), `GeometryScaleVector` (0x406459), `GeometrySubtractVector` (0x406485), `GeometryDot` (0x406493), `GeometryNegateVector` (0x4064D6); финальные записи `g_hitNormal`/`g_hitTriangleIndex=-1`/`g_hitGroupIndex` на 0x4064F8–0x406508.
- **Разбор различий:** Hunk 0: `fld [esp+4c]; fmul [esp+38]` заменено на `fld [esp+38]; fmul [esp+4c]` и `fld [esp+48]; fmul [esp+38]` на `fld [esp+38]; fmul [esp+48]` — те же множители. Hunk 1: переставлены `mov` результата `Set` в `relativeVec` и `fld` `crossRayEdge2`. Hunk 2: снова коммутативные `fld/fmul` в `hitDistance`. Hunk 3: те же вызовы/ветви `dot < 0`, меняется только регистр под указатель результата (`ecx`/`edx`).
- **Эквивалентность поведения:** да — все математические выражения и ветви совпадают; отличия — x87-планировка и регистровый выбор.
- **Рекомендуемое действие / фикс-план:** Оставить как residue.
