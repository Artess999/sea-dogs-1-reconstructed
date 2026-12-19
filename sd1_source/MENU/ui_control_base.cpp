#include "MENU.h"
#include "MENU_ui.h"

// 0x1000DD50. Kept in its own translation unit so /Ob2 does not inline the
// base constructor into the widget constructors (the reference calls it).
MenuControl::MenuControl()
{
    m_48 = 0;
    m_28 = 0;
    m_20 = 0;
    m_44 = 0;
    m_1C = -1;
    m_type = -1;
    m_enabled = 1;
    m_50 = 1;
    m_70 = 80;
    m_color = 0xCEFFFF;
    memset(m_title, 0, sizeof(m_title));
}
