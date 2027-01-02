#include <windows.h>
#include "game_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "NAVIGATOR.h"
#include "NAVIGATOR_data.h"

inline const char *WORLD_DATA::GetField(int recordIndex, const char *name)
{
    strcpy(m_scratch, g_defaultFieldValue);
    const char *fieldValue = m_idf.FindField(recordIndex, name);
    if (!fieldValue)
        return m_scratch;
    return fieldValue;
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

WORLD_DATA::WORLD_DATA()
{
    memset(m_ships, 0, sizeof(m_ships));
    memset(m_cannons, 0, sizeof(m_cannons));
    memset(m_nations, 0, sizeof(m_nations));
    memset(m_islands, 0, sizeof(m_islands));
    memset(m_officers, 0, sizeof(m_officers));
    memset(m_items, 0, sizeof(m_items));
    memset(m_skills, 0, sizeof(m_skills));
    memset(m_scratch, 0, sizeof(m_scratch));
    m_nationCount = 0;
    m_cannonCount = 0;
    unk_25B24 = 0;
    m_maxShipClass = 0;
    m_shipCount = 0;
    m_islandCount = 0;
    m_officerCount = 0;
    m_itemCount = 0;
    m_skillCount = 0;
    unk_2AB34 = 0;
}

WORLD_DATA::~WORLD_DATA()
{
}

int WORLD_DATA::LoadShips()
{
    m_maxShipClass = -1;
    if (!m_idf.Open("RESOURCE\\WORLDS\\ships.idf"))
        return 0;
    m_shipCount = 0;
    memset(m_ships, 0, sizeof(m_ships));
    while (m_shipCount < WORLD_SHIP_CAPACITY)
    {
        GAME_SHIP *record = &m_ships[m_shipCount];
        memset(record, 0, sizeof(*record));
        if (!m_idf.FindField(m_shipCount, "class"))
            break;
        sscanf(GetField(m_shipCount, "class"), "%d", &record->m_class);
        sscanf(GetField(m_shipCount, "name"), "%d", &record->m_nameId);
        SetString(record->m_type, m_idf.FindField(m_shipCount, "type"));
        sscanf(GetField(m_shipCount, "capacity"), "%d", &record->m_capacity);
        sscanf(GetField(m_shipCount, "maxcrew"), "%d", &record->m_maxcrew);
        sscanf(GetField(m_shipCount, "mincrew"), "%d", &record->m_mincrew);
        sscanf(GetField(m_shipCount, "length"), "%d", &record->m_length);
        sscanf(GetField(m_shipCount, "speedrate"), "%f", &record->m_speedrate);
        sscanf(GetField(m_shipCount, "turnrate"), "%f", &record->m_turnrate);
        sscanf(GetField(m_shipCount, "hitpoint"), "%d", &record->m_hitpoint);
        sscanf(GetField(m_shipCount, "draft"), "%d,%d", &record->m_draft[0], &record->m_draft[1]);
        sscanf(GetField(m_shipCount, "damagemin"), "%d", &record->m_damagemin);
        sscanf(GetField(m_shipCount, "cannonback"), "%d,%d,%d", &record->m_cannonback[0], &record->m_cannonback[1],
               &record->m_cannonback[2]);
        sscanf(GetField(m_shipCount, "cannonforward"), "%d", &record->m_cannonforward);
        sscanf(GetField(m_shipCount, "cannonstotal"), "%d", &record->m_cannonstotal);
        sscanf(GetField(m_shipCount, "buyprice"), "%d", &record->m_buyprice);
        sscanf(GetField(m_shipCount, "sellprice"), "%d", &record->m_sellprice);
        sscanf(GetField(m_shipCount, "weapon_type"), "%d", &record->m_weaponType);
        sscanf(GetField(m_shipCount, "deckcannons"), "%d,%d,%d", &record->m_deckcannons[0], &record->m_deckcannons[1],
               &record->m_deckcannons[2]);
        SetString(record->m_filename, m_idf.FindField(m_shipCount, "filename"));
        for (int i = 0; i < GAME_DECK_CANNON_COUNT; ++i)
        {
            if (record->m_deckcannons[i])
                ++record->m_cannonDeckCount;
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
    if (!m_idf.Open("RESOURCE\\WORLDS\\cannons.idf"))
        return 0;
    m_cannonCount = 0;
    while (m_cannonCount < WORLD_CANNON_CAPACITY)
    {
        GAME_CANNON *record = &m_cannons[m_cannonCount];
        memset(record, 0, sizeof(*record));
        const char *name = m_idf.FindField(m_cannonCount, "name");
        if (!name)
            break;
        SetString(record->m_name, name);
        SetString(record->m_filename, GetField(m_cannonCount, "filename"));
        sscanf(GetField(m_cannonCount, "firerange"), "%f", &record->m_firerange);
        sscanf(GetField(m_cannonCount, "damage"), "%f", &record->m_damage);
        sscanf(GetField(m_cannonCount, "reloadtime"), "%d", &record->m_reloadtime);
        sscanf(GetField(m_cannonCount, "weight"), "%d", &record->m_weight);
        sscanf(GetField(m_cannonCount, "price"), "%d", &record->m_price);
        sscanf(GetField(m_cannonCount, "params"), "%d,%d,%d,%d,%d", &record->m_params[0], &record->m_params[1],
               &record->m_params[2], &record->m_params[3], &record->m_params[4]);
        SetString(record->m_filename, m_idf.FindField(m_cannonCount, "filename"));
        ++m_cannonCount;
    }
    m_idf.Close();
    return m_cannonCount;
}

int WORLD_DATA::LoadNations()
{
    if (!m_idf.Open("RESOURCE\\WORLDS\\nations.idf"))
        return 0;
    m_nationCount = 0;
    while (m_nationCount < WORLD_NATION_CAPACITY)
    {
        GAME_NATION *record = &m_nations[m_nationCount];
        memset(record, 0, sizeof(*record));
        const char *name = m_idf.FindField(m_nationCount, "name");
        if (!name || !strlen(name))
            break;
        SetString(record->m_name, name);
        SetString(record->m_filename, 0);
        SetString(record->m_text, m_idf.FindField(m_nationCount, "text"));
        SetString(record->m_music, m_idf.FindField(m_nationCount, "music"));
        ++m_nationCount;
    }
    m_idf.Close();
    return m_nationCount;
}

int WORLD_DATA::LoadOfficers()
{
    if (!m_idf.Open("RESOURCE\\WORLDS\\officer.idf"))
        return 0;
    m_officerCount = 0;
    while (m_officerCount < (int)(WORLD_OFFICER_CAPACITY))
    {
        const char *name = m_idf.FindField(m_officerCount, "name");
        if (!name)
            break;
        GAME_OFFICER *record = &m_officers[m_officerCount];
        memset(record, 0, sizeof(*record));
        SetString(record->m_name, name);
        sscanf(GetField(m_officerCount, "class"), "%d", &record->m_class);
        sscanf(GetField(m_officerCount, "shipclass"), "%d", &record->m_shipclass);
        sscanf(GetField(m_officerCount, "gradation"), "%d", &record->m_gradation);
        sscanf(GetField(m_officerCount, "min"), "%d", &record->m_min);
        sscanf(GetField(m_officerCount, "max"), "%d", &record->m_max);
        sscanf(GetField(m_officerCount, "Salary"), "%d", &record->m_salary);
        SetString(record->m_text, m_idf.FindField(m_officerCount, "text"));
        SetString(record->m_noExitsText, m_idf.FindField(m_officerCount, "no_exits_text"));
        sscanf(GetField(m_officerCount, "filename"), "%s", record->m_filename);
        ++m_officerCount;
    }
    m_idf.Close();
    return m_officerCount;
}

int WORLD_DATA::LoadItems()
{
    int index = 0;
    memset(m_items, 0, sizeof(m_items));
    if (!m_idf.Open("RESOURCE\\WORLDS\\items.idf"))
        return 0;
    m_itemCount = 0;
    while (index < WORLD_ITEM_CAPACITY)
    {
        const char *name = m_idf.FindField(index, "name");
        if (!name)
            break;
        GAME_ITEM *item = &m_items[index];
        memset(item, 0, sizeof(*item));
        SetString(item->m_name, name);
        const char *filename = GetField(index, "filename");
        if (filename)
            sscanf(filename, "%s", item->m_filename);
        const char *description = GetField(index, "description");
        if (description)
            sscanf(description, "%s", item->m_description);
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
    if (!m_idf.Open("RESOURCE\\WORLDS\\skills.idf"))
        return 0;
    m_skillCount = 0;
    while (index < WORLD_SKILL_CAPACITY)
    {
        const char *name = m_idf.FindField(index, "name");
        if (!name)
            break;
        GAME_SKILL *skill = &m_skills[index];
        memset(skill, 0, sizeof(*skill));
        SetString(skill->m_name, name);
        sscanf(GetField(index, "filename"), "%s", skill->m_filename);
        sscanf(GetField(index, "upgrade_per_point"), "%d", &skill->m_upgradePerPoint);
        sscanf(GetField(index, "min_value"), "%d", &skill->m_minValue);
        sscanf(GetField(index, "max_value"), "%d", &skill->m_maxValue);
        sscanf(GetField(index, "text"), "%s", skill->m_text);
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
    if (!m_idf.Open("RESOURCE\\WORLDS\\islands_x.idf"))
        return 0;
    m_islandCount = 0;
    while (index < WORLD_ISLAND_CAPACITY)
    {
        const char *name = m_idf.FindField(index, "name");
        if (!name)
            break;
        GAME_ISLAND *island = &m_islands[index];
        memset(island, 0, sizeof(*island));
        SetString(island->m_name, name);
        SetString(island->m_class, GetField(index, "class"));
        sscanf(GetField(index, "map_cell"), "%d,%d,%d", &island->m_mapCell, &island->unk_114, &island->unk_118);
        sscanf(GetField(index, "type"), "%d,%d,%d", &island->m_type[0], &island->m_type[1], &island->m_type[2]);
        SetString(island->m_tradeName, GetField(index, "trade_name"));
        SetString(island->m_town, GetField(index, "town"));
        sscanf(GetField(index, "nation"), "%d", &island->m_nation);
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

int WORLD_DATA::RandomShip(int shipClass, int selectAny)
{
    int indices[128];
    int count = 0;
    if (selectAny)
    {
        for (int i = 0; i < m_shipCount; ++i)
        {
            if (m_ships[i].m_nameId & 2)
                indices[count++] = i;
        }
    }
    else
    {
        for (int j = 0; j < m_shipCount; ++j)
        {
            if (m_ships[j].m_class == shipClass && (m_ships[j].m_nameId & 1))
                indices[count++] = j;
        }
    }
    if (count > 0)
        return indices[rand() % count];
    return -1;
}

void WORLD_DATA::LoadAll()
{
    if (LoadShips() <= 0)
        OutputDebugStringA("ERROR: Check ships.idf\n");
    if (LoadCannons() <= 0)
        OutputDebugStringA("ERROR: Check cannons.idf\n");
    if (LoadNations() <= 0)
        OutputDebugStringA("ERROR: Check Nations.idf\n");
    if (LoadOfficers() <= 0)
        OutputDebugStringA("ERROR: Check officers.idf\n");
    if (LoadItems() <= 0)
        OutputDebugStringA("ERROR: Check items.idf\n");
    if (LoadSkills() <= 0)
        OutputDebugStringA("ERROR: Check skills.idf\n");
    if (LoadIslands() <= 0)
        OutputDebugStringA("ERROR: Check islands_x.idf\n");
}
