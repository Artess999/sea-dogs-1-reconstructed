#ifndef _UI_PANEL_H_
#define _UI_PANEL_H_

#include <windows.h>
#include "d_types.h"

// Shared 0x60-byte panel base with the 10-slot panel interface used by MAP and
// STATUS. In STATUS the base is abstract (the five panel operations are pure)
// so derived constructors do not store the base vtable; MAP's reference base is
// concrete with default slot bodies, selected by UI_PANEL_CONCRETE before
// including this header. Default virtual bodies that differ per module stay
// module-local (STATUS defines Stop/Ready/ProcessMessage(LPBYTE)/v8 in
// z_late.cpp; MAP provides its own defaults here under the switch).
class UI_PANEL
{
public:
    UI_PANEL()
    {
        m_stopRequested = 1;
        m_initialized = 0;
        m_backgroundSurface = -1;
        m_canvasSurface = -1;
        m_redraw = 1;
        unk_40 = 0;
        m_canBringToFront = 0;
        m_modal = 0;
        unk_5C = 0;
        m_rebuild = 1;
    }

#ifdef UI_PANEL_CONCRETE
    virtual void Init()
    {
    }  // slot 0

    virtual void Start()
    {
    }  // slot 1

    virtual BOOL Stop()  // slot 2
    {
        m_stopRequested = 1;
        return 1;
    }

    virtual BOOL Ready()  // slot 3
    {
        return 1;
    }

    virtual BOOL Realize()  // slot 4
    {
        return 1;
    }

    virtual BOOL Execute(DWORD DeltaTime)  // slot 5
    {
        return 1;
    }

    virtual BOOL ProcessMessage(LPBYTE pMData)  // slot 7
    {
        return 1;
    }

    virtual BOOL ProcessMessage(DWORD iMsg, DWORD wParam, DWORD lParam)  // slot 6
    {
        return 1;
    }

    // Slots 8/9 are empty default stubs: no override, caller, or reference
    // name evidence, so the numbered placeholders stay.
    virtual void v8(dword value)
    {
    }  // slot 8
#else
    virtual void Init() = 0;                     // slot 0
    virtual void Start() = 0;                    // slot 1
    virtual BOOL Stop();                         // slot 2
    virtual BOOL Ready();                        // slot 3
    virtual BOOL Realize() = 0;                  // slot 4
    virtual BOOL Execute(DWORD DeltaTime) = 0;   // slot 5
    virtual BOOL ProcessMessage(LPBYTE pMData);  // slot 7
    virtual BOOL ProcessMessage(DWORD iMsg, DWORD wParam,
                                DWORD lParam) = 0;  // slot 6

    // Slots 8/9 are empty default stubs: no override, caller, or reference
    // name evidence, so the numbered placeholders stay.
    virtual void v8(dword);  // slot 8
#endif

    virtual void v9()
    {
    }  // slot 9

    int m_backgroundSurface;  // +0x04
    int m_canvasSurface;      // +0x08
    int unk_0C;               // +0x0C
    int m_initialized;        // +0x10
    int m_stopRequested;      // +0x14
    int m_offsetX;            // +0x18
    int m_offsetY;            // +0x1C
    int unk_20;               // +0x20
    int unk_24;               // +0x24
    int unk_28;               // +0x28
    int unk_2C;               // +0x2C
    int unk_30;               // +0x30
    int unk_34;               // +0x34
    int m_redraw;             // +0x38
    int m_rebuild;            // +0x3C
    int unk_40;               // +0x40
    RECT m_screenRect;        // +0x44 .. +0x53
    int m_canBringToFront;    // +0x54
    int m_modal;              // +0x58
    int unk_5C;               // +0x5C
};

#endif
