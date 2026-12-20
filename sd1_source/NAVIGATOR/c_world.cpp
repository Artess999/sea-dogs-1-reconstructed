#include <windows.h>
#include "game_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "NAVIGATOR.h"
#include "NAVIGATOR_data.h"

inline const char *NAVIGATOR_WORLD::GetField(int index, const char *name)
{
    strcpy(m_default, a0);
    const char *value = m_idf.GetField(index, name);
    if (!value)
        return m_default;
    return value;
}

static __inline void SetString(char *dst, const char *src)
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
    unk_25B24 = 0;
    m_maxShipClass = 0;
    m_shipCount = 0;
    unk_2AB34 = 0;
}

NAVIGATOR_WORLD::~NAVIGATOR_WORLD()
{
}

int NAVIGATOR_WORLD::LoadShips()
{
    m_maxShipClass = -1;
    if (!m_idf.Open(aResourceWorlds_2))
        return 0;
    m_shipCount = 0;
    memset(m_ships, 0, sizeof(m_ships));
    while (1)
    {
        GAME_SHIP_RECORD *record = &m_ships[m_shipCount];
        if (!m_idf.GetField(m_shipCount, aClass))
            break;
        sscanf(GetField(m_shipCount, aClass_0), aD_3, &record->shipClass);
        sscanf(GetField(m_shipCount, aName), aD_4, &record->name);
        SetString(record->type, m_idf.GetField(m_shipCount, aType));
        sscanf(GetField(m_shipCount, aCapacity), aD_5, &record->capacity);
        sscanf(GetField(m_shipCount, aMaxcrew), aD_6, &record->maxCrew);
        sscanf(GetField(m_shipCount, aMincrew), aD_7, &record->minCrew);
        sscanf(GetField(m_shipCount, aLength), aD_8, &record->length);
        sscanf(GetField(m_shipCount, aSpeedrate), g_formatSpeedRate, &record->speedRate);
        sscanf(GetField(m_shipCount, aTurnrate), g_formatTurnRate, &record->turnRate);
        sscanf(GetField(m_shipCount, aHitpoint), aD_9, &record->hitPoint);
        sscanf(GetField(m_shipCount, aDraft), aDD_0, &record->draft[0], &record->draft[1]);
        sscanf(GetField(m_shipCount, aDamagemin), aD_10, &record->damageMin);
        sscanf(GetField(m_shipCount, aCannonback), aDDD, &record->cannonBack[0], &record->cannonBack[1],
               &record->cannonBack[2]);
        sscanf(GetField(m_shipCount, aCannonforward), aD_11, &record->cannonForward);
        sscanf(GetField(m_shipCount, aCannonstotal), aD_12, &record->cannonsTotal);
        sscanf(GetField(m_shipCount, aBuyprice), aD_13, &record->buyPrice);
        sscanf(GetField(m_shipCount, aSellprice), aD_14, &record->sellPrice);
        sscanf(GetField(m_shipCount, aWeaponType), aD_15, &record->weaponType);
        sscanf(GetField(m_shipCount, aDeckcannons), aDDD_0, &record->deckCannons[0], &record->deckCannons[1],
               &record->deckCannons[2]);
        SetString(record->filename, m_idf.GetField(m_shipCount, aFilename));
        for (int i = 0; i < 3; ++i)
        {
            if (record->deckCannons[i])
                ++record->deckCannonCount;
        }
        if (record->shipClass > m_maxShipClass)
            m_maxShipClass = record->shipClass;
        ++m_shipCount;
    }
    m_idf.Close();
    return m_shipCount;
}

int NAVIGATOR_WORLD::LoadCannons()
{
    if (!m_idf.Open(aResourceWorlds_3))
        return 0;
    m_cannonCount = 0;
    while (1)
    {
        GAME_CANNON_RECORD *record = &m_cannons[m_cannonCount];
        const char *name = m_idf.GetField(m_cannonCount, aName_0);
        if (!name)
            break;
        SetString(record->name, name);
        SetString(record->filename, GetField(m_cannonCount, aFilename_0));
        sscanf(GetField(m_cannonCount, aFirerange), aD_16, &record->fireRange);
        sscanf(GetField(m_cannonCount, aDamage), g_formatCannonDamage, &record->damage);
        sscanf(GetField(m_cannonCount, aReloadtime), aD_17, &record->reloadTime);
        sscanf(GetField(m_cannonCount, aWeight), aD_18, &record->weight);
        sscanf(GetField(m_cannonCount, aPrice), aD_19, &record->price);
        sscanf(GetField(m_cannonCount, aParams), aDDDDD, &record->params[0], &record->params[1], &record->params[2],
               &record->params[3], &record->params[4]);
        SetString(record->filename, m_idf.GetField(m_cannonCount, aFilename_1));
        ++m_cannonCount;
    }
    m_idf.Close();
    return m_cannonCount;
}

