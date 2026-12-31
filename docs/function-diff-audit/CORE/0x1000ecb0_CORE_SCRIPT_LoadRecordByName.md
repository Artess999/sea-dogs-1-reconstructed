# CORE — `CORE_SCRIPT::LoadRecordByName` (`0x1000ecb0`)

- **Модуль:** CORE
- **Функция / адрес:** `CORE_SCRIPT::LoadRecordByName`, `0x1000ecb0`
- **Совпадение:** 95.88% (`reports/reccmp/CORE.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Единственное отличие — размещение общего блока отказа `xor ebx,ebx; jmp check` (ref переиспользует 0x1000eccd, recomp дублирует его в 0x1000532f) и связанные смещения переходов.
- **Наш исходник:** `sd1_source/CORE/d_player.cpp:539-578`
- **Ref-доказательство:** `ref/rea/ida/CORE/asm/1000ECB0.asm`: проверка `m_isOpen` 0x1000ecb9-0x1000eccb; общий отказный блок 0x1000eccd `xor ebx,ebx; jmp 0x1000ed62`; `if (!header)` 0x1000ecd4-0x1000ecda; `wsprintf`/`CreateFileA` 0x1000ecdc-0x1000ed1a; цикл проверки 0x1000ed62-0x1000edb2 (`LoadRecordAt`, `_strcmpi`, `return 1/0`).
- **Разбор различий:** Один hunk `@@ -0x1000ecb4,44 +0x100052c4,46 @@`. Все инструкции тела совпадают: проверка `m_isOpen`, `wsprintfA("%s\%s")` с `g_scriptRecordPathFormat`, `CreateFileA`, `ReadFile` 12 байт, `CloseHandle`, копирование 3 dword заголовка в объект, цикл `LoadRecordAt`/`_strcmpi` и восстановление `saved`. В ref три отказа (`m_isOpen==0`, `!header`, `CreateFileA==INVALID_HANDLE_VALUE`) прыгают на общий блок 0x1000eccd (`xor ebx,ebx; jmp 0x1000ed62`); recomp для отказа CreateFile вставляет локальную копию `jne 0x4; xor ebx,ebx; jmp 0x43` в 0x1000532d-0x10005331, а остальные переходы ведут на эквивалент 0x1000532f/цикл 0x10005376. Смещения `je/jne/jmp` изменены только из-за этой вставки/сдвига адресов; call target и константы (0xc байт, 0x80000000, 1, 3, 0x80) те же.
- **Эквивалентность поведения:** Да: все три пути отказа по-прежнему устанавливают `count=0` и переходят к одному и тому же циклу проверки; дублирование stub-блока не меняет поведение.
- **Рекомендуемое действие / фикс-план:** Оставить как документированный residue (TIE-BREAK): изменения относятся к codegen/раскладке и не требуют правки исходника.
