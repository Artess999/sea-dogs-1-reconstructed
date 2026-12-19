#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Boarding.h"

CBOARDING_BASE::CBOARDING_BASE()
{
    memset(m_matrix, 0, sizeof(m_matrix));
    m_104[0] = 0;
    m_104[1] = 0;
    m_104[2] = 0;
    memset(&m_values, 0, sizeof(m_values));
    m_18 = 1;
    m_handle = -1;
}

dword CBOARDING_BASE::Init(void * api)
{
    (void)api;
    m_flags = 0x10;
    return 1;
}

dword CBOARDING_BASE::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword CBOARDING_BASE::ProcessMessage(MESSAGE * message)
{
    (void)message;
    return 0;
}

dword CBOARDING_BASE::Set6(float v0, float v1, float v2, float v3, float v4,
                           float v5)
{
    m_values.m_value[0] = v0;
    m_values.m_value[1] = v1;
    m_values.m_value[2] = v2;
    m_values.m_value[3] = v3;
    m_values.m_value[4] = v4;
    m_values.m_value[5] = v5;
    return 1;
}

dword CBOARDING_BASE::SetValue(dword index, float value)
{
    m_values.m_value[index] = value;
    return 1;
}

dword CBOARDING_BASE::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 1;
}
