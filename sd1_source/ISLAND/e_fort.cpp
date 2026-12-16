#include <windows.h>
#include <string.h>
#include "ISLAND.h"

ISLAND_FORT_TIME::ISLAND_FORT_TIME()
{
    memset(m_34, 0, sizeof(m_34));
    memset(m_04, 0, sizeof(m_04));
    memset(m_1C, 0, sizeof(m_1C));

    m_04[0] = 60000;
    m_1C[1] = 1;
    m_1C[3] = 1;
    m_1C[4] = 1;
    m_1C[0] = 0;
    m_1C[2] = 0;
    m_1C[5] = 0;
    m_54 = 0;
    m_58 = 0;
    m_4C = 1.0f;
    m_04[1] = 60;
    m_04[2] = 24;
    m_04[3] = 31;
    m_04[4] = 12;
    m_04[5] = (dword)-1;
    m_50 = (dword)-1;
}

ISLAND_FORT_DATA::ISLAND_FORT_DATA()
{
    memset(&m_r1, 0, sizeof(m_r1));
    memset(&m_state, 0, sizeof(m_state));
    memset(m_unk4B0, 0, sizeof(m_unk4B0));
    memset(&m_state2, 0, sizeof(m_state2));
    memset(&m_values, 0, sizeof(m_values));
    m_A58 = 0;
    m_A5C = 0;
    memset(m_12C, 0, sizeof(m_12C));
    memset(&m_ptrs, 0, sizeof(m_ptrs));
    m_128 = 0;
    m_88 = 0;
    memset(&m_links, 0, sizeof(m_links));
    m_84 = 3000;
    m_r1.m_1CC = 1;
    m_links.m_A3C = (dword)-1;
}

dword ISLAND_FORT_DATA::GetValue(int index)
{
    if (index == 9)
        return m_values.m_860;
    if (index < 0 || index >= 9)
        return 1;

    dword sum = m_values.m_83C[index];
    for (int i = 0; i < 6; ++i)
    {
        ISLAND_FORT_DATA * p = (ISLAND_FORT_DATA *)m_links.m_A40[i];
        if (p)
            sum += p->m_values.m_83C[index];
    }
    int result = (int)sum - (int)m_values.m_860;
    if (result < 0)
        return 0;
    return (dword)result;
}
