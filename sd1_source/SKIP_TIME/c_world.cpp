#include <windows.h>
#include "game_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "SKIP_TIME.h"

inline const char *WORLD_DATA::GetField(int recordIndex, const char *fieldName)
{
    strcpy(m_scratch, g_defaultFieldValue);

    const char *value = m_idf.FindField(recordIndex, fieldName);
    if (!value)
        return m_scratch;
    return value;
}

static __inline void SetString(char *destination, const char *source)
{
    if (destination)
    {
        if (source)
            strcpy(destination, source);
        else
            *destination = 0;
    }
}

WORLD_DATA::WORLD_DATA()
{
    m_nationCount = 0;
    m_cannonCount = 0;
    unk_25B24 = 0;
    m_maxShipClass = 0;
    m_shipCount = 0;
    unk_2AB34 = 0;
}

WORLD_DATA::~WORLD_DATA()
{
}

int WORLD_DATA::FindShipIndex(const char *name)
{
    if (!name)
        return -1;
    for (int shipIndex = 0; shipIndex < m_shipCount; ++shipIndex)
    {
        if (_strcmpi(m_ships[shipIndex].m_filename, name) == 0)
            return shipIndex;
    }
    return -1;
}

int WORLD_DATA::LoadShips()
{
    m_maxShipClass = -1;

    if (!m_idf.Open(g_shipsIdfPath))
        return 0;

    m_shipCount = 0;
    memset(m_ships, 0, sizeof(m_ships));

    while (1)
    {
        GAME_SHIP *ship = &m_ships[m_shipCount];

        if (!m_idf.FindField(m_shipCount, g_classKey))
            break;

        sscanf(GetField(m_shipCount, g_shipClassKey), g_shipClassFormat, &ship->m_class);
        sscanf(GetField(m_shipCount, g_shipNameKey), g_shipNameFormat, &ship->m_nameId);
        SetString(ship->m_type, m_idf.FindField(m_shipCount, g_shipTypeKey));
        sscanf(GetField(m_shipCount, g_shipCapacityKey), g_shipCapacityFormat, &ship->m_capacity);
        sscanf(GetField(m_shipCount, g_shipMaxCrewKey), g_shipMaxCrewFormat, &ship->m_maxcrew);
        sscanf(GetField(m_shipCount, g_shipMinCrewKey), g_shipMinCrewFormat, &ship->m_mincrew);
        sscanf(GetField(m_shipCount, g_shipLengthKey), g_shipLengthFormat, &ship->m_length);
        sscanf(GetField(m_shipCount, g_shipSpeedRateKey), g_shipSpeedRateFormat, &ship->m_speedrate);
        sscanf(GetField(m_shipCount, g_shipTurnRateKey), g_shipTurnRateFormat, &ship->m_turnrate);
        sscanf(GetField(m_shipCount, g_shipHitPointKey), g_shipHitPointFormat, &ship->m_hitpoint);
        sscanf(GetField(m_shipCount, g_shipDraftKey), g_shipDraftFormat, &ship->m_draft[0], &ship->m_draft[1]);
        sscanf(GetField(m_shipCount, g_shipDamageMinKey), g_shipDamageMinFormat, &ship->m_damagemin);
        sscanf(GetField(m_shipCount, g_shipCannonBackKey), g_shipCannonBackFormat, &ship->m_cannonback[0],
               &ship->m_cannonback[1], &ship->m_cannonback[2]);
        sscanf(GetField(m_shipCount, g_shipCannonForwardKey), g_shipCannonForwardFormat, &ship->m_cannonforward);
        sscanf(GetField(m_shipCount, g_shipCannonTotalKey), g_shipCannonTotalFormat, &ship->m_cannonstotal);
        sscanf(GetField(m_shipCount, g_shipBuyPriceKey), g_shipBuyPriceFormat, &ship->m_buyprice);
        sscanf(GetField(m_shipCount, g_shipSellPriceKey), g_shipSellPriceFormat, &ship->m_sellprice);
        sscanf(GetField(m_shipCount, g_shipWeaponTypeKey), g_shipWeaponTypeFormat, &ship->m_weaponType);
        sscanf(GetField(m_shipCount, g_shipDeckCannonsKey), g_shipDeckCannonsFormat, &ship->m_deckcannons[0],
               &ship->m_deckcannons[1], &ship->m_deckcannons[2]);
        SetString(ship->m_filename, m_idf.FindField(m_shipCount, g_shipFilenameKey));

        for (int deckIndex = 0; deckIndex < 3; ++deckIndex)
        {
            if (ship->m_deckcannons[deckIndex])
                ++ship->m_cannons;
        }

        if (ship->m_class > m_maxShipClass)
            m_maxShipClass = ship->m_class;

        ++m_shipCount;
    }

    m_idf.Close();
    return m_shipCount;
}

