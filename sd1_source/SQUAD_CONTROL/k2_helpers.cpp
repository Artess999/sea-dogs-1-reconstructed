#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "SQUAD_CONTROL.h"

int SQUAD_CONTROL::FindPlayerIndex()
{
    for (int i = 0; i < m_shipCount; ++i)
    {
        if (m_entries[i].m_ship == m_playerShip)
            return i;
    }
    return -1;
}

int SQUAD_CONTROL::CountInactive()
{
    int shipCount = m_shipCount;
    int inactiveCount = 0;
    if (shipCount > 0)
    {
        SQC_ENTRY *entry = &m_entries[0];
        do
        {
            if (!entry->m_active)
                ++inactiveCount;
            ++entry;
            --shipCount;
        } while (shipCount);
    }
    return inactiveCount;
}

int SQUAD_CONTROL::SetSquadActive(int active)
{
    if (active)
        return (int)((VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch, MSG_CORE_SET_ESCAPE_BLOCKED, 5, 0, "l", 1));
    return (int)((VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch, MSG_CORE_SET_ESCAPE_BLOCKED, 5, 0, "l", 0));
}
