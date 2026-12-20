#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Boarding.h"

CBOARDING_BASE::CBOARDING_BASE()
{
    memset(m_matrix, 0, sizeof(m_matrix));
    unk_104[0] = 0;
    unk_104[1] = 0;
    unk_104[2] = 0;
    memset(&m_values, 0, sizeof(m_values));
    unk_18 = 1;
    m_handle = -1;
}

dword CBOARDING_BASE::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

dword CBOARDING_BASE::Execute(dword delta)
{
    return 0;
}

dword CBOARDING_BASE::ProcessMessage(LPBYTE pData)
{
    return 0;
}

dword CBOARDING_BASE::SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5)
{
    m_values.m_value[0] = value0;
    m_values.m_value[1] = value1;
    m_values.m_value[2] = value2;
    m_values.m_value[3] = value3;
    m_values.m_value[4] = value4;
    m_values.m_value[5] = value5;
    return 1;
}

dword CBOARDING_BASE::SetValue(dword index, float value)
{
    m_values.m_value[index] = value;
    return 1;
}

dword CBOARDING_BASE::Realize(dword delta, dword code)
{
    return 1;
}
