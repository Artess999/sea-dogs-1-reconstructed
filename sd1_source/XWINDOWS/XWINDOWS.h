#ifndef _XWINDOWS_H_
#define _XWINDOWS_H_

#include <windows.h>
#include "d_types.h"
#include "face.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

struct ENGINE_FONT_DATA;

#define WS_BACKGROUND_HAS_CTOR
#include "ws_background_types.h"
#undef WS_BACKGROUND_HAS_CTOR

class WS_LIST : public XW_WIDGET
{
public:
    WS_LIST();

    virtual ~WS_LIST()
    {
        delete m_bgChild;
    }

    virtual BOOL Init(void *api);
    virtual long Realize(dword delta, long b);
    virtual long ProcessMessage(dword msg, dword wparam, dword lparam);
    virtual long ProcessMessage(LPBYTE pData);

    void Draw();
    void UpdateHoverFace(long index);
    void UpdateSelectedFace(long index);
    void LayoutArrows();
    void DrawArrows();

    char m_pad[0x74];
    VAPI *m_api;
    SERVICE *m_service;
    long m_texGray;
    long m_selected;
    TEXTURED_FACE m_faceNormal[6];
    TEXTURED_FACE m_faceSelected[6];
    long m_font;
    long m_fontDim;
    long m_count;
    long m_hover;
    long m_visibleRows;
    long m_first;
    char m_items[0x100][0x40];
    RECT_F m_rowRects[0x100];
    RECT_F m_rect;
    RECT_F m_normRect;
    float m_rowHeight;
    dword m_bg;
    dword m_flags;
    long m_texNormal;
    dword m_unused25C;
    dword m_notifyId;
    void *m_owner;
    long m_texArrowUp;
    long m_texArrowDn;
    RECT_F m_upRect;
    RECT_F m_downRect;
    TEXTURED_FACE m_arrowUpFace[6];
    TEXTURED_FACE m_arrowDnFace[6];
    long m_scrollUpPressed;
    long m_scrollDnPressed;
    long m_repeatCounter;
    long m_delayCounter;
    long m_inside;
    long m_enabled;
    ENGINE_FONT_DATA *m_widget;
    WS_BACKGROUND *m_bgChild;
};

class XWINDOWS : public XW_WIDGET
{
public:
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword a, long b);
    virtual long ProcessMessage(dword a, dword b, dword c);
    virtual long ProcessMessage(LPBYTE pData);

    dword RemoveItem(long id);
    dword MoveItem(long id);
    XW_WIDGET *CreateWidget(const char *name);

    char m_pad[0x74];
    VAPI *m_api;
    int m_map[0x100];
    XW_WIDGET *m_items[0x100];
    long m_count;
    long m_unknown88C;
};

#endif
