#include <windows.h>
#include <string.h>
#include "VideoCamera.h"

VIDEO_BASE::VIDEO_BASE()
{
    memset(m_matrix, 0, sizeof(m_matrix));
    memset(m_104, 0, sizeof(m_104));
    memset(m_values.u, 0, sizeof(m_values.u));
    m_18 = 1;
    m_10 = -1;
}

dword VIDEO_BASE::Init(void * api)
{
    (void)api;
    m_flags = 0x10;
    return 1;
}

dword VIDEO_BASE::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword VIDEO_BASE::ProcessMessage(MESSAGE * message)
{
    (void)message;
    return 0;
}

dword VIDEO_BASE::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 1;
}

dword VIDEO_BASE::SetValue(dword index, float value)
{
    m_values.f[index] = value;
    return 1;
}

dword VIDEO_BASE::Set6(dword a, dword b, dword c, dword d, dword e, dword f)
{
    m_values.u[0] = a;
    m_values.u[1] = b;
    m_values.u[2] = c;
    m_values.u[3] = d;
    m_values.u[4] = e;
    m_values.u[5] = f;
    return 1;
}

VIDEO_VEC3 VideoCamera::MoveTo(VIDEO_VEC3 from, VIDEO_VEC3 to)
{
    (void)from;
    return to;
}
