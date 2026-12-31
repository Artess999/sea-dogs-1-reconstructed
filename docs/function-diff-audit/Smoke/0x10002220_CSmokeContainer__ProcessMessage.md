# Smoke — `CSmokeContainer::ProcessMessage` (`0x10002220`)

- **Модуль:** Smoke
- **Функция / адрес:** `CSmokeContainer::ProcessMessage`, `0x10002220`
- **Совпадение:** 80.5654% (`reports/reccmp/Smoke.json`)
- **Вердикт:** TIE-BREAK
- **Краткий итог:** Кадр меньше на 4 байта и переставлены локальные слоты/регистры; обе ветви flags&0x80 (поиск Init или Kill всех 32 дымов), аргументы Init, лог и оба throw-обработчика совпадают.
- **Наш исходник:** `sd1_source/Smoke/d_container.cpp:38-106`
- **Ref-доказательство:** ref/rea/ida/Smoke/asm/10002220.asm — try/SEH-пролог, проверка data/head.type==MSG_ENGINE_SET_DATA, последовательное чтение 7 dword (durationMs/flags/worldX/worldY/localZ/fireWidth/fireDepth) с data+=4 (0x10002287–0x100022d1), test dl,0x80 (0x100022d4), ветвь spawn: цикл 0..31, m_smoke[i].active [esi+0x15c], вызов Init(sub_10001970) с 9 аргументами, return1; ветвь clear: 32× Kill() (m_smoke[i].active=0 + CFireFort::Reset(sub_10001290)); catch(char*) AppendsTrace(errorMessage)/AppendsTrace(s_processMessageName) + __CxxThrowException@8(_TI1H), catch(...) AppendsTrace(name)+__CxxThrowException@8(0).
- **Разбор различий:** Diff: 2 hunk, O=28/R=27 различающихся инструкций (reports/reccmp/Smoke_full.json). Hunk 1 (0x10002238) меняет sub esp,0x4c на 0x48; в кадре orig есть временный байтовый слот [ebp-0x50], куда сохраняется m_smoke[i].IsActive() перед test, recomp проверяет память напрямую (cmp byte ptr [eax+0x15c],0) — это удалённое временное хранилище, не изменение логики. Перенос `mov [ebp-0x44],esi` на 0x100022d4 (orig — в заголовке clear-цикла 0x1000233d) и загрузка аргументов Init через другие слоты/регистры (ebx=flags, edx=countdown и т.д.) сохраняют те же 9 значений; ветви spawn/clear, 32 итерации, вызовы Init/Reset и return1/0 совпадают. Hunk 2 (0x10002370–0x100023b8) меняет только регистры eax/edx в двух вызовах g_log->AppendTrace и в lea для __CxxThrowException; строки/указатель s_processMessageName и оба throw-обработчика те же.
- **Эквивалентность поведения:** Да. Все поля, аргументы вызова Init, циклы 32, ветвление по flags&0x80 и обработчики исключений идентичны; diff — stack/register layout.
- **Рекомендуемое действие / фикс-план:** Оставить как residue.
