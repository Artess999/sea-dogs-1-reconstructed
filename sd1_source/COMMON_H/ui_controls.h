#ifndef _UI_CONTROLS_H_
#define _UI_CONTROLS_H_

#include <windows.h>
#include "d_types.h"
#include "api2d.h"
#include "ui_types.h"

#ifndef UI_FONT_TYPE
#error "Define UI_FONT_TYPE before including ui_controls.h"
#endif

typedef void (__fastcall *UI_NOTIFY)(void * sender, dword user);

class CControl
{
public:
    CControl();
    ~CControl();

    virtual void SetTitle(const char * text);                // slot 0
    virtual void Update() {}                                 // slot 1
    virtual dword ProcessMessage(int * point, dword event,
                                 dword x, dword y);          // slot 2
    virtual dword PointInRect(int * point, int * rect);      // slot 3
    virtual void SetEnabled(dword enabled);                  // slot 4
    virtual void OnNotify() {}                               // slot 5
    virtual dword SetWidth(dword width);                     // slot 6
    virtual dword OffsetRect(int dx, int dy);                // slot 7

    union { void *m_owner; API2D *m_api2d_04; };  // +0x004
    int   m_type;                // +0x008
    RECT  m_rect;                // +0x00C
    int   m_1C;                  // +0x01C
    int   m_20;                  // +0x020
    int   m_24;                  // +0x024
    int   m_28;                  // +0x028
    dword m_color;               // +0x02C
    dword m_unk30;               // +0x030
    dword m_btnColors[4];        // +0x034 .. +0x043
    dword m_44;                  // +0x044
    dword m_48;                  // +0x048
    int   m_enabled;             // +0x04C
    int   m_50;                  // +0x050
    dword m_btnSurfaces[4];      // +0x054 .. +0x063
    dword m_64;                  // +0x064
    dword m_68;                  // +0x068
    dword m_6C;                  // +0x06C
    int   m_70;                  // +0x070
    UI_FONT_TYPE *m_font;        // +0x074
    int   m_fontSize;            // +0x078
    char  m_fontName[0x80];      // +0x07C .. +0x0FB
    char  m_title[0x80];         // +0x0FC .. +0x17B
};

class CButton : public CControl
{
public:
    CButton(API2D * api2d);

    int  Setup(dword id, RECT * rect, dword a4, dword a5,
               dword callback, dword user);
    void SetState(int a2);
    virtual void Update();                                    // slot 1
    virtual dword ProcessMessage(int * point, dword event,
                                 dword x, dword y);          // slot 2
    virtual dword PointInRect(int * point, int * rect);      // slot 3
    virtual void SetEnabled(dword enabled);                  // slot 4

    union { dword unk_17C; dword m_17C; };             // +0x17C
    union { UI_NOTIFY m_callback; UI_NOTIFY m_180; };  // +0x180 callback
    union { int m_dragX; dword m_184; };               // +0x184
    union { int m_dragY; dword m_188; };               // +0x188
    union { int m_dragging; dword m_18C; };            // +0x18C
    union { int m_dragOffset; dword m_190; };          // +0x190
    union { int m_dragStep; dword m_194; };            // +0x194
};

class CEdit : public CControl
{
public:
    CEdit();

    int  Setup(dword a2, RECT * rect, const char * fontName, int fontSize,
               dword surface, void * callback, void * user);
    int  Layout(int mode, const char * text, int maxHeight);
    void SetText(const char * text);
    int  SetText(int value);
    int SetInputEnabled(int value);
    virtual void Update();                                    // slot 1
    virtual dword ProcessMessage(int * point, dword event,
                                 dword x, dword y);          // slot 2
    virtual void SetEnabled(dword enabled);                  // slot 4
    virtual void OnNotify();                                 // slot 5

    int  InputChar(unsigned int ch);
    void HandleKey(int key);
    int  SetLineHeight(int a2);
    int  SetMaxLen(int a2);
    int  SetIntText(int a2);
    int  SetScrollOffset(int a2);

    dword  m_17C;
    TEXT_LINE m_lines[512];   // +0x180 .. +0x197F
    int   m_lineCount;
    int   m_cursor;
    int   m_topLine;
    int   m_visibleLines;
    int   m_blinkState;
    int   m_activeLine;
    int   m_lineOffset;
    char  m_text[0x1000];
    char  m_maskedText[0x1000];
    int   m_clearFlag;
    int   m_maxLen;
    int   m_mode;
    int   m_clickLine;
    int   m_lineHeight;
    int   m_maxHeight;
    int   m_scrollOffset;
    int   m_measuredHeight;
    int   pad_39BC;
    int   m_redraw;
    dword m_surface;
    int   pad_39C8;
    int   m_relayout;
    UI_NOTIFY m_callback;
};

#undef UI_FONT_TYPE

#endif
