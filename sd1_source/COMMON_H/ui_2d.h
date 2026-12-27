#ifndef _UI_2D_H_
#define _UI_2D_H_

#include "ui_controls.h"

class VAPI;
class CScroll;

class UI_2D
{
public:
    UI_2D(VAPI *api, void *cookie);
    ~UI_2D();

    void SetViewport(int x, int y);
    CButton *CreateButton(int id, RECT *rect, int state, int flags, UI_NOTIFY callback, dword user);
    CEdit *CreateTextPanel(int id, RECT *rect, FONT *font, const char *fontName, int fontSize, int surface,
                           UI_NOTIFY callback, dword user);
    CScrollBar *CreateEditBox(int id, RECT *rect, int pageSize, UI_NOTIFY callback, dword user);
    void AttachEditBoxButtons(CScrollBar *edit, RECT *rect1, RECT *rect2, int state, int flags);
    int SelectWidget(CControl *w);
    int Reset();
    int SetModal(int mode);
    int ProcessEvent(POINT *pt, int event, int wParam, int lParam);

    void ReleaseWidgets();
    CScroll *CreateCustomControl(dword id, RECT *rect, int pageSize, int orientation, int user);

    VAPI *m_api;               // +0x000
    void *m_owner;             // +0x004
    int m_closeFlag;           // +0x008
    POINT m_drawPos;           // +0x00C
    int m_moveX;               // +0x014
    int m_moveY;               // +0x018
    CControl *m_widgets[512];  // +0x01C .. +0x81B
    int m_widgetCount;         // +0x81C
    int m_active;              // +0x820
    int m_viewportX;           // +0x824
    int m_viewportY;           // +0x828
    int m_mouseDown;           // +0x82C
    int m_modal;               // +0x830

    UI_NOTIFY m_callback;  // +0x834
};

#endif
