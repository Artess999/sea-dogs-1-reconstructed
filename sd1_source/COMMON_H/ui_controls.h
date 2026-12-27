#ifndef _UI_CONTROLS_H_
#define _UI_CONTROLS_H_

#include <windows.h>
#include "d_types.h"
#include "api2d.h"
#include "ui_types.h"

class FONT;

class CControl
{
public:
    CControl();
    ~CControl();

    virtual void SetTitle(const char *text);  // slot 0

    virtual void Update()
    {
    }  // slot 1

    virtual dword ProcessMessage(int *point, dword event, dword x, dword y);  // slot 2
    virtual dword PointInRect(int *point, int *rect);                         // slot 3
    virtual void SetEnabled(dword enabled);                                   // slot 4

    virtual void OnNotify()
    {
    }  // slot 5

    virtual dword SetWidth(dword width);       // slot 6
    virtual dword OffsetRect(int dx, int dy);  // slot 7

    API2D *m_api2d;  // +0x004

    int m_type;              // +0x008
    RECT m_rect;             // +0x00C
    int m_id;                // +0x01C
    int m_state;             // +0x020
    int m_result;            // +0x024
    int m_flags;             // +0x028
    dword m_color;           // +0x02C
    dword m_shadowColor;     // +0x030
    dword m_btnColors[4];    // +0x034 .. +0x043
    dword m_userData;        // +0x044
    dword m_dragAccum;       // +0x048
    int m_enabled;           // +0x04C
    int m_inputActive;       // +0x050
    dword m_btnSurfaces[4];  // +0x054 .. +0x063
    dword m_lastEvent;       // +0x064
    dword m_lastWParam;      // +0x068
    dword m_lastLParam;      // +0x06C
    int m_stepSize;          // +0x070
    FONT *m_font;            // +0x074
    int m_fontSize;          // +0x078
    char m_fontName[0x80];   // +0x07C .. +0x0FB
    char m_title[0x80];      // +0x0FC .. +0x17B
};

class CButton : public CControl
{
public:
    CButton(API2D *api2d);

    int Setup(dword id, RECT *rect, dword state, dword flags, UI_NOTIFY callback, dword user);
    void SetState(int state);
    void SetEnabledState(int enabled);
    virtual void Update();                                                    // slot 1
    virtual dword ProcessMessage(int *point, dword event, dword x, dword y);  // slot 2
    virtual dword PointInRect(int *point, int *rect);                         // slot 3
    virtual void SetEnabled(dword enabled);                                   // slot 4

    dword unk_17C;         // +0x17C
    UI_NOTIFY m_callback;  // +0x180 callback
    int m_dragX;           // +0x184
    int m_dragY;           // +0x188
    int m_dragging;        // +0x18C
    int m_dragOffset;      // +0x190
    int m_dragStep;        // +0x194
};

class CScrollBar : public CControl
{
public:
    CScrollBar();
    int Reset();
    int Setup(int id, RECT *rect, int pageSize, UI_NOTIFY callback, dword user);
    void UpdateScrollBar();
    void SetPageSize(int pageSize);
    void SetScrollPos(int scrollPos);
    void SetScrollRange(int scrollPos, int scrollMin, int scrollMax);

    virtual void Update();                                                    // slot 1
    virtual dword ProcessMessage(int *point, dword event, dword x, dword y);  // slot 2
    virtual void SetEnabled(dword enabled);                                   // slot 4

    int unk_17C;            // +0x17C
    int unk_180;            // +0x180
    int m_scrollPos;        // +0x184
    int m_scrollMin;        // +0x188
    int m_scrollMax;        // +0x18C
    int m_thumbSize;        // +0x190
    int m_thumbPos;         // +0x194
    int m_pageSize;         // +0x198
    CButton *m_scrollUp;    // +0x19C
    CButton *m_scrollDown;  // +0x1A0
    int unk_1A4;            // +0x1A4
    int m_visible;          // +0x1A8
    int unk_1AC;            // +0x1AC
    int unk_1B0;            // +0x1B0
    UI_NOTIFY m_callback;   // +0x1B4
    int m_dirty;            // +0x1B8
};

class CEdit : public CControl
{
public:
    CEdit();

    int Setup(dword id, RECT *rect, const char *fontName, int fontSize, dword surface, UI_NOTIFY callback, dword user);
    int Layout(int mode, const char *text, int maxHeight);
    void SetText(const char *text);
    int SetInputEnabled(int value);
    virtual void Update();                                                    // slot 1
    virtual dword ProcessMessage(int *point, dword event, dword x, dword y);  // slot 2
    virtual void SetEnabled(dword enabled);                                   // slot 4
    virtual void OnNotify();                                                  // slot 5

    int InputChar(unsigned int ch);
    void HandleKey(int key);
    int SetLineHeight(int lineHeight);
    int SetMaxLen(int maxLen);
    void SetIntText(int value);

    dword m_tag;
    TEXT_LINE m_lines[512];  // +0x180 .. +0x197F
    int m_lineCount;
    int m_cursor;
    int m_topLine;
    int m_visibleLines;
    int m_blinkState;
    int m_activeLine;
    int m_lineOffset;
    char m_text[0x1000];
    char m_maskedText[0x1000];
    int m_clearFlag;
    int m_maxLen;
    int m_mode;
    int m_clickLine;
    int m_lineHeight;
    int m_maxWidth;
    int m_inputEnabled;
    int m_measuredHeight;
    int pad_39BC;
    int m_redraw;
    dword m_surface;
    int pad_39C8;
    int m_relayout;
    UI_NOTIFY m_callback;
};

#endif
