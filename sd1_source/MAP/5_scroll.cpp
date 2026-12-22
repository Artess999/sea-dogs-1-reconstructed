// Scroll/edit box control (0x1BC bytes).
#include <windows.h>
#include "MAP.h"

CScrollBar::CScrollBar()
{
}

int CScrollBar::Reset()
{
    m_enabled = 1;
    m_pageSize = 0;
    m_callback = 0;
    return 0;
}

int CScrollBar::Setup(int id, RECT *rc, int pageSize, UI_NOTIFY callback, dword user)
{
    m_id = id;
    m_state = -1;
    m_rect = *rc;
    m_enabled = 1;
    m_scrollPos = 0;
    m_scrollMin = 0;
    m_scrollMax = 0;
    m_scrollDown = 0;
    m_scrollUp = 0;
    m_callback = (int)callback;
    m_pageSize = pageSize;
    m_userData = user;
    m_visible = 1;
    unk_1AC = 0;
    m_dirty = 0;
    UpdateScrollBar();
    return 1;
}

void CScrollBar::UpdateScrollBar()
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
    int pos = (int)((float)(m_scrollPos - start) * track / scrollRange + (float)top);
    m_thumbPos = pos;
    SetEnabled(range >= page);
}

void CScrollBar::SetPageSize(int pageSize)
{
    m_pageSize = pageSize;
    UpdateScrollBar();
}

void CScrollBar::SetScrollPos(int scrollPos)
{
    int old = m_scrollPos;
    int min = m_scrollMin;
    m_scrollPos = scrollPos;
    if (scrollPos < min)
        m_scrollPos = min;
    int max = m_scrollMax;
    if (scrollPos > max)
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

void CScrollBar::SetScrollRange(int scrollPos, int scrollMin, int scrollMax)
{
    m_scrollPos = scrollPos;
    m_scrollMin = scrollMin;
    m_scrollMax = scrollMax;
    if (scrollPos < scrollMin)
        m_scrollPos = scrollMin;
    if (scrollPos > scrollMax)
        m_scrollPos = scrollMax;
    int page = m_pageSize;
    if (scrollMax - scrollMin >= page && m_scrollPos >= scrollMax - page)
        m_scrollPos = scrollMax - page;
    UpdateScrollBar();
}

void CScrollBar::Update()
{
}

dword CScrollBar::ProcessMessage(int *, dword, dword, dword)
{
    return 0;
}

void CScrollBar::SetEnabled(dword)
{
}
