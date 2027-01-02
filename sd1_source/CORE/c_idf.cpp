#include <windows.h>
#include "idf.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "CORE.h"

int CORE_DIALOG::FindNextAttribute(int start, char **out)
{
    if (!m_origData)
        return -1;
    int pos = start;
    if (pos < 0)
        return -1;
    do
    {
        pos = FindTag(pos, '*', out);
        if (pos >= 0)
        {
            char ch = m_origData[pos + 1];
            if (ch == 'T')
                return pos;
            if (ch == 'N' || ch == 'L')
                return -1;
            ++pos;
        }
    } while (pos >= 0 && pos <= (int)m_dataSize);
    return -1;
}

LOCALIZED_PATH::LOCALIZED_PATH(const char *sub, const char *logic, const char *lang)
{
    GetCurrentDirectoryA(sizeof(m_dir) - 1, m_dir);
    strcat(m_dir, "\\");
    if (logic)
        strcat(m_dir, logic);
    if (sub)
        strcat(m_dir, sub);
    m_language[0] = 0;
    if (lang)
        strcpy(m_language, lang);
    m_ini[0] = 0;
    if (lang)
        sprintf(m_ini, "RESOURCE\\TEXTS\\%s\\INI\\interface.ini", lang);
}

LOCALIZED_PATH::~LOCALIZED_PATH()
{
}

const char *__fastcall CORE_FindDelimiter(const char *text, const char *delim)
{
    const char *cursor = text;
    const char *delimStart;
    int textLen;
    int delimLen;
    int scanPos;
    int spilledLength = 0;
    if (!text || !delim)
        goto fail;
    delimStart = delim;
    if (!strlen(text))
        goto fail;
    textLen = (int)strlen(text);
    delimLen = (int)strlen(delim);
    scanPos = 0;
    if (textLen > 0)
    {
        spilledLength = textLen;
        do
        {
            const char *matchStart = cursor;
            if (*cursor == *delim)
            {
                int matchIndex = 0;
                if (delimLen <= 0)
                    goto found;
                while (1)
                {
                    if (*cursor++ != *delim++)
                        break;
                    if (++matchIndex >= delimLen)
                        goto found;
                }
                delim = delimStart;
                cursor = matchStart;
            }
            ++cursor;
            ++scanPos;
        } while (scanPos < textLen);
        goto fail;
    }
    if (spilledLength == 0)
        goto fail;
found:
    while (*cursor == ' ')
        ++cursor;
    return cursor;
fail:
    return 0;
}

static __inline const char *CORE_ExtractIniToken(const char *source, char *out, const char *delim)
{
    if (!source || !out || !delim)
        return 0;
    char *dst = out;
    int remaining = (int)strlen(source);
    while (remaining-- != 0)
    {
        if (*source == *delim)
            break;
        *dst++ = *source++;
    }
    *dst = 0;
    return remaining > 0 ? source + 1 : source;
}

void LOCALIZED_PATH::ResolveIni(char *source)
{
    char destination[1024];
    char keyName[1024];
    char returned[1024];
    memset(destination, 0, sizeof(destination));
    const char *cursor = source;
    const char *marker = CORE_FindDelimiter(source, "#");
    if (marker)
    {
        do
        {
            strncat(destination, cursor, (size_t)(marker - cursor - 1));
            const char *next = CORE_ExtractIniToken(marker, keyName, g_iniHashDelimiter);
            cursor = next;
            returned[0] = 0;
            GetPrivateProfileStringA("main", keyName, g_defaultIniValue, returned, sizeof(returned), m_ini);
            strcat(destination, returned);
            marker = CORE_FindDelimiter(cursor, "#");
        } while (marker);
        if (cursor)
            strcat(destination, cursor);
        strcpy(source, destination);
    }
}

