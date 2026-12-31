#include <windows.h>
#include "game_data.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "STATUS.h"

extern char g_strZero[2];

IDF::~IDF()
{
    if (m_hFile)
        CloseHandle(m_hFile);
    if (m_offsets)
        free(m_offsets);
    if (m_keys)
        free(m_keys);
    m_offsets = 0;
    m_keys = 0;
    m_hFile = 0;
    m_cacheCount = 0;
    m_cacheNext = 0;
}

BOOL IDF::Open(const char *filename)
{
    m_hFile = CreateFileA(filename, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (m_hFile == INVALID_HANDLE_VALUE)
        return 0;
    if (!m_hFile)
        goto fail;

    SetFilePointer(m_hFile, 0, NULL, FILE_BEGIN);
    DWORD bytesRead;
    if (!ReadFile(m_hFile, &m_header0, sizeof(m_header0) + sizeof(m_recordCount) + sizeof(m_header2), &bytesRead, NULL))
        goto fail;
    if (!LoadIndex())
        return 0;

    strcpy(m_filename, filename);
    m_currentRecord = IDF_INVALID_RECORD;
    m_cacheCount = 0;
    m_cacheNext = 0;
    return 1;

fail:
    return 0;
}

BOOL IDF::LoadIndex()
{
    if (m_offsets)
        free(m_offsets);
    if (m_keys)
        free(m_keys);

    m_offsets = (dword *)malloc(sizeof(dword) * m_recordCount);
    if (!m_offsets)
        return 0;
    m_keys = (dword *)malloc(sizeof(dword) * m_recordCount);
    if (!m_keys)
        return 0;

    SetFilePointer(m_hFile, sizeof(m_header0) + sizeof(m_recordCount) + sizeof(m_header2), NULL, FILE_BEGIN);
    dword pos = sizeof(m_header0) + sizeof(m_recordCount) + sizeof(m_header2);
    for (int i = 0; i < m_recordCount; ++i)
    {
        m_offsets[i] = pos;
        LoadRecord(i);
        m_keys[i] = m_fields[0].id;
        pos += sizeof(IDF_FIELD) * m_fieldCount + sizeof(dword);
        SetFilePointer(m_hFile, pos, NULL, FILE_BEGIN);
    }
    return 1;
}

BOOL IDF::LoadRecord(int recordIndex)
{
    if (!m_hFile)
        return 0;
    if (recordIndex >= m_recordCount)
        return 0;
    if (!m_offsets)
        return 0;

    if (m_cacheEnabled)
    {
        for (int i = 0; i < m_cacheCount; ++i)
        {
            if (m_cacheIds[i] == recordIndex)
            {
                m_fieldCount = m_cache[i].fieldCount;
                memcpy(m_fields, m_cache[i].fields, sizeof(IDF_FIELD) * m_fieldCount);
                return 1;
            }
        }
    }

    SetFilePointer(m_hFile, m_offsets[recordIndex], NULL, FILE_BEGIN);
    DWORD bytesRead;
    if (!ReadFile(m_hFile, &m_fieldCount, sizeof(m_fieldCount), &bytesRead, NULL))
        return 0;
    if (m_fieldCount > (int)(sizeof(m_fields) / sizeof(m_fields[0])))
        m_fieldCount = (int)(sizeof(m_fields) / sizeof(m_fields[0]));
    if (!ReadFile(m_hFile, m_fields, sizeof(IDF_FIELD) * m_fieldCount, &bytesRead, NULL))
        return 0;

    m_currentRecord = recordIndex;
    if (m_cacheEnabled)
    {
        m_cache[m_cacheNext].fieldCount = m_fieldCount;
        memcpy(m_cache[m_cacheNext].fields, m_fields, sizeof(IDF_FIELD) * m_fieldCount);
        m_cacheIds[m_cacheNext] = recordIndex;
        if (m_cacheCount < (int)(sizeof(m_cache) / sizeof(m_cache[0])))
            ++m_cacheCount;
        ++m_cacheNext;
        if (m_cacheNext >= (int)(sizeof(m_cache) / sizeof(m_cache[0])))
            m_cacheNext = 0;
    }
    return 1;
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

const char *WORLD_DATA::GetField(int recordIndex, const char *name)
{
    strcpy(m_scratch, g_strZero);
    const char *fieldValue = m_idf.FindField(recordIndex, name);
    if (!fieldValue)
        return m_scratch;
    return fieldValue;
}

int WORLD_DATA::LoadShips()
{
    m_maxShipClass = -1;

    if (!m_idf.Open("RESOURCE\\WORLDS\\ships.idf"))
        return 0;

    m_shipCount = 0;
    memset(m_ships, 0, sizeof(m_ships));

    while (1)
    {
        GAME_SHIP *ship = &m_ships[m_shipCount];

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

        for (int i = 0; i < (int)(sizeof(ship->m_deckcannons) / sizeof(ship->m_deckcannons[0])); ++i)
        {
            if (ship->m_deckcannons[i])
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

    while (1)
    {
        GAME_CANNON *cannon = &m_cannons[m_cannonCount];

        const char *name = m_idf.FindField(m_cannonCount, "name");
        if (!name)
            break;

        SetString(cannon->m_name, name);
        SetString(cannon->m_filename, GetField(m_cannonCount, "filename"));
        sscanf(GetField(m_cannonCount, "firerange"), "%d", &cannon->m_firerange);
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

    while (1)
    {
        GAME_NATION *nation = &m_nations[m_nationCount];
        const char *name = m_idf.FindField(m_nationCount, "name");
        if (!name || !strlen(name))
            break;

        SetString(nation->m_name, name);
        SetString(nation->m_filename, m_idf.FindField(m_nationCount, "filename"));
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

    while (1)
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
    int i = 0;
    memset(m_items, 0, sizeof(m_items));

    if (!m_idf.Open("RESOURCE\\WORLDS\\items.idf"))
        return 0;

    m_itemCount = 0;

    while (1)
    {
        const char *name = m_idf.FindField(i, "name");
        if (!name)
            break;

        GAME_ITEM *item = &m_items[i];
        SetString(item->m_name, name);

        const char *filename = GetField(i, "filename");
        if (filename)
            sscanf(filename, "%s", item->m_filename);

        const char *description = GetField(i, "description");
        if (description)
            sscanf(description, "%s", item->m_description);

        ++i;
        ++m_itemCount;
    }

    m_itemCount = i;
    m_idf.Close();
    return i;
}

int WORLD_DATA::LoadSkills()
{
    int i = 0;

    if (!m_idf.Open("RESOURCE\\WORLDS\\skills.idf"))
        return 0;

    m_skillCount = 0;

    while (1)
    {
        const char *name = m_idf.FindField(i, "name");
        if (!name)
            break;

        GAME_SKILL *skill = &m_skills[i];
        SetString(skill->m_name, name);
        sscanf(GetField(i, "filename"), "%s", skill->m_filename);
        sscanf(GetField(i, "upgrade_per_point"), "%d", &skill->m_upgradePerPoint);
        sscanf(GetField(i, "min_value"), "%d", &skill->m_minValue);
        sscanf(GetField(i, "max_value"), "%d", &skill->m_maxValue);
        sscanf(GetField(i, "text"), "%s", skill->m_text);
        ++i;
        ++m_skillCount;
    }

    m_skillCount = i;
    m_idf.Close();
    return i;
}

int WORLD_DATA::LoadIslands()
{
    int i = 0;

    if (!m_idf.Open("RESOURCE\\WORLDS\\islands_x.idf"))
        return 0;

    m_islandCount = 0;

    while (1)
    {
        const char *name = m_idf.FindField(i, "name");
        if (!name)
            break;

        GAME_ISLAND *island = &m_islands[i];
        SetString(island->m_name, name);
        SetString(island->m_class, GetField(i, "class"));
        sscanf(GetField(i, "map_cell"), "%d", &island->m_mapCell);
        sscanf(GetField(i, "type"), "%d,%d,%d", &island->m_type[0], &island->m_type[1], &island->m_type[2]);
        SetString(island->m_tradeName, GetField(i, "trade_name"));
        SetString(island->m_town, GetField(i, "town"));
        sscanf(GetField(i, "nation"), "%d", &island->m_nation);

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

int WORLD_DATA::FindSkill(const char *name)
{
    if (!name)
        return -1;
    for (int i = 0; i < m_skillCount; ++i)
    {
        if (_strcmpi(m_skills[i].m_name, name) == 0)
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
        if (_strcmpi(m_islands[i].m_name, name) == 0)
            return i;
    }
    return -1;
}
