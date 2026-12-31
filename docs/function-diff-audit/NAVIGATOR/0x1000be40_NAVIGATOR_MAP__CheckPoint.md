# NAVIGATOR — `NAVIGATOR_MAP::CheckPoint` (`0x1000be40`)

- **Модуль:** NAVIGATOR
- **Функция / адрес:** `NAVIGATOR_MAP::CheckPoint`, `0x1000be40`
- **Совпадение:** 63.0137% (`reports/reccmp/NAVIGATOR.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Кадр 0x14 против 0x28 и регистры/слоты; все условия (cellValue, runLength>=minRun && iter>minSteps, ++iter>=steps) и возвраты 0/1 совпадают.
- **Наш исходник:** `sd1_source/NAVIGATOR/d_map.cpp:422-482`
- **Ref-доказательство:** ref/rea/ida/NAVIGATOR/asm/1000BE40.asm — sub esp,0x28; *blocked=1 (0x1000bed6), проверка steps>0 (0x1000bee0 → 0x1000bfd2), чтение cellValue (0x1000bef6–0x1000bf36), if(cellValue) { *blocked=0; ++runLength } (0x1000bf45–0x1000bf54), else runLength=0 (0x1000bfb9–0x1000bfc1), проверка runLength>=minRun && iter>minSteps (0x1000bf58–0x1000bf6e), обновление errorX/errorY/curY (0x1000bf70–0x1000bf98), ++iter>=steps → return0 (0x1000bf9c–0x1000bfad), return1 при break (0x1000bfc3–0x1000bfcf).
- **Разбор различий:** Diff: 1 hunk, O=61/R=47 различающихся инструкций (reports/reccmp/NAVIGATOR_full.json). Recomp уменьшает кадр до 0x14, разбивает/переставляет локальные слоты (runLength [esp+0x30], minRun [esp+0x38], minSteps [esp+0x3c], iter [esp+0x10], curY [esp+0x28]); orig хранит runLength в arg_0, minRun в arg_10, minSteps в arg_14. Сравнения и переходы те же: 0x1000bf43 jz → 0x10003a38 je, 0x1000bf62 jl → 0x10003a61 jl, 0x1000bf6e jg → 0x10003a6d jg, 0x10003a38 ветвь cell=0 устанавливает runLength=0 и прыгает на общую проверку runLength/minRun; orig делает то же через 0x1000bfb9. Дополнительное чтение cellValue в recomp заменено прямой проверкой байта (0x10003a34), что эквивалентно and 0xff и je.
- **Эквивалентность поведения:** Да. Все условия и побочные записи (*blocked, runLength, errorX/Y, curY, iter) совпадают; различия — layout слотов и выбор регистров.
- **Рекомендуемое действие / фикс-план:** Оставить как residue.
