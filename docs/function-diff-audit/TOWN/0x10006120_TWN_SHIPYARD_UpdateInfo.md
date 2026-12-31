# TOWN — `TWN_SHIPYARD::UpdateInfo` (`0x10006120`)

- **Модуль:** TOWN
- **Функция / адрес:** `TWN_SHIPYARD::UpdateInfo`, `0x10006120`
- **Совпадение:** 97.29% (`reports/reccmp/TOWN.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Единственный hunk — выбор регистров и порядок вычисления y/полей RECT подсветки; смещения полей, аргументы `TWN_BlitRect` и ветви те же.
- **Наш исходник:** `sd1_source/TOWN/shipyard.cpp:836-948`
- **Ref-доказательство:** `ref/rea/ida/TOWN/asm/10006120.asm` (size 1793): цикл строк 0x100061b8-0x10006205: `height` в `[esp+0x20]` (`mov edx`), `row-scrollPos` (`sub esi,eax`), `imul esi,edx`, `rect.top` (`ecx+0x10`) прибавляется к `y`, `rect.left` (`ecx+0xc`) в `ebp`, сравнение `row` с `m_selectedRow` (`[ebx+0x14004]`), затем RECT: `[esp+0x24]=left`, `[esp+0x28]=y`, `[esp+0x2c]=rect.right` (`ecx+0x14`), `[esp+0x30]=y+height`, вызов `TWN_BlitRect` 0x10006205.
- **Разбор различий:** Один hunk `@@ -0x10006189,46 +0x1000c979,46 @@`. Ref загружает `height` в `edx`, `rect.top`/`rect.left` в `eax/ebp`, `y+height` — в `edx` через `lea edx,[esi+edx]`; recomp загружает `height` в `eax`, `rect.top` в `ebp`, `rect.left` в `ebp`, `rect.right` — в `[esp+0x2c]` после push-аргументов, `y+height` — через `lea edx,[esi+eax]`; итоговые значения те же (`highlight.left=left`, `highlight.top=y`, `highlight.right=rect.right`, `highlight.bottom=y+height`), аргументы `TWN_BlitRect(m_screenSurface, (int)g_whiteOverlayImage, &highlight, 0)` и последующий `TWN_DrawText`/`g_uiScaleX*32.0f` не изменены. Смещения `jge/je` изменились из-за длины кода; call target, строки, поля и константы (`0x64`, `0x3c3c3c`, `0x18e3c`, `0x14010` и т.д.) совпадают.
- **Эквивалентность поведения:** Да: подсветка и последующий рендер получают идентичные поля RECT и аргументы; отличие — только распределение регистров/порядок вычислений.
- **Рекомендуемое действие / фикс-план:** Оставить как документированный residue (TIE-BREAK): изменения относятся к codegen/раскладке и не требуют правки исходника.
