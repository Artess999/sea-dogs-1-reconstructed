#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "FANTOMS.h"

extern const float g_lightGoodsWeightFactor = 0.05f;
extern const float g_maxTraitValue = 9.0f;
extern const float g_baseTraitValue = 12.0f;
extern const float g_traitClassFactor = 1.5f;

IDF::IDF()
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

IDF::~IDF()
{
    Close();
}

BOOL IDF::Open(const char *filename)
{
    m_hFile = CreateFileA(filename, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (m_hFile == INVALID_HANDLE_VALUE)
        return 0;
    if (!m_hFile)
        goto fail;

    SetFilePointer(m_hFile, 0, NULL, FILE_BEGIN);
    DWORD bytesRead;
    if (!ReadFile(m_hFile, &m_header0, 12, &bytesRead, NULL))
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

void IDF::Close()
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

BOOL IDF::LoadIndex()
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
    dword recordOffset = 12;
    for (int recordIndex = 0; recordIndex < m_recordCount; ++recordIndex)
    {
        m_offsets[recordIndex] = recordOffset;
        LoadRecord(recordIndex);
        m_sizes[recordIndex] = m_fields[0].unk_00;
        recordOffset += FANTOMS_IDF_FIELD_SIZE * m_fieldCount + 4;
        SetFilePointer(m_hFile, recordOffset, NULL, FILE_BEGIN);
    }
    return 1;
}

BOOL IDF::LoadRecord(int index)
{
    if (!m_hFile)
        return 0;
    if (index >= m_recordCount)
        return 0;
    if (!m_offsets)
        return 0;

    if (m_cacheEnabled)
    {
        for (int cacheIndex = 0; cacheIndex < m_cacheCount; ++cacheIndex)
        {
            if ((int)m_cacheIds[cacheIndex] == index)
            {
                m_fieldCount = m_cache[cacheIndex].fieldCount;
                memcpy(m_fields, m_cache[cacheIndex].fields, FANTOMS_IDF_FIELD_SIZE * m_fieldCount);
                return 1;
            }
        }
    }

    SetFilePointer(m_hFile, m_offsets[index], NULL, FILE_BEGIN);
    DWORD bytesRead;
    if (!ReadFile(m_hFile, &m_fieldCount, 4, &bytesRead, NULL))
        return 0;
    if (m_fieldCount > FANTOMS_IDF_MAX_FIELDS)
        m_fieldCount = FANTOMS_IDF_MAX_FIELDS;
    if (!ReadFile(m_hFile, m_fields, FANTOMS_IDF_FIELD_SIZE * m_fieldCount, &bytesRead, NULL))
        return 0;

    m_currentRecord = (dword)index;
    if (m_cacheEnabled)
    {
        m_cache[m_cacheNext].fieldCount = m_fieldCount;
        memcpy(m_cache[m_cacheNext].fields, m_fields, FANTOMS_IDF_FIELD_SIZE * m_fieldCount);
        m_cacheIds[m_cacheNext] = (dword)index;
        if (m_cacheCount < FANTOMS_IDF_CACHE_SIZE)
            ++m_cacheCount;
        ++m_cacheNext;
        if (m_cacheNext >= FANTOMS_IDF_CACHE_SIZE)
            m_cacheNext = 0;
    }
    return 1;
}

const char *IDF::FindField(int record, const char *fieldName)
{
    if (record >= m_recordCount)
        return 0;
    if (record < 0)
        return 0;

    LoadRecord(record);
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

static char *g_monthNames[12] = {"January", "February", "March",     "April",   "May",      "June",
                                 "July",    "August",   "September", "October", "November", "December"};

void FormatFantomsDate(char *buffer, int month, int day, int year, int timeValue)
{
    sprintf(buffer, "%s %d, %d, %d.%d", g_monthNames[month], day, year, timeValue, timeValue);
}
