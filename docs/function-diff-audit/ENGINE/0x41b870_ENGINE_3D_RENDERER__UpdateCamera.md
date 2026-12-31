# ENGINE — `ENGINE_3D_RENDERER::UpdateCamera` (`0x41b870`)

- **Модуль:** ENGINE
- **Функция / адрес:** `ENGINE_3D_RENDERER::UpdateCamera`, `0x41b870`
- **Совпадение:** 93.886463% (`reports/reccmp/ENGINE.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Один большой hunk — глобальные записи `g_clip*`/`g_projScaleCached`/`g_screenCenter*`/`g_planeScale*` переставлены между x87-вычислениями и перезагрузками локальных c00..c23; значения берутся из тех же слотов и пишутся тем же полям.
- **Наш исходник:** `sd1_source/ENGINE/g12_math.cpp:137-229`
- **Ref-доказательство:** `ref/rea/ida/ENGINE/asm/41B870.asm` — ref 0x41BAF5–0x41BC2E: сохранения `g_clipM00/M01/M02/Tx/M10/M11/M12/Ty/M20/M21/M22/Tz`, `g_projScaleCached`, `g_screenCenterX/Y`, `g_planeScaleACached/BCached` из `c00..c23`; recomp 0x423FE5–0x424660 использует те же смещения `g_clipM*` (`g_clipM20` из `[esp+48]`, `g_clipM21` из `[esp+44]`, `g_clipM01` из `[esp+40]`, `g_clipM02` из `[esp+1c]`, `g_clipM10` из `[esp+24]`, `g_clipM11` из `[esp+28]`, `g_clipM12` из `[esp+2c]`, `g_clipTy` из `[esp+30]`, `g_clipM22` из `[esp+4c]`, `g_clipTz` из `[esp+38]`, `g_clipM00` через `fstp`) — соответствие ref сохраняется; m_cameraRotation/Position поля +0x9c44c/450/... те же.
- **Разбор различий:** Hunk: `mov` в g_clip* и `fld/fmul/faddp` для `c00..c23` чередуются в ином порядке; при этом значения, загружаемые в каждый global, совпадают с ref (сопоставлены по слотам и формулам), а m_orient/m_view/rotation вычисления и вызовы cos/sin совпадают. Новых/пропущенных глобальных записей или констант нет.
- **Эквивалентность поведения:** да — те же c00..c23 и те же адреса/глобалы; это scheduling/register residue.
- **Рекомендуемое действие / фикс-план:** Оставить как residue.
