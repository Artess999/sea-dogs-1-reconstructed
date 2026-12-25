#include "shipyard.h"

// ---------------------------------------------------------------------------
// TWN_GAME_SHIP methods.
// ---------------------------------------------------------------------------

// 0x100021C0
int TWN_GAME_SHIP::FleetRemove(TWN_GAME_SHIP *other)
{
    for (int index = 1; index < 8; ++index)
    {
        if (fleet[index - 1] == other)
        {
            if (index < 7)
            {
                TWN_GAME_SHIP **dst = &fleet[index - 1];
                int count = 7 - index;
                do
                {
                    *dst = dst[1];
                    ++dst;
                    --count;
                } while (count);
            }
            fleet[6] = 0;
            return 0;
        }
    }
    return 1;
}

// 0x10002220
int TWN_GAME_SHIP::UpdateExperience(int amount)
{
    TWN_GAME_SHIP *ship = this;
    int result = 0;
    for (;;)
    {
        int accumulatedXp = ship->m_experience + amount;
        ship->m_experience = accumulatedXp;

        int remainingXp = accumulatedXp;
        int rankNum = 1;
        int threshold = 3000;
        int nextThreshold = 3000;
        for (;;)
        {
            remainingXp -= threshold;
            nextThreshold = static_cast<int>(nextThreshold * 1.92f);
            threshold = nextThreshold;
            if (remainingXp <= 0)
                break;
            ++rankNum;
        }

        int previousRankNum = ship->m_rankNum;
        int rankGain = rankNum - previousRankNum;
        if (rankNum > previousRankNum)
        {
            ship->m_rankNum = rankNum;
            int i = 0;
            int count = rankNum + 1;
            ship->m_levelUpPending = 1;
            int stepThreshold = 3000;
            int nextRankXp = 0;
            if (count > 0)
            {
                do
                {
                    if (i)
                    {
                        if (i == 1)
                        {
                            nextRankXp = 3000;
                        }
                        else
                        {
                            stepThreshold = static_cast<int>(stepThreshold * 1.92f);
                            nextRankXp += stepThreshold;
                        }
                    }
                    else
                    {
                        nextRankXp = 0;
                    }
                    ++i;
                } while (i < count);
            }
            ship->m_nextRank = nextRankXp;

            int flags = ship->m_blockFlags;
            if (flags & 4)
            {
                ship->m_freeSkillPoints += 5 * rankGain;
            }
            else if (flags & 8)
            {
                ship->m_freeSkillPoints += 4 * rankGain;
            }
            else
            {
                ship->m_freeSkillPoints += 3 * rankGain;
            }
        }

        result = 6 - (ship->m_rankNum - 1) / 2 - ship->m_shipClass;
        ship->m_level = result;
        if (result < 0)
            ship->m_level = 0;
        if (ship->m_isPlayer == 1)
            return result;

        ship = ship->m_parent;
        if (!ship)
            return result;
        amount /= 2;
    }
}

// 0x10002380
int TWN_GAME_SHIP::FleetAssign(TWN_GAME_SHIP *other)
{
    if (!other)
        return 3;

    int index = other->m_slot;
    if (index < 0 || index >= 6)
        return -1;

    TWN_GAME_SHIP *old = m_slots[index];
    if (old)
    {
        int found = -1;
        for (int i = 0; i < 6; ++i)
        {
            if (m_slots[i] == old)
            {
                found = i;
                break;
            }
        }
        if (found >= 0)
            m_slots[found] = 0;
    }

    m_slots[index] = other;
    other->m_locationType = 0;
    return 0;
}

// 0x10002400
int TWN_GAME_SHIP::GetSkill(int index)
{
    if (index == 9)
        return m_level;

    int result;
    if (index < 0 || index >= 9)
        result = 1;
    else
    {
        result = m_stats[index];
        for (int i = 0; i < 6; ++i)
        {
            if (m_slots[i])
                result += m_slots[i]->m_stats[index];
        }
        result -= m_level;
        if (result < 0)
            return 0;
    }
    return result;
}
