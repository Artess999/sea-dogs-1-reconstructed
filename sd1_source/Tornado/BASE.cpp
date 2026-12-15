#include <windows.h>
#include <string.h>
#include "TORNADO.h"

// The shared base class (first translation unit) provides the standard
// 11-slot entity interface used by Tornado.

TORNADO_BASE::TORNADO_BASE()
{
    memset(m_quad, 0, sizeof(m_quad));
    memset(m_104, 0, sizeof(m_104));
    memset(m_value, 0, sizeof(m_value));
    m_18 = 1;
    m_10 = (dword)-1;
}

dword TORNADO_BASE::Init(void * api)
{
    (void)api;
    m_0C = 0x10;
    return 1;
}

dword TORNADO_BASE::Set6(float v0, float v1, float v2, float v3, float v4,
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

dword TORNADO_BASE::SetValue(dword index, float value)
{
    m_value[index] = value;
    return 1;
}

dword TORNADO_BASE::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword TORNADO_BASE::ProcessMessage(MESSAGE * message)
{
    (void)message;
    return 0;
}

dword TORNADO_BASE::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 1;
}
