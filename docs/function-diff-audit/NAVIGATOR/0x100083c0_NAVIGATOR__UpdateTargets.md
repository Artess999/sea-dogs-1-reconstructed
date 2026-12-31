# NAVIGATOR — `NAVIGATOR::UpdateTargets` (`0x100083c0`)

- **Модуль:** NAVIGATOR
- **Функция / адрес:** `NAVIGATOR::UpdateTargets`, `0x100083c0`
- **Совпадение:** 80.2198% (`reports/reccmp/NAVIGATOR.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Поведенческое расхождение отсутствует: те же проверки mapName/filterEnemies/таймеров/CheckPoint/цепочки; различаются регистры, слот targetIndex и порядок переходов.
- **Наш исходник:** `sd1_source/NAVIGATOR/h_mapui.cpp:557-634`
- **Ref-доказательство:** ref/rea/ida/NAVIGATOR/asm/100083C0.asm — __strcmpi(...,"ocean"), GetEntity(+0xa0) для целей и currentId, SetChainField(+0x150) с аргументами 2/4096/1 и 2/-4097/2, CheckPoint(sub_1000BE40) с (x0,out[4],out[1],y1,0x20,0x18,out); проверки categoryFlags&0x48 и &8, таймеры 4000/0xfa0, масштаб m_worldToMapScale [esi+0x7312c], __ftol ×4.
- **Разбор различий:** Diff: 3 hunk, O=37/R=35 различающихся инструкций (reports/reccmp/NAVIGATOR_full.json). Hunk 1 (0x100083c4–0x10008497) переносит targetIndex из ebx в [esp+0x10], hoists константу 0xfa0 в ebx и меняет порядок загрузки id/ship/флагов; сравнения те же. Важно: при m_filterEnemies!=0 ref переходит на 0x10008559 и загружает неинициализированный var_1C (исходный баг), а recomp аналогично переходит в 0x10009627 и позже читает неинициализированный [esp+0x10] — поведение сохранено, это не расхождение; при m_filterEnemies==0 после цикла targetIndex/m_targetCount используется как индекс m_targets (тот же выход за границу массива в обеих сборках). Hunk 2 (0x100084ef–0x10008523) меняет только расположение слотов current/targetIndex; hunk 3 (0x100085f7–0x10008640) переставляет очистку цепочки/запись highlight*, вызовы CheckPoint с теми же аргументами, ветви visibilityTimer=0 и счётчик цикла.
- **Эквивалентность поведения:** Да. Все условия, вызовы и побочные эффекты совпадают; uninitialized-targetIndex в ветви filterEnemies присутствует в обеих сборках.
- **Рекомендуемое действие / фикс-план:** Оставить как residue; исходный баг сохранён согласно ref.
