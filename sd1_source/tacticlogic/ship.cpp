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

TACTIC_SHIP::TACTIC_SHIP()
{
    memset(&m_body, 0, sizeof(m_body));
    memset(&m_state, 0, 0x2F0);
    memset(unk_4B0, 0, sizeof(unk_4B0));
    memset(unk_7EC, 0, sizeof(unk_7EC));
    memset(unk_83C, 0, sizeof(unk_83C));
    m_goods = 0;
    m_items = 0;
    memset(m_links, 0, sizeof(m_links));
    memset(unk_08C, 0, sizeof(unk_08C));
    m_previousOwner = 0;
    unk_088 = 0;
    memset(&m_slot, 0, sizeof(m_slot) + sizeof(m_slots));
    unk_084 = 3000;
    m_body.m_rankNum = 1;
    m_slot = -1;
}

void TACTIC_SHIP::SetTables(void *goods, void *items)
{
    m_goods = goods;
    m_items = items;
}

int TACTIC_SHIP::AddLink(TACTIC_SHIP *other)
{
    if (!other)
        return 3;

    int linkIndex = 1;
    TACTIC_SHIP **linkSlot = &m_links[1];
    while (1)
    {
        if (!*linkSlot)
            break;
        ++linkIndex;
        ++linkSlot;
        if (linkIndex >= 8)
            return 2;
    }
    TACTIC_SHIP *previousOwner = (TACTIC_SHIP *)other->m_previousOwner;
    m_links[linkIndex] = other;
    if (previousOwner)
    {
        int oldIndex = 1;
        TACTIC_SHIP **oldSlot = &previousOwner->m_links[1];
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
            TACTIC_SHIP **shiftSlot = &previousOwner->m_links[oldIndex];
            int remaining = 7 - oldIndex;
            do
            {
                *shiftSlot = shiftSlot[1];
                ++shiftSlot;
                --remaining;
            } while (remaining);
        }
        previousOwner->m_links[7] = 0;
    }
    else
    {
        goto done;
    }
done:
    other->m_previousOwner = (dword)m_links[0];
    return 0;
}
