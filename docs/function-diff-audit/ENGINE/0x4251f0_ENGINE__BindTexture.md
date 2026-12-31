# ENGINE — `ENGINE::BindTexture` (`0x4251f0`)

- **Модуль:** ENGINE
- **Функция / адрес:** `ENGINE::BindTexture`, `0x4251f0`
- **Совпадение:** 99.750312% (`reports/reccmp/ENGINE.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Два hunk'а — только различная симводизация констант-флагов: ref хранит непосредственные 0x401808 и 0x401000, recomp показывает `<OFFSET4>` и `IDF::~IDF`; дизассемблер analysis-билда подтверждает те же значения 0x401808/0x401000.
- **Наш исходник:** `sd1_source/ENGINE/g03_texture.cpp:226-495`
- **Ref-доказательство:** `ref/rea/ida/ENGINE/asm/4251F0.asm` — ref 0x4257A8 `mov dword ptr [ebp-0x2c],0x401808` (DDS caps: DDSCAPS_SYSTEMMEMORY|DDSCAPS_COMPLEX|DDSCAPS_TEXTURE|DDSCAPS_MIPMAP) — в recomp 0x409548 `mov dword ptr [ebp-0x2c],0x401808` (reccmp печатает `<OFFSET4>`); ref 0x42591A `mov dword ptr [ebp-0xc0],0x401000` (DDSCAPS_TEXTURE|DDSCAPS_MIPMAP) — в recomp 0x4096BA `mov dword ptr [ebp-0xc0],0x401000` (reccmp символизирует как `IDF::~IDF` из-за совпадения адреса с кодом в PDB). Все остальные инструкции, вызовы COM и константы совпадают.
- **Разбор различий:** Hunk 0 и 1 содержат только эти две строки с различными символическими именами одной и той же числовой константы; в analysis-билде непосредственные значения равны ref (0x401808, 0x401000). Прочие байты функции идентичны, включая ветви pixelFormat(0/1/2), циклы mip-level, LRU-выбор, CreateSurface/Lock/Unlock/Load/SetTexture.
- **Эквивалентность поведения:** да — обе константы численно совпадают; расхождение чисто в именовании/символизации reccmp, поведение идентично.
- **Рекомендуемое действие / фикс-план:** Оставить как residue (не менять константы и не «подгонять» имена под PDB; при желании это учитывается как symbolization residue).
