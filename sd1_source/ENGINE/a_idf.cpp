#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "ENGINE.h"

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

int IDF::Open(const char *fileName)
{
    m_hFile = CreateFileA(fileName, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    if (m_hFile == INVALID_HANDLE_VALUE)
    {
        m_hFile = 0;
        return 0;
    }
    if (!m_hFile)
        goto failure;
    SetFilePointer(m_hFile, 0, 0, 0);
    DWORD read;
    if (!ReadFile(m_hFile, &m_header0, sizeof(m_header0) + sizeof(m_recordCount) + sizeof(m_header2), &read, 0))
        goto failure;
    if (!LoadIndex())
        goto failure;
    strcpy(m_filename, fileName);
    m_currentRecord = IDF_INVALID_RECORD;
    m_cacheCount = 0;
    m_cacheNext = 0;
    return 1;
failure:
    if (m_hFile)
    {
        CloseHandle(m_hFile);
        m_hFile = 0;
    }
    if (m_offsets)
    {
        free(m_offsets);
        m_offsets = 0;
    }
    if (m_keys)
    {
        free(m_keys);
        m_keys = 0;
    }
    return 0;
}

int IDF::LoadIndex()
{
    if (m_offsets)
    {
        free(m_offsets);
        m_offsets = 0;
    }
    if (m_keys)
    {
        free(m_keys);
        m_keys = 0;
    }
    m_offsets = (dword *)malloc(sizeof(dword) * m_recordCount);
    if (!m_offsets)
        return 0;
    m_keys = (dword *)malloc(sizeof(dword) * m_recordCount);
    if (!m_keys)
    {
        free(m_offsets);
        m_offsets = 0;
        return 0;
    }

    SetFilePointer(m_hFile, sizeof(m_header0) + sizeof(m_recordCount) + sizeof(m_header2), 0, 0);
    int offset = sizeof(m_header0) + sizeof(m_recordCount) + sizeof(m_header2);
    for (int i = 0; i < (int)m_recordCount; ++i)
    {
        m_offsets[i] = offset;
        LoadRecord(i);
        dword fieldCount = m_fieldCount;
        m_keys[i] = m_fields[0].id;
        offset += sizeof(IDF_FIELD) * fieldCount + sizeof(dword);
        SetFilePointer(m_hFile, offset, 0, 0);
    }
    return 1;
}

int IDF::LoadRecord(int recordIndex)
{
    if (!m_hFile)
        return 0;
    if (recordIndex >= (int)m_recordCount)
        return 0;
    if (!m_offsets)
        return 0;

    if (m_cacheEnabled)
    {
        int cacheCount = m_cacheCount;
        for (int i = 0; i < cacheCount; ++i)
        {
            if (m_cacheIds[i] == recordIndex)
            {
                dword cachedFieldCount = m_cache[i].fieldCount;
                m_fieldCount = cachedFieldCount;
                memcpy(m_fields, m_cache[i].fields, sizeof(IDF_FIELD) * cachedFieldCount);
                return 1;
            }
        }
    }

    SetFilePointer(m_hFile, m_offsets[recordIndex], 0, 0);
    DWORD read;
    if (!ReadFile(m_hFile, &m_fieldCount, sizeof(m_fieldCount), &read, 0))
        return 0;
    if (m_fieldCount > (int)(IDF_FIELD_COUNT))
        m_fieldCount = (int)(IDF_FIELD_COUNT);
    if (!ReadFile(m_hFile, m_fields, sizeof(IDF_FIELD) * m_fieldCount, &read, 0))
        return 0;

    m_currentRecord = recordIndex;
    if (m_cacheEnabled)
    {
        m_cache[m_cacheNext].fieldCount = m_fieldCount;
        memcpy(m_cache[m_cacheNext].fields, m_fields, sizeof(IDF_FIELD) * m_fieldCount);
        m_cacheIds[m_cacheNext] = recordIndex;
        if (m_cacheCount < (int)(IDF_CACHE_ENTRY_COUNT))
            ++m_cacheCount;
        int next = ++m_cacheNext;
        if (next >= (int)(IDF_CACHE_ENTRY_COUNT))
            m_cacheNext = 0;
    }
    return 1;
}
