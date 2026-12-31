# CinemaSun — `CINEMASUN::Apply` (`0x10001400`)

- **Модуль:** CinemaSun
- **Функция / адрес:** `CINEMASUN::Apply`, `0x10001400`
- **Совпадение:** 97.36% (`reports/reccmp/CinemaSun.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Отличия только в порядке стековых store/load и x87-загрузок; все значения `sunDirVector`/`sunLength`, аргументы `SetVec3`/`SetFloat`/`SetInt`/`SendMessage`, строки и индексы совпадают. Ветви и вызовы не изменены.
- **Наш исходник:** `sd1_source/CinemaSun/CINEMASUN.cpp:179-268`
- **Ref-доказательство:** `ref/rea/ida/CinemaSun/asm/10001400.asm` — расчёт `m_sun.x/y/z` и `sunDirVector` (`0x10001549`–`0x100015c8`), `SetInt(1,...)`/`SetFloat(6,...)` (`0x10001688`–`0x100016b8`), подготовка `sky`-пакета (`0x10001712`–`0x10001800`); остальные вызовы `FindEntityByName`/`SetVec3`/`LoadTextureResource`/`SendMessage` совпадают.
- **Разбор различий:** Три hunks (`93` ref / `93` recomp инструкций). В первом ref считает `m_sun.z`, сохраняет `cos/sin` в `[esp+0x14]/[0x18]`, затем пишет вектор `[esp+0x20]/[0x24]/[0x28]/[0x2c]`; recomp добавляет запись `[esp+0x28]=ecx` раньше, но все три компоненты и `sunDirVector` в итоге лежат в тех же `[esp+0x24]/[0x28]/[0x2c]`. Две x87-квадратичные суммы (`[0x20]`, `[0x1c]`, затем после двух push `[0x20]` = прежний `[0x18]`) дают те же три квадрата и `sqrt`/`fdivr`; `push ecx/push 1` меняют `esp`, но recomp-адрес `[esp+0x20]` учитывает это. Во втором hunk `mov ecx,[esi+0x6f14]` перенесён до `mov eax,[edi]` — оба чтения независимы, `call [eax+0x30]` получает те же аргументы (`6`, `m_seaSpeed`). В третьем hunk загрузки `m_textureMoon[0]`, `m_textureSky[0]`, `m_textureSea[0]`/`m_current` и x87-сохранение qword для `SendMessage` переставлены относительно push-ов; все push-аргументы `"ffllllffff"` и значения `m_skyTile/.../m_sun` совпадают, смещения `sub esp` и `lea` корректны с учётом stack-изменений. Ни один call target/константа/ветвь не изменён.
- **Эквивалентность поведения:** Да — все вызовы, поля и численные преобразования те же; отличия сводятся к перестановке независимых загрузок/сохранений и аргументов стека.
- **Рекомендуемое действие / фикс-план:** Оставить как compiler tie-break/residue.
