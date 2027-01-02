#include <windows.h>
#include <string.h>
#include "ACTION_EDITOR.h"

int ACTION_EDITOR::FindFieldOffset(char *buffer, int bufferLength, byte targetType)
{
    int offset = 1;
    if (bufferLength > (int)sizeof(m_buffer))
    {
        bufferLength = (int)sizeof(m_buffer);
    }
    if (bufferLength <= 1)
        return -1;
    while (offset < bufferLength)
    {
        int typeIndex = (byte)m_buffer[offset];
        if (typeIndex == targetType)
            return offset;
        if (typeIndex >= ACTION_EDITOR_QUEST_TYPE_COUNT)
        {
            return -1;
        }
        char *format = g_types[typeIndex].format;
        ++offset;
        while (*format)
        {
            switch (*format)
            {
                case 'a':
                    if (offset + (int)(sizeof(dword) + sizeof(AREA_INFO)) > bufferLength)
                    {
                        return -1;
                    }
                    offset += sizeof(dword) + sizeof(AREA_INFO);
                    break;
                case 'l':
                    if (offset + (int)sizeof(dword) > bufferLength)
                    {
                        return -1;
                    }
                    offset += sizeof(dword);
                    break;
                case 's':
                {
                    if (offset + (int)sizeof(dword) > bufferLength)
                    {
                        return -1;
                    }
                    dword textLength;
                    memcpy(&textLength, m_buffer + offset, sizeof(textLength));
                    if (textLength > (dword)(bufferLength - offset - (int)sizeof(dword)))
                    {
                        return -1;
                    }
                    offset += (int)textLength + sizeof(dword);
                    break;
                }
            }
            ++format;
        }
    }
    return -1;
}
