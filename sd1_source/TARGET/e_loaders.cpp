#include <windows.h>
#include "game_data.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "TARGET.h"

static void __fastcall SetString(char *dst, const char *src)
{
    if (dst)
    {
        if (src)
            strcpy(dst, src);
        else
            *dst = 0;
    }
}

TARGET_DATA::TARGET_DATA()
{
    m_nationCount = 0;
    m_cannonCount = 0;
    unk_25B24 = 0;
    m_maxShipClass = 0;
    m_shipCount = 0;
    unk_2AB34 = 0;
}

TARGET_DATA::~TARGET_DATA()
{
}

int TARGET_DATA::LoadShips()
{
    m_maxShipClass = -1;

    if (!m_idf.Open(aResourceWorlds))
        return 0;

    m_shipCount = 0;
    memset(m_ships, 0, sizeof(m_ships));

    while (1)
    {
        TARGET_SHIP *ship = &m_ships[m_shipCount];

        if (!m_idf.FindField(m_shipCount, String1))
            break;

        sscanf(GetField(m_shipCount, aClass_0), aD, &ship->m_class);
        sscanf(GetField(m_shipCount, aName), aD_0, &ship->m_nameId);
        SetString(ship->m_name, m_idf.FindField(m_shipCount, aType));
        sscanf(GetField(m_shipCount, aCapacity), aD_1, &ship->m_capacity);
        sscanf(GetField(m_shipCount, aMaxcrew), aD_2, &ship->m_maxcrew);
        sscanf(GetField(m_shipCount, aMincrew), aD_3, &ship->m_mincrew);
        sscanf(GetField(m_shipCount, aLength), aD_4, &ship->m_length);
        sscanf(GetField(m_shipCount, aSpeedrate), g_fmtF1, &ship->m_speedrate);
        sscanf(GetField(m_shipCount, aTurnrate), g_fmtF2, &ship->m_turnrate);
        sscanf(GetField(m_shipCount, aHitpoint), aD_5, &ship->m_hitpoint);
        sscanf(GetField(m_shipCount, aDraft), aDD, &ship->m_draft[0], &ship->m_draft[1]);
        sscanf(GetField(m_shipCount, aDamagemin), aD_6, &ship->m_damagemin);
        sscanf(GetField(m_shipCount, aCannonback), aDDD, &ship->m_cannonback[0], &ship->m_cannonback[1],
               &ship->m_cannonback[2]);
        sscanf(GetField(m_shipCount, aCannonforward), aD_7, &ship->m_cannonforward);
        sscanf(GetField(m_shipCount, aCannonstotal), aD_8, &ship->m_cannonstotal);
        sscanf(GetField(m_shipCount, aBuyprice), aD_9, &ship->m_buyprice);
        sscanf(GetField(m_shipCount, aSellprice), aD_10, &ship->m_sellprice);
        sscanf(GetField(m_shipCount, aWeaponType), aD_11, &ship->m_weaponType);
        sscanf(GetField(m_shipCount, aDeckcannons), aDDD_0, &ship->m_deckcannons[0], &ship->m_deckcannons[1],
               &ship->m_deckcannons[2]);
        SetString(ship->m_filename, m_idf.FindField(m_shipCount, aFilename));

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

int TARGET_DATA::LoadCannons()
{
    if (!m_idf.Open(aResourceWorlds_0))
        return 0;

    m_cannonCount = 0;

    while (1)
    {
        GAME_CANNON *cannon = &m_cannons[m_cannonCount];

        const char *name = m_idf.FindField(m_cannonCount, aName_0);
        if (!name)
            break;

        SetString(cannon->m_name, name);
        SetString(cannon->m_filename, GetField(m_cannonCount, aFilename_0));
        sscanf(GetField(m_cannonCount, aFirerange), aD_12, &cannon->m_firerange);
        sscanf(GetField(m_cannonCount, aDamage), g_fmtF3, &cannon->m_damage);
        sscanf(GetField(m_cannonCount, aReloadtime), aD_13, &cannon->m_reloadtime);
        sscanf(GetField(m_cannonCount, aWeight), aD_14, &cannon->m_weight);
        sscanf(GetField(m_cannonCount, aPrice), aD_15, &cannon->m_price);
        sscanf(GetField(m_cannonCount, aParams), aDDDDD, &cannon->m_params[0], &cannon->m_params[1],
               &cannon->m_params[2], &cannon->m_params[3], &cannon->m_params[4]);
        SetString(cannon->m_filename, m_idf.FindField(m_cannonCount, aFilename_1));
        ++m_cannonCount;
    }

    m_idf.Close();
    return m_cannonCount;
}

int TARGET_DATA::LoadNations()
{
    if (!m_idf.Open(aResourceWorlds_1))
        return 0;

    m_nationCount = 0;

    while (1)
    {
        GAME_NATION *nation = &m_nations[m_nationCount];
        const char *name = m_idf.FindField(m_nationCount, aName_1);
        if (!name || !strlen(name))
            break;

        SetString(nation->m_name, name);
        SetString(nation->m_filename, m_idf.FindField(m_nationCount, aFilename_2));
        SetString(nation->m_text, m_idf.FindField(m_nationCount, aText));
        SetString(nation->m_music, m_idf.FindField(m_nationCount, aMusic));
        ++m_nationCount;
    }

    m_idf.Close();
    return m_nationCount;
}

int TARGET_DATA::LoadOfficers()
{
    if (!m_idf.Open(aResourceWorlds_2))
        return 0;

    m_officerCount = 0;

    while (1)
    {
        GAME_OFFICER *officer = &m_officers[m_officerCount];

        memset(officer, 0, sizeof(GAME_OFFICER));

        const char *name = m_idf.FindField(m_officerCount, aName_2);
        if (!name)
            break;

        SetString(officer->m_name, name);
        sscanf(GetField(m_officerCount, aClass_1), aD_16, &officer->m_class);
        sscanf(GetField(m_officerCount, aShipclass), aD_17, &officer->m_shipclass);
        sscanf(GetField(m_officerCount, aGradation), aD_18, &officer->m_gradation);
        sscanf(GetField(m_officerCount, aMin), aD_19, &officer->m_min);
        sscanf(GetField(m_officerCount, aMax), aD_20, &officer->m_max);
        sscanf(GetField(m_officerCount, aSalary), aD_26, &officer->m_salary);
        SetString(officer->m_text, m_idf.FindField(m_officerCount, aText_0));
        SetString(officer->m_noExitsText, m_idf.FindField(m_officerCount, aNoExitsText));
        sscanf(GetField(m_officerCount, aFilename_3), aS, officer->m_filename);
        ++m_officerCount;
    }

    m_idf.Close();
    return m_officerCount;
}

int TARGET_DATA::LoadItems()
{
    int itemIndex = 0;
    memset(m_items, 0, sizeof(m_items));

    if (!m_idf.Open(aResourceWorlds_3))
        return 0;

    m_itemCount = 0;

    while (1)
    {
        const char *name = m_idf.FindField(itemIndex, aName_3);
        if (!name)
            break;

        GAME_ITEM *item = &m_items[itemIndex];
        SetString(item->m_name, name);

        const char *filename = GetField(itemIndex, aFilename_4);
        if (filename)
            sscanf(filename, aS_0, item->m_filename);

        const char *description = GetField(itemIndex, aDescription);
        if (description)
            sscanf(description, aS_1, item->m_description);

        ++itemIndex;
        ++m_itemCount;
    }

    m_itemCount = itemIndex;
    m_idf.Close();
    return itemIndex;
}

int TARGET_DATA::LoadSkills()
{
    int skillIndex = 0;

    if (!m_idf.Open(aResourceWorlds_4))
        return 0;

    m_skillCount = 0;

    while (1)
    {
        const char *name = m_idf.FindField(skillIndex, aName_4);
        if (!name)
            break;

        GAME_SKILL *skill = &m_skills[skillIndex];
        SetString(skill->m_name, name);
        sscanf(GetField(skillIndex, aFilename_5), aS_2, skill->m_filename);
        sscanf(GetField(skillIndex, aUpgradePerPoin), aD_21, &skill->m_upgradePerPoint);
        sscanf(GetField(skillIndex, aMinValue), aD_22, &skill->m_minValue);
        sscanf(GetField(skillIndex, aMaxValue), aD_23, &skill->m_maxValue);
        sscanf(GetField(skillIndex, aText_1), aS_3, skill->m_text);
        ++skillIndex;
        ++m_skillCount;
    }

    m_skillCount = skillIndex;
    m_idf.Close();
    return skillIndex;
}

int TARGET_DATA::LoadIslands()
{
    int islandIndex = 0;

    if (!m_idf.Open(aResourceWorlds_5))
        return 0;

    m_islandCount = 0;

    while (1)
    {
        const char *name = m_idf.FindField(islandIndex, aName_5);
        if (!name)
            break;

        GAME_ISLAND_VIEW *island = &m_islands[islandIndex];
        SetString(island->m_40, name);
        SetString(island->m_00, GetField(islandIndex, aClass_2));
        sscanf(GetField(islandIndex, aMapCell), aD_24, &island->m_mapCell);
        sscanf(GetField(islandIndex, aType_0), aDDD_1, &island->m_type[0], &island->m_type[1], &island->m_type[2]);
        SetString(island->m_C0, GetField(islandIndex, aTradeName));
        SetString(island->m_80, GetField(islandIndex, aTown));
        sscanf(GetField(islandIndex, aNation), aD_25, &island->m_nation);

        if (island->m_type[0] <= 0)
            island->m_type[0] = 5;
        if (island->m_type[1] <= 0)
            island->m_type[1] = 5;

        ++islandIndex;
        ++m_islandCount;
    }

    m_islandCount = islandIndex;
    m_idf.Close();
    return islandIndex;
}

void TARGET_DATA::CheckAll()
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

int TARGET_DATA::FindShipClass(const char *name)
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

int TARGET_DATA::FindIsland(const char *name)
{
    if (!name)
        return -1;
    for (int islandIndex = 0; islandIndex < m_islandCount; ++islandIndex)
    {
        if (_strcmpi(m_islands[islandIndex].m_40, name) == 0)
            return islandIndex;
    }
    return -1;
}
