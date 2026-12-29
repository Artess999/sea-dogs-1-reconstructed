#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "CHARACTER_EDITOR.h"

GAME_DATE::GAME_DATE()
{
    memset(&m_milliseconds, 0, 0x18);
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

int PLAYER::Deserialize(void *data)
{
    return DeserializeData(data);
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

    dword *cursor = (dword *)malloc(sizeof(PLAYER_SAVE));
    if (!cursor)
        return 0;

    void *record = cursor;
    *cursor++ = 0x950;
    *cursor++ = m_state;
    *cursor++ = (dword)m_parent;
    memcpy(cursor, m_children, sizeof(m_children));
    cursor += 8;
    memcpy(cursor, m_unk_14C, sizeof(m_unk_14C));
    cursor += 8;
    memcpy(cursor, m_unk_16C, sizeof(m_unk_16C));
    cursor += 3;
    memcpy(cursor, &m_profile, sizeof(m_profile));
    cursor += sizeof(m_profile) / sizeof(dword);
    memcpy(cursor, &m_shipSkills, sizeof(m_shipSkills));
    cursor += 9;
    memcpy(cursor, &m_ship, sizeof(m_ship));
    cursor += sizeof(m_ship) / sizeof(dword);
    memcpy(cursor, &m_shipExtras, sizeof(m_shipExtras));
    cursor += 10;
    memcpy(cursor, &m_rig, sizeof(m_rig));
    cursor += sizeof(m_rig) / sizeof(dword);
    memcpy(cursor, &m_date.m_milliseconds, 6 * sizeof(dword));
    cursor += 6;
    memcpy(cursor, &m_block, sizeof(m_block));
    cursor += sizeof(m_block) / sizeof(dword);
    memcpy(cursor, &m_slotBlock, sizeof(m_slotBlock));
    cursor += 7;
    *size = 0x950;
    return record;
}

int PLAYER::DeserializeData(void *data)
{
    if (!data)
        return -1;

    dword *cursor = (dword *)data;
    dword tag = *cursor++;
    if (tag != 0x950)
        return -1;

    m_state = *cursor++;
    m_parent = (PLAYER *)*cursor++;
    memcpy(m_children, cursor, sizeof(m_children));
    cursor += 8;
    memcpy(m_unk_14C, cursor, sizeof(m_unk_14C));
    cursor += 8;
    memcpy(m_unk_16C, cursor, sizeof(m_unk_16C));
    cursor += 3;
    memcpy(&m_profile, cursor, sizeof(m_profile));
    cursor += sizeof(m_profile) / sizeof(dword);
    memcpy(&m_shipSkills, cursor, sizeof(m_shipSkills));
    cursor += 9;
    memcpy(&m_ship, cursor, sizeof(m_ship));
    cursor += sizeof(m_ship) / sizeof(dword);
    memcpy(&m_shipExtras, cursor, sizeof(m_shipExtras));
    cursor += 10;
    memcpy(&m_rig, cursor, sizeof(m_rig));
    cursor += sizeof(m_rig) / sizeof(dword);
    memcpy(&m_date.m_milliseconds, cursor, 6 * sizeof(dword));
    cursor += 6;
    memcpy(&m_block, cursor, sizeof(m_block));
    cursor += sizeof(m_block) / sizeof(dword);
    memcpy(&m_slotBlock, cursor, sizeof(m_slotBlock));
    cursor += 7;

    int nextExperience = 3000;
    int experience;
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
