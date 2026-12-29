#include <windows.h>
#include "engine_views.h"
#include <string.h>
#include "NAVIGATOR.h"

int g_babaTopTexture = 0;
int g_babaBottomTexture = 0;
KEY_TABLE *g_keyTable = 0;
int g_fantomId = 0;
NAV_COMBAT_SHIPS g_combatShips;

int PLAYER::GetItemCount(const char *name)
{
    if (m_goodsNames)
    {
        int i = 0;
        for (int offset = 0; offset < 4096; offset += 32, ++i)
        {
            if (!(m_goodsNames + offset))
                return 0;
            if (!_strcmpi(name, m_goodsNames + offset))
            {
                if (i < 0 || i >= 128)
                    return 0;
                return m_ship.m_goods[i];
            }
        }
    }
    return 0;
}

int PLAYER::GetSkill(int index)
{
    if (index == 9)
        return m_block.m_level;
    if (index < 0 || index >= 9)
        return 1;
    int total = m_block.m_stats[index];
    for (int i = 0; i < 6; ++i)
    {
        if (m_slots[i])
            total += m_slots[i]->m_block.m_stats[index];
    }
    int result = total - m_block.m_level;
    if (result < 0)
        result = 0;
    return result;
}

GAME_DATE::GAME_DATE()
{
    memset(&m_milliseconds, 0, 0x18);
    memset(m_divisors, 0, sizeof(m_divisors));
    memset(m_resets, 0, sizeof(m_resets));
    m_divisors[0] = 60000;
    m_rate = 1.0f;
    m_divisors[1] = 60;
    m_divisors[2] = 24;
    m_divisors[3] = 31;
    m_divisors[4] = 12;
    m_resets[0] = 0;
    m_resets[1] = 1;
    m_resets[3] = 1;
    m_resets[4] = 1;
    m_divisors[5] = -1;
    m_watchUnit = -1;
    m_resets[2] = 0;
    m_resets[5] = 0;
    m_rolloverFlag = 0;
    m_waitForSavedDate = 0;
}

PLAYER::PLAYER()
{
    memset(&m_profile, 0, sizeof(m_profile));
    memset(&m_ship, 0, sizeof(m_ship));
    memset(&m_shipSkills, 0, sizeof(m_shipSkills));
    memset(&m_rig, 0, sizeof(m_rig));
    memset(&m_block, 0, sizeof(m_block));
    m_goodsNames = 0;
    m_itemNames = 0;
    memset(m_children, 0, sizeof(m_children));
    memset(&m_pointers, 0, sizeof(m_pointers));
    m_parent = 0;
    m_levelUpPending = 0;
    memset(&m_slotBlock, 0, sizeof(m_slotBlock));
    m_nextRank = 3000;
    m_profile.m_rankNum = 1;
    m_slotBlock.m_slot = -1;
}

PLAYER g_clockManager;
