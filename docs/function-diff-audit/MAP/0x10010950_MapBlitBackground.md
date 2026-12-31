# MAP — `MapBlitBackground` (`0x10010950`)

- **Модуль:** MAP
- **Функция / адрес:** `MapBlitBackground`, `0x10010950`
- **Совпадение:** 91.67% (`reports/reccmp/MAP.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Единственное отличие — наш код загружает `g_bgOffsetX/Y` до проверки `surface >= 0`, тогда как ref загружает их внутри ветви; смещение `jl` следует из перестановки. Вызовы `GetSpriteRect`, `OffsetRect`, `MapClipScreenRects`, `DrawSpriteBlend` и аргументы совпадают.
- **Наш исходник:** `sd1_source/MAP/6_2dhelpers.cpp:36-51`
- **Ref-доказательство:** `ref/rea/ida/MAP/asm/10010950.asm` — `0x10010950` `sub esp,20h`; `0x10010955` `mov esi,g_bgSurface`; `0x1001095c` `test esi,esi; jl 0x100109D7`; `0x10010960`–`0x10010976` загрузка `g_blitApi2d`, `g_bgOffsetY`, `g_bgOffsetX`, вызов `[eax+1Ch]` (`GetSpriteRect(surface,&src)`); `0x1001097d`–`0x100109a4` копирование `RECT`, `OffsetRect(&dst,dx,dy)` (`0x100109A4`); `0x100109aa`–`0x100109b2` `MapClipScreenRects(&src,&dst)`; `0x100109b7`–`0x100109d4` `DrawSpriteBlend(0,g_currentSurface,surface,&dst,&src,0)` (`[edx+14h]`); эпилог `0x100109d7`–`0x100109dd`.
- **Разбор различий:** Единственный hunk `@@ -0x10010950,24 +0x1000cbf0,24 @@`: в нашем коде `mov ebx,[g_bgOffsetX]` и `mov edi,[g_bgOffsetY]` стоят сразу после `push ebx`/`push edi`, до `test esi,esi`/`jl 0x6b`; в ref они находятся после `jl` (в ветви `surface >= 0`, `0x10010966`/`0x1001096c`). Соответственно `jl 0x77` против `jl 0x6b` — смена displacement из-за длины пролога. `mov eax,[ecx]` также стоит после `push edx/push esi` в нашем коде вместо ref до `push edx`; значения и порядок вызовов не меняются. Все 12 инструкций совпадают по смыслу/операндам.
- **Эквивалентность поведения:** да — при `surface < 0` обе версии ничего не делают (лишние чтения глобальных переменных без побочных эффектов); при `surface >= 0` передаются те же `dx/dy`, rect'ы и аргументы.
- **Рекомендуемое действие / фикс-план:** оставить как residue (load scheduling tie-break).
