#include <windows.h>
#include <string.h>
#include "FORT_CANNON.h"

int FORT_CANNON_DATA::GetValue(int index)
{
    if (index == 9)
        return m_860;
    if (index < 0 || index >= 9)
        return 1;

    dword sum = m_83C[index];
    for (int i = 0; i < 6; ++i)
    {
        FORT_CANNON_DATA * p = m_A40[i];
        if (p)
            sum += p->m_83C[index];
    }
    int result = (int)sum - m_860;
    if (result < 0)
        return 0;
    return result;
}

int FORT_CANNON_DATA::AddValue(int amount)
{
    int result = 0;
    FORT_CANNON_DATA * cur = this;
    int sum;
    int step;
    for (;;)
    {
        cur->m_1D0 += amount;
        int remaining = cur->m_1D0;
        int level = 1;
        int threshold = 3000;
        do
        {
            remaining -= threshold;
            threshold = (int)((float)threshold * 1.92f);
        }
        while (remaining > 0 && ++level);

        int gained = level - cur->m_1CC;
        if (level > cur->m_1CC)
        {
            cur->m_1CC = level;
            cur->m_88 = 1;
            sum = 0;
            step = 3000;
            for (int i = 0; i < level + 1; ++i)
            {
                if (i == 0)
                {
                    sum = 0;
                }
                else if (i == 1)
                {
                    step = 3000;
                    sum = step;
                }
                else
                {
                    step = (int)((float)step * 1.92f);
                    sum += step;
                }
            }
            cur->m_84 = sum;
            dword flags = cur->m_864;
            if (flags & 4)
                cur->m_3E0 += 5 * gained;
            else if (flags & 8)
                cur->m_3E0 += 4 * gained;
            else
                cur->m_3E0 += 3 * gained;
        }

        result = 6 - (cur->m_1CC - 1) / 2 - cur->m_7C0;
        cur->m_860 = result;
        if (result < 0)
            cur->m_860 = 0;
        if (cur->m_1C4 == 1)
            return result;
        cur = cur->m_128;
        if (!cur)
            return result;
        amount /= 2;
    }
}
