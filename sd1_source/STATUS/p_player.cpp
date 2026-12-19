#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "STATUS.h"

// 0x10002970
int STATUS_PLAYER::AdvanceTime(int delta)
{
    STATUS_PLAYER * cur = this;
    for (;;)
    {
        int v3 = delta + cur->m_timeAccum;
        cur->m_timeAccum = v3;
        int v5 = v3;
        int v6 = 1;
        int v15 = 3000;
        for (;;)
        {
            v5 -= v15;
            v15 = (int)((float)v15 * 1.92f);
            if (v5 <= 0)
                break;
            ++v6;
        }
        int v7 = cur->m_monthCount;
        int v8 = v6 - v7;
        if (v6 > v7)
        {
            cur->m_monthCount = v6;
            int v9 = 0;
            int v10 = v6 + 1;
            cur->m_flag = 1;
            int v16 = 3000;
            int v14 = 0;
            if (v10 > 0)
            {
                do
                {
                    if (v9)
                    {
                        if (v9 == 1)
                            v14 = 3000;
                        else
                        {
                            v16 = (int)((float)v16 * 1.92f);
                            v14 += v16;
                        }
                    }
                    else
                    {
                        v14 = 0;
                    }
                    ++v9;
                }
                while (v9 < v10);
            }
            int v11 = cur->m_blockFlags;
            cur->m_time = v14;
            if (v11 & 4)
            {
                cur->m_reputation = 5 * v8 + cur->m_reputation;
            }
            else
            {
                if (v11 & 8)
                {
                    cur->m_reputation += 4 * v8;
                }
                else
                {
                    cur->m_reputation = 3 * v8 + cur->m_reputation;
                }
            }
        }
        int half = (cur->m_monthCount - 1) / 2;
        int result = 6 - half - cur->m_field_7C0;
        cur->m_level = result;
        if (result < 0)
            cur->m_level = 0;
        if (cur->m_isPlayer == 1)
            return result;
        cur = cur->m_parent;
        if (!cur)
            return result;
        delta /= 2;
    }
}

// 0x10002AD0
int STATUS_PLAYER::FireSlot(STATUS_PLAYER * officer)
{
    if (!officer)
        return 3;
    for (int i = 0; i < 6; ++i)
    {
        if (m_slots[i] == officer)
        {
            m_slots[i] = 0;
            return 0;
        }
    }
    return -1;
}
