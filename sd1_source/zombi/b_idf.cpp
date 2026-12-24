#include <windows.h>
#include <string.h>
#include <math.h>
#include "ZOMBI.h"

ZOMBI_IDF::ZOMBI_IDF()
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

ZOMBI_IDF::~ZOMBI_IDF()
{
    Close();
}

BOOL ZOMBI_IDF::Open(const char *filename)
{
    m_hFile = CreateFileA(filename, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (m_hFile == INVALID_HANDLE_VALUE)
        return 0;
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

void ZOMBI_IDF::Close()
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

BOOL ZOMBI_IDF::ReadHeader()
{
    if (!m_hFile)
        return 0;
    SetFilePointer(m_hFile, 0, NULL, FILE_BEGIN);
    DWORD bytesRead;
    return ReadFile(m_hFile, &m_header0, 12, &bytesRead, NULL);
}

BOOL ZOMBI_IDF::LoadIndex()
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

    SetFilePointer(m_hFile, 12, NULL, FILE_BEGIN);
    dword fileOffset = 12;
    for (int recordIndex = 0; recordIndex < m_recordCount; ++recordIndex)
    {
        m_offsets[recordIndex] = fileOffset;
        LoadRecord(recordIndex);
        m_keys[recordIndex] = m_fields[0].id;
        fileOffset += 132 * m_fieldCount + 4;
        SetFilePointer(m_hFile, fileOffset, NULL, FILE_BEGIN);
    }
    return 1;
}

BOOL ZOMBI_IDF::LoadRecord(int index)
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
                memcpy(m_fields, m_cache[cacheIndex].fields, 132 * m_fieldCount);
                return 1;
            }
        }
    }

    DWORD bytesRead;
    SetFilePointer(m_hFile, m_offsets[index], NULL, FILE_BEGIN);
    if (!ReadFile(m_hFile, &m_fieldCount, 4, &bytesRead, NULL))
        return 0;
    if (m_fieldCount > 32)
        m_fieldCount = 32;
    if (!ReadFile(m_hFile, m_fields, 132 * m_fieldCount, &bytesRead, NULL))
        return 0;

    m_currentRecord = (dword)index;
    if (m_cacheEnabled)
    {
        m_cache[m_cacheNext].fieldCount = m_fieldCount;
        memcpy(m_cache[m_cacheNext].fields, m_fields, 132 * m_fieldCount);
        m_cacheIds[m_cacheNext] = (dword)index;
        if (m_cacheCount < 32)
            ++m_cacheCount;
        ++m_cacheNext;
        if (m_cacheNext >= 32)
            m_cacheNext = 0;
    }
    return 1;
}

const char *ZOMBI_IDF::FindField(int record, const char *fieldName)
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

float __stdcall CalcDistance(float x1, float y1, float x2, float y2)
{
    float dx = x1 - x2;
    float dy = y1 - y2;
    return (float)sqrt(dx * dx + dy * dy);
}

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new ZOMBI;
}
