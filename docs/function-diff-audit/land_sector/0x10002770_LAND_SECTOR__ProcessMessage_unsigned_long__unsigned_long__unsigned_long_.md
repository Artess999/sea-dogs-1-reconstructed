# land_sector — `LAND_SECTOR::ProcessMessage(unsigned long, unsigned long, unsigned long)` (`0x10002770`)

- **Модуль:** land_sector
- **Функция / адрес:** `LAND_SECTOR::ProcessMessage(unsigned long, unsigned long, unsigned long)`, `0x10002770`
- **Совпадение:** 86.00% (`reports/reccmp/land_sector.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Тело `return 1` с конструктором/деструктором `IDF` и обоими catch-обработчиками совпадает; все отличия — размер кадра и смещения объектных/EH-слотов.
- **Наш исходник:** `sd1_source/land_sector/c_entity.cpp:351-369`
- **Ref-доказательство:** `ref/rea/ida/land_sector/asm/10002770.asm` — `0x10002789` `mov eax,222DCh`; `0x100027a0` `lea ecx,[ebp-222D4h]; call sub_10001400`; `0x100027ab` запись возврата `1`; `0x100027b5` `call sub_100014D0`; эпилог `0x100027c0`–`0x100027d5`; EH-обработчики `0x100027d8`–`0x10002829` с `var_222E4` и `var_222EC`.
- **Разбор различий:** Единственный hunk `@@ -0x10002770,50 +0x10002740,50 @@`: ref `mov eax,0x222dc`, `lea ecx,[ebp-0x222d4]`, `mov [ebp-0x222e8],1`, `mov edx,[ebp-0x222e4]`, `mov [ebp-0x222ec],0`, `lea ecx,[ebp-0x222ec]`; наш код использует `0x222cc`, `-0x222d0`, `-0x222d8`, `-0x222d4`, `-0x222dc`. Все вызовы (`IDF::IDF` `0x10001400`, `IDF::~IDF` `0x100014d0`, `__CxxThrowException@8`), константа возврата `1`, строки логов и структура EH идентичны; различаются только 4 неиспользуемых слота кадра и вытекающие смещения.
- **Эквивалентность поведения:** да — конструктор/деструктор, возврат `1` и оба handler'а выполняются в том же порядке с теми же аргументами.
- **Рекомендуемое действие / фикс-план:** оставить как residue (frame/slot tie-break).
