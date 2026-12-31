#include "shipyard.h"

int PLAYER::FleetRemove(PLAYER *other)
{
    for (int index = 1; index < (int)(PLAYER_CHILD_CAPACITY); ++index)
    {
        if (m_children[index] == other)
        {
            if (index < PLAYER_CHILD_CAPACITY - 1)
            {
                PLAYER **dst = &m_children[index];
                int count = PLAYER_CHILD_CAPACITY - 1 - index;
                do
                {
                    *dst = dst[1];
                    ++dst;
                    --count;
                } while (count);
            }
            m_children[PLAYER_CHILD_CAPACITY - 1] = 0;
            return 0;
        }
    }
    return 1;
}

int PLAYER::UpdateExperience(int amount)
{
    PLAYER *ship = this;
    int blockLevel = 0;
    for (;;)
    {
        ship->m_profile.m_experience += amount;
        int remainingXp = ship->m_profile.m_experience;
        int rankNum = 1;
        int threshold = 3000;
        while (1)
        {
            remainingXp -= threshold;
            threshold = static_cast<int>(threshold * 1.92f);
            if (remainingXp <= 0)
                break;
            ++rankNum;
        }

        int previousRankNum = ship->m_profile.m_rankNum;
        int rankGain = rankNum - previousRankNum;
        if (rankNum > previousRankNum)
        {
            ship->m_profile.m_rankNum = rankNum;
            int i = 0;
            int count = rankNum + 1;
            ship->m_levelUpPending = 1;
            int stepThreshold = 3000;
            int nextRankXp;
            if (count > 0)
            {
                do
                {
                    if (i == 0)
                    {
                        nextRankXp = 0;
                    }
                    else if (i == 1)
                    {
                        nextRankXp = 3000;
                    }
                    else
                    {
                        stepThreshold = static_cast<int>(stepThreshold * 1.92f);
                        nextRankXp += stepThreshold;
                    }
                    ++i;
                } while (i < count);
            }
            int flags = ship->m_block.m_flags;
            ship->m_nextRank = nextRankXp;

            if (flags & 4)
            {
                ship->m_profile.m_freeSkillPoints += 5 * rankGain;
            }
            else if (flags & 8)
            {
                ship->m_profile.m_freeSkillPoints += 4 * rankGain;
            }
            else
            {
                ship->m_profile.m_freeSkillPoints += 3 * rankGain;
            }
        }

        blockLevel = 6 - (ship->m_profile.m_rankNum - 1) / 2 - ship->m_ship.m_shipClass;
        ship->m_block.m_level = blockLevel;
        if (blockLevel < 0)
            ship->m_block.m_level = 0;
        if (ship->m_profile.m_isPlayer == PLAYER_KIND_HUMAN)
            return blockLevel;

        ship = ship->m_parent;
        if (!ship)
            return blockLevel;
        amount /= 2;
    }
}

int PLAYER::FleetAssign(PLAYER *other)
{
    if (!other)
        return 3;

    int index = other->m_slotBlock.m_slot;
    if (index < 0 || index >= PLAYER_SLOT_CAPACITY)
        return -1;

    PLAYER *old = m_slotBlock.m_slots[index];
    if (old)
    {
        int found = -1;
        for (int i = 0; i < (int)(PLAYER_SLOT_CAPACITY); ++i)
        {
            if (m_slotBlock.m_slots[i] == old)
            {
                found = i;
                break;
            }
        }
        if (found >= 0)
            m_slotBlock.m_slots[found] = 0;
    }

    m_slotBlock.m_slots[index] = other;
    other->m_profile.m_location.m_type = PLAYER_LOCATION_TYPE_VOID;
    return 0;
}

int PLAYER::GetSkill(int skillIndex)
{
    if (skillIndex == 9)
        return m_block.m_level;

    int skillValue;
    if (skillIndex < 0 || skillIndex >= PLAYER_STATS_COUNT)
        skillValue = 1;
    else
    {
        skillValue = m_block.m_stats[skillIndex];
        for (int i = 0; i < (int)(PLAYER_SLOT_CAPACITY); ++i)
        {
            if (m_slotBlock.m_slots[i])
                skillValue += m_slotBlock.m_slots[i]->m_block.m_stats[skillIndex];
        }
        skillValue -= m_block.m_level;
        if (skillValue < 0)
            return 0;
    }
    return skillValue;
}
