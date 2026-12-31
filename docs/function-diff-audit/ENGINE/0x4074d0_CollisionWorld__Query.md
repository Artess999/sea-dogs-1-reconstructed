# ENGINE — `CollisionWorld::Query` (`0x4074d0`)

- **Модуль:** ENGINE
- **Функция / адрес:** `CollisionWorld::Query`, `0x4074d0`
- **Совпадение:** 73.072626% (`reports/reccmp/ENGINE.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Три hunk'а — frame/stack-slot layout, перестановка ролей регистров (this/layerIndex/origin/obj), x87-порядок и адресация `g_server.m_layerPtrs[]`; все условия фильтрации и вызов TestObject совпадают.
- **Наш исходник:** `sd1_source/ENGINE/g08_collision.cpp:395-565`
- **Ref-доказательство:** `ref/rea/ida/ENGINE/asm/4074D0.asm` — вызовы `SERVER::GetCoreIndex` (0x4074E7), `LAYER::GetEntity` (0x407813), `CollisionWorld::TestObject` (0x407878, 0x407A13); проверки `flags & 0x18`, `(flags & 3)` 0/1/3, обработка `earlyExit` (`flags & 4`), поля `m_filterIdB` +8 / `m_filterIdC` +0x34 / `m_id` +4, границы `handles[foundIndex] == -1` (0x40790A–0x4079AD) и возврат `&m_hits[0]`.
- **Разбор различий:** Hunk 0: `this` и `layerIndex` поменяны stack-слотами (ref: this `[esp+30]`, layerIndex `[esp+2c]`; recomp хранит this в слоте, а layerIndex в соседнем, поэтому все последующие spill-чтения выглядят иначе); `fild/fmul` для `m_tolerance` и sin/cos-матрицы совпадают. Hunk 1: регистровые имена origin/obj swapped (`ebx`↔`edi`), `lea` адресов `m_entities[i]` меняет порядок операндов; фильтры, проверка сферы, `TestObject` и возврат `m_hits` идентичны. В ветви `(flags&3)==1` recomp заранее считает `earlyExit` в `bl` (`shr ebx,2; and bl,cl` на 0x4180f6) и при неудаче сферического теста прыгает сразу к следующему handle (0x418172), тогда как ref после слияния ветвей тестирует `edi` на 0x40787d; семантика та же, поскольку при `earlyExit && m_hitCount>0` возврат уже произошёл бы после предыдущего `TestObject`. Hunk 2: `layer`/`entityCount` перезагружаются из других слотов, ветви `filterKind` 8/0x10/0x18 и поля `CollisionObject` совпадают.
- **Эквивалентность поведения:** да — та же логика фильтрации, поиска, сферы и раннего выхода; отличия — раскладка locals/регистров и x87.
- **Рекомендуемое действие / фикс-план:** Оставить как residue.
