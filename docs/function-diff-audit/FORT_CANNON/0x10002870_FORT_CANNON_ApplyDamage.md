# FORT_CANNON — `FORT_CANNON::ApplyDamage` (`0x10002870`)

- **Модуль:** FORT_CANNON
- **Функция / адрес:** `FORT_CANNON::ApplyDamage`, `0x10002870`
- **Совпадение:** 93.87%
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Hunks 0/1/2/4 — только сдвиги целей переходов и перестановка регистров; hunk 3 вычисляет `velocityX/velocityZ` до цикла выбора пушки и меняет очистку x87-стека, сохраняя те же формулы, аргументы `Launch` и сообщения.
- **Наш исходник:** `sd1_source/FORT_CANNON/b_cannon.cpp:678-811`
- **Ref-доказательство:** `ref/rea/ida/FORT_CANNON/asm/10002870.asm` — hunk 0/2/4 (`0x10002870`, `0x10002951`, `0x10002b5f`) повторяют одни и те же инструкции, отличаются только относительные адреса переходов (`jne 0x5b5`/`0x5ac`, `je 0x1e8`/`0x1df`, `jl -0x291`/`-0x288`); hunk 1 (`0x100028c0–0x10002922`) — только сдвиг адресов после перестановки кода. Hunk 3 (`0x100029f3–0x10002ad5` / `0x10002a23–0x10002b05`): ref после `"fboom"` считает `sin/cos` (`fld [ebx-4]; fsin` и т.д.), сохраняет `cosPitch` в `[esp+30]`, держит `sinYaw` на x87-стеке через цикл поиска лучшей пушки, затем после цикла умножает `cosPitch*sinYaw` (`velocityX`) и пушит `velocityZ/sinPitch/velocityX/shotX/launchY/shotZ`; recomp считает `velocityZ` (`0x10002a65–0x10002a76`) и `velocityX` (`0x10002a7a–0x10002a86`) заранее, сразу освобождает `cosPitch` (`fstp st(0)` в `0x10002a8a`) и не имеет cleanup-ветки `fstp st(0)` на пути `best<0` (в ref `0x10002abb`, в recomp путь `jl 0x30` ведёт сразу к `test expMessage`). Оба варианта передают в `Launch` одни и те же значения (`shotX, launchY, shotZ, velocityX, sinPitch, velocityZ`), тот же порядок push и тот же вызов `FORT_CANNON_GUN::Launch` (`0x10002ab4`/`0x10002adf`).
- **Разбор различий:** В hunk 3 также меняется порядок загрузок `expMessage`/`fortcannon_destroyed`/`fort_exp_1000` и регистров, но все вызовы `GetKey`, `Send_Message`, `UpdateExperience`, `PlaySoundByName` и константы (`0.1f`, `0.3f`, `1000`, `20000`, `fort_exp_20000`, `0xf0700`, `0x12c`) совпадают; hunk 4 — только относительный `jl`. Нормализованное сравнение полей/строк/вызовов не находит иных отличий.
- **Эквивалентность поведения:** Да.
- **Рекомендуемое действие / фикс-план:** Оставить как residue.
