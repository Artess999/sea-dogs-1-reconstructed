#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "CHARACTER_EDITOR.h"

GAME_DATE::GAME_DATE()
{
    memset(&m_unk_34, 0, 0x18);
    memset(m_unk_04, 0, sizeof(m_unk_04));
    memset(m_unk_1C, 0, sizeof(m_unk_1C));

    m_unk_04[0] = 60000;
    m_unk_1C[0] = 0;
    m_unk_1C[1] = 1;
    m_unk_1C[2] = 0;
    m_unk_1C[3] = 1;
    m_unk_1C[4] = 1;
    m_unk_1C[5] = 0;
    m_unk_4C = 1.0f;
    m_unk_04[1] = 60;
    m_unk_04[2] = 24;
    m_unk_04[3] = 31;
    m_unk_04[4] = 12;
    m_unk_04[5] = 0xFFFFFFFF;
    m_unk_50 = 0xFFFFFFFF;
    m_unk_54 = 0;
    m_unk_58 = 0;
}

CHARACTER_DATA::CHARACTER_DATA()
{
    memset(&m_body, 0, sizeof(m_body));
    memset(&m_state, 0, sizeof(m_state));
    memset(unk_4B0, 0, sizeof(unk_4B0));
    memset(&m_block7EC, 0, sizeof(m_block7EC));
    memset(&m_skills, 0, sizeof(m_skills));
    unk_A58 = 0;
    unk_A5C = 0;
    memset(unk_12C, 0, sizeof(unk_12C));
    memset(unk_8C, 0, sizeof(unk_8C));
    unk_128 = 0;
    unk_88 = 0;
    memset(&m_tail, 0, sizeof(m_tail));
    m_nextRank = 3000;
    m_body.m_class = 1;
    m_tail.m_rank = 0xFFFFFFFF;
}

void *CHARACTER_DATA::Serialize(int *size)
{
    return SerializeData(size);
}

int CHARACTER_DATA::Deserialize(void *data)
{
    return DeserializeData(data);
}

int CHARACTER_DATA::CalcExperience(int level)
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

void *CHARACTER_DATA::SerializeData(int *size)
{
    if (!size)
        return 0;

    dword *cursor = (dword *)malloc(sizeof(CHARACTER_DATA_RECORD));
    if (!cursor)
        return 0;

    void *record = cursor;
    *cursor++ = 0x950;
    *cursor++ = unk_AC;
    *cursor++ = unk_128;
    memcpy(cursor, unk_12C, sizeof(unk_12C));
    cursor += 8;
    memcpy(cursor, unk_14C, sizeof(unk_14C));
    cursor += 8;
    memcpy(cursor, unk_16C, sizeof(unk_16C));
    cursor += 3;
    memcpy(cursor, &m_body, sizeof(m_body));
    cursor += sizeof(m_body) / sizeof(dword);
    memcpy(cursor, unk_4B0, sizeof(unk_4B0));
    cursor += 9;
    memcpy(cursor, &m_state, sizeof(m_state));
    cursor += sizeof(m_state) / sizeof(dword);
    memcpy(cursor, unk_7C4, sizeof(unk_7C4));
    cursor += 10;
    memcpy(cursor, &m_block7EC, sizeof(m_block7EC));
    cursor += sizeof(m_block7EC) / sizeof(dword);
    memcpy(cursor, &m_time.m_unk_34, 6 * sizeof(dword));
    cursor += 6;
    memcpy(cursor, &m_skills, sizeof(m_skills));
    cursor += sizeof(m_skills) / sizeof(dword);
    memcpy(cursor, &m_tail, sizeof(m_tail));
    cursor += 7;
    *size = 0x950;
    return record;
}

int CHARACTER_DATA::DeserializeData(void *data)
{
    if (!data)
        return -1;

    dword *cursor = (dword *)data;
    dword tag = *cursor++;
    if (tag != 0x950)
        return -1;

    unk_AC = *cursor++;
    unk_128 = *cursor++;
    memcpy(unk_12C, cursor, sizeof(unk_12C));
    cursor += 8;
    memcpy(unk_14C, cursor, sizeof(unk_14C));
    cursor += 8;
    memcpy(unk_16C, cursor, sizeof(unk_16C));
    cursor += 3;
    memcpy(&m_body, cursor, sizeof(m_body));
    cursor += sizeof(m_body) / sizeof(dword);
    memcpy(unk_4B0, cursor, sizeof(unk_4B0));
    cursor += 9;
    memcpy(&m_state, cursor, sizeof(m_state));
    cursor += sizeof(m_state) / sizeof(dword);
    memcpy(unk_7C4, cursor, sizeof(unk_7C4));
    cursor += 10;
    memcpy(&m_block7EC, cursor, sizeof(m_block7EC));
    cursor += sizeof(m_block7EC) / sizeof(dword);
    memcpy(&m_time.m_unk_34, cursor, 6 * sizeof(dword));
    cursor += 6;
    memcpy(&m_skills, cursor, sizeof(m_skills));
    cursor += sizeof(m_skills) / sizeof(dword);
    memcpy(&m_tail, cursor, sizeof(m_tail));
    cursor += 7;

    int nextExperience = 3000;
    int experience;
    for (int i = 0; i < m_body.m_class + 1; ++i)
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
