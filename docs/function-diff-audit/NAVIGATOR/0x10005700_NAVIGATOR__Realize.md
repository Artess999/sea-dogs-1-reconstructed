# NAVIGATOR — `NAVIGATOR::Realize` (`0x10005700`)

- **Модуль:** NAVIGATOR
- **Функция / адрес:** `NAVIGATOR::Realize`, `0x10005700`
- **Совпадение:** 93.8034% (`reports/reccmp/NAVIGATOR.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Отличия только в распределении стековых слотов, порядке вычисления адресов/аргументов и регистрах; все вызовы и строки совпадают.
- **Наш исходник:** `sd1_source/NAVIGATOR/e_entity.cpp:947-1246`
- **Ref-доказательство:** ref/rea/ida/NAVIGATOR/asm/10005700.asm — вызовы _sprintf, __ftol, sub_10003040 (BuildQuadColor), sub_10003650 (UpdateCompassUV), DrawMap(sub_100078D0), UpdateCompass(sub_10006510), RotateCompassUV(sub_10003740), BuildQuad(sub_10002F60), GetItemCount(sub_10009BE0 ×4); vtable +0x174/+0x178 (MeasureCurrentText/DrawCurrentPageText), +0x160 (SetCurrentFontPage), +0x2c (GetFloat), +0x6c/+0x70 (SetRenderState/GetRenderState), +0x30 (DrawProjectedTriangles), +0x124/+0x5c/+0x58; строки "%d", "%.1f", "Cannonballs", "Grapes", "Knippels", "Bombs"; поля m_map.m_speedText/m_windSpeedText; константы 0.5f, 33.0f и offsets -0x2e/+0x2f/+0x31.
- **Разбор различий:** Diff: 7 hunk, O=58/R=58 различающихся инструкций (reports/reccmp/NAVIGATOR_full.json). Hunks 1–5 (0x1000586a–0x10005dfc) меняют только слоты локальных переменных/временных (например, [esp+0x38] против [esp+0x3c], [esp+0x14..0x30] против [esp+0x40..0x34]) и выбор регистров. Hunk 6 (0x10006333–0x10006384) меняет слоты ширин/координат текста. Hunk 7 (0x100063ad–0x100064a3) содержит блок текста скорости/ветра: recomp переставляет вычисления размеров и вызовы _sprintf/__ftol/MeasureCurrentText/DrawCurrentPageText, но сохраняет те же выражения (m_compassCenterX−0x2e, m_compassCenterX+0x2f, m_compassCenterY+0x31, 0.5f, 33.0f), те же форматные строки "%.1f", те же поля m_map.m_speedText/m_windSpeedText и те же 4 вызова MeasureCurrentText/DrawCurrentPageText. Вызовы, аргументы и количество итераций совпадают.
- **Эквивалентность поведения:** Да. Сравнение ref asm и текущего e_entity.cpp:947-1246 показывает полное совпадение всех ветвей, строк, вызовов, полей и арифметики; diff не содержит отсутствующих операций.
- **Рекомендуемое действие / фикс-план:** Оставить как residue; правок исходника не требуется.
