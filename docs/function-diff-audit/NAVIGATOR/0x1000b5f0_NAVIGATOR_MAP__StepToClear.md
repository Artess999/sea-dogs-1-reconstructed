# NAVIGATOR — `NAVIGATOR_MAP::StepToClear` (`0x1000b5f0`)

- **Модуль:** NAVIGATOR
- **Функция / адрес:** `NAVIGATOR_MAP::StepToClear`, `0x1000b5f0`
- **Совпадение:** 92.1162% (`reports/reccmp/NAVIGATOR.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Все отличия — относительные адреса переходов и порядок двух целочисленных инструкций для sampleX = halfWidth + ray.x; логика та же.
- **Наш исходник:** `sd1_source/NAVIGATOR/d_map.cpp:158-208`
- **Ref-доказательство:** ref/rea/ida/NAVIGATOR/asm/1000B5F0.asm — вызов StepDir(sub_1000B750) с (1, &probe, from, &dirPoint), проверки gridX/gridY в [0,m_width/m_height], цикл 8 направлений g_dirs (dword_10016318/1001631C), счётчик passes=0x80, повторная инициализация rayPoints=*from (цикл 0x1000b687–0x1000b69e на 8 итераций, копирующий два dword = 8 NAV_POINT), возврат *out=rayPoints[dirIndex] либо probeDir.
- **Разбор различий:** Diff: 1 hunk, O=10/R=9 различающихся инструкций (reports/reccmp/NAVIGATOR_full.json). Единственные несовпадающие участки: в 0x1000b6c8–0x1000b6d4 orig делает mov ecx,ebp; mov edi,[esp+edx*8+0x2c]; add ecx,edi, а recomp — mov ecx,[esp+edx*8+0x2c]; add ecx,ebp; результат одинаков (halfWidth + rayPoints[dirIndex].x). Все остальные несовпадения — только смещения условных переходов на 2 байта (jl/jge/je на 0x1000b63d/0x1000b645/... против 0x1000331d/0x10003325...), число и смысл переходов совпадают; циклы 8/128 и вызов StepDir идентичны.
- **Эквивалентность поведения:** Да. Единственная перестановка вычисляет ту же сумму; ветвления и возвраты совпадают.
- **Рекомендуемое действие / фикс-план:** Оставить как residue.
