# TOOLS_LAUNCHER — `TOOLS_LAUNCHER::BuildMenu` (`0x10001390`)

- **Модуль:** TOOLS_LAUNCHER
- **Функция / адрес:** `TOOLS_LAUNCHER::BuildMenu`, `0x10001390`
- **Совпадение:** 95.68% (`reports/reccmp/TOOLS_LAUNCHER.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Один hunk: результат `GetScreenSize` и адрес `AddCamera` разложены по другим регистрам, но записываются в те же поля `ENGINE_CAMERA_RECORD` и передаются тем же вызовом.
- **Наш исходник:** `sd1_source/TOOLS_LAUNCHER/TOOLS_LAUNCHER.cpp:132-198`
- **Ref-доказательство:** `ref/rea/ida/TOOLS_LAUNCHER/asm/10001390.asm` (size 611): `GetScreenSize` vtable +0x74 в 0x10001427; 0x1000142a `mov eax,[var_84]` (screenSize[0]), 0x1000142e `mov ecx,[var_80]` (screenSize[1]), 0x10001432 `mov [viewBox+0x38],eax`, 0x10001446 `mov [viewBox+0x3c],ecx`, 0x1000144c `lea eax,[viewBox]`, 0x10001453 `call [edx+0x110]` (`AddCamera`).
- **Разбор различий:** Один hunk `@@ -0x1000140a,32 +0x1000140a,32 @@`. Ref хранит screenSize[0] в `eax`, screenSize[1] в `ecx`; recomp — в `ecx` и `edx` и позже переставляет `lea ecx,[esp+0x38]`/`mov eax,[esi]`/`push ecx`/`call [eax+0x110]`. Все адреса `viewBox` полей (`[esp+0x70]`, `+0x74`, `+0x38`, `+0x68`, `+0x6c`) и значения `screenSize[0]/[1]` совпадают; последующий `CreateEntityDefault("ws_vmenu",0x200,0)`, `MSG_XWINDOWS_SET_FLAGS 0x87`, `SET_RECT` (`sizeof(RECT_F)=0x10`), `SET_TEXT`, `SET_NOTIFY_TARGET 3`, цикл `g_items`, `SetFrameFlags(4)`, `SetCursorPos`, `SetupCursor(4/1, screenSize/2)` не изменены (в diff только инструкции до `AddCamera`).
- **Эквивалентность поведения:** Да: аргументы и поля структуры идентичны, различие — выбор регистров и порядок `lea`/`push` перед `AddCamera`.
- **Рекомендуемое действие / фикс-план:** Оставить как документированный residue (TIE-BREAK): изменения относятся к codegen/раскладке и не требуют правки исходника.
