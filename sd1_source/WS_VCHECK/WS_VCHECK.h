#ifndef _WS_VCHECK_H_
#define _WS_VCHECK_H_

#include "d_types.h"
#include "face.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// One face of the six-face box a row is drawn from: position on screen, the
// two texture scales, the two colours and the two corner flags the layout
// routine writes.
typedef RECT_F WS_POS;

// Typed cursor over the message payload starting at message->reserved.
union WS_VCHECK_MESSAGE_CURSOR
{
    dword *words;
    RECT_F *rect;
    char *text;
};

class WS_VCHECK : public Entity
{
public:
    virtual dword Init(void * api);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword msg, dword wparam, dword lparam);
    virtual dword ProcessMessage(MESSAGE * message);

    void DrawList();
    void Layout(long index);

    dword m_id;              // +0x004
    dword m_unused08;        // +0x008
    dword m_visible;         // +0x00C
    char  m_pad[0x74];       // +0x010 .. +0x083
    VAPI * m_api;            // +0x084
    SERVICE * m_service;     // +0x088
    TEXTURED_FACE m_face[6];       // +0x08C .. +0x14B
    dword m_font;            // +0x14C
    dword m_fontDim;         // +0x150
    long  m_count;           // +0x154
    long  m_current;         // +0x158
    byte  m_data[64][0x40];  // +0x15C .. +0x115B
    WS_POS m_pos[64];        // +0x115C .. +0x155B
    byte  m_checked[64];     // +0x155C .. +0x159B
    RECT_F m_area;           // +0x159C
    RECT_F m_clip;           // +0x15AC
    float m_rowHeight;       // +0x15BC
    void * m_bg;             // +0x15C0
    dword m_flags;           // +0x15C4
    dword m_texture;         // +0x15C8
    float m_lastWidth;       // +0x15CC
    dword m_target;          // +0x15D0
    void * m_handle;         // +0x15D4
};

#endif
