# ENGINE — `ENGINE_3D_RENDERER::DrawMesh` (`0x41d5a0`)

- **Модуль:** ENGINE
- **Функция / адрес:** `ENGINE_3D_RENDERER::DrawMesh`, `0x41d5a0`
- **Совпадение:** 39.784946% (`reports/reccmp/ENGINE.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Три hunk'а — frame 0x64 против 0x7c, другие stack-слоты locals, повторные загрузки `tri->index[]`/указателей (codegen) и регистры; FPU asm-блок и все ветви/вызовы `ClipPolygon`/`SendEntityCommand` совпадают.
- **Наш исходник:** `sd1_source/ENGINE/g12_math.cpp:811-1109`
- **Ref-доказательство:** `ref/rea/ida/ENGINE/asm/41D5A0.asm` — ref/ recomp: inline-asm transform loop 0x41D5EC–0x41D753 и 0x425ADC–0x425C43 идентичны (fnstcw/and 0xFCFF/fldcw ... or 0x300/fldcw, те же смещения g_clipM*, g_planeScaleACached/BCached, g_alphaRamp, g_activeDepthAlphaScale, g_invZScale, g_projScaleCached, g_depthFogScale, пороги 0xFFFF, сдвиги 0x18); вызовы `ENGINE::ClipPolygon` (0x41DA34) и `SendEntityCommand` (0x41DF10); сравнения `triCount<=0/vertCount<3`, `outCount<0xc8`, `group`, `backface`, `clipSum & (clipSum>>1)`, `clipSum==0`, `m_polyCount`, `rejectCount==0`, `triangleIndex<triCount`; смещения `g_transformedVertices` (clipX/Y/Z/flags/screenX/Y/fog/invZ/diffuse/color/texU/V), `g_screenVertices` (32 байта), индексы stride 0x30/0x10.
- **Разбор различий:** Hunk 0–1: только слоты `fpuCw`/`alphaIndex` (`[ebp-0x10]`↔`[ebp-0x1c]`, `[ebp-0x2c]`↔`[ebp-0x24]`), остальной inline asm совпадает. Hunk 2: ref кэширует индексы `tri->index[0/1/2]` в ebx/eax/edi и считает area/позиции через них; recomp многократно перезагружает `tri->index[]` из `[ebp-0xc]` и использует другие stack-слоты для `outCount/group/triangleIndex/triCount/verts/triangles`, а также иначе разворачивает циклы копирования вершин (`copy_vertex`/reject); при этом все условия, формулы area, чтения/записи полей и вызовы совпадают. Различие `ftst` vs `fcomp 0.0` на area эквивалентно (`!(area>0)`).
- **Эквивалентность поведения:** да — сверить area-формулу, clip-флаги, условия `rejectCount`, границы `outCount<200`, вызовы ClipPolygon/SendEntityCommand и inline asm: поведение идентично, хотя codegen сильно разошёлся из-за формы доступа к `tri->index`/stack layout.
- **Рекомендуемое действие / фикс-план:** Оставить как residue.
