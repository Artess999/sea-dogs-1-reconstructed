#include <windows.h>
#include "DIALOG_TERMINAL.h"

int DT_TEXT::IsLinkOne(int pos)
{
    char *rawData = m_rawData;
    char tagChar = rawData[pos];
    if (tagChar == '<' && rawData[pos + 1] == 'L')
    {
        int commaCount = 0;
        while (pos < (int)m_fileSize - 1)
        {
            char currentChar = rawData[pos];
            if (currentChar == ',')
                ++commaCount;
            if (commaCount == 2)
                return rawData[pos + 1] == '1';
            if (currentChar == '>')
                return 0;
            ++pos;
        }
    }
    return 0;
}
