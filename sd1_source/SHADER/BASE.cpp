#include <windows.h>
#include <string.h>
#include "SHADER.h"

// SHADER_BASE and the module export. The base class is the first translation
// unit so the linker places its constructor and stubs where the reference has
// them (0x10001000..0x10001140, with the export at 0x10001150); the derived
// class is SHADER.cpp.

SHADER_BASE::SHADER_BASE()
{
    memset(m_quad, 0, sizeof(m_quad));
    memset(unk_104, 0, sizeof(unk_104));
    memset(m_value, 0, sizeof(m_value));
    m_active = 1;
    unk_10 = (dword)-1;
}

dword SHADER_BASE::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

dword SHADER_BASE::SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5)
{
    m_value[0] = value0;
    m_value[1] = value1;
    m_value[2] = value2;
    m_value[3] = value3;
    m_value[4] = value4;
    m_value[5] = value5;
    return 1;
}

dword SHADER_BASE::SetValue(dword index, float value)
{
    m_value[index] = value;
    return 1;
}

dword SHADER_BASE::Execute(dword delta)
{
    return 0;
}

dword SHADER_BASE::ProcessMessage(LPBYTE pData)
{
    return 0;
}

dword SHADER_BASE::Realize(dword, dword)
{
    return 1;
}

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new SHADER;
}
