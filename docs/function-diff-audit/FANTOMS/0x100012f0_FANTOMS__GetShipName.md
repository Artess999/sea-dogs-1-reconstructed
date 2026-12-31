# FANTOMS — `FANTOMS::GetShipName` (`0x100012f0`)

- **Модуль:** FANTOMS
- **Функция / адрес:** `FANTOMS::GetShipName`, `0x100012f0`
- **Совпадение:** 89.6552% (`reports/reccmp/FANTOMS.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Все отличия — выбор временного регистра retry/success и цель перехода на epilogue; обе реализации возвращают то же и выполняют ту же (включая исходный баг) проверку.
- **Наш исходник:** `sd1_source/FANTOMS/a_fantoms.cpp:70-97`
- **Ref-доказательство:** ref/rea/ida/FANTOMS/asm/100012F0.asm — проверка shipName (0x100012f7/0x100012fc), условие nation>=0 || nation<5 и count<=0 (0x10001306–0x10001318), *shipName=0/return shipName (0x1000131a–0x10001321), цикл rand()%count с cap 0x400 (0x1000132f–0x10001359), повторный rand/strcpy (0x1000135b–0x10001394), успешный путь used=1 + inlined rep movs (0x1000139d–0x100013dc).
- **Разбор различий:** Diff: 3 hunk, O=9/R=9 различающихся инструкций (reports/reccmp/FANTOMS_full.json). Hunk 1 (0x100012fc) меняет только цель je: orig 0x94 → epilogue 0x10001396, recomp 0xd5 → epilogue 0x100013d7; в обоих случаях eax уже равен shipName и pop-последовательность/ret 8 идентичны. Hunk 2 (0x1000134e–0x1000135b): orig использует ecx как retry-temp (mov ecx,ebp; cmp ecx,0x400; jl), recomp — eax (mov eax,ebp; cmp eax,0x400; jl) — та же проверка attempt<1024. Hunk 3 (0x1000139d–0x100013d6) меняет temp edx/eax в адресации inlined strcpy: orig lea eax,[edi+edx]/lea edx,[eax+eax*4]/lea eax,[esi+edx*4], recomp lea eax,[eax+eax*4] дважды/lea eax,[esi+eax*4] — те же индексы row*25*4 + offset; mov eax,ecx против mov edx,ecx и последующий mov ecx,eax/edx — те же длины копирования. Все вызовы _rand, offset-ы 0x81b08/0x33968/0x33908, cap 0x400 и inlined rep movs совпадают.
- **Эквивалентность поведения:** Да. Обе стороны сохраняют одинаковое поведение, включая забавную логическую ошибку условия nation и отсутствие явного return в успешной ветви; смещение epilogue и регистры не меняют семантику.
- **Рекомендуемое действие / фикс-план:** Оставить как residue; исходник не менять.
