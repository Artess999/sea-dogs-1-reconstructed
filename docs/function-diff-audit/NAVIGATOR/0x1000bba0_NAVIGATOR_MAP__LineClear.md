# NAVIGATOR — `NAVIGATOR_MAP::LineClear` (`0x1000bba0`)

- **Модуль:** NAVIGATOR
- **Функция / адрес:** `NAVIGATOR_MAP::LineClear`, `0x1000bba0`
- **Совпадение:** 75.6098% (`reports/reccmp/NAVIGATOR.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Отличия — меньший кадр (0x14 против 0x1c), перестановка слотов sampleX/curY/stepY/error и регистров; условия, арифметика Брезенхэма и возвраты совпадают.
- **Наш исходник:** `sd1_source/NAVIGATOR/d_map.cpp:324-366`
- **Ref-доказательство:** ref/rea/ida/NAVIGATOR/asm/1000BBA0.asm — sub esp,0x1c; abs(dx/dy) через cdq/xor/sub (0x1000bc00–0x1000bc0f), stepX/stepY через setle/dec/and/dec (0x1000bbd5–0x1000bbe1, 0x1000bbef–0x1000bbfb), clamp 2048 (0x1000bc1d–0x1000bc25), ранний возврат 1 при steps<=0 (0x1000bc32), проверки sampleX/sampleY и m_grid[sampleY*m_width+sampleX] (0x1000bc52–0x1000bc7e), errorX/Y обновления с порогом steps (0x1000bc88–0x1000bca8), возврат 0/1.
- **Разбор различий:** Diff: 1 hunk, O=29/R=31 различающихся инструкций (reports/reccmp/NAVIGATOR_full.json). Recomp использует sub esp,0x14 (на 8 байт меньше) и переставляет локальные слоты: startY/sampleY/curY переезжают между [esp+0x30]/[esp+0x28]/[esp+0x2c] и [esp+0x34]/[esp+0x30]/[esp+0x28], stepX/stepY — между [esp+0x38]/[esp+0x14] и [esp+0x2c]/[esp+0x30]; в 0x1000bc00–0x1000bc06 orig выбирает ecx=absDx, recomp — ebx=absDx (0x1000370c–0x10003712), что меняет только имена регистров. Все abs/setle/clamp/проверки границ/ErrorX>steps/ErrorY>steps и возвраты 1/0 совпадают; дополнительный повтор `test esi; jle` в recomp (0x10003758) — результат развёрнутого цикла при том же раннем условии steps<=0.
- **Эквивалентность поведения:** Да. Реализация Брезенхэма и все ветви/возвраты идентичны; различия — размер кадра, слоты и регистры.
- **Рекомендуемое действие / фикс-план:** Оставить как residue.
