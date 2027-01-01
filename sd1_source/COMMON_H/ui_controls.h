#ifndef _UI_CONTROLS_H_
#define _UI_CONTROLS_H_

#include <windows.h>
#include "d_types.h"
#include "api2d.h"
#include "ui_types.h"

#define UI_EDIT_LINE_CAPACITY 512

#define UI_CONTROL_BUTTON_SURFACE_COUNT 4

#define UI_CONTROL_FONT_NAME_CAPACITY 128
#define UI_CONTROL_TITLE_CAPACITY 128
#define UI_EDIT_TEXT_CAPACITY 4096

#define UI_CONTROL_BUTTON_COLOR_COUNT 4
class FONT;

class CControl
{
public:
    CControl();
    ~CControl();

    virtual void SetTitle(const char *text);

    virtual void Update()
    {
    }

    virtual dword ProcessMessage(int *point, dword event, dword x, dword y);
    virtual dword PointInRect(int *point, int *rect);
    virtual void SetEnabled(dword enabled);

    virtual void OnNotify()
    {
    }

    virtual dword SetWidth(dword width);
    virtual dword OffsetRect(int dx, int dy);

    API2D *m_api2d;

    int m_type;
    RECT m_rect;
    int m_id;
    int m_state;
    int m_result;
    int m_flags;
    dword m_color;
    dword m_shadowColor;
    dword m_btnColors[UI_CONTROL_BUTTON_COLOR_COUNT];
    dword m_userData;
    dword m_dragAccum;
    int m_enabled;
    int m_inputActive;
    int m_btnSurfaces[UI_CONTROL_BUTTON_SURFACE_COUNT];
    dword m_lastEvent;
    dword m_lastWParam;
    dword m_lastLParam;
    int m_stepSize;
    FONT *m_font;
    int m_fontSize;
    char m_fontName[UI_CONTROL_FONT_NAME_CAPACITY];
    char m_title[UI_CONTROL_TITLE_CAPACITY];
};

class CButton : public CControl
{
public:
    CButton(API2D *api2d);

    int Setup(dword id, RECT *rect, dword state, dword flags, UI_NOTIFY callback, dword user);
    void SetState(int state);
    void SetEnabledState(int enabled);
    virtual void Update();
    virtual dword ProcessMessage(int *point, dword event, dword x, dword y);
    virtual dword PointInRect(int *point, int *rect);
    virtual void SetEnabled(dword enabled);

    dword unk_17C;
    UI_NOTIFY m_callback;
    int m_dragX;
    int m_dragY;
    int m_dragging;
    int m_dragOffset;
    int m_dragStep;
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

    virtual void Update();
    virtual dword ProcessMessage(int *point, dword event, dword x, dword y);
    virtual void SetEnabled(dword enabled);

    int unk_17C;
    int unk_180;
    int m_scrollPos;
    int m_scrollMin;
    int m_scrollMax;
    int m_thumbSize;
    int m_thumbPos;
    int m_pageSize;
    CButton *m_scrollUp;
    CButton *m_scrollDown;
    int unk_1A4;
    int m_visible;
    int unk_1AC;
    int unk_1B0;
    UI_NOTIFY m_callback;
    int m_dirty;
};

class CEdit : public CControl
{
public:
    CEdit();

    int Setup(dword id, RECT *rect, const char *fontName, int fontSize, dword surface, UI_NOTIFY callback, dword user);
    int Layout(int mode, const char *text, int widthLimit);
    void SetText(const char *text);
    int SetInputEnabled(int value);
    virtual void Update();
    virtual dword ProcessMessage(int *point, dword event, dword x, dword y);
    virtual void SetEnabled(dword enabled);
    virtual void OnNotify();

    int InputChar(unsigned int ch);
    void HandleKey(int key);
    int SetLineHeight(int lineHeight);
    int SetMaxLen(int maxLen);
    void SetIntText(int value);

    dword m_tag;
    TEXT_LINE m_lines[UI_EDIT_LINE_CAPACITY];
    int m_lineCount;
    int m_cursor;
    int m_topLine;
    int m_visibleLines;
    int m_blinkState;
    int m_activeLine;
    int m_lineOffset;
    char m_text[UI_EDIT_TEXT_CAPACITY];
    char m_maskedText[UI_EDIT_TEXT_CAPACITY];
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
    int m_surface;
    int pad_39C8;
    int m_relayout;
    UI_NOTIFY m_callback;
};

#endif
