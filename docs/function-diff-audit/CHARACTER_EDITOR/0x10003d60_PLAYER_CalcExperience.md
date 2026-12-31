# CHARACTER_EDITOR — `PLAYER::CalcExperience` (`0x10003d60`)

- **Модуль:** CHARACTER_EDITOR
- **Функция / адрес:** `PLAYER::CalcExperience`, `0x10003d60`
- **Совпадение:** 91.89% (`reports/reccmp/CHARACTER_EDITOR.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Регистровый выбор (`ebx` хранит `level`, `edi` — accumulator) и смещения переходов; все инструкции x87, константы 3000/1.92f и ветви совпадают.
- **Наш исходник:** `sd1_source/CHARACTER_EDITOR/entity_data.cpp:59-86`
- **Ref-доказательство:** `ref/rea/ida/CHARACTER_EDITOR/asm/10003D60.asm` (size 91): пролог/`test ebx,ebx`/`mov [esp+8],0xbb8`; цикл 0x10003d7a-0x10003da6 (`test esi,esi`/`cmp esi,1`/`fild [esp+c]`/`fmul [1.9199999570846558]`/`__ftol`/`add edi,eax`/`inc esi`/`cmp esi,ebx`/`jl`); возврат `eax=edi` и `eax=[esp+c]` при `level<=0` (`ret 4`).
- **Разбор различий:** Два hunk. В 0x10003d73 `jle 0x3c` против recomp `jle 0x3a` — тот же переход к возврату `level` при `level<=0`. В 0x10003d76 ref делает `mov edi,[esp+0x14]` (загрузка `arg0=level` после пролога), recomp — `mov edi,ebx` (то же значение `level` уже сохранено в `ebx` при входе 0x10003d62). В 0x10003db1 ref `mov eax,[esp+0x10]`, recomp `mov eax,ebx` — снова то же значение `level`. Все остальные инструкции, включая x87 `fild/fmul 1.92f/__ftol`, порядок и константы `0xbb8`/1, совпадают; разница только в выборе регистра/перезагрузке из стека и смещениях переходов.
- **Эквивалентность поведения:** Да: `ebx` неизменён на всём протяжении функции и равен `level`; обе ветви возвращают то же значение, цикл и вычисление опыта идентичны.
- **Рекомендуемое действие / фикс-план:** Оставить как документированный residue (TIE-BREAK): изменения относятся к codegen/раскладке и не требуют правки исходника.
