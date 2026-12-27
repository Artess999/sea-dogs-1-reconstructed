#include <windows.h>
#include "game_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TOWN.h"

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

WORLD_DATA::WORLD_DATA()
{
    m_nationCount = 0;
    m_cannonCount = 0;
    unk_25B24 = 0;
    m_maxShipClass = 0;
    m_shipCount = 0;
    unk_2AB34 = 0;
}

WORLD_DATA::~WORLD_DATA()
{
}

int WORLD_DATA::LoadShips()
{
    m_maxShipClass = -1;
    if (!m_idf.Open(g_strResourceWorldsShipsIdf))
        return 0;
    m_shipCount = 0;
    memset(m_ships, 0, sizeof(m_ships));
    while (1)
    {
        GAME_SHIP *record = &m_ships[m_shipCount];
        if (!m_idf.FindField(m_shipCount, g_strClass))
            break;
        sscanf(GetField(m_shipCount, g_strClass_2), g_strFormatInt, &record->m_class);
        sscanf(GetField(m_shipCount, g_strName), g_strFormatInt_2, &record->m_nameId);
        SetString(record->m_type, m_idf.FindField(m_shipCount, g_strType));
        sscanf(GetField(m_shipCount, g_strCapacity), g_strFormatInt_3, &record->m_capacity);
        sscanf(GetField(m_shipCount, g_strMaxcrew), g_strFormatInt_4, &record->m_maxcrew);
        sscanf(GetField(m_shipCount, g_strMincrew), g_strFormatInt_5, &record->m_mincrew);
        sscanf(GetField(m_shipCount, g_strLength), g_strFormatInt_6, &record->m_length);
        sscanf(GetField(m_shipCount, g_strSpeedrate), g_fmtSpeedrate, &record->m_speedrate);
        sscanf(GetField(m_shipCount, g_strTurnrate), g_fmtTurnrate, &record->m_turnrate);
        sscanf(GetField(m_shipCount, g_strHitpoint), g_strFormatInt_7, &record->m_hitpoint);
        sscanf(GetField(m_shipCount, g_strDraft), g_strFormatInt2, &record->m_draft[0], &record->m_draft[1]);
        sscanf(GetField(m_shipCount, g_strDamagemin), g_strFormatInt_8, &record->m_damagemin);
        sscanf(GetField(m_shipCount, g_strCannonback), g_strFormatInt3, &record->m_cannonback[0],
               &record->m_cannonback[1], &record->m_cannonback[2]);
        sscanf(GetField(m_shipCount, g_strCannonforward), g_strFormatInt_9, &record->m_cannonforward);
        sscanf(GetField(m_shipCount, g_strCannonstotal), g_strFormatInt_10, &record->m_cannonstotal);
        sscanf(GetField(m_shipCount, g_strBuyprice), g_strFormatInt_11, &record->m_buyprice);
        sscanf(GetField(m_shipCount, g_strSellprice), g_strFormatInt_12, &record->m_sellprice);
        sscanf(GetField(m_shipCount, g_strWeaponType), g_strFormatInt_13, &record->m_weaponType);
        sscanf(GetField(m_shipCount, g_strDeckcannons), g_strFormatInt3_2, &record->m_deckcannons[0],
               &record->m_deckcannons[1], &record->m_deckcannons[2]);
        SetString(record->m_filename, m_idf.FindField(m_shipCount, g_strFilename));
        for (int i = 0; i < 3; ++i)
        {
            if (record->m_deckcannons[i])
                ++record->m_cannons;
        }
        if (record->m_class > m_maxShipClass)
            m_maxShipClass = record->m_class;
        ++m_shipCount;
    }
    m_idf.Close();
    return m_shipCount;
}

