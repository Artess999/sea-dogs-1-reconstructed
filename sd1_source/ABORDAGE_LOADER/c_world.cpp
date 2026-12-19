#include <windows.h>
#include "game_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ABORDAGE_LOADER.h"

// Module strings in reference .data order.
static char g_resourceWorlds[26] = "RESOURCE\\WORLDS\\ships.idf";
static char g_classKey1[6] = "class";
static char g_format1[3] = "%d";
static char g_class_0[6] = "class";
static char g_d_0[3] = "%d";
static char g_name[5] = "name";
static char g_type[5] = "type";
static char g_d_1[3] = "%d";
static char g_capacity[9] = "capacity";
static char g_d_2[3] = "%d";
static char g_maxcrew[8] = "maxcrew";
static char g_d_3[3] = "%d";
static char g_mincrew[8] = "mincrew";
static char g_d_4[3] = "%d";
static char g_length[7] = "length";
static char g_formatF1[3] = "%f";
static char g_speedrate[10] = "speedrate";
static char g_formatF2[3] = "%f";
static char g_turnrate[9] = "turnrate";
static char g_d_5[3] = "%d";
static char g_hitpoint[9] = "hitpoint";
static char g_dD[6] = "%d,%d";
static char g_draft[6] = "draft";
static char g_d_6[3] = "%d";
static char g_damagemin[10] = "damagemin";
static char g_dDD[9] = "%d,%d,%d";
static char g_cannonback[11] = "cannonback";
static char g_d_7[3] = "%d";
static char g_cannonforward[14] = "cannonforward";
static char g_d_8[3] = "%d";
static char g_cannonstotal[13] = "cannonstotal";
static char g_d_9[3] = "%d";
static char g_buyprice[9] = "buyprice";
static char g_d_10[3] = "%d";
static char g_sellprice[10] = "sellprice";
static char g_d_11[3] = "%d";
static char g_weaponType[12] = "weapon_type";
static char g_dDD_0[9] = "%d,%d,%d";
static char g_deckcannons[12] = "deckcannons";
static char g_filename[9] = "filename";
static char g_resourceWorlds_0[28] = "RESOURCE\\WORLDS\\cannons.idf";
static char g_name_0[5] = "name";
static char g_filename_0[9] = "filename";
static char g_d_12[3] = "%d";
static char g_firerange[10] = "firerange";
static char g_formatF3[3] = "%f";
static char g_damage[7] = "damage";
static char g_d_13[3] = "%d";
static char g_reloadtime[11] = "reloadtime";
static char g_d_14[3] = "%d";
static char g_weight[7] = "weight";
static char g_d_15[3] = "%d";
static char g_price[6] = "price";
static char g_dDDDD[15] = "%d,%d,%d,%d,%d";
static char g_params[7] = "params";
static char g_filename_1[9] = "filename";
static char g_resourceWorlds_1[28] = "RESOURCE\\WORLDS\\nations.idf";
static char g_name_1[5] = "name";
static char g_filename_2[9] = "filename";
static char g_text[5] = "text";
static char g_music[6] = "music";
static char g_resourceWorlds_2[28] = "RESOURCE\\WORLDS\\officer.idf";
static char g_name_2[5] = "name";
static char g_d_16[3] = "%d";
static char g_class_1[6] = "class";
static char g_d_17[3] = "%d";
static char g_shipclass[10] = "shipclass";
static char g_d_18[3] = "%d";
static char g_gradation[10] = "gradation";
static char g_d_19[3] = "%d";
static char g_min[4] = "min";
static char g_d_20[3] = "%d";
static char g_max[4] = "max";
static char g_d_21[3] = "%d";
static char g_salary[7] = "Salary";
static char g_text_0[5] = "text";
static char g_noExitsText[14] = "no_exits_text";
static char g_s[3] = "%s";
static char g_filename_3[9] = "filename";
static char g_0[2] = "0";
static char g_resourceWorlds_3[26] = "RESOURCE\\WORLDS\\items.idf";
static char g_name_3[5] = "name";
static char g_filename_4[9] = "filename";
static char g_s_0[3] = "%s";
static char g_description[12] = "description";
static char g_s_1[3] = "%s";
static char g_resourceWorlds_4[27] = "RESOURCE\\WORLDS\\skills.idf";
static char g_name_4[5] = "name";
static char g_s_2[3] = "%s";
static char g_filename_5[9] = "filename";
static char g_d_22[3] = "%d";
static char g_upgradePerPoin[18] = "upgrade_per_point";
static char g_d_23[3] = "%d";
static char g_minValue[10] = "min_value";
static char g_d_24[3] = "%d";
static char g_maxValue[10] = "max_value";
static char g_s_3[3] = "%s";
static char g_text_1[5] = "text";
static char g_resourceWorlds_5[30] = "RESOURCE\\WORLDS\\islands_x.idf";
static char g_name_5[5] = "name";
static char g_class_2[6] = "class";
static char g_d_25[3] = "%d";
static char g_mapCell[9] = "map_cell";
static char g_dDD_1[9] = "%d,%d,%d";
static char g_type_0[5] = "type";
static char g_tradeName[11] = "trade_name";
static char g_town[5] = "town";
static char g_d_26[3] = "%d";
static char g_nation[7] = "nation";
static char g_errorShips[24] = "ERROR: Check ships.idf\n";
static char g_errorCheckCann[26] = "ERROR: Check cannons.idf\n";
static char g_errorCheckNati[26] = "ERROR: Check Nations.idf\n";
static char g_errorCheckOffi[27] = "ERROR: Check officers.idf\n";
static char g_errorCheckItem[24] = "ERROR: Check items.idf\n";
static char g_errorCheckSkil[25] = "ERROR: Check skills.idf\n";
static char g_errorCheckIsla[28] = "ERROR: Check islands_x.idf\n";

static void __fastcall SetString(char * dst, const char * src)
{
    if (dst)
    {
        if (src)
            strcpy(dst, src);
        else
            *dst = 0;
    }
}

ABORDAGE_LOADER_WORLD::ABORDAGE_LOADER_WORLD()
{
    nationCount = 0;
    cannonCount = 0;
    unk_25B24 = 0;
    shipMaxClass = 0;
    shipCount = 0;
    unk_2AB34 = 0;
}

ABORDAGE_LOADER_WORLD::~ABORDAGE_LOADER_WORLD()
{
}

const char * ABORDAGE_LOADER_WORLD::GetField(int index, const char * name)
{
    strcpy(defaultField, g_0);

    const char * value = m_idf.FindField(index, name);

    if (!value)
        return defaultField;

    return value;
}

int ABORDAGE_LOADER_WORLD::LoadShips()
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

int ABORDAGE_LOADER_WORLD::LoadCannons()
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

int ABORDAGE_LOADER_WORLD::LoadNations()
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

int ABORDAGE_LOADER_WORLD::LoadOfficers()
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

int ABORDAGE_LOADER_WORLD::LoadItems()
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

int ABORDAGE_LOADER_WORLD::LoadSkills()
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

int ABORDAGE_LOADER_WORLD::LoadIslands()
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
        sscanf(GetField(i, g_nation), g_d_26, &island->m_nation);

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

void ABORDAGE_LOADER_WORLD::LoadAll()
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
