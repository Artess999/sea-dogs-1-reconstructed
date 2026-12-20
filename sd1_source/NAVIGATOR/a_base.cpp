#include <windows.h>
#include "engine_views.h"
#include <string.h>
#include "NAVIGATOR.h"

NAVIGATOR_BASE::NAVIGATOR_BASE()
{
    memset(m_matrix, 0, sizeof(m_matrix));
    memset(unk_104, 0, sizeof(unk_104));
    memset(m_value, 0, sizeof(m_value));
    unk_18 = 1;
    m_handle = -1;
}

dword NAVIGATOR_BASE::Init(void *)
{
    m_flags = 0x10;
    return 1;
}

dword NAVIGATOR_BASE::Execute(dword)
{
    return 0;
}

dword NAVIGATOR_BASE::Realize(dword, dword)
{
    return 1;
}

dword NAVIGATOR_BASE::ProcessMessage(LPBYTE pData)
{
    return 0;
}

dword NAVIGATOR_BASE::SetValue(dword index, float value)
{
    m_value[index] = value;
    return 1;
}

dword NAVIGATOR_BASE::SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5)
{
    m_value[0] = value0;
    m_value[1] = value1;
    m_value[2] = value2;
    m_value[3] = value3;
    m_value[4] = value4;
    m_value[5] = value5;
    return 1;
}

dword KEY_TABLE::Find(dword type, dword code)
{
    for (int i = 0; i < 96; ++i)
    {
        if (m_entries[i].m_type == type && (m_entries[i].code1 == code || m_entries[i].code2 == code))
            return (dword)i;
    }
    return (dword)-1;
}
