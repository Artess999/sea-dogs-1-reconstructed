#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "TWN_FONTOMS.h"

TWN_FONTOMS_BASE::TWN_FONTOMS_BASE()
{
    memset(m_matrix, 0, sizeof(m_matrix));
    memset(m_104, 0, sizeof(m_104));
    memset(m_value, 0, sizeof(m_value));
    m_18 = 1;
    m_handle = -1;
}

dword TWN_FONTOMS_BASE::Init(void * api)
{
    (void)api;
    m_flags = 0x10;
    return 1;
}

dword TWN_FONTOMS_BASE::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword TWN_FONTOMS_BASE::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 1;
}

dword TWN_FONTOMS_BASE::ProcessMessage(MESSAGE * message)
{
    (void)message;
    return 0;
}

dword TWN_FONTOMS_BASE::Set6(float v0, float v1, float v2, float v3,
                             float v4, float v5)
{
    m_value[0] = v0;
    m_value[1] = v1;
    m_value[2] = v2;
    m_value[3] = v3;
    m_value[4] = v4;
    m_value[5] = v5;
    return 1;
}

dword TWN_FONTOMS_BASE::SetValue(dword index, float value)
{
    m_value[index] = value;
    return 1;
}

TWN_IDF::TWN_IDF()
{
    m_recordCount = 0;
    m_hFile = 0;
    m_header2 = 0;
    m_offsets = 0;
    m_sizes = 0;
    m_currentRecord = (dword)-1;
    m_cacheCount = 0;
    m_cacheNext = 0;
    m_cacheEnabled = 1;
}

TWN_IDF::~TWN_IDF()
{
    Close();
}

BOOL TWN_IDF::Open(const char * filename)
{
    m_hFile = CreateFileA(filename, GENERIC_READ, FILE_SHARE_READ, NULL,
                          OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (m_hFile == INVALID_HANDLE_VALUE)
        return 0;
    if (!ReadHeader())
        return 0;
    if (!LoadIndex())
        return 0;

    strcpy(m_filename, filename);
    m_currentRecord = (dword)-1;
    m_cacheCount = 0;
    m_cacheNext = 0;
    return 1;
}

void TWN_IDF::Close()
{
    if (m_hFile)
        CloseHandle(m_hFile);
    if (m_offsets)
        free(m_offsets);
    if (m_sizes)
        free(m_sizes);
    m_offsets = 0;
    m_sizes = 0;
    m_hFile = 0;
    m_cacheCount = 0;
    m_cacheNext = 0;
}

BOOL TWN_IDF::LoadIndex()
{
    if (m_offsets)
        free(m_offsets);
    if (m_sizes)
        free(m_sizes);

    m_offsets = (dword *)malloc(4 * m_recordCount);
    if (!m_offsets)
        return 0;
    m_sizes = (dword *)malloc(4 * m_recordCount);
    if (!m_sizes)
        return 0;

    SetFilePointer(m_hFile, 12, NULL, FILE_BEGIN);
    dword pos = 12;
    for (int i = 0; i < m_recordCount; ++i)
    {
        m_offsets[i] = pos;
        LoadRecord(i);
        m_sizes[i] = m_fields[0].unk_00;
        pos += TWN_IDF_FIELD_SIZE * m_fieldCount + 4;
        SetFilePointer(m_hFile, pos, NULL, FILE_BEGIN);
    }
    return 1;
}

BOOL TWN_IDF::ReadHeader()
{
    if (!m_hFile)
        return 0;

    SetFilePointer(m_hFile, 0, NULL, FILE_BEGIN);
    DWORD bytesRead;
    return ReadFile(m_hFile, &m_header0, 12, &bytesRead, NULL);
}

BOOL TWN_IDF::LoadRecord(int index)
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
            if ((int)m_cacheIds[i] == index)
            {
                m_fieldCount = m_cache[i].fieldCount;
                memcpy(m_fields, m_cache[i].fields,
                       TWN_IDF_FIELD_SIZE * m_fieldCount);
                return 1;
            }
        }
    }

    SetFilePointer(m_hFile, m_offsets[index], NULL, FILE_BEGIN);
    DWORD bytesRead;
    if (!ReadFile(m_hFile, &m_fieldCount, 4, &bytesRead, NULL))
        return 0;
    if (m_fieldCount > TWN_IDF_MAX_FIELDS)
        m_fieldCount = TWN_IDF_MAX_FIELDS;
    if (!ReadFile(m_hFile, m_fields, TWN_IDF_FIELD_SIZE * m_fieldCount,
                  &bytesRead, NULL))
        return 0;

    m_currentRecord = (dword)index;
    if (m_cacheEnabled)
    {
        m_cache[m_cacheNext].fieldCount = m_fieldCount;
        memcpy(m_cache[m_cacheNext].fields, m_fields,
               TWN_IDF_FIELD_SIZE * m_fieldCount);
        m_cacheIds[m_cacheNext] = (dword)index;
        if (m_cacheCount < TWN_IDF_CACHE_SIZE)
            ++m_cacheCount;
        ++m_cacheNext;
        if (m_cacheNext >= TWN_IDF_CACHE_SIZE)
            m_cacheNext = 0;
    }
    return 1;
}

const char * TWN_IDF::FindField(int record, const char * fieldName)
{
    if (record >= m_recordCount)
        return 0;
    if (record < 0)
        return 0;

    LoadRecord(record);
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
