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

    if (!m_idf.Open(g_strWorldsShipsIdf))
        return 0;

    m_shipCount = 0;
    memset(m_ships, 0, sizeof(m_ships));

    while (1)
    {
        TARGET_SHIP *ship = &m_ships[m_shipCount];

        if (!m_idf.FindField(m_shipCount, g_strFieldClass))
            break;

        sscanf(GetField(m_shipCount, g_strFieldClass_0), g_strFormatInt, &ship->m_class);
        sscanf(GetField(m_shipCount, g_strFieldName), g_strFormatInt_0, &ship->m_nameId);
        SetString(ship->m_name, m_idf.FindField(m_shipCount, g_strFieldType));
        sscanf(GetField(m_shipCount, g_strFieldCapacity), g_strFormatInt_1, &ship->m_capacity);
        sscanf(GetField(m_shipCount, g_strFieldMaxcrew), g_strFormatInt_2, &ship->m_maxcrew);
        sscanf(GetField(m_shipCount, g_strFieldMincrew), g_strFormatInt_3, &ship->m_mincrew);
        sscanf(GetField(m_shipCount, g_strFieldLength), g_strFormatInt_4, &ship->m_length);
        sscanf(GetField(m_shipCount, g_strFieldSpeedrate), g_strFormatFloat, &ship->m_speedrate);
        sscanf(GetField(m_shipCount, g_strFieldTurnrate), g_strFormatFloat_0, &ship->m_turnrate);
        sscanf(GetField(m_shipCount, g_strFieldHitpoint), g_strFormatInt_5, &ship->m_hitpoint);
        sscanf(GetField(m_shipCount, g_strFieldDraft), g_strFormatInt2, &ship->m_draft[0], &ship->m_draft[1]);
        sscanf(GetField(m_shipCount, g_strFieldDamagemin), g_strFormatInt_6, &ship->m_damagemin);
        sscanf(GetField(m_shipCount, g_strFieldCannonback), g_strFormatInt3, &ship->m_cannonback[0],
               &ship->m_cannonback[1], &ship->m_cannonback[2]);
        sscanf(GetField(m_shipCount, g_strFieldCannonforward), g_strFormatInt_7, &ship->m_cannonforward);
        sscanf(GetField(m_shipCount, g_strFieldCannonstotal), g_strFormatInt_8, &ship->m_cannonstotal);
        sscanf(GetField(m_shipCount, g_strFieldBuyprice), g_strFormatInt_9, &ship->m_buyprice);
        sscanf(GetField(m_shipCount, g_strFieldSellprice), g_strFormatInt_10, &ship->m_sellprice);
        sscanf(GetField(m_shipCount, g_strFieldWeaponType), g_strFormatInt_11, &ship->m_weaponType);
        sscanf(GetField(m_shipCount, g_strFieldDeckcannons), g_strFormatInt3_0, &ship->m_deckcannons[0],
               &ship->m_deckcannons[1], &ship->m_deckcannons[2]);
        SetString(ship->m_filename, m_idf.FindField(m_shipCount, g_strFieldFilename));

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
    if (!m_idf.Open(g_strWorldsCannonsIdf))
        return 0;

    m_cannonCount = 0;

    while (1)
    {
        GAME_CANNON *cannon = &m_cannons[m_cannonCount];

        const char *name = m_idf.FindField(m_cannonCount, g_strFieldName_0);
        if (!name)
            break;

        SetString(cannon->m_name, name);
        SetString(cannon->m_filename, GetField(m_cannonCount, g_strFieldFilename_0));
        sscanf(GetField(m_cannonCount, g_strFieldFirerange), g_strFormatInt_12, &cannon->m_firerange);
        sscanf(GetField(m_cannonCount, g_strFieldDamage), g_strFormatFloat_1, &cannon->m_damage);
        sscanf(GetField(m_cannonCount, g_strFieldReloadtime), g_strFormatInt_13, &cannon->m_reloadtime);
        sscanf(GetField(m_cannonCount, g_strFieldWeight), g_strFormatInt_14, &cannon->m_weight);
        sscanf(GetField(m_cannonCount, g_strFieldPrice), g_strFormatInt_15, &cannon->m_price);
        sscanf(GetField(m_cannonCount, g_strFieldParams), g_strFormatInt5, &cannon->m_params[0], &cannon->m_params[1],
               &cannon->m_params[2], &cannon->m_params[3], &cannon->m_params[4]);
        SetString(cannon->m_filename, m_idf.FindField(m_cannonCount, g_strFieldFilename_1));
        ++m_cannonCount;
    }

    m_idf.Close();
    return m_cannonCount;
}

int TARGET_DATA::LoadNations()
{
    if (!m_idf.Open(g_strWorldsNationsIdf))
        return 0;

    m_nationCount = 0;

    while (1)
    {
        GAME_NATION *nation = &m_nations[m_nationCount];
        const char *name = m_idf.FindField(m_nationCount, g_strFieldName_1);
        if (!name || !strlen(name))
            break;

        SetString(nation->m_name, name);
        SetString(nation->m_filename, m_idf.FindField(m_nationCount, g_strFieldFilename_2));
        SetString(nation->m_text, m_idf.FindField(m_nationCount, g_strFieldText));
        SetString(nation->m_music, m_idf.FindField(m_nationCount, g_strFieldMusic));
        ++m_nationCount;
    }

    m_idf.Close();
    return m_nationCount;
}

