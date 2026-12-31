# TOOLS_TACTIC — `TACTIC::Realize` (`0x100037a0`)

- **Модуль:** TOOLS_TACTIC
- **Функция / адрес:** `TACTIC::Realize`, `0x100037a0`
- **Совпадение:** 90.36%
- **Вердикт:** TIE-BREAK
- **Краткий итог:** В hunk 0 переставлен порядок загрузки массивов `cornerXOffsets`/`cornerYOffsets` и изменены индексы x87, но итоговые `windFaces[].x/y` и поворот те же; hunk 1 — только смещения переходов и порядок копирования `g_mapRect` в аргументы `InitQuad`.
- **Наш исходник:** `sd1_source/TOOLS_TACTIC/e_draw.cpp:177-261`
- **Ref-доказательство:** `ref/rea/ida/TOOLS_TACTIC/asm/100037A0.asm` — hunk 0 (`0x100038fb–0x10003974`): ref загружает `[esp+eax+0x10]` (`cornerX` или `Y`) первым, затем `[esp+eax+0x20]`, recomp — наоборот (`0x1000459b` загружает `+0x20`, затем `+0x10`); при этом обе версии умножают оба на `0.0635`, считают `rotatedY = offsetY*cos - offsetX*sin` и `x = (offsetY*sin + offsetX*cos)*screenWidth + centerX`, `y = rotatedY*screenHeight + centerY`, используя `fcos/fsin` от `m_compassAngle` и `screenWidth/Height` из `g_screenWidth/Height`; проверил трассировку стека: ref получает x/y из `offsetY` (массив `var_18C`) и `offsetX` (`var_19C`) в исходном порядке, recomp меняет их местами при загрузке, но `fmul st(3)/st(5)` и `fsubp` в итоге дают те же числа. После цикла `rep movsd` копирует 8 dword `windFaces` в маркер/буфер и вызывает `DrawProjectedTriangles(&windFaces[0]/[2], m_windTexture)` — те же вызовы/смещения. Hunk 1 (`0x10003a7f–0x10003aea` / `0x100046ed–0x1000475a`): вызовы `SetRenderState`, `DrawProjectedTriangles`, `InitQuad` те же; ref копирует `g_mapRect` (4 dword) в аргумент `InitQuad` через `eax`, recomp через `edx/eax/ecx` (порядок `mov` иной, значения те же); ветки восстановления `state17Set/state1BSet` и смещения переходов те же.
- **Разбор различий:** В hunk 0 нет изменений call target, строк или констант; разница только в порядке загрузки двух массивов и x87-стековых индексах (`fld st(1)/st(2)/(3)/(4)`), что эквивалентно переставленной формуле. В hunk 1 изменены только адреса/регистры; все четыре значения `g_mapRect` (`[g_mapRect+0/+4/+8/+0xc]`) и `m_windTexture`/`g_compassTexture` совпадают.
- **Эквивалентность поведения:** Да.
- **Рекомендуемое действие / фикс-план:** Оставить как residue.
