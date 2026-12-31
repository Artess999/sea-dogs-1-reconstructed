# ENGINE — `LAYER::ProcessMessages` (`0x4135d0`)

- **Модуль:** ENGINE
- **Функция / адрес:** `LAYER::ProcessMessages`, `0x4135d0`
- **Совпадение:** 97.752809% (`reports/reccmp/ENGINE.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Один hunk — перенос spill `mov [ebp-0x18], edx` на место перед `jge` (после `cmp edx,0xffff`) и сдвиг цели `jge`; логика и вызовы не меняются.
- **Наш исходник:** `sd1_source/ENGINE/g09_layer.cpp:838-889`
- **Ref-доказательство:** `ref/rea/ida/ENGINE/asm/4135D0.asm` — ref 0x4135f0–0x41360a: загрузка `m_streamLength` в edx, `xor eax,eax`, `cmp edx,0xffff`, `mov [ebp-0x10],esp`, `mov [ebp-4],eax`, `jge`; recomp ставит `mov [ebp-0x18],edx` на 0x41BFC4 перед `jge`. Далее полностью совпадают цикл пакетов, `Transfer_Message`, вызовы `AppendTrace`, `throw 0` и `memcpy(m_streamBuffer,...,result)`.
- **Разбор различий:** Единственное различие — место сохранения `total` в локальный слот (до/после `cmp`), что сдвигает адрес условного перехода на 4 байта; значение регистра и все последующие чтения эквивалентны. Остальные инструкции в теле совпадают.
- **Эквивалентность поведения:** да — spill перемещён без изменения значения/порядка наблюдаемых операций.
- **Рекомендуемое действие / фикс-план:** Оставить как residue.
