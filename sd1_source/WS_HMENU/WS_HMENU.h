#ifndef _WS_HMENU_H_
#define _WS_HMENU_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// The vapi release entry (slot 0xB4): cdecl, api as its first stack argument.
typedef dword (__cdecl * API_CMD)(void * api, dword cmd, dword a, dword b,
                                  dword c);

#define API_CMD_OF(iface) (((API_CMD *)*(void **)(iface))[0xB4 / 4])

// One vertex of the six-vertex textured box a horizontal-menu row is drawn
// from: position, texture coordinate, colours and the two gradient factors.
// Same field order as the vertical menu's face (x, y, u, v, color, back, a, b).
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

// Six faces, built from a row rectangle. Setup zeroes the 0xC0 bytes and
// fills the six vertices; DrawList hands the first three and then the last
// three to the service as two triangles.
struct WS_QUAD
{
    WS_FACE face[6];

    void Setup(RECT_F rect);
};

// One menu entry: its caption, the screen x it was laid out at, and the
// measured width of the caption. 0x108 bytes, which is what the row loop
// advances by.
struct WS_ROW
{
    char  text[0x100];   // +0x000
    float x;             // +0x100
    float width;         // +0x104
};

// The horizontal menu bar: 32 caption rows laid out left to right inside the
// rectangle the engine hands it with 0x387. Object 0x2204.
class WS_HMENU : public Entity
{
public:
    // The engine object the menu registered with vapi 0x34 is released through
    // the cdecl release entry when the widget goes away. Kept in the class so
    // the scalar deleting destructor carries the body, as in the reference.
    virtual ~WS_HMENU()
    {
        if (m_bg > 0)
            (API_CMD_OF(m_api))(m_api, 0x0C, 0, (dword)m_bg, 0);
    }

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword msg, dword wparam, dword lparam);
    virtual dword ProcessMessage(MESSAGE * message);

    void Layout();

    dword m_id;              // +0x004
    dword m_unused08;        // +0x008
    dword m_visible;         // +0x00C
    char  m_pad[0x74];       // +0x010 .. +0x083
    VAPI * m_api;            // +0x084
    SERVICE * m_service;     // +0x088
    WIDGET_OBJECT * m_widget; // +0x08C
    long  m_count;           // +0x090
    long  m_current;         // +0x094
    WS_ROW m_rows[32];       // +0x098 .. +0x2197
    float m_top;             // +0x2198
    float m_height;          // +0x219C
    char  m_pad2[0x14];      // +0x21A0 .. +0x21B3
    dword m_flags;           // +0x21B4
    RECT_F m_clip;           // +0x21B8
    long  m_pressed;         // +0x21C8
    long  m_inside;          // +0x21CC
    long  m_21D0;            // +0x21D0
    long  m_ready;           // +0x21D4
    long  m_size[2];         // +0x21D8
    dword m_texture;         // +0x21E0
    RECT_F m_rect;           // +0x21E4
    long  m_21F4;            // +0x21F4
    dword m_target;          // +0x21F8
    long  m_bg;              // +0x21FC
    void * m_handle;         // +0x2200
};

#endif
