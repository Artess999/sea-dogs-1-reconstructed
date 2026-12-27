#include <windows.h>
#include <string.h>
#include "ISLAND.h"

GAME_DATE::GAME_DATE()
{
    memset(&m_unk_34, 0, 0x18);
    memset(m_unk_04, 0, sizeof(m_unk_04));
    memset(m_unk_1C, 0, sizeof(m_unk_1C));

    m_unk_04[0] = 60000;
    m_unk_4C = 1.0f;
    m_unk_04[1] = 60;
    m_unk_04[2] = 24;
    m_unk_04[3] = 31;
    m_unk_04[4] = 12;
    m_unk_1C[0] = 0;
    m_unk_1C[1] = 1;
    m_unk_1C[2] = 0;
    m_unk_1C[3] = 1;
    m_unk_1C[4] = 1;
    m_unk_1C[5] = 0;
    m_unk_04[5] = 0xFFFFFFFF;
    m_unk_50 = 0xFFFFFFFF;
    m_unk_54 = 0;
    m_unk_58 = 0;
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
    m_links.unk_A3C = 0xFFFFFFFF;
}

int ISLAND_FORT_DATA::GetSkill(int index)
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
    return result;
}
