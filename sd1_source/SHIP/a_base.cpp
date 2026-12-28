#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "SHIP.h"

// 0x10001000: GAME_ENTITY::GAME_ENTITY()
GAME_ENTITY::GAME_ENTITY()
{
    memset(&m_matrix, 0, 0x40);
    memset(m_angles.v, 0, sizeof(m_angles.v));
    memset(m_value, 0, 0x18);
    m_active = 1;
    m_handle = -1;
}

// 0x10001090: Init
BOOL GAME_ENTITY::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

// 0x100010a0: GAME_ENTITY Realize / ProcessMessage stubs
long GAME_ENTITY::Execute(dword delta)
{
    return 0;
}

long GAME_ENTITY::ProcessMessage(LPBYTE pData)
{
    return 0;
}

// 0x10001120: f4
long GAME_ENTITY::Realize(dword delta, long viewIndex)
{
    return 1;
}

// 0x10001100: SetValue
dword GAME_ENTITY::SetValue(dword index, float value)
{
    m_value[index] = value;
    return 1;
}

// 0x100010b0: SetAllValues
dword GAME_ENTITY::SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5)
{
    m_value[0] = value0;
    m_value[1] = value1;
    m_value[2] = value2;
    m_value[3] = value3;
    m_value[4] = value4;
    m_value[5] = value5;
    return 1;
}

// 0x10003a50: slot 11 base no-op (nullsub_2)
void SHIP_MID::OnWave(float value)
{
}

// 0x10001130: control lookup
dword KEY_TABLE::Find(dword key, dword code)
{
    for (int recordIndex = 0; recordIndex < 96; ++recordIndex)
    {
        if (m_entries[recordIndex].m_type == key
            && (m_entries[recordIndex].code1 == code || m_entries[recordIndex].code2 == code))
            return recordIndex;
    }
    return -1;
}

// 0x100040b0: SHIP execute (slot 2 tiny setter)
dword SHIP::f2(dword delta)
{
    m_state.m_flags = delta;
    return 1;
}

// 0x100093f0: SHIP f4 (slot 4)
long SHIP::Realize(dword delta, long viewIndex)
{
    Sleep(1u);
    return 0;
}

// 0x1000cf80: mode check
bool SHIP::IsMode(int mode)
{
    switch (m_state.m_sailLevel)
    {
        case 0:
            return true;
        case 1:
            return mode == 1 || mode == 4;
        default:
            return false;
    }
}
