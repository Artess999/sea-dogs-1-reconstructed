# NAVIGATOR — `NAVIGATOR::BuildMapData` (`0x10006d80`)

- **Модуль:** NAVIGATOR
- **Функция / адрес:** `NAVIGATOR::BuildMapData`, `0x10006d80`
- **Совпадение:** 95.0783% (`reports/reccmp/NAVIGATOR.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Отличия только в порядке присваивания локальных указателей и порядке подготовки двух вызовов WriteFile; содержимое записи header/mem и все ветви совпадают.
- **Наш исходник:** `sd1_source/NAVIGATOR/h_mapui.cpp:260-408`
- **Ref-доказательство:** ref/rea/ida/NAVIGATOR/asm/10006D80.asm — CreateFileA/CloseHandle, LoadSprite("land.tga"), LockSprite, malloc(0x2AA80), UnlockSprite/ReleaseSprite, ReduceMip(sub_10006C80), WriteFile(&hdr,0x14), WriteFile(mem,hdr.size), free; константы ширины/высоты 0x100, levels=6, sum=0x15540, boundary 0x300/0xFD00/2/0xFD, цвета 8, 0x7E0/0xF800/0x1F.
- **Разбор различий:** Diff: 2 hunk, O=22/R=22 различающихся инструкций (reports/reccmp/NAVIGATOR_full.json). Hunk 1 (0x100070eb–0x10007142) переставляет загрузки указателей top/out/bot в preparation mip-цикла: orig загружает из [esp+0x20]/[esp+0x24], recomp — сначала [esp+0x24], затем [esp+0x20], затем [esp+0x1c]; итоговые указатели на те же три области mem+... и все арифметические lea/циклы совпадают. Hunk 2 (0x10007215–0x10007299) меняет порядок increment-ов счётчиков mip-уровня и подготовку вызовов WriteFile: recomp выполняет первый WriteFile с теми же аргументами (hFile, &hdr, 0x14, &written, 0) и второй с (hFile, mem, hdr.size, &written, 0), только регистры/слоты other; CloseHandle/UnlockSprite/ReleaseSprite/free и возвраты 1/0 те же.
- **Эквивалентность поведения:** Да. Логика записи файла, все условия границ, индексация сетки/текстуры, mip-фильтр и освобождение ресурсов совпадают; различия чисто в планировке.
- **Рекомендуемое действие / фикс-план:** Оставить как residue; правок исходника не требуется.
