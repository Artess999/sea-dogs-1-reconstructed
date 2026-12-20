#include <windows.h>
#include <string.h>
#include "TORNADO.h"

// The shared base class (first translation unit) provides the standard
// 11-slot entity interface used by Tornado.

TORNADO_BASE::TORNADO_BASE()
{
    memset(m_matrix, 0, sizeof(m_matrix));
    memset(unk_104, 0, sizeof(unk_104));
    memset(m_value, 0, sizeof(m_value));
    unk_18 = 1;
    m_handle = (dword)-1;
}

dword TORNADO_BASE::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

dword TORNADO_BASE::SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5)
{
    m_value[0] = value0;
    m_value[1] = value1;
    m_value[2] = value2;
    m_value[3] = value3;
    m_value[4] = value4;
    m_value[5] = value5;
    return 1;
}

dword TORNADO_BASE::SetValue(dword index, float value)
{
    m_value[index] = value;
    return 1;
}

dword TORNADO_BASE::Execute(dword delta)
{
    return 0;
}

dword TORNADO_BASE::ProcessMessage(LPBYTE pData)
{
    return 0;
}

dword TORNADO_BASE::Realize(dword, dword)
{
    return 1;
}
