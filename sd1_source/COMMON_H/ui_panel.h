#ifndef _UI_PANEL_H_
#define _UI_PANEL_H_

#include <windows.h>
#include "d_types.h"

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
    }

    virtual void Start()
    {
    }

    virtual BOOL Stop()
    {
        m_stopRequested = 1;
        return 1;
    }

    virtual BOOL Ready()
    {
        return 1;
    }

    virtual BOOL Realize()
    {
        return 1;
    }

    virtual BOOL Execute(DWORD DeltaTime)
    {
        return 1;
    }

    virtual BOOL ProcessMessage(LPBYTE pMData)
    {
        return 1;
    }

    virtual BOOL ProcessMessage(DWORD iMsg, DWORD wParam, DWORD lParam)
    {
        return 1;
    }

    virtual void v8(dword value)
    {
    }
#else
    virtual void Init() = 0;
    virtual void Start() = 0;
    virtual BOOL Stop();
    virtual BOOL Ready();
    virtual BOOL Realize() = 0;
    virtual BOOL Execute(DWORD DeltaTime) = 0;
    virtual BOOL ProcessMessage(LPBYTE pMData);
    virtual BOOL ProcessMessage(DWORD iMsg, DWORD wParam, DWORD lParam) = 0;

    virtual void v8(dword);
#endif

    virtual void v9()
    {
    }

    int m_backgroundSurface;
    int m_canvasSurface;
    int unk_0C;
    int m_initialized;
    int m_stopRequested;
    int m_offsetX;
    int m_offsetY;
    int unk_20;
    int unk_24;
    int unk_28;
    int unk_2C;
    int unk_30;
    int unk_34;
    int m_redraw;
    int m_rebuild;
    int unk_40;
    RECT m_screenRect;
    int m_canBringToFront;
    int m_modal;
    int unk_5C;
};

#endif
