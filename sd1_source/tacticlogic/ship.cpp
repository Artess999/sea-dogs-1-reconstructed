#include <windows.h>
#include <string.h>
#include "tacticlogic.h"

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

PLAYER::PLAYER()
{
    memset(&m_profile, 0, sizeof(m_profile));
    memset(&m_ship, 0, 0x2F0);
    memset(&m_shipSkills, 0, sizeof(m_shipSkills));
    memset(&m_rig, 0, sizeof(m_rig));
    memset(&m_block, 0, sizeof(m_block));
    m_goodsNames = 0;
    m_itemNames = 0;
    memset(m_children, 0, sizeof(m_children));
    memset(&m_pointers, 0, sizeof(m_pointers));
    m_parent = 0;
    m_levelUpPending = 0;
    memset(&m_slot, 0, sizeof(m_slot) + sizeof(m_slots));
    m_nextRank = 3000;
    m_profile.m_rankNum = 1;
    m_slot = -1;
}

void PLAYER::SetTables(void *goods, void *items)
{
    m_goodsNames = (char *)goods;
    m_itemNames = (char *)items;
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
        if (linkIndex >= 8)
            return 2;
    }
    PLAYER *previousOwner = other->m_parent;
    m_children[linkIndex] = other;
    if (previousOwner)
    {
        int oldIndex = 1;
        PLAYER **oldSlot = &previousOwner->m_children[1];
        while (oldIndex < 8)
        {
            if (*oldSlot == other)
                goto found;
            ++oldIndex;
            ++oldSlot;
        }
        goto done;
found:
        if (oldIndex < 7)
        {
            PLAYER **shiftSlot = &previousOwner->m_children[oldIndex];
            int remaining = 7 - oldIndex;
            do
            {
                *shiftSlot = shiftSlot[1];
                ++shiftSlot;
                --remaining;
            } while (remaining);
        }
        previousOwner->m_children[7] = 0;
    }
    else
    {
        goto done;
    }
done:
    other->m_parent = m_children[0];
    return 0;
}
