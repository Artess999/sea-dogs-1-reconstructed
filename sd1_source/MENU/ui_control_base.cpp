#include "MENU.h"
#include "MENU_ui.h"

// 0x1000DD50. Kept in its own translation unit so /Ob2 does not inline the
// base constructor into the widget constructors (the reference calls it).
MenuControl::MenuControl()
{
    m_dragAccumulator = 0;
    m_flags = 0;
    m_state = 0;
    m_id = -1;
    m_userData = 0;
    m_type = -1;
    m_enabled = 1;
    m_scrollEnabled = 1;
    m_stepSize = 80;
    m_color = 0xCEFFFF;
    memset(m_title, 0, sizeof(m_title));
}
