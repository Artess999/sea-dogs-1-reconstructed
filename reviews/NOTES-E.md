# NOTES-E — синхронизация notes (FANTOMS … FLAG)

- Дата: 2027-01-01
- Роль: fixer (NOTES-E), работа в `D:\sea-dogs-1-reconstructed`.
- Область: `notes/<T>.md` только для 30 модулей пачек B19–B23; исходники,
  каталоги, `reports/`, `docs/`, style-audit, bug-log и git-индекс не менялись.
  Создан только этот файл.
- Сверка: `reports/reccmp/<T>.json` (канонические `--nolib`), `reports/inventory/<T>.json`,
  `reccmp/annotations/<T>.cpp`, `reviews/B19..B23-*.md`; размеры секций —
  чтение существующих `ref/MODULES/<T>.dll` и `sd1_source/BUILD/<T>/{accepted,analysis}/<T>.dll`
  через `pefile` (без сборок).

## Модули

Обновлены notes (29): `FANTOMS`, `Smoke`, `l_flare`, `Shadow`, `SHADER`,
`SKIP_TIME`, `FIRE1`, `Fire2`, `Fire_Candle2`, `FirePlace2`, `FOUNTAIN`,
`Fakel`, `Fakel2`, `Fakels_Group`, `Fly`, `Fish`, `animal`, `zombi`, `MAN`,
`drunkard`, `Blood`, `FALL`, `BALLISTIC`, `EXPLOSION`, `EXPLOSION_X`,
`exp_piece`, `FORT`, `FORT_CANNON`, `FLAG`.

Проверен без изменений (1): `FIRE` (уже синхронизирован предыдущим
коммитом: GAME_ENTITY-имена, style-audit, 16/16 100%). В `FOUNTAIN` таблица
Execute/Realize, 23/23 и style-audit уже были актуальны; добавлена только
строка ссылок bug-log #1/#120/#324/#325.

## Что исправлено

### 1. Числа, счётчики, маркеры, inventory (сверено с отчётами/аннотациями)

- `notes/fantoms.md`: datacmp 7 имён (`g_defaultFieldValue`, `g_lightGoodsWeightFactor`,
  `g_maxTraitValue`, `g_baseTraitValue`, `g_traitClassFactor`, `__adjust_fdiv`,
  `__pRawDllMain`), 200 STRING; vtables `GAME_DATE`/`PLAYER`; 41 (не 42)
  module function; inventory/GLOBAL-описание; исторический 42/42 помечен как
  состояние до LIBRARY-маркера `0x10005422`.
- `notes/smoke.md`: таблица `GAME_ENTITY` (ctor/Init/ProcessMessage/SetAllValues/
  Realize/dtor) и актуальные символы `CSmokeContainer::*`; ссылки #492/#493.
- `notes/l_flare.md`: таблица `GAME_ENTITY`/Entity/`L_FLARE` с текущими
  символами; описание остатка `Realize` без несуществующего `p[-1]`
  (`LFLARE_RECORD *record` с именованными полями); символ `?Init@L_FLARE@@UAEHPAX@Z`.
- `notes/shadow.md`: `.data` 0xd40 (совпадает с ref; две копии `"coordinator"`),
  `.reloc` 0x564 vs 0x568, убрано неверное объяснение про слияние строк;
  folded-символы Entity-стабов приведены к текущим (`?ProcessMessage@Entity@@UAEJKKK`,
  `?Init@Entity@@UAEHPAX`, `?Init@SHADOW@@UAEHPAX`).
- `notes/shader.md`: таблица `GAME_ENTITY`/`Entity`/`SHADER`; `0x10001420`
  `SHADER::Execute`, `0x10001430` `SHADER::Realize` (420 B); API-контракт:
  контекст 3 — `SOUND_API`, слот 0x24 — `SOUND_API::SetMasterVolume`, а не
  `SERVICE::v09(float)`; помечено, что поле в исходнике пока называется
  `m_material`; ссылки #147/#148/#494.
- `notes/skip_time.md`: datacmp 9 variables / 0 issues (9 GLOBAL + 172 STRING,
  перечислены), `.data` 0x2878, `.reloc` ref 0xa12 / ours 0x900, inventory
  markers 37 FUNCTION/114 LIBRARY/9 GLOBAL/172 STRING/3 VTABLE; карта функций
  `WORLD_DATA::*` (вместо `SKIP_TIME_WORLD`), актуальные символы Entity-стабов
  и `SKIP_TIME::ProcessMessage(dword,dword,dword)`; описание
  `SKIP_TIME_WORLD_DATA : public WORLD_DATA` (убран отсутствующий `SKIP_GAME_OBJ`);
  ссылки #136–#138/#313/#345/#370/#495–#497.