int WORLD_DATA::LoadCannons()
{
    if (!m_idf.Open(g_cannonsIdfPath))
        return 0;

    m_cannonCount = 0;

    while (1)
    {
        GAME_CANNON *cannon = &m_cannons[m_cannonCount];

        const char *name = m_idf.FindField(m_cannonCount, g_cannonNameKey);
        if (!name)
            break;

        SetString(cannon->m_name, name);
        SetString(cannon->m_filename, GetField(m_cannonCount, g_cannonFilenameLookupKey));
        sscanf(GetField(m_cannonCount, g_cannonFireRangeKey), g_cannonFireRangeFormat, &cannon->m_firerange);
        sscanf(GetField(m_cannonCount, g_cannonDamageKey), g_cannonDamageFormat, &cannon->m_damage);
        sscanf(GetField(m_cannonCount, g_cannonReloadTimeKey), g_cannonReloadTimeFormat, &cannon->m_reloadtime);
        sscanf(GetField(m_cannonCount, g_cannonWeightKey), g_cannonWeightFormat, &cannon->m_weight);
        sscanf(GetField(m_cannonCount, g_cannonPriceKey), g_cannonPriceFormat, &cannon->m_price);
        sscanf(GetField(m_cannonCount, g_cannonParamsKey), g_cannonParamsFormat, &cannon->m_params[0],
               &cannon->m_params[1], &cannon->m_params[2], &cannon->m_params[3], &cannon->m_params[4]);
        SetString(cannon->m_filename, m_idf.FindField(m_cannonCount, g_cannonFilenameKey));
        ++m_cannonCount;
    }

    m_idf.Close();
    return m_cannonCount;
}

int WORLD_DATA::LoadNations()
{
    if (!m_idf.Open(g_nationsIdfPath))
        return 0;

    m_nationCount = 0;

    while (1)
    {
        GAME_NATION *nation = &m_nations[m_nationCount];
        const char *name = m_idf.FindField(m_nationCount, g_nationNameKey);
        if (!name || !strlen(name))
            break;

        SetString(nation->m_name, name);
        SetString(nation->m_filename, m_idf.FindField(m_nationCount, g_nationFilenameKey));
        SetString(nation->m_text, m_idf.FindField(m_nationCount, g_nationTextKey));
        SetString(nation->m_music, m_idf.FindField(m_nationCount, g_nationMusicKey));
        ++m_nationCount;
    }

    m_idf.Close();
    return m_nationCount;
}

int WORLD_DATA::LoadOfficers()
{
    if (!m_idf.Open(g_officersIdfPath))
        return 0;

    m_officerCount = 0;

    while (1)
    {
        GAME_OFFICER *officer = &m_officers[m_officerCount];

        memset(officer, 0, sizeof(GAME_OFFICER));

        const char *name = m_idf.FindField(m_officerCount, g_officerNameKey);
        if (!name)
            break;

        SetString(officer->m_name, name);
        sscanf(GetField(m_officerCount, g_officerClassKey), g_officerClassFormat, &officer->m_class);
        sscanf(GetField(m_officerCount, g_officerShipClassKey), g_officerShipClassFormat, &officer->m_shipclass);
        sscanf(GetField(m_officerCount, g_officerGradationKey), g_officerGradationFormat, &officer->m_gradation);
        sscanf(GetField(m_officerCount, g_officerMinKey), g_officerMinFormat, &officer->m_min);
        sscanf(GetField(m_officerCount, g_officerMaxKey), g_officerMaxFormat, &officer->m_max);
        sscanf(GetField(m_officerCount, g_officerSalaryKey), g_officerSalaryFormat, &officer->m_salary);
        SetString(officer->m_text, m_idf.FindField(m_officerCount, g_officerTextKey));
        SetString(officer->m_noExitsText, m_idf.FindField(m_officerCount, g_officerNoExitsTextKey));
        sscanf(GetField(m_officerCount, g_officerFilenameKey), g_officerFilenameFormat, officer->m_filename);
        ++m_officerCount;
    }

    m_idf.Close();
    return m_officerCount;
}

