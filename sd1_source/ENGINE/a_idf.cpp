#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "ENGINE.h"

ENGINE_IDF::~ENGINE_IDF()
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

ENGINE_IDF::ENGINE_IDF()
{
    m_recordCount = 0;
    m_file = 0;
    m_unk_0C = 0;
    m_recordOffsets = 0;
    m_recordKeys = 0;
    m_cachedRecord = -1;
    m_cacheCount = 0;
    m_cacheNext = 0;
    m_cacheEnabled = 1;
}

int ENGINE_IDF::Open(const char *fileName)
{
    m_file = CreateFileA(fileName, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    if (m_file == (HANDLE)-1)
        return 0;
    if (!m_file)
        goto failure;
    SetFilePointer(m_file, 0, 0, 0);
    DWORD read;
    if (!ReadFile(m_file, &m_unk_04, 0x0Cu, &read, 0))
        goto failure;
    if (!LoadIndex())
        return 0;
    strcpy(m_fileName, fileName);
    m_cachedRecord = -1;
    m_cacheCount = 0;
    m_cacheNext = 0;
    return 1;
failure:
    return 0;
}

int ENGINE_IDF::LoadIndex()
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
    for (int i = 0; i < (int)m_recordCount; ++i)
    {
        m_recordOffsets[i] = offset;
        LoadRecord(i);
        dword count = m_fieldCount;
        m_recordKeys[i] = m_fields[0].id;
        offset += 132 * count + 4;
        SetFilePointer(m_file, offset, 0, 0);
    }
    return 1;
}

int ENGINE_IDF::LoadRecord(int index)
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
                dword cachedFieldCount = m_cache[i].fieldCount;
                m_fieldCount = cachedFieldCount;
                memcpy(m_fields, m_cache[i].fields, 132 * cachedFieldCount);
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
        m_cache[m_cacheNext].fieldCount = m_fieldCount;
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
