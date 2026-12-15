#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "ADDRESS_MAKER.h"

IDF_FILE::IDF_FILE()
{
    m_count = 0;
    m_file = 0;
    m_0C = 0;
    m_offsets = 0;
    m_ids = 0;
    m_current = -1;
    m_cacheCount = 0;
    m_cacheNext = 0;
    m_cacheEnabled = 1;
}

IDF_FILE::~IDF_FILE()
{
    if (m_file)
        CloseHandle(m_file);

    if (m_offsets)
        free(m_offsets);

    if (m_ids)
        free(m_ids);

    m_offsets = 0;
    m_ids = 0;
    m_file = 0;
    m_cacheCount = 0;
    m_cacheNext = 0;
}

int IDF_FILE::Load(const char * fileName)
{
    m_file = CreateFileA(fileName, GENERIC_READ, FILE_SHARE_READ, 0,
                         OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);

    if (m_file == INVALID_HANDLE_VALUE)
        return 0;

    if (!m_file)
        goto error;

    SetFilePointer(m_file, 0, 0, FILE_BEGIN);

    DWORD bytesRead;

    if (!ReadFile(m_file, &m_04, 0x0C, &bytesRead, 0))
        goto error;

    if (!ReadIndex())
        return 0;

    strcpy(m_filename, fileName);
    m_current = -1;
    m_cacheCount = 0;
    m_cacheNext = 0;
    return 1;

error:
    return 0;
}

void IDF_FILE::Close()
{
    if (m_file)
        CloseHandle(m_file);

    if (m_offsets)
        free(m_offsets);

    if (m_ids)
        free(m_ids);

    m_offsets = 0;
    m_ids = 0;
    m_file = 0;
    m_cacheCount = 0;
    m_cacheNext = 0;
}

dword IDF_FILE::ReadIndex()
{
    if (m_offsets)
        free(m_offsets);

    if (m_ids)
        free(m_ids);

    m_offsets = (dword *)malloc(4 * m_count);

    if (!m_offsets)
        return 0;

    m_ids = (dword *)malloc(4 * m_count);

    if (!m_ids)
        return 0;

    SetFilePointer(m_file, 12, 0, FILE_BEGIN);

    LONG offset = 12;

    for (int i = 0; i < m_count; ++i)
    {
        m_offsets[i] = offset;
        ReadRecord(i);

        dword fields = m_fieldCount;
        m_ids[i] = m_fields[0].id;
        offset += 132 * fields + 4;
        SetFilePointer(m_file, offset, 0, FILE_BEGIN);
    }

    return 1;
}

BOOL IDF_FILE::ReadRecord(int index)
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
        for (long i = 0; i < m_cacheCount; ++i)
        {
            if (m_cacheIndex[i] == (dword)index)
            {
                m_fieldCount = m_cache[i].count;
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
        m_cache[m_cacheNext].count = m_fieldCount;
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

const char * IDF_FILE::GetField(int index, char * name)
{
    if (index >= m_count || index < 0)
        return 0;

    ReadRecord(index);

    for (dword i = 0; i < m_fieldCount; ++i)
    {
        if (_strcmpi(name, m_fields[i].name) == 0)
        {
            m_fieldIndex = i;
            return m_fields[i].value;
        }
    }

    return 0;
}
