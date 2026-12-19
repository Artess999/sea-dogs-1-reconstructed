#include <windows.h>
#include "game_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "CANNON.h"
#include "CANNON_data.h"

inline const char * CANNON_WORLD::GetField(int index, const char * name)
{
    strcpy(m_default, g_a0);
    const char * value = m_idf.GetField(index, name);
    if (!value)
        return m_default;
    return value;
}

static __inline void SetString(char * dst, const char * src)
{
    if (dst)
    {
        if (src)
            strcpy(dst, src);
        else
            *dst = 0;
    }
}

CANNON_WORLD::CANNON_WORLD()
{
    m_nationCount = 0;
    m_cannonCount = 0;
    m_25B24 = 0;
    m_maxShipClass = 0;
    m_shipCount = 0;
    m_2AB34 = 0;
}

CANNON_WORLD::~CANNON_WORLD()
{
}

int CANNON_WORLD::LoadShips()
{
    m_maxShipClass = -1;
    if (!m_idf.Open(g_aResourceWorlds_1))
        return 0;
    m_shipCount = 0;
    memset(m_ships, 0, sizeof(m_ships));
    while (1)
    {
        GAME_SHIP_RECORD *r = &m_ships[m_shipCount];
        if (!m_idf.GetField(m_shipCount, g_aClass))
            break;
        sscanf(GetField(m_shipCount, g_aClass_0), g_aD, &r->shipClass);
        sscanf(GetField(m_shipCount, g_aName_0), g_aD_0, &r->name);
        SetString(r->type, m_idf.GetField(m_shipCount, g_aType));
        sscanf(GetField(m_shipCount, g_aCapacity), g_aD_1,
               &r->capacity);
        sscanf(GetField(m_shipCount, g_aMaxcrew), g_aD_2,
               &r->maxCrew);
        sscanf(GetField(m_shipCount, g_aMincrew), g_aD_3,
               &r->minCrew);
        sscanf(GetField(m_shipCount, g_aLength), g_aD_4, &r->length);
        sscanf(GetField(m_shipCount, g_aSpeedrate), g_s10013408,
               &r->speedRate);
        sscanf(GetField(m_shipCount, g_aTurnrate), g_s10013418,
               &r->turnRate);
        sscanf(GetField(m_shipCount, g_aHitpoint), g_aD_5,
               &r->hitPoint);
        sscanf(GetField(m_shipCount, g_aDraft), g_aDD,
               &r->draft[0], &r->draft[1]);
        sscanf(GetField(m_shipCount, g_aDamagemin), g_aD_6,
               &r->damageMin);
        sscanf(GetField(m_shipCount, g_aCannonback), g_aDDD,
               &r->cannonBack[0], &r->cannonBack[1],
               &r->cannonBack[2]);
        sscanf(GetField(m_shipCount, g_aCannonforward), g_aD_7,
               &r->cannonForward);
        sscanf(GetField(m_shipCount, g_aCannonstotal), g_aD_8,
               &r->cannonsTotal);
        sscanf(GetField(m_shipCount, g_aBuyprice), g_aD_9,
               &r->buyPrice);
        sscanf(GetField(m_shipCount, g_aSellprice), g_aD_10,
               &r->sellPrice);
        sscanf(GetField(m_shipCount, g_aWeaponType), g_aD_11,
               &r->weaponType);
        sscanf(GetField(m_shipCount, g_aDeckcannons), g_aDDD_0,
               &r->deckCannons[0], &r->deckCannons[1],
               &r->deckCannons[2]);
        SetString(r->filename,
                  m_idf.GetField(m_shipCount, g_aFilename));
        for (int i = 0; i < 3; ++i)
        {
            if (r->deckCannons[i])
                ++r->deckCannonCount;
        }
        if (r->shipClass > m_maxShipClass)
            m_maxShipClass = r->shipClass;
        ++m_shipCount;
    }
    m_idf.Close();
    return m_shipCount;
}

int CANNON_WORLD::LoadCannons()
{
    if (!m_idf.Open(g_aResourceWorlds_2))
        return 0;
    m_cannonCount = 0;
    while (1)
    {
        GAME_CANNON_RECORD *r = &m_cannons[m_cannonCount];
        const char *name = m_idf.GetField(m_cannonCount, g_aName_1);
        if (!name)
            break;
        SetString(r->name, name);
        SetString(r->filename,
                  GetField(m_cannonCount, g_aFilename_0));
        sscanf(GetField(m_cannonCount, g_aFirerange_0), g_aD_12,
               &r->fireRange);
        sscanf(GetField(m_cannonCount, g_aDamage_0), g_s1001352C,
               &r->damage);
        sscanf(GetField(m_cannonCount, g_aReloadtime_0), g_aD_13,
               &r->reloadTime);
        sscanf(GetField(m_cannonCount, g_aWeight), g_aD_14,
               &r->weight);
        sscanf(GetField(m_cannonCount, g_aPrice), g_aD_15, &r->price);
        sscanf(GetField(m_cannonCount, g_aParams), g_aDDDDD,
               &r->params[0], &r->params[1], &r->params[2],
               &r->params[3], &r->params[4]);
        SetString(r->filename,
                  m_idf.GetField(m_cannonCount, g_aFilename_1));
        ++m_cannonCount;
    }
    m_idf.Close();
    return m_cannonCount;
}

int CANNON_WORLD::LoadNations()
{
    if (!m_idf.Open(g_aResourceWorlds_3))
        return 0;
    m_nationCount = 0;
    while (1)
    {
        GAME_NATION_RECORD *r = &m_nations[m_nationCount];
        const char *v = m_idf.GetField(m_nationCount, g_aName_2);
        if (!v || !strlen(v))
            break;
        SetString(r->name, v);
        SetString(r->filename,
                  m_idf.GetField(m_nationCount, g_aFilename_2));
        SetString(r->text, m_idf.GetField(m_nationCount, g_aText));
        SetString(r->music, m_idf.GetField(m_nationCount, g_aMusic));
        ++m_nationCount;
    }
    m_idf.Close();
    return m_nationCount;
}

