#include <windows.h>
#include "game_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "INTRODUCTION_NEW.h"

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

INTRO_DATA::INTRO_DATA()
{
    m_nationCount = 0;
    m_cannonCount = 0;
    unk_25B24 = 0;
    m_maxShipClass = 0;
    m_shipCount = 0;
    unk_2AB34 = 0;
}

INTRO_DATA::~INTRO_DATA()
{
}

int INTRO_DATA::LoadShips()
{
    m_maxShipClass = -1;

    if (!m_idf.Open(g_strResourceWorldsShipsIdf))
        return 0;

    m_shipCount = 0;
    memset(m_ships, 0, sizeof(m_ships));

    while (1)
    {
        GAME_SHIP *ship = &m_ships[m_shipCount];

        if (!m_idf.FindField(m_shipCount, g_strClass))
            break;

        sscanf(GetField(m_shipCount, g_strClass_2), g_strFormatInt_2, &ship->m_class);
        sscanf(GetField(m_shipCount, g_strName), g_strFormatInt_3, &ship->m_nameId);
        SetString(ship->m_type, m_idf.FindField(m_shipCount, g_strType));
        sscanf(GetField(m_shipCount, g_strCapacity), g_strFormatInt_4, &ship->m_capacity);
        sscanf(GetField(m_shipCount, g_strMaxcrew), g_strFormatInt_5, &ship->m_maxcrew);
        sscanf(GetField(m_shipCount, g_strMincrew), g_strFormatInt_6, &ship->m_mincrew);
        sscanf(GetField(m_shipCount, g_strLength), g_strFormatInt_7, &ship->m_length);
        sscanf(GetField(m_shipCount, g_strSpeedrate), g_fmtSpeedrate, &ship->m_speedrate);
        sscanf(GetField(m_shipCount, g_strTurnrate), g_fmtTurnrate, &ship->m_turnrate);
        sscanf(GetField(m_shipCount, g_strHitpoint), g_strFormatInt_8, &ship->m_hitpoint);
        sscanf(GetField(m_shipCount, g_strDraft), g_strFormatInt2, &ship->m_draft[0], &ship->m_draft[1]);
        sscanf(GetField(m_shipCount, g_strDamagemin), g_strFormatInt_9, &ship->m_damagemin);
        sscanf(GetField(m_shipCount, g_strCannonback), g_strFormatInt3_2, &ship->m_cannonback[0],
               &ship->m_cannonback[1], &ship->m_cannonback[2]);
        sscanf(GetField(m_shipCount, g_strCannonforward), g_strFormatInt_10, &ship->m_cannonforward);
        sscanf(GetField(m_shipCount, g_strCannonstotal), g_strFormatInt_11, &ship->m_cannonstotal);
        sscanf(GetField(m_shipCount, g_strBuyprice), g_strFormatInt_12, &ship->m_buyprice);
        sscanf(GetField(m_shipCount, g_strSellprice), g_strFormatInt_13, &ship->m_sellprice);
        sscanf(GetField(m_shipCount, g_strWeaponType), g_strFormatInt_14, &ship->m_weaponType);
        sscanf(GetField(m_shipCount, g_strDeckcannons), g_strFormatInt3_3, &ship->m_deckcannons[0],
               &ship->m_deckcannons[1], &ship->m_deckcannons[2]);
        SetString(ship->m_filename, m_idf.FindField(m_shipCount, g_strFilename));

        for (int i = 0; i < 3; ++i)
        {
            if (ship->m_deckcannons[i])
                ++ship->m_cannons;
        }

        if (ship->m_class > m_maxShipClass)
            m_maxShipClass = ship->m_class;

        ++m_shipCount;
    }

    m_idf.Close();
    return m_shipCount;
}

int INTRO_DATA::LoadCannons()
{
    if (!m_idf.Open(g_strResourceWorldsCannonsIdf))
        return 0;

    m_cannonCount = 0;

    while (1)
    {
        GAME_CANNON *cannon = &m_cannons[m_cannonCount];

        const char *name = m_idf.FindField(m_cannonCount, g_strName_2);
        if (!name)
            break;

        SetString(cannon->m_name, name);
        SetString(cannon->m_filename, GetField(m_cannonCount, g_strFilename_2));
        sscanf(GetField(m_cannonCount, g_strFirerange), g_strFormatInt_15, &cannon->m_firerange);
        sscanf(GetField(m_cannonCount, g_strDamage), g_fmtDamage, &cannon->m_damage);
        sscanf(GetField(m_cannonCount, g_strReloadtime), g_strFormatInt_16, &cannon->m_reloadtime);
        sscanf(GetField(m_cannonCount, g_strWeight), g_strFormatInt_17, &cannon->m_weight);
        sscanf(GetField(m_cannonCount, g_strPrice), g_strFormatInt_18, &cannon->m_price);
        sscanf(GetField(m_cannonCount, g_strParams), g_strFormatInt5, &cannon->m_params[0], &cannon->m_params[1],
               &cannon->m_params[2], &cannon->m_params[3], &cannon->m_params[4]);
        SetString(cannon->m_filename, m_idf.FindField(m_cannonCount, g_strFilename_3));
        ++m_cannonCount;
    }

    m_idf.Close();
    return m_cannonCount;
}

int INTRO_DATA::LoadNations()
{
    if (!m_idf.Open(g_strResourceWorldsNationsIdf))
        return 0;

    m_nationCount = 0;

    while (1)
    {
        GAME_NATION *nation = &m_nations[m_nationCount];
        const char *name = m_idf.FindField(m_nationCount, g_strName_3);
        if (!name || !strlen(name))
            break;

        SetString(nation->m_name, name);
        SetString(nation->m_filename, m_idf.FindField(m_nationCount, g_strFilename_5));
        SetString(nation->m_text, m_idf.FindField(m_nationCount, g_strText_2));
        SetString(nation->m_music, m_idf.FindField(m_nationCount, g_strMusic_2));
        ++m_nationCount;
    }

    m_idf.Close();
    return m_nationCount;
}

