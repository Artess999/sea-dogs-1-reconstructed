#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "STATUS.h"

// 0x10002970
int STATUS_PLAYER::UpdateExperience(int delta)
{
    STATUS_PLAYER *cur = this;
    for (;;)
    {
        cur->m_experience += delta;
        int remainingXp = cur->m_experience;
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
        int oldRankNum = cur->m_rankNum;
        int rankDelta = newRankNum - oldRankNum;
        if (newRankNum > oldRankNum)
        {
            cur->m_rankNum = newRankNum;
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
            int blockFlags = cur->m_blockFlags;
            cur->m_nextRank = newNextRank;
            if (blockFlags & 4)
                cur->m_freeSkillPoints += 5 * rankDelta;
            else if (blockFlags & 8)
                cur->m_freeSkillPoints += 4 * rankDelta;
            else
                cur->m_freeSkillPoints += 3 * rankDelta;
        }
        unsigned int result = 6 - (cur->m_rankNum - 1) / 2 - cur->unk_7C0;
        cur->m_level = result;
        if (cur->m_level < 0)
            cur->m_level = 0;
        if (cur->m_isPlayer == 1)
            return result;
        cur = cur->m_parent;
        if (!cur)
            return result;
        delta /= 2;
    }
}

// 0x10002AD0
int STATUS_PLAYER::FireSlot(STATUS_PLAYER *officer)
{
    if (!officer)
        return 3;
    int slot = -1;
    for (int i = 0; i < 6; ++i)
    {
        if (m_slots[i] == officer)
        {
            slot = i;
            break;
        }
    }
    if (slot < 0)
        return -1;
    m_slots[slot] = 0;
    return 0;
}
