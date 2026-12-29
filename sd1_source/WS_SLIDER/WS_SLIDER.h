#ifndef _WS_SLIDER_H_
#define _WS_SLIDER_H_

#include <windows.h>
#include "d_types.h"
#include "face.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

class PLAYER;

// Typed cursor over the message payload starting at message->reserved.
// One face of a six-face box, same field order as the other WS modules.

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
            (VAPI_SEND_COMMAND_OF(m_api))(m_api, 0x0C, 0, m_child, 0);
    }

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(dword msg, dword, dword);
    virtual long ProcessMessage(LPBYTE pData);

    void BuildBox(RECT_F rect, RECT_F uv, WS_BOX *out);
    void Draw();
    dword SetValue(long value);
    void TrackPoint(POINT *point);
    void SetText();

    dword m_id;          // +0x004
    dword m_serviceId;   // +0x008
    dword m_visible;     // +0x00C
    long m_handle;       // +0x010 model/light/context handle
    dword m_configId;    // +0x014
    dword m_active;      // +0x018 active flag
    dword unk_1C;        // +0x01C
    dword m_refId;       // +0x020 related entity id
    dword unk_24;        // +0x024
    dword m_level;       // +0x028 hierarchy level
    byte pad_02C[0x08];  // +0x02C .. +0x033
    long m_linkId;       // +0x034 linked entity id
    byte pad_038[0x08];  // +0x038 .. +0x03F
    dword m_categoryFlags;  // +0x040 entity category/state word
    byte pad_044[0x0C];     // +0x044 .. +0x04F
    PLAYER *m_owner;        // +0x050 owning game object / player state pointer
    byte pad_054[0x28];     // +0x054 .. +0x07B
    dword unk_7C;           // +0x07C
    byte pad_080[0x04];     // +0x080 .. +0x083
    VAPI *m_api;         // +0x084
    SERVICE *m_service;  // +0x088
    long m_margin;       // +0x08C
    long m_handleW;      // +0x090
    dword unk_94;        // +0x094
    dword unk_98;        // +0x098
    long m_drag;         // +0x09C
    long m_value;        // +0x0A0
    long m_min;          // +0x0A4
    long m_max;          // +0x0A8
    dword unk_AC;        // +0x0AC
    long m_knobX;        // +0x0B0
    long m_dragOffset;   // +0x0B4
    dword unk_B8;        // +0x0B8
    dword m_ready;       // +0x0BC
    dword m_flags;       // +0x0C0
    long m_width;        // +0x0C4
    long m_height;       // +0x0C8
    long m_texture;      // +0x0CC
    RECT_F m_rect;       // +0x0D0 .. +0x0DF
    RECT_F m_fillRect;   // +0x0E0 .. +0x0EF
    dword unk_F0;        // +0x0F0
    dword unk_F4;        // +0x0F4
    dword unk_F8;        // +0x0F8
    dword m_notifyId;    // +0x0FC
    dword unk_100;       // +0x100
    dword m_child;       // +0x104
    void *m_notifyOwner;  // +0x108
};

#endif
