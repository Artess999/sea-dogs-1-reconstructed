# cam_twn — `CAM_TWN::ProcessMessage(unsigned long, unsigned long, unsigned long)` (`0x10001f50`)

- **Модуль:** cam_twn
- **Функция / адрес:** `CAM_TWN::ProcessMessage(unsigned long, unsigned long, unsigned long)`, `0x10001f50`
- **Совпадение:** 94.08% (`reports/reccmp/cam_twn.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Уменьшен EH-фрейм на 4 байта (0x30 → 0x2c) и сдвинуты локальные слоты; все кейсы switch, вызовы API и catch-блоки идентичны.
- **Наш исходник:** `sd1_source/cam_twn/b_cam_twn.cpp:389-465`
- **Ref-доказательство:** ref/rea/ida/cam_twn/asm/10001F50.asm — 0x10001f50-0x10001f9d (SEH, GetSetTimeScale(-1.0f,&timeScale), сравнение 0.0); 0x10001fa2-0x10002158 (switch Msg: 0x100/0x101/0x200; wParam 0x115/0x116; g_controls Find vs 0x29, S (0x53); m_yawOffset, m_cameraLocked, MSG_MAN_SET_VISIBLE 0x77F + "l"/"man"; GetCursorState, 0.002f); 0x1000215d-0x100021a5 catch.
- **Разбор различий:** Hunk 0 (`0x10001f50,18`): `sub esp,0x30` → `sub esp,0x2c`; остальные инструкции пролога, включая `mov [ebp-0x10],esp`, call GetSetTimeScale через vtable+0x84 с аргументом -1.0f и push &timeScale, совпадают. Hunk 1 (`0x10001fa2,41`): локальные слоты сдвинуты на +4 (`var_24→-0x20`, `var_28→-0x24`, `var_38→-0x34`, `var_3c→-0x38`), логика без изменений: `sub eax,0x100; je; dec eax; je; sub eax,0xff; jne` (0x100/0x101/0x200), `mouseX=lParam&0xFFFF`, `mouseY=lParam>>16`, GetCursorState, m_lastCursorX/Y, m_mouseDeltaX/Y = (long diff)*0.002f; вызовы/поля 0x1f4/0x350/0x354/0x350/0x36c/0x368 те же. Hunk 2 (`0x1000213f,29`): ветви SetupCursor через vtable+0x134 (аргументы 2,0 или 1,0) и m_freeCursor 0x358; сдвиг только одного локального слота (`-0x2c→-0x28`); catch слоты `-0x30→-0x2c`; все константы и цели вызовов те же.
- **Эквивалентность поведения:** Да. Все ветви, вызовы и константы идентичны; фрейм и локальные слоты сдвинуты без изменения семантики.
- **Рекомендуемое действие / фикс-план:** Оставить как residue; исходники не менять.
