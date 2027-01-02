#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "ADDRESS_MAKER.h"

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
    Close();
}

int IDF::Open(const char *fileName)
{
    m_hFile = CreateFileA(fileName, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);

    if (m_hFile == INVALID_HANDLE_VALUE)
    {
        m_hFile = 0;
        return 0;
    }

    if (!m_hFile)
        goto error;

    SetFilePointer(m_hFile, 0, 0, FILE_BEGIN);

    DWORD bytesRead;

    if (!ReadFile(m_hFile, &m_header0, sizeof(m_header0) + sizeof(m_recordCount) + sizeof(m_header2), &bytesRead, 0))
        goto error;

    if (!LoadIndex())
    {
        Close();
        return 0;
    }

    strncpy(m_filename, fileName, sizeof(m_filename) - 1);
    m_filename[sizeof(m_filename) - 1] = 0;
    m_currentRecord = IDF_INVALID_RECORD;
    m_cacheCount = 0;
    m_cacheNext = 0;
    return 1;

error:
    Close();
    return 0;
}

void IDF::Close()
{
    if (m_hFile && m_hFile != INVALID_HANDLE_VALUE)
    {
        CloseHandle(m_hFile);
    }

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

BOOL IDF::LoadIndex()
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

    SetFilePointer(m_hFile, sizeof(m_header0) + sizeof(m_recordCount) + sizeof(m_header2), 0, FILE_BEGIN);

    LONG offset = sizeof(m_header0) + sizeof(m_recordCount) + sizeof(m_header2);

    for (int i = 0; i < m_recordCount; ++i)
    {
        m_offsets[i] = offset;
        LoadRecord(i);

        dword fields = m_fieldCount;
        m_keys[i] = m_fields[0].id;
        offset += sizeof(IDF_FIELD) * fields + sizeof(dword);
        SetFilePointer(m_hFile, offset, 0, FILE_BEGIN);
    }

    return 1;
}

BOOL IDF::LoadRecord(int recordIndex)
{
    HANDLE handle = m_hFile;

    if (!handle)
        return 0;

    if (recordIndex >= m_recordCount || recordIndex < 0)
    {
        return 0;
    }

    if (!m_offsets)
        return 0;

    if (m_cacheEnabled)
    {
        for (long i = 0; i < m_cacheCount; ++i)
        {
            if (m_cacheIds[i] == recordIndex)
            {
                m_fieldCount = m_cache[i].fieldCount;
                memcpy(m_fields, m_cache[i].fields, sizeof(IDF_FIELD) * m_fieldCount);
                m_currentRecord = recordIndex;
                return 1;
            }
        }
    }

    SetFilePointer(handle, m_offsets[recordIndex], 0, FILE_BEGIN);

    DWORD bytesRead;

    if (!ReadFile(m_hFile, &m_fieldCount, sizeof(m_fieldCount), &bytesRead, 0))
        return 0;

    if (m_fieldCount > (int)(IDF_FIELD_COUNT))
        m_fieldCount = (int)(IDF_FIELD_COUNT);

    if (!ReadFile(m_hFile, m_fields, sizeof(IDF_FIELD) * m_fieldCount, &bytesRead, 0))
        return 0;

    m_currentRecord = recordIndex;

    if (m_cacheEnabled)
    {
        m_cache[m_cacheNext].fieldCount = m_fieldCount;
        memcpy(m_cache[m_cacheNext].fields, m_fields, sizeof(IDF_FIELD) * m_fieldCount);
        m_cacheIds[m_cacheNext] = recordIndex;

        if (m_cacheCount < (int)(IDF_CACHE_ENTRY_COUNT))
            ++m_cacheCount;

        ++m_cacheNext;

        if (m_cacheNext >= (int)(IDF_CACHE_ENTRY_COUNT))
            m_cacheNext = 0;
    }

    return 1;
}

const char *IDF::FindField(int recordIndex, const char *name)
{
    if (recordIndex >= m_recordCount || recordIndex < 0)
        return 0;

    LoadRecord(recordIndex);

    for (dword i = 0; i < m_fieldCount; ++i)
    {
        if (_strcmpi(name, m_fields[i].name) == 0)
        {
            m_lastFieldIndex = i;
            return m_fields[i].value;
        }
    }

    return 0;
}
