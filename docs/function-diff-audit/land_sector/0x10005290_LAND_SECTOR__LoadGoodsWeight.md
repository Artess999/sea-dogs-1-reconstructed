# land_sector — `LAND_SECTOR::LoadGoodsWeight` (`0x10005290`)

- **Модуль:** land_sector
- **Функция / адрес:** `LAND_SECTOR::LoadGoodsWeight`, `0x10005290`
- **Совпадение:** 96.26% (`reports/reccmp/land_sector.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Очистка массивов, открытие `goods.idf`, цикл чтения `name/type/weight`, `Close`, деструктор и оба catch-обработчика совпадают; отличие — только размер кадра на 8 байт и сдвиг catch/throw-слотов.
- **Наш исходник:** `sd1_source/land_sector/d_loaders.cpp:682-718`
- **Ref-доказательство:** `ref/rea/ida/land_sector/asm/10005290.asm` — `0x100052a9` `mov eax,222DCh`; `0x100052c0`–`0x100052da` два `rep stosd` по `128` элементов (`ebx+5410h` weights, `ebx+5610h` types); `0x100052dc` `call sub_10001400` (IDF ctor); `0x100052e7`–`0x100052f9` `"resource\\worlds\\goods.idf"` + `Open`, при неудаче dtor и выход; `0x10005317`–`0x1000538f` цикл `FindField(record,"name")`, `sscanf("%d")` в `m_types` и `m_weights`; `0x10005391` `Close` (`sub_10001610`), `0x1000539c` dtor (`sub_100014D0`); catch `0x100053bf`–`0x10005410`.
- **Разбор различий:** Hunk `@@ -0x10005290,19 +0x10005230,19 @@`: `mov eax,0x222dc` против `0x222d4` (frame в ref на 8 байт больше). Hunk `@@ -0x100053ae,29 +0x1000534e,29 @@`: catch `e` `[ebp-0x222e4]` против `[ebp-0x222dc]`, `throw 0` temp `[ebp-0x222e8]` против `[ebp-0x222e0]`, `lea` соответственно. Все инструкции тела и вызовы идентичны; смещения отличаются только в catch/throw-слотах, логика тела та же.
- **Эквивалентность поведения:** да — memset/чтение полей/закрытие и обработка исключений полностью эквивалентны.
- **Рекомендуемое действие / фикс-план:** оставить как residue (frame/slot layout tie-break).
