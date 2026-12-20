#ifndef _WS_BUTTON_H_
#define _WS_BUTTON_H_

#include "d_types.h"
#include "face.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Typed cursor over the message payload starting at message->reserved.
union WS_BUTTON_MESSAGE_CURSOR
{
    dword *words;
    char *text;
    void **pointers;
    MESSAGE_PAYLOAD_RECT *rectPayload;
};

// One face of a six-face box, same field order as the other WS modules.
// slot 0x30 twice (three faces per call). SetBox takes the rectangle by value:
// the reference returns with `ret 10h`, with the box pointer in ecx via
// __fastcall and the rectangle as the leading stack argument.

void __fastcall SetBox(RECT_F r, WS_BOX *box);

// The v1 button widget: a 0x1000-byte text buffer, one background handle and one
// texture. Object is 0x10F4 bytes.
class WS_BUTTON : public Entity
{
public:
    // The reference's slot 0 is one 73-byte body: derived vptr, the vapi 0xB4
    // unregister, base vptr, then the optional free. The body lives in the class
    // so VC6 can splice it into ??_G instead of calling out.
    virtual ~WS_BUTTON()
    {
        if ((long)m_bg > 0)
            (VAPI_SEND_COMMAND_OF(m_api))(m_api, 0x0C, 0, m_bg, 0);
    }

    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword a, dword b);
    virtual dword ProcessMessage(dword a, dword b, dword c);
    virtual dword ProcessMessage(LPBYTE pData);

    void Update(RECT_F r, long a, long b, dword c);
    void SetText();

    dword m_id;           // +0x004
    dword m_unused08;     // +0x008
    dword m_visible;      // +0x00C
    char m_pad[0x74];     // +0x010 .. +0x083
    VAPI *m_api;          // +0x084
    SERVICE *m_service;   // +0x088
    char m_data[0x1000];  // +0x08C .. +0x108B
    dword m_108C;         // +0x108C
    char m_pad2[0x10];    // +0x1090 .. +0x109F
    long m_10A0;          // +0x10A0
    long m_10A4;          // +0x10A4
    dword m_10A8;         // +0x10A8
    RECT_F m_textRect;    // +0x10AC .. +0x10BB
    long m_10BC;          // +0x10BC
    dword m_10C0;         // +0x10C0
    dword m_10C4;         // +0x10C4
    long m_10C8;          // +0x10C8
    long m_10CC;          // +0x10CC
    dword m_texture;      // +0x10D0
    RECT_F m_rect;        // +0x10D4 .. +0x10E3
    dword m_10E4;         // +0x10E4
    long m_10E8;          // +0x10E8
    dword m_bg;           // +0x10EC
    void *m_10F0;         // +0x10F0
};

#endif