int WORLD_DATA::LoadCannons()
{
    if (!m_idf.Open(g_strResourceWorldsCannonsIdf))
        return 0;
    m_cannonCount = 0;
    while (1)
    {
        GAME_CANNON *record = &m_cannons[m_cannonCount];
        const char *name = m_idf.FindField(m_cannonCount, g_strName_2);
        if (!name)
        {
            m_idf.Close();
            return m_cannonCount;
        }
        SetString(record->m_name, name);
        SetString(record->m_filename, GetField(m_cannonCount, g_strFilename_2));
        sscanf(GetField(m_cannonCount, g_strFirerange), g_strFormatInt_14, &record->m_firerange);
        sscanf(GetField(m_cannonCount, g_strDamage), g_fmtDamage, &record->m_damage);
        sscanf(GetField(m_cannonCount, g_strReloadtime), g_strFormatInt_15, &record->m_reloadtime);
        sscanf(GetField(m_cannonCount, g_strWeight), g_strFormatInt_16, &record->m_weight);
        sscanf(GetField(m_cannonCount, g_strPrice), g_strFormatInt_17, &record->m_price);
        sscanf(GetField(m_cannonCount, g_strParams), g_strFormatInt5, &record->m_params[0], &record->m_params[1],
               &record->m_params[2], &record->m_params[3], &record->m_params[4]);
        SetString(record->m_filename, m_idf.FindField(m_cannonCount, g_strFilename_3));
        ++m_cannonCount;
    }
}

int WORLD_DATA::LoadNations()
{
    if (!m_idf.Open(g_strResourceWorldsNationsIdf))
        return 0;
    m_nationCount = 0;
    while (1)
    {
        GAME_NATION *record = &m_nations[m_nationCount];
        const char *name = m_idf.FindField(m_nationCount, g_strName_3);
        if (!name || !strlen(name))
        {
            m_idf.Close();
            return m_nationCount;
        }
        SetString(record->m_name, name);
        SetString(record->m_filename, m_idf.FindField(m_nationCount, g_strFilename_5));
        SetString(record->m_text, m_idf.FindField(m_nationCount, g_strText));
        SetString(record->m_music, m_idf.FindField(m_nationCount, g_strMusic));
        ++m_nationCount;
    }
}

int WORLD_DATA::LoadOfficers()
{
    if (!m_idf.Open(g_strResourceWorldsOfficerIdf))
        return 0;
    m_officerCount = 0;
    while (1)
    {
        GAME_OFFICER *record = &m_officers[m_officerCount];
        memset(record, 0, sizeof(*record));
        const char *name = m_idf.FindField(m_officerCount, g_strName_4);
        if (!name)
            break;
        SetString(record->m_name, name);
        sscanf(GetField(m_officerCount, g_strClass_5), g_strFormatInt_28, &record->m_class);
        sscanf(GetField(m_officerCount, g_strShipclass), g_strFormatInt_29, &record->m_shipclass);
        sscanf(GetField(m_officerCount, g_strGradation), g_strFormatInt_30, &record->m_gradation);
        sscanf(GetField(m_officerCount, g_strMin), g_strFormatInt_31, &record->m_min);
        sscanf(GetField(m_officerCount, g_strMax), g_strFormatInt_32, &record->m_max);
        sscanf(GetField(m_officerCount, g_strSalary), g_strFormatInt_33, &record->m_salary);
        SetString(record->m_text, m_idf.FindField(m_officerCount, g_strText_2));
        SetString(record->m_noExitsText, m_idf.FindField(m_officerCount, g_strNoExitsText));
        sscanf(GetField(m_officerCount, g_strFilename_6), g_strFormatStr_2, record->m_filename);
        ++m_officerCount;
    }
    m_idf.Close();
    return m_officerCount;
}

