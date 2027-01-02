#ifndef _WS_BUTTON_H_
#define _WS_BUTTON_H_

#include "d_types.h"
#include "face.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

#define WS_BUTTON_TEXT_CAPACITY 4096
#define WS_BUTTON_STATE_GAP_BYTES 16

void __fastcall SetBox(RECT_F rect, WS_BOX *box);

class WS_BUTTON : public Entity
{
public:
    WS_BUTTON();
    virtual ~WS_BUTTON()
    {
        if ((long)m_bg > 0 && m_api)
        {
            (VAPI_SEND_COMMAND_OF(m_api))(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_bg, 0);
        }
    }

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword deltaTime, long viewportCode);
    virtual long ProcessMessage(dword iMsg, dword wParam, dword lParam);
    virtual long ProcessMessage(LPBYTE pData);

    void Update(RECT_F, long, long, dword);
    void SetText();

    dword m_id;
    dword unk_08;
    dword m_visible;
    char m_pad[0x74];
    VAPI *m_api;
    SERVICE *m_service;
    char m_data[WS_BUTTON_TEXT_CAPACITY];
    dword m_state;
    char unk_Pad2[WS_BUTTON_STATE_GAP_BYTES];
    long m_repeatDelay;
    long m_holdTime;
    dword m_flags;
    RECT_F m_textRect;
    long m_repeatStep;
    dword unk_10C0;
    dword m_ready;
    long m_screenWidth;
    long m_screenHeight;
    long m_texture;
    RECT_F m_rect;
    dword unk_10E4;
    long m_target;
    dword m_bg;
    void *m_handle;
};

#endif
