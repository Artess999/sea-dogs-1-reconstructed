#ifndef _WS_VCHECK_H_
#define _WS_VCHECK_H_

#include "d_types.h"
#include "ui_types.h"
#include "face.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

#define WS_SELECTION_ITEM_COUNT 64
#define WS_SELECTION_TEXT_CAPACITY 64

class WS_VCHECK : public Entity
{
public:
    WS_VCHECK();

    virtual ~WS_VCHECK()
    {
        if ((long)m_bg > 0 && m_api)
        {
            (VAPI_SEND_COMMAND_OF(m_api))(m_api, MSG_ENGINE_DELETE_ENTITY, 0, (dword)m_bg, 0);
        }
    }
    virtual BOOL Init(void *api);
    virtual long Realize(dword deltaTime, long viewportCode);
    virtual long ProcessMessage(dword msg, dword wparam, dword lparam);
    virtual long ProcessMessage(LPBYTE pData);

    void DrawList();
    void Layout(long index);

    dword m_id;
    dword m_unused08;
    dword m_visible;
    char m_pad[0x74];
    VAPI *m_api;
    SERVICE *m_service;
    TEXTURED_FACE m_face[TEXTURED_QUAD_FACE_COUNT];
    long m_font;
    long m_fontDim;
    long m_count;
    long m_current;
    byte m_data[WS_SELECTION_ITEM_COUNT][WS_SELECTION_TEXT_CAPACITY];
    RECT_F m_pos[WS_SELECTION_ITEM_COUNT];
    byte m_checked[WS_SELECTION_ITEM_COUNT];
    RECT_F m_area;
    RECT_F m_clip;
    float m_rowHeight;
    void *m_bg;
    dword m_flags;
    long m_texture;
    float m_lastWidth;
    dword m_target;
    void *m_handle;
};

#endif
