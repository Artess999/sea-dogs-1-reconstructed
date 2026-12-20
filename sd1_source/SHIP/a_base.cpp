#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "SHIP.h"

// 0x10001000: SHIP_BASE::SHIP_BASE()
SHIP_BASE::SHIP_BASE()
{
    memset(&m_matrix, 0, 0x40);
    memset(unk_104, 0, sizeof(unk_104));
    memset(m_value, 0, 0x18);
    unk_18 = 1;
    m_handle = (void *)-1;
}

// 0x10001090: Init
dword SHIP_BASE::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

// 0x100010a0: SHIP_BASE Realize / ProcessMessage stubs
dword SHIP_BASE::Execute(dword delta)
{
    return 0;
}

dword SHIP_BASE::ProcessMessage(LPBYTE pData)
{
    return 0;
}

// 0x10001120: f4
dword SHIP_BASE::Realize(dword delta, dword viewIndex)
{
    return 1;
}

// 0x10001100: SetValue
dword SHIP_BASE::SetValue(dword index, float value)
{
    m_value[index] = value;
    return 1;
}

// 0x100010b0: SetAllValues
dword SHIP_BASE::SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5)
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
int SHIP_CONTROLS::FindControl(dword key, dword code)
{
    for (int recordIndex = 0; recordIndex < 96; ++recordIndex)
    {
        if (m_records[recordIndex].m_key == key
            && (m_records[recordIndex].m_primaryCode == code || m_records[recordIndex].m_secondaryCode == code))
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
dword SHIP::Realize(dword delta, dword viewIndex)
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
