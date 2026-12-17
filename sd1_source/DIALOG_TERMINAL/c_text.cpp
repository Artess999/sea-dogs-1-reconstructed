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

int DT_TEXT::LoadFile(char * name)
{
    if (!name)
        return 0;
    strcpy(m_filename, name);
    HANDLE h = CreateFileA(m_filename, GENERIC_READ, FILE_SHARE_READ, 0,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (h == INVALID_HANDLE_VALUE)
        return 0;
    m_fileSize = GetFileSize(h, 0);
    if (m_fileSize == (dword)-1)
    {
        CloseHandle(h);
        return 0;
    }
    if (m_rawData)
        free(m_rawData);
    m_rawData = 0;
    m_rawData = malloc(m_fileSize);
    if (!m_rawData)
    {
        CloseHandle(h);
        return 0;
    }
    dword read;
    ReadFile(h, m_rawData, m_fileSize, &read, 0);
    if (m_fileSize != read)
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
    m_textData = malloc(m_fileSize);
    if (!m_textData)
    {
        CloseHandle(h);
        if (m_rawData)
            free(m_rawData);
        m_rawData = 0;
        return 0;
    }
    memcpy(m_textData, m_rawData, m_fileSize);
    CloseHandle(h);
    if (m_rawData && m_textData)
    {
        for (int i = 0; i < (int)m_fileSize; ++i)
        {
            if (((char *)m_textData)[i] == '>')
                ((char *)m_textData)[i] = 0;
        }
    }
    int count = 0;
    int pos = FindTag(count, 'N', &name);
    if (pos >= 0)
    {
        while (1)
        {
            if (count == 0)
            {
                SelectRecord(name);
                break;
            }
            ++count;
            if (pos < 0)
                return 1;
            pos = FindTag(pos + 1, 'N', &name);
            if (pos < 0)
                return 1;
        }
    }
    return 1;
}

int DT_TEXT::SelectIndex(int index)
{
    int count = 0;
    char * str;
    int pos = FindTag(0, 'N', &str);
    if (pos < 0)
        return 0;
    while (1)
    {
        if (count == index)
            break;
        ++count;
        if (pos < 0)
            return 0;
        pos = FindTag(pos + 1, 'N', &str);
        if (pos < 0)
            return 0;
    }
    return SelectRecord(str);
}

int DT_TEXT::SelectRecord(char * name)
{
    char * v2 = name;
    int pos = -1;
    while (1)
    {
        ++pos;
        pos = FindTag(pos, 'N', &name);
        if (pos < 0)
            return 0;
        if (_strcmpi(v2, name) == 0)
            break;
    }
    m_recordName = name;
    m_recordIndex = pos;
    if (FindTag(pos, 'T', &name) < 0)
        m_recordTitle = 0;
    else
        m_recordTitle = name;
    m_linkCount = 0;
    if (m_rawData && pos + 1 >= 0)
    {
        ++pos;
        while (1)
        {
            pos = FindTag(pos, '*', &name);
            if (pos < 0)
                break;
            char c = ((char *)m_rawData)[pos + 1];
            if (c == 'L')
            {
                if (pos < 0)
                    break;
                if (IsLinkOne(pos))
                {
                    m_links[m_linkCount].m_name = name;
                    m_links[m_linkCount].m_tag = (dword)pos;
                    if (FindTextTag(pos + 1, &name) >= 0)
                        m_links[m_linkCount].m_title = name;
                    ++m_linkCount;
                }
                ++pos;
                continue;
            }
            if (c == 'N')
                break;
            ++pos;
            if (pos < 0 || pos > (int)m_fileSize)
                break;
        }
    }
    return 1;
}

int DT_TEXT::IsLinkOne(int pos)
{
    char * data = (char *)m_rawData;
    char c = data[pos];
    if (c == '<' && data[pos + 1] == 'L')
    {
        int limit = (int)m_fileSize - 1;
        int commas = 0;
        if (pos < limit)
        {
            while (1)
            {
                char ch = data[pos];
                if (ch == ',')
                    ++commas;
                if (commas == 2)
                    break;
                if (ch == '>')
                    return 0;
                if (++pos >= limit)
                    return 0;
            }
            c = data[pos + 1];
            return c == '1';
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
    while (!found || raw[pos] != '>')
    {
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
        if (++pos >= size)
            return -1;
    }
    ((char *)m_textData)[pos] = 0;
    return result;
}

int DT_TEXT::GetLink(int index, const char ** out)
{
    *out = 0;
    char * raw = (char *)m_rawData;
    if (!raw)
        return 0;
    if (index < 0 || index >= m_linkCount)
        return 0;
    int tag = (int)m_links[index].m_tag;
    if (raw[tag] != '<')
        return 0;
    if (raw[tag + 1] != 'L')
        return 0;
    int commas = 0;
    int pos = tag;
    if (pos >= (int)m_fileSize - 1)
        return 0;
    while (1)
    {
        char c = raw[pos];
        if (c == ',')
            ++commas;
        if (commas == 3)
            break;
        if (c != '>' && ++pos < (int)m_fileSize - 1)
            continue;
        return 0;
    }
    char name[256];
    strcpy(name, (char *)m_textData + pos + 1);
    char * field;
    if (FindActionTag(tag + 1, &field) >= 0)
    {
        strcpy(g_linkText, field);
        *out = g_linkText;
    }
    else
        *out = 0;
    if (_strcmpi(name, g_exit) == 0)
        return 0;
    SelectRecord(name);
    return 1;
}
