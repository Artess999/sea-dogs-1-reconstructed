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

    if (!m_idf.Open("RESOURCE\\WORLDS\\ships.idf"))
        return 0;

    m_shipCount = 0;
    memset(m_ships, 0, sizeof(m_ships));

    while (m_shipCount < WORLD_SHIP_CAPACITY)
    {
        GAME_SHIP *ship = &m_ships[m_shipCount];
        memset(ship, 0, sizeof(*ship));

        if (!m_idf.FindField(m_shipCount, "class"))
            break;

        sscanf(GetField(m_shipCount, "class"), "%d", &ship->m_class);
        sscanf(GetField(m_shipCount, "name"), "%d", &ship->m_nameId);
        SetString(ship->m_type, m_idf.FindField(m_shipCount, "type"));
        sscanf(GetField(m_shipCount, "capacity"), "%d", &ship->m_capacity);
        sscanf(GetField(m_shipCount, "maxcrew"), "%d", &ship->m_maxcrew);
        sscanf(GetField(m_shipCount, "mincrew"), "%d", &ship->m_mincrew);
        sscanf(GetField(m_shipCount, "length"), "%d", &ship->m_length);
        sscanf(GetField(m_shipCount, "speedrate"), "%f", &ship->m_speedrate);
        sscanf(GetField(m_shipCount, "turnrate"), "%f", &ship->m_turnrate);
        sscanf(GetField(m_shipCount, "hitpoint"), "%d", &ship->m_hitpoint);
        sscanf(GetField(m_shipCount, "draft"), "%d,%d", &ship->m_draft[0], &ship->m_draft[1]);
        sscanf(GetField(m_shipCount, "damagemin"), "%d", &ship->m_damagemin);
        sscanf(GetField(m_shipCount, "cannonback"), "%d,%d,%d", &ship->m_cannonback[0], &ship->m_cannonback[1],
               &ship->m_cannonback[2]);
        sscanf(GetField(m_shipCount, "cannonforward"), "%d", &ship->m_cannonforward);
        sscanf(GetField(m_shipCount, "cannonstotal"), "%d", &ship->m_cannonstotal);
        sscanf(GetField(m_shipCount, "buyprice"), "%d", &ship->m_buyprice);
        sscanf(GetField(m_shipCount, "sellprice"), "%d", &ship->m_sellprice);
        sscanf(GetField(m_shipCount, "weapon_type"), "%d", &ship->m_weaponType);
        sscanf(GetField(m_shipCount, "deckcannons"), "%d,%d,%d", &ship->m_deckcannons[0], &ship->m_deckcannons[1],
               &ship->m_deckcannons[2]);
        SetString(ship->m_filename, m_idf.FindField(m_shipCount, "filename"));

        for (int deckIndex = 0; deckIndex < GAME_DECK_CANNON_COUNT; ++deckIndex)
        {
            if (ship->m_deckcannons[deckIndex])
                ++ship->m_cannonDeckCount;
        }

        if (ship->m_class > m_maxShipClass)
            m_maxShipClass = ship->m_class;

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
        GAME_CANNON *cannon = &m_cannons[m_cannonCount];
        memset(cannon, 0, sizeof(*cannon));

        const char *name = m_idf.FindField(m_cannonCount, "name");
        if (!name)
            break;

        SetString(cannon->m_name, name);
        SetString(cannon->m_filename, GetField(m_cannonCount, "filename"));
        sscanf(GetField(m_cannonCount, "firerange"), "%f", &cannon->m_firerange);
        sscanf(GetField(m_cannonCount, "damage"), "%f", &cannon->m_damage);
        sscanf(GetField(m_cannonCount, "reloadtime"), "%d", &cannon->m_reloadtime);
        sscanf(GetField(m_cannonCount, "weight"), "%d", &cannon->m_weight);
        sscanf(GetField(m_cannonCount, "price"), "%d", &cannon->m_price);
        sscanf(GetField(m_cannonCount, "params"), "%d,%d,%d,%d,%d", &cannon->m_params[0], &cannon->m_params[1],
               &cannon->m_params[2], &cannon->m_params[3], &cannon->m_params[4]);
        SetString(cannon->m_filename, m_idf.FindField(m_cannonCount, "filename"));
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
        GAME_NATION *nation = &m_nations[m_nationCount];
        memset(nation, 0, sizeof(*nation));
        const char *name = m_idf.FindField(m_nationCount, "name");
        if (!name || !strlen(name))
            break;

        SetString(nation->m_name, name);
        SetString(nation->m_filename, 0);
        SetString(nation->m_text, m_idf.FindField(m_nationCount, "text"));
        SetString(nation->m_music, m_idf.FindField(m_nationCount, "music"));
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

    while (m_officerCount < WORLD_OFFICER_CAPACITY)
    {
        GAME_OFFICER *officer = &m_officers[m_officerCount];

        memset(officer, 0, sizeof(GAME_OFFICER));

        const char *name = m_idf.FindField(m_officerCount, "name");
        if (!name)
            break;

        SetString(officer->m_name, name);
        sscanf(GetField(m_officerCount, "class"), "%d", &officer->m_class);
        sscanf(GetField(m_officerCount, "shipclass"), "%d", &officer->m_shipclass);
        sscanf(GetField(m_officerCount, "gradation"), "%d", &officer->m_gradation);
        sscanf(GetField(m_officerCount, "min"), "%d", &officer->m_min);
        sscanf(GetField(m_officerCount, "max"), "%d", &officer->m_max);
        sscanf(GetField(m_officerCount, "Salary"), "%d", &officer->m_salary);
        SetString(officer->m_text, m_idf.FindField(m_officerCount, "text"));
        SetString(officer->m_noExitsText, m_idf.FindField(m_officerCount, "no_exits_text"));
        sscanf(GetField(m_officerCount, "filename"), "%s", officer->m_filename);
        ++m_officerCount;
    }

    m_idf.Close();
    return m_officerCount;
}

