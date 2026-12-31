# FORT — `FORT::ProcessMessage` (`0x10001370`)

- **Модуль:** FORT
- **Функция / адрес:** `FORT::ProcessMessage`, `0x10001370`
- **Совпадение:** 94.68%
- **Вердикт:** TIE-BREAK
- **Краткий итог:** В hunk 0 изменён только выбор регистров/перезагрузка полей курсора перед `FindTarget` (порядок 5 аргументов тот же); hunk 1 — сдвиг адресов таблицы исключений/`__CxxThrowException`.
- **Наш исходник:** `sd1_source/FORT/b_fort.cpp:86-255`
- **Ref-доказательство:** `ref/rea/ida/FORT/asm/10001370.asm` — hunk 0 (`0x1000140e–0x100014b5 / 0x1000140e–0x100014c4`): ref читает `head`/payload курсором, для `MSG_FORT_FIND_TARGET` (0xf0aa) сохраняет пять dword в `[ebp-0x70/-0x74/-0x78/-0x68/-0x6c]` и пушит `ebx/eax/edi/edx/ecx` (`0x10001496–0x100014a0`), recomp перезагружает те же слоты и пушит в порядке `cos` (edx из `[ebp-0x6c]`), `sinValue` (eax из `[ebp-0x68]`, общий `mov`), `posZ` (ecx из `[ebp-0x78]`), `posY` (edx из `[ebp-0x74]`), `shellCoordX` (eax из `[ebp-0x70]`) (`0x1000149a–0x100014ac`) и вызывает `FORT::FindTarget`; порядок аргументов (`x,y,z,dirYawSin,dirYawCosine`) и значения совпадают. Hunk 1 (`0x100017a7–0x100017d8`): те же `__CxxThrowException@8`, `g_log->AppendTrace`, `g_funcProcessName`; отличаются только смещения в таблице `dd start+...` (`0x205`→`0x214` и т.д.).
- **Разбор различий:** В hunk 0 recomp добавляет 4 `mov` для извлечения значений из слотов вместо использования регистров, в которых ref их уже держал; все пять значений и порядок push совпадают; остальные ветки (`MSG_ENGINE_SET_DATA`, `MSG_ENGINE_DAMAGE`, `MSG_FORT_FIND_TARGET`, `default`) и вызовы `UpdateTarget`, `Send_Command`, `FindEntityByName`, `SpawnShot`/`ApplyDamage`/`FindTarget` не меняются. Hunk 1 — только адреса/смещения.
- **Эквивалентность поведения:** Да.
- **Рекомендуемое действие / фикс-план:** Оставить как residue.
