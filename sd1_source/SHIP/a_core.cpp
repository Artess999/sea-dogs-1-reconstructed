#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "SHIP.h"

// ---------------------------------------------------------------------------
// Geometry helpers.
// ---------------------------------------------------------------------------

// Geometry helpers live in z_vec.cpp so VC6 keeps their COMDAT bodies out of
// line at the call sites, as in the reference.

// ---------------------------------------------------------------------------
// Path / interface.ini helpers (same helper family as SAIL/CORE).
// ---------------------------------------------------------------------------

const char * __fastcall SHIP_FindDelimiter(const char * a1, const char * a2)
{
    if (!a1)
        return 0;
    if (!a2)
        return 0;
    const char * v2 = a1;
    const char * v13 = a2;
    if (!strlen(a1))
        return 0;
    int len = (int)strlen(a1);
    int patLen = (int)strlen(a2);
    int pos = 0;
    if (len > 0)
    {
        do
        {
            const char * v6 = v2;
            if (*v2 == *a2)
            {
                int j = 0;
                if (patLen <= 0)
                    break;
                while (1)
                {
                    char v8 = *a2;
                    char v9 = *v2;
                    ++a2;
                    ++v2;
                    if (v9 != v8)
                        break;
                    ++j;
                    if (j >= patLen)
                    {
                        if (*v2 == ' ')
                        {
                            do
                            {
                                ++v2;
                            }
                            while (*v2 == ' ');
                        }
                        return v2;
                    }
                }
                a2 = v13;
                v2 = v6;
            }
            ++v2;
            ++pos;
        }
        while (pos < len);
        return 0;
    }
    if (len == 0)
        return 0;
    if (*v2 == ' ')
    {
        do
        {
            ++v2;
        }
        while (*v2 == ' ');
    }
    return v2;
}

SHIP_PATH::~SHIP_PATH()
{
}

SHIP_PATH::SHIP_PATH(const char * sub, const char * logic, const char * lang)
{
    GetCurrentDirectoryA(0xFFu, m_path);
    int pathLen = (int)strlen(m_path);
    m_path[pathLen] = '\\';
    m_path[pathLen + 1] = '\0';
    if (logic)
        strcat(m_path, logic);
    if (sub)
        strcat(m_path, sub);
    m_lang[0] = 0;
    if (lang)
        strcpy(m_lang, lang);
    m_iniFile[0] = 0;
    if (lang)
        sprintf(m_iniFile, aResourceTextsS, lang);
}

const char * SHIP_PATH::ResolveIni(char * source)
{
    char destination[1024];
    char keyName[1024];
    char returnedString[1024];
    memset(destination, 0, sizeof(destination));
    const char * v2 = source;
    const char * v4 = SHIP_FindDelimiter(source, "#");
    if (v4)
    {
        do
        {
            strncat(destination, v2, v4 - v2 - 1);
            v2 = v4;
            if (v4)
            {
                int v5 = (int)strlen(v4) + 1;
                char * v6 = keyName;
                int v7 = v5 - 2;
                if (v5 != 1)
                {
                    char v8 = '#';
                    do
                    {
                        if (*v2 == v8)
                            break;
                        *v6++ = *v2++;
                    }
                    while (v7--);
                }
                *v6 = 0;
                if (v7 > 0)
                    ++v2;
            }
            else
            {
                v2 = 0;
            }
            returnedString[0] = 0;
            GetPrivateProfileStringA(AppName, keyName, Default, returnedString,
                                     0x400u, m_iniFile);
            strcat(destination, returnedString);
            v4 = SHIP_FindDelimiter(v2, "#");
        }
        while (v4);
        if (v2)
            strcat(destination, v2);
        int len = (int)strlen(destination) + 1;
        memcpy(source, destination, len);
        return (const char *)len;
    }
    return 0;
}

const char * SHIP_PATH::ResolveText(char * buffer, const char * key)
{
    if (buffer)
    {
        if (key)
        {
            sprintf(buffer, aS_7, key);
            return ResolveIni(buffer);
        }
    }
}

// ---------------------------------------------------------------------------
// IDF reader.
// ---------------------------------------------------------------------------

