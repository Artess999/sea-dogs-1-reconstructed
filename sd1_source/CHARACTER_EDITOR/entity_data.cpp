#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "CHARACTER_EDITOR.h"

GAME_DATE::GAME_DATE()
{
    memset(&m_time, 0, sizeof(m_time));
    memset(m_divisors, 0, sizeof(m_divisors));
    memset(m_resets, 0, sizeof(m_resets));

    m_divisors[0] = 60000;
    m_resets[0] = 0;
    m_resets[1] = 1;
    m_resets[2] = 0;
    m_resets[3] = 1;
    m_resets[4] = 1;
    m_resets[5] = 0;
    m_rate = 1.0f;
    m_divisors[1] = 60;
    m_divisors[2] = 24;
    m_divisors[3] = 31;
    m_divisors[4] = 12;
    m_divisors[5] = -1;
    m_watchUnit = -1;
    m_rolloverFlag = 0;
    m_waitForSavedDate = 0;
}

PLAYER::PLAYER()
{
    memset(&m_profile, 0, sizeof(m_profile));
    memset(&m_ship, 0, sizeof(m_ship));
    memset(&m_shipSkills, 0, sizeof(m_shipSkills));
    memset(&m_rig, 0, sizeof(m_rig));
    memset(&m_block, 0, sizeof(m_block));
    m_goodsNames = 0;
    m_itemNames = 0;
    memset(m_children, 0, sizeof(m_children));
    memset(&m_pointers, 0, sizeof(m_pointers));
    m_parent = 0;
    m_levelUpPending = 0;
    memset(&m_slotBlock, 0, sizeof(m_slotBlock));
    m_nextRank = 3000;
    m_profile.m_rankNum = 1;
    m_slotBlock.m_slot = -1;
}

void *PLAYER::Serialize(int *size)
{
    return SerializeData(size);
}

int PLAYER::Deserialize(void *serializedData)
{
    return DeserializeData(serializedData);
}

int PLAYER::CalcExperience(int level)
{
    int nextExperience = 3000;
    int i = 0;
    if (level > 0)
    {
        int experience = level;
        do
        {
            if (i == 0)
            {
                experience = 0;
            }
            else if (i == 1)
            {
                experience = 3000;
            }
            else
            {
                nextExperience = (int)(nextExperience * 1.92f);
                experience += nextExperience;
            }
            ++i;
        } while (i < level);
        return experience;
    }
    return level;
}

void *PLAYER::SerializeData(int *size)
{
    if (!size)
        return 0;

    dword *cursor = (dword *)malloc(sizeof(PLAYER_RECORD));
    if (!cursor)
        return 0;

    void *record = cursor;
    *cursor++ = sizeof(PLAYER_RECORD);
    *cursor++ = m_state;
    *cursor++ = (dword)m_parent;
    memcpy(cursor, m_children, sizeof(m_children));
    AdvanceDwordCursor(cursor, sizeof(m_children));
    memcpy(cursor, m_unk_14C, sizeof(m_unk_14C));
    AdvanceDwordCursor(cursor, sizeof(m_unk_14C));
    memcpy(cursor, &m_tail, sizeof(m_tail));
    AdvanceDwordCursor(cursor, sizeof(m_tail));
    memcpy(cursor, &m_profile, sizeof(m_profile));
    AdvanceDwordCursor(cursor, sizeof(m_profile));
    memcpy(cursor, &m_shipSkills, sizeof(m_shipSkills));
    AdvanceDwordCursor(cursor, sizeof(m_shipSkills));
    memcpy(cursor, &m_ship, sizeof(m_ship));
    AdvanceDwordCursor(cursor, sizeof(m_ship));
    memcpy(cursor, m_borts, sizeof(m_borts));
    AdvanceDwordCursor(cursor, sizeof(m_borts));
    memcpy(cursor, &m_rig, sizeof(m_rig));
    AdvanceDwordCursor(cursor, sizeof(m_rig));
    memcpy(cursor, &m_date.m_time.m_milliseconds, sizeof(m_date.m_time));
    AdvanceDwordCursor(cursor, sizeof(m_date.m_time));
    memcpy(cursor, &m_block, sizeof(m_block));
    AdvanceDwordCursor(cursor, sizeof(m_block));
    memcpy(cursor, &m_slotBlock, sizeof(m_slotBlock));
    AdvanceDwordCursor(cursor, sizeof(m_slotBlock));
    *size = sizeof(PLAYER_RECORD);
    return record;
}

int PLAYER::DeserializeData(void *serializedData)
{
    if (!serializedData)
        return -1;

    dword *cursor = (dword *)serializedData;
    dword tag = *cursor++;
    if (tag != sizeof(PLAYER_RECORD))
        return -1;

    m_state = *cursor++;
    m_parent = (PLAYER *)*cursor++;
    memcpy(m_children, cursor, sizeof(m_children));
    AdvanceDwordCursor(cursor, sizeof(m_children));
    memcpy(m_unk_14C, cursor, sizeof(m_unk_14C));
    AdvanceDwordCursor(cursor, sizeof(m_unk_14C));
    memcpy(&m_tail, cursor, sizeof(m_tail));
    AdvanceDwordCursor(cursor, sizeof(m_tail));
    memcpy(&m_profile, cursor, sizeof(m_profile));
    AdvanceDwordCursor(cursor, sizeof(m_profile));
    memcpy(&m_shipSkills, cursor, sizeof(m_shipSkills));
    AdvanceDwordCursor(cursor, sizeof(m_shipSkills));
    memcpy(&m_ship, cursor, sizeof(m_ship));
    AdvanceDwordCursor(cursor, sizeof(m_ship));
    memcpy(m_borts, cursor, sizeof(m_borts));
    AdvanceDwordCursor(cursor, sizeof(m_borts));
    memcpy(&m_rig, cursor, sizeof(m_rig));
    AdvanceDwordCursor(cursor, sizeof(m_rig));
    memcpy(&m_date.m_time.m_milliseconds, cursor, sizeof(m_date.m_time));
    AdvanceDwordCursor(cursor, sizeof(m_date.m_time));
    memcpy(&m_block, cursor, sizeof(m_block));
    AdvanceDwordCursor(cursor, sizeof(m_block));
    memcpy(&m_slotBlock, cursor, sizeof(m_slotBlock));
    AdvanceDwordCursor(cursor, sizeof(m_slotBlock));

    int nextExperience = 3000;
    int experience = 3000;
    for (int i = 0; i < m_profile.m_rankNum + 1; ++i)
    {
        if (i == 0)
            experience = 0;
        else if (i == 1)
            experience = 3000;
        else
        {
            nextExperience = (int)(nextExperience * 1.92f);
            experience += nextExperience;
        }
    }
    m_nextRank = experience;
    return 0;
}
