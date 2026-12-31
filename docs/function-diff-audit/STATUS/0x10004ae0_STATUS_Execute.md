# STATUS — `STATUS::Execute` (`0x10004ae0`)

- **Модуль:** STATUS
- **Функция / адрес:** `STATUS::Execute`, `0x10004ae0`
- **Совпадение:** 98.92% (`reports/reccmp/STATUS.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Первый hunk — только изменение относительного смещения `jne` на 1 из-за длины кода (та же ветвь обхода `if (!g_player)`). Второй hunk — перестановка `lea/mov` для указателей `g_playerCrewPtr`/`g_playerRankNumPtr` и `cmp edi,ebx`/`rep movsb`: значения `edx` (player), `+0x52c`, `+0x1cc` и записи в те же глобалы совпадают.
- **Наш исходник:** `sd1_source/STATUS/s_status.cpp:149-331`
- **Ref-доказательство:** `ref/rea/ida/STATUS/asm/10004ae0.asm` — `0x10004b0d jne 0x3a3` (переход после проверки `g_player`) и `0x10004ba0`–`0x10004bc0` (`lea eax,[edx+0x52c]`, `mov [g_playerCrewPtr]`, `lea ecx,[edx+0x1cc]`, `mov [g_playerRankNumPtr]`).
- **Разбор различий:** Два hunks (`49` ref / `49` recomp инструкций). В первом ref после `cmp eax,ebx` прыгает `jne +0x3a3`; recomp `jne +0x3a4` — целевой блок тот же, разница 1 байт обусловлена раскладкой пролога/локальных. Во втором ref после `strcpy` в `g_playerTitle` вычисляет `lea eax,[edx+0x52c]` (`g_playerCrewPtr`), сохраняет его, затем `lea ecx,[edx+0x1cc]` (`g_playerRankNumPtr`), сохраняет и проверяет `cmp edi,ebx`; recomp вычисляет `lea ecx,[edi+0x1cc]` и `lea edx,[edi+0x52c]` после `rep movsb`, сохраняет оба указателя и делает `je` по тому же условию (`edi` — тот же `player`). Все остальные ветви (`g_currentScreen==0x0A`, `g_screenChanged`, `g_ui.Execute`, EH-обработчики) и вызовы совпали; новых/пропущенных действий нет.
- **Эквивалентность поведения:** Да — обе версии выполняют те же проверки, вызовы и присваивания; отличия только в порядке вычисления адресов и длине перехода.
- **Рекомендуемое действие / фикс-план:** Оставить как compiler tie-break/residue.
