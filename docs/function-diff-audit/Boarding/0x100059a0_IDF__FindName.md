# Boarding — `IDF::FindName` (`0x100059a0`)

- **Модуль:** Boarding
- **Функция / адрес:** `IDF::FindName`, `0x100059a0`
- **Совпадение:** 81.82% (`reports/reccmp/Boarding.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Логика `if (!m_keys) return -1; hash = BoardingStrHash(name); for (...) if (hash == m_keys[i]) return i; return -1;` полностью совпадает; отличия — кодогенерация null-check (`cmp [mem],0` vs `mov eax,[mem]; test eax,eax`), свёрнутый `push [esp+8]` vs `mov eax,[esp+8]; push eax` и смещение `je`.
- **Наш исходник:** `sd1_source/Boarding/g_idf.cpp:178-189`
- **Ref-доказательство:** `ref/rea/ida/Boarding/asm/100059A0.asm` — `0x100059a0` `push esi; mov esi,ecx`; `0x100059a3` `mov eax,[esi+222B4h]`; `0x100059a9` `test eax,eax; jz 0x100059D4`; `0x100059ad`–`0x100059b2` аргумент `name` и `call BoardingStrHash` (`0x10005970`); `0x100059b7`–`0x100059c0` `m_recordCount` и `jle`; `0x100059c2` `esi = m_keys`; `0x100059c8`–`0x100059d2` цикл `cmp edx,[esi]; jz return i; inc eax; add esi,4; cmp eax,ecx; jl`; `0x100059d4` `or eax,-1`; `0x100059d8` `retn 4`.
- **Разбор различий:** Единственный hunk `@@ -0x100059a0,17 +0x10006800,15 @@`: ref загружает `m_keys` в `eax`, проверяет `test eax,eax`, затем загружает `name` в `eax` и `push eax`; наш код делает `cmp dword [esi+0x222b4],0; je`, затем `push dword [esp+8]`; `je 0x27` против `je 0x26` — displacement. Остальные инструкции (вызов `BoardingStrHash`, цикл, `return -1`, `ret 4`) совпадают дословно.
- **Эквивалентность поведения:** да — обе формы проверяют то же поле на 0 и передают тот же указатель на `name`; цикл и возвраты идентичны.
- **Рекомендуемое действие / фикс-план:** оставить как residue (instruction selection/branch layout tie-break).
