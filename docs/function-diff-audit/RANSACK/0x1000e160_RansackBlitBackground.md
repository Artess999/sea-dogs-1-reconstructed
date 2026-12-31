# RANSACK — `RansackBlitBackground` (`0x1000e160`)

- **Модуль:** RANSACK
- **Функция / адрес:** `RansackBlitBackground`, `0x1000e160`
- **Совпадение:** 91.67% (`reports/reccmp/RANSACK.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Изменены только моменты загрузки глобальных `g_backgroundOffsetX/Y` (до/внутри ветви image>=0) и порядок загрузки `eax=[g_renderer]`; вызовы и аргументы совпадают.
- **Наш исходник:** `sd1_source/RANSACK/e_2d.cpp:373-388`
- **Ref-доказательство:** ref/rea/ida/RANSACK/asm/1000E160.asm — 0x1000e160-0x1000e18a (проверка image>=0, GetSpriteRect [eax+0x1C] с image и &src); 0x1000e18d-0x1000e1b4 (rc из src, push dy/dx, OffsetRect); 0x1000e1ba-0x1000e1e4 (RansackClipScreenRects 0x1000E630, DrawSpriteBlend [edx+0x14] с аргументами 0,currentSurface,image,&dst,&src,0).
- **Разбор различий:** Hunk 0 (`0x1000e160,24`): ref загружает `ebx=g_backgroundOffsetX` (0x1000e17c) и `edi=g_backgroundOffsetY` (0x1000e176) только после ветви `jl` (image>=0), recomp загружает их до `test esi,esi` (0x10006514/0x10006522). Глобалы только читаются, вызовов/побочных эффектов между этими точками нет, поэтому значения в ebx/edi к моменту OffsetRect одинаковы. Ref загружает `eax=[ecx]` (vtable) до push edx/esi (0x1000e186), recomp — после (0x10006538); ecx/esi между ними не меняются, вызов `[eax+0x1c]` и его аргументы (image, &src) те же. Ветви `jl` смещены только из-за длины пролога; `OffsetRect` (0x1000e1b4) и `sub_1000E630` (0x1000e1c2) — те же вызовы и аргументы. Никаких изменённых констант/полей нет.
- **Эквивалентность поведения:** Да. Чтение двух глобалов перенесено через ветвь без побочных эффектов; все вызовы и аргументы совпадают.
- **Рекомендуемое действие / фикс-план:** Оставить как residue; исходники не менять.
