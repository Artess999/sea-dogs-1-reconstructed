#include <windows.h>
#include <string.h>
#include "tacticlogic.h"

GAME_DATE::GAME_DATE()
{
    memset(&m_time, 0, sizeof(m_time));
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
    m_resets[2] = 0;
    m_resets[3] = 1;
    m_resets[4] = 1;
    m_resets[5] = 0;
    m_divisors[5] = -1;
    m_watchUnit = -1;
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

void PLAYER::SetTables(void *goods, void *items)
{
    m_goodsNames = (char (*)[PLAYER_GOODS_NAME_CAPACITY])goods;
    m_itemNames = (char (*)[PLAYER_GOODS_NAME_CAPACITY])items;
}

int PLAYER::AddLink(PLAYER *other)
{
    if (!other)
        return 3;

    int linkIndex = 1;
    PLAYER **linkSlot = &m_children[1];
    while (1)
    {
        if (!*linkSlot)
            break;
        ++linkIndex;
        ++linkSlot;
        if (linkIndex >= PLAYER_CHILD_CAPACITY)
            return 2;
    }
    PLAYER *previousOwner = other->m_parent;
    m_children[linkIndex] = other;
    if (previousOwner)
    {
        int oldIndex = 1;
        PLAYER **oldSlot = &previousOwner->m_children[1];
        while (oldIndex < PLAYER_CHILD_CAPACITY)
        {
            if (*oldSlot == other)
                goto found;
            ++oldIndex;
            ++oldSlot;
        }
        goto done;
found:
        if (oldIndex < PLAYER_CHILD_CAPACITY - 1)
        {
            PLAYER **shiftSlot = &previousOwner->m_children[oldIndex];
            int remaining = PLAYER_CHILD_CAPACITY - 1 - oldIndex;
            do
            {
                *shiftSlot = shiftSlot[1];
                ++shiftSlot;
                --remaining;
            } while (remaining);
        }
        previousOwner->m_children[PLAYER_CHILD_CAPACITY - 1] = 0;
    }
    else
    {
        goto done;
    }
done:
    other->m_parent = m_children[0];
    return 0;
}
