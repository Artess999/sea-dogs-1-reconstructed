# MENU — `OptionsWindow::Create` (`0x10008e00`)

- **Модуль:** MENU
- **Функция / адрес:** `OptionsWindow::Create`, `0x10008e00`
- **Совпадение:** 99.10% (`reports/reccmp/MENU.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Все четыре hunks — обмен двух локальных stack-слотов (`[esp+0x14]`/`[esp+0x10]`) с согласованным обменом всех обращений и одна перестановка `mov edx,[esp+...]` относительно `push eax`; значения, адреса и ветви совпадают.
- **Наш исходник:** `sd1_source/MENU/window_options.cpp:69-269`
- **Ref-доказательство:** `ref/rea/ida/MENU/asm/10008e00.asm` — `0x100094c8`–`0x100094fa` (загрузка `edx` перед `DrawImageAt`), `0x1000979e`–`0x100098da` (слоты `selected`/`widget`), `0x1000985c`–`0x100098b5`.
- **Разбор различий:** Четыре hunks (`111` ref / `111` recomp инструкций). В первом ref загружает `mov edx,[esp+0x14]` после одного `push 1` (0x100094e7), recomp читает `[esp+0x1c]` после трёх push (`push 1` 0x1000e1f7, `push eax` 0x1000e1fc, `push ecx` 0x1000e1fd: `0x1c - 0xc = 0x10`, как и у ref `0x14 - 0x4 = 0x10`); адрес `DrawImageAt` и аргументы те же. В остальных hunks ref хранит `selected` в `[esp+0x14]`, а указатель/значение `m_slots[...]` — в `[esp+0x10]`; recomp хранит `selected` в `[esp+0x10]`, указатель — в `[esp+0x14]`, и все чтения/записи в цикле `while (index < ...)`, `SetEnabled`, `SetTitle` заменены согласованно. В одном месте ref делает `mov [esp+0x14], ebx`, recomp `mov [esp+0x10], eax` при `eax == ebx` (после `mov eax,ebx`). Ветви `jle/jg/jmp` отличаются только смещениями из-за новой раскладки; вызовы `CreateLayoutButton`, `SetTitle`, `SetEnabled`, `OffsetRect`, `DrawImageAt`, `GetSpriteRect`, `LoadImageCached`, `GetInt/GetPoint`, финальные циклы по `m_languages`/`m_deviceCount` и `g_menuPath->GetKey` идентичны. Пропущенных/лишних действий нет.
- **Эквивалентность поведения:** Да — переставлены только чтения/записи эквивалентных стековых слотов и момент загрузки регистра; все вызовы, константы и ветви совпадают.
- **Рекомендуемое действие / фикс-план:** Оставить как compiler tie-break/residue.
