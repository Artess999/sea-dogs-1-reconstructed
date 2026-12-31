# ENGINE — `SERVER::Execute` (`0x422240`)

- **Модуль:** ENGINE
- **Функция / адрес:** `SERVER::Execute`, `0x422240`
- **Совпадение:** 98.526703% (`reports/reccmp/ENGINE.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Один hunk — регистровое переименование в двух виртуальных вызовах `AppendTrace` (`[edx+4]`→`[eax+4]`) и `lea eax`→`lea ecx` перед `__CxxThrowException`; все ветви try/catch и call target'ы совпадают.
- **Наш исходник:** `sd1_source/ENGINE/g01_server.cpp:261-412`
- **Ref-доказательство:** `ref/rea/ida/ENGINE/asm/422240.asm` — ref 0x422476–0x4224A0: загрузка `[ebp-0x24]`, вызов `[edx+4]` после `mov edx,[ecx]`, второй вызов `[edx+4]` после `mov edx,[ecx]`, `lea eax,[ebp-0x18]`, `push eax`, `push _TI1H`, `mov [ebp-0x18],0`, `call __CxxThrowException@8`. Recomp 0x402D06–0x402D27 использует edx/eax и lea ecx для тех же значений; все остальные инструкции (Sleep, HardwareRestart, m_exitCode==0x0B, event loops, timer, core/layer/sound try-блоки, cursorMode==2, Realize/Process*) совпадают.
- **Разбор различий:** Отличия только в выборе регистров для загрузки указателя this, `AppendTrace`, и в регистре для адреса временного `throw 0` (`eax`/`ecx`); цели виртуальных вызовов (+4) и `__CxxThrowException` те же, стековый объект/тип `_TI1H` те же.
- **Эквивалентность поведения:** да — регистры/планировка не меняют семантику; это tie-break.
- **Рекомендуемое действие / фикс-план:** Оставить как residue.
