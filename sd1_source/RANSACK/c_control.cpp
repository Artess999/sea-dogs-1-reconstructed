// RansackControl base constructor in its own translation unit so the derived
// widget constructors emit a call to it (reference 0x1000A8C0), matching the
// original project's per-class source layout.
#include "RANSACK_widget.h"
#include "RANSACK_2d.h"

BOOL __fastcall RansackGetCursor(POINT *pt)
{
    return GetCursorPos(pt);
}

RansackControl::RansackControl()
{
    m_dragAccum = 0;
    m_flags = 0;
    m_state = 0;
    m_userData = 0;
    m_id = -1;
    m_type = -1;
    m_enabled = 1;
    m_inputActive = 1;
    memset(m_title, 0, sizeof(m_title));
    m_repeatPeriod = 80;
    m_color = 0xCEFFFF;
}
