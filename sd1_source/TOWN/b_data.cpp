#include <windows.h>
#include "game_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TOWN.h"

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

TWN_DATA::TWN_DATA()
{
    m_nationCount = 0;
    m_cannonCount = 0;
    unk_25B24 = 0;
    m_maxShipClass = 0;
    m_shipCount = 0;
    unk_2AB34 = 0;
}

TWN_DATA::~TWN_DATA()
{
}

int TWN_DATA::LoadShips()
{
    m_maxShipClass = -1;
    if (!m_idf.Open(aResourceWorlds))
        return 0;
    m_shipCount = 0;
    memset(m_ships, 0, sizeof(m_ships));
    while (1)
    {
        GAME_SHIP_RECORD * r = &m_ships[m_shipCount];
        if (!m_idf.GetField(m_shipCount, aClass))
            break;
        sscanf(GetField(m_shipCount, aClass_0), aD_26, &r->shipClass);
        sscanf(GetField(m_shipCount, aName), aD_27, &r->name);
        SetString(r->type, m_idf.GetField(m_shipCount, aType_1));
        sscanf(GetField(m_shipCount, aCapacity), aD_28, &r->capacity);
        sscanf(GetField(m_shipCount, aMaxcrew), aD_29, &r->maxCrew);
        sscanf(GetField(m_shipCount, aMincrew), aD_30, &r->minCrew);
        sscanf(GetField(m_shipCount, aLength), aD_31, &r->length);
        sscanf(GetField(m_shipCount, aSpeedrate), g_fmtFloat1,
               &r->speedRate);
        sscanf(GetField(m_shipCount, aTurnrate), g_fmtFloat2,
               &r->turnRate);
        sscanf(GetField(m_shipCount, aHitpoint), aD_32, &r->hitPoint);
        sscanf(GetField(m_shipCount, aDraft), aDD_3,
               &r->draft[0], &r->draft[1]);
        sscanf(GetField(m_shipCount, aDamagemin), aD_33, &r->damageMin);
        sscanf(GetField(m_shipCount, aCannonback), aDDD_10,
               &r->cannonBack[0], &r->cannonBack[1], &r->cannonBack[2]);
        sscanf(GetField(m_shipCount, aCannonforward), aD_34,
               &r->cannonForward);
        sscanf(GetField(m_shipCount, aCannonstotal), aD_35, &r->cannonsTotal);
        sscanf(GetField(m_shipCount, aBuyprice), aD_36, &r->buyPrice);
        sscanf(GetField(m_shipCount, aSellprice), aD_37, &r->sellPrice);
        sscanf(GetField(m_shipCount, aWeaponType), aD_38, &r->weaponType);
        sscanf(GetField(m_shipCount, aDeckcannons), aDDD_11,
               &r->deckCannons[0], &r->deckCannons[1], &r->deckCannons[2]);
        SetString(r->filename, m_idf.GetField(m_shipCount, aFilename));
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

int TWN_DATA::LoadCannons()
{
    if (!m_idf.Open(aResourceWorlds_0))
        return 0;
    m_cannonCount = 0;
    while (1)
    {
        GAME_CANNON_RECORD * r = &m_cannons[m_cannonCount];
        const char * name = m_idf.GetField(m_cannonCount, aName_0);
        if (!name)
        {
            m_idf.Close();
            return m_cannonCount;
        }
        strcpy(r->name, name);
        SetString(r->filename, GetField(m_cannonCount, aFilename_0));
        sscanf(GetField(m_cannonCount, aFirerange), aD_39, &r->fireRange);
        sscanf(GetField(m_cannonCount, aDamage), g_fmtFloat3,
               &r->damage);
        sscanf(GetField(m_cannonCount, aReloadtime), aD_40, &r->reloadTime);
        sscanf(GetField(m_cannonCount, aWeight), aD_41, &r->weight);
        sscanf(GetField(m_cannonCount, aPrice), aD_42, &r->price);
        sscanf(GetField(m_cannonCount, aParams), aDDDDD_0,
               &r->params[0], &r->params[1], &r->params[2],
               &r->params[3], &r->params[4]);
        SetString(r->filename, m_idf.GetField(m_cannonCount, aFilename_1));
        ++m_cannonCount;
    }
}

int TWN_DATA::LoadNations()
{
    if (!m_idf.Open(aResourceWorlds_1))
        return 0;
    m_nationCount = 0;
    while (1)
    {
        GAME_NATION_RECORD * r = &m_nations[m_nationCount];
        const char * name = m_idf.GetField(m_nationCount, aName_1);
        if (!name || !strlen(name))
        {
            m_idf.Close();
            return m_nationCount;
        }
        SetString(r->name, name);
        SetString(r->filename, m_idf.GetField(m_nationCount, aFilename_2));
        SetString(r->text, m_idf.GetField(m_nationCount, aText));
        SetString(r->music, m_idf.GetField(m_nationCount, aMusic));
        ++m_nationCount;
    }
}

int TWN_DATA::LoadOfficers()
{
    if (!m_idf.Open(aResourceWorlds_2))
        return 0;
    m_officerCount = 0;
    while (1)
    {
        GAME_OFFICER_RECORD * r = &m_officers[m_officerCount];
        memset(r, 0, sizeof(*r));
        const char * name = m_idf.GetField(m_officerCount, aName_2);
        if (!name)
            break;
        SetString(r->name, name);
        sscanf(GetField(m_officerCount, aClass_1), aD_43, &r->officerClass);
        sscanf(GetField(m_officerCount, aShipclass), aD_44, &r->shipClass);
        sscanf(GetField(m_officerCount, aGradation), aD_45, &r->gradation);
        sscanf(GetField(m_officerCount, aMin), aD_46, &r->minValue);
        sscanf(GetField(m_officerCount, aMax), aD_47, &r->maxValue);
        sscanf(GetField(m_officerCount, aSalary), aD_53, &r->salary);
        SetString(r->text, m_idf.GetField(m_officerCount, aText_0));
        SetString(r->noExitsText, m_idf.GetField(m_officerCount, aNoExitsText));
        sscanf(GetField(m_officerCount, aFilename_3), aS_9, r->filename);
        ++m_officerCount;
    }
    m_idf.Close();
    return m_officerCount;
}

int TWN_DATA::LoadItems()
{
    memset(m_items, 0, sizeof(m_items));
    if (!m_idf.Open(aResourceWorlds_3))
        return 0;
    m_itemCount = 0;
    int index = 0;
    while (1)
    {
        const char * name = m_idf.GetField(index, aName_3);
        if (!name)
            break;
        GAME_ITEM_RECORD * item = &m_items[index];
        SetString(item->name, name);
        sscanf(GetField(index, aFilename_4), aS_10, item->filename);
        sscanf(GetField(index, aDescription), aS_11, item->description);
        ++index;
        ++m_itemCount;
    }
    m_itemCount = index;
    m_idf.Close();
    return index;
}

int TWN_DATA::LoadSkills()
{
    int index = 0;
    if (!m_idf.Open(aResourceWorlds_4))
        return 0;
    m_skillCount = 0;
    while (1)
    {
        const char * name = m_idf.GetField(index, aName_4);
        if (!name)
            break;
        GAME_SKILL_RECORD * skill = &m_skills[index];
        SetString(skill->name, name);
        sscanf(GetField(index, aFilename_5), aS_12, skill->filename);
        sscanf(GetField(index, aUpgradePerPoin), aD_48,
               &skill->upgradePerPoint);
        sscanf(GetField(index, aMinValue), aD_49, &skill->minValue);
        sscanf(GetField(index, aMaxValue), aD_50, &skill->maxValue);
        sscanf(GetField(index, aText_1), aS_13, skill->text);
        ++index;
        ++m_skillCount;
    }
    m_skillCount = index;
    m_idf.Close();
    return index;
}

int TWN_DATA::LoadIslands()
{
    int index = 0;
    if (!m_idf.Open(aResourceWorlds_5))
        return 0;
    m_islandCount = 0;
    while (1)
    {
        const char * name = m_idf.GetField(index, aName_5);
        if (!name)
            break;
        GAME_ISLAND_RECORD * island = &m_islands[index];
        SetString(island->name, name);
        SetString(island->className, GetField(index, aClass_2));
        sscanf(GetField(index, aMapCell), aD_51, &island->mapCell);
        sscanf(GetField(index, aType_2), aDDD_12,
               &island->type[0], &island->type[1], &island->type[2]);
        SetString(island->tradeName, GetField(index, aTradeName));
        SetString(island->town, GetField(index, aTown));
        sscanf(GetField(index, aNation), aD_52, &island->nation);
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

int TWN_DATA::FindShip(const char * filename)
{
    if (!filename)
        return -1;
    for (int i = 0; i < m_shipCount; ++i)
    {
        if (!_strcmpi(m_ships[i].filename, filename))
            return i;
    }
    return -1;
}

int TWN_DATA::FindNation(const char * name)
{
    if (!name)
        return -1;
    for (int i = 0; i < m_islandCount; ++i)
    {
        if (!_strcmpi(m_islands[i].name, name))
            return i;
    }
    return -1;
}

void TWN_DATA::CheckAll()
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

int TWN_FindShipIndex(const void * shipObject)
{
    if (!shipObject)
        return -1;
    const TOWN_SHIP_MODEL_REF * ship =
        reinterpret_cast<const TOWN_SHIP_MODEL_REF *>(shipObject);
    for (int i = 0; i < dword_1001DC78->m_shipCount; ++i)
    {
        if (!_strcmpi(dword_1001DC78->m_ships[i].filename, ship->filename))
            return i;
    }
    return -1;
}
