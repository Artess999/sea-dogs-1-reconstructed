# Smoke — `CSmoke::Init` (`0x10001970`)

- **Модуль:** Smoke
- **Функция / адрес:** `CSmoke::Init`, `0x10001970`
- **Совпадение:** 93.7500% (`reports/reccmp/Smoke.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Отличия — только перестановка записи m_size/parity и преждевременная загрузка countdown в edx; все поля, константы и вызовы совпадают.
- **Наш исходник:** `sd1_source/Smoke/c_smoke.cpp:23-62`
- **Ref-доказательство:** ref/rea/ida/Smoke/asm/10001970.asm — вычитание matrix[12..14] (0x30/0x34/0x38), локальные координаты через matrix[0..2], [4..6], [8..10], записи m_active=1 [ecx+4], m_size=0.3f [ecx+0x8b8], m_parity=flags&1 [ecx+0x14], m_localX/LocalY/LocalZ [ecx+0x1c/+0x20/+0x24], m_spawnAccum=0 [ecx+0xaf0], m_fade=0 [ecx+0x8b4], m_countdown [ecx+0x18], m_elapsed=0 [ecx+0x10], m_duration/m_invDuration [ecx+8/+0xc], цикл 0x20 частиц с life=1.0f [eax], ветви flags&0x100 → CFireFort::Init(sub_100011F0) или Reset(sub_10001290).
- **Разбор различий:** Diff: 1 hunk, O=5/R=5 различающихся инструкций (reports/reccmp/Smoke_full.json). Orig выполняет mov dl,bl и запись 0.3f в [ecx+0x8b8] (0x1000199c/0x1000199e) до faddp/fld, recomp — запись 0.3f на 0x100019a0 и mov dl,bl/and dl,1 на 0x100019aa/0x100019ae; те же значения/поля. Для m_countdown orig использует edx=0x20 как счётчик цикла на 0x100019b4, а recomp загружает туда [esp+0x20] (countdown); затем orig на 0x100019e5 загружает countdown в eax и сохраняет [ecx+0x18], а recomp сохраняет уже загруженный edx на 0x10001a04, загружая 0x20 в edx для цикла. Это одна и та же запись m_countdown=countdown и один и тот же цикл на 0x20 итераций; x87-инструкции и вызовы sub_100011F0/sub_10001290 совпадают.
- **Эквивалентность поведения:** Да. Поля и математика полностью совпадают; различия — планировка загрузок/сохранений.
- **Рекомендуемое действие / фикс-план:** Оставить как residue.
