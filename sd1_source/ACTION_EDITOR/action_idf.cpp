#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "ACTION_EDITOR.h"

ACTION_IDF::ACTION_IDF()
{
    m_recordCount = 0;
    m_hFile = 0;
    unk_0C = 0;
    m_offsets = 0;
    m_keys = 0;
    m_currentRecord = (dword)-1;
    m_cacheCount = 0;
    m_cacheNext = 0;
    m_cacheEnabled = 1;
}

ACTION_IDF::~ACTION_IDF()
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

BOOL ACTION_IDF::Open(const char *filename)
{
    m_hFile = CreateFileA(filename, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (m_hFile == INVALID_HANDLE_VALUE)
        return 0;
    if (!m_hFile)
        goto fail;

    SetFilePointer(m_hFile, 0, NULL, FILE_BEGIN);
    DWORD bytesRead;
    if (!ReadFile(m_hFile, &unk_04, 12, &bytesRead, NULL))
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

void ACTION_IDF::Close()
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

BOOL ACTION_IDF::LoadIndex()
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
    dword recordPosition = 12;
    for (int recordIndex = 0; recordIndex < m_recordCount; ++recordIndex)
    {
        m_offsets[recordIndex] = recordPosition;
        LoadRecord(recordIndex);
        m_keys[recordIndex] = m_fields[0].unk_00;
        recordPosition += 132 * m_fieldCount + 4;
        SetFilePointer(m_hFile, recordPosition, NULL, FILE_BEGIN);
    }
    return 1;
}

BOOL ACTION_IDF::LoadRecord(int recordIndex)
{
    if (!m_hFile)
        return 0;
    if (recordIndex >= m_recordCount)
        return 0;
    if (!m_offsets)
        return 0;

    if (m_cacheEnabled)
    {
        for (int cacheIndex = 0; cacheIndex < m_cacheCount; ++cacheIndex)
        {
            if ((int)m_cacheIds[cacheIndex] == recordIndex)
            {
                m_fieldCount = m_cache[cacheIndex].fieldCount;
                memcpy(m_fields, m_cache[cacheIndex].fields, 132 * m_fieldCount);
                return 1;
            }
        }
    }

    SetFilePointer(m_hFile, m_offsets[recordIndex], NULL, FILE_BEGIN);
    DWORD bytesRead;
    if (!ReadFile(m_hFile, &m_fieldCount, 4, &bytesRead, NULL))
        return 0;
    if (m_fieldCount > 32)
        m_fieldCount = 32;
    if (!ReadFile(m_hFile, m_fields, 132 * m_fieldCount, &bytesRead, NULL))
        return 0;

    m_currentRecord = (dword)recordIndex;
    if (m_cacheEnabled)
    {
        m_cache[m_cacheNext].fieldCount = m_fieldCount;
        memcpy(m_cache[m_cacheNext].fields, m_fields, 132 * m_fieldCount);
        m_cacheIds[m_cacheNext] = (dword)recordIndex;
        if (m_cacheCount < 32)
            ++m_cacheCount;
        ++m_cacheNext;
        if (m_cacheNext >= 32)
            m_cacheNext = 0;
    }
    return 1;
}

const char *ACTION_IDF::GetField(int recordIndex, const char *fieldName)
{
    if (recordIndex >= m_recordCount)
        return 0;
    if (recordIndex < 0)
        return 0;

    LoadRecord(recordIndex);

    for (dword fieldIndex = 0; fieldIndex < m_fieldCount; ++fieldIndex)
    {
        if (_strcmpi(fieldName, m_fields[fieldIndex].name) == 0)
        {
            m_lastFieldIndex = (int)fieldIndex;
            return m_fields[fieldIndex].value;
        }
    }
    return 0;
}
