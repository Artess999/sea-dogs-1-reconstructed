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

#endif
