#include <windows.h>
#include <string.h>
#include "ITEM.h"

// ITEM_BASE and the module export. The base class is the first translation
// unit so the linker places its constructor and stubs before the export.

ITEM_BASE::ITEM_BASE()
{
    memset(unk_084, 0, 0x40);
    memset(unk_104, 0, 0x0C);
    memset(&m_pos, 0, 0x18);
    m_active = 1;
    m_handle = -1;
}

dword ITEM_BASE::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

dword ITEM_BASE::SetAllValues(float posX, float posY, float posZ, float dirX, float dirY, float dirZ)
{
    m_pos.x = posX;
    m_pos.y = posY;
    m_pos.z = posZ;
    m_dir.x = dirX;
    m_dir.y = dirY;
    m_dir.z = dirZ;
    return 1;
}

dword ITEM_BASE::SetValue(dword index, float value)
{
    m_pos.f[index] = value;
    return 1;
}

dword ITEM_BASE::Execute(dword delta)
{
    return 0;
}

dword ITEM_BASE::ProcessMessage(LPBYTE pData)
{
    return 0;
}

dword ITEM_BASE::Realize(dword, dword)
{
    return 1;
}

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new ITEM;
}
