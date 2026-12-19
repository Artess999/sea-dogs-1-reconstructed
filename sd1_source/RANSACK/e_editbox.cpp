// RansackEditBox implementation (separate translation unit so Ransack2D's
// factory emits the reference's out-of-line constructor/Setup/Reset calls).
#include "RANSACK_2d.h"

RansackEditBox::RansackEditBox() : RansackControl()
{
}

int RansackEditBox::Reset()
{
    m_enabled = 1;
    m_pageSize = 0;
    m_1B4 = 0;
    return 0;
}

int RansackEditBox::Setup(int a2, RECT * rc, int a4, int a5, int a6)
{
    m_1C = a2;
    m_20 = -1;
    m_rect = *rc;
    m_enabled = 1;
    m_1B4 = a5;
    m_pageSize = a4;
    m_44 = a6;
    m_scrollPos = 0;
    m_scrollMin = 0;
    m_scrollMax = 0;
    m_scrollUp = 0;
    m_scrollDown = 0;
    m_visible = 1;
    unk_1AC = 0;
    m_dirty = 0;
    UpdateScrollBar();
    return 1;
}

int RansackEditBox::UpdateScrollBar()
{
    int start = m_scrollMin;
    int range = m_scrollMax - start;
    int top = m_rect.top;
    double v3 = (double)(m_rect.bottom - top);
    double v4 = (double)range;
    float v13 = (float)v4;
    double v5 = (v4 == 0.0) ? 1.0 : (double)v13;
    int page = m_pageSize;
    float v14 = (float)page;
    float v12 = (float)(v3 - 40.0);
    int thumb = (int)((v3 - 40.0) * (double)v14 / v5);
    m_thumbSize = thumb;
    if (m_thumbSize < 0)
        m_thumbSize = 1;
    if ((double)m_thumbSize > (double)v12)
        m_thumbSize = (int)v12;
    double v8 = v3 - (double)m_thumbSize - 40.0;
    double v9 = (double)v13 - (double)v14;
    if (v9 == 0.0)
        v9 = 1.0;
    int pos = (int)((double)(m_scrollPos - start) * v8 / v9 + (double)top);
    m_thumbPos = pos;
    return SetActive(range >= page);
}

int RansackEditBox::SetPageSize(int a2)
{
    m_pageSize = a2;
    return UpdateScrollBar();
}

int RansackEditBox::SetScrollPos(int a2)
{
    int old = m_scrollPos;
    int min = m_scrollMin;
    m_scrollPos = a2;
    if (a2 < min)
        m_scrollPos = min;
    int max = m_scrollMax;
    if (a2 > max)
        m_scrollPos = max;
    int page = m_pageSize;
    int range = max - min;
    bool v7 = (range <= page);
    if (range >= page)
    {
        int limit = max - page;
        if (m_scrollPos >= limit)
            m_scrollPos = limit;
        v7 = (range <= page);
    }
    if (v7)
        m_scrollPos = min;
    if (m_scrollPos != old)
        m_dirty = 1;
    return UpdateScrollBar();
}

int RansackEditBox::SetScrollRange(int a2, int a3, int a4)
{
    m_scrollPos = a2;
    m_scrollMin = a3;
    m_scrollMax = a4;
    if (a2 < a3)
        m_scrollPos = a3;
    if (a2 > a4)
        m_scrollPos = a4;
    int page = m_pageSize;
    if (a4 - a3 >= page && m_scrollPos >= a4 - page)
        m_scrollPos = a4 - page;
    return UpdateScrollBar();
}

void RansackEditBox::GetCallback()
{
}

int RansackEditBox::Process(POINT *, int, int, int)
{
    return 0;
}

int RansackEditBox::SetActive(int)
{
    return 0;
}
