# NAVIGATOR — `NAVIGATOR::UpdateCompass` (`0x10006510`)

- **Модуль:** NAVIGATOR
- **Функция / адрес:** `NAVIGATOR::UpdateCompass`, `0x10006510`
- **Совпадение:** 83.1541% (`reports/reccmp/NAVIGATOR.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Расхождение — меньший на 4 байта кадр и перестановка локальных слотов/регистров; все тригонометрические константы, циклы, вызовы и строка "target2" совпадают.
- **Наш исходник:** `sd1_source/NAVIGATOR/h_mapui.cpp:41-160`
- **Ref-доказательство:** ref/rea/ida/NAVIGATOR/asm/10006510.asm — кадр sub esp,0x220 (у нас 0x21c), константы 1.04719758, 0.0349065848, 63.0 (double), 0.10471976, 2pi, 0.159154943, pi, 4.71238898, 0.05, 0.2, вызовы DrawProjectedTriangles через [edx+0x30], SetRenderState [edx+0x6c], GetEntity [edx+0xa0], PlaySoundByName("target2",0,0) через [eax+4].
- **Разбор различий:** Diff: 4 hunk, O=47/R=47 различающихся инструкций (reports/reccmp/NAVIGATOR_full.json). Hunk 1 (0x10006510–0x10006531) уменьшает кадр 0x220→0x21c из-за переиспользования одного 4-байтного слота; hunk 2 (0x10006538–0x100067cc) меняет только смещения локальных слотов endX/endY/centerX/centerY и регистры (например, [esp+0x1c] против [esp+0x24], [esp+0xc] против [esp+0x14]) при вычислении cos/sin, цвета и нормализации; порядок и константы совпадают. Hunk 3 (0x1000680d–0x1000685a) — те же ветви проверки dx==0, atan(ratio), targetX>shipX (1.5707963 против 4.71238898), вычитание pi и нормализация с теми же трюками __ftol/trunc; отличаются только слоты shipScreenX/Z/angle и регистры. Hunk 4 (0x100068eb–0x10006909) — та же проверка |relativeBearing−m_compassAngle|<0.05 и alpha<0.2, запись alpha=1 и PlaySoundByName("target2",0,0), затем SetRenderState(0x1b,0).
- **Эквивалентность поведения:** Да. Все ветви, константы, вызовы и поля совпадают; лишь 4-байтное отличие кадра и перестановка временных слотов/регистров.
- **Рекомендуемое действие / фикс-план:** Оставить как compiler tie-break residue.
