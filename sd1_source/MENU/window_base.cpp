#include "MENU.h"
#include "MENU_2d.h"
#include "MENU_helpers.h"

// Shared default slots of the screen base vtable (reference 0x10001060,
// 0x10001070, 0x10001080).
int UI_WINDOW_BASE::AlwaysOne()
{
    return 1;
}

void UI_WINDOW_BASE::NoopArg(int)
{
}

int UI_WINDOW_BASE::Activate()
{
    m_active = 1;
    return 1;
}

BOOL UI_WINDOW_BASE::OnNotify(void *message)
{
    return message != 0;
}

int MenuScreenBase::MouseMove(int delta)
{
    POINT point;
    GetMenuCursorPos(&point);
    m_ui2d->ProcessEvent(&point, 275, delta, 0);
    return 1;
}
