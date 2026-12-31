# ENGINE — `CSOUND::SetSoundParam` (`0x4237f0`)

- **Модуль:** ENGINE
- **Функция / адрес:** `CSOUND::SetSoundParam`, `0x4237f0`
- **Совпадение:** 87.405159% (`reports/reccmp/ENGINE.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Три hunk'а — регистры/stack-слоты для `id/type/value/soundIdx/sub` и ветвей switch, а также порядок загрузки аргументов; все проверки границ, константы и vtbl-вызовы совпадают.
- **Наш исходник:** `sd1_source/ENGINE/g03_sound.cpp:359-475`
- **Ref-доказательство:** `ref/rea/ida/ENGINE/asm/4237F0.asm` — ref: `m_dsound` +0x6a6f4, `m_soundDisabled` +0x46e9, `soundIdx=id&0xffff`, `sub=id>>16`, границы `0x300`/`0x10`, `m_buffers` +0x48cc, `m_defaultSub` +0x46c8/+0x46cc/+0x46d0, `m_soundVolume` +0x46e4, `m_subs[].m_pan/m_volume` +0x474c/+0x4750, vtable `SetPan` +0x40/`SetVolume` +0x3c, `lpContext->m_camMatrix` +0/1/2/6/7/8, clamp'ы [-10000,10000], `dist>=1.0f` и `200.0f`, `m_listenerPos`, `g_f_zero`; `switch` типы 0/1/2/3.
- **Разбор различий:** Hunk 0: `mov eax,[esp+28]` (id) и `ecx=[esp+30]` (value) распределены по разным регистрам в recomp (`eax`/`ecx`); ветвь `id<0` ставит `esi=ecx, ebp=ecx`, валидная ветвь `esi=id&0xffff, ebp=id>>16`, проверка `esi<0x300`, `ebp<0x10`, `buffer!=0`, затем switch; цели `jmp [edx*4+OFFSET1]` те же. Hunk 1/2: в case 1/2 меняются регистры clamp-переменной (`eax`↔`ecx`, `ebx`), но условия `>10000`/`<-10000`/`>0`/`< -10000`, запись `m_subs[].m_pan/m_volume` и вызовы `SetPan`/`SetVolume` совпадают; case 0/3 и расчёт pan/cos/atan в обоих идентичны.
- **Эквивалентность поведения:** да — все условия, clamp-границы, смещения и вызовы совпадают; отличия — регистровый/stack layout.
- **Рекомендуемое действие / фикс-план:** Оставить как residue.
