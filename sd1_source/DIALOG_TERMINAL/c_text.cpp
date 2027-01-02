#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "DIALOG_TERMINAL.h"

static void CopyDataText(char *destination, size_t capacity, const char *source, size_t available)
{
    if (!destination || capacity == 0)
    {
        return;
    }
    if (!source)
    {
        destination[0] = 0;
        return;
    }
    size_t length = 0;
    while (length < available && length < capacity - 1 && source[length])
    {
        ++length;
    }
    memcpy(destination, source, length);
    destination[length] = 0;
}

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

int DT_TEXT::LoadFile(char *name)
{
    if (!name)
        return 0;
    strncpy(m_filename, name, sizeof(m_filename) - 1);
    m_filename[sizeof(m_filename) - 1] = 0;
    HANDLE fileHandle =
        CreateFileA(m_filename, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (fileHandle == INVALID_HANDLE_VALUE)
        return 0;
    m_fileSize = GetFileSize(fileHandle, 0);
    if (m_fileSize == INVALID_FILE_SIZE)
    {
        CloseHandle(fileHandle);
        return 0;
    }
    if (m_rawData)
        free(m_rawData);
    m_rawData = 0;
    m_rawData = (char *)malloc(m_fileSize);
    if (!m_rawData)
    {
        CloseHandle(fileHandle);
        return 0;
    }
    dword bytesRead;
    ReadFile(fileHandle, m_rawData, m_fileSize, &bytesRead, 0);
    if (m_fileSize != bytesRead)
    {
        if (m_rawData)
            free(m_rawData);
        m_rawData = 0;
        CloseHandle(fileHandle);
        return 0;
    }
    if (m_textData)
        free(m_textData);
    m_textData = 0;
    m_textData = (char *)malloc(m_fileSize);
    if (!m_textData)
    {
        CloseHandle(fileHandle);
        if (m_rawData)
            free(m_rawData);
        m_rawData = 0;
        return 0;
    }
    memcpy(m_textData, m_rawData, m_fileSize);
    CloseHandle(fileHandle);
    if (m_rawData && m_textData)
    {
        for (int i = 0; i < (int)m_fileSize; ++i)
        {
            if (m_textData[i] == '>')
                m_textData[i] = 0;
        }
    }
    int searchStart = 0;
    int tagPos = FindTag(searchStart, 'N', &name);
    if (tagPos < 0)
        return 1;
    while (tagPos >= 0)
    {
        if (searchStart == 0)
        {
            SelectRecord(name);
            return 1;
        }
        ++searchStart;
        if (tagPos < 0)
            return 1;
        tagPos = FindTag(tagPos + 1, 'N', &name);
    }
    return 1;
}

int DT_TEXT::SelectIndex(int index)
{
    int recordIndex = 0;
    char *recordName;
    int tagPos = FindTag(0, 'N', &recordName);
    if (tagPos < 0)
        return 0;
    while (tagPos >= 0)
    {
        if (index == recordIndex)
            return SelectRecord(recordName);
        ++recordIndex;
        if (tagPos < 0)
            return 0;
        tagPos = FindTag(tagPos + 1, 'N', &recordName);
    }
    return 0;
}

int DT_TEXT::SelectRecord(char *name)
{
    const char *requestedName = name;
    int tagPos = -1;
    while (1)
    {
        ++tagPos;
        tagPos = FindTag(tagPos, 'N', &name);
        if (tagPos < 0)
            goto fail;
        if (_strcmpi(requestedName, name) == 0)
            break;
    }
    m_recordName = name;
    m_recordIndex = tagPos;
    if (FindTag(tagPos, 'T', &name) < 0)
        m_recordTitle = 0;
    else
        m_recordTitle = name;
    m_linkCount = 0;

    while (1)
    {
        ++tagPos;
        if (!m_rawData || tagPos < 0)
            return 1;
        while (1)
        {
            tagPos = FindTag(tagPos, '*', &name);
            if (tagPos < 0)
                return 1;
            char *&rawData = m_rawData;
            if (rawData[tagPos + 1] == 'L')
            {
                if (tagPos < 0)
                    return 1;
                if (IsLinkOne(tagPos))
                {
                    if (m_linkCount >= DIALOG_TERMINAL_NODE_COUNT)
                    {
                        return 1;
                    }
                    m_links[m_linkCount].m_name = name;
                    m_links[m_linkCount].m_tag = (dword)tagPos;
                    if (FindTextTag(tagPos + 1, &name) >= 0)
                        m_links[m_linkCount].m_title = name;
                    ++m_linkCount;
                }
                break;
            }
            if (rawData[tagPos + 1] == 'N')
                return 1;
            ++tagPos;
            if (tagPos < 0 || tagPos > (int)m_fileSize)
                return 1;
        }
    }
fail:
    return 0;
}

int DT_TEXT::FindTag(int start, char tag, char **out)
{
    if (start < 0)
        return -1;
    int dataSize = (int)m_fileSize;
    if (start >= dataSize)
        return -1;
    char *&rawData = m_rawData;
    if (!rawData)
        return -1;
    int isWildcard = 0;
    if (tag == '*')
        isWildcard = 1;
    int tagStart = -1;
    int tagFound = 0;
    int scanPos = start;
    while (scanPos < dataSize)
    {
        if (tagFound && rawData[scanPos] == '>')
        {
            m_textData[scanPos] = 0;
            return tagStart;
        }
        if (rawData[scanPos] == '<')
        {
            if (scanPos >= dataSize - 1)
                return -1;
            if (isWildcard)
            {
                tagFound = 1;
                tagStart = scanPos;
                char *tokenStart = rawData + scanPos + 2;
                int tokenLength;
                if (!tokenStart)
                    tokenLength = 0;
                else
                {
                    int length = 0;
                    int done = 0;
                    while (!done && scanPos + 2 + length < dataSize)
                    {
                        char ch = tokenStart[length];
                        int sepIndex = 0;
                        while (1)
                        {
                            if (ch == g_tagSeparators[sepIndex])
                                break;
                            ++sepIndex;
                            if (sepIndex >= DIALOG_TERMINAL_TAG_SEPARATOR_COUNT)
                            {
                                done = 1;
                                break;
                            }
                        }
                        if (!done)
                            ++length;
                    }
                    tokenLength = length;
                }
                scanPos += tokenLength + 2;
                *out = m_textData + scanPos;
            }
            else if (rawData[scanPos + 1] == tag)
            {
                tagFound = 1;
                tagStart = scanPos;
                char *tokenStart = rawData + scanPos + 2;
                int tokenLength;
                if (!tokenStart)
                    tokenLength = 0;
                else
                {
                    int length = 0;
                    int done = 0;
                    while (!done && scanPos + 2 + length < dataSize)
                    {
                        char ch = tokenStart[length];
                        int sepIndex = 0;
                        while (1)
                        {
                            if (ch == g_tagSeparators[sepIndex])
                                break;
                            ++sepIndex;
                            if (sepIndex >= DIALOG_TERMINAL_TAG_SEPARATOR_COUNT)
                            {
                                done = 1;
                                break;
                            }
                        }
                        if (!done)
                            ++length;
                    }
                    tokenLength = length;
                }
                scanPos += tokenLength + 2;
                *out = m_textData + scanPos;
            }
        }
        ++scanPos;
    }
    return -1;
}

int DT_TEXT::GetLink(int index, const char **out)
{
    *out = 0;
    if (!m_rawData)
        return 0;
    if (index < 0 || index >= m_linkCount)
        return 0;
    int tagPos = (int)m_links[index].m_tag;
    if (m_rawData[tagPos] != '<')
        return 0;
    if (m_rawData[tagPos + 1] != 'L')
        return 0;
    int commaCount = 0;
    int scanPos = tagPos;
    if (scanPos >= (int)m_fileSize - 1)
        return 0;
    while (1)
    {
        char ch = m_rawData[scanPos];
        if (ch == ',')
            ++commaCount;
        if (commaCount == 3)
            break;
        if (ch != '>' && ++scanPos < (int)m_fileSize - 1)
            continue;
        return 0;
    }
    char targetName[256];
    size_t targetOffset = (size_t)(scanPos + 1);
    if (targetOffset < m_fileSize)
    {
        CopyDataText(targetName, sizeof(targetName), m_textData + targetOffset, m_fileSize - targetOffset);
    }
    else
    {
        targetName[0] = 0;
    }
    char *actionField;
    if (FindActionTag(tagPos + 1, &actionField) >= 0)
    {
        size_t actionOffset = (size_t)(actionField - m_textData);
        if (actionOffset < m_fileSize)
        {
            CopyDataText(g_linkText, sizeof(g_linkText), actionField, m_fileSize - actionOffset);
        }
        else
        {
            g_linkText[0] = 0;
        }
        *out = g_linkText;
    }
    else
        *out = 0;
    if (_strcmpi(targetName, "exit") == 0)
        return 0;
    SelectRecord(targetName);
    return 1;
}
