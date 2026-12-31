# DemoLogic — `DEMOLOGIC::Init` (`0x100010b0`)

- **Модуль:** DemoLogic
- **Функция / адрес:** `DEMOLOGIC::Init`, `0x100010b0`
- **Совпадение:** 96.00%
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Изменены порядок сохранения нулей в локальный `view` и порядок чтения `screenSize[0]/[1]`; значения всех полей `ENGINE_CAMERA_RECORD`, вызовы и возвращаемое значение те же.
- **Наш исходник:** `sd1_source/DemoLogic/DEMOLOGIC.cpp:46-95`
- **Ref-доказательство:** `ref/rea/ida/DemoLogic/asm/100010B0.asm` — hunk 0 (`0x100011bd–0x10001224`): ref после `GetScreenSize` (`0x100011aa`) и расчёта `bandHeight = screenSize[1]*17/100` (`0x100011bd–0x100011dd`) записывает `0` в `[esp+0x18]`, `[esp+0x1c]`, `[esp+0x20]` (`0x100011df`, `0x100011ed`, `0x100011fb`), затем читает `screenSize[0]` в `edi` и заполняет `view.m_rect.right` (`[esp+0x5c]`), `m_rect.bottom` (`[esp+0x60]`, из `edi`=screenSize[1]), `flags=0xd` (`[esp+0x24]`), `fov=1.2` (`[esp+0x34]`), `m_rect.left=screenSize[3]` (`[esp+0x54]`), `m_entityB=-1` (`[esp+0x30]`), `m_entityA=m_camera` (`[esp+0x2c]`). Recomp читает `screenSize[0]` и `screenSize[1]` раньше (`0x100012bf–0x100012d1`), записывает нули в те же `[esp+0x18]/[0x1c]/[0x20]/[0x54]` (используя `ebx=0`), затем в `0x100012ef` пишет `[esp+0x18]=eax`, где `eax` установлен из `edi=0` в `0x100011db`; итоговые байты `view` и `screenSize` те же, вызов `AddCamera(view)` (`eax=[edx+0x110]`) тот же.
- **Разбор различий:** Все изменения — перестановка независимых stores/loads и выбор регистров (`edx/ecx/ebx/eax`) для нулей и `screenSize[0]/[1]`; ни одна константа/смещение полей/вызов (`GetService`, `SetGamma`, `SetWatcher`, `CreateEntityDefault`, `GetScreenSize`, `AddCamera`) не изменены; `m_renderService->SetGamma(0.05f)` и инициализация массивов идут в совпадающей части. Проверка порядка `memset(&screenSize[3],0,12)` и `bandHeight` совпадает.
- **Эквивалентность поведения:** Да.
- **Рекомендуемое действие / фикс-план:** Оставить как residue.
