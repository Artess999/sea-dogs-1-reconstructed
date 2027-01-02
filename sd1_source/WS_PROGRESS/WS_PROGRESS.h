#ifndef _WS_PROGRESS_H_
#define _WS_PROGRESS_H_

#include "d_types.h"
#include "face.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

#define WS_PROGRESS_TEXT_CAPACITY 256

class PLAYER;

class WS_PROGRESS : public Entity
{
public:
    WS_PROGRESS();
    virtual ~WS_PROGRESS()
    {
        if (m_api && (long)m_child > 0)
        {
            (VAPI_SEND_COMMAND_OF(m_api))(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_child, 0);
        }
    }

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(dword, dword, dword);
    virtual long ProcessMessage(LPBYTE pData);

    void BuildBox(RECT_F rect, WS_BOX *out);
    void Draw();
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
    dword unk_8C;
    char m_text[WS_PROGRESS_TEXT_CAPACITY];
    dword m_child;
    dword m_color;
    long m_direction;
    float m_value;
    dword unk_1A0;
    dword m_ready;
    dword m_flags;
    long m_width;
    long m_height;
    long m_texture;
    RECT_F m_rect;
    RECT_F m_fillRect;
    dword unk_1D8;
    dword unk_1DC;
    dword unk_1E0;
    long m_notifyOwner;
    dword unk_1E8;
    dword unk_1EC;
    dword m_user;
};

#endif
