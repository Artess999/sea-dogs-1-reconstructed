#include <windows.h>
#include <string.h>
#include "tacticlogic.h"

TACTIC_SHIP_TIME::TACTIC_SHIP_TIME()
{
    memset(unk_34, 0, sizeof(unk_34));
    memset(m_units, 0, sizeof(m_units));
    memset(m_calendarState, 0, sizeof(m_calendarState));

    m_units[0] = 60000;
    m_calendarState[1] = 1;
    m_calendarState[3] = 1;
    m_calendarState[4] = 1;
    m_calendarState[0] = 0;
    m_calendarState[2] = 0;
    m_calendarState[5] = 0;
    unk_54 = 0;
    unk_58 = 0;
    unk_4C = 1.0f;
    m_units[1] = 60;
    m_units[2] = 24;
    m_units[3] = 31;
    m_units[4] = 12;
    m_units[5] = (dword)-1;
    unk_50 = (dword)-1;
}

TACTIC_SHIP::TACTIC_SHIP()
{
    memset(&m_body, 0, sizeof(m_body));
    memset(&m_state, 0, sizeof(m_state));
    memset(unk_4B0, 0, sizeof(unk_4B0));
    memset(unk_7EC, 0, sizeof(unk_7EC));
    memset(unk_83C, 0, sizeof(unk_83C));
    m_goods = 0;
    m_items = 0;
    memset(m_links, 0, sizeof(m_links));
    memset(unk_08C, 0, sizeof(unk_08C));
    m_previousOwner = 0;
    unk_088 = 0;
    memset(&m_tail, 0, sizeof(m_tail));
    unk_084 = 3000;
    m_body.m_classRating = 1;
    m_tail.unk_A3C = (dword)-1;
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
        while (1)
        {
            if (*oldSlot == other)
                break;
            ++oldIndex;
            ++oldSlot;
            if (oldIndex >= 8)
            {
                other->m_previousOwner = (dword)m_links[0];
                return 0;
            }
        }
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
    other->m_previousOwner = (dword)m_links[0];
    return 0;
}
