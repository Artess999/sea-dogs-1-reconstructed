#include <windows.h>
#include <string.h>
#include "SQUAD_CONTROL.h"

int SQC_SHIP_OBJECT::FindSquadMember(long memberRef)
{
    for (int i = 0; i < 8; ++i)
    {
        if (m_squadMembers[i] == 0 && i != 0)
            break;
        if (memberRef == m_squadMembers[i])
            return i;
    }
    return -1;
}

dword SQC_SHIP_OBJECT::GetItemCount(int index)
{
    if (index < 0 || index >= 0x80)
        return 0;
    return m_items[index];
}

dword SQC_SHIP_OBJECT::GetGoodCount(int index)
{
    if (index < 0 || index >= 0x80)
        return 0;
    return m_goods[index];
}

int SQC_SHIP_OBJECT::FindGoodIndex(const char *name)
{
    if (m_goodsNames)
    {
        for (int i = 0; i < 0x80; ++i)
        {
            char *entry = m_goodsNames[i];
            if (!entry)
                break;
            if (_stricmp(name, entry) == 0)
                return i;
        }
    }
    return -1;
}

int SQC_SHIP_OBJECT::FindItemIndex(const char *name)
{
    if (m_itemNames)
    {
        for (int i = 0; i < 0x80; ++i)
        {
            char *entry = m_itemNames[i];
            if (!entry)
                break;
            if (_stricmp(name, entry) == 0)
                return i;
        }
    }
    return -1;
}
