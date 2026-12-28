#include <windows.h>
#include <string.h>
#include "ITEM.h"

// GAME_ENTITY and the module export. The base class is the first translation
// unit so the linker places its constructor and stubs before the export.

GAME_ENTITY::GAME_ENTITY()
{
    memset(&m_matrix, 0, 0x40);
    memset(m_angles.v, 0, 0x0C);
    memset(&m_pos, 0, 0x18);
    m_active = 1;
    m_handle = -1;
}

BOOL GAME_ENTITY::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

dword GAME_ENTITY::SetAllValues(float posX, float posY, float posZ, float dirX, float dirY, float dirZ)
{
    m_pos.x = posX;
    m_pos.y = posY;
    m_pos.z = posZ;
    m_dir.x = dirX;
    m_dir.y = dirY;
    m_dir.z = dirZ;
    return 1;
}

dword GAME_ENTITY::SetValue(dword index, float value)
{
    m_pos.v[index] = value;
    return 1;
}

long GAME_ENTITY::Execute(dword delta)
{
    return 0;
}

long GAME_ENTITY::ProcessMessage(LPBYTE pData)
{
    return 0;
}

long GAME_ENTITY::Realize(dword, long)
{
    return 1;
}

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new ITEM;
}
