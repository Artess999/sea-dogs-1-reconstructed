# zombi — `ZOMBI::ProcessMessage(unsigned char *)` (`0x10001930`)

- **Модуль:** zombi
- **Функция / адрес:** `ZOMBI::ProcessMessage(unsigned char *)`, `0x10001930`
- **Совпадение:** 98.4916% (`reports/reccmp/zombi.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** 2 hunk-блока: только сдвиги адресов jcc и эквивалентная оптимизация указателя в поиске последнего `\` (`inc ecx` vs `lea edi,[ecx+...+1]`).
- **Наш исходник:** `sd1_source/zombi/c_logic.cpp:106-323`
- **Ref-доказательство:** ref/rea/ida/zombi/asm/10001930.asm — проверены все ветви switch (`0x238c`, `0xbd2`, `3`, `0x7e9`, `0x2381`, `0x2396`, `0x2398`, `0x2382`, `0x7e9`), вызовы `FindEntityByName`, `GetEntity`, `CalcDistance`, `Send_Message`, `CreateEntityDefault`, `LoadResourceByName`, `GetBounds`, `GetFrameCount`, `GetTrack`, `ComputeAnimation`, `SetRingActions`, `LoadActions`, `LoadSounds` и константы. В hunk 0 все jcc (0x1000196f, 0x10001975, 0x10001980, 0x10001986, 0x1000198f, 0x1000199a) лишь меняют displacement.
- **Разбор различий:** В hunk 0 совпадают все сравниваемые типы/ветви и смещения switch; отличаются только байты displacement’а условных переходов. В hunk 1 (0x10001a51-0x10001a83) оригинал после поиска последнего `\` делает `inc ecx`, затем `lea edi,[ecx+ebp+0x23828]`; recomp делает `lea edi,[ecx+ebp+0x23829]` до `push "devka1.idf"` (то же `m_actionsPath + (старый ecx + 1)`), а `mov [ebp+0x23878],-1` и последующие `__strcmpi` получают ту же строку. Остальные вызовы/сравнения строк идентичны.
- **Эквивалентность поведения:** Да. Все условия, вызовы, строки-константы, смещения полей и возврат 1 совпадают; разница только в кодировке переходов и одной эквивалентной адресной арифметике.
- **Рекомендуемое действие / фикс-план:** Оставить как TIE-BREAK/residue; исходник не менять.
