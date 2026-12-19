// CMainMap::GoGoGo kept out-of-line from ProcessMessage callers.
#include <windows.h>
#include <math.h>
#include "MAP.h"

void CMainMap::GoGoGo()
{
    m_167BC4 = m_167BAC;
    m_167BC8 = m_167BB0;
    float dx = m_167BBC - m_167BAC;
    float dy = m_167BC0 - m_167BB0;
    m_167BA4 = dx;
    m_167BA8 = dy;
    m_167B9C = (float)sqrt((double)(dx * dx + dy * dy));
    m_167BA0 = 0.0f;
    if ((dx != flt_1001ba38 || dy != flt_1001ba38) && g_unk_1e200 != 0)
        g_unk_1e200 = 0;
    m_167BB4 = m_167BAC;
    m_167BB8 = m_167BB0;
    m_167BDC = 1;
}