void LOCALIZED_PATH::ResolveKey(char *buffer, const char *key)
{
    if (buffer && key)
    {
        sprintf(buffer, "#%s#", key);
        ResolveIni(buffer);
    }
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
    if (m_hFile && m_hFile != INVALID_HANDLE_VALUE)
    {
        CloseHandle(m_hFile);
    }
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
    DWORD read = 0;
    DWORD headerSize = sizeof(m_header0) + sizeof(m_recordCount) + sizeof(m_header2);
    Close();
    m_hFile = CreateFileA(fileName, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    if (m_hFile == INVALID_HANDLE_VALUE)
    {
        m_hFile = 0;
        return 0;
    }
    if (!m_hFile)
        goto fail;
    SetFilePointer(m_hFile, 0, 0, 0);
    if (!ReadFile(m_hFile, &m_header0, headerSize, &read, 0) || read != headerSize)
    {
        goto fail;
    }
    if (!LoadIndex())
        goto fail;
    strncpy(m_filename, fileName, sizeof(m_filename) - 1);
    m_filename[sizeof(m_filename) - 1] = 0;
    m_currentRecord = IDF_INVALID_RECORD;
    m_cacheCount = 0;
    m_cacheNext = 0;
    return 1;
fail:
    Close();
    return 0;
}

void IDF::Close()
{
    if (m_hFile && m_hFile != INVALID_HANDLE_VALUE)
    {
        CloseHandle(m_hFile);
    }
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

int IDF::LoadIndex()
{
    if (m_offsets)
        free(m_offsets);
    if (m_keys)
        free(m_keys);
    m_offsets = 0;
    m_keys = 0;
    if (m_recordCount == 0)
    {
        return 1;
    }
    m_offsets = (dword *)malloc(sizeof(dword) * m_recordCount);
    if (!m_offsets)
        return 0;
    m_keys = (dword *)malloc(sizeof(dword) * m_recordCount);
    if (!m_keys)
    {
        free(m_offsets);
        m_offsets = 0;
        return 0;
    }

    SetFilePointer(m_hFile, sizeof(m_header0) + sizeof(m_recordCount) + sizeof(m_header2), 0, 0);
    int recordIndex = 0;
    int offset = sizeof(m_header0) + sizeof(m_recordCount) + sizeof(m_header2);
    for (; recordIndex < (int)m_recordCount; ++recordIndex)
    {
        m_offsets[recordIndex] = offset;
        LoadRecord(recordIndex);
        dword fieldCount = m_fieldCount;
        m_keys[recordIndex] = fieldCount > 0 ? m_fields[0].id : 0;
        offset += sizeof(IDF_FIELD) * fieldCount + sizeof(dword);
        SetFilePointer(m_hFile, offset, 0, 0);
    }
    return 1;
}

int IDF::LoadRecord(int recordIndex)
{
    if (!m_hFile)
        return 0;
    if (recordIndex < 0 || recordIndex >= (int)m_recordCount)
    {
        return 0;
    }
    if (!m_offsets)
        return 0;

    if (m_cacheEnabled)
    {
        int cacheCount = m_cacheCount;
        for (int i = 0; i < cacheCount; ++i)
        {
            if (m_cacheIds[i] == recordIndex)
            {
                dword fieldCount = m_cache[i].fieldCount;
                m_fieldCount = fieldCount;
                memcpy(m_fields, m_cache[i].fields, sizeof(IDF_FIELD) * fieldCount);
                m_currentRecord = recordIndex;
                return 1;
            }
        }
    }

    SetFilePointer(m_hFile, m_offsets[recordIndex], 0, 0);
    DWORD read;
    if (!ReadFile(m_hFile, &m_fieldCount, sizeof(m_fieldCount), &read, 0))
        return 0;
    if (m_fieldCount > (int)(IDF_FIELD_COUNT))
        m_fieldCount = (int)(IDF_FIELD_COUNT);
    if (!ReadFile(m_hFile, m_fields, sizeof(IDF_FIELD) * m_fieldCount, &read, 0))
        return 0;

    m_currentRecord = recordIndex;
    if (m_cacheEnabled)
    {
        m_cache[m_cacheNext].fieldCount = m_fieldCount;
        memcpy(m_cache[m_cacheNext].fields, m_fields, sizeof(IDF_FIELD) * m_fieldCount);
        m_cacheIds[m_cacheNext] = recordIndex;
        if (m_cacheCount < (int)(IDF_CACHE_ENTRY_COUNT))
            ++m_cacheCount;
        int next = ++m_cacheNext;
        if (next >= (int)(IDF_CACHE_ENTRY_COUNT))
            m_cacheNext = 0;
    }
    return 1;
}

int IDF::FindRecord(const char *fieldName, const char *fieldValue)
{
    m_lastFindRecord = 0;
    for (unsigned int recordIndex = 0; recordIndex < m_recordCount; ++recordIndex)
    {
        LoadRecord(recordIndex);
        for (unsigned int fieldIndex = 0; fieldIndex < m_fieldCount; ++fieldIndex)
        {
            if (!_strcmpi(fieldName, m_fields[fieldIndex].name) && !_strcmpi(m_fields[fieldIndex].value, fieldValue))
            {
                m_lastFindRecord = recordIndex;
                return recordIndex;
            }
        }
    }
    return IDF_INVALID_RECORD;
}

int IDF::FindKey(const char *key)
{
    if (!m_keys)
        return IDF_INVALID_RECORD;
    int hash = 0;
    for (int i = 0; key[i]; ++i)
    {
        hash += key[i];
        hash += hash << i;
    }
    int count = (int)m_recordCount;
    for (int j = 0; j < count; ++j)
    {
        if ((dword)hash == m_keys[j])
            return j;
    }
    return IDF_INVALID_RECORD;
}

const char *IDF::FindField(int recordIndex, const char *fieldName)
{
    if (recordIndex >= (int)m_recordCount)
        return 0;
    if (recordIndex < 0)
        return 0;
    LoadRecord(recordIndex);
    for (unsigned int i = 0; i < m_fieldCount; ++i)
    {
        if (!_strcmpi(fieldName, m_fields[i].name))
        {
            m_lastFieldIndex = i;
            return m_fields[i].value;
        }
    }
    return 0;
}

GAME_DATE::GAME_DATE()
{
    memset(&m_time, 0, sizeof(m_time));
    memset(m_divisors, 0, sizeof(m_divisors));
    memset(m_resets, 0, sizeof(m_resets));
    m_divisors[0] = 60000;
    m_resets[0] = 0;
    m_resets[1] = 1;
    m_resets[2] = 0;
    m_resets[3] = 1;
    m_resets[4] = 1;
    m_resets[5] = 0;
    m_rate = 1.0f;
    m_divisors[1] = 60;
    m_divisors[2] = 24;
    m_divisors[3] = 31;
    m_divisors[4] = 12;
    m_divisors[5] = -1;
    m_watchUnit = -1;
    m_rolloverFlag = 0;
    m_waitForSavedDate = 0;
}

void GAME_DATE::Set(int year, int month, int day, int hour, int minute)
{
    m_time.m_minute = minute;
    m_time.m_hour = hour;
    m_time.m_day = day;
    m_time.m_milliseconds = 0;
    m_time.m_month = month;
    m_time.m_year = year;
}

void GAME_DATE::Format(char *buffer)
{
    if (buffer)
    {
        if (m_time.m_month < 1 || m_time.m_month > 12)
            m_time.m_month = 1;
        wsprintfA(
            buffer,
            "%s %d, %d, %d.%d",
            g_monthNames[m_time.m_month - 1],
            m_time.m_day,
            m_time.m_year,
            m_time.m_hour,
            m_time.m_minute);
    }
}
