# TOOLS_LAUNCHER — `TOOLS_LAUNCHER::Load` (`0x10001600`)

- **Модуль:** TOOLS_LAUNCHER
- **Функция / адрес:** `TOOLS_LAUNCHER::Load`, `0x10001600`
- **Совпадение:** 91.76% (`reports/reccmp/TOOLS_LAUNCHER.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Один hunk: нулевые поля `zeroRect`/`screenSize[4..5]` и `viewBox` записаны другими регистрами, но те же смещения и значения; все вызовы и виртуальные offset совпадают.
- **Наш исходник:** `sd1_source/TOOLS_LAUNCHER/TOOLS_LAUNCHER.cpp:200-238`
- **Ref-доказательство:** `ref/rea/ida/TOOLS_LAUNCHER/asm/10001600.asm` (size 256): `GetScreenSize` +0x74 в 0x10001684; нули `var_6C`/`var_68` в 0x10001675/0x1000167b; `viewBox` `m_flags=1` в 0x10001693, `rect.left/top=0` в 0x1000169b/0x1000169f, `rect.bottom` из screenSize[1] в 0x100016a3, `rect.right` из screenSize[0] в 0x1000168f; `AddCamera` +0x110 в 0x100016b0; `CreateEntityDefault` +0x8c в 0x100016c8; `SetControlledEntity` +0x104 в 0x100016db; `SetFrameFlags(4)` +0x78 в 0x100016e7.
- **Разбор различий:** Один hunk `@@ -0x10001658,36 +0x10001658,36 @@`. Ref до `GetScreenSize` после `push ebx; mov ebx,eax; push ebp; mov ebp,eax` пишет `mov [var_6C],eax; mov [var_68],eax; lea eax,[var_7C]` и вызывает `[edx+0x74]`; recomp после тех же обнулений пишет `mov [var_6C],eax; mov [var_68],ebx; lea ecx,[var_7C]`, затем `mov eax,[esi]; push ecx; call [eax+0x74]`. После `GetScreenSize` ref грузит `eax=[screenSize+0]`, `ecx=[screenSize+1]` и пишет `[viewBox.right]`/`[viewBox.bottom]`; recomp — `edx=[screenSize+1]`, `eax=[screenSize+0]`, пишет те же поля. Адреса `viewBox` (`esp+0x28..0x64`) и значения нулей/размеров совпадают; `CreateEntityDefault`, `SetControlledEntity`, `SetFrameFlags(4)`, `m_page=-1` и возврат handle те же. Смещения/регистры — единственное отличие.
- **Эквивалентность поведения:** Да: все поля `ENGINE_CAMERA_RECORD`/`zeroRect`/`screenSize` получают те же значения, все вызовы и их аргументы идентичны.
- **Рекомендуемое действие / фикс-план:** Оставить как документированный residue (TIE-BREAK): изменения относятся к codegen/раскладке и не требуют правки исходника.
