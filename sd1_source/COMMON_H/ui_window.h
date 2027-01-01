#ifndef _UI_WINDOW_H_
#define _UI_WINDOW_H_

#include <windows.h>
#include "d_types.h"

#define UI_DIALOG_SLOT_TEXT_CAPACITY 128
#define UI_DIALOG_SLOT_TEXT_LONG_CAPACITY 256

#define UI_DIALOG_SLOT_COUNT 5
#define UI_DIALOG_SLOT_SURFACE_COUNT 4
class UI_WINDOW_BASE
{
public:
    UI_WINDOW_BASE()
    {
        m_active = 1;
        m_created = 0;
        m_backgroundSurface = -1;
        m_screenSurface = -1;
        m_redraw = 1;
        unk_040 = 0;
        m_canBringToFront = 0;
        m_modal = 0;
        unk_05C = 0;
        m_refresh = 1;
    }

    virtual void Create() = 0;
    virtual void Show() = 0;
    virtual int Activate();
    virtual int AlwaysOne();
    virtual int Update() = 0;
    virtual int MouseMove(int delta) = 0;
    virtual int Input(int event, int wParam, int lParam) = 0;
    virtual BOOL OnNotify(void *message);
    virtual void NoopArg(int value);

    virtual void Noop()
    {
    }

    int m_backgroundSurface;
    int m_screenSurface;
    dword unk_00C;
    dword m_created;
    dword m_active;
    int m_offsetX;
    int m_offsetY;
    dword unk_020;
    dword unk_024;
    dword unk_028;
    dword unk_02C;
    dword unk_030;
    dword unk_034;
    dword m_redraw;
    dword m_refresh;
    dword unk_040;

    RECT m_screenRect;

    dword m_canBringToFront;
    dword m_modal;
    dword unk_05C;
};

class CButton;
class CEdit;
class UI_2D;

typedef void(__fastcall *UI_WINDOW_CALLBACK)(dword arg, dword button);

struct UI_DIALOG_SLOT
{
    char m_text[UI_DIALOG_SLOT_TEXT_CAPACITY];
    char m_text1[UI_DIALOG_SLOT_TEXT_LONG_CAPACITY];
    int m_x;
    int m_y;
    byte pad_188[8];
    int m_type;
    int m_surfaces[UI_DIALOG_SLOT_SURFACE_COUNT];
    byte pad_1A4[0x28];
    CButton *m_widget;
};

class UI_DIALOG_WINDOW : public UI_WINDOW_BASE
{
public:
    UI_DIALOG_WINDOW();
    ~UI_DIALOG_WINDOW();

    virtual void Create();
    virtual void Show();
    virtual int Activate();
    virtual int Update();
    virtual int MouseMove(int delta);
    virtual int Input(int event, int wParam, int lParam);
    virtual BOOL OnNotify(void *message);

    void OpenDialog(int image, char *source, int callbackData, int flags, int callback);

    UI_DIALOG_SLOT m_slots[UI_DIALOG_SLOT_COUNT];
    int m_buttonOrder[UI_DIALOG_SLOT_COUNT];
    int m_currentButton;
    int m_buttonCount;
    UI_2D *m_ui2d;
    CEdit *m_editControl;
    int m_frameImage;

    RECT m_frameRect;

    dword m_callbackData;
    dword m_dialogFlags;
    UI_WINDOW_CALLBACK m_callback;
};

#endif
