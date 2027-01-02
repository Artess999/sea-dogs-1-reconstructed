#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "CORE.h"

static int CoreScanDelimiter(const char *text)
{
    int i = 0;
    for (;;)
    {
        char ch = text[i];
        int j;
        int found = 0;
        for (j = 0; j < (int)(CORE_TOKEN_IDF_DELIMITER_COUNT); ++j)
        {
            if (ch == g_idfDelims[j])
            {
                found = 1;
                break;
            }
        }
        if (!found)
            break;
        ++i;
    }
    return i;
}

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

int CORE_DIALOG::Load(const char *fileName)
{
    if (!fileName)
        return 0;
    strcpy(m_fileName, fileName);
    HANDLE fileHandle = CreateFileA(m_fileName, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    if (fileHandle == INVALID_HANDLE_VALUE)
        return 0;
    m_dataSize = GetFileSize(fileHandle, 0);
    if (m_dataSize == INVALID_FILE_SIZE)
    {
        CloseHandle(fileHandle);
        return 0;
    }
    if (m_origData)
        free(m_origData);
    m_origData = 0;
    m_origData = (char *)malloc(m_dataSize);
    if (!m_origData)
    {
        CloseHandle(fileHandle);
        return 0;
    }
    DWORD read;
    ReadFile(fileHandle, m_origData, m_dataSize, &read, 0);
    if (m_dataSize != read)
    {
        if (m_origData)
            free(m_origData);
        m_origData = 0;
        CloseHandle(fileHandle);
        return 0;
    }
    if (m_editData)
        free(m_editData);
    m_editData = 0;
    m_editData = (char *)malloc(m_dataSize);
    if (!m_editData)
    {
        CloseHandle(fileHandle);
        if (m_origData)
            free(m_origData);
        m_origData = 0;
        return 0;
    }
    memcpy(m_editData, m_origData, m_dataSize);
    CloseHandle(fileHandle);
    if (m_origData && m_editData)
    {
        for (int i = 0; i < (int)m_dataSize; ++i)
        {
            if (m_editData[i] == '>')
                m_editData[i] = 0;
        }
    }
    char *node;
    int index = 0;
    int pos = FindTag(index, 'N', &node);
    if (pos >= 0)
    {
        while (pos >= 0)
        {
            if (index == 0)
            {
                Parse(node);
                return 1;
            }
            ++index;
            if (pos < 0)
                return 1;
            pos = FindTag(pos + 1, 'N', &node);
        }
    }
    return 1;
}

int CORE_DIALOG::Parse(char *nodeName)
{
    const char *wanted = nodeName;
    int pos = -1;
    int found = 0;
    while (!found)
    {
        pos = FindTag(pos + 1, 'N', &nodeName);
        if (pos < 0)
            goto error;
        found = _strcmpi(wanted, nodeName) == 0;
    }

    m_currentName = nodeName;
    m_currentOffset = pos;
    if (FindTag(pos, 'T', &nodeName) < 0)
        m_currentValue = 0;
    else
        m_currentValue = nodeName;
    m_linkCount = 0;

    while (1)
    {
        ++pos;
        if (!m_origData || pos < 0)
            return 1;
        for (;;)
        {
            pos = FindTag(pos, '*', &nodeName);
            if (pos < 0)
                return 1;
            char ch = m_origData[pos + 1];
            if (ch == 'L')
            {
                if (pos < 0)
                    return 1;
                if (FindLinkAt(pos) && m_linkCount < CORE_DIALOG_LINK_CAPACITY)
                {
                    m_links[m_linkCount].name = nodeName;
                    m_links[m_linkCount].offset = pos;
                    if (FindNextAttribute(pos + 1, &nodeName) >= 0)
                        m_links[m_linkCount].value = nodeName;
                    ++m_linkCount;
                }
                break;
            }
            if (ch != 'N')
            {
                ++pos;
                if (pos >= 0 && pos <= (int)m_dataSize)
                    continue;
            }
            return 1;
        }
    }
error:
    return 0;
}

int CORE_DIALOG::FindLinkAt(int offset)
{
    if (m_origData[offset] != '<')
        return 0;
    if (m_origData[offset + 1] != 'L')
        return 0;
    int commas = 0;
    if (offset >= (int)m_dataSize - 1)
        return 0;
    while (offset < (int)m_dataSize - 1)
    {
        char ch = m_origData[offset];
        if (ch == ',')
            ++commas;
        if (commas == 2)
        {
            char next = m_origData[offset + 1];
            return next == '1';
        }
        if (ch == '>')
            return 0;
        ++offset;
    }
    return 0;
}

int CORE_DIALOG::FindTag(int start, char tag, char **out)
{
    if (start < 0)
        return -1;
    int dataSize = (int)m_dataSize;
    if (start >= dataSize)
        return -1;
    char *&rawData = m_origData;
    if (!rawData)
        return -1;
    int star = 0;
    if (tag == '*')
        star = 1;
    int tagPos = -1;
    int inTag = 0;
    int pos = start;
    while (pos < dataSize)
    {
        if (inTag && rawData[pos] == '>')
        {
            m_editData[pos] = 0;
            return tagPos;
        }
        if (rawData[pos] == '<')
        {
            if (pos >= dataSize - 1)
                return -1;
            if (star)
            {
                inTag = 1;
                tagPos = pos;
                char *cursor = rawData + pos + 2;
                int delimiterLen = 0;
                if (!cursor)
                    delimiterLen = 0;
                else
                    delimiterLen = CoreScanDelimiter(cursor);
                pos += delimiterLen + 2;
                *out = m_editData + pos;
            }
            else if (rawData[pos + 1] == tag)
            {
                inTag = 1;
                tagPos = pos;
                char *cursor = rawData + pos + 2;
                int delimiterLen = 0;
                if (!cursor)
                    delimiterLen = 0;
                else
                    delimiterLen = CoreScanDelimiter(cursor);
                pos += delimiterLen + 2;
                *out = m_editData + pos;
            }
        }
        ++pos;
    }
    return -1;
}

int CORE_DIALOG::SetState(char *pathName, const char *nodeName, int state)
{
    if (!Parse(pathName))
        return 0;
    DWORD start = m_currentOffset;
    char *linkName;
    while (1)
    {
        int pos = start + 1;
        if (!m_origData || pos < 0)
            return 1;
        for (;;)
        {
            pos = FindTag(pos, '*', &linkName);
            if (pos < 0)
                return 1;
            char sourceChar = m_origData[pos + 1];
            if (sourceChar == 'L')
            {
                start = pos;
                if (pos < 0)
                    return 1;
                for (int i = pos; i < (int)m_dataSize; ++i)
                {
                    if (m_origData[i] == ',')
                    {
                        m_editData[i] = 0;
                        if (!_strcmpi(nodeName, linkName))
                        {
                            int commas = 0;
                            for (int p = pos; p < (int)m_dataSize; ++p)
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
                                        HANDLE fileHandle = CreateFileA(m_fileName, 0x40000000u, 1u, 0, 2u, 0x80u, 0);
                                        if (fileHandle != INVALID_HANDLE_VALUE)
                                        {
                                            WriteFile(fileHandle, m_origData, m_dataSize, &start, 0);
                                            CloseHandle(fileHandle);
                                        }
                                    }
                                    return 1;
                                }
                                if (ch == '>')
                                    return 0;
                            }
                        }
                    }
                }
                break;
            }
            if (sourceChar != 'N')
            {
                ++pos;
                if (pos >= 0 && pos <= (int)m_dataSize)
                    continue;
            }
            return 1;
        }
    }
}
