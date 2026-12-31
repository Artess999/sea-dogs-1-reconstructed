#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "STATUS.h"

int PLAYER::UpdateExperience(int delta)
{
    PLAYER *cur = this;
    for (;;)
    {
        cur->m_profile.m_experience += delta;
        int remainingXp = cur->m_profile.m_experience;
        int newRankNum = 1;
        int threshold = 3000;
        while (1)
        {
            remainingXp -= threshold;
            threshold = (int)((float)threshold * g_rankThresholdScale);
            if (remainingXp <= 0)
                break;
            ++newRankNum;
        }
        int oldRankNum = cur->m_profile.m_rankNum;
        int rankDelta = newRankNum - oldRankNum;
        if (newRankNum > oldRankNum)
        {
            cur->m_profile.m_rankNum = newRankNum;
            int step = 0;
            ++newRankNum;
            cur->m_levelUpPending = 1;
            int stepThreshold = 3000;
            int newNextRank;
            while (step < newRankNum)
            {
                if (step == 0)
                    newNextRank = 0;
                else if (step == 1)
                    newNextRank = 3000;
                else
                {
                    stepThreshold = (int)((float)stepThreshold * g_rankThresholdScale);
                    newNextRank += stepThreshold;
                }
                ++step;
            }
            int blockFlags = cur->m_block.m_flags;
            cur->m_nextRank = newNextRank;
            if (blockFlags & 4)
                cur->m_profile.m_freeSkillPoints += 5 * rankDelta;
            else if (blockFlags & 8)
                cur->m_profile.m_freeSkillPoints += 4 * rankDelta;
            else
                cur->m_profile.m_freeSkillPoints += 3 * rankDelta;
        }
        unsigned int blockLevel = 6 - (cur->m_profile.m_rankNum - 1) / 2 - cur->m_ship.m_shipClass;
        cur->m_block.m_level = blockLevel;
        if (cur->m_block.m_level < 0)
            cur->m_block.m_level = 0;
        if (cur->m_profile.m_isPlayer == PLAYER_KIND_HUMAN)
            return blockLevel;
        cur = cur->m_parent;
        if (!cur)
            return blockLevel;
        delta /= 2;
    }
}

int PLAYER::FireSlot(PLAYER *officer)
{
    if (!officer)
        return 3;
    int slot = -1;
    for (int i = 0; i < (int)(sizeof(m_slotBlock.m_slots) / sizeof(m_slotBlock.m_slots[0])); ++i)
    {
        if (m_slotBlock.m_slots[i] == officer)
        {
            slot = i;
            break;
        }
    }
    if (slot < 0)
        return -1;
    m_slotBlock.m_slots[slot] = 0;
    return 0;
}
