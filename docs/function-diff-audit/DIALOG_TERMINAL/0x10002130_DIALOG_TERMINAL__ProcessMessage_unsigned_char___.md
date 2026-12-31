# DIALOG_TERMINAL — `DIALOG_TERMINAL::ProcessMessage(unsigned char *)` (`0x10002130`)

- **Модуль:** DIALOG_TERMINAL
- **Функция / адрес:** `DIALOG_TERMINAL::ProcessMessage(unsigned char *)`, `0x10002130`
- **Совпадение:** 95.05% (`reports/reccmp/DIALOG_TERMINAL.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** В case 7 переставлены только `add edx,4`/чтение второго length через `[edx-4]` и загрузка адресов; смещения переходов и таблица jump-таблицы сдвинуты на 1 байт, логика всех case идентична.
- **Наш исходник:** `sd1_source/DIALOG_TERMINAL/a_main.cpp:359-436`
- **Ref-доказательство:** ref/rea/ida/DIALOG_TERMINAL/asm/10002130.asm — 0x10002188-0x100021df (case 7: length1 в ebx, первая строка, length2, вторая строка, третья строка); 0x10002211 (case 0), 0x10002246 (case 8), 0x100022e4 (LoadFile), 0x100022fc (case 2), 0x100023f1 (case 1), 0x10002439 (case 0x2329), 0x100024a9 epilogue; jump table 0x100024c4..0x100024e4.
- **Разбор различий:** Hunk 0 (`0x10002130,61`): пролог, загрузка MESSAGE_HEAD, switch (cmp 0x38d, cmp 8, jump table) и все case, кроме 7, совпадают; смещения `je/jg/ja` отличаются на +1 из-за длины блока. В case 7: ref `0x100021a6 mov ebx,[edx]` до `0x100021af add edx,4`; recomp делает `0x100021a6 add edx,4`, затем копирует первую строку и в `0x100021be mov ebx,[edx-4]` читает тот же length2. `lea ebp,[esp+0x124]` в ref 0x100021c4, в recomp 0x100021b5 (перенос перед `rep movsb`, значение то же), `xor eax,eax` перенесён с 0x100021b5 на 0x100021b0; порядок строк/адресов (`recordName`, `fileName`, третья строка `message+textLength+4`) и результат `return 0` те же. Hunk 1 (`0x100024a9..`): epilogue идентичен; из 9 записей jump-таблицы (0x100024c4..0x100024e4) 8 записей увеличены на 1 (`start+0xe1`→`start+0xe2`, ..., `start+0x116`→`start+0x117`), запись 0x100024e0 (`start+0x58`) не изменилась; увеличение на 1 у остальных компенсирует однобайтовый сдвиг кода после case 7, относительные цели те же.
- **Эквивалентность поведения:** Да. Все case, вызовы `strcpy`/`wsprintfA`/`LoadFile`/`LoadDialog`, константы и возвраты совпадают; изменения — только порядок независимых операций и выравнивание таблицы переходов.
- **Рекомендуемое действие / фикс-план:** Оставить как residue; исходники не менять.
