// WorldData tables, record loaders, and IDF field access helpers.
#include <windows.h>
#include "game_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "MAP.h"
#include "MAP_data.h"

// ---------------------------------------------------------------------------
// WorldData
// ---------------------------------------------------------------------------
WorldData::~WorldData()
{
}

static __inline void MapSetString(char *dst, const char *src)
{
    if (dst)
    {
        if (src)
            strcpy(dst, src);
        else
            *dst = 0;
    }
}

__inline const char *WorldData::GetField(int index, const char *name)
{
    strcpy(m_default, g_defaultFieldValue);
    const char *value = m_idf.FindField(index, (char *)name);
    if (!value)
        return m_default;
    return value;
}

int WorldData::LoadShips()
{
    m_maxShipClass = -1;
    if (!m_idf.Open(g_shipsIdfPath))
        return 0;
    m_shipCount = 0;
    memset(m_ships, 0, sizeof(m_ships));
    while (1)
    {
        GAME_SHIP_RECORD *ship = &m_ships[m_shipCount];
        if (!m_idf.FindField(m_shipCount, g_classKey))
        {
            m_idf.Close();
            return m_shipCount;
        }
        sscanf(GetField(m_shipCount, g_shipClassKey), g_shipClassFormat, &ship->shipClass);
        sscanf(GetField(m_shipCount, g_shipNameKey), g_shipNameFormat, &ship->name);
        MapSetString(ship->type, m_idf.FindField(m_shipCount, g_shipTypeKey));
        sscanf(GetField(m_shipCount, g_shipCapacityKey), g_shipCapacityFormat, &ship->capacity);
        sscanf(GetField(m_shipCount, g_shipMaxCrewKey), g_shipMaxCrewFormat, &ship->maxCrew);
        sscanf(GetField(m_shipCount, g_shipMinCrewKey), g_shipMinCrewFormat, &ship->minCrew);
        sscanf(GetField(m_shipCount, g_shipLengthKey), g_shipLengthFormat, &ship->length);
        sscanf(GetField(m_shipCount, g_shipSpeedRateKey), g_speedRateFormat, &ship->speedRate);
        sscanf(GetField(m_shipCount, g_shipTurnRateKey), g_turnRateFormat, &ship->turnRate);
        sscanf(GetField(m_shipCount, g_shipHitPointKey), g_shipHitPointFormat, &ship->hitPoint);
        sscanf(GetField(m_shipCount, g_shipDraftKey), g_shipDraftFormat, &ship->draft[0], &ship->draft[1]);
        sscanf(GetField(m_shipCount, g_shipDamageMinKey), g_shipDamageMinFormat, &ship->damageMin);
        sscanf(GetField(m_shipCount, g_shipCannonBackKey), g_shipCannonBackFormat, &ship->cannonBack[0],
               &ship->cannonBack[1], &ship->cannonBack[2]);
        sscanf(GetField(m_shipCount, g_shipCannonForwardKey), g_shipCannonForwardFormat, &ship->cannonForward);
        sscanf(GetField(m_shipCount, g_shipCannonTotalKey), g_shipCannonTotalFormat, &ship->cannonsTotal);
        sscanf(GetField(m_shipCount, g_shipBuyPriceKey), g_shipBuyPriceFormat, &ship->buyPrice);
        sscanf(GetField(m_shipCount, g_shipSellPriceKey), g_shipSellPriceFormat, &ship->sellPrice);
        sscanf(GetField(m_shipCount, g_shipWeaponTypeKey), g_shipWeaponTypeFormat, &ship->weaponType);
        sscanf(GetField(m_shipCount, g_shipDeckCannonsKey), g_shipDeckCannonsFormat, &ship->deckCannons[0],
               &ship->deckCannons[1], &ship->deckCannons[2]);
        MapSetString(ship->filename, m_idf.FindField(m_shipCount, g_shipFilenameKey));
        for (int i = 0; i < 3; ++i)
        {
            if (ship->deckCannons[i])
                ++ship->deckCannonCount;
        }
        if (ship->shipClass > m_maxShipClass)
            m_maxShipClass = ship->shipClass;
        ++m_shipCount;
    }
}

int WorldData::LoadCannons()
{
    if (!m_idf.Open(g_cannonsIdfPath))
        return 0;
    m_cannonCount = 0;
    while (1)
    {
        GAME_CANNON_RECORD *cannon = &m_cannons[m_cannonCount];
        const char *name = m_idf.FindField(m_cannonCount, g_cannonNameKey);
        if (!name)
        {
            m_idf.Close();
            return m_cannonCount;
        }
        MapSetString(cannon->name, name);
        MapSetString(cannon->filename, GetField(m_cannonCount, g_cannonFilenameLookupKey));
        sscanf(GetField(m_cannonCount, g_cannonFireRangeKey), g_cannonFireRangeFormat, &cannon->fireRange);
        sscanf(GetField(m_cannonCount, g_cannonDamageKey), g_cannonDamageFormat, &cannon->damage);
        sscanf(GetField(m_cannonCount, g_cannonReloadTimeKey), g_cannonReloadTimeFormat, &cannon->reloadTime);
        sscanf(GetField(m_cannonCount, g_cannonWeightKey), g_cannonWeightFormat, &cannon->weight);
        sscanf(GetField(m_cannonCount, g_cannonPriceKey), g_cannonPriceFormat, &cannon->price);
        sscanf(GetField(m_cannonCount, g_cannonParamsKey), g_cannonParamsFormat, &cannon->params[0], &cannon->params[1],
               &cannon->params[2], &cannon->params[3], &cannon->params[4]);
        MapSetString(cannon->filename, m_idf.FindField(m_cannonCount, g_cannonFilenameKey));
        ++m_cannonCount;
    }
}

