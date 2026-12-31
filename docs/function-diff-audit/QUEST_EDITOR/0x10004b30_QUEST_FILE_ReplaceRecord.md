# QUEST_EDITOR — `QUEST_FILE::ReplaceRecord` (`0x10004b30`)

- **Модуль:** QUEST_EDITOR
- **Функция / адрес:** `QUEST_FILE::ReplaceRecord`, `0x10004b30`
- **Совпадение:** 87.6791% (`reports/reccmp/QUEST_EDITOR.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** 3 hunk-блока: сдвиги локальных слотов, регистровые перестановки и разная раскладка return/fail-блоков; логика цикла и все вызовы совпадают.
- **Наш исходник:** `sd1_source/QUEST_EDITOR/quest_file.cpp:275-389`
- **Ref-доказательство:** ref/rea/ida/QUEST_EDITOR/asm/10004b30.asm — проверены все вызовы `wsprintfA`, `CreateFileA`, `ReadFile`, `_malloc`, `_free`, `GetFileSize`, `DeleteFileA`, `CloseHandle`, `Open` (инлайн), `SaveRecord`, `QuestReadRecordHeader`/`QuestSkipRecordData` (инлайн), запись заголовка. Совпадают константы и флаги (`0xc`, `0x12c`, `0x43`, `0x10c`, `0x40000000`, `0x80000000`), а также все условия (`bytesRead == -1`, `fileHeader[1] <= 0`, `recordIndex`), ветви `jl` и возвраты 0/1.
- **Разбор различий:** В hunk 0 отличаются только смещения двух `je` (к общему fail-блок). В hunk 1 после `CreateFileA` recomp имеет обратную полярность ветви (`je` -> `jne 0x1c` с локальным `_free`+return 0) и переставленные регистры при обнулении `m_header` (`xor ecx`/`mov edx,eax` vs `xor edx`/`mov ecx,eax`), а также порядок `xor`/`push`/`lea` при обнулении `m_header` перед `WriteFile`; все адреса и аргументы те же. В hunk 2 меняются регистры (`edx`/`eax`/`esi`) и порядок `lea`/`xor` при инициализации `scanCursor`/счётчика, а выбор аргумента `SaveRecord` реализован ветвлением `jne 0xa` с локальным push `&recordData` вместо `je`/двух push-путей; сравнение `bytesRead == recordIndex` даёт те же два вызова `SaveRecord` (`newRecord`/`&recordData`), а `bytesRead++`, `QuestSkipRecordData`, `--fileHeader[1]`, `free`, `Open`, запись заголовка и `m_header` идентичны. Полярность `jne`/`je` в нескольких местах — только размещение общих fail-блоков.
- **Эквивалентность поведения:** Да. Все вызовы, аргументы, условия цикла, размеры и возвращаемые значения совпадают; отличия относятся к layout/регистрам и кодовой раскладке.
- **Рекомендуемое действие / фикс-план:** Оставить как TIE-BREAK/residue; исходник не менять.
