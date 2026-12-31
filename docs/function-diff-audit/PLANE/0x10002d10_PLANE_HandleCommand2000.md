# PLANE — `PLANE::HandleCommand2000` (`0x10002d10`)

- **Модуль:** PLANE
- **Функция / адрес:** `PLANE::HandleCommand2000`, `0x10002d10`
- **Совпадение:** 96.08% (`reports/reccmp/PLANE.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Один hunk: case 5 загружает `commandArg` через `edx` вместо `ecx`; последовательность `pop edi/pop esi`, разыменование и запись `m_extArg`/`m_flags` те же.
- **Наш исходник:** `sd1_source/PLANE/c_plane.cpp:664-692`
- **Ref-доказательство:** `ref/rea/ida/PLANE/asm/10002D10.asm` (size 129): поиск записи 0x10002d1e-0x10002d35; проверка `index>=0 && index<m_count` 0x10002d3c-0x10002d42; запись `m_extCmd` 0x10002d49-0x10002d4d; switch по `cmd-1` 0x10002d53-0x10002d59; case 5: 0x10002d60 `mov ecx,[esp+0x14]` (`arg8`), 0x10002d64/65 `pop edi/pop esi`, 0x10002d66 `mov ecx,[ecx]`, 0x10002d68 `mov [eax+0x3bc],ecx`, 0x10002d6e `mov ecx,[eax+0x3b0]`, 0x10002d74 `and ecx,0xfffffff9`, 0x10002d77 `mov [eax+0x3b0],ecx`, `ret 0xc`; общий блок случаев 1,2,6,7 — 0x10002d80-0x10002d8e.
- **Разбор различий:** Один hunk `@@ -0x10002d40,24 +0x10002d60,24 @@`. В ref case 5: `mov ecx,[esp+0x14]` (0x10002d60), затем `pop edi/pop esi`, `mov ecx,[ecx]`; в recomp: `mov edx,[esp+0x14]` (0x10002d80), те же `pop edi/pop esi`, `mov ecx,[edx]`; запись `[eax+0x3bc]`, чтение/маска/запись `[eax+0x3b0]` (`and 0xfffffff9` = `&= ~6`), `ret 0xc` и общий блок для ESCORT/FOLLOW/PATROL/REGROUP совпадают по инструкциям и адресам полей. Меняется только регистр-указатель (`edx` вместо `ecx`) и связанные смещения ветвей jump table.
- **Эквивалентность поведения:** Да: указатель `commandArg` в `edx` имеет то же значение, что в `ecx`; разыменование и все побочные эффекты идентичны.
- **Рекомендуемое действие / фикс-план:** Оставить как документированный residue (TIE-BREAK): изменения относятся к codegen/раскладке и не требуют правки исходника.
