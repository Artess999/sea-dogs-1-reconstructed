#include <windows.h>
#include <string.h>
#include "ACTION_EDITOR.h"

int ACTION_EDITOR::FindFieldOffset(byte *buffer, int len, byte target)
{
    (void)buffer;
    int result = 1;
    if (len <= 1)
        return -1;
    while (result < len)
    {
        int type = m_buffer[result];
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
                    result += *(dword *)(m_buffer + result) + 4;
                    break;
            }
            ++fmt;
        }
    }
    return -1;
}