int WORLD_DATA::LoadItems()
{
    int index = 0;
    memset(m_items, 0, sizeof(m_items));
    if (!m_idf.Open(g_strResourceWorldsItemsIdf))
        return 0;
    m_itemCount = 0;
    while (1)
    {
        const char *name = m_idf.FindField(index, g_strName_5);
        if (!name)
            break;
        GAME_ITEM *item = &m_items[index];
        SetString(item->m_name, name);
        const char *filename = GetField(index, g_strFilename_7);
        if (filename)
            sscanf(filename, g_strFormatStr_3, item->m_filename);
        const char *description = GetField(index, g_strDescription);
        if (description)
            sscanf(description, g_strFormatStr_4, item->m_description);
        ++index;
        ++m_itemCount;
    }
    m_itemCount = index;
    m_idf.Close();
    return index;
}

int WORLD_DATA::LoadSkills()
{
    int index = 0;
    if (!m_idf.Open(g_strResourceWorldsSkillsIdf))
        return 0;
    m_skillCount = 0;
    while (1)
    {
        const char *name = m_idf.FindField(index, g_strName_6);
        if (!name)
            break;
        GAME_SKILL *skill = &m_skills[index];
        SetString(skill->m_name, name);
        sscanf(GetField(index, g_strFilename_8), g_strFormatStr_5, skill->m_filename);
        sscanf(GetField(index, g_strUpgradePerPoint), g_strFormatInt_34, &skill->m_upgradePerPoint);
        sscanf(GetField(index, g_strMinValue), g_strFormatInt_35, &skill->m_minValue);
        sscanf(GetField(index, g_strMaxValue), g_strFormatInt_36, &skill->m_maxValue);
        sscanf(GetField(index, g_strText_3), g_strFormatStr_6, skill->m_text);
        ++index;
        ++m_skillCount;
    }
    m_skillCount = index;
    m_idf.Close();
    return index;
}

int WORLD_DATA::LoadIslands()
{
    int index = 0;
    if (!m_idf.Open(g_strResourceWorldsIslandsIdf))
        return 0;
    m_islandCount = 0;
    while (1)
    {
        const char *name = m_idf.FindField(index, g_strName_7);
        if (!name)
            break;
        GAME_ISLAND *island = &m_islands[index];
        SetString(island->m_name, name);
        SetString(island->m_class, GetField(index, g_strClass_6));
        sscanf(GetField(index, g_strMapCell), g_strFormatInt_37, &island->m_mapCell);
        sscanf(GetField(index, g_strType_2), g_strFormatInt3_3, &island->m_type[0], &island->m_type[1],
               &island->m_type[2]);
        SetString(island->m_tradeName, GetField(index, g_strTradeName));
        SetString(island->m_town, GetField(index, g_strTown));
        sscanf(GetField(index, g_strNation), g_strFormatInt_38, &island->m_nation);
        if (island->m_type[0] <= 0)
            island->m_type[0] = 5;
        if (island->m_type[1] <= 0)
            island->m_type[1] = 5;
        ++index;
        ++m_islandCount;
    }
    m_islandCount = index;
    m_idf.Close();
    return index;
}

int WORLD_DATA::FindShip(const char *filename)
{
    if (!filename)
        return -1;
    for (int i = 0; i < m_shipCount; ++i)
    {
        if (!_strcmpi(m_ships[i].m_filename, filename))
            return i;
    }
    return -1;
}

int WORLD_DATA::FindIsland(const char *name)
{
    if (!name)
        return -1;
    for (int i = 0; i < m_islandCount; ++i)
    {
        if (!_strcmpi(m_islands[i].m_name, name))
            return i;
    }
    return -1;
}

void WORLD_DATA::CheckAll()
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

int __fastcall TWN_FindShipIndex(const void *shipObject)
{
    if (!shipObject)
        return -1;
    const TOWN_SHIP_MODEL_REF *ship = reinterpret_cast<const TOWN_SHIP_MODEL_REF *>(shipObject);
    for (int i = 0; i < g_worldData->m_shipCount; ++i)
    {
        if (!_strcmpi(g_worldData->m_ships[i].m_filename, ship->filename))
            return i;
    }
    return -1;
}
