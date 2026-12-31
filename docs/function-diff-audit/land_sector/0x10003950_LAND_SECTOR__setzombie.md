# land_sector — `LAND_SECTOR::setzombie` (`0x10003950`)

- **Модуль:** land_sector
- **Функция / адрес:** `LAND_SECTOR::setzombie`, `0x10003950`
- **Совпадение:** 91.00% (`reports/reccmp/land_sector.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Все ветви для human/spawn/drunkard/zombie/crowd/NPC, вызовы и аргументы сообщений совпадают; различия — размер кадра, смещения локальных слотов/ветвлений и байты case-map jump table, которые reccmp выводит как `db`.
- **Наш исходник:** `sd1_source/land_sector/d_loaders.cpp:146-276`
- **Ref-доказательство:** `ref/rea/ida/land_sector/asm/10003950.asm` — `0x10003950`–`0x10003a58` (пролог, `CheckModelType`, player-spawn цикл и `strcmp` с `m_locationName`); `0x10003a4b`–`0x10003beb` (human path: `_strcmpi(...,"cave")`, `CreateEntityDefault("man",4,0)`, `Send_Message(MSG_CHARACTER_CONFIGURE)`, `GetEntity`, `m_playerSpawned=1`); `0x10003c07`–`0x10003f71` (выбор по `entityClass`: case 2/3/9/10 crowd, 5/6/7 drunkard, 11/12 zombie; `CreateEntityDefault("drunkard"/"zombi")`, `MSG_CHARACTER_CONFIGURE`, `MSG_CHARACTER_ADD_WAYPOINT`); `0x10003f74` (`inc ecx` default case); catch-обработчики `0x10003f7a`–`0x10003fcb`.
- **Разбор различий:** Hunks `@@ -0x10003950,37 +0x10003900,37 @@`, `0x100039f7`, `0x10003aa7`, `0x10003b12`, `0x10003beb`, `0x10003cc8`, `0x10003d49`, `0x10003e5f`, `0x10003f60`: frame `0x94` против `0x8c`, сдвиги локальных слотов (`-0x88/-0x84/-0x98/-0x9c`, модельное имя `-0x80` и т.д.) и относительных переходов; в `0x10003f60` дополнительно выводятся `db 0,1,4,2,2,2,4,1,1,3,3` — байты case-map для типов 2..12 (`jpt_10003C5A`), они соответствуют нашим `case`-меткам (5/6/7 → drunkard; 11/12 → zombie; 2/3/9/10 → crowd; 4/8 → default). Все call target'ы и форматы (`"slffff"`, `"sslffffll"`, `"sslffffl"`, `"ff"`), строки `"drunkard"/"zombi"/"man"/"cave"` и константы совпадают. Пропущенных/лишних statement'ов нет.
- **Эквивалентность поведения:** да — выбор типа, создание сущности, конфигурация, назначение владельца и waypoint'ы идентичны; различаются только адреса/слоты.
- **Рекомендуемое действие / фикс-план:** оставить как residue (frame/slot/jump-table layout tie-break).
