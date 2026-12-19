#ifndef _RANSACK_WIDGET_H_
#define _RANSACK_WIDGET_H_

#include "RANSACK.h"

typedef void * (__fastcall *RANSACK_NOTIFY)(void * widget, dword user);

// Layout of one wrapped line (same layout as INTRODUCTION INTRO_LINE).
struct RANSACK_LINE
{
    const char * start;     // +0x00 start of the line in the text buffer
    int          count;     // +0x04 number of characters in the line
    int          width;     // +0x08 pixel width of the line
};

// Base UI control (vtable 0x10017218, object 0x17C bytes before derived
// fields; 8 virtual slots).
class RansackControl
{
public:
    RansackControl();
    ~RansackControl();

    virtual void SetText(const char * text);              // slot 0  0x1000A910
    virtual void GetCallback() {}                         // slot 1  0x10001680
    virtual int Process(POINT * pt, int a3, int a4, int a5); // slot 2 0x1000A950
    virtual BOOL PointInRect(RECT * a, RECT * b);         // slot 3  0x1000A970
    virtual void SetActive(int v);                         // slot 4  0x1000A960
    virtual void OnEvent() {}                             // slot 5  0x10001680
    virtual int SetSize(int v);                           // slot 6  0x1000A9B0
    virtual BOOL OffsetPosition(int dx, int dy);          // slot 7  0x1000A9C0

    void * m_owner;           // +0x004 (derived uses it as owner pointer)
    int    m_type;            // +0x008 initialized to -1
    RECT   m_rect;            // +0x00C .. +0x01B left/top/right/bottom
    int    m_1C;              // +0x01C initialized to -1
    int    m_20;              // +0x020 state (button hover/drag state)
    int    m_24;              // +0x024 pressed/highlight flag
    int    m_28;              // +0x028 style flags
    dword  m_color;           // +0x02C 0x00CEFFFF
    byte   pad_030[0x14];     // +0x030 .. +0x043
    dword  m_44;              // +0x044 callback user data
    dword  m_48;              // +0x048 drag/scroll accumulator
    int    m_enabled;         // +0x04C
    int    m_50;              // +0x050 follow-cursor flag
    byte   pad_054[0x10];     // +0x054 .. +0x063
    dword  m_64;              // +0x064 last message
    dword  m_68;              // +0x068 last wParam
    dword  m_6C;              // +0x06C last lParam
    int    m_70;              // +0x070 size/step (initialized to 80)
    RansackFont * m_font;     // +0x074 font manager
    int    m_fontSize;        // +0x078 font size
    char   m_fontName[0x80];  // +0x07C .. +0x0FB font face name
    char   m_title[0x80];     // +0x0FC .. +0x17B control title/text
};

// Button control (vtable 0x10017238, object 0x198 bytes).
class RansackButton : public RansackControl
{
public:
    RansackButton(void * owner);
    int Setup(int a2, RECT * rect, int a4, int a5, int a6, int a7);

    virtual void GetCallback();                           // slot 1  0x1000AAC0
    virtual int Process(POINT * pt, int a3, int a4, int a5); // slot 2 0x1000ABB0
    virtual BOOL PointInRect(RECT * a, RECT * b);         // slot 3  0x1000ABA0
    virtual void SetActive(int v);                         // slot 4  0x1000AB70

    void SetState(int state);                              // 0x1000AB00
    void SetEnabledState(int enabled);                     // 0x1000AB20

    int    unk_17C;           // +0x17C zeroed by ctor
    RANSACK_NOTIFY m_callback;// +0x180 callback invoked by GetCallback
    int    m_dragX;           // +0x184 drag offset X
    int    m_dragY;           // +0x188 drag offset Y
    int    m_dragging;        // +0x18C button held down
    int    m_dragOffset;      // +0x190 drag/scroll offset
    int    m_dragStep;        // +0x194 drag/scroll step
};

// Multi-line text panel (vtable 0x10017258, object 0x39D4 bytes).
class RansackTextPanel : public RansackControl
{
public:
    RansackTextPanel();
    int Setup(int a2, RECT * rect, const char * fontName, int fontSize,
              int a6, int a7, int a8);
    int Layout(int mode, const char * text, int maxWidth);

    using RansackControl::SetText;
    int SetText(char * text);                             // 0x1000B280
    int SetText(int value);                               // 0x1000B300
    int InputChar(unsigned int ch);                       // 0x1000B540
    int HandleKey(int key);                               // 0x1000B640
    int SetInputEnabled(int value);                       // 0x1000B3C0

    virtual void GetCallback();                           // slot 1  0x1000B3D0
    virtual int Process(POINT * pt, int a3, int a4, int a5); // slot 2 0x1000B890
    virtual void SetActive(int v);                         // slot 4  0x1000B520
    virtual void OnEvent();                               // slot 5  0x1000B860

    dword  m_17C;             // +0x17C
    RANSACK_LINE m_lines[512];// +0x180 .. +0x197F
    int    m_lineCount;       // +0x1980
    int    m_cursor;          // +0x1984
    int    m_topLine;         // +0x1988
    int    m_visibleLines;    // +0x198C
    int    m_blinkState;      // +0x1990
    int    m_activeLine;      // +0x1994
    int    m_lineOffset;      // +0x1998
    char   m_text[0x1000];    // +0x199C .. +0x299B
    char   m_maskedText[0x1000]; // +0x299C .. +0x399B
    int    m_clearFlag;       // +0x399C
    int    m_maxLen;          // +0x39A0
    int    m_mode;            // +0x39A4 0 normal, 1/2 masked/numeric
    int    m_clickLine;       // +0x39A8
    int    m_lineHeight;      // +0x39AC
    int    m_maxHeight;       // +0x39B0 max line width
    int    m_scrollOffset;    // +0x39B4 input/scroll flag
    int    m_measuredHeight;  // +0x39B8
    int    pad_39BC;          // +0x39BC
    int    m_redraw;          // +0x39C0
    dword  m_surface;         // +0x39C4
    int    pad_39C8;          // +0x39C8
    int    m_relayout;        // +0x39CC
    RANSACK_NOTIFY m_callback;// +0x39D0
};

#endif
