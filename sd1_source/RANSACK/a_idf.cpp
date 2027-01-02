#include "idf_reader.h"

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

int IDF::Open(const char *filename)
{
    DWORD bytesRead = 0;
    DWORD headerSize = sizeof(m_header0) + sizeof(m_recordCount) + sizeof(m_header2);
    Close();
    HANDLE fileHandle =
        CreateFileA(filename, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    m_hFile = fileHandle;
    if (fileHandle == INVALID_HANDLE_VALUE)
    {
        m_hFile = 0;
        return 0;
    }
    if (!fileHandle)
        goto fail;
    SetFilePointer(fileHandle, 0, 0, FILE_BEGIN);
    if (!ReadFile(m_hFile, &m_header0, headerSize, &bytesRead, 0) || bytesRead != headerSize)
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
        free(m_offsets);
    if (m_keys)
        free(m_keys);
    m_offsets = 0;
    m_keys = 0;
    if (m_recordCount == 0)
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
    SetFilePointer(m_hFile, sizeof(m_header0) + sizeof(m_recordCount) + sizeof(m_header2), 0, FILE_BEGIN);
    LONG offset = sizeof(m_header0) + sizeof(m_recordCount) + sizeof(m_header2);
    for (int i = 0; i < m_recordCount; ++i)
    {
        m_offsets[i] = (dword)offset;
        LoadRecord(i);
        int fieldCount = (int)m_fieldCount;
        m_keys[i] = fieldCount > 0 ? m_fields[0].id : 0;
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
        for (dword f = 0; f < m_fieldCount; ++f)
        {
            if (!_strcmpi(field, m_fields[f].name) && !_strcmpi(m_fields[f].value, fieldValue))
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
