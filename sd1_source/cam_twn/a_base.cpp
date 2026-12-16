#include <windows.h>
#include <string.h>
#include "CAM_TWN.h"

CAM_TWN_BASE::CAM_TWN_BASE()
{
    memset(m_matrix, 0, sizeof(m_matrix));
    memset(unk_104, 0, sizeof(unk_104));
    memset(m_value, 0, sizeof(m_value));
    m_18 = 1;
    m_handle = -1;
}

dword CAM_TWN_BASE::Init(void * api)
{
    (void)api;
    m_flags = 0x10;
    return 1;
}

dword CAM_TWN_BASE::Set6(float v0, float v1, float v2, float v3, float v4,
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

dword CAM_TWN_BASE::SetValue(dword index, float value)
{
    m_value[index] = value;
    return 1;
}

dword CAM_TWN_BASE::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword CAM_TWN_BASE::ProcessMessage(MESSAGE * message)
{
    (void)message;
    return 0;
}

dword CAM_TWN_BASE::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 1;
}
