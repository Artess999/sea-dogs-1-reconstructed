# ENGINE — `ENGINE_RENDER_CACHE::AddColor` (`0x40e3b0`)

- **Модуль:** ENGINE
- **Функция / адрес:** `ENGINE_RENDER_CACHE::AddColor`, `0x40e3b0`
- **Совпадение:** 67.532468% (`reports/reccmp/ENGINE.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Два hunk'а — перераспределение stack-слотов под scale/fallback/loop-переменные, порядок x87-операций и регистров; обе ветви `0x3E0`/`0x7E0` сохраняют те же сдвиги и маски.
- **Наш исходник:** `sd1_source/ENGINE/g05_bfont.cpp:85-215`
- **Ref-доказательство:** `ref/rea/ida/ENGINE/asm/40E3B0.asm` — ref: `m_maxComponent` байт `[esi+1054]`, `31.0f/m_maxComponent`, `0.003921568859368563f`, `m_header[2]` (`+0x38`), `m_header[3]` (`+0x3c`); case 0x3E0: normal red<<5/green<<5/blue, fallback `<<6` (ref 0x40E729/0x40E76A); case 0x7E0: normal `<<6` (0x40E60E), fallback `<<6` (0x40E64F); вызовы `CreateSprite` (0x40E3F6), `GetTextureDesc` (0x40E426), `SpriteLock` (0x40E52E), `GetSpriteLineSize` (0x40E558), `UnlockSprite` (0x40E7CF), `SetSpriteSystemLocked` (0x40E847) и 12× `__ftol` (realloc/operator new в теле AddColor отсутствуют); запись `m_entries[m_colorCount].m_bytes[0..5]`, `m_handle` и `m_colorCount`.
- **Разбор различий:** Hunk 0: изменились слоты для `maxTo31`/`redScale/greenScale/blueScale`/`fallback*Scale`/`fallbackScale` (`[esp+14/34/38/3c/10/18/1c/20]` распределены иначе), порядок вычисления red/green/blue scale и `fmul`/`fadd`/`fstp`; условия `maxComponent > fallbackGreenScale`, `> fallbackBlueScale`, `>=31.0f`, `SpriteLock==0`, `caps->dwGBitMask == 0x3E0/0x7E0` те же. Hunk 1: меняются слоты под `red/green/blue/packedColor` и порядок загрузки `sourcePixel->m_*`; все `__ftol`, `or/shl` и записи `word ptr` совпадают.
- **Эквивалентность поведения:** да — проверены обе ветви switch и все сдвиги/маски; расхождения только в раскладке locals и x87-планировке.
- **Рекомендуемое действие / фикс-план:** Оставить как residue.
