#include <windows.h>
#include "idf.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "CORE.h"

// ---------------------------------------------------------------------------
// 0x1000D4E0 . 0x1000D740: path and interface.ini helpers.
// ---------------------------------------------------------------------------

int CORE_DIALOG::FindNextAttribute(int start, char **out)
{
    if (!m_origData)
        return -1;
    int pos = start;
    if (pos < 0)
        return -1;
    while (pos <= (int)m_dataSize)
    {
        pos = FindTag(pos, '*', out);
        if (pos < 0)
            return -1;
        char c = m_origData[pos + 1];
        if (c == 'T')
            return pos;
        if (c == 'N' || c == 'L')
            return -1;
        ++pos;
        if (pos < 0)
            return -1;
    }
    return -1;
}

CORE_PATH::CORE_PATH(const char *sub, const char *logic, const char *lang)
{
    GetCurrentDirectoryA(0xFFu, m_path);
    memcpy(m_path + strlen(m_path), g_pathSeparator, 2);
    if (logic)
        strcat(m_path, logic);
    if (sub)
        strcat(m_path, sub);
    m_lang[0] = 0;
    if (lang)
        strcpy(m_lang, lang);
    m_iniFile[0] = 0;
    if (lang)
        sprintf(m_iniFile, g_interfaceIniPathFormat, lang);
}

const char *__fastcall CORE_FindDelimiter(const char *text, const char *delim)
{
    const char *cursor = text;
    if (!text)
        return 0;
    if (!delim)
        return 0;
    const char *delimStart = delim;
    if (!strlen(text))
        return 0;
    unsigned int textLenPlusOne = (unsigned int)strlen(cursor) + 1;
    int scanLimit = (int)textLenPlusOne - 1;
    int delimLen = (int)strlen(delim);
    int scanPos = 0;
    if (scanLimit > 0)
    {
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
                    char expected = *delim;
                    char actual = *cursor;
                    ++delim;
                    ++cursor;
                    if (actual != expected)
                        break;
                    if (++matchIndex >= delimLen)
                        goto found;
                }
                delim = delimStart;
                scanLimit = (int)textLenPlusOne - 1;
                cursor = matchStart;
            }
            ++cursor;
            ++scanPos;
        } while (scanPos < scanLimit);
        return 0;
    }
    if (textLenPlusOne == 1)
        return 0;
found:
    if (*cursor == ' ')
    {
        char ch;
        do
        {
            ch = *++cursor;
        } while (ch == ' ');
    }
    return cursor;
}

const char *CORE_PATH::ResolveIni(char *source)
{
    char destination[1024];
    char keyName[1024];
    char returnedString[1024];
    memset(destination, 0, sizeof(destination));
    const char *p = source;
    const char *found = CORE_FindDelimiter(source, g_iniHashDelimiter1);
    if (!found)
        return 0;

    do
    {
        strncat(destination, p, found - p - 1);
        p = found;
        if (found && g_iniHashDelimiter2[0])
        {
            int len = (int)strlen(found) + 1;
            char *key = keyName;
            int remain = len - 2;
            if (len != 1)
            {
                char stop = g_iniHashDelimiter2[0];
                do
                {
                    if (*p == stop)
                        break;
                    *key++ = *p++;
                } while (remain--);
            }
            *key = 0;
            if (remain > 0)
                ++p;
        }
        else
        {
            p = 0;
        }
        returnedString[0] = 0;
        GetPrivateProfileStringA(g_interfaceIniSection, keyName, g_defaultIniValue, returnedString, 0x400u, m_iniFile);
        strcat(destination, returnedString);
        found = CORE_FindDelimiter(p, g_iniHashDelimiter3);
    } while (found);

    if (p)
        strcat(destination, p);
    int len = (int)strlen(destination) + 1;
    memcpy(source, destination, len);
    return (const char *)len;
}

