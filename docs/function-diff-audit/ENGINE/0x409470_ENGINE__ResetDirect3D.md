# ENGINE — `ENGINE::ResetDirect3D` (`0x409470`)

- **Модуль:** ENGINE
- **Функция / адрес:** `ENGINE::ResetDirect3D`, `0x409470`
- **Совпадение:** 99.526066% (`reports/reccmp/ENGINE.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Три hunk'а — только другие stack-слоты под `&m_device`/`m_screenWidth`/`&m_primarySurface` и перестановка `fidiv`; код и константы совпадают.
- **Наш исходник:** `sd1_source/ENGINE/g08_d3d.cpp:324-608`
- **Ref-доказательство:** `ref/rea/ida/ENGINE/asm/409470.asm` — hunk 0: `lea esi,[ebx+0x90168]` сохраняется ref `[esp+2c]`, recomp `[esp+30]`, но читается из своего же слота позже (hunk 2); hunk 1: `m_screenWidth` в ref `[esp+30]`/recomp `[esp+2c]`, `fidiv` использует соответствующий слот; hunk 2: `&m_primarySurface` spill из другого слота. Все Release/GetAvailableVidMem/CreateSurface/SetViewport2/GetCaps/SetRenderState/SetTextureStageState/QueryInterface и константы 1.2272952f, 0x43800000, 0x10002000, 0x1000, флаги 0x6218/0x4200/0x6000/0x24000, ref-страницы сохранены.
- **Разбор различий:** Единственные несовпадения — смещения `[esp+2c]`/`[esp+30]` и позиция `fidiv` до/после соседних `mov`; каждое чтение использует тот же слот, куда писала соответствующая версия. Нет других отличий.
- **Эквивалентность поведения:** да — значения, вызовы и порядок эффектов идентичны; это чистый stack-slot/scheduling residue.
- **Рекомендуемое действие / фикс-план:** Оставить как residue.
