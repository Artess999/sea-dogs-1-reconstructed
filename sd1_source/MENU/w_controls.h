#ifndef _MENU_W_CONTROLS_H_
#define _MENU_W_CONTROLS_H_

#include "MENU.h"
#include "idf.h"
#include "MENU_idf.h"

#define MENU_KEY_FIELD_CAPACITY 256
#define MENU_KEY_GROUP_COUNT 6
#define MENU_KEY_GROUP_ITEM_COUNT 48

#define MENU_CONTROL_TEXT_CAPACITY 256
#define MENU_CONTROL_FONT_CAPACITY 64

struct MENU_CONTROL_ENTRY
{
    char text[MENU_CONTROL_TEXT_CAPACITY];
    RECT rect;
    int x;
    int y;
    char fontName[MENU_CONTROL_FONT_CAPACITY];
    int fontSize;
    int flags;
    dword color;
    int code;
    int keyIndex;
};

struct MENU_KEY_GROUP
{
    int surface;
    RECT rect;
    int count;
    MENU_CONTROL_ENTRY items[MENU_KEY_GROUP_ITEM_COUNT];
};

class KeyControlsWindow : public MenuScreenBase
{
public:
    KeyControlsWindow();
    ~KeyControlsWindow();

    virtual void Create();
    virtual void Show();
    virtual int Update();
    virtual int Input(int msg, int wParam, int lParam);
    void BuildControls();
    void SelectItem(int group, int item, int highlight);
    int HitTest(POINT *point);
    void RenderItem(int group, int item);
    void ClampScroll();
    void RestoreDefaults();
    void SaveControls();

    dword unk_8684;
    int m_overlaySurface;
    int m_editing;
    dword unk_8690[2];
    MENU_KEY_GROUP m_groups[MENU_KEY_GROUP_COUNT];
    IDF_FIELD m_keyFields[MENU_KEY_FIELD_CAPACITY];
    RECT m_controlsRect;
    dword unk_2A4B8[2];
    int m_captureGroup;
    int m_captureItem;
    CEdit *m_descControl;
    CEdit *m_keysControl;
    dword unk_2A4D0;
    int m_scrollY;
    int m_contentHeight;
    int m_selectedGroup;
    int m_selectedItem;
};

void __fastcall KeyControlsButtonNotify(CButton *button, KeyControlsWindow *window);

#endif
