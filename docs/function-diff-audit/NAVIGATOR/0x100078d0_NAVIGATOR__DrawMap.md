# NAVIGATOR — `NAVIGATOR::DrawMap` (`0x100078d0`)

- **Модуль:** NAVIGATOR
- **Функция / адрес:** `NAVIGATOR::DrawMap`, `0x100078d0`
- **Совпадение:** 81.1075% (`reports/reccmp/NAVIGATOR.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Все различия — локальные слоты, регистры и порядок x87-вычислений; поля карты/целей, константы, циклы и все вызовы отрисовки совпадают.
- **Наш исходник:** `sd1_source/NAVIGATOR/h_mapui.cpp:690-940`
- **Ref-доказательство:** ref/rea/ida/NAVIGATOR/asm/100078D0.asm — вызовы GetRenderState/SetRenderState (+0x70/+0x6c), BuildQuadU (sub_10003140), BuildQuadU2 (sub_10003280), BuildQuadRot (sub_100033C0), BuildRotatedQuad (sub_10003500), RemoveTarget (sub_10008260), DrawProjectedTriangles (+0x30), GetEntity (+0xa0), GetFloat (+0x2c), __ftol; константы 1.2732395, 0.69006699, 0.30292219, 0.78539816, 7.5, 4.5, 3.0, 0.94, 0.0635, 800.0, 256.0, 4.0, 2.02, 0.05 и др.
- **Разбор различий:** Diff: 8 hunk, O=117/R=115 различающихся инструкций (reports/reccmp/NAVIGATOR_full.json). Hunk 1 (0x100078fb–0x10007960) меняет слоты и регистры в цикле GetRenderState/SetRenderState. Hunk 2 (0x10007977–0x10007a57) — слоты локальных endX/endY/centerX/centerY и регистры при cos/sin и выборе цвета; константы совпадают. Hunk 3 (0x10007b83–0x10007c34) и hunk 4 (0x10007c81–0x10007d02) — слоты/регистры вокруг BuildQuadU/BuildQuadU2/BuildQuadRot, __ftol и DrawProjectedTriangles; все вызовы и аргументы те же. Hunk 5 (0x10007d52–0x10007e69) — инверсия layout ветвей проверки target/visibilityTimer, direct-load 4 полей [ebp+0x72f78..0x72f84] (те же markerRect/viewVel), проверки radius/flagColor и порядок x87. Hunk 6 (0x10007f05–0x1000801d) переставляет аргументы BuildRotatedQuad и ветви выбора текстуры маркера/цвета, сохраняя cls>=classCount, categoryFlags&8, alphaByte*255 и 5-кратный цикл цвета. Hunk 7 (0x1000802d–0x1000804d) — два вызова DrawProjectedTriangles с той же текстурой. Hunk 8 (0x100080be–0x100081a8) переставляет x87-операции поворота компаса (0.0635, 800.0, sin/cos), сохраняет memcpy 8 dword (rep movsd), два вызова DrawProjectedTriangles с m_windTexture и цикл восстановления render state.
- **Эквивалентность поведения:** Да. Ни один объектный offset/константа/вызов/ветвь не пропали; различия — stack-slot layout, выбор регистров и порядок вычислений x87.
- **Рекомендуемое действие / фикс-план:** Оставить как compiler tie-break residue.
