#ifndef _WS_SLIDER_H_
#define _WS_SLIDER_H_

#include <string.h>
#include <windows.h>
#include "d_types.h"
#include "entity.h"
#include "face.h"
#include "message.h"
#include "service.h"
#include "vapi.h"

#define WS_SLIDER_TEXT_CAPACITY 256

class PLAYER;

class WS_SLIDER : public Entity
{
public:
    WS_SLIDER()
    {
        m_api = 0;
        m_service = 0;
        m_drag = -1;
        m_knobX = 0;
        m_dragOffset = 0;
        m_ready = 0;
        memset(&m_rect, 0, sizeof(m_rect));
        memset(&m_fillRect, 0, sizeof(m_fillRect));
        m_child = 0;
        m_notifyOwner = 0;
    }

    virtual ~WS_SLIDER()
    {
        if ((long)m_child > 0 && m_api)
        {
            (VAPI_SEND_COMMAND_OF(m_api))(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_child, 0);
        }
    }

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(dword msg, dword, dword);
    virtual long ProcessMessage(LPBYTE pData);

    void BuildBox(RECT_F rect, RECT_F uv, WS_BOX *out);
    void Draw();
    dword SetValue(long value);
    void TrackPoint(POINT *point);
    void SetText();

    dword m_id;
    dword m_serviceId;
    dword m_visible;
    long m_handle;
    dword m_configId;
    dword m_active;
    dword unk_1C;
    dword m_refId;
    dword unk_24;
    dword m_level;
    byte pad_02C[0x08];
    long m_linkId;
    byte pad_038[0x08];
    dword m_categoryFlags;
    byte pad_044[0x0C];
    PLAYER *m_owner;
    byte pad_054[0x28];
    dword unk_7C;
    byte pad_080[0x04];
    VAPI *m_api;
    SERVICE *m_service;
    long m_margin;
    long m_handleW;
    dword unk_94;
    dword unk_98;
    long m_drag;
    long m_value;
    long m_min;
    long m_max;
    dword unk_AC;
    long m_knobX;
    long m_dragOffset;
    dword unk_B8;
    dword m_ready;
    dword m_flags;
    long m_width;
    long m_height;
    long m_texture;
    RECT_F m_rect;
    RECT_F m_fillRect;
    dword unk_F0;
    dword unk_F4;
    dword unk_F8;
    dword m_notifyId;
    dword unk_100;
    dword m_child;
    void *m_notifyOwner;
};

#endif
