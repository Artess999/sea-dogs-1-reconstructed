#include <windows.h>
#include <string.h>
#include "L_FLARE.h"

// L_FLARE_BASE and the module export. The base class is the first translation
// unit so the linker places its constructor and stubs where the reference has
// them (0x10001000..0x10001140, with the export at 0x10001150); the derived
// class is L_FLARE.cpp.

L_FLARE_BASE::L_FLARE_BASE()
{
    memset(m_quad, 0, sizeof(m_quad));
    memset(m_104, 0, sizeof(m_104));
    memset(m_value, 0, sizeof(m_value));
    m_18 = 1;
    m_10 = (dword)-1;
}

dword L_FLARE_BASE::Init(void * api)
{
    (void)api;
    m_0C = 0x10;
    return 1;
}

dword L_FLARE_BASE::Set6(float v0, float v1, float v2, float v3, float v4,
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

dword L_FLARE_BASE::SetValue(dword index, float value)
{
    m_value[index] = value;
    return 1;
}

dword L_FLARE_BASE::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword L_FLARE_BASE::ProcessMessage(MESSAGE * message)
{
    (void)message;
    return 0;
}

dword L_FLARE_BASE::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 1;
}

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    return new L_FLARE;
}