int WORLD_DATA::LoadItems()
{
    int itemIndex = 0;
    memset(m_items, 0, sizeof(m_items));

    if (!m_idf.Open("RESOURCE\\WORLDS\\items.idf"))
        return 0;

    m_itemCount = 0;

    while (itemIndex < WORLD_ITEM_CAPACITY)
    {
        const char *name = m_idf.FindField(itemIndex, "name");
        if (!name)
            break;

        GAME_ITEM *item = &m_items[itemIndex];
        memset(item, 0, sizeof(*item));
        SetString(item->m_name, name);

        const char *filename = GetField(itemIndex, "filename");
        if (filename)
            sscanf(filename, "%s", item->m_filename);

        const char *description = GetField(itemIndex, "description");
        if (description)
            sscanf(description, "%s", item->m_description);

        ++itemIndex;
        ++m_itemCount;
    }

    m_itemCount = itemIndex;
    m_idf.Close();
    return itemIndex;
}

int WORLD_DATA::LoadSkills()
{
    int skillIndex = 0;

    if (!m_idf.Open("RESOURCE\\WORLDS\\skills.idf"))
        return 0;

    m_skillCount = 0;

    while (skillIndex < WORLD_SKILL_CAPACITY)
    {
        const char *name = m_idf.FindField(skillIndex, "name");
        if (!name)
            break;

        GAME_SKILL *skill = &m_skills[skillIndex];
        memset(skill, 0, sizeof(*skill));
        SetString(skill->m_name, name);
        sscanf(GetField(skillIndex, "filename"), "%s", skill->m_filename);
        sscanf(GetField(skillIndex, "upgrade_per_point"), "%d", &skill->m_upgradePerPoint);
        sscanf(GetField(skillIndex, "min_value"), "%d", &skill->m_minValue);
        sscanf(GetField(skillIndex, "max_value"), "%d", &skill->m_maxValue);
        sscanf(GetField(skillIndex, "text"), "%s", skill->m_text);
        ++skillIndex;
        ++m_skillCount;
    }

    m_skillCount = skillIndex;
    m_idf.Close();
    return skillIndex;
}

int WORLD_DATA::LoadIslands()
{
    int islandIndex = 0;

    if (!m_idf.Open("RESOURCE\\WORLDS\\islands_x.idf"))
        return 0;

    m_islandCount = 0;

    while (islandIndex < WORLD_ISLAND_CAPACITY)
    {
        const char *name = m_idf.FindField(islandIndex, "name");
        if (!name)
            break;

        GAME_ISLAND *island = &m_islands[islandIndex];
        memset(island, 0, sizeof(*island));
        SetString(island->m_name, name);
        SetString(island->m_class, GetField(islandIndex, "class"));
        sscanf(GetField(islandIndex, "map_cell"), "%d,%d,%d", &island->m_mapCell, &island->unk_114, &island->unk_118);
        sscanf(GetField(islandIndex, "type"), "%d,%d,%d", &island->m_type[0], &island->m_type[1], &island->m_type[2]);
        SetString(island->m_tradeName, GetField(islandIndex, "trade_name"));
        SetString(island->m_town, GetField(islandIndex, "town"));
        sscanf(GetField(islandIndex, "nation"), "%d", &island->m_nation);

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

void WORLD_DATA::CheckAll()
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

int WORLD_DATA::FindShip(const char *name)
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

int WORLD_DATA::FindIsland(const char *name)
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
