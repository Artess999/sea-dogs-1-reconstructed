#include <windows.h>
#include <string.h>
#include "PLANE.h"

PLANE_BASE::PLANE_BASE()
{
    memset(m_matrix, 0, sizeof(m_matrix));
    memset(unk_104, 0, sizeof(unk_104));
    memset(m_value.u, 0, sizeof(m_value.u));
    unk_18 = 1;
    m_handle = -1;
}

dword PLANE_BASE::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

dword PLANE_BASE::Execute(dword delta)
{
    return 0;
}

dword PLANE_BASE::Realize(dword, dword)
{
    return 1;
}

dword PLANE_BASE::ProcessMessage(LPBYTE pData)
{
    return 0;
}

dword PLANE_BASE::SetValue(dword index, float value)
{
    m_value.f[index] = value;
    return 1;
}

dword PLANE_BASE::SetAllValues(dword value0, dword value1, dword value2, dword value3, dword value4, dword value5)
{
    m_value.u[0] = value0;
    m_value.u[1] = value1;
    m_value.u[2] = value2;
    m_value.u[3] = value3;
    m_value.u[4] = value4;
    m_value.u[5] = value5;
    return 1;
}
