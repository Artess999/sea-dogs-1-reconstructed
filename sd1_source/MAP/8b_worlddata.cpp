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
    strcpy(m_default, a0);
    const char *value = m_idf.FindField(index, (char *)name);
    if (!value)
        return m_default;
    return value;
}

int WorldData::LoadShips()
{
    m_maxShipClass = -1;
    if (!m_idf.Open(aResourceWorlds_0))
        return 0;
    m_shipCount = 0;
    memset(m_ships, 0, sizeof(m_ships));
    while (1)
    {
        GAME_SHIP_RECORD *ship = &m_ships[m_shipCount];
        if (!m_idf.FindField(m_shipCount, aClass_0))
        {
            m_idf.Close();
            return m_shipCount;
        }
        sscanf(GetField(m_shipCount, aClass_1), aD_18, &ship->shipClass);
        sscanf(GetField(m_shipCount, aName_0), aD_19, &ship->name);
        MapSetString(ship->type, m_idf.FindField(m_shipCount, aType_1));
        sscanf(GetField(m_shipCount, aCapacity), aD_20, &ship->capacity);
        sscanf(GetField(m_shipCount, aMaxcrew), aD_21, &ship->maxCrew);
        sscanf(GetField(m_shipCount, aMincrew), aD_22, &ship->minCrew);
        sscanf(GetField(m_shipCount, aLength), aD_23, &ship->length);
        sscanf(GetField(m_shipCount, aSpeedrate), g_speedRateFormat, &ship->speedRate);
        sscanf(GetField(m_shipCount, aTurnrate), g_turnRateFormat, &ship->turnRate);
        sscanf(GetField(m_shipCount, aHitpoint), aD_24, &ship->hitPoint);
        sscanf(GetField(m_shipCount, aDraft), aDD_4, &ship->draft[0], &ship->draft[1]);
        sscanf(GetField(m_shipCount, aDamagemin), aD_25, &ship->damageMin);
        sscanf(GetField(m_shipCount, aCannonback), aDDD_9, &ship->cannonBack[0], &ship->cannonBack[1],
               &ship->cannonBack[2]);
        sscanf(GetField(m_shipCount, aCannonforward), aD_26, &ship->cannonForward);
        sscanf(GetField(m_shipCount, aCannonstotal), aD_27, &ship->cannonsTotal);
        sscanf(GetField(m_shipCount, aBuyprice), aD_28, &ship->buyPrice);
        sscanf(GetField(m_shipCount, aSellprice), aD_29, &ship->sellPrice);
        sscanf(GetField(m_shipCount, aWeaponType), aD_30, &ship->weaponType);
        sscanf(GetField(m_shipCount, aDeckcannons), aDDD_10, &ship->deckCannons[0], &ship->deckCannons[1],
               &ship->deckCannons[2]);
        MapSetString(ship->filename, m_idf.FindField(m_shipCount, aFilename));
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
    if (!m_idf.Open(aResourceWorlds_1))
        return 0;
    m_cannonCount = 0;
    while (1)
    {
        GAME_CANNON_RECORD *cannon = &m_cannons[m_cannonCount];
        const char *name = m_idf.FindField(m_cannonCount, aName_1);
        if (!name)
        {
            m_idf.Close();
            return m_cannonCount;
        }
        MapSetString(cannon->name, name);
        MapSetString(cannon->filename, GetField(m_cannonCount, aFilename_0));
        sscanf(GetField(m_cannonCount, aFirerange), aD_31, &cannon->fireRange);
        sscanf(GetField(m_cannonCount, aDamage), g_cannonDamageFormat, &cannon->damage);
        sscanf(GetField(m_cannonCount, aReloadtime), aD_32, &cannon->reloadTime);
        sscanf(GetField(m_cannonCount, aWeight), aD_33, &cannon->weight);
        sscanf(GetField(m_cannonCount, aPrice), aD_34, &cannon->price);
        sscanf(GetField(m_cannonCount, aParams), aDDDDD_0, &cannon->params[0], &cannon->params[1], &cannon->params[2],
               &cannon->params[3], &cannon->params[4]);
        MapSetString(cannon->filename, m_idf.FindField(m_cannonCount, aFilename_1));
        ++m_cannonCount;
    }
}

int WorldData::LoadNations()
{
    if (!m_idf.Open(aResourceWorlds_2))
        return 0;
    m_nationCount = 0;
    while (1)
    {
        GAME_NATION_RECORD *nation = &m_nations[m_nationCount];
        const char *value = m_idf.FindField(m_nationCount, aName_2);
        if (!value || !strlen(value))
        {
            m_idf.Close();
            return m_nationCount;
        }
        MapSetString(nation->name, value);
        MapSetString(nation->filename, m_idf.FindField(m_nationCount, aFilename_2));
        MapSetString(nation->text, m_idf.FindField(m_nationCount, aText));
        MapSetString(nation->music, m_idf.FindField(m_nationCount, aMusic));
        ++m_nationCount;
    }
}

int WorldData::LoadOfficers()
{
    if (!m_idf.Open(aResourceWorlds_3))
        return 0;
    m_officerCount = 0;
    while (1)
    {
        GAME_OFFICER_RECORD *officer = &m_officers[m_officerCount];
        memset(officer, 0, sizeof(*officer));
        const char *value = m_idf.FindField(m_officerCount, aName_3);
        if (!value)
        {
            m_idf.Close();
            return m_officerCount;
        }
        MapSetString(officer->name, value);
        sscanf(GetField(m_officerCount, aClass_2), aD_35, &officer->officerClass);
        sscanf(GetField(m_officerCount, aShipclass), aD_36, &officer->shipClass);
        sscanf(GetField(m_officerCount, aGradation), aD_37, &officer->gradation);
        sscanf(GetField(m_officerCount, aMin), aD_38, &officer->minValue);
        sscanf(GetField(m_officerCount, aMax), aD_44, &officer->maxValue);
        sscanf(GetField(m_officerCount, aSalary), aD_45, &officer->salary);
        MapSetString(officer->text, m_idf.FindField(m_officerCount, aText_0));
        MapSetString(officer->noExitsText, m_idf.FindField(m_officerCount, aNoExitsText));
        sscanf(GetField(m_officerCount, aFilename_3), aS_13, officer->filename);
        ++m_officerCount;
    }
}

int WorldData::LoadItems()
{
    int index = 0;
    memset(m_items, 0, sizeof(m_items));
    if (!m_idf.Open(aResourceWorlds_4))
        return 0;
    m_itemCount = 0;
    while (1)
    {
        const char *name = m_idf.FindField(index, aName_4);
        if (!name)
        {
            m_itemCount = index;
            m_idf.Close();
            return index;
        }
        GAME_ITEM_RECORD *item = &m_items[index];
        MapSetString(item->name, name);
        sscanf(GetField(index, aFilename_4), aS_14, item->filename);
        sscanf(GetField(index, aDescription), aS_15, item->description);
        ++index;
        ++m_itemCount;
    }
}

int WorldData::LoadSkills()
{
    int index = 0;
    if (!m_idf.Open(aResourceWorlds_5))
        return 0;
    m_skillCount = 0;
    while (1)
    {
        const char *name = m_idf.FindField(index, aName_5);
        if (!name)
        {
            m_skillCount = index;
            m_idf.Close();
            return index;
        }
        GAME_SKILL_RECORD *skill = &m_skills[index];
        MapSetString(skill->name, name);
        sscanf(GetField(index, aFilename_5), aS_16, skill->filename);
        sscanf(GetField(index, aUpgradePerPoin), aD_39, &skill->upgradePerPoint);
        sscanf(GetField(index, aMinValue), aD_40, &skill->minValue);
        sscanf(GetField(index, aMaxValue), aD_41, &skill->maxValue);
        sscanf(GetField(index, aText_1), aS_17, skill->text);
        ++index;
        ++m_skillCount;
    }
}

int WorldData::LoadIslands()
{
    int index = 0;
    if (!m_idf.Open(aResourceWorlds_6))
        return 0;
    m_islandCount = 0;
    while (1)
    {
        const char *name = m_idf.FindField(index, aName_6);
        if (!name)
        {
            m_islandCount = index;
            m_idf.Close();
            return index;
        }
        GAME_ISLAND_RECORD *island = &m_islands[index];
        MapSetString(island->name, name);
        MapSetString(island->className, GetField(index, aClass_3));
        sscanf(GetField(index, aMapCell_0), aD_42, &island->mapCell);
        sscanf(GetField(index, aType_2), aDDD_11, &island->type[0], &island->type[1], &island->type[2]);
        MapSetString(island->tradeName, GetField(index, aTradeName));
        MapSetString(island->town, GetField(index, aTown_0));
        sscanf(GetField(index, aNation_0), aD_43, &island->nation);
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
        OutputDebugStringA(OutputString);
    if (LoadCannons() <= 0)
        OutputDebugStringA(aErrorCheckCann);
    if (LoadNations() <= 0)
        OutputDebugStringA(aErrorCheckNati);
    if (LoadOfficers() <= 0)
        OutputDebugStringA(aErrorCheckOffi);
    if (LoadItems() <= 0)
        OutputDebugStringA(aErrorCheckItem);
    if (LoadSkills() <= 0)
        OutputDebugStringA(aErrorCheckSkil);
    if (LoadIslands() <= 0)
        OutputDebugStringA(aErrorCheckIsla);
}
