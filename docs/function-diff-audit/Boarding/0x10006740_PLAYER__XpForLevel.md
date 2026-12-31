# Boarding — `PLAYER::XpForLevel` (`0x10006740`)

- **Модуль:** Boarding
- **Функция / адрес:** `PLAYER::XpForLevel`, `0x10006740`
- **Совпадение:** 91.89% (`reports/reccmp/Boarding.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Цикл `step=3000`, `i=0`, `total=level`, ветви `i==0 → 0`, `i==1 → 3000`, `else step*=1.92; total+=step`, возврат `total`/`level` совпадают; отличается только кэширование аргумента `level` в `ebx` вместо повторной загрузки из стека.
- **Наш исходник:** `sd1_source/Boarding/j_player.cpp:7-34`
- **Ref-доказательство:** `ref/rea/ida/Boarding/asm/10006740.asm` — `0x10006740`–`0x1000674b`: `push ecx`, `ebx = arg_0`, `esi=0`, `test ebx,ebx`, `var_4=0xBB8` (3000); `0x10006753` `jle 0x10006791` (возврат `level`); `0x10006755`–`0x10006786` цикл: `i==0 → total=0`, `i==1 → total=0xBB8`, иначе `fild step; fmul 1.92f; __ftol; step=eax; total+=eax`; `inc esi; cmp esi,ebx; jl`; `0x10006788` возврат `edi`; `0x10006791` `mov eax,arg_0; ret 4`.
- **Разбор различий:** Hunk `@@ -0x10006740,20 +0x10007700,20 @@`: `jle 0x3c` против `jle 0x3a` (displacement), `mov edi,[esp+0x14]` против `mov edi,ebx` — ref перечитывает `level` из аргумента для `total`, наш использует уже закэшированный `ebx` (значение `level` не менялось). Hunk `@@ -0x10006781,15 +0x1000773f,15 @@`: `mov eax,[esp+0x10]` против `mov eax,ebx` — возврат того же `level`. Остальные инструкции, константа `3000`, множитель `1.919999957...`, вызовы `__ftol` и ветви совпадают.
- **Эквивалентность поведения:** да — при любом `level` вычисляется та же сумма и возвращается то же значение; различаются только reload vs register cache.
- **Рекомендуемое действие / фикс-план:** оставить как residue (register allocation/reload tie-break).
