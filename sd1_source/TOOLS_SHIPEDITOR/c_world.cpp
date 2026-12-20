#include <windows.h>
#include "game_data.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "TOOLS_SHIPEDITOR.h"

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

SHIP_EDITOR_WORLD::SHIP_EDITOR_WORLD()
{
    m_nationCount = 0;
    m_cannonCount = 0;
    unk_25B24 = 0;
    m_shipMaxClass = 0;
    m_shipCount = 0;
    unk_2AB34 = 0;
}

SHIP_EDITOR_WORLD::~SHIP_EDITOR_WORLD()
{
}

int SHIP_EDITOR_WORLD::LoadShips()
{
    m_shipMaxClass = -1;

    if (!m_idf.Open(g_strResourceWorldsShipsIdf))
        return 0;

    m_shipCount = 0;
    memset(m_ships, 0, sizeof(m_ships));

    while (1)
    {
        GAME_EDITOR_SHIP *ship = &m_ships[m_shipCount];

        if (!m_idf.FindField(m_shipCount, g_strClass))
            break;

        sscanf(GetField(m_shipCount, g_strClass_0), g_strFormatShipClass, &ship->m_class);
        sscanf(GetField(m_shipCount, g_strName), g_strFormatInt_0, &ship->m_nameId);
        SetString(ship->m_type, m_idf.FindField(m_shipCount, g_strType));
        sscanf(GetField(m_shipCount, g_strCapacity), g_strFormatInt_1, &ship->m_capacity);
        sscanf(GetField(m_shipCount, g_strMaxcrew), g_strFormatInt_2, &ship->m_maxCrew);
        sscanf(GetField(m_shipCount, g_strMincrew), g_strFormatInt_3, &ship->m_minCrew);
        sscanf(GetField(m_shipCount, g_strLength), g_strFormatInt_4, &ship->m_length);
        sscanf(GetField(m_shipCount, g_strSpeedrate), g_strFormatFloat_0, &ship->m_speedRate);
        sscanf(GetField(m_shipCount, g_strTurnrate), g_strFormatFloat_1, &ship->m_turnRate);
        sscanf(GetField(m_shipCount, g_strHitpoint), g_strFormatInt_5, &ship->m_hitPoint);
        sscanf(GetField(m_shipCount, g_strDraft), g_strFormatInt2, &ship->m_draft[0], &ship->m_draft[1]);
        sscanf(GetField(m_shipCount, g_strDamagemin), g_strFormatInt_6, &ship->m_damageMin);
        sscanf(GetField(m_shipCount, g_strCannonback), g_strFormatInt3, &ship->m_cannonBack[0], &ship->m_cannonBack[1],
               &ship->m_cannonBack[2]);
        sscanf(GetField(m_shipCount, g_strCannonforward), g_strFormatInt_7, &ship->m_cannonForward);
        sscanf(GetField(m_shipCount, g_strCannonstotal), g_strFormatInt_8, &ship->m_cannonTotal);
        sscanf(GetField(m_shipCount, g_strBuyprice), g_strFormatInt_9, &ship->m_buyPrice);
        sscanf(GetField(m_shipCount, g_strSellprice), g_strFormatInt_10, &ship->m_sellPrice);
        sscanf(GetField(m_shipCount, g_strWeaponType), g_strFormatInt_11, &ship->m_weaponType);
        sscanf(GetField(m_shipCount, g_strDeckcannons), g_strFormatInt3_0, &ship->m_deckCannons[0],
               &ship->m_deckCannons[1], &ship->m_deckCannons[2]);
        SetString(ship->m_filename, m_idf.FindField(m_shipCount, g_strFilename));

        for (int deckSlot = 0; deckSlot < 3; ++deckSlot)
        {
            if (ship->m_deckCannons[deckSlot])
                ++ship->m_cannonCount;
        }

        if (ship->m_class > m_shipMaxClass)
            m_shipMaxClass = ship->m_class;

        ++m_shipCount;
    }

    m_idf.Close();
    return m_shipCount;
}

