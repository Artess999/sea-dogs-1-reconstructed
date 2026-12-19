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
    if (!a1 || !a2)
        return 0;
    const char * v2 = a1;
    const char * matchStart = a2;
    int len = (int)strlen(a1);
    if (len <= 0)
        return 0;
    int patLen = (int)strlen(a2);
    int found = 0;
    for (int i = 0; i < len; ++i)
    {
        if (*v2 == *matchStart)
        {
            const char * p = v2;
            const char * q = matchStart;
            int j = 0;
            while (j < patLen && *p == *q)
            {
                ++p;
                ++q;
                ++j;
            }
            if (j == patLen)
            {
                found = 1;
                break;
            }
        }
        ++v2;
    }
    if (!found)
        return 0;
    while (*v2 == ' ')
        ++v2;
    return v2;
}

SHIP_PATH::SHIP_PATH(const char * sub, const char * logic, const char * lang)
{
    GetCurrentDirectoryA(0xFFu, m_path);
    strcat(m_path, "\\");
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
    const char * p = source;
    const char * found = SHIP_FindDelimiter(source, "#");
    if (!found)
        return 0;
    do
    {
        strncat(destination, p, found - p - 1);
        p = found;
        if (found)
        {
            int len = (int)strlen(found) + 1;
            char * key = keyName;
            int remain = len - 2;
            if (len != 1)
            {
                char stop = '#';
                do
                {
                    if (*p == stop)
                        break;
                    *key++ = *p++;
                }
                while (remain--);
            }
            *key = 0;
            if (remain > 0)
                ++p;
        }
        else
        {
            p = 0;
        }
        returnedString[0] = 0;
        GetPrivateProfileStringA(AppName, keyName, Default, returnedString,
                                 0x400u, m_iniFile);
        strcat(destination, returnedString);
        found = SHIP_FindDelimiter(p, "#");
    }
    while (found);
    if (p)
        strcat(destination, p);
    int len = (int)strlen(destination) + 1;
    memcpy(source, destination, len);
    return (const char *)len;
}

const char * SHIP_PATH::ResolveText(char * buffer, const char * key)
{
    const char * result;
    if (buffer)
    {
        result = key;
        if (key)
        {
            sprintf(buffer, aS_7, key);
            return ResolveIni(buffer);
        }
    }
    return result;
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
        int slot = m_cacheNext;
        m_cache[slot].count = m_fieldCount;
        memcpy(m_cache[slot].fields, m_fields, 132 * m_fieldCount);
        m_cacheIndices[slot] = (dword)index;
        if (m_cacheCount < 32)
            ++m_cacheCount;
        int next = m_cacheNext + 1;
        m_cacheNext = next;
        if (next >= 32)
            m_cacheNext = 0;
    }
    return 1;
}

int SHIP_IDF::FindRecord(const char * fieldName, const char * fieldValue)
{
    m_queryRecord = 0;
    if (!m_recordCount)
        return -1;
    int record = 0;
    for (;;)
    {
        LoadRecord(record);
        unsigned int i = 0;
        if (m_fieldCount)
        {
            for (; _strcmpi(fieldName, m_fields[i].name) ||
                   _strcmpi(fieldValue, m_fields[i].value); )
            {
                ++i;
                if (i >= m_fieldCount)
                    break;
            }
            if (i < m_fieldCount)
            {
                m_queryRecord = record;
                return record;
            }
        }
        ++record;
        if ((unsigned int)record >= m_recordCount)
            return -1;
    }
}

const char * SHIP_IDF::GetField(int index, const char * fieldName)
{
    if (index >= (int)m_recordCount)
        return 0;
    if (index < 0)
        return 0;
    LoadRecord(index);
    if (!m_fieldCount)
        return 0;
    int i = 0;
    while (_strcmpi(fieldName, m_fields[i].name))
    {
        ++i;
        if ((unsigned int)i >= m_fieldCount)
            return 0;
    }
    m_queryField = i;
    return m_fields[i].value;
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
                if (have < count)
                {
                    m_ship.m_goods[i] = 0;
                    return have;
                }
                m_ship.m_goods[i] = have - count;
                return count;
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
        int v4 = 3000;
        for (;;)
        {
            v5 -= v4;
            v4 = (int)((float)v15 * 1.92f);
            v15 = v4;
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
                        {
                            v14 = 3000;
                        }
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
                cur->m_profile.m_reputation = 5 * v8 + cur->m_profile.m_reputation;
            else if (v11 & 8)
                cur->m_profile.m_reputation += 4 * v8;
            else
                cur->m_profile.m_reputation = 3 * v8 + cur->m_profile.m_reputation;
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
        int result = type - 2;
        if (type == 2)
        {
            int v = m_ship.m_crewCur - amount;
            m_ship.m_crewCur = v;
            if (v < 0)
                m_ship.m_crewCur = 0;
            result = m_ship.m_crewMax;
            if (result)
                m_ship.m_crewRatio = (float)m_ship.m_crewCur / (float)result;
        }
        return result;
    }
    int v = m_ship.m_hullCur - amount;
    m_ship.m_hullCur = v;
    if (v < 0)
        m_ship.m_hullCur = 0;
    int result = m_ship.m_hullMax;
    if (result)
        m_ship.m_hullRatio = (float)m_ship.m_hullCur / (float)result;
    return result;
}

int PLAYER::AdvanceTimeFor(int delta, PLAYER * other, int extra)
{
    (void)extra;
    if (!other)
        return AdvanceTime(delta);
    int result = 0;
    PLAYER ** p = m_children;
    for (;;)
    {
        if (!*p && result)
            break;
        if (other == *p)
            return result;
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


// ---------------------------------------------------------------------------
// 0x100038e0: exported factory
// ---------------------------------------------------------------------------
__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    return new SHIP();
}

// ---------------------------------------------------------------------------
// 0x10003aa0 / 0x10003a80: SHIP destructor (scalar deleting destructor is
// generated by the compiler from the virtual destructor).
// ---------------------------------------------------------------------------
SHIP::~SHIP()
{
    if (m_entries)
        free(m_entries);
    m_entries = 0;
    if (m_476C != -1)
        m_api->s37(m_476C);
    if (m_4774 >= 0)
        m_api->s46(0x10004, (dword)m_4774, m_id, aFormatL1001D334,
                   m_4778);
    if (m_4768 != -1)
        m_api->s37(m_4768);
    if (m_4770 != -1)
        m_api->s37(m_4770);
    if (m_47C0 >= 0)
        m_service3->s03(m_47C0, 0);
    if (m_47C4 >= 0)
        m_service3->s03(m_47C4, 0);
    if (m_path)
        delete m_path;
    if (m_4744)
        operator delete(m_4744);
}