int NAVIGATOR_WORLD::LoadNations()
{
    if (!m_idf.Open(aResourceWorlds_4))
        return 0;
    m_nationCount = 0;
    while (1)
    {
        GAME_NATION_RECORD *record = &m_nations[m_nationCount];
        const char *name = m_idf.GetField(m_nationCount, aName_1);
        if (!name || !strlen(name))
            break;
        SetString(record->name, name);
        SetString(record->filename, m_idf.GetField(m_nationCount, aFilename_2));
        SetString(record->text, m_idf.GetField(m_nationCount, aText));
        SetString(record->music, m_idf.GetField(m_nationCount, aMusic_0));
        ++m_nationCount;
    }
    m_idf.Close();
    return m_nationCount;
}

int NAVIGATOR_WORLD::LoadOfficers()
{
    if (!m_idf.Open(aResourceWorlds_5))
        return 0;
    m_officerCount = 0;
    while (1)
    {
        GAME_OFFICER_RECORD *record = &m_officers[m_officerCount];
        memset(record, 0, sizeof(*record));
        const char *name = m_idf.GetField(m_officerCount, aName_2);
        if (!name)
            break;
        SetString(record->name, name);
        sscanf(GetField(m_officerCount, aClass_1), aD_20, &record->officerClass);
        sscanf(GetField(m_officerCount, aShipclass), aD_21, &record->shipClass);
        sscanf(GetField(m_officerCount, aGradation), aD_22, &record->gradation);
        sscanf(GetField(m_officerCount, aMin), aD_23, &record->minValue);
        sscanf(GetField(m_officerCount, aMax), aD_29, &record->maxValue);
        sscanf(GetField(m_officerCount, aSalary), aD_30, &record->salary);
        SetString(record->text, m_idf.GetField(m_officerCount, aText_0));
        SetString(record->noExitsText, m_idf.GetField(m_officerCount, aNoExitsText));
        sscanf(GetField(m_officerCount, aFilename_3), aS, record->filename);
        ++m_officerCount;
    }
    m_idf.Close();
    return m_officerCount;
}

int NAVIGATOR_WORLD::LoadItems()
{
    int index = 0;
    memset(m_items, 0, sizeof(m_items));
    if (!m_idf.Open(aResourceWorlds_6))
        return 0;
    m_itemCount = 0;
    while (1)
    {
        const char *name = m_idf.GetField(index, aName_3);
        if (!name)
            break;
        GAME_ITEM_RECORD *item = &m_items[index];
        SetString(item->name, name);
        const char *filename = GetField(index, aFilename_4);
        if (filename)
            sscanf(filename, aS_0, item->filename);
        const char *description = GetField(index, aDescription);
        if (description)
            sscanf(description, aS_1, item->description);
        ++index;
        ++m_itemCount;
    }
    m_itemCount = index;
    m_idf.Close();
    return index;
}

int NAVIGATOR_WORLD::LoadSkills()
{
    int index = 0;
    if (!m_idf.Open(aResourceWorlds_7))
        return 0;
    m_skillCount = 0;
    while (1)
    {
        const char *name = m_idf.GetField(index, aName_4);
        if (!name)
            break;
        GAME_SKILL_RECORD *skill = &m_skills[index];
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
    m_idf.Close();
    return index;
}

int NAVIGATOR_WORLD::LoadIslands()
{
    int index = 0;
    if (!m_idf.Open(aResourceWorlds_8))
        return 0;
    m_islandCount = 0;
    while (1)
    {
        const char *name = m_idf.GetField(index, aName_5);
        if (!name)
            break;
        GAME_ISLAND_RECORD *island = &m_islands[index];
        SetString(island->name, name);
        SetString(island->className, GetField(index, aClass_2));
        sscanf(GetField(index, aMapCell), aD_27, &island->mapCell);
        sscanf(GetField(index, aType_0), aDDD_1, &island->type[0], &island->type[1], &island->type[2]);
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
    m_idf.Close();
    return index;
}

int NAVIGATOR_WORLD::RandomShip(int shipClass, int selectAny)
{
    int indices[128];
    int count = 0;
    if (selectAny)
    {
        for (int i = 0; i < m_shipCount; ++i)
        {
            if (m_ships[i].name & 2)
                indices[count++] = i;
        }
    }
    else
    {
        for (int j = 0; j < m_shipCount; ++j)
        {
            if (m_ships[j].shipClass == shipClass && (m_ships[j].name & 1))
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