int SHIP_EDITOR_WORLD::LoadCannons()
{
    if (!m_idf.Open(g_strResourceWorldsCannonsIdf))
        return 0;

    m_cannonCount = 0;

    while (1)
    {
        GAME_EDITOR_CANNON *cannon = &m_cannons[m_cannonCount];

        const char *name = m_idf.FindField(m_cannonCount, g_strName_0);
        if (!name)
            break;

        SetString(cannon->m_name, name);
        SetString(cannon->m_filename, GetField(m_cannonCount, g_strFilename_0));
        sscanf(GetField(m_cannonCount, g_strFirerange), g_strFormatInt, &cannon->m_fireRange);
        sscanf(GetField(m_cannonCount, g_strDamage), g_strFormatFloat_2, &cannon->m_damage);
        sscanf(GetField(m_cannonCount, g_strReloadtime), g_strFormatInt_12, &cannon->m_reloadTime);
        sscanf(GetField(m_cannonCount, g_strWeight), g_strFormatInt_13, &cannon->m_weight);
        sscanf(GetField(m_cannonCount, g_strPrice), g_strFormatInt_14, &cannon->m_price);
        sscanf(GetField(m_cannonCount, g_strParams), g_strFormatInt5, &cannon->m_params[0], &cannon->m_params[1],
               &cannon->m_params[2], &cannon->m_params[3], &cannon->m_params[4]);
        SetString(cannon->m_filename, m_idf.FindField(m_cannonCount, g_strFilename_1));
        ++m_cannonCount;
    }

    m_idf.Close();
    return m_cannonCount;
}

int SHIP_EDITOR_WORLD::LoadNations()
{
    if (!m_idf.Open(g_strResourceWorldsNationsIdf))
        return 0;

    m_nationCount = 0;

    while (1)
    {
        GAME_NATION *nation = &m_nations[m_nationCount];
        const char *name = m_idf.FindField(m_nationCount, g_strName_1);
        if (!name || !strlen(name))
            break;

        SetString(nation->m_name, name);
        SetString(nation->m_filename, m_idf.FindField(m_nationCount, g_strFilename_2));
        SetString(nation->m_text, m_idf.FindField(m_nationCount, g_strText));
        SetString(nation->m_music, m_idf.FindField(m_nationCount, g_strMusic));
        ++m_nationCount;
    }

    m_idf.Close();
    return m_nationCount;
}

int SHIP_EDITOR_WORLD::LoadOfficers()
{
    if (!m_idf.Open(g_strResourceWorldsOfficerIdf))
        return 0;

    m_officerCount = 0;

    while (1)
    {
        GAME_OFFICER *officer = &m_officers[m_officerCount];

        memset(officer, 0, sizeof(GAME_OFFICER));

        const char *name = m_idf.FindField(m_officerCount, g_strName_2);
        if (!name)
            break;

        SetString(officer->m_name, name);
        sscanf(GetField(m_officerCount, g_strClass_1), g_strFormatInt_15, &officer->m_class);
        sscanf(GetField(m_officerCount, g_strShipclass), g_strFormatInt_16, &officer->m_shipclass);
        sscanf(GetField(m_officerCount, g_strGradation), g_strFormatInt_17, &officer->m_gradation);
        sscanf(GetField(m_officerCount, g_strMin), g_strFormatInt_18, &officer->m_min);
        sscanf(GetField(m_officerCount, g_strMax), g_strFormatInt_19, &officer->m_max);
        sscanf(GetField(m_officerCount, g_strSalary), g_strFormatInt_25, &officer->m_salary);
        SetString(officer->m_text, m_idf.FindField(m_officerCount, g_strText_0));
        SetString(officer->m_noExitsText, m_idf.FindField(m_officerCount, g_strNoExitsText));
        sscanf(GetField(m_officerCount, g_strFilename_3), g_strFormatS_6, officer->m_filename);
        ++m_officerCount;
    }

    m_idf.Close();
    return m_officerCount;
}

