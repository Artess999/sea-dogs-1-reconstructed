#ifndef _MENU_2D_H_
#define _MENU_2D_H_

#include "MENU.h"
#include "MENU_ui.h"

// Empty callback used by AttachEditBoxButtons (reference 0x1000EEF0).  The
// linker folds this one-byte body with the other empty stubs at 0x1000EEF0.
void __fastcall MenuEmptyCallback(void *);

class Menu2D
{
public:
    Menu2D(VAPI *api, void *cookie);  // 0xFDC0
    ~Menu2D();                        // 0xFE60

    void SetViewport(int x, int y);                                              // 0xFEC0
    MenuButton *CreateButton(int id, RECT *rc, int state, int flags, int callback, int user);  // 0xFEE0
    MenuTextPanel *CreateTextPanel(int id, RECT *rc, MenuFont *font, const char *fontName, int fontSize, int surface,
                                   int callback, int user);                                        // 0xFF80
    MenuEditBox *CreateEditBox(int id, RECT *rc, int pageSize, int callback, int user);            // 0x10020
    void AttachEditBoxButtons(MenuEditBox *edit, RECT *rc1, RECT *rc2, int state, int baseFlags);  // 0x100C0
    int SelectWidget(MenuControl *w);                                                    // 0x10240
    int Reset();                                                                         // 0x102A0
    int SetModal(int mode);                                                              // 0x10300
    int ProcessEvent(POINT *pt, int event, int wParam, int lParam);                      // 0x103C0

    VAPI *m_api;                  // +0x000
    void *m_owner;                // +0x004
    int m_closeFlag;              // +0x008
    int m_drawX;                  // +0x00C
    int m_drawY;                  // +0x010
    int m_moveX;                  // +0x014
    int m_moveY;                  // +0x018
    MenuControl *m_widgets[512];  // +0x01C .. +0x81B
    int m_widgetCount;            // +0x81C
    int m_active;                 // +0x820
    int m_viewportX;              // +0x824
    int m_viewportY;              // +0x828
    int m_mouseDown;              // +0x82C
    int m_modal;                  // +0x830

    union
    {
        void *m_cookie;  // +0x834
        void(__fastcall *m_callback)(Menu2D *self, int arg);
    };
};

#endif
