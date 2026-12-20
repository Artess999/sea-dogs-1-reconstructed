#include <windows.h>
#include <string.h>
#include "Make_Light.h"

// MAKE_LIGHT_BASE and the module export. The base class is the first
// translation unit so the linker places its constructor and stubs where the
// reference has them (0x10001000..0x10001140, with the export at 0x10001150).

MAKE_LIGHT_BASE::MAKE_LIGHT_BASE()
{
    memset(m_matrix, 0, 0x40);
    memset(unk_104, 0, 0x0C);
    memset(&m_pos, 0, 0x18);
    unk_18 = 1;
    m_handle = -1;
}

dword MAKE_LIGHT_BASE::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

dword MAKE_LIGHT_BASE::SetAllValues(dword value0, dword value1, dword value2, dword value3, dword value4, dword value5)
{
    m_pos.bits[0] = value0;
    m_pos.bits[1] = value1;
    m_pos.bits[2] = value2;
    m_dir.bits[0] = value3;
    m_dir.bits[1] = value4;
    m_dir.bits[2] = value5;
    return 1;
}

dword MAKE_LIGHT_BASE::SetValue(dword index, float value)
{
    m_pos.f[index] = value;
    return 1;
}

dword MAKE_LIGHT_BASE::Execute(dword delta)
{
    return 0;
}

dword MAKE_LIGHT_BASE::ProcessMessage(LPBYTE pData)
{
    return 0;
}

dword MAKE_LIGHT_BASE::Realize(dword, dword)
{
    return 1;
}

__declspec(dllexport) Entity *CreateEntity()
{
    return new MAKE_LIGHT;
}
