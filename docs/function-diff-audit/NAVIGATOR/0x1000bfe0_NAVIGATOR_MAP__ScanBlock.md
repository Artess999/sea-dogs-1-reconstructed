# NAVIGATOR — `NAVIGATOR_MAP::ScanBlock` (`0x1000bfe0`)

- **Модуль:** NAVIGATOR
- **Функция / адрес:** `NAVIGATOR_MAP::ScanBlock`, `0x1000bfe0`
- **Совпадение:** 51.3158% (`reports/reccmp/NAVIGATOR.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Кадр 0x18 против 0x24 и сильная перестановка регистров/слотов; все ветви чтения клетки, curX=storedX, обновления ошибок и запись hit/prevPoint совпадают.
- **Наш исходник:** `sd1_source/NAVIGATOR/d_map.cpp:484-556`
- **Ref-доказательство:** ref/rea/ida/NAVIGATOR/asm/1000BFE0.asm — sub esp,0x24; вычисление dx/dy/stepX/stepY/abs/clamp 2048 (0x1000bfe0–0x1000c074), проверка steps<=0 → fail 0x1000c129; проверки sampleX и sampleY; пути чтения cellValue с восстановлением edi=var_8 (curX=storedX) на 0x1000c0ba и 0x1000c0c7; при cellValue!=0 переход к успеху 0x1000c148; errorX/Y и stepX/Y (0x1000c0e2–0x1000c11f); fail-путь 0x1000c129 пишет hitPoint[0]=curX (edi), hitPoint[1]=curY (ebp), *hitValue=0; success-путь 0x1000c148 пишет *hitValue=cellValue, hitPoint=(edi,ebp), prevPoint=(edi-stepX, ebp-stepY), возвращает 1.
- **Разбор различий:** Diff: 1 hunk, O=74/R=74 различающихся инструкций (reports/reccmp/NAVIGATOR_full.json). Recomp использует кадр 0x18 вместо 0x24, переносит width/curY/stepX/stepY/error/iter/storedX в другие слоты (например, width [esp+0x10] против [esp+0x18], storedX [esp+0x2c] против [esp+0x8], curX в ebp вместо edi, curY в edx); при этом все обращения к grid[offset+col] остаются теми же: 0x10003b8e sub edx,edx; 0x10003bab mov ebp,var_1C(this); 0x10003baf add eax,[ebp+4]; 0x10003bb4 mov al,[eax+ebx]. Ветви sampleX/sampleY, установка cell=0 и curX=storedX в обоих sampleY-путях, проверки errorX>steps/errorY>steps, запись *hitValue в 0x10003c44 и возвраты 0/1 (0x10003c26/0x10003c63) совпадают с ref. Успешный путь recomp 0x10003c46–0x10003c59 корректно вычитает stepX из curX и stepY из curY для prevPoint.
- **Эквивалентность поведения:** Да. Ветвление, условия, индексация и все выходные записи совпадают; различия сводятся к выбору регистров/слотов и развёртке общих ветвей.
- **Рекомендуемое действие / фикс-план:** Оставить как compiler tie-break residue.
