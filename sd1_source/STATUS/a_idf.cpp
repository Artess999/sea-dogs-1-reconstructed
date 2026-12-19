#include <windows.h>
#include "game_data.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "STATUS.h"

// 0x10001130
STATUS_IDF::~STATUS_IDF()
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

// 0x100011A0
BOOL STATUS_IDF::Open(const char * filename)
{
    m_hFile = CreateFileA(filename, GENERIC_READ, FILE_SHARE_READ, NULL,
                          OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (m_hFile == INVALID_HANDLE_VALUE)
        return 0;
    if (!m_hFile)
        return 0;

    SetFilePointer(m_hFile, 0, NULL, FILE_BEGIN);
    DWORD bytesRead;
    if (!ReadFile(m_hFile, &m_header0, 12, &bytesRead, NULL))
        return 0;
    if (!LoadIndex())
        return 0;

    strcpy(m_filename, filename);
    m_currentRecord = (dword)-1;
    m_cacheCount = 0;
    m_cacheNext = 0;
    return 1;
}

// 0x10001270
void STATUS_IDF::Close()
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

// 0x100012D0
BOOL STATUS_IDF::LoadIndex()
{
    if (m_offsets)
        free(m_offsets);
    if (m_keys)
        free(m_keys);

    m_offsets = (dword *)malloc(4 * m_recordCount);
    if (!m_offsets)
        return 0;
    m_keys = (dword *)malloc(4 * m_recordCount);
    if (!m_keys)
        return 0;

    SetFilePointer(m_hFile, 12, NULL, FILE_BEGIN);
    dword pos = 12;
    for (int i = 0; i < m_recordCount; ++i)
    {
        m_offsets[i] = pos;
        LoadRecord(i);
        m_keys[i] = m_fields[0].unk_00;
        pos += 132 * m_fieldCount + 4;
        SetFilePointer(m_hFile, pos, NULL, FILE_BEGIN);
    }
    return 1;
}

// 0x100013A0
BOOL STATUS_IDF::LoadRecord(int index)
{
    if (!m_hFile)
        return 0;
    if (index >= m_recordCount)
        return 0;
    if (!m_offsets)
        return 0;

    if (m_cacheEnabled)
    {
        for (int i = 0; i < m_cacheCount; ++i)
        {
            if ((int)m_cacheIds[i] == index)
            {
                m_fieldCount = m_cache[i].fieldCount;
                memcpy(m_fields, m_cache[i].fields, 132 * m_fieldCount);
                return 1;
            }
        }
    }

    SetFilePointer(m_hFile, m_offsets[index], NULL, FILE_BEGIN);
    DWORD bytesRead;
    if (!ReadFile(m_hFile, &m_fieldCount, 4, &bytesRead, NULL))
        return 0;
    if (m_fieldCount > 32)
        m_fieldCount = 32;
    if (!ReadFile(m_hFile, m_fields, 132 * m_fieldCount, &bytesRead, NULL))
        return 0;

    m_currentRecord = (dword)index;
    if (m_cacheEnabled)
    {
        m_cache[m_cacheNext].fieldCount = m_fieldCount;
        memcpy(m_cache[m_cacheNext].fields, m_fields, 132 * m_fieldCount);
        m_cacheIds[m_cacheNext] = (dword)index;
        if (m_cacheCount < 32)
            ++m_cacheCount;
        ++m_cacheNext;
        if (m_cacheNext >= 32)
            m_cacheNext = 0;
    }
    return 1;
}

// 0x10002B20
STATUS_DATA::STATUS_DATA()
{
    // m_idf is constructed first (vtable 0x1001d144).
    m_nationCount = 0;
    m_cannonCount = 0;
    m_25B24 = 0;
    m_maxShipClass = 0;
    m_shipCount = 0;
    unk_2AB34 = 0;
}

// ---------------------------------------------------------------------------
// STATUS_DATA
// ---------------------------------------------------------------------------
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

const char * STATUS_DATA::GetField(int index, const char * name)
{
    strcpy(m_scratch, a0);
    const char * value = m_idf.FindField(index, name);
    if (!value)
        return m_scratch;
    return value;
}

// 0x10002B70
int STATUS_DATA::LoadShips()
{
    m_maxShipClass = -1;

    if (!m_idf.Open(aResourceWorlds))
        return 0;

    m_shipCount = 0;
    memset(m_ships, 0, sizeof(m_ships));

    while (1)
    {
        GAME_SHIP * ship = &m_ships[m_shipCount];

        if (!m_idf.FindField(m_shipCount, String1))
            break;

        sscanf(GetField(m_shipCount, aClass_0), aD, &ship->m_class);
        sscanf(GetField(m_shipCount, aName), aD_0, &ship->m_nameId);
        SetString(ship->m_type, m_idf.FindField(m_shipCount, aType));
        sscanf(GetField(m_shipCount, aCapacity), aD_1, &ship->m_capacity);
        sscanf(GetField(m_shipCount, aMaxcrew), aD_2, &ship->m_maxcrew);
        sscanf(GetField(m_shipCount, aMincrew), aD_3, &ship->m_mincrew);
        sscanf(GetField(m_shipCount, aLength), aD_4, &ship->m_length);
        sscanf(GetField(m_shipCount, aSpeedrate), g_fmtF_213ac,
               &ship->m_speedrate);
        sscanf(GetField(m_shipCount, aTurnrate), g_fmtF_213bc,
               &ship->m_turnrate);
        sscanf(GetField(m_shipCount, aHitpoint), aD_5, &ship->m_hitpoint);
        sscanf(GetField(m_shipCount, aDraft), aDD, &ship->m_draft[0],
               &ship->m_draft[1]);
        sscanf(GetField(m_shipCount, aDamagemin), aD_6, &ship->m_damagemin);
        sscanf(GetField(m_shipCount, aCannonback), aDDD,
               &ship->m_cannonback[0], &ship->m_cannonback[1],
               &ship->m_cannonback[2]);
        sscanf(GetField(m_shipCount, aCannonforward), aD_7,
               &ship->m_cannonforward);
        sscanf(GetField(m_shipCount, aCannonstotal), aD_8,
               &ship->m_cannonstotal);
        sscanf(GetField(m_shipCount, aBuyprice), aD_9, &ship->m_buyprice);
        sscanf(GetField(m_shipCount, aSellprice), aD_10, &ship->m_sellprice);
        sscanf(GetField(m_shipCount, aWeaponType), aD_11,
               &ship->m_weaponType);
        sscanf(GetField(m_shipCount, aDeckcannons), aDDD_0,
               &ship->m_deckcannons[0], &ship->m_deckcannons[1],
               &ship->m_deckcannons[2]);
        SetString(ship->m_filename, m_idf.FindField(m_shipCount, aFilename));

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

// 0x100032D0
int STATUS_DATA::LoadCannons()
{
    if (!m_idf.Open(aResourceWorlds_0))
        return 0;

    m_cannonCount = 0;

    while (1)
    {
        GAME_CANNON * cannon = &m_cannons[m_cannonCount];

        const char * name = m_idf.FindField(m_cannonCount, aName_0);
        if (!name)
            break;

        SetString(cannon->m_name, name);
        SetString(cannon->m_filename, GetField(m_cannonCount, aFilename_0));
        sscanf(GetField(m_cannonCount, aFirerange), aD_12,
               &cannon->m_firerange);
        sscanf(GetField(m_cannonCount, aDamage), g_fmtF_214d0,
               &cannon->m_damage);
        sscanf(GetField(m_cannonCount, aReloadtime), aD_13,
               &cannon->m_reloadtime);
        sscanf(GetField(m_cannonCount, aWeight), aD_14, &cannon->m_weight);
        sscanf(GetField(m_cannonCount, aPrice), aD_15, &cannon->m_price);
        sscanf(GetField(m_cannonCount, aParams), aDDDDD,
               &cannon->m_params[0], &cannon->m_params[1],
               &cannon->m_params[2], &cannon->m_params[3],
               &cannon->m_params[4]);
        SetString(cannon->m_filename,
                  m_idf.FindField(m_cannonCount, aFilename_1));
        ++m_cannonCount;
    }

    m_idf.Close();
    return m_cannonCount;
}

// 0x10003630
int STATUS_DATA::LoadNations()
{
    if (!m_idf.Open(aResourceWorlds_1))
        return 0;

    m_nationCount = 0;

    while (1)
    {
        GAME_NATION * nation = &m_nations[m_nationCount];
        const char * name = m_idf.FindField(m_nationCount, aName_1);
        if (!name || !strlen(name))
            break;

        SetString(nation->m_name, name);
        SetString(nation->m_filename,
                  m_idf.FindField(m_nationCount, aFilename_2));
        SetString(nation->m_text, m_idf.FindField(m_nationCount, aText));
        SetString(nation->m_music, m_idf.FindField(m_nationCount, aMusic));
        ++m_nationCount;
    }

    m_idf.Close();
    return m_nationCount;
}

// 0x100037B0
int STATUS_DATA::LoadOfficers()
{
    if (!m_idf.Open(aResourceWorlds_2))
        return 0;

    m_officerCount = 0;

    while (1)
    {
        GAME_OFFICER * officer = &m_officers[m_officerCount];

        memset(officer, 0, sizeof(GAME_OFFICER));

        const char * name = m_idf.FindField(m_officerCount, aName_2);
        if (!name)
            break;

        SetString(officer->m_name, name);
        sscanf(GetField(m_officerCount, aClass_1), aD_16, &officer->m_class);
        sscanf(GetField(m_officerCount, aShipclass), aD_17,
               &officer->m_shipclass);
        sscanf(GetField(m_officerCount, aGradation), aD_18,
               &officer->m_gradation);
        sscanf(GetField(m_officerCount, aMin), aD_19, &officer->m_min);
        sscanf(GetField(m_officerCount, aMax), aD_70, &officer->m_max);
        sscanf(GetField(m_officerCount, aSalary), aD_71, &officer->m_salary);
        SetString(officer->m_text, m_idf.FindField(m_officerCount, aText_0));
        SetString(officer->m_noExitsText,
                  m_idf.FindField(m_officerCount, aNoExitsText));
        sscanf(GetField(m_officerCount, aFilename_3), aS_0,
               officer->m_filename);
        ++m_officerCount;
    }

    m_idf.Close();
    return m_officerCount;
}

// 0x10003B30
int STATUS_DATA::LoadItems()
{
    int i = 0;
    memset(m_items, 0, sizeof(m_items));

    if (!m_idf.Open(aResourceWorlds_3))
        return 0;

    m_itemCount = 0;

    while (1)
    {
        const char * name = m_idf.FindField(i, aName_3);
        if (!name)
            break;

        GAME_ITEM * item = &m_items[i];
        SetString(item->m_name, name);

        const char * filename = GetField(i, aFilename_4);
        if (filename)
            sscanf(filename, aS_1, item->m_filename);

        const char * description = GetField(i, aDescription);
        if (description)
            sscanf(description, aS_2, item->m_description);

        ++i;
        ++m_itemCount;
    }

    m_itemCount = i;
    m_idf.Close();
    return i;
}

// 0x10003D60
int STATUS_DATA::LoadSkills()
{
    int i = 0;

    if (!m_idf.Open(aResourceWorlds_4))
        return 0;

    m_skillCount = 0;

    while (1)
    {
        const char * name = m_idf.FindField(i, aName_4);
        if (!name)
            break;

        GAME_SKILL * skill = &m_skills[i];
        SetString(skill->m_name, name);
        sscanf(GetField(i, aFilename_5), aS_3, skill->m_filename);
        sscanf(GetField(i, aUpgradePerPoin), aD_20,
               &skill->m_upgradePerPoint);
        sscanf(GetField(i, aMinValue), aD_21, &skill->m_minValue);
        sscanf(GetField(i, aMaxValue), aD_22, &skill->m_maxValue);
        sscanf(GetField(i, aText_1), aS_4, skill->m_text);
        ++i;
        ++m_skillCount;
    }

    m_skillCount = i;
    m_idf.Close();
    return i;
}

// 0x10003FA0
int STATUS_DATA::LoadIslands()
{
    int i = 0;

    if (!m_idf.Open(aResourceWorlds_5))
        return 0;

    m_islandCount = 0;

    while (1)
    {
        const char * name = m_idf.FindField(i, aName_5);
        if (!name)
            break;

        GAME_ISLAND_DATA * island = &m_islands[i];
        SetString(island->m_name, name);
        SetString(island->m_class, GetField(i, aClass_2));
        sscanf(GetField(i, aMapCell), aD_23, &island->m_mapCell);
        sscanf(GetField(i, aType_0), aDDD_1, &island->m_type[0],
               &island->m_type[1], &island->m_type[2]);
        SetString(island->m_tradeName, GetField(i, aTradeName));
        SetString(island->m_town, GetField(i, aTown));
        sscanf(GetField(i, aNation), aD_24, &island->m_nation);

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

// 0x100042D0
void STATUS_DATA::CheckAll()
{
    if (LoadShips() <= 0)
        OutputDebugStringA(OutputString);
    if (LoadCannons() <= 0)
        OutputDebugStringA(aErrorCheckCann);
    if (LoadNations() <= 0)
        OutputDebugStringA(aErrorCheckNati);
    if (LoadOfficers() <= 0)
        OutputDebugStringA(aErrorCheckOffi);
    if (LoadItems() <= 0)
        OutputDebugStringA(aErrorCheckItem);
    if (LoadSkills() <= 0)
        OutputDebugStringA(aErrorCheckSkil);
    if (LoadIslands() <= 0)
        OutputDebugStringA(aErrorCheckIsla);
}

// 0x10003CA0
int STATUS_DATA::FindSkill(const char * name)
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

// 0x10003D00
int STATUS_DATA::FindIsland(const char * name)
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
