# CORE — `LCORE::LoadSublevel` (`0x10007f00`)

- **Модуль:** CORE
- **Функция / адрес:** `LCORE::LoadSublevel`, `0x10007f00`
- **Совпадение:** 92.90% (`reports/reccmp/CORE.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Frame 0x24c против 0x134 и согласованная перенумерация локальных буферов/камеры; все вызовы, строки, константы и ветви совпадают.
- **Наш исходник:** `sd1_source/CORE/g_lcore.cpp:293-376`
- **Ref-доказательство:** `ref/rea/ida/CORE/asm/10007F00.asm` (IDA size 1214): `sub esp,24Ch` 0x10007f18; `GetSpriteRect` +0x1c в 0x1000804b, `OffsetRect` с 5,5 в 0x10008084-0x1000808f, `DrawSpriteBlend` +0x14 в 0x100080b0; `CreateEntityDefault("shader",0x200,0)` и сообщение `0xd` с `0x1388`/1/1 в 0x10008199-0x100081c4; `GetEntity` +0xa0 в 0x10008239, `MSG_CORE_SPAWN_PLAYER_ENTITY 0x7d1` в 0x100082a6; `SetWorldState` +0xc4 в 0x10008302, `SetFrameFlags(4)` +0x78 в 0x10008312; EH epilogue 0x10008340-0x10008350 и catch 0x10008353-0x100083a4.
- **Разбор различий:** 6 hunk. Hunk 1: `sub esp,0x24c` против `0x134`. Hunk 2: локальные RECT/указатель текстуры сдвинуты (`[ebp-0x24c]`/`[ebp-0x10c]`, `[ebp-0x240]`/`[ebp-0x130]`, `[ebp-0x230]`/`[ebp-0x11c]` и т.д.), но адреса/поля и аргументы вызовов согласованы (`GetSpriteRect`, `OffsetRect`, `DrawSpriteBlend`, `ReleaseSprite` получают те же значения). Hunk 3-5: то же для локальных слотов (`[ebp-0x258]`/`[ebp-0x140]`, `[ebp-0x214]`/`[ebp-0x104]`, `[ebp-0x208]`/`[ebp-0x108]`, `[ebp-0x210]`/`[ebp-0x100]`) при копировании `logic_name`, `CreateEntityDefault("shader",0x200,0)`, сообщении `0xd` (`0x1388`,1,1), `GetEntity`/`SetControlledEntity`, `MSG_CORE_SPAWN_PLAYER_ENTITY 0x7d1` и `SetWorldState`/`SetFrameFlags(4)`; call target и константы совпадают. Hunk 6: только слоты catch и смещения переходов. Лишних/пропущенных операций нет.
- **Эквивалентность поведения:** Да: diff только в размере кадра/перенумерации слотов и смещениях переходов; наблюдаемые вызовы и записи идентичны.
- **Рекомендуемое действие / фикс-план:** Оставить как документированный residue (TIE-BREAK): изменения относятся к codegen/раскладке и не требуют правки исходника.
