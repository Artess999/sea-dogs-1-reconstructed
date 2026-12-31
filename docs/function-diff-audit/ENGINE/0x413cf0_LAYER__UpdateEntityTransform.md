# ENGINE — `LAYER::UpdateEntityTransform` (`0x413cf0`)

- **Модуль:** ENGINE
- **Функция / адрес:** `LAYER::UpdateEntityTransform`, `0x413cf0`
- **Совпадение:** 95.483871% (`reports/reccmp/ENGINE.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Один hunk — та же перестановка регистров при подготовке аргументов `SetFromAngles` плюс перенос `lea ecx` относительно `push`; аргументы и логика совпадают.
- **Наш исходник:** `sd1_source/ENGINE/g09_layer.cpp:1040-1067`
- **Ref-доказательство:** `ref/rea/ida/ENGINE/asm/413CF0.asm` — ref 0x413ed0–0x413f20: `SetFromAngles` получает те же push'и `[esi+0x154..0x140]` и 1.0f; recomp 0x41C8B3–0x41C8DC использует другую тройку регистров и ставит `push ecx` перед `lea ecx,[esp+0x30]` (компенсируя сдвиг esp +4). Ветви `owner<=0`/`ReadOwner<MAX`/`FindEntityInline` и вызовы `ComputeEntityMatrix` идентичны.
- **Разбор различий:** Различие — только регистры загрузки аргументов и место `lea` указателя this; учитывая сдвиг esp, `lea` указывает на ту же локальную матрицу.
- **Эквивалентность поведения:** да — все значения и адреса идентичны; codegen-эквивалентность.
- **Рекомендуемое действие / фикс-план:** Оставить как residue.
