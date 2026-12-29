#ifndef _WS_BACKGROUND_TYPES_H_
#define _WS_BACKGROUND_TYPES_H_

#include <windows.h>
#include "d_types.h"
#include "face.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

struct ENGINE_FONT_DATA;

// Common widget prefix: the id/counter fields the XWINDOWS manager uses to
// identify and order the window objects. No new virtuals, so the v1 nine-slot
// table is unchanged.
class XW_WIDGET : public Entity
{
public:
    dword m_id;        // +0x004
    dword m_unused08;  // +0x008
    dword m_visible;   // +0x00C
};

// The background widget (object 0xA18 bytes). The layout and virtual table are
// shared by XWINDOWS.dll and WS_BACKGROUND.dll; the method bodies differ
// between the two reference modules (XWINDOWS carries the older, smaller
// implementation).
class WS_BACKGROUND : public XW_WIDGET
{
public:
#ifdef WS_BACKGROUND_HAS_CTOR
    WS_BACKGROUND();
#endif
    virtual BOOL Init(void *api);
    virtual long Realize(dword a, long b);
    virtual long ProcessMessage(dword a, dword b, dword c);
    virtual long ProcessMessage(LPBYTE pData);

    void DrawBorders();
    void DrawFrame();
    void Faces(dword a, float b);
    void QuadInit();
    void QuadBand();
    void DrawQuads();

    char m_pad[0x0C];               // +0x010 .. +0x01B
    long m_level;                   // +0x01C
    char m_pad2[0x64];              // +0x020 .. +0x083
    VAPI *m_api;                    // +0x084
    SERVICE *m_service;             // +0x088
    long m_width;                   // +0x08C
    long m_height;                  // +0x090
    long m_texture0;                // +0x094
    long m_texture1;                // +0x098
    long m_texture2;                // +0x09C
    RECT_F m_area;                  // +0x0A0
    TEXTURED_FACE m_face[6];        // +0x0B0 .. +0x16F
    TEXTURED_FACE m_face2[6];       // +0x170 .. +0x22F
    TEXTURED_FACE m_face3[6];       // +0x230 .. +0x2EF
    long m_font;                    // +0x2F0
    char m_text[0x104];             // +0x2F4 .. +0x3F7
    long m_border;                  // +0x3F8
    TEXTURED_FACE m_quad[48];       // +0x3FC .. +0x9FB
    float m_k;                      // +0x9FC
    long m_textOn;                  // +0xA00
    dword m_flags;                  // +0xA04
    long m_altTexture;              // +0xA08
    long m_current;                 // +0xA0C
    long m_enabled;                 // +0xA10
    ENGINE_FONT_DATA *m_widget;     // +0xA14
};

#undef WS_BACKGROUND_HAS_CTOR

#endif
