# sea_sector — `SEA_SECTOR::Init` (`0x10001180`)

- **Модуль:** sea_sector
- **Функция / адрес:** `SEA_SECTOR::Init`, `0x10001180`
- **Совпадение:** 96.03%
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Переставлены загрузка `screenData[0]/[1]` и использование `ebx` для нулей при инициализации `ENGINE_CAMERA_RECORD`; все поля `view`, вызовы и возврат совпадают.
- **Наш исходник:** `sd1_source/sea_sector/SEA_SECTOR.cpp:25-119`
- **Ref-доказательство:** `ref/rea/ida/sea_sector/asm/10001180.asm` — единственный hunk (`0x10001297–0x10001328`): после `CreateEntityDefault("camera_follow",0x200,0)` ref обнуляет `screenData[3..5]`/поля через `edx=0`,`ecx=0`, загружает `screenData[1]` в `edi`, затем пишет `view.m_rect.right=screenData[0]` в `[esp+0x5c]`, `m_rect.bottom=screenData[1]` в `[esp+0x60]`, обнуляет `[esp+0x18]/[0x1c]/[0x20]` и `[esp+0x54]`, ставит `m_flags=0x0d` (`[esp+0x24]`), `m_fov=1.2f` (`[esp+0x34]`), `m_entityA=m_cameraHandle` (`[esp+0x2c]`), `m_entityB=-1` (`[esp+0x30]`) и вызывает `AddCamera(&view)` (`0x10001316: call [eax+0x110]`). Recomp (`0x100012bf–0x1000131c`) читает `screenData[0]` и `[1]` раньше в `ecx`/`edx`, использует `ebx=0` для нулевых полей, записывает те же значения в те же эффективные адреса (`[esp+0x5c]=screenData[0]`, `[esp+0x60]=screenData[1]`, `[esp+0x18..0x20]/[0x54]=0`, `[esp+0x24]=0x0d`, `[esp+0x34]=1.2f`, `[esp+0x2c]=eax`, `[esp+0x30]=-1`) и вызывает тот же `AddCamera`.
- **Разбор различий:** Изменения затрагивают только порядок `mov`/выбор регистров и моменты загрузки `screenData[0]/[1]`; список вызовов до/после (`GetCoreInterface`, `GetService`, `SetGamma`, `SetWatcher`, `GetScreenSize`, `CreateEntityDefault("alphablender"/"explosion_x"/"camera_follow")`, `AddCamera`, `fopen/fprintf/fclose` в error-ветке, `CreateEntityDefault` для `"sea"/"shelf"/"touch"/"plane"/"coordinator"/"sky"/"sun"/"navigator"/"squad_control"/"fountain"/"fish"`, `OpenResourceByName`, `SetLayerFlags`) и возврат `1` сохраняются; в diff нет изменений констант/полей/веток.
- **Эквивалентность поведения:** Да.
- **Рекомендуемое действие / фикс-план:** Оставить как residue.
