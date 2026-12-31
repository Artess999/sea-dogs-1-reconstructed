# QUEST_EDITOR — `QUEST_FILE::SaveRecord` (`0x10004570`)

- **Модуль:** QUEST_EDITOR
- **Функция / адрес:** `QUEST_FILE::SaveRecord`, `0x10004570`
- **Совпадение:** 96.0000% (`reports/reccmp/QUEST_EDITOR.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** 2 hunk-блока: только смещения переходов и разные точки размещения общего fail-epilogue (вместо `je` к общему блоку — локальный `jne` с тем же return 0).
- **Наш исходник:** `sd1_source/QUEST_EDITOR/quest_file.cpp:91-155`
- **Ref-доказательство:** ref/rea/ida/QUEST_EDITOR/asm/10004570.asm — при 0x100045bc/0x10004603/0x100046cf оригинал прыгает на общий fail (0x10004668 и т.п.), а recomp вставляет/использует эквивалентный epilogue; все 4 перехода ведут в возврат 0. Вызовы `wsprintfA`, `CreateFileA`, `ReadFile`, `SetFilePointer`, `WriteFile`, `CloseHandle` и константы доступа/флагов/размеров (`0x80`, `3`, `1`, `0x80000000`, `0x40000000`, `0xc`, `0x10c`) совпадают.
- **Разбор различий:** В hunk 0 отличаются только displacement’ы условных переходов (`0x100045bc je 0xa6` vs `je 0x144` и `0x10004603 je 0x63` vs `je 0xfd`), причём цели — те же общие return-0 блоки. В hunk 1 (`0x100046ac-...`) вызовы и аргументы записи заголовка совпадают; на `cmp esi,-1; je` оригинал прыгает на общий fail, а recomp меняет полярность на `jne` с локальным epilogue (`pop edi; pop esi; pop ebp; xor eax,eax; pop ebx; add esp,0x18; ret 4`) — это тот же возврат 0. Иных расхождений в diff нет.
- **Эквивалентность поведения:** Да. Все пути (`!m_opened`, `!record`, `!record->data`, ошибки CreateFile/ReadFile/WriteFile) возвращают то же значение и выполняют те же вызовы; различие только в кодовой раскладке fail/epilogue.
- **Рекомендуемое действие / фикс-план:** Оставить как TIE-BREAK/residue; исходник не менять.
