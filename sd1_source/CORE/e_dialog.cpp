#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "CORE.h"

CORE_DIALOG::CORE_DIALOG()
{
    m_origData = 0;
    m_editData = 0;
    m_dataSize = 0;
}

CORE_DIALOG::~CORE_DIALOG()
{
    if (m_origData)
        free(m_origData);
    m_origData = 0;
    if (m_editData)
        free(m_editData);
    m_editData = 0;
}

int CORE_DIALOG::Load(const char * fileName)
{
    if (!fileName)
        return 0;
    strcpy(m_fileName, fileName);
    HANDLE h = CreateFileA(m_fileName, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    if (h == (HANDLE)-1)
        return 0;
    m_dataSize = GetFileSize(h, 0);
    if (m_dataSize == (dword)-1)
    {
        CloseHandle(h);
        return 0;
    }
    if (m_origData)
        free(m_origData);
    m_origData = 0;
    m_origData = (char *)malloc(m_dataSize);
    if (!m_origData)
    {
        CloseHandle(h);
        return 0;
    }
    DWORD read;
    ReadFile(h, m_origData, m_dataSize, &read, 0);
    if (m_dataSize != read)
    {
        if (m_origData)
            free(m_origData);
        m_origData = 0;
        CloseHandle(h);
        return 0;
    }
    if (m_editData)
        free(m_editData);
    m_editData = 0;
    m_editData = (char *)malloc(m_dataSize);
    if (!m_editData)
    {
        CloseHandle(h);
        if (m_origData)
            free(m_origData);
        m_origData = 0;
        return 0;
    }
    memcpy(m_editData, m_origData, m_dataSize);
    CloseHandle(h);
    if (m_origData && m_editData)
    {
        for (dword i = 0; i < m_dataSize; ++i)
        {
            if (m_editData[i] == '>')
                m_editData[i] = 0;
        }
    }
    char * node = 0;
    if (FindTag(0, 'N', &node) >= 0)
        Parse(node);
    return 1;
}

int CORE_DIALOG::Parse(char * nodeName)
{
    const char * wanted = nodeName;
    int pos = -1;
    do
    {
        pos = FindTag(pos + 1, 'N', &nodeName);
        if (pos < 0)
            return 0;
    }
    while (_strcmpi(wanted, nodeName));

    m_currentName = nodeName;
    m_currentOffset = pos;
    if (FindTag(pos, 'T', &nodeName) >= 0)
        m_currentValue = nodeName;
    else
        m_currentValue = 0;
    m_linkCount = 0;

    for (;;)
    {
        int start = pos + 1;
        if (!m_origData || start < 0)
            return 1;
        for (;;)
        {
            pos = FindTag(start, '*', &nodeName);
            if (pos < 0)
                return 1;
            char c = m_origData[pos + 1];
            if (c == 'L')
            {
                if (pos < 0)
                    return 1;
                if (FindLinkAt(pos))
                {
                    m_links[m_linkCount].name = nodeName;
                    m_links[m_linkCount].offset = pos;
                    if (FindNextAttribute(pos + 1, &nodeName) >= 0)
                        m_links[m_linkCount].value = nodeName;
                    ++m_linkCount;
                }
                break;
            }
            if (c != 'N')
            {
                start = pos + 1;
                if (start >= 0 && start <= (int)m_dataSize)
                    continue;
            }
            return 1;
        }
    }
}

int CORE_DIALOG::FindLinkAt(int offset)
{
    if (m_origData[offset] != '<')
        return 0;
    if (m_origData[offset + 1] != 'L')
        return 0;
    int commas = 0;
    int limit = (int)m_dataSize - 1;
    if (offset >= limit)
        return 0;
    for (;;)
    {
        char c = m_origData[offset];
        if (c == ',')
            ++commas;
        if (commas == 2)
            break;
        if (c != '>' && ++offset < limit)
            continue;
        return 0;
    }
    return m_origData[offset + 1] == '1';
}

int CORE_DIALOG::FindTag(int start, char tag, char ** out)
{
    int v4 = start;
    int v6 = 0;
    int v16 = -1;
    if (v4 < 0)
        return -1;
    int v7 = (int)m_dataSize;
    int v15 = v7;
    if (v4 >= v7)
        return -1;
    char * v8 = m_origData;
    if (!v8)
        return -1;
    int star = (tag == '*');
    for (;;)
    {
        if (v6 && v8[v4] == '>')
            break;
        if (v8[v4] == '<')
        {
            if (v4 >= v15 - 1)
                return -1;
            if (star)
            {
                v6 = 1;
                v16 = v4;
                char * p = v8 + v4 + 2;
                int v9;
                if (p)
                {
                    int i = 0;
                    for (;;)
                    {
                        int j;
                        for (j = 0; j < 4; ++j)
                        {
                            if (p[i] == g_idfDelims[j])
                                break;
                        }
                        if (j >= 4)
                            break;
                        ++i;
                    }
                    v9 = i;
                }
                else
                {
                    v9 = 0;
                }
                v4 += v9 + 2;
                *out = m_editData + v4;
            }
            else if (v8[v4 + 1] == tag)
            {
                v6 = 1;
                v16 = v4;
                char * p = v8 + v4 + 2;
                int v9;
                if (p)
                {
                    int i = 0;
                    for (;;)
                    {
                        int j;
                        for (j = 0; j < 4; ++j)
                        {
                            if (p[i] == g_idfDelims[j])
                                break;
                        }
                        if (j >= 4)
                            break;
                        ++i;
                    }
                    v9 = i;
                }
                else
                {
                    v9 = 0;
                }
                v4 += v9 + 2;
                *out = m_editData + v4;
            }
        }
        ++v4;
        if (v4 >= v15)
            return -1;
    }
    m_editData[v4] = 0;
    return v16;
}

int CORE_DIALOG::SetState(char * pathName, const char * nodeName, int state)
{
    if (!Parse(pathName))
        return 0;
    int start = m_currentOffset;
    char * linkName;
    for (;;)
    {
        int scan = start + 1;
        if (!m_origData || scan < 0)
            return 1;
        for (;;)
        {
            int pos = FindTag(scan, '*', &linkName);
            if (pos < 0)
                return 1;
            char c = m_origData[pos + 1];
            if (c == 'L')
            {
                start = pos;
                if (pos < 0)
                    return 1;
                int limit = (int)m_dataSize;
                if (pos < limit)
                {
                    for (;;)
                    {
                        if (m_origData[pos] == ',')
                        {
                            m_editData[pos] = 0;
                            if (!_strcmpi(nodeName, linkName))
                            {
                                int commas = 0;
                                int p = start;
                                while (p < limit)
                                {
                                    char ch = m_origData[p];
                                    if (ch == ',')
                                        ++commas;
                                    if (commas == 2)
                                    {
                                        if (state)
                                            m_origData[p + 1] = '1';
                                        else
                                            m_origData[p + 1] = '0';
                                        if (m_origData)
                                        {
                                            HANDLE h = CreateFileA(m_fileName, 0x40000000u, 1u, 0, 2u, 0x80u, 0);
                                            if (h != (HANDLE)-1)
                                            {
                                                DWORD written = 0;
                                                WriteFile(h, m_origData, m_dataSize, &written, 0);
                                                CloseHandle(h);
                                            }
                                        }
                                        return 1;
                                    }
                                    if (ch == '>')
                                        return 0;
                                    ++p;
                                }
                                break;
                            }
                        }
                        ++pos;
                        if (pos >= limit)
                            break;
                    }
                }
                break;
            }
            if (c != 'N')
            {
                scan = pos + 1;
                if (scan >= 0 && scan <= (int)m_dataSize)
                    continue;
            }
            return 1;
        }
    }
}