SHIP_IDF::SHIP_IDF()
{
    m_recordCount = 0;
    m_file = 0;
    m_header0C = 0;
    m_recordOffsets = 0;
    m_recordKeys = 0;
    m_cachedRecord = -1;
    m_cacheCount = 0;
    m_cacheNext = 0;
    m_cacheEnabled = 1;
}

int SHIP_IDF::Open(const char * fileName)
{
    HANDLE h = CreateFileA(fileName, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    m_file = h;
    if (h == (HANDLE)-1)
        return 0;
    if (!h)
        return 0;
    SetFilePointer(h, 0, 0, 0);
    DWORD read;
    if (!ReadFile(m_file, &m_header04, 0x0Cu, &read, 0))
        return 0;
    if (!LoadIndex())
        return 0;
    strcpy(m_fileName, fileName);
    m_cachedRecord = -1;
    m_cacheCount = 0;
    m_cacheNext = 0;
    return 1;
}

void SHIP_IDF::Close()
{
    if (m_file)
        CloseHandle(m_file);
    if (m_recordOffsets)
        free(m_recordOffsets);
    if (m_recordKeys)
        free(m_recordKeys);
    m_recordOffsets = 0;
    m_recordKeys = 0;
    m_file = 0;
    m_cacheCount = 0;
    m_cacheNext = 0;
}

int SHIP_IDF::LoadIndex()
{
    if (m_recordOffsets)
        free(m_recordOffsets);
    if (m_recordKeys)
        free(m_recordKeys);
    m_recordOffsets = (dword *)malloc(4 * m_recordCount);
    if (!m_recordOffsets)
        return 0;
    m_recordKeys = (dword *)malloc(4 * m_recordCount);
    if (!m_recordKeys)
        return 0;

    SetFilePointer(m_file, 12, 0, 0);
    int offset = 12;
    for (int v3 = 0; v3 < (int)m_recordCount; ++v3)
    {
        m_recordOffsets[v3] = offset;
        LoadRecord(v3);
        dword count = m_fieldCount;
        m_recordKeys[v3] = m_fields[0].id;
        offset += 132 * count + 4;
        SetFilePointer(m_file, offset, 0, 0);
    }
    return 1;
}

int SHIP_IDF::LoadRecord(int index)
{
    if (!m_file)
        return 0;
    if (index >= (int)m_recordCount)
        return 0;
    if (!m_recordOffsets)
        return 0;

    if (m_cacheEnabled)
    {
        int count = m_cacheCount;
        for (int i = 0; i < count; ++i)
        {
            if (m_cacheIndices[i] == (dword)index)
            {
                dword n = m_cache[i].count;
                m_fieldCount = n;
                memcpy(m_fields, m_cache[i].fields, 132 * n);
                return 1;
            }
        }
    }

    SetFilePointer(m_file, m_recordOffsets[index], 0, 0);
    DWORD read;
    if (!ReadFile(m_file, &m_fieldCount, 4u, &read, 0))
        return 0;
    if (m_fieldCount > 0x20u)
        m_fieldCount = 32;
    if (!ReadFile(m_file, m_fields, 132 * m_fieldCount, &read, 0))
        return 0;

    m_cachedRecord = index;
    if (m_cacheEnabled)
    {
        m_cache[m_cacheNext].count = m_fieldCount;
        memcpy(m_cache[m_cacheNext].fields, m_fields, 132 * m_fieldCount);
        m_cacheIndices[m_cacheNext] = (dword)index;
        if (m_cacheCount < 32)
            ++m_cacheCount;
        int next = ++m_cacheNext;
        if (next >= 32)
            m_cacheNext = 0;
    }
    return 1;
}

int SHIP_IDF::FindRecord(const char * fieldName, const char * fieldValue)
{
    m_queryRecord = 0;
    for (unsigned int record = 0; record < m_recordCount; ++record)
    {
        LoadRecord(record);
        for (unsigned int i = 0; i < m_fieldCount; ++i)
        {
            if (!_strcmpi(fieldName, m_fields[i].name) &&
                !_strcmpi(m_fields[i].value, fieldValue))
            {
                m_queryRecord = record;
                return record;
            }
        }
    }
    return -1;
}

const char * SHIP_IDF::GetField(int index, const char * fieldName)
{
    if (index >= (int)m_recordCount)
        return 0;
    if (index < 0)
        return 0;
    LoadRecord(index);
    unsigned int i;
    for (i = 0; i < m_fieldCount; ++i)
    {
        if (!_strcmpi(fieldName, m_fields[i].name))
        {
            m_queryField = i;
            return m_fields[i].value;
        }
    }
    return 0;
}

// ---------------------------------------------------------------------------
// PLAYER helpers.
// ---------------------------------------------------------------------------

int PLAYER::TakeGoods(const char * name, int count)
{
    if (m_goodsNames)
    {
        for (int i = 0; i < 0x80; ++i)
        {
            const char * entry = m_goodsNames + i * 32;
            if (!entry)
                return 0;
            if (!_strcmpi(name, entry))
            {
                if (i < 0 || i >= 0x80)
                    return 0;
                int have = m_ship.m_goods[i];
                if (have >= count)
                {
                    m_ship.m_goods[i] = have - count;
                    return count;
                }
                m_ship.m_goods[i] = 0;
                return have;
            }
        }
    }
    return 0;
}

int PLAYER::AdvanceTime(int delta)
{
    PLAYER * cur = this;
    for (;;)
    {
        int v3 = delta + cur->m_profile.m_timeAccum;
        cur->m_profile.m_timeAccum = v3;
        int v5 = v3;
        int v6 = 1;
        int v15 = 3000;
        for (;;)
        {
            v5 -= v15;
            v15 = (int)((float)v15 * 1.92f);
            if (v5 <= 0)
                break;
            ++v6;
        }
        int v7 = cur->m_profile.m_monthCount;
        int v8 = v6 - v7;
        if (v6 > v7)
        {
            cur->m_profile.m_monthCount = v6;
            int v9 = 0;
            int v10 = v6 + 1;
            cur->m_flag = 1;
            int v16 = 3000;
            int v14 = 0;
            if (v10 > 0)
            {
                do
                {
                    if (v9)
                    {
                        if (v9 == 1)
                            v14 = 3000;
                        else
                        {
                            v16 = (int)((float)v16 * 1.92f);
                            v14 += v16;
                        }
                    }
                    else
                    {
                        v14 = 0;
                    }
                    ++v9;
                }
                while (v9 < v10);
            }
            int v11 = cur->m_block.m_flags;
            cur->m_time = v14;
            if (v11 & 4)
            {
                cur->m_profile.m_reputation = 5 * v8 + cur->m_profile.m_reputation;
            }
            else
            {
                if (v11 & 8)
                {
                    cur->m_profile.m_reputation += 4 * v8;
                }
                else
                {
                    cur->m_profile.m_reputation = 3 * v8 + cur->m_profile.m_reputation;
                }
            }
        }
        int half = (cur->m_profile.m_monthCount - 1) / 2;
        int result = 6 - half - cur->m_ship.m_field_7C0;
        cur->m_block.m_level = result;
        if (result < 0)
            cur->m_block.m_level = 0;
        if (cur->m_profile.m_isPlayer == 1)
            return result;
        cur = cur->m_parent;
        if (!cur)
            return result;
        delta /= 2;
    }
}

int PLAYER::ApplyDamage(int amount, int type)
{
    if (type)
    {
        if (type == 2)
        {
            int v = m_ship.m_crewCur - amount;
            m_ship.m_crewCur = v;
            if (v < 0)
                m_ship.m_crewCur = 0;
            int max = m_ship.m_crewMax;
            if (max)
                m_ship.m_crewRatio = (float)m_ship.m_crewCur / (float)max;
            return max;
        }
        return type - 2;
    }
    int v = m_ship.m_hullCur - amount;
    m_ship.m_hullCur = v;
    if (v < 0)
        m_ship.m_hullCur = 0;
    int max = m_ship.m_hullMax;
    if (max)
        m_ship.m_hullRatio = (float)m_ship.m_hullCur / (float)max;
    return max;
}

int PLAYER::AdvanceTimeFor(int delta, PLAYER * other, int extra)
{
    (void)extra;
    if (!other)
        return AdvanceTime(delta);
    int result = 0;
    PLAYER ** p = m_children;
    while (*p || !result)
    {
        if (other == *p)
        {
            if (result >= 0)
                return result;
            break;
        }
        ++result;
        ++p;
        if (result >= 8)
            break;
    }
    int v6 = other->m_ship.m_field_7C0 - m_ship.m_field_7C0;
    if (v6 <= 0)
        v6 = 1;
    return AdvanceTime(delta * v6);
}

int PLAYER::GetStat(int index)
{
    if (index == 9)
        return m_block.m_level;
    if (index < 0 || index >= 9)
        return 1;
    int result = m_block.m_stats[index];
    for (int i = 0; i < 6; ++i)
    {
        if (m_slots[i])
            result += m_slots[i]->m_block.m_stats[index];
    }
    result -= m_block.m_level;
    if (result < 0)
        result = 0;
    return result;
}


// __declspec(dllexport) Entity * CreateEntity(char * name)
// reference 0x100038e0 (355 bytes)
// Notes:
//  - The reference is the normal factory expansion of `new SHIP()`: operator
//    new(0x26EA0), the SHIP_BASE/Entity base constructor (sub_10001000), the
//    member SHIP_IDF constructor (sub_10002F80), and the inlined SHIP()
//    initializer from SHIP.h. The inline SHIP() constructor in SHIP.h already
//    sets every field the reference sets in the factory:
//      m_entries=0; m_lastDate=0.0; m_state.m_1B8=0.0; m_state.m_1C0=0.0;
//      m_4774/m_4770/m_4768/m_476C=-1; m_state.m_sailLevel=0;
//      m_4738=m_4734=0; m_47C4=m_47C8=-1; m_mainPlayer=0; m_48BC=0;
//      m_tailIds[32]=0xFFFFFFFF; m_state.m_1D4/m_1D8/m_1DC=0;
//      m_48C0=0; strcpy(m_state.m_nameA, byte_1001E990);
//      strcpy(m_state.m_nameB, byte_1001E994); m_48C9=m_48C8=0;
//      m_path=0; m_4744=0.
//  - No new fields, interfaces or strings are required. Keep `name` unused.

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    return new SHIP();
}

