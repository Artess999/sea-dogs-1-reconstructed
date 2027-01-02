#ifndef _WS_SPIN_H_
#define _WS_SPIN_H_

#include <windows.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

class PLAYER;

class WS_SPIN : public Entity
{
public:
    WS_SPIN();
    virtual ~WS_SPIN()
    {
        if (!m_api)
        {
            return;
        }
        if ((long)m_unusedChild > 0)
            (VAPI_SEND_COMMAND_OF(m_api))(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_unusedChild, 0);
        if ((long)m_btnLeft > 0)
            (VAPI_SEND_COMMAND_OF(m_api))(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_btnLeft, 0);
        if ((long)m_btnRight > 0)
            (VAPI_SEND_COMMAND_OF(m_api))(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_btnRight, 0);
    }

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(dword, dword, dword);
    virtual long ProcessMessage(LPBYTE pData);

    void Layout();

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
    long m_value;
    long m_min;
    long m_max;
    dword m_btnLeft;
    dword m_btnRight;
    long m_edit;
    char pad_0A4[0x14];
    dword m_flags;
    RECT_F m_rect;
    dword unk_CC;
    dword unk_D0;
    dword m_ready;
    long m_screenW;
    long m_screenH;
    long m_texture;
    RECT_F m_screenRect;
    dword unk_F4;
    dword m_notifyId;
    dword m_unusedChild;
    VAPI *m_notifyOwner;
};

#endif
