#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "STATUS.h"

// 0x10002970
int STATUS_PLAYER::AdvanceTime(int delta)
{
    STATUS_PLAYER *cur = this;
    for (;;)
    {
        int accumulatedTime = delta + cur->m_timeAccum;
        cur->m_timeAccum = accumulatedTime;
        int remainingTime = accumulatedTime;
        int newMonthCount = 1;
        int threshold = 3000;
        for (;;)
        {
            remainingTime -= threshold;
            threshold = (int)((float)threshold * 1.92f);
            if (remainingTime <= 0)
                break;
            ++newMonthCount;
        }
        int oldMonthCount = cur->m_monthCount;
        int monthDelta = newMonthCount - oldMonthCount;
        if (newMonthCount > oldMonthCount)
        {
            cur->m_monthCount = newMonthCount;
            int step = 0;
            int stepLimit = newMonthCount + 1;
            cur->m_timeUpdated = 1;
            int stepThreshold = 3000;
            int newTime = 0;
            if (stepLimit > 0)
            {
                do
                {
                    if (step)
                    {
                        if (step == 1)
                            newTime = 3000;
                        else
                        {
                            stepThreshold = (int)((float)stepThreshold * 1.92f);
                            newTime += stepThreshold;
                        }
                    }
                    else
                    {
                        newTime = 0;
                    }
                    ++step;
                } while (step < stepLimit);
            }
            int blockFlags = cur->m_blockFlags;
            cur->m_time = newTime;
            if (blockFlags & 4)
            {
                cur->m_freeSkillPoints = 5 * monthDelta + cur->m_freeSkillPoints;
            }
            else
            {
                if (blockFlags & 8)
                {
                    cur->m_freeSkillPoints += 4 * monthDelta;
                }
                else
                {
                    cur->m_freeSkillPoints = 3 * monthDelta + cur->m_freeSkillPoints;
                }
            }
        }
        int half = (cur->m_monthCount - 1) / 2;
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
    for (int i = 0; i < 6; ++i)
    {
        if (m_slots[i] == officer)
        {
            m_slots[i] = 0;
            return 0;
        }
    }
    return -1;
}
