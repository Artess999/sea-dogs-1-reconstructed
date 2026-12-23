// TWN_CONTROL base constructor in its own translation unit so the derived
// widget constructors emit a call to it (reference 0x1000A8C0), matching the
// original project's per-class source layout.
#include "TOWN.h"

BOOL __fastcall TWN_GetCursor(POINT *pt)
{
    return GetCursorPos(pt);
}

TWN_CONTROL::TWN_CONTROL()
{
    m_dragAccum = 0;
    m_flags = 0;
    m_state = 0;
    m_id = -1;
    m_userData = 0;
    m_type = -1;
    m_enabled = 1;
    m_inputActive = 1;
    m_repeatPeriod = 80;
    m_color = 0xCEFFFF;
    memset(m_title, 0, sizeof(m_title));
}
