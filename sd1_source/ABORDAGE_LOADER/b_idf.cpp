#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "ABORDAGE_LOADER.h"

ABORDAGE_LOADER_IDF::ABORDAGE_LOADER_IDF()
{
    m_count = 0;
    m_file = 0;
    m_0C = 0;
    m_offsets = 0;
    m_keys = 0;
    m_current = -1;
    m_cacheCount = 0;
    m_cacheNext = 0;
    m_cacheEnabled = 1;
}

ABORDAGE_LOADER_IDF::~ABORDAGE_LOADER_IDF()
{
    Close();
}

BOOL ABORDAGE_LOADER_IDF::Open(const char * filename)
{
    m_file = CreateFileA(filename, GENERIC_READ, FILE_SHARE_READ, 0,
                         OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);

    if (m_file == INVALID_HANDLE_VALUE)
        return 0;

    if (!ReadHeader())
        return 0;

    if (!LoadIndex())
        return 0;

    strcpy(m_filename, filename);
    m_current = -1;
    m_cacheCount = 0;
    m_cacheNext = 0;
    return 1;
}

void ABORDAGE_LOADER_IDF::Close()
{
    if (m_file)
        CloseHandle(m_file);

    if (m_offsets)
        free(m_offsets);

    if (m_keys)
        free(m_keys);

    m_offsets = 0;
    m_keys = 0;
    m_file = 0;
    m_cacheCount = 0;
    m_cacheNext = 0;
}

BOOL ABORDAGE_LOADER_IDF::ReadHeader()
{
    if (!m_file)
        return 0;

    SetFilePointer(m_file, 0, 0, FILE_BEGIN);

    DWORD bytesRead;
    return ReadFile(m_file, &m_04, 0x0C, &bytesRead, 0);
}

BOOL ABORDAGE_LOADER_IDF::LoadIndex()
{
    if (m_offsets)
        free(m_offsets);

    if (m_keys)
        free(m_keys);

    m_offsets = (dword *)malloc(4 * m_count);

    if (!m_offsets)
        return 0;

    m_keys = (dword *)malloc(4 * m_count);

    if (!m_keys)
        return 0;

    SetFilePointer(m_file, 12, 0, FILE_BEGIN);

    LONG offset = 12;

    for (int i = 0; i < m_count; ++i)
    {
        m_offsets[i] = offset;
        LoadRecord(i);

        dword fields = m_fieldCount;
        m_keys[i] = m_fields[0].id;
        offset += 132 * fields + 4;
        SetFilePointer(m_file, offset, 0, FILE_BEGIN);
    }

    return 1;
}

BOOL ABORDAGE_LOADER_IDF::LoadRecord(int index)
{
    HANDLE handle = m_file;

    if (!handle)
        return 0;

    if (index >= m_count)
        return 0;

    if (!m_offsets)
        return 0;

    if (m_cacheEnabled)
    {
        for (int i = 0; i < m_cacheCount; ++i)
        {
            if (m_cacheIndex[i] == (dword)index)
            {
                m_fieldCount = m_cache[i].fieldCount;
                memcpy(m_fields, m_cache[i].fields, 132 * m_fieldCount);
                return 1;
            }
        }
    }

    SetFilePointer(handle, m_offsets[index], 0, FILE_BEGIN);

    DWORD bytesRead;

    if (!ReadFile(m_file, &m_fieldCount, 4, &bytesRead, 0))
        return 0;

    if (m_fieldCount > 0x20)
        m_fieldCount = 0x20;

    if (!ReadFile(m_file, m_fields, 132 * m_fieldCount, &bytesRead, 0))
        return 0;

    m_current = index;

    if (m_cacheEnabled)
    {
        m_cache[m_cacheNext].fieldCount = m_fieldCount;
        memcpy(m_cache[m_cacheNext].fields, m_fields, 132 * m_fieldCount);
        m_cacheIndex[m_cacheNext] = (dword)index;

        if (m_cacheCount < 0x20)
            ++m_cacheCount;

        ++m_cacheNext;

        if (m_cacheNext >= 0x20)
            m_cacheNext = 0;
    }

    return 1;
}

const char * ABORDAGE_LOADER_IDF::FindField(int index,
                                            const char * fieldName)
{
    if (index >= m_count || index < 0)
        return 0;

    LoadRecord(index);

    for (dword i = 0; i < m_fieldCount; ++i)
    {
        if (_strcmpi(fieldName, m_fields[i].name) == 0)
        {
            m_fieldIndex = i;
            return m_fields[i].value;
        }
    }

    return 0;
}
