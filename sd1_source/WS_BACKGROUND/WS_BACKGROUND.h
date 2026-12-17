#ifndef _WS_BACKGROUND_H_
#define _WS_BACKGROUND_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Typed cursor over the message payload starting at message->reserved.
union WS_BACKGROUND_MESSAGE_CURSOR
{
    dword *words;
    char *text;
};

// One face of a six-face box. Same field order as WS_VMENU: the colour loop
// writes u at +0x08 and v at +0x0C, the layout writes x/y at +0x00/+0x04 and
// the band helper writes a/b at +0x18/+0x1C.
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

// One quad of the eight-band backdrop (48 of them, six per band). u/v/color/back
// are constant; +0x00/+0x04 and +0x18/+0x1C are the two corner pairs the layout
// passes write.
struct WS_QUAD
{
    float x;         // +0x00
    float y;         // +0x04
    float u;         // +0x08
    float v;         // +0x0C
    dword color;     // +0x10
    dword back;      // +0x14
    float x2;        // +0x18
    float y2;        // +0x1C
};

// The v1 background/panel widget: an area, three six-face boxes, an eight-band
// quad backdrop and one line of text. Object is 0xA18 bytes.
class WS_BACKGROUND : public Entity
{
public:
    virtual dword Init(void * api);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword a, dword b, dword c);
    virtual dword ProcessMessage(MESSAGE * message);

    void DrawBorders();
    void DrawFrame();
    void Faces(dword a, dword b);
    void QuadBand();
    void QuadInit();
    void DrawQuads();

    dword m_id;              // +0x004
    dword m_unused08;        // +0x008
    dword m_visible;         // +0x00C
    char  m_pad[0x0C];       // +0x010 .. +0x01B
    long  m_level;           // +0x01C
    char  m_pad2[0x64];      // +0x020 .. +0x083
    VAPI * m_api;            // +0x084
    SERVICE * m_service;     // +0x088
    long  m_width;           // +0x08C
    long  m_height;          // +0x090
    dword m_texture0;        // +0x094
    dword m_texture1;        // +0x098
    dword m_texture2;        // +0x09C
    RECT_F m_area;           // +0x0A0
    WS_FACE m_face[6];       // +0x0B0 .. +0x16F
    WS_FACE m_face2[6];      // +0x170 .. +0x22F
    WS_FACE m_face3[6];      // +0x230 .. +0x2EF
    dword m_font;            // +0x2F0
    char  m_text[0x104];     // +0x2F4 .. +0x3F7
    dword m_border;          // +0x3F8
    WS_QUAD m_quad[48];      // +0x3FC .. +0x9FB
    float m_k;               // +0x9FC
    long  m_textOn;          // +0xA00
    dword m_flags;           // +0xA04
    long  m_altTexture;      // +0xA08
    long  m_current;         // +0xA0C
    long  m_enabled;         // +0xA10
    WIDGET_OBJECT * m_widget; // +0xA14
};

#endif
