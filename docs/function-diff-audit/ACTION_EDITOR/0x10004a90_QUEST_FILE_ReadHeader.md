# ACTION_EDITOR — `QUEST_FILE::ReadHeader` (`0x10004a90`)

- **Модуль:** ACTION_EDITOR
- **Функция / адрес:** `QUEST_FILE::ReadHeader`, `0x10004a90`
- **Совпадение:** 93.33% (`reports/reccmp/ACTION_EDITOR.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Логика и возвраты те же. В recomp ветвь ошибки `CreateFileA` и проверка `headerBuffer` направлены на дублированный `return 0`-эпилог (`0x10004af4`), тогда как ref обе ведут на общий `0x10004aa1`; идентичные `pop edi; xor eax,eax; pop esi; add esp,0x10; ret` в обоих случаях.
- **Наш исходник:** `sd1_source/QUEST_EDITOR/quest_file.cpp:471-495`
- **Ref-доказательство:** `ref/rea/ida/ACTION_EDITOR/asm/10004a90.asm` — `0x10004aa1`–`0x10004aa8` (общий `return 0`), `0x10004aa9`–`0x10004ad1` (headerBuffer/wsprintfA), `0x10004ad4`–`0x10004af2` (CreateFileA и `cmp edi,-1; jz`), `0x10004af4`–`0x10004b40` (ReadFile/CloseHandle/return/эпилог копирования `m_header`).
- **Разбор различий:** Один hunk (`41` ref / `46` recomp инструкций). Ref: `0x10004aaf je -0x10` на `0x10004aa1`; `0x10004af2 je -0x53` на тот же `0x10004aa1`; recomp `0x10004aaf je 0x43` на новый эпилог `0x10004af4` (`pop edi; xor eax,eax; pop esi; add esp,0x10; ret`), а `0x10004af2` инвертирует условие (`jne +8`) и при `edi == -1` проваливается в тот же `0x10004af4`; успешный путь продолжает с `0x10004afc` (`lea eax,[esp+8]`, `ReadFile`). В ref после `ReadFile` fail путь (`CloseHandle; return 0`) и success путь (`CloseHandle; memcpy` из Buffer в `m_header`, return `m_header[1]`) уже совпадают с recomp (во втором hunk изменений нет). Первый early return `if (!m_opened) return 0` остаётся на общем `0x10004aa1` в обоих. `wsprintfA`/`CreateFileA`/`ReadFile`/`CloseHandle` и все константы совпадают; отличие только в дублировании/ориентации эпислогов.
- **Эквивалентность поведения:** Да — все пути возвращают 0 либо `m_header[1]` с теми же вызовами и копированием; различие — layout/дублирование общего эпилога.
- **Рекомендуемое действие / фикс-план:** Оставить как compiler tie-break/residue.
