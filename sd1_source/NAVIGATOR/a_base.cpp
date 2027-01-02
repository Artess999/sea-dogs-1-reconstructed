#include <windows.h>
#include "engine_views.h"
#include <string.h>
#include "NAVIGATOR.h"

GAME_ENTITY::GAME_ENTITY()
{
    memset(&m_matrix, 0, sizeof(m_matrix));
    memset(m_angles.v, 0, sizeof(m_angles.v));
    memset(m_value, 0, sizeof(m_value));
    m_active = 1;
    m_handle = -1;
}

BOOL GAME_ENTITY::Init(void *)
{
    m_flags = 0x10;
    return 1;
}

long GAME_ENTITY::Execute(dword)
{
    return 0;
}

long GAME_ENTITY::Realize(dword, long)
{
    return 1;
}

long GAME_ENTITY::ProcessMessage(LPBYTE pData)
{
    return 0;
}

dword GAME_ENTITY::SetValue(dword componentIndex, float componentValue)
{
    if (componentIndex >= GAME_ENTITY_VALUE_COUNT)
    {
        return 0;
    }
    m_value[componentIndex] = componentValue;
    return 1;
}

dword GAME_ENTITY::SetAllValues(float posX, float posY, float posZ, float dirX, float dirY, float dirZ)
{
    m_value[0] = posX;
    m_value[1] = posY;
    m_value[2] = posZ;
    m_value[3] = dirX;
    m_value[4] = dirY;
    m_value[5] = dirZ;
    return 1;
}

dword KEY_TABLE::Find(dword type, dword code)
{
    for (int i = 0; i < (int)(KEY_TABLE_ENTRY_CAPACITY); ++i)
    {
        if (m_entries[i].m_type == type && (m_entries[i].m_primaryKey == code || m_entries[i].m_secondaryKey == code))
            return (dword)i;
    }
    return -1;
}
