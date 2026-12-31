# ENGINE — `ENGINE_3D_RENDERER::SetupCamera` (`0x41b470`)

- **Модуль:** ENGINE
- **Функция / адрес:** `ENGINE_3D_RENDERER::SetupCamera`, `0x41b470`
- **Совпадение:** 96.632997% (`reports/reccmp/ENGINE.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Четыре hunk'а — коммутативные перестановки x87-операций, порядок сохранения компонентов `planeNormal`/`m_frustum` и перемещение `lea ecx`/загрузок `m_projInvTan`; все 4 frustum-плоскости и `cos/sin` совпадают.
- **Наш исходник:** `sd1_source/ENGINE/g12_math.cpp:53-135`
- **Ref-доказательство:** `ref/rea/ida/ENGINE/asm/41B470.asm` — ref/секции: `fld [esp+0xc]; fmul [esp+0x1c]` ↔ recomp `fld [esp+0x1c]; fmul [esp+0xc]` (0x41B645/0x423B35); `cos/sin` инлайнятся в `fcos/fsin` (например 0x41B473–0x41B502), вызовы только `GeometryVec3::Set` (sub_406550, 4×: 0x41B680/0x41B713/0x41B7A8/0x41B840) и `GeometryLengthSquared` (sub_406600, 0x41B815); поля `m_cos/sin*` +0x9c418..+0x9c444, `m_projInvTan/Aspect` +0x9c44c/0x9c450, `m_view[0..8]` +0x9c458..+0x9c478, `m_frustum` плоскости +0x9c3c0/3cc/3d8/3e4 (порядок записи 0,3,1,2), константа 1.0f.
- **Разбор различий:** Hunk 0: те же множители в другом порядке x87. Hunk 1–2: `m_projInvTan`/`m_projAspect` загружаются до/после сохранения результата `Set`, `lea ecx,[esp+2c]` перенесён относительно `fdiv`, но адрес/значения те же. Hunk 3: `fsubp` переставлен относительно `mov`/сохранения; те же координаты и векторные операции. Ветвей, отличных по условию/константе, нет.
- **Эквивалентность поведения:** да — все вычисления матрицы/фрустума и записи полей эквивалентны; отличия — x87/register scheduling.
- **Рекомендуемое действие / фикс-план:** Оставить как residue.
