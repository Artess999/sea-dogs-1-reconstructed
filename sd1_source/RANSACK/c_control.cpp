#include "RANSACK_widget.h"
#include "RANSACK_2d.h"

BOOL __fastcall RansackGetCursor(POINT *point)
{
    return GetCursorPos(point);
}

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