- `notes/zombi.md`: datacmp 2 variables (`g_months[12]`, `g_deadOne`), 108 STRING,
  vtables `GAME_ENTITY`/`Entity`/`IDF`/`ZOMBI`/`ZOMBI_CORE`; inventory 207/18/181/8;
  таблица функций `GAME_ENTITY`/`IDF`, `ZOMBI::Realize` 100 (не 72.28),
  `ProcessMessage` overloads; ссылки #500/#501.
- `notes/man.md`: datacmp 2 variables (`g_deadControlCount`, `g_months[12]`),
  105 STRING, 2 GLOBAL; `.text` 0xa598 (accepted/analysis), `.data` 0x24f8;
  inventory 198/18/166/14 и актуальный список 14 unknown; таблица `GAME_ENTITY`/
  `KEY_TABLE`/`IDF`; код-символы `?Init@Entity@@UAEHPAX` и др.; ссылки #502/#503.
- `notes/drunkard.md`: datacmp 0 variables / 0 issues, 0 GLOBAL, 25 STRING;
  `DRUNKARD_IDF` вместо `DRUNKARD_FILE`; `LoadAnimSet` 95.61 (не 95.43);
  `.data` 0x2338 (-0xe0); таблица/символы и `c_load.cpp` (include-only TU);
  ссылки #504/#505.
- `notes/blood.md`: таблица `BLOOD::Execute` 0x10001180 / `BLOOD::Realize`
  0x10001190; актуальные Entity-символы (`?ProcessMessage@Entity@@UAEJKKK`,
  `?CreateState@Entity@@UAEKKK`, `?f2@Entity@@UAEKK`); `BLOOD::f4`→`Realize`;
  ссылка #506 (`m_free &=`).
- `notes/fall.md`: таблица `GAME_ENTITY`/`FALL` и актуальные символы
  (`?ProcessMessage@Entity@@UAEJPAE`, `?ProcessMessage@Entity@@UAEJKKK`,
  `??_EFALL`); vtables `GAME_ENTITY`; `Realize(delta)`→`Execute(delta)`;
  ссылка #507; `Set6`→`SetAllValues`.
- `notes/BALLISTIC.md`: таблица `GAME_ENTITY`/`BALLISTIC_TRAIL`/`BALLISTIC`,
  символы `?Init@BALLISTIC@@UAEHPAX`, `?ProcessMessage@BALLISTIC@@UAEJPAE`,
  `?Execute@BALLISTIC@@UAEJK`; `.rdata` analysis 0x902 (устранено противоречие
  0x902/0x912); `f4`→`Realize`; ссылки #267–#269.
- `notes/explosion.md`: таблица Entity-стабов (`?ProcessMessage@Entity@@UAEJKKK`,
  `?ProcessMessage@Entity@@UAEJPAE`, `?Init@Entity@@UAEHPAX`,
  `?Realize@Entity@@UAEJKJ`, `??_GEntity`) и символы `EXPLOSION::*`; ссылка #149.
- `notes/EXPLOSION_X.md`: datacmp 4 variables / 0 issues (4 GLOBAL + 8 STRING,
  `g_particle0` — STRING, не GLOBAL); таблица `GAME_ENTITY`/Entity/групп/
  менеджера/реестра/спарков с актуальными именами и `EXPLOSION_X::Execute`/
  `Realize`; vtables; ссылки #141–#143 (m_slots — отдельным пунктом).
- `notes/exp_piece.md`: таблица `GAME_ENTITY`/`EXP_PIECE` и актуальные символы;
  vtables `GAME_ENTITY`; `.text` accepted/analysis 0x4b52 vs ref 0x4b82
  (было ошибочно 0x4b82==0x4b82); описание ICF-стабов; ссылки #40/#276.
- `notes/FORT.md`: datacmp 6 variables / 0 issues (6 GLOBAL + 12 STRING),
  vtable `GAME_ENTITY`; таблица `GAME_ENTITY`/`FORT` с актуальными символами;
  `FORT::Realize` (ReleaseTargets/RenderCoreItem) и `FORT::Execute` (throw/
  release) переставлены корректно; ссылки #322/#323.
