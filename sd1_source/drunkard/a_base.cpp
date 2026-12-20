#include <windows.h>
#include <string.h>
#include "drunkard.h"

DRUNKARD_BASE::DRUNKARD_BASE()
{
    memset(m_matrix, 0, sizeof(m_matrix));
    memset(unk_104, 0, sizeof(unk_104));
    memset(m_values.u, 0, sizeof(m_values.u));
    unk_18 = 1;
    m_handle = -1;
}

dword DRUNKARD_BASE::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

dword DRUNKARD_BASE::Execute(dword delta)
{
    return 0;
}

dword DRUNKARD_BASE::ProcessMessage(LPBYTE pData)
{
    return 0;
}

dword DRUNKARD_BASE::SetAllValues(dword value0, dword value1, dword value2, dword value3, dword value4, dword value5)
{
    m_values.u[0] = value0;
    m_values.u[1] = value1;
    m_values.u[2] = value2;
    m_values.u[3] = value3;
    m_values.u[4] = value4;
    m_values.u[5] = value5;
    return 1;
}

dword DRUNKARD_BASE::SetValue(dword index, float value)
{
    m_values.f[index] = value;
    return 1;
}

dword DRUNKARD_BASE::Realize(dword, dword)
{
    return 1;
}
