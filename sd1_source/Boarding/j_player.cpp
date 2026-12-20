#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Boarding.h"

int PLAYER::XpForLevel(int level)
{
    if (level <= 0)
        return level;
    int step = 3000;
    int total = 0;
    int i = 0;
    do
    {
        if (i == 0)
            total = 0;
        else if (i == 1)
            total = 3000;
        else
        {
            step = (int)(step * 1.92f);
            total += step;
        }
        ++i;
    } while (i < level);
    return total;
}

int PLAYER::CalcLevel(int xp)
{
    int remaining = xp;
    int step = 3000;
    int level = 1;
    for (;;)
    {
        int cur = step;
        remaining -= cur;
        step = (int)(cur * 1.92f);
        if (remaining <= 0)
            break;
        ++level;
    }
    return level;
}

int PLAYER::UpdateExperience(int delta)
{
    PLAYER * p = this;
    int amount = delta;
    int result;
    for (;;)
    {
        p->m_profile.m_timeAccum += amount;
        int level = p->CalcLevel(p->m_profile.m_timeAccum);
        int diff = level - p->m_profile.m_monthCount;
        if (level > p->m_profile.m_monthCount)
        {
            p->m_profile.m_monthCount = level;
            p->m_flag = 1;
            p->m_time = p->XpForLevel(level + 1);
            if (p->m_block.m_flags & 4)
                p->m_profile.m_reputation += diff * 5;
            else if (p->m_block.m_flags & 8)
                p->m_profile.m_reputation += diff * 4;
            else
                p->m_profile.m_reputation += diff * 3;
        }
        result = (p->m_profile.m_monthCount - 1) / -2 - p->m_ship.m_field_7C0 + 6;
        p->m_block.m_level = result;
        if (result < 0)
            p->m_block.m_level = 0;
        if (p->m_profile.m_isPlayer == 1)
            break;
        p = p->m_parent;
        if (!p)
            break;
        amount /= 2;
    }
    return result;
}
