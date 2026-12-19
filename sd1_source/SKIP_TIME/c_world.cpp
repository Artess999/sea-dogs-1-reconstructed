#include <windows.h>
#include "game_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "SKIP_TIME.h"

inline const char * SKIP_TIME_WORLD::GetField(int index, const char * name)
{
    strcpy(defaultField, g_0);

    const char * value = m_idf.FindField(index, name);
    if (!value)
        return defaultField;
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

SKIP_TIME_WORLD::SKIP_TIME_WORLD()
{
    nationCount = 0;
    cannonCount = 0;
    unk_25B24 = 0;
    shipMaxClass = 0;
    shipCount = 0;
    unk_2AB34 = 0;
}

SKIP_TIME_WORLD::~SKIP_TIME_WORLD()
{
}

int SKIP_TIME_WORLD::FindShipIndex(const char * name)
{
    if (!name)
        return -1;
    for (int i = 0; i < shipCount; ++i)
    {
        if (_strcmpi(ships[i].m_filename, name) == 0)
            return i;
    }
    return -1;
}

int SKIP_TIME_WORLD::LoadShips()
{
    shipMaxClass = -1;

    if (!m_idf.Open(g_resourceWorlds))
        return 0;

    shipCount = 0;
    memset(ships, 0, sizeof(ships));

    while (1)
    {
        GAME_EDITOR_SHIP * ship = &ships[shipCount];

        if (!m_idf.FindField(shipCount, g_classKey1))
            break;

        sscanf(GetField(shipCount, g_class_0), g_format1, &ship->m_class);
        sscanf(GetField(shipCount, g_name), g_d_0, &ship->m_nameId);
        SetString(ship->m_type, m_idf.FindField(shipCount, g_type));
        sscanf(GetField(shipCount, g_capacity), g_d_1, &ship->m_capacity);
        sscanf(GetField(shipCount, g_maxcrew), g_d_2, &ship->m_maxCrew);
        sscanf(GetField(shipCount, g_mincrew), g_d_3, &ship->m_minCrew);
        sscanf(GetField(shipCount, g_length), g_d_4, &ship->m_length);
        sscanf(GetField(shipCount, g_speedrate), g_formatF1,
               &ship->m_speedRate);
        sscanf(GetField(shipCount, g_turnrate), g_formatF2,
               &ship->m_turnRate);
        sscanf(GetField(shipCount, g_hitpoint), g_d_5, &ship->m_hitPoint);
        sscanf(GetField(shipCount, g_draft), g_dD, &ship->m_draft[0],
               &ship->m_draft[1]);
        sscanf(GetField(shipCount, g_damagemin), g_d_6, &ship->m_damageMin);
        sscanf(GetField(shipCount, g_cannonback), g_dDD,
               &ship->m_cannonBack[0], &ship->m_cannonBack[1],
               &ship->m_cannonBack[2]);
        sscanf(GetField(shipCount, g_cannonforward), g_d_7,
               &ship->m_cannonForward);
        sscanf(GetField(shipCount, g_cannonstotal), g_d_8,
               &ship->m_cannonTotal);
        sscanf(GetField(shipCount, g_buyprice), g_d_9, &ship->m_buyPrice);
        sscanf(GetField(shipCount, g_sellprice), g_d_10, &ship->m_sellPrice);
        sscanf(GetField(shipCount, g_weaponType), g_d_11,
               &ship->m_weaponType);
        sscanf(GetField(shipCount, g_deckcannons), g_dDD_0,
               &ship->m_deckCannons[0], &ship->m_deckCannons[1],
               &ship->m_deckCannons[2]);
        SetString(ship->m_filename, m_idf.FindField(shipCount, g_filename));

        for (int i = 0; i < 3; ++i)
        {
            if (ship->m_deckCannons[i])
                ++ship->m_cannonCount;
        }

        if (ship->m_class > shipMaxClass)
            shipMaxClass = ship->m_class;

        ++shipCount;
    }

    m_idf.Close();
    return shipCount;
}

int SKIP_TIME_WORLD::LoadCannons()
{
    if (!m_idf.Open(g_resourceWorlds_0))
        return 0;

    cannonCount = 0;

    while (1)
    {
        GAME_EDITOR_CANNON * cannon = &cannons[cannonCount];

        const char * name = m_idf.FindField(cannonCount, g_name_0);
        if (!name)
            break;

        SetString(cannon->m_name, name);
        SetString(cannon->m_filename, GetField(cannonCount, g_filename_0));
        sscanf(GetField(cannonCount, g_firerange), g_d_12,
               &cannon->m_fireRange);
        sscanf(GetField(cannonCount, g_damage), g_formatF3, &cannon->m_damage);
        sscanf(GetField(cannonCount, g_reloadtime), g_d_13,
               &cannon->m_reloadTime);
        sscanf(GetField(cannonCount, g_weight), g_d_14, &cannon->m_weight);
        sscanf(GetField(cannonCount, g_price), g_d_15, &cannon->m_price);
        sscanf(GetField(cannonCount, g_params), g_dDDDD,
               &cannon->m_params[0], &cannon->m_params[1],
               &cannon->m_params[2], &cannon->m_params[3],
               &cannon->m_params[4]);
        SetString(cannon->m_filename,
                  m_idf.FindField(cannonCount, g_filename_1));
        ++cannonCount;
    }

    m_idf.Close();
    return cannonCount;
}

int SKIP_TIME_WORLD::LoadNations()
{
    if (!m_idf.Open(g_resourceWorlds_1))
        return 0;

    nationCount = 0;

    while (1)
    {
        GAME_EDITOR_NATION * nation = &nations[nationCount];
        const char * name = m_idf.FindField(nationCount, g_name_1);
        if (!name || !strlen(name))
            break;

        SetString(nation->m_name, name);
        SetString(nation->m_filename,
                  m_idf.FindField(nationCount, g_filename_2));
        SetString(nation->m_text, m_idf.FindField(nationCount, g_text));
        SetString(nation->m_music, m_idf.FindField(nationCount, g_music));
        ++nationCount;
    }

    m_idf.Close();
    return nationCount;
}

int SKIP_TIME_WORLD::LoadOfficers()
{
    if (!m_idf.Open(g_resourceWorlds_2))
        return 0;

    officerCount = 0;

    while (1)
    {
        GAME_EDITOR_OFFICER * officer = &officers[officerCount];

        memset(officer, 0, sizeof(GAME_EDITOR_OFFICER));

        const char * name = m_idf.FindField(officerCount, g_name_2);
        if (!name)
            break;

        SetString(officer->m_name, name);
        sscanf(GetField(officerCount, g_class_1), g_d_16, &officer->m_class);
        sscanf(GetField(officerCount, g_shipclass), g_d_17,
               &officer->m_shipClass);
        sscanf(GetField(officerCount, g_gradation), g_d_18,
               &officer->m_gradation);
        sscanf(GetField(officerCount, g_min), g_d_19, &officer->m_min);
        sscanf(GetField(officerCount, g_max), g_d_20, &officer->m_max);
        sscanf(GetField(officerCount, g_salary), g_d_21, &officer->m_salary);
        SetString(officer->m_text, m_idf.FindField(officerCount, g_text_0));
        SetString(officer->m_noExitsText,
                  m_idf.FindField(officerCount, g_noExitsText));
        sscanf(GetField(officerCount, g_filename_3), g_s, officer->m_filename);
        ++officerCount;
    }

    m_idf.Close();
    return officerCount;
}

int SKIP_TIME_WORLD::LoadItems()
{
    int i = 0;
    memset(items, 0, sizeof(items));

    if (!m_idf.Open(g_resourceWorlds_3))
        return 0;

    itemCount = 0;

    while (1)
    {
        const char * name = m_idf.FindField(i, g_name_3);
        if (!name)
            break;

        GAME_EDITOR_ITEM * item = &items[i];
        SetString(item->m_name, name);

        const char * filename = GetField(i, g_filename_4);
        if (filename)
            sscanf(filename, g_s_0, item->m_filename);

        const char * description = GetField(i, g_description);
        if (description)
            sscanf(description, g_s_1, item->m_description);

        ++i;
        ++itemCount;
    }

    itemCount = i;
    m_idf.Close();
    return i;
}

int SKIP_TIME_WORLD::LoadSkills()
{
    int i = 0;

    if (!m_idf.Open(g_resourceWorlds_4))
        return 0;

    skillCount = 0;

    while (1)
    {
        const char * name = m_idf.FindField(i, g_name_4);
        if (!name)
            break;

        GAME_SKILL * skill = &skills[i];
        SetString(skill->m_name, name);
        sscanf(GetField(i, g_filename_5), g_s_2, skill->m_filename);
        sscanf(GetField(i, g_upgradePerPoin), g_d_22,
               &skill->m_upgradePerPoint);
        sscanf(GetField(i, g_minValue), g_d_23, &skill->m_minValue);
        sscanf(GetField(i, g_maxValue), g_d_24, &skill->m_maxValue);
        sscanf(GetField(i, g_text_1), g_s_3, skill->m_text);
        ++i;
        ++skillCount;
    }

    skillCount = i;
    m_idf.Close();
    return i;
}

int SKIP_TIME_WORLD::LoadIslands()
{
    int i = 0;

    if (!m_idf.Open(g_resourceWorlds_5))
        return 0;

    islandCount = 0;

    while (1)
    {
        const char * name = m_idf.FindField(i, g_name_5);
        if (!name)
            break;

        GAME_EDITOR_ISLAND * island = &islands[i];
        SetString(island->m_name, name);
        SetString(island->m_class, GetField(i, g_class_2));
        sscanf(GetField(i, g_mapCell), g_d_25, &island->m_mapCell);
        sscanf(GetField(i, g_type_0), g_dDD_1, &island->m_type[0],
               &island->m_type[1], &island->m_type[2]);
        SetString(island->m_tradeName, GetField(i, g_tradeName));
        SetString(island->m_town, GetField(i, g_town));
        sscanf(GetField(i, g_nation), g_d_26b, &island->m_nation);

        if (island->m_type[0] <= 0)
            island->m_type[0] = 5;
        if (island->m_type[1] <= 0)
            island->m_type[1] = 5;

        ++i;
        ++islandCount;
    }

    islandCount = i;
    m_idf.Close();
    return i;
}

void SKIP_TIME_WORLD::LoadAll()
{
    if (LoadShips() <= 0)
        OutputDebugStringA(g_errorShips);
    if (LoadCannons() <= 0)
        OutputDebugStringA(g_errorCheckCann);
    if (LoadNations() <= 0)
        OutputDebugStringA(g_errorCheckNati);
    if (LoadOfficers() <= 0)
        OutputDebugStringA(g_errorCheckOffi);
    if (LoadItems() <= 0)
        OutputDebugStringA(g_errorCheckItem);
    if (LoadSkills() <= 0)
        OutputDebugStringA(g_errorCheckSkil);
    if (LoadIslands() <= 0)
        OutputDebugStringA(g_errorCheckIsla);
}
