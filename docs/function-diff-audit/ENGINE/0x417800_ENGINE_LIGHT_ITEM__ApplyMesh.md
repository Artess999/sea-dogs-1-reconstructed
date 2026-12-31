# ENGINE — `ENGINE_LIGHT_ITEM::ApplyMesh` (`0x417800`)

- **Модуль:** ENGINE
- **Функция / адрес:** `ENGINE_LIGHT_ITEM::ApplyMesh`, `0x417800`
- **Совпадение:** 91.739130% (`reports/reccmp/ENGINE.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Четыре hunk'а — сдвиг базы `edi` на 8 байт (`vertices+0x10` в ref против `+8` в recomp) и соответствующие смещения полей; абсолютные адреса полей и все формулы совпадают.
- **Наш исходник:** `sd1_source/ENGINE/g10_light.cpp:429-525`
- **Ref-доказательство:** `ref/rea/ida/ENGINE/asm/417800.asm` — ref `lea edi,[esi+0x10]`; обращения `[edi+0x14]` color2 = vertex+0x24, `[edi-0xc]` y(+4), `[edi-8]` z(+8), `[edi]` ny(+0x10), `[edi+4]` nz(+0x14), `[edi-4]` nx(+0xc), `[edi+0x10]` color1 = vertex+0x20, `[edi+0x18]` color2 = vertex+0x24; recomp `lea edi,[ecx+8]` и смещения `+0x1c` color2(+0x24), `-4` y(+4), `0` z(+8), `+0xc` nz(+0x14), `+8` ny(+0x10), `+4` nx(+0xc), `+0x18` color1(+0x20), `+0x1c` color2(+0x24) — все абсолютные адреса те же (три `fmul` переставлены); проверка `color2 & 0x1000000`, dot/threshold 0.0039215689f, запись color1/color2 и `g_lightPassCounterA` совпадают.
- **Разбор различий:** Hunk 0: проверка `mesh->flags &0x10`, `count<=0`, загрузка `mesh->vertices` и цветов используют сдвинутую базу; x87-порядок dot-произведения переставлен. Hunk 1–3: те же преобразования `vx/vy/vz`, `dot`, `sqrt`, `__CIpow`, `atten`, `red/green/blue` clamp-пороги 0xFF0000/0xFF00/0xFF и запись `[edi+...]`; отличается только регистр/слот базы и порядок загрузок.
- **Эквивалентность поведения:** да — все поля совпадают по абсолютным смещениям, все ветви/математика идентичны; это base-pointer tie-break.
- **Рекомендуемое действие / фикс-план:** Оставить как residue.
