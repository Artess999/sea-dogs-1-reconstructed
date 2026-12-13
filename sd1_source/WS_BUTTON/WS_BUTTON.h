#ifndef _WS_BUTTON_H_
#define _WS_BUTTON_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// The v1 button widget: one 0x1000-byte text buffer, a background handle and a
// single texture. Object is 0x10F4 bytes.
class WS_BUTTON : public Entity
{
public:
    virtual dword Delete(dword free);
    virtual dword Init(void * api);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword a, dword b, dword c);
    virtual dword ProcessMessage(MESSAGE * message);

    void Draw();
    void Layout();
    void SetText(char * text);
    void Update();

    dword m_id;              // +0x004
    dword m_unused08;        // +0x008
    dword m_visible;         // +0x00C
    char  m_pad[0x74];       // +0x010 .. +0x083
    VAPI * m_api;            // +0x084
    SERVICE * m_service;     // +0x088
    char  m_data[0x1000];    // +0x08C .. +0x108B
    dword m_108C;            // +0x108C
    char  m_pad2[0x18];      // +0x1090 .. +0x10A7
    dword m_10A8;            // +0x10A8
    char  m_pad3[0x14];      // +0x10AC .. +0x10BF
    dword m_10C0;            // +0x10C0
    dword m_10C4;            // +0x10C4
    long  m_10C8[2];         // +0x10C8
    dword m_texture;         // +0x10D0
    char  m_pad4[0x10];      // +0x10D4 .. +0x10E3
    dword m_10E4;            // +0x10E4
    long  m_10E8;            // +0x10E8
    dword m_bg;              // +0x10EC
    dword m_10F0;            // +0x10F0
};

#endif
