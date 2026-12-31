# ENGINE — `ENGINE::SetDisplayMode` (`0x4088d0`)

- **Модуль:** ENGINE
- **Функция / адрес:** `ENGINE::SetDisplayMode`, `0x4088d0`
- **Совпадение:** 94.327391% (`reports/reccmp/ENGINE.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** 11 hunk'ов — перераспределение stack-слотов locals (указатели на поля, total/caps/desc/pf/fx, aspect), регистровые переименования и планировка push'ей/x87; все COM-вызовы, константы и условия совпадают.
- **Наш исходник:** `sd1_source/ENGINE/g08_d3d.cpp:24-322`
- **Ref-доказательство:** `ref/rea/ida/ENGINE/asm/4088D0.asm` — все проверенные вызовы: `CoCreateInstance`, `Initialize` (vtbl+0x48), `SetCooperativeLevel` (+0x50, флаги 8/0x13), `QueryInterface` (+0), `SetDisplayMode` (+0x54), 2× `GetAvailableVidMem` (+0x5c, caps 0x10002000/0x1000), `CreateSurface` (+0x18), `DirectDrawCreateClipper`, `SetHWnd`, `SetClipper`, `Release`, `GetPixelFormat` (+0x54), `GetAttachedSurface` (+0x30), `Blt` (+0x14), `Flip` (+0x58), `CreateViewport/CreateDevice`, `GetCaps` (+0xc), `SetRenderState` (+0x58), `SetTextureStageState` (+0xa0), `InitTextureCache`, `SetClipScaleB`, `QueryInterface` gamma; константы caps 0x10002000/0x1000/0x20001000/0x10001000, фильтр 6/5/4/3/2 и fallback `(dword)&m_gammaControl`.
- **Разбор различий:** Hunk 0–2: локали `ddrawDevice/width/height/frame`, указатели на поля `m_viewport/m_device/m_primarySurface/m_gammaControl` лежат в других слотах; `fild`/`fidiv` aspect переставлены относительно загрузок height/width. Hunk 3: два вызова `GetAvailableVidMem` имеют другой порядок push'ей/регистров, но те же 4 аргумента (this, &caps, &total, &out) и те же адреса out-полей +0x9c188/+0x9c18c. Hunk 4–6: расходится только слот под `pixelFormat`/`caps` и spill результата. Hunk 7–9: временные вычисления `filter` 6..2/fallback используют другие регистры и слот; все SetRenderState/SetTextureStageState идут тем же порядком. Hunk 10: `rep stosd`/`SetClipScaleB`/QueryInterface gamma используют те же указатели и константу 0x43800000.
- **Эквивалентность поведения:** да — все вызовы, константы, ветви ошибок и последовательность состояний совпадают; отличия codegen/stack layout.
- **Рекомендуемое действие / фикс-план:** Оставить как residue.
