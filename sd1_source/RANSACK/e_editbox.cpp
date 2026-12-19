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
    m_scrollDown = 0;
    m_scrollUp = 0;
    m_visible = 1;
    unk_1AC = 0;
    m_dirty = 0;
    UpdateScrollBar();
    return 1;
}

void RansackEditBox::UpdateScrollBar()
{
    int range = m_scrollMax - m_scrollMin;
    int start = m_scrollMin;
    int top = m_rect.top;
    float height = (float)(m_rect.bottom - top);
    float rangeF = (float)range;
    float denom = (rangeF != 0.0f) ? rangeF : 1.0f;
    int page = m_pageSize;
    float pageF = (float)page;
    float avail = height - 40.0f;
    int thumb = (int)((height - 40.0f) * pageF / denom);
    m_thumbSize = thumb;
    if (m_thumbSize < 0)
        m_thumbSize = 1;
    if ((float)m_thumbSize > avail)
        m_thumbSize = (int)avail;
    float track = height - (float)m_thumbSize - 40.0f;
    float scrollRange = rangeF - pageF;
    if (scrollRange == 0.0f)
        scrollRange = 1.0f;
    int pos = (int)((float)(m_scrollPos - start) * track / scrollRange +
                    (float)top);
    m_thumbPos = pos;
    SetActive(range >= page);
}

void RansackEditBox::SetPageSize(int a2)
{
    m_pageSize = a2;
    UpdateScrollBar();
}

void RansackEditBox::SetScrollPos(int a2)
{
    int old = m_scrollPos;
    int min = m_scrollMin;
    m_scrollPos = a2;
    if (a2 < min)
        m_scrollPos = min;
    int max = m_scrollMax;
    if (a2 > max)
        m_scrollPos = max;
    int range = max - min;
    int page = m_pageSize;
    if (range >= page)
    {
        int limit = max - page;
        if (m_scrollPos >= limit)
            m_scrollPos = limit;
    }
    if (range <= page)
        m_scrollPos = min;
    if (m_scrollPos != old)
        m_dirty = 1;
    UpdateScrollBar();
}

void RansackEditBox::SetScrollRange(int a2, int a3, int a4)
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
    UpdateScrollBar();
}

void RansackEditBox::GetCallback()
{
}

int RansackEditBox::Process(POINT *, int, int, int)
{
    return 0;
}

void RansackEditBox::SetActive(int)
{
}
