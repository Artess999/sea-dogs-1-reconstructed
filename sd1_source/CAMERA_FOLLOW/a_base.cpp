#include <windows.h>
#include <string.h>
#include "CAMERA_FOLLOW.h"

CAMERA_FOLLOW_BASE::CAMERA_FOLLOW_BASE()
{
    memset(m_matrix, 0, sizeof(m_matrix));
    memset(m_angles, 0, sizeof(m_angles));
    memset(m_values.dwords, 0, sizeof(m_values.dwords));
    unk_18 = 1;
    m_handle = -1;
}

dword CAMERA_FOLLOW_BASE::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

dword CAMERA_FOLLOW_BASE::Execute(dword delta)
{
    return 0;
}

dword CAMERA_FOLLOW_BASE::ProcessMessage(LPBYTE pData)
{
    return 0;
}

dword CAMERA_FOLLOW_BASE::SetAllValues(float value0, float value1, float value2, float value3, float value4,
                                       float value5)
{
    m_values.floats[0] = value0;
    m_values.floats[1] = value1;
    m_values.floats[2] = value2;
    m_values.floats[3] = value3;
    m_values.floats[4] = value4;
    m_values.floats[5] = value5;
    return 1;
}

dword CAMERA_FOLLOW_BASE::SetValue(dword index, float value)
{
    m_values.floats[index] = value;
    return 1;
}

dword CAMERA_FOLLOW_BASE::Realize(dword, dword)
{
    return 1;
}
