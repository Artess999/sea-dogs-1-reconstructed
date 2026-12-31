# nsea — `NSEA::UpdateLodLevels` (`0x10002370`)

- **Модуль:** nsea
- **Функция / адрес:** `NSEA::UpdateLodLevels`, `0x10002370`
- **Совпадение:** 98.52% (`reports/reccmp/nsea.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Единственное отличие — перенос двух `mov` из `[esp+0x28]`/`[esp+0x24]` через `fst/fstp/fld`; читаемые ячейки памяти не меняются. Все четыре вызова `CalcDistanceFactor`, проверки `factor > maxFactor`/`factor < minFactor`, `log(2.0)`, `maxLevel/minLevel` и `m_lodMax`/`m_lodMin` совпадают.
- **Наш исходник:** `sd1_source/nsea/b_nsea.cpp:319-361`
- **Ref-доказательство:** `ref/rea/ida/nsea/asm/10002370.asm` — `0x100023ac`–`0x100023c2`: две загрузки `[esp+0x28]`/`[esp+0x24]` перед `fst/fstp` и `fld [esi+0x1d4]`; далее ещё три вызова `CalcDistanceFactor` (`0x100023e5`, `0x1000243f`, `0x10002499`), встроенный `fyl2x`/`__ftol` для `log(2.0)` и clamp `maxLevel/minLevel` (`0x100024d0`–`0x10002534`).
- **Разбор различий:** Один hunk (`25` ref / `25` recomp инструкций). В ref `0x100023ac mov ecx,[esp+0x28]` и `0x100023b0 mov edx,[esp+0x24]` идут до `fst [esp+4]`/`fstp [esp+8]`; recomp выполняет `fst/fstp`, затем `fld [esi+0x1d4]`, и только потом те же `mov ecx,[esp+0x28]`/`mov edx,[esp+0x24]` (`0x1000239a`/`0x1000239e`). `fst/fstp` и `fld` не изменяют память `[esp+0x24]/[esp+0x28]`, поэтому значения аргументов `MakeVec` идентичны. Остальные инструкции функции совпали; смещений переходов и различий в логике нет.
- **Эквивалентность поведения:** Да — переставлены только независимые загрузки памяти и x87-инструкции, значения и ветви не меняются.
- **Рекомендуемое действие / фикс-план:** Оставить как compiler tie-break/residue.
