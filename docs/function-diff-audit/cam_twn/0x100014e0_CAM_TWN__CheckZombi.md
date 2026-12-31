# cam_twn — `CAM_TWN::CheckZombi` (`0x100014e0`)

- **Модуль:** cam_twn
- **Функция / адрес:** `CAM_TWN::CheckZombi`, `0x100014e0`
- **Совпадение:** 95.08% (`reports/reccmp/cam_twn.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Единственные различия — выбор eax/edx для указателя vtable во втором цикле (drunkard); все условия, математика и вызовы идентичны.
- **Наш исходник:** `sd1_source/cam_twn/b_cam_twn.cpp:135-185`
- **Ref-доказательство:** ref/rea/ida/cam_twn/asm/100014E0.asm — 0x100014e0-0x10001537 (try/SEH, FindEntityByName("zombi",0), GetEntity, цикл); 0x1000153b-0x10001572 (квадрат расстояния < 0.5, SelectNextEntity, vtable+0xAC); 0x10001582-0x100015f3 (FindEntityByName("drunkard",0), GetEntity, vtable+0xA8/+0xA0/+0xAC); 0x10001656 возврат 1; catch 0x10001609-0x10001651.
- **Разбор различий:** Hunk 0 (`0x10001563,51`): до 0x10001582 инструкции совпадают. Далее только замена регистра vtable: ref 0x10001588 `mov eax,[ecx]` / `call [eax+0xa8]` → recomp `mov edx,[ecx]` / `call [edx+0xa8]`; ref 0x100015a2 `mov edx,[ecx]` / `call [edx+0xa0]` → recomp `mov eax,[ecx]` / `call [eax+0xa0]`; ref 0x100015eb `mov eax,[ecx]` / `call [eax+0xac]` → recomp `mov edx,[ecx]` / `call [edx+0xac]`. Смещения вызовов, строки "zombi"/"drunkard", константа 0.5, проверка `entityId<=0`, порядок двух циклов и `return 0/1` совпадают.
- **Эквивалентность поведения:** Да. Различается только распределение eax/edx для указателя на vtable; вызовы и семантика идентичны.
- **Рекомендуемое действие / фикс-план:** Оставить как residue; исходники не менять.
