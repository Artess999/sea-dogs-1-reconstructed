#ifndef _UI_2D_H_
#define _UI_2D_H_

#include "ui_controls.h"

#define UI_2D_WIDGET_CAPACITY 512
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
    void AttachEditBoxButtons(CScrollBar *edit, RECT *upRect, RECT *downRect, int state, int flags);
    int SelectWidget(CControl *control);
    int Reset();
    int SetModal(int mode);
    int ProcessEvent(POINT *point, int event, int wParam, int lParam);

    void ReleaseWidgets();
    CScroll *CreateCustomControl(dword id, RECT *rect, int pageSize, int orientation, int user);

    VAPI *m_api;
    void *m_owner;
    int m_closeFlag;
    POINT m_drawPos;
    int m_moveX;
    int m_moveY;
    CControl *m_widgets[UI_2D_WIDGET_CAPACITY];
    int m_widgetCount;
    int m_active;
    int m_viewportX;
    int m_viewportY;
    int m_mouseDown;
    int m_modal;

    UI_NOTIFY m_callback;
};

#endif
