# ENGINE — `ENGINE_3D_RENDERER::ApplyCamera` (`0x41bc40`)

- **Модуль:** ENGINE
- **Функция / адрес:** `ENGINE_3D_RENDERER::ApplyCamera`, `0x41bc40`
- **Совпадение:** 93.023256% (`reports/reccmp/ENGINE.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Три hunk'а — коммутативное умножение x87, перестановка сохранений `g_clip*` вокруг вычислений `c*` и порядок загрузок `m_projScale`/`m_center*`; все поля/ветви `useMatrix` и матрицы совпадают.
- **Наш исходник:** `sd1_source/ENGINE/g12_math.cpp:231-363`
- **Ref-доказательство:** `ref/rea/ida/ENGINE/asm/41BC40.asm` — ref 0x41BE8B–0x41BF...; recomp 0x42437B...: те же `m_orient[0..8]` (+0x9c390..+0x9c3b0), `m_view[0..8]` (+0x9c458..+0x9c478), `m_cameraRotation/Position`, `g_clipM*`, `g_projScaleCached`, `g_screenCenterX/Y`, `g_planeScaleA/B`; ветви `if (useMatrix)` (запись matrix m4[...] и констант 0.0f/1.0f) и `else` (чтение matrix) совпадают; вызовы `cos/sin` инлайнятся в `fcos/fsin`, формулы r00..r23/c00..c23 те же; `m_orient[0..8]` +0x9c390..+0x9c3b0, `m_view[0..8]` +0x9c458..+0x9c478.
- **Разбор различий:** Hunk 0: `fld a; fmul b` ↔ `fld b; fmul a`. Hunk 1: сохранения `g_clipM10/M11/M12/g_clipTy` перенесены до/после x87-расчётов `c*`, но источник каждого значения и destination совпадают (карта: M01=[esp+24]→старый, M02=[esp+30], M11=[esp+1c], M12=[esp+14], Ty=[esp+10]); порядок вычисления c10..c23 тот же. Hunk 2: переставлены загрузки `g_screenCenterY`/`g_planeScaleBCached` и `g_screenCenterX`/`g_planeScaleACached` относительно `fstp g_clipM00`, без изменения значений.
- **Эквивалентность поведения:** да — все ветви/поля/константы идентичны; отличия — кодогенерация и планировка.
- **Рекомендуемое действие / фикс-план:** Оставить как residue.
