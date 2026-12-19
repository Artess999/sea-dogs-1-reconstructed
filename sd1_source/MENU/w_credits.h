#ifndef _MENU_W_CREDITS_H_
#define _MENU_W_CREDITS_H_

#include "MENU.h"
#include "ui_types.h"

// ---------------------------------------------------------------------------
// Engine-owned key binding table (dword_1001DB58).
//
// 0x10001000 returns a pointer to the entry at index (0..0x5F) or null.
// The five ints of an entry are parsed/written by the KeyControls screen as
// "control%d = %d,%d,%d,%d,%d".
// ---------------------------------------------------------------------------
struct MENU_KEY_LINE
{
    int unk_00;             // +0x00
    int unk_04;             // +0x04
    int unk_08;             // +0x08
    int unk_0C;             // +0x0C
    int unk_10;             // +0x10
};

class MenuKeyTable
{
public:
    MENU_KEY_LINE * GetLineAt(int index);   // 0x10001000

    byte m_header[0x104];                   // +0x000 .. +0x103
    MENU_KEY_LINE m_lines[0x60];            // +0x104 .. +0x883
};

// ---------------------------------------------------------------------------
// Credits screen (0x36EB4 bytes, reference vtable 0x1001A120).
// ---------------------------------------------------------------------------
class CreditsWindow : public MenuWindowBase
{
public:
    CreditsWindow();                            // 0x10001020
    ~CreditsWindow();                           // 0x10001090

    virtual int Create();                       // slot 0  0x100010C0
    virtual void Show();                        // slot 1  0x10001430
    virtual int Update();                       // slot 4  0x100014A0
    virtual int MouseMove(int a2);              // slot 5  0x10001500
    virtual int Input(int a2, int a3, int a4);  // slot 6  0x10001670
    UI_FORMAT m_lines[0x200];      // +0x060 .. +0x2E85F line descriptors
    MENU_UI_SLOT m_buttonSlots[10];     // +0x2E860 .. +0x2FA7F ([0] exit button)
    MENU_UI_SLOT m_titles[0x40];        // +0x2FA80 .. +0x36E7F title descriptors
    Menu2D * m_2d;                      // +0x36E80 overlay manager
    RECT m_viewRect;                    // +0x36E84 "rect_credits"
    int m_scrollPause;                  // +0x36E94 wheel auto-scroll pause (ms)
    int m_defaultDy;                    // +0x36E98 "default_dy" (scaled)
    int m_totalHeight;                  // +0x36E9C accumulated line height
    int m_contentSurface;               // +0x36EA0 tall scrolling content surface
    float m_scrollPos;                  // +0x36EA4 vertical scroll offset
    float m_scrollDiv;                  // +0x36EA8 "deltatime_div"
    int m_scrollBack;                   // +0x36EAC right-button rewind flag
    int m_scrollForward;                // +0x36EB0 left-button fast-forward flag
};

// 0x10001760 exit-button notification callback.
int __fastcall CreditsWindowButtonNotify(MenuButton * button,
                                        CreditsWindow * window);

#endif
