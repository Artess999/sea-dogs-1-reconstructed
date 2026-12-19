#ifndef _MENU_UI_H_
#define _MENU_UI_H_

#include "MENU.h"
#include "ui_types.h"

typedef void * (__fastcall *MENU_NOTIFY)(void * widget, dword user);

// 0x1000EE30 free helper: substring search followed by space skipping.
const char * __fastcall sub_1000EE30(const char * str, const char * sub);

class MenuControl
{
public:
    MenuControl();
    ~MenuControl();

    virtual void SetText(const char * text);                // slot 0 0xDDA0
    virtual void GetCallback() {}                           // slot 1 0x1080
    virtual int Process(POINT * pt, int a3, int a4, int a5); // slot 2 0xDDE0
    virtual BOOL PointInRect(RECT * a, RECT * b);           // slot 3 0xDE00
    virtual void SetActive(int v);                          // slot 4 0xDDF0
    virtual void OnEvent() {}                               // slot 5 0x1080
    virtual int SetSize(int v);                             // slot 6 0xDE40
    virtual BOOL OffsetPosition(int dx, int dy);            // slot 7 0xDE50

    void * m_owner;             // +0x004
    int    m_type;              // +0x008
    RECT   m_rect;              // +0x00C .. +0x01B
    int    m_1C;                // +0x01C
    int    m_20;                // +0x020
    int    m_24;                // +0x024
    int    m_28;                // +0x028
    dword  m_color;             // +0x02C
    byte   pad_030[0x14];       // +0x030 .. +0x043
    dword  m_44;                // +0x044
    dword  m_48;                // +0x048
    int    m_enabled;           // +0x04C
    int    m_50;                // +0x050
    byte   pad_054[0x10];       // +0x054 .. +0x063
    dword  m_64;                // +0x064
    dword  m_68;                // +0x068
    dword  m_6C;                // +0x06C
    int    m_70;                // +0x070
    void * m_font;              // +0x074
    int    m_fontSize;          // +0x078
    char   m_fontName[0x80];    // +0x07C .. +0x0FB
    char   m_title[0x80];       // +0x0FC .. +0x17B
};

class MenuButton : public MenuControl
{
public:
    MenuButton(void * owner);
    int Setup(int a2, RECT * rect, int a4, int a5, int a6, int a7);
    void SetState(int state);
    void SetEnabledState(int enabled);

    virtual void GetCallback();                             // slot 1 0xDF60
    virtual int Process(POINT * pt, int a3, int a4, int a5); // slot 2 0xE050
    virtual BOOL PointInRect(RECT * a, RECT * b);           // slot 3 0xE040
    virtual void SetActive(int v);                          // slot 4 0xE010

    int    unk_17C;             // +0x17C
    MENU_NOTIFY m_callback;     // +0x180
    int    m_dragX;             // +0x184
    int    m_dragY;             // +0x188
    int    m_dragging;          // +0x18C
    int    m_dragOffset;        // +0x190
    int    m_dragStep;          // +0x194
};

class MenuTextPanel : public MenuControl
{
public:
    MenuTextPanel();
    int Setup(int a2, RECT * rect, const char * fontName, int fontSize,
              int a6, int a7, int a8);                      // 0xE3D0
    int Layout(int mode, const char * text, int maxWidth);  // 0xE520

    using MenuControl::SetText;
    int SetText(char * text);                               // 0xE710
    int InputChar(unsigned int ch);                         // 0xE910
    int HandleKey(int key);                                 // 0xEA10
    int SetScroll(int value);                               // 0xE790

    virtual void GetCallback();                             // slot 1 0xE7A0
    virtual int Process(POINT * pt, int a3, int a4, int a5); // slot 2 0xEC60
    virtual void SetActive(int v);                          // slot 4 0xE8F0
    virtual void OnEvent();                                 // slot 5 0xEC30

    dword  m_17C;
    TEXT_LINE m_lines[512];     // +0x180
    int    m_lineCount;         // +0x1980
    int    m_cursor;            // +0x1984
    int    m_topLine;           // +0x1988
    int    m_visibleLines;      // +0x198C
    int    m_blinkState;        // +0x1990
    int    m_activeLine;        // +0x1994
    int    m_lineOffset;        // +0x1998
    char   m_text[0x1000];      // +0x199C
    char   m_maskedText[0x1000];// +0x299C
    int    m_clearFlag;         // +0x399C
    int    m_maxLen;            // +0x39A0
    int    m_mode;              // +0x39A4
    int    m_clickLine;         // +0x39A8
    int    m_lineHeight;        // +0x39AC
    int    m_maxHeight;         // +0x39B0 max line width
    int    m_scrollOffset;      // +0x39B4 input/scroll enabled
    int    m_measuredHeight;    // +0x39B8
    int    pad_39BC;            // +0x39BC
    int    m_redraw;            // +0x39C0
    dword  m_surface;           // +0x39C4
    int    pad_39C8;            // +0x39C8
    int    m_relayout;          // +0x39CC
    MENU_NOTIFY m_callback;     // +0x39D0
};

class MenuEditBox : public MenuControl
{
public:
    MenuEditBox();
    int Setup(int a2, RECT * rect, int a4, int a5, int a6); // 0x11580
    void UpdateScrollBar();                                 // 0x11620
    void SetPageSize(int a2);                               // 0x11740
    void SetScrollPos(int a2);                              // 0x11760
    void SetScrollRange(int a2, int a3, int a4);            // 0x117E0
    int Reset();                                            // 0x11540

    virtual void GetCallback();                             // slot 1 0xEEF0
    virtual int Process(POINT * pt, int a3, int a4, int a5); // slot 2 0x11840
    virtual void SetActive(int v);                          // slot 4 0x11610

    int unk_17C;                // +0x17C
    int unk_180;                // +0x180
    int m_scrollPos;            // +0x184
    int m_scrollMin;            // +0x188
    int m_scrollMax;            // +0x18C
    int m_thumbSize;            // +0x190
    int m_thumbPos;             // +0x194
    int m_pageSize;             // +0x198
    MenuButton * m_scrollUp;    // +0x19C
    MenuButton * m_scrollDown;  // +0x1A0
    int unk_1A4;                // +0x1A4
    int m_visible;              // +0x1A8
    int unk_1AC;                // +0x1AC
    int unk_1B0;                // +0x1B0
    int m_1B4;                  // +0x1B4
    int m_dirty;                // +0x1B8
};

#endif
