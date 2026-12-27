#ifndef _MENU_UI_H_
#define _MENU_UI_H_

#include "MENU.h"
#include "ui_types.h"
#include "ui_controls.h"

// 0x1000EE30 free helper: substring search followed by space skipping.
const char *__fastcall FindLayoutToken(const char *str, const char *sub);

class MenuEditBox : public CControl
{
public:
    MenuEditBox();
    int Setup(int id, RECT *rect, int pageSize, int callback, int user);  // 0x11580
    void UpdateScrollBar();                                 // 0x11620
    void SetPageSize(int pageSize);                         // 0x11740
    void SetScrollPos(int scrollPos);                       // 0x11760
    void SetScrollRange(int scrollPos, int scrollMin, int scrollMax);  // 0x117E0
    int Reset();                                            // 0x11540

    virtual void Update();                                              // slot 1 0xEEF0
    virtual dword ProcessMessage(int *point, dword event, dword x, dword y);  // slot 2 0x11840
    virtual void SetEnabled(dword enabled);                                   // slot 4 0x11610

    int unk_17C;               // +0x17C
    int unk_180;               // +0x180
    int m_scrollPos;           // +0x184
    int m_scrollMin;           // +0x188
    int m_scrollMax;           // +0x18C
    int m_thumbSize;           // +0x190
    int m_thumbPos;            // +0x194
    int m_pageSize;            // +0x198
    CButton *m_scrollUp;       // +0x19C
    CButton *m_scrollDown;     // +0x1A0
    int unk_1A4;               // +0x1A4
    int m_visible;             // +0x1A8
    int unk_1AC;               // +0x1AC
    int unk_1B0;               // +0x1B0
    int m_callback;            // +0x1B4
    int m_dirty;               // +0x1B8
};

#endif
