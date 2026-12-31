#include <windows.h>
#include "CAM_TWN.h"

dword KEY_TABLE::Find(dword type, dword code)
{
    for (int entryIndex = 0; entryIndex < (int)(KEY_TABLE_ENTRY_CAPACITY); ++entryIndex)
    {
        if (m_entries[entryIndex].m_type == type
            && (m_entries[entryIndex].code1 == code || m_entries[entryIndex].code2 == code))
            return entryIndex;
    }
    return -1;
}
