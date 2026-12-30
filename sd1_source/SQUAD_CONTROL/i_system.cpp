#include <windows.h>
#include <string.h>
#include "SQUAD_CONTROL.h"

int PLAYER::FindSquadMember(long memberRef)
{
    for (int i = 0; i < 8; ++i)
    {
        if ((long)m_children[i] == 0 && i != 0)
            break;
        if (memberRef == (long)m_children[i])
            return i;
    }
    return -1;
}

dword PLAYER::GetItemCount(int index)
{
    if (index < 0 || index >= (int)(sizeof(m_profile.m_items) / sizeof(m_profile.m_items[0])))
        return 0;
    return m_profile.m_items[index];
}

dword PLAYER::GetGoodCount(int index)
{
    if (index < 0 || index >= (int)(sizeof(m_ship.m_goods) / sizeof(m_ship.m_goods[0])))
        return 0;
    return m_ship.m_goods[index];
}

int PLAYER::FindGoodIndex(const char *name)
{
    if (m_goodsNames)
    {
        for (int i = 0; i < (int)(sizeof(m_ship.m_goods) / sizeof(m_ship.m_goods[0])); ++i)
        {
            if (!(m_goodsNames[i]))
                break;
            if (_stricmp(name, m_goodsNames[i]) == 0)
                return i;
        }
    }
    return -1;
}

int PLAYER::FindItemIndex(const char *name)
{
    if (m_itemNames)
    {
        for (int i = 0; i < (int)(sizeof(m_profile.m_items) / sizeof(m_profile.m_items[0])); ++i)
        {
            if (!(m_itemNames[i]))
                break;
            if (_stricmp(name, m_itemNames[i]) == 0)
                return i;
        }
    }
    return -1;
}
