# NAVIGATOR — `NAVIGATOR::UpdateGame` (`0x10008e20`)

- **Модуль:** NAVIGATOR
- **Функция / адрес:** `NAVIGATOR::UpdateGame`, `0x10008e20`
- **Совпадение:** 82.2678% (`reports/reccmp/NAVIGATOR.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Все 42 ветви, вызовы, строки и поля совпадают; отличия — перераспределение локальных массивов/CVECTOR-слотов, регистров и планировка x87.
- **Наш исходник:** `sd1_source/NAVIGATOR/h_mapui.cpp:1092-1384`
- **Ref-доказательство:** ref/rea/ida/NAVIGATOR/asm/10008E20.asm — GetTickCount/_srand (sub_1000CB73), Send_Message (+0xb8) с форматами "f"/"ll"/"l", GetEntity (+0xa0), FindResourceHandle (+0x14), IsFriendlyTarget (sub_10008710), FindNearbyPoint (sub_100089D0), Send_Event_For_Reply (+0xbc, MSG_PLANE_SHIP_ORDER "ll"), SendTargetEvent (sub_10008780), PLAYER::GetSkill (sub_10009C50), UpdateEntityTransform (+0x94), SetVec3/SetInt (+0x40/+0x34/+0x38); константы 0.1f/0x3dcccccd, 0.1700000018, 220.0, 0.33333334, 4.0/4.3, 700, 40, 20, 15, 12, 800 и др.
- **Разбор различий:** Diff: 7 hunk, O=152/R=142 различающихся инструкций (reports/reccmp/NAVIGATOR_full.json). Hunks 1–4 (0x10008e20–0x1000923c) переставляют слоты CVECTOR pos/tgtPos, out/outTarget/vec и регистры при вычислении grid snapping/угла/atan, цикле целей и подсчёте friendlyCount; проверки и вызовы GetEntity/FindResourceHandle/IsFriendlyTarget/UpdateEntityTransform/Send_Message/FindNearbyPoint/GetSkill/SendTargetEvent/Send_Event_For_Reply и строки "f"/"ll"/"l"/"ship" совпадают. Hunk 5 (0x100091d7–0x10009223) и hunk 6 (0x10009223–0x1000996c) — самый длинный непарный блок: orig загружает baseX/baseY/baseZ в [esp+0x30/0x38/0x44/0x4c], recomp — в [esp+0x34/0x40/0x44/0x74] (то же содержимое, тот же порядок полей); при этом все формулы, условия cameraActive/pirate/nation/boat/fantomCount и вызовы IsFriendlyTarget/FindNearbyPoint/GetSkill/SendTargetEvent/Send_Event_For_Reply совпадают, x87 fild/fstp/арифметика переставлены, константы и операнды m_currentShip/m_map сохранены. Hunk 7 (0x1000996c–0x10009a4a) меняет только регистры/слоты для tornado-ветви (GetSkill, cos/sin, SetVec3/SetInt) и смещения переходов; список вызовов и строк совпадает полностью.
- **Эквивалентность поведения:** Да. Все ветви, условия, константы, поля и вызовы идентичны; diff не содержит отсутствующих statement.
- **Рекомендуемое действие / фикс-план:** Оставить как compiler tie-break residue.
