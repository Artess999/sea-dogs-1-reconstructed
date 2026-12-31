# MENU — `DrawDraggedImage` (`0x100118d0`)

- **Модуль:** MENU
- **Функция / адрес:** `DrawDraggedImage`, `0x100118d0`
- **Совпадение:** 91.67% (`reports/reccmp/MENU.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Recomp поднимает загрузки `g_dragOffsetX/Y` выше проверки `(int)surface >= 0`, а также переставляет `mov eax,[ecx]` (чтение vtable) после `push edx/push esi`. Глобалы не volatile, между загрузкой и использованием их никто не меняет; `ecx`/`edx`/`esi` не перезаписываются push-инструкциями; адрес ветви `jl` изменился только из-за длины кода, цель та же.
- **Наш исходник:** `sd1_source/MENU/ui_helpers.cpp:34-49`
- **Ref-доказательство:** `ref/rea/ida/MENU/asm/100118d0.asm` — `test esi,esi; jl` (`0x100118dc`–`0x100118de`), загрузки `g_dragOffsetY`/`g_dragOffsetX` (`0x100118e6`, `0x100118ec`), `GetSpriteRect` (`0x100118f2`–`0x100118fa`).
- **Разбор различий:** Один hunk (`24` ref / `24` recomp инструкций). Ref: `mov esi,g_draggedSurface; push edi; test esi,esi; jl end; mov ecx,g_helperApi2d; mov edi,g_dragOffsetY; mov ebx,g_dragOffsetX; ... mov eax,[ecx]; push &src; push surface; call [eax+0x1c]`. Recomp загружает `ebx=g_dragOffsetX` и `edi=g_dragOffsetY` до `test esi,esi`, но при `surface < 0` они не используются и побочных эффектов не дают; после `lea edx,[esp+0xc]` и двух push загружает `eax=[ecx]` (vtable) и вызывает тот же `[eax+0x1c]`; `GetSpriteRect`, `OffsetRect`, `ClipRectToScreen`, `DrawSpriteBlend` с теми же аргументами и порядком. Сдвиг цели `jl` (`+0x77` → `+0x6b`) соответствует укорочению тела/раскладке, а не иной ветви; вызовы и константы не изменены.
- **Эквивалентность поведения:** Да — изменён только момент чтения не-volatile глобалов и vtable-указателя; при всех значениях `surface` результат и вызовы те же.
- **Рекомендуемое действие / фикс-план:** Оставить как compiler tie-break/residue.
