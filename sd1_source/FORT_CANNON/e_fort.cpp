#include <windows.h>
#include <string.h>
#include "FORT_CANNON.h"

int FORT_CANNON_DATA::GetSkill(int index)
{
    if (index == 9)
        return m_penalty;
    if (index < 0 || index >= 9)
        return 1;

    dword sum = m_skills[index];
    for (int linkedIndex = 0; linkedIndex < 6; ++linkedIndex)
    {
        FORT_CANNON_DATA *linkedFort = m_linkedForts[linkedIndex];
        if (linkedFort)
            sum += linkedFort->m_skills[index];
    }
    int result = (int)sum - m_penalty;
    if (result < 0)
        result = 0;
    return result;
}

int FORT_CANNON_DATA::UpdateExperience(int amount)
{
    int result = 0;
    FORT_CANNON_DATA *current = this;
    int thresholdTotal;
    int thresholdStep;
    for (;;)
    {
        current->m_accumulatedValue += amount;
        int remaining = current->m_accumulatedValue;
        int level = 1;
        int threshold = 3000;
        do
        {
            remaining -= threshold;
            threshold = (int)((float)threshold * 1.92f);
        } while (remaining > 0 && ++level);

        int gained = level - current->m_level;
        if (level > current->m_level)
        {
            current->m_level = level;
            current->m_levelChanged = 1;
            thresholdTotal = 0;
            thresholdStep = 3000;
            for (int thresholdIndex = 0; thresholdIndex < level + 1; ++thresholdIndex)
            {
                if (thresholdIndex == 0)
                {
                    thresholdTotal = 0;
                }
                else if (thresholdIndex == 1)
                {
                    thresholdStep = 3000;
                    thresholdTotal = thresholdStep;
                }
                else
                {
                    thresholdStep = (int)((float)thresholdStep * 1.92f);
                    thresholdTotal += thresholdStep;
                }
            }
            current->m_levelThreshold = thresholdTotal;
            dword bonusFlags = current->m_bonusFlags;
            if (bonusFlags & 4)
                current->m_bonus += 5 * gained;
            else if (bonusFlags & 8)
                current->m_bonus += 4 * gained;
            else
                current->m_bonus += 3 * gained;
        }

        result = 6 - (current->m_level - 1) / 2 - current->m_extraPenalty;
        current->m_penalty = result;
        if (result < 0)
            current->m_penalty = 0;
        if (current->m_fortKind == 1)
            return result;
        current = current->m_linkedFort;
        if (!current)
            return result;
        amount /= 2;
    }
}
