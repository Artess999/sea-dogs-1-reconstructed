# nsea — `NSEA::ColorizeVertices` (`0x10003ed0`)

- **Модуль:** nsea
- **Функция / адрес:** `NSEA::ColorizeVertices`, `0x10003ed0`
- **Совпадение:** 99.02% (`reports/reccmp/nsea.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Единственное отличие — планировка адреса `&specularColor` и записи `specularColor.z` относительно `push eax`; вычисляемая копия и все остальные операции идентичны.
- **Наш исходник:** `sd1_source/nsea/b_nsea.cpp:768-804`
- **Ref-доказательство:** `ref/rea/ida/nsea/asm/10003ed0.asm` — вызов `Vec3Set` (`0x100040a7`) и подготовка `CVECTOR::Copy` (`0x100040ac`–`0x100040c9`): `mov edx,[eax+8]`, `mov [esp+0x5c],edx`, `push eax`, `lea ecx,[esp+0x64]`, `call Copy`.
- **Разбор различий:** Один hunk (`25` ref / `25` recomp инструкций). Ref сохраняет `specularColor.x/y` в `[esp+0x54]/[esp+0x58]`, сохраняет `z` в `[esp+0x5c]` до `push eax`, затем после push вычисляет `lea ecx,[esp+0x64]` (после push это исходный `[esp+0x60]`) и вызывает `Copy`. Recomp вычисляет `lea ecx,[esp+0x60]` до push, затем после push сохраняет `z` в `[esp+0x60]` (после push это исходный `[esp+0x5c]`) и вызывает `Copy`. Итоговые адреса назначения (`[esp+0x60]` до push) и записи `specularColor` (`0x54/0x58/0x5c`) совпадают; `eax`/`ecx`/стек не затрагиваются между этими инструкциями кроме самих push. Все остальные строки функции, включая математику reflectance/fresnel, `Vec3Div/Vec3Set`, `exp` и упаковку цветов, совпали.
- **Эквивалентность поведения:** Да — меняется только порядок подготовки аргументов вызова `Copy`, адреса и значения те же.
- **Рекомендуемое действие / фикс-план:** Оставить как compiler tie-break/residue.
