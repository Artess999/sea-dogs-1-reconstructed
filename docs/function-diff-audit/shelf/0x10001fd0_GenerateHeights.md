# shelf — `GenerateHeights` (`0x10001fd0`)

- **Модуль:** shelf
- **Функция / адрес:** `GenerateHeights`, `0x10001fd0`
- **Совпадение:** 70.3125% (`reports/reccmp/shelf.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** 3 hunk-блока: перестановка регистров/локальных слотов и порядка независимых загрузок `left/right/top/bottom` в четырёх симметричных ветвях; все 4 условия, `_rand`/imul/sar, clamp 1..255, центр и 4 рекурсивных вызова совпадают.
- **Наш исходник:** `sd1_source/shelf/SHELF.cpp:393-463`
- **Ref-доказательство:** ref/rea/ida/shelf/asm/10001fd0.asm — проверены `if (xMax-xMin < 2) return`, `midX=(xMin+xMax)>>1`, `midY=(yMin+yMax)>>1`, все четыре проверки `!g_height[...]` (midX/yMin, xMax/midY, midX/yMax, xMin/midY), загрузки угловых байт, формула `((left+right)>>1) + ((((xMax-xMin)*(rand()-0x4000))<<6)>>15)` (с `call _rand` в каждой ветви), ограничение `<1 -> 1`, `>255 -> 255`, запись байта, центр `(four corners)>>2`, рекурсивные вызовы `GenerateHeights(xMin,yMin,midX,midY)`, `(midX,yMin,xMax,midY)`, `(midX,midY,xMax,yMax)`, `(xMin,midY,midX,yMax)` с хвостовой оптимизацией последнего вызова. Все константы (`0x4000`, `<<6`, `>>15`, `0xff`, `1`, `0x100`) и адреса/смещения `g_height` совпадают.
- **Разбор различий:** Hunk 0: все инструкции совпадают до `jl` — отличается только displacement перехода к раннему `ret` (`0x313` vs `0x323`). Hunk 1: в каждой из четырёх ветвей recomp переставляет независимые `mov edx,[esp+...]`/`mov ecx,[esp+...]`, `and ...,0xff`, `shl eax,6`, `sar eax,0xf` и `add edx,ecx`, а также сохраняет итог в `eax` вместо `ecx` (и `mov [edx+eax],cl` vs `mov [ecx+edx],al`); результат тот же: `eax=(rand()-0x4000)*(xMax-xMin)`, `edx=sum(left,right)`, `eax=(eax<<6)>>15`, `edx>>1`, `eax+edx`, clamp 1..255 по `eax`. Ветви `jne/jge/jle` имеют те же условия и цели с учётом длины кода. Hunk 2: только displacement `jge`/loop в хвостовой рекурсии (`0x2f3` vs `0x303`); последовательность вызовов и назначаемые `edi/ebp/esi` те же.
- **Эквивалентность поведения:** Да. Все проверки, вызовы `_rand`, формулы, clamp, записи в `g_height` и рекурсивные аргументы совпадают; отличие — выбор регистров и порядок независимых вычислений.
- **Рекомендуемое действие / фикс-план:** Оставить как TIE-BREAK/residue; исходник не менять.
