#include <windows.h>
#include "DIALOG_TERMINAL.h"

int DT_TEXT::FindTextTag(int start, char **out)
{
    if (!m_rawData)
        return -1;
    if (start < 0)
        return -1;
    int tagPos = start;
    while (1)
    {
        tagPos = FindTag(tagPos, '*', out);
        if (tagPos < 0)
            return -1;
        char tagType = m_rawData[tagPos + 1];
        if (tagType == 'T')
            return tagPos;
        if (tagType == 'N' || tagType == 'L')
            return -1;
        ++tagPos;
        if (tagPos < 0)
            return -1;
        if (tagPos > (int)m_fileSize)
            return -1;
    }
}

int DT_TEXT::FindActionTag(int start, char **out)
{
    if (!m_rawData)
        return -1;
    if (start < 0)
        return -1;
    int tagPos = start;
    while (1)
    {
        tagPos = FindTag(tagPos, '*', out);
        if (tagPos < 0)
            return -1;
        char tagType = m_rawData[tagPos + 1];
        if (tagType == 'A')
            return tagPos;
        if (tagType == 'L' || tagType == 'N')
            return -1;
        ++tagPos;
        if (tagPos < 0)
            return -1;
        if (tagPos > (int)m_fileSize)
            return -1;
    }
}
