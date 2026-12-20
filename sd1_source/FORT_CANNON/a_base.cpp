#include <windows.h>
#include <string.h>
#include "FORT_CANNON.h"

FORT_CANNON_BASE::FORT_CANNON_BASE()
{
    memset(m_matrix, 0, sizeof(m_matrix));
    memset(m_baseAngles, 0, sizeof(m_baseAngles));
    memset(m_value, 0, sizeof(m_value));
    unk_18 = 1;
    m_handle = -1;
}

dword FORT_CANNON_BASE::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

dword FORT_CANNON_BASE::SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5)
{
    m_value[0] = value0;
    m_value[1] = value1;
    m_value[2] = value2;
    m_value[3] = value3;
    m_value[4] = value4;
    m_value[5] = value5;
    return 1;
}

dword FORT_CANNON_BASE::SetValue(dword index, float value)
{
    m_value[index] = value;
    return 1;
}

dword FORT_CANNON_BASE::Execute(dword delta)
{
    return 0;
}

dword FORT_CANNON_BASE::ProcessMessage(LPBYTE pData)
{
    return 0;
}

dword FORT_CANNON_BASE::Realize(dword, dword)
{
    return 1;
}
