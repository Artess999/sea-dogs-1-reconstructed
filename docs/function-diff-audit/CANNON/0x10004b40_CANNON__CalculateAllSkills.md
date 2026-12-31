# CANNON — `CANNON::CalculateAllSkills` (`0x10004b40`)

- **Модуль:** CANNON
- **Функция / адрес:** `CANNON::CalculateAllSkills`, `0x10004b40`
- **Совпадение:** 91.58% (`reports/reccmp/CANNON.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Все операции и вызовы совпадают; изменены только слоты временных int/float и добавлен безопасный spill `coordination` в recomp.
- **Наш исходник:** `sd1_source/CANNON/d_actions.cpp:738-789`
- **Ref-доказательство:** ref/rea/ida/CANNON/asm/10004B40.asm — 0x10004b58 sub esp,24h; 0x10004b69-0x10004b8c (начальные значения m_accuracyFactor/m_reloadReduction/m_fireDelayMax и ранний выход !m_ship); 0x10004ba0-0x10004c5c (три вызова GetSkill(3/4/5) через 0x100070D0, ограничения 9.0f/0.0f/9/0); 0x10004c6a-0x10004d1a (пересчёт accuracy/reload/fireDelay с константами 0.0099999998f, 0.0099999998f, 1.0f и вызовом __ftol).
- **Разбор различий:** Hunk 0 (`0x10004b8f..`): нормальный путь и epilogue совпадают; recomp перенумеровал временные слоты результатов GetSkill (`accuracy` -0x24→-0x14, `reload` -0x28→-0x1c) и добавил `0x1000675b mov [ebp-0x18],ecx` для значения `GetSkill(5)` (coordination), которое затем используется в `cmp ecx,9` (BOTH 0x10004c1b). Дополнительная запись в локальный слот не читается как результат и не перекрывает catch-слот (catch в recomp читает `[ebp-0x28]`, в ref — `[ebp-0x18]`; это согласованный сдвиг локального фрейма EH-объекта). Hunk 1 (`0x10004c95..`): константы и формулы идентичны (`fild m_reloadUpgrade`, `fmul reloadTime`, `fmul m_reloadReduction`, `fmul 0.0099999998f`, `fsubr 1.0`, `fimul m_coordinationMax`, `__ftol`); изменились только слоты (`minReload` -0x2c→-0x20, `penalty` -0x30→-0x24) и относительные смещения переходов; catch-локальные слоты сдвинуты на -0x10/-0x10 (`-0x18→-0x28`, `-0x1c→-0x2c`).
- **Эквивалентность поведения:** Да. Формулы, вызовы `GetSkill`, ограничения и возврат/исключения идентичны; дополнительный spill не меняет наблюдаемого поведения.
- **Рекомендуемое действие / фикс-план:** Оставить как residue; исходники не менять.
