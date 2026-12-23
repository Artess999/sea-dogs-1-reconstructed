#include <windows.h>
#include <string.h>
#include "ISLAND.h"

ISLAND_FORT_TIME::ISLAND_FORT_TIME()
{
    memset(unk_34, 0, sizeof(unk_34));
    memset(unk_04, 0, sizeof(unk_04));
    memset(unk_1C, 0, sizeof(unk_1C));

    unk_04[0] = 60000;
    unk_1C[1] = 1;
    unk_1C[3] = 1;
    unk_1C[4] = 1;
    unk_1C[0] = 0;
    unk_1C[2] = 0;
    unk_1C[5] = 0;
    unk_54 = 0;
    unk_58 = 0;
    unk_4C = 1.0f;
    unk_04[1] = 60;
    unk_04[2] = 24;
    unk_04[3] = 31;
    unk_04[4] = 12;
    unk_04[5] = (dword)-1;
    unk_50 = (dword)-1;
}

ISLAND_FORT_DATA::ISLAND_FORT_DATA()
{
    memset(&m_region, 0, sizeof(m_region));
    memset(&m_state, 0, sizeof(m_state));
    memset(unk_4B0, 0, sizeof(unk_4B0));
    memset(&m_extraState, 0, sizeof(m_extraState));
    memset(&m_stats, 0, sizeof(m_stats));
    unk_A58 = 0;
    unk_A5C = 0;
    memset(unk_12C, 0, sizeof(unk_12C));
    memset(&m_ptrs, 0, sizeof(m_ptrs));
    unk_128 = 0;
    unk_88 = 0;
    memset(&m_links, 0, sizeof(m_links));
    unk_84 = 3000;
    m_region.unk_1CC = 1;
    m_links.unk_A3C = (dword)-1;
}

dword ISLAND_FORT_DATA::GetSkill(int index)
{
    if (index == 9)
        return m_stats.m_penalty;
    if (index < 0 || index >= 9)
        return 1;

    dword sum = m_stats.m_skills[index];
    for (int i = 0; i < 6; ++i)
    {
        ISLAND_FORT_DATA *linkedFort = (ISLAND_FORT_DATA *)m_links.m_linkedForts[i];
        if (linkedFort)
            sum += linkedFort->m_stats.m_skills[index];
    }
    int result = (int)sum - (int)m_stats.m_penalty;
    if (result < 0)
        result = 0;
    return (dword)result;
}
