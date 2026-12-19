#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "SQUAD_CONTROL.h"

SQC_IDF::SQC_IDF()
{
    m_recordCount = 0;
    m_hFile = 0;
    m_header2 = 0;
    m_offsets = 0;
    m_keys = 0;
    m_currentRecord = 0xFFFFFFFF;
    m_cacheCount = 0;
    m_cacheNext = 0;
    m_cacheEnabled = 1;
}

BOOL SQC_IDF::Open(const char * filename)
{
    m_hFile = CreateFileA(filename, GENERIC_READ, FILE_SHARE_READ, 0,
                          OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (m_hFile == INVALID_HANDLE_VALUE)
    {
        m_hFile = INVALID_HANDLE_VALUE;
        return 0;
    }
    if (!ReadHeader())
        return 0;
    if (!LoadIndex())
        return 0;
    strcpy(m_filename, filename);
    m_currentRecord = 0xFFFFFFFF;
    m_cacheCount = 0;
    m_cacheNext = 0;
    return 1;
}

void SQC_IDF::Close()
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

BOOL SQC_IDF::LoadIndex()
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
        m_keys[i] = m_fields[0].unk_00;
        offset += 132 * (int)m_fieldCount + 4;
        SetFilePointer(m_hFile, offset, 0, FILE_BEGIN);
    }
    return 1;
}

BOOL SQC_IDF::LoadRecord(int index)
{
    if (!m_hFile)
        return 0;
    if (index >= m_recordCount)
        return 0;
    if (!m_offsets)
        return 0;
    DWORD bytesRead;
    if (m_cacheEnabled)
    {
        int count = m_cacheCount;
        if (count > 0)
        {
            for (int i = 0; i < count; ++i)
            {
                if (m_cacheIds[i] == (dword)index)
                {
                    m_fieldCount = m_cache[i].fieldCount;
                    memcpy(m_fields, m_cache[i].fields, 132 * m_fieldCount);
                    return 1;
                }
            }
        }
    }
    SetFilePointer(m_hFile, m_offsets[index], 0, FILE_BEGIN);
    if (!ReadFile(m_hFile, &m_fieldCount, 4, &bytesRead, 0))
        return 0;
    if (m_fieldCount > 0x20)
        m_fieldCount = 0x20;
    if (!ReadFile(m_hFile, m_fields, 132 * m_fieldCount, &bytesRead, 0))
        return 0;
    m_currentRecord = index;
    if (m_cacheEnabled)
    {
        int slot = m_cacheNext;
        m_cache[slot].fieldCount = m_fieldCount;
        memcpy(m_cache[slot].fields, m_fields, 132 * m_fieldCount);
        m_cacheIds[slot] = index;
        if (m_cacheCount < 32)
            m_cacheCount++;
        m_cacheNext++;
        if (m_cacheNext >= 32)
            m_cacheNext = 0;
    }
    return 1;
}

int SQC_IDF::FindRecord(const char * name, const char * value)
{
    m_lastRecord = 0;
    if (!m_recordCount)
        return -1;
    for (int rec = 0; rec < m_recordCount; ++rec)
    {
        LoadRecord(rec);
        for (int i = 0; i < (int)m_fieldCount; ++i)
        {
            if (_stricmp(name, m_fields[i].name) == 0 &&
                _stricmp(value, m_fields[i].value) == 0)
            {
                m_lastRecord = (dword)rec;
                return rec;
            }
        }
    }
    return -1;
}

const char * SQC_IDF::FindField(int record, const char * fieldName)
{
    if (record >= m_recordCount)
        return 0;
    if (record < 0)
        return 0;
    LoadRecord(record);
    for (int i = 0; i < (int)m_fieldCount; ++i)
    {
        if (_stricmp(fieldName, m_fields[i].name) == 0)
        {
            m_lastFieldIndex = i;
            return m_fields[i].value;
        }
    }
    return 0;
}
