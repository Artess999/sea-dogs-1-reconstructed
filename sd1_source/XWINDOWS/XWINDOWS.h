#ifndef _XWINDOWS_H_
#define _XWINDOWS_H_

#include <windows.h>
#define XWINDOWS_SCREEN_SIZE_COMPONENT_COUNT 2
#include "d_types.h"
#include "face.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

struct ENGINE_FONT_DATA;

enum XWINDOWS_CAPACITY
{
    XWINDOWS_ROW_CAPACITY = 256,
    XWINDOWS_ITEM_TEXT_CAPACITY = 64,
    XWINDOWS_MAP_CELL_CAPACITY = 256,
    XWINDOWS_ITEM_CAPACITY = 256
};

#define WS_BACKGROUND_HAS_CTOR
#include "ws_background_types.h"

#define XWINDOWS_WIDGET_TYPE_COUNT 2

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
    virtual long Realize(dword delta, long viewportCode);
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
    TEXTURED_FACE m_faceNormal[TEXTURED_QUAD_FACE_COUNT];
    TEXTURED_FACE m_faceSelected[TEXTURED_QUAD_FACE_COUNT];
    long m_font;
    long m_fontDim;
    long m_count;
    long m_hover;
    long m_visibleRows;
    long m_first;
    char m_items[XWINDOWS_ROW_CAPACITY][XWINDOWS_ITEM_TEXT_CAPACITY];
    RECT_F m_rowRects[XWINDOWS_ROW_CAPACITY];
    RECT_F m_rect;
    RECT_F m_normRect;
    float m_rowHeight;
    dword m_bg;
    dword m_flags;
    long m_texNormal;
    dword unk_25C;
    dword m_notifyId;
    void *m_owner;
    long m_texArrowUp;
    long m_texArrowDn;
    RECT_F m_upRect;
    RECT_F m_downRect;
    TEXTURED_FACE m_arrowUpFace[TEXTURED_QUAD_FACE_COUNT];
    TEXTURED_FACE m_arrowDnFace[TEXTURED_QUAD_FACE_COUNT];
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
    virtual long Realize(dword deltaTime, long viewportCode);
    virtual long ProcessMessage(dword iMsg, dword wParam, dword lParam);
    virtual long ProcessMessage(LPBYTE pData);

    dword RemoveItem(long id);
    dword MoveItem(long id);
    XW_WIDGET *CreateWidget(const char *name);

    char m_pad[0x74];
    VAPI *m_api;
    int m_map[XWINDOWS_MAP_CELL_CAPACITY];
    XW_WIDGET *m_items[XWINDOWS_ITEM_CAPACITY];
    long m_count;
    long unk_88C;
};

#endif
