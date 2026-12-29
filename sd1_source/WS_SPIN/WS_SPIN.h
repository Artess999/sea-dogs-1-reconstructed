#ifndef _WS_SPIN_H_
#define _WS_SPIN_H_

#include <windows.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

class PLAYER;

// The vapi event entry (slot 0xB8): cdecl, api as its first stack argument.

// Typed cursor over the message payload starting at message->reserved.
// The v1 spin widget: a value with min/max, two arrow buttons and a lazily
// created edit-string child. Object is 0x104 bytes.
class WS_SPIN : public Entity
{
public:
    // Slot 0 releases the three child handles through vapi 0xB4 in the
    // reference order: +0xFC, +0x98, +0x9C.
    virtual ~WS_SPIN()
    {
        if ((long)m_unusedChild > 0)
            (VAPI_SEND_COMMAND_OF(m_api))(m_api, 0x0C, 0, m_unusedChild, 0);
        if ((long)m_btnLeft > 0)
            (VAPI_SEND_COMMAND_OF(m_api))(m_api, 0x0C, 0, m_btnLeft, 0);
        if ((long)m_btnRight > 0)
            (VAPI_SEND_COMMAND_OF(m_api))(m_api, 0x0C, 0, m_btnRight, 0);
    }

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(dword, dword, dword);
    virtual long ProcessMessage(LPBYTE pData);

    void Layout();

    dword m_id;           // +0x004
    dword m_serviceId;    // +0x008
    dword m_visible;      // +0x00C
    long m_handle;        // +0x010 model/light/context handle
    dword m_configId;     // +0x014
    dword m_active;       // +0x018 active flag
    dword unk_1C;         // +0x01C
    dword m_refId;        // +0x020 related entity id
    dword unk_24;         // +0x024
    dword m_level;        // +0x028 hierarchy level
    byte pad_02C[0x08];   // +0x02C .. +0x033
    long m_linkId;        // +0x034 linked entity id
    byte pad_038[0x08];   // +0x038 .. +0x03F
    dword m_categoryFlags;  // +0x040 entity category/state word
    byte pad_044[0x0C];     // +0x044 .. +0x04F
    PLAYER *m_owner;        // +0x050 owning game object / player state pointer
    byte pad_054[0x28];     // +0x054 .. +0x07B
    dword unk_7C;           // +0x07C
    byte pad_080[0x04];     // +0x080 .. +0x083
    VAPI *m_api;          // +0x084
    SERVICE *m_service;   // +0x088
    long m_value;         // +0x08C
    long m_min;           // +0x090
    long m_max;           // +0x094
    dword m_btnLeft;      // +0x098
    dword m_btnRight;     // +0x09C
    long m_edit;          // +0x0A0
    char pad_0A4[0x14];   // +0x0A4 .. +0x0B7
    dword m_flags;        // +0x0B8
    RECT_F m_rect;        // +0x0BC .. +0x0CB
    dword unk_CC;         // +0x0CC
    dword unk_D0;         // +0x0D0
    dword m_ready;        // +0x0D4
    long m_screenW;       // +0x0D8
    long m_screenH;       // +0x0DC
    long m_texture;       // +0x0E0
    RECT_F m_screenRect;  // +0x0E4 .. +0x0F3
    dword unk_F4;         // +0x0F4
    dword m_notifyId;     // +0x0F8
    dword m_unusedChild;  // +0x0FC (never assigned by the module)
    void *m_notifyOwner;  // +0x100
};

#endif
