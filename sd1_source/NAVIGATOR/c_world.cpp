#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "NAVIGATOR.h"
#include "NAVIGATOR_data.h"

inline const char * NAVIGATOR_WORLD::GetField(int index, const char * name)
{
    strcpy(m_default, a0);
    const char * value = NAVIGATOR_IDF::GetField(index, name);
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

NAVIGATOR_WORLD::NAVIGATOR_WORLD()
{
    m_nationCount = 0;
    m_cannonCount = 0;
    m_25B24 = 0;
    m_maxShipClass = 0;
    m_shipCount = 0;
    m_2AB34 = 0;
}

NAVIGATOR_WORLD::~NAVIGATOR_WORLD()
{
}

int NAVIGATOR_WORLD::LoadShips()
{
    m_maxShipClass = -1;
    if (!Open(aResourceWorlds_2))
        return 0;
    m_shipCount = 0;
    memset(m_ships, 0, sizeof(m_ships));
    while (1)
    {
        NAV_SHIP_RECORD *r = &m_ships[m_shipCount];
        if (!NAVIGATOR_IDF::GetField(m_shipCount, aClass))
            break;
        sscanf(GetField(m_shipCount, aClass_0), aD_3, &r->shipClass);
        sscanf(GetField(m_shipCount, aName), aD_4, &r->name);
        SetString(r->type, NAVIGATOR_IDF::GetField(m_shipCount, aType));
        sscanf(GetField(m_shipCount, aCapacity), aD_5, &r->capacity);
        sscanf(GetField(m_shipCount, aMaxcrew), aD_6, &r->maxCrew);
        sscanf(GetField(m_shipCount, aMincrew), aD_7, &r->minCrew);
        sscanf(GetField(m_shipCount, aLength), aD_8, &r->length);
        sscanf(GetField(m_shipCount, aSpeedrate), g_str_10015DB8, &r->speedRate);
        sscanf(GetField(m_shipCount, aTurnrate), g_str_10015DC8, &r->turnRate);
        sscanf(GetField(m_shipCount, aHitpoint), aD_9, &r->hitPoint);
        sscanf(GetField(m_shipCount, aDraft), aDD_0, &r->draft[0], &r->draft[1]);
        sscanf(GetField(m_shipCount, aDamagemin), aD_10, &r->damageMin);
        sscanf(GetField(m_shipCount, aCannonback), aDDD,
               &r->cannonBack[0], &r->cannonBack[1], &r->cannonBack[2]);
        sscanf(GetField(m_shipCount, aCannonforward), aD_11, &r->cannonForward);
        sscanf(GetField(m_shipCount, aCannonstotal), aD_12, &r->cannonsTotal);
        sscanf(GetField(m_shipCount, aBuyprice), aD_13, &r->buyPrice);
        sscanf(GetField(m_shipCount, aSellprice), aD_14, &r->sellPrice);
        sscanf(GetField(m_shipCount, aWeaponType), aD_15, &r->weaponType);
        sscanf(GetField(m_shipCount, aDeckcannons), aDDD_0,
               &r->deckCannons[0], &r->deckCannons[1], &r->deckCannons[2]);
        SetString(r->filename, NAVIGATOR_IDF::GetField(m_shipCount, aFilename));
        for (int i = 0; i < 3; ++i)
        {
            if (r->deckCannons[i])
                ++r->deckCannonCount;
        }
        if (r->shipClass > m_maxShipClass)
            m_maxShipClass = r->shipClass;
        ++m_shipCount;
    }
    Close();
    return m_shipCount;
}

int NAVIGATOR_WORLD::LoadCannons()
{
    if (!Open(aResourceWorlds_3))
        return 0;
    m_cannonCount = 0;
    while (1)
    {
        NAV_WEAPON_RECORD *r = &m_cannons[m_cannonCount];
        const char * name = NAVIGATOR_IDF::GetField(m_cannonCount, aName_0);
        if (!name)
            break;
        SetString(r->name, name);
        SetString(r->filename, GetField(m_cannonCount, aFilename_0));
        sscanf(GetField(m_cannonCount, aFirerange), aD_16, &r->fireRange);
        sscanf(GetField(m_cannonCount, aDamage), g_str_10015EDC, &r->damage);
        sscanf(GetField(m_cannonCount, aReloadtime), aD_17, &r->reloadTime);
        sscanf(GetField(m_cannonCount, aWeight), aD_18, &r->weight);
        sscanf(GetField(m_cannonCount, aPrice), aD_19, &r->price);
        sscanf(GetField(m_cannonCount, aParams), aDDDDD,
               &r->params[0], &r->params[1], &r->params[2],
               &r->params[3], &r->params[4]);
        SetString(r->filename, NAVIGATOR_IDF::GetField(m_cannonCount, aFilename_1));
        ++m_cannonCount;
    }
    Close();
    return m_cannonCount;
}

int NAVIGATOR_WORLD::LoadNations()
{
    if (!Open(aResourceWorlds_4))
        return 0;
    m_nationCount = 0;
    while (1)
    {
        NAV_NATION_RECORD *r = &m_nations[m_nationCount];
        const char * v = NAVIGATOR_IDF::GetField(m_nationCount, aName_1);
        if (!v || !strlen(v))
            break;
        SetString(r->name, v);
        SetString(r->filename, NAVIGATOR_IDF::GetField(m_nationCount, aFilename_2));
        SetString(r->text, NAVIGATOR_IDF::GetField(m_nationCount, aText));
        SetString(r->music, NAVIGATOR_IDF::GetField(m_nationCount, aMusic_0));
        ++m_nationCount;
    }
    Close();
    return m_nationCount;
}

int NAVIGATOR_WORLD::LoadOfficers()
{
    if (!Open(aResourceWorlds_5))
        return 0;
    m_officerCount = 0;
    while (1)
    {
        NAV_OFFICER_RECORD *r = &m_officers[m_officerCount];
        memset(r, 0, sizeof(*r));
        const char * v = NAVIGATOR_IDF::GetField(m_officerCount, aName_2);
        if (!v)
            break;
        SetString(r->name, v);
        sscanf(GetField(m_officerCount, aClass_1), aD_20, &r->officerClass);
        sscanf(GetField(m_officerCount, aShipclass), aD_21, &r->shipClass);
        sscanf(GetField(m_officerCount, aGradation), aD_22, &r->gradation);
        sscanf(GetField(m_officerCount, aMin), aD_23, &r->minValue);
        sscanf(GetField(m_officerCount, aMax), aD_29, &r->maxValue);
        sscanf(GetField(m_officerCount, aSalary), aD_30, &r->salary);
        SetString(r->text, NAVIGATOR_IDF::GetField(m_officerCount, aText_0));
        SetString(r->noExitsText, NAVIGATOR_IDF::GetField(m_officerCount, aNoExitsText));
        sscanf(GetField(m_officerCount, aFilename_3), aS, r->filename);
        ++m_officerCount;
    }
    Close();
    return m_officerCount;
}

int NAVIGATOR_WORLD::LoadItems()
{
    int index = 0;
    memset(m_items, 0, sizeof(m_items));
    if (!Open(aResourceWorlds_6))
        return 0;
    m_itemCount = 0;
    while (1)
    {
        const char * name = NAVIGATOR_IDF::GetField(index, aName_3);
        if (!name)
            break;
        NAV_ITEM_RECORD * item = &m_items[index];
        SetString(item->name, name);
        const char * filename = GetField(index, aFilename_4);
        if (filename)
            sscanf(filename, aS_0, item->filename);
        const char * description = GetField(index, aDescription);
        if (description)
            sscanf(description, aS_1, item->description);
        ++index;
        ++m_itemCount;
    }
    m_itemCount = index;
    Close();
    return index;
}

int NAVIGATOR_WORLD::LoadSkills()
{
    int index = 0;
    if (!Open(aResourceWorlds_7))
        return 0;
    m_skillCount = 0;
    while (1)
    {
        const char * name = NAVIGATOR_IDF::GetField(index, aName_4);
        if (!name)
            break;
        NAV_SKILL_RECORD * skill = &m_skills[index];
        SetString(skill->name, name);
        sscanf(GetField(index, aFilename_5), aS_2, skill->filename);
        sscanf(GetField(index, aUpgradePerPoin_0), aD_24, &skill->upgradePerPoint);
        sscanf(GetField(index, aMinValue_0), aD_25, &skill->minValue);
        sscanf(GetField(index, aMaxValue_0), aD_26, &skill->maxValue);
        sscanf(GetField(index, aText_1), aS_3, skill->text);
        ++index;
        ++m_skillCount;
    }
    m_skillCount = index;
    Close();
    return index;
}

int NAVIGATOR_WORLD::LoadIslands()
{
    int index = 0;
    if (!Open(aResourceWorlds_8))
        return 0;
    m_islandCount = 0;
    while (1)
    {
        const char * name = NAVIGATOR_IDF::GetField(index, aName_5);
        if (!name)
            break;
        NAV_ISLAND_RECORD * island = &m_islands[index];
        SetString(island->name, name);
        SetString(island->className, GetField(index, aClass_2));
        sscanf(GetField(index, aMapCell), aD_27, &island->mapCell);
        sscanf(GetField(index, aType_0), aDDD_1,
               &island->type[0], &island->type[1], &island->type[2]);
        SetString(island->tradeName, GetField(index, aTradeName));
        SetString(island->town, GetField(index, aTown));
        sscanf(GetField(index, aNation), aD_28, &island->nation);
        if (island->type[0] <= 0)
            island->type[0] = 5;
        if (island->type[1] <= 0)
            island->type[1] = 5;
        ++index;
        ++m_islandCount;
    }
    m_islandCount = index;
    Close();
    return index;
}

int NAVIGATOR_WORLD::RandomShip(int a, int flag)
{
    int indices[128];
    int count = 0;
    if (flag)
    {
        if (m_shipCount <= 0)
            return -1;
        for (int i = 0; i < m_shipCount; ++i)
        {
            if (m_ships[i].name & 2)
                indices[count++] = i;
        }
    }
    else
    {
        if (m_shipCount <= 0)
            return -1;
        for (int j = 0; j < m_shipCount; ++j)
        {
            if (m_ships[j].shipClass == a && (m_ships[j].name & 1))
                indices[count++] = j;
        }
    }
    if (count > 0)
        return indices[rand() % count];
    return -1;
}

void NAVIGATOR_WORLD::LoadAll()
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
