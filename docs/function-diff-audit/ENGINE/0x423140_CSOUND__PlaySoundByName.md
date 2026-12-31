# ENGINE — `CSOUND::PlaySoundByName` (`0x423140`)

- **Модуль:** ENGINE
- **Функция / адрес:** `CSOUND::PlaySoundByName`, `0x423140`
- **Совпадение:** 79.166667% (`reports/reccmp/ENGINE.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Четыре hunk'а — другая раскладка регистров/stack-слотов в цикле поиска звука (`soundIndex/variant/currentSound/currentSub`), переставленные ветви вокруг `rand/idiv` и spill'ы `volume/currentVolume`; все условия, поля, вызовы и константы совпадают.
- **Наш исходник:** `sd1_source/ENGINE/g03_sound.cpp:131-227`
- **Ref-доказательство:** `ref/rea/ida/ENGINE/asm/423140.asm` — ref: `m_dsound` +0x6a6f4, `m_soundDisabled` байт +0x46e9, `m_defaultSub.m_volume` +0x46c8, `m_currentSub` +0x6a788, `m_currentSound` +0x6a784, `m_soundCount` +0x6a6ec, звук stride 0x220 (`m_name` +0x46ec, `m_variantCount` +0x473c, `m_variantIndex` +0x4740, `m_flags` +0x4748, `m_subs` +0x474c, `m_buffers` +0x48cc); вызовы `_strcmpi`, `_rand`, `LoadSound`, `AllocateStreamBuffer`, `GetStatus`, `GetVolume`, `SetCurrentPosition`, `Play`, `SetSoundParam`; константы `-100`, `-1000`, `-10000`, `0x10`, `0x6a6f4/46e9`, бит 1/2 флагов.
- **Разбор различий:** Hunk 0: ref хранит `soundIndex` в `eax/[esp+10]`, `variant` в `edi`, `-1` в esi; recomp — `soundIndex` в edi, `variant` в esi, `m_currentSound`/`m_currentSub` в других слотах; ветви `m_currentSound<0`, `variantCount>1`, `variant<0`, `variantIndex==variant`, `flags&1`, `AllocateStreamBuffer`, цикл `sub<0x10` и `status&1` имеют те же условия и вызовы. Hunk 1: `sub [esp+14],0xc8` (volume-=200) использует слот `[esp+10]` в recomp. Hunk 2: spill `volume` перед `SetSoundParam(2, volume)` и `currentVolume`/`flags==0` — другие слоты. Hunk 3: чтение `currentVolume` после `GetVolume`, проверка `<= -10000`, `SetCurrentPosition(0)`, `flags&2`/`flags&1` совпадают.
- **Эквивалентность поведения:** да — проверены все поля, ветви и вызовы; отличия только в регистровом/stack распределении.
- **Рекомендуемое действие / фикс-план:** Оставить как residue.
