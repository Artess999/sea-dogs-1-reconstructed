# ENGINE — `ENGINE::LoadSprite` (`0x40a3a0`)

- **Модуль:** ENGINE
- **Функция / адрес:** `ENGINE::LoadSprite`, `0x40a3a0`
- **Совпадение:** 95.376712% (`reports/reccmp/ENGINE.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Пять hunk'ов — сдвиг локальных слотов (палитра/пиксели/surfaceSlot), регистры и способ вызова ReadFile; ветви 8/16/32 бит и все чтения/освобождения совпадают.
- **Наш исходник:** `sd1_source/ENGINE/g04_render.cpp:162-323`
- **Ref-доказательство:** `ref/rea/ida/ENGINE/asm/40A3A0.asm` — вызовы `NotifyExclusiveLayer` (0x40A3B1), `GetPixelFormat` (0x40A42B), `DirectDrawErrorMessage` (0x40A434 и др.), `CreateFileA` (0x40A4E3), 5× `ReadFile` (0x40A564, 0x40A5D7 в 32-bit, 0x40A7BF/0x40A7E2 в palette/8-bit, 0x40A83A в 16-bit), `operator new` (0x40A590), `CloseHandle`, `CreateSurface` (+0x18), `Lock` (+0x64), `Unlock` (+0x80), `SetColorKey` (+0x74), `malloc/free`; проверки `header.m_depth == 0x20/0x10/0x08`, `ddpf.dwGBitMask == 0x3E0`, `header.m_colorMapOrigin/Length`.
- **Разбор различий:** Hunk 0: desc/header/pf и `surfaceSlot` лежат по другим смещениям; `CreateSurface`/`Lock` вызываются через те же vtbl-индексы +0x18/+0x64, args те же; порядок загрузок/сохранений и `rep movsd` не меняет данные. Hunk 1: индексные проверки 8/16 бит и `ReadFile` — в ref 16-bit вызов (0x40A83A) идёт через `call dword ptr [KERNEL32!ReadFile]`, в recomp в non-8-bit пути заранее загружен указатель `esi = ReadFile` (0x40BF7E) и 16-bit вызов идёт через `call esi` (0x40BFD0); цель вызова та же, аргументы (hFile, buf, len, &read, 0) те же. Hunk 2–4: `paletteIndex` лежит в другом байте stack-temp, `surfaceSlot` — в другом слоте; `TgaPalette565`/`TgaConvert565` и все циклы присутствуют в обеих версиях.
- **Эквивалентность поведения:** да — все файловые операции, ветви форматов и пиксельные преобразования совпадают; отличия — stack layout/регистры/перестановка загрузки импорта.
- **Рекомендуемое действие / фикс-план:** Оставить как residue.
