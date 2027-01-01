#include <windows.h>
#include "MESSAGE_TERMINAL.h"

dword KEY_TABLE::Find(dword type, dword code)
{
    for (long i = 0; i < (int)(KEY_TABLE_ENTRY_CAPACITY); ++i)
    {
        if (m_entries[i].m_type != type)
            continue;

        if (m_entries[i].m_primaryKey == code || m_entries[i].m_secondaryKey == code)
            return i;
    }

    return -1;
}
