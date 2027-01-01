#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "PLANE.h"

IDF::IDF()
{
    m_recordCount = 0;
    m_hFile = 0;
    m_header2 = 0;
    m_offsets = 0;
    m_keys = 0;
    m_currentRecord = IDF_INVALID_RECORD;
    m_cacheCount = 0;
    m_cacheNext = 0;
    m_cacheEnabled = 1;
}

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

void IDF::Close()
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

BOOL IDF::Open(const char *fileName)
{
    m_hFile = CreateFileA(fileName, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (m_hFile == INVALID_HANDLE_VALUE)
        return 0;
    if (!m_hFile)
        goto readFailed;
    SetFilePointer(m_hFile, 0, 0, FILE_BEGIN);
    DWORD bytesRead;
    if (!ReadFile(m_hFile, &m_header0, sizeof(m_header0) + sizeof(m_recordCount) + sizeof(m_header2), &bytesRead, 0))
        goto readFailed;
    if (!LoadGroups())
        return 0;
    strcpy(m_filename, fileName);
    m_currentRecord = IDF_INVALID_RECORD;
    m_cacheCount = 0;
    m_cacheNext = 0;
    return 1;
readFailed:
    return 0;
}

dword IDF::LoadGroups()
{
    int i;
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
    SetFilePointer(m_hFile, sizeof(m_header0) + sizeof(m_recordCount) + sizeof(m_header2), 0, FILE_BEGIN);
    dword offset = sizeof(m_header0) + sizeof(m_recordCount) + sizeof(m_header2);
    for (i = 0; i < (int)m_recordCount; ++i)
    {
        m_offsets[i] = offset;
        LoadGroup(i);
        dword recordCount = m_fieldCount;
        m_keys[i] = m_fields[0].id;
        offset += sizeof(IDF_FIELD) * recordCount + sizeof(dword);
        SetFilePointer(m_hFile, offset, 0, FILE_BEGIN);
    }
    return 1;
}

dword IDF::LoadGroup(int index)
{
    if (!m_hFile)
        return 0;
    if (index >= (int)m_recordCount)
        return 0;
    if (!m_offsets)
        return 0;
    if (m_cacheEnabled)
    {
        for (int cacheIndex = 0; cacheIndex < m_cacheCount; ++cacheIndex)
        {
            if (m_cacheIds[cacheIndex] == index)
            {
                m_fieldCount = m_cache[cacheIndex].fieldCount;
                memcpy(m_fields, m_cache[cacheIndex].fields, sizeof(IDF_FIELD) * m_fieldCount);
                return 1;
            }
        }
    }
    SetFilePointer(m_hFile, m_offsets[index], 0, FILE_BEGIN);
    DWORD bytesRead;
    if (!ReadFile(m_hFile, &m_fieldCount, sizeof(m_fieldCount), &bytesRead, 0))
        return 0;
    if (m_fieldCount > (int)(IDF_FIELD_COUNT))
        m_fieldCount = (int)(IDF_FIELD_COUNT);
    if (!ReadFile(m_hFile, m_fields, sizeof(IDF_FIELD) * m_fieldCount, &bytesRead, 0))
        return 0;
    m_currentRecord = index;
    if (m_cacheEnabled)
    {
        m_cache[m_cacheNext].fieldCount = m_fieldCount;
        memcpy(m_cache[m_cacheNext].fields, m_fields, sizeof(IDF_FIELD) * m_fieldCount);
        m_cacheIds[m_cacheNext] = index;
        if (m_cacheCount < (int)(IDF_CACHE_ENTRY_COUNT))
            ++m_cacheCount;
        ++m_cacheNext;
        if (m_cacheNext >= (int)(IDF_CACHE_ENTRY_COUNT))
            m_cacheNext = 0;
    }
    return 1;
}

int IDF::HashLookup(const char *name)
{
    int groupIndex;
    if (!m_keys)
        return IDF_INVALID_RECORD;
    dword hash = 0;
    int i = 0;
    while (name[i])
    {
        hash += (signed char)name[i];
        hash += hash << i;
        ++i;
    }
    int groupCount = (int)m_recordCount;
    for (groupIndex = 0; groupIndex < groupCount; ++groupIndex)
    {
        if (hash == m_keys[groupIndex])
            return groupIndex;
    }
    return IDF_INVALID_RECORD;
}

char *IDF::GetValue(int index, const char *key)
{
    if (index >= (int)m_recordCount)
        return 0;
    if (index < 0)
        return 0;
    LoadGroup(index);
    unsigned recordIndex;
    for (recordIndex = 0; recordIndex < m_fieldCount; ++recordIndex)
    {
        if (_strcmpi(key, m_fields[recordIndex].name) == 0)
        {
            m_lastFieldIndex = (int)recordIndex;
            return m_fields[recordIndex].value;
        }
    }
    return 0;
}

char g_taskNames[PLANE_TASK_COUNT][PLANE_TASK_NAME_CAPACITY] = {"Run Away",   "Group",  "Follow",        "WayPoints",
                                                                "Goto Point", "Attack", "Select Target", "Defend"};

int PLAYER::GetSlot(int index)
{
    if (index < 0 || index >= PLAYER_GOODS_CAPACITY)
        return 0;
    return m_ship.m_goods[index];
}