// SHIP::~SHIP() -- reference 0x10003aa0 (280 bytes)
// Notes:
//  - All SHIP/SHIP_API/SHIP_SERVICE3 fields and methods used below already
//    exist in SHIP.h.
//  - The reference starts by setting the SHIP vtable (compiler emits that
//    for the virtual destructor), frees m_entries, releases the watertrail /
//    tracking handles through s37, releases the event handle, destroys the
//    two sound handles through service3 s03, deletes m_path, deletes m_4744,
//    then runs the member SHIP_IDF destructor (sub_10003050) and the base
//    destructor (vtable off_1001B10C); the member/base destruction is emitted
//    automatically by C++ at the end of ~SHIP.
//  - No new fields, interfaces or strings are required.

SHIP::~SHIP()
{
    if (m_entries)
        free(m_entries);
    m_entries = 0;

    if (m_476C != -1)
        m_api->s37((dword)m_476C);

    if (m_4774 >= 0)
        m_api->s46(0x10004, (dword)m_4774, m_id, aFormatL1001D334,
                   m_4778);

    if (m_4768 != -1)
        m_api->s37((dword)m_4768);

    if (m_4770 != -1)
        m_api->s37((dword)m_4770);

    if (m_47C0 >= 0)
        m_service3->s03((dword)m_47C0, 0);

    if (m_47C4 >= 0)
        m_service3->s03((dword)m_47C4, 0);

    if (m_path)
        delete m_path;

    if (m_4744)
        operator delete(m_4744);
}

SHIP_IDF::~SHIP_IDF()
{
    if (m_file)
        CloseHandle(m_file);
    if (m_recordOffsets)
        free(m_recordOffsets);
    if (m_recordKeys)
        free(m_recordKeys);
    m_recordOffsets = 0;
    m_recordKeys = 0;
    m_file = 0;
    m_cacheCount = 0;
    m_cacheNext = 0;
}
