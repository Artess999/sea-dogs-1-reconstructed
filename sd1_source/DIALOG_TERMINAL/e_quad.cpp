#include <windows.h>
#include "DIALOG_TERMINAL.h"

int DT_TEXT::FindTextTag(int start, char ** out)
{
    if (!m_rawData)
        return -1;
    if (start < 0)
        return -1;
    int r = start;
    while (1)
    {
        r = FindTag(r, '*', out);
        if (r < 0)
            return -1;
        char c = ((char *)m_rawData)[r + 1];
        if (c == 'T')
            return r;
        if (c == 'N' || c == 'L')
            return -1;
        ++r;
        if (r < 0)
            return -1;
        if (r > (int)m_fileSize)
            return -1;
    }
}

int DT_TEXT::FindActionTag(int start, char ** out)
{
    if (!m_rawData)
        return -1;
    if (start < 0)
        return -1;
    int r = start;
    while (1)
    {
        r = FindTag(r, '*', out);
        if (r < 0)
            return -1;
        char c = ((char *)m_rawData)[r + 1];
        if (c == 'A')
            return r;
        if (c == 'L' || c == 'N')
            return -1;
        ++r;
        if (r < 0)
            return -1;
        if (r > (int)m_fileSize)
            return -1;
    }
}
