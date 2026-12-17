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

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    return new MAN;
}

MAN_BASE::MAN_BASE()
{
    memset(m_matrix, 0, sizeof(m_matrix));
    memset(unk_104, 0, sizeof(unk_104));
    memset(m_value, 0, sizeof(m_value));
    m_18 = 1;
    m_handle = -1;
}

dword MAN_BASE::Init(void * api)
{
    (void)api;
    m_flags = 0x10;
    return 1;
}

dword MAN_BASE::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword MAN_BASE::ProcessMessage(MESSAGE * message)
{
    (void)message;
    return 0;
}

dword MAN_BASE::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 1;
}

dword MAN_BASE::SetValue(dword index, float value)
{
    m_value[index] = value;
    return 1;
}

dword MAN_BASE::Set6(float v0, float v1, float v2, float v3, float v4,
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
