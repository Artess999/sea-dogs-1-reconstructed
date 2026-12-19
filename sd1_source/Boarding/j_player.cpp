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
        p->m_1D0 += amount;
        int level = p->CalcLevel(p->m_1D0);
        int diff = level - p->m_1CC;
        if (level > p->m_1CC)
        {
            p->m_1CC = level;
            p->m_88 = 1;
            p->m_84 = p->XpForLevel(level + 1);
            if (p->m_864 & 4)
                p->m_3E0 += diff * 5;
            else if (p->m_864 & 8)
                p->m_3E0 += diff * 4;
            else
                p->m_3E0 += diff * 3;
        }
        result = (p->m_1CC - 1) / -2 - p->m_7C0 + 6;
        p->m_860 = result;
        if (result < 0)
            p->m_860 = 0;
        if (p->m_1C4 == 1)
            break;
        p = p->m_128;
        if (!p)
            break;
        amount /= 2;
    }
    return result;
}
