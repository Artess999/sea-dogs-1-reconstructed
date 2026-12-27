#include <windows.h>
#include <string.h>
#include "INTRODUCTION_NEW.h"

CControl::CControl()
{
    m_dragAccum = 0;
    m_flags = 0;
    m_state = 0;
    m_id = -1;
    m_userData = 0;
    m_type = -1;
    m_enabled = 1;
    m_inputActive = 1;
    m_stepSize = 80;
    m_color = 0xCEFFFF;
    memset(m_title, 0, sizeof(m_title));
}

void CControl::SetTitle(const char *text)
{
    if (text)
        strcpy(m_title, text);
}

dword CControl::ProcessMessage(int *, dword, dword, dword)
{
    return 1;
}

dword CControl::PointInRect(int *point, int *rect)
{
    if (point[0] >= rect[0] && point[0] <= rect[2])
    {
        int y = point[1];
        if (y >= rect[1] && y <= rect[3])
            return 1;
    }
    return 0;
}

void CControl::SetEnabled(dword enabled)
{
    m_enabled = enabled;
}

dword CControl::SetWidth(dword width)
{
    if (width > 0)
        m_stepSize = width;
    return width;
}

dword CControl::OffsetRect(int dx, int dy)
{
    m_rect.right -= m_rect.left;
    m_rect.bottom -= m_rect.top;
    m_rect.left = 0;
    m_rect.top = 0;
    return ::OffsetRect(&m_rect, dx, dy);
}
