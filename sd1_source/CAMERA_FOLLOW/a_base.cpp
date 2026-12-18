#include <windows.h>
#include <string.h>
#include "CAMERA_FOLLOW.h"

CAMERA_FOLLOW_BASE::CAMERA_FOLLOW_BASE()
{
    memset(m_matrix, 0, sizeof(m_matrix));
    memset(m_104, 0, sizeof(m_104));
    memset(m_values.u, 0, sizeof(m_values.u));
    m_18 = 1;
    m_handle = -1;
}

dword CAMERA_FOLLOW_BASE::Init(void * api)
{
    (void)api;
    m_flags = 0x10;
    return 1;
}

dword CAMERA_FOLLOW_BASE::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword CAMERA_FOLLOW_BASE::ProcessMessage(MESSAGE * message)
{
    (void)message;
    return 0;
}

dword CAMERA_FOLLOW_BASE::Set6(float v0, float v1, float v2, float v3,
                                float v4, float v5)
{
    m_values.f[0] = v0;
    m_values.f[1] = v1;
    m_values.f[2] = v2;
    m_values.f[3] = v3;
    m_values.f[4] = v4;
    m_values.f[5] = v5;
    return 1;
}

dword CAMERA_FOLLOW_BASE::SetValue(dword index, float value)
{
    m_values.f[index] = value;
    return 1;
}

dword CAMERA_FOLLOW_BASE::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 1;
}
