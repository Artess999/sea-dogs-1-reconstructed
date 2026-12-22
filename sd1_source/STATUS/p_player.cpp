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
        int accumulatedXp = delta + cur->m_experience;
        cur->m_experience = accumulatedXp;
        int remainingXp = accumulatedXp;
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
            int stepLimit = newRankNum + 1;
            cur->m_levelUpPending = 1;
            int stepThreshold = 3000;
            int newNextRank = 0;
            if (stepLimit > 0)
            {
                do
                {
                    if (step)
                    {
                        if (step == 1)
                            newNextRank = 3000;
                        else
                        {
                            stepThreshold = (int)((float)stepThreshold * g_rankThresholdScale);
                            newNextRank += stepThreshold;
                        }
                    }
                    else
                    {
                        newNextRank = 0;
                    }
                    ++step;
                } while (step < stepLimit);
            }
            int blockFlags = cur->m_blockFlags;
            cur->m_nextRank = newNextRank;
            if (blockFlags & 4)
            {
                cur->m_freeSkillPoints = 5 * rankDelta + cur->m_freeSkillPoints;
            }
            else
            {
                if (blockFlags & 8)
                {
                    cur->m_freeSkillPoints += 4 * rankDelta;
                }
                else
                {
                    cur->m_freeSkillPoints = 3 * rankDelta + cur->m_freeSkillPoints;
                }
            }
        }
        int half = (cur->m_rankNum - 1) / 2;
        int result = 6 - half - cur->unk_7C0;
        cur->m_level = result;
        if (result < 0)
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
