#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "NAVIGATOR.h"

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

int IDF::Open(const char *filename)
{
    Close();
    HANDLE fileHandle =
        CreateFileA(filename, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (fileHandle == INVALID_HANDLE_VALUE || fileHandle == 0)
    {
        m_hFile = 0;
        return 0;
    }
    m_hFile = fileHandle;
    SetFilePointer(fileHandle, 0, 0, FILE_BEGIN);
    DWORD bytesRead;
    if (!ReadFile(m_hFile, &m_header0, sizeof(m_header0) + sizeof(m_recordCount) + sizeof(m_header2), &bytesRead, 0))
    {
        Close();
        return 0;
    }
    if (!LoadIndex())
    {
        Close();
        return 0;
    }
    strncpy(m_filename, filename, sizeof(m_filename) - 1);
    m_filename[sizeof(m_filename) - 1] = 0;
    m_currentRecord = IDF_INVALID_RECORD;
    m_cacheCount = 0;
    m_cacheNext = 0;
    return 1;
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
    m_offsets = static_cast<dword *>(malloc(sizeof(dword) * m_recordCount));
    if (!m_offsets)
        return 0;
    m_keys = static_cast<dword *>(malloc(sizeof(dword) * m_recordCount));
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
        m_offsets[i] = (dword)offset;
        if (!LoadRecord(i))
        {
            free(m_offsets);
            m_offsets = 0;
            free(m_keys);
            m_keys = 0;
            return 0;
        }
        int fieldCount = m_fieldCount;
        m_keys[i] = m_fields[0].id;
        offset += sizeof(IDF_FIELD) * fieldCount + sizeof(dword);
        SetFilePointer(m_hFile, offset, 0, FILE_BEGIN);
    }
    return 1;
}

int IDF::LoadRecord(int recordIndex)
{
    if (!m_hFile)
        return 0;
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
    SetFilePointer(m_hFile, m_offsets[recordIndex], 0, FILE_BEGIN);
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
        if (++m_cacheNext >= (int)(IDF_CACHE_ENTRY_COUNT))
            m_cacheNext = 0;
    }
    return 1;
}

int IDF::FindRecord(const char *field, const char *fieldValue)
{
    m_lastFindRecord = 0;
    for (dword i = 0; i < (dword)m_recordCount; ++i)
    {
        LoadRecord((int)i);
        for (dword fieldIndex = 0; fieldIndex < m_fieldCount; ++fieldIndex)
        {
            if (!_strcmpi(field, m_fields[fieldIndex].name) && !_strcmpi(m_fields[fieldIndex].value, fieldValue))
            {
                m_lastFindRecord = i;
                return (int)i;
            }
        }
    }
    return IDF_INVALID_RECORD;
}

const char *IDF::FindField(int recordIndex, const char *field)
{
    if (recordIndex >= m_recordCount)
        return 0;
    if (recordIndex < 0)
        return 0;
    LoadRecord(recordIndex);
    for (dword i = 0; i < m_fieldCount; ++i)
    {
        if (!_strcmpi(field, m_fields[i].name))
        {
            m_lastFieldIndex = (int)i;
            return m_fields[i].value;
        }
    }
    return 0;
}

int IDF::FindKey(const char *key)
{
    if (!m_keys)
        return IDF_INVALID_RECORD;

    int hash = 0;
    int i = 0;
    while (key[i])
    {
        hash += key[i];
        hash += hash << i;
        ++i;
    }

    for (int j = 0; j < m_recordCount; ++j)
    {
        if (hash == (int)m_keys[j])
            return j;
    }
    return IDF_INVALID_RECORD;
}

IDF::~IDF()
{
    Close();
}
