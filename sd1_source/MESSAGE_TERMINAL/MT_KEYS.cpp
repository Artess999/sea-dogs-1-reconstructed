#include <windows.h>
#include "MESSAGE_TERMINAL.h"

dword KEY_TABLE::Find(dword type, dword code)
{
    for (long i = 0; i < (int)(sizeof(m_entries) / sizeof(m_entries[0])); ++i)
    {
        if (m_entries[i].m_type != type)
            continue;

        if (m_entries[i].code1 == code || m_entries[i].code2 == code)
            return i;
    }

    return -1;
}
