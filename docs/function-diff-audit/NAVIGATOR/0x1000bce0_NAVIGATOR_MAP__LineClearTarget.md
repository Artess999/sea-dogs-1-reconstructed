# NAVIGATOR — `NAVIGATOR_MAP::LineClearTarget` (`0x1000bce0`)

- **Модуль:** NAVIGATOR
- **Функция / адрес:** `NAVIGATOR_MAP::LineClearTarget`, `0x1000bce0`
- **Совпадение:** 73.6434% (`reports/reccmp/NAVIGATOR.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Отличия — кадр 0x14 против 0x20, слоты cellValue/error/curY и регистры; все проверки, обновления ошибок и возвраты совпадают.
- **Наш исходник:** `sd1_source/NAVIGATOR/d_map.cpp:368-420`
- **Ref-доказательство:** ref/rea/ida/NAVIGATOR/asm/1000BCE0.asm — sub esp,0x20; вычисление dx/dy/stepX/stepY/abs/clamp 2048 (0x1000bce0–0x1000bd65), проверка steps>0 (0x1000bd6c–0x1000bd72), проверки sampleX/sampleY, чтение cellValue (0x1000bd88–0x1000bdc8), сравнение cellValue!=target и возврат 0 при равенстве (0x1000bdd5–0x1000bdd7 → 0x1000be25), обновление errorX/errorY/curY и ++iter (0x1000bde1–0x1000be10), возврат 1 (0x1000be19–0x1000be22).
- **Разбор различий:** Diff: 2 hunk, O=34/R=34 различающихся инструкций (reports/reccmp/NAVIGATOR_full.json). Hunk 1 (0x1000bce0–0x1000bd21) меняет размер кадра и слоты target/stepX/stepY; hunk 2 (0x1000bd37–0x1000be10) переносит errorX из ecx в eax, errorY/curY между слотами, cellValue в [esp+0x38] (orig) против [esp+0x34] (recomp), но сравнение cmp eax,edx на 0x1000bdd5/0x100038df — то же cellValue против target; ветви обновления errorX/Y и возврата 0/1 идентичны, отсутствующих вызовов нет.
- **Эквивалентность поведения:** Да. Логика полностью совпадает (включая обновление error только при cellValue!=target); отличия только регистровые/слотовые.
- **Рекомендуемое действие / фикс-план:** Оставить как residue.
