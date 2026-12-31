# CANNON — `CANNON::LoadCannon` (`0x10003e20`)

- **Модуль:** CANNON
- **Функция / адрес:** `CANNON::LoadCannon`, `0x10003e20`
- **Совпадение:** 95.60% (`reports/reccmp/CANNON.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Идентичный основной код; отличие только в размере EH-фрейма (0x18 → 0x14) и сдвиге двух локальных слотов обработчика catch.
- **Наш исходник:** `sd1_source/CANNON/d_actions.cpp:433-457`
- **Ref-доказательство:** ref/rea/ida/CANNON/asm/10003E20.asm — 0x10003e38 sub esp,18h; 0x10003e69-0x10003ee0 (FindItemIndex/ConsumeItem/__strcmpi "knippels", m_guns[idx], m_usingKnippels) полностью совпадают; 0x10003efd..0x10003f3d (catch: [ebp-1Ch]/[ebp-20h] → [ebp-18h]/[ebp-1Ch]).
- **Разбор различий:** Hunk 0 (`0x10003e20..`): ref `sub esp,0x18`, recomp `sub esp,0x14`; пролог/возвраты после этого идентичны, включая ранние `return 0`/`return 1`, вычисление `esi+eax*4+0x33e90` и проверку `m_guns[idx].m_active`. Промежуточные вызовы и константы совпадают: `sub_10006F70` (FindItemIndex), `sub_10007040` (ConsumeItem с аргументом 1), `__strcmpi(..., "knippels")`, `neg/sbb/inc` для `!_strcmpi` (ref 0x10003ecd-0x10003eda), запись `[esi+0x354f8]`. Hunk 1 (`0x10003ee2..`): только сдвиг catch-слотов: `exceptionCode` `[ebp-0x1c]`→`[ebp-0x18]`, `pExceptionObject` `[ebp-0x20]`→`[ebp-0x1c]`; последовательность `g_log->AppendTrace(exceptionCode)`, `AppendTrace(g_traceCannonLoadCannon)`, `__CxxThrowException@8` идентична.
- **Эквивалентность поведения:** Да. Функциональный код и все вызовы/строки/смещения полей одинаковы; уменьшение фрейма на 4 байта не меняет сохраняемые значения.
- **Рекомендуемое действие / фикс-план:** Оставить как residue; исходники не менять.
