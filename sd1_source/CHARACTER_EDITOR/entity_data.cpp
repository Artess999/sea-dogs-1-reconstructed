#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "CHARACTER_EDITOR.h"

CHARACTER_TIME::CHARACTER_TIME()
{
    memset(m_34, 0, sizeof(m_34));
    memset(m_04, 0, sizeof(m_04));
    memset(m_1C, 0, sizeof(m_1C));

    m_04[0] = 60000;
    m_1C[0] = 0;
    m_1C[1] = 1;
    m_1C[2] = 0;
    m_1C[3] = 1;
    m_1C[4] = 1;
    m_1C[5] = 0;
    m_4C = 1.0f;
    m_04[1] = 60;
    m_04[2] = 24;
    m_04[3] = 31;
    m_04[4] = 12;
    m_04[5] = (dword)-1;
    m_50 = (dword)-1;
    m_54 = 0;
    m_58 = 0;
}

CHARACTER_DATA::CHARACTER_DATA()
{
    memset(&m_body, 0, sizeof(m_body));
    memset(&m_state, 0, sizeof(m_state));
    memset(m_4B0, 0, sizeof(m_4B0));
    memset(&m_block7EC, 0, sizeof(m_block7EC));
    memset(&m_skills, 0, sizeof(m_skills));
    m_A58 = 0;
    m_A5C = 0;
    memset(m_12C, 0, sizeof(m_12C));
    memset(m_8C, 0, sizeof(m_8C));
    m_128 = 0;
    m_88 = 0;
    memset(&m_tail, 0, sizeof(m_tail));
    m_84 = 3000;
    m_body.m_class = 1;
    m_tail.m_rank = (dword)-1;
}

void * CHARACTER_DATA::Serialize(int * size)
{
    return SerializeData(size);
}

int CHARACTER_DATA::Deserialize(void * data)
{
    return DeserializeData(data);
}

int CHARACTER_DATA::CalcExperience(int level)
{
    int next = 3000;
    int i = 0;
    if (level > 0)
    {
        int result = level;
        do
        {
            if (i == 0)
            {
                result = 0;
            }
            else if (i == 1)
            {
                result = 3000;
            }
            else
            {
                next = (int)(next * 1.92f);
                result += next;
            }
            ++i;
        } while (i < level);
        return result;
    }
    return level;
}

void * CHARACTER_DATA::SerializeData(int * size)
{
    if (!size)
        return 0;

    dword * p = (dword *)malloc(sizeof(CHARACTER_DATA_RECORD));
    if (!p)
        return 0;

    void * result = p;
    *p++ = 0x950;
    *p++ = m_AC;
    *p++ = m_128;
    memcpy(p, m_12C, sizeof(m_12C));
    p += 8;
    memcpy(p, m_14C, sizeof(m_14C));
    p += 8;
    memcpy(p, m_16C, sizeof(m_16C));
    p += 3;
    memcpy(p, &m_body, sizeof(m_body));
    p += sizeof(m_body) / sizeof(dword);
    memcpy(p, m_4B0, sizeof(m_4B0));
    p += 9;
    memcpy(p, &m_state, sizeof(m_state));
    p += sizeof(m_state) / sizeof(dword);
    memcpy(p, m_7C4, sizeof(m_7C4));
    p += 10;
    memcpy(p, &m_block7EC, sizeof(m_block7EC));
    p += sizeof(m_block7EC) / sizeof(dword);
    memcpy(p, m_time.m_34, sizeof(m_time.m_34));
    p += 6;
    memcpy(p, &m_skills, sizeof(m_skills));
    p += sizeof(m_skills) / sizeof(dword);
    memcpy(p, &m_tail, sizeof(m_tail));
    p += 7;
    *size = 0x950;
    return result;
}

int CHARACTER_DATA::DeserializeData(void * data)
{
    if (!data)
        return -1;

    dword * p = (dword *)data;
    dword tag = *p++;
    if (tag != 0x950)
        return -1;

    m_AC = *p++;
    m_128 = *p++;
    memcpy(m_12C, p, sizeof(m_12C));
    p += 8;
    memcpy(m_14C, p, sizeof(m_14C));
    p += 8;
    memcpy(m_16C, p, sizeof(m_16C));
    p += 3;
    memcpy(&m_body, p, sizeof(m_body));
    p += sizeof(m_body) / sizeof(dword);
    memcpy(m_4B0, p, sizeof(m_4B0));
    p += 9;
    memcpy(&m_state, p, sizeof(m_state));
    p += sizeof(m_state) / sizeof(dword);
    memcpy(m_7C4, p, sizeof(m_7C4));
    p += 10;
    memcpy(&m_block7EC, p, sizeof(m_block7EC));
    p += sizeof(m_block7EC) / sizeof(dword);
    memcpy(m_time.m_34, p, sizeof(m_time.m_34));
    p += 6;
    memcpy(&m_skills, p, sizeof(m_skills));
    p += sizeof(m_skills) / sizeof(dword);
    memcpy(&m_tail, p, sizeof(m_tail));
    p += 7;

    int next = 3000;
    int value;
    for (int i = 0; i < m_body.m_class + 1; ++i)
    {
        if (i == 0)
            value = 0;
        else if (i == 1)
            value = 3000;
        else
        {
            next = (int)(next * 1.92f);
            value += next;
        }
    }
    m_84 = value;
    return 0;
}
