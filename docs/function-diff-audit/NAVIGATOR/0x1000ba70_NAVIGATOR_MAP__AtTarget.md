# NAVIGATOR — `NAVIGATOR_MAP::AtTarget` (`0x1000ba70`)

- **Модуль:** NAVIGATOR
- **Функция / адрес:** `NAVIGATOR_MAP::AtTarget`, `0x1000ba70`
- **Совпадение:** 33.0709% (`reports/reccmp/NAVIGATOR.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Низкое совпадение из-за полной смены ролей регистров и слотов (this=ebp→stack/ecx, cellIndex=edx→ebp); проверки сетки, переключение inside и запись newValue совпадают.
- **Наш исходник:** `sd1_source/NAVIGATOR/d_map.cpp:263-301`
- **Ref-доказательство:** ref/rea/ida/NAVIGATOR/asm/1000BA70.asm — sub esp,8; this=ebp, m_height=eax, m_width=ecx, offset=var_8, cellIndex=edx, col=esi, inside=edi; проверки sample: [ecx+esi-1]==bl (0x1000baaa), [edx+eax]==target (0x1000bab4), затем [edx+eax]==edge && [edx+eax+1]==0 (0x1000bac1–0x1000baca), setz cl (0x1000bad2), запись newValue [edx+eax] (0x1000badf), inc esi/edx (0x1000bae5/0x1000bae6), внешний цикл до y=0.
- **Разбор различий:** Diff: 1 hunk, O=40/R=45 различающихся инструкций (reports/reccmp/NAVIGATOR_full.json). Recomp выгружает m_height в [esp+8] и сохраняет нулевые locals в [esp+4]/[esp+8], использует ebp как cellIndex и esi как col; все проверки выполняются теми же операндами: grid[offset+col-1] на 0x100035a8 [eax+esi-1], grid[cellIndex] на 0x100035b2 [edx+ebp], grid[cellIndex+1] на 0x100035c5 [edx+1], запись newValue на 0x100035dd [edx]. Несовпадение setz cl против setz al и регистровых имён — следствие регистрового выбора; возврат y в recomp восстанавливается через mov eax,edx (0x10003600/0x10003609), в orig eax уже содержит dec y. Дополнительные mov [esp+8]/[esp+4] — размещение локальных переменных, не новая логика.
- **Эквивалентность поведения:** Да. Все условия, индексация и запись в сетку совпадают; отличаются только регистры/слоты и одно место возврата через mov eax,edx.
- **Рекомендуемое действие / фикс-план:** Оставить как tie-break residue; source не менять.
