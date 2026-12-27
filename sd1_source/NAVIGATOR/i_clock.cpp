#include <windows.h>
#include "engine_views.h"
#include <string.h>
#include "NAVIGATOR.h"

int g_babaTopTexture = 0;
int g_babaBottomTexture = 0;
KEY_TABLE *g_keyTable = 0;
int g_fantomId = 0;
NAV_COMBAT_SHIPS g_combatShips;

int NAVIGATOR_SHIP_DATA::GetItemCount(const char *name)
{
    if (m_itemNames)
    {
        int i = 0;
        for (int offset = 0; offset < 4096; offset += 32, ++i)
        {
            if (!(m_itemNames + offset))
                return 0;
            if (!_strcmpi(name, m_itemNames + offset))
            {
                if (i < 0 || i >= 128)
                    return 0;
                return m_itemCounts[i];
            }
        }
    }
    return 0;
}

int NAVIGATOR_SHIP_DATA::GetSkill(int index)
{
    if (index == 9)
        return m_penalty;
    if (index < 0 || index >= 9)
        return 1;
    int total = m_skills[index];
    for (int i = 0; i < 6; ++i)
    {
        if (m_officers[i])
            total += m_officers[i]->m_stats[index];
    }
    int result = total - m_penalty;
    if (result < 0)
        result = 0;
    return result;
}

NAV_CLOCK::NAV_CLOCK()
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
    m_unk_1C[3] = 1;
    m_unk_1C[4] = 1;
    m_unk_04[5] = 0xFFFFFFFF;
    m_unk_50 = 0xFFFFFFFF;
    m_unk_1C[2] = 0;
    m_unk_1C[5] = 0;
    m_unk_54 = 0;
    m_unk_58 = 0;
}

NAV_CLOCK_MANAGER::NAV_CLOCK_MANAGER()
{
    memset(&m_clockState, 0, sizeof(m_clockState));
    memset(unk_4D4, 0, sizeof(unk_4D4));
    memset(unk_4B0, 0, sizeof(unk_4B0));
    memset(unk_7EC, 0, sizeof(unk_7EC));
    memset(unk_83C, 0, sizeof(unk_83C));
    unk_A58 = 0;
    unk_A5C = 0;
    memset(unk_12C, 0, sizeof(unk_12C));
    memset(unk_8C, 0, sizeof(unk_8C));
    unk_128 = 0;
    unk_88 = 0;
    memset(&unk_A3C, 0, sizeof(unk_A3C));
    unk_84 = 3000;
    m_clockState.m_state = 1;
    unk_A3C.value = -1;
}

NAV_CLOCK_MANAGER g_clockManager;