int WorldData::LoadNations()
{
    if (!m_idf.Open(g_nationsIdfPath))
        return 0;
    m_nationCount = 0;
    while (1)
    {
        GAME_NATION_RECORD *nation = &m_nations[m_nationCount];
        const char *value = m_idf.FindField(m_nationCount, g_nationNameKey);
        if (!value || !strlen(value))
        {
            m_idf.Close();
            return m_nationCount;
        }
        MapSetString(nation->name, value);
        MapSetString(nation->filename, m_idf.FindField(m_nationCount, g_nationFilenameKey));
        MapSetString(nation->text, m_idf.FindField(m_nationCount, g_nationTextKey));
        MapSetString(nation->music, m_idf.FindField(m_nationCount, g_nationMusicKey));
        ++m_nationCount;
    }
}

int WorldData::LoadOfficers()
{
    if (!m_idf.Open(g_officersIdfPath))
        return 0;
    m_officerCount = 0;
    while (1)
    {
        GAME_OFFICER_RECORD *officer = &m_officers[m_officerCount];
        memset(officer, 0, sizeof(*officer));
        const char *value = m_idf.FindField(m_officerCount, g_officerNameKey);
        if (!value)
        {
            m_idf.Close();
            return m_officerCount;
        }
        MapSetString(officer->name, value);
        sscanf(GetField(m_officerCount, g_officerClassKey), g_officerClassFormat, &officer->officerClass);
        sscanf(GetField(m_officerCount, g_officerShipClassKey), g_officerShipClassFormat, &officer->shipClass);
        sscanf(GetField(m_officerCount, g_officerGradationKey), g_officerGradationFormat, &officer->gradation);
        sscanf(GetField(m_officerCount, g_officerMinKey), g_officerMinFormat, &officer->minValue);
        sscanf(GetField(m_officerCount, g_officerMaxKey), g_officerMaxFormat, &officer->maxValue);
        sscanf(GetField(m_officerCount, g_officerSalaryKey), g_officerSalaryFormat, &officer->salary);
        MapSetString(officer->text, m_idf.FindField(m_officerCount, g_officerTextKey));
        MapSetString(officer->noExitsText, m_idf.FindField(m_officerCount, g_officerNoExitsTextKey));
        sscanf(GetField(m_officerCount, g_officerFilenameKey), g_officerFilenameFormat, officer->filename);
        ++m_officerCount;
    }
}

int WorldData::LoadItems()
{
    int index = 0;
    memset(m_items, 0, sizeof(m_items));
    if (!m_idf.Open(g_itemsIdfPath))
        return 0;
    m_itemCount = 0;
    while (1)
    {
        const char *name = m_idf.FindField(index, g_itemNameKey);
        if (!name)
            break;
        GAME_ITEM_RECORD *item = &m_items[index];
        MapSetString(item->name, name);
        const char *filename = GetField(index, g_itemFilenameKey);
        if (filename)
            sscanf(filename, g_itemFilenameFormat, item->filename);
        const char *description = GetField(index, g_itemDescriptionKey);
        if (description)
            sscanf(description, g_itemDescriptionFormat, item->description);
        ++index;
        ++m_itemCount;
    }
    m_itemCount = index;
    m_idf.Close();
    return index;
}

int WorldData::LoadSkills()
{
    int index = 0;
    if (!m_idf.Open(g_skillsIdfPath))
        return 0;
    m_skillCount = 0;
    while (1)
    {
        const char *name = m_idf.FindField(index, g_skillNameKey);
        if (!name)
        {
            m_skillCount = index;
            m_idf.Close();
            return index;
        }
        GAME_SKILL_RECORD *skill = &m_skills[index];
        MapSetString(skill->name, name);
        sscanf(GetField(index, g_skillFilenameKey), g_skillFilenameFormat, skill->filename);
        sscanf(GetField(index, g_skillUpgradePerPointKey), g_skillUpgradePerPointFormat, &skill->upgradePerPoint);
        sscanf(GetField(index, g_skillMinValueKey), g_skillMinValueFormat, &skill->minValue);
        sscanf(GetField(index, g_skillMaxValueKey), g_skillMaxValueFormat, &skill->maxValue);
        sscanf(GetField(index, g_skillTextKey), g_skillTextFormat, skill->text);
        ++index;
        ++m_skillCount;
    }
}

int WorldData::LoadIslands()
{
    int index = 0;
    if (!m_idf.Open(g_islandsIdfPath))
        return 0;
    m_islandCount = 0;
    while (1)
    {
        const char *name = m_idf.FindField(index, g_islandNameKey);
        if (!name)
        {
            m_islandCount = index;
            m_idf.Close();
            return index;
        }
        GAME_ISLAND_RECORD *island = &m_islands[index];
        MapSetString(island->name, name);
        MapSetString(island->className, GetField(index, g_islandClassKey));
        sscanf(GetField(index, g_islandMapCellKey), g_islandMapCellFormat, &island->mapCell);
        sscanf(GetField(index, g_islandTypeKey), g_islandTypeFormat, &island->type[0], &island->type[1],
               &island->type[2]);
        MapSetString(island->tradeName, GetField(index, g_islandTradeNameKey));
        MapSetString(island->town, GetField(index, g_islandTownKey));
        sscanf(GetField(index, g_islandNationKey), g_islandNationFormat, &island->nation);
        if (island->type[0] <= 0)
            island->type[0] = 5;
        if (island->type[1] <= 0)
            island->type[1] = 5;
        ++index;
        ++m_islandCount;
    }
}

void WorldData::LoadAll()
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
