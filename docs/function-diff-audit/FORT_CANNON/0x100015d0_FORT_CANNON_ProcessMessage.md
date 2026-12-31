# FORT_CANNON — `FORT_CANNON::ProcessMessage` (`0x100015d0`)

- **Модуль:** FORT_CANNON
- **Функция / адрес:** `FORT_CANNON::ProcessMessage`, `0x100015d0`
- **Совпадение:** 98.71%
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Переставлены регистры `ebp`/`ebx` для компонент `pos.y`/`pos.z`; значения, порядок аргументов `ApplyDamage` и вызовы не изменились.
- **Наш исходник:** `sd1_source/FORT_CANNON/b_cannon.cpp:138-272`
- **Ref-доказательство:** `ref/rea/ida/FORT_CANNON/asm/100015D0.asm` — hunk 0 (`0x10001769–0x100017a4`): ref `mov ebp,[edx+4]` (`pos.y`), `mov ebx,[edx+8]` (`pos.z`); recomp `mov ebx,[edx+4]`, `mov ebp,[edx+8]`; hunk 1 (`0x100017c2–0x100017e0`): ref кладёт в стековую тройку `[eax+4]=ebp`, `[eax+8]=ebx`, recomp — `[eax+4]=ebx`, `[eax+8]=ebp`; поскольку регистры переназначены, на стек попадают те же `pos.y`, `pos.z` перед `call FORT_CANNON::ApplyDamage`. `pos.x` (`edi`), `targetId`/`sourceId`, флаг `game->languageMask & 4/8`, `1.5f`, `damage+damage` и остальные ветки совпадают.
- **Разбор различий:** Оба hunk'а содержат только SWAP регистровых имён при загрузке/сохранении трёх компонент вектора; call target `ApplyDamage`, формат и порядок аргументов, проверки `m_owner`/`game`/языковых масок, `SpawnShot`, `DistributeShots`, `ResetShots`, `GetShots`, `CheckAlly`, `RestoreShots` совпадают.
- **Эквивалентность поведения:** Да.
- **Рекомендуемое действие / фикс-план:** Оставить как residue; исправлений не требуется.
