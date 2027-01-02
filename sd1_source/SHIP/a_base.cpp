#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "SHIP.h"

GAME_ENTITY::GAME_ENTITY()
{
    memset(&m_matrix, 0, sizeof(m_matrix));
    memset(m_angles.v, 0, sizeof(m_angles.v));
    memset(m_value, 0, sizeof(m_value));
    m_active = 1;
    m_handle = -1;
}

BOOL GAME_ENTITY::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

long GAME_ENTITY::Execute(dword delta)
{
    return 0;
}

long GAME_ENTITY::ProcessMessage(LPBYTE pData)
{
    return 0;
}

long GAME_ENTITY::Realize(dword delta, long viewIndex)
{
    return 1;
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

void SHIP_MID::OnWave(float value)
{
}

dword KEY_TABLE::Find(dword key, dword code)
{
    for (int recordIndex = 0; recordIndex < (int)(KEY_TABLE_ENTRY_CAPACITY); ++recordIndex)
    {
        if (m_entries[recordIndex].m_type == key
            && (m_entries[recordIndex].m_primaryKey == code || m_entries[recordIndex].m_secondaryKey == code))
            return recordIndex;
    }
    return -1;
}

dword SHIP::f2(dword delta)
{
    m_state.m_flags = delta;
    return 1;
}

long SHIP::Realize(dword delta, long viewIndex)
{
    Sleep(1u);
    return 0;
}

bool SHIP::IsMode(int mode)
{
    switch (m_state.m_sailLevel)
    {
        case SHIP_SAIL_LEVEL_FURLED:
            return true;
        case SHIP_SAIL_LEVEL_HALF:
            return mode == SHIP_SAIL_SUBTYPE_LOWER_SAIL || mode == SHIP_SAIL_SUBTYPE_LOWER_SAIL_ALT;
        default:
            return false;
    }
}
