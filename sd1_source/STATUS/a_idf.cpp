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
BOOL STATUS_IDF::Open(const char *filename)
{
    m_hFile = CreateFileA(filename, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (m_hFile == INVALID_HANDLE_VALUE)
        return 0;
    if (!m_hFile)
        goto fail;

    SetFilePointer(m_hFile, 0, NULL, FILE_BEGIN);
    DWORD bytesRead;
    if (!ReadFile(m_hFile, &m_header0, 12, &bytesRead, NULL))
        goto fail;
    if (!LoadIndex())
        return 0;

    strcpy(m_filename, filename);
    m_currentRecord = (dword)-1;
    m_cacheCount = 0;
    m_cacheNext = 0;
    return 1;

fail:
    return 0;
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
        m_keys[i] = m_fields[0].id;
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
    unk_25B24 = 0;
    m_maxShipClass = 0;
    m_shipCount = 0;
    unk_2AB34 = 0;
}

// ---------------------------------------------------------------------------
// STATUS_DATA
// ---------------------------------------------------------------------------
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

const char *STATUS_DATA::GetField(int index, const char *name)
{
    strcpy(m_scratch, g_strZero);
    const char *value = m_idf.FindField(index, name);
    if (!value)
        return m_scratch;
    return value;
}

// 0x10002B70
int STATUS_DATA::LoadShips()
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

        sscanf(GetField(m_shipCount, g_strClass_0), g_strFormatInt, &ship->m_class);
        sscanf(GetField(m_shipCount, g_strName), g_strFormatInt_0, &ship->m_nameId);
        SetString(ship->m_type, m_idf.FindField(m_shipCount, g_strType));
        sscanf(GetField(m_shipCount, g_strCapacity), g_strFormatInt_1, &ship->m_capacity);
        sscanf(GetField(m_shipCount, g_strMaxcrew), g_strFormatInt_2, &ship->m_maxcrew);
        sscanf(GetField(m_shipCount, g_strMincrew), g_strFormatInt_3, &ship->m_mincrew);
        sscanf(GetField(m_shipCount, g_strLength), g_strFormatInt_4, &ship->m_length);
        sscanf(GetField(m_shipCount, g_strSpeedrate), g_fmtSpeedrate, &ship->m_speedrate);
        sscanf(GetField(m_shipCount, g_strTurnrate), g_fmtTurnrate, &ship->m_turnrate);
        sscanf(GetField(m_shipCount, g_strHitpoint), g_strFormatInt_5, &ship->m_hitpoint);
        sscanf(GetField(m_shipCount, g_strDraft), g_strFormatInt2, &ship->m_draft[0], &ship->m_draft[1]);
        sscanf(GetField(m_shipCount, g_strDamagemin), g_strFormatInt_6, &ship->m_damagemin);
        sscanf(GetField(m_shipCount, g_strCannonback), g_strFormatInt3, &ship->m_cannonback[0], &ship->m_cannonback[1],
               &ship->m_cannonback[2]);
        sscanf(GetField(m_shipCount, g_strCannonforward), g_strFormatInt_7, &ship->m_cannonforward);
        sscanf(GetField(m_shipCount, g_strCannonstotal), g_strFormatInt_8, &ship->m_cannonstotal);
        sscanf(GetField(m_shipCount, g_strBuyprice), g_strFormatInt_9, &ship->m_buyprice);
        sscanf(GetField(m_shipCount, g_strSellprice), g_strFormatInt_10, &ship->m_sellprice);
        sscanf(GetField(m_shipCount, g_strWeaponType), g_strFormatInt_11, &ship->m_weaponType);
        sscanf(GetField(m_shipCount, g_strDeckcannons), g_strFormatInt3_0, &ship->m_deckcannons[0],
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

// 0x100032D0
int STATUS_DATA::LoadCannons()
{
    if (!m_idf.Open(g_strResourceWorldsCannonsIdf))
        return 0;

    m_cannonCount = 0;

    while (1)
    {
        GAME_CANNON *cannon = &m_cannons[m_cannonCount];

        const char *name = m_idf.FindField(m_cannonCount, g_strName_0);
        if (!name)
            break;

        SetString(cannon->m_name, name);
        SetString(cannon->m_filename, GetField(m_cannonCount, g_strFilename_0));
        sscanf(GetField(m_cannonCount, g_strFirerange), g_strFormatInt_12, &cannon->m_firerange);
        sscanf(GetField(m_cannonCount, g_strDamage), g_fmtDamage, &cannon->m_damage);
        sscanf(GetField(m_cannonCount, g_strReloadtime), g_strFormatInt_13, &cannon->m_reloadtime);
        sscanf(GetField(m_cannonCount, g_strWeight), g_strFormatInt_14, &cannon->m_weight);
        sscanf(GetField(m_cannonCount, g_strPrice), g_strFormatInt_15, &cannon->m_price);
        sscanf(GetField(m_cannonCount, g_strParams), g_strFormatInt5, &cannon->m_params[0], &cannon->m_params[1],
               &cannon->m_params[2], &cannon->m_params[3], &cannon->m_params[4]);
        SetString(cannon->m_filename, m_idf.FindField(m_cannonCount, g_strFilename_1));
        ++m_cannonCount;
    }

    m_idf.Close();
    return m_cannonCount;
}

// 0x10003630
int STATUS_DATA::LoadNations()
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

// 0x100037B0
int STATUS_DATA::LoadOfficers()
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
        sscanf(GetField(m_officerCount, g_strClass_1), g_strFormatInt_16, &officer->m_class);
        sscanf(GetField(m_officerCount, g_strShipclass), g_strFormatInt_17, &officer->m_shipclass);
        sscanf(GetField(m_officerCount, g_strGradation), g_strFormatInt_18, &officer->m_gradation);
        sscanf(GetField(m_officerCount, g_strMin), g_strFormatInt_19, &officer->m_min);
        sscanf(GetField(m_officerCount, g_strMax), g_strFormatInt_70, &officer->m_max);
        sscanf(GetField(m_officerCount, g_strSalary), g_strFormatInt_71, &officer->m_salary);
        SetString(officer->m_text, m_idf.FindField(m_officerCount, g_strText_0));
        SetString(officer->m_noExitsText, m_idf.FindField(m_officerCount, g_strNoExitsText));
        sscanf(GetField(m_officerCount, g_strFilename_3), g_strFormatStr_0, officer->m_filename);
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

    if (!m_idf.Open(g_strResourceWorldsItemsIdf))
        return 0;

    m_itemCount = 0;

    while (1)
    {
        const char *name = m_idf.FindField(i, g_strName_3);
        if (!name)
            break;

        GAME_ITEM *item = &m_items[i];
        SetString(item->m_name, name);

        const char *filename = GetField(i, g_strFilename_4);
        if (filename)
            sscanf(filename, g_strFormatStr_1, item->m_filename);

        const char *description = GetField(i, g_strDescription);
        if (description)
            sscanf(description, g_strFormatStr_2, item->m_description);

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

    if (!m_idf.Open(g_strResourceWorldsSkillsIdf))
        return 0;

    m_skillCount = 0;

    while (1)
    {
        const char *name = m_idf.FindField(i, g_strName_4);
        if (!name)
            break;

        GAME_SKILL *skill = &m_skills[i];
        SetString(skill->m_name, name);
        sscanf(GetField(i, g_strFilename_5), g_strFormatStr_3, skill->m_filename);
        sscanf(GetField(i, g_strUpgradePerPoint), g_strFormatInt_20, &skill->m_upgradePerPoint);
        sscanf(GetField(i, g_strMinValue), g_strFormatInt_21, &skill->m_minValue);
        sscanf(GetField(i, g_strMaxValue), g_strFormatInt_22, &skill->m_maxValue);
        sscanf(GetField(i, g_strText_1), g_strFormatStr_4, skill->m_text);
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

    if (!m_idf.Open(g_strResourceWorldsIslandsXIdf))
        return 0;

    m_islandCount = 0;

    while (1)
    {
        const char *name = m_idf.FindField(i, g_strName_5);
        if (!name)
            break;

        GAME_ISLAND_DATA *island = &m_islands[i];
        SetString(island->m_name, name);
        SetString(island->m_class, GetField(i, g_strClass_2));
        sscanf(GetField(i, g_strMapCell), g_strFormatInt_23, &island->m_mapCell);
        sscanf(GetField(i, g_strType_0), g_strFormatInt3_1, &island->m_type[0], &island->m_type[1], &island->m_type[2]);
        SetString(island->m_tradeName, GetField(i, g_strTradeName));
        SetString(island->m_town, GetField(i, g_strTown));
        sscanf(GetField(i, g_strNation), g_strFormatInt_24, &island->m_nation);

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
        OutputDebugStringA(g_strErrorCheckIslandsX);
}

// 0x10003CA0
int STATUS_DATA::FindSkill(const char *name)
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
int STATUS_DATA::FindIsland(const char *name)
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
