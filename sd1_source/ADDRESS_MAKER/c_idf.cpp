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

int IDF::Open(const char *fileName)
{
    m_hFile = CreateFileA(fileName, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);

    if (m_hFile == INVALID_HANDLE_VALUE)
        return 0;

    if (!m_hFile)
        goto error;

    SetFilePointer(m_hFile, 0, 0, FILE_BEGIN);

    DWORD bytesRead;

    if (!ReadFile(m_hFile, &m_header0, 0x0C, &bytesRead, 0))
        goto error;

    if (!LoadIndex())
        return 0;

    strcpy(m_filename, fileName);
    m_currentRecord = IDF_INVALID_RECORD;
    m_cacheCount = 0;
    m_cacheNext = 0;
    return 1;

error:
    return 0;
}

void IDF::Close()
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

BOOL IDF::LoadIndex()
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

    SetFilePointer(m_hFile, 12, 0, FILE_BEGIN);

    LONG offset = 12;

    for (int i = 0; i < m_recordCount; ++i)
    {
        m_offsets[i] = offset;
        LoadRecord(i);

        dword fields = m_fieldCount;
        m_keys[i] = m_fields[0].id;
        offset += 132 * fields + 4;
        SetFilePointer(m_hFile, offset, 0, FILE_BEGIN);
    }

    return 1;
}

BOOL IDF::LoadRecord(int index)
{
    HANDLE handle = m_hFile;

    if (!handle)
        return 0;

    if (index >= m_recordCount)
        return 0;

    if (!m_offsets)
        return 0;

    if (m_cacheEnabled)
    {
        for (long i = 0; i < m_cacheCount; ++i)
        {
            if (m_cacheIds[i] == index)
            {
                m_fieldCount = m_cache[i].fieldCount;
                memcpy(m_fields, m_cache[i].fields, 132 * m_fieldCount);
                return 1;
            }
        }
    }

    SetFilePointer(handle, m_offsets[index], 0, FILE_BEGIN);

    DWORD bytesRead;

    if (!ReadFile(m_hFile, &m_fieldCount, 4, &bytesRead, 0))
        return 0;

    if (m_fieldCount > 0x20)
        m_fieldCount = 0x20;

    if (!ReadFile(m_hFile, m_fields, 132 * m_fieldCount, &bytesRead, 0))
        return 0;

    m_currentRecord = index;

    if (m_cacheEnabled)
    {
        m_cache[m_cacheNext].fieldCount = m_fieldCount;
        memcpy(m_cache[m_cacheNext].fields, m_fields, 132 * m_fieldCount);
        m_cacheIds[m_cacheNext] = index;

        if (m_cacheCount < 0x20)
            ++m_cacheCount;

        ++m_cacheNext;

        if (m_cacheNext >= 0x20)
            m_cacheNext = 0;
    }

    return 1;
}

const char *IDF::FindField(int index, const char *name)
{
    if (index >= m_recordCount || index < 0)
        return 0;

    LoadRecord(index);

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