int CANNON_WORLD::LoadOfficers()
{
    if (!m_idf.Open(g_aResourceWorlds_4))
        return 0;
    m_officerCount = 0;
    while (1)
    {
        GAME_OFFICER_RECORD *r = &m_officers[m_officerCount];
        memset(r, 0, sizeof(*r));
        const char *v = m_idf.GetField(m_officerCount, g_aName_3);
        if (!v)
            break;
        SetString(r->name, v);
        sscanf(GetField(m_officerCount, g_aClass_1), g_aD_16,
               &r->officerClass);
        sscanf(GetField(m_officerCount, g_aShipclass), g_aD_17,
               &r->shipClass);
        sscanf(GetField(m_officerCount, g_aGradation), g_aD_18,
               &r->gradation);
        sscanf(GetField(m_officerCount, g_aMin), g_aD_19,
               &r->minValue);
        sscanf(GetField(m_officerCount, g_aMax), g_aD_25,
               &r->maxValue);
        sscanf(GetField(m_officerCount, g_aSalary), g_aD_26,
               &r->salary);
        SetString(r->text,
                  m_idf.GetField(m_officerCount, g_aText_0));
        SetString(r->noExitsText,
                  m_idf.GetField(m_officerCount, g_aNoExitsText));
        sscanf(GetField(m_officerCount, g_aFilename_3), g_aS_2,
               r->filename);
        ++m_officerCount;
    }
    m_idf.Close();
    return m_officerCount;
}

int CANNON_WORLD::LoadItems()
{
    int index = 0;
    memset(m_items, 0, sizeof(m_items));
    if (!m_idf.Open(g_aResourceWorlds_5))
        return 0;
    m_itemCount = 0;
    while (1)
    {
        const char *name = m_idf.GetField(index, g_aName_4);
        if (!name)
            break;
        GAME_ITEM_RECORD *item = &m_items[index];
        SetString(item->name, name);
        const char *filename = GetField(index, g_aFilename_4);
        if (filename)
            sscanf(filename, g_aS_3, item->filename);
        const char *description = GetField(index, g_aDescription);
        if (description)
            sscanf(description, g_aS_4, item->description);
        ++index;
        ++m_itemCount;
    }
    m_itemCount = index;
    m_idf.Close();
    return index;
}

int CANNON_WORLD::LoadSkills()
{
    int index = 0;
    if (!m_idf.Open(g_aResourceWorlds_6))
        return 0;
    m_skillCount = 0;
    while (1)
    {
        const char *name = m_idf.GetField(index, g_aName_5);
        if (!name)
            break;
        GAME_SKILL_RECORD *skill = &m_skills[index];
        SetString(skill->name, name);
        sscanf(GetField(index, g_aFilename_5), g_aS_5, skill->filename);
        sscanf(GetField(index, g_aUpgradePerPoin), g_aD_20,
               &skill->upgradePerPoint);
        sscanf(GetField(index, g_aMinValue), g_aD_21,
               &skill->minValue);
        sscanf(GetField(index, g_aMaxValue), g_aD_22,
               &skill->maxValue);
        sscanf(GetField(index, g_aText_1), g_aS_6, skill->text);
        ++index;
        ++m_skillCount;
    }
    m_skillCount = index;
    m_idf.Close();
    return index;
}

int CANNON_WORLD::LoadIslands()
{
    int index = 0;
    if (!m_idf.Open(g_aResourceWorlds_7))
        return 0;
    m_islandCount = 0;
    while (1)
    {
        const char *name = m_idf.GetField(index, g_aName_6);
        if (!name)
            break;
        GAME_ISLAND_RECORD *island = &m_islands[index];
        SetString(island->name, name);
        SetString(island->className, GetField(index, g_aClass_2));
        sscanf(GetField(index, g_aMapCell), g_aD_23, &island->mapCell);
        sscanf(GetField(index, g_aType_0), g_aDDD_1,
               &island->type[0], &island->type[1], &island->type[2]);
        SetString(island->tradeName, GetField(index, g_aTradeName));
        SetString(island->town, GetField(index, g_aTown));
        sscanf(GetField(index, g_aNation), g_aD_24, &island->nation);
        if (island->type[0] <= 0)
            island->type[0] = 5;
        if (island->type[1] <= 0)
            island->type[1] = 5;
        ++index;
        ++m_islandCount;
    }
    m_islandCount = index;
    m_idf.Close();
    return index;
}

int CANNON_WORLD::FindSkill(const char * name)
{
    if (!name)
        return -1;
    for (int i = 0; i < m_skillCount; ++i)
    {
        if (!_strcmpi(m_skills[i].name, name))
            return i;
    }
    return -1;
}

void CANNON_WORLD::LoadAll()
{
    if (LoadShips() <= 0)
        OutputDebugStringA(g_OutputString);
    if (LoadCannons() <= 0)
        OutputDebugStringA(g_aErrorCheckCann);
    if (LoadNations() <= 0)
        OutputDebugStringA(g_aErrorCheckNati);
    if (LoadOfficers() <= 0)
        OutputDebugStringA(g_aErrorCheckOffi);
    if (LoadItems() <= 0)
        OutputDebugStringA(g_aErrorCheckItem);
    if (LoadSkills() <= 0)
        OutputDebugStringA(g_aErrorCheckSkil);
    if (LoadIslands() <= 0)
        OutputDebugStringA(g_aErrorCheckIsla);
}


