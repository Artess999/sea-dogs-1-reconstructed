# nsea — `NSEA_LOD::Update` (`0x10005700`)

- **Модуль:** nsea
- **Функция / адрес:** `NSEA_LOD::Update`, `0x10005700`
- **Совпадение:** 25.66% (`reports/reccmp/nsea.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Совпадают фазовая формула, знаки `tRe/tIm`, формулы `m_normal.m_im/m_re`, все границы и направления квадрантной копии, `FFT2D(m_size >> lvl, m_grids[lvl])`. Отличия — frame/регистры/слоты, разложение `neg`/`sub`/`shl`/`jns` в рекомпилированном коде и раскладка переходов.
- **Наш исходник:** `sd1_source/nsea/c_noise.cpp:202-305`
- **Ref-доказательство:** `ref/rea/ida/nsea/asm/10005700.asm` — фаза (`0x10005766`–`0x100058a9`), квадрантная копия (`0x10005911`–`0x10005b27`), вызовы `FFT2D` (`0x10005b36`–`0x10005b51`).
- **Разбор различий:** Один hunk (`357` ref / `368` recomp инструкций). В фазовом цикле те же `half=size/2`, `cw=col-size` при `col>=half`, `rw=row-size` при `row>=half`, `kx/ky = (float)*m_angleStep`, `phase=sqrt(sqrt(kx²+ky²)*m_scale)*time`, `cosine/sine`, запись `m_height.m_re = cosine*spec.re - sine*spec.im`, `m_height.m_im = sine*spec.re + cosine*spec.im`; `negC=-cw`, `negR=-rw`, при отрицательных `+=size`, `c2=cos(-phase)`, `s2=sin(-phase)`, `opp=&m_spectrum[negC+negR*size]`, `tRe=opp.re*c2 - (-opp.im)*s2`, `tIm=(-opp.im)*c2 + s2*opp.re`; затем те же два добавления и `normal.im = kx*hre + -ky*him`, `normal.re = -ky*hre - kx*him`. В квадрантной копии те же `srcRowStart/srcBottomStart=(size-1)*size`, `dstRowStart/dstBottomStart=(destDim-1)*destDim`, четыре пары указателей и направления (`TL++`, `TR--`, `BL++`, `BR--`), те же приращения по строкам (`±size`, `±destDim`) и обновление `destDim=smallDim; ++dstGrid; --remaining`; ref хранит часть указателей в разных регистрах/слотах, recomp меняет `lea`/`sub`/`add`/`jge`, но семантика идентична. В конце тот же цикл `FFT2D(m_size >> lvl, m_grids[lvl])`. Новых/пропущенных ветвей, вызовов и констант нет.
- **Эквивалентность поведения:** Да — обе фазы и все четыре квадрантные копии выполняют те же загрузки/сохранения и те же формулы, меняется только codegen.
- **Рекомендуемое действие / фикс-план:** Оставить как compiler tie-break/residue.