int WORLD_DATA::LoadItems()
{
    int recordIndex = 0;
    memset(m_items, 0, sizeof(m_items));

    if (!m_idf.Open(g_itemsIdfPath))
        return 0;

    m_itemCount = 0;

    while (1)
    {
        const char *name = m_idf.FindField(recordIndex, g_itemNameKey);
        if (!name)
            break;

        GAME_ITEM *item = &m_items[recordIndex];
        SetString(item->m_name, name);

        const char *filename = GetField(recordIndex, g_itemFilenameKey);
        if (filename)
            sscanf(filename, g_itemFilenameFormat, item->m_filename);

        const char *description = GetField(recordIndex, g_itemDescriptionKey);
        if (description)
            sscanf(description, g_itemDescriptionFormat, item->m_description);

        ++recordIndex;
        ++m_itemCount;
    }

    m_itemCount = recordIndex;
    m_idf.Close();
    return recordIndex;
}

int WORLD_DATA::LoadSkills()
{
    int recordIndex = 0;

    if (!m_idf.Open(g_skillsIdfPath))
        return 0;

    m_skillCount = 0;

    while (1)
    {
        const char *name = m_idf.FindField(recordIndex, g_skillNameKey);
        if (!name)
            break;

        GAME_SKILL *skill = &m_skills[recordIndex];
        SetString(skill->m_name, name);
        sscanf(GetField(recordIndex, g_skillFilenameKey), g_skillFilenameFormat, skill->m_filename);
        sscanf(GetField(recordIndex, g_skillUpgradePerPointKey), g_skillUpgradePerPointFormat,
               &skill->m_upgradePerPoint);
        sscanf(GetField(recordIndex, g_skillMinValueKey), g_skillMinValueFormat, &skill->m_minValue);
        sscanf(GetField(recordIndex, g_skillMaxValueKey), g_skillMaxValueFormat, &skill->m_maxValue);
        sscanf(GetField(recordIndex, g_skillTextKey), g_skillTextFormat, skill->m_text);
        ++recordIndex;
        ++m_skillCount;
    }

    m_skillCount = recordIndex;
    m_idf.Close();
    return recordIndex;
}

int WORLD_DATA::LoadIslands()
{
    int recordIndex = 0;

    if (!m_idf.Open(g_islandsIdfPath))
        return 0;

    m_islandCount = 0;

    while (1)
    {
        const char *name = m_idf.FindField(recordIndex, g_islandNameKey);
        if (!name)
            break;

        GAME_ISLAND *island = &m_islands[recordIndex];
        SetString(island->m_name, name);
        SetString(island->m_class, GetField(recordIndex, g_islandClassKey));
        sscanf(GetField(recordIndex, g_islandMapCellKey), g_islandMapCellFormat, &island->m_mapCell);
        sscanf(GetField(recordIndex, g_islandTypeKey), g_islandTypeFormat, &island->m_type[0], &island->m_type[1],
               &island->m_type[2]);
        SetString(island->m_tradeName, GetField(recordIndex, g_islandTradeNameKey));
        SetString(island->m_town, GetField(recordIndex, g_islandTownKey));
        sscanf(GetField(recordIndex, g_islandNationKey), g_islandNationFormat, &island->m_nation);

        if (island->m_type[0] <= 0)
            island->m_type[0] = 5;
        if (island->m_type[1] <= 0)
            island->m_type[1] = 5;

        ++recordIndex;
        ++m_islandCount;
    }

    m_islandCount = recordIndex;
    m_idf.Close();
    return recordIndex;
}

void WORLD_DATA::LoadAll()
{
    if (LoadShips() <= 0)
        OutputDebugStringA(g_errorShipsIdf);
    if (LoadCannons() <= 0)
        OutputDebugStringA(g_errorCannonsIdf);
    if (LoadNations() <= 0)
        OutputDebugStringA(g_errorNationsIdf);
    if (LoadOfficers() <= 0)
        OutputDebugStringA(g_errorOfficersIdf);
    if (LoadItems() <= 0)
        OutputDebugStringA(g_errorItemsIdf);
    if (LoadSkills() <= 0)
        OutputDebugStringA(g_errorSkillsIdf);
    if (LoadIslands() <= 0)
        OutputDebugStringA(g_errorIslandsIdf);
}
