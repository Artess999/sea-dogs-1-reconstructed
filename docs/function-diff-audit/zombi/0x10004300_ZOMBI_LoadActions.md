# zombi — `ZOMBI::LoadActions` (`0x10004300`)

- **Модуль:** zombi
- **Функция / адрес:** `ZOMBI::LoadActions`, `0x10004300`
- **Совпадение:** 98.1623% (`reports/reccmp/zombi.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** 3 hunk-блока: перестановка регистров ebp/edi (счётчик и указатель на массив имён), сдвиги переходов и эквивалентные ветвления; все вызовы, строки и смещения полей совпадают.
- **Наш исходник:** `sd1_source/zombi/d_ai.cpp:924-1030`
- **Ref-доказательство:** ref/rea/ida/zombi/asm/10004300.asm — проверены все вызовы `m_idf.Open`, `IDF::FindField`, `__strcmpi`, `strcpy`/`strcat` (inlined), `sscanf`, `IDF::Close`, константы `"RESOURCE\WORLDS\anim_types.idf"`, `"RESOURCE\WORLDS\CHARACTERS\"`, `"traktir_man.idf"`, `"null"`, `"%s"`, `"%d"`, `"name"`, `"anim_file"`, `"start_action"`, `"end_action"`, `"speed"`, `"class"`, массив из 40 строк по 40 байт и смещения `m_actions`/`m_actionsPath`/`m_noIdleSound`. Все ветви `strlen==1`, `matched`, `_strcmpi(actionNames[actionIndex],"0")==0`, `anim_file==...` и `IDF::Close` совпадают.
- **Разбор различий:** Все три hunk’а показывают только смену регистров и слотов: в hunk 1 `xor ebp,ebp` vs `xor edi,edi`, `lea edi,[esp+0x14]` vs `lea ebp,[esp+0x14]`, а в конце цикла `inc ebp`/`add edi,0x28` vs `inc edi`/`add ebp,0x28`; `lea edx,[ebp+ebp*4]` vs `lea edx,[edi+edi*4]` — оба вычисляют одну и ту же строку `actionNames[actionIndex]`. В hunk 0/2 отличаются только displacement’ы переходов (`je 0x262` vs `je 0x261` в hunk 0 и `jmp -0xf8` vs `jmp -0xf7` в hunk 2), ведущие в те же блоки (в hunk 2 — в тот же заголовок цикла); все вызовы `sscanf` и `IDF::FindField` имеют те же аргументы и поля.
- **Эквивалентность поведения:** Да. Все вызовы, строки-константы, условия, индексы массивов, приращения и побочные эффекты совпадают.
- **Рекомендуемое действие / фикс-план:** Оставить как TIE-BREAK/residue; исходник не менять.
