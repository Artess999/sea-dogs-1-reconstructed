#include <windows.h>
#include "idf.h"
#include <stdlib.h>
#include <string.h>
#include "CHARACTER_EDITOR.h"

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

BOOL IDF::Open(const char *filename)
{
    Close();
    m_hFile = CreateFileA(filename, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (m_hFile == INVALID_HANDLE_VALUE)
    {
        m_hFile = 0;
        return 0;
    }
    if (!m_hFile)
        goto fail;

    SetFilePointer(m_hFile, 0, NULL, FILE_BEGIN);
    DWORD bytesRead;
    if (!ReadFile(m_hFile, &m_header0, sizeof(m_header0) + sizeof(m_recordCount) + sizeof(m_header2), &bytesRead, NULL)
        || bytesRead != sizeof(m_header0) + sizeof(m_recordCount) + sizeof(m_header2))
    {
        goto fail;
    }
    if (!LoadIndex())
        goto fail;

    strncpy(m_filename, filename, sizeof(m_filename) - 1);
    m_filename[sizeof(m_filename) - 1] = 0;
    m_currentRecord = IDF_INVALID_RECORD;
    m_cacheCount = 0;
    m_cacheNext = 0;
    return 1;

fail:
    Close();
    return 0;
}

BOOL IDF::LoadIndex()
{
    if (m_offsets)
        free(m_offsets);
    if (m_keys)
        free(m_keys);
    m_offsets = 0;
    m_keys = 0;
    if (m_recordCount <= 0)
    {
        return 1;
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

    SetFilePointer(m_hFile, sizeof(m_header0) + sizeof(m_recordCount) + sizeof(m_header2), NULL, FILE_BEGIN);
    dword pos = sizeof(m_header0) + sizeof(m_recordCount) + sizeof(m_header2);
    for (int i = 0; i < m_recordCount; ++i)
    {
        m_offsets[i] = pos;
        LoadRecord(i);
        m_keys[i] = m_fields[0].id;
        pos += sizeof(IDF_FIELD) * m_fieldCount + sizeof(dword);
        SetFilePointer(m_hFile, pos, NULL, FILE_BEGIN);
    }
    return 1;
}

BOOL IDF::LoadRecord(int recordIndex)
{
    if (!m_hFile || m_hFile == INVALID_HANDLE_VALUE)
    {
        return 0;
    }
    if (recordIndex < 0 || recordIndex >= m_recordCount)
    {
        return 0;
    }
    if (!m_offsets)
        return 0;

    if (m_cacheEnabled)
    {
        for (int i = 0; i < m_cacheCount; ++i)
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

    SetFilePointer(m_hFile, m_offsets[recordIndex], NULL, FILE_BEGIN);
    DWORD bytesRead;
    if (!ReadFile(m_hFile, &m_fieldCount, sizeof(m_fieldCount), &bytesRead, NULL) || bytesRead != sizeof(m_fieldCount))
    {
        return 0;
    }
    if (m_fieldCount > (int)(IDF_FIELD_COUNT))
        m_fieldCount = (int)(IDF_FIELD_COUNT);
    if (!ReadFile(m_hFile, m_fields, sizeof(IDF_FIELD) * m_fieldCount, &bytesRead, NULL)
        || bytesRead != sizeof(IDF_FIELD) * m_fieldCount)
    {
        return 0;
    }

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

int IDF::FindRecord(const char *fieldName, const char *fieldValue)
{
    m_lastFindRecord = 0;
    for (dword record = 0; record < (dword)m_recordCount; ++record)
    {
        LoadRecord((int)record);
        IDF_FIELD *field = m_fields;
        for (dword i = 0; i < m_fieldCount; ++i, ++field)
        {
            if (_strcmpi(fieldName, field->name) == 0 && _strcmpi(field->value, fieldValue) == 0)
            {
                m_lastFindRecord = record;
                return (int)record;
            }
        }
    }
    return IDF_INVALID_RECORD;
}

const char *IDF::FindField(int record, const char *fieldName)
{
    if (record >= m_recordCount)
        return 0;
    if (record < 0)
        return 0;

    if (!LoadRecord(record))
    {
        return 0;
    }
    for (dword i = 0; i < m_fieldCount; ++i)
    {
        if (_strcmpi(fieldName, m_fields[i].name) == 0)
        {
            m_lastFieldIndex = (int)i;
            return m_fields[i].value;
        }
    }
    return 0;
}
