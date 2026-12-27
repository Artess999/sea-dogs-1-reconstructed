#include <windows.h>
#include "game_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "CANNON.h"
#include "CANNON_data.h"

inline const char *CANNON_WORLD::GetField(int index, const char *name)
{
    strcpy(m_default, g_strDefaultValue);
    const char *value = m_idf.GetField(index, name);
    if (!value)
        return m_default;
    return value;
}

static __inline void SetString(char *destination, const char *source)
{
    if (destination)
    {
        if (source)
            strcpy(destination, source);
        else
            *destination = 0;
    }
}

CANNON_WORLD::CANNON_WORLD()
{
    m_nationCount = 0;
    m_cannonCount = 0;
    unk_25B24 = 0;
    m_maxShipClass = 0;
    m_shipCount = 0;
    unk_2AB34 = 0;
}

CANNON_WORLD::~CANNON_WORLD()
{
}

int CANNON_WORLD::LoadShips()
{
    m_maxShipClass = -1;
    if (!m_idf.Open(g_strResourceWorldsShipsIdf))
        return 0;
    m_shipCount = 0;
    memset(m_ships, 0, sizeof(m_ships));
    while (1)
    {
        GAME_SHIP *shipRecord = &m_ships[m_shipCount];
        if (!m_idf.GetField(m_shipCount, g_strClass))
            break;
        sscanf(GetField(m_shipCount, g_strClass_2), g_strFormatInt, &shipRecord->m_class);
        sscanf(GetField(m_shipCount, g_strName_2), g_strFormatInt_2, &shipRecord->m_nameId);
        SetString(shipRecord->m_type, m_idf.GetField(m_shipCount, g_strType));
        sscanf(GetField(m_shipCount, g_strCapacity), g_strFormatInt_3, &shipRecord->m_capacity);
        sscanf(GetField(m_shipCount, g_strMaxcrew), g_strFormatInt_4, &shipRecord->m_maxcrew);
        sscanf(GetField(m_shipCount, g_strMincrew), g_strFormatInt_5, &shipRecord->m_mincrew);
        sscanf(GetField(m_shipCount, g_strLength), g_strFormatInt_6, &shipRecord->m_length);
        sscanf(GetField(m_shipCount, g_strSpeedrate), g_strFormatFloat, &shipRecord->m_speedrate);
        sscanf(GetField(m_shipCount, g_strTurnrate), g_strFormatFloat_2, &shipRecord->m_turnrate);
        sscanf(GetField(m_shipCount, g_strHitpoint), g_strFormatInt_7, &shipRecord->m_hitpoint);
        sscanf(GetField(m_shipCount, g_strDraft), g_strFormatInt2, &shipRecord->m_draft[0], &shipRecord->m_draft[1]);
        sscanf(GetField(m_shipCount, g_strDamagemin), g_strFormatInt_8, &shipRecord->m_damagemin);
        sscanf(GetField(m_shipCount, g_strCannonback), g_strFormatInt3, &shipRecord->m_cannonback[0],
               &shipRecord->m_cannonback[1], &shipRecord->m_cannonback[2]);
        sscanf(GetField(m_shipCount, g_strCannonforward), g_strFormatInt_9, &shipRecord->m_cannonforward);
        sscanf(GetField(m_shipCount, g_strCannonstotal), g_strFormatInt_10, &shipRecord->m_cannonstotal);
        sscanf(GetField(m_shipCount, g_strBuyprice), g_strFormatInt_11, &shipRecord->m_buyprice);
        sscanf(GetField(m_shipCount, g_strSellprice), g_strFormatInt_12, &shipRecord->m_sellprice);
        sscanf(GetField(m_shipCount, g_strWeaponType), g_strFormatInt_13, &shipRecord->m_weaponType);
        sscanf(GetField(m_shipCount, g_strDeckcannons), g_strFormatInt3_2, &shipRecord->m_deckcannons[0],
               &shipRecord->m_deckcannons[1], &shipRecord->m_deckcannons[2]);
        SetString(shipRecord->m_filename, m_idf.GetField(m_shipCount, g_strFilename));
        for (int i = 0; i < 3; ++i)
        {
            if (shipRecord->m_deckcannons[i])
                ++shipRecord->m_cannons;
        }
        if (shipRecord->m_class > m_maxShipClass)
            m_maxShipClass = shipRecord->m_class;
        ++m_shipCount;
    }
    m_idf.Close();
    return m_shipCount;
}

int CANNON_WORLD::LoadCannons()
{
    if (!m_idf.Open(g_strResourceWorldsCannonsIdf_2))
        return 0;
    m_cannonCount = 0;
    while (1)
    {
        GAME_CANNON *cannonRecord = &m_cannons[m_cannonCount];
        const char *name = m_idf.GetField(m_cannonCount, g_strName_3);
        if (!name)
            break;
        SetString(cannonRecord->m_name, name);
        SetString(cannonRecord->m_filename, GetField(m_cannonCount, g_strFilename_2));
        sscanf(GetField(m_cannonCount, g_strFirerange_2), g_strFormatInt_14, &cannonRecord->m_firerange);
        sscanf(GetField(m_cannonCount, g_strDamage_2), g_strFormatFloat_3, &cannonRecord->m_damage);
        sscanf(GetField(m_cannonCount, g_strReloadtime_2), g_strFormatInt_15, &cannonRecord->m_reloadtime);
        sscanf(GetField(m_cannonCount, g_strWeight), g_strFormatInt_16, &cannonRecord->m_weight);
        sscanf(GetField(m_cannonCount, g_strPrice), g_strFormatInt_17, &cannonRecord->m_price);
        sscanf(GetField(m_cannonCount, g_strParams), g_strFormatInt5_2, &cannonRecord->m_params[0],
               &cannonRecord->m_params[1], &cannonRecord->m_params[2], &cannonRecord->m_params[3],
               &cannonRecord->m_params[4]);
        SetString(cannonRecord->m_filename, m_idf.GetField(m_cannonCount, g_strFilename_3));
        ++m_cannonCount;
    }
    m_idf.Close();
    return m_cannonCount;
}

