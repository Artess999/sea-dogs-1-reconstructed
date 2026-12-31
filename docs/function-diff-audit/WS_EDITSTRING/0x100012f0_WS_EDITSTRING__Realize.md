# WS_EDITSTRING — `WS_EDITSTRING::Realize` (`0x100012f0`)

- **Модуль:** WS_EDITSTRING
- **Функция / адрес:** `WS_EDITSTRING::Realize`, `0x100012f0`
- **Совпадение:** 98.33% (`reports/reccmp/WS_EDITSTRING.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Recomp поднимает чтение `m_caretOn` до ветви `if (m_editActive)` и устраняет повторную загрузку после ветви; на обоих путях значение к проверке `if (blink && ...)` одно и то же.
- **Наш исходник:** `sd1_source/WS_EDITSTRING/WS_EDITSTRING.cpp:85-148`
- **Ref-доказательство:** ref/rea/ida/WS_EDITSTRING/asm/100012F0.asm — 0x100012f0-0x100014a6 (Layout, drawRect, m_flags, MeasureText, SetFontClipRect, DrawFontText vtable+0x5c/0x54); 0x100014ac-0x10001500 (m_editActive: timeGetTime()%500 > 250, запись m_caretOn [esi+0x10a0], загрузка blink, проверки m_editActive/m_inside); 0x10001500-0x10001588 (strncpy visibleText, MeasureText, Floor, DrawFontText "|", return 0).
- **Разбор различий:** Hunk 0 (`0x1000148c,33`): ref после второго `call [edx+0x5c]` (SetFontClipRect) делает `mov eax,[esi+0x10a4]` (m_editActive), `test eax,eax`, `jz 0x14d6`; если editActive!=0 — timeGetTime/деление/сравнение, `mov [esi+0x10a0],eax` (m_caretOn), затем в 0x100014d6 `mov eax,[esi+0x10a0]`; если ветвь пропущена — грузит m_caretOn в 0x14d6 и проверяет. Recomp: `mov ecx,[esi+0x10a4]` (editActive), `mov eax,[esi+0x10a0]` (старый m_caretOn), `test ecx,ecx`, `je 0x14dc`; на ветви true — те же timeGetTime/%500/>250, `mov [esi+0x10a0],eax` (новый blink), затем сразу `test eax,eax`; на ветви false — переход на тот же `test eax,eax` с ранее загруженным старым m_caretOn. Между ранней загрузкой и `test eax` на ветви false нет вызовов/записей [esi+0x10a0]; на ветви true eax перезаписывается тем же вычисленным blink и тем же сохраняется в m_caretOn. Условия `blink && m_editActive && m_inside`, строки/константы 0x500/0xfa, 4.0f/0x200/"|" и вызовы timeGetTime/MeasureText/DrawFontText совпадают. Дальнейшие инструкции 0x100014dc..0x10001588 совпадают с ref.
- **Эквивалентность поведения:** Да. Значение blink на обоих путях ветви совпадает; удалена только избыточная повторная загрузка из памяти без промежуточных записей/вызовов.
- **Рекомендуемое действие / фикс-план:** Оставить как residue; исходники не менять.
