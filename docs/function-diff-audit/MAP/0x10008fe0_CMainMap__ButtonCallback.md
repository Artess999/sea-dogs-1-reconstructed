# MAP — `CMainMap::ButtonCallback` (`0x10008fe0`)

- **Модуль:** MAP
- **Функция / адрес:** `CMainMap::ButtonCallback`, `0x10008fe0`
- **Совпадение:** 95.43% (`reports/reccmp/MAP.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Все case'ы (`9`, `10`, `4/5/11`, `8`, `6/12`, `7`, `0`) и финальный `MapBlitImage`/`m_redraw=1` совпадают; отличия только frame/slot смещения и сдвиг jump table из-за layout кода.
- **Наш исходник:** `sd1_source/MAP/10_cmainmap5.cpp:337-428`
- **Ref-доказательство:** `ref/rea/ida/MAP/asm/10008FE0.asm` — `0x10008ff8` `sub esp,34h`; `0x10009005`–`0x10009037` вычисление `isPressed`/`oldState`/`dragStep` и guard; switch `0x10009049` (`jpt_10009049`); case 9 `0x10009050`–`0x1000907d` (`m_scrollPos`, `SetScrollPos`, `DrawIslands`); case 10 `0x10009082`–`0x100090be` (`m_pageSize`, `m_scrollMax`); case 4/5/11 `0x100090c0` (`ProcessButtonYes`); case 8 `0x100090cc` (`StartNewSector`); case 6/12 `0x100090df`–`0x10009170` (`m_savedState[6]`, `m_patternNations`, `memset` 24 dword'ов для `m_enemyPatterns[0..1]`, `m_messageType==0x20`/`6`, `m_crewAngryFlag=1`, `m_pendingMessage=0xB`); case 7 `0x10009172`; case 0 `0x1000918d` (`PressExit`); финальный `sub_10011140` (`MapBlitImage`) и `m_redraw=1` `0x10009194`–`0x100091c2`; catch `0x100091e1`–`0x10009229`.
- **Разбор различий:** Hunks `@@ -0x10008fe0,18 +0x100078e0,18 @@` (`sub esp,0x34` против `0x28`), `@@ -0x10009028,52 +0x10007928,52 @@` (счётчики/слоты `-0x30` против `-0x24` в циклах case 9/10), `@@ -0x100091d0,30 +0x10007ad0,30 @@` (`var_34/38` против `var_28/2c` в catch). Других различий нет: набор мнемоник совпадает, call target'ы, массивы/поля и константы те же.
- **Эквивалентность поведения:** да — обработка кнопок, прокрутка, сброс паттернов, сообщения и перерисовка идентичны.
- **Рекомендуемое действие / фикс-план:** оставить как residue (frame/slot layout tie-break).
