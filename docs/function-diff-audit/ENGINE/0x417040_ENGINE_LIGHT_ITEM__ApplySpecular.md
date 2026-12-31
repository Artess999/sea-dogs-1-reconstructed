# ENGINE — `ENGINE_LIGHT_ITEM::ApplySpecular` (`0x417040`)

- **Модуль:** ENGINE
- **Функция / адрес:** `ENGINE_LIGHT_ITEM::ApplySpecular`, `0x417040`
- **Совпадение:** 99.508600% (`reports/reccmp/ENGINE.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Один hunk — перенос `push edi` и spill `ebx` на 0x10 байт раньше в прологе; всё тело, включая длинные inline-asm блоки, совпадает с ref.
- **Наш исходник:** `sd1_source/ENGINE/g10_light.cpp:226-427`
- **Ref-доказательство:** `ref/rea/ida/ENGINE/asm/417040.asm` — ref 0x417046–0x41709B: `push ebx/esi`, `fld/fsub` компонентов, затем `push edi` и `mov [ebp-0x30],ebx` (ref 0x417078–0x417079); recomp 0x41EE68–0x41EE69 делает `push edi` и spill до x87-блока. Остальные инструкции функции (0x41707C–конец) совпадают с ref, включая вызовы `__CIpow` (0x4170D9), `sub_410170` (0x41716A), `sub_4101B0` (0x417193), `realloc` (0x417332, 0x41739B) и `operator new` (0x417350); вызова `TraceModel` и `__ftol` нет (в inline asm используется `fistp dword ptr` (преобразование в целое)), все константы/маски 0xFF0000/0xFF00/0xFF/g_lightColor2Scale совпадают.
- **Разбор различий:** Отличие только в позиции прологового `push edi`/spill; все последующие инструкции совпадают. Никаких пропущенных/лишних операций нет.
- **Эквивалентность поведения:** да — пролог и весь inline-asm поток идентичны по операциям; это scheduling tie-break.
- **Рекомендуемое действие / фикс-план:** Оставить как residue.
