#include <windows.h>
#include <string.h>
#include "Make_Light.h"

// MAKE_LIGHT_BASE and the module export. The base class is the first
// translation unit so the linker places its constructor and stubs where the
// reference has them (0x10001000..0x10001140, with the export at 0x10001150).

MAKE_LIGHT_BASE::MAKE_LIGHT_BASE()
{
    memset(m_84, 0, 0x40);
    memset(m_104, 0, 0x0C);
    memset(&m_pos, 0, 0x18);
    m_18 = 1;
    m_handle = -1;
}

dword MAKE_LIGHT_BASE::Init(void * api)
{
    (void)api;
    m_flags = 0x10;
    return 1;
}

dword MAKE_LIGHT_BASE::Set6(dword a, dword b, dword c, dword d, dword e, dword f)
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

dword MAKE_LIGHT_BASE::SetValue(dword index, float value)
{
    ((float *)&m_pos)[index] = value;
    return 1;
}

dword MAKE_LIGHT_BASE::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword MAKE_LIGHT_BASE::ProcessMessage(MESSAGE * message)
{
    (void)message;
    return 0;
}

dword MAKE_LIGHT_BASE::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 1;
}

__declspec(dllexport) Entity * CreateEntity()
{
    return new MAKE_LIGHT;
}
