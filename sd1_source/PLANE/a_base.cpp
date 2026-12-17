#include <windows.h>
#include <string.h>
#include "PLANE.h"

PLANE_BASE::PLANE_BASE()
{
    memset(m_matrix, 0, sizeof(m_matrix));
    memset(m_104, 0, sizeof(m_104));
    memset(m_value.u, 0, sizeof(m_value.u));
    m_18 = 1;
    m_10 = -1;
}

dword PLANE_BASE::Init(void * api)
{
    (void)api;
    m_flags = 0x10;
    return 1;
}

dword PLANE_BASE::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword PLANE_BASE::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 1;
}

dword PLANE_BASE::ProcessMessage(MESSAGE * message)
{
    (void)message;
    return 0;
}

dword PLANE_BASE::SetValue(dword index, float value)
{
    m_value.f[index] = value;
    return 1;
}

dword PLANE_BASE::Set6(dword a, dword b, dword c, dword d, dword e, dword f)
{
    m_value.u[0] = a;
    m_value.u[1] = b;
    m_value.u[2] = c;
    m_value.u[3] = d;
    m_value.u[4] = e;
    m_value.u[5] = f;
    return 1;
}
