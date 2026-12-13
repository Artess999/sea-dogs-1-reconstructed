#include <windows.h>
#include "FIRE.h"

FIRE_BASE::FIRE_BASE()
{
    memset(m_84, 0, 0x40);
    memset(m_104, 0, 0x0C);
    memset(&m_pos, 0, 0x18);
    m_18 = 1;
    m_handle = -1;
}

dword FIRE_BASE::Init(void * api)
{
    (void)api;
    m_flags = 0x10;
    return 1;
}

dword FIRE_BASE::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword FIRE_BASE::ProcessMessage(MESSAGE * message)
{
    (void)message;
    return 0;
}

dword FIRE_BASE::Set6(dword a, dword b, dword c, dword d, dword e, dword f)
{
    float * values = (float *)&m_pos;

    *(dword *)&values[0] = a;
    *(dword *)&values[1] = b;
    *(dword *)&values[2] = c;
    *(dword *)&values[3] = d;
    *(dword *)&values[4] = e;
    *(dword *)&values[5] = f;
    return 1;
}

dword FIRE_BASE::SetValue(dword index, float value)
{
    ((float *)&m_pos)[index] = value;
    return 1;
}

dword FIRE_BASE::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 1;
}

__declspec(dllexport) Entity * CreateEntity()
{
    return new FIRE;
}

dword FIRE::Init(void * api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)((VAPI *)m_api)->v59(((VAPI *)api)->v50(2));
    if (!m_service)
        return 0;

    m_flags = 0x11;
    if (m_handle == -1)
        return 0;

    m_timer = 0x2710;
    m_16C = 0.0f;

    for (dword i = 0; i < 50; ++i)
    {
        m_particles[i].kind = 1;
        m_particles[i].mode = 2;
        m_particles[i].life = 2.0f;
    }
    return 1;
}

// The three large bodies are the next step; their reference sizes are
// ProcessMessage 427 B (0x10001350), f4 294 B (0x10001220) and Realize 850 B
// (0x10001500). The decoded shape lives in notes/fire.md.
dword FIRE::ProcessMessage(MESSAGE * message)
{
    (void)message;
    return 0;
}

dword FIRE::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 0;
}

dword FIRE::Realize(dword delta)
{
    (void)delta;
    return 0;
}
