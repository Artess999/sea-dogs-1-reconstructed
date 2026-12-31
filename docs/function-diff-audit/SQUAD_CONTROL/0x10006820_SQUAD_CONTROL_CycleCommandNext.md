# SQUAD_CONTROL — `SQUAD_CONTROL::CycleCommandNext` (`0x10006820`)

- **Модуль:** SQUAD_CONTROL
- **Функция / адрес:** `SQUAD_CONTROL::CycleCommandNext`, `0x10006820`
- **Совпадение:** 96.7391% (`reports/reccmp/SQUAD_CONTROL.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** 1 hunk: только перенос нулевой инициализации локального счётчика `attempts` и связанные регистровые перестановки; цикл, switch-случаи, `CountInactive`, `SetActive`, `SetText` и лимит 5 совпадают.
- **Наш исходник:** `sd1_source/SQUAD_CONTROL/k4_helpers.cpp:135-186`
- **Ref-доказательство:** ref/rea/ida/SQUAD_CONTROL/asm/10006820.asm — проверены цикл обнуления 5 иконок (`SetActive` с `0`, шаг `0x120`), загрузка `PLAYER` (`[esi+0x50]`, `m_stateFlags` `[ebx+0x94]`), `m_commandIndex` (`[esi+0x66828]`), switch по 0..4, вызов `CountInactive` (`sub_10001580`), `m_uiMode=1` (`[esi+0x65898]`), `attempts>5`, `m_commandIcons[m_commandIndex].SetActive(1)` и `m_command.SetText(g_commandText[m_commandIndex])`; все условия/константы совпадают.
- **Разбор различий:** Единственный hunk 0 (`0x10006820-0x10006871`) показывает, что recomp выполняет `xor ebp,ebp` и `mov [esp+0x10],ebp` (инициализация `attempts=0`) в прологе до цикла, а оригинал — `xor ebp,ebp` после `mov ebx,5` и сохраняет `0` в `[esp+0x10]` уже после цикла обнуления иконок (0x10006845). Между этими точками значение `attempts` не читается; `ebp` в цикле используется только как 0 для `SetActive`. Остальные инструкции (`mov ebx,[esi+0x50]`, switch, `inc/jg/jnz` и epilogue) совпадают, отличаются только порядок `lea edi`/`mov ebx` и смещения переходов.
- **Эквивалентность поведения:** Да. Все ветви, вызовы, значения `m_commandIndex`/`commandEnabled`/`attempts` и возврат совпадают; перенос записи нуля в неиспользуемый до цикла слот не меняет наблюдаемого поведения.
- **Рекомендуемое действие / фикс-план:** Оставить как TIE-BREAK/residue; исходник не менять.
