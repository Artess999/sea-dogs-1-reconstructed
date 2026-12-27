#ifndef _UI_WINDOW_H_
#define _UI_WINDOW_H_

#include <windows.h>
#include "d_types.h"

// Shared 0x60-byte window base with the 10-slot screen interface used by MENU,
// RANSACK and TOWN. The screen windows in all three modules derive from this
// abstract base; default Activate/OnNotify bodies live in MENU, while each
// module defines its own AlwaysOne/NoopArg copies where the reference emits them.
class UI_WINDOW_BASE
{
public:
    UI_WINDOW_BASE()
    {
        m_active = 1;
        m_created = 0;
        m_backgroundSurface = 0xFFFFFFFF;
        m_screenSurface = 0xFFFFFFFF;
        m_redraw = 1;
        unk_040 = 0;
        m_canBringToFront = 0;
        m_modal = 0;
        unk_05C = 0;
        m_refresh = 1;
    }

    virtual void Create() = 0;                                 // slot 0
    virtual void Show() = 0;                                   // slot 1
    virtual int Activate();                                    // slot 2
    virtual int AlwaysOne();                                   // slot 3
    virtual int Update() = 0;                                  // slot 4
    virtual int MouseMove(int delta) = 0;                      // slot 5
    virtual int Input(int event, int wParam, int lParam) = 0;  // slot 6
    virtual BOOL OnNotify(void *message);                      // slot 7
    virtual void NoopArg(int value);                           // slot 8

    virtual void Noop()
    {
    }  // slot 9

    dword m_backgroundSurface;  // +0x04
    dword m_screenSurface;      // +0x08
    dword unk_00C;              // +0x0C
    dword m_created;            // +0x10
    dword m_active;             // +0x14
    dword m_offsetX;            // +0x18
    dword m_offsetY;            // +0x1C
    dword unk_020;              // +0x20
    dword unk_024;              // +0x24
    dword unk_028;              // +0x28
    dword unk_02C;              // +0x2C
    dword unk_030;              // +0x30
    dword unk_034;              // +0x34
    dword m_redraw;             // +0x38
    dword m_refresh;            // +0x3C
    dword unk_040;              // +0x40

    union
    {
        RECT m_screenRect;  // +0x44 .. +0x53

        struct
        {
            LONG m_rectLeft;
            LONG m_rectTop;
            LONG m_rectRight;
            LONG m_rectBottom;
        };
    };

    dword m_canBringToFront;  // +0x54
    dword m_modal;            // +0x58
    dword unk_05C;            // +0x5C
};

class CButton;
class CEdit;
class UI_2D;

// Button callback invoked by the shared message-box dialog window.
typedef void(__fastcall *UI_WINDOW_CALLBACK)(dword arg, dword button);

// One message-box button descriptor (0x1D0 bytes). The module layout helper
// fills the text/layout fields and stores the created button at +0x1CC; the
// dialog button notifier reads the per-state images.
struct UI_DIALOG_SLOT
{
    char m_text[0x80];    // +0x000 .. +0x07F button text ("txt:")
    char m_text1[0x100];  // +0x080 .. +0x17F alternate text ("txt1:")
    int m_x;              // +0x180 layout x offset
    int m_y;              // +0x184 layout y offset
    byte pad_188[8];      // +0x188 .. +0x18F
    int m_type;           // +0x190 "type:" index (-1 = none)
    int m_surfaces[4];    // +0x194 .. +0x1A3 normal/hover/pressed/disabled
    byte pad_1A4[0x28];   // +0x1A4 .. +0x1CB
    CButton *m_widget;    // +0x1CC created button control
};

// Shared message-box dialog window (0x9B4 bytes) used by RANSACK and TOWN.
// Each module provides its own method bodies and dialog layout helpers.
class UI_DIALOG_WINDOW : public UI_WINDOW_BASE
{
public:
    UI_DIALOG_WINDOW();
    ~UI_DIALOG_WINDOW();

    virtual void Create();                                 // slot 0
    virtual void Show();                                   // slot 1
    virtual int Activate();                                // slot 2
    virtual int Update();                                  // slot 4
    virtual int MouseMove(int delta);                      // slot 5
    virtual int Input(int event, int wParam, int lParam);  // slot 6
    virtual BOOL OnNotify(void *message);                  // slot 7

    void OpenDialog(int image, char *source, int callbackData, int flags, int callback);

    UI_DIALOG_SLOT m_slots[5];  // +0x060 .. +0x96F
    int m_buttonOrder[5];       // +0x970 .. +0x983 active button ids
    int m_currentButton;        // +0x984 index into m_buttonOrder
    int m_buttonCount;          // +0x988 active button count
    UI_2D *m_ui2d;              // +0x98C
    CEdit *m_editControl;       // +0x990 dialog text control
    dword m_frameImage;         // +0x994 created image handle (-1)

    union
    {
        RECT m_frameRect;  // +0x998 .. +0x9A7 dialog frame
        int m_frame[4];    // +0x998 .. +0x9A7 GetRectKey target
    };

    dword m_callbackData;           // +0x9A8 first callback argument
    dword m_dialogFlags;            // +0x9AC button/flag mask
    UI_WINDOW_CALLBACK m_callback;  // +0x9B0 button notify callback
};

#endif
