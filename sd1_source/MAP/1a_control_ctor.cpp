// Derived control constructors (separate TU so base constructor stays out-of-line).
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "MAP.h"

CButton::CButton(API2D *api2d)
{
    m_api2d = api2d;
    m_dragging = 0;
    m_dragStep = 0;
    unk_17C = 0;
    m_result = 0;
    m_callback = 0;
    strcpy(m_title, g_buttonDefaultTitle);
}

CEdit::CEdit()
{
    m_callback = 0;
    m_maxLen = 0x1000;
    m_relayout = 1;
}
