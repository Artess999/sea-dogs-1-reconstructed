# ENGINE — `LAYER::AllocSlot` (`0x411f40`)

- **Модуль:** ENGINE
- **Функция / адрес:** `LAYER::AllocSlot`, `0x411f40`
- **Совпадение:** 89.430894% (`reports/reccmp/ENGINE.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Восемь hunk'ов — регистровое распределение и порядок `inc`/перезагрузок вокруг инлайнового `MoveEntitySlot`, а также оптимизация всегда-истинных ветвей; все условия приоритетов и возвраты совпадают.
- **Наш исходник:** `sd1_source/ENGINE/g09_layer.cpp:161-308`
- **Ref-доказательство:** `ref/rea/ida/ENGINE/asm/411F40.asm` — ref: сравнения `priority` с 0x200 и 0x2710, `m_currentPriority` `[ecx+1848]`, `m_active` `[ecx+183c]`, `m_scanIndex` `[ecx+1840]`, `m_issued` `[ecx+1844]`, `m_slots[p]` база `[ecx+0x40]`, шаг 0xc; вызовы `MoveEntitySlot` инлайнятся (поля `m_entities`/`m_entityCount` +0x3d28/+0x3d2c и `m_entities[idx].m_slot` +0x54); возвраты 0/1/-1 и пределы 0x200/0x2710/10000 сохранены.
- **Разбор различий:** Hunk 0–1: в ref `m_issued` перезагружается и инкрементируется, recomp хранит уже вычисленный `eax`, поэтому местами `inc eax`/`mov [ecx+1844]` переставлены; `MoveEntitySlot` копирует те же `m_entities`/`m_entitiesCount`/слот-поле. Hunk 2–4: те же проверки `priority < cur`, `priority == cur`, `priority > cur`, `cur >= 0/<0`; отличаются регистры при вычислении `m_slots[nextUsed].m_first-1` и порядок записи `m_first/m_last/m_used`. Hunk 5–7: цикл `prev` и ветвь `cur < 0` — ref после `jl` повторно проверяет `priority > cur` и `cur >= 0`, recomp выбрасывает всегда-ложную при `cur<0` проверку `cur >= 0` и использует константу 0 для `m_first/m_last`; семантика та же (проверено по recomp 0x41AE79–0x41AF1B).
- **Эквивалентность поведения:** да — все ветви приоритетов и записи слотов эквивалентны; отличия — оптимизация перезагрузок/регистров.
- **Рекомендуемое действие / фикс-план:** Оставить как residue.
