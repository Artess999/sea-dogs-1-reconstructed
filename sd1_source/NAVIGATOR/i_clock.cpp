#include <windows.h>
#include <string.h>
#include "NAVIGATOR.h"

int g_babaTopTexture = 0;
int g_babaBottomTexture = 0;
NAVIGATOR_KEYTABLE * g_keyTable = 0;
int g_fantomId = 0;
int dword_100179A0 = 0;
int dword_100179A4 = 0;
void *dword_100179A8[64];

int NAVIGATOR_SHIP_DATA::GetItemCount(const char * name)
{
    if (!m_itemNames)
        return 0;
    for (int i = 0; i < 128; ++i)
    {
        if (!_strcmpi(name, m_itemNames + i * 32))
            return m_itemCounts[i];
    }
    return 0;
}

int NAVIGATOR_SHIP_DATA::GetSkill(int index)
{
    if (index == 9)
        return m_penalty;
    if (index < 0 || index > 8)
        return 1;
    int total = m_skills[index];
    for (int i = 0; i < 6; ++i)
    {
        if (m_officers[i])
            total += m_officers[i]->m_stats[index];
    }
    int result = total - m_penalty;
    if (result < 0)
        return 0;
    return result;
}

NAV_CLOCK::NAV_CLOCK()
{
    memset(m_34, 0, sizeof(m_34));
    memset(m_04, 0, sizeof(m_04));
    memset(m_1C, 0, sizeof(m_1C));
    m_04[1] = 60;
    m_04[2] = 24;
    m_04[3] = 31;
    m_04[4] = 12;
    m_04[5] = (dword)-1;
    m_04[0] = 60000;
    m_1C[0] = 0;
    m_1C[1] = 1;
    m_1C[2] = 0;
    m_1C[3] = 1;
    m_1C[4] = 1;
    m_1C[5] = 0;
    m_54 = 0;
    m_58 = 0;
    m_4C = 1.0f;
    m_50 = -1;
}

NAV_CLOCK_MANAGER::NAV_CLOCK_MANAGER()
{
    memset(pad_178, 0, sizeof(pad_178));
    m_1CC = 0;
    memset(pad_1D0, 0, sizeof(pad_1D0));
    memset(m_4B0, 0, sizeof(m_4B0));
    memset(m_4D4, 0, sizeof(m_4D4));
    memset(m_7EC, 0, sizeof(m_7EC));
    memset(m_83C, 0, sizeof(m_83C));
    m_A58 = 0;
    m_A5C = 0;
    memset(m_12C, 0, sizeof(m_12C));
    memset(m_8C, 0, sizeof(m_8C));
    m_128 = 0;
    m_88 = 0;
    memset(&m_A3C, 0, sizeof(m_A3C));
    m_84 = 3000;
    m_1CC = 1;
    m_A3C.value = -1;
}

NAV_CLOCK_MANAGER::~NAV_CLOCK_MANAGER()
{
}

NAV_CLOCK_MANAGER g_clockManager;
