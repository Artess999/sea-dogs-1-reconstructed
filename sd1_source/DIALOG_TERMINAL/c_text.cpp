#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "DIALOG_TERMINAL.h"

void RECT_F::Offset(float dx, float dy)
{
    left = left + dx;
    right = right + dx;
    top = top + dy;
    bottom = bottom + dy;
}

DT_TEXT::DT_TEXT()
{
    m_rawData = 0;
    m_textData = 0;
    m_fileSize = 0;
}

DT_TEXT::~DT_TEXT()
{
    if (m_rawData)
        free(m_rawData);
    m_rawData = 0;
    if (m_textData)
        free(m_textData);
    m_textData = 0;
}

int DT_TEXT::LoadFile(const char * name)
{
    if (!name)
        return 0;
    strcpy(m_filename, name);
    HANDLE h = CreateFileA(m_filename, GENERIC_READ, FILE_SHARE_READ, 0,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (h == INVALID_HANDLE_VALUE)
        return 0;
    dword size = GetFileSize(h, 0);
    m_fileSize = size;
    if (size == (dword)-1)
    {
        CloseHandle(h);
        return 0;
    }
    if (m_rawData)
        free(m_rawData);
    m_rawData = 0;
    m_rawData = malloc(size);
    if (!m_rawData)
    {
        CloseHandle(h);
        return 0;
    }
    dword read = 0;
    ReadFile(h, m_rawData, size, &read, 0);
    if (read != size)
    {
        if (m_rawData)
            free(m_rawData);
        m_rawData = 0;
        CloseHandle(h);
        return 0;
    }
    if (m_textData)
        free(m_textData);
    m_textData = 0;
    m_textData = malloc(size);
    if (!m_textData)
    {
        CloseHandle(h);
        if (m_rawData)
            free(m_rawData);
        m_rawData = 0;
        return 0;
    }
    memcpy(m_textData, m_rawData, size);
    CloseHandle(h);
    if (m_rawData && m_textData)
    {
        char * p = (char *)m_textData;
        for (dword i = 0; i < size; ++i)
        {
            if (p[i] == '>')
                p[i] = 0;
        }
    }
    char * str = 0;
    int pos = FindTag(0, 'N', &str);
    if (pos >= 0)
    {
        int count = 0;
        while (1)
        {
            if (count == 0)
            {
                SelectRecord(str);
                break;
            }
            ++count;
            if (pos < 0)
                break;
            pos = FindTag(pos + 1, 'N', &str);
            if (pos < 0)
                break;
        }
    }
    return 1;
}

int DT_TEXT::SelectIndex(int index)
{
    char * str = 0;
    int pos = FindTag(0, 'N', &str);
    if (pos < 0)
        return 0;
    int count = 0;
    while (1)
    {
        if (count == index)
            break;
        ++count;
        pos = FindTag(pos + 1, 'N', &str);
        if (pos < 0)
            return 0;
    }
    return SelectRecord(str);
}

int DT_TEXT::SelectRecord(const char * name)
{
    char * str = 0;
    int pos = -1;
    while (1)
    {
        pos = FindTag(pos + 1, 'N', &str);
        if (pos < 0)
            return 0;
        if (_strcmpi(name, str) == 0)
            break;
    }
    m_recordName = str;
    m_recordIndex = pos;
    if (FindTag(pos, 'T', &str) >= 0)
        m_recordTitle = str;
    else
        m_recordTitle = 0;
    m_linkCount = 0;
    if (!m_rawData)
        return 1;
    if (pos + 1 < 0)
        return 1;
    ++pos;
    while (1)
    {
        pos = FindTag(pos, '*', &str);
        if (pos < 0)
            break;
        char c = ((char *)m_rawData)[pos + 1];
        if (c == 'L')
        {
            if (pos < 0)
                return 1;
            if (IsLinkOne(pos))
            {
                m_links[m_linkCount].m_name = str;
                m_links[m_linkCount].m_tag = (dword)pos;
                if (FindTextTag(pos + 1, &str) >= 0)
                    m_links[m_linkCount].m_title = str;
                ++m_linkCount;
            }
            ++pos;
            continue;
        }
        if (c != 'N')
        {
            ++pos;
            if (pos >= 0 && pos <= (int)m_fileSize)
                continue;
        }
        return 1;
    }
    return 1;
}

int DT_TEXT::IsLinkOne(int pos)
{
    char * raw = (char *)m_rawData;
    char c;
    if (raw[pos] == '<' && raw[pos + 1] == 'L')
    {
        int limit = (int)m_fileSize - 1;
        int commas = 0;
        if (pos < limit)
        {
            while (1)
            {
                c = raw[pos];
                if (c == ',')
                    ++commas;
                if (commas == 2)
                    return raw[pos + 1] == '1';
                if (c != '>')
                {
                    ++pos;
                    if (pos < limit)
                        continue;
                }
                return 0;
            }
        }
    }
    return 0;
}

int DT_TEXT::FindTag(int start, char tag, char ** out)
{
    int found = 0;
    if (start < 0)
        return -1;
    int size = (int)m_fileSize;
    if (start >= size)
        return -1;
    char * raw = (char *)m_rawData;
    if (!raw)
        return -1;
    int wildcard = 0;
    if (tag == '*')
        wildcard = 1;
    int result = -1;
    int pos = start;
    while (1)
    {
        if (found && raw[pos] == '>')
        {
            ((char *)m_textData)[pos] = 0;
            return result;
        }
        if (raw[pos] == '<')
        {
            if (pos >= size - 1)
                return -1;
            if (wildcard)
            {
                found = 1;
                result = pos;
                char * p = raw + pos + 2;
                int count = 0;
                while (1)
                {
                    char c = p[count];
                    int j = 0;
                    for (j = 0; j < 4; ++j)
                    {
                        if (c == g_seps[j])
                            break;
                    }
                    if (j == 4)
                        break;
                    ++count;
                }
                pos += count + 2;
                *out = (char *)m_textData + pos;
            }
            else if (raw[pos + 1] == tag)
            {
                found = 1;
                result = pos;
                char * p = raw + pos + 2;
                int count = 0;
                while (1)
                {
                    char c = p[count];
                    int j = 0;
                    for (j = 0; j < 4; ++j)
                    {
                        if (c == g_seps[j])
                            break;
                    }
                    if (j == 4)
                        break;
                    ++count;
                }
                pos += count + 2;
                *out = (char *)m_textData + pos;
            }
        }
        ++pos;
        if (pos >= size)
            return -1;
    }
}

int DT_TEXT::GetLink(int index, const char ** out)
{
    *out = 0;
    char * raw = (char *)m_rawData;
    if (!raw)
        return 0;
    if (index < 0)
        return 0;
    if (index >= m_linkCount)
        return 0;
    int tag = (int)m_links[index].m_tag;
    if (raw[tag] != '<')
        return 0;
    if (raw[tag + 1] != 'L')
        return 0;
    int limit = (int)m_fileSize - 1;
    if (tag >= limit)
        return 0;
    int commas = 0;
    int pos = tag;
    while (1)
    {
        char c = raw[pos];
        if (c == ',')
            ++commas;
        if (commas == 3)
            break;
        if (c == '>')
            return 0;
        ++pos;
        if (pos >= limit)
            return 0;
    }
    char name[256];
    strcpy(name, (char *)m_textData + pos + 1);
    char * field;
    if (FindActionTag(tag + 1, &field) < 0)
        *out = 0;
    else
    {
        *out = g_linkText;
        strcpy(g_linkText, field);
    }
    if (_strcmpi(name, g_exit) == 0)
        return 0;
    SelectRecord(name);
    return 1;
}
