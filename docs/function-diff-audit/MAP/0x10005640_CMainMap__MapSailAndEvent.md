# MAP — `CMainMap::MapSailAndEvent` (`0x10005640`)

- **Модуль:** MAP
- **Функция / адрес:** `CMainMap::MapSailAndEvent`, `0x10005640`
- **Совпадение:** 99.14% (`reports/reccmp/MAP.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Отличия минимальны: смещения трёх переходов на 1 байт и эквивалентные `xor edi,edi`/`push edi` против `xor eax,eax`/`push 0` после нулевого `edi`; вся логика, вызовы и константы совпадают.
- **Наш исходник:** `sd1_source/MAP/10_cmainmap6.cpp:132-396`
- **Ref-доказательство:** `ref/rea/ida/MAP/asm/10005640.asm` — `0x10005a26` `je`; `0x10005b1f` `jz loc_10005C0A`, `0x10005b32` `cmp edx,1388h`, `0x10005b38` `jnz loc_10005C0A`; `0x10005b3e` `xor edi,edi`, `0x10005b40`/`0x10005b46` обнуление `m_patternNations[0..1]`; `0x10005bbd`–`0x10005bd7` вызов `_sprintf`, `_rand`, `edx = rand()%3 + 0x10`, `push edi` (edi=0), `push esi`, затем `ProcessPattern` `0x100050D0`; весь проход по островам/`sumDensity`/`TryBuntInSea`/`SetMessages` в `0x10005640`–`0x10006397`.
- **Разбор различий:** Hunk `@@ -0x10005a0c,21 +0x10008acc,21 @@`: `je 0x1de` против `je 0x1df` — только размер/смещение перехода (различия в расположении кода из-за второго hunk). Hunk `@@ -0x10005ae3,36 +0x10008ba3,36 @@`: `jge/jz/jne` с разницей displacement в 1 байт; после `jne` ref делает `xor edi,edi; mov [ebx+5578Ch],edi; mov [ebx+55870h],edi`, наш `xor eax,eax; mov [ebx+5578Ch],eax; mov [ebx+55870h],eax` — то же обнуление двух полей нулём. Hunk `@@ -0x10005bbc,21 +0x10008c7c,21 @@`: ref `push edi` (edi=0 из `0x10005b3e`, до вызова не менялся), наш `push 0` — одно и то же значение первого аргумента `ProcessPattern(0, nationIndex, rand()%3 + 0x10)`. Прочих отличий нет.
- **Эквивалентность поведения:** да — все ветви, вычисления, вызовы и записываемые поля идентичны; отличия только кодировка/расположение переходов и представление нуля.
- **Рекомендуемое действие / фикс-план:** оставить как residue (branch encoding/register tie-break).
