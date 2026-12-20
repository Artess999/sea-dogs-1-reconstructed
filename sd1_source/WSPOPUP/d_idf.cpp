#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "WSPOPUP.h"

// Static constants from the shared IDF parser unit. They are not referenced
// by this module's linked bodies but remain in the reference .data block.
static int g_unk_b058 = 0x23;
static int g_unk_b05c = 0x23;
static char g_unk_b060[8] = "main";
static int g_unk_b068 = 0x23;
static char g_unk_b06c[5] = "#%s#";
static char g_unk_b074[5] = "#%s#";
static int g_unk_b07c = 0x40;
static int g_unk_b080 = 0x40;
static int g_unk_b084 = 0x40;
static char g_unk_b088[12] = "%d,%d,%d,%d";
static char g_unk_b094[15] = "%d,%d,%d,%d,%s";
static char g_unk_b0a4[12] = "%d,%d,%d,%d";
static char g_unk_b0b0[15] = "%d,%d,%d,%d,%s";
static char g_unk_b0c0[6] = "%d,%d";

WSPOPUP_IDF::WSPOPUP_IDF()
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

WSPOPUP_IDF::~WSPOPUP_IDF()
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

void WSPOPUP_IDF::Close()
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

BOOL WSPOPUP_IDF::Open(const char *filename)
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

BOOL WSPOPUP_IDF::LoadIndex()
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
    dword recordOffset = 12;
    for (int recordIndex = 0; recordIndex < m_recordCount; ++recordIndex)
    {
        m_offsets[recordIndex] = recordOffset;
        LoadRecord(recordIndex);
        m_keys[recordIndex] = m_fields[0].unk_00;
        recordOffset += 132 * m_fieldCount + 4;
        SetFilePointer(m_hFile, recordOffset, NULL, FILE_BEGIN);
    }
    return 1;
}

BOOL WSPOPUP_IDF::LoadRecord(int index)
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

    SetFilePointer(m_hFile, m_offsets[index], NULL, FILE_BEGIN);
    DWORD bytesRead;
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

int WSPOPUP_IDF::FindRecord(const char *name)
{
    if (!m_keys)
        return -1;

    int hashValue = 0;
    int charIndex = 0;
    while (name[charIndex])
    {
        hashValue += name[charIndex];
        hashValue += hashValue << charIndex;
        ++charIndex;
    }

    for (int recordIndex = 0; recordIndex < m_recordCount; ++recordIndex)
    {
        if (hashValue == (int)m_keys[recordIndex])
            return recordIndex;
    }
    return -1;
}

const char *WSPOPUP_IDF::FindField(int record, const char *fieldName)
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
