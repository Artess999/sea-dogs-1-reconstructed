#include <windows.h>
#include <string.h>
#include "MAN.h"

// Dead controls strings (.data, reference order).
char g_s_controlsIni[26] = "RESOURCE\\INI\\controls.ini";
char g_s_controlFmt[10] = "control%d";
char g_s_controls[9] = "Controls";
char g_s_controlLayout[15] = "%d,%d,%d,%d,%d";
int g_deadControlCount = 1;
char g_s_deadModel[6] = "model";

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new MAN;
}

GAME_ENTITY::GAME_ENTITY()
{
    memset(&m_matrix, 0, sizeof(m_matrix));
    memset(m_angles.v, 0, sizeof(m_angles.v));
    memset(m_value, 0, sizeof(m_value));
    m_active = 1;
    m_handle = -1;
}

BOOL GAME_ENTITY::Init(void *api)
{
    m_flags = 0x10;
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

long GAME_ENTITY::Realize(dword delta, long viewIndex)
{
    return 1;
}

dword GAME_ENTITY::SetValue(dword index, float value)
{
    m_value[index] = value;
    return 1;
}

dword GAME_ENTITY::SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5)
{
    m_value[0] = value0;
    m_value[1] = value1;
    m_value[2] = value2;
    m_value[3] = value3;
    m_value[4] = value4;
    m_value[5] = value5;
    return 1;
}
