# WS_SLIDER — `WS_SLIDER::Execute` (`0x10001620`)

- **Модуль:** WS_SLIDER
- **Функция / адрес:** `WS_SLIDER::Execute`, `0x10001620`
- **Совпадение:** 88.5714% (`reports/reccmp/WS_SLIDER.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** 1 hunk: перестановка загрузок/регистров и условного `push ebx` в начале Drag-логики; все ветви `IsInside`, зоны `dragZone`, деление на 80, `-300`, `TrackPoint` и return 0 совпадают.
- **Наш исходник:** `sd1_source/WS_SLIDER/WS_SLIDER.cpp:158-192`
- **Ref-доказательство:** ref/rea/ida/WS_SLIDER/asm/10001620.asm — проверены `GetCursorPos`, `RECT_F::IsInside` (offset `0xd0`), установка `m_dragOffset`/`m_knobX`/`m_handleW`/`m_drag` (`0xb4`,`0xb0`,`0x90`,`0x9c`), три ветви `cursorX < knobX` (dragZone=0), `cursorX > knobX + m_handleW` (dragZone=2), условие `(!m_drag || m_drag==2) && m_drag==dragZone`, `stepCount=accumulatedOffset/80`, исключение `-300 -> stepCount=1`, `stepCount<=0 -> return 0`, `m_dragOffset=accumulatedOffset-80*stepCount` и цикл `TrackPoint`; все константы и вызовы совпадают.
- **Разбор различий:** Единственный hunk 0 (`0x10001629-0x10001696`) показывает: recomp загружает `m_dragOffset` до `delta`/`point.x`, иначе распределяет регистры (`eax/ecx/edi` vs `ebx/ecx/edi`), и ставит `push ebx` после ветви `cursorX >= knobX` (в оригинале `push ebx` раньше, до `cmp`), из-за чего меняются смещения локальных слотов; при `cursorX < knobX` оба пути устанавливают `edi=0`, иначе `edi=delta`; при `cursorX > knobX+handleW` оба устанавливают `edi=2`. Все дальнейшие операции (включая `test edi,edi`-ветви и цикл) идентичны по asm. Новых/пропущенных вызовов или условий нет; совпадение 88.57% вызвано тем, что сдвиг регистров/кода нарушил выравнивание diff на 34 инструкции.
- **Эквивалентность поведения:** Да. Все вызовы (`GetCursorPos`, `IsInside`, `TrackPoint`), арифметика, условия и возврат 0 совпадают.
- **Рекомендуемое действие / фикс-план:** Оставить как TIE-BREAK/residue; исходник не менять.
