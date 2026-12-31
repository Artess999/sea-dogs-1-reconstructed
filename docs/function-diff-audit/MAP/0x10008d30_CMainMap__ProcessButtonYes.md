# MAP — `CMainMap::ProcessButtonYes` (`0x10008d30`)

- **Модуль:** MAP
- **Функция / адрес:** `CMainMap::ProcessButtonYes`, `0x10008d30`
- **Совпадение:** 92.62% (`reports/reccmp/MAP.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Весь switch (`0x21` reputation, case 6/32 salary, case 12 mutiny, случаи 0–5/9/10 event), все вызовы и строки совпадают; отличия — frame `0x14` vs `0x10`, отсутствие мёртвого `wait; mov [ebp-0x14],0`, слоты catch/return-temp и смещения jump table.
- **Наш исходник:** `sd1_source/MAP/10_cmainmap5.cpp:236-303`
- **Ref-доказательство:** `ref/rea/ida/MAP/asm/10008D30.asm` — `0x10008d48` `sub esp,14h`; `0x10008d58` `wait`, `0x10008d59` `mov [ebp-14h],edi` (слот больше нигде не читается); `0x10008d5c`–`0x10008d5f` `SetMessages(0,0,0)`; `0x10008d64`–`0x10008d7f` switch по `m_messageType` (`0x21`, таблица `byte_10008ED0`); case 33 `0x10008d86`; case 6/32 `0x10008da1`/`0x10008db9` с `m_crewSalary`, `m_profile.m_items[0]` (`+1D4h`), `m_crewAngryFlag`; case 12 `0x10008df1` (`"BuntR1"`, длина 7, сообщение `0xBD3`); групповой case 0–5/9/10 `0x10008e18` (`MSG_CORE_SET_INTERFACE_DATA` `0x204`, размер `0xE8`, `StartNewSector` `0x100048B0`); catch `0x10008e6b`–`0x10008eb3`.
- **Разбор различий:** Hunk `@@ -0x10008d30,27 +0x10007620,25 @@`: `sub esp,0x14` против `0x10`; ref содержит `wait; mov [ebp-0x14],edi`, у нас этой пары нет (слот не используется ни в теле, ни в catch). Hunk `@@ -0x10008e5a,46 +0x10007746,46 @@`: `mov eax,[ebp-0x18]` против `[ebp-0x14]`, `mov [ebp-0x1c],0` против `[ebp-0x18]`, `lea eax,[ebp-0x1c]` против `[ebp-0x18]` — сдвиг EH-слотов; записи jump table `dd start+...` сдвинуты на `-4` из-за длины кода, байты case-map (`db 0,0,0,0,0,0,1,5,5,0`) совпадают. Все call target'ы (`SetMessages`, `StartNewSector`, `Send_Message` vtable) и константы те же.
- **Эквивалентность поведения:** да — switch-ветви и вызовы идентичны; `wait` и запись в непрочитанный слот не меняют наблюдаемого результата.
- **Рекомендуемое действие / фикс-план:** оставить как residue (frame/dead-store/jump-table layout tie-break).
