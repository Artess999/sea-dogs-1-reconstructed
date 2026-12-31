# SKIP_TIME — `SKIP_TIME::SelectBehavior8` (`0x100038e0`)

- **Модуль:** SKIP_TIME
- **Функция / адрес:** `SKIP_TIME::SelectBehavior8`, `0x100038e0`
- **Совпадение:** 99.76%
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Единственное отличие — запись `eventPosition[1]=0.0f` перенесена до push-аргументов `Send_Message`; эффективный адрес и значение те же, остальные инструкции идентичны с точностью до сдвига переходов.
- **Наш исходник:** `sd1_source/SKIP_TIME/d_main.cpp:212-313`
- **Ref-доказательство:** `ref/rea/ida/SKIP_TIME/asm/100038E0.asm` — hunk 0 (`0x10003a08–0x10003a6a`): ref после `fld [ebp+0x140]; fadd 3.0f` делает четыре push (`0x3ff00000`, `0`, `"f"`, `0`) и только затем `mov [esp+0x40],0` (`0x10003a45`), т.е. адрес до push-ей равен `[esp+0x30]`; recomp выполняет `mov [esp+0x30],0` в `0x10003507` до этих push-ей. Все push-и и `call [edx+0xb8]` совпадают, как и `lea`/`fadd 3.0`/`fstp` для `eventPosition[0]/[2]`, условия `IsOwnShip`, `shipLink->id == selectionArg`, `primaryShip->m_profile.m_nodeHandle`, вызовы `Send_Message`/`CalcAngle`/`Send_Message(MSG_SHIP_TELEPORTED)`, константы и ветки `primarySpeed+primarySpeed >= selectedSpeed` и `spread=rand()%4+3`.
- **Разбор различий:** В diff только одна переставленная инструкция (`mov dword ptr [esp+0x30],0` до `push 0x3ff00000`); после полного чтения asm все остальные инструкции функции совпадают (кроме относительных смещений переходов, вызванных сдвигом кода). Это чистый scheduling/tie-break.
- **Эквивалентность поведения:** Да.
- **Рекомендуемое действие / фикс-план:** Оставить как residue.
