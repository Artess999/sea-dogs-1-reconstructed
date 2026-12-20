#ifndef _WS_VMENU_H_
#define _WS_VMENU_H_

#include "d_types.h"
#include "ui_types.h"
#include "face.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Typed cursor over the message payload starting at message->reserved.
union WS_VMENU_MESSAGE_CURSOR
{
    dword *words;
    char *text;
    void **pointers;
    MESSAGE_PAYLOAD_RECT *rectPayload;
};

// A radio-button column: one of the rows is selected (m_current), there is no
// per-row state array, which is why the object is 0x40 bytes smaller than the
// checkbox.
class WS_VMENU : public Entity
{
public:
    virtual dword Init(void *api);
    virtual dword Realize(dword a, dword b);
    virtual dword ProcessMessage(dword msg, dword wparam, dword lparam);
    virtual dword ProcessMessage(LPBYTE pData);

    void DrawList();
    void Layout(long index);

    dword m_id;               // +0x004
    dword m_unused08;         // +0x008
    dword m_visible;          // +0x00C
    char m_pad[0x74];         // +0x010 .. +0x083
    VAPI *m_api;              // +0x084
    SERVICE *m_service;       // +0x088
    TEXTURED_FACE m_face[6];  // +0x08C .. +0x14B
    dword m_font;             // +0x14C
    dword m_fontDim;          // +0x150
    long m_count;             // +0x154
    long m_current;           // +0x158
    byte m_data[64][0x40];    // +0x15C .. +0x115B
    WS_POS m_pos[64];         // +0x115C .. +0x155B
    RECT_F m_area;            // +0x155C
    RECT_F m_clip;            // +0x156C
    float m_rowHeight;        // +0x157C
    void *m_bg;               // +0x1580
    dword m_flags;            // +0x1584
    dword m_texture;          // +0x1588
    float m_lastWidth;        // +0x158C
    dword m_target;           // +0x1590
    void *m_handle;           // +0x1594
};

#endif
