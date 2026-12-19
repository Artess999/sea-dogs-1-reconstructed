#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "RANSACK.h"
#include "RANSACK_idf.h"
#include "RANSACK_data.h"

// Unnamed "%f" format strings in the reference .data segment.
static char s_fmtFloat_100187AC[3] = "%f";
static char s_fmtFloat_100187BC[3] = "%f";
static char s_fmtFloat_100188D0[3] = "%f";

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

RansackWorld::RansackWorld()
{
    m_nationCount = 0;
    m_cannonCount = 0;
    unk_25B24 = 0;
    m_maxShipClass = 0;
    m_shipCount = 0;
    unk_2AB34 = 0;
}

RansackWorld::~RansackWorld()
{
}

int RansackWorld::LoadShips()
{
    m_maxShipClass = -1;
    if (!m_idf.Open(aResourceWorlds_1))
        return 0;
    m_shipCount = 0;
    memset(m_ships, 0, sizeof(m_ships));
    while (1)
    {
        RANSACK_SHIP_RECORD * r = &m_ships[m_shipCount];
        if (!m_idf.GetField(m_shipCount, String1))
            break;
        sscanf(GetField(m_shipCount, aClass_1), aD_32, &r->shipClass);
        sscanf(GetField(m_shipCount, aName_1), aD_33, &r->name);
        SetString(r->type, m_idf.GetField(m_shipCount, aType_3));
        sscanf(GetField(m_shipCount, aCapacity), aD_34, &r->capacity);
        sscanf(GetField(m_shipCount, aMaxcrew), aD_35, &r->maxCrew);
        sscanf(GetField(m_shipCount, aMincrew), aD_36, &r->minCrew);
        sscanf(GetField(m_shipCount, aLength), aD_37, &r->length);
        sscanf(GetField(m_shipCount, aSpeedrate), s_fmtFloat_100187AC,
               &r->speedRate);
        sscanf(GetField(m_shipCount, aTurnrate), s_fmtFloat_100187BC,
               &r->turnRate);
        sscanf(GetField(m_shipCount, aHitpoint), aD_38, &r->hitPoint);
        sscanf(GetField(m_shipCount, aDraft), aDD_3,
               &r->draft[0], &r->draft[1]);
        sscanf(GetField(m_shipCount, aDamagemin), aD_39, &r->damageMin);
        sscanf(GetField(m_shipCount, aCannonback), aDDD_10,
               &r->cannonBack[0], &r->cannonBack[1], &r->cannonBack[2]);
        sscanf(GetField(m_shipCount, aCannonforward), aD_40,
               &r->cannonForward);
        sscanf(GetField(m_shipCount, aCannonstotal), aD_41, &r->cannonsTotal);
        sscanf(GetField(m_shipCount, aBuyprice), aD_42, &r->buyPrice);
        sscanf(GetField(m_shipCount, aSellprice), aD_43, &r->sellPrice);
        sscanf(GetField(m_shipCount, aWeaponType), aD_44, &r->weaponType);
        sscanf(GetField(m_shipCount, aDeckcannons), aDDD_11,
               &r->deckCannons[0], &r->deckCannons[1], &r->deckCannons[2]);
        SetString(r->filename, m_idf.GetField(m_shipCount, aFilename_0));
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

int RansackWorld::LoadCannons()
{
    if (!m_idf.Open(aResourceWorlds_2))
        return 0;
    m_cannonCount = 0;
    while (1)
    {
        RANSACK_WEAPON_RECORD * r = &m_cannons[m_cannonCount];
        const char * name = m_idf.GetField(m_cannonCount, aName_2);
        if (!name)
        {
            m_idf.Close();
            return m_cannonCount;
        }
        strcpy(r->name, name);
        SetString(r->filename, GetField(m_cannonCount, aFilename_1));
        sscanf(GetField(m_cannonCount, aFirerange), aD_45, &r->fireRange);
        sscanf(GetField(m_cannonCount, aDamage), s_fmtFloat_100188D0,
               &r->damage);
        sscanf(GetField(m_cannonCount, aReloadtime), aD_46, &r->reloadTime);
        sscanf(GetField(m_cannonCount, aWeight_0), aD_47, &r->weight);
        sscanf(GetField(m_cannonCount, aPrice_0), aD_48, &r->price);
        sscanf(GetField(m_cannonCount, aParams_0), aDDDDD_1,
               &r->params[0], &r->params[1], &r->params[2],
               &r->params[3], &r->params[4]);
        SetString(r->filename, m_idf.GetField(m_cannonCount, aFilename_2));
        ++m_cannonCount;
    }
}

int RansackWorld::LoadNations()
{
    if (!m_idf.Open(aResourceWorlds_3))
        return 0;
    m_nationCount = 0;
    while (1)
    {
        RANSACK_NATION_RECORD * r = &m_nations[m_nationCount];
        const char * name = m_idf.GetField(m_nationCount, aName_3);
        if (!name || !strlen(name))
        {
            m_idf.Close();
            return m_nationCount;
        }
        SetString(r->name, name);
        SetString(r->filename, m_idf.GetField(m_nationCount, aFilename_3));
        SetString(r->text, m_idf.GetField(m_nationCount, aText));
        SetString(r->music, m_idf.GetField(m_nationCount, aMusic));
        ++m_nationCount;
    }
}

int RansackWorld::LoadOfficers()
{
    if (!m_idf.Open(aResourceWorlds_4))
        return 0;
    m_officerCount = 0;
    while (1)
    {
        RANSACK_OFFICER_RECORD * r = &m_officers[m_officerCount];
        memset(r, 0, sizeof(*r));
        const char * name = m_idf.GetField(m_officerCount, aName_4);
        if (!name)
            break;
        SetString(r->name, name);
        sscanf(GetField(m_officerCount, aClass_2), aD_49, &r->officerClass);
        sscanf(GetField(m_officerCount, aShipclass), aD_50, &r->shipClass);
        sscanf(GetField(m_officerCount, aGradation), aD_51, &r->gradation);
        sscanf(GetField(m_officerCount, aMin), aD_52, &r->minValue);
        sscanf(GetField(m_officerCount, aMax), aD_58, &r->maxValue);
        sscanf(GetField(m_officerCount, aSalary), aD_59, &r->salary);
        SetString(r->text, m_idf.GetField(m_officerCount, aText_0));
        SetString(r->noExitsText, m_idf.GetField(m_officerCount, aNoExitsText));
        sscanf(GetField(m_officerCount, aFilename_4), aS_7, r->filename);
        ++m_officerCount;
    }
    m_idf.Close();
    return m_officerCount;
}

int RansackWorld::LoadItems()
{
    memset(m_items, 0, sizeof(m_items));
    if (!m_idf.Open(aResourceWorlds_5))
        return 0;
    m_itemCount = 0;
    int index = 0;
    while (1)
    {
        const char * name = m_idf.GetField(index, aName_5);
        if (!name)
            break;
        RANSACK_ITEM_RECORD * item = &m_items[index];
        SetString(item->name, name);
        sscanf(GetField(index, aFilename_5), aS_8, item->filename);
        sscanf(GetField(index, aDescription), aS_9, item->description);
        ++index;
        ++m_itemCount;
    }
    m_itemCount = index;
    m_idf.Close();
    return index;
}

int RansackWorld::LoadSkills()
{
    if (!m_idf.Open(aResourceWorlds_6))
        return 0;
    m_skillCount = 0;
    int index = 0;
    while (1)
    {
        const char * name = m_idf.GetField(index, aName_6);
        if (!name)
            break;
        RANSACK_SKILL_RECORD * skill = &m_skills[index];
        SetString(skill->name, name);
        sscanf(GetField(index, aFilename_6), aS_10, skill->filename);
        sscanf(GetField(index, aUpgradePerPoin), aD_53,
               &skill->upgradePerPoint);
        sscanf(GetField(index, aMinValue), aD_54, &skill->minValue);
        sscanf(GetField(index, aMaxValue), aD_55, &skill->maxValue);
        sscanf(GetField(index, aText_1), aS_11, skill->text);
        ++index;
        ++m_skillCount;
    }
    m_skillCount = index;
    m_idf.Close();
    return index;
}

int RansackWorld::LoadIslands()
{
    if (!m_idf.Open(aResourceWorlds_7))
        return 0;
    m_islandCount = 0;
    int index = 0;
    while (1)
    {
        const char * name = m_idf.GetField(index, aName_7);
        if (!name)
            break;
        RANSACK_ISLAND_RECORD * island = &m_islands[index];
        SetString(island->name, name);
        SetString(island->className, GetField(index, aClass_3));
        sscanf(GetField(index, aMapCell), aD_56, &island->mapCell);
        sscanf(GetField(index, aType_4), aDDD_12,
               &island->type[0], &island->type[1], &island->type[2]);
        SetString(island->tradeName, GetField(index, aTradeName));
        SetString(island->town, GetField(index, aTown));
        sscanf(GetField(index, aNation), aD_57, &island->nation);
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

int RansackWorld::FindShip(const char * filename)
{
    if (!filename)
        return -1;
    if (m_shipCount <= 0)
        return -1;
    for (int i = 0; i < m_shipCount; ++i)
    {
        if (!_strcmpi(m_ships[i].filename, filename))
            return i;
    }
    return -1;
}

void RansackWorld::CheckAll()
{
    if (LoadShips() <= 0)
        OutputDebugStringA(aErrorCheckShip);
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

int __fastcall RansackFindShipIndex(const void * shipObject)
{
    if (!shipObject)
        return -1;
    if (dword_1001A894->m_shipCount <= 0)
        return -1;
    const RANSACK_SHIP_MODEL_REF * ship =
        reinterpret_cast<const RANSACK_SHIP_MODEL_REF *>(shipObject);
    for (int i = 0; i < dword_1001A894->m_shipCount; ++i)
    {
        if (!_strcmpi(dword_1001A894->m_ships[i].filename, ship->filename))
            return i;
    }
    return -1;
}
