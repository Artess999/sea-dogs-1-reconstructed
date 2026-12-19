#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "SHIP.h"

// 0x10001000: SHIP_BASE::SHIP_BASE()
SHIP_BASE::SHIP_BASE()
{
    memset(&m_matrix, 0, 0x40);
    m_104[0] = 0.0f;
    m_104[1] = 0.0f;
    m_104[2] = 0.0f;
    memset(m_value, 0, 0x18);
    m_18 = 1;
    m_10 = (void *)-1;
}

// 0x10001090: Init
dword SHIP_BASE::Init(void * api)
{
    (void)api;
    m_flags = 0x10;
    return 1;
}

// 0x100010a0: SHIP_BASE Realize / ProcessMessage stubs
dword SHIP_BASE::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword SHIP_BASE::ProcessMessage(MESSAGE * message)
{
    (void)message;
    return 0;
}

// 0x10001120: f4
dword SHIP_BASE::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 1;
}

// 0x10001100: SetValue
dword SHIP_BASE::SetValue(dword index, float value)
{
    m_value[index] = value;
    return 1;
}

// 0x100010b0: Set6
dword SHIP_BASE::Set6(float v0, float v1, float v2, float v3, float v4,
                      float v5)
{
    m_value[0] = v0;
    m_value[1] = v1;
    m_value[2] = v2;
    m_value[3] = v3;
    m_value[4] = v4;
    m_value[5] = v5;
    return 1;
}

// 0x10003a50: slot 11 placeholder (nullsub_2)
void SHIP_MID::OnWave(float value)
{
    (void)value;
}

// 0x10001130: control lookup
int SHIP_CONTROLS::FindControl(dword key, dword code)
{
    for (int i = 0; i < 96; ++i)
    {
        if (m_records[i].m_key == key &&
            (m_records[i].m_code1 == code || m_records[i].m_code2 == code))
            return i;
    }
    return -1;
}

// 0x100040b0: SHIP execute (slot 2 tiny setter)
dword SHIP::Execute(dword delta)
{
    m_state.m_flags = delta;
    return 1;
}

// 0x100093f0: SHIP f4 (slot 4)
dword SHIP::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    Sleep(1u);
    return 0;
}

// 0x1000cf80: mode check
bool SHIP::IsMode(int mode)
{
    int level = m_state.m_sailLevel;
    if (!level)
        return true;
    if (level != 1)
        return false;
    return mode == 1 || mode == 4;
}
