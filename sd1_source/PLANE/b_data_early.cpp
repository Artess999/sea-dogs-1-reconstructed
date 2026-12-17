#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "PLANE.h"

PLANE_IDF::PLANE_IDF()
{
    m_groupCount = 0;
    m_fileHandle = 0;
    m_header2 = 0;
    m_groupOffsets = 0;
    m_groupKeys = 0;
    m_lastGroup = -1;
    m_cacheCount = 0;
    m_cacheCursor = 0;
    m_cacheEnabled = 1;
}

PLANE_IDF::~PLANE_IDF()
{
    if (m_fileHandle)
        CloseHandle(m_fileHandle);
    if (m_groupOffsets)
        free(m_groupOffsets);
    if (m_groupKeys)
        free(m_groupKeys);
    m_groupOffsets = 0;
    m_groupKeys = 0;
    m_fileHandle = 0;
    m_cacheCount = 0;
    m_cacheCursor = 0;
}

void PLANE_IDF::Close()
{
    if (m_fileHandle)
        CloseHandle(m_fileHandle);
    if (m_groupOffsets)
        free(m_groupOffsets);
    if (m_groupKeys)
        free(m_groupKeys);
    m_groupOffsets = 0;
    m_groupKeys = 0;
    m_fileHandle = 0;
    m_cacheCount = 0;
    m_cacheCursor = 0;
}

dword PLANE_IDF::Open(const char * fileName)
{
    m_fileHandle = CreateFileA(fileName, GENERIC_READ, FILE_SHARE_READ, 0,
                               OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (m_fileHandle == INVALID_HANDLE_VALUE)
        return 0;
    if (!m_fileHandle)
        return 0;
    SetFilePointer(m_fileHandle, 0, 0, FILE_BEGIN);
    DWORD read;
    if (!ReadFile(m_fileHandle, &m_header0, 12, &read, 0))
        return 0;
    if (!LoadGroups())
        return 0;
    strcpy(m_filename, fileName);
    m_lastGroup = -1;
    m_cacheCount = 0;
    m_cacheCursor = 0;
    return 1;
}

dword PLANE_IDF::LoadGroups()
{
    int i;
    if (m_groupOffsets)
        free(m_groupOffsets);
    if (m_groupKeys)
        free(m_groupKeys);
    m_groupOffsets = (dword *)malloc(4 * m_groupCount);
    if (!m_groupOffsets)
        return 0;
    m_groupKeys = (dword *)malloc(4 * m_groupCount);
    if (!m_groupKeys)
        return 0;
    SetFilePointer(m_fileHandle, 12, 0, FILE_BEGIN);
    dword offset = 12;
    for (i = 0; i < (int)m_groupCount; ++i)
    {
        m_groupOffsets[i] = offset;
        LoadGroup(i);
        dword count = m_recordCount;
        m_groupKeys[i] = m_records[0].m_key;
        offset += 132 * count + 4;
        SetFilePointer(m_fileHandle, offset, 0, FILE_BEGIN);
    }
    return 1;
}

dword PLANE_IDF::LoadGroup(int index)
{
    if (!m_fileHandle)
        return 0;
    if (index >= (int)m_groupCount)
        return 0;
    if (!m_groupOffsets)
        return 0;
    if (m_cacheEnabled)
    {
        for (int c = 0; c < m_cacheCount; ++c)
        {
            if (m_cacheKeys[c] == (dword)index)
            {
                m_recordCount = m_cacheSlots[c].m_count;
                memcpy(m_records, m_cacheSlots[c].m_records,
                       132 * m_recordCount);
                return 1;
            }
        }
    }
    SetFilePointer(m_fileHandle, m_groupOffsets[index], 0, FILE_BEGIN);
    DWORD read;
    if (!ReadFile(m_fileHandle, &m_recordCount, 4, &read, 0))
        return 0;
    if (m_recordCount > 0x20)
        m_recordCount = 0x20;
    if (!ReadFile(m_fileHandle, m_records, 132 * m_recordCount, &read, 0))
        return 0;
    m_lastGroup = index;
    if (m_cacheEnabled)
    {
        m_cacheSlots[m_cacheCursor].m_count = m_recordCount;
        memcpy(m_cacheSlots[m_cacheCursor].m_records, m_records,
               132 * m_recordCount);
        m_cacheKeys[m_cacheCursor] = (dword)index;
        if (m_cacheCount < 32)
            ++m_cacheCount;
        ++m_cacheCursor;
        if (m_cacheCursor >= 32)
            m_cacheCursor = 0;
    }
    return 1;
}

int PLANE_IDF::HashLookup(const char * name)
{
    int j;
    if (!m_groupKeys)
        return -1;
    dword hash = 0;
    int i = 0;
    while (name[i])
    {
        hash += (signed char)name[i];
        hash += hash << i;
        ++i;
    }
    int count = (int)m_groupCount;
    for (j = 0; j < count; ++j)
    {
        if (hash == m_groupKeys[j])
            return j;
    }
    return -1;
}

char * PLANE_IDF::GetValue(int index, const char * key)
{
    if (index >= (int)m_groupCount)
        return 0;
    if (index < 0)
        return 0;
    LoadGroup(index);
    unsigned i;
    for (i = 0; i < m_recordCount; ++i)
    {
        if (_strcmpi(key, m_records[i].m_name) == 0)
        {
            m_foundIndex = (int)i;
            return m_records[i].m_value;
        }
    }
    return 0;
}


// Early module data block: the eight fleet task-name string buffers that
// precede the string literals of the main translation unit in .data.
char g_taskNames[8][32] =
{
    "Run Away",
    "Group",
    "Follow",
    "WayPoints",
    "Goto Point",
    "Attack",
    "Select Target",
    "Defend"
};

int PLANE_SHIP::GetSlot(int index)
{
    if (index < 0 || index >= 0x80)
        return 0;
    return m_slots[index];
}
