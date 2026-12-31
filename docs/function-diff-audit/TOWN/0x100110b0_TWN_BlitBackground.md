# TOWN — `TWN_BlitBackground` (`0x100110b0`)

- **Модуль:** TOWN
- **Функция / адрес:** `TWN_BlitBackground`, `0x100110b0`
- **Совпадение:** 91.67% (`reports/reccmp/TOWN.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Recomp поднимает загрузки `g_dragOffsetX/Y` до проверки `g_draggedSurface >= 0`; обе — обычные глобальные чтения без побочных эффектов, а ветвь выхода и все вызовы/аргументы совпадают.
- **Наш исходник:** `sd1_source/TOWN/e_2d.cpp:327-342`
- **Ref-доказательство:** `ref/rea/ida/TOWN/asm/100110B0.asm` (size 142): `sub esp,0x20`; 0x100110b5 `mov esi,g_draggedSurface`; 0x100110bc `test esi,esi`; 0x100110be `jl 0x10011137` (выход); 0x100110c0 `mov ecx,g_renderer`; 0x100110c6 `mov edi,g_dragOffsetY`; 0x100110cc `mov ebx,g_dragOffsetX`; 0x100110da `call [eax+0x1c]` (`GetSpriteRect`); 0x100110f5-0x10011104 `OffsetRect`; 0x10011112 `call TWN_ClipScreenRects`; 0x10011134 `call [edx+0x14]` (`DrawSpriteBlend`).
- **Разбор различий:** Один hunk `@@ -0x100110b0,24 +0x10006450,24 @@`. Ref загружает `g_dragOffsetX` и `g_dragOffsetY` только после ветви `if (surface >= 0)`; recomp делает `mov ebx,[g_dragOffsetX]` в 0x10006454 и `mov edi,[g_dragOffsetY]` в 0x10006462 до `test esi,esi; jl exit`. На взятом пути оба регистра содержат те же значения (`ebx=dx`, `edi=dy`), вызовы `GetSpriteRect`, `OffsetRect`, `TWN_ClipScreenRects` и `DrawSpriteBlend` имеют те же адреса/аргументы; на пути `jl` значения регистров не используются. Разница только в спекулятивном чтении двух неволатильных глобалов и смещении `jl` (цель — тот же epilogue).
- **Эквивалентность поведения:** Да: чтение обычных глобалов до ветви не имеет наблюдаемых побочных эффектов, а на исполняемом пути значения и порядок вызовов идентичны.
- **Рекомендуемое действие / фикс-план:** Оставить как документированный residue (TIE-BREAK): изменения относятся к codegen/раскладке и не требуют правки исходника.