int TARGET_DATA::LoadOfficers()
{
    if (!m_idf.Open(g_strWorldsOfficerIdf))
        return 0;

    m_officerCount = 0;

    while (1)
    {
        GAME_OFFICER *officer = &m_officers[m_officerCount];

        memset(officer, 0, sizeof(GAME_OFFICER));

        const char *name = m_idf.FindField(m_officerCount, g_strFieldName_2);
        if (!name)
            break;

        SetString(officer->m_name, name);
        sscanf(GetField(m_officerCount, g_strFieldClass_1), g_strFormatInt_16, &officer->m_class);
        sscanf(GetField(m_officerCount, g_strFieldShipclass), g_strFormatInt_17, &officer->m_shipclass);
        sscanf(GetField(m_officerCount, g_strFieldGradation), g_strFormatInt_18, &officer->m_gradation);
        sscanf(GetField(m_officerCount, g_strFieldMin), g_strFormatInt_19, &officer->m_min);
        sscanf(GetField(m_officerCount, g_strFieldMax), g_strFormatInt_20, &officer->m_max);
        sscanf(GetField(m_officerCount, g_strFieldSalary), g_strFormatInt_26, &officer->m_salary);
        SetString(officer->m_text, m_idf.FindField(m_officerCount, g_strFieldText_0));
        SetString(officer->m_noExitsText, m_idf.FindField(m_officerCount, g_strFieldNoExitsText));
        sscanf(GetField(m_officerCount, g_strFieldFilename_3), g_strFormatString, officer->m_filename);
        ++m_officerCount;
    }

    m_idf.Close();
    return m_officerCount;
}

int TARGET_DATA::LoadItems()
{
    int itemIndex = 0;
    memset(m_items, 0, sizeof(m_items));

    if (!m_idf.Open(g_strWorldsItemsIdf))
        return 0;

    m_itemCount = 0;

    while (1)
    {
        const char *name = m_idf.FindField(itemIndex, g_strFieldName_3);
        if (!name)
            break;

        GAME_ITEM *item = &m_items[itemIndex];
        SetString(item->m_name, name);

        const char *filename = GetField(itemIndex, g_strFieldFilename_4);
        if (filename)
            sscanf(filename, g_strFormatString_0, item->m_filename);

        const char *description = GetField(itemIndex, g_strFieldDescription);
        if (description)
            sscanf(description, g_strFormatString_1, item->m_description);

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

    if (!m_idf.Open(g_strWorldsSkillsIdf))
        return 0;

    m_skillCount = 0;

    while (1)
    {
        const char *name = m_idf.FindField(skillIndex, g_strFieldName_4);
        if (!name)
            break;

        GAME_SKILL *skill = &m_skills[skillIndex];
        SetString(skill->m_name, name);
        sscanf(GetField(skillIndex, g_strFieldFilename_5), g_strFormatString_2, skill->m_filename);
        sscanf(GetField(skillIndex, g_strFieldUpgradePerPoint), g_strFormatInt_21, &skill->m_upgradePerPoint);
        sscanf(GetField(skillIndex, g_strFieldMinValue), g_strFormatInt_22, &skill->m_minValue);
        sscanf(GetField(skillIndex, g_strFieldMaxValue), g_strFormatInt_23, &skill->m_maxValue);
        sscanf(GetField(skillIndex, g_strFieldText_1), g_strFormatString_3, skill->m_text);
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

    if (!m_idf.Open(g_strWorldsIslandsIdf))
        return 0;

    m_islandCount = 0;

    while (1)
    {
        const char *name = m_idf.FindField(islandIndex, g_strFieldName_5);
        if (!name)
            break;

        GAME_ISLAND_VIEW *island = &m_islands[islandIndex];
        SetString(island->m_name, name);
        SetString(island->m_class, GetField(islandIndex, g_strFieldClass_2));
        sscanf(GetField(islandIndex, g_strFieldMapCell), g_strFormatInt_24, &island->m_mapCell);
        sscanf(GetField(islandIndex, g_strFieldType_0), g_strFormatInt3_1, &island->m_type[0], &island->m_type[1],
               &island->m_type[2]);
        SetString(island->m_tradeName, GetField(islandIndex, g_strFieldTradeName));
        SetString(island->m_town, GetField(islandIndex, g_strFieldTown));
        sscanf(GetField(islandIndex, g_strFieldNation), g_strFormatInt_25, &island->m_nation);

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
        OutputDebugStringA(g_strErrorShipsIdf);
    if (LoadCannons() <= 0)
        OutputDebugStringA(g_strErrorCannonsIdf);
    if (LoadNations() <= 0)
        OutputDebugStringA(g_strErrorNationsIdf);
    if (LoadOfficers() <= 0)
        OutputDebugStringA(g_strErrorOfficersIdf);
    if (LoadItems() <= 0)
        OutputDebugStringA(g_strErrorItemsIdf);
    if (LoadSkills() <= 0)
        OutputDebugStringA(g_strErrorSkillsIdf);
    if (LoadIslands() <= 0)
        OutputDebugStringA(g_strErrorIslandsIdf);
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
        if (_strcmpi(m_islands[islandIndex].m_name, name) == 0)
            return islandIndex;
    }
    return -1;
}
