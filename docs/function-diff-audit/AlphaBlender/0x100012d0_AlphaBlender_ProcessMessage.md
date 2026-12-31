# AlphaBlender — `AlphaBlender::ProcessMessage` (`0x100012d0`)

- **Модуль:** AlphaBlender
- **Функция / адрес:** `AlphaBlender::ProcessMessage`, `0x100012d0`
- **Совпадение:** 97.7654% (`reports/reccmp/AlphaBlender.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** 1 hunk: перестановка независимых загрузок/сохранений и регистров при `realloc` (пары `edx/ecx`), без изменения всех ветвей, вызовов и аргументов.
- **Наш исходник:** `sd1_source/AlphaBlender/b_alphablender.cpp:45-169`
- **Ref-доказательство:** ref/rea/ida/AlphaBlender/asm/100012d0.asm — проверены все ветви switch (`MSG_ALPHABLENDER_CREATE_ITEM`, `FIND_ITEM`, `DESTROY_ITEM`, `DELETE_ITEM_BY_ID`, `DELETE_ITEM_BY_GEO`, `DELETE_UNUSED_ITEM`), вызовы `EnsureItemCapacity`, `new ALPHABLENDER_ITEM`, `operator delete`, `realloc`, `AllocateId` и все обращения к `m_itemCount`/`m_itemCapacity`/`m_items`/`m_items[i]`; константы `newCount+32` (`0x20`), `64`/`0x40` и т.д. совпадают.
- **Разбор различий:** В hunk 0 (`0x10001430-0x100014f5`) отличаются: `mov eax,[esp+0x24]` vs `mov ecx,[esp+0x24]` (тот же аргумент `pData`), порядок `mov ebp,[esi+0x160]`/`mov ebx,[arg+0x10]`, и при двух `realloc` пара регистров меняется (`lea ecx,[eax*4]`/`push ecx; push edx` vs `lea edx,[eax*4]`/`push edx; push ecx`) — аргументы `_realloc(oldItems, newCapacity*4)` остаются теми же. Все условия (`m_itemCount`, `newCount > capacity`, `found->m_id`, `found->m_count`, `m_geoId`), вызовы и возвраты совпадают.
- **Эквивалентность поведения:** Да. Все условия, вызовы, аргументы и изменения состояния контейнера совпадают; разница — выбор регистров/слотов и планировка независимых операций.
- **Рекомендуемое действие / фикс-план:** Оставить как TIE-BREAK/residue; исходник не менять.