- `notes/fort_cannon.md`: datacmp 6 variables / 0 issues (6 GLOBAL + 39 STRING,
  перечислены), vtable `GAME_ENTITY`; `.data` 0x2420, `.reloc` 0x852; таблица
  `GAME_ENTITY`/`LOCALIZED_PATH`/`PLAYER` с актуальными символами; 3 effective-open
  строки (`ProcessMessage` effective=true); ссылки #227/#228/#508.
- `notes/flag.md`: `FLAG::Render` 52.48, inventory 233/24/209/0, vtable
  `GAME_ENTITY`; таблица и контракт `GAME_ENTITY`/`FLAG` с актуальными
  символами; ссылки #192–#195.
- Точечные синхронизации: `Fire2` #406/#407; `Fire_Candle2` style-секция и
  #115/#116; `FirePlace2` style-секция и #237–#239/#408; `FIRE1` SetAllValues;
  `SHADOW`/`FISH`/`Fakel`/`Fakel2`/`Fakels_Group`/`Fly`/`animal`/`FORT_CANNON` —
  символы `?Init@...@@UAEHPAX` и имена классов/слотов.
- `notes/fountain.md`: только строка bug-log #1/#120/#324/#325.

### 2. Разборы остатков и поведение

- `notes/fire1.md`: подтверждён актуальный разбор `FIRE1::ProcessMessage`
  0.988950 (`effective=true`): три spill-записи `[esp+0x20]`/`[esp+0x1c]`/
  `[esp+0x18]` для `m_lightColor = CVECTOR(1,1,1)`, порядок ref `+0x20,+0x1c,+0x18`
  против нашего `+0x18,+0x1c,+0x20` (сверено с diff в `FIRE1_full.json`).
- `notes/fish.md`: `FISH_GROUP::Init(x,z)` не читает аргументы и спавнит вокруг
  origin (bug #499); смещение детей только неотрицательное `[0,+2.5)`; слоты
  `FISH::Execute`/`FISH::Realize`.
- `notes/shader.md`: API-контракт `SOUND_API::SetMasterVolume`/контекст 3;
  `Execute`/`Realize` роли приведены к отчёту.
- `notes/fort_cannon.md`: 4 raw / 3 effective-open строки; `ProcessMessage`
  0.987055 `effective=true`.

## Что осталось / адресовано другим ролям

- **source/style owners:**
  - B19-12: переименовать `SHADER::m_material` → `m_soundService`/`m_sound`
    (notes отражают фактическое имя поля в исходнике).
  - B19-11: `SHADOW_FACE` дублирует `TEXTURED_VERTEX3` (`Shadow.h`).
  - B19-15: `Smoke/d_container.cpp` параметр `void *_API`.
  - B22-D-m2: `sd1_source/drunkard/c_load.cpp` LF-only (EOL-владелец);
    B23-m01: `sd1_source/FORT_CANNON/d_gun.cpp` LF-only (EOL-владелец).
  - B23-m03: `FindMarker` goto/spilledLength — §8.54 style-audit.
  - B22-F-N1: FALL `ids[256]`/`targets[4]` literal extents — §8/ledger/style-audit.
- **BUGLOG-AUDIT:**
  - B20-m04: `#115` ссылка `Fire_Candle2.h:43` → `:48`.
  - B21-m07: `#216`–`#218` сдвинутые строки `Fly.h`/`Fly.cpp`.
  - B23-m09: расширить `#142` упоминанием `EXPLOSION_X_MANAGER::m_slots`
    (`e_manager.cpp:14,30,44`); notes/EXPLOSION_X.md пока отмечают это как
    отдельно отслеживаемый пункт, не утверждая, что запись уже расширена.
- **catalogue/style-audit:** замечаний, требующих правки notes сверх
  перечисленного, не осталось; `docs/style-rules-audit.md` не менялся.

## Спорные/непроверяемые без пересборки

- Фразы notes о «byte-identical» блоках `.data` (MAN, zombi) и `SKIP_TIME`
  проверены только по размерам/смещениям и `datacmp`; побайтовая независимая
  проверка с учётом релокаций не выполнялась (сборки запрещены заданием).
- Размеры analysis-секций взяты из существующих `sd1_source/BUILD/<T>/analysis`
  DLL; пересборка не запускалась.
- `notes/fantoms.md` и `notes/zombi.md`/`notes/man.md`/`notes/drunkard.md`
  содержат датированные исторические pass-блоки со старыми именами
  (`FantomShip`/`FantomTime`, `ZOMBI_IDF`, `MAN_IDF`, `DRUNKARD_FILE`); верхние
  текущие сводки/таблицы обновлены, исторические записи оставлены как
  свидетельство проходов (при желании владельца их можно пометить/сократить).
