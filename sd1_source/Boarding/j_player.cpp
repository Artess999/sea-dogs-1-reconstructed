#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Boarding.h"

int PLAYER::XpForLevel(int level)
{
    int step = 3000;
    int i = 0;
    if (level > 0)
    {
        int total = level;
        do
        {
            if (i == 0)
            {
                total = 0;
            }
            else if (i == 1)
            {
                total = 3000;
            }
            else
            {
                step = (int)(step * 1.92f);
                total += step;
            }
            ++i;
        } while (i < level);
        return total;
    }
    return level;
}

int PLAYER::CalcLevel(int xp)
{
    int remaining = xp;
    int level = 1;
    int step = 3000;
    while (true)
    {
        remaining -= step;
        step = (int)(step * 1.92f);
        if (remaining <= 0)
            break;
        ++level;
    }
    return level;
}

int PLAYER::UpdateExperience(int delta)
{
    PLAYER *player = this;
    int xpAmount = delta;
    int blockLevel;
    for (;;)
    {
        player->m_profile.m_experience += xpAmount;
        int level = player->CalcLevel(player->m_profile.m_experience);
        int levelDiff = level - player->m_profile.m_rankNum;
        if (level > player->m_profile.m_rankNum)
        {
            player->m_profile.m_rankNum = level;
            player->m_levelUpPending = 1;
            player->m_nextRank = player->XpForLevel(level + 1);
            if (player->m_block.m_flags & 4)
                player->m_profile.m_freeSkillPoints += levelDiff * 5;
            else if (player->m_block.m_flags & 8)
                player->m_profile.m_freeSkillPoints += levelDiff * 4;
            else
                player->m_profile.m_freeSkillPoints += levelDiff * 3;
        }
        player->m_block.m_level = (player->m_profile.m_rankNum - 1) / -2 - player->m_ship.m_shipClass + 6;
        blockLevel = player->m_block.m_level;
        if (blockLevel < 0)
            player->m_block.m_level = 0;
        if (player->m_profile.m_isPlayer == PLAYER_KIND_HUMAN)
            break;
        player = player->m_parent;
        if (!player)
            break;
        xpAmount /= 2;
    }
    return blockLevel;
}
