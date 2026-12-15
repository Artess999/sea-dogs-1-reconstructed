#include <windows.h>
#include <string.h>
#include "EXPLOSION_X.h"

EXPLOSION_X_BASE::EXPLOSION_X_BASE()
{
    memset(m_quad, 0, sizeof(m_quad));
    memset(m_104, 0, sizeof(m_104));
    memset(m_value, 0, sizeof(m_value));
    m_18 = 1;
    m_handle = -1;
}

dword EXPLOSION_X_BASE::Init(void * api)
{
    (void)api;
    m_flags = 0x10;
    return 1;
}

dword EXPLOSION_X_BASE::Set6(float v0, float v1, float v2, float v3,
                             float v4, float v5)
{
    m_value[0] = v0;
    m_value[1] = v1;
    m_value[2] = v2;
    m_value[3] = v3;
    m_value[4] = v4;
    m_value[5] = v5;
    return 1;
}

dword EXPLOSION_X_BASE::SetValue(dword index, float value)
{
    m_value[index] = value;
    return 1;
}

dword EXPLOSION_X_BASE::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword EXPLOSION_X_BASE::ProcessMessage(MESSAGE * message)
{
    (void)message;
    return 0;
}

dword EXPLOSION_X_BASE::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 1;
}
