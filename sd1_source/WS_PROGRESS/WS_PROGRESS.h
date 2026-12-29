#ifndef _WS_PROGRESS_H_
#define _WS_PROGRESS_H_

#include "d_types.h"
#include "face.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

class PLAYER;

// Typed cursor over the message payload starting at message->reserved.
// One face of a six-face box, same field order as the other WS modules.
// it to the widget's fill helper by pointer, not by value.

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
            (VAPI_SEND_COMMAND_OF(m_api))(m_api, 0x0C, 0, m_child, 0);
    }

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(dword, dword, dword);
    virtual long ProcessMessage(LPBYTE pData);

    void BuildBox(RECT_F rect, WS_BOX *out);
    void Draw();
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
    dword unk_8C;        // +0x08C
    char m_text[0x100];  // +0x090 .. +0x18F
    dword m_child;       // +0x190
    dword m_color;       // +0x194
    long m_direction;    // +0x198
    float m_value;       // +0x19C
    dword unk_1A0;       // +0x1A0
    dword m_ready;       // +0x1A4
    dword m_flags;       // +0x1A8
    long m_width;        // +0x1AC
    long m_height;       // +0x1B0
    long m_texture;      // +0x1B4
    RECT_F m_rect;       // +0x1B8 .. +0x1C7
    RECT_F m_fillRect;   // +0x1C8 .. +0x1D7
    dword unk_1D8;       // +0x1D8
    dword unk_1DC;       // +0x1DC
    dword unk_1E0;       // +0x1E0
    long m_notifyOwner;  // +0x1E4
    dword unk_1E8;       // +0x1E8
    dword unk_1EC;       // +0x1EC
    dword m_user;        // +0x1F0
};

#endif
