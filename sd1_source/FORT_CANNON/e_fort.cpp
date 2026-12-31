#include <windows.h>
#include <string.h>
#include "FORT_CANNON.h"

int PLAYER::GetSkill(int skillIndex)
{
    if (skillIndex == 9)
        return m_block.m_level;
    if (skillIndex < 0 || skillIndex >= 9)
        return 1;

    dword sum = m_block.m_stats[skillIndex];
    for (int linkedIndex = 0; linkedIndex < (int)(sizeof(m_slotBlock.m_slots) / sizeof(m_slotBlock.m_slots[0]));
         ++linkedIndex)
    {
        PLAYER *linkedFort = m_slotBlock.m_slots[linkedIndex];
        if (linkedFort)
            sum += linkedFort->m_block.m_stats[skillIndex];
    }
    int skillValue = (int)sum - m_block.m_level;
    if (skillValue < 0)
        skillValue = 0;
    return skillValue;
}

int PLAYER::UpdateExperience(int amount)
{
    int blockLevel = 0;
    PLAYER *current = this;
    int thresholdTotal;
    int thresholdStep;
    for (;;)
    {
        current->m_profile.m_experience += amount;
        int remaining = current->m_profile.m_experience;
        int level = 1;
        int threshold = 3000;
        do
        {
            remaining -= threshold;
            threshold = (int)((float)threshold * 1.92f);
            if (remaining > 0)
                ++level;
            else
                break;
        } while (1);

        int gained = level - current->m_profile.m_rankNum;
        if (level > current->m_profile.m_rankNum)
        {
            current->m_profile.m_rankNum = level;
            current->m_levelUpPending = 1;
            thresholdStep = 3000;
            for (int thresholdIndex = 0; thresholdIndex < level + 1; ++thresholdIndex)
            {
                if (thresholdIndex == 0)
                {
                    thresholdTotal = 0;
                }
                else if (thresholdIndex == 1)
                {
                    thresholdTotal = 3000;
                }
                else
                {
                    thresholdStep = (int)((float)thresholdStep * 1.92f);
                    thresholdTotal += thresholdStep;
                }
            }
            current->m_nextRank = thresholdTotal;
            dword bonusFlags = current->m_block.m_flags;
            if (bonusFlags & 4)
                current->m_profile.m_freeSkillPoints += 5 * gained;
            else if (bonusFlags & 8)
                current->m_profile.m_freeSkillPoints += 4 * gained;
            else
                current->m_profile.m_freeSkillPoints += 3 * gained;
        }

        blockLevel = 6 - (current->m_profile.m_rankNum - 1) / 2 - current->m_ship.m_shipClass;
        current->m_block.m_level = blockLevel;
        if (blockLevel < 0)
            current->m_block.m_level = 0;
        if (current->m_profile.m_isPlayer == PLAYER_KIND_HUMAN)
            return blockLevel;
        current = current->m_parent;
        if (!current)
            return blockLevel;
        amount /= 2;
    }
}
