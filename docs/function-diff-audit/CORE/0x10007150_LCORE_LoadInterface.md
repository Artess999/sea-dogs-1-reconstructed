# CORE — `LCORE::LoadInterface` (`0x10007150`)

- **Модуль:** CORE
- **Функция / адрес:** `LCORE::LoadInterface`, `0x10007150`
- **Совпадение:** 84.19% (`reports/reccmp/CORE.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Frame 0x1e4 против 0x1c8, перенумерация локальных буферов/камеры, перестановка нулевых инициализаций и epilogue; все виртуальные вызовы, константы и обработчики совпадают.
- **Наш исходник:** `sd1_source/CORE/g_lcore.cpp:54-169`
- **Ref-доказательство:** `ref/rea/ida/CORE/asm/10007150.asm` (size 1875): `GetScreenSize` vtable +0x74 в 0x1000726f, `AddCamera` +0x110 в 0x10007628, `CreateEntityDefault` +0x8c в 0x10007652, `GetEntity` +0xa0, сообщения +0xb8 с `0x13`, `0x17`, `0x7d1`, `0x0e`; EH epilogue 0x1000788f-0x100078a0 и catch-обработчики 0x100077e1-0x1000788c.
- **Разбор различий:** 7 hunk. Hunk 1: `sub esp,1e4h` против `1c8h`; локальные буферы/`ENGINE_CAMERA_RECORD` перенумерованы (`[ebp-0x1a4]`/`[ebp-0x194]`, `[ebp-0x1b4]`/`[ebp-0x1a4]`, `[ebp-0x1f0]`/`[ebp-0x1d4]` и т.д.), все `lea`/`push`/чтения ссылаются на соответствующие слоты. Hunk 2-4: recomp переставляет инициализацию `ENGINE_CAMERA_RECORD` (флаги=9, fov=1.2f, нулевой `screenBounds`) и `CVECTOR`; использует `xor edi,edi; push edi` вместо `push 0`, сохраняет vtable `[esi]` в `[ebp-0x1d4]` на время вызова (ref — в `[ebp-0x1f0]`); все виртуальные вызовы/сообщения с теми же offset (+0x74,+0x8c,+0xa0,+0x104,+0x108,+0xb8,+0x110). Hunk 5-6: те же проверки `iface`/`window`; `test ecx,ecx` против `cmp ecx,edi` при `edi=0` эквивалентно; те же catch-блоки и `_CxxThrowException`. В hunk 7 ref делает `jmp` к общему epilogue 0x1000788f, recomp размещает epilogue инлайном в 0x10007d0a, catch-блоки — после; поведение то же.
- **Эквивалентность поведения:** Да: вызовы, поля, ветви и исключения идентичны; различия — frame/slot layout, порядок независимых инициализаций и размещение epilogue.
- **Рекомендуемое действие / фикс-план:** Оставить как документированный residue (TIE-BREAK): изменения относятся к codegen/раскладке и не требуют правки исходника.
