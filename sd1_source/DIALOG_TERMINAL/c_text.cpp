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

int DT_TEXT::LoadFile(char *name)
{
    if (!name)
        return 0;
    strcpy(m_filename, name);
    HANDLE fileHandle =
        CreateFileA(m_filename, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (fileHandle == INVALID_HANDLE_VALUE)
        return 0;
    m_fileSize = GetFileSize(fileHandle, 0);
    if (m_fileSize == (dword)-1)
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
    if (tagPos >= 0)
    {
        while (1)
        {
            if (searchStart == 0)
            {
                SelectRecord(name);
                break;
            }
            ++searchStart;
            if (tagPos < 0)
                return 1;
            tagPos = FindTag(tagPos + 1, 'N', &name);
            if (tagPos < 0)
                return 1;
        }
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
    while (1)
    {
        if (recordIndex == index)
            break;
        ++recordIndex;
        if (tagPos < 0)
            return 0;
        tagPos = FindTag(tagPos + 1, 'N', &recordName);
        if (tagPos < 0)
            return 0;
    }
    return SelectRecord(recordName);
}

int DT_TEXT::SelectRecord(char *name)
{
    char *requestedName = name;
    int tagPos = -1;
    while (1)
    {
        ++tagPos;
        tagPos = FindTag(tagPos, 'N', &name);
        if (tagPos < 0)
            return 0;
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
    if (m_rawData && tagPos + 1 >= 0)
    {
        ++tagPos;
        while (1)
        {
            tagPos = FindTag(tagPos, '*', &name);
            if (tagPos < 0)
                break;
            char tagType = m_rawData[tagPos + 1];
            if (tagType == 'L')
            {
                if (tagPos < 0)
                    break;
                if (IsLinkOne(tagPos))
                {
                    m_links[m_linkCount].m_name = name;
                    m_links[m_linkCount].m_tag = (dword)tagPos;
                    if (FindTextTag(tagPos + 1, &name) >= 0)
                        m_links[m_linkCount].m_title = name;
                    ++m_linkCount;
                }
                ++tagPos;
                continue;
            }
            if (tagType == 'N')
                break;
            ++tagPos;
            if (tagPos < 0 || tagPos > (int)m_fileSize)
                break;
        }
    }
    return 1;
}

int DT_TEXT::IsLinkOne(int pos)
{
    char *rawData = m_rawData;
    char tagChar = rawData[pos];
    if (tagChar == '<' && rawData[pos + 1] == 'L')
    {
        int scanLimit = (int)m_fileSize - 1;
        int commaCount = 0;
        if (pos < scanLimit)
        {
            while (1)
            {
                char currentChar = rawData[pos];
                if (currentChar == ',')
                    ++commaCount;
                if (commaCount == 2)
                    break;
                if (currentChar == '>')
                    return 0;
                if (++pos >= scanLimit)
                    return 0;
            }
            tagChar = rawData[pos + 1];
            return tagChar == '1';
        }
    }
    return 0;
}

int DT_TEXT::FindTag(int start, char tag, char **out)
{
    int tagFound = 0;
    if (start < 0)
        return -1;
    int dataSize = (int)m_fileSize;
    if (start >= dataSize)
        return -1;
    char *rawData = m_rawData;
    if (!rawData)
        return -1;
    int isWildcard = 0;
    if (tag == '*')
        isWildcard = 1;
    int tagStart = -1;
    int scanPos = start;
    while (!tagFound || rawData[scanPos] != '>')
    {
        if (rawData[scanPos] == '<')
        {
            if (scanPos >= dataSize - 1)
                return -1;
            if (isWildcard)
            {
                tagFound = 1;
                tagStart = scanPos;
                char *tokenStart = rawData + scanPos + 2;
                int tokenLength = 0;
                while (1)
                {
                    char ch = tokenStart[tokenLength];
                    int sepIndex = 0;
                    for (sepIndex = 0; sepIndex < 4; ++sepIndex)
                    {
                        if (ch == g_tagSeparators[sepIndex])
                            break;
                    }
                    if (sepIndex == 4)
                        break;
                    ++tokenLength;
                }
                scanPos += tokenLength + 2;
                *out = m_textData + scanPos;
            }
            else if (rawData[scanPos + 1] == tag)
            {
                tagFound = 1;
                tagStart = scanPos;
                char *tokenStart = rawData + scanPos + 2;
                int tokenLength = 0;
                while (1)
                {
                    char ch = tokenStart[tokenLength];
                    int sepIndex = 0;
                    for (sepIndex = 0; sepIndex < 4; ++sepIndex)
                    {
                        if (ch == g_tagSeparators[sepIndex])
                            break;
                    }
                    if (sepIndex == 4)
                        break;
                    ++tokenLength;
                }
                scanPos += tokenLength + 2;
                *out = m_textData + scanPos;
            }
        }
        if (++scanPos >= dataSize)
            return -1;
    }
    m_textData[scanPos] = 0;
    return tagStart;
}

int DT_TEXT::GetLink(int index, const char **out)
{
    *out = 0;
    char *rawData = m_rawData;
    if (!rawData)
        return 0;
    if (index < 0 || index >= m_linkCount)
        return 0;
    int tagPos = (int)m_links[index].m_tag;
    if (rawData[tagPos] != '<')
        return 0;
    if (rawData[tagPos + 1] != 'L')
        return 0;
    int commaCount = 0;
    int scanPos = tagPos;
    if (scanPos >= (int)m_fileSize - 1)
        return 0;
    while (1)
    {
        char ch = rawData[scanPos];
        if (ch == ',')
            ++commaCount;
        if (commaCount == 3)
            break;
        if (ch != '>' && ++scanPos < (int)m_fileSize - 1)
            continue;
        return 0;
    }
    char targetName[256];
    strcpy(targetName, m_textData + scanPos + 1);
    char *actionField;
    if (FindActionTag(tagPos + 1, &actionField) >= 0)
    {
        strcpy(g_linkText, actionField);
        *out = g_linkText;
    }
    else
        *out = 0;
    if (_strcmpi(targetName, g_exit) == 0)
        return 0;
    SelectRecord(targetName);
    return 1;
}
