# QUEST_EDITOR — `QUEST_FILE::ReadHeader` (`0x10005140`)

- **Модуль:** QUEST_EDITOR
- **Функция / адрес:** `QUEST_FILE::ReadHeader`, `0x10005140`
- **Совпадение:** 93.3333% (`reports/reccmp/QUEST_EDITOR.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Один hunk: меняются только расположение общего fail-возврата и смещения переходов; тело ReadHeader/CreateFileA/ReadFile и memcpy идентичны.
- **Наш исходник:** `sd1_source/QUEST_EDITOR/quest_file.cpp:471-495`
- **Ref-доказательство:** ref/rea/ida/QUEST_EDITOR/asm/10005140.asm — 0x1000514f `jnz loc_10005159`, 0x1000515f `jz loc_10005151`, 0x100051a2 `jz loc_10005151` ведут на общий return 0; вызовы `wsprintfA`/`CreateFileA`/`ReadFile`/`CloseHandle`, константы `0xc`, `0x80`, `3`, `1`, `0x80000000`, копирование 12 байт в `m_header` и возврат `m_header[1]` совпадают.
- **Разбор различий:** Единственный hunk 0 (`0x10005147-0x100051bb`) содержит: (1) переход `jne`/`je` с другими displacement’ами к тем же логическим блокам; (2) для fail CreateFile оригинал прыгает на общий epilogue 0x10005151, а recomp инлайнит пять инструкций `pop edi; xor eax,eax; pop esi; add esp,0x10; ret` после `jne`; это тот же возврат 0. Всё остальное в функции совпадает инструкция-в-инструкцию.
- **Эквивалентность поведения:** Да. При любом отказе возвращается 0 после того же CloseHandle (для ReadFile) либо без него (для ранних проверок); успешный путь читает 12 байт, копирует их в `m_header` и возвращает `m_header[1]`.
- **Рекомендуемое действие / фикс-план:** Оставить как TIE-BREAK/residue; исходник не менять.