int CANNON_WORLD::LoadNations()
{
    if (!m_idf.Open(g_strResourceWorldsNationsIdf))
        return 0;
    m_nationCount = 0;
    while (1)
    {
        GAME_NATION *nationRecord = &m_nations[m_nationCount];
        const char *name = m_idf.GetField(m_nationCount, g_strName_4);
        if (!name || !strlen(name))
            break;
        SetString(nationRecord->m_name, name);
        SetString(nationRecord->m_filename, m_idf.GetField(m_nationCount, g_strFilename_5));
        SetString(nationRecord->m_text, m_idf.GetField(m_nationCount, g_strText));
        SetString(nationRecord->m_music, m_idf.GetField(m_nationCount, g_strMusic));
        ++m_nationCount;
    }
    m_idf.Close();
    return m_nationCount;
}

int CANNON_WORLD::LoadOfficers()
{
    if (!m_idf.Open(g_strResourceWorldsOfficerIdf))
        return 0;
    m_officerCount = 0;
    while (1)
    {
        GAME_OFFICER *officerRecord = &m_officers[m_officerCount];
        memset(officerRecord, 0, sizeof(*officerRecord));
        const char *name = m_idf.GetField(m_officerCount, g_strName_5);
        if (!name)
            break;
        SetString(officerRecord->m_name, name);
        sscanf(GetField(m_officerCount, g_strClass_5), g_strFormatInt_28, &officerRecord->m_class);
        sscanf(GetField(m_officerCount, g_strShipclass), g_strFormatInt_29, &officerRecord->m_shipclass);
        sscanf(GetField(m_officerCount, g_strGradation), g_strFormatInt_30, &officerRecord->m_gradation);
        sscanf(GetField(m_officerCount, g_strMin), g_strFormatInt_31, &officerRecord->m_min);
        sscanf(GetField(m_officerCount, g_strMax), g_strFormatInt_32, &officerRecord->m_max);
        sscanf(GetField(m_officerCount, g_strSalary), g_strFormatInt_33, &officerRecord->m_salary);
        SetString(officerRecord->m_text, m_idf.GetField(m_officerCount, g_strText_2));
        SetString(officerRecord->m_noExitsText, m_idf.GetField(m_officerCount, g_strNoExitsText));
        sscanf(GetField(m_officerCount, g_strFilename_6), g_strFormatStr, officerRecord->m_filename);
        ++m_officerCount;
    }
    m_idf.Close();
    return m_officerCount;
}

int CANNON_WORLD::LoadItems()
{
    int index = 0;
    memset(m_items, 0, sizeof(m_items));
    if (!m_idf.Open(g_strResourceWorldsItemsIdf))
        return 0;
    m_itemCount = 0;
    while (1)
    {
        const char *name = m_idf.GetField(index, g_strName_6);
        if (!name)
            break;
        GAME_ITEM *item = &m_items[index];
        SetString(item->m_name, name);
        const char *filename = GetField(index, g_strFilename_7);
        if (filename)
            sscanf(filename, g_strFormatStr_2, item->m_filename);
        const char *description = GetField(index, g_strDescription);
        if (description)
            sscanf(description, g_strFormatStr_3, item->m_description);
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
    if (!m_idf.Open(g_strResourceWorldsSkillsIdf))
        return 0;
    m_skillCount = 0;
    while (1)
    {
        const char *name = m_idf.GetField(index, g_strName_7);
        if (!name)
            break;
        GAME_SKILL *skill = &m_skills[index];
        SetString(skill->m_name, name);
        sscanf(GetField(index, g_strFilename_8), g_strFormatStr_4, skill->m_filename);
        sscanf(GetField(index, g_strUpgradePerPoint), g_strFormatInt_34, &skill->m_upgradePerPoint);
        sscanf(GetField(index, g_strMinValue), g_strFormatInt_35, &skill->m_minValue);
        sscanf(GetField(index, g_strMaxValue), g_strFormatInt_36, &skill->m_maxValue);
        sscanf(GetField(index, g_strText_3), g_strFormatStr_5, skill->m_text);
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
    if (!m_idf.Open(g_strResourceWorldsIslandsXIdf))
        return 0;
    m_islandCount = 0;
    while (1)
    {
        const char *name = m_idf.GetField(index, g_strName_8);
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

int CANNON_WORLD::FindSkill(const char *name)
{
    if (!name)
        return -1;
    for (int i = 0; i < m_skillCount; ++i)
    {
        if (!_strcmpi(m_skills[i].m_name, name))
            return i;
    }
    return -1;
}

void CANNON_WORLD::LoadAll()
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
