# WS_SLIDER — `WS_SLIDER::ProcessMessage(unsigned char *)` (`0x100019c0`)

- **Модуль:** WS_SLIDER
- **Функция / адрес:** `WS_SLIDER::ProcessMessage(unsigned char *)`, `0x100019c0`
- **Совпадение:** 98.9796% (`reports/reccmp/WS_SLIDER.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** 1 hunk: только выбор регистра (`esi` vs `edx`) при загрузке второго слова параметров `m_min`/`m_max`; все ветви сообщений и вызовы совпадают.
- **Наш исходник:** `sd1_source/WS_SLIDER/WS_SLIDER.cpp:289-362`
- **Ref-доказательство:** ref/rea/ida/WS_SLIDER/asm/100019c0.asm — проверены все case (`0x0d` MSG_ENGINE_SET_PARAMETER, `0x385` SET_FLAGS, `0x387` SET_RECT, `0x388` SET_TEXT, `0x38a` SET_NOTIFY_TARGET, `0x38e` GET_VALUE) и дефолт; вызовы `SetValue`, `VAPI_SEND_MESSAGE_OF`, `SetText`, `memset`, `memcpy`, `strlen`, `m_rect.Floor`, поля `m_min/m_max/m_flags/m_child/m_id/m_fillRect/m_rect/m_notifyId/m_notifyOwner/m_value`, константы `0x104`, `0x103`, `4`, `16..20`, `0x385`, `0x388`, `"l"`, `"s"` совпадают.
- **Разбор различий:** В hunk 0 (`0x10001b35-0x10001b72`) блок case 0x0d отличается одной инструкцией: orig `mov esi, dword ptr [esi + 4]`, recomp `mov edx, dword ptr [esi + 4]`; далее orig сохраняет `[ebx+0xa8]=esi`, recomp `[ebx+0xa8]=edx`. Значение `cursor.PeekWord(1)`/смещение `[esi+4]` то же; остальные инструкции до `call SetValue` и epilogue совпадают. Других отличий в diff нет.
- **Эквивалентность поведения:** Да. Все сообщения, аргументы, поля и возвраты совпадают; разница только в регистре временной переменной.
- **Рекомендуемое действие / фикс-план:** Оставить как TIE-BREAK/residue; исходник не менять.
