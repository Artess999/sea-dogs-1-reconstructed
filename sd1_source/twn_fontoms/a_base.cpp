#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "TWN_FONTOMS.h"

GAME_ENTITY::GAME_ENTITY()
{
    memset(&m_matrix, 0, sizeof(m_matrix));
    memset(m_angles.v, 0, sizeof(m_angles.v));
    memset(m_value, 0, sizeof(m_value));
    m_active = 1;
    m_handle = -1;
}

BOOL GAME_ENTITY::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

long GAME_ENTITY::Execute(dword delta)
{
    return 0;
}

long GAME_ENTITY::Realize(dword, long)
{
    return 1;
}

long GAME_ENTITY::ProcessMessage(LPBYTE pData)
{
    return 0;
}

dword GAME_ENTITY::SetAllValues(float posX, float posY, float posZ, float dirX, float dirY, float dirZ)
{
    m_value[0] = posX;
    m_value[1] = posY;
    m_value[2] = posZ;
    m_value[3] = dirX;
    m_value[4] = dirY;
    m_value[5] = dirZ;
    return 1;
}

dword GAME_ENTITY::SetValue(dword componentIndex, float componentValue)
{
    m_value[componentIndex] = componentValue;
    return 1;
}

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
    Close();
}

BOOL IDF::Open(const char *filename)
{
    m_hFile = CreateFileA(filename, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (m_hFile == INVALID_HANDLE_VALUE)
        return 0;
    if (!ReadHeader())
        return 0;
    if (!LoadIndex())
        return 0;

    strcpy(m_filename, filename);
    m_currentRecord = IDF_INVALID_RECORD;
    m_cacheCount = 0;
    m_cacheNext = 0;
    return 1;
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

    m_offsets = (dword *)malloc(sizeof(dword) * m_recordCount);
    if (!m_offsets)
        return 0;
    m_keys = (dword *)malloc(sizeof(dword) * m_recordCount);
    if (!m_keys)
        return 0;

    SetFilePointer(m_hFile, sizeof(m_header0) + sizeof(m_recordCount) + sizeof(m_header2), NULL, FILE_BEGIN);
    dword offset = sizeof(m_header0) + sizeof(m_recordCount) + sizeof(m_header2);
    for (int record = 0; record < m_recordCount; ++record)
    {
        m_offsets[record] = offset;
        LoadRecord(record);
        m_keys[record] = m_fields[0].id;
        offset += sizeof(IDF_FIELD) * m_fieldCount + sizeof(dword);
        SetFilePointer(m_hFile, offset, NULL, FILE_BEGIN);
    }
    return 1;
}

BOOL IDF::ReadHeader()
{
    if (!m_hFile)
        return 0;

    SetFilePointer(m_hFile, 0, NULL, FILE_BEGIN);
    DWORD bytesRead;
    return ReadFile(m_hFile, &m_header0, sizeof(m_header0) + sizeof(m_recordCount) + sizeof(m_header2), &bytesRead,
                    NULL);
}

BOOL IDF::LoadRecord(int recordIndex)
{
    if (!m_hFile)
        return 0;
    if (recordIndex >= m_recordCount)
        return 0;
    if (!m_offsets)
        return 0;

    if (m_cacheEnabled)
    {
        for (int cacheIndex = 0; cacheIndex < m_cacheCount; ++cacheIndex)
        {
            if (m_cacheIds[cacheIndex] == recordIndex)
            {
                m_fieldCount = m_cache[cacheIndex].fieldCount;
                memcpy(m_fields, m_cache[cacheIndex].fields, sizeof(IDF_FIELD) * m_fieldCount);
                return 1;
            }
        }
    }

    SetFilePointer(m_hFile, m_offsets[recordIndex], NULL, FILE_BEGIN);
    DWORD bytesRead;
    if (!ReadFile(m_hFile, &m_fieldCount, sizeof(m_fieldCount), &bytesRead, NULL))
        return 0;
    if (m_fieldCount > (int)(sizeof(m_fields) / sizeof(m_fields[0])))
        m_fieldCount = (int)(sizeof(m_fields) / sizeof(m_fields[0]));
    if (!ReadFile(m_hFile, m_fields, sizeof(IDF_FIELD) * m_fieldCount, &bytesRead, NULL))
        return 0;

    m_currentRecord = recordIndex;
    if (m_cacheEnabled)
    {
        m_cache[m_cacheNext].fieldCount = m_fieldCount;
        memcpy(m_cache[m_cacheNext].fields, m_fields, sizeof(IDF_FIELD) * m_fieldCount);
        m_cacheIds[m_cacheNext] = recordIndex;
        if (m_cacheCount < (int)(sizeof(m_cache) / sizeof(m_cache[0])))
            ++m_cacheCount;
        ++m_cacheNext;
        if (m_cacheNext >= (int)(sizeof(m_cache) / sizeof(m_cache[0])))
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
