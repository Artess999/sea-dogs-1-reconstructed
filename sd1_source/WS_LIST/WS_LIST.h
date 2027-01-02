#ifndef _WS_LIST_H_
#define _WS_LIST_H_

#include <windows.h>
#include "d_types.h"
#include "face.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

struct ENGINE_FONT_DATA;

enum
{
    WS_LIST_ROW_CAPACITY = 2048,
    WS_LIST_ITEM_TEXT_CAPACITY = 64
};

class WS_LIST : public Entity
{
public:
    WS_LIST();
    virtual ~WS_LIST()
    {
        if ((long)m_bg > 0)
            (VAPI_SEND_COMMAND_OF(m_api))(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_bg, 0);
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

    dword m_id;
    dword m_unused08;
    dword m_visible;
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
    char m_items[WS_LIST_ROW_CAPACITY][WS_LIST_ITEM_TEXT_CAPACITY];
    RECT_F m_rowRects[WS_LIST_ROW_CAPACITY];
    RECT_F m_rect;
    RECT_F m_normRect;
    float m_rowHeight;
    dword m_bg;
    dword m_flags;
    long m_texNormal;
    dword m_unused25C;
    dword m_notifyId;
    void *m_owner;
    long m_dragY;
    dword m_dragScroll;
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
};

#endif
