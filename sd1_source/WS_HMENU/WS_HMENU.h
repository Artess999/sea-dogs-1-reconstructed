#ifndef _WS_HMENU_H_
#define _WS_HMENU_H_

#include "d_types.h"
#include "face.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

#define WS_HMENU_ROW_COUNT 32

#define WS_HMENU_ROW_TEXT_CAPACITY 256
#define WS_HMENU_SCREEN_SIZE_COMPONENT_COUNT 2
#define WS_HMENU_ROW_GAP_BYTES 20

struct ENGINE_FONT_DATA;

struct WS_ROW
{
    char text[WS_HMENU_ROW_TEXT_CAPACITY];
    float x;
    float width;
};

class WS_HMENU : public Entity
{
public:
    WS_HMENU();
    virtual ~WS_HMENU()
    {
        if (m_bg > 0 && m_api)
        {
            (VAPI_SEND_COMMAND_OF(m_api))(m_api, MSG_ENGINE_DELETE_ENTITY, 0, (dword)m_bg, 0);
        }
    }

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword deltaTime, long viewportCode);
    virtual long ProcessMessage(dword msg, dword wparam, dword lparam);
    virtual long ProcessMessage(LPBYTE pData);

    void Layout();

    dword m_id;
    dword m_unused08;
    dword m_visible;
    char m_pad[0x74];
    VAPI *m_api;
    SERVICE *m_service;
    ENGINE_FONT_DATA *m_widget;
    long m_count;
    long m_current;
    WS_ROW m_rows[WS_HMENU_ROW_COUNT];
    float m_top;
    float m_height;
    char unk_Pad2[WS_HMENU_ROW_GAP_BYTES];
    dword m_flags;
    RECT_F m_clip;
    long m_pressed;
    long m_inside;
    long unk_21D0;
    long m_ready;
    long m_size[WS_HMENU_SCREEN_SIZE_COMPONENT_COUNT];
    long m_texture;
    RECT_F m_rect;
    long unk_21F4;
    dword m_target;
    long m_bg;
    void *m_handle;
};

#endif
