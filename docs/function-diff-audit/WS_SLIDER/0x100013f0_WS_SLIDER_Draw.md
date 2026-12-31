# WS_SLIDER — `WS_SLIDER::Draw` (`0x100013f0`)

- **Модуль:** WS_SLIDER
- **Функция / адрес:** `WS_SLIDER::Draw`, `0x100013f0`
- **Совпадение:** 98.3278% (`reports/reccmp/WS_SLIDER.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** 1 hunk: x87-раскладка вычисления `barTop`/`barBottom` (`fst`+`fadd st(1)`+`fstp st(0)` vs `fstp`+`fadd mem`), без изменения вызовов, DrawProjectedTriangles и геометрии.
- **Наш исходник:** `sd1_source/WS_SLIDER/WS_SLIDER.cpp:121-156`
- **Ref-доказательство:** ref/rea/ida/WS_SLIDER/asm/100013f0.asm — проверены ветви `m_flags & 2`, `(m_flags & 4) && g_widget`, вычисление `barTop = (bottom-top)*0.5 + top - g_height*2`, `barBottom = g_height*4 + barTop`, два `BuildBox`/`DrawProjectedTriangles` для trackRect и knob (`m_knobX`, `m_handleW`); константы `0.0027`, `2.0`, `4.0`, `0.5` и смещения `m_rect`/`m_service`/`m_texture` совпадают.
- **Разбор различий:** Единственный hunk 0 (`0x100014ba-0x10001533`) содержит только разницу x87-последовательности: в оригинале `fstp dword ptr [esp+0x60]` сохраняет/сбрасывает промежуточное значение, затем `fld g_height; fmul 4.0; fadd [esp+0x60]`; в recomp `fst dword ptr [esp+0x60]` оставляет значение на FPU-стеке и складывает через `fadd st(1)`, а дополнительный `fstp st(0)` позже очищает FPU-стек. Оба варианта вычисляют одну и ту же `barBottom` (`g_height*4 + barTop`), записывают те же `trackRect.top/bottom` и вызывают `BuildBox`/`DrawProjectedTriangles` с теми же аргументами. Остальная часть функции идентична.
- **Эквивалентность поведения:** Да. Значения, передаваемые в BuildBox/DrawProjectedTriangles, и все условия совпадают; различие — x87 spill/stack schedule (возможна только разница округления промежуточного extended-значения).
- **Рекомендуемое действие / фикс-план:** Оставить как TIE-BREAK/residue; исходник не менять.
