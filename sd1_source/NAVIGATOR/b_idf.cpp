#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "NAVIGATOR.h"

NAVIGATOR_IDF::NAVIGATOR_IDF()
{
    m_recordCount = 0;
    m_hFile = 0;
    m_header2 = 0;
    m_offsets = 0;
    m_keys = 0;
    m_currentRecord = (dword)-1;
    m_cacheCount = 0;
    m_cacheNext = 0;
    m_cacheEnabled = 1;
}

int NAVIGATOR_IDF::Open(const char * filename)
{
    HANDLE h = CreateFileA(filename, GENERIC_READ, FILE_SHARE_READ, 0,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    m_hFile = h;
    if (h == INVALID_HANDLE_VALUE)
        return 0;
    if (!h)
        goto fail;
    SetFilePointer(h, 0, 0, FILE_BEGIN);
    DWORD bytesRead;
    if (!ReadFile(m_hFile, &m_header0, 12, &bytesRead, 0))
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

void NAVIGATOR_IDF::Close()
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

int NAVIGATOR_IDF::LoadIndex()
{
    if (m_offsets)
        free(m_offsets);
    if (m_keys)
        free(m_keys);
    m_offsets = static_cast<dword *>(malloc(4 * m_recordCount));
    if (!m_offsets)
        return 0;
    m_keys = static_cast<dword *>(malloc(4 * m_recordCount));
    if (!m_keys)
        return 0;
    SetFilePointer(m_hFile, 12, 0, FILE_BEGIN);
    LONG offset = 12;
    for (int i = 0; i < m_recordCount; ++i)
    {
        m_offsets[i] = (dword)offset;
        LoadRecord(i);
        int v5 = m_fieldCount;
        m_keys[i] = m_fields[0].unk_00;
        offset += 132 * v5 + 4;
        SetFilePointer(m_hFile, offset, 0, FILE_BEGIN);
    }
    return 1;
}

int NAVIGATOR_IDF::LoadRecord(int index)
{
    if (!m_hFile)
        return 0;
    if (index >= m_recordCount)
        return 0;
    if (!m_offsets)
        return 0;
    if (m_cacheEnabled)
    {
        for (int i = 0; i < m_cacheCount; ++i)
        {
            if (m_cacheIds[i] == (dword)index)
            {
                m_fieldCount = m_cache[i].fieldCount;
                memcpy(m_fields, m_cache[i].fields, 132 * m_fieldCount);
                return 1;
            }
        }
    }
    SetFilePointer(m_hFile, m_offsets[index], 0, FILE_BEGIN);
    DWORD bytesRead;
    if (!ReadFile(m_hFile, &m_fieldCount, 4, &bytesRead, 0))
        return 0;
    if (m_fieldCount > 32)
        m_fieldCount = 32;
    if (!ReadFile(m_hFile, m_fields, 132 * m_fieldCount, &bytesRead, 0))
        return 0;
    m_currentRecord = (dword)index;
    if (m_cacheEnabled)
    {
        m_cache[m_cacheNext].fieldCount = m_fieldCount;
        memcpy(m_cache[m_cacheNext].fields, m_fields, 132 * m_fieldCount);
        m_cacheIds[m_cacheNext] = (dword)index;
        if (m_cacheCount < 32)
            ++m_cacheCount;
        if (++m_cacheNext >= 32)
            m_cacheNext = 0;
    }
    return 1;
}

int NAVIGATOR_IDF::FindRecord(const char * field, const char * value)
{
    m_222B8 = 0;
    for (dword i = 0; i < (dword)m_recordCount; ++i)
    {
        LoadRecord((int)i);
        for (dword f = 0; f < m_fieldCount; ++f)
        {
            if (!_strcmpi(field, m_fields[f].name) &&
                !_strcmpi(m_fields[f].value, value))
            {
                m_222B8 = i;
                return (int)i;
            }
        }
    }
    return -1;
}

const char * NAVIGATOR_IDF::GetField(int index, const char * field)
{
    if (index >= m_recordCount)
        return 0;
    if (index < 0)
        return 0;
    LoadRecord(index);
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

int NAVIGATOR_IDF::FindKey(const char * key)
{
    if (!m_keys)
        return -1;
    int v4 = 0;
    int v5 = 0;
    char c = key[0];
    for (; c; ++v5)
    {
        v4 += c;
        v4 += v4 << v5;
        c = key[v5 + 1];
    }
    int count = m_recordCount;
    if (count <= 0)
        return -1;
    for (int result = 0; result < count; ++result)
    {
        if ((dword)v4 == m_keys[result])
            return result;
    }
    return -1;
}

NAVIGATOR_IDF::~NAVIGATOR_IDF()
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
