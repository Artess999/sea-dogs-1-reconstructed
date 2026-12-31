# QUEST_EDITOR — `QUEST_FILE::DeleteRecord` (`0x10004760`)

- **Модуль:** QUEST_EDITOR
- **Функция / адрес:** `QUEST_FILE::DeleteRecord`, `0x10004760`
- **Совпадение:** 90.7760% (`reports/reccmp/QUEST_EDITOR.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** 3 hunk-блока: перестановка локальных слотов стека, регистров и порядка независимых операций; все вызовы, ветви, размеры и пути отказа совпадают.
- **Наш исходник:** `sd1_source/QUEST_EDITOR/quest_file.cpp:157-273`
- **Ref-доказательство:** ref/rea/ida/QUEST_EDITOR/asm/10004760.asm — проверены все вызовы `wsprintfA`, `CreateFileA`, `ReadFile`, `GetFileSize`, `_malloc`, `_free`, `CloseHandle`, `DeleteFileA`, `Open` (инлайн в теле), `SaveRecord`, `WriteFile` и константы (`0xc`, `0x12c`, `0x40000000`, `0x80000000`, `0x10c`, `0x43`). Все условные переходы соответствуют ref; отличаются только адреса целей из-за длины кода.
- **Разбор различий:** В hunk 0 меняются только смещения `je` и локальный слот для `lea ecx` (`[esp+0x18]` vs `[esp+0x14]`). В hunk 1 те же значения `GetFileSize`/`malloc` раскладываются по другим слотам (`[esp+0x14]` vs `[esp+0x1c]`, `[esp+0x1c]` vs `[esp+0x18]`), а последовательности `cmp eax,-1`, `CloseHandle`, `_malloc`, `_free`, `ReadFile` и return-пути идентичны. В hunk 2 переставлены независимые загрузки/сохранения `scanCursor`, `recordData.data`, `recordData.size`, счётчика цикла и копирование `memcpy(&recordData, scanCursor, sizeof(recordData))` (`rep movsd`, `ecx=0x43` = 0x10c байт; инлайновый `strcpy(m_file,m_file)` — `rep movsd`/`rep movsb` с тем же `ecx`/остатком); цикл проходит то же число записей, а хвост с `--fileHeader[1]`, `free`, `Open`, записью заголовка и `m_header` совпадает. Смещения ветвей `jne/je/jl` отличаются только адресами.
- **Эквивалентность поведения:** Да. Набор операций, вызовов, условий, размеров копирования и возвратов совпадает; различие — stack-slot layout, выбор регистров и планировка независимых инструкций.
- **Рекомендуемое действие / фикс-план:** Оставить как TIE-BREAK/residue; исходник не менять.
