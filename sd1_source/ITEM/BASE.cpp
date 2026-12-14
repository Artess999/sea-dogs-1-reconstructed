#include <windows.h>
#include <string.h>
#include "ITEM.h"

// ITEM_BASE and the module export. The base class is the first translation
// unit so the linker places its constructor and stubs before the export.

ITEM_BASE::ITEM_BASE()
{
    memset(m_84, 0, 0x40);
    memset(m_104, 0, 0x0C);
    memset(&m_pos, 0, 0x18);
    m_18 = 1;
    m_handle = -1;
}

dword ITEM_BASE::Init(void * api)
{
    (void)api;
    m_flags = 0x10;
    return 1;
}

dword ITEM_BASE::Set6(float v0, float v1, float v2, float v3, float v4,
                      float v5)
{
    m_pos.x = v0;
    m_pos.y = v1;
    m_pos.z = v2;
    m_dir.x = v3;
    m_dir.y = v4;
    m_dir.z = v5;
    return 1;
}

dword ITEM_BASE::SetValue(dword index, float value)
{
    ((float *)&m_pos)[index] = value;
    return 1;
}

dword ITEM_BASE::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword ITEM_BASE::ProcessMessage(MESSAGE * message)
{
    (void)message;
    return 0;
}

dword ITEM_BASE::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 1;
}

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    return new ITEM;
}
