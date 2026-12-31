# DIALOG_TERMINAL — `LOCALIZED_PATH::ResolveIni` (`0x100043d0`)

- **Модуль:** DIALOG_TERMINAL
- **Функция / адрес:** `LOCALIZED_PATH::ResolveIni`, `0x100043d0`
- **Совпадение:** 93.19% (`reports/reccmp/DIALOG_TERMINAL.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Все строки, вызовы `strncat`/FindMarker/GetPrivateProfileStringA и циклы совпадают; recomp кеширует указатель импорта GetPrivateProfileStringA в ebx и меняет ebx↔edx для длины строки, плюс ранняя загрузка source.
- **Наш исходник:** `sd1_source/DIALOG_TERMINAL/b_path.cpp:85-126`
- **Ref-доказательство:** ref/rea/ida/DIALOG_TERMINAL/asm/100043D0.asm — 0x100043d0-0x100043fc (memset destination, FindMarker("#")); 0x10004408-0x10004472 (strncat + inline SplitPathToken); 0x100044a4 call GetPrivateProfileStringA; 0x100044df-0x100044ea (FindMarker); 0x100044f0-0x10004543 (дописывание хвоста и strcpy source); константа "#", "main".
- **Разбор различий:** Hunk 0 (`0x100043d0,26`): ref `sub esp,0xc04; push ebp; mov [esp+4],ecx; push edi; ...; mov ecx,[esp+0xc10]; mov edx,"#"; mov ebp,ecx`; recomp загружает `ebp=[esp+0xc0c]` сразу (source arg), сохраняет this в `[esp+4]`, печатает zero-fill; `mov edx,"#"` перенесён до `rep stosd` — rep stosd пишет только память по edi, edx не затрагивает. Recomp загружает `ebx = [KERNEL32!GetPrivateProfileStringA]` в 0x10003ac7 и вызывает `call ebx` в 0x10003b6a вместо `call dword ptr [IAT]` в ref 0x100044a4; указатель статичен, между загрузкой и вызовом ebx не меняется. Из-за занятости ebx функция копирования строки использует edx для длины: ref `mov ebx,ecx` (0x100044c2), `mov ecx,ebx` (0x100044cb/0x100044d3); recomp `mov edx,ecx` (0x10003b86), `mov ecx,edx` (0x10003b8d/0x10003b95); после вызова GetPrivateProfileStringA recomp снова использует ebx как длину (0x10003bc7), как и ref (0x10004505), поскольку кеш уже не нужен. Вызовы `FindMarker`, `_strncat`, `GetPrivateProfileStringA`, `strncat`/`strcpy`-хвосты, `g_iniKeyDelim` и строки совпадают. Hunk 1 (`0x10004476,46`): только перечисленные перестановки регистров/загрузки и сдвиг относительных переходов; смещения полей и константы те же.
- **Эквивалентность поведения:** Да. Все строковые операции, вызовы API и ветви идентичны; кеширование адреса импорта и замена регистра длины не меняют результат.
- **Рекомендуемое действие / фикс-план:** Оставить как residue; исходники не менять.
