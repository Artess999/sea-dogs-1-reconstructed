#include <windows.h>
#include <string.h>
#include "ACTION_EDITOR.h"

int ACTION_EDITOR::FindFieldOffset(char *buffer, int len, byte target)
{
    int result = 1;
    if (len <= 1)
        return -1;
    while (result < len)
    {
        int type = (byte)m_buffer[result];
        if (type == target)
            return result;
        char *fmt = g_types[type].format;
        ++result;
        while (*fmt)
        {
            switch (*fmt)
            {
                case 'a':
                    result += 76;
                    break;
                case 'l':
                    result += 4;
                    break;
                case 's':
                {
                    dword length;
                    memcpy(&length, m_buffer + result, sizeof(length));
                    result += (int)length + 4;
                    break;
                }
            }
            ++fmt;
        }
    }
    return -1;
}
