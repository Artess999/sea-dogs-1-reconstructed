#ifndef _WS_SLIDER_H_
#define _WS_SLIDER_H_

#include <windows.h>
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

// The 0xC0-byte box the visible pass builds on the stack.
struct WS_BOX
{
    WS_FACE face[6];
};

// The v1 slider: a horizontal track box and a vertical knob box over the
// rectangle the layout message normalised. Object is 0x10C bytes.
class WS_SLIDER : public Entity
{
public:
    // Slot 0 is one in-class deleting destructor: derived vptr, the vapi 0xB4
    // unregister of the child, base vptr, then the optional free.
    virtual ~WS_SLIDER()
    {
        if ((long)m_child > 0)
            (API_CMD_OF(m_api))(m_api, 0x0C, 0, m_child, 0);
    }

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword a, dword b, dword c);
    virtual dword ProcessMessage(MESSAGE * message);

    void BuildBox(RECT_F r, RECT_F uv, WS_BOX * out);
    void Draw();
    dword SetValue(long value);
    void TrackPoint(POINT * point);
    void SetText();

    dword m_id;              // +0x004
    dword m_unused08;        // +0x008
    dword m_visible;         // +0x00C
    char  m_pad[0x74];       // +0x010 .. +0x083
    VAPI * m_api;            // +0x084
    SERVICE * m_service;     // +0x088
    long  m_margin;          // +0x08C
    long  m_handleW;         // +0x090
    dword m_94;              // +0x094
    dword m_98;              // +0x098
    long  m_drag;            // +0x09C
    long  m_value;           // +0x0A0
    long  m_min;             // +0x0A4
    long  m_max;             // +0x0A8
    dword m_AC;              // +0x0AC
    long  m_knobX;           // +0x0B0
    long  m_dragOffset;      // +0x0B4
    dword m_B8;              // +0x0B8
    dword m_ready;           // +0x0BC
    dword m_flags;           // +0x0C0
    long  m_width;           // +0x0C4
    long  m_height;          // +0x0C8
    dword m_texture;         // +0x0CC
    RECT_F m_rect;           // +0x0D0 .. +0x0DF
    RECT_F m_fillRect;       // +0x0E0 .. +0x0EF
    dword m_F0;              // +0x0F0
    dword m_F4;              // +0x0F4
    dword m_F8;              // +0x0F8
    dword m_FC;              // +0x0FC
    dword m_100;             // +0x100
    dword m_child;           // +0x104
    void * m_108;            // +0x108
};

#endif
