#include <windows.h>
#include <string.h>
#include "ACTION_EDITOR.h"

int ACTION_EDITOR::FindFieldOffset(char *buffer, int bufferLength, byte targetType)
{
    int offset = 1;
    if (bufferLength <= 1)
        return -1;
    while (offset < bufferLength)
    {
        int typeIndex = (byte)m_buffer[offset];
        if (typeIndex == targetType)
            return offset;
        char *format = g_types[typeIndex].format;
        ++offset;
        while (*format)
        {
            switch (*format)
            {
                case 'a':
                    offset += sizeof(dword) + sizeof(AREA_INFO);
                    break;
                case 'l':
                    offset += sizeof(dword);
                    break;
                case 's':
                {
                    dword textLength;
                    memcpy(&textLength, m_buffer + offset, sizeof(textLength));
                    offset += (int)textLength + sizeof(dword);
                    break;
                }
            }
            ++format;
        }
    }
    return -1;
}
