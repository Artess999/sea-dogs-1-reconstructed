#ifndef _MENU_W_CREDITS_H_
#define _MENU_W_CREDITS_H_

#include "MENU.h"
#include "ui_types.h"

struct MENU_KEY_LINE
{
    int m_type;
    int m_defaultKey;
    int m_defaultAltKey;
    int m_primaryKey;
    int m_secondaryKey;
};

class MenuKeyTable
{
public:
    MENU_KEY_LINE *GetLineAt(int index);

    byte m_header[0x104];
    MENU_KEY_LINE m_lines[MENU_KEY_LINE_CAPACITY];
};

class CreditsWindow : public UI_WINDOW_BASE
{
public:
    CreditsWindow();
    ~CreditsWindow();

    virtual void Create();
    virtual void Show();
    virtual int Update();
    virtual int MouseMove(int delta);
    virtual int Input(int msg, int wParam, int lParam);
    UI_FORMAT m_lines[MENU_CREDITS_LINE_CAPACITY];
    MENU_UI_SLOT m_buttonSlots[MENU_BUTTON_SLOT_COUNT];
    MENU_UI_SLOT m_titles[MENU_TITLE_SLOT_CAPACITY];
    UI_2D *m_ui2d;
    RECT m_viewRect;
    int m_scrollPause;
    int m_defaultDy;
    int m_totalHeight;
    int m_contentSurface;
    float m_scrollPos;
    float m_scrollDiv;
    int m_scrollBack;
    int m_scrollForward;
};

void __fastcall CreditsWindowButtonNotify(CButton *button, CreditsWindow *window);

#endif
