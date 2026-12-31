# TARGET — `LOCALIZED_PATH::ResolveIni` (`0x10001600`)

- **Модуль:** TARGET
- **Функция / адрес:** `LOCALIZED_PATH::ResolveIni`, `0x10001600`
- **Совпадение:** 93.19% (`reports/reccmp/TARGET.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Алгоритм разбора `#key#`, `strncat`/`GetPrivateProfileStringA`/`strcat`/`FindMarker`, финальный `strcpy` и все константы совпадают; отличия — порядок загрузки аргумента в пролог, вызов импорта через `ebx` vs indirect IAT, выбор `ebx/edx` при inline-копии и смещение обратного перехода.
- **Наш исходник:** `sd1_source/TARGET/b_path.cpp:86-127`
- **Ref-доказательство:** `ref/rea/ida/TARGET/asm/10001600.asm` — `0x10001600` `sub esp,0C04h`; `0x1000160c`–`0x10001617` `memset` 1024 байт (`rep stosd 0x100`); `0x10001619`–`0x10001630` `FindMarker(source,"#")`; `0x10001638`–`0x10001649` `strncat(destination,source,marker-source-1)`; `0x10001652`–`0x1000169e` разбор `KeyName` до `g_iniTagDelimiter` (`asc_1000E06C` = `"#"`) с `++cursor`; `0x100016a2`–`0x100016d4` `GetPrivateProfileStringA("main",keyName,Default.m_iniDefault,returned,0x400,m_ini)`; `0x100016da`–`0x1000170d` inline `strcat`; `0x1000170f`–`0x1000171a` `FindMarker(cursor,"#")`; `0x10001720`–`0x1000174b` финальный `strcat(destination,cursor)`; `0x1000174d`–`0x10001771` inline `strcpy(source,destination)`.
- **Разбор различий:** Hunk `@@ -0x10001600,26 +0x10001660,27 @@`: ref загружает `source` через `mov ecx,[esp+0xc10]; mov edx,"#"; mov ebp,ecx` после `rep stosd`, наш компилятор делает `mov ebp,[esp+0xc0c]; mov edx,"#"; ... mov ecx,ebp` (та же ветка/тот же `FindMarker`); ref вызывает `call dword ptr [->KERNEL32.dll::GetPrivateProfileStringA]` напрямую, наш — `mov ebx,[IAT]; call ebx` (эквивалентный target); `je` shift `0x13f` vs `0x141`. Hunk `@@ -0x100016a6,46 +0x1000170c,46 @@`: при inline `strcat` ref сохраняет длину в `ebx`, наш — в `edx` (`mov ebx,ecx` vs `mov edx,ecx`; `mov ecx,ebx` vs `mov ecx,edx`); обратный `jne -0xe8` vs `-0xe4` — displacement. Прочих отличий нет.
- **Эквивалентность поведения:** да — все байты `destination`, `keyName`, `returned` и итоговая строка `source` формируются теми же операциями; косвенный вызов импорта и регистры не меняют результат.
- **Рекомендуемое действие / фикс-план:** оставить как residue (register/scheduling/IAT-call tie-break).