int INTRO_DATA::LoadOfficers()
{
    if (!m_idf.Open(g_strResourceWorldsOfficerIdf))
        return 0;

    m_officerCount = 0;

    while (1)
    {
        GAME_OFFICER *officer = &m_officers[m_officerCount];

        memset(officer, 0, sizeof(GAME_OFFICER));

        const char *name = m_idf.FindField(m_officerCount, g_strName_4);
        if (!name)
            break;

        SetString(officer->m_name, name);
        sscanf(GetField(m_officerCount, g_strClass_5), g_strFormatInt_29, &officer->m_class);
        sscanf(GetField(m_officerCount, g_strShipclass), g_strFormatInt_30, &officer->m_shipclass);
        sscanf(GetField(m_officerCount, g_strGradation), g_strFormatInt_31, &officer->m_gradation);
        sscanf(GetField(m_officerCount, g_strMin), g_strFormatInt_32, &officer->m_min);
        sscanf(GetField(m_officerCount, g_strMax), g_strFormatInt_33, &officer->m_max);
        sscanf(GetField(m_officerCount, g_strSalary), g_strFormatInt_34, &officer->m_salary);
        SetString(officer->m_text, m_idf.FindField(m_officerCount, g_strText_3));
        SetString(officer->m_noExitsText, m_idf.FindField(m_officerCount, g_strNoExitsText));
        sscanf(GetField(m_officerCount, g_strFilename_6), g_strFormatStr_3, officer->m_filename);
        ++m_officerCount;
    }

    m_idf.Close();
    return m_officerCount;
}

int INTRO_DATA::LoadItems()
{
    int i = 0;
    memset(m_items, 0, sizeof(m_items));

    if (!m_idf.Open(g_strResourceWorldsItemsIdf))
        return 0;

    m_itemCount = 0;

    while (1)
    {
        const char *name = m_idf.FindField(i, g_strName_5);
        if (!name)
            break;

        GAME_ITEM *item = &m_items[i];
        SetString(item->m_name, name);

        const char *filename = GetField(i, g_strFilename_7);
        if (filename)
            sscanf(filename, g_strFormatStr_4, item->m_filename);

        const char *description = GetField(i, g_strDescription);
        if (description)
            sscanf(description, g_strFormatStr_5, item->m_description);

        ++i;
        ++m_itemCount;
    }

    m_itemCount = i;
    m_idf.Close();
    return i;
}

int INTRO_DATA::LoadSkills()
{
    int i = 0;

    if (!m_idf.Open(g_strResourceWorldsSkillsIdf))
        return 0;

    m_skillCount = 0;

    while (1)
    {
        const char *name = m_idf.FindField(i, g_strName_6);
        if (!name)
            break;

        GAME_SKILL *skill = &m_skills[i];
        SetString(skill->m_name, name);
        sscanf(GetField(i, g_strFilename_8), g_strFormatStr_6, skill->m_filename);
        sscanf(GetField(i, g_strUpgradePerPoint), g_strFormatInt_35, &skill->m_upgradePerPoint);
        sscanf(GetField(i, g_strMinValue), g_strFormatInt_36, &skill->m_minValue);
        sscanf(GetField(i, g_strMaxValue), g_strFormatInt_37, &skill->m_maxValue);
        sscanf(GetField(i, g_strText_4), g_strFormatStr_7, skill->m_text);
        ++i;
        ++m_skillCount;
    }

    m_skillCount = i;
    m_idf.Close();
    return i;
}

int INTRO_DATA::LoadIslands()
{
    int i = 0;

    if (!m_idf.Open(g_strResourceWorldsIslandsIdf))
        return 0;

    m_islandCount = 0;

    while (1)
    {
        const char *name = m_idf.FindField(i, g_strName_7);
        if (!name)
            break;

        GAME_ISLAND_VIEW *island = &m_islands[i];
        SetString(island->m_name, name);
        SetString(island->m_class, GetField(i, g_strClass_6));
        sscanf(GetField(i, g_strMapCell), g_strFormatInt_38, &island->m_mapCell);
        sscanf(GetField(i, g_strType_2), g_strFormatInt3_4, &island->m_type[0], &island->m_type[1], &island->m_type[2]);
        SetString(island->m_tradeName, GetField(i, g_strTradeName));
        SetString(island->m_town, GetField(i, g_strTown));
        sscanf(GetField(i, g_strNation), g_strFormatInt_39, &island->m_nation);

        if (island->m_type[0] <= 0)
            island->m_type[0] = 5;
        if (island->m_type[1] <= 0)
            island->m_type[1] = 5;

        ++i;
        ++m_islandCount;
    }

    m_islandCount = i;
    m_idf.Close();
    return i;
}

void INTRO_DATA::CheckAll()
{
    if (LoadShips() <= 0)
        OutputDebugStringA(g_strErrorCheckShipsIdf);
    if (LoadCannons() <= 0)
        OutputDebugStringA(g_strErrorCheckCannonsIdf);
    if (LoadNations() <= 0)
        OutputDebugStringA(g_strErrorCheckNationsIdf);
    if (LoadOfficers() <= 0)
        OutputDebugStringA(g_strErrorCheckOfficersIdf);
    if (LoadItems() <= 0)
        OutputDebugStringA(g_strErrorCheckItemsIdf);
    if (LoadSkills() <= 0)
        OutputDebugStringA(g_strErrorCheckSkillsIdf);
    if (LoadIslands() <= 0)
        OutputDebugStringA(g_strErrorCheckIslandsXIdf);
}
