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

static __inline void MapSetString(char * dst, const char * src)
{
    if (dst)
    {
        if (src)
            strcpy(dst, src);
        else
            *dst = 0;
    }
}

__inline const char * WorldData::GetField(int index, const char * name)
{
    strcpy(m_default, a0);
    const char * value = m_idf.FindField(index, (char *)name);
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
        GAME_SHIP_RECORD * r = &m_ships[m_shipCount];
        if (!m_idf.FindField(m_shipCount, aClass_0))
        {
            m_idf.Close();
            return m_shipCount;
        }
        sscanf(GetField(m_shipCount, aClass_1), aD_18, &r->shipClass);
        sscanf(GetField(m_shipCount, aName_0), aD_19, &r->name);
        MapSetString(r->type, m_idf.FindField(m_shipCount, aType_1));
        sscanf(GetField(m_shipCount, aCapacity), aD_20, &r->capacity);
        sscanf(GetField(m_shipCount, aMaxcrew), aD_21, &r->maxCrew);
        sscanf(GetField(m_shipCount, aMincrew), aD_22, &r->minCrew);
        sscanf(GetField(m_shipCount, aLength), aD_23, &r->length);
        sscanf(GetField(m_shipCount, aSpeedrate), sz_1001f3d8, &r->speedRate);
        sscanf(GetField(m_shipCount, aTurnrate), sz_1001f3e8, &r->turnRate);
        sscanf(GetField(m_shipCount, aHitpoint), aD_24, &r->hitPoint);
        sscanf(GetField(m_shipCount, aDraft), aDD_4, &r->draft[0], &r->draft[1]);
        sscanf(GetField(m_shipCount, aDamagemin), aD_25, &r->damageMin);
        sscanf(GetField(m_shipCount, aCannonback), aDDD_9,
               &r->cannonBack[0], &r->cannonBack[1], &r->cannonBack[2]);
        sscanf(GetField(m_shipCount, aCannonforward), aD_26, &r->cannonForward);
        sscanf(GetField(m_shipCount, aCannonstotal), aD_27, &r->cannonsTotal);
        sscanf(GetField(m_shipCount, aBuyprice), aD_28, &r->buyPrice);
        sscanf(GetField(m_shipCount, aSellprice), aD_29, &r->sellPrice);
        sscanf(GetField(m_shipCount, aWeaponType), aD_30, &r->weaponType);
        sscanf(GetField(m_shipCount, aDeckcannons), aDDD_10,
               &r->deckCannons[0], &r->deckCannons[1], &r->deckCannons[2]);
        MapSetString(r->filename, m_idf.FindField(m_shipCount, aFilename));
        for (int i = 0; i < 3; ++i)
        {
            if (r->deckCannons[i])
                ++r->deckCannonCount;
        }
        if (r->shipClass > m_maxShipClass)
            m_maxShipClass = r->shipClass;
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
        GAME_CANNON_RECORD * r = &m_cannons[m_cannonCount];
        const char * name = m_idf.FindField(m_cannonCount, aName_1);
        if (!name)
        {
            m_idf.Close();
            return m_cannonCount;
        }
        MapSetString(r->name, name);
        MapSetString(r->filename, GetField(m_cannonCount, aFilename_0));
        sscanf(GetField(m_cannonCount, aFirerange), aD_31, &r->fireRange);
        sscanf(GetField(m_cannonCount, aDamage), sz_1001f4fc, &r->damage);
        sscanf(GetField(m_cannonCount, aReloadtime), aD_32, &r->reloadTime);
        sscanf(GetField(m_cannonCount, aWeight), aD_33, &r->weight);
        sscanf(GetField(m_cannonCount, aPrice), aD_34, &r->price);
        sscanf(GetField(m_cannonCount, aParams), aDDDDD_0,
               &r->params[0], &r->params[1], &r->params[2],
               &r->params[3], &r->params[4]);
        MapSetString(r->filename, m_idf.FindField(m_cannonCount, aFilename_1));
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
        GAME_NATION_RECORD * r = &m_nations[m_nationCount];
        const char * v = m_idf.FindField(m_nationCount, aName_2);
        if (!v || !strlen(v))
        {
            m_idf.Close();
            return m_nationCount;
        }
        MapSetString(r->name, v);
        MapSetString(r->filename, m_idf.FindField(m_nationCount, aFilename_2));
        MapSetString(r->text, m_idf.FindField(m_nationCount, aText));
        MapSetString(r->music, m_idf.FindField(m_nationCount, aMusic));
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
        GAME_OFFICER_RECORD * r = &m_officers[m_officerCount];
        memset(r, 0, sizeof(*r));
        const char * v = m_idf.FindField(m_officerCount, aName_3);
        if (!v)
        {
            m_idf.Close();
            return m_officerCount;
        }
        MapSetString(r->name, v);
        sscanf(GetField(m_officerCount, aClass_2), aD_35, &r->officerClass);
        sscanf(GetField(m_officerCount, aShipclass), aD_36, &r->shipClass);
        sscanf(GetField(m_officerCount, aGradation), aD_37, &r->gradation);
        sscanf(GetField(m_officerCount, aMin), aD_38, &r->minValue);
        sscanf(GetField(m_officerCount, aMax), aD_44, &r->maxValue);
        sscanf(GetField(m_officerCount, aSalary), aD_45, &r->salary);
        MapSetString(r->text, m_idf.FindField(m_officerCount, aText_0));
        MapSetString(r->noExitsText, m_idf.FindField(m_officerCount, aNoExitsText));
        sscanf(GetField(m_officerCount, aFilename_3), aS_13, r->filename);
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
        const char * name = m_idf.FindField(index, aName_4);
        if (!name)
        {
            m_itemCount = index;
            m_idf.Close();
            return index;
        }
        GAME_ITEM_RECORD * item = &m_items[index];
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
        const char * name = m_idf.FindField(index, aName_5);
        if (!name)
        {
            m_skillCount = index;
            m_idf.Close();
            return index;
        }
        GAME_SKILL_RECORD * skill = &m_skills[index];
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
        const char * name = m_idf.FindField(index, aName_6);
        if (!name)
        {
            m_islandCount = index;
            m_idf.Close();
            return index;
        }
        GAME_ISLAND_RECORD * island = &m_islands[index];
        MapSetString(island->name, name);
        MapSetString(island->className, GetField(index, aClass_3));
        sscanf(GetField(index, aMapCell_0), aD_42, &island->mapCell);
        sscanf(GetField(index, aType_2), aDDD_11,
               &island->type[0], &island->type[1], &island->type[2]);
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
