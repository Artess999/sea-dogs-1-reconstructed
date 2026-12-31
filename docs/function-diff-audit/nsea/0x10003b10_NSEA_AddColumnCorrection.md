# nsea — `NSEA::AddColumnCorrection` (`0x10003b10`)

- **Модуль:** nsea
- **Функция / адрес:** `NSEA::AddColumnCorrection`, `0x10003b10`
- **Совпадение:** 74.94% (`reports/reccmp/nsea.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Совпадают `stride = cells*4+2` (в ref байтовый шаг `((2+cells*4)*5*8)`, то есть `stride * sizeof(NSEA_VERTEX)`), init на `cells+1`, прямой и интерполированный проходы, конечный узел и обновление слоёв. Отличия — только регистры/stack-slot layout, `lea` вместо `add`, ориентация переходов и выравнивание.
- **Наш исходник:** `sd1_source/nsea/b_nsea.cpp:1111-1198`
- **Ref-доказательство:** `ref/rea/ida/nsea/asm/10003b10.asm` — `0x10003b10`–`0x10003b4d` (init/stride), `0x10003b8d`–`0x10003c07` (direct), `0x10003c0c`–`0x10003d10` (interpolated), `0x10003d16`–`0x10003d44` (end node), `0x10003d57`–`0x10003d7e` (layer update).
- **Разбор различий:** Один hunk (`194` ref / `195` recomp инструкций). Инициализация пишет те же `normal.z=0`, `pos.y=m_origin.y`, `normal.x=0` с байтовым шагом `((cells*4+2)*40)` и `cells+1` итерациями. Прямой проход: `endZ = z + cells`, для `row = z..endZ` индекс `(row & (dim-1))*dim + (x & (dim-1))`, добавляются `m_height.m_re`, `m_normal.m_re`, `m_normal.m_im`; в recomp `row/x` распределены по другим регистрам, но условие `row <= endZ` и `vertex += stride` сохранены. Интерполяция: `grid=*gridBase`, `shift=layer-lod`, `factor=1<<shift`, `startZ=z>>shift`, `row=startZ`, `endZ=startZ+(cells>>shift)`, `startX=x>>shift`, `inv=1.0f/factor`; для каждой строки `n0`/`n1` берутся по `(row&mask)*dim+(startX&mask)` и `((row+1)&mask)*dim+(startX&mask)`, считаются `dh/dnx/dnz`, внутренний цикл `k=factor` с `vertex += stride`, затем конечный узел по `endZ`. Все поля и знаки совпадают; отличаются только слоты `[esp+...]`, порядок загрузок в регистры и кодировка переходов; отсутствующих вызовов/ветвей/констант нет.
- **Эквивалентность поведения:** Да — операции, границы циклов, индексация и side effects идентичны.
- **Рекомендуемое действие / фикс-план:** Оставить как compiler tie-break/residue.
