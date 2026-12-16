#include <windows.h>
#include <string.h>
#include "tacticlogic.h"

TACTIC_SHIP_TIME::TACTIC_SHIP_TIME()
{
    memset(m_34, 0, sizeof(m_34));
    memset(m_04, 0, sizeof(m_04));
    memset(m_1C, 0, sizeof(m_1C));

    m_04[0] = 60000;
    m_1C[1] = 1;
    m_1C[3] = 1;
    m_1C[4] = 1;
    m_1C[0] = 0;
    m_1C[2] = 0;
    m_1C[5] = 0;
    m_54 = 0;
    m_58 = 0;
    m_4C = 1.0f;
    m_04[1] = 60;
    m_04[2] = 24;
    m_04[3] = 31;
    m_04[4] = 12;
    m_04[5] = (dword)-1;
    m_50 = (dword)-1;
}

TACTIC_SHIP::TACTIC_SHIP()
{
    memset(&m_body, 0, sizeof(m_body));
    memset(&m_state, 0, sizeof(m_state));
    memset(m_4B0, 0, sizeof(m_4B0));
    memset(m_7EC, 0, sizeof(m_7EC));
    memset(m_83C, 0, sizeof(m_83C));
    m_A58 = 0;
    m_A5C = 0;
    memset(m_links, 0, sizeof(m_links));
    memset(m_8C, 0, sizeof(m_8C));
    m_128 = 0;
    m_88 = 0;
    memset(&m_tail, 0, sizeof(m_tail));
    m_84 = 3000;
    m_body.m_1CC = 1;
    m_tail.m_A3C = (dword)-1;
}

void TACTIC_SHIP::SetTables(void * goods, void * items)
{
    m_A58 = goods;
    m_A5C = items;
}

int TACTIC_SHIP::AddLink(TACTIC_SHIP * other)
{
    if (!other)
        return 3;

    int v3 = 1;
    TACTIC_SHIP ** i = &m_links[1];
    while (1)
    {
        if (!*i)
            break;
        ++v3;
        ++i;
        if (v3 >= 8)
            return 2;
    }
    TACTIC_SHIP * old = (TACTIC_SHIP *)other->m_128;
    m_links[v3] = other;
    if (old)
    {
        int v6 = 1;
        TACTIC_SHIP ** j = &old->m_links[1];
        while (1)
        {
            if (*j == other)
                break;
            ++v6;
            ++j;
            if (v6 >= 8)
            {
                other->m_128 = (dword)m_links[0];
                return 0;
            }
        }
        if (v6 < 7)
        {
            TACTIC_SHIP ** v8 = &old->m_links[v6];
            int v9 = 7 - v6;
            do
            {
                *v8 = v8[1];
                ++v8;
                --v9;
            }
            while (v9);
        }
        old->m_links[7] = 0;
    }
    other->m_128 = (dword)m_links[0];
    return 0;
}
