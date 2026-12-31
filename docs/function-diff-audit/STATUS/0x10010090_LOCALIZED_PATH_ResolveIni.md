# STATUS — `LOCALIZED_PATH::ResolveIni` (`0x10010090`)

- **Модуль:** STATUS
- **Функция / адрес:** `LOCALIZED_PATH::ResolveIni`, `0x10010090`
- **Совпадение:** 93.19% (`reports/reccmp/STATUS.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Совпадают все строки, аргументы API, обработчик `g_iniKeyDelim`, `strncat/strcat/strcpy`, циклы и ветви. Отличия — пролог/слоты, перенос загрузки `#`/`ebp` и способ вызова `GetPrivateProfileStringA`: ref вызывает IAT напрямую, recomp загружает адрес импорта в `ebx` и делает `call ebx`, сохраняя `ebx` callee-saved; для сохранения длины строки recomp использует `edx` вместо `ebx`.
- **Наш исходник:** `sd1_source/STATUS/u_path.cpp:84-125`
- **Ref-доказательство:** `ref/rea/ida/STATUS/asm/10010090.asm` — `rep stosd`/`FindMarker` (`0x100100a7`–`0x100100b7`), `_strncat` (`0x100100d4`), разбор ключа (`0x100100e2`–`0x1001012e`), `GetPrivateProfileStringA` (`0x10010132`–`0x10010164`), `strcat` (`0x1001016a`–`0x100101aa`), tail `strcpy` (`0x100101dd`–`0x1001020d`).
- **Разбор различий:** Два hunks (`72` ref / `73` recomp инструкций). В первом hunk ref после `rep stosd` загружает `ecx=[esp+0xc10]` (source) и `edx="#"`, recomp загружает `ebp=[esp+0xc0c]`/`edx="#"` раньше, затем `rep stosd`, `mov ecx,ebp`, `call FindMarker` — те же аргументы и результат; `je` смещено на `+2` из-за добавленной загрузки, но ведёт к тому же `test edi,edi`. Inlined `SplitTemplateToken`/`_strncat`/`keyName` полностью совпадают по инструкциям и ветвям. Во втором hunk ref вызывает `call dword ptr [KERNEL32.dll::GetPrivateProfileStringA]`, recomp предварительно `mov ebx,[KERNEL32.dll::GetPrivateProfileStringA]` и вызывает `call ebx`; адрес импорта тот же, `ebx` сохранён (`push ebx`/`pop ebx` в прологе/эпилоге), а `edx` заменяет `ebx` для `strlen`-длины; все аргументы (`"main"`, `keyName`, `g_defaultStrings`, `returned`, `0x400`, `m_ini`) и `strcat`-цикл те же. Относительные смещения `jne -0xe8/-0xe4` и далее отражают изменившуюся длину кода, цели те же. Остальные части (хвостовой `FindMarker(cursor,"#")`, `if(cursor) strcat`, `strcpy(source,destination)`) совпали.
- **Эквивалентность поведения:** Да — IAT-адрес, аргументы, строковые операции и ветви идентичны; отличие только в загрузке адреса импорта в callee-saved регистр и перестановке прологовых загрузок.
- **Рекомендуемое действие / фикс-план:** Оставить как compiler tie-break/residue.