const char *CORE_PATH::ResolveText(char *buffer, const char *key)
{
    const char *result;
    if (buffer)
    {
        result = key;
        if (key)
        {
            sprintf(buffer, g_localizedKeyFormat, key);
            return ResolveIni(buffer);
        }
    }
    return result;
}

// ---------------------------------------------------------------------------
// 0x1000D770 . 0x1000DD70: IDF reader.
// ---------------------------------------------------------------------------

CORE_IDF::CORE_IDF()
{
    m_recordCount = 0;
    m_file = 0;
    unk_header0C = 0;
    m_recordOffsets = 0;
    m_recordKeys = 0;
    m_cachedRecord = -1;
    m_cacheCount = 0;
    m_cacheNext = 0;
    m_cacheEnabled = 1;
}

CORE_IDF::~CORE_IDF()
{
    if (m_file)
        CloseHandle(m_file);
    if (m_recordOffsets)
        free(m_recordOffsets);
    if (m_recordKeys)
        free(m_recordKeys);
    m_recordOffsets = 0;
    m_recordKeys = 0;
    m_file = 0;
    m_cacheCount = 0;
    m_cacheNext = 0;
}

int CORE_IDF::Open(const char *fileName)
{
    HANDLE h = CreateFileA(fileName, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    m_file = h;
    if (h == (HANDLE)-1)
        return 0;
    if (!h)
        return 0;
    SetFilePointer(h, 0, 0, 0);
    DWORD read;
    if (!ReadFile(m_file, &unk_header04, 0x0Cu, &read, 0))
        return 0;
    if (!LoadIndex())
        return 0;
    strcpy(m_fileName, fileName);
    m_cachedRecord = -1;
    m_cacheCount = 0;
    m_cacheNext = 0;
    return 1;
}

void CORE_IDF::Close()
{
    if (m_file)
        CloseHandle(m_file);
    if (m_recordOffsets)
        free(m_recordOffsets);
    if (m_recordKeys)
        free(m_recordKeys);
    m_recordOffsets = 0;
    m_recordKeys = 0;
    m_file = 0;
    m_cacheCount = 0;
    m_cacheNext = 0;
}

int CORE_IDF::LoadIndex()
{
    if (m_recordOffsets)
        free(m_recordOffsets);
    if (m_recordKeys)
        free(m_recordKeys);
    m_recordOffsets = (dword *)malloc(4 * m_recordCount);
    if (!m_recordOffsets)
        return 0;
    m_recordKeys = (dword *)malloc(4 * m_recordCount);
    if (!m_recordKeys)
        return 0;

    SetFilePointer(m_file, 12, 0, 0);
    int recordIndex = 0;
    int offset = 12;
    for (; recordIndex < (int)m_recordCount; ++recordIndex)
    {
        m_recordOffsets[recordIndex] = offset;
        LoadRecord(recordIndex);
        dword count = m_fieldCount;
        m_recordKeys[recordIndex] = m_fields[0].id;
        offset += 132 * count + 4;
        SetFilePointer(m_file, offset, 0, 0);
    }
    return 1;
}

int CORE_IDF::LoadRecord(int index)
{
    if (!m_file)
        return 0;
    if (index >= (int)m_recordCount)
        return 0;
    if (!m_recordOffsets)
        return 0;

    if (m_cacheEnabled)
    {
        int count = m_cacheCount;
        for (int i = 0; i < count; ++i)
        {
            if (m_cacheIndices[i] == (dword)index)
            {
                dword fieldCount = m_cache[i].fieldCount;
                m_fieldCount = fieldCount;
                memcpy(m_fields, m_cache[i].fields, 132 * fieldCount);
                return 1;
            }
        }
    }

    SetFilePointer(m_file, m_recordOffsets[index], 0, 0);
    DWORD read;
    if (!ReadFile(m_file, &m_fieldCount, 4u, &read, 0))
        return 0;
    if (m_fieldCount > 0x20u)
        m_fieldCount = 32;
    if (!ReadFile(m_file, m_fields, 132 * m_fieldCount, &read, 0))
        return 0;

    m_cachedRecord = index;
    if (m_cacheEnabled)
    {
        int slot = m_cacheNext;
        m_cache[slot].fieldCount = m_fieldCount;
        memcpy(m_cache[slot].fields, m_fields, 132 * m_fieldCount);
        m_cacheIndices[slot] = (dword)index;
        if (m_cacheCount < 32)
            ++m_cacheCount;
        int next = m_cacheNext + 1;
        m_cacheNext = next;
        if (next >= 32)
            m_cacheNext = 0;
    }
    return 1;
}

int CORE_IDF::FindRecord(const char *fieldName, const char *fieldValue)
{
    m_queryRecord = 0;
    if (!m_recordCount)
        return -1;
    int record = 0;
    for (;;)
    {
        LoadRecord(record);
        unsigned int i = 0;
        if (m_fieldCount)
        {
            for (; _strcmpi(fieldName, m_fields[i].name) || _strcmpi(fieldValue, m_fields[i].value);)
            {
                ++i;
                if (i >= m_fieldCount)
                    break;
            }
            if (i < m_fieldCount)
            {
                m_queryRecord = record;
                return record;
            }
        }
        ++record;
        if ((unsigned int)record >= m_recordCount)
            return -1;
    }
}

int CORE_IDF::FindKey(const char *key)
{
    if (!m_recordKeys)
        return -1;
    int hash = 0;
    char c = *key;
    for (int i = 0; c; ++i)
    {
        hash += c;
        hash += hash << i;
        c = key[i + 1];
    }
    int count = (int)m_recordCount;
    if (count <= 0)
        return -1;
    int result = 0;
    dword *recordKey = m_recordKeys;
    while ((dword)hash != *recordKey)
    {
        if (++result >= count)
            return -1;
        ++recordKey;
    }
    return result;
}

const char *CORE_IDF::GetField(int index, const char *fieldName)
{
    if (index >= (int)m_recordCount)
        return 0;
    if (index < 0)
        return 0;
    LoadRecord(index);
    if (!m_fieldCount)
        return 0;
    unsigned int i = 0;
    IDF_FIELD *field = m_fields;
    do
    {
        if (!_strcmpi(fieldName, field->name))
        {
            m_queryField = i;
            return field->value;
        }
        ++i;
        ++field;
    } while (i < m_fieldCount);
    return 0;
}

// ---------------------------------------------------------------------------
// 0x1000DDE0 . 0x1000DEC0: calendar date.
// ---------------------------------------------------------------------------

CORE_DATE::CORE_DATE()
{
    memset(&unk_34, 0, 0x18);
    memset(&unk_04, 0, 0x18);
    memset(unk_1C, 0, 0x18);
    unk_04 = 60000;
    unk_1C[1] = 1;
    unk_1C[3] = 1;
    unk_1C[4] = 1;
    unk_1C[0] = 0;
    unk_1C[2] = 0;
    unk_1C[5] = 0;
    unk_54 = 0;
    unk_58 = 0;
    unk_4C = 1065353216;
    unk_08 = 60;
    unk_0C = 24;
    unk_10 = 31;
    unk_14 = 12;
    unk_18 = -1;
    unk_50 = -1;
}

void CORE_DATE::Set(int year, int month, int day, int hour, int minute)
{
    m_minute = minute;
    m_hour = hour;
    m_day = day;
    unk_34 = 0;
    m_month = month;
    m_year = year;
}

void CORE_DATE::Format(char *buffer)
{
    if (buffer)
    {
        if (m_month < 1 || m_month > 0xCu)
            m_month = 1;
        wsprintfA(buffer, g_dateFormat, g_monthNames[m_month], m_day, m_year, m_hour, m_minute);
    }
}
