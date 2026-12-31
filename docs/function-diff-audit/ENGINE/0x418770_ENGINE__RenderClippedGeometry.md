# ENGINE — `ENGINE::RenderClippedGeometry` (`0x418770`)

- **Модуль:** ENGINE
- **Функция / адрес:** `ENGINE::RenderClippedGeometry`, `0x418770`
- **Совпадение:** 95.308311% (`reports/reccmp/ENGINE.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Пять hunk'ов — сдвиг базы `esi` на 4 байта (`clipY` в ref против `clipZ` в recomp) с компенсацией всех смещений, перестановка x87/регистров и адресов `[edx+eax]`/`[eax+edx]`; логика идентична.
- **Наш исходник:** `sd1_source/ENGINE/g11_skin.cpp:373-664`
- **Ref-доказательство:** `ref/rea/ida/ENGINE/asm/418770.asm` — ref `mov esi,g_transformedVertices[0].clipY`; записи `clipX [esi-4]`, `clipY [esi]`, `clipZ [esi+4]`, flags [esi+8..b], invZ [esi+18], fog [esi+14], screenX [esi+0xc], screenY [esi+10]`; recomp база `clipZ` и все смещения на -4: абсолютные адреса те же. Вызовы `GetTrack` (sub_4101B0, 0x418795), `SetRenderState` (+0x58, 0x418987), `BindTextureStage` (sub_4251F0, 0x4189CF/0x4190D3), `SetTextureStageState` (+0xA0), `DrawPrimitive` (+0x70, аргументы 0x2C4, 28), `ClipPolygon` (sub_4191A0, 0x418C88) и `__ftol` (0x418909/0x418CDE/0x418E76) совпадают; константы 0x3F800000 и пороги 1.0f совпадают (240000/4800 относятся к DrawSpriteQuads, не к этой функции).
- **Разбор различий:** Hunk 0: база отличается на +4 и все `[esi+N]` скомпенсированы; x87-порядок скалярных произведений/матрицы и порядок сохранений `diffuse/color/texU/texV` тот же. Hunk 1: при вычислении индексов `outputVertexCount/kept` меняется порядок `lea` и регистр, но те же значения. Hunk 2/3/4: меняются только порядок `inc/add` и форма `[edx+eax]` ↔ `[eax+edx]` (коммутативная адресация), а также `fstp` после загрузок; все пиксельные/цветовые формулы и ветви `reject/kept` совпадают.
- **Эквивалентность поведения:** да — абсолютные поля, все ветви и вызовы совпадают; это codegen/base-pointer residue.
- **Рекомендуемое действие / фикс-план:** Оставить как residue.
