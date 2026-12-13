#ifndef _WS_PROGRESS_H_
#define _WS_PROGRESS_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

typedef dword (__cdecl * API_CMD)(void * api, dword cmd, dword a, dword b, dword c);
#define API_CMD_OF(iface) (((API_CMD *)*(void **)(iface))[0xB4 / 4])

// One face of a six-face box, same field order as the other WS modules.
struct WS_FACE
{
    float x;         // +0x00
    float y;         // +0x04
    float u;         // +0x08
    float v;         // +0x0C
    dword color;     // +0x10
    dword back;      // +0x14
    float a;         // +0x18
    float b;         // +0x1C
};

// The 0xC0-byte box the visible pass builds on the stack; the reference passes
// it to the widget's fill helper by pointer, not by value.
struct WS_BOX
{
    WS_FACE face[6];
};

// The v1 progress bar: a child edit control for the caption, one texture and
// one fill colour. Object is 0x1F4 bytes.
class WS_PROGRESS : public Entity
{
public:
    // Slot 0 is one in-class deleting destructor: derived vptr, the vapi 0xB4
    // unregister of the child, base vptr, then the optional free.
    virtual ~WS_PROGRESS()
    {
        if ((long)m_child > 0)
            (API_CMD_OF(m_api))(m_api, 0x0C, 0, m_child, 0);
    }

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword a, dword b, dword c);
    virtual dword ProcessMessage(MESSAGE * message);

    void BuildBox(RECT_F r, WS_BOX * out);
    void Draw();
    void SetText();

    dword m_id;              // +0x004
    dword m_unused08;        // +0x008
    dword m_visible;         // +0x00C
    char  m_pad[0x74];       // +0x010 .. +0x083
    VAPI * m_api;            // +0x084
    SERVICE * m_service;     // +0x088
    dword m_8C;              // +0x08C
    char  m_text[0x100];     // +0x090 .. +0x18F
    dword m_child;           // +0x190
    dword m_color;           // +0x194
    long  m_direction;       // +0x198
    float m_value;           // +0x19C
    dword m_1A0;             // +0x1A0
    dword m_ready;           // +0x1A4
    dword m_flags;           // +0x1A8
    long  m_width;           // +0x1AC
    long  m_height;          // +0x1B0
    dword m_texture;         // +0x1B4
    RECT_F m_rect;           // +0x1B8 .. +0x1C7
    RECT_F m_fillRect;       // +0x1C8 .. +0x1D7
    dword m_1D8;             // +0x1D8
    dword m_1DC;             // +0x1DC
    dword m_1E0;             // +0x1E0
    long  m_owner;           // +0x1E4
    dword m_1E8;             // +0x1E8
    dword m_1EC;             // +0x1EC
    dword m_user;            // +0x1F0
};

#endif
