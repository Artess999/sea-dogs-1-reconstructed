#include <windows.h>
#include "CAM_TWN.h"

dword KEY_TABLE::Find(dword type, dword code)
{
    for (int entryIndex = 0; entryIndex < (int)(KEY_TABLE_ENTRY_CAPACITY); ++entryIndex)
    {
        if (m_entries[entryIndex].m_type == type
            && (m_entries[entryIndex].m_primaryKey == code || m_entries[entryIndex].m_secondaryKey == code))
            return entryIndex;
    }
    return -1;
}