int SHIP_EDITOR_WORLD::LoadItems()
{
    int itemIndex = 0;
    memset(m_items, 0, sizeof(m_items));

    if (!m_idf.Open(g_strResourceWorldsItemsIdf))
        return 0;

    m_itemCount = 0;

    while (1)
    {
        const char *name = m_idf.FindField(itemIndex, g_strName_3);
        if (!name)
            break;

        GAME_EDITOR_ITEM *item = &m_items[itemIndex];
        SetString(item->m_name, name);

        const char *filename = GetField(itemIndex, g_strFilename_4);
        if (filename)
            sscanf(filename, g_strFormatS_7, item->m_filename);

        const char *description = GetField(itemIndex, g_strDescription);
        if (description)
            sscanf(description, g_strFormatS_8, item->m_description);

        ++itemIndex;
        ++m_itemCount;
    }

    m_itemCount = itemIndex;
    m_idf.Close();
    return itemIndex;
}

int SHIP_EDITOR_WORLD::LoadSkills()
{
    int skillIndex = 0;

    if (!m_idf.Open(g_strResourceWorldsSkillsIdf))
        return 0;

    m_skillCount = 0;

    while (1)
    {
        const char *name = m_idf.FindField(skillIndex, g_strName_4);
        if (!name)
            break;

        GAME_SKILL *skill = &m_skills[skillIndex];
        SetString(skill->m_name, name);
        sscanf(GetField(skillIndex, g_strFilename_5), g_strFormatS_9, skill->m_filename);
        sscanf(GetField(skillIndex, g_strUpgradePerPoint), g_strFormatInt_20, &skill->m_upgradePerPoint);
        sscanf(GetField(skillIndex, g_strMinValue), g_strFormatInt_21, &skill->m_minValue);
        sscanf(GetField(skillIndex, g_strMaxValue), g_strFormatInt_22, &skill->m_maxValue);
        sscanf(GetField(skillIndex, g_strText_1), g_strFormatS_10, skill->m_text);
        ++skillIndex;
        ++m_skillCount;
    }

    m_skillCount = skillIndex;
    m_idf.Close();
    return skillIndex;
}

int SHIP_EDITOR_WORLD::LoadIslands()
{
    int islandIndex = 0;

    if (!m_idf.Open(g_strResourceWorldsIslandsIdf))
        return 0;

    m_islandCount = 0;

    while (1)
    {
        const char *name = m_idf.FindField(islandIndex, g_strName_5);
        if (!name)
            break;

        GAME_ISLAND_DATA *island = &m_islands[islandIndex];
        SetString(island->m_name, name);
        SetString(island->m_class, GetField(islandIndex, g_strClass_2));
        sscanf(GetField(islandIndex, g_strMapCell), g_strFormatInt_23, &island->m_mapCell);
        sscanf(GetField(islandIndex, g_strType_0), g_strFormatInt3_1, &island->m_type[0], &island->m_type[1],
               &island->m_type[2]);
        SetString(island->m_tradeName, GetField(islandIndex, g_strTradeName));
        SetString(island->m_town, GetField(islandIndex, g_strTown));
        sscanf(GetField(islandIndex, g_strNation), g_strFormatInt_24, &island->m_nation);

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

void SHIP_EDITOR_WORLD::CheckAll()
{
    if (LoadShips() <= 0)
        OutputDebugStringA(g_strErrorCheckShips);
    if (LoadCannons() <= 0)
        OutputDebugStringA(g_strErrorCheckCannons);
    if (LoadNations() <= 0)
        OutputDebugStringA(g_strErrorCheckNations);
    if (LoadOfficers() <= 0)
        OutputDebugStringA(g_strErrorCheckOfficers);
    if (LoadItems() <= 0)
        OutputDebugStringA(g_strErrorCheckItems);
    if (LoadSkills() <= 0)
        OutputDebugStringA(g_strErrorCheckSkills);
    if (LoadIslands() <= 0)
        OutputDebugStringA(g_strErrorCheckIslands);
}
