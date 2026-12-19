#include "MENU.h"
#include "MENU_2d.h"
#include "MENU_helpers.h"

// Shared default slots of the screen base vtable (reference 0x10001060,
// 0x10001070, 0x10001080).
int MenuWindowBase::AlwaysOne()
{
    return 1;
}

void MenuWindowBase::NoopArg(int)
{
}

int MenuWindowBase::Activate()
{
    m_014 = 1;
    return 1;
}

BOOL MenuWindowBase::OnNotify(void * p)
{
    return p != 0;
}

int MenuScreenBase::MouseMove(int a2)
{
    POINT point;
    sub_10011960(&point);
    m_2d->ProcessEvent(&point, 275, a2, 0);
    return 1;
}
